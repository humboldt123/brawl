#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_ASCENDING
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_status_uniq_process_tag.h>
#include <ft/ft_util.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_camera.h>
#include <it/it_manager.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <so/camera/so_camera_module_simple.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/ground/so_ground_util.h>
#include <so/link/so_link_module_impl.h>
#include <so/motion/so_motion_change_param.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <so/sound/so_sound_module_impl.h>
#include <so/stageobject.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <st/stage.h>
#include <types.h>

extern "C" int fn_27_112D44(ftOwner* owner);

// HYPOTHESIS: views of the two indefinite parameter tables: 0xa812 for the star KO (kind 1), 0xa813 for the screen KO (kind 2).
struct ftDeadParamA {
    int m_0;
    int m_4;
    int m_8;
    float m_c;
    float m_10;
    float m_14;
};
struct ftDeadParamB {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    Vec3f m_14;
    Vec3f m_20;
    float m_2c;
    float m_30;
    float m_34;
    float m_38;
    float m_3c;
};

// HYPOTHESIS: the original inlines the shared constructor into the statuses; defined here only.
inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }

class ftStatusUniqProcessDead : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessDead() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixCamera(soModuleAccesser* moduleAccesser);
    int decCoin(soModuleAccesser* moduleAccesser);
};

static ftStatusUniqProcessTag g_ftStatusUniqProcessDeadTagA(0xff, 0);
static ftStatusUniqProcessTag g_ftStatusUniqProcessDeadTagB(0xff, 1);
ftStatusUniqProcessDead g_ftStatusUniqProcessDead;

