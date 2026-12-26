#include "nw4r/math/math_arithmetic.h"
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_controller_ai_param.h>
#include <cm/cm_subject.h>
#include <math.h>
#include <mt/mt_ps_minmax.h>
#include <types.h>

extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;

// How much the ranges of the subjects grow, by the number of subjects.
static float s_rangeScales[5] = { 0.0f, 1.5f, 1.32f, 1.16f, 1.0f };

static inline float getRangeScale(u32 count) {
    return (count < 5 ? s_rangeScales[count] : 1.0f) * g_cmAIController->unk138->m_tiltThreshold;
}

// BYTES: as psMin / psMax, but the difference and the result share a register (the same form as in
// st_operator_appearance_fighter.h).
static inline float psMinInPlace(register float a, register float b) {
    register float result;
    // clang-format off
    asm {
        ps_sub result, a, b
        ps_sel result, result, b, a
    }
    // clang-format on
    return result;
}

static inline float psMaxInPlace(register float a, register float b) {
    register float result;
    // clang-format off
    asm {
        ps_sub result, a, b
        ps_sel result, result, a, b
    }
    // clang-format on
    return result;
}

static inline float clampValue(float value, float low, float high) {
    float limited = nw4r::math::FSelect(value - low, value, low);
    return nw4r::math::FSelect(limited - high, high, limited);
}

// Keeps a point inside the limits.
static inline void clampPoint(Vec3f* point, const Rect2D* limit) {
    point->m_x = clampValue(point->m_x, limit->m_left, limit->m_right);
    point->m_y = clampValue(point->m_y, limit->m_down, limit->m_up);
}

// The distance from which the camera sees the whole range, between the limits of the stage.
static inline float getRangeDistance(float minX, float minY, float maxX, float maxY, float fovy, float aspect) {
    float size = 2.0f * static_cast<float>(tan(0.5f * fovy));
    float distanceX = (maxX - minX) / (size * aspect);
    float distanceY = (maxY - minY) / size;
    float distance = distanceX > distanceY ? distanceX : distanceY;
    CameraController* controller = CameraController::getInstance();
    // HYPOTHESIS: the stage parameter header calls these two slots rotation factors; they limit the distance here.
    distance = nw4r::math::FSelect(distance - controller->m_stageCameraParam.m_verticalRotationFactor, distance, controller->m_stageCameraParam.m_verticalRotationFactor);
    return nw4r::math::FSelect(distance - controller->m_stageCameraParam.m_horizontalRotationFactor, controller->m_stageCameraParam.m_horizontalRotationFactor, distance);
}

void cmCameraParam::clear() {
    m_pos.m_x = 0.0f;
    m_pos.m_y = 10.0f;
    m_pos.m_z = 0.0f;
    m_targetPos.m_x = 0.0f;
    m_targetPos.m_y = 10.0f;
    m_targetPos.m_z = 0.0f;
    m_eye.m_x = 0.0f;
    m_eye.m_y = 8.241425f;
    m_eye.m_z = 90.0f;
    m_targetEye.m_x = 0.0f;
    m_targetEye.m_y = 8.241425f;
    m_targetEye.m_z = 90.0f;
    m_fovy = m_targetFovy = 38.0f;
    unk38 = true;
}

static inline bool isFinite(float value) {
    union {
        float f;
        struct {
            u32 sign : 1;
            u32 exponent : 8;
            u32 mantissa : 23;
        };
    } bits;
    bits.f = value;
    bool finite = true;
    if (bits.exponent == 0xFF) {
        finite = false;
    }
    return finite;
}

