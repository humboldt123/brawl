// Havok translation unit hkGskManifoldUtil.o (main.dol 0x80315780-0x803183A0).
// Functions in address order:
//   0x80315780   396  hkGskManifold_garbageCollect
//   0x8031590C   376  hkGskManifold_removePoint
//   0x80315A84   764  hkGskManifold_verifyAndGetPoints
//   0x80315D80   208  hkGskManifold_convertPointPoint
//   0x80315E50   944  hkGskManifold_convertPointEdge
//   0x80316200  1216  hkGskManifold_convertPointFace
//   0x803166C0   900  hkGskManifold_convertEdgePoint
//   0x80316A44  1172  hkGskManifold_convertEdgeEdge
//   0x80316ED8  1352  hkGskManifold_convertFacePoint
//   0x80317420   548  hkGskManifold_doesPointExistAndResort
//   0x80317644  3272  hkGskManifold_addPoint

#include <havok/hkGskManifoldUtil.h>

void hkGskManifoldUtil::hkGskManifold_cleanup(hkGskManifold* manifold, void* arg) {
    u8* p = (u8*)manifold;
    for (int i = 0; i < manifold->m_countC; i++) {
        if (*(u16*)(p + 6) != 0xFFFF) {
            ((hkGskPointRemover*)arg)->removePoint(*(u16*)(p + 6));
        }
        p += 8;
    }
    manifold->m_countC = 0;
    manifold->m_countA = 0;
    manifold->m_countB = 0;
}

// Marks the vertex ids the points use, keeps only those (both lists are compacted in place, the first list's new
// length is the new offset of the old second list) and rewrites every point's offsets. Draft (99.5%): only the
// remap table base / new count register pair is swapped.
void hkGskManifoldUtil::hkGskManifold_garbageCollect(hkGskManifold* manifold) {
    u8 used[16] = {0};
    hkGskManifoldEntry* entries = manifold->getEntries();
    {
        hkGskManifoldEntry* e = entries;
        for (int i = 0; i < manifold->m_countC; i++) {
            int numVertices = e->unk0 + e->unk1;
            used[e->m_vertexOffsets[0] >> 4] = 1;
            used[e->m_vertexOffsets[1] >> 4] = 1;
            if (numVertices >= 3) {
                used[e->m_vertexOffsets[2] >> 4] = 1;
            }
            if (numVertices == 4) {
                used[e->m_vertexOffsets[3] >> 4] = 1;
            }
            e++;
        }
    }
    int newOffsets[16];
    u16* src = (u16*)&manifold->m_points[manifold->m_countC];
    u16* dst = src;
    int numKept = 0;
    int offset = 0;
    int numVertices = manifold->m_countA + manifold->m_countB;
    for (int k = 0; k < numVertices; k++) {
        newOffsets[k] = offset;
        if (used[k]) {
            dst[numKept] = src[k];
            numKept++;
            offset += 0x10;
        }
    }
    int newCountA = (newOffsets[manifold->m_countA] >> 4) & 0xFF;
    manifold->m_countA = newCountA;
    manifold->m_countB = numKept - newCountA;
    hkGskManifoldEntry* e = entries;
    for (int i = 0; i < manifold->m_countC; i++) {
        e->m_vertexOffsets[0] = newOffsets[e->m_vertexOffsets[0] >> 4];
        e->m_vertexOffsets[1] = newOffsets[e->m_vertexOffsets[1] >> 4];
        e->m_vertexOffsets[2] = newOffsets[e->m_vertexOffsets[2] >> 4];
        e->m_vertexOffsets[3] = newOffsets[e->m_vertexOffsets[3] >> 4];
        e++;
    }
}

// Word copy from lower to higher index (the vertex lists move down over a freed point).
static inline void hkGskManifold_copyWords(const u32* src, u32* dst, int lastIndex) {
    for (int i = lastIndex; i >= 0; i--) {
        *dst++ = *src++;
    }
}

