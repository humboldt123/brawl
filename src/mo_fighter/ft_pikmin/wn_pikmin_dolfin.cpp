#include <types.h>

// The compiler emits the pending members of class templates last-declared-first. The native unit has the kinetic mediator,
// then the accesser, then the weapon builder, so the last two are declared up front in the opposite order.
template <class BuildConfig> class wnWeaponBuilder;
template <s32 FloatBase, s32 NumFloats, s32 IntBase, s32 NumInts, s32 IndefiniteBase, s32 NumIndefinites>
class wnExtendParamAccesser;

#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // the native unit has the mediator (text and vtable) after the other weak classes
#define WN_CONTROLLER_NULL_ARRAYS_FN // BYTES: .bss order, the clatter singleton precedes the controller one
#define WN_DAMAGE_EFFECTOR_NULL_EXTERN
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#include <wn/pikmin/wn_pikmin_dolfin.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <gf/gf_camera.h>
#include <math.h>
#include <mt/mt_common.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_slow.h>
#include <so/so_utility_lot_service.h>
#include <so/so_value_accesser.h>
#include <so/so_type_list.h>
#include <so/status/so_status_module_impl.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/stop/so_stop_module_impl.h>
#include <wn/wn_kinetic_transactor.h>
#include <so/work/so_work_manage_module_impl.h>
#include <st/stage.h>
#include <types.h>
#include <wn/pikmin/wn_pikmin_dolfin_status_uniq_process_common.h>
#include <wn/wn_activate_desc.h>

// The fighter manager entry points of the final smash (declared here: ft/ft_manager.h cannot be included after the article
// builder headers, it re-specializes the event unit instance manager).
class ftManager {
public:
    void notifyEventPikminFinalAttack(float rate, int count);
    void setFinalStatus(int status);
    void cancelFinalStatus();
};
extern ftManager* g_ftManager;

// Photo-mode controller used by the Dolfin exit path (defined in sora_melee so_photo_call_back.cpp).
class soPhotoController {
public:
    bool setFreezeMode();
};

const float wnPikminDolfin::s_unk0 = 7.5f;
const float wnPikminDolfin::s_rollFollowRate = 0.025f;

wnPikminDolfin::wnPikminDolfin(s32 articleId, const wnArticleBuildInfo& info, const wnPikminDolfinData* data) :
    wnWeaponBuilder<wnPikminDolfinModuleAccesserBuildConfig>(
        "PikminDolfin", articleId, info,
        wnModuleAccesserBuildData(0x81, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  (s32)&data->unk38, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param), m_startPos(0.0f, 0.0f, 0.0f) {
    m_moduleAccesser->getCollisionHitModule().add((soSet<soCollisionHitData>*)&data->m_hitDataStorage, 0);
    soStatusUniqProcess* uniqProcs[5] = { 0, 0, 0, 0, 0 };
    uniqProcs[1] = &g_wnPikminDolfinStatusUniqProcessCommon;
    uniqProcs[2] = &g_wnPikminDolfinStatusUniqProcessCommon;
    uniqProcs[3] = &g_wnPikminDolfinStatusUniqProcessCommon;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 5);
    Weapon::deactivate(false);
}

void wnPikminDolfin::activate(int founderTaskId, int kind, int team, Vec3f* pos) {
    wnActivateDesc desc(founderTaskId, kind, kind, kind, -1, -1, 0, 0, *pos, 0.0f, team, 0, 2, 0x80, 0, 0x35f, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.unk4DHigh = 0;
    desc.flagsLowNibble = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
    m_moduleAccesser->getMotionModule().removeOtherAnim(1);
    m_moduleAccesser->getMotionModule().addOtherAnim(1, 7, false, 0.0f, 1.0f);
    m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(4), true);
    m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(2), true);
}

void wnPikminDolfin::onDeactivate() {
    cmAIController* camera = g_cmAIController;
    if (camera != NULL) {
        camera->setUserOffset(Vec3f(0.0f, 0.0f, 0.0f), Vec2f(0.0f, 0.0f));
    }
}

void wnPikminDolfin::updateNodeSRT() {
    StageObject::updateNodeSRT();
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 1 || m_moduleAccesser->getStatusModule().getStatusKind() == 2) {
        Vec2f dir = m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(-1));
        float angle = m_moduleAccesser->getWorkManageModule().getFloat(0x21000000);
        float target = atan2f(dir.m_x, dir.m_y) * 57.29578f * -1.0f;
        angle += (target - angle) * s_rollFollowRate;
        m_moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000000);
        m_moduleAccesser->getModelModule().setNodeRotateZ(1, angle);
    }
}

