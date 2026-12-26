#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_test_types.h>
#include <gr/collision/gr_collision_linework.h>
#include <gr/collision/gr_collision_status.h>
#include <gr/collision/gr_collision_test_circle.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_common.h>
#include <types.h>

// Map names: testMoveCircleToSeg / testMoveCircleToCircle (still fn_ names in symbols.txt).
extern "C" int fn_80132468(grCollisionTestCircle* test, const clCircle2D* start, const clCircle2D* end,
                           const clSegment2D* segment, float* rate);
extern "C" int fn_80132938(grCollisionTestCircle* test, const clCircle2D* start, const clCircle2D* end, const Vec2f* point,
                           float* rate);

grCollisionTestCircle::grCollisionTestCircle(grCollStatus* status) : grCollisionTest(status) {
    m_unk2bc = &m_shape1;
    m_unk2c0 = &m_shape2;
    m_unk2c4 = &m_shape3;
    m_unk2b8 = &m_shape0;
}

void grCollisionTestCircle::resetWork() {
    grCollisionTest::resetWork();
    m_unk2b8->set(*m_collStatus->m_prevCollShape);
    m_unk2bc->set(*m_collStatus->m_prevCollShape);
    m_unk2c0->set(*m_collStatus->m_currentCollShape);
    m_unk2c4->set(*m_unk2c0);
    m_unkE = 0;
    Vec2f diff = m_shape3.m_circle.getCenterPos() - m_shape1.m_circle.getCenterPos();
    if (diff.m_x > 0.00001f) {
        m_unkE |= 2;
    }
    if (diff.m_x < -0.00001f) {
        m_unkE |= 1;
    }
    if (diff.m_y > 0.00001f) {
        m_unkE |= 4;
    }
    if (diff.m_y < -0.00001f) {
        m_unkE |= 8;
    }
}

void grCollisionTestCircle::updateCurrent(float rate) {
    m_shape1.m_circle.interpolate(m_shape2.m_circle, m_shape1.m_circle, rate);
}

void grCollisionTestCircle::updateTarget(float rate) {
    m_shape1.m_circle.interpolate(m_shape3.m_circle, m_shape2.m_circle, rate);
}

void grCollisionTestCircle::testStaticCorrectionSetup() { }

void grCollisionTestCircle::testCollisionSetup() { }

void grCollisionTestCircle::updateIgnoreLine() { }

int grCollisionTestCircle::testStaticCorrection(const grCollisionLineWork* lineWork) {
    return 0;
}

int grCollisionTestCircle::testStaticCorrectionLast(const grCollisionLineWork* lineWork) {
    return 0;
}

int grCollisionTestCircle::testCollisionNotMove(const grCollisionLineWork* lineWork) {
    clCircle2D start;
    start.m_centerPos.m_x = m_shape1.m_circle.m_centerPos.m_x;
    start.m_centerPos.m_y = m_shape1.m_circle.m_centerPos.m_y;
    start.m_radius = m_shape1.m_circle.m_radius;
    clCircle2D end;
    end.m_centerPos.m_x = m_shape2.m_circle.m_centerPos.m_x;
    end.m_centerPos.m_y = m_shape2.m_circle.m_centerPos.m_y;
    end.m_radius = m_shape2.m_circle.m_radius;
    grCollSegmentEx segment;
    float rate = m_unk8;
    lineWork->m_collision->getSegment(&segment, lineWork->m_collisionLine, 0);
    int result = fn_80132468(this, &start, &end, &segment.m_segment, &rate);
    if (result) {
        m_unk8 = rate;
        Vec2f normal = m_unk378 - m_unk370;
        if ((float)__fabs(normal.m_y) < 0.00001f) {
            if (normal.m_x < 0.0f) {
                updateTouchLine(2, lineWork, rate);
            } else {
                updateTouchLine(1, lineWork, rate);
            }
        } else if ((float)__fabs(normal.m_x) < 0.00001f) {
            if (normal.m_y < 0.0f) {
                updateTouchLine(0, lineWork, rate);
            } else {
                updateTouchLine(3, lineWork, rate);
            }
        } else if ((float)__fabs(normal.m_y / normal.m_x) < 1.0f) {
            if (normal.m_x > 0.0f) {
                updateTouchLine(1, lineWork, rate);
            } else {
                updateTouchLine(2, lineWork, rate);
            }
        } else {
            if (normal.m_y > 0.0f) {
                updateTouchLine(3, lineWork, rate);
            } else {
                updateTouchLine(0, lineWork, rate);
            }
        }
    }
    return result;
}

