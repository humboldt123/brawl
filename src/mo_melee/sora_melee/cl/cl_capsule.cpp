#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
// clCapsule: a swept sphere between two points.
// Unit boundary (sora_melee): .text 0x1BEC-0x2AA4.

#include <cl/cl_collision.h>
#include <cl/cl_inline.h>
#include <math.h>
#include <mt/mt_common.h>

void getScalingFactor(Matrix* matrix, Vec3f* scale); // main binary, name unknown

clCapsule::clCapsule() { }

clCapsule::~clCapsule() { }

void clCapsule::update(float radius, const Vec3f* pos0, const Vec3f* pos1, Matrix* matrix) {
    float z1, y1, x1, z0, y0, x0;
    x0 = pos0->m_x; y0 = pos0->m_y; z0 = pos0->m_z;
    x1 = pos1->m_x; y1 = pos1->m_y; z1 = pos1->m_z;
    m_pos.m_x = x0;
    m_pos.m_y = y0;
    m_pos.m_z = z0;
    m_radius = radius;
    m_pos1.m_x = x1;
    m_pos1.m_y = y1;
    m_pos1.m_z = z1;
    if (matrix != NULL) {
        m_matrix = *matrix;
        getScalingFactor(static_cast<Matrix*>(&m_matrix), &m_scale);
    } else {
        static_cast<Matrix&>(m_matrix).setIdentity();
        m_scale.m_x = m_scale.m_y = m_scale.m_z = 1.0f;
    }
}

void clCapsule::renew(Vec3f* pos0, Vec3f* pos1, Matrix* matrix) {
    float z1, y1, x1, z0, y0, x0;
    x0 = pos0->m_x; y0 = pos0->m_y; z0 = pos0->m_z;
    x1 = pos1->m_x; y1 = pos1->m_y; z1 = pos1->m_z;
    m_pos.m_x = x0;
    m_pos.m_y = y0;
    m_pos.m_z = z0;
    m_pos1.m_x = x1;
    m_pos1.m_y = y1;
    m_pos1.m_z = z1;
    if (matrix != NULL) {
        m_matrix = *matrix;
    } else {
        static_cast<Matrix&>(m_matrix).setIdentity();
    }
}

bool clCapsule::chkCapsuleSameScale(float radius, clCapsule* other) {
    float otherRadius = other->m_radius * other->m_scale.m_x;
    // BUG: the sum of both radii replaces this capsule's own radius, so the other radius counts twice in the depth
    // (chkCapsuleScale keeps the two apart; the version that does so here does not match).
    radius += otherRadius;
    if (clUtil::chkRough(radius, &m_pos1.m_x, &m_pos.m_x, &other->m_pos1.m_x, &other->m_pos.m_x) == true) {
        Vec3f dir = m_pos - m_pos1;
        Vec3f otherDir = other->m_pos - other->m_pos1;
        float t;
        float otherT;
        clUtil::getLines(&m_pos1, &m_pos, &dir, &other->m_pos1, &other->m_pos, &otherDir, &t, &otherT);
        Vec3f closest = m_pos1 + dir * t;
        Vec3f otherClosest = other->m_pos1 + otherDir * otherT;
        Vec3f difference = closest - otherClosest;
        float distance = clLength(difference);
        if (radius + otherRadius >= distance) {
            if (distance <= radius) {
                if (distance <= otherRadius) {
                    m_hitPos = closest + (otherClosest - closest) * 0.5f;
                } else {
                    m_hitPos = otherClosest;
                }
            } else if (distance <= otherRadius) {
                m_hitPos = closest;
            } else {
                float ratio = radius / distance;
                m_hitPos = closest + (otherClosest - closest) * ratio;
            }
            other->m_hitPos = m_hitPos;
            other->m_distance = m_distance = (otherRadius + radius) - distance;
            return true;
        }
    }
    return false;
}

bool clCapsule::chkCapsuleScale(Vec3f* scale, clCapsule* other, Vec3f* otherScale) {
    Vec3f radii = *scale * m_radius;
    Vec3f otherRadii = *otherScale * other->m_radius;
    Vec3fAdd(&radii, &radii, &otherRadii);
    if (clUtil::chkRough1(&m_pos1.m_x, &m_pos.m_x, &other->m_pos1.m_x, &other->m_pos.m_x, &radii.m_x) == true) {
        Vec3f dir = m_pos - m_pos1;
        Vec3f otherDir = other->m_pos - other->m_pos1;
        float t;
        float u;
        clUtil::getLines(&m_pos1, &m_pos, &dir, &other->m_pos1, &other->m_pos, &otherDir, &t, &u);
        Vec3f closest = m_pos1 + dir * t;
        Vec3f otherClosest = other->m_pos1 + otherDir * u;
        Vec3f difference = closest - otherClosest;
        float distance = clLength(difference);
        if (distance >= 0.00001f) {
            nw4r::math::MTX34 inverse;
            PSMTXInverse(m_matrix.m, inverse.m);
            Vec3f localClosest;
            Vec3f otherLocalClosest;
            static_cast<Matrix&>(inverse).mulVec(&closest, &localClosest);
            static_cast<Matrix&>(inverse).mulVec(&otherClosest, &otherLocalClosest);
            Vec3f localDirection = localClosest - otherLocalClosest;
            float localDistance = clLength(localDirection);
            if (localDistance >= 0.00001f) {
                float radius = m_radius * distance / localDistance;
                Vec3fScaleOperator(&localDirection, &localDirection, 1.0f / localDistance);
                float otherRadius = other->m_radius * static_cast<float>(fabs(clDot(&localDirection.m_x, &otherScale->m_x)));
                if (otherRadius + radius >= distance) {
                    if (distance <= radius) {
                        if (distance <= otherRadius) {
                            m_hitPos = closest + (otherClosest - closest) * 0.5f;
                        } else {
                            m_hitPos = otherClosest;
                        }
                    } else if (distance <= otherRadius) {
                        m_hitPos = closest;
                    } else {
                        float ratio = radius / distance;
                        m_hitPos = closest + (otherClosest - closest) * ratio;
                    }
                    other->m_hitPos = m_hitPos;
                    other->m_distance = m_distance = (otherRadius + radius) - distance;
                    return true;
                }
                return false;
            }
        }
        // The two axes touch: the depth is the smallest radius involved.
        m_hitPos = closest;
        other->m_hitPos = m_hitPos;
        float smallest = clMin3(radii.m_x, radii.m_y, radii.m_z);
        float otherSmallest = clMin3(otherRadii.m_x, otherRadii.m_y, otherRadii.m_z);
        other->m_distance = m_distance = smallest < otherSmallest ? smallest : otherSmallest;
        return true;
    }
    return false;
}