// The last point moves into the freed slot, the vertex id lists move down over the old last point (copied as
// words), then the unused vertex ids are dropped.
void hkGskManifoldUtil::hkGskManifold_removePoint(hkGskManifold* manifold, int index) {
    manifold->m_countC--;
    manifold->m_points[index] = manifold->m_points[manifold->m_countC];
    hkGskManifold_copyWords((const u32*)&manifold->m_points[manifold->m_countC + 1],
                            (u32*)&manifold->m_points[manifold->m_countC],
                            (manifold->m_countA + manifold->m_countB - 1) >> 1);
    hkGskManifold_garbageCollect(manifold);
}

#include <havok/hkGskCache.h>

// The vertex id at byte offset (point vertex offset >> 3) of the id list that follows the point list.
static inline u16 hkGskManifold_vertexId(const hkGskManifold* manifold, int offset) {
    return *(const u16*)((const u8*)manifold + manifold->m_countC * 8 + 4 + (offset >> 3));
}

// Looks for the point of the cache's simplex in the manifold. A found point is moved to the front (returns 1).
// Otherwise a single-vertex point that shares the cache's vertex of a one-vertex body is turned into a zombie
// (dimensions cleared) and 0 is returned.
// TODO: clean up: draft (register numbering of the point pointers differs).
// TODO: clean up (match-only: locals declared up front in this order for the register colouring)
int hkGskManifoldUtil::hkGskManifold_doesPointExistAndResort(hkGskManifold* manifold, const hkGskCache& cache) {
    int dim;
    int dimB;
    int dimA;
    hkGskManifoldEntry* e;
    hkGskManifoldEntry* points;
    int i;
    points = manifold->m_points;
    e = points;
    i = 0;
    for (; i < manifold->m_countC; e++, i++) {
        if (cache.m_dimA != e->unk0) {
            continue;
        }
        if (cache.m_dimB != e->unk1) {
            continue;
        }
        dimA = cache.m_dimA;
        dimB = cache.m_dimB;
        dim = dimA + dimB;
        if (cache.m_vertices[0] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[0])) {
            continue;
        }
        if (cache.m_vertices[1] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[1])) {
            continue;
        }
        if (dim > 2 && cache.m_vertices[2] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[2])) {
            continue;
        }
        if (dim <= 3 || cache.m_vertices[3] == hkGskManifold_vertexId(manifold, e->m_vertexOffsets[3])) {
            goto found;
        }
    }
    if (cache.m_dimA == 1 || cache.m_dimB == 1) {
        for (i = 0; i < manifold->m_countC; i++, points++) {
            if (cache.m_dimA == 1 && points->unk0 == 1 &&
                cache.m_vertices[0] == hkGskManifold_vertexId(manifold, points->m_vertexOffsets[0])) {
                points->unk0 = 0;
                points->unk1 = 0;
                break;
            }
            if (cache.m_dimB == 1 && points->unk1 == 1 &&
                cache.m_vertices[cache.m_dimA] ==
                    hkGskManifold_vertexId(manifold, points->m_vertexOffsets[points->unk0])) {
                points->unk0 = 0;
                points->unk1 = 0;
                break;
            }
        }
    }
    return 0;

found:
    if (i > 0) {
        hkGskManifoldEntry t = manifold->m_points[i];
        manifold->m_points[i] = manifold->m_points[0];
        manifold->m_points[0] = t;
    }
    return 1;
}

#include <havok/hkPredGskAgent3.h>
#include <havok/hkProcessCollisionOutput.h>

