// Havok translation unit hkGsk.o (main.dol 0x803183A0-0x8031C8CC).
// Functions in address order:
//   0x803183A0   716  findClosestTriangleBackup
//   0x8031866C  1352  checkTriangleBoundaries
//   0x80318BB4    28  isNegative
//   0x80318BD0     8  setFeatureChange
//   0x80318BD8  1372  findClosestTriangle
//   0x80319134  1940  processEdgeTriangle
//   0x803198C8  1352  getClosestFeature
//   0x80319E10   880  transformPoints
//   0x8031A180  1612  reduceDimension
//   0x8031A7CC   724  process_point_edge
//   0x8031AAA0    36  __as
//   0x8031AAC4   128  hkGskCalcSupportDistSquared
//   0x8031AB44   312  exitAndExportCacheImpl
//   0x8031AC7C   208  convertFeatureToClosestDistance
//   0x8031AD4C    68  setAddMul4
//   0x8031AD90   868  getClosestPoint
//   0x8031B0F4  2312  handlePenetration
//   0x8031B9FC   932  reduceDimensionExtended
//   0x8031BDA0  2860  hkGskRecalcContactInternal

#include <havok/hkMath.h>
#include <havok/hkGsk.h>
#include <havok/hkGskEdgeNormal.h>
#include <havok/hkConvexShape.h>
#include <havok/hkTransform.h>
#include <havok/hkVector4Util.h>
// hkCollideTriangleUtil::getNextModulo3/getPrevModulo3 are inlined in this unit.
#define HK_COLLIDE_TRIANGLE_UTIL_INLINE_MODULO3
#include <havok/hkCollideTriangleUtil.h>

hkReal hkGskCalcSupportDistSquared(const hkVector4& direction, const hkVector4& a, const hkVector4& b);

// Map name findClosestTriangleBackup: for each face of the tetrahedron v[0..3] through v[i] whose two
// neighbour distances are both non-negative, marks (-1) the neighbour on the far side of the point; returns the first
// face whose distance stays positive, or -1.
// TODO: clean up: draft (76%): the target walks the index table with a pointer and an index side by side and keeps
// more induction variables. scale is not used here, but the caller keeps it alive for this call.
int findClosestTriangleBackup(const hkVector4& point, const hkVector4* vertices, hkVector4& distances, hkReal scale) {
    for (int i = 0; i < 3; i++) {
        int b = hkCollideTriangleUtil::getNextModulo3(i);
        int a = hkCollideTriangleUtil::getPrevModulo3(i);
        if (distances(b) >= 0.0f && distances(a) >= 0.0f) {
            hkVector4 eB;
            eB.setSub4(vertices[b], vertices[i]);
            hkVector4 eA;
            eA.setSub4(vertices[a], vertices[i]);
            hkVector4 d;
            d.setSub4(point, vertices[i]);
            hkVector4 e3;
            e3.setSub4(vertices[3], vertices[i]);
            hkSimdReal dB = d.dot3(eB);
            hkSimdReal dA = d.dot3(eA);
            hkSimdReal eeB = e3.dot3(eB);
            hkSimdReal eeA = e3.dot3(eA);
            if (dB * eeA < dA * eeB) {
                distances(a) = -1.0f;
            } else {
                distances(b) = -1.0f;
            }
        }
    }
    if (distances(0) > 0.0f) {
        return 0;
    }
    if (distances(1) > 0.0f) {
        return 1;
    }
    if (distances(2) > 0.0f) {
        return 2;
    }
    return -1;
}

// The signs of the point against the three edges of the triangle
// (vertices 0..2, their partners at 4..6). Returns the edge mask (x: edge 1-2, y: edge 2-0, z: edge 0-1; 14 when the
// point lies inside all three). With flag set the triangle's normal becomes the solver's plane; a point inside but
// below the plane flips the plane and the winding of the triangle (vertices 0 and 1 swap).
// HYPOTHESIS: 0x120 is the separating plane and 0x160 the edge distances.
// TODO: clean up: the raw offsets of the solver state.
int hkGsk::checkTriangleBoundaries(const hkVector4& point, hkVector4* triangle, int flag) {
    hkVector4 e12;
    hkVector4 e20;
    hkVector4 e01;
    hkVector4 normal;
    hkVector4 dots;
    hkVector4 d1;
    hkVector4 d2;
    hkVector4 d0;
    hkVector4 c1;
    hkVector4 c2;
    hkVector4 c0;
    e12.setSub4(triangle[2], triangle[1]);
    e20.setSub4(triangle[0], triangle[2]);
    e01.setSub4(triangle[1], triangle[0]);
    normal.setCross(e12, e20);
    d1.setSub4(point, triangle[1]);
    d2.setSub4(point, triangle[2]);
    d0.setSub4(point, triangle[0]);
    c1.setCross(d1, e12);
    c2.setCross(d2, e20);
    // MATCH-ONLY: the two unused masks end the scheduling pieces where the image does.
    int unusedMask1 = c1.compareLessThanZero4();
    int unusedMask2 = c2.compareLessThanZero4();
    c0.setCross(d0, e01);
    hkSimdReal dot1 = c1.dot3(normal);
    hkSimdReal dot2 = c2.dot3(normal);
    hkSimdReal dot0 = c0.dot3(normal);
    dots.set(dot1, dot2, dot0, 0.0f);
    vectorAt(0x160) = dots;
    int mask = dots.compareLessThanZero4() & 0xe;
    if (flag) {
        vectorAt(0x120) = normal;
        if (mask == 14) {
            hkVector4 diff;
            diff.setSub4(m_verticesA[0], unkA0[0]);
            if (hkMath::isNegative(normal.dot3(diff))) {
                vectorAt(0x120).setNeg4(normal);
                hkVector4 t0 = triangle[0];
                triangle[0] = triangle[1];
                triangle[1] = t0;
                hkVector4 t4 = triangle[4];
                triangle[4] = triangle[5];
                triangle[5] = t4;
                hkReal d = vectorAt(0x160).x;
                vectorAt(0x160).x = vectorAt(0x160).y;
                vectorAt(0x160).y = d;
                unk14 = 1;
            }
        }
    }
    return mask;
}

