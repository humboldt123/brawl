// Havok translation unit hkCollideTriangleUtil.o (main.dol 0x80325184-0x80325BB0).
// Functions in address order:
//   0x80325184   432  setupClosestPointTriangleCache
//   0x80325334   744  setupPointTriangleDistanceCache
//   0x8032561C  1428  closestPointTriangle

#include <havok/hkCollideTriangleUtil.h>
#include <math.h>

// The reciprocal square root with the estimate kept as a double (frsqrte and frsp in different registers).
static inline hkReal hkCollideTriangleUtil_sqrtInv(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// Gram terms of the two edges a = v0 - v1 and c = v2 - v1, normalised by the Gram determinant.
void hkCollideTriangleUtil::setupClosestPointTriangleCache(const hkVector4* tri, hkVector4* cache) {
    hkVector4 a;
    a.setSub4(tri[0], tri[1]);
    hkVector4 c;
    c.setSub4(tri[2], tri[1]);
    hkReal aa = a.lengthSquared3();
    hkReal cc = c.lengthSquared3();
    hkReal ac = c.dot3(a);
    hkReal aacc = aa * cc;
    hkReal acac = ac * ac;
    hkReal inv = aacc - acac;
    inv = 1.0f / inv;
    cache->x = aa * inv;
    cache->y = cc * inv;
    cache->z = ac * inv;
    hkVector4 n;
    n.setCross(a, c);
    hkReal len = 1.0f / hkCollideTriangleUtil_sqrtInv(n.lengthSquared3());
    cache->w = 1.0f / len;
}

// Lane-wise reciprocal square root.
static inline void hkCollideTriangleUtil_sqrtInv4(hkVector4& out, const hkVector4& in) {
    out.x = hkCollideTriangleUtil_sqrtInv(in.x);
    out.y = hkCollideTriangleUtil_sqrtInv(in.y);
    out.z = hkCollideTriangleUtil_sqrtInv(in.z);
    out.w = hkCollideTriangleUtil_sqrtInv(in.w);
}

// Reciprocal lengths of the three edges and of the triangle normal, plus the normal length.
void hkCollideTriangleUtil::setupPointTriangleDistanceCache(const hkVector4* triangle, PointTriangleDistanceCache& cache) {
    hkVector4 e2;
    e2.setSub4(triangle[2], triangle[1]);
    hkVector4 e0;
    e0.setSub4(triangle[0], triangle[2]);
    hkVector4 e1;
    e1.setSub4(triangle[1], triangle[0]);
    hkVector4 normal;
    normal.setCross(e2, e0);
    hkVector4 lenSq;
    lenSq.x = e2.lengthSquared3();
    lenSq.y = e0.lengthSquared3();
    lenSq.z = e1.lengthSquared3();
    lenSq.w = normal.lengthSquared3();
    hkVector4 inv;
    hkCollideTriangleUtil_sqrtInv4(inv, lenSq);
    cache.m_invEdgeLen[0] = inv.x;
    cache.m_invEdgeLen[1] = inv.y;
    cache.m_invEdgeLen[2] = inv.z;
    cache.m_invNormalLen = inv.w;
    cache.m_normalLen = inv.w * lenSq.w;
}

// The vertex table of hkCollideCapsuleUtil.o: predecessors at [0..2], successors at [2..4].
extern "C" const s8 lbl_805A47DC[8];


// TODO: clean up: draft (97.6): register colouring of the edge vectors and dot products in the first block.
// Barycentric test of the projected point (slightly widened); inside the triangle the face normal gives the
// distance, otherwise the closest point is on one edge (negative table entry: -8 + the opposite vertex) or near one
// vertex (the closer of its two edges).
int hkCollideTriangleUtil::closestPointTriangle(const hkVector4& position, const hkVector4* tri, const hkVector4& cache,
                                                ClosestPointTriangleResult& result) {
    static const s8 s_regionTable[16] = {-1, -1, 2, -1, 1, -1, -8, -1, 0, -1, -7, -1, -6, -1, -1, -1};
    hkVector4 relPos;
    relPos.setSub4(tri[1], position);
    hkVector4 q;
    q.setSub4(tri[0], tri[1]);
    hkVector4 w;
    w.setSub4(tri[2], tri[1]);
    hkReal relQ = relPos.dot3(q);
    hkReal relW = relPos.dot3(w);
    hkReal u = relW * cache.z - cache.y * relQ;
    hkReal v = relQ * cache.z - cache.x * relW;
    hkVector4 bary;
    bary.x = 0.001f + u;
    bary.y = (1.001f - u) - v;
    bary.z = 0.001f + v;
    bary.w = 0.001f;
    int mask = hkVector4Zero.compareLessThan4(bary) & 0xE;
    if (mask == 0xE) {
        result.m_hitDirection.setCross(q, w);
        result.m_hitDirection.mul4(cache.w);
        hkReal dist = result.m_hitDirection.dot3(relPos);
        result.m_distance = dist;
        if (dist > 0.0f) {
            result.m_hitDirection.setNeg4(result.m_hitDirection);
        } else {
            result.m_distance = -dist;
        }
        return 0;
    }
    int region = s_regionTable[mask];
    if (region < 0) {
        region += 8;
        hkVector4 closest;
        closestPointLineSeg(position, tri[lbl_805A47DC[region + 2]], tri[lbl_805A47DC[region]], closest);
        result.m_hitDirection.setSub4(position, closest);
        hkReal len = 1.0f / hkCollideTriangleUtil_sqrtInv(result.m_hitDirection.lengthSquared3());
        result.m_distance = len;
        result.m_hitDirection.mul4(1.0f / len);
    } else {
        hkVector4 closest0;
        closestPointLineSeg(position, tri[region], tri[lbl_805A47DC[region + 2]], closest0);
        hkVector4 closest1;
        closestPointLineSeg(position, tri[lbl_805A47DC[region]], tri[region], closest1);
        hkVector4 d0;
        d0.setSub4(position, closest0);
        hkVector4 d1;
        d1.setSub4(position, closest1);
        hkReal lenSq0 = d0.lengthSquared3();
        hkReal lenSq1 = d1.lengthSquared3();
        if (lenSq0 < lenSq1) {
            hkReal inv = hkCollideTriangleUtil_sqrtInv(lenSq0);
            result.m_distance = lenSq0 * inv;
            result.m_hitDirection.setMul4(inv, d0);
        } else {
            hkReal inv = hkCollideTriangleUtil_sqrtInv(lenSq1);
            result.m_distance = lenSq1 * inv;
            result.m_hitDirection.setMul4(inv, d1);
        }
    }
    return 1;
}
