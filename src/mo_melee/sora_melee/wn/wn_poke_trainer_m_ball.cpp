#define SO_EVENT_UNIT_NULL_OUTLINE_DTOR
#define WN_POKE_TRAINER_M_BALL_UNIT // gates the Mario fireball size checks in wn/mario/wn_mario_fireball.h
#define FT_POKETRAINER_MOTION_DTOR // the Poke Ball keeps its own out-of-line motion builder teardown (wn_module_accesser_builder.h)
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // BYTES: the interpreters' presenters keep the looked-up list in a local, as in the Mario fireball
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)
#define SO_BUILD_DATA_SLOPE_LIMIT_EXTERNAL // the build data's default slope limit is not emitted here
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/poke/wn_poke_trainer_m_ball.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <memory.h>
#include <so/so_slow.h>
#include <so/effect/so_effect_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnPokeTrainerMBall::wnPokeTrainerMBall(s32 articleId, const wnArticleBuildInfo& info, const wnPokeTrainerMBallData* data) :
    wnWeaponBuilder<wnPokeTrainerMBallModuleAccesserBuildConfig>(
        "PokeTrainerMBall", articleId, info,
        wnModuleAccesserBuildData(16, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, (s32)data->m_extra, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

inline wnPokeTrainerMBallParamAccesser::~wnPokeTrainerMBallParamAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeTrainerMBallModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnPokeTrainerMBall::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                 soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void wnPokeTrainerMBall::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    Weapon::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true && acc->getStopModule().isStop() == 0) {
        updateInfo();
    }
}

void wnPokeTrainerMBall::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == true && acc->getStopModule().isStop() == 0) {
        if (acc->getWorkManageModule().getInt(0x10000005) == 2) {
            updateRebirth();
        }
        updateInfoFixPosition();
    }
    Weapon::processFixPosition();
}

void wnPokeTrainerMBall::onDeactivate() {
    soModuleAccesser* acc = m_moduleAccesser;
    int effectHandle = acc->getWorkManageModule().getInt(0x10000009);
    if (effectHandle != 0) {
        acc->getEffectModule().remove(effectHandle);
        acc->getWorkManageModule().setInt(0, 0x10000009);
    }
}
