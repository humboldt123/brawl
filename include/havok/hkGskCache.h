#pragma once

#include <havok/hkBase.h>

struct hkContactPoint;
struct hkConvexShape;
struct hkTransform;

// GSK cache entry (12 bytes, map name hkGskCache). From the symmetric processCollision wrappers, which flip a cache to
// the swapped body order: m_dimA + m_dimB vertex ids are stored A first, so the flip swaps the two counts, swaps
// unkA/unkB and reverses the first m_dimA + m_dimB ids. HYPOTHESIS: the names; the counts are signed bytes (extsb).
struct hkGskCache {
    u16 m_vertices[4]; // 0x00
    s8 m_dimA;         // 0x08
    s8 m_dimB;         // 0x09
    s8 unkA;           // 0x0A
    s8 unkB;           // 0x0B

    // Turns the cache to the swapped body order (inlined into the symmetric processCollision wrappers).
    // BYTES: the image swaps unkA/unkB first and one temporary serves both byte swaps.
    void flip() {
        u16 id;
        s8 t = unkA;
        unkA = unkB;
        unkB = t;
        t = m_dimA;
        m_dimA = m_dimB;
        m_dimB = t;
        int last = m_dimA + m_dimB - 1;
        id = m_vertices[0];
        m_vertices[0] = m_vertices[last];
        m_vertices[last] = id;
        if ((m_dimA & m_dimB) == 2) {
            id = m_vertices[1];
            m_vertices[1] = m_vertices[2];
            m_vertices[2] = id;
        }
    }

    // Fills the cache for a new pair (aTb: B in A's frame); a triangle as shape B gets its own setup (map names).
    void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb);
    void initTriangle(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb);

    // Copies the 12 bytes of other (map name hkGskCache____as).
    // BYTES: opt-out for hkConvexListAgent.cpp, where the implicit copy (halfword moves) is expanded in place.
#ifndef HK_TOI_INFO_BLOCK_COPY
    void operator=(const hkGskCache& other);
#endif
};

// The penetration depth of shape A against several shapes B at once (aTb: B in A's frame), one contact point per
// shape B in world space (map name hkCalcMultiPenetrationDepth). HYPOTHESIS: the parameter names.
int hkCalcMultiPenetrationDepth(const hkTransform& transform, const hkConvexShape* shapeA, const hkConvexShape** shapesB,
                                int numShapes, const hkTransform& aTb, hkContactPoint** outs);
