// BYTES: getViewRangeRect scales and adds its corner rays in paired singles into fresh registers.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST // BYTES: updateMeleeFix loads both left halves of its sums first.
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS // BYTES: getEyeShiftNormal subtracts its two eye vectors with a register per half.
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera.h>
#include <gm/gm_global.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector_old.h>
#include <nw4r/math/math_triangular.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/ut/ut_LinkList.h>
#include <sr/sr_common.h>
#include <types.h>

extern const float lbl_805A1EA4;
extern const float lbl_805A1EB4;
extern const float lbl_805A1EBC;
extern const float lbl_805A1EC0;
extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;

cmAIController* g_cmAIController;

// HYPOTHESIS: one table holds both default blocks (the constructor addresses the second from the first).
static struct {
    cmAIController::DefaultParam m_param;
    cmAIController::DefaultParam2 m_param2;
} s_defaultParam = {
    { -30.0f, 5.0f, -7.0f, 17.5f, -17.5f, 0.0f, 0.0682f, 60.0f, 120.0f, 0.05f, 0.1f, 120.0f, 900.0f,
      0.15f, 30.0f, 0.1f, 0.2f, 60.0f, 0.1f, 0.001f, 0.1f, 1.0f, 1.0f, 0.6f, 0.6f },
    { 0.02f, 1.0f, 0.14f, 1200.0f, -0.2f, 1.2f },
};