int grCollisionTestCircle::testCollisionCompound(const grCollisionLineWork* lineWork) {
    return grCollisionTestCircle::testCollisionNotMove(lineWork);
}

static inline float vecDot(const Vec2f& lhs, const Vec2f& rhs) {
    return lhs.m_x * rhs.m_x + lhs.m_y * rhs.m_y;
}

static inline float vecLengthSq(const Vec2f& v) {
    return v.m_x * v.m_x + v.m_y * v.m_y;
}

// HYPOTHESIS: the first rate in [0, 1] at which the circle, moving linearly from start to end, touches the segment
// from its normal side; past either end of the segment it falls back to the circle-to-point test with that end.
// Stores the rate, the touched point (m_unk370) and the circle center at the touch (m_unk378); returns 1 on a hit.
extern "C" int fn_80132468(grCollisionTestCircle* test, const clCircle2D* start, const clCircle2D* end,
                           const clSegment2D* segment, float* rate) {
    Vec2f dir = segment->m_p1Pos - segment->m_p0Pos;
    Vec2f move = end->getCenterPos() - start->getCenterPos();
    Vec2f startPos = start->getCenterPos();
    float length = dir.length();
    Vec2f normal(-dir.m_y, dir.m_x);
    dir.normalize();
    normal.normalize();
    float dist = vecDot(normal, startPos - segment->m_p0Pos);
    if (dist < 0.0f) {
        return 0;
    }
    float approach = vecDot(normal, move);
    if (approach > 0.0f) {
        return 0;
    }
    int hit = 0;
    float t = (dist - start->m_radius) / ((end->m_radius + -approach) - start->m_radius);
    if (0.0f <= t && t <= 1.0f) {
        Vec2f rel = startPos + move * t - segment->m_p0Pos;
        float along = vecDot(rel, dir);
        if (along > length) {
            hit = fn_80132938(test, start, end, &segment->m_p1Pos, rate);
            test->m_unk370 = segment->m_p1Pos;
            test->m_unk378 = startPos + move * *rate;
        } else if (along < 0.0f) {
            hit = fn_80132938(test, start, end, &segment->m_p0Pos, rate);
            test->m_unk370 = segment->m_p0Pos;
            test->m_unk378 = startPos + move * *rate;
        } else {
            hit = 1;
            Vec2f center = startPos + move * t;
            *rate = t;
            float depth = -vecDot(rel, normal);
            test->m_unk378 = center;
            test->m_unk370 = center + normal * depth;
        }
    }
    return hit;
}

// HYPOTHESIS: solves for the first rate in [0, 1] at which the circle, its center and radius moving linearly from
// start to end, touches the point; stores it in rate and returns 1 when there is one.
extern "C" int fn_80132938(grCollisionTestCircle* test, const clCircle2D* start, const clCircle2D* end, const Vec2f* point,
                           float* rate) {
    Vec2f startPos = start->getCenterPos();
    Vec2f endPos = end->getCenterPos();
    float startRadius = start->m_radius;
    float radiusDelta = end->m_radius - startRadius;
    Vec2f move = endPos - startPos;
    int hit = false;
    float a = vecLengthSq(move) - radiusDelta * radiusDelta;
    float b = vecDot(move, startPos - *point) - radiusDelta * startRadius;
    float c = vecLengthSq(startPos - *point) - startRadius * startRadius;
    if ((float)__fabs(a) < 1.1920929e-7f) {
        if ((float)__fabs(b) > 0.00001f) {
            float t = -c / (2.0f * b);
            // HYPOTHESIS: the range check reads the caller's rate, not t (the load is from the pointer).
            if (0.0f <= *rate && *rate <= 1.0f) {
                *rate = t;
                hit = true;
            }
        }
    } else {
        float discriminant = b * b - a * c;
        if (discriminant >= 0.0f) {
            float t = (-b - mtSqrtf(discriminant)) / a;
            if (t >= 0.0f && t <= 1.0f) {
                hit = true;
                *rate = t;
            }
        }
    }
    return hit;
}