Vec3f clCapsule::getCenterPos() {
    return (m_pos + m_pos1) * 0.5f;
}

void clCapsule::setHitPosCenter() {
    m_hitPos = (m_pos + m_pos1) * 0.5f;
}

bool clCapsule::check(newCollision* other, int useTargetMask) {
    if (checkTarget(other, useTargetMask) == 1) {
        if (checkSizeInfinity(other) == 1) {
            return true;
        }
        switch (other->getType()) {
        case 1: {
            clCapsule* otherCapsule = static_cast<clCapsule*>(other);
            Vec3f otherScale = otherCapsule->m_scale;
            float scale = m_scale.m_x;
            float dy = scale - m_scale.m_y;
            float dz = scale - m_scale.m_z;
            float absY = static_cast<float>(fabs(dy));
            if (absY >= clScaleEpsilon || static_cast<float>(fabs(dz)) >= clScaleEpsilon) {
                return chkCapsuleScale(&m_scale, otherCapsule, &otherScale);
            }
            float oy = otherScale.m_x - otherScale.m_y;
            float oz = otherScale.m_x - otherScale.m_z;
            float otherAbsY = static_cast<float>(fabs(oy));
            if (otherAbsY >= clScaleEpsilon || static_cast<float>(fabs(oz)) >= clScaleEpsilon) {
                return otherCapsule->chkCapsuleScale(&otherScale, this, &m_scale);
            }
            return chkCapsuleSameScale(m_radius * scale, otherCapsule);
        }
        case 0:
            return clUtil::chkCapsuleSphere(this, static_cast<clSphere*>(other));
        }
    }
    return false;
}

void clCapsule::display(nw4r::math::_MTX34*, const GXColor*, const GXColor*) { }

// Grows the box (min xyz, max xyz) so that it contains the point.
static inline void clGrowBBox(float* bbox, Vec3f* p) {
    if (p->m_x < bbox[0]) {
        bbox[0] = p->m_x;
    }
    if (p->m_x > bbox[3]) {
        bbox[3] = p->m_x;
    }
    if (p->m_y < bbox[1]) {
        bbox[1] = p->m_y;
    }
    if (p->m_y > bbox[4]) {
        bbox[4] = p->m_y;
    }
    if (p->m_z < bbox[2]) {
        bbox[2] = p->m_z;
    }
    if (p->m_z > bbox[5]) {
        bbox[5] = p->m_z;
    }
}

void clCapsule::updateBBox(float* bbox) {
    if (m_isInfinite == 1) {
        bbox[2] = -3.4028235e+38f;
        bbox[1] = -3.4028235e+38f;
        bbox[0] = -3.4028235e+38f;
        bbox[5] = 3.4028235e+38f;
        bbox[4] = 3.4028235e+38f;
        bbox[3] = 3.4028235e+38f;
    } else {
        Vec3f extent = m_scale * m_radius;
        Vec3f lo;
        Vec3f hi;
        float x = m_pos.m_x;
        if (x > m_pos1.m_x) {
            hi.m_x = x + extent.m_x;
            lo.m_x = m_pos1.m_x - extent.m_x;
        } else {
            hi.m_x = m_pos1.m_x + extent.m_x;
            lo.m_x = x - extent.m_x;
        }
        float y = m_pos.m_y;
        if (y > m_pos1.m_y) {
            hi.m_y = y + extent.m_y;
            lo.m_y = m_pos1.m_y - extent.m_y;
        } else {
            hi.m_y = m_pos1.m_y + extent.m_y;
            lo.m_y = y - extent.m_y;
        }
        float z = m_pos.m_z;
        if (z > m_pos1.m_z) {
            hi.m_z = z + extent.m_z;
            lo.m_z = m_pos1.m_z - extent.m_z;
        } else {
            hi.m_z = m_pos1.m_z + extent.m_z;
            lo.m_z = z - extent.m_z;
        }
        clGrowBBox(bbox, &lo);
        clGrowBBox(bbox, &hi);
    }
}

int clCapsule::getType() {
    return 1;
}
