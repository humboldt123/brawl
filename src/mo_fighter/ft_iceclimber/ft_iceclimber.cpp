template <typename Info, typename Next> class soInstancePoolSub;
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
template <class PoolList, class AssignmentList, class KindInfo, class Extra> class soArticleMediatorImpl;
// Link order: the line hierarchy is declared before the kinetic mediator, so its members come first in the end-of-unit pass.
template <typename List, template <typename, typename, typename, int> class Unit, typename Root, typename Next, int Index> class soLineInvertHierarchy;
template <typename List, typename Transactors> class soKineticMediatorImpl;
#define FT_REL_LINK_EXTERN
#define FT_LINK_ORDER
#define SO_LINE_INVERT_HIERARCHY_FIRST_IMPLICIT_DTOR
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define SO_ANIM_CMD_ADDRESS_PACK_ARRAYS_FIRST
#define FT_CLASS_ORDER_ANIM_CMD_TABLE
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA
#define SO_KINETIC_ENERGY_ABSTRACT
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define FT_BUILDER_HELPERS_WEAK
#define SO_KINETIC_MODULE_IMPL_DTOR_WEAK
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define SO_TEAM_DTOR_WEAK
#define SO_SOUND_3D_GENERATOR_ACCESSER_INLINE_DTOR // BYTES: the Popo weapons' sound builder destructor expands the empty accesser teardown
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_TEAM_TYPED_INTERFACE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG // Fighter::notifyEventAnimCmd(long) overrides the StageObject slot (as in ft_marth.cpp)
#define WN_WEAPON_ANIMCMD_LONG // Weapon::notifyEventAnimCmd(long) overrides the StageObject slot, so deactivateArticle is at 0x1F8
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_POPO_ARTICLE_POOLS
#define SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN // BYTES: setAnimCmdData calls sora_melee's copy of the table assignment
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the weapons' kinetic builder destructor does not call the null mediator's
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define FT_ARTICLE_KIND_INFO ftPopoArticleKindInfo
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define FT_POPO_KINETIC_TYPE_TAGS // also selects the fighter unit's forms in wn/popo/wn_popo_ice_shot.h
#define SO_MOTION_CHANGE_PARAM_CTOR_IN_CLASS
#define MT_VEC3F_OPERATORS_NOINLINE
#define MT_VEC3F_SUB_NATIVE_ORDER
#define MT_VEC3F_LENGTH_SQ_NOINLINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
// soKineticEnergy(bool) is only declared if this policy is set the first time the header is parsed.
// Leave the policy off for the headers before ft_iceclimber.h: with it on, the shared posture constructor
// is instantiated before the fighter specialization in ft_module_builders.h.
#define WN_KINETIC_GENERIC_BUILDER
#define FT_DATA_PARTNER_DATA
#define SO_LINK_EVENT_ARGS_FLAG5
#define SO_JOSTLE_MODULE_SET_DATA_ARGS
#define SO_JOSTLE_MODULE_SET_REFER_ARG // Popo's onActivate passes the refer flag; the builder headers also key setAnimCmdData on it
#include <ft/ft_event_unit_instance.h>
#include <ft/builder/ft_class_order.h>
#include <so/kinetic/so_kinetic_energy.h>
#undef WN_KINETIC_GENERIC_BUILDER
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_manager.h>
#include <so/collision/so_collision_attack_event_presenter.h>
// BYTES: this event unit's destructor lives in sora_melee; the ice shot's teardown calls it.
template <>
class soEventUnitWithWorkArea<soCollisionAttackEventObserver, 5> : public soEventUnitImpl<soCollisionAttackEventObserver> {
    soInstanceManagerFullPropertyVector<soCollisionAttackEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soCollisionAttackEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <ft/iceclimber/ft_iceclimber.h>

// BYTES: article array teardowns that live in sora_melee.
template <>
soArrayVector<soCollisionAttackPart, 3>::~soArrayVector();
template <>
soArrayVector<soCollisionHitPart, 1>::~soArrayVector();
template <>
soArrayVector<soStatusUniqProcess*, 3>::~soArrayVector();

// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/iceclimber/ft_iceclimber_extend_param_accesser.h>
#pragma force_active reset
#include <it/item.h> // link order: before ftClassInfo
#include <it/kinetic/it_kinetic_energy.h>
#include <ft/ft_class_info_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/iceclimber/ft_iceclimber_transactor.h>

#include <so/glow/so_glow_module_simple.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_OBSERVER_VTABLE_ANCHOR_WEAK
#define FT_BC ftPopoBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// BYTES: the change request queue of the status module lives in sora_melee; the module's own teardown calls its destructor.
inline soStatusModuleImpl::~soStatusModuleImpl() { }
inline soDamageEventObserver::~soDamageEventObserver() { }
#include <ft/ft_owner.h>
#include <so/so_external_value_accesser.h>
#include <ai/ai_mgr.h>
#include <st/stage.h>

// The status process instances of the Ice Climbers (defined in the status process units).
// unused status ranges.
extern "C" {
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialSPartner;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialHiPartner;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessSpecialHiCliffPullPartner;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessFinalPartner;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessCliff;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessEntry;
extern soStatusUniqProcess g_ftPopoStatusUniqProcessRebirth;
}

ftPopoExtendParamAccesser g_ftPopoExtendParamAccesser;

ftClassInfoImpl<Fighter_Popo, ftPopo> g_ftClassInfoPopo;

// ---- the article holders --------------------------------------------------------------------------------------------
// Every article of the fighter is built from the data of the fighter kind; its constructor borrows the owner's kind record and
// heap module.
#include <ft/builder/ft_builder_article.h>

struct ftPopoArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPopoArticleKind() {
        kind = 0;
        subKind = Fighter_Popo;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).

FT_DEFINE_ARTICLE_HOLDER(inline, wnPopoBlizzard, wnPopoBlizzardData, 0, ftPopoArticleKind, getWeaponData104)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPopoIceShot, wnPopoIceShotData, 1, ftPopoArticleKind, getWeaponData105)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPopoIceBerg, wnPopoIceBergData, 2, ftPopoArticleKind, getWeaponData106)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPopoRubber, wnPopoRubberData, 3, ftPopoArticleKind, getWeaponData107)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPopoIceBergWind, wnPopoIceBergWindData, 4, ftPopoArticleKind, getWeaponData108)