// Converts every point from firstPointIndex on into a contact point of the output. A point whose features no
// longer give a contact closer than the work's limit is removed (its contact point id is released through the
// contact manager and the last point takes its slot); the vertex id lists are compacted afterwards.
void hkGskManifold_verifyAndGetPoints(hkGskManifold& manifold, const hkGskManifoldWork& work, int firstPointIndex,
                                      hkProcessCollisionOutput& output, hkContactMgr* contactMgr) {
    int oldNumPoints = manifold.m_countC;
    for (int i = firstPointIndex; i < manifold.m_countC; i++) {
        hkProcessCdPoint* cp = output.m_firstFreeContactPoint;
        hkGskManifoldEntry& point = manifold.m_points[i];
        hkGskManifoldPointContact contact;
        hkResult result;
        switch ((point.unk0 << 2) + point.unk1) {
        case 0:
            result = 1;
            break;
        case 0x5:
            result = work.convertPointPoint(point, contact);
            break;
        case 0x6:
            result = work.convertPointEdge(point, contact);
            break;
        case 0x7:
            result = work.convertPointFace(point, contact);
            break;
        case 0x9:
            result = work.convertEdgePoint(point, contact);
            break;
        case 0xA:
            result = work.convertEdgeEdge(point, contact);
            break;
        case 0xD:
            result = work.convertFacePoint(point, contact);
            break;
        default:
            result = 1;
            break;
        }
        if (result == 0) {
            hkReal dist = work.unk110[1] - contact.m_separatingNormal.dot3(contact.m_separation);
            hkReal distance = -dist - work.unk110[0];
            if (distance < work.unk110[2]) {
                cp->m_contact.m_position.setAddMul4(contact.m_position, contact.m_separatingNormal, dist);
                cp->m_contact.m_normal.x = contact.m_separatingNormal.x;
                cp->m_contact.m_normal.y = contact.m_separatingNormal.y;
                cp->m_contact.m_normal.z = contact.m_separatingNormal.z;
                cp->m_contact.m_normal.w = distance;
                cp->m_contactPointId = point.key;
                output.m_firstFreeContactPoint++;
                continue;
            }
        }
        if (point.key != 0xFFFF) {
            contactMgr->removeContactPoint(point.key);
        }
        manifold.m_countC--;
        point = manifold.m_points[manifold.m_countC];
        i--;
    }
    int numPoints = manifold.m_countC;
    if (oldNumPoints > numPoints) {
        u32* dst = (u32*)&manifold.m_points[numPoints];
        int n = (manifold.m_countA + manifold.m_countB - 1) >> 1;
        const u32* src = (const u32*)&manifold.m_points[oldNumPoints];
        // TODO: clean up: the count-down form gives the target's unguarded x8 unroll.
        if (n >= 0) {
            for (unsigned k = n + 1; k != 0; k--) {
                *dst++ = *src++;
            }
        }
        hkGskManifoldUtil::hkGskManifold_garbageCollect(&manifold);
    }
}

hkResult hkGskManifoldWork::convertPointPoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    int offsetA = point.m_vertexOffsets[0];
    int offsetB = point.m_vertexOffsets[1];
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + offsetA);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + offsetB);
    hkVector4 separation;
    separation.setSub4(a, b);
    if (separation.lengthSquared3() > m_maxDistanceSquared) {
        return 1;
    }
    out.m_separation = separation;
    out.m_separatingNormal = m_separatingNormal;
    out.m_position = a;
    return 0;
}

// The point/edge pair: the point of the edge closest to vertex A (the edge from the second to the
// third support vertex).
hkResult hkGskManifoldWork::convertPointEdge(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& b0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    hkVector4 edge;
    hkVector4 toEnd;
    hkVector4 fromStart;
    hkVector4 cross;
    hkVector4 dots;
    out.m_position = a;
    out.m_separatingNormal = m_separatingNormal;
    edge.setSub4(b1, b0);
    toEnd.setSub4(b1, a);
    fromStart.setSub4(a, b0);
    cross.setCross(edge, toEnd);
    dots.x = toEnd.dot3(edge);
    dots.y = fromStart.dot3(edge);
    dots.z = cross.lengthSquared3();
    dots.w = 0.0f;
    hkReal edgeLen2 = edge.lengthSquared3();
    int mask = dots.compareLessThanZero4();
    if (dots.w > m_maxDistanceSquared * edgeLen2 || (mask & 0xC)) {
        return 1;
    }
    hkReal t = dots.x / (dots.x + dots.y);
    hkVector4 closest;
    closest.setInterpolate4(b0, b1, t);
    out.m_separation.setSub4(a, closest);
    return 0;
}