void hkGsk::setFeatureChange(int value) {
    unk14 = value;
}

// out = a x b, w = 0, stored by index. HYPOTHESIS: one use (findClosestTriangle).
static inline void setCrossStoredByIndex(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    hkReal nx = a(1) * b(2) - a(2) * b(1);
    hkReal ny = a(2) * b(0) - a(0) * b(2);
    hkReal nz = a(0) * b(1) - a(1) * b(0);
    out(0) = nx;
    out(1) = ny;
    out(2) = nz;
    out(3) = 0.0f;
}

// Map name findClosestTriangle: the point against the three faces of the tetrahedron v[0..3] through
// v[3] (face i is opposite v[i]). Each face gets its signed squared distance ratio; the faces are sorted and the
// largest one wins when it clearly beats the next (index of the face), -1 when the point is inside all faces,
// otherwise findClosestTriangleBackup picks the face. HYPOTHESIS: scale only weights the point offset.
// TODO: clean up: the sorted index does not follow the swaps (as in the target).
int findClosestTriangle(const hkVector4& point, const hkVector4* vertices, hkReal scale) {
    hkVector4 normals[3];
    hkVector4 e12;
    hkVector4 e20;
    hkVector4 e01;
    hkVector4 e03;
    hkVector4 e13;
    hkVector4 e23;
    hkVector4 d;
    hkVector4 dists;
    hkVector4 absDists;
    hkVector4 sq;
    hkReal ratio[3];
    e12.setSub4(vertices[2], vertices[1]);
    e20.setSub4(vertices[0], vertices[2]);
    e01.setSub4(vertices[1], vertices[0]);
    e03.setSub4(vertices[3], vertices[0]);
    e13.setSub4(vertices[3], vertices[1]);
    e23.setSub4(vertices[3], vertices[2]);
    setCrossStoredByIndex(normals[0], e12, e13);
    setCrossStoredByIndex(normals[1], e20, e23);
    setCrossStoredByIndex(normals[2], e01, e03);
    d.setSub4(point, vertices[3]);
    d.mul4(scale);
    // Project the scaled offset onto all three face normals.
    dists.x = d.x * normals[0].x + d.y * normals[0].y + d.z * normals[0].z;
    dists.y = d.x * normals[1].x + d.y * normals[1].y + d.z * normals[1].z;
    dists.z = d.x * normals[2].x + d.y * normals[2].y + d.z * normals[2].z;
    dists.w = 0.0f;
    absDists.set(fabs(dists.x), fabs(dists.y), fabs(dists.z), fabs(dists.w));
    sq.setMul4(dists, absDists);
    for (int i = 0; i < 3; i++) {
        hkReal len = normals[i].lengthSquared3();
        if (len != 0.0f) {
            ratio[i] = sq(i) / len;
        } else {
            ratio[i] = 3.40282e38f;
        }
    }
    int idx = 1;
    if (ratio[0] > ratio[1]) {
        hkReal t = ratio[0];
        ratio[0] = ratio[1];
        ratio[1] = t;
        idx = 0;
    }
    if (ratio[1] > ratio[2]) {
        hkReal t = ratio[1];
        ratio[1] = ratio[2];
        ratio[2] = t;
        if (ratio[0] > ratio[1]) {
            t = ratio[0];
            ratio[0] = ratio[1];
            ratio[1] = t;
        }
    } else {
        idx = 2;
    }
    if (ratio[2] < 1.0000001e-6f) {
        return -1;
    }
    if (ratio[2] > 1.1f * ratio[1]) {
        return idx;
    }
    hkVector4 copy = dists;
    return findClosestTriangleBackup(point, vertices, copy, scale);
}

// The plane of the closest feature (0x120) and the penetration side flag (0x170: 8 or -8 when one body may not grow
// its simplex). HYPOTHESIS: the meanings. TODO: clean up: raw offsets (an accessor would be called out of line here).
#define HKGSK_PLANE (*(hkVector4*)unk120)
#define HKGSK_SIDE (*(int*)(unk120 + 0x50))

// The simplex is an edge of one body (edge[0..1], partners at 4..5) and
// a triangle of the other (triangle[0..2], partners at 4..6). Returns 1 when the edge pierces the triangle (the
// bodies overlap), 0 when the edge shrinks to a vertex (dimEdge drops; sign goes to the side flag at 0x170 in the
// second form), 2 when the triangle shrinks to the edge closest to the edge (dimTriangle drops). flag selects the
// form: with it the triangle's own normal decides, without it the solver's plane (0x120) and the edge distances
// that checkTriangleBoundaries left at 0x160.
// TODO: clean up: the raw solver offsets.
// TODO: clean up: local swap helper (its temporaries take the lowest stack slots, as in the target).
static inline void hkGsk_swapVector(hkVector4& a, hkVector4& b) {
    hkVector4 t = a;
    a = b;
    b = t;
}

