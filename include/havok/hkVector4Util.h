#pragma once

#include <havok/hkTransform.h>

// Vector helpers on arrays (Havok hkVector4Util). Only the members a written caller needs are declared.
struct hkVector4Util {
    // vOut[i] = t * (vIn[i].xyz, 1) for i < numVectors (out-of-line copy in hkCollideCapsuleUtil.o, not written yet).
    // HYPOTHESIS: the lane layout of the result (the caller reads x, y, z and w of each output).
    static void mul4xyz1Points(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut);
    // vOut[i] = t * vIn[i] as points for i < numVectors, w cleared, through a copy of t (out-of-line copy in hkGsk.o).
    static void transformPoints(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut);
};

// Havok's hkTransform assignment: all four columns are read before any is written.
static inline void hkVector4Util_copyTransform(hkTransform& out, const hkTransform& t) {
    hkVector4 c0, c1, c2, tr;
    c0.x = t.m_rotation.m_col0.x; c0.y = t.m_rotation.m_col0.y; c0.z = t.m_rotation.m_col0.z; c0.w = t.m_rotation.m_col0.w;
    c1.x = t.m_rotation.m_col1.x; c1.y = t.m_rotation.m_col1.y; c1.z = t.m_rotation.m_col1.z; c1.w = t.m_rotation.m_col1.w;
    c2.x = t.m_rotation.m_col2.x; c2.y = t.m_rotation.m_col2.y; c2.z = t.m_rotation.m_col2.z; c2.w = t.m_rotation.m_col2.w;
    tr.x = t.m_translation.x; tr.y = t.m_translation.y; tr.z = t.m_translation.z; tr.w = t.m_translation.w;
    out.m_rotation.m_col0.x = c0.x; out.m_rotation.m_col0.y = c0.y; out.m_rotation.m_col0.z = c0.z; out.m_rotation.m_col0.w = c0.w;
    out.m_rotation.m_col1.x = c1.x; out.m_rotation.m_col1.y = c1.y; out.m_rotation.m_col1.z = c1.z; out.m_rotation.m_col1.w = c1.w;
    out.m_rotation.m_col2.x = c2.x; out.m_rotation.m_col2.y = c2.y; out.m_rotation.m_col2.z = c2.z; out.m_rotation.m_col2.w = c2.w;
    out.m_translation.x = tr.x; out.m_translation.y = tr.y; out.m_translation.z = tr.z; out.m_translation.w = tr.w;
}

// BYTES: one body for the out-of-line copy (hkGsk.o) and all the inlined ones: the count is copied to a local and the
// index is unsigned (byte offsets instead of pointer induction variables). vIn and vOut may be the same array.
inline void hkVector4Util::transformPoints(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut) {
    int n;
    hkTransform unaliased;
    hkVector4Util_copyTransform(unaliased, t);
    n = numVectors;
    for (int i = 0; i < n; i++) {
#ifdef HK_TRANSFORM_POINTS_INPUT_FIRST
        // MATCH-ONLY: hkCapsuleTriangleAgent3.o and hkMultiSphereAgent.o need the input reference first (register order).
        const hkVector4& in = vIn[static_cast<u32>(i)];
        hkVector4& out = vOut[static_cast<u32>(i)];
#else
        hkVector4& out = vOut[static_cast<u32>(i)];
        const hkVector4& in = vIn[static_cast<u32>(i)];
#endif
        hkReal z = in.z;
        hkReal y = in.y;
        hkReal x = in.x;
        out.x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        out.y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        out.z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        out.w = 0.0f;
    }
}
