#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
// clUtil: the tests between two collision primitives.
// Unit boundary (sora_melee): .text 0x314-0x1BEC.

#include <cl/cl_collision.h>
#include <cl/cl_inline.h>
#include <math.h>
#include <mt/mt_common.h>

const float clScaleEpsilon = 0.001f;

bool clUtil::chkRough(float radius, float* a, float* b, float* c, float* d) {
    if (a[0] > b[0]) {
        if (a[0] + radius < c[0] && a[0] + radius < d[0]) {
            return false;
        }
        if (b[0] - radius > c[0] && b[0] - radius > d[0]) {
            return false;
        }
    } else {
        if (a[0] - radius > c[0] && a[0] - radius > d[0]) {
            return false;
        }
        if (b[0] + radius < c[0] && b[0] + radius < d[0]) {
            return false;
        }
    }
    if (a[1] > b[1]) {
        if (a[1] + radius < c[1] && a[1] + radius < d[1]) {
            return false;
        }
        if (b[1] - radius > c[1] && b[1] - radius > d[1]) {
            return false;
        }
    } else {
        if (a[1] - radius > c[1] && a[1] - radius > d[1]) {
            return false;
        }
        if (b[1] + radius < c[1] && b[1] + radius < d[1]) {
            return false;
        }
    }
    if (a[2] > b[2]) {
        if (a[2] + radius < c[2] && a[2] + radius < d[2]) {
            return false;
        }
        if (b[2] - radius > c[2] && b[2] - radius > d[2]) {
            return false;
        }
    } else {
        if (a[2] - radius > c[2] && a[2] - radius > d[2]) {
            return false;
        }
        if (b[2] + radius < c[2] && b[2] + radius < d[2]) {
            return false;
        }
    }
    return true;
}

bool clUtil::chkRough1(float* a, float* b, float* c, float* d, float* radius) {
    if (a[0] > b[0]) {
        if (a[0] + radius[0] < c[0] && a[0] + radius[0] < d[0]) {
            return false;
        }
        if (b[0] - radius[0] > c[0] && b[0] - radius[0] > d[0]) {
            return false;
        }
    } else {
        if (a[0] - radius[0] > c[0] && a[0] - radius[0] > d[0]) {
            return false;
        }
        if (b[0] + radius[0] < c[0] && b[0] + radius[0] < d[0]) {
            return false;
        }
    }
    if (a[1] > b[1]) {
        if (a[1] + radius[1] < c[1] && a[1] + radius[1] < d[1]) {
            return false;
        }
        if (b[1] - radius[1] > c[1] && b[1] - radius[1] > d[1]) {
            return false;
        }
    } else {
        if (a[1] - radius[1] > c[1] && a[1] - radius[1] > d[1]) {
            return false;
        }
        if (b[1] + radius[1] < c[1] && b[1] + radius[1] < d[1]) {
            return false;
        }
    }
    if (a[2] > b[2]) {
        if (a[2] + radius[2] < c[2] && a[2] + radius[2] < d[2]) {
            return false;
        }
        if (b[2] - radius[2] > c[2] && b[2] - radius[2] > d[2]) {
            return false;
        }
    } else {
        if (a[2] - radius[2] > c[2] && a[2] - radius[2] > d[2]) {
            return false;
        }
        if (b[2] + radius[2] < c[2] && b[2] + radius[2] < d[2]) {
            return false;
        }
    }
    return true;
}

// Small inline helpers. The swept sphere test below is built without inlining and calls their out-of-line copies.
// HYPOTHESIS: they are ordinary inline functions; their original names are unknown.
extern "C" inline float fn_27_E98(const float* a, const float* b) {
    return a[2] * b[2] + (a[0] * b[0] + a[1] * b[1]);
}

extern "C" inline float fn_27_EC8(float x) {
    if (x > 1.0f) {
        return 1.0f;
    }
    if (x < 0.0f) {
        return 0.0f;
    }
    return x;
}

namespace newclcheck {
template <typename T>
inline T SQUARE(T x) {
    return x * x;
}
}