// Decides how the fighter dies (kind 0: blast at the border, 1: star KO, 2: screen KO), drops its coins and starts the effects.
void ftStatusUniqProcessDead::initStatus(soModuleAccesser* moduleAccesser) {
    int entryId = moduleAccesser->getWorkManageModule().getInt(0x10000000);
    ftOwner* owner = g_ftManager->getOwner(entryId);
    moduleAccesser->getWorkManageModule().getInt(0x10000028); // the result is unused
    int deadKind = 0;
    Vec3f pos;
    Rect2D range;
    if (!moduleAccesser->getLinkModule().isModelConstraint()) {
        pos = moduleAccesser->getPostureModule().getPos();
    } else {
        pos = moduleAccesser->getLinkModule().getModelConstraintTargetNodePosition();
    }
    if (moduleAccesser->getWorkManageModule().isFlag(0x12000017) == true) {
        CameraController* camera = CameraController::getInstance();
        switch (soGroundUtil::checkDeadArea(&pos, 0.0f, soValueAccesser::getConstantFloat(moduleAccesser, 0xce4, 0))) {
        case 2: {
            if (pos.m_y > camera->unk160) {
                pos.m_y = camera->unk160;
            }
            if (pos.m_y < camera->unk164) {
                pos.m_y = camera->unk164;
            }
            pos.m_x = camera->unk158 - 0.01f;
            int coin = decCoin(moduleAccesser);
            if (coin > 0) {
                Vec2f direction;
                Vec2f speed(0.0f, 0.0f);
                direction.m_x = 1.0f;
                direction.m_y = 0.0f;
                direction.rot(0.0f, &speed);
                ftManager* manager = g_ftManager;
                int creator = moduleAccesser->m_stageObject->m_taskId;
                bool isOnlyBill = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isDropOnlyBill();
                itManager::getInstance()->createMoney(creator, &pos, &speed, coin, 1, isOnlyBill);
            }
            break;
        }
        case 3: {
            if (pos.m_y > camera->unk160) {
                pos.m_y = camera->unk160;
            }
            if (pos.m_y < camera->unk164) {
                pos.m_y = camera->unk164;
            }
            pos.m_x = 0.01f + camera->unk15C;
            int coin = decCoin(moduleAccesser);
            if (coin > 0) {
                Vec2f direction;
                Vec2f speed(0.0f, 0.0f);
                direction.m_x = 1.0f;
                direction.m_y = 0.0f;
                direction.rot(3.1415927f, &speed);
                ftManager* manager = g_ftManager;
                int creator = moduleAccesser->m_stageObject->m_taskId;
                bool isOnlyBill = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isDropOnlyBill();
                itManager::getInstance()->createMoney(creator, &pos, &speed, coin, 1, isOnlyBill);
            }
            break;
        }
        case 1: {
            if (pos.m_x > camera->unk15C) {
                pos.m_x = camera->unk15C;
            }
            if (pos.m_x < camera->unk158) {
                pos.m_x = camera->unk158;
            }
            pos.m_y = camera->unk164 - 0.01f;
            int coin = decCoin(moduleAccesser);
            if (coin > 0) {
                Vec2f direction;
                Vec2f speed(0.0f, 0.0f);
                direction.m_x = 1.0f;
                direction.m_y = 0.0f;
                direction.rot(1.5707964f, &speed);
                ftManager* manager = g_ftManager;
                int creator = moduleAccesser->m_stageObject->m_taskId;
                bool isOnlyBill = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isDropOnlyBill();
                itManager::getInstance()->createMoney(creator, &pos, &speed, coin, 1, isOnlyBill);
            }
            break;
        }
        case 0: {
            if (pos.m_x > camera->unk15C) {
                pos.m_x = camera->unk15C;
            }
            if (pos.m_x < camera->unk158) {
                pos.m_x = camera->unk158;
            }
            pos.m_y = 0.01f + camera->unk160;
            if (!g_ftManager->m_noDeadUp && !owner->isDeadUpCrushForce() && !moduleAccesser->getWorkManageModule().isFlag(0x12000023)) {
                switch (CameraController::getInstance()->m_currentControllerKind) {
                case CameraController::AI:
                case CameraController::Adventure:
                case CameraController::MeleeFixed: {
                    if (soValueAccesser::getConstantInt(moduleAccesser, 0x5a3b, 0) >= randi(100) + 1) {
                        deadKind = 2;
                    } else {
                        deadKind = 1;
                    }
                    break;
                }
                default:
                    deadKind = 1;
                    break;
                }
                break;
            }
            int coin = decCoin(moduleAccesser);
            if (coin > 0) {
                Vec2f direction;
                Vec2f speed(0.0f, 0.0f);
                direction.m_x = 1.0f;
                direction.m_y = 0.0f;
                direction.rot(4.712389f, &speed);
                ftManager* manager = g_ftManager;
                int creator = moduleAccesser->m_stageObject->m_taskId;
                bool isOnlyBill = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isDropOnlyBill();
                itManager::getInstance()->createMoney(creator, &pos, &speed, coin, 1, isOnlyBill);
            }
            break;
        }
        }
        moduleAccesser->getPostureModule().setPos(&pos);
    }
    moduleAccesser->getWorkManageModule().setInt(deadKind, 0x10000029);
    moduleAccesser->getSoundModule().setPos(&pos, 1);
    switch (deadKind) {
    case 0: {
        moduleAccesser->getCameraModule().setWhole(false);
        moduleAccesser->getVisibilityModule().setWhole(false);
        moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(-1, 0.0f, 1.0f, false, false, false, false));
        moduleAccesser->getSoundModule().stopStatusSE();
        moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x47), false, true, 1);
        SndID voice;
        soSoundModule::SoundIdList* lists = moduleAccesser->getSoundModule().getSoundIdData()->soundIdLists;
        voice = lists[3].sndIDs[0];
        int chance = soValueAccesser::getConstantInt(moduleAccesser, 0x59e9, 0);
        if (chance != 0 && randi(chance) == 0) {
            voice = lists[3].sndIDs[1];
        }
        moduleAccesser->getSoundModule().playSE(voice, true, true, 1);
        moduleAccesser->getCameraModule().reqQuake(soCameraModule::Quake_XL, moduleAccesser);
        ftManager* manager = g_ftManager;
        manager->setControllerRumbleAll(7, soValueAccesser::getConstantInt(moduleAccesser, 0x5a39, 0), 0, 0);
        moduleAccesser->getControllerModule().stopRumbleKind(7, -1);
        moduleAccesser->getControllerModule().setRumble(6, soValueAccesser::getConstantInt(moduleAccesser, 0x5a38, 0), false, -1);
        if (moduleAccesser->getWorkManageModule().isFlag(0x12000017) == true) {
            soValueAccesser::getConstantFloat(moduleAccesser, 0xce4, 0); // the result is unused
            bool isCorner = false;
            float rotZ = moduleAccesser->getEffectModule().getDeadEffectRotZ(&pos, &isCorner);
            float scale;
            if (isCorner == true) {
                scale = soValueAccesser::getConstantFloat(moduleAccesser, 0xce5, 0);
            } else {
                scale = 1.0f;
            }
            Vec3f* rot = &Vec3f(0.0f, 0.0f, 3.1415927f * rotZ);
            // MATCH-ONLY: the reference to the converted copy loads g_Stage before the arguments are evaluated.
            Stage* const& stage = static_cast<Stage*>(g_Stage);
            moduleAccesser->getEffectModule().req(static_cast<EfID>(0x17), &pos, rot, scale * stage->getFighterDeadEffectSizeRate(), 0,
                soValueAccesser::getVariableInt(moduleAccesser, 0x5225, 0));
            if (g_ftManager->m_mode == 0 && !moduleAccesser->getWorkManageModule().isFlag(0x1200002e)) {
                moduleAccesser->getCameraModule().getSubjectRange(&range, 0);
                ftManager* cameraManager = g_ftManager;
                cameraManager->setTemporaryCamera(entryId, &range, &moduleAccesser->getCameraModule().getSubjectPos(0),
                                                  moduleAccesser->getPostureModule().getLr(),
                                                  soValueAccesser::getConstantInt(moduleAccesser, 0x5a3a, 0) + 8);
                moduleAccesser->getCameraModule().setWhole(false);
            }
        } else {
            moduleAccesser->getEffectModule().req(static_cast<EfID>(0x1030012), &pos, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
        }
        break;
    }
    case 1: {
        ftDeadParamA* param = static_cast<ftDeadParamA*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa812, 0));
        moduleAccesser->getWorkManageModule().setInt(param->m_0, 0x20000001);
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        soSoundModule::SoundIdData* data = moduleAccesser->getSoundModule().getSoundIdData();
        moduleAccesser->getSoundModule().playSE(data->soundIdLists[3].sndIDs[2], true, true, 0);
        if (moduleAccesser->getStatusModule().getPrevStatusKind(0) == 0xca) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
            ftUtil::setIceEffect(moduleAccesser, 0x20000003);
            moduleAccesser->getControllerModule().setRumble(2, 0, false, 3);
        } else {
            moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(0x29, 0.0f, 1.0f, false, false, false, false));
        }
        moduleAccesser->getWorkManageModule().onFlag(0x1200001b);
        moduleAccesser->getWorkManageModule().setInt(0, 0x10000020);
        CameraController* camera = CameraController::getInstance();
        float speedY = (camera->m_stageCameraBounds.m_up * param->m_10 - pos.m_y) / param->m_4;
        moduleAccesser->getWorkManageModule().setFloat(speedY, 0x21000005);
        moduleAccesser->getWorkManageModule().setFloat(param->m_c / param->m_4, 0x21000006);
        break;
    }
    case 2: {
        ftDeadParamB* param = static_cast<ftDeadParamB*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa813, 0));
        moduleAccesser->getWorkManageModule().setInt(param->m_0, 0x20000001);
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        moduleAccesser->getWorkManageModule().onFlag(0x22000012);
        if (moduleAccesser->getStatusModule().getPrevStatusKind(0) == 0xca) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
            ftUtil::setIceEffect(moduleAccesser, 0x20000003);
            moduleAccesser->getControllerModule().setRumble(2, 0, false, 3);
        } else {
            moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(0x29, 0.0f, 1.0f, false, false, false, false));
        }
        // MATCH-ONLY: the copies through operator= keep the float loads in x, y, z order.
        Vec3f step = ((Vec3f() = param->m_20) - (Vec3f() = param->m_14)) / param->m_4;
        moduleAccesser->getWorkManageModule().setFloat(step.m_x, 0x21000004);
        moduleAccesser->getWorkManageModule().setFloat(step.m_y, 0x21000005);
        moduleAccesser->getWorkManageModule().setFloat(step.m_z, 0x21000006);
        moduleAccesser->getWorkManageModule().setFloat(param->m_14.m_x, 0x21000008);
        moduleAccesser->getWorkManageModule().setFloat(param->m_14.m_y, 0x21000009);
        moduleAccesser->getWorkManageModule().setFloat(param->m_14.m_z, 0x2100000a);
        moduleAccesser->getCameraModule().setWhole(false);
        break;
    }
    }
    moduleAccesser->getWorkManageModule().setInt(0, 0x20000004);
}

