#pragma once

#include <havok/hkVector4.h>

namespace hkGskCache_case2To3 {
// A vector perpendicular to v, built from its two largest components. HYPOTHESIS: the names of this helper and the next.
static inline void setPerpendicular(const hkVector4& v, hkVector4& out) {
    int minIndex = 0;
    int a = 1;
    int b = 2;
    hkReal az, ay, minValue;
    minValue = (hkReal)fabs(v.x);
    ay = (hkReal)fabs(v.y);
    az = (hkReal)fabs(v.z);
    if (ay < minValue) {
        minValue = ay;
        a = 0;
        minIndex = 1;
    }
    if (az < minValue) {
        b = minIndex;
        minIndex = 2;
    }
    out(minIndex) = 0.0f;
    out(3) = 0.0f;
    out(a) = v(b);
    out(b) = -v(a);
}

// out = a x b; the lanes are computed first, then stored together.
static inline void crossInto(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    hkReal cx = a.y * b.z - a.z * b.y;
    hkReal cy = a.z * b.x - a.x * b.z;
    hkReal cz = a.x * b.y - a.y * b.x;
    out.set(cx, cy, cz, 0.0f);
}
}