extern const float s_partnerFollowDistanceMin = 0.25f;

ftPopo::ftPopo(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPopoBuildConfig>(entryId,
                                         Fighter_Popo,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Popo)),
    m_isPartner(false) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[15] = {0};
    processes[1] = &g_ftPopoStatusUniqProcessSpecialS;
    processes[2] = &g_ftPopoStatusUniqProcessSpecialHi;
    processes[3] = &g_ftPopoStatusUniqProcessSpecialLw;
    processes[4] = &g_ftPopoStatusUniqProcessFinal;
    processes[5] = &g_ftPopoStatusUniqProcessSpecialSPartner;
    processes[8] = &g_ftPopoStatusUniqProcessSpecialHiPartner;
    processes[12] = &g_ftPopoStatusUniqProcessSpecialHiCliffPullPartner;
    processes[14] = &g_ftPopoStatusUniqProcessFinalPartner;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 15);
    m_moduleAccesser->getStatusModule().setUniqProc(0x74, &g_ftPopoStatusUniqProcessCliff);
    m_moduleAccesser->getStatusModule().setUniqProc(0x10E, &g_ftPopoStatusUniqProcessEntry);
    m_moduleAccesser->getStatusModule().setUniqProc(0xBE, &g_ftPopoStatusUniqProcessRebirth);
}

// ---- the articles and their mediator --------------------------------------------------------------------------------
// Slots: 0 Blizzard, 1 ice shot, 2 iceberg, 3 rubber cord, 4 the iceberg's wind (the rest are unused).

#define FT_POPO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPopoArticleActivator;
template <> struct ftPopoArticleActivator<wnPopoBlizzard> {
    static bool activate(wnPopoBlizzard* weapon, soModuleAccesser* acc) { return ftPopo::activeArticle(weapon, acc); }
};
template <> struct ftPopoArticleActivator<wnPopoIceShot> {
    static bool activate(wnPopoIceShot* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftPopoTransactor::getInstance()->activeArticle1(weapon, acc, etcResId);
    }
};
template <> struct ftPopoArticleActivator<wnPopoIceBerg> {
    static bool activate(wnPopoIceBerg* weapon, soModuleAccesser* acc) { return ftPopo::activeArticle1(weapon, acc); }
};
template <> struct ftPopoArticleActivator<wnPopoRubber> {
    static bool activate(wnPopoRubber* weapon, soModuleAccesser* acc) { return ftPopo::activeArticle2(weapon, acc); }
};
template <> struct ftPopoArticleActivator<wnPopoIceBergWind> {
    static bool activate(wnPopoIceBergWind* weapon, soModuleAccesser* acc) { return wnPopoIceBerg::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoBlizzard> >(static_cast<ftPopoBlizzardLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceShot> >(static_cast<ftPopoIceShotLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceBerg> >(static_cast<ftPopoIceBergLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoRubber> >(static_cast<ftPopoRubberLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceBergWind> >(static_cast<ftPopoIceBergWindLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_POPO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPopoBlizzardLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPopoIceShotLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPopoIceBergLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftPopoRubberLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftPopoIceBergWindLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POPO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPopoBlizzardLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPopoIceShotLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPopoIceBergLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftPopoRubberLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftPopoIceBergWindLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POPO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_POPO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting type-checks the article (the ice shot is fired too); the unused slots accept anything.
template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPopoBlizzard>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlotIceShot(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPopoIceBerg>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnPopoRubber>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnPopoIceBergWind>(article, WN_ARTICLE_SLOT_TAGS);
    FT_POPO_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 5; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the fighter hooks -----------------------------------------------------------------------------------------------
// The link events the Ice Climbers send each other (HYPOTHESIS: the field meanings follow the uses below).
struct ftPopoLinkEventArgs : soLinkEventArgs {
    int m_value;
    bool m_flag;
    ftPopoLinkEventArgs(int eventKind) : soLinkEventArgs(eventKind), m_value(0), m_flag(false) { }
    ftPopoLinkEventArgs(int eventKind, int value) : soLinkEventArgs(eventKind), m_value(value), m_flag(false) { }
};

// The kinetic transactor singleton of the pair; its slot 6 takes the situation change (the shared header names the slot after the
// robot's use of it).
struct ftPopoTransactorSlots {
    virtual ~ftPopoTransactorSlots();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
};

#include <ft/fighter.h>
#include <so/so_module_accesser.h>
#include <so/so_array.h>
#include <so/so_singleton_concrete.h>

void ftPopo::processUpdate() {
    Fighter::processUpdate();
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x117 || m_moduleAccesser->getStatusModule().getStatusKind() == 0x120) {
        soLinkModule& link = m_moduleAccesser->getLinkModule();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        Vec3f position = link.getModelConstraintTargetNodePosition();
        posture.setPos(&position);
    }
}

// Link event without a payload.
struct ftPopoLinkKindEventArgs : soLinkEventArgs {
    ftPopoLinkKindEventArgs(int eventKind) : soLinkEventArgs(eventKind) { }
};

// HYPOTHESIS: entering a few statuses from the Ice Climbers' own statuses (0x111-0x11d) sets the initial speed of the move from a
// constant (work floats 0x11000000/0x11000001, flag 0x12000003) and tells the partner about it through link events 0x45a/0x45d.
void ftPopo::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 0x19:
        switch (prevStatusKind) {
        case 0x112:
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA1, 0), 0x11000000);
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
            break;
        case 0x113:
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA9, 0), 0x11000000);
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
            break;
        case 0x11C:
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBD, 0), 0x11000000);
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBC, 0), 0x11000001);
            break;
        case 0x11B:
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFD2, 0), 0x11000000);
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
            m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFD1, 0), 0x11000001);
            break;
        }
        break;
    case 0x10:
        if (prevStatusKind == 0x11B && moduleAccesser->getLinkModule().isLink(6) == 1) {
            ftPopoLinkKindEventArgs event(0x45D);
            moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
        }
        break;
    case 0x73:
        if (prevStatusKind == 0x11D && m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == true
            && moduleAccesser->getLinkModule().isLink(6) == 1) {
            ftPopoLinkKindEventArgs event(0x45A);
            moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
        }
        break;
    case 0x120:
        startFinalCommon();
        break;
    }
}