int hkGsk::processEdgeTriangle(hkVector4* edge, hkVector4* triangle, int* dimEdge, int* dimTriangle, const hkBool& flag,
                               int sign) {
    int dummy __attribute__((aligned(16))) = 0; // TODO: clean up (match-only: keeps the hkBool test materialised)
    if (flag) {
        hkVector4 e1;
        e1.setSub4(triangle[1], triangle[2]);
        hkVector4 e0;
        e0.setSub4(triangle[0], triangle[2]);
        hkVector4 normal;
        normal.setCross(e1, e0);
        hkVector4 dA;
        dA.setSub4(edge[0], triangle[0]);
        hkVector4 dB;
        dB.setSub4(edge[1], triangle[0]);
        hkReal distA = normal.dot3(dA);
        hkReal distB = normal.dot3(dB);
        int sideA = (distA < 0.0f) ? 8 : 0;
        int sideB = (distB < 0.0f) ? 8 : 0;
        hkVector4 p;
        hkVector4 dir;
        if (sideA == sideB) {
            goto sameSide;
        }
        {
            hkReal t = distA / (distA - distB);
            hkVector4* pp = &p;
            pp->setInterpolate4(edge[0], edge[1], t);
            if (checkTriangleBoundaries(*pp, triangle, 0) == 14) {
                return 1;
            }
        }
    lineSeg:
        dir.setSub4(edge[1], edge[0]);
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r1;
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r0;
        hkCollideTriangleUtil::closestLineSegLineSeg(edge[0], dir, triangle[2], e1, r1);
        hkCollideTriangleUtil::closestLineSegLineSeg(edge[0], dir, triangle[2], e0, r0);
        int k = r1.m_distanceSquared > r0.m_distanceSquared;
        triangle[k] = triangle[2];
        triangle[k + 4] = triangle[6];
        (*dimTriangle)--;
        return 2;
    sameSide:
        // TODO: clean up: the goto layout is match-only.
        hkReal absB = (hkReal)fabs(distB);
        hkReal absA = (hkReal)fabs(distA);
        if (absA > absB) {
            hkGsk_swapVector(edge[0], edge[1]);
            hkGsk_swapVector(edge[4], edge[5]);
        }
        if (checkTriangleBoundaries(*edge, triangle, 8) != 14) {
            goto lineSeg;
        }
        (*dimEdge)--;
        return 0;
    }

    hkVector4 oldDots;
    hkVector4 d1;
    hkVector4 d0;
    oldDots = vectorAt(0x160);
    d1.setSub4(edge[1], triangle[0]);
    hkReal dist1 = vectorAt(0x120).dot3(d1);
    d0.setSub4(edge[0], triangle[0]);
    hkReal dist0 = vectorAt(0x120).dot3(d0);
    if (((dist0 * dist1) < 0.0f ? 8 : 0) != 0) {
        hkReal t = dist0 / (dist0 - dist1);
        hkVector4 p;
        hkVector4* pp = &p;
        pp->setInterpolate4(edge[0], edge[1], t);
        if (checkTriangleBoundaries(*pp, triangle, 0) == 14) {
            return 1;
        }
    }
    int mask = checkTriangleBoundaries(edge[1], triangle, 0);
    if (mask == 14) {
        (*dimEdge)--;
        edge[0] = edge[1];
        edge[4] = edge[5];
        *(int*)(unk120 + 0x50) = sign;
        return 0;
    }
    const hkVector4& dots = vectorAt(0x160);
    if (mask == 6) {
        goto drop0;
    } else if (mask == 10) {
        goto drop1;
    } else if (mask == 12) {
        goto keep;
    } else if (mask == 8) {
        hkReal u = dots.y - oldDots.y;
        hkReal v = dots.z - oldDots.z;
        if (!(u * oldDots.z > v * oldDots.y)) {
            goto drop1;
        }
        goto keep;
    } else if (mask == 4) {
        hkReal u = dots.z - oldDots.z;
        hkReal v = dots.x - oldDots.x;
        if (!(u * oldDots.x > v * oldDots.z)) {
            goto keep;
        }
        goto drop0;
    } else if (mask == 2) {
        hkReal u = dots.x - oldDots.x;
        hkReal v = dots.y - oldDots.y;
        if (u * oldDots.y > v * oldDots.x) {
            goto drop1;
        }
    }
drop0:
    (*dimTriangle)--;
    triangle[0] = triangle[2];
    triangle[4] = triangle[6];
    return 2;
drop1:
    (*dimTriangle)--;
    triangle[1] = triangle[2];
    triangle[5] = triangle[6];
    return 2;
keep:
    (*dimTriangle)--;
    return 2;
}

#pragma push
#pragma dont_inline on
// GJK iteration. B's simplex goes into A's frame, then each round reduces the simplex to the closest feature and grows it by the support vertex of A (odd rounds first) or B along the
// plane, until neither support vertex gets closer than eps * |plane|^2 (eps doubles every round). Exports the
// normalized plane with the distance in w. Returns 4 when the simplex degenerates and the solver may not handle
// penetration (flag at 0x10), 0 otherwise.
int hkGsk::getClosestFeature(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                             hkVector4& separatingNormal) {
    hkVector4Util::transformPoints(aTb, m_verticesB, m_dimB, unkA0);
    hkReal eps = 1e-10f;
    int iter = 0;
    for (;;) {
        eps *= 2.0f;
        int oldDim = m_dimA + m_dimB;
        iter++;
        int result = reduceDimension();
        hkReal len2 = HKGSK_PLANE.lengthSquared3();
        unk14 |= (m_dimA + m_dimB) - oldDim;
        hkVector4 diff;
        diff.setSub4(m_verticesA[0], unkA0[0]);
        hkReal dist = diff.dot3(HKGSK_PLANE);
        hkReal limit;
        if (result != 0 || dist * (hkMath::fabs)(dist) <= (limit = eps * len2) || len2 < eps) {
            if (!(bool)*(const hkBool*)&unk10) {
                handlePenetration(shapeA, shapeB, aTb);
                break;
            }
            if (m_dimA + m_dimB > 4) {
                if (m_dimA > m_dimB) {
                    m_dimA = 3;
                    m_dimB = 1;
                } else {
                    m_dimA = 1;
                    m_dimB = 3;
                }
            }
            return 4;
        }
        result = iter & 1;
        if (result && m_dimA != unk8 && HKGSK_SIDE != 8) {
            hkVector4 dir;
            dir.setNeg4(HKGSK_PLANE);
            shapeA->getSupportingVertex(dir, m_verticesA[m_dimA]);
            if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[0]) > limit) {
                switch (m_dimA) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[2]) < limit) {
                        goto searchB;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[1]) < limit) {
                        goto searchB;
                    }
                }
                m_dimA++;
                setFeatureChange(1);
                continue;
            }
        }
    searchB:
        if (m_dimB != unkC && HKGSK_SIDE != -8) {
            hkVector4 dir;
            dir._setRotatedInverseDir(aTb.getRotation(), HKGSK_PLANE);
            shapeB->getSupportingVertex(dir, m_verticesB[m_dimB]);
            if (hkGskCalcSupportDistSquared(dir, m_verticesB[m_dimB], m_verticesB[0]) > limit) {
                switch (m_dimB) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesB[m_dimB], m_verticesB[2]) < limit) {
                        goto searchA;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesB[m_dimB], m_verticesB[1]) < limit) {
                        goto searchA;
                    }
                }
                unkA0[m_dimB]._setTransformedPos(aTb, m_verticesB[m_dimB]);
                m_dimB++;
                setFeatureChange(1);
                continue;
            }
        }
    searchA:
        if (result) {
            break;
        }
        if (m_dimA != unk8 && HKGSK_SIDE != 8) {
            hkVector4 dir;
            dir.setNeg4(HKGSK_PLANE);
            shapeA->getSupportingVertex(dir, m_verticesA[m_dimA]);
            if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[0]) > limit) {
                switch (m_dimA) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[2]) < limit) {
                        break;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, m_verticesA[m_dimA], m_verticesA[1]) < limit) {
                        break;
                    }
                default:
                    m_dimA++;
                    setFeatureChange(1);
                    continue;
                }
            }
        }
        break;
    }
    hkVector4 d;
    d.setSub4(m_verticesA[0], unkA0[0]);
    HKGSK_PLANE.normalize3();
    separatingNormal = HKGSK_PLANE;
    hkReal dist = d.dot3(HKGSK_PLANE);
    separatingNormal(3) = dist;
    HKGSK_PLANE(3) = dist;
    return 0;
}
#pragma pop

