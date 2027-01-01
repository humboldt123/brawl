#include <types.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_demo.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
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
    float diff = value - low;
    float result = nw4r::math::FSelect(diff, value, low);
    diff = result - high;
    return nw4r::math::FSelect(diff, high, result);
}

// BYTES: the parameter clamps of fn_8009E3F4 take the value by reference (register choice of the clamp).
static inline float cmClampParam(const float& value, float low, float high) {
    float diff = value - low;
    float result = nw4r::math::FSelect(diff, value, low);
    diff = result - high;
    return nw4r::math::FSelect(diff, high, result);
}

// HYPOTHESIS: stores a default and clamps it in place.
static inline void cmSetClamped(float& param, float value, float low, float high) {
    param = value;
    param = cmClampParam(param, low, high);
}

static inline int cmAbs(int value) {
    return value < 0 ? -value : value;
}

static inline void cmMaxAbs(int& x, int& y, int stickX, int stickY) {
    if (cmAbs(x) < cmAbs(stickX)) {
        x = stickX;
    }
    if (cmAbs(y) < cmAbs(stickY)) {
        y = stickY;
    }
}

#pragma push
// BYTES: the original keeps one register per variable.
#pragma opt_lifetimes off
extern "C" void fn_8009E3F4(cmUnkParam* param) {
    int i;
    int y;
    int x;
    u32 held;
    u32 pressed;
    pressed = 0;
    held = 0;
    x = 0;
    y = 0;
    for (i = 0; i < 8; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error != gfPadError::NONE) {
            continue;
        }
        switch (status.m_controllerType) {
        case gfPadType::GCC:
        case gfPadType::WII_CLASSIC: {
            u32 bits = status.m_buttonsCurrentFrame2.bits;
            if (bits & 0x20) {
                held |= 1;
            }
            if (bits & 0x40) {
                held |= 2;
            }
            if (bits & 0x400) {
                held |= 4;
            }
            if (bits & 0x800) {
                held |= 8;
            }
            bits = status.m_buttonsPressedThisFrame.bits;
            if (bits & 0x20) {
                pressed |= 1;
            }
            if (bits & 0x40) {
                pressed |= 2;
            }
            if (bits & 0x400) {
                pressed |= 4;
            }
            if (bits & 0x800) {
                pressed |= 8;
            }
            int stickY;
            int stickX;
            stickX = status.m_stickX;
            stickY = status.m_stickY;
            cmMaxAbs(x, y, stickX, stickY);
            break;
        }
        case gfPadType::WIIMOTE: {
            u32 bits = status.m_buttonsCurrentFrame2.bits;
            if (bits & 0x10000) {
                if (bits & 0x2) {
                    held |= 1;
                }
                if (bits & 0x1) {
                    held |= 2;
                }
                if (bits & 0x8) {
                    held |= 4;
                }
                if (bits & 0x4) {
                    held |= 8;
                }
                bits = status.m_buttonsPressedThisFrame.bits;
                if (bits & 0x10000) {
                    pressed |= held;
                } else {
                    if (bits & 0x2) {
                        pressed |= 1;
                    }
                    if (bits & 0x1) {
                        pressed |= 2;
                    }
                    if (bits & 0x8) {
                        pressed |= 4;
                    }
                    if (bits & 0x4) {
                        pressed |= 8;
                    }
                }
            } else {
                int stickX;
                int stickY;
                stickY = 0;
                stickX = 0;
                if (bits & 0x2) {
                    stickX = 127;
                }
                if (bits & 0x1) {
                    stickX = -127;
                }
                if (bits & 0x8) {
                    stickY = 127;
                }
                if (bits & 0x4) {
                    stickY = -127;
                }
                cmMaxAbs(x, y, stickX, stickY);
            }
            break;
        }
        case gfPadType::NUNCHUK: {
            u32 bits = status.m_buttonsCurrentFrame2.bits;
            if (bits & 0x10000) {
                held |= 1;
            }
            if (bits & 0x20000) {
                held |= 2;
            }
            if (bits & 0x200) {
                held |= 4;
            }
            if (bits & 0x10) {
                held |= 8;
            }
            bits = status.m_buttonsPressedThisFrame.bits;
            if (bits & 0x10000) {
                pressed |= 1;
            }
            if (bits & 0x20000) {
                pressed |= 2;
            }
            if (bits & 0x200) {
                pressed |= 4;
            }
            if (bits & 0x10) {
                pressed |= 8;
            }
            int stickX = status.m_stickX;
            int stickY = status.m_stickY;
            cmMaxAbs(x, y, stickX, stickY);
            break;
        }
        }
    }
    if (__abs(x) <= 10) {
        x = 0;
    }
    if (__abs(y) <= 10) {
        y = 0;
    }
    if (held == 0 && x == 0 && y == 0) {
        return;
    }
    float minDist;
    float maxDist;
    float maxPitch;
    float minPitch;
    float maxYaw;
    float minYaw;
    cmStageParamPaused* stageParam = &CameraController::getInstance()->m_stageCameraParamPaused;
    if (stageParam != NULL) {
        minDist = stageParam->m_zoomIn;
        maxDist = stageParam->m_zoomOUt;
        maxPitch = 0.017453292f * stageParam->m_rotYMin;
        minPitch = -(0.017453292f * stageParam->m_rotYMax);
        minYaw = -(0.017453292f * stageParam->m_rotXMax);
        maxYaw = 0.017453292f * stageParam->m_rotXMin;
    } else {
        minDist = 50.0f;
        maxDist = 500.0f;
        maxPitch = 0.5235988f;
        minPitch = -0.5235988f;
        minYaw = -0.7853982f;
        maxYaw = 0.7853982f;
    }
    if (pressed & 3) {
        int type = param->m_mode & 7;
        param->m_mode &= ~7;
        u8 mask = CameraController::getInstance()->unk45;
        if (pressed & 1) {
            for (; type < 7; type++) {
                if (!(mask & (1 << type)) && cmDemoController::getFighterSubject(type) != NULL) {
                    param->m_mode |= type + 1;
                    break;
                }
            }
        } else if (pressed & 2) {
            type -= 2;
            if (type <= -2) {
                type = 6;
            }
            for (; type >= 0; type--) {
                if (!(mask & (1 << type)) && cmDemoController::getFighterSubject(type) != NULL) {
                    param->m_mode |= type + 1;
                    break;
                }
            }
        }
        param->m_dist = 80.0f;
        param->m_dist = cmClampParam(param->m_dist, minDist, maxDist);
        param->m_pitch = -0.08726647f;
        param->m_zero = 0.0f;
        param->m_pitch = cmClampParam(param->m_pitch, minPitch, maxPitch);
        param->m_zero = cmClampParam(param->m_zero, minYaw, maxYaw);
    }
    if (param->m_mode & 7) {
        if (held & 0xC) {
            if (held & 4) {
                param->m_dist *= 0.96f;
            } else if (held & 8) {
                param->m_dist *= 1.04f;
            }
            param->m_dist = cmClampParam(param->m_dist, minDist, maxDist);
        }
        if (x != 0 || y != 0) {
            param->m_pitch = cmClampParam(param->m_pitch + 0.00023622048f * -y, minPitch, maxPitch);
            param->m_zero = cmClampParam(param->m_zero + 0.00047244097f * x, minYaw, maxYaw);
        }
    }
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
    camera->m_roll = 0.0f;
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
#pragma pop
