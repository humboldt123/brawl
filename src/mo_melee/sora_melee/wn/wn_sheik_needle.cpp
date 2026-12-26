#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)
#define SO_EVENT_OBSERVER_MANAGE_S16 // the observer registration keeps the manage id as the s16 the article returns (so_event_presenter.h)
#define WN_EVENT_UNIT_NULL_CTOR_OWNER // this unit owns the weak constructors of the disabled event units (so_event_system.h)
#define SO_COLLISION_GROUP_ALIGNED // the collision group records are word-aligned (so_collision_group.h)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // the kinetic builder destructor this unit owns expands the empty mediator destructor
#define WN_KINETIC_GRAVITY_INLINE_DTOR // the article destructor expands the empty gravity energy destructor
#define SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR // the article constructor expands the observer's registering constructor
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_SHEIK_NEEDLE_UNIT
#define WN_ARTICLE_BUILDER_DTOR_OWNER // BYTES: this unit defines the builder destructors, in the original order
#define FT_PIKACHU_WEAPON_MOTION_DTOR // BYTES: the motion module builder destructor is a call
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the anim cmd sub builder constructor is emitted after the module builders
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/sheik/wn_sheik_needle.h>
#include <wn/wn_activate_desc.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <memory.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <mt/mt_prng.h>
#include <math.h>

// Registers the Sheik needle article class (kind 68) in the class info table during static initialization.
wnClassInfoImpl<68, wnSheikNeedle, wnSheikNeedleData> g_wnSheikNeedleClassInfo;

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

extern soStatusUniqProcess g_wnSheikNeedleStatusUniqProcessMove;
extern soStatusUniqProcess g_wnSheikNeedleStatusUniqProcessDrop;
extern soStatusUniqProcess g_wnSheikNeedleStatusUniqProcessStay;
extern soStatusUniqProcess g_wnSheikNeedleStatusUniqProcessJump;

#pragma push
#pragma pool_data off
wnSheikNeedle::wnSheikNeedle(s32 articleId, const wnArticleBuildInfo& info, const wnSheikNeedleData* data) :
    wnWeaponBuilder<wnSheikNeedleModuleAccesserBuildConfig>(
        "SheikNeedle", articleId, info,
        wnModuleAccesserBuildData(0x44, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(m_param) {
    soStatusUniqProcess* uniqProcs[4];
    uniqProcs[0] = &g_wnSheikNeedleStatusUniqProcessMove;
    uniqProcs[1] = &g_wnSheikNeedleStatusUniqProcessDrop;
    uniqProcs[2] = &g_wnSheikNeedleStatusUniqProcessStay;
    uniqProcs[3] = &g_wnSheikNeedleStatusUniqProcessJump;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 4);
    Weapon::deactivate(false);
}
#pragma pop

// BYTES: the destructors the article destructors call, in the original order.
template <>
soStatusModuleBuilder<wnSheikNeedleModuleAccesserBuildConfig::StatusModuleBuildConfig>::~soStatusModuleBuilder() { }
template <>
soMotionModuleBuilder<wnSheikNeedleModuleAccesserBuildConfig::MotionModuleBuildConfig>::~soMotionModuleBuilder() { }
template <>
soInsideEventManageModuleBuilder<wnSheikNeedleModuleAccesserBuildConfig::InsideEventManageModuleBuildConfig,
                                 wnSheikNeedleModuleAccesserBuildConfig::InsideEventManageModuleTypes>::~soInsideEventManageModuleBuilder() { }
wnSheikNeedleParamAccesser::~wnSheikNeedleParamAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSheikNeedleModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<wnSheikNeedleModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

// Throws the needle: a flagged throw only requests status 1; otherwise the needle flies at constant speed along
// a fixed angle (steeper in the air) mirrored by the facing, and is rotated to point along its flight path.
// HYPOTHESIS: situation 2 is the air; status 1 is the drop status and status 0 the move status (the order the
// constructor registers their unique processes).
void wnSheikNeedle::activate(int founderTaskId, int resourceId, int team, const Vec3f* pos, bool flag, int situation, float lr) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80, 0,
                        0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    Weapon::activate(&desc);
    soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
    soPostureModule& posture = m_moduleAccesser->getPostureModule();
    soStatusModule& status = m_moduleAccesser->getStatusModule();
    m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
    if (flag) {
        status.changeStatusRequest(1, m_moduleAccesser);
        return;
    }
    wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    soKineticEnergyRotNormal& rotation = dynamic_cast<soKineticEnergyRotNormal&>(*kinetic.getEnergy(1));
    float angle = 1.5707964f + lr * (situation == 2 ? 2.3561945f : 1.5707964f);
    Vec2f speed;
    speed.m_x = -m_param->unkC * (float)cos(angle);
    speed.m_y = m_param->unkC * (float)sin(angle);
    movement.m_speed = speed;
    movement.m_accel = Vec2f(0.0f, 0.0f);
    movement.m_speedTarget = speed;
    movement.m_speedLimit = speed;
    movement.enable();
    rotation.m_rotSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    rotation.enable();
    float flightAngle = (float)atan2(speed.m_y, 3.0f * speed.m_x);
    posture.setRot(&Vec3f(57.29578f * (-lr * flightAngle), 0.0f, 0.0f), 0);
    status.changeStatusRequest(0, m_moduleAccesser);
}

bool wnSheikNeedle::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 3) {
        if (randi(3) == 0) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(3, m_moduleAccesser);
            return false;
        }
        deactivate(false);
        return true;
    }
    if (flags & 4) {
        if (randi(3) == 0) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(3, m_moduleAccesser);
            return false;
        }
        deactivate(false);
        return true;
    }
    if (flags & 0x10) {
        deactivate(false);
        return true;
    }
    if ((flags & 8) && m_moduleAccesser->getReflectModule().isReflect() == true) {
        reflectSettingTeam();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
        const wnSheikNeedleParam* param = dynamic_cast<wnSheikNeedle&>(m_moduleAccesser->getStageObject()).m_param;
        Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
        double speedX = -speed.m_x;
        double speedY = -speed.m_y;
        float angle = (float)atan2(speedY, speedX);
        Vec3f rot(57.29578f * (angle * -posture.getLr()), 0.0f, 0.0f);
        posture.setRot(&rot, 0);
        speed.m_x = param->unkC * (float)cos(angle);
        speed.m_y = param->unkC * (float)sin(angle);
        wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
        movement.m_speed = speed;
        movement.m_accel = Vec2f(0.0f, 0.0f);
        movement.m_speedTarget = speed;
        movement.m_speedLimit = speed;
        movement.enable();
        float life = m_moduleAccesser->getWorkManageModule().getInt(0x10000003);
        life *= param->unk8;
        m_moduleAccesser->getWorkManageModule().setInt((int)life, 0x10000004);
        return false;
    }
    return false;
}

void wnSheikNeedle::updateNodeSRT() {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    scale.m_x = scale.m_y = scale.m_z = m_moduleAccesser->getPostureModule().getScale();
    pos = m_moduleAccesser->getPostureModule().getPos();
    rot = m_moduleAccesser->getPostureModule().getRot(0);
    rot.m_y += m_moduleAccesser->getPostureModule().getRotYLr();
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scale, &rot, &pos);
}
