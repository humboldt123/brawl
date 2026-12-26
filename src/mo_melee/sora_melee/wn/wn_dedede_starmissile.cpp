#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define SO_EVENT_OBSERVER_MANAGE_S16 // the observer registration keeps the manage id as the s16 the article returns (so_event_presenter.h)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // the kinetic builder destructor this unit owns expands the empty mediator destructor
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the builder destructors expand the empty link-reference controller destructor
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: this unit defines the weapon builder destructor after the builder constructors
#define WN_DEDEDE_STARMISSILE_UNIT // the article unit mode of this source (the real module builder)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/dedede/wn_dedede_starmissile.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/reflect/so_reflect_module.h>
#include <so/team/so_team_module.h>
#include <so/ground/so_ground_module_impl.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <wn/wn_class_info_impl.h>
#include <math.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Dedede star missile article class (kind 53) in the class info table during static initialization.
wnClassInfoImpl<53, wnDededeStarmissile, wnDededeStarmissileData> g_wnDededeStarmissileClassInfo;

extern soStatusUniqProcess g_wnDededeStarmissileStatusUniqProcess;

wnDededeStarmissile::wnDededeStarmissile(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarmissileData* data) :
    wnWeaponBuilder<wnDededeStarmissileModuleAccesserBuildConfig>(
        "DededeStarmissile", articleId, info,
        wnModuleAccesserBuildData(0x35, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &g_soParamAccesserNull,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    soStatusUniqProcess* uniqProcs[1];
    uniqProcs[0] = &g_wnDededeStarmissileStatusUniqProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 1);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnDededeStarmissileModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// BYTES: the destructors sit after the builder constructors in the original.
template <>
wnWeaponBuilder<wnDededeStarmissileModuleAccesserBuildConfig>::~wnWeaponBuilder() { }

wnDededeStarmissile::~wnDededeStarmissile() { }

void wnDededeStarmissile::activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float unk,
                                   int unk2, int mode) {
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *position;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35F;
    desc.unk48 = 0;
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getReflectModule().setNoSpeedMul(true);
    Vec2f speed;
    if (mode == 0) {
        speed.m_x = m_param->unk0 * lr;
        speed.m_y = 0.0f;
        m_moduleAccesser->getWorkManageModule().setFloat(m_param->unk4, 0x21000000);
    }
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    energy.m_speed = speed;
    Vec2f brake(0.0f, 0.0f);
    energy.m_brake = brake;
    m_moduleAccesser->getWorkManageModule().setFloat(unk, 0x21000001);
    m_moduleAccesser->getWorkManageModule().setInt(unk2, 0x20000000);
    m_moduleAccesser->getPostureModule().setScale(unk);
    float up = m_param->unkC * unk;
    float down = m_param->unk10 * unk;
    float width = m_param->unk14 * unk;
    m_moduleAccesser->getGroundModule().modifyRhombus(up, down, width, 0);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
}

void wnDededeStarmissile::onDeactivate() { }

const wnDededeStarmissileData* wnDededeStarmissile::getData() {
    return static_cast<const wnDededeStarmissileData*>(m_data);
}

// HYPOTHESIS: link event 0x19 is the founder's request to remove the missile.
void wnDededeStarmissile::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject,
                                          int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x19:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000000)) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000000);
            setNotifyArticleEventRemove(m_moduleAccesser);
            if (isActive() == true) {
                deactivate(false);
            }
        }
        break;
    }
    Weapon::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

bool wnDededeStarmissile::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 3) {
        return false;
    }
    if (flags & 0x10) {
        return false;
    }
    if (flags & 4) {
        if (unkA4Bit7 == 1) {
            return hop();
        }
        return false;
    }
    if (flags & 8) {
        if (m_moduleAccesser->getReflectModule().isReflect() == 1) {
            m_moduleAccesser->getPostureModule().reverseLr();
            m_moduleAccesser->getPostureModule().updateRotYLr();
            int reflectTeam = m_moduleAccesser->getReflectModule().getTeam();
            m_moduleAccesser->getTeamModule().setTeam(reflectTeam, true);
            m_moduleAccesser->getTeamModule().setHitTeam(reflectTeam);
            m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
            return reflect();
        }
    }
    return false;
}