// BYTES: The out-of-line copy follows reduceDimension, before the hkCdVertex assignment operator.
// Map name process_point_edge: the simplex is an edge v[0]-v[1] and the new point lies past one of
// its ends or beside it. Beside it the search direction becomes the edge's normal towards the point (sign picks
// the side convention); past an end the edge drops that vertex and the direction is the point minus the kept one.
// HYPOTHESIS: the parameter names; 8 is the sign value the callers pass (the vector comparison mask bit).
// BYTES: point is not const (the target reloads it after every store to direction).
// TODO: clean up: the int sign flags.
inline void process_point_edge(hkVector4& point, hkVector4* vertices, int* dimension, hkVector4& direction,
                                   int sign) {
    hkVector4 edge;
    edge.setSub4(vertices[1], vertices[0]);
    hkVector4 d1;
    d1.setSub4(vertices[1], point);
    hkVector4 d0;
    d0.setSub4(vertices[0], point);
    hkSimdReal dot1 = d1.dot3(edge);
    hkSimdReal dot0 = d0.dot3(edge);
    int side1 = hkMath::isNegative(dot1);
    int side0 = hkMath::isNegative(dot0);
    if (side1 != side0) {
        hkVector4 normal;
        normal.setCross(d1, d0);
        if (sign == 8) {
            direction.setCross(edge, normal);
        } else {
            direction.setCross(normal, edge);
        }
    } else {
        if (side1 != 0) {
            vertices[0] = vertices[1];
            vertices[4] = vertices[5];
        }
        (*dimension)--;
        if (sign == 8) {
            direction.setSub4(point, vertices[0]);
        } else {
            direction.setSub4(vertices[0], point);
        }
    }
}

#pragma push
#pragma dont_inline on
// Signed edge of the checkTriangleBoundaries mask (negative: a vertex region, -8 + vertex).
extern "C" const s8 lbl_80414558[16];