// The second fighter of the pair (fighter number 1, or any fighter in game kind 0x12) takes the partner animation command tables,
// sounds and jostle data; the model swap colors swap the costume, which also swaps the partner's sounds.
void ftPopo::postCreate() {
    if (static_cast<u8>(g_ftManager->getFighterNo(m_entryId, m_taskId)) == 0) {
        m_isPartner = false;
    } else {
        m_isPartner = true;
    }
    u32 swap = 0;
    if (static_cast<u8>(g_ftManager->getFighterNo(m_entryId, m_taskId)) == 1 || g_ftManager->getFighterGmKind(m_entryId) == 0x12) {
        setAnimCmdData(1, 0, static_cast<const acAnimCmdConv**>(m_data->extendParam[0]), 0x1F2);
        setAnimCmdData(2, 0, static_cast<const acAnimCmdConv**>(m_data->extendParam[1]), 0x1F2);
        setAnimCmdData(4, 0, static_cast<const acAnimCmdConv**>(m_data->extendParam[3]), 0x1F2);
        if (isModelSwapColor(getOwner()->getFighterColor()) == false) {
            swap = 1;
        }
        m_moduleAccesser->getJostleModule().setJostleData(m_data->partnerJostleData);
        m_moduleAccesser->getJostleModule().setForceGap(true);
    } else {
        if (isModelSwapColor(getOwner()->getFighterColor()) == true) {
            swap = 1;
        }
    }
    if (swap == 1) {
        setAnimCmdData(3, 0, static_cast<const acAnimCmdConv**>(m_data->extendParam[2]), 0x1F2);
        m_moduleAccesser->getSoundModule().setSoundIdData(reinterpret_cast<soSoundModule::SoundIdData*>(m_data->partnerSoundIdData));
    }
    m_moduleAccesser->getResourceModule().getResourceIdAccesser()->setMdlResIndex(swap);
    m_moduleAccesser->getGroundModule().setIgnoreFriction(true);
    Fighter::postCreate();
}

// Points one command table of an animation command unit at other fighter data.
template <>
void ftFighterBuilder<ftPopoBuildConfig>::setAnimCmdData(int unit, int index, const acAnimCmdConv** data, s32 size) {
    soArrayContractible<const acAnimCmdConv*>* array;
    switch (unit) {
    case 1:
        switch (index) {
        case 0: array = &m_moduleBuilder.unkAnimCmdModuleSubBuilder.m_unit1.m_table.m_member; break;
        case 1: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        case 2: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        default: array = soSingletonHolder<soArrayContractibleNull<const acAnimCmdConv*> >::getInstance(); break;
        }
        break;
    case 2:
        switch (index) {
        case 0: array = &m_moduleBuilder.unkAnimCmdModuleSubBuilder.m_unit2.m_table.m_member; break;
        case 1: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        case 2: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        default: array = soSingletonHolder<soArrayContractibleNull<const acAnimCmdConv*> >::getInstance(); break;
        }
        break;
    case 3:
        switch (index) {
        case 0: array = &m_moduleBuilder.unkAnimCmdModuleSubBuilder.m_unit3.m_table.m_member; break;
        case 1: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        case 2: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        default: array = soSingletonHolder<soArrayContractibleNull<const acAnimCmdConv*> >::getInstance(); break;
        }
        break;
    case 4:
        switch (index) {
        case 0: array = &m_moduleBuilder.unkAnimCmdModuleSubBuilder.m_unit4.m_table.m_member; break;
        case 1: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        case 2: array = &soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance; break;
        default: array = soSingletonHolder<soArrayContractibleNull<const acAnimCmdConv*> >::getInstance(); break;
        }
        break;
    default:
        array = soSingletonHolder<soArrayContractibleNull<const acAnimCmdConv*> >::getInstance();
        break;
    }
    soArrayContractibleTable<const acAnimCmdConv*>* table = dynamic_cast<soArrayContractibleTable<const acAnimCmdConv*>*>(array);
    if (table != NULL) {
        table->clear();
        *table = soArrayContractibleTable<const acAnimCmdConv*>(data, size);
    }
}

