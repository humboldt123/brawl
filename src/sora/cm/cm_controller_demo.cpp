// BYTES: the forms of the paired-single vector helpers this unit expands.
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_SCALE_FRESH_REGS 2
#define MT_VEC3F_LENGTH_SQ_PLAIN
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_controller_demo.h>
#include <mt/mt_prng.h>
#include <cm/cm_quake.h>
#include <cm/cm_subject.h>
#include <math.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_types.h>
#include <nw4r/ut.h>
#include <types.h>

extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;
extern "C" cmQuake* fn_8009D2DC();

cmDemoController::cmDemoController() : gfCameraController() {
    m_targetType = 0;
    m_frame = 0.0f;
    Rect2D range = { -1.0f, 1.0f, 1.0f, -1.0f };
    m_screenRange.m_left = range.m_left;
    m_screenRange.m_right = range.m_right;
    m_screenRange.m_up = range.m_up;
    m_screenRange.m_down = range.m_down;
    m_rotation.m_x = 0.0f;
    m_rotation.m_y = 0.0f;
    m_resultPlayerNo = -1;
    m_resultTargetPlayerNo = -1;
    m_resultFrames = 30.0f;
    m_resultZoom = 1.0f;
    m_fov = 1.0471976f;
    m_isFrontView = 0;
}

cmDemoController::~cmDemoController() { }

// HYPOTHESIS: type 0 is the default camera of the AI controller, 1-4 look at the fighter of that player from a random
// side, 5-8 frame the fighter of that player (or the middle of the camera when he is out of reach), 9 keeps the view.
void cmDemoController::setTargetType(int type) {
    gfCameraManager* manager = m_cameraManager;
    m_targetType = type;
    m_frame = 0.0f;
    if (manager != NULL && (type < 5 || type > 9)) {
        manager->m_cameras[0].m_0x9C = Vec3f(0.0f, 0.0f, 0.0f);
        manager->m_cameras[0].m_rotationOffset = Vec3f(0.0f, 0.0f, 0.0f);
    }
    switch (type) {
    case 0:
        if (!g_cmAIController->unk94_10) {
            g_cmAIController->unk94_10 = true;
        }
        g_cmAIController->setOffsetCompFrame(10.0f);
        break;
    case 1:
    case 2:
    case 3:
    case 4: {
        if (m_isFrontView == 0) {
            m_rotation.m_y = (randf() * 2.0f - 1.0f) * 0.6108652f;
            m_rotation.m_x = -(randf() * 0.2617994f);
        } else {
            m_rotation.m_x = 0.0f;
            m_rotation.m_y = 0.0f;
        }
        cmSubject* subject = getFighterSubject(type - 1);
        float distance;
        if (subject == NULL) {
            distance = 35.0f;
        } else {
            distance = subject->unk6C;
        }
        m_distance = distance;
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8: {
        cmSubject* subject = getFighterSubject(type - 5);
        Vec2f position;
        if (subject == NULL || !subject->m_isLoupeTarget) {
            position.m_x = 0.0f;
            position.m_y = 0.0f;
        } else {
            position.m_x = subject->m_pos.m_x;
            position.m_y = subject->m_pos.m_y;
        }
        Rect2D range = { -10.0f, 10.0f, 10.0f, -10.0f };
        if (subject != NULL) {
            range = subject->unk74;
        }
        m_framedRange = range;
        bool inside = false;
        if (subject != NULL && subject->m_isLoupeTarget) {
            CameraController* controller = CameraController::getInstance();
            if (!(position.m_x < controller->m_stageCameraBounds.m_left ||
                  controller->m_stageCameraBounds.m_right < position.m_x ||
                  controller->m_stageCameraBounds.m_up < position.m_y ||
                  position.m_y < controller->m_stageCameraBounds.m_down)) {
                inside = true;
            }
        }
        if (!inside) {
            position.m_x = manager->m_cameras[0].m_targetPos.m_x;
            position.m_y = manager->m_cameras[0].m_targetPos.m_y;
        }
        m_framedPosition.m_x = position.m_x;
        m_framedPosition.m_y = position.m_y;
        m_rotation.m_y = 0.0f;
        m_rotation.m_x = -0.17453292f;
        float fov = 1.047198f;
        CameraController* controller = CameraController::getInstance();
        if (&controller->m_stageCameraParam != NULL) {
            fov = controller->m_stageCameraParam.m_48;
        }
        m_fov = fov;
        break;
    }
    case 9: {
        float fov = 1.047198f;
        CameraController* controller = CameraController::getInstance();
        if (&controller->m_stageCameraParam != NULL) {
            fov = controller->m_stageCameraParam.m_48;
        }
        m_fov = fov;
        break;
    }
    }
}

// BYTES: setTargetType calls this out of line.
#pragma push
#pragma auto_inline off
cmSubject* cmDemoController::getFighterSubject(int playerNo) {
    if (playerNo < 0) {
        return NULL;
    }
    nw4r::ut::LinkList<cmSubject, 0>* list = &lbl_8049DEDC;
    if (!list->IsEmpty()) {
        for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            if ((u8)(it->m_stateB + 0xFE) <= 1 && playerNo == (int)it->m_playerNo) {
                return &*it;
            }
        }
    }
    return NULL;
}