// The point/face pair: vertex A against the triangle of the second to fourth support vertices.
// Fails unless A projects inside the triangle; the normal is flipped to face the separating normal.
hkResult hkGskManifoldWork::convertPointFace(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& v0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& v1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& v2 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 e0;
    hkVector4 e1;
    hkVector4 e2;
    hkVector4 normal;
    hkVector4 dots;
    hkVector4 d1;
    hkVector4 d2;
    hkVector4 d0;
    hkVector4 c0;
    hkVector4 c1;
    hkVector4 c2;
    out.m_position = a;
    out.m_separation.setSub4(a, v0);
    e0.setSub4(v2, v1);
    e1.setSub4(v0, v2);
    e2.setSub4(v1, v0);
    normal.setCross(e0, e1);
    // hkVector4::normalize3 written out: this copy compares the length first and keeps the estimate as a double.
    hkReal lenSq = normal.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        if (lenSq <= 0.0f) {
            u32 bits = 0x7f800000;
            inv = *(hkReal*)&bits;
        } else {
            double estimate = __frsqrte(lenSq);
            hkReal r = (hkReal)estimate;
            inv = (0.5f * r) * -(r * (lenSq * r) - 3.0f);
        }
    }
    normal.mul4(inv);
    d1.setSub4(a, v1);
    d2.setSub4(a, v2);
    d0.setSub4(a, v0);
    c0.setCross(d1, e0);
    c0.compareLessThanZero4(); // MATCH-ONLY: the unused result ends a scheduling block here.
    c1.setCross(d2, e1);
    c2.setCross(d0, e2);
    dots.x = c0.dot3(normal);
    dots.y = c1.dot3(normal);
    dots.z = c2.dot3(normal);
    dots.w = m_separatingNormal.dot3(normal);
    out.m_separatingNormal = normal;
    int mask = dots.compareLessThanZero4();
    if (mask & 1) {
        out.m_separatingNormal.setNeg4(normal);
    }
    return (mask & 0xE) ^ 0xE;
}

// TODO: draft (the order of the first loads differs). The edge/point pair: the point of edge A (first to second support vertex) closest to vertex B.
hkResult hkGskManifoldWork::convertEdgePoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& a1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    hkVector4 edge;
    hkVector4 toEnd;
    hkVector4 fromStart;
    hkVector4 cross;
    hkVector4 dots;
    out.m_separatingNormal = m_separatingNormal;
    edge.setSub4(a1, a0);
    toEnd.setSub4(a1, b);
    const hkReal& zero = 0.0f; // MATCH-ONLY: the reference loads the constant with the vertices.
    fromStart.setSub4(b, a0);
    hkReal endDot = toEnd.dot3(edge);
    hkReal startDot = fromStart.dot3(edge);
    cross.setCross(edge, toEnd);
    dots.x = endDot;
    dots.y = startDot;
    dots.z = cross.lengthSquared3();
    dots.w = zero;
    hkReal edgeLen2 = edge.lengthSquared3();
    int mask = dots.compareLessThanZero4();
    if (dots.w > m_maxDistanceSquared * edgeLen2 || (mask & 0xC)) {
        return 1;
    }
    hkReal t = dots.x / (dots.x + dots.y);
    out.m_position.setInterpolate4(a1, a0, t);
    out.m_separation.setSub4(out.m_position, b);
    return 0;
}