// Finds the range that shows the subjects of the camera.
void cmCameraParam::getViewRangeNormal(cmViewRange* out, const Rect2D* limit) {
    typedef nw4r::ut::LinkList<cmSubject, 0> SubjectList;
    float minX;
    float minY;
    float maxX;
    float maxY;
    float highY;
    float lowY;
    u32 count = 0;
    int numFocus = 0;
    SubjectList* subjects = &lbl_8049DEDC;
    for (SubjectList::Iterator it = subjects->GetBeginIter(); it != subjects->GetEndIter(); ++it) {
        if (it->m_isLoupeTarget) {
            count++;
        }
    }
    if (count != 0) {
        if (!unk38) {
            count = 1;
        }
        float scale = getRangeScale(count);
        CameraController::getInstance()->m_rangeScale = scale;
        minX = minY = 3.4028235e38f;
        maxX = maxY = -3.4028235e38f;
        highY = -3.4028235e38f;
        lowY = 3.4028235e38f;
        count = 0;
        numFocus = 0;
        for (SubjectList::Iterator it = subjects->GetBeginIter(); it != subjects->GetEndIter(); ++it) {
            if (!it->m_isLoupeTarget) {
                continue;
            }
            if (!unk38 && it->m_stateB == 0) {
                continue;
            }
            count++;
            Vec3f pos;
            pos = it->m_pos;
            Rect2D range;
            range.m_left = it->m_range.m_left;
            range.m_right = it->m_range.m_right;
            range.m_up = it->m_range.m_up;
            range.m_down = it->m_range.m_down;
            if (!(isFinite(pos.m_x) && isFinite(pos.m_y) && isFinite(pos.m_z))) {
                pos.m_x = 0.0f;
                pos.m_y = 0.0f;
                pos.m_z = 0.0f;
            }
            clampPoint(&pos, limit);
            Vec3f min;
            Vec3f max;
            min.m_x = pos.m_x + range.m_left * scale;
            max.m_x = pos.m_x + range.m_right * scale;
            max.m_y = pos.m_y + range.m_up * scale;
            min.m_y = pos.m_y + range.m_down * scale;
            clampPoint(&min, limit);
            clampPoint(&max, limit);
            float bottom = min.m_y;
            float top = max.m_y;
            minX = psMinInPlace(minX, min.m_x);
            minY = psMinInPlace(minY, bottom);
            maxX = psMaxInPlace(maxX, max.m_x);
            maxY = psMaxInPlace(maxY, top);
            if (it->m_stateB == 3 || it->m_stateB == 2) {
                lowY = psMinInPlace(lowY, bottom);
                highY = psMaxInPlace(highY, top);
                numFocus++;
            }
        }
    }
    if (count == 0) {
        Vec3f center;
        if (unk38) {
            Vec3f stageCenter;
            stageCenter = g_cmAIController->unk138->m_centerPos;
            center = stageCenter;
        } else {
            center = m_targetPos;
        }
        minX = center.m_x - 40.0f;
        minY = center.m_y - 40.0f;
        maxX = 40.0f + center.m_x;
        maxY = 40.0f + center.m_y;
    }
    double depth = __fabs(m_eye.m_z);
    float distance = depth;
    if (numFocus > 0) {
        float height = distance * static_cast<float>(tan(0.017453292f * (0.5f * m_fovy)));
        lowY -= 0.38f * height;
        highY += 0.1f * height;
        float below = -(psMaxInPlace(lowY, limit->m_down) - minY);
        float above = psMinInPlace(highY, limit->m_up) - maxY;
        above = psMinInPlace(above, 10.0f);
        below = psMinInPlace(below, 40.0f);
        above = psMaxInPlace(0.8f * below, above);
        if (above > 0.0f) {
            maxY = psMinInPlace(maxY + above, limit->m_up);
        }
        if (below > 0.0f) {
            minY = psMaxInPlace(minY - below, limit->m_down);
        }
    }
    out->m_range.m_left = minX;
    out->m_range.m_bottom = minY;
    out->m_range.m_right = maxX;
    out->m_range.m_top = maxY;
    out->m_count = count;
    out->m_distance = distance;
}

void cmCameraParam::updateFovyNormal(float fovy, float rate) {
    m_targetFovy = fovy;
    m_fovy = m_fovy + rate * (fovy - m_fovy);
}

