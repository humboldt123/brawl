#pragma once

#include <havok/hkTransform.h>

// The vector and rotation products of Havok's FPU math headers with every element reached through operator()(int) /
// getColumn(int). HYPOTHESIS: inlines of their own next to the hkVector4 members, which read x, y, z directly in most
// units. The bodies follow the public PC SDK's inline forms.

// out = a x b, w = 0.
static inline void hkSetCrossByIndex(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    hkReal nx = a(1) * b(2) - a(2) * b(1);
    hkReal ny = a(2) * b(0) - a(0) * b(2);
    hkReal nz = a(0) * b(1) - a(1) * b(0);
    out.set(nx, ny, nz, 0.0f);
}

// out = r * v, w = 0. The lanes of v are read z first, as in hkVector4::_setRotatedDir; units that define
// HK_ROTATED_DIR_BY_INDEX_X_FIRST read them x first, as hkSetRotatedInverseDirByIndex does (HYPOTHESIS).
static inline void hkSetRotatedDirByIndex(hkVector4& out, const hkRotation& r, const hkVector4& v) {
#ifdef HK_ROTATED_DIR_BY_INDEX_X_FIRST
    hkReal v0 = v(0);
    hkReal v1 = v(1);
    hkReal v2 = v(2);
#else
    hkReal v2 = v(2);
    hkReal v1 = v(1);
    hkReal v0 = v(0);
#endif
    out(0) = r.getColumn(0)(0) * v0 + r.getColumn(1)(0) * v1 + r.getColumn(2)(0) * v2;
    out(1) = r.getColumn(0)(1) * v0 + r.getColumn(1)(1) * v1 + r.getColumn(2)(1) * v2;
    out(2) = r.getColumn(0)(2) * v0 + r.getColumn(1)(2) * v1 + r.getColumn(2)(2) * v2;
    out(3) = 0.0f;
}

// out = transpose(r) * v, w = 0.
static inline void hkSetRotatedInverseDirByIndex(hkVector4& out, const hkRotation& r, const hkVector4& v) {
    hkReal v0 = v(0);
    hkReal v1 = v(1);
    hkReal v2 = v(2);
    out(0) = r.getColumn(0)(0) * v0 + r.getColumn(0)(1) * v1 + r.getColumn(0)(2) * v2;
    out(1) = r.getColumn(1)(0) * v0 + r.getColumn(1)(1) * v1 + r.getColumn(1)(2) * v2;
    out(2) = r.getColumn(2)(0) * v0 + r.getColumn(2)(1) * v1 + r.getColumn(2)(2) * v2;
    out(3) = 0.0f;
}

// v *= s and v += a, all four lanes.
static inline void hkMul4ByIndex(hkVector4& v, hkReal s) {
    v(0) *= s;
    v(1) *= s;
    v(2) *= s;
    v(3) *= s;
}

static inline void hkAdd4ByIndex(hkVector4& v, const hkVector4& a) {
    v(0) += a(0);
    v(1) += a(1);
    v(2) += a(2);
    v(3) += a(3);
}

// The next three read by index and store to the members.

// out = a - b per lane.
static inline void hkSetSub4ByIndex(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    out.x = a(0) - b(0);
    out.y = a(1) - b(1);
    out.z = a(2) - b(2);
    out.w = a(3) - b(3);
}

// out = a * b per lane.
static inline void hkSetMul4ByIndex(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    out.x = a(0) * b(0);
    out.y = a(1) * b(1);
    out.z = a(2) * b(2);
    out.w = a(3) * b(3);
}

// out = t * v, w = 0. out may be v.
static inline void hkSetTransformedPosByIndex(hkVector4& out, const hkTransform& t, const hkVector4& v) {
    hkReal v0 = v(0);
    hkReal v1 = v(1);
    hkReal v2 = v(2);
    out.x = t.getColumn(0)(0) * v0 + t.getColumn(1)(0) * v1 + t.getColumn(2)(0) * v2 + t.m_translation(0);
    out.y = t.getColumn(0)(1) * v0 + t.getColumn(1)(1) * v1 + t.getColumn(2)(1) * v2 + t.m_translation(1);
    out.z = t.getColumn(0)(2) * v0 + t.getColumn(1)(2) * v1 + t.getColumn(2)(2) * v2 + t.m_translation(2);
    out.w = 0.0f;
}