bool ftPopo::notifyUseItem(BaseItem* item, u32 nodeIndex, bool* isRemoved) {
    if (m_isPartner == true && item->soGetSubKind() == 0x14) {
        return false;
    }
    return Fighter::notifyUseItem(item, nodeIndex, isRemoved);
}

void ftPopo::setCursor(bool enable) {
    if (m_isPartner == false) {
        Fighter::setCursor(enable);
    }
}

void ftPopo::setNameCursor(bool enable) {
    if (m_isPartner == false) {
        Fighter::setNameCursor(enable);
    }
}

void ftPopo::setLoupe(bool enable) {
    if (m_isPartner == false) {
        Fighter::setLoupe(enable);
    }
}

void ftPopo::setLoupeDamage(bool enable) {
    if (m_isPartner == false) {
        Fighter::setLoupeDamage(enable);
    }
}

bool ftPopo::isModelSwapColor(int color) {
    switch (color) {
    case 1:
    case 4:
    case 5:
        return true;
    }
    return false;
}

// HYPOTHESIS: the second fighter of the pair is marked as a sub fighter, gets the lowest camera priority and no jostle. When the
// partner is active it is linked as the link 6 parent; the positions of the partner are then copied into the work floats.
void ftPopo::onActivate() {
    Fighter::onActivate();
    if (m_isPartner == true) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x1200002E);
        m_moduleAccesser->getWorkManageModule().onFlag(0x1200003E);
        m_moduleAccesser->getCameraModule().setPri(1, -1);
        m_moduleAccesser->getJostleModule().unk38(1);
        m_moduleAccesser->getJostleModule().setByte4B(1);
    }
    StageObject* partner = getPartner();
    if (partner != NULL && m_isPartner == true && partner->isActive() == 1) {
        if (!m_moduleAccesser->getLinkModule().link(6, partner->m_taskId)) {
            return;
        }
        m_moduleAccesser->getLinkModule().setAttribute(6, static_cast<soLinkConnection::Attribute>(0xD), true);
    }
    StageObject* target = getPartner();
    if (target != NULL && soExternalValueAccesser::getSituationKind(target) != 5) {
        soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
        Vec3f position = soExternalValueAccesser::getPos(target);
        float lr = soExternalValueAccesser::getLr(target);
        work.setInt(0, 0x10000040);
        work.setFloat(position.m_x, 0x11000013);
        work.setFloat(position.m_x, 0x11000014);
        work.setFloat(position.m_x, 0x11000015);
        work.setFloat(position.m_x, 0x11000016);
        work.setFloat(position.m_x, 0x11000017);
        work.setFloat(position.m_y, 0x11000018);
        work.setFloat(position.m_y, 0x11000019);
        work.setFloat(position.m_y, 0x1100001A);
        work.setFloat(position.m_y, 0x1100001B);
        work.setFloat(position.m_y, 0x1100001C);
        work.setFloat(lr, 0x1100001D);
        work.setFloat(lr, 0x1100001E);
        work.setFloat(lr, 0x1100001F);
        work.setFloat(lr, 0x11000020);
        work.setFloat(lr, 0x11000021);
    }
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
}

// The second fighter of the pair borrows the sub owner and sub input of the entry.
ftOwner* ftPopo::getOwner() {
    if (m_isPartner == true) {
        return g_ftManager->getSubOwner(m_entryId);
    }
    return g_ftManager->getOwner(m_entryId);
}

Input* ftPopo::getInput() {
    if (m_isPartner == true) {
        return static_cast<Input*>(g_ftManager->getSubInput(m_entryId));
    }
    return static_cast<Input*>(g_ftManager->getInput(m_entryId));
}

void ftPopo::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    reinterpret_cast<ftPopoTransactorSlots*>(ftPopoTransactor::getInstance())->notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

// Inline, defined after its first use: the instance and its guard are then weak and sit after the singleton holders'
// statics in .bss, while the destructor registration stays here in definition order.
inline ftPopoTransactor* ftPopoTransactor::getInstance() {
    static ftPopoTransactor instance;
    return &instance;
}

// The other fighter of the entry (none when the entry has just one).
Fighter* ftPopo::getPartner() {
    ftManager* manager = g_ftManager;
    if (static_cast<u8>(manager->getFighterCount(m_entryId)) > 1) {
        int index = 1;
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003e)) {
            index = 0;
        }
        return manager->getFighter(m_entryId, index);
    }
    return NULL;
}

// The Ice Climbers' second fighter detaches from the partner's grab through the special-s partner status.
class ftPopoStatusUniqProcessSpecialSPartner {
public:
    static void detachConstraint(soModuleAccesser* moduleAccesser);
};

// HYPOTHESIS: the speed the partner sends with link event 0x459 (added to the launch speed of statuses 0x11d and 0x11f).
struct ftPopoLinkSpeedEventArgs : soLinkEventArgs {
    float m_x;
    float m_y;
};

// HYPOTHESIS: the Ice Climbers' work ids are an enum type (event 0x462 selects one of two flags with it).
enum ftPopoWorkId { };

// HYPOTHESIS: an inline helper compares the fighter entries of two tasks (the pair shares one entry).
static inline int ftPopoGetEntryIds(int taskId, const int& selfTaskId, int& entryId) {
    int otherTaskId = taskId;
    ftManager* manager = g_ftManager;
    int ownTaskId = selfTaskId;
    entryId = manager->getEntryIdFromTaskId(otherTaskId, 0);
    return manager->getEntryIdFromTaskId(ownTaskId, 0);
}