// BYTES: the sum replaces the loaded halves of the vector (Vec3fAdd in this unit puts it in registers of its own).
static inline void moveBy(register Vec3f* v, register const Vec3f* shift) {
    register float shiftZ, shiftXY, z, xy;
    // clang-format off
    asm {
        psq_l xy, Vec3f.m_x(v), 0, 0
        psq_l shiftXY, Vec3f.m_x(shift), 0, 0
        psq_l z, Vec3f.m_z(v), 1, 0
        psq_l shiftZ, Vec3f.m_z(shift), 1, 0
        ps_add xy, xy, shiftXY
        ps_add z, z, shiftZ
        psq_st xy, Vec3f.m_x(v), 0, 0
        psq_st z, Vec3f.m_z(v), 1, 0
    }
    // clang-format on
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

// HYPOTHESIS: the angle (radians) that the horizontal middle of the range of the subjects demands; clamped between the limits.
float cmAIController::getXZAngle(const Range* range) {
    Vec3f center;
    if (unk138) {
        center.m_x = unk138->m_centerPos.m_x;
        center.m_y = unk138->m_centerPos.m_y;
        center.m_z = unk138->m_centerPos.m_z;
    } else {
        center.m_x = 0.0f;
        center.m_y = 0.0f;
        center.m_z = 0.0f;
    }
    Vec3f offset(m_devilOffset, 0.0f);
    float mid = 0.5f * (range->m_min.m_x + range->m_max.m_x);
    moveBy(&center, &offset);
    float speed;
    if (unk138) {
        // HYPOTHESIS: the stage parameter header names this slot m_minZ; it scales the angle here.
        speed = unk138->m_minZ;
    } else {
        speed = 0.2f;
    }
    if (unk94_80) {
        speed = 0.0f;
    }
    float angle = -(lbl_805A1EA4 * (speed * (mid - center.m_x)));
    float low;
    float high;
    if (unk94_04) {
        high = unk184;
        low = -high;
    } else {
        low = lbl_805A1EA4 * unkBC.unk[4];
        high = lbl_805A1EA4 * unkBC.unk[3];
    }
    angle = nw4r::math::FSelect(angle - low, angle, low);
    return nw4r::math::FSelect(angle - high, high, angle);
}

void cmAIController::getAtShiftNormal(cmCameraParam* param, const void* range, float rate) {
    const RangeInfo* info = static_cast<const RangeInfo*>(range);
    float span;
    if (info->m_valid != 0) {
        Vec2f size;
        size = info->m_range.m_max - info->m_range.m_min;
        span = psMaxInPlace(size.m_x, size.m_y);
        if (unk94_40) {
            CameraController* controller = CameraController::getInstance();
            float width = controller->m_stageCameraBounds.m_right - controller->m_stageCameraBounds.m_left;
            float height = controller->m_stageCameraBounds.m_up - controller->m_stageCameraBounds.m_down;
            span = psMinInPlace(span, psMinInPlace(width, height));
        }
    } else {
        span = 99999.0f;
    }
    Vec2f toTarget;
    toTarget.m_x = param->m_targetPos.m_x - param->m_pos.m_x;
    toTarget.m_y = param->m_targetPos.m_y - param->m_pos.m_y;
    float shiftRate;
    if (span > unkBC.unk[12]) {
        shiftRate = unkBC.unk[10];
    } else if (span < unkBC.unk[11]) {
        shiftRate = unkBC.unk[9];
    } else {
        shiftRate = unkBC.unk[9] + (unkBC.unk[10] - unkBC.unk[9]) * ((span - unkBC.unk[11]) / (unkBC.unk[12] - unkBC.unk[11]));
    }
    float diff;
    const float low = 0.0001f;
    // MATCH-ONLY: the const reference keeps the upper limit in its own register
    const float& high = 1.0f;
    float factor = shiftRate * rate;
    diff = factor - low;
    float result = nw4r::math::FSelect(diff, factor, low);
    diff = result - high;
    result = nw4r::math::FSelect(diff, high, result);
    param->m_pos.m_x += toTarget.m_x * result;
    param->m_pos.m_y += toTarget.m_y * result;
}

void cmAIController::getEyeShiftNormal(cmCameraParam* param, void* state, float rate) {
    EyeShiftState* shift = static_cast<EyeShiftState*>(state);
    Vec3f delta;
    delta = param->m_targetEye - param->m_eye;
    Vec3f step;
    if (unk94_80 == 1) {
        float factor = unkBC.unk[13] * rate;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        float diff = param->m_targetEye.m_z - param->m_eye.m_z;
        param->m_eye.m_z += diff * factor;
        param->m_eye.m_x = param->m_pos.m_x + (param->m_targetEye.m_x - param->m_targetPos.m_x);
        param->m_eye.m_y = param->m_pos.m_y + (param->m_targetEye.m_y - param->m_targetPos.m_y);
        return;
    }
    float speedScale = unk95_80 ? 0.2f : 1.0f;
    u32 limit = unk95_80 ? 30 : 0;
    if (delta.m_z < 0.0f) {
        switch (shift->m_mode) {
        case 1:
            shift->m_mode = 2;
            shift->m_count = 0;
            break;
        case 2:
            shift->m_count++;
            if (shift->m_count > limit) {
                shift->m_mode = 0;
            }
            break;
        }
    } else {
        shift->m_mode = 1;
    }
    if (shift->m_mode != 2) {
        shift->m_count = 0;
        if (shift->m_mode == 0) {
            rate = rate * speedScale;
        }
        float factor = unkBC.unk[13] * rate;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        Vec3fAdd(&param->m_eye, &param->m_eye, &(delta * factor));
    } else {
        float factor = unkBC.unk[13] * (rate * speedScale);
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        step = delta * factor;
        if (limit != shift->m_count) {
            step.m_z *= 1.0f / (float)(30 - shift->m_count);
        }
        moveBy(&param->m_eye, &step);
    }
}

// HYPOTHESIS: the angle (radians) that the eye y position demands to keep the range of the subjects in view.
float cmAIController::getYAngle(const Range* range, int disabled) {
    if (disabled != 0) {
        return 0.0f;
    }
    cmStageParam* stage = unk138;
    float base = 0.0f;
    if (stage) {
        base = stage->m_fighterBubbleBufferMultiplier;
    }
    if (unk94_20) {
        return base;
    }
    if (unk94_80) {
        base = 0.0f;
    }
    Vec3f center;
    if (stage) {
        center.m_x = stage->m_centerPos.m_x;
        center.m_y = stage->m_centerPos.m_y;
        center.m_z = stage->m_centerPos.m_z;
    } else {
        center.m_x = 0.0f;
        center.m_y = 0.0f;
        center.m_z = 0.0f;
    }
    Vec3f offset(m_devilOffset, 0.0f);
    Vec2f size = range->m_max - range->m_min;
    moveBy(&center, &offset);
    float span = psMaxInPlace(size.m_x, size.m_y);
    float scale;
    if (unk138) {
        scale = unk138->m_maxZ;
    } else {
        scale = 0.15f;
    }
    if (unk94_80) {
        scale = 0.0f;
    }
    float t;
    if (span >= unkBC.unk[8]) {
        t = unkBC.unk[6];
    } else if (span <= unkBC.unk[7]) {
        t = unkBC.unk[5];
    } else {
        t = unkBC.unk[5] + (unkBC.unk[6] - unkBC.unk[5]) * ((span - unkBC.unk[7]) / (unkBC.unk[8] - unkBC.unk[7]));
    }
    float sum = (range->m_min.m_y - center.m_y) + (range->m_max.m_y - center.m_y);
    float mid = center.m_y + sum * (0.5f - t);
    mid += unkBC.unk[0];
    float angle = -(lbl_805A1EA4 * (scale * mid));
    float high = lbl_805A1EA4 * unkBC.unk[1];
    float low = lbl_805A1EA4 * unkBC.unk[2];
    float diff = angle - low;
    float result = nw4r::math::FSelect(diff, angle, low);
    diff = result - high;
    result = nw4r::math::FSelect(diff, high, result);
    return result + base;
}

// HYPOTHESIS: the camera distance the eye is kept from at least: the stage's value (or 260) and the user's minimum.
inline float cmAIController::getMinDistance() const {
    float distance = 260.0f;
    if (!unk94_80 && unk138) {
        distance = unk138->m_verticalRotationFactor;
    }
    if (distance < m_userDistMin) {
        distance = m_userDistMin;
    }
    return distance;
}

// HYPOTHESIS: places the target of the position and of the eye so that the range of the subjects fills the view
// (aspect, xScale and yScale are the screen shape factors of the callers).
void cmAIController::getEyeAtTargetNormal(float aspect, float xScale, float yScale, cmCameraParam* param,
                                          const Range* range, const Rect2D* bounds) {
    float yAngle;
    float ratioX;
    float offsetY;
    float ratioY;
    float width;
    float offsetX;
    float boundsRatio;
    float sizeX;
    CameraController* controller = CameraController::getInstance();
    yAngle = getYAngle(range, controller->unk44 & 1);
    float halfFov = lbl_805A1EA4 * param->m_fovy * 0.5f;
    float lower = halfFov - yAngle;
    float upper = halfFov + yAngle;
    float above = yScale * (float)tan(upper);
    float height = above + yScale * (float)tan(lower);
    float sizeY = range->m_max.m_y - range->m_min.m_y;
    ratioY = sizeY / height;
    boundsRatio = (bounds->m_up - bounds->m_down) / height;
    offsetY = yScale * (ratioY * (float)tan(yAngle));
    param->m_targetPos.m_y = offsetY + (range->m_max.m_y - ratioY * above);
    float xzAngle = getXZAngle(range);
    halfFov = lbl_805A1EA4 * param->m_fovy * 0.5f;
    float leftAngle = halfFov - xzAngle;
    float right = halfFov + xzAngle;
    float left = xScale * (aspect * (float)tan(leftAngle));
    width = left + xScale * (aspect * (float)tan(right));
    sizeX = range->m_max.m_x - range->m_min.m_x;
    ratioX = sizeX / width;
    offsetX = xScale * (aspect * (ratioX * (float)tan(xzAngle)));
    param->m_targetPos.m_x = (range->m_max.m_x - ratioX * left) - offsetX;
    param->m_targetPos.m_z = 0.0f;
    float distance = ratioX;
    if (ratioY > ratioX) {
        distance = ratioY;
    }
    if (distance < getMinDistance()) {
        distance = getMinDistance();
    }
    // HYPOTHESIS: the stage parameter header names this slot m_horizontalRotationFactor; it limits the distance here.
    float maxDistance = unk138->m_horizontalRotationFactor;
    if (distance > maxDistance) {
        distance = maxDistance;
    }
    if (ratioY < distance) {
        float ratio = psMinInPlace(distance, boundsRatio);
        offsetY = yScale * (ratio * (float)tan(yAngle));
    }
    if (unk94_80 == 1) {
        param->m_targetEye.m_x = param->m_targetPos.m_x;
        param->m_targetEye.m_z = param->m_targetPos.m_z + distance;
        if (unk94_20) {
            param->m_targetEye.m_y = param->m_targetPos.m_y - offsetY;
        } else {
            param->m_targetEye.m_y = param->m_targetPos.m_y;
        }
    } else {
        param->m_targetEye.m_x = param->m_targetPos.m_x + offsetX;
        param->m_targetEye.m_y = param->m_targetPos.m_y - offsetY;
        param->m_targetEye.m_z = param->m_targetPos.m_z + distance;
    }
}

// HYPOTHESIS: puts the internal camera back to the stage's start view (the Kumite stage setup calls it): the eye is
// the stage's camera centre and the position sits where the field of view reaches the stage depth.
void cmAIController::resetInternalCameraParam() {
    CameraController* controller = CameraController::getInstance();
    m_internalParam.clear();
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::MeleeFixed) {
        cmStageParamFixed* fixed = &controller->m_stageCameraParamFixed;
        if (fixed) {
            float verticalAngle = fixed->m_verticalAngle;
            float vertical = lbl_805A1EA4 * verticalAngle;
            float horizontalAngle = fixed->m_horizontalAngle;
            float horizontal = lbl_805A1EA4 * horizontalAngle;
            Vec3f center;
            center = fixed->m_centerPos;
            float depth = center.m_z;
            float shiftX = depth * (nw4r::math::SinRad(horizontal) / nw4r::math::CosRad(horizontal));
            float shiftY = -1.0f * (depth * (nw4r::math::SinRad(vertical) / nw4r::math::CosRad(vertical)));
            m_internalParam.m_pos = center + Vec3f(-shiftX, -shiftY, -depth);
            m_internalParam.m_eye = center;
            m_internalParam.m_fovy = fixed->m_fov;
        }
    } else {
        cmStageParam* stage = &controller->m_stageCameraParam;
        if (stage) {
            float angle;
            float distance = stage->m_verticalRotationFactor;
            angle = stage->m_fighterBubbleBufferMultiplier;
            if (unk8 != 1) {
                distance *= 4.0f;
            }
            float shift = -1.0f * (distance * (nw4r::math::SinRad(angle) / nw4r::math::CosRad(angle)));
            Vec3f center;
            center = stage->m_centerPos;
            m_internalParam.m_pos = center;
            m_internalParam.m_eye = center + Vec3f(0.0f, shift, distance);
            float fov = stage->m_48;
            m_internalParam.m_fovy = lbl_805A1EB4 * fov;
        }
    }
    m_internalParam.m_targetPos = m_internalParam.m_pos;
    m_internalParam.m_targetEye = m_internalParam.m_eye;
    m_internalParam.m_targetFovy = m_internalParam.m_fovy;
}

