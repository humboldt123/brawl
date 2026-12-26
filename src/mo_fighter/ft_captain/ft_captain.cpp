// The unit links byte-identical. MWCC emits weak functions, type information and vtables in an order that follows the class
// definitions and the first uses, so the include order (ft/builder/ft_class_order.h), the place of the globals and the
// FT_LINK_ORDER forms of the shared headers are all part of the match.
// The template sweep at the end of the unit visits the class templates last declared first (native order: the
// parameter accesser, the kinetic mediator, the article mediator, the fighter builder, the pool sub).
template <typename Info, typename Next> class soInstancePoolSub;
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
template <class PoolList, class AssignmentList, class KindInfo, class Extra> class soArticleMediatorImpl;
template <typename List, typename Transactors> class soKineticMediatorImpl;
#define FT_REL_LINK_EXTERN // BYTES: the fighter REL calls the sora_melee copies of the event-unit and instance-manager constructors (no weak copies here)
// BYTES: the shared vectors live in sora_melee: their constructors, destructors and members are called there, so this unit
// defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
#define SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_CAPTAIN_ARTICLE_POOLS
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define SO_TEAM_DTOR_WEAK
#define SO_KINETIC_MODULE_IMPL_DTOR_WEAK
#define FT_ARTICLE_KIND_INFO ftCaptainArticleKindInfo
#define WN_ARTICLE_BUILDER_USER_DTORS
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_MEDIATOR_POST_UPDATE // the mediator hands postUpdateEnergy to the transactor
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define WN_EXTEND_PARAM_ACCESSER_DTOR_WEAK // BYTES: both article destructors call the shared parameter accesser's destructor
#define FT_COLLISION_ATTACK_FIGHTER_POWER_ARG
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/captain/ft_captain.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/captain/ft_captain_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <wn/wn_extend_param_accesser.h>
#include <ft/captain/ft_captain_status_uniq_process_falcon_kick.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <ft/ft_owner.h>
#include <so/so_module_hyp.h>
#include <so/so_slow.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftCaptainBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftCaptainNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftCaptainArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftCaptainExtendParamAccesser g_ftCaptainExtendParamAccesser;

ftClassInfoImpl<Fighter_Captain, ftCaptain> g_ftClassInfoCaptain;

// The status processes whose members the fighter calls (their code is in the other units of the module).
class ftCaptainStatusUniqProcessFalconKnuckle : public soStatusUniqProcess {
public:
    void transitionToFall(soModuleAccesser* moduleAccesser);
    void checkHitValidFlag(soModuleAccesser* moduleAccesser);
};
extern ftCaptainStatusUniqProcessFalconKnuckle g_ftCaptainStatusUniqProcessFalconKnuckle;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the first and the other
// entries in module 27 are shared ft status processes.
extern "C" {
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFalconPunch;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFalconPunchTurn;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFalconKick;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFalconKickEnd;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessSpecialHiCling;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessSpecialHiThrow;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalStart;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalRide;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalScene01;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalScene02;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalScene03;
extern soStatusUniqProcess g_ftCaptainStatusUniqProcessFinalEnd;
}

// ---- the article holders --------------------------------------------------------------------------------------------
#include <ft/builder/ft_builder_article.h>
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
struct ftCaptainArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftCaptainArticleKind() {
        kind = 0;
        subKind = Fighter_Captain;
    }
};
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnCaptainBlueFalcon, const wnCaptainBlueFalconData, 0, ftCaptainArticleKind, getWeaponData<wnCaptainBlueFalconData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnCaptainFinalBg, const wnCaptainFinalBgData, 1, ftCaptainArticleKind, getWeaponData<wnCaptainFinalBgData>)

ftCaptain::ftCaptain(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftCaptainBuildConfig>(entryId,
                                         Fighter_Captain,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Captain)) {
    // Register the status processes in action order; entry 10 has no process.
    soStatusUniqProcess* processes[16] = {0};
    processes[0] = &g_ftCaptainStatusUniqProcessFalconPunch;
    processes[1] = &g_ftCaptainStatusUniqProcessFalconKnuckle;
    processes[2] = &g_ftCaptainStatusUniqProcessSpecialHi;
    processes[3] = &g_ftCaptainStatusUniqProcessFalconKick;
    processes[4] = &g_ftCaptainStatusUniqProcessFinalStart;
    processes[5] = &g_ftCaptainStatusUniqProcessFalconPunchTurn;
    processes[6] = &g_ftCaptainStatusUniqProcessFalconKnuckle;
    processes[7] = &g_ftCaptainStatusUniqProcessSpecialHiCling;
    processes[8] = &g_ftCaptainStatusUniqProcessSpecialHiThrow;
    processes[9] = &g_ftCaptainStatusUniqProcessFalconKickEnd;
    processes[11] = &g_ftCaptainStatusUniqProcessFinalRide;
    processes[12] = &g_ftCaptainStatusUniqProcessFinalScene01;
    processes[13] = &g_ftCaptainStatusUniqProcessFinalScene02;
    processes[14] = &g_ftCaptainStatusUniqProcessFinalScene03;
    processes[15] = &g_ftCaptainStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 16);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------