// HYPOTHESIS: inline helpers read a fighter constant, plain and turned to the facing direction (the native multiplies the
// constant by the direction, in that operand order, after the plain constant of the second argument is read).
static inline float ftPopoGetConstantFloat(soModuleAccesser* moduleAccesser, u32 id) {
    return soValueAccesser::getConstantFloat(moduleAccesser, id, 0);
}

static inline float ftPopoGetConstantFloatLr(soModuleAccesser* moduleAccesser, u32 id, float lr) {
    float value = soValueAccesser::getConstantFloat(moduleAccesser, id, 0);
    return value * lr;
}

// HYPOTHESIS: the link events the pair sends each other; the meanings follow from the statuses and work ids each one touches.
void ftPopo::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    int motionKind;
    switch (eventInfo->m_eventKind) {
    case 0x455: {
        int status = static_cast<ftPopoLinkEventArgs*>(eventInfo)->m_value;
        if (moduleAccesser->getStatusModule().getStatusKind() == 0x10E) {
            if (moduleAccesser->getLinkModule().isModelConstraint() == true) {
                Vec3f position = moduleAccesser->getModelModule().getNodeGlobalPosition(2, false);
                moduleAccesser->getLinkModule().removeModelConstraint(true);
                moduleAccesser->m_stageObject->updateNodeSRT();
                position.m_z = moduleAccesser->getGroundModule().getZ();
                moduleAccesser->getPostureModule().setPos(&position);
                moduleAccesser->getLinkModule().setAttribute(6, static_cast<soLinkConnection::Attribute>(0xD), true);
            }
            if (status == 0 && moduleAccesser->getGroundModule().attachGround(0) == false) {
                moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(2), false);
                status = 0xE;
            }
            if (getPartner() != NULL && moduleAccesser->getLinkModule().isLink(6) == true
                && m_moduleAccesser->getLinkModule().isValidParentShape(6) == true) {
                Vec2f center = m_moduleAccesser->getLinkModule().getParentShapeCenterPos(6);
                m_moduleAccesser->getGroundModule().setShapeSafePos(&center, 0);
            }
        }
        if (status == 0x10B) {
            standby(1);
        } else {
            m_moduleAccesser->getStatusModule().changeStatusRequest(status, m_moduleAccesser);
        }
        break;
    }
    case 0x456: {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == false) {
            return;
        }
        ftPopoLinkEventArgs* args = static_cast<ftPopoLinkEventArgs*>(eventInfo);
        float frame = 0.0f;
        if (args->m_flag == true) {
            frame = m_moduleAccesser->getMotionModule().getFrame();
        }
        soMotionChangeParam param(args->m_value, frame, 1.0f, false, false, args->m_flag, false);
        m_moduleAccesser->getMotionModule().changeMotionRequest(&param);
        break;
    }
    case 0x457: {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == false) {
            return;
        }
        ftPopoLinkEventArgs* args = static_cast<ftPopoLinkEventArgs*>(eventInfo);
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x117) {
            motionKind = 0x1D6;
            if (args->m_value != 0) {
                motionKind = 0x1D7;
            }
            soMotionChangeParam param(motionKind, m_moduleAccesser->getMotionModule().getFrame(), 1.0f, false, false, true, false);
            m_moduleAccesser->getMotionModule().changeMotionRequest(&param);
        } else {
            m_moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(args->m_value), args->m_flag);
        }
        break;
    }
    case 0x458:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x117 || m_moduleAccesser->getStatusModule().getStatusKind() == 0x113) {
            if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == true) {
                ftPopoStatusUniqProcessSpecialSPartner::detachConstraint(m_moduleAccesser);
            }
            if ((m_moduleAccesser->getMotionModule().getKind() == 0x1D3 || m_moduleAccesser->getMotionModule().getKind() == 0x1D6)
                && m_moduleAccesser->getGroundModule().attachGround(0) == true) {
                m_moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(0), false);
                m_moduleAccesser->getStatusModule().changeStatusRequest(0, m_moduleAccesser);
            } else {
                m_moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(2), false);
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x10, m_moduleAccesser);
            }
        }
        break;
    case 0x459: {
        ftPopoLinkSpeedEventArgs* args = static_cast<ftPopoLinkSpeedEventArgs*>(eventInfo);
        float lr = m_moduleAccesser->getPostureModule().getLr() < 0.0f ? -1 : 1;
        Vec2f speed(ftPopoGetConstantFloatLr(moduleAccesser, 0xFCC, lr), ftPopoGetConstantFloat(moduleAccesser, 0xFCD));
        float scale = m_moduleAccesser->getPostureModule().getScale();
        if (scale < 1.0f) {
            speed.m_x *= scale;
            speed.m_y *= scale;
        }
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == true && m_moduleAccesser->getStatusModule().getStatusKind() == 0x11D) {
            m_moduleAccesser->getWorkManageModule().setFloat(speed.m_x + args->m_x, 0x21000004);
            m_moduleAccesser->getWorkManageModule().setFloat(speed.m_y + args->m_y, 0x21000005);
        } else if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == false && m_moduleAccesser->getStatusModule().getStatusKind() == 0x11F) {
            m_moduleAccesser->getWorkManageModule().setFloat(speed.m_x + args->m_x, 0x21000004);
            m_moduleAccesser->getWorkManageModule().setFloat(speed.m_y + args->m_y, 0x21000005);
        }
        break;
    }
    case 0x3B:
        if (unk4 == 6 && stageObject->soGetKind() == 0 && stageObject->soGetSubKind() == 0xF && m_isPartner == false) {
            int partnerEntryId;
            int selfEntryId = ftPopoGetEntryIds(stageObject->m_taskId, m_taskId, partnerEntryId);
            if (selfEntryId == partnerEntryId
                && m_moduleAccesser->getLinkModule().link(6, stageObject->m_taskId) == false) {
                return;
            }
        }
        break;
    case 0x45A:
        if (m_isPartner == false && m_moduleAccesser->getStatusModule().getStatusKind() == 0x119) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000012);
        }
        break;
    case 0x45B:
        if (m_isPartner == true && m_moduleAccesser->getStatusModule().getStatusKind() == 0x120) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000010);
        }
        break;
    case 0x45C:
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003F);
        endFinal(true, true, false);
        break;
    case 0x45D:
        if (m_moduleAccesser->getGenerateArticleManageModule().isExist(3) == true) {
            m_moduleAccesser->getGenerateArticleManageModule().changeStatus(3, 3, 0);
        }
        break;
    case 0x45E:
        reqSummonsEffect();
        standby(1);
        break;
    case 0x462:
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == false) {
            return;
        }
        switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x117:
            m_moduleAccesser->getWorkManageModule().onFlag(eventInfo->unk5 ? ftPopoWorkId(0x22000010) : ftPopoWorkId(0x22000011));
            break;
        case 0x120:
            m_moduleAccesser->getWorkManageModule().onFlag(eventInfo->unk5 ? ftPopoWorkId(0x22000011) : ftPopoWorkId(0x22000012));
            break;
        case 0x11A:
            m_moduleAccesser->getWorkManageModule().onFlag(eventInfo->unk5 ? ftPopoWorkId(0x22000014) : ftPopoWorkId(0x22000015));
            break;
        }
        break;
    case 0x461:
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003E) == true && isActive() == true
            && m_moduleAccesser->getWorkManageModule().isFlag(0x12000018) == false) {
            toKnockOut();
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

// Link event carrying one flag right after the base fields (HYPOTHESIS: kind 0x462 tells the partner whether to stay in the move).
struct ftPopoLinkFlagEventArgs : soLinkEventArgs {
    ftPopoLinkFlagEventArgs(int eventKind, bool flag) : soLinkEventArgs(eventKind) { unk5 = flag; }
};

// HYPOTHESIS: while linked to the partner (and not in the partner's own state) a few motions are mirrored to it: 0x462 for the
// two movement motion groups, 0x456 with the partner's matching motion for the rest.
void ftPopo::notifyEventChangeMotion(int motionKind, int unk2, void* unk3, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeMotion(motionKind, unk2, unk3, moduleAccesser);
    if (moduleAccesser->getLinkModule().isLink(6) == 1 && m_moduleAccesser->getWorkManageModule().isFlag(0x1200003e) == false) {
        int partnerMotion = -1;
        switch (motionKind) {
        case 0x1C2:
            partnerMotion = 0x1EA;
            break;
        case 0x1C3:
            partnerMotion = 0x1EB;
            break;
        case 0x1C5:
            partnerMotion = 0x1EC;
            break;
        case 0x1C7:
            partnerMotion = 0x1EE;
            break;
        case 0x1C9:
            partnerMotion = 0x1F0;
            break;
        case 0x1D3:
        case 0x1D8:
        case 0x1E4: {
            ftPopoLinkFlagEventArgs event(0x462, true);
            moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
            return;
        }
        case 0x1D5:
        case 0x1D9:
        case 0x1E8: {
            ftPopoLinkFlagEventArgs event(0x462, false);
            moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
            return;
        }
        }
        if (partnerMotion != -1) {
            ftPopoLinkEventArgs event(0x456, partnerMotion);
            moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
        }
    }
}

// HYPOTHESIS: the blizzard starts at model node 0x27 moved by the parameter offsets (x follows the facing).
bool ftPopo::activeArticle(wnPopoBlizzard* weapon, soModuleAccesser* acc) {
    Vec3f position = acc->getModelModule().getNodeGlobalPosition(0x27, false);
    float lr = acc->getPostureModule().getLr() < 0.0f ? -1 : 1;
    float offsetX = soValueAccesser::getConstantFloat(acc, 0xfa4, 0);
    position.m_x += offsetX * lr;
    position.m_y += soValueAccesser::getConstantFloat(acc, 0xfa5, 0);
    position.m_z = 0.0f;
    soTeamModule& teamModule = acc->getTeamModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, teamModule.getTeam()->getNo(), &position, acc->getPostureModule().getLr());
    return false;
}