// Runs the star KO (kind 1: the fighter flies away) and the screen KO (kind 2: hit, slide down, fall); result 2 ends the status.
void ftStatusUniqProcessDead::execStatus(soModuleAccesser* moduleAccesser) {
    int result = moduleAccesser->getWorkManageModule().getInt(0x20000004);
    int deadKind = moduleAccesser->getWorkManageModule().getInt(0x10000029);
    if (result == 0) {
        switch (deadKind) {
        case 0:
            result = 2;
            break;
        case 1:
            switch (moduleAccesser->getWorkManageModule().getInt(0x20000000)) {
            case 0: {
                ftDeadParamA* param = static_cast<ftDeadParamA*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa812, 0));
                int frame = moduleAccesser->getWorkManageModule().getInt(0x20000001);
                moduleAccesser->getWorkManageModule().setInt(frame + 1, 0x20000001);
                if (frame + 1 > param->m_4) {
                    Vec3f pos = moduleAccesser->getPostureModule().getPos();
                    moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
                    moduleAccesser->getEffectModule().req(static_cast<EfID>(0x6a), &pos, &Vec3f(0.0f, 0.0f, 0.0f), soValueAccesser::getConstantFloat(moduleAccesser, 0xbe9, 0), 0, -1);
                    moduleAccesser->getSoundModule().setPos(&pos, 1);
                    moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x58), false, true, 1);
                    result = 2;
                    decCoin(moduleAccesser);
                } else {
                    Vec3f pos = moduleAccesser->getPostureModule().getPos();
                    pos.m_y += moduleAccesser->getWorkManageModule().getFloat(0x21000005);
                    pos.m_z += moduleAccesser->getWorkManageModule().getFloat(0x21000006);
                    moduleAccesser->getPostureModule().setPos(&pos);
                    if (moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
                        float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000007);
                        angle += param->m_14;
                        moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000007);
                        ftUtil::setXAngle(moduleAccesser, angle);
                    }
                }
                break;
            }
            }
            break;
        case 2: {
            ftDeadParamB* param = static_cast<ftDeadParamB*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa813, 0));
            int frame = moduleAccesser->getWorkManageModule().getInt(0x20000001);
            moduleAccesser->getWorkManageModule().setInt(frame + 1, 0x20000001);
            if (moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
                float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000007);
                angle += param->m_3c;
                moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000007);
                ftUtil::setXAngle(moduleAccesser, angle);
            }
            switch (moduleAccesser->getWorkManageModule().getInt(0x20000000)) {
            case 0:
                if (frame + 1 > param->m_4) {
                    moduleAccesser->getWorkManageModule().setInt(0, 0x20000001);
                    moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
                    moduleAccesser->getCameraModule().reqQuake(soCameraModule::Quake_XL, moduleAccesser);
                    ftManager* rumbleManager = g_ftManager;
                    rumbleManager->setControllerRumbleAll(7, soValueAccesser::getConstantInt(moduleAccesser, 0x5a39, 0), 0, 0);
                    moduleAccesser->getControllerModule().stopRumbleKind(7, -1);
                    moduleAccesser->getControllerModule().setRumble(6, soValueAccesser::getConstantInt(moduleAccesser, 0x5a38, 0), false, -1);
                    Vec3f pos = moduleAccesser->getPostureModule().getPos();
                    int coin = decCoin(moduleAccesser);
                    if (coin > 0) {
                        Vec2f speed(0.0f, 0.0f);
                        ftManager* manager = g_ftManager;
                        int creator = moduleAccesser->m_stageObject->m_taskId;
                        bool isOnlyBill = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isDropOnlyBill();
                        itManager::getInstance()->createMoney(creator, &pos, &speed, coin, 0, isOnlyBill);
                    }
                    soSoundModule::SoundIdList* lists = moduleAccesser->getSoundModule().getSoundIdData()->soundIdLists;
                    moduleAccesser->getSoundModule().playSE(lists[1].sndIDs[randi(lists[1].numSndIDs)], false, false, 0);
                } else {
                    Vec3f screenPos(moduleAccesser->getWorkManageModule().getFloat(0x21000008) + moduleAccesser->getWorkManageModule().getFloat(0x21000004), moduleAccesser->getWorkManageModule().getFloat(0x21000009) + moduleAccesser->getWorkManageModule().getFloat(0x21000005), moduleAccesser->getWorkManageModule().getFloat(0x2100000a) + moduleAccesser->getWorkManageModule().getFloat(0x21000006));
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_x, 0x21000008);
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_y, 0x21000009);
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_z, 0x2100000a);
                }
                break;
            case 1:
                if (frame + 1 > param->m_8) {
                    moduleAccesser->getWorkManageModule().setInt(2, 0x20000000);
                    moduleAccesser->getWorkManageModule().setInt(0, 0x20000001);
                    moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
                    moduleAccesser->getWorkManageModule().setFloat(param->m_2c, 0x21000005);
                    moduleAccesser->getWorkManageModule().setFloat(param->m_38, 0x21000006);
                }
                break;
            case 2:
                if (frame + 1 > param->m_c) {
                    moduleAccesser->getWorkManageModule().setInt(3, 0x20000000);
                    moduleAccesser->getWorkManageModule().setInt(0, 0x20000001);
                    moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x47), false, true, 0);
                    moduleAccesser->getCameraModule().reqQuake(soCameraModule::Quake_XL, moduleAccesser);
                    moduleAccesser->getControllerModule().setRumble(0xe, 0, false, -1);
                    result = 2;
                } else {
                    float speedY = moduleAccesser->getWorkManageModule().getFloat(0x21000005);
                    speedY += soKineticUtility::brakeSpeed(speedY, -param->m_30, param->m_34, soValueAccesser::getConstantFloat(moduleAccesser, 0xbd1, 0));
                    moduleAccesser->getWorkManageModule().setFloat(speedY, 0x21000005);
                    Vec3f screenPos(moduleAccesser->getWorkManageModule().getFloat(0x21000008) + moduleAccesser->getWorkManageModule().getFloat(0x21000004), moduleAccesser->getWorkManageModule().getFloat(0x21000009) + speedY, moduleAccesser->getWorkManageModule().getFloat(0x2100000a) + moduleAccesser->getWorkManageModule().getFloat(0x21000006));
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_x, 0x21000008);
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_y, 0x21000009);
                moduleAccesser->getWorkManageModule().setFloat(screenPos.m_z, 0x2100000a);
                }
                break;
            }
            break;
        }
        }
    }
    if (result == 2) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
    }
    moduleAccesser->getWorkManageModule().setInt(result, 0x20000004);
}

