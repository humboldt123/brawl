#define SO_TEAM_DTOR_WEAK // the unit owns the weak soTeam destructor that the team teardowns (and the cape) call
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define WN_STATUS_PROC_ARG_HOLDER_DTOR_NOINLINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_WEAPON_BUILDER // The fighter owns complete article types.
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MARIO_ARTICLE_POOLS
// F.L.U.D.D.'s water pool under the original template names (wn/wn_article_pool_lazy.h): this unit owns its holder
// teardown. The array chain keeps the name soLineHierarchy here, so the pool level takes another C++ name (not emitted).
#define WN_MARIO_PUMP_LAZY_POOLS
#define WN_ARTICLE_POOL_LAZY_HIERARCHY soInstancePoolLineHierarchy
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // the pool root has no vptr (see ft/builder/ft_builder_kinetic.h)
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE // the instance manager base teardown is a call (so/so_instance_manager.h)
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#include <so/event/so_event_system.h>
class soStatusEventObserver;
class soAnimCmdEventObserver;
// These article observer lists call their shared sora_melee destructors.
class soLinkEventObserver;
class soArticleEventObserver;
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 32> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <ft/builder/ft_dol_array_list.h>
// The disguise command vector uses sora_melee's shared teardown.
template <> soArrayVector<ftAnimCmdConvPtr, 281>::~soArrayVector();
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
// This accesser has no owned sound resources to release in its destructor.
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
#include <ft/ft_reflector_group.h>
#include <ft/ft_class_info_impl.h>
#include <ft/mario/ft_mario.h>
#include <ft/mario/ft_mario_extend_param_accesser.h>
#include <ft/mario/ft_mario_transactor.h>
#include <ft/ft_owner.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/link/so_link_event_presenter.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/article/so_generate_article_manage_module.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftMarioBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// Shared base teardown is owned by this fighter unit. Keep calls out of line
// while allowing each empty base to collapse inside its own destructor.
#pragma dont_inline on
soParamAccesser::~soParamAccesser() { }
#pragma dont_inline off
soArticleMediator::~soArticleMediator() { }
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
ftKineticEnergyController::~ftKineticEnergyController() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
// Parameter-table variation getter (soValueAccesser::getValueVariation) under its map address.
extern "C" int fn_91_ABE8() { return g_soValueVariation; }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialLwShoot;
}

ftMarioExtendParamAccesser g_ftMarioExtendParamAccesser;
ftMarioDExtendParamAccesser g_ftMarioDExtendParamAccesser;

ftClassInfoImpl<Fighter_Mario, ftMario> g_ftClassInfoMario;
ftClassInfoImpl<Fighter_MarioD, ftMarioD> g_ftClassInfoMarioD;

ftMario::ftMario(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftMarioBuildConfig>(entryId,
                                         Fighter_Mario,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Mario)),
    unk2DBD4(0) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[7] = {0};
    processes[0] = &g_ftMarioStatusUniqProcessSpecialN;
    processes[1] = &g_ftMarioStatusUniqProcessSpecialS;
    processes[2] = &g_ftMarioStatusUniqProcessSpecialHi;
    processes[6] = &g_ftMarioStatusUniqProcessSpecialLwShoot;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 7);
    // The cape: build the reflector group from the common data record (+0x8c) and install it as group 2.
    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    u8 shape[0x20];
    ftReflectorGroupDraft group;
    FT_REFLECTOR_GROUP_CLEAR(group);
    ftUtil::convertReflectorData(reflectorRecord, shape, &group);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&group), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// Work 0x10000040 / 0x10000041 hold the charge of the Pump and the frames the Pump article is kept after its owner lost it.
// HYPOTHESIS: meaning of the works.
void ftMario::onStart(int startKind) {
    // HYPOTHESIS: the flag 0x1200003d marks a pending fighter change, cleared on every start.
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    Fighter::onStart(startKind);
    // HYPOTHESIS: the common effect 0x1a is the Pump spray.
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
}

void ftMario::onDeadEnd() {
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    m_moduleAccesser->getGenerateArticleManageModule().removeExist(2, 0);
    Fighter::onDeadEnd();
}