// The Final Smash processes (ft_captain_status_uniq_process_final.cpp); only the members called here are declared.
class ftCaptainStatusUniqProcessFinalStart : public soStatusUniqProcess {
public:
    void notifyEventCollisionAttackFighter(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    bool notifyEventCollisionAttackCheck(u32 flags, soModuleAccesser* moduleAccesser);
};
class ftCaptainStatusUniqProcessFinalMessageHandler : public soStatusUniqProcess {
public:
    static void linkMessageProcedure(soLinkEventArgs* message, soModuleAccesser* moduleAccesser, StageObject* sender, int unk);
    static void update(soModuleAccesser* moduleAccesser);
};

void ftCaptain::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x116:
    case 0x11d: case 0x11e: case 0x11f: case 0x120: case 0x121:
        ftCaptainStatusUniqProcessFinalMessageHandler::update(acc);
        break;
    }
    Fighter::processUpdate();
}

// Each of the special statuses 0x113 / 0x115 / 0x116 checks the hit it dealt.
void ftCaptain::notifyEventCollisionAttackFighter(float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x113:
        g_ftCaptainStatusUniqProcessFalconKnuckle.checkHitValidFlag(moduleAccesser);
        break;
    case 0x115:
        reinterpret_cast<ftCaptainStatusUniqProcessFalconKick*>(&g_ftCaptainStatusUniqProcessFalconKick)->setEventCollisionAttack(moduleAccesser);
        break;
    case 0x116:
        reinterpret_cast<ftCaptainStatusUniqProcessFinalStart*>(&g_ftCaptainStatusUniqProcessFinalStart)->notifyEventCollisionAttackFighter(power, collisionLog, moduleAccesser);
        break;
    }
}

bool ftCaptain::notifyEventCollisionAttackCheck(u32 flags) {
    soModuleAccesser* acc = m_moduleAccesser;
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x116:
        return reinterpret_cast<ftCaptainStatusUniqProcessFinalStart*>(&g_ftCaptainStatusUniqProcessFinalStart)->notifyEventCollisionAttackCheck(flags, acc);
    default:
        return Fighter::notifyEventCollisionAttackCheck(flags);
    }
}

// Leaving the Falcon Knuckle's end status to the ground sends it to the fall transition.
void ftCaptain::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (prevStatusKind == 0x113 && statusKind == 0xe) {
        g_ftCaptainStatusUniqProcessFalconKnuckle.transitionToFall(moduleAccesser);
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// HYPOTHESIS: extend param group 3 (ftData + 0x88) holds the Falcon Kick parameters.
float* ftCaptain::getFalconKickParam() { return static_cast<float*>(g_ftCommonDataAccesser.getData(Fighter_Captain)->extendParam[3]); }

// The Falcon of the Final Smash starts at the position of the fighter (or at the origin in the statuses 0x11f / 0x120).
// HYPOTHESIS: the catch module (soModuleEnumeration::m_catchModule) has virtual slots past the ones
// declared in so_catch_module.h; these are the ones the link events below call, names unknown.
class ftCaptainCatchModule : public soCatchModule {
public:
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(int);
    virtual bool unk3C(soModuleAccesser* moduleAccesser, void* data);
    virtual void unk40(int);
};

static inline ftCaptainCatchModule* getCaptainCatchModule(soModuleAccesser* moduleAccesser) {
    return static_cast<ftCaptainCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule);
}

// HYPOTHESIS: the arguments of the link events ftCaptain answers. Kind 8 asks to catch with the
// request id at +0xC (0xCF is the Raptor Boost/Falcon Dive grab); kind 0xE releases the catch.
struct ftCaptainLinkEventArgs : public soLinkEventArgs {
    bool unk5;
    int unk8;
    int m_request; // +0xC
    int unk10;
    int unk14;
    int unk18;
    bool unk1C;
};