void ftStatusUniqProcessDead::execFixCamera(soModuleAccesser* moduleAccesser) {
    if (!moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
        return;
    }
    gfCamera* camera = gfCameraManager::getManager() ? gfCameraManager::getManager()->getCamera(0) : NULL;
    if (camera == NULL) {
        return;
    }
    Matrix view(reinterpret_cast<Matrix*>(camera->m_view));
    Matrix inverseView(true);
    view.inverse(&inverseView);
    Vec3f pos;
    Vec3f rot;
    Vec3f screenPos(moduleAccesser->getWorkManageModule().getFloat(0x21000008), moduleAccesser->getWorkManageModule().getFloat(0x21000009), moduleAccesser->getWorkManageModule().getFloat(0x2100000a));
    inverseView.mulPos(&screenPos, &pos);
    moduleAccesser->getPostureModule().setPos(&pos);
    inverseView.getRotate(&rot);
    if (moduleAccesser->m_stageObject->soGetSubKind() != 0x12) {
        rot.m_y += 90.0f;
    }
    moduleAccesser->getPostureModule().setRot(&rot, 0);
    moduleAccesser->m_stageObject->updateNodeSRT();
}

void ftStatusUniqProcessDead::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    int handle = moduleAccesser->getWorkManageModule().getInt(0x20000003);
    if (handle != 0) {
        moduleAccesser->getEffectModule().remove(handle);
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000003);
    }
    int frame;
    switch (moduleAccesser->getWorkManageModule().getInt(0x10000029)) {
    case 0:
        frame = soValueAccesser::getConstantInt(moduleAccesser, 0x5a3a, 0);
        break;
    case 1:
        frame = static_cast<ftDeadParamA*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa812, 0))->m_8;
        break;
    case 2:
        frame = static_cast<ftDeadParamB*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa813, 0))->m_10;
        break;
    }
    moduleAccesser->getWorkManageModule().setInt(frame, 0x1000002a);
    moduleAccesser->getWorkManageModule().onFlag(0x12000000);
}

int ftStatusUniqProcessDead::decCoin(soModuleAccesser* moduleAccesser) {
    if (g_ftManager->m_gameRule == 2) {
        int entryId = moduleAccesser->getWorkManageModule().getInt(0x10000000);
        ftOwner* owner = g_ftManager->getOwner(entryId);
        if (!moduleAccesser->getWorkManageModule().isFlag(0x1200002e) && !owner->isLostCoinDead()) {
            int coin = g_ftManager->getCoin(entryId) / 2;
            int max = soValueAccesser::getConstantInt(moduleAccesser, 0x5a4b, 0);
            if (coin > max) {
                coin = max;
            }
            g_ftManager->lostCoin(entryId, coin, true);
            soDamageAttackerInfo info;
            moduleAccesser->getDamageModule().getAttackerInfo(&info);
            if (info.m_indirectSoKind == 0 && g_ftManager->isValidEntryId(info.m_indirectEntryId) == true && entryId != info.m_indirectEntryId) {
                g_ftManager->generateCoin(info.m_indirectEntryId, coin);
            }
            return coin;
        }
    }
    return 0;
}