// HYPOTHESIS: the iceberg (the Final Smash) appears at the stage's Final Smash position 5, facing the Ice Climbers' way.
bool ftPopo::activeArticle1(wnPopoIceBerg* weapon, soModuleAccesser* acc) {
    Vec3f position(0.0f, 0.0f, 0.0f);
    if (g_Stage == NULL) {
        return false;
    }
    g_Stage->getKirifudaPos(&position, 5);
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(),
            teamModule.getTeam()->getNo(), &position, acc->getPostureModule().getLr(), 0x1F);
    return true;
}

// HYPOTHESIS: the rubber starts with the task id of the fighter, the effect resource, the team and the task id of the link 6 parent.
bool ftPopo::activeArticle2(wnPopoRubber* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    int parentTaskId = acc->getLinkModule().getParentTaskId(6);
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), acc->getTeamModule().getTeam()->getNo(), parentTaskId);
    return true;
}

// HYPOTHESIS: the statuses the partner may be in for a couple technique (the Ice Climbers' synchronized specials check it).
bool ftPopo::isEnableCoupleTech(int status) {
    if (status > 0x111) {
        switch (status) {
        case 0x114:
        case 0x117:
        case 0x120:
            return true;
        }
        return false;
    }
    switch (status) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 30:
    case 31:
    case 32:
    case 33:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 113:
    case 114:
    case 124:
    case 125:
    case 126:
    case 142:
    case 143:
    case 144:
    case 145:
    case 149:
    case 201:
    case 203:
    case 221:
    case 246:
        return true;
    }
    return false;
}

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the second fighter of the pair follows the first one: the work ints/floats 0x10000040 and 0x11000013-0x11000021 hold a
// ring of the five last positions and facings of the partner, and the position is eased towards the oldest entry (not in the
// statuses where the partner must stay put).
void ftPopo::updatePosture(bool update) {
    StageObject::updatePosture(update);
    if (update && m_isPartner == true) {
        bool approached = false;
        int partnerStatus = -1;
        StageObject* partner = getPartner();
        if (partner != NULL) {
            partnerStatus = soExternalValueAccesser::getStatusKind(partner);
            if (soExternalValueAccesser::getSituationKind(partner) != 5) {
                soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
                int index = work.getInt(0x10000040);
                Vec3f position = soExternalValueAccesser::getPos(partner);
                float lr = soExternalValueAccesser::getLr(partner);
                index++;
                if (index >= 5) {
                    index = 0;
                }
                work.setInt(index, 0x10000040);
                switch (index) {
                    case 0:
                        work.setFloat(position.m_x, 0x11000013);
                        work.setFloat(position.m_y, 0x11000018);
                        work.setFloat(lr, 0x1100001D);
                        break;
                    case 1:
                        work.setFloat(position.m_x, 0x11000014);
                        work.setFloat(position.m_y, 0x11000019);
                        work.setFloat(lr, 0x1100001E);
                        break;
                    case 2:
                        work.setFloat(position.m_x, 0x11000015);
                        work.setFloat(position.m_y, 0x1100001A);
                        work.setFloat(lr, 0x1100001F);
                        break;
                    case 3:
                        work.setFloat(position.m_x, 0x11000016);
                        work.setFloat(position.m_y, 0x1100001B);
                        work.setFloat(lr, 0x11000020);
                        break;
                    default:
                        work.setFloat(position.m_x, 0x11000017);
                        work.setFloat(position.m_y, 0x1100001C);
                        work.setFloat(lr, 0x11000021);
                        break;
                }
                Vec3f diff = m_moduleAccesser->getPostureModule().getPos() - position;
                float dist = *static_cast<float*>(aiMgr::getAiSystemPar());
                if (diff.lengthSq() <= dist * dist) {
                    approached = true;
                }
            }
        }
        aiMgr* ai;
        if (approached && (ai = g_aiMgr, ai->chkNanaForceMove(g_ftManager->getPlayerNo(m_entryId)))) {
            int status = m_moduleAccesser->getStatusModule().getStatusKind();
            switch (status) {
            case 0xAE:
            case 0xB2:
            case 0x114:
                break;
            case 0x0: case 0x1: case 0x2: case 0x3: case 0x4: case 0x5: case 0x6: case 0x7: case 0x8: case 0x9:
            case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x16: case 0x17: case 0x18:
            case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
            case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31:
            case 0x32: case 0x33: case 0x72: case 0x96: case 0x9E: case 0x9F: case 0xA0: case 0xA1: case 0xA2:
            case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xA8: case 0xA9: case 0xAA: case 0xAB:
            case 0xAC: case 0xAD: case 0xAF: case 0xB0: case 0xB1: case 0xB3: case 0xB4: case 0xB5: case 0xB6:
            case 0xB7: case 0xB8: case 0xB9: case 0xBA: case 0xBB: case 0xBC: case 0xDF: case 0xE0: case 0xE1:
            case 0xE2: case 0xE3: case 0xE4: case 0x112: case 0x113: case 0x115:
            {
                soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
                int index = work.getInt(0x10000040) + 1;
                if (index >= 5) {
                    index = 0;
                }
                Vec2f target;
                float targetLr;
                switch (index) {
                    case 0:
                        target.m_x = work.getFloat(0x11000013);
                        target.m_y = work.getFloat(0x11000018);
                        targetLr = work.getFloat(0x1100001D);
                        break;
                    case 1:
                        target.m_x = work.getFloat(0x11000014);
                        target.m_y = work.getFloat(0x11000019);
                        targetLr = work.getFloat(0x1100001E);
                        break;
                    case 2:
                        target.m_x = work.getFloat(0x11000015);
                        target.m_y = work.getFloat(0x1100001A);
                        targetLr = work.getFloat(0x1100001F);
                        break;
                    case 3:
                        target.m_x = work.getFloat(0x11000016);
                        target.m_y = work.getFloat(0x1100001B);
                        targetLr = work.getFloat(0x11000020);
                        break;
                    default:
                        target.m_x = work.getFloat(0x11000017);
                        target.m_y = work.getFloat(0x1100001C);
                        targetLr = work.getFloat(0x11000021);
                        break;
                }
                soPostureModule& posture = m_moduleAccesser->getPostureModule();
                Vec3f position = posture.getPos();
                double magnitude = fabs(position.m_x - target.m_x);
                float distance = (float)magnitude;
                if (distance >= s_partnerFollowDistanceMin) {
                    position.m_x = 0.95f * position.m_x + 0.05f * target.m_x;
                }
                bool followY = true;
                switch (status) {
                case 0xE:
                case 0xF:
                case 0x10:
                    if ((float)fabs(target.m_y - position.m_y) >= 0.0f) {
                        followY = false;
                    }
                    break;
                }
                if (static_cast<u32>(partnerStatus - 0xE3) <= 1 && partner != NULL && getHaveItemKind(partner) == 0x1B) {
                    followY = false;
                }
                if (followY == true) {
                    position.m_y = 0.95f * position.m_y + 0.05f * target.m_y;
                }
                posture.setPos(&position);
                if (status != 0x115 && status != 0x112 && status != 8 && partnerStatus != 0xA7 && partnerStatus != 0x38 && partnerStatus != 0x91) {
                    posture.setLr(targetLr);
                    posture.updateRotYLr();
                }
            }
            }
        }
    }
}

