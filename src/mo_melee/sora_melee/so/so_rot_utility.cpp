#include <nw4r/math/math_triangular.h>
#include <so/so_rot_utility.h>
#include <types.h>

static inline float clampDegValue(float deg) {
    while (true) {
        if (deg > 360.0f) {
            deg -= 360.0f;
        } else if (deg < 0.0f) {
            deg += 360.0f;
        } else {
            break;
        }
    }
    return deg;
}

Vec3f soRotUtility::clampDeg(const Vec3f& rotation) {
    float x = rotation.m_x;
    x = clampDegValue(x);
    float y = rotation.m_y;
    y = clampDegValue(y);
    float z = rotation.m_z;
    z = clampDegValue(z);
    return Vec3f(x, y, z);
}

float soRotUtility::clampRad(float rotation) {
    float deg = clampDegValue(rotation * 57.29578f);
    return NW4R_MATH_DEG_TO_RAD(deg);
}
