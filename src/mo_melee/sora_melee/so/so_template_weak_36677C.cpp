#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: the builder destructor is emitted after the module builders, not with the constructor
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value (so_event_presenter.h)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <new>
#include <wn/diddy/wn_diddy_peanuts.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// The popgun article (sora_melee wn_diddy_gun): only its vtable shape is needed here, the thunks of its virtual table are weak
// code of this range. The bodies stay in the popgun unit; the builder's module storage is not reconstructed.
class wnDiddyGunModuleAccesserBuildConfig { };
template <>
class wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig> : public Weapon {
public:
    wnWeaponBuilder() : Weapon(0, 0, 0, 0, 0, 0, 0) { }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() { }
};

class wnDiddyGun : public wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig> {
public:
    wnDiddyGun() { }
    virtual ~wnDiddyGun() { }
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* moduleAccesser, StageObject* sender, int selector) {
        Weapon::notifyEventLink(event, moduleAccesser, sender, selector);
    }
};

// MATCH-ONLY: instantiates the popgun vtable and its thunks.
wnDiddyGun* so_template_weak_36677C_matchGun(wnDiddyGun* gun) {
    return new (gun) wnDiddyGun;
}

// The peanut's status process (sora_melee wn_diddy_peanuts_status_uniq_process).
class wnDiddyPeanutsStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnDiddyPeanutsStatusUniqProcess();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};
extern wnDiddyPeanutsStatusUniqProcess g_wnDiddyPeanutsStatusUniqProcess;

wnDiddyPeanuts::wnDiddyPeanuts(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyPeanutsData* data) :
    wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>(
        "DiddyPeanuts", articleId, info,
        wnModuleAccesserBuildData(0x38, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    soStatusUniqProcess* uniqProcs[2];
    uniqProcs[0] = &g_wnDiddyPeanutsStatusUniqProcess;
    uniqProcs[1] = &g_wnDiddyPeanutsStatusUniqProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 2);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnDiddyPeanutsModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
inline wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>::~wnWeaponBuilder() { }
wnDiddyPeanuts::~wnDiddyPeanuts() { }

void wnDiddyPeanuts::activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* __restrict pos, Vec2f* __restrict speed) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0,
                        *pos, lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    energy.m_speed = *speed;
    m_moduleAccesser->getWorkManageModule().setInt(m_param->m_life, 0x10000005);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

void wnDiddyPeanuts::onDeactivate() { }

bool wnDiddyPeanuts::notifyEventCollisionAttackCheck(u32 flags) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        if (flags & 3) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
            return true;
        }
        if (!(flags & 0x10)) {
            if (flags & 4) {
                if (unkA4Bit7 == 1) {
                    return hop();
                }
                m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
                return true;
            }
            if (flags & 8) {
                if (m_moduleAccesser->getReflectModule().isReflect() == true) {
                    m_moduleAccesser->getPostureModule().reverseLr();
                    m_moduleAccesser->getPostureModule().updateRotYLr();
                    int team = m_moduleAccesser->getReflectModule().getTeam();
                    m_moduleAccesser->getTeamModule().setTeam(team, true);
                    m_moduleAccesser->getTeamModule().setHitTeam(team);
                    soTeamModule& teamModule = m_moduleAccesser->getTeamModule();
                    teamModule.setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                    return reflect();
                }
            }
        }
    } else {
        return false;
    }
    return false;
}

const wnDiddyPeanutsData* wnDiddyPeanuts::getData() {
    return static_cast<const wnDiddyPeanutsData*>(m_data);
}

template <>
void wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>::deactivateDescendantForce() {
    soSingletonHolder<soArticleMediatorNull>::getInstance()->deactivate();
}
