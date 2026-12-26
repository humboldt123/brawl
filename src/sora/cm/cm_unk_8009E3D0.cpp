#include <types.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_demo.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera.h>
#include <nw4r/math/math_arithmetic.h>

struct cmUnkParam {
    int m_mode;
    float m_pitch;
    float m_zero;
    float m_dist;
};

extern "C" void fn_8009E3D0(cmUnkParam* param) {
    param->m_mode = 0;
    param->m_pitch = -0.08726647f;
    param->m_zero = 0.0f;
    param->m_dist = 80.0f;
}

// BYTES: cmDemoController::calcQuakeOffset called without an object; it does not use one, and the original passes none.
extern "C" Vec3f calcQuakeOffset__16cmDemoControllerFffff(float fov, float widthScale, float distance, float strength);

// HYPOTHESIS: left, right, up and down limits tested as a whole.
static inline bool cmIsInside(const Vec3f& pos, const float& left, const float& right, const float& up,
                              const float& down) {
    if (pos.m_x < left || pos.m_x > right || pos.m_y > up || pos.m_y < down) {
        return false;
    }
    return true;
}

static inline float cmClamp(float value, float low, float high) {
    float result = nw4r::math::FSelect(value - low, value, low);
    return nw4r::math::FSelect(result - high, high, result);
}

// HYPOTHESIS: the debug view that follows the targeted fighter: it places the camera on the parameters and keeps the
// centre inside the stage limits.
extern "C" void fn_8009EA18(cmUnkParam* param, gfCamera* camera) {
    if (camera == NULL) {
        return;
    }
    int type = param->m_mode & 7;
    if (type == 0) {
        return;
    }
    cmSubject* subject = cmDemoController::getFighterSubject(type - 1);
    if (subject == NULL) {
        return;
    }
    if (!subject->m_isLoupeTarget) {
        return;
    }
    Vec3f pos = subject->m_pos;
    CameraController* controller = CameraController::getInstance();
    if (!cmIsInside(pos, controller->m_stageCameraBounds.m_left, controller->m_stageCameraBounds.m_right,
                    controller->m_stageCameraBounds.m_up, controller->m_stageCameraBounds.m_down)) {
        return;
    }
    float aspect = camera->m_aspect;
    Vec3f offset(0.0f, 0.0f, 0.0f);
    // HYPOTHESIS: a bug of the original: the result of the quake is dropped and the offsets below stay zero.
    Vec3f quake = calcQuakeOffset__16cmDemoControllerFffff(camera->unkD0, aspect, param->m_dist, 1.0f);
    camera->m_0x9C = offset;
    camera->m_rotationOffset = offset;
    camera->m_targetPos = pos;
    camera->unkFA.m_mask |= 2;
    camera->m_rot.m_x = param->m_pitch;
    camera->m_rot.m_y = param->m_zero;
    camera->unkCC = param->m_dist;
    camera->m_rot.m_z = 0.0f;
    camera->unkFA.m_mask |= 0xC0;
    camera->m_transformFlag.m_mask = 0xE1;
    camera->calc();
    Vec3f center = camera->m_centerPos;
    controller = CameraController::getInstance();
    if (!cmIsInside(center, controller->unk158, controller->unk15C, controller->unk160, controller->unk164)) {
        center.m_x = cmClamp(center.m_x, controller->unk158, controller->unk15C);
        center.m_y = cmClamp(center.m_y, controller->unk164, controller->unk160);
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_centerPos = center;
        camera->calc();
    }
}