#pragma pop

// HYPOTHESIS: inline helpers (each block appears in more than one function of the controller).

static inline bool isInStageCameraBounds(const Vec3f& pos) {
    CameraController* controller = CameraController::getInstance();
    if (pos.m_x < controller->m_stageCameraBounds.m_left || pos.m_x > controller->m_stageCameraBounds.m_right ||
        pos.m_y > controller->m_stageCameraBounds.m_up || pos.m_y < controller->m_stageCameraBounds.m_down) {
        return false;
    }
    return true;
}

// Vec3f::length, expanded in place.
static inline float getLength(const Vec3f& v) {
    float lengthSq = v.lengthSq();
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSq * rsqrtf(lengthSq);
}

static inline void addInPlace(Vec3f* v, const Vec3f& other) {
    Vec3fAdd(v, v, &other);
}

static inline Vec3f toVec3f(const nw4r::math::VEC3& v) {
    Vec3f result;
    result.m_x = v.x;
    result.m_y = v.y;
    result.m_z = v.z;
    return result;
}

static inline Vec3f getSubjectPos(cmSubject* subject) {
    if (subject != NULL && subject->m_isLoupeTarget) {
        return subject->m_pos;
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

// The point of the fighter the result camera looks at and its distance to the nearer end of the body.
static inline bool getResultTarget(int playerNo, cmSubject** outSubject, Vec3f* target, float* distance) {
    cmSubject* subject = cmDemoController::getFighterSubject(playerNo);
    *outSubject = subject;
    if (subject == NULL || !subject->m_isLoupeTarget) {
        return false;
    }
    float rate = subject->unk70;
    Vec3f face = subject->m_facePos;
    Vec3f base = subject->m_pos;
    Vec3f pos = base + (face - base) * rate;
    if (!isInStageCameraBounds(pos)) {
        return false;
    }
    *target = pos;
    if (rate < 0.5f) {
        *distance = getLength(pos - face);
    } else {
        *distance = getLength(pos - base);
    }
    return true;
}

// Brings an angle back into the range from -PI to PI.
static inline float normalizeAngle(float angle) {
    if ((float)fabs(angle) > 3.1415927f) {
        int count = angle / 3.1415927f;
        if (angle < 0.0f) {
            count--;
        } else {
            count++;
        }
        angle -= 6.2831855f * (count / 2);
    }
    return angle;
}

// BYTES: as psMax of mt/mt_ps_minmax.h, but the difference and the result share a register.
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

// Moves a value towards the target by at most the step.
static inline void approach(float* value, float target, float step) {
    float difference = target - *value;
    if (0.0f != difference) {
        if (difference > step) {
            *value += step;
        } else if (difference < -step) {
            *value -= step;
        } else {
            *value = target;
        }
    }
}

static inline void approachRange(Rect2D* range, const Rect2D& target, float step) {
    approach(&range->m_left, target.m_left, step);
    approach(&range->m_right, target.m_right, step);
    approach(&range->m_up, target.m_up, step);
    approach(&range->m_down, target.m_down, step);
}

static inline void setRect(Rect2D* rect, float left, float right, float up, float down) {
    rect->m_left = left;
    rect->m_right = right;
    rect->m_up = up;
    rect->m_down = down;
}

static inline Rect2D getSubjectRange(cmSubject* subject) {
    Rect2D range = { -10.0f, 10.0f, 10.0f, -10.0f };
    if (subject != NULL) {
        setRect(&range, subject->unk74.m_left, subject->unk74.m_right, subject->unk74.m_up, subject->unk74.m_down);
    }
    return range;
}

// Moves the framed range towards the range of the fighter and follows him while he is in reach.
static inline void followSubject(cmDemoController* demo, cmSubject* subject, float deltaFrame) {
    if (subject != NULL) {
        Rect2D range = getSubjectRange(subject);
        float step = 0.5f * deltaFrame;
        approachRange(&demo->m_framedRange, range, step);
        if (subject->m_isLoupeTarget) {
            Vec3f pos;
            pos = getSubjectPos(subject);
            if (isInStageCameraBounds(pos)) {
                demo->m_framedPosition.m_x = pos.m_x;
                demo->m_framedPosition.m_y = pos.m_y;
            }
        }
    }
}

void cmDemoController::calcCameraPos(Vec3f* eye, Vec3f* at, const Rect2D* screen, const Vec2f* offset, const Rect2D* range,
                                     const Vec2f* rotation, float fov, float aspect) {
    Vec2f maxPos = *offset + Vec2f(range->m_right, range->m_up);
    Vec2f minPos = *offset + Vec2f(range->m_left, range->m_down);
    Vec2f halfSize = Vec2f(screen->m_right - screen->m_left, screen->m_up - screen->m_down) * 0.5f;
    Vec2f center = Vec2f(screen->m_left + screen->m_right, screen->m_up + screen->m_down) * 0.25f;
    float tanUp = tan(0.5f * fov + rotation->m_x);
    float tanDown = tan(0.5f * fov - rotation->m_x);
    float distance, shiftX, shiftY, distanceY, distanceX;
    float tanLeft = aspect * (float)tan(0.5f * fov - rotation->m_y);
    float tanRight = aspect * (float)tan(0.5f * fov + rotation->m_y);
    float width = halfSize.m_x * (tanRight + tanLeft);
    float height = halfSize.m_y * (tanUp + tanDown);
    if ((float)fabs(width) < 0.001f) {
        width = 0.001f;
    }
    if ((float)fabs(height) < 0.001f) {
        height = 0.001f;
    }
    distanceX = (1.0f / width) * (maxPos.m_x - minPos.m_x);
    distanceY = (1.0f / height) * (maxPos.m_y - minPos.m_y);
    shiftY = distanceY * (float)tan(rotation->m_x);
    shiftX = distanceX * (float)tan(rotation->m_y);
    distance = distanceY > distanceX ? distanceY : distanceX;
    at->m_z = 0.0f;
    at->m_x = 0.5f * (maxPos.m_x + minPos.m_x) - center.m_x * (distanceX * (tanRight + tanLeft));
    at->m_y = 0.5f * (maxPos.m_y + minPos.m_y) - center.m_y * (distanceY * (tanUp + tanDown));
    if (distanceY < distance) {
        shiftY = distance * (float)tan(rotation->m_x);
    }
    eye->m_x = at->m_x + shiftX;
    eye->m_y = at->m_y - shiftY;
    eye->m_z = at->m_z + distance;
}

void cmDemoController::setSingleResultParam(int playerNo, int targetPlayerNo, float frames, float rotX, float rotY, float zoom) {
    if (frames < 0.001f) {
        frames = 1.0f;
    }
    if (zoom < 0.001f) {
        zoom = 1.0f;
    }
    m_resultPlayerNo = playerNo;
    m_resultTargetPlayerNo = targetPlayerNo;
    cmSubject* subject;
    Vec3f target;
    float distance;
    if (!getResultTarget(playerNo, &subject, &target, &distance)) {
        if (!getResultTarget(targetPlayerNo, &subject, &target, &distance)) {
            subject = NULL;
        }
    }
    if (subject != NULL && subject->m_facing > 0.5f) {
        rotY = -rotY;
    }
    m_resultFrames = frames;
    m_resultZoom = zoom;
    m_rotation.m_x = rotX;
    m_rotation.m_y = rotY;
}

void cmDemoController::updateResult(float frame, float frames, float deltaFrame) {
    if (deltaFrame <= 0.0f) {
        return;
    }
    if (CameraController::getInstance()->isDisableZoom()) {
        return;
    }
    cmSubject* subject;
    float faceDistance;
    Vec3f at;
    if (!getResultTarget(m_resultPlayerNo, &subject, &at, &faceDistance) && !getResultTarget(m_resultTargetPlayerNo, &subject, &at, &faceDistance)) {
        return;
    }
    float distance = m_resultZoom * (subject != NULL ? subject->unk6C : 35.0f);
    float fov = m_fov;
    distance = psMaxInPlace(distance, faceDistance / (float)tan(0.5f * fov));
    nw4r::math::MTX34 rotate;
    nw4r::math::MTX34RotXYZRad(&rotate, m_rotation.m_x, m_rotation.m_y, 0.0f);
    Vec3f eye;
    nw4r::math::VEC3 direction(0.0f, 0.0f, distance);
    nw4r::math::VEC3TransformNormal(&direction, &rotate, &direction);
    eye = at + toVec3f(direction);
    gfCamera* camera = m_cameraManager->getCamera(0);
    Vec3f offset = camera->m_0x9C;
    Vec3f rotOffset = camera->m_rotationOffset;
    if (frame + deltaFrame < frames) {
        float rate = deltaFrame / (frames - frame);
        Vec3f currentEye;
        currentEye = camera->m_centerPos;
        Vec3f currentAt;
        currentAt = camera->m_targetPos;
        fov = camera->unkD0 + rate * (fov - camera->unkD0);
        at = currentAt + (at - currentAt) * rate;
        eye = currentEye + (eye - currentEye) * rate;
        offset = offset * (1.0f - rate);
        rotOffset.m_x = normalizeAngle(rotOffset.m_x);
        rotOffset.m_y = normalizeAngle(rotOffset.m_y);
        rotOffset = rotOffset * (1.0f - rate);
    }
    camera->unkD0 = fov;
    camera->m_targetPos = at;
    camera->unkFA.m_mask |= 2;
    camera->m_centerPos = eye;
    camera->m_rot.m_z = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->m_0x9C = offset;
    camera->m_rotationOffset = rotOffset;
    camera->m_transformFlag.m_mask = 0x43;
    camera->calc();
}

void cmDemoController::update(float deltaFrame) {
    cmAIController* aiController = g_cmAIController;
    switch (m_targetType) {
    case 0:
        aiController->update(deltaFrame);
        break;
    case 1:
    case 2:
    case 3:
    case 4: {
        if (CameraController::getInstance()->isDisableZoom()) {
            aiController->update(deltaFrame);
            break;
        }
        aiController->updateInternal(deltaFrame);
        cmSubject* subject = getFighterSubject(m_targetType - 1);
        Vec3f at = getSubjectPos(subject);
        if (subject == NULL || !subject->m_isLoupeTarget || !isInStageCameraBounds(at)) {
            at = m_cameraManager->getCamera(0)->m_targetPos;
        }
        float rate = 0.5f * deltaFrame;
        m_distance += rate * ((subject != NULL ? subject->unk6C : 35.0f) - m_distance);
        gfCamera* camera = m_cameraManager->getCamera(0);
        float fov = 1.0471976f;
        cmStageParam* param = &CameraController::getInstance()->m_stageCameraParam;
        if (param != NULL) {
            fov = param->m_48;
        }
        camera->unkD0 = fov;
        camera->m_targetPos = at;
        camera->unkFA.m_mask |= 2;
        camera->m_rot.m_x = m_rotation.m_x;
        camera->m_rot.m_y = m_rotation.m_y;
        camera->unkCC = 4.0f * m_distance;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask |= 0xC0;
        camera->m_transformFlag.m_mask = 0xE1;
        camera->calc();
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8: {
        if (CameraController::getInstance()->isDisableZoom()) {
            aiController->update(deltaFrame);
            break;
        }
        aiController->updateInternal(deltaFrame);
        cmSubject* subject = getFighterSubject(m_targetType - 5);
        followSubject(this, subject, deltaFrame);
        gfCamera* camera = m_cameraManager->getCamera(0);
        float fov = m_fov;
        float aspect = camera->m_aspect;
        Vec3f eye;
        Vec3f at;
        calcCameraPos(&eye, &at, &m_screenRange, &m_framedPosition, &m_framedRange, &m_rotation, fov, aspect);
        float newFov = camera->unkD0 + 0.1f * deltaFrame * (fov - camera->unkD0);
        float rate = 0.15f * deltaFrame;
        Vec3f currentEye;
        currentEye = camera->m_centerPos;
        Vec3f currentAt;
        currentAt = camera->m_targetPos;
        currentAt.m_z = 0.0f;
        eye = currentEye + (eye - currentEye) * rate;
        at = currentAt + (at - currentAt) * rate;
        Vec3f offset = calcQuakeOffset(newFov, aspect, eye.m_z, 1.0f);
        Vec3f rotOffset(0.0f, 0.0f, 0.0f);
        if (m_frame + deltaFrame < 10.0f) {
            float blend = deltaFrame / (10.0f - m_frame);
            rotOffset = camera->m_rotationOffset;
            addInPlace(&offset, camera->m_0x9C * (1.0f - blend));
            rotOffset.m_x = normalizeAngle(rotOffset.m_x);
            rotOffset.m_y = normalizeAngle(rotOffset.m_y);
            rotOffset = rotOffset * (1.0f - blend);
        }
        camera->m_0x9C = offset;
        camera->m_rotationOffset = rotOffset;
        camera->unkD0 = newFov;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask |= 0x40;
        camera->m_centerPos = eye;
        camera->m_targetPos = at;
        camera->unkFA.m_mask |= 2;
        camera->m_transformFlag.m_mask = 0x43;
        camera->calc();
        break;
    }
    case 9:
        updateResult(m_frame, m_resultFrames, deltaFrame);
        break;
    }
    m_frame += deltaFrame;
}

bool cmDemoController::isForceCamControl3D() {
    return m_targetType == 9;
}

static inline Vec2f cmQuakeShake(cmQuake* quake) {
    Vec2f shake(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
    return shake;
}

static inline Vec2f cmQuakeScaled(const Vec2f& v) {
    Vec2f out = v;
    return out;
}

Vec3f cmDemoController::calcQuakeOffset(float fov, float widthScale, float distance, float strength) {
    cmQuake* quake = fn_8009D2DC();
    if ((static_cast<s32>(quake->unk10) >> 24) == 0) {
        return Vec3f(0.0f, 0.0f, 0.0f);
    }
    Vec2f shake = cmQuakeShake(quake);
    float t = distance * (float)tan(0.5f * fov);
    float unitX = t / 320.0f;
    float unitY = t / 240.0f;
    return Vec3f(strength * (shake.m_x * (unitX * widthScale)), strength * (shake.m_y * unitY), 0.0f);
}