void wnPikminDolfin::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 2:
        g_ftManager->setFinalStatus(0);
        break;
    case 1:
        reinterpret_cast<soPhotoController*>(1)->setFreezeMode();
        break;
    }
    if (prevStatusKind == 2) {
        g_ftManager->cancelFinalStatus();
        Stage* stage = Stage::getInstance();
        if (stage != NULL) {
            Vec3f cur = m_moduleAccesser->getPostureModule().getPos();
            Vec3f pos = cur;
            // The stage gives the Final Smash exit position; three stages pick one of two alternatives at random.
            switch (stage->m_stageKind) {
            case 0x23:
            case 0x2a:
            case 0x33:
                if (soUtilityLotService::lotRate(0.5f) == true) {
                    stage->getKirifudaPos(&pos, 3);
                } else {
                    stage->getKirifudaPos(&pos, 4);
                }
                break;
            default:
                stage->getKirifudaPos(&pos, 2);
                break;
            }
            cur.m_x = pos.m_x;
            m_moduleAccesser->getPostureModule().setPos(&cur);
        }
    } else if (prevStatusKind == 1) {
        m_startPos = m_moduleAccesser->getPostureModule().getPos();
    } else if (prevStatusKind == 3) {
        cmAIController* camera = g_cmAIController;
        if (camera != NULL) {
            camera->setUserOffset(Vec3f(0.0f, 0.0f, 0.0f), Vec2f(0.0f, 0.0f));
        }
    }
}

// Tells the fighter manager how many Pikmin the final attack carries and the rate each one contributes.
static inline void notifyFinalAttack(ftManager* manager, soWorkManageModule& work, soModuleAccesser* acc) {
    manager->notifyEventPikminFinalAttack(
        soValueAccesser::getConstantFloat(acc, 0xfa3, 0) / (float)soValueAccesser::getConstantInt(acc, 0x5dc1, 0),
        work.getInt(0x10000000));
}

void wnPikminDolfin::processFixPosition() {
    Weapon::processFixPosition();
    if (soSlow::getInstance()->isEstimate() == true && m_moduleAccesser->getStopModule().isStop() == false) {
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 2) {
            notifyFinalAttack(g_ftManager, m_moduleAccesser->getWorkManageModule(), m_moduleAccesser);
        } else if (m_moduleAccesser->getStatusModule().getStatusKind() == 1) {
            if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000000) == true) {
                m_moduleAccesser->getWorkManageModule().offFlag(0x22000000);
                g_ftManager->setFinalStatus(0);
            }
            if (m_moduleAccesser->getWorkManageModule().getInt(0x20000001) >= 0) {
                m_moduleAccesser->getWorkManageModule().decInt(0x20000001);
                float shift = 0.017453292f * m_moduleAccesser->getWorkManageModule().getFloat(0x21000001);
                cmAIController* camera = g_cmAIController;
                if (camera != NULL) {
                    gfCameraManager* manager = gfCameraManager::getManager() ? gfCameraManager::getManager() : NULL;
                    if (camera != NULL && manager != NULL) {
                        Vec3f center = manager->m_cameras[0].m_rotationOffset;
                        camera->setUserOffset(Vec3f(0.0f, 0.0f, 0.0f), Vec2f(center.m_x + shift, center.m_y));
                    }
                }
            }
        } else if (m_moduleAccesser->getStatusModule().getStatusKind() == 3) {
            if (m_moduleAccesser->getWorkManageModule().getInt(0x20000000) >= 0) {
                m_moduleAccesser->getWorkManageModule().decInt(0x20000000);
                float shift = 0.017453292f * m_moduleAccesser->getWorkManageModule().getFloat(0x21000000);
                cmAIController* camera = g_cmAIController;
                if (camera == NULL) {
                    return;
                }
                gfCameraManager* manager = gfCameraManager::getManager() ? gfCameraManager::getManager() : NULL;
                if (camera != NULL && manager != NULL) {
                    Vec3f center = manager->m_cameras[0].m_rotationOffset;
                    center.m_x = center.m_x + shift;
                    if (center.m_x <= 0.0f) {
                        camera->setUserOffset(Vec3f(0.0f, 0.0f, 0.0f), Vec2f(0.0f, center.m_y));
                    } else {
                        camera->setUserOffset(Vec3f(0.0f, 0.0f, 0.0f), Vec2f(center.m_x, center.m_y));
                    }
                }
            }
            if ((u8)m_moduleAccesser->getGroundModule().getCorrect(0) == 0) {
                Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
                float limit = pos.m_y;
                CameraController* controller = CameraController::getInstance();
                if (controller != NULL) {
                    Stage* stage = Stage::getInstance();
                    if (stage == NULL) {
                        return;
                    }
                    float offset = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa5, 0);
                    if (stage->m_stageKind == 0x35) {
                        offset = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa7, 0);
                    }
                    limit = controller->unk160 - offset;
                }
                if (pos.m_y < limit) {
                    m_moduleAccesser->getGroundModule().setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
                }
            }
        }
    }
}

bool wnPikminDolfin::notifyEventCollisionAttackCheck(u32 attackKind) {
    return false;
}
