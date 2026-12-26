#define FT_MODULE_BUILDER
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value (so_event_presenter.h)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/gamewatch/wn_game_watch_sausage.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/so_module_accesser.h>
#include <so/motion/so_motion_change_param.h>
#include <so/status/so_status_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <memory.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Game & Watch sausage article class (kind 117) in the class info table during static initialization.
wnClassInfoImpl<117, wnGameWatchSausage, wnGameWatchSausageData> g_wnGameWatchSausageClassInfo;

// HYPOTHESIS: the original header defines this constructor inline; activate builds its motion request in place.
inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) {}

extern soStatusUniqProcess g_wnGameWatchSausageStatusUniqProcessMove;

wnGameWatchSausage::wnGameWatchSausage(s32 articleId, const wnArticleBuildInfo& info, const wnGameWatchSausageData* data) :
    wnWeaponBuilder<wnGameWatchSausageModuleAccesserBuildConfig>(
        "GameWatchSausage", articleId, info,
        wnModuleAccesserBuildData(117, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param), m_animObj() {
    soStatusUniqProcess* uniqProcs[2];
    uniqProcs[1] = 0;
    uniqProcs[0] = &g_wnGameWatchSausageStatusUniqProcessMove;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 2);
    Weapon::deactivate(false);
}

#pragma push
#pragma pool_data off
template soMotionModuleBuilder<
    wnGameWatchSausageModuleAccesserBuildConfig::MotionModuleBuildConfig>::soMotionModuleBuilder(soModuleAccesser*, void*);
#pragma pop

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnGameWatchSausageModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnGameWatchSausage::activate(int founderTaskId, int resourceId, int variation, int team, const Vec3f& position,
                                  int speedIndex, int unk40, float lr, float frame) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, variation, 0, position, lr, team, 0, 2, 0x80,
                        0, 0, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.flag4DBit6 = 1;
    desc.unk40 = unk40;
    desc.unk44 = 0x158;
    Weapon::activate(&desc);

    if (!m_moduleAccesser->getModelModule().isRefFB() && frame != 13.0f && frame != 12.0f) {
        soResourceModule& resourceModule = m_moduleAccesser->getResourceModule();
        u32 mdlResId = resourceModule.getResourceIdAccesser()->getMdlResId();
        void* file = resourceModule.getFile(mdlResId, (ARCNodeType)4, 0);
        soHeapModule& heapModule = m_moduleAccesser->getHeapModule();
        nw4r::g3d::ResMdl modelResource = m_moduleAccesser->getModelModule().getScnMdl()->m_resMdl;
        m_animObj.create(nw4r::g3d::ResFile(file), nw4r::g3d::ResMdl(modelResource), heapModule.getNWMotionInstanceHeap(), 0);
        m_animObj.set(m_moduleAccesser->getModelModule().getScnMdl());
        m_animObj.setFrame(frame);
    }

    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    int motionKind;
    switch (variation) {
    case 1:
        motionKind = 2;
        break;
    case 2:
        motionKind = 3;
        break;
    case 3:
        motionKind = 4;
        break;
    default:
        motionKind = 1;
        break;
    }
    m_moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(motionKind, 0.0f, 1.0f, 0, 0, 0, 0));

    soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
    wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    soKineticEnergyRotNormal& rotation = dynamic_cast<soKineticEnergyRotNormal&>(*kinetic.getEnergy(1));
    const wnGameWatchSausageSpeed& speed = m_param->m_speeds[speedIndex];
    Vec2f limit(speed.m_speedX, speed.m_limitY);
    movement.m_speed = Vec2f(speed.m_speedX * lr, speed.m_speedY);
    movement.m_accel = Vec2f(0.0f, -speed.m_gravity);
    movement.m_speedTarget = limit;
    movement.m_speedLimit = limit;
    Vec3f rotSpeed(0.0f, 0.0f, speed.m_rotSpeed * lr);
    rotation.m_rotSpeed = rotSpeed;
    updateNodeSRT();
}

void wnGameWatchSausage::deactivate(bool force) {
    m_animObj.remove();
    m_animObj.destroy();
    Weapon::deactivate(force);
}

bool wnGameWatchSausage::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 7) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
        return false;
    }
    if (flags & 0x10) {
        deactivate(false);
        return true;
    }
    if ((flags & 8) && m_moduleAccesser->getReflectModule().isReflect() == true) {
        reflectSettingTeam();
        wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(
            *m_moduleAccesser->getKineticModule().getEnergy(0));
        Vec2f speed = movement.getSpeed();
        if (speed.m_y < 0.0f) {
            speed.m_y *= -1.0f;
            movement.m_speed = speed;
        }
        return reflect();
    }
    return false;
}