// Calculates the distance from which the camera sees the whole range, between the limits of the stage.
void cmCameraParam::getDistNormal(cmViewRange* range, float aspect) {
    float angle = 0.017453292f * (0.5f * m_targetFovy);
    float tangent = static_cast<float>(tan(angle));
    float distanceY = (range->m_range.m_top - range->m_range.m_bottom) / (2.0f * tangent);
    float tangentX = static_cast<float>(tan(angle));
    float distanceX = (range->m_range.m_right - range->m_range.m_left) / (aspect * (2.0f * tangentX));
    float distance = distanceX > distanceY ? distanceX : distanceY;
    CameraController* controller = CameraController::getInstance();
    // HYPOTHESIS: the stage parameter header calls these two slots rotation factors; they limit the distance here.
    float overMin = distance - controller->m_stageCameraParam.m_verticalRotationFactor;
    float limited = nw4r::math::FSelect(overMin, distance, controller->m_stageCameraParam.m_verticalRotationFactor);
    limited = nw4r::math::FSelect(limited - controller->m_stageCameraParam.m_horizontalRotationFactor,
                                  controller->m_stageCameraParam.m_horizontalRotationFactor, limited);
    range->m_distance = limited;
}

// Finds the range that shows all targets, with room above and below them where the limits allow it.
void cmCameraParam::calcViewRangeTargets(cmViewRange* out, u32 count, const Vec3f* positions, const Rect2D* ranges,
                                         const Rect2D* limit, float fovy, float aspect) {
    if (count == 0 || positions == NULL || ranges == NULL) {
        return;
    }
    float scale = getRangeScale(count);
    float above;
    float below;
    float minX;
    float minY;
    float maxX;
    float maxY;
    minX = minY = 3.4028235e38f;
    maxX = maxY = -3.4028235e38f;
    for (u32 i = 0; i < count; i++) {
        Vec3f min;
        Vec3f max;
        Vec3f pos = positions[i];
        clampPoint(&pos, limit);
        min.m_x = pos.m_x + scale * ranges[i].m_left;
        max.m_x = pos.m_x + scale * ranges[i].m_right;
        max.m_y = pos.m_y + scale * ranges[i].m_up;
        min.m_y = pos.m_y + scale * ranges[i].m_down;
        clampPoint(&min, limit);
        clampPoint(&max, limit);
        minX = psMinInPlace(minX, min.m_x);
        minY = psMinInPlace(minY, min.m_y);
        maxX = psMaxInPlace(maxX, max.m_x);
        maxY = psMaxInPlace(maxY, max.m_y);
    }
    float distance = getRangeDistance(minX, minY - 40.0f, maxX, maxY + 32.0f, fovy, aspect);
    distance *= 0.9f;
    float height = distance * static_cast<float>(tan(0.5f * fovy));
    float roomBelow = minY - limit->m_down;
    float roomAbove = limit->m_up - maxY;
    below = psMinInPlace(psMinInPlace(0.38f * height, roomBelow), 40.0f);
    above = psMinInPlace(psMinInPlace(0.1f * height, roomAbove), 10.0f);
    if (above < 0.8f * below) {
        above = 0.8f * below;
        below = psMinInPlace(below, roomBelow);
    }
    // HYPOTHESIS: the original calculates this distance and does not use it.
    getRangeDistance(minX, minY - below, maxX, maxY + above, fovy, aspect);
    if (above > 0.0f) {
        maxY = psMinInPlace(maxY + above, limit->m_up);
    }
    if (below > 0.0f) {
        minY = psMaxInPlace(minY - below, limit->m_down);
    }
    out->m_count = count;
    out->m_range.m_left = minX;
    out->m_range.m_bottom = minY;
    out->m_range.m_right = maxX;
    out->m_range.m_top = maxY;
    out->m_distance = getRangeDistance(minX, minY, maxX, maxY, fovy, aspect);
}