inline float Vec3f::length() {
    float lengthSquared = (m_z * m_z) + ((m_x * m_x) + (m_y * m_y));
    if (static_cast<float>(fabs(lengthSquared)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// Parameter of the point on the infinite line start-end closest to point (0 at start, 1 at end).
// HYPOTHESIS: the map names this getPointLineParamNoClamp; its mangled name is unknown.
extern "C" inline float fn_27_FB8(const Vec3f* start, const Vec3f* end, const Vec3f* point) {
    Vec3f dir = *const_cast<Vec3f*>(end) - *start;
    return -(dir.m_z * (start->m_z - point->m_z) + (dir.m_x * (start->m_x - point->m_x) + dir.m_y * (start->m_y - point->m_y))) / clDot(&dir.m_x, &dir.m_x);
}

inline Vec3f operator*(float scale, const Vec3f& v) {
    Vec3f result;
    Vec3fScale(&result, &v, scale);
    return result;
}

// BYTES: the swept sphere test calls the out-of-line vector operations.
#pragma push
#pragma dont_inline on
bool clUtil::chkCapsuleSphereSameScale(float radius, clCapsule* capsule, clSphere* sphere) {
    float sum = radius + sphere->m_radius;
    if (!chkRough(sum, &capsule->m_pos1.m_x, &capsule->m_pos.m_x, &sphere->m_pos1.m_x, &sphere->m_pos.m_x)) {
        return false;
    }

    Vec3f offset = capsule->m_pos1 - sphere->m_pos1;
    Vec3f axis = capsule->m_pos - capsule->m_pos1;
    Vec3f motion = sphere->m_pos - sphere->m_pos1;
    float offsetSq = offset.lengthSq();
    float sumSq = newclcheck::SQUARE(sum);
    float axisSq = axis.lengthSq();

    // Check the distance to the segment at the start of the frame.
    Vec3f delta;
    Vec3f closest;
    if (axisSq < 0.00001f) {
        delta = capsule->m_pos1 - sphere->m_pos1;
        closest = capsule->m_pos1;
    } else {
        float t = -fn_27_E98(&axis.m_x, &offset.m_x) / axisSq;
        t = fn_27_EC8(t);
        closest = capsule->m_pos1 + t * axis;
        delta = closest - sphere->m_pos1;
    }
    float distanceSq = delta.lengthSq();
    if (distanceSq < sumSq) {
        float speed = motion.length();
        float distance = mtSqrtf(distanceSq);
        if (speed < 0.00001f) {
            if (distance < 0.00001f) {
                capsule->m_hitPos = sphere->m_pos1;
            } else if (sphere->m_radius <= radius) {
                capsule->m_hitPos = sphere->m_pos1 + (sphere->m_radius / distance) * delta;
            } else {
                capsule->m_hitPos = closest + (-radius / distance) * delta;
            }
        } else if (distance + sphere->m_radius <= radius) {
            capsule->m_hitPos = sphere->m_pos1 + (sphere->m_radius / speed) * motion;
        } else if (distance + radius <= sphere->m_radius) {
            capsule->m_hitPos = closest + (-radius / speed) * motion;
        } else {
            capsule->m_hitPos = sphere->m_pos1 + 0.5f * delta;
        }
        sphere->m_hitPos = capsule->m_hitPos;
        sphere->m_distance = capsule->m_distance = (sphere->m_radius + radius) - distance;
        return true;
    }

    float speedSq = motion.lengthSq();
    if (speedSq < 0.00001f) {
        return false;
    }
    Vec3f point;
    if (axisSq < 0.00001f) {
        point = capsule->m_pos1;
    } else {
        float dot = fn_27_E98(&axis.m_x, &motion.m_x);
        float det = axisSq * speedSq - newclcheck::SQUARE(dot);
        if (det < 0.00001f) {
            float projection = fn_27_FB8(&capsule->m_pos1, &capsule->m_pos, &sphere->m_pos1);
            float t;
            if (0.0f <= projection && projection <= 1.0f) {
                t = projection;
            } else {
                float u = fn_27_FB8(&sphere->m_pos1, &sphere->m_pos, &capsule->m_pos1);
                if (0.0f <= u && u <= 1.0f) {
                    t = 0.0f;
                } else if (projection < 0.0f) {
                    t = 0.0f;
                } else {
                    t = 1.0f;
                }
            }
            point = capsule->m_pos1 + t * axis;
            offset = point - sphere->m_pos1;
            offsetSq = offset.lengthSq();
        } else {
            float projection = dot * fn_27_E98(&offset.m_x, &motion.m_x);
            float alongAxis = speedSq * -fn_27_E98(&offset.m_x, &axis.m_x);
            alongAxis += projection;
            float t = alongAxis / det;
            if (t <= 0.0f) {
                point = capsule->m_pos1;
            } else {
                if (t >= 1.0f) {
                    point = capsule->m_pos;
                } else {
                    point = capsule->m_pos1 + t * axis;
                }
                offset = point - sphere->m_pos1;
                offsetSq = offset.lengthSq();
            }
        }
    }

    // First intersection of the sphere's path with the expanded capsule.
    float b = -fn_27_E98(&offset.m_x, &motion.m_x);
    float discriminant = newclcheck::SQUARE(b) - speedSq * (offsetSq - sumSq);
    if (discriminant < 0.0f) {
        return false;
    }
    float time = (-b - mtSqrtf(discriminant)) / speedSq;
    if (time < 0.0f || time > 1.0f) {
        return false;
    }
    Vec3f center = sphere->m_pos1 + time * motion;
    Vec3f separation = center - point;
    capsule->m_hitPos = point + (radius / sum) * separation;
    sphere->m_hitPos = capsule->m_hitPos;

    time = fn_27_FB8(&sphere->m_pos1, &sphere->m_pos, &point);
    if (time < 0.0f) {
        time = 0.0f;
    } else if (time > 1.0f) {
        time = 1.0f;
    }
    center = sphere->m_pos1 + time * motion;
    separation = center - point;
    sphere->m_distance = capsule->m_distance = (sphere->m_radius + radius) - separation.length();
    return true;
}
#pragma pop

// A capsule whose owner is scaled unevenly: the radius along the hit direction is measured in the owner's space.
bool clUtil::chkCapsuleSphereScale(clCapsule* capsule, Vec3f* scale, clSphere* sphere) {
    Vec3f radii = *scale * capsule->m_radius;
    radii.m_x += sphere->m_radius;
    radii.m_y += sphere->m_radius;
    radii.m_z += sphere->m_radius;
    if (chkRough1(&capsule->m_pos1.m_x, &capsule->m_pos.m_x, &sphere->m_pos.m_x, &sphere->m_pos1.m_x, &radii.m_x) == 1) {
        Vec3f dir = capsule->m_pos - capsule->m_pos1;
        Vec3f motion = sphere->m_pos1 - sphere->m_pos;
        float t;
        float u;
        getLines(&capsule->m_pos1, &capsule->m_pos, &dir, &sphere->m_pos, &sphere->m_pos1, &motion, &t, &u);
        Vec3f closest = capsule->m_pos1 + dir * t;
        Vec3f center = sphere->m_pos + motion * u;
        Vec3f difference = closest - center;
        float distance = clLength(difference);
        if (distance >= 0.00001f) {
            nw4r::math::MTX34 inverse;
            PSMTXInverse(capsule->m_matrix.m, inverse.m);
            Vec3f localClosest;
            Vec3f localCenter;
            static_cast<Matrix&>(inverse).mulVec(&closest, &localClosest);
            static_cast<Matrix&>(inverse).mulVec(&center, &localCenter);
            Vec3f localDifference = localClosest - localCenter;
            float localDistance = clLength(localDifference);
            if (localDistance >= 0.00001f) {
                float radius = capsule->m_radius * distance / localDistance;
                float sphereRadius = sphere->m_radius;
                if (sphereRadius + radius >= distance) {
                    if (distance <= radius) {
                        if (distance <= sphereRadius) {
                            capsule->m_hitPos = closest + (center - closest) * 0.5f;
                        } else {
                            capsule->m_hitPos = center;
                        }
                    } else if (distance <= sphereRadius) {
                        capsule->m_hitPos = closest;
                    } else {
                        float ratio = radius / distance;
                        capsule->m_hitPos = closest + (center - closest) * ratio;
                    }
                    sphere->m_hitPos = capsule->m_hitPos;
                    sphere->m_distance = capsule->m_distance = (sphere->m_radius + radius) - distance;
                    return true;
                }
                return false;
            }
        }
        // The two lines touch: the depth is the smallest radius involved.
        capsule->m_hitPos = closest;
        sphere->m_hitPos = capsule->m_hitPos;
        float smallest = clMin3(radii.m_x, radii.m_y, radii.m_z);
        sphere->m_distance = capsule->m_distance = sphere->m_radius < smallest ? sphere->m_radius : smallest;
        return true;
    }
    return false;
}

// BYTES: both dispatchers call the out-of-line capsule/sphere test.
#pragma push
#pragma auto_inline off
bool clUtil::chkCapsuleSphere(clCapsule* capsule, clSphere* sphere) {
    Vec3f scale = capsule->m_scale;
    if (static_cast<float>(fabs(scale.m_x - scale.m_y)) < 0.001f && static_cast<float>(fabs(scale.m_x - scale.m_z)) < 0.001f) {
        return chkCapsuleSphereSameScale(capsule->m_radius * scale.m_x, capsule, sphere);
    }
    return chkCapsuleSphereScale(capsule, &scale, sphere);
}

#pragma pop

static inline float clClamp01(float x) {
    if (x > 1.0f) {
        return 1.0f;
    }
    if (x < 0.0f) {
        return 0.0f;
    }
    return x;
}

static inline bool clIsNearZero(float x) {
    if (x < 0.00001f && x > -0.00001f) {
        return true;
    }
    return false;
}

// The squared distance from target to the point at t on the line start + dir * t.
static inline float clPointLineDistanceSq(Vec3f* start, Vec3f* dir, float t, Vec3f* target) {
    Vec3f point = *start + *dir * t;
    return clLengthSq(point - *target);
}

void clUtil::getLines(Vec3f* a1, Vec3f* a0, Vec3f* da, Vec3f* b1, Vec3f* b0, Vec3f* db, float* ta, float* tb) {
    float s;
    float t;
    Vec3f offset = *a1 - *b1;
    float aa = clDot(&da->m_x, &da->m_x);
    float bb = clDot(&db->m_x, &db->m_x);
    float bOffset = clDot(&db->m_x, &offset.m_x);
    float aOffset = clDot(&da->m_x, &offset.m_x);
    float ab = clDot(&da->m_x, &db->m_x);
    float det = aa * bb - newclcheck::SQUARE(ab);
    if (clIsNearZero(bb) == true) {
        if (clIsNearZero(aa) == true) {
            t = s = 0.0f;
        } else {
            t = 0.0f;
            s = clClamp01(-aOffset / aa);
        }
    } else if (clIsNearZero(aa) == true) {
        s = 0.0f;
        t = clClamp01(bOffset / bb);
    } else if (clIsNearZero(det) == true) {
        // Parallel segments.
        s = -aOffset / aa;
        if (0.0f <= s && s <= 1.0f) {
            t = 0.0f;
        } else {
            t = bOffset / bb;
            if (0.0f <= t && t <= 1.0f) {
                s = 0.0f;
            } else if (s < 0.0f) {
                s = 0.0f;
                t = 1.0f;
            } else {
                s = 1.0f;
                t = 0.0f;
            }
        }
    } else {
        s = (ab * bOffset - bb * aOffset) / det;
        t = (aa * bOffset - ab * aOffset) / det;
        // A parameter outside of its segment is clamped and the other one recomputed; the closer candidate wins.
        float sA;
        float sB;
        float distanceB;
        float tA;
        float tB;
        float distanceA;
        if (s < 0.0f) {
            sA = 0.0f;
            tA = clClamp01(bOffset / bb);
            distanceA = clPointLineDistanceSq(b1, db, tA, a1);
        } else if (s > 1.0f) {
            Vec3f end;
            sA = 1.0f;
            end = *b1 - *a0;
            tA = clClamp01(-clDot(&db->m_x, &end.m_x) / bb);
            distanceA = clPointLineDistanceSq(b1, db, tA, a0);
        } else {
            distanceA = 3.4028235e+38f;
        }
        if (t < 0.0f) {
            tB = 0.0f;
            sB = clClamp01(-aOffset / aa);
            distanceB = clPointLineDistanceSq(a1, da, sB, b1);
        } else if (t > 1.0f) {
            Vec3f end;
            tB = 1.0f;
            end = *a1 - *b0;
            sB = clClamp01(-clDot(&da->m_x, &end.m_x) / aa);
            distanceB = clPointLineDistanceSq(a1, da, sB, b0);
        } else {
            distanceB = 3.4028235e+38f;
        }
        if (distanceA != 3.4028235e+38f || distanceB != 3.4028235e+38f) {
            if (distanceA < distanceB) {
                s = sA;
                t = tA;
            } else {
                s = sB;
                t = tB;
            }
        }
    }
    *ta = s;
    *tb = t;
}