void ftPopo::analyzeSeal(void* seal) {
    ftOwnerSeal* record = static_cast<ftOwnerSeal*>(seal);
    if (record->m_kind == 0x3c) {
        int count = static_cast<int>(record->m_values[0] / 2.0f);
        m_moduleAccesser->getWorkManageModule().setInt(count, 0x10000041);
    }
}

void ftPopo::onDeadEnd() {
    Fighter::onDeadEnd();
    Fighter* partner = getPartner();
    if (partner && !m_isPartner && soExternalValueAccesser::getStatusKind(partner) != 0x10b
        && getOwner()->getStockCount() == 0 && m_moduleAccesser->getLinkModule().isLink(6) == 1) {
        ftPopoLinkKindEventArgs event(0x45e);
        m_moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
    }
}

void ftPopo::onStart(int startKind) {
    Fighter::onStart(startKind);
    switch (startKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 8:
        if (m_isPartner == true) {
            Fighter* partner = getPartner();
            Vec3f position = soExternalValueAccesser::getPos(partner);
            float facing = soExternalValueAccesser::getLr(partner);
            soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
            work.setInt(0, 0x10000040);
            work.setFloat(position.m_x, 0x11000013);
            work.setFloat(position.m_x, 0x11000014);
            work.setFloat(position.m_x, 0x11000015);
            work.setFloat(position.m_x, 0x11000016);
            work.setFloat(position.m_x, 0x11000017);
            work.setFloat(position.m_y, 0x11000018);
            work.setFloat(position.m_y, 0x11000019);
            work.setFloat(position.m_y, 0x1100001A);
            work.setFloat(position.m_y, 0x1100001B);
            work.setFloat(position.m_y, 0x1100001C);
            work.setFloat(facing, 0x1100001D);
            work.setFloat(facing, 0x1100001E);
            work.setFloat(facing, 0x1100001F);
            work.setFloat(facing, 0x11000020);
            work.setFloat(facing, 0x11000021);
        }
        break;
    }
    switch (startKind) {
    case 8: {
        Fighter* partner = getPartner();
        if (partner != NULL && m_isPartner == false && soExternalValueAccesser::getStatusKind(partner) != 0x10B
            && m_moduleAccesser->getLinkModule().isLink(6) == true) {
            ftPopoLinkKindEventArgs event(0x45E);
            m_moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
        }
        break;
    }
    case 4:
        if (m_isPartner == true) {
            Fighter* partner = getPartner();
            if (partner != NULL) {
                int value = soExternalValueAccesser::getWorkInt(partner, 0x20000000);
                m_moduleAccesser->getWorkManageModule().setInt(value, 0x20000000);
            }
        }
        break;
    }
}

