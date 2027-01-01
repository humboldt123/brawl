#pragma once

// Inline helpers shared by the collision primitives (clUtil, clCapsule, clSphere).
// HYPOTHESIS: names; the original inlines all of them.

#include <cl/cl_collision.h>
#include <math.h>

// Two scale components closer than this count as equal; the original keeps one shared copy in the clUtil unit.
extern const float clScaleEpsilon;

// The dot product of fn_27_E98, inlined.
static inline float clDot(const float* a, const float* b) {
    return a[2] * b[2] + (a[0] * b[0] + a[1] * b[1]);
}

static inline float clLengthSq(const Vec3f& v) {
    return v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
}

// Vec3f::length() inlined (the original inlines it here)
static inline float clLength(const Vec3f& v) {
    float lengthSq = clLengthSq(v);
    float size = fabs(lengthSq);
    if (size <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSq * rsqrtf(lengthSq);
}

static inline float clMin3(const float& a, const float& b, const float& c) {
    if (a < b) {
        if (a < c) {
            return a;
        }
        return c;
    }
    if (b < c) {
        return b;
    }
    return c;
}