// TODO: draft (the target schedules the opening as one block). The edge/edge pair: edge A (first to second support vertex) against edge B (third to fourth); the
// closest points of the two segments. Fails unless the closest points lie inside both edges.
hkResult hkGskManifoldWork::convertEdgeEdge(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& a1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& b1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 edgeA;
    edgeA.setSub4(a1, a0);
    hkVector4 edgeB;
    edgeB.setSub4(b1, b0);
    hkVector4 d0;
    d0.setSub4(a0, b0);
    hkVector4 d1;
    d1.setSub4(a1, b1);
    hkVector4 normal;
    normal.setCross(edgeA, edgeB);
    hkVector4 crossA;
    crossA.setCross(edgeA, normal);
    hkVector4 crossB;
    crossB.setCross(edgeB, normal);
    out.m_separatingNormal = m_separatingNormal;
    hkVector4 dots;
    dots.set(d0.dot3(crossB), d0.dot3(crossA), d1.dot3(crossB), d1.dot3(crossA));
    int mask = dots.compareLessThanZero4();
    if (mask != 0xC && mask != 3) {
        return 1;
    }
    hkReal ta = dots.x / (dots.x - dots.z);
    hkReal tb = dots.y / (dots.y - dots.w);
    out.m_position.setInterpolate4(a0, a1, ta);
    hkVector4 closestB;
    closestB.setInterpolate4(b0, b1, tb);
    out.m_separation.setSub4(out.m_position, closestB);
    return 0;
}

// The face/point pair: the triangle of the first three support vertices against vertex B; the
// position is B moved onto the triangle's plane.
hkResult hkGskManifoldWork::convertFacePoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& v0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& v1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& v2 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 e0;
    hkVector4 e1;
    hkVector4 e2;
    hkVector4 normal;
    hkVector4 dots;
    hkVector4 d1;
    hkVector4 d2;
    hkVector4 d0;
    hkVector4 c0;
    hkVector4 c1;
    hkVector4 c2;
    out.m_position = b;
    out.m_separation.setSub4(v0, b);
    e0.setSub4(v2, v1);
    e1.setSub4(v0, v2);
    e2.setSub4(v1, v0);
    normal.setCross(e0, e1);
    // hkVector4::normalize3 written out: this copy compares the length first and keeps the estimate as a double.
    hkReal lenSq = normal.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        if (lenSq <= 0.0f) {
            u32 bits = 0x7f800000;
            inv = *(hkReal*)&bits;
        } else {
            double estimate = __frsqrte(lenSq);
            hkReal r = (hkReal)estimate;
            inv = (0.5f * r) * -(r * (lenSq * r) - 3.0f);
        }
    }
    normal.mul4(inv);
    d1.setSub4(b, v1);
    d2.setSub4(b, v2);
    d0.setSub4(b, v0);
    c0.setCross(d1, e0);
    c0.compareLessThanZero4(); // MATCH-ONLY: the unused result ends a scheduling block here.
    c1.setCross(d2, e1);
    c2.setCross(d0, e2);
    dots.x = c0.dot3(normal);
    dots.y = c1.dot3(normal);
    dots.z = c2.dot3(normal);
    dots.w = m_separatingNormal.dot3(normal);
    out.m_position.setAddMul4(b, normal, out.m_separation.dot3(normal));
    out.m_separatingNormal = normal;
    int mask = dots.compareLessThanZero4();
    if (mask & 1) {
        out.m_separatingNormal.setNeg4(normal);
    }
    return (mask & 0xE) ^ 0xE;
}

#include <havok/hkCollisionAgent.h>
#include <havok/hkMath.h>

