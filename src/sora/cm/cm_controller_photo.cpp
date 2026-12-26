// The class with the types of its members instead of the raw blocks that the other units see.
#define CM_PHOTO_CONTROLLER_IMPL
#define ST_ADVENTURE2_IMPL // cmStageParamPaused ends in four floats (see cm_stage_param.h)
// BYTES: the vector functions in paired singles, every load and result in its own register, the results declared first.
#define MT_VEC3F_SCALE_FRESH_REGS 2
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_ADD_FRESH_REGS 2
#include <cm/cm_stage_param.h>
#include <nw4r/math/math_arithmetic.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_system.h>
#include <cm/cm_controller_photo.h>
#include <gf/gf_pad_status.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector.h>
#include <mt/mt_common.h>
#include <so/so_photo_call_back.h>
#include <stdlib.h>
#include <string.h>
#include <types.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_subject.h>

extern "C" double tan(double);
extern "C" void fn_8003F2AC(const Matrix* mtx, Vec3f* scale, Vec3f* rot, Vec3f* trans);

inline float clamp(float v, float lo, float hi) {
    float t = nw4r::math::FSelect(v - lo, v, lo);
    return nw4r::math::FSelect(t - hi, hi, t);
}

// HYPOTHESIS: the original clamps a position into a rectangle in one inlined function: initCameraParam, updateShot and
// clampCoord hold the same code, and clampCoord writes the untouched z back onto itself.
inline void clamp(Vec3f* out, const Vec3f& position, const Rect2D& range) {
    out->m_x = clamp(position.m_x, range.m_left, range.m_right);
    out->m_y = clamp(position.m_y, range.m_down, range.m_up);
    out->m_z = position.m_z;
}

// HYPOTHESIS: the original Vec2f and Vec3f derive from nw4r's VEC2 and VEC3 and use their comparison (the sora_enemy
// link map lists nw4r::math::VEC2::operator!=).
inline bool operator!=(const Vec2f& lhs, const Vec2f& rhs) {
    return lhs.m_x != rhs.m_x || lhs.m_y != rhs.m_y;
}
inline bool operator!=(const Vec3f& lhs, const Vec3f& rhs) {
    return lhs.m_x != rhs.m_x || lhs.m_y != rhs.m_y || lhs.m_z != rhs.m_z;
}