extern "C" cmQuake* fn_8009D2DC();

static inline Vec2f cmQuakeShake(cmQuake* quake) {
    Vec2f shake(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
    return shake;
}

// HYPOTHESIS: puts the shake of the current quake, scaled to the world size of a screen pixel at the given
// distance, in the camera's second offset. atFlag set uses the middle of the stage blend instead of the distance.
void cmAIController::setQuakeAtOffset(float distance, float fov, int atFlag) {
    cmQuake* quake = fn_8009D2DC();
    if ((static_cast<s32>(quake->unk10) >> 24) == 0) {
        m_cameraManager->m_cameras[0].m_0x9C = Vec3f(0.0f, 0.0f, 0.0f);
        return;
    }
    Vec2f shake = cmQuakeShake(quake);
    float shakeY = shake.m_y;
    float shakeX = shake.m_x;
    float t = distance * (float)tan(0.5f * (lbl_805A1EA4 * fov));
    float unitX = t / 320.0f;
    float unitY = t / 240.0f;
    float scaledX = unitX * m_aspect;
    float blend;
    if (atFlag != 0) {
        blend = 0.5f;
    } else {
        float range = unk138->m_horizontalRotationFactor - getMinDistance();
        if (range < 0.001f) {
            blend = 0.875f;
        } else {
            blend = (distance - getMinDistance()) / range;
        }
    }
    float low = nw4r::math::FSelect(blend - 0.0f, blend, 0.0f);
    float high = nw4r::math::FSelect(low - 1.0f, 1.0f, low);
    float x = (unkBC.unk[22] + high * (unkBC.unk[24] - unkBC.unk[22])) * (shakeX * scaledX);
    float y = (unkBC.unk[21] + high * (unkBC.unk[23] - unkBC.unk[21])) * (shakeY * unitY);
    m_cameraManager->m_cameras[0].m_0x9C = Vec3f(x, y, 0.0f);
}

cmAIController* cmAIController::create() {
    if (!g_cmAIController) {
        g_cmAIController = new (Heaps::System) cmAIController();
    }
    return g_cmAIController;
}

cmAIController::cmAIController() {
    unk8 = 0;
    unk94_80 = false;
    unk94_40 = false;
    unk94_20 = false;
    unk94_10 = true;
    unk94_08 = true;
    unk94_04 = false;
    unk94_02 = false;
    unk94_01 = true;
    unk95_80 = true;
    m_devilOffset.m_x = 0.0f;
    m_devilOffset.m_y = 0.0f;
    unk17C = 0.0f;
    unk180 = 1.0f;
    unk184 = 0.0f;
    unk88 = 0;
    unk84 = 0;
    unk90 = 0;
    unk8C = 0;
    unkBC = s_defaultParam.m_param;
    unk120 = s_defaultParam.m_param2;
    unk138 = nullptr;
    unk13C = nullptr;
    unk140 = nullptr;
    m_aspect = gfCameraManager::getManager()->m_aspectRatio;
    m_param.clear();
    m_internalParam.clear();
    m_userRot.m_z = 0.0f;
    m_userRot.m_y = 0.0f;
    m_userRot.m_x = 0.0f;
    m_userPos.m_y = 0.0f;
    m_userPos.m_x = 0.0f;
    unk15C.m_left = -10.0f;
    unk15C.m_right = 10.0f;
    unk15C.m_up = 20.0f;
    unk15C.m_down = -20.0f;
    unk16C.m_left = -10.0f;
    unk16C.m_right = 10.0f;
    unk16C.m_up = 20.0f;
    unk16C.m_down = -20.0f;
    m_userDistMin = 0.0f;
    unk188.m_left = -3.4028235e38f;
    unk188.m_right = 3.4028235e38f;
    unk188.m_up = 3.4028235e38f;
    unk188.m_down = -3.4028235e38f;
}

cmAIController::~cmAIController() {
    g_cmAIController = NULL;
}

void cmAIController::reset() {
    unk88 = 0;
    unk8 = 0;
    unk84 = 0;
    unk90 = 0;
    unk8C = 0;
    unk17C = 0.0f;
    unk180 = 1.0f;
    unk184 = 0.0f;
    unk94_80 = false;
    unk94_10 = true;
    unk94_08 = true;
    unk94_40 = false;
    unk94_20 = false;
    unk94_04 = false;
    unk94_02 = false;
    unk94_01 = true;
    unk95_80 = true;
    m_devilOffset.m_x = 0.0f;
    m_devilOffset.m_y = 0.0f;
    m_userRot.m_z = 0.0f;
    m_userRot.m_y = 0.0f;
    m_userRot.m_x = 0.0f;
    m_userPos.m_y = 0.0f;
    m_userPos.m_x = 0.0f;
    m_userDistMin = 0.0f;
    m_param.clear();
    m_internalParam.clear();
    unk15C.m_left = -10.0f;
    unk15C.m_right = 10.0f;
    unk15C.m_up = 20.0f;
    unk15C.m_down = -20.0f;
    unk16C.m_left = -10.0f;
    unk16C.m_right = 10.0f;
    unk16C.m_up = 20.0f;
    unk16C.m_down = -20.0f;
    unk188.m_left = -3.4028235e38f;
    unk188.m_right = 3.4028235e38f;
    unk188.m_up = 3.4028235e38f;
    unk188.m_down = -3.4028235e38f;
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    if (camera) {
        camera->init();
    }
    camera = gfCameraManager::getManager()->getCamera(1);
    if (camera) {
        camera->init();
        camera->m_aspect = 1.4848485f;
    }
}

void cmAIController::setUserOffset(const Vec3f& rot, const Vec2f& pos) {
    m_userRot = rot;
    m_userPos = pos;
}

void cmAIController::updateCameraPosTarget() {
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    m_param.m_pos = camera->m_targetPos;
    m_param.m_eye = camera->m_centerPos;
    m_internalParam.m_pos = m_param.m_pos;
    m_internalParam.m_eye = m_param.m_eye;
}

// Grows the box (lo, hi) by a point, from one subtraction each.
static inline void growBox(register Vec2f* lo, register Vec2f* hi, register const Vec2f* point) {
    register float hiDiff, hiPair, loDiff, pointPair, loPair;
    // clang-format off
    asm {
        psq_l loPair, 0(lo), 0, 0
        psq_l pointPair, 0(point), 0, 0
        psq_l hiPair, 0(hi), 0, 0
        ps_sub loDiff, loPair, pointPair
        ps_sub hiDiff, hiPair, pointPair
        ps_sel loPair, loDiff, pointPair, loPair
        ps_sel pointPair, hiDiff, hiPair, pointPair
        psq_st loPair, 0(lo), 0, 0
        psq_st pointPair, 0(hi), 0, 0
    }
    // clang-format on
}

static inline float getLengthSq(const Vec3f* v) {
    return v->m_x * v->m_x + v->m_y * v->m_y + v->m_z * v->m_z;
}

static inline float getAbsolute(float value) {
    double absolute = __fabs(value);
    return absolute;
}

// Moves the eye and its target so that the picture on the z = 0 plane stays inside the range; a picture larger than the
// range is centred on it.
void cmAIController::correctRangeEyeAt(Vec3f* eye, Vec3f* at, Rect2D* range, float fovy, float aspect, float xScale, float yScale) {
    Vec3f dir = *at - *eye;
    if (getLengthSq(&dir) <= 1.1920929e-7f) {
        return;
    }
    int missed = 0;
    float pitch = static_cast<float>(atan2(dir.m_y, -dir.m_z));
    float back = -dir.m_z;
    float side = -dir.m_x;
    float yaw = static_cast<float>(atan2(side, back));
    float depth = -eye->m_z;
    if (getAbsolute(pitch) > 0.7853982f || getAbsolute(yaw) > 0.7853982f) {
        return;
    }
    float tangent = static_cast<float>(tan(0.5f * fovy));
    float height = tangent * yScale;
    float width = tangent * aspect;
    width *= xScale;
    Vec3f corners[4];
    corners[0].m_x = -width;
    corners[0].m_y = height;
    corners[0].m_z = -1.0f;
    corners[1].m_x = width;
    corners[1].m_y = height;
    corners[1].m_z = -1.0f;
    corners[2].m_x = -width;
    corners[2].m_y = -height;
    corners[2].m_z = -1.0f;
    corners[3].m_x = width;
    corners[3].m_y = -height;
    corners[3].m_z = -1.0f;
    for (int i = 0; i < 4; i++) {
        Vec3f* corner = &corners[i];
        vlRotateFix(corner, vlRotateAxis::X, pitch);
        vlRotateFix(corner, vlRotateAxis::Y, yaw);
        if (corner->m_z > -0.0001f) {
            missed |= 1 << i;
        } else {
            *corner = *corner * (depth / corner->m_z) + *eye;
        }
    }
    if (missed != 0) {
        return;
    }
    Vec2f lo;
    Vec2f hi;
    int num = 0;
    for (int i = 0; i < 4; i++) {
        if (!(missed & (1 << i))) {
            Vec2f point;
            point.m_x = corners[i].m_x;
            point.m_y = corners[i].m_y;
            if (num == 0) {
                hi = point;
                lo = point;
            } else {
                growBox(&lo, &hi, &point);
            }
            num++;
        }
    }
    Vec3f shift(0.0f, 0.0f, 0.0f);
    float rangeWidth = range->m_right - range->m_left;
    float rangeHeight = range->m_up - range->m_down;
    float viewWidth = hi.m_x - lo.m_x;
    float viewHeight = hi.m_y - lo.m_y;
    float left = range->m_left - lo.m_x;
    float right = range->m_right - hi.m_x;
    float down = range->m_down - lo.m_y;
    float up = range->m_up - hi.m_y;
    if (viewWidth >= rangeWidth) {
        shift.m_x = 0.5f * (left + right);
    } else if (left > 0.0f) {
        shift.m_x = left;
    } else if (right < 0.0f) {
        shift.m_x = right;
    }
    if (viewHeight >= rangeHeight) {
        shift.m_y = 0.5f * (down + up);
    } else if (down > 0.0f) {
        shift.m_y = down;
    } else if (up < 0.0f) {
        shift.m_y = up;
    }
    moveBy(eye, &shift);
    moveBy(at, &shift);
}

void cmAIController::resetDevilOffset() {
    m_devilOffset.m_y = 0.0f;
    m_devilOffset.m_x = 0.0f;
}

void cmAIController::accDevilOffset(Vec2f* offset) {
    m_devilOffset.m_x += offset->m_x;
    m_devilOffset.m_y += offset->m_y;
}

void cmAIController::setUserDistMin(float distance) {
    m_userDistMin = distance;
}

void cmAIController::setCameraParam(const float* param) {
    float value24;
    float value23;
    float value22;
    float value21;
    float value20;
    float value19;
    float value18;
    float value17;
    float value16;
    float value15;
    float value14;
    float value13;
    float value12;
    float value11;
    float value10;
    float value9;
    float value8;
    float value7;
    float value6;
    float value5;
    float value4;
    float value3;
    float value2;
    float value1;
    float value0;
    value0 = param[4];
    value1 = param[0];
    value2 = param[1];
    value3 = param[2];
    value4 = param[3];
    value5 = param[5];
    value6 = param[6];
    value7 = param[7];
    value8 = param[8];
    value9 = param[9];
    value10 = param[10];
    value11 = param[11];
    value12 = param[12];
    value13 = param[13];
    value14 = 38.0f;
    value15 = param[14];
    value16 = param[15];
    value17 = param[16];
    value18 = lbl_805A1EBC;
    value19 = param[17];
    value20 = param[18];
    value21 = param[19];
    value22 = param[20];
    value23 = param[21];
    value24 = param[22];
    unkBC.unk[0] = value0;
    unkBC.unk[1] = value1;
    unkBC.unk[2] = value2;
    unkBC.unk[3] = value3;
    unkBC.unk[4] = value4;
    unkBC.unk[5] = value5;
    unkBC.unk[6] = value6;
    unkBC.unk[7] = value7;
    unkBC.unk[8] = value8;
    unkBC.unk[9] = value9;
    unkBC.unk[10] = value10;
    unkBC.unk[11] = value11;
    unkBC.unk[12] = value12;
    unkBC.unk[13] = value13;
    unkBC.unk[14] = value14;
    unkBC.unk[15] = value15;
    unkBC.unk[16] = value16;
    unkBC.unk[17] = value17;
    unkBC.unk[18] = value18;
    unkBC.unk[19] = value19;
    unkBC.unk[20] = value20;
    unkBC.unk[21] = value21;
    unkBC.unk[22] = value22;
    unkBC.unk[23] = value23;
    unkBC.unk[24] = value24;
}

void cmAIController::normalUpdate(void* range, cmCameraParam* param, void* state, float aspect, float rate) {
    float speed = 1.0f;
    if (unk138) speed = unk138->m_speed;
    speed *= rate;
    getAtShiftNormal(param, range, speed);
    getEyeShiftNormal(param, state, speed);
    if (unk94_01) {
        CameraController* controller = CameraController::getInstance();
        Rect2D bounds;
        __memcpy(&bounds, &controller->unk158, sizeof(bounds));
        if (unk94_80) {
            float x = m_devilOffset.m_x;
            float y = m_devilOffset.m_y;
            bounds.m_left -= x;
            bounds.m_right -= x;
            bounds.m_up -= y;
            bounds.m_down -= y;
        }
        correctRangeEyeAt(&param->m_eye, &param->m_pos, &bounds, lbl_805A1EA4 * param->m_fovy, aspect, 1.0f, 1.0f);
    }
}


bool cmAIController::getViewRangeRect(Rect2D* rect, gfCamera* camera) {
    if (!camera) return false;
    float w = camera->m_tanHalfFovX;
    float h = camera->m_tanHalfFovY;
    Vec3f dirs[4] = {
        Vec3f(w, h, -1.0f),
        Vec3f(-w, h, -1.0f),
        Vec3f(w, -h, -1.0f),
        Vec3f(-w, -h, -1.0f),
    };
    for (u32 i = 0; i < 4; i++) {
        dirs[i].normalize();
    }
    Matrix view(true);
    Vec3f dir;
    Range range;
    Vec3f eye;
    Vec3f pos;
    static_cast<nw4r::math::_MTX34&>(view) = camera->m_inverseViewMatrix;
    eye.m_x = 0.0f;
    eye.m_y = 0.0f;
    eye.m_z = 0.0f;
    view.mulPos(&eye, &eye);
    bool first = true;
    for (u32 i = 0; i < 4; i++) {
        view.mulVec(&dirs[i], &dir);
        if (dir.m_z < 0.0f) {
            double absolute = __fabs(dir.m_z);
            float absZ = absolute;
            float t = eye.m_z / absZ;
            pos = eye + dir * t;
            if (first) {
                range.m_min.m_x = pos.m_x;
                first = false;
                range.m_min.m_y = pos.m_y;
                range.m_max.m_x = pos.m_x;
                range.m_max.m_y = pos.m_y;
            } else {
                if (range.m_min.m_x > pos.m_x) range.m_min.m_x = pos.m_x;
                if (range.m_max.m_x < pos.m_x) range.m_max.m_x = pos.m_x;
                if (range.m_min.m_y > pos.m_y) range.m_min.m_y = pos.m_y;
                if (range.m_max.m_y < pos.m_y) range.m_max.m_y = pos.m_y;
            }
        }
    }
    if (first) return false;
    rect->m_left = range.m_min.m_x;
    rect->m_right = range.m_max.m_x;
    rect->m_up = range.m_max.m_y;
    rect->m_down = range.m_min.m_y;
    return true;
}

// BYTES: Vec3f's operator*= with the register order of this blend.
static inline void scaleBy(register Vec3f* v, register float c) {
    register float z, xy, scaledXY, scaledZ;
    Vec3f result;
    register Vec3f* out = &result;
    // clang-format off
    asm {
        psq_l xy, Vec3f.m_x(v), 0, 0
        psq_l z, Vec3f.m_z(v), 1, 0
        ps_muls0 scaledXY, xy, c
        ps_muls0 scaledZ, z, c
        psq_st scaledXY, Vec3f.m_x(out), 0, 0
        psq_st scaledZ, Vec3f.m_z(out), 1, 0
    }
    // clang-format on
    *v = result;
}

// BYTES: the offset of the user reaches its variable as a copy through a reference (a word copy of a temporary); without the
// reference the compiler builds it in place. HYPOTHESIS: the original function between the two is not known.
static inline const Vec3f& passByReference(const Vec3f& v) {
    return v;
}

// Blends the offsets of the user in while a blend runs.
inline void cmAIController::blendUserOffset(Vec3f* shift, Vec3f* rot, float deltaFrame) {
    if (unk17C > 0.0f) {
        unk180 += deltaFrame / unk17C;
        if (unk180 >= 1.0f) {
            unk17C = 0.0f;
            unk180 = 1.0f;
        } else {
            float angleX = rot->m_x;
            if ((float)__fabs(angleX) > 3.1415927f) {
                int count = angleX / 3.1415927f;
                if (angleX < 0.0f) {
                    count--;
                } else {
                    count++;
                }
                angleX -= 6.2831855f * (count / 2);
            }
            rot->m_x = angleX;
            float angleY = rot->m_y;
            if ((float)__fabs(angleY) > 3.1415927f) {
                int count = angleY / 3.1415927f;
                if (angleY < 0.0f) {
                    count--;
                } else {
                    count++;
                }
                angleY -= 6.2831855f * (count / 2);
            }
            rot->m_y = angleY;
            scaleBy(shift, unk180);
            scaleBy(rot, unk180);
        }
    }
}

// The field of view of the stage in degrees.
inline float cmAIController::getStageFovy() {
    if (unk138) {
        float fov = unk138->m_48;
        return lbl_805A1EB4 * fov;
    }
    return 30.0f;
}

// The camera limits of the stage, inside the controller's own limits when it has any.
inline void cmAIController::getStageBounds(Rect2D* bounds) {
    CameraController* controller = CameraController::getInstance();
    if (unk94_02) {
        bounds->m_left = psMaxInPlace(controller->m_stageCameraBounds.m_left, unk188.m_left);
        bounds->m_right = psMinInPlace(controller->m_stageCameraBounds.m_right, unk188.m_right);
        bounds->m_up = psMinInPlace(controller->m_stageCameraBounds.m_up, unk188.m_up);
        bounds->m_down = psMaxInPlace(controller->m_stageCameraBounds.m_down, unk188.m_down);
    } else {
        bounds->m_left = controller->m_stageCameraBounds.m_left;
        bounds->m_right = controller->m_stageCameraBounds.m_right;
        bounds->m_up = controller->m_stageCameraBounds.m_up;
        bounds->m_down = controller->m_stageCameraBounds.m_down;
    }
}

// Finds the eye and the target that show the subjects.
inline void cmAIController::updateTarget(cmViewRange* range, cmCameraParam* param, float aspect, float xScale, float yScale) {
    param->updateFovyNormal(unkBC.unk[14], unkBC.unk[15]);
    Rect2D bounds;
    getStageBounds(&bounds);
    param->getViewRangeNormal(range, &bounds);
    param->getDistNormal(range, aspect);
    getEyeAtTargetNormal(aspect, xScale, yScale, param, reinterpret_cast<const Range*>(&range->m_range), &bounds);
    if (unk94_80) {
        float x = m_devilOffset.m_x;
        float y = m_devilOffset.m_y;
        bounds.m_left -= x;
        bounds.m_right -= x;
        bounds.m_up -= y;
        bounds.m_down -= y;
    }
    float fovy = param->m_targetFovy;
    correctRangeEyeAt(&param->m_targetEye, &param->m_targetPos, &bounds, lbl_805A1EA4 * fovy, aspect, xScale, yScale);
}

// Moves the camera and its internal copy (which always uses the 4:3 scale) towards the subjects.
void cmAIController::update(float deltaFrame) {
    CameraController* controller = CameraController::getInstance();
    unk138 = &controller->m_stageCameraParam;
    unk13C = &controller->m_stageCameraParamPaused;
    unk140 = &controller->m_stageCameraParamFixed;
    if (unk94_80) {
        controller->setRangeOffset(&m_devilOffset);
    } else {
        Vec2f offset(0.0f, 0.0f);
        controller->setRangeOffset(&offset);
    }
    if (unk94_10) {
        gfCamera* camera = &m_cameraManager->m_cameras[0];
        m_aspect = camera->m_aspect;
        m_param.m_pos = camera->m_targetPos;
        m_param.m_eye = camera->m_centerPos;
        m_param.m_pos.m_z = 0.0f;
        unkBC.unk[14] = getStageFovy();
        float cameraFov = camera->unkD0;
        m_param.unk38 = m_internalParam.unk38 = unk94_08;
        m_param.m_fovy = lbl_805A1EB4 * cameraFov;
        bool isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
        float xScale = 1.0f;
        float yScale = 0.85714287f;
        if (isWidescreen) {
            xScale = 0.875f;
            yScale = 1.0f;
        }
        cmViewRange range;
        cmViewRange internalRange;
        updateTarget(&range, &m_param, m_aspect, xScale, yScale);
        updateTarget(&internalRange, &m_internalParam, 1.4848485f, 0.875f, 0.85714287f);
        normalUpdate(&range, &m_param, &unk84, m_aspect, deltaFrame);
        normalUpdate(&internalRange, &m_internalParam, &unk8C, 1.4848485f, deltaFrame);
        if (unk8 == 1) {
            float scale = isWidescreen ? 1.0f : 1.1666666f;
            float scale2 = 1.1666666f;
            float angle = unk138->m_fighterBubbleBufferMultiplier;
            float distance = unk138->m_verticalRotationFactor;
            float shift = -1.0f * (distance * (nw4r::math::SinRad(angle) / nw4r::math::CosRad(angle)));
            Vec3f center;
            center = unk138->m_centerPos;
            m_internalParam.m_pos = center;
            m_param.m_pos = center;
            m_param.m_eye = center + Vec3f(0.0f, shift * scale, distance * scale);
            m_internalParam.m_eye = center + Vec3f(0.0f, shift * scale2, distance * scale2);
            float fov = unk138->m_48;
            m_param.m_fovy = m_internalParam.m_fovy = lbl_805A1EB4 * fov;
        }
        setQuakeAtOffset(range.m_distance, m_param.m_fovy, 0);
        float diff;
        float step;
        float target;
        float value;
        value = camera->m_fovScale;
        target = 1.0f;
        step = lbl_805A1EC0 * deltaFrame;
        diff = target - value;
        if ((float)__fabs(diff) > step) {
            if (diff > 0.0f) {
                target = value + step;
            } else {
                target = value - step;
            }
        }
        camera->m_fovScale = target;
        Vec3f shift = m_userRot + Vec3f(m_devilOffset, 0.0f);
        Vec3f rot = passByReference(Vec3f(m_userPos, 0.0f));
        blendUserOffset(&shift, &rot, deltaFrame);
        Vec3f eye = m_param.m_eye;
        Vec3f pos = m_param.m_pos;
        camera->m_0x9C = camera->m_0x9C + shift;
        camera->m_rotationOffset = rot;
        float cameraFovy = m_param.m_fovy;
        camera->unkD0 = lbl_805A1EA4 * cameraFovy;
        camera->m_centerPos = eye;
        camera->m_targetPos = pos;
        camera->unkFA.m_mask |= 2;
        camera->m_transformFlag.m_mask = 0x43;
        camera->calc();
        m_viewRange = range;
        gfCamera* internal = gfCameraManager::getManager()->getCamera(1);
        internal->m_aspect = 1.4848485f;
        internal->m_0x9C = shift;
        internal->m_rotationOffset = rot;
        float internalFovy = m_internalParam.m_fovy;
        internal->unkD0 = lbl_805A1EA4 * internalFovy;
        internal->m_centerPos = m_internalParam.m_eye;
        internal->m_targetPos = m_internalParam.m_pos;
        internal->unkFA.m_mask |= 2;
        internal->m_transformFlag.m_mask = 0x43;
        internal->calc();
        getViewRangeRect(&unk16C, internal);
        getViewRangeRect(&unk15C, camera);
    }
}

// Moves only the internal camera towards the subjects.
void cmAIController::updateInternal(float deltaFrame) {
    CameraController* controller = CameraController::getInstance();
    unk138 = &controller->m_stageCameraParam;
    unk13C = &controller->m_stageCameraParamPaused;
    unk140 = &controller->m_stageCameraParamFixed;
    if (unk94_80) {
        controller->setRangeOffset(&m_devilOffset);
    } else {
        Vec2f offset(0.0f, 0.0f);
        controller->setRangeOffset(&offset);
    }
    if (unk94_10) {
        unkBC.unk[14] = getStageFovy();
        m_internalParam.unk38 = unk94_08;
        cmViewRange range;
        updateTarget(&range, &m_internalParam, 1.4848485f, 0.875f, 0.85714287f);
        normalUpdate(&range, &m_internalParam, &unk8C, 1.4848485f, deltaFrame);
        if (unk8 == 1) {
            float angle = unk138->m_fighterBubbleBufferMultiplier;
            float baseDistance = unk138->m_verticalRotationFactor;
            float distance = 1.1666666f * baseDistance;
            float shift = -1.0f * (distance * (nw4r::math::SinRad(angle) / nw4r::math::CosRad(angle)));
            Vec3f center;
            center = unk138->m_centerPos;
            m_internalParam.m_pos = center;
            m_internalParam.m_eye = center + Vec3f(0.0f, shift, distance);
            float fov = unk138->m_48;
            m_internalParam.m_fovy = lbl_805A1EB4 * fov;
        }
        Vec3f shift = m_userRot + Vec3f(m_devilOffset, 0.0f);
        Vec3f rot = passByReference(Vec3f(m_userPos, 0.0f));
        blendUserOffset(&shift, &rot, deltaFrame);
        gfCamera* internal = gfCameraManager::getManager()->getCamera(1);
        internal->m_0x9C = shift;
        internal->m_rotationOffset = rot;
        float internalFovy = m_internalParam.m_fovy;
        internal->unkD0 = lbl_805A1EA4 * internalFovy;
        internal->m_centerPos = m_internalParam.m_eye;
        internal->m_targetPos = m_internalParam.m_pos;
        internal->unkFA.m_mask |= 2;
        internal->m_transformFlag.m_mask = 0x43;
        internal->calc();
        getViewRangeRect(&unk16C, internal);
    }
}

// HYPOTHESIS: keeps the camera on the stage's fixed view: places the camera and its internal copy (which always uses the 4:3
// scale), blends in the user's offsets and reads the world rectangles both see.
void cmAIController::updateMeleeFix(float p1) {
    CameraController* controller = CameraController::getInstance();
    unk138 = &controller->m_stageCameraParam;
    unk13C = &controller->m_stageCameraParamPaused;
    unk140 = &controller->m_stageCameraParamFixed;
    if (unk94_80) {
        controller->setRangeOffset(&m_devilOffset);
    } else {
        Vec2f offset(0.0f, 0.0f);
        controller->setRangeOffset(&offset);
    }
    if (unk94_10) {
        gfCamera* camera = &m_cameraManager->m_cameras[0];
        m_aspect = camera->m_aspect;
        float scale = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen ? 1.0f : 1.1666666f;
        cmStageParamFixed* fixed = static_cast<cmStageParamFixed*>(unk140);
        float scale2 = 1.1666666f;
        float verticalAngle = fixed->m_verticalAngle;
        float vertical = lbl_805A1EA4 * verticalAngle;
        float horizontalAngle = fixed->m_horizontalAngle;
        float horizontal = lbl_805A1EA4 * horizontalAngle;
        cmViewRange range;
        Vec3f center;
        center = fixed->m_centerPos;
        float depth = center.m_z;
        float shiftX = depth * (nw4r::math::SinRad(horizontal) / nw4r::math::CosRad(horizontal));
        float shiftY = -1.0f * (depth * (nw4r::math::SinRad(vertical) / nw4r::math::CosRad(vertical)));
        Vec3f pos = center + Vec3f(-shiftX, -shiftY, -depth);
        range.m_distance = depth * scale;
        m_internalParam.m_pos = pos;
        m_param.m_pos = pos;
        m_param.m_eye = pos + Vec3f(shiftX * scale, shiftY * scale, range.m_distance);
        m_internalParam.m_eye = pos + Vec3f(shiftX * scale2, shiftY * scale2, depth * scale2);
        m_param.m_fovy = m_internalParam.m_fovy = static_cast<cmStageParamFixed*>(unk140)->m_fov;
        setQuakeAtOffset(range.m_distance, m_param.m_fovy, 1);
        float diff;
        float step;
        float target;
        float value;
        value = camera->m_fovScale;
        target = 1.0f;
        step = lbl_805A1EC0 * p1;
        diff = target - value;
        if ((float)__fabs(diff) > step) {
            if (diff > 0.0f) {
                target = value + step;
            } else {
                target = value - step;
            }
        }
        camera->m_fovScale = target;
        Vec3f shift = m_userRot + Vec3f(m_devilOffset, 0.0f);
        Vec3f rot = passByReference(Vec3f(m_userPos, 0.0f));
        blendUserOffset(&shift, &rot, p1);
        camera->m_0x9C = camera->m_0x9C + shift;
        camera->m_rotationOffset = rot;
        float cameraFovy = m_param.m_fovy;
        camera->unkD0 = lbl_805A1EA4 * cameraFovy;
        camera->m_centerPos = m_param.m_eye;
        camera->m_targetPos = m_param.m_pos;
        camera->unkFA.m_mask |= 2;
        camera->m_transformFlag.m_mask = 0x43;
        camera->calc();
        gfCamera* internal = gfCameraManager::getManager()->getCamera(1);
        internal->m_aspect = 1.4848485f;
        internal->m_0x9C = shift;
        internal->m_rotationOffset = rot;
        float internalFovy = m_internalParam.m_fovy;
        internal->unkD0 = lbl_805A1EA4 * internalFovy;
        internal->m_centerPos = m_internalParam.m_eye;
        internal->m_targetPos = m_internalParam.m_pos;
        internal->unkFA.m_mask |= 2;
        internal->m_transformFlag.m_mask = 0x43;
        internal->calc();
        getViewRangeRect(&unk16C, internal);
        getViewRangeRect(&unk15C, camera);
    }
}

void cmAIController::draw() {
    for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = lbl_8049DEDC.GetBeginIter();
         it != lbl_8049DEDC.GetEndIter(); ++it) {
        if (it->m_isLoupeTarget) it->draw(1.0f);
    }
}

