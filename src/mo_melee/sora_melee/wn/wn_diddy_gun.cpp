#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_ARTICLE_BUILDER_DTOR_IN_CLASS // the module accesser builder destructor is a weak function of its own here
#define WN_WEAPON_NO_COMMON_ENERGIES // no kinetic module, so the weapon builder adds no energies
#define WN_DIDDY_GUN_UNIT // the article unit mode of this source (the real class and its builders)
#define FT_ANIMCMD_SUB_DTOR_NOINLINE // BYTES: the weapon builder destructors call the anim cmd sub builder teardown out of line
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // BYTES: the interpreters' presenters keep the looked-up list in a local
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/diddy/wn_diddy_gun.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <memory.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Diddy popgun article (kind 54) in the class info table during static initialization.
wnClassInfoImpl<54, wnDiddyGun, wnDiddyGunData> g_wnDiddyGunClassInfo;

// BYTES: the original emits the weapon builder destructor right after the article constructor, before the destructors it
// calls (the explicit instantiation fixes its point of instantiation, as in the Zero Suit paralyzer unit).
template wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig>::~wnWeaponBuilder();

wnDiddyGun::wnDiddyGun(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyGunData* data) :
    wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig>(
        "DiddyGun", articleId, info,
        wnModuleAccesserBuildData(54, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)) {
    soStatusUniqProcess* uniqProcs[3] = {0};
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 3);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnDiddyGunModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnDiddyGun::activate(int founderTaskId, int resourceId, bool constraint, int nodeId) {
    if (constraint) {
        Vec3f origin(0.0f, 0.0f, 0.0f);
        wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0,
                            origin, 0.0f, -1, 0, 2, 0x80, 0, 0x35F, 0);
        desc.flagsHigh = 1;
        desc.flagsMidHigh = 0;
        desc.flagsMidLow = 1;
        desc.flagsLow = 0;
        desc.unk4DHigh = 0;
        Weapon::activate(&desc);
        Weapon::constraint(founderTaskId, nodeId, 1);
    } else {
        Vec3f origin(0.0f, 0.0f, 0.0f);
        wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0,
                            origin, 0.0f, -1, 0, 2, 0x80, 0, 0x35F, 0);
        desc.flagBit7 = 1;
        desc.flagBit6 = 1;
        desc.flagsMidPair = 0;
        desc.flagsBit3 = 1;
        desc.flagsLow = 0;
        desc.unk4DHigh = 0;
        Weapon::activate(&desc);
        m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    }
    m_moduleAccesser->getLinkModule().setModelConstraintFlag(8);
}

void wnDiddyGun::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* moduleAccesser,
                                StageObject* sender, int selector) {
    switch (event->m_eventKind) {
    case 0x838:
        m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
        break;
    case 0x839:
        m_moduleAccesser->getStatusModule().changeStatusRequest(2, m_moduleAccesser);
        break;
    }
    Weapon::notifyEventLink(event, moduleAccesser, sender, selector);
}

wnDiddyGun::~wnDiddyGun() { }