// While the Pump article exists its countdown runs down; at the last frame the Pump changes to its end status.
void ftMario::processUpdate() {
    Fighter::processUpdate();
    if (m_moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
        int count = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
        if (count > 0) {
            if (count - 1 == 0) {
                m_moduleAccesser->getGenerateArticleManageModule().changeStatus(2, 2, 0);
            }
            m_moduleAccesser->getWorkManageModule().setInt(count - 1, 0x10000041);
        }
    }
    unk2DBD4 = 0;
}

void ftMario::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != 2) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

void ftMario::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x3c:
        if (stageObj->soGetKind() == 2) {
            switch (stageObj->soGetSubKind()) {
            case 0x4c:
                endFinal(false, true, false);
                break;
            }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// The reflector (the cape) keeps a flag for the frame: the hit was too weak for it.
void ftMario::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk2DBD4 = 1;
            return;
        }
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftMario::notifyEventCollisionReflectorCheck() {
    if (unk2DBD4 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// The animation command ')' shows the visibility record 1 (HYPOTHESIS: the Pump on the back).
bool ftMario::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, s32 index) {
    bool result;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        result = false;
    } else {
        switch (cmd->getType()) {
        case ')':
            acc->getVisibilityModule().set(1, 1);
            result = true;
            break;
        default:
            result = Fighter::notifyEventAnimCmd(cmd, acc, index);
            break;
        }
    }
    return result;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftMarioArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftMarioArticleKind() {
        kind = 0;
        subKind = Fighter_Mario;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_147C9C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_147D34(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_147D4C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_147D7C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER(inline, wnMarioMantle, wnMarioMantleData, 0, ftMarioArticleKind, fn_27_147D34)
FT_DEFINE_ARTICLE_HOLDER(, wnMarioFireball, wnMarioFireballData, 1, ftMarioArticleKind, fn_27_147C9C)
FT_DEFINE_ARTICLE_HOLDER(inline, wnMarioPump, wnMarioPumpData, 2, ftMarioArticleKind, fn_27_147D4C)
FT_DEFINE_ARTICLE_HOLDER(inline, wnMarioHugeFlame, wnMarioHugeFlameData, 3, ftMarioArticleKind, fn_27_147D7C)

// ---- the articles of Mario and their mediator -----------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnMarioMantle>::~wnArticleHolder();
template wnArticleHolder<wnMarioFireball>::~wnArticleHolder();
template wnArticleHolder<wnMarioPump>::~wnArticleHolder();
template wnArticleHolder<wnMarioHugeFlame>::~wnArticleHolder();
template wnArticleHolder<wnMarioFireball>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftMarioArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftMarioArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftMarioArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftMarioArticleMediator::~ftMarioArticleMediator() { }
#pragma dont_inline off

s32 ftMarioArticleMediator::getMediateNum() { return 4; }
void ftMarioArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 cape, 1 fireball, 2 Pump, 3 Final Smash flame (the rest are unused).

#define FT_MARIO_POOL_MANTLE_BASE static_cast<wnArticlePool<wnMarioMantle, 1, ftMarioFireballPool>&>(m_pools)
#define FT_MARIO_POOL_MANTLE FT_MARIO_POOL_MANTLE_BASE.getSub()
#define FT_MARIO_POOL_FIREBALL_BASE static_cast<wnArticlePool<wnMarioFireball, 5, ftMarioPumpPool>&>(m_pools)
#define FT_MARIO_POOL_FIREBALL FT_MARIO_POOL_FIREBALL_BASE.getSub()
#define FT_MARIO_POOL_PUMP_BASE static_cast<wnArticlePool<wnMarioPump, 1, ftMarioHugeFlamePool>&>(m_pools)
#define FT_MARIO_POOL_PUMP FT_MARIO_POOL_PUMP_BASE.getSub()
#define FT_MARIO_POOL_HUGE_FLAME_BASE static_cast<wnArticlePool<wnMarioHugeFlame, 1, soInstancePoolRoot>&>(m_pools)
#define FT_MARIO_POOL_HUGE_FLAME FT_MARIO_POOL_HUGE_FLAME_BASE.getSub()

#define FT_MARIO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

// The fireball starts through the transactor with the effect resource of the fighter at model node 0x1b.
// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
bool ftMario::activeArticle(wnMarioFireball* weapon, soModuleAccesser* acc) {
    static ftMarioTransactor instance;
    ftMarioTransactor* transactor = &instance;
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return transactor->activeArticle1(weapon, acc, etcResId, 0x1b);
}
#pragma pool_data reset

// The cape starts at the stage object of the fighter with its team and the situation.
bool ftMario::activeArticle1(wnMarioMantle* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), acc->getSituationModule().getKind());
    return true;
}

// The Pump starts with the model resource of the fighter.
// HYPOTHESIS: original helper spelling.
// MATCH-ONLY: the inline helper retains the native callback's argument lifetimes.
static inline bool activatePump(wnMarioPump* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), resources.getResourceIdAccesser()->getEtcResId());
    return true;
}