// TODO: clean up, give variables real names
namespace jj_800A6A78 {
extern "C" char lbl_80454F5C[];

struct Obj {
    int unk0;
    int unk4;
    void* unk8;
};

extern "C" void __ct__15cmPhotoCallBackFv(Obj* p) {
    p->unk0 = 0;
    p->unk8 = lbl_80454F5C;
    p->unk4 = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_800A6A94 {
extern "C" {
extern void __dl__FPv(void*);

void* __dt__15cmPhotoCallBackFv(void* arg0, int arg1) {
    if (arg0 != 0 && arg1 > 0) {
        __dl__FPv(arg0);
    }
    return arg0;
}
}
}

// TODO: clean up, give variables real names
namespace jj_800A6AD4 {
extern "C" void* memset(void*, int, unsigned long);
extern "C" u8 lbl_80454F28[0x14];

struct Report {
    u32 f00;
    void* f04;
    u32 f08;
    u32 f0c;
    float f10;
    u8 pad14[0x30];
    float f44;
    float f48;
    float f4c;
    u8 f50;
    u8 pad51[3];
    float f54;
    float f58;
    float f5c;
    u32 f60;
    float f64;
    float f68;
    u8 buf6c[0x40];
    u32 fac;
    u32 fb0;
    u32 fb4;
    u8 fb8;
};

// TODO: clean up, give variables real names
extern "C" Report* fn_800A6AD4(Report* self) {
    self->f04 = lbl_80454F28;
    self->f00 = 0;
    self->f08 = 0;
    self->f0c = 0;
    self->f10 = 0.4f;
    self->f44 = 0.0f;
    self->f48 = 0.0f;
    self->f4c = 0.0f;
    self->f50 = 0;
    self->f54 = 0.0f;
    self->f58 = 0.0f;
    self->f5c = 0.0f;
    self->f60 = 0;
    self->f64 = 0.0f;
    self->f68 = 0.0f;
    self->fb8 = 0;
    memset(self->buf6c, 0, 0x40);
    self->fb0 = 0;
    self->fac = 0;
    self->fb4 = 0;
    return self;
}
}

namespace jj_800A6B78 {
struct Root { char p[0x465]; unsigned char f465; };
extern "C" Root* g_gfSceneRoot;
// TODO: clean up, give variables real names
extern "C" void fn_800A6B78(cmPhotoController* self) {
    self->storeCameraParam();
    self->unk14.unk0 = 0;
    self->unk14.unk4.m_x = self->unk14.unk4.m_y = 0.0f;
    self->unk14.unkC.m_x = self->unk14.unkC.m_y = 0.0f;
    self->unk40 = -1;
    self->initCameraParam(-1);
    self->unkB8 = false;
    g_gfSceneRoot->f465 |= 0x20;
}
}

// TODO: clean up, give variables real names
namespace jj_800A6BF0 {
typedef unsigned char u8;
typedef unsigned short u16;

struct Camera {
    char pad0[0x60];
    float x, y, z;
    char pad6C[0x54];
    float a, b, c, d, e;
    char padD4[0x24];
    u16 mode;
    u16 flags;
};

struct Node {
    Node* next;
};

typedef void (Node::*Callback)(u8*);
extern "C" Callback lbl_80454F10;

struct Scene {
    char pad[0x465];
    u8 flags;
};

extern "C" Scene* g_gfSceneRoot;

struct Self {
    Camera* camera;
    char pad4[0xA8];
    Node* nodes;
    char padB0[8];
    u8 state;
    char padB9[3];
    float values[8];
};

extern "C" void calc__8gfCameraFv(Camera*);

// TODO: clean up, give variables real names
extern "C" void fn_800A6BF0(Self* self) {
    Camera* camera = self->camera;
    camera->e = self->values[0];
    camera->x = self->values[1];
    camera->y = self->values[2];
    camera->z = self->values[3];
    camera->flags |= 2;
    camera->a = self->values[4];
    camera->b = self->values[5];
    camera->d = self->values[6];
    camera->flags |= 0x80;
    camera->c = self->values[7];
    camera->flags |= 0x40;
    camera->mode = 0xE1;
    calc__8gfCameraFv(camera);

    u8 state = self->state;
    Callback callback = lbl_80454F10;
    for (Node* node = self->nodes; node; node = node->next)
        (node->*callback)(&state);

    self->state = 0;
    g_gfSceneRoot->flags &= ~0x20;
}
}

// TODO: clean up, give variables real names
extern "C" void fn_800A6CF4(void) {}

void cmPhotoController::storeCameraParam()
{
    gfCamera* c = m_cameraManager->m_cameras;
    unkBC = c->unkD0;
    unkC0 = c->m_targetPos;
    unkCC = c->m_rot.m_x;
    unkD0 = c->m_rot.m_y;
    float distance = c->unkCC;
    unkD4 = distance;
    unkD8 = c->m_rot.m_z;
    Vec3f center = c->m_centerPos;
    float aspect = c->m_aspect;
    float height = distance * (float)tan(unkBC / 2.0f);
    float width = height * aspect;
    Vec2f extentCopy;
    Vec2f extent;
    __memcpy(&extent.m_x, &width, sizeof(float));
    __memcpy(&extent.m_y, &height, sizeof(float));
    __memcpy(&extentCopy, &extent, sizeof(Vec2f));

    Vec3f vertical = unkC0;
    Vec3f horizontal = unkC0;
    Vec3f base = unkC0;
    vertical.m_x += extentCopy.m_y;
    horizontal.m_x += extentCopy.m_x;
    unkDC = center;
    unkE8 = vertical;
    unkF4 = horizontal;
    unk100 = c->unkCC;
}

cmPhotoController::unkModeParam_t cmPhotoController::getModeParam()
{
    unkModeParam_t param;
    if (unk8 == 0 || unk8 == 2) {
        cmStageParamPaused* p = &CameraController::getInstance()->m_stageCameraParamPaused;

        param.unk0 = 3.1415927f * (p->m_angle / 180.0f);
        param.unk4 = p->m_zoomDefault;
        param.unk8 = p->m_zoomIn;
        param.unkC = p->m_zoomIn;
        param.unk10 = p->m_zoomOUt;
        param.unk14 = 3.1415927f * (p->m_rotYMin / 180.0f);
        param.unk18 = 3.1415927f * (p->m_rotYMax / 180.0f);
        param.unk1C = 3.1415927f * (p->m_rotXMax / 180.0f);
        param.unk20 = 3.1415927f * (p->m_rotXMin / 180.0f);
        param.unk30 = p->m_60[0];
        param.unk34 = p->m_60[1];
        param.unk38 = p->m_60[2];
        param.unk3C = p->m_60[3];

        if (unk8 == 0) {
            param.unk24 = p->m_centerPos;
            float v = unk50 ? 0.0f : p->m_offsetRange.m_12;
            param.unk40.m_x = p->m_offsetRange.m_0;
            param.unk40.m_y = v;
            param.unk40.m_z = -5.0f;
            float range4;
            float range8;
            range8 = p->m_offsetRange.m_8;
            range4 = p->m_offsetRange.m_4;
            param.unk4C.m_x = range4;
            param.unk4C.m_y = range8;
            param.unk4C.m_z = 5.0f;
        } else {
            param.unk24.m_x = unkC0.m_x;
            param.unk24.m_y = unkC0.m_y;
            param.unk24.m_z = 0.0f;
            float range0;
            float range12;
            range12 = p->m_offsetRange.m_12;
            range0 = p->m_offsetRange.m_0;
            param.unk40.m_x = range0;
            param.unk40.m_y = range12;
            param.unk40.m_z = 0.0f;
            float range4;
            float range8;
            range8 = p->m_offsetRange.m_8;
            range4 = p->m_offsetRange.m_4;
            param.unk4C.m_x = range4;
            param.unk4C.m_y = range8;
            param.unk4C.m_z = 0.0f;
            param.unk10 = unk100;
        }
    } else {
        param.unk0 = 0.5235988f;
        param.unk4 = 180.0f;
        param.unk8 = 59.0f;
        param.unkC = 35.6f;
        param.unk10 = 200.0f;
        param.unk14 = 0.0f;
        param.unk18 = 0.8220501f;
        param.unk1C = 1.2566371f;
        param.unk20 = 1.2566371f;
        param.unk24.m_x = 0.0f;
        param.unk24.m_y = 0.0f;
        param.unk24.m_z = 0.0f;

        cmStageParamPaused paused;
        float y = paused.m_offsetRange.m_12;
        float x = paused.m_offsetRange.m_0;
        param.unk40.m_x = x;
        param.unk40.m_y = y;
        param.unk40.m_z = -5.0f;
        float range4;
        float range8;
        range8 = paused.m_offsetRange.m_8;
        range4 = paused.m_offsetRange.m_4;
        param.unk4C.m_x = range4;
        param.unk4C.m_y = range8;
        param.unk4C.m_z = 5.0f;
    }
    return param;
}

// Starts the camera of the current mode: from where the match camera is (seamless), at the locked player or figure, or
// at the default distance from the center.
void cmPhotoController::initCameraParam(int lockNo)
{
    unkModeParam_t mode = getModeParam();
    if (unk8 != 1) {
        unk40 = lockNo;
        if (lockNo >= 0) {
            cmSubject* subject;
            u32 disabled = CameraController::getInstance()->unk45;
            if (disabled & (1u << lockNo)) {
                subject = 0;
            } else {
                cmSubject* found = cmSubjectList::getSubjectByPlayerNo((u8)lockNo);
                bool active = found && found->m_isLoupeTarget;
                if (active) {
                    subject = found;
                } else {
                    subject = 0;
                }
            }
            bool found;
            if (subject) {
                unk44 = subject->m_pos;
                found = true;
            } else {
                found = false;
            }
            if (!found) {
                unk40 = -1;
            }
        }
    }
    // MATCH-ONLY: the vectors of both branches and the vector results are declared here, in this order, for their stack
    // slots.
    Vec3f scale;
    Vec3f rotation;
    Vec3f position;
    Vec3f direction;
    Vec3f clamped;
    Rect2D bounds;
    Vec3f moved;
    Vec3f scaled;
    if (unk50) {
        gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
        Matrix matrix(true);
        static_cast<nw4r::math::_MTX34&>(matrix) = camera->m_inverseViewMatrix;
        fn_8003F2AC(&matrix, &scale, &rotation, &position);
        direction = camera->m_direction;
        unk3C = -position.m_z / direction.m_z;
        Vec3fScale(&scaled, &direction, unk3C);
        Vec3fAdd(&moved, &position, &scaled);
        unk54 = moved;
        unk28.set(0.0f, 0.0f, 0.0f);
        float rotationY = rotation.m_y;
        unk34.m_x = rotation.m_x;
        unk34.m_y = rotationY;
        if (unk8 == 2) {
            clampCoord(&unk54, unk40, true);
        }
    } else if (unk40 != -1) {
        if (unk8 == 0) {
            unk28.set(0.0f, 1.0f, 0.0f);
        } else {
            unk28.set(0.0f, 3.0f, 0.0f);
        }
        unk34.m_x = -0.22689281f;
        unk34.m_y = 0.0f;
        unk3C = mode.unk8;
        if (unk8 == 0) {
            cmSubject* subject;
            int player = unk40;
            u32 disabled = CameraController::getInstance()->unk45;
            if (disabled & (1u << player)) {
                subject = 0;
            } else {
                cmSubject* found = cmSubjectList::getSubjectByPlayerNo((u8)player);
                bool active = found && found->m_isLoupeTarget;
                if (active) {
                    subject = found;
                } else {
                    subject = 0;
                }
            }
            float angle = mode.unk0;
            float distance = unk3C;
            if (subject) {
                float tangent = (float)tan(angle);
                float ratio = (float)tan(0.5235988f) / tangent;
                float subjectDistance = 2.0f * subject->unk6C * ratio;
                distance = nw4r::math::FSelect(distance - subjectDistance, distance, subjectDistance);
            }
            unk3C = distance;
            unk3C = clamp(unk3C, mode.unkC, mode.unk10);
            __memcpy(&bounds, &CameraController::getInstance()->m_stageCameraBounds, sizeof(bounds));
            clamp(&clamped, unk44, bounds);
            if (clamped != unk44) {
                unk3C = mode.unk10;
            }
        }
    } else {
        if (unk8 == 0) {
            unk28.set(0.0f, 0.0f, 0.0f);
        } else {
            unk28.set(0.0f, 8.0f, 0.0f);
        }
        unk34.m_x = 0.0f;
        unk34.m_y = 0.0f;
        unk3C = mode.unk4;
    }
}

void cmPhotoController::update(float deltaFrame)
{
    switch (unkC) {
    case 0: updateShot(); break;
    case 1: updateMoveFig(); break;
    }
}

extern "C" void (cmPhotoCallBack::*lbl_80454F1C)(u8*);
// HYPOTHESIS: the photo mode: the control moves the target, the rotation and the distance around the locked player,
// figure or center; the camera follows by 30% of the remaining way per frame (at once when closer than 0.1).
void cmPhotoController::updateShot()
{
    float frame = unk10;
    gfCamera* camera = m_cameraManager->m_cameras;
    unkModeParam_t mode = getModeParam();
    camera->unkD0 = mode.unk0;
    // BYTES: the stack slots and the registers follow the order of these declarations.
    Vec3f viewUp;
    Vec3f right;
    Vec3f result;
    Vec3f position;
    Vec3f target;
    Vec3f delta;
    Vec3f step;
    Vec2f rotationResult;
    Vec2f rotation;
    Vec2f rotationDelta;
    Vec2f rotationStep;
    Rect2D range;
    Vec2f move;
    utListNode* node;
    int lockNo;
    bool seamless = unk50;
    lockNo = unk40;
    switch (unk8) {
    case 0: updateLockPlayerNo(&unk50, &unk40, &unk14); break;
    case 1: updateLockFigNo(&unk50, &unk40, &unk14); break;
    case 2: break;
    }
    if (seamless != unk50 || unk40 != lockNo) {
        initCameraParam(unk40);
    }
    if (unk50) {
        unk44 = unk54;
    } else {
        int no = unk40;
        if (no != -1) {
            if (unk8 == 0) {
                cmSubject* subject;
                u32 disabled = CameraController::getInstance()->unk45;
                if (disabled & (1u << no)) {
                    subject = 0;
                } else {
                    cmSubject* found = cmSubjectList::getSubjectByPlayerNo((u8)no);
                    bool active = found && found->m_isLoupeTarget;
                    if (active) {
                        subject = found;
                    } else {
                        subject = 0;
                    }
                }
                if (subject) {
                    unk44 = subject->m_pos;
                }
            } else {
                if (unk6C[no].unkC_0 && &unk44) {
                    unk44 = unk6C[no].unk0;
                }
            }
        } else {
            unkModeParam_t param = getModeParam();
            float z = param.unk24.m_z;
            float y = param.unk24.m_y;
            float x = param.unk24.m_x;
            Vec3f center(x, y, z);
            unk44 = center;
        }
    }
    if (!unk50 && unk8 == 1) {
        getMoveRange(&range);
        clamp(&unk44, unk44, range);
    }
    // MATCH-ONLY: the vector results, the member pointer of the callback loop and the two directions are declared here,
    // in this order, for their stack slots. HYPOTHESIS: the original has the directions and the loop in inlined
    // functions.
    Vec3f vertical;
    Vec3f horizontal;
    Vec3f sum;
    Vec3f difference;
    Vec3f scaled;
    Vec3f moved;
    void (cmPhotoCallBack::*photoMoved)(u8*);
    Vec3f up;
    Vec3f direction;
    float ratio = unk3C / 100.0f;
    float excess = ratio - 1.0f;
    float speed = frame * nw4r::math::FSelect(excess, ratio, 1.0f);
    move.m_x = 3.0f * unk14.unk4.m_x * speed;
    move.m_y = 2.5f * unk14.unk4.m_y * speed;
    if (unk40 != -1) {
        up.set(0.0f, 1.0f, 0.0f);
        direction = m_cameraManager->m_cameras->m_direction;
        right.m_x = direction.m_y * up.m_z - direction.m_z * up.m_y;
        right.m_y = direction.m_z * up.m_x - direction.m_x * up.m_z;
        right.m_z = direction.m_x * up.m_y - direction.m_y * up.m_x;
        right.normalize();
        viewUp.m_x = right.m_y * direction.m_z - right.m_z * direction.m_y;
        viewUp.m_y = right.m_z * direction.m_x - right.m_x * direction.m_z;
        viewUp.m_z = right.m_x * direction.m_y - right.m_y * direction.m_x;
        viewUp.normalize();
        Vec3fScale(&vertical, &viewUp, move.m_y);
        Vec3fAdd(&unk28, &unk28, &vertical);
        Vec3fScale(&horizontal, &right, move.m_x);
        Vec3fAdd(&unk28, &unk28, &horizontal);
    } else {
        unk28.m_x += move.m_x;
        unk28.m_y += move.m_y;
    }
    unk34.m_x -= 0.05f * unk14.unkC.m_y * frame;
    unk34.m_y += 0.1f * unk14.unkC.m_x * frame;
    float zoom = 0.0f;
    if (unk14.unk0 & 1) zoom = 100.0f;
    if (unk14.unk0 & 2) zoom = -100.0f;
    float lengthSq;
    float rotationLengthSq;
    float lastDistance = unk3C;
    unk3C = lastDistance * (1.0f - 0.001f * zoom * frame);
    if (!unk50 || unkB8 || unk8 == 2) {
        if (clampCoord(&unk44, unk40, false)) {
            unk50 = false;
        }
    }
    float distance = unk3C;
    float distanceDelta = distance - lastDistance;
    if (nw4r::math::FAbs(distanceDelta) >= 0.1f) {
        distance = lastDistance + 0.3f * distanceDelta;
    }
    camera->unkCC = distance;
    camera->unkFA.m_mask |= 0x80;
    position = camera->m_targetPos;
    Vec3fAdd(&sum, &unk44, &unk28);
    target = sum;
    Vec3fSub(&difference, &target, &position);
    delta = difference;
    lengthSq = delta.m_x * delta.m_x + delta.m_y * delta.m_y + delta.m_z * delta.m_z;
    float length = lengthSq * rsqrtf(lengthSq);
    if (length >= 0.1f) {
        Vec3fScale(&scaled, &delta, 0.3f);
        step = scaled;
        Vec3fAdd(&moved, &position, &step);
        result = moved;
    } else {
        result = target;
    }
    camera->m_targetPos = result;
    camera->unkFA.m_mask |= 2;
    rotation.m_x = camera->m_rot.m_x;
    rotation.m_y = camera->m_rot.m_y;
    rotationDelta = unk34 - rotation;
    rotationLengthSq = rotationDelta.m_x * rotationDelta.m_x + rotationDelta.m_y * rotationDelta.m_y;
    float rotationLength = rotationLengthSq * rsqrtf(rotationLengthSq);
    if (rotationLength >= 0.1f) {
        rotationStep = rotationDelta * 0.3f;
        rotationResult = rotation + rotationStep;
    } else {
        rotationResult = unk34;
    }
    camera->m_rot.m_x = rotationResult.m_x;
    camera->m_rot.m_y = rotationResult.m_y;
    camera->m_transformFlag.m_mask = 0xE1;
    camera->calc();
    if (!unkB8) {
        if (unk14.unk0 != 0 || unk14.unk4 != Vec2f(0.0f, 0.0f) || unk14.unkC != Vec2f(0.0f, 0.0f)) {
            u8 state; // never set: only photoExit gets the state here
            photoMoved = lbl_80454F1C;
            for (node = unkAC.getHead(); node != NULL; node = node->m_next) {
                (static_cast<cmPhotoCallBack*>(node)->*photoMoved)(&state);
            }
            unkB8 = true;
        }
    }
}

extern "C" void fn_800A7D5C(void) {}

// Keeps the offset, the rotation and the distance of the camera inside the limits of the mode; returns whether a limit
// changed one of them.
bool cmPhotoController::clampCoord(const Vec3f* target, int lockNo, bool seamless)
{
    unkModeParam_t mode = getModeParam();
    Vec3f lastOffset = unk28;
    Vec2f lastRotation = unk34;
    float lastDistance = unk3C;
    if (unk8 != 2) {
        bool hasRange = mode.unk40.m_x != mode.unk4C.m_x || mode.unk40.m_y != mode.unk4C.m_y;
        if (hasRange) {
            unk28.m_x = clamp(unk28.m_x, mode.unk40.m_x, mode.unk4C.m_x);
            unk28.m_y = clamp(unk28.m_y, mode.unk40.m_y, mode.unk4C.m_y);
        }
        unk28.m_z = clamp(unk28.m_z, mode.unk40.m_z, mode.unk4C.m_z);
    } else {
        Vec3f center = m_cameraManager->m_cameras[0].m_centerPos;
        float depth;
        float originX = unkDC.m_x;
        depth = center.m_z - unkDC.m_z;
        float edgeX = unkE8.m_x;
        float slopeH = (unkE8.m_z - unkDC.m_z) / (edgeX - originX);
        float slopeW = (unkF4.m_z - unkDC.m_z) / (unkF4.m_x - originX);
        float minX = mode.unk40.m_x;
        float maxX = mode.unk4C.m_x;
        float x = unk28.m_x;
        float y = unk28.m_y;
        float lineH = (depth + slopeH * originX) / slopeH;
        float lineW = (depth + slopeW * originX) / slopeW;
        float width = unkC0.m_x - lineW;
        double absWidth = __fabs(width);
        float halfWidth = (float)absWidth;
        double absHeight = __fabs(unkC0.m_x - lineH);
        float halfHeight = (float)absHeight;
        double absMaxX = __fabs(maxX);
        float extraMaxX = (float)absMaxX;
        double absMinX = __fabs(minX);
        float extraMinX = (float)absMinX;
        unk28.m_x = clamp(x, -(halfWidth + extraMinX), halfWidth + extraMaxX);
        float maxY = mode.unk4C.m_y;
        double absMaxY = __fabs(maxY);
        float extraMinY = (float)__fabs(mode.unk40.m_y);
        unk28.m_y = clamp(y, -(halfHeight + extraMinY), halfHeight + (float)absMaxY);
        float z = unk28.m_z;
        unk28.m_z = clamp(z, mode.unk40.m_z, mode.unk4C.m_z);
        float over;
        float left = mode.unk3C - unkC0.m_x;
        float right = mode.unk38 - unkC0.m_x;
        float up = mode.unk30 - unkC0.m_y;
        float down = mode.unk34 - unkC0.m_y;
        if (mode.unk3C != -1.0f) {
            over = unk28.m_x - left;
            unk28.m_x = nw4r::math::FSelect(over, unk28.m_x, left);
        }
        if (mode.unk38 != -1.0f) {
            over = unk28.m_x - right;
            unk28.m_x = nw4r::math::FSelect(over, right, unk28.m_x);
        }
        if (mode.unk30 != -1.0f) {
            over = unk28.m_y - up;
            unk28.m_y = nw4r::math::FSelect(over, up, unk28.m_y);
        }
        if (mode.unk34 != -1.0f) {
            over = unk28.m_y - down;
            unk28.m_y = nw4r::math::FSelect(over, unk28.m_y, down);
        }
    }
    if (unk8 != 2) {
        Rect2D range;
        getMoveRange(&range);
        Rect2D offsetRange;
        offsetRange.m_left = range.m_left - target->m_x;
        offsetRange.m_right = range.m_right - target->m_x;
        offsetRange.m_up = range.m_up - target->m_y;
        offsetRange.m_down = range.m_down - target->m_y;
        clamp(&unk28, unk28, offsetRange);
    }
    if (unk8 != 2) {
        unk34.m_x = clamp(unk34.m_x, -mode.unk18, mode.unk14);
        unk34.m_y = clamp(unk34.m_y, -mode.unk20, mode.unk1C);
    }
    if (unk8 == 0) {
        cmSubject* subject;
        int player = unk40;
        u32 disabled = CameraController::getInstance()->unk45;
        if (disabled & (1u << player)) {
            subject = 0;
        } else {
            cmSubject* found = cmSubjectList::getSubjectByPlayerNo((u8)player);
            bool active = found && found->m_isLoupeTarget;
            if (active) {
                subject = found;
            } else {
                subject = 0;
            }
        }
        float angle = mode.unk0;
        float distance = unk3C;
        if (subject) {
            float tangent = (float)tan(angle);
            float ratio = (float)tan(0.5235988f) / tangent;
            float subjectDistance = 2.0f * subject->unk6C * ratio;
            distance = nw4r::math::FSelect(distance - subjectDistance, distance, subjectDistance);
        }
        unk3C = distance;
    }
    unk3C = clamp(unk3C, mode.unkC, mode.unk10);
    return unk28.m_x != lastOffset.m_x || unk28.m_y != lastOffset.m_y || unk28.m_z != lastOffset.m_z ||
           unk34.m_x != lastRotation.m_x || unk34.m_y != lastRotation.m_y || unk3C != lastDistance;
}

// HYPOTHESIS: the sora map names this cmPhotoController::getMoveRange: the rectangle that the target of the photo camera
// may move in, from the stage camera limits (narrowed by the view of the camera when the mode parameters agree).
void cmPhotoController::getMoveRange(Rect2D* range)
{
    if (unk8 == 0 || unk8 == 2) {
        Rect2D bounds = CameraController::getInstance()->m_stageCameraBounds;
        Vec2f min(bounds.m_left, bounds.m_down);
        Vec2f max(bounds.m_right, bounds.m_up);
        unkModeParam_t mode = getModeParam();
        if (mode.unk40.m_x == mode.unk4C.m_x) {
            gfCamera* camera = m_cameraManager->m_cameras;
            float fov = camera->unkD0;
            float tangent = (float)tan(0.5f * fov);
            float tangentX = tangent * camera->m_aspect;
            float distance = unk3C;
            float viewHeight = tangent * distance;
            float viewWidth = tangentX * distance;
            // BYTES: the last four lines reuse the loads of the subtraction, which only const views of both corners
            // give.
            const Vec2f& low = min;
            const Vec2f& high = max;
            Vec2f limit;
            Vec2f half = (high - low) * 0.5f;
            float halfWidth = half.m_x;
            float overX = viewWidth - halfWidth;
            limit.m_x = nw4r::math::FSelect(overX, halfWidth, viewWidth);
            float halfHeight = half.m_y;
            float overY = viewHeight - halfHeight;
            limit.m_y = nw4r::math::FSelect(overY, halfHeight, viewHeight);
            min.m_x = low.m_x + limit.m_x;
            min.m_y = low.m_y + limit.m_y;
            max.m_x = high.m_x - limit.m_x;
            max.m_y = high.m_y - limit.m_y;
        } else {
            Vec2f center = (max + min) * 0.5f;
            Vec2f half = (max - min) * 0.5f;
            min = center - half * 0.5f;
            max = center + half * 0.5f;
        }
        float left, right, up, down;
        down = min.m_y;
        up = max.m_y;
        right = max.m_x;
        left = min.m_x;
        range->m_left = left;
        range->m_right = right;
        range->m_up = up;
        range->m_down = down;
    } else {
        range->m_left = -40.0f;
        range->m_right = 40.0f;
        range->m_up = 33.0f;
        range->m_down = 3.4f;
    }
}

// HYPOTHESIS: the figure move mode: the camera glides to the shared target position, the fixed angles and the fixed
// distance, by 30% of the remaining way per frame and snapping when closer than 0.1.
void cmPhotoController::updateMoveFig()
{
    gfCamera* camera = m_cameraManager->m_cameras;
    Vec2f rotationTarget(-1.553343f, 0.0f);
    float distance = 250.0f;
    camera->unkD0 = 0.2617994f;
    Vec3f target(unk64, 0.0f, unk68);
    Vec3f position;
    position = camera->m_targetPos;
    Vec3f delta;
    Vec3f difference; // MATCH-ONLY: the results of the vector functions have stack slots of their own, here and below.
    Vec3fSub(&difference, &target, &position);
    delta = difference;
    float lengthSq = delta.m_x * delta.m_x + delta.m_y * delta.m_y + delta.m_z * delta.m_z;
    float length = lengthSq * rsqrtf(lengthSq);
    if (length < 0.1f) {
        position = target;
    } else {
        Vec3f moved;
        Vec3f scaled;
        Vec3fScale(&scaled, &delta, 0.3f);
        Vec3fAdd(&moved, &position, &scaled);
        position = moved;
    }
    camera->m_targetPos = position;
    camera->unkFA.m_mask |= 2;
    Vec2f rotation(camera->m_rot);
    Vec2f rotationDelta;
    rotationDelta = rotationTarget - rotation;
    float rotationLengthSq = rotationDelta.m_x * rotationDelta.m_x + rotationDelta.m_y * rotationDelta.m_y;
    float rotationLength = rotationLengthSq * rsqrtf(rotationLengthSq);
    if (rotationLength < 0.1f) {
        rotation = rotationTarget;
    } else {
        rotation = rotation + rotationDelta * 0.3f;
    }
    float currentDistance = camera->unkCC;
    float remaining = distance - currentDistance;
    if (remaining < 0.1f) {
        currentDistance = distance;
    } else {
        currentDistance = currentDistance + remaining * 0.3f;
    }
    camera->m_targetPos = position;
    camera->unkFA.m_mask |= 2;
    camera->m_rot.m_x = rotation.m_x;
    camera->m_rot.m_y = rotation.m_y;
    camera->unkCC = currentDistance;
    camera->unkFA.m_mask |= 0x80;
    camera->m_rot.m_z = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->m_transformFlag.m_mask = 0xE1;
    camera->calc();
}

void cmPhotoController::updateLockPlayerNo(bool* seamless, int* playerNo, const unk14_t* control)
{
    int action;
    if (control->unk0 & 0x10) action = 1;
    else if (control->unk0 & 4) action = 2;
    else {
        action = 0;
        if (control->unk0 & 8) action = 3;
    }
    if (*seamless && action) {
        *seamless = false;
        return;
    }
    switch (action) {
    case 0: break;
    case 1: *playerNo = -1; break;
    case 2: {
        cmSubject* subject;
        if (*playerNo < -1) *playerNo = -1;
        do {
            int player = ++*playerNo;
            if (player >= 7) {
                *playerNo = -1;
                break;
            }
            u32 disabled = CameraController::getInstance()->unk45;
            if (disabled & (1u << player)) {
                subject = 0;
            } else {
                subject = cmSubjectList::getSubjectByPlayerNo((u8)player);
                bool active = subject && subject->m_isLoupeTarget;
                switch (active) {
                case false: subject = 0; break;
                default: break;
                }
            }
        } while (!subject);
        break;
    }
    case 3: {
        cmSubject* subject;
        if (*playerNo < 0) *playerNo = 7;
        do {
            int player = --*playerNo;
            if (player < 0) {
                *playerNo = -1;
                break;
            }
            u32 disabled = CameraController::getInstance()->unk45;
            if (disabled & (1u << player)) {
                subject = 0;
            } else {
                subject = cmSubjectList::getSubjectByPlayerNo((u8)player);
                bool active = subject && subject->m_isLoupeTarget;
                switch (active) {
                case false: subject = 0; break;
                default: break;
                }
            }
        } while (!subject);
        break;
    }
    }
}

void cmPhotoController::updateLockFigNo(bool* seamless, int* figNo, const unk14_t* control)
{
    int action;
    if (control->unk0 & 0x10) action = 1;
    else if (control->unk0 & 4) action = 2;
    else {
        action = 0;
        if (control->unk0 & 8) action = 3;
    }
    switch (action) {
    case 0: break;
    case 1: *figNo = -1; break;
    case 2:
        if (*figNo < -1) *figNo = -1;
        do {
            ++*figNo;
            if (*figNo >= 4) {
                *figNo = -1;
                break;
            }
        } while (!unk6C[*figNo].unkC_0);
        break;
    case 3:
        if (*figNo < 0) *figNo = 4;
        do {
            --*figNo;
            if (*figNo < 0) {
                *figNo = -1;
                break;
            }
        } while (!unk6C[*figNo].unkC_0);
        break;
    }
}

void cmPhotoController::setFigPosList(int figNo, const Vec3f* position)
{
    unk6C[figNo].unk0.m_x = position->m_x;
    unk6C[figNo].unk0.m_y = position->m_y;
    unk6C[figNo].unk0.m_z = position->m_z;
    unk6C[figNo].unkC_0 = 1;
}

void cmPhotoController::removeFigPosList(int figNo)
{
    unk6C[figNo].unkC_0 = 0;
}

void cmPhotoController::updateControl(const gfPadStatus* pad, bool menu)
{
    unk14_t control = getControl(pad, menu);
    unk14.unk0 = control.unk0;
    __memcpy(&unk14.unk4, &control.unk4, sizeof(unk14.unk4));
    __memcpy(&unk14.unkC, &control.unkC, sizeof(unk14.unkC));
}

namespace jj_800A8C18 {
extern "C" {
extern void* memset(void*, int, unsigned long);
extern void getControl__17cmPhotoControllerFPC11gfPadStatusb(void*, void*, void*, int);
union FloatInt { float f; unsigned int i; };
struct Pair { FloatInt x, y; };
struct Result { unsigned char a; Pair p1, p2; };
struct Local {
    unsigned char r_a; char pad1[3];
    unsigned int r_x1, r_y1, r_x2, r_y2;
    unsigned char r_a2; char pad1b[3];
    FloatInt t_x1, t_y1, t_x2, t_y2;
    unsigned char acc_a; char pad2[3];
    Pair p1, p2;
};
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_800A8C18(void* arg0, int arg1) {
    gfPadStatus padStatus;
    Local loc;
    memset(&loc.acc_a, 0, 0x14);
    for (int i = 0; i < 8; i++) {
        g_gfPadSystem->getSysPadStatus(i, &padStatus);
        if (padStatus.m_error != 0) continue;
        getControl__17cmPhotoControllerFPC11gfPadStatusb(&loc.r_a, arg0, &padStatus, arg1);
        loc.r_a2 = loc.r_a;
        loc.t_x1.i = loc.r_x1;
        loc.t_y1.i = loc.r_y1;
        loc.t_x2.i = loc.r_x2;
        loc.t_y2.i = loc.r_y2;
        loc.acc_a |= loc.r_a;
        loc.p1.x.f += loc.t_x1.f;
        loc.p1.y.f += loc.t_y1.f;
        loc.p2.x.f += loc.t_x2.f;
        loc.p2.y.f += loc.t_y2.f;
    }
    loc.p1.x.f = clamp(loc.p1.x.f, -1.0f, 1.0f);
    loc.p1.y.f = clamp(loc.p1.y.f, -1.0f, 1.0f);
    loc.p2.x.f = clamp(loc.p2.x.f, -1.0f, 1.0f);
    loc.p2.y.f = clamp(loc.p2.y.f, -1.0f, 1.0f);
    *(Result*)((char*)arg0 + 0x14) = *(Result*)&loc.acc_a;
}
}
}

extern "C" void fn_800A8DA8(cmPhotoController* self, int mode)
{
    self->unk8 = mode;
    self->initCameraParam(self->unk40);
}

extern const struct {
    u8 unk0;
    u8 unk1;
    u32 unk4[4];
} lbl_804078F8[5], lbl_8040795C[5];

cmPhotoController::unk14_t cmPhotoController::getControl(const gfPadStatus* pad, bool menu)
{
    unk14_t control;
    control.unk0 = 0;
    control.unk4.m_x = control.unk4.m_y = 0.0f;
    control.unkC.m_x = control.unkC.m_y = 0.0f;
    if (unk60 > 0) return control;
    const __typeof__(lbl_804078F8[0])* mapping = lbl_804078F8;
    if (menu) mapping = lbl_8040795C;
    for (int count = 0; count < 5; ++count, ++mapping) {
        u32 buttons = mapping->unk4[pad->m_controllerType];
        if (mapping->unk0) {
            if ((pad->m_buttonsCurrentFrame2.bits & buttons) == buttons &&
                (pad->m_buttonsPressedThisFrame.bits & buttons)) {
                control.unk0 |= mapping->unk1;
            }
        } else {
            if (buttons && (pad->m_buttonsCurrentFrame2.bits & buttons) == buttons) {
                control.unk0 |= mapping->unk1;
            }
        }
    }
    if (!menu) {
        getTrackingControl(pad, &control.unk4);
        getOrbitControl(pad, &control.unkC);
    } else {
        getOrbitControlWithMenu(pad, &control.unkC);
    }
    return control;
}

// HYPOTHESIS: the direction pad as a full tilt of one axis (right and up positive).
static inline void getDpadTilt(u32 buttons, s8* x, s8* y) {
    *x = 0;
    *y = 0;
    if (buttons & GF_PAD_BUTTON_BIT_DPAD_RIGHT) *x = 127;
    if (buttons & GF_PAD_BUTTON_BIT_DPAD_LEFT) *x = -127;
    if (buttons & GF_PAD_BUTTON_BIT_DPAD_DOWN) *y = -127;
    if (buttons & GF_PAD_BUTTON_BIT_DPAD_UP) *y = 127;
}

static inline s8 clampTilt(int value) {
    int low = value > -128 ? value : -128;
    return low < 127 ? low : 127;
}

// HYPOTHESIS: a tilt beyond the dead zone of 30 as a fraction of the 97 that remain.
static inline float tiltToUnit(s8 tilt) {
    int value = tilt;
    int sign = value >> 31;
    int magnitude = ((sign ^ value) - sign) - 30;
    if (magnitude > 0) {
        float unit = (float)magnitude / 97.0f;
        if (tilt < 0) unit = -unit;
        return unit;
    }
    return 0.0f;
}

// HYPOTHESIS: the movement of the tracked target: the direction pad (or the sub stick on the GameCube-style
// controllers) and, once the camera has settled (state 2), the stick on top.
// MATCH-ONLY: a stick is added to a zeroed tilt; the original sign-extends such a sum again at every use.
void cmPhotoController::getTrackingControl(const gfPadStatus* pad, Vec2f* control)
{
    s8 x;
    s8 y;
    switch (pad->m_controllerType) {
    case gfPadType::GCC: {
        getDpadTilt(pad->m_buttonsCurrentFrame2.bits, &x, &y);
        if (x == 0 && y == 0) {
            x = 0;
            y = 0;
            x += pad->m_subStickX;
            y += pad->m_subStickY;
        }
        if (unk8 == 2) {
            x = clampTilt(x + pad->m_stickX);
            y = clampTilt(y + pad->m_stickY);
        }
        break;
    }
    case gfPadType::WII_CLASSIC: {
        getDpadTilt(pad->m_buttonsCurrentFrame2.bits, &x, &y);
        if (x == 0 && y == 0) {
            x = 0;
            y = 0;
            x += pad->m_subStickX;
            y += pad->m_subStickY;
        }
        if (unk8 == 2) {
            x = clampTilt(x + pad->m_stickX);
            y = clampTilt(y + pad->m_stickY);
        }
        break;
    }
    case gfPadType::WIIMOTE: {
        u32 buttons = pad->m_buttonsCurrentFrame2.bits;
        if (buttons & GF_PAD_BUTTON_BIT_A) {
            getDpadTilt(buttons, &x, &y);
        } else if (unk8 == 2) {
            getDpadTilt(buttons, &x, &y);
        } else {
            x = 0;
            y = 0;
        }
        break;
    }
    case gfPadType::NUNCHUK: {
        getDpadTilt(pad->m_buttonsCurrentFrame2.bits, &x, &y);
        if (unk8 == 2) {
            x = clampTilt(x + pad->m_stickX);
            y = clampTilt(y + pad->m_stickY);
        }
        break;
    }
    }
    control->m_x = tiltToUnit(x);
    control->m_y = tiltToUnit(y);
}

// HYPOTHESIS: the rotation around the target: the stick (the direction pad of a Wii Remote held without A and B);
// nothing turns the camera in the state 2.
// MATCH-ONLY: a stick is added to a zeroed tilt; the original sign-extends such a sum again at every use.
void cmPhotoController::getOrbitControl(const gfPadStatus* pad, Vec2f* control)
{
    if (unk8 == 2) {
        control->m_x = control->m_y = 0.0f;
        return;
    }
    s8 x;
    s8 y;
    switch (pad->m_controllerType) {
    case gfPadType::GCC:
        x = 0;
        y = 0;
        x += pad->m_stickX;
        y += pad->m_stickY;
        break;
    case gfPadType::WII_CLASSIC:
        x = 0;
        y = 0;
        x += pad->m_stickX;
        y += pad->m_stickY;
        break;
    case gfPadType::WIIMOTE: {
        if (!(pad->m_buttonsCurrentFrame2.bits & (GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_B))) {
            getDpadTilt(pad->m_buttonsCurrentFrame2.bits, &x, &y);
        } else {
            x = 0;
            y = 0;
        }
        break;
    }
    case gfPadType::NUNCHUK:
        x = 0;
        y = 0;
        x += pad->m_stickX;
        y += pad->m_stickY;
        break;
    }
    control->m_x = tiltToUnit(x);
    control->m_y = tiltToUnit(y);
}

// HYPOTHESIS: the same while the menu uses the stick: the sub stick, the direction pad of the Wii Remote with L and the
// direction pad of the Nunchuk.
// MATCH-ONLY: a stick is added to a zeroed tilt; the original sign-extends such a sum again at every use.
void cmPhotoController::getOrbitControlWithMenu(const gfPadStatus* pad, Vec2f* control)
{
    if (unk8 == 2) {
        control->m_x = control->m_y = 0.0f;
        return;
    }
    s8 x;
    s8 y;
    switch (pad->m_controllerType) {
    case gfPadType::GCC:
        x = 0;
        y = 0;
        x += pad->m_subStickX;
        y += pad->m_subStickY;
        break;
    case gfPadType::WII_CLASSIC:
        x = 0;
        y = 0;
        x += pad->m_subStickX;
        y += pad->m_subStickY;
        break;
    case gfPadType::WIIMOTE: {
        u32 buttons = pad->m_buttonsCurrentFrame2.bits;
        if (buttons & GF_PAD_BUTTON_BIT_L) {
            getDpadTilt(buttons, &x, &y);
        } else {
            x = 0;
            y = 0;
        }
        break;
    }
    case gfPadType::NUNCHUK:
        getDpadTilt(pad->m_buttonsCurrentFrame2.bits, &x, &y);
        break;
    }
    control->m_x = tiltToUnit(x);
    control->m_y = tiltToUnit(y);
}

void cmPhotoController::setFreezeMode(void* p1)
{
    int delta = -1;
    if (p1) delta = 1;
    unk60 += delta;
}

void cmPhotoController::setSeamless(bool seamless)
{
    bool result = true;
    bool active = seamless || unk60 > 0;
    if (!active) {
        if (unkAC.getLength() == 0) result = false;
    }
    unk50 = result;
}

void cmPhotoController::addCallBack(utListNode* cb)
{
    unkAC.addTail(cb);
}

void cmPhotoController::removeCallBack(utListNode* cb)
{
    if (cb) {
        unkAC.removeExist(cb);
    }
}

cmPhotoController::unk28_t cmPhotoController::store()
{
    unk28_t state;
    memset(&state, 0, sizeof(state));
    state.unk0.m_x = unk28.m_x;
    state.unk0.m_y = unk28.m_y;
    state.unk0.m_z = unk28.m_z;
    state.unkC.m_x = unk34.m_x;
    state.unkC.m_y = unk34.m_y;
    state.unk14 = unk3C;
    state.unk18 = unk40;
    state.unk1C.m_x = unk44.m_x;
    state.unk1C.m_y = unk44.m_y;
    state.unk1C.m_z = unk44.m_z;
    return state;
}

void cmPhotoController::restore(const unk28_t& state)
{
    unk28.m_x = state.unk0.m_x;
    unk28.m_y = state.unk0.m_y;
    unk28.m_z = state.unk0.m_z;
    unk34.m_x = state.unkC.m_x;
    unk34.m_y = state.unkC.m_y;
    unk3C = state.unk14;
    unk40 = state.unk18;
    unk44.m_x = state.unk1C.m_x;
    unk44.m_y = state.unk1C.m_y;
    unk44.m_z = state.unk1C.m_z;
}
