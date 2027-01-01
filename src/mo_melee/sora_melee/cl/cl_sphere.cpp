#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
// clSphere: a sphere swept over the last frame.
// Unit boundary (sora_melee): .text from 0x2AA4 to clManager's first function.

#include <cl/cl_collision.h>
#include <cl/cl_inline.h>
#include <math.h>
#include <mt/mt_common.h>

clSphere::clSphere() { }

clSphere::~clSphere() { }

void clSphere::update(float radius, const Vec3f* pos0, const Vec3f* pos1, Matrix* matrix) {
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
}

void clSphere::renew(Vec3f* pos0, Vec3f* pos1, Matrix* matrix) {
    float z0, y0, x0;
    x0 = pos0->m_x; y0 = pos0->m_y; z0 = pos0->m_z;
    m_pos.m_x = x0;
    m_pos.m_y = y0;
    m_pos.m_z = z0;
}

// HYPOTHESIS: the share of a radius in a distance, as an inline function; its result register needs the call.
static inline float clRatio(float radius, float length) {
    return radius / length;
}

bool clSphere::chkSphere(clSphere* other) {
    float sum = m_radius + other->m_radius;
    if (!clUtil::chkRough(sum, &m_pos1.m_x, &m_pos.m_x, &other->m_pos1.m_x, &other->m_pos.m_x)) {
        return false;
    }
    Vec3f offset;
    Vec3f motion;
    Vec3f otherMotion;
    offset = m_pos1 - other->m_pos1;
    motion = m_pos - m_pos1;
    otherMotion = other->m_pos - other->m_pos1;
    float offsetSq = clLengthSq(offset);
    float sumSq = sum * sum;
    if (offsetSq <= sumSq) {
        // They already overlapped at the start of the frame.
        float distance = mtSqrtf(offsetSq);
        if (distance + other->m_radius <= m_radius) {
            Vec3f relative;
            relative = motion - otherMotion;
            float speed = clLength(relative);
            if (speed < 0.00001f) {
                if (distance < 0.00001f) {
                    m_hitPos = m_pos1;
                } else {
                    float ratio = clRatio(other->m_radius, distance);
                    m_hitPos = other->m_pos1 + offset * ratio;
                }
            } else {
                float ratio = clRatio(-other->m_radius, speed);
                m_hitPos = other->m_pos1 + relative * ratio;
            }
        } else if (distance + m_radius <= other->m_radius) {
            Vec3f relative = otherMotion - motion;
            float speed = clLength(relative);
            if (speed < 0.00001f) {
                if (distance < 0.00001f) {
                    m_hitPos = m_pos1;
                } else {
                    float ratio = clRatio(-m_radius, distance);
                    m_hitPos = m_pos1 + offset * ratio;
                }
            } else {
                float ratio = clRatio(-m_radius, speed);
                m_hitPos = m_pos1 + relative * ratio;
            }
        } else if (distance <= m_radius && distance <= other->m_radius) {
            m_hitPos = m_pos1 + offset * 0.5f;
        } else if (m_radius > other->m_radius) {
            float ratio = clRatio(other->m_radius, distance);
            m_hitPos = other->m_pos1 + offset * ratio;
        } else {
            float ratio = clRatio(-m_radius, distance);
            m_hitPos = m_pos1 + offset * ratio;
        }
        other->m_hitPos = m_hitPos;
        other->m_distance = m_distance = (other->m_radius + m_radius) - mtSqrtf(offsetSq);
        return true;
    }
    Vec3f relative = motion - otherMotion;
    float speedSq = clLengthSq(relative);
    if (speedSq < 0.00001f) {
        return false;
    }
    float dot = clDot(&offset.m_x, &relative.m_x);
    float discriminant = dot * dot - speedSq * (offsetSq - sumSq);
    if (discriminant < 0.0f) {
        return false;
    }
    float time = (-dot - mtSqrtf(discriminant)) / speedSq;
    if (time < 0.0f || time > 1.0f) {
        return false;
    }
    Vec3f center;
    Vec3f otherCenter;
    Vec3f separation;
    center = m_pos1 + motion * time;
    otherCenter = other->m_pos1 + otherMotion * time;
    separation = otherCenter - center;
    m_hitPos = m_pos1 + separation * clRatio(m_radius, sum);
    other->m_hitPos = m_hitPos;
    other->m_distance = m_distance = (other->m_radius + m_radius) - clLength(separation);
    return true;
}

Vec3f clSphere::getCenterPos() {
    return m_pos;
}

void clSphere::setHitPosCenter() {
    m_hitPos = m_pos;
}

bool clSphere::check(newCollision* other, int useTargetMask) {
    if (checkTarget(other, useTargetMask) == 1) {
        if (checkSizeInfinity(other) == 1) {
            return true;
        }
        switch (other->getType()) {
        case 1:
            return clUtil::chkCapsuleSphere(static_cast<clCapsule*>(other), this);
        case 0:
            return chkSphere(static_cast<clSphere*>(other));
        }
    }
    return false;
}

void clSphere::display(nw4r::math::_MTX34*, const GXColor*, const GXColor*) { }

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

void clSphere::updateBBox(float* bbox) {
    if (m_isInfinite == 1) {
        bbox[2] = -3.4028235e+38f;
        bbox[1] = -3.4028235e+38f;
        bbox[0] = -3.4028235e+38f;
        bbox[5] = 3.4028235e+38f;
        bbox[4] = 3.4028235e+38f;
        bbox[3] = 3.4028235e+38f;
    } else {
        Vec3f lo;
        Vec3f hi;
        float x = m_pos.m_x;
        if (x > m_pos1.m_x) {
            hi.m_x = x + m_radius;
            lo.m_x = m_pos1.m_x - m_radius;
        } else {
            hi.m_x = m_pos1.m_x + m_radius;
            lo.m_x = x - m_radius;
        }
        float y = m_pos.m_y;
        if (y > m_pos1.m_y) {
            hi.m_y = y + m_radius;
            lo.m_y = m_pos1.m_y - m_radius;
        } else {
            hi.m_y = m_pos1.m_y + m_radius;
            lo.m_y = y - m_radius;
        }
        float z = m_pos.m_z;
        if (z > m_pos1.m_z) {
            hi.m_z = z + m_radius;
            lo.m_z = m_pos1.m_z - m_radius;
        } else {
            hi.m_z = m_pos1.m_z + m_radius;
            lo.m_z = z - m_radius;
        }
        clGrowBBox(bbox, &lo);
        clGrowBBox(bbox, &hi);
    }
}

int clSphere::getType() {
    return 0;
}