void ftPopo::reqSummonsEffect() {
    Vec3f position = m_moduleAccesser->getPostureModule().getPos();
    m_moduleAccesser->getEffectModule().req(static_cast<EfID>(0x36), &position, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
}

void ftPopo::toKnockOut() {
    Fighter::toKnockOut();
    if (!m_moduleAccesser->getWorkManageModule().isFlag(0x1200003e)
        && m_moduleAccesser->getLinkModule().isLink(6) == 1) {
        ftPopoLinkKindEventArgs event(0x461);
        m_moduleAccesser->getLinkModule().sendEventNodes(6, event, 0);
    }
}

bool ftPopo::checkTransitionStatus(u32 statusKind) {
    if (!Fighter::checkTransitionStatus(statusKind)) {
        return false;
    }
    switch (static_cast<int>(statusKind)) {
    case 0x26:
    case 0x2a:
        getPartner();
        if (m_isPartner == true) {
            Fighter* partner = getPartner();
            if (partner && getHaveItemKind(partner) == 0x21 && isApproachPartner(partner)
                && soExternalValueAccesser::getStatusKind(partner) == 0xa1) {
                return false;
            }
        }
        break;
    }
    return true;
}

int ftPopo::getHaveItemKind(StageObject* partner) {
    soItemManageModule* items = soExternalValueAccesser::getItemManageModule(partner);
    if (items->isHaveItem(0) == false) {
        return -1;
    }
    return items->getHaveItemKind(0);
}

// HYPOTHESIS: whether the partner is within the AI follow distance (the first float of the AI system parameters).
bool ftPopo::isApproachPartner(StageObject* partner) {
    Vec3f partnerPos = soExternalValueAccesser::getPos(partner);
    Vec3f diff = m_moduleAccesser->getPostureModule().getPos() - partnerPos;
    float dist = *static_cast<float*>(aiMgr::getAiSystemPar());
    return diff.lengthSq() <= dist * dist;
}

void ftPopo::adjustParentGroundCollision(int, float* bounds) {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x117:
    case 0x11a: {
        float up, down, left, right;
        m_moduleAccesser->getGroundModule().calcRhombusModify(&up, &down, &left, &right, 0);
        if (left < bounds[2]) {
            bounds[2] = left;
        }
        if (right > bounds[3]) {
            bounds[3] = right;
        }
        break;
    }
    }
}