// Reduces the simplex pair (A's dimA vertices at 0x20 with B's in A's frame at
// 0xA0) to the closest feature pair and sets the plane (0x120) towards it. Each simplex shape (dimA, dimB) has its
// case; the cases that drop vertices go on with the smaller shape. Returns 1 when the shape is not handled (or the
// origin is inside), 0 otherwise (0x174 keeps dimB).
// TODO: clean up: the plane and the side flag are raw offsets.
int hkGsk::reduceDimension() {
    HKGSK_SIDE = 0;
    for (;;) {
        switch ((m_dimA << 3) | m_dimB) {
        case 9:
            HKGSK_PLANE.setSub4(m_verticesA[0], unkA0[0]);
            goto done;
        case 10:
        case10:
            process_point_edge(m_verticesA[0], unkA0, &m_dimB, HKGSK_PLANE, 8);
            goto done;
        case 17:
        case17:
            process_point_edge(unkA0[0], m_verticesA, &m_dimA, HKGSK_PLANE, -8);
            goto done;
        case 11:
        case11: {
            int mask = checkTriangleBoundaries(m_verticesA[0], unkA0, 8);
            if (mask == 14) {
                goto done;
            }
            int e = lbl_80414558[mask];
            if (e < 0) {
                e += 8;
                if (e > 3) {
                    e = 1;
                }
                m_dimB--;
                unkA0[e] = unkA0[2];
                m_verticesB[e] = m_verticesB[2];
                goto case10;
            }
            int a = lbl_805A47DC[e];
            int b = lbl_805A47DC[e + 2];
            hkVector4 d0;
            d0.setSub4(m_verticesA[0], unkA0[e]);
            hkVector4 d1;
            d1.setSub4(unkA0[a], unkA0[e]);
            hkVector4 d2;
            d2.setSub4(unkA0[b], unkA0[e]);
            if (hkMath::isNegative(d0.dot3(d1))) {
                m_dimB = 2;
                unkA0[a] = unkA0[2];
                m_verticesB[a] = m_verticesB[2];
            } else {
                m_dimB = 2;
                unkA0[b] = unkA0[2];
                m_verticesB[b] = m_verticesB[2];
                continue;
            }
            if (hkMath::isNegative(d0.dot3(d2))) {
                if (b == m_dimB) {
                    b = a;
                }
                m_dimB--;
                unkA0[b] = unkA0[m_dimB];
                m_verticesB[b] = m_verticesB[m_dimB];
            }
            continue;
        }
        case 25:
        case25: {
            int mask = checkTriangleBoundaries(unkA0[0], m_verticesA, -8);
            if (mask == 14) {
                goto done;
            }
            int e = lbl_80414558[mask];
            if (e < 0) {
                e += 8;
                if (e > 3) {
                    e = 1;
                }
                m_dimA--;
                m_verticesA[e] = m_verticesA[2];
                goto case17;
            }
            int a = lbl_805A47DC[e];
            int b = lbl_805A47DC[e + 2];
            hkVector4 d0;
            d0.setSub4(unkA0[0], m_verticesA[e]);
            hkVector4 d1;
            d1.setSub4(m_verticesA[a], m_verticesA[e]);
            hkVector4 d2;
            d2.setSub4(m_verticesA[b], m_verticesA[e]);
            if (hkMath::isNegative(d0.dot3(d1))) {
                m_dimA = 2;
                m_verticesA[a] = m_verticesA[2];
            } else {
                m_dimA = 2;
                m_verticesA[b] = m_verticesA[2];
                continue;
            }
            if (hkMath::isNegative(d0.dot3(d2))) {
                if (b == m_dimA) {
                    b = a;
                }
                m_dimA--;
                m_verticesA[b] = m_verticesA[m_dimA];
            }
            continue;
        }
        case 19: {
            int result = processEdgeTriangle(m_verticesA, unkA0, &m_dimA, &m_dimB,
                                     hkBool(*(int*)(unk120 + 0x54) == 2), 8);
            switch (result) {
            case 1:
                goto fail;
            case 2:
                goto case18;
            case 0:
            default:
                goto done;
            }
        }
        case 26: {
            int result = processEdgeTriangle(unkA0, m_verticesA, &m_dimB, &m_dimA,
                                     hkBool(*(int*)(unk120 + 0x54) == 2), -8);
            switch (result) {
            case 1:
                goto fail;
            case 2:
                break;
            case 0:
            default:
                goto done;
            }
        }
        case 18:
        case18: {
            hkVector4 edgeA;
            edgeA.setSub4(m_verticesA[1], m_verticesA[0]);
            hkVector4 edgeB;
            edgeB.setSub4(unkA0[1], unkA0[0]);
            int result = hkCollideTriangleUtil::closestLineSegLineSeg(
                m_verticesA[0], edgeA, unkA0[0], edgeB,
                *(hkCollideTriangleUtil::ClosestLineSegLineSegResult*)(unk120 + 0x10));
            if (result == 0) {
                HKGSK_PLANE.setCross(edgeA, edgeB);
                hkVector4 d;
                d.setSub4(m_verticesA[0], unkA0[0]);
                if (hkMath::isNegative(HKGSK_PLANE.dot3(d))) {
                    HKGSK_PLANE.setNeg4(HKGSK_PLANE);
                }
                goto done;
            }
            if (result & 1) {
                m_verticesA[0] = m_verticesA[1];
                m_dimA = 1;
            } else if (result & 2) {
                m_dimA = 1;
            }
            if (result & 4) {
                unkA0[0] = unkA0[1];
                m_verticesB[0] = m_verticesB[1];
                m_dimB = 1;
            } else if (result & 8) {
                m_dimB = 1;
            }
            continue;
        }
        case 12: {
            int i = findClosestTriangle(m_verticesA[0], unkA0, 1.0f);
            if (i < 0) {
                goto fail;
            }
            m_dimB--;
            unkA0[i] = unkA0[3];
            m_verticesB[i] = m_verticesB[3];
            goto case11;
        }
        case 33: {
            int i = findClosestTriangle(unkA0[0], m_verticesA, -1.0f);
            if (i < 0) {
                goto fail;
            }
            m_dimA--;
            m_verticesA[i] = m_verticesA[3];
            goto case25;
        }
        case 0:
        default:
            goto fail;
        }
    }
fail:
    return 1;
done:
    *(int*)(unk120 + 0x54) = m_dimB;
    return 0;
}
#pragma pop

// Signed squared distance of the support point difference a - b along the direction.
hkReal hkGskCalcSupportDistSquared(const hkVector4& direction, const hkVector4& a, const hkVector4& b) {
    hkVector4 diff;
    diff.setSub4(a, b);
    hkReal dist = diff.dot3(direction);
    hkReal absDist = (hkReal)__fabs(dist);
    return dist * absDist;
}

// The vertex id a simplex vertex keeps in its w word.
static inline u16 hkGsk_vertexId(const hkVector4& v) {
    return (u16)*(const int*)&v.w;
}

// Writes the simplex back to the cache: the dimensions, then each body's vertex ids sorted in descending order
// (B's after A's). The three-element sort swaps the last two back when exactly one swap happened, which keeps the
// winding of a triangle.
// BYTES: the parameter is __restrict (the loads of the simplex move above the stores to the cache).
// TODO: clean up: the cache comes in as void* (the symbol name); its type is hkGskCache.
void hkGsk::exitAndExportCacheImpl(void* __restrict arg) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    hkGskCache& cache = *(hkGskCache*)arg;
    int dimB = m_dimB;
    int dimA = m_dimA;
    cache.m_dimA = dimA;
    cache.m_dimB = dimB;
    {
        const hkVector4* v = verticesA();
        u16 v0 = hkGsk_vertexId(v[0]);
        if (dimA >= 2) {
            int swaps = 0;
            u16 v1 = hkGsk_vertexId(v[1]);
            if (v1 > v0) {
                u16 t = v1;
                v1 = v0;
                v0 = t;
                swaps = 1;
            }
            if (dimA > 2) {
                u16 v2 = hkGsk_vertexId(v[2]);
                if (v2 > v0) {
                    u16 t = v2;
                    v2 = v0;
                    v0 = t;
                    swaps++;
                }
                if (swaps == 1) {
                    u16 t = v2;
                    v2 = v1;
                    v1 = t;
                }
                cache.m_vertices[2] = v2;
            }
            cache.m_vertices[1] = v1;
        }
        cache.m_vertices[0] = v0;
    }
    {
        int dimB = m_dimB;
        const hkVector4* v = verticesB();
        u16 v0 = hkGsk_vertexId(v[0]);
        if (dimB >= 2) {
            int swaps = 0;
            u16 v1 = hkGsk_vertexId(v[1]);
            if (v1 > v0) {
                u16 t = v1;
                v1 = v0;
                v0 = t;
                swaps = 1;
            }
            if (dimB > 2) {
                u16 v2 = hkGsk_vertexId(v[2]);
                if (v2 > v0) {
                    u16 t = v2;
                    v2 = v0;
                    v0 = t;
                    swaps++;
                }
                if (swaps == 1) {
                    u16 t = v2;
                    v2 = v1;
                    v1 = t;
                }
                cache.m_vertices[m_dimA + 2] = v2;
            }
            cache.m_vertices[m_dimA + 1] = v1;
        }
        cache.m_vertices[m_dimA] = v0;
    }
}