void ftCaptain::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftCaptainLinkEventArgs* event = static_cast<ftCaptainLinkEventArgs*>(eventInfo);
    switch (eventInfo->m_eventKind) {
    case 8:
        if (event->m_request == 0xcf && m_moduleAccesser->getStatusModule().getStatusKind() == 0x114) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x119, m_moduleAccesser);
            event->_0x4 = true;
            event->unk1C = false;
            getCaptainCatchModule(m_moduleAccesser)->setCatch(stageObj->m_taskId);
            return;
        }
        break;
    case 0xe:
        switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x119:
        case 0x11a:
            getCaptainCatchModule(m_moduleAccesser)->unk40(0);
            getCaptainCatchModule(m_moduleAccesser)->unk38(0);
            if (!event->unk5) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x3b, m_moduleAccesser);
            }
            return;
        }
        break;
    case 0x3d:
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x116:
        case 0x11d:
        case 0x11e:
        case 0x11f:
        case 0x120:
        case 0x121:
            ftCaptainStatusUniqProcessFinalMessageHandler::linkMessageProcedure(eventInfo, moduleAccesser, stageObj, unk4);
            break;
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// HYPOTHESIS: the article's task id goes through a small by-value accessor before it is stored in the work area (the
// original reads it ahead of the work module; a direct member read or gfTask::getTaskId() comes out after it).
static inline int getArticleTaskId(Weapon* weapon) {
    int taskId = weapon->m_taskId;
    return taskId;
}

bool ftCaptain::activeArticle(wnCaptainBlueFalcon* weapon, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    soStatusModule& status = acc->getStatusModule();
    ftResourceIdAccesserImpl& ids = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
    Vec3f pos;
    pos = posture.getPos();
    float scale = soValueAccesser::getConstantFloat(acc, 0xbe2, 0);
    float lr = posture.getLr();
    bool attached = false;
    switch (status.getStatusKind()) {
    case 0x11f:
    case 0x120:
        lr = 0.0f;
        pos.m_x = lr;
        pos.m_y = lr;
        pos.m_z = lr;
        attached = true;
        break;
    }
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, ids.getFinalResId(), acc->getTeamModule().getTeam()->getNo(), &pos, lr, attached, scale);
    int articleTaskId = getArticleTaskId(weapon);
    acc->getWorkManageModule().setInt(articleTaskId, 0x20000001);
    return true;
}

// The background of the Final Smash starts with the team of the fighter.
bool ftCaptain::activeArticle1(wnCaptainFinalBg* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    ftResourceIdAccesserImpl& ids = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, ids.getFinalResId(), acc->getTeamModule().getTeam()->getNo());
    return true;
}

// HYPOTHESIS: the glow module (soModuleEnumeration::m_glowModule) slot 0x50 takes a status kind and a
// frame count (Sonic's analyzeSeal calls the same slot); the earlier slots are not called here.
class ftCaptainGlowModule {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void setGlow(int statusKind, int frames);
};

// A sticker (seal) of kind 0x3E powers up the Falcon Punch (status 0x112) and the Raptor Boost (0x117).
void ftCaptain::analyzeSeal(void* seal) {
    ftOwnerSeal* record = static_cast<ftOwnerSeal*>(seal);
    if (record->m_kind == 0x3e) {
        int frames = (int)(record->m_value / 2.0f);
        static_cast<ftCaptainGlowModule*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->setGlow(0x112, frames);
        frames = (int)(record->m_value / 2.0f);
        static_cast<ftCaptainGlowModule*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->setGlow(0x117, frames);
    }
}

#define FT_POOL_ROOT_NONPOLYMORPHIC

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 BlueFalcon, 1 FinalBg (the rest are unused).

#define FT_CAPTAIN_POOL_BLUEFALCON_BASE static_cast<ftCaptainBlueFalconLevel&>(m_pools)
#define FT_CAPTAIN_POOL_BLUEFALCON FT_CAPTAIN_POOL_BLUEFALCON_BASE.getSub()
#define FT_CAPTAIN_POOL_FINALBG_BASE static_cast<ftCaptainFinalBgLevel&>(m_pools)
#define FT_CAPTAIN_POOL_FINALBG FT_CAPTAIN_POOL_FINALBG_BASE.getSub()

#define FT_CAPTAIN_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftCaptainArticleActivator;
template <> struct ftCaptainArticleActivator<wnCaptainBlueFalcon> {
    static bool activate(wnCaptainBlueFalcon* weapon, soModuleAccesser* acc) { return ftCaptain::activeArticle(weapon, acc); }
};
template <> struct ftCaptainArticleActivator<wnCaptainFinalBg> {
    static bool activate(wnCaptainFinalBg* weapon, soModuleAccesser* acc) { return ftCaptain::activeArticle1(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftCaptainArticleActivator<wnCaptainBlueFalcon> >(static_cast<ftCaptainBlueFalconLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftCaptainArticleActivator<wnCaptainFinalBg> >(static_cast<ftCaptainFinalBgLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_CAPTAIN_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftCaptainBlueFalconLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftCaptainFinalBgLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_CAPTAIN_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftCaptainBlueFalconLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftCaptainFinalBgLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_CAPTAIN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_CAPTAIN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnCaptainBlueFalcon>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnCaptainFinalBg>(article, WN_ARTICLE_SLOT_TAGS);
    FT_CAPTAIN_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