// The fixed camera of the stage.
inline void cmAIController::getFixedCamera(Vec3f* eye, Vec3f* pos, float* fov, float scale) {
    cmStageParamFixed* fixed = static_cast<cmStageParamFixed*>(unk140);
    float verticalAngle = fixed->m_verticalAngle;
    float vertical = lbl_805A1EA4 * verticalAngle;
    float horizontalAngle = fixed->m_horizontalAngle;
    float horizontal = lbl_805A1EA4 * horizontalAngle;
    Vec3f center;
    center = fixed->m_centerPos;
    float depth = center.m_z;
    float shiftX = depth * (nw4r::math::SinRad(horizontal) / nw4r::math::CosRad(horizontal));
    float shiftY = -1.0f * (depth * (nw4r::math::SinRad(vertical) / nw4r::math::CosRad(vertical)));
    Vec3f target = center + Vec3f(-shiftX, -shiftY, -depth);
    *pos = target;
    *eye = target + Vec3f(shiftX * scale, shiftY * scale, depth * scale);
    float fixedFov = static_cast<cmStageParamFixed*>(unk140)->m_fov;
    *fov = lbl_805A1EA4 * fixedFov;
}

// The camera of a stage that shows its middle from a set distance.
inline void cmAIController::getCenterCamera(Vec3f* eye, Vec3f* pos, float* fov, float distance, float angle, float scale) {
    float shift = -1.0f * (distance * (nw4r::math::SinRad(angle) / nw4r::math::CosRad(angle)));
    Vec3f center;
    center = unk138->m_centerPos;
    *pos = center;
    *eye = center + Vec3f(0.0f, shift * scale, distance * scale);
    *fov = unk138->m_48;
}