// The plane gives the normal and the distance (its w). The point: the single vertex of A, the single vertex of B
// moved along the plane by the distance, or the point kept at 0x130 (weights 1, 0 and 0.5).
void hkGsk::convertFeatureToClosestDistance(const hkVector4& plane, hkGskClosestDistance& out) const {
    out.m_distance = plane.w;
    out.m_normal = plane;
    if (m_dimA == 1) {
        out.m_position = vectorAt(0x20);
        out.m_weight = 1.0f;
    } else if (m_dimB == 1) {
        out.m_position.setAddMul4(vectorAt(0xA0), plane, plane.w);
        out.m_weight = 0.0f;
    } else {
        out.m_position = vectorAt(0x130);
        out.m_weight = 0.5f;
    }
}

// TODO: clean up, give variables real names
namespace jj_8031AD4C {
#pragma fp_contract on

extern "C" void setAddMul4__9hkVector4FRC9hkVector4RC9hkVector4f(float* dest, const float* src1, const float* src2, float scale) {
    dest[0] = src1[0] + scale * src2[0];
    dest[1] = src1[1] + scale * src2[1];
    dest[2] = src1[2] + scale * src2[2];
    dest[3] = src1[3] + scale * src2[3];
}
}

// TODO: clean up, give variables real names
hkResult hkGsk::getClosestPoint(const hkGskClosestPointInput& input, hkGskCache& cache, hkVector4& normal,
                                hkVector4& pointOnA) {
    hkVector4 separation;
    hkVector4 point;
    hkGsk gsk;
    const hkConvexShape* shapeB = input.m_shapeB;
    const hkConvexShape* shapeA = input.m_shapeA;
    // hkGsk::init (its out-of-line copy is in hkContinuousGsk.o).
    gsk.m_dimA = cache.m_dimA;
    gsk.m_dimB = cache.m_dimB;
    gsk.unk8 = cache.unkA;
    gsk.unkC = cache.unkB;
    gsk.unk14 = 0;
    shapeA->convertVertexIdsToVertices(&cache.m_vertices[0], gsk.m_dimA, gsk.verticesA());
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.verticesB());
    gsk.getClosestFeature(input.m_shapeA, input.m_shapeB, *input.m_aTb, separation);
    if (gsk.unk14) {
        gsk.exitAndExportCacheImpl(&cache);
    }
    // MATCH-ONLY: the comma forms read the two shapes like inlined getters (register order).
    const hkConvexShape* const a = (0, input.m_shapeA);
    const hkConvexShape* const b = (0, input.m_shapeB);
    const hkRotation& r = input.m_transformA->getRotation();
    hkReal radiusA = a->m_radius;
    hkReal x = separation.x;
    hkReal y = separation.y;
    hkReal z = separation.z;
    hkReal radiusB = b->m_radius;
    hkReal dist = separation.w - radiusA - radiusB;
    normal.x = z * r.m_col2.x + (x * r.m_col0.x + y * r.m_col1.x);
    normal.y = z * r.m_col2.y + (x * r.m_col0.y + y * r.m_col1.y);
    normal.z = z * r.m_col2.z + (x * r.m_col0.z + y * r.m_col1.z);
    normal.w = dist;
    if (dist < input.m_tolerance) {
        // The closest point on A's surface in A's space, then in world space.
        if (gsk.m_dimA == 1) {
            point.setAddMul4(gsk.m_verticesA[0], separation, input.m_shapeB->m_radius - separation.w);
        } else if (gsk.m_dimB == 1) {
            point.setAddMul4(gsk.unkA0[0], separation, input.m_shapeB->m_radius);
        } else {
            point.setAddMul4(gsk.vectorAt(0x130), separation, input.m_shapeB->m_radius - separation.w);
        }
        const hkTransform& t = *input.m_transformA;
        hkReal pz = point.z;
        hkReal py = point.y;
        hkReal px = point.x;
        pointOnA.x = t.m_translation.x + (pz * t.m_rotation.m_col2.x + (px * t.m_rotation.m_col0.x + py * t.m_rotation.m_col1.x));
        pointOnA.y = t.m_translation.y + (pz * t.m_rotation.m_col2.y + (px * t.m_rotation.m_col0.y + py * t.m_rotation.m_col1.y));
        pointOnA.z = t.m_translation.z + (pz * t.m_rotation.m_col2.z + (px * t.m_rotation.m_col0.z + py * t.m_rotation.m_col1.z));
        pointOnA.w = 0.0f;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// The simplex is padded to a tetrahedron (repeating vertices, or 3 points
// when one side is a triangle and the other a vertex), the penetration depth search runs on it, and the simplex the
// search leaves (vertex ids in w; equal ids are folded) becomes the new closest feature. HYPOTHESIS: the name.
// TODO: clean up: raw w ids.
extern "C" int fn_8031EB28(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                           hkVector4* verticesA, hkVector4* verticesB, hkVector4* points, hkReal epsilon,
                           int* numPoints, void* out);
// MATCH-ONLY: the comma form reads the id like the inlined getter of the original vertex class.
#define HKGSK_ID(v) (0, *(const int*)&(v).w)

void hkGsk::handlePenetration(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb) {
    int dummy __attribute__((aligned(16))) = 0; // TODO: clean up (match-only: copy propagation off)
    int numPoints = 4;
    if (m_dimB >= 3) {
        if (m_dimB > 3) {
            m_verticesA[3] = m_verticesA[0];
        } else if (m_dimA > 1) {
            m_verticesA[3] = m_verticesA[1];
            m_verticesB[3] = m_verticesB[0];
            unkA0[3] = unkA0[0];
        } else {
            numPoints = 3;
        }
        m_verticesA[1] = m_verticesA[0];
        m_verticesA[2] = m_verticesA[0];
    } else if (m_dimA >= 3) {
        if (m_dimA > 3) {
            m_verticesB[3] = m_verticesB[0];
            unkA0[3] = unkA0[0];
        } else if (m_dimB > 1) {
            m_verticesA[3] = m_verticesA[0];
            m_verticesB[3] = m_verticesB[1];
            unkA0[3] = unkA0[1];
        } else {
            numPoints = 3;
        }
        m_verticesB[1] = m_verticesB[0];
        unkA0[1] = unkA0[0];
        m_verticesB[2] = m_verticesB[0];
        unkA0[2] = unkA0[0];
    } else {
        numPoints = 1;
    }

    hkVector4 points[4];
    for (int i = 0; i < numPoints; i++) {
        points[i].setSub4(m_verticesA[i], unkA0[i]);
    }
    hkGskClosestDistance out;
    fn_8031EB28(shapeA, shapeB, aTb, m_verticesA, m_verticesB, points, 1e-4f, &numPoints, &out);

    if (numPoints == 1) {
        m_dimB = 1;
        m_dimA = 1;
    } else {
        m_dimB = 3;
        m_dimA = 3;
        if (HKGSK_ID(m_verticesA[1]) == HKGSK_ID(m_verticesA[2])) {
            m_dimA = 2;
        } else if (HKGSK_ID(m_verticesA[0]) == HKGSK_ID(m_verticesA[2])) {
            m_dimA = 2;
        }
        if (m_dimA >= 2 && HKGSK_ID(m_verticesA[0]) == HKGSK_ID(m_verticesA[1])) {
            m_dimA--;
            m_verticesA[0] = m_verticesA[m_dimA];
        }
        if (HKGSK_ID(m_verticesB[1]) == HKGSK_ID(m_verticesB[2])) {
            m_dimB--;
        } else if (HKGSK_ID(m_verticesB[0]) == HKGSK_ID(m_verticesB[2])) {
            m_dimB--;
        }
        if (m_dimB >= 2 && HKGSK_ID(m_verticesB[0]) == HKGSK_ID(m_verticesB[1])) {
            m_dimB--;
            m_verticesB[0] = m_verticesB[m_dimB];
        }
        hkTransform t;
        hkVector4 dirA;
        hkVector4 dirB;
        // The columns go through locals before they reach the copy (their stack slots prove it).
        hkVector4 col0 = aTb.m_rotation.m_col0;
        hkVector4 col1 = aTb.m_rotation.m_col1;
        hkVector4 col2 = aTb.m_rotation.m_col2;
        hkVector4 translation = aTb.m_translation;
        t.m_rotation.m_col0 = col0;
        t.m_rotation.m_col1 = col1;
        t.m_rotation.m_col2 = col2;
        t.m_translation = translation;
        int nB = m_dimB;
        for (int i = 0; i < nB; i++) {
            unkA0[i]._setTransformedPos(t, m_verticesB[i]);
        }
        if (m_dimA + m_dimB > 4) {
            reduceDimensionExtended();
        }
        if (m_dimA == 2 && m_dimB == 2) {
            dirA.setSub4(m_verticesA[1], m_verticesA[0]);
            dirB.setSub4(unkA0[1], unkA0[0]);
            hkCollideTriangleUtil::closestLineSegLineSeg(
                m_verticesA[0], dirA, unkA0[0], dirB,
                *(hkCollideTriangleUtil::ClosestLineSegLineSegResult*)(unk120 + 0x10));
        }
    }
    HKGSK_PLANE = out.m_normal;
    unk14 = 1;
}
#undef HKGSK_ID

// A vertex of one body inside the other's triangle becomes the whole simplex of that body; otherwise the closest
// pair of edges is kept (the vertex of each triangle not on that edge is dropped).
// BYTES: the best distance is an hkSimdReal (copy propagation off: the loops keep the index and its byte offset
// side by side instead of folding the base into pointer induction variables).
void hkGsk::reduceDimensionExtended() {
    if (m_dimB == 3) {
        for (int i = 0; i < m_dimA; i++) {
            if (checkTriangleBoundaries(m_verticesA[i], unkA0, 0) == 14) {
                m_verticesA[0] = m_verticesA[i];
                m_dimA = 1;
                return;
            }
        }
    }
    if (m_dimA == 3) {
        for (int i = 0; i < m_dimB; i++) {
            if (checkTriangleBoundaries(unkA0[i], m_verticesA, 0) == 14) {
                m_verticesB[0] = m_verticesB[i];
                unkA0[0] = unkA0[i];
                m_dimB = 1;
                return;
            }
        }
    }
    int numA = (m_dimA == 3) ? 3 : 1;
    int numB = (m_dimB == 3) ? 3 : 1;
    hkSimdReal best = 3.40282e38f;
    int bestA = 0;
    int bestB = 0;
    for (int i = 0; i < numA; i++) {
        for (int j = 0; j < numB; j++) {
            hkVector4 edgeA;
            edgeA.setSub4(m_verticesA[hkCollideTriangleUtil::getNextModulo3(i)], m_verticesA[i]);
            hkVector4 edgeB;
            edgeB.setSub4(unkA0[hkCollideTriangleUtil::getNextModulo3(j)], unkA0[j]);
            hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
            hkCollideTriangleUtil::closestLineSegLineSeg(m_verticesA[i], edgeA, unkA0[j], edgeB, result);
            if (result.m_distanceSquared < best) {
                best = result.m_distanceSquared;
                bestA = i;
                bestB = j;
            }
        }
    }
    if (numA == 3) {
        m_dimA--;
        m_verticesA[hkCollideTriangleUtil::getPrevModulo3(bestA)] = m_verticesA[m_dimA];
    }
    if (numB == 3) {
        m_dimB--;
        int k = hkCollideTriangleUtil::getPrevModulo3(bestB);
        m_verticesB[k] = m_verticesB[m_dimB];
        unkA0[k] = unkA0[m_dimB];
    }
}

// The reciprocal square root with the estimate held as a double (frsqrte and frsp in separate registers), as in
// hkGskCache.cpp.
static inline hkReal hkGsk_sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// x + y + z. BYTES: the sum comes back from an inline call. HYPOTHESIS: the name.
static inline hkReal hkGsk_horizontalAdd3(const hkVector4& v) {
    return v.x + v.y + v.z;
}

// Map name hkGskRecalcContactInternal: the contact (position on A's side and the normal with the
// distance in w) of the closest feature pair, keyed like reduceDimension by (dimA << 3) | dimB. A vertex pair takes
// the plane when the pair is nearly along it; edge pairs use the cross product of the edges unless they are nearly
// parallel; a triangle uses its own normal, turned to the plane's side. HYPOTHESIS: the parameter names.
void hkGskRecalcContactInternal(hkVector4* verticesA, hkVector4* verticesB, int dimA, int dimB,
                            const hkVector4& plane, hkVector4& position, hkVector4& normal) {
    // TODO: clean up: one declaration block for all cases (the image's stack slot order).
    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    hkVector4 d10;
    hkVector4 d17;
    hkVector4 d11;
    hkVector4 eB2;
    hkVector4 eB1;
    hkVector4 eB0;
    hkVector4 d25;
    hkVector4 eA2;
    hkVector4 eA1;
    hkVector4 eA0;
    hkVector4 d18;
    hkVector4 sum;
    hkVector4 sqB;
    hkVector4 sqA;
    hkVector4 dB;
    hkVector4 dA;
    switch ((dimA << 3) | dimB) {
    case 9: {
        normal.setSub4(verticesA[0], verticesB[0]);
        hkReal dot = plane.dot3(normal);
        hkReal len2 = normal.lengthSquared3();
        hkReal dist;
        if (1000.0f * dot < len2) {
            dist = normal.dot3(plane);
            normal = plane;
        } else {
            dist = 1.0f / hkGsk_sqrtInverse(normal.lengthSquared3());
            normal.mul4(1.0f / dist);
        }
        normal.w = dist;
        position = verticesA[0];
        break;
    }
    case 10: {
        d10.setSub4(verticesA[0], verticesB[0]);
        normal = plane;
        normal.w = plane.dot3(d10);
        position = verticesA[0];
        break;
    }
    case 17: {
        d17.setSub4(verticesB[0], verticesA[0]);
        normal = plane;
        hkReal dist = plane.dot3(d17);
        position = verticesB[0];
        position.subMul4(dist, normal);
        normal.w = -dist;
        break;
    }
    case 11: {
        eB0.setSub4(verticesB[2], verticesB[1]);
        eB1.setSub4(verticesB[0], verticesB[2]);
        eB2.setSub4(verticesB[1], verticesB[0]);
        hkGsk_calcEdgeNormal(normal, eB0, eB1);
        hkReal inv = normal.lengthInverse3();
        if (hkMath::isNegative(normal.dot3(plane)) != 0) {
            normal.setNeg4(normal);
        }
        normal.mul4(inv);
        d11.setSub4(verticesA[0], verticesB[0]);
        hkReal dist = d11.dot3(normal);
        position = verticesA[0];
        normal.w = dist;
        break;
    }
    case 25: {
        eA0.setSub4(verticesA[2], verticesA[1]);
        eA1.setSub4(verticesA[0], verticesA[2]);
        eA2.setSub4(verticesA[1], verticesA[0]);
        hkGsk_calcEdgeNormal(normal, eA0, eA1);
        hkReal inv = normal.lengthInverse3();
        if (hkMath::isNegative(normal.dot3(plane)) != 0) {
            normal.setNeg4(normal);
        }
        normal.mul4(inv);
        d25.setSub4(verticesB[0], verticesA[0]);
        hkReal dist = d25.dot3(normal);
        position = verticesB[0];
        position.subMul4(dist, normal);
        normal.w = -dist;
        break;
    }
    case 18: {
        dA.setSub4(verticesA[1], verticesA[0]);
        dB.setSub4(verticesB[1], verticesB[0]);
        hkCollideTriangleUtil::closestLineSegLineSeg(verticesA[0], dA, verticesB[0], dB, result);
        hkGsk_calcEdgeNormal(normal, dA, dB);
        sqA.setMul4(dA, dA);
        sqB.setMul4(dB, dB);
        sum.setAdd4(sqA, sqB);
        hkReal total = hkGsk_horizontalAdd3(sum);
        hkReal len2 = normal.lengthSquared3();
        if (0.001f * len2 > total * total) {
            if (hkMath::isNegative(normal.dot3(plane)) != 0) {
                normal.setNeg4(normal);
            }
            hkReal nInv = normal.lengthInverse3();
            normal.mul4(nInv);
        } else {
            normal = plane;
        }
        d18.setSub4(verticesA[0], verticesB[0]);
        hkReal dist = d18.dot3(normal);
        position = result.m_closestPointA;
        normal.w = dist;
        break;
    }
    case 0:
    default:
        break;
    }
}