// hkGskManifold_addPoint (map name). Adds the cache's simplex as the manifold's first point. A full manifold (four
// points) first picks the point to give up: the four of the five points (the new one is firstPoint[4]) that span the
// largest area are kept, unless the new point lies much deeper than its closest neighbour; then the point with the
// steepest slope to the new one is given up. Returns 4 when the point was added, the index of the point it replaced,
// 5 when nothing changed and 6 when a point was given up but the new one was refused.
// HYPOTHESIS: the parameter names (see hkGskAgentUtil.h). TODO: draft (the stack slots and the first loops differ);
// clean up: fn_ name (other files call it by that name).
extern "C" int fn_80317644(hkGskManifold& manifold, const hkCdBody& bodyA, const hkCdBody& bodyB,
                           const hkProcessCollisionInput& input, hkProcessCollisionOutput& output,
                           const hkGskCache& cache, hkProcessCdPoint* newPoint, hkProcessCdPoint* firstPoint,
                           hkContactMgr* contactMgr, int createId) {
    int replaced = 4;
    u16 id;
    if (manifold.m_countC == 4) {
        hkVector4 toThird;
        hkVector4 cross;
        hkVector4 toFarthest;
        hkVector4 edge;
        hkVector4 fromFarthest;
        hkVector4 toNew;
        hkReal distSquared[4];
        hkBool isExtreme[5];
        for (int i = 0; i < 5; i++) {
            isExtreme[i] = false;
        }
        int farthest = 0;
        int closest = 0;
        hkReal maxDist = 0.0f;
        hkReal minDist = HK_REAL_MAX;
        for (int i = 0; i < 4; i++) {
            toNew = firstPoint[4].m_contact.m_position;
            toNew.sub4(firstPoint[i].m_contact.m_position);
            distSquared[i] = toNew.lengthSquared3();
            if (distSquared[i] > maxDist) {
                maxDist = distSquared[i];
                farthest = i;
            }
            if (distSquared[i] < minDist) {
                minDist = distSquared[i];
                closest = i;
            }
        }
        hkReal depth = firstPoint[4].m_contact.m_normal.w - firstPoint[closest].m_contact.m_normal.w;
        isExtreme[farthest] = true;
        const hkVector4& farthestPoint = firstPoint[farthest].m_contact.m_position;
        int second = 4;
        hkReal secondDist = 1.05f * maxDist;
        for (int i = 0; i < 5; i++) {
            if (isExtreme[i]) {
                continue;
            }
            fromFarthest.setSub4(farthestPoint, firstPoint[i].m_contact.m_position);
            hkReal dist = fromFarthest.lengthSquared3();
            if (dist > secondDist) {
                secondDist = dist;
                second = i;
            }
        }
        isExtreme[second] = true;
        const hkVector4& farthestPosition = firstPoint[farthest].m_contact.m_position;
        const hkVector4& secondPosition = firstPoint[second].m_contact.m_position;
        edge.setSub4(farthestPosition, secondPosition);
        int third = 0;
        hkReal maxArea = 0.0f;
        for (int i = 0; i < 5; i++) {
            if (isExtreme[i]) {
                continue;
            }
            toFarthest.setSub4(firstPoint[i].m_contact.m_position, farthestPosition);
            cross.setCross(toFarthest, edge);
            hkReal area = cross.lengthSquared3();
            if (area > maxArea) {
                maxArea = area;
                third = i;
            }
        }
        isExtreme[third] = true;
        const hkVector4& thirdPosition = firstPoint[third].m_contact.m_position;
        int fourth = 0;
        hkReal fourthDist = 0.0f;
        for (int i = 0; i < 5; i++) {
            if (isExtreme[i]) {
                continue;
            }
            toThird.setSub4(thirdPosition, firstPoint[i].m_contact.m_position);
            hkReal dist = toThird.lengthSquared3();
            if (dist > fourthDist) {
                fourthDist = dist;
                fourth = i;
            }
        }
        isExtreme[fourth] = true;
        if (isExtreme[4] || !(depth < 0.0f) || !(minDist < 526.0f * depth * depth)) {
            if (!(bool)isExtreme[0]) {
                replaced = 0;
            } else if (!(bool)isExtreme[1]) {
                replaced = 1;
            } else if (!(bool)isExtreme[2]) {
                replaced = 2;
            } else if (!(bool)isExtreme[3]) {
                replaced = 3;
            } else if (!(bool)isExtreme[4]) {
                replaced = 4;
            } else {
                replaced = 0;
            }
        } else {
            hkReal newDistance = firstPoint[4].m_contact.m_normal.w;
            hkReal maxSlope = 0.030461745f;
            replaced = 4;
            for (int i = 0; i < 4; i++) {
                hkReal delta = firstPoint[i].m_contact.m_normal.w - newDistance;
                hkReal slope = delta * delta;
                slope += 1e-9f;
                if (slope > maxSlope * distSquared[i]) {
                    maxSlope = slope / (1e-9f + distSquared[i]);
                    replaced = i;
                }
            }
        }
        if (replaced == 4) {
            return 5;
        }
        hkGskManifoldEntry& entry = manifold.m_points[replaced];
        contactMgr->removeContactPoint(entry.key);
        if (replaced != 0) {
            entry = manifold.m_points[0];
        } else {
            entry = manifold.m_points[1];
        }
        hkGskManifoldUtil::hkGskManifold_garbageCollect(&manifold);
        id = contactMgr->addContactPoint(bodyA, bodyB, input, output, &cache, newPoint->m_contact);
        if (id == 0xFFFF) {
            manifold.m_points[0] = manifold.m_points[3];
            manifold.m_countC--;
            u32* dst = (u32*)&manifold.m_points[manifold.m_countC];
            const u32* src = (const u32*)&manifold.m_points[manifold.m_countC + 1];
            int n = (-1 + manifold.m_countA + manifold.m_countB) >> 1;
            hkGskManifold_copyWords(src, dst, n);
            firstPoint[replaced] = firstPoint[3];
            return 6;
        }
        newPoint->m_contactPointId = id;
        firstPoint[replaced] = *newPoint;
    } else {
        if (createId == 0 || cache.m_dimB == 3) {
            id = contactMgr->addContactPoint(bodyA, bodyB, input, output, &cache, newPoint->m_contact);
            if (id == 0xFFFF) {
                return 5;
            }
        } else {
            id = 0xFFFF;
        }
        newPoint->m_contactPointId = id;
        // The vertex id lists move up over the slot of the new last point.
        const u32* src = (const u32*)&manifold.m_points[manifold.m_countC];
        u32* dst = (u32*)&manifold.m_points[manifold.m_countC + 1];
        int numVertices = manifold.m_countA + manifold.m_countB;
        int n = (numVertices - 1) >> 1;
        src += n;
        dst += n;
        for (int i = n; i >= 0; i--) {
            *dst-- = *src--;
        }
        manifold.m_points[manifold.m_countC] = manifold.m_points[0];
        manifold.m_countC++;
    }
    u16* vertexIds = (u16*)&manifold.m_points[manifold.m_countC];
    manifold.m_points[0].unk0 = cache.m_dimA;
    manifold.m_points[0].unk1 = cache.m_dimB;
    manifold.m_points[0].m_vertexOffsetsWord = 0;
    manifold.m_points[0].key = id;
    hkGskManifoldEntry* const& point = &manifold.m_points[0];
    int shift = 0;
    for (int i = 0; i < cache.m_dimA; i++) {
        u16 vertexId = cache.m_vertices[i];
        int j;
        for (j = 0; j < manifold.m_countA; j++) {
            if (vertexId == vertexIds[j]) {
                break;
            }
        }
        if (j == manifold.m_countA) {
            for (int k = manifold.m_countA + manifold.m_countB; k > j; k--) {
                vertexIds[k] = vertexIds[k - 1];
            }
            shift += 0x10;
            vertexIds[j] = vertexId;
            manifold.m_countA++;
        }
        point->m_vertexOffsets[i] = j << 4;
    }
    if (shift) {
        hkGskManifoldEntry* other = &manifold.m_points[1];
        for (int i = 1; i < manifold.m_countC; i++) {
            for (int j = other->unk0; j < other->unk0 + other->unk1; j++) {
                other->m_vertexOffsets[j] = shift + other->m_vertexOffsets[j];
            }
            other++;
        }
    }
    for (int i = 0; i < cache.m_dimB; i++) {
        u16 vertexId = cache.m_vertices[i + cache.m_dimA];
        int j = manifold.m_countA;
        int end = manifold.m_countA + manifold.m_countB;
        for (; j < end; j++) {
            if (vertexId == vertexIds[j]) {
                break;
            }
        }
        if (j == end) {
            vertexIds[j] = vertexId;
            manifold.m_countB++;
        }
        point->m_vertexOffsets[i + cache.m_dimA] = j << 4;
    }
    return replaced;
}