// Finds the camera that shows the given targets when a stage starts.
void cmAIController::calcStageStartCamPosTarget(Vec3f* eyeOut, Vec3f* posOut, float* fovOut, u32 count, const Vec3f* positions,
                                                const Rect2D* ranges) {
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::MeleeFixed) {
        getFixedCamera(eyeOut, posOut, fovOut, g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen ? 1.0f : 1.1666666f);
    } else if (unk8 == 1) {
        float scale = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen ? 1.0f : 1.1666666f;
        float angle = unk138->m_fighterBubbleBufferMultiplier;
        float distance = unk138->m_verticalRotationFactor;
        getCenterCamera(eyeOut, posOut, fovOut, distance, angle, scale);
    } else {
        gfCamera* camera = &m_cameraManager->m_cameras[0];
        float fov;
        float aspect = camera->m_aspect;
        fov = unk138->m_48;
        cmCameraParam param;
        cmViewRange range;
        Vec3f eye;
        Vec3f pos;
        Rect2D bounds;
        eye = camera->m_centerPos;
        pos = camera->m_targetPos;
        if (count != 0 && positions != NULL && ranges != NULL) {
            getStageBounds(&bounds);
            cmCameraParam::calcViewRangeTargets(&range, count, positions, ranges, &bounds, fov, aspect);
            gmGlobalRecord::MenuData* menuData = g_GameGlobal->getGlobalRecordMenuDatap();
            float xScale = 1.0f;
            float yScale = 0.85714287f;
            if (menuData->m_isWidescreen) {
                xScale = 0.875f;
                yScale = 1.0f;
            }
            param.m_fovy = param.m_targetFovy = lbl_805A1EB4 * fov;
            getEyeAtTargetNormal(aspect, xScale, yScale, &param, reinterpret_cast<const Range*>(&range.m_range), &bounds);
            if (!unk94_80) {
                correctRangeEyeAt(&param.m_targetEye, &param.m_targetPos, &bounds, fov, aspect, xScale, yScale);
            }
            pos = param.m_targetPos;
            eye = param.m_targetEye;
        }
        *eyeOut = eye;
        *posOut = pos;
        *fovOut = fov;
    }
}

// Blends the offsets of the user in over the given number of frames.
void cmAIController::setOffsetCompFrame(float frame) {
    unk17C = frame;
    unk180 = 0.0f;
}