bool ftMario::activeArticle2(wnMarioPump* weapon, soModuleAccesser* acc) {
    return activatePump(weapon, acc);
}

// The Final Smash flame starts at the stage object of the fighter with its team and the facing.
bool ftMario::activeArticle3(wnMarioHugeFlame* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), fighter.getOwner()->getTeam(), acc->getPostureModule().getLr());
    return true;
}

void ftMarioArticleMediator::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnMarioMantle* weapon = FT_MARIO_POOL_MANTLE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 5; ++i) {
        wnMarioFireball* weapon = FT_MARIO_POOL_FIREBALL.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnMarioPump* weapon = FT_MARIO_POOL_PUMP.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnMarioHugeFlame* weapon = FT_MARIO_POOL_HUGE_FLAME.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftMarioArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftMarioActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftMarioArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnMarioMantle, 1, ftMarioFireballPool>, ftMarioActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnMarioFireball, 5, ftMarioPumpPool>, ftMarioActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnMarioPump, 1, ftMarioHugeFlamePool>, ftMarioActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<wnArticlePool<wnMarioHugeFlame, 1, soInstancePoolRoot>, ftMarioActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftMarioArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnMarioMantle, 1, ftMarioFireballPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnMarioFireball, 5, ftMarioPumpPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnMarioPump, 1, ftMarioHugeFlamePool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnMarioHugeFlame, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftMarioArticleActivator;
template <> struct ftMarioArticleActivator<wnMarioMantle> {
    static bool activate(wnMarioMantle* weapon, soModuleAccesser* acc) { return ftMario::activeArticle1(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioFireball> {
    static bool activate(wnMarioFireball* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioPump> {
    static bool activate(wnMarioPump* weapon, soModuleAccesser* acc) { return ftMario::activeArticle2(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioHugeFlame> {
    static bool activate(wnMarioHugeFlame* weapon, soModuleAccesser* acc) { return ftMario::activeArticle3(weapon, acc); }
};

soArticle* ftMarioArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioMantle> >(static_cast<wnArticlePool<wnMarioMantle, 1, ftMarioFireballPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioFireball> >(static_cast<wnArticlePool<wnMarioFireball, 5, ftMarioPumpPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioPump> >(static_cast<wnArticlePool<wnMarioPump, 1, ftMarioHugeFlamePool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioHugeFlame> >(static_cast<wnArticlePool<wnMarioHugeFlame, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

// Shooting only type-checks the articles, except the Final Smash flame, which flies off from the position of the fighter.
template <int S, int L>
inline bool ftMarioShootSlot3(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    wnMarioHugeFlame& flame = dynamic_cast<wnMarioHugeFlame&>(*article);
    Vec3f pos = acc->getPostureModule().getPos();
    flame.toFly(&pos);
    return true;
}

bool ftMarioArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnMarioMantle>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnMarioFireball>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnMarioPump>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return ftMarioShootSlot3(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(true)
    default: return false;
    }
}

// FIXME: Test code present only to emit the shared builder functions; delete once ftMario is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftMarioInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// Empty virtual overrides of this module (ftEntryEventObserver / Fighter no-ops), under their map addresses.
extern "C" {
void fn_91_A4A4() {}
void fn_91_A4A8() {}
void fn_91_A4AC() {}
void fn_91_A4B0() {}
void fn_91_A4B4() {}
void fn_91_A4B8() {}
void fn_91_A4BC() {}
void fn_91_A4C0() {}
void fn_91_A4C4() {}
void fn_91_A4C8() {}
void fn_91_A4CC() {}
void fn_91_A4D0() {}
void fn_91_A4DC() {}
void fn_91_A4E0() {}
void fn_91_A4E4() {}
void fn_91_A4E8() {}
void fn_91_A514() {}
void fn_91_A518() {}
void fn_91_A51C() {}
void fn_91_A520() {}
void fn_91_A524() {}
void fn_91_A548() {}
void fn_91_A54C() {}
void fn_91_A550() {}
void fn_91_A554() {}
void fn_91_A568() {}
void fn_91_A56C() {}
void fn_91_A570() {}
void fn_91_A574() {}
void fn_91_A578() {}

}

// Field accessors of this module under their map addresses (offsets read from the target code).
extern "C" {

u8 fn_91_22B4(u8* p) { return *(u8*)(p + 0x4); }
int fn_91_A528(u8* p) { return *(int*)(p + 0x110); }
bool fn_91_9D0C(void* self, s8 kind) { return kind == 0xc; }

}

// Weak inline methods of library classes that the REL emits as stand-alone functions. Their names exist in
// sora_melee, so the REL copies cannot be renamed: each shim calls the inline method (as in ft_ike.cpp).
// Virtual-node matrix pool getters (map order: extend, common, hit).
extern "C" {
void* fn_91_A63C(ftVirtualNodeMatrixPoolImpl* p) { return p->ftVirtualNodeMatrixPoolImpl::getExtendMatrix(); }
void* fn_91_A644(ftVirtualNodeMatrixPoolImpl* p) { return p->ftVirtualNodeMatrixPoolImpl::getCommonMatrix(); }
void* fn_91_A64C(ftVirtualNodeMatrixPoolImpl* p) { return p->ftVirtualNodeMatrixPoolImpl::getHitMatrix(); }
}

// Kinetic energy and builder members emitted in this unit.
extern "C" {
void fn_91_CD00(soKineticEnergyNormal* p) { p->soKineticEnergyNormal::offConsiderGroundFriction(); }
void fn_91_CD0C(soKineticEnergyNormal* p) { p->soKineticEnergyNormal::onConsiderGroundFriction(); }
// ftFighterBuilder<ftMarioBuildConfig> virtual getters (map order: cancel module, hit-test query, matrix pool, gimmick pool).
void* fn_91_BD50(ftFighterBuilder<ftMarioBuildConfig>* p) { return p->ftFighterBuilder<ftMarioBuildConfig>::getCancelModule(); }
void* fn_91_BD70(ftFighterBuilder<ftMarioBuildConfig>* p) { return p->ftFighterBuilder<ftMarioBuildConfig>::getVirtualNodeMatrixPool(); }
void* fn_91_BD7C(ftFighterBuilder<ftMarioBuildConfig>* p) { return p->ftFighterBuilder<ftMarioBuildConfig>::getStatusGimmickUniqProcessPool(); }
void fn_91_CC18() {}
void fn_91_D328() {}
void fn_91_D3AC() {}
void fn_91_D494() {}
void fn_91_D57C() {}
void fn_91_D664() {}
void fn_91_D74C() {}
void fn_91_D834() {}
void fn_91_D91C() {}
void fn_91_DA04() {}

}

// Zero-fill of a three-float member (Vec3f-sized).
extern "C" {

void fn_91_CD18(float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
}

}

// Fighter-builder cancel query, forwarding to the cancel module through its virtual interface.
extern "C" bool fn_91_BD5C(ftFighterBuilder<ftMarioBuildConfig>* p) { return p->ftFighterBuilder<ftMarioBuildConfig>::isEnableCancel(); }

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
u8* fn_91_D580(u8* p, int x) { return x == 0 ? p + 0xC : 0; }
u8* fn_91_D668(u8* p, int x) { return x == 0 ? p + 0xC : 0; }
u8* fn_91_D750(u8* p, int x) { return x == 0 ? p + 0xC : 0; }
} // extern "C"
