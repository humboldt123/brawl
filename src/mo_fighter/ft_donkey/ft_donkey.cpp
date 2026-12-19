#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_DONKEY_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/donkey/ft_donkey.h>
#include <ft/donkey/ft_donkey_extend_param_accesser.h>
#include <ft/donkey/ft_donkey_transactor.h>
#include <so/catch/so_catch_module.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDonkeyBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_captain.cpp and ft_pit.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// The status process instances of the status units (declared by their base; each unit defines its own class). The
// Giant Punch attack process lives in sora_melee.
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialLwLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalEnd;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessItemLift;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessCatchWait;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderStart;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessThrowCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialNAttack;

ftDonkeyExtendParamAccesser g_ftDonkeyExtendParamAccesser;

ftClassInfoImpl<Fighter_Donkey, ftDonkey> g_ftClassInfoDonkey;

ftDonkey::ftDonkey(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDonkeyBuildConfig>(entryId,
                                         Fighter_Donkey,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Donkey)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[35] = {0};
    processes[1] = &g_ftDonkeyStatusUniqProcessSpecialS;
    processes[2] = &g_ftDonkeyStatusUniqProcessSpecialHi;
    processes[4] = &g_ftDonkeyStatusUniqProcessFinal;
    processes[5] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[6] = &g_ftDonkeyStatusUniqProcessSuperLiftWalk;
    processes[7] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[8] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[9] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[10] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[11] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[12] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[13] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[14] = &g_ftDonkeyStatusUniqProcessShoulderStart;
    processes[15] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[16] = &g_ftDonkeyStatusUniqProcessShoulderWalk;
    processes[17] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[18] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[19] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[20] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[21] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[22] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[23] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[24] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[25] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[26] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[27] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[30] = &g_ftDonkeyStatusUniqProcessSpecialNAttack;
    processes[31] = &g_ftDonkeyStatusUniqProcessSpecialLwLoop;
    processes[33] = &g_ftDonkeyStatusUniqProcessFinalLoop;
    processes[34] = &g_ftDonkeyStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 35);
    m_moduleAccesser->getStatusModule().setUniqProc(0x97, &g_ftDonkeyStatusUniqProcessItemLift);
    m_moduleAccesser->getStatusModule().setUniqProc(0x39, &g_ftDonkeyStatusUniqProcessCatchWait);
    m_moduleAccesser->getStatusModule().setUniqProc(0x3A, &g_ftDonkeyStatusUniqProcessCatchWait);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// HYPOTHESIS: the works 0x10000040 / 0x10000041 / 0x10000042 hold the state of the barrel conga (the effect of the drum and
// the pending-change flag 0x1200003d); the common effect 0x1a is the drum.
void ftDonkey::onStart(int startKind) {
    if (startKind == 8) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003d)) {
            int effectHandle = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
            m_moduleAccesser->getEffectModule().remove(effectHandle);
        }
    }
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000042);
    Fighter::onStart(startKind);
}

// While the fighter is held by an opponent in the statuses 0x120..0x129 the grab is released.
bool ftDonkey::notifyEventCaptureStatus(soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) {
    int status = moduleAccesser->getStatusModule().getStatusKind();
    if (status >= 0x120 && status <= 0x129) {
        moduleAccesser->getStatusModule().changeStatusRequest(-1, moduleAccesser);
    }
    return Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3);
}

// The conga barrel of the Final Smash starts at the stage object of the fighter with its team.
bool ftDonkey::activeArticle(wnDonkeyBarrelConga* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam());
    return true;
}

// The drum sound article starts at the node 5 of the fighter, shaped by the four float works 0x21000005..8.
bool ftDonkey::activeArticle1(wnDonkeySoundEffect* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    soWorkManageModule* work;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(5, false);
    pos.m_z = 0.0f;
    work = acc->m_enumerationStart->m_workManageModule;
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), &pos, work->getFloat(0x21000005), work->getFloat(0x21000006), work->getFloat(0x21000007), work->getFloat(0x21000008), work->isFlag(0x22000011));
    return false;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Donkey, copied into the
// descriptor), the heap module and the data block of the fighter kind.
// HYPOTHESIS: the original builds these in the holder constructor itself.
struct ftDonkeyArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    ftDonkeyArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
};

struct ftDonkeyArticleKind : wnArticleKindInfo {
    ftDonkeyArticleKind() {
        kind = 0;
        subKind = Fighter_Donkey;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind through a call)
};

// The descriptor keeps the address of the kind temporary of the caller.
struct ftDonkeyArticleBuildInfo : wnArticleBuildInfo {
    ftDonkeyArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};


template <class W> struct ftDonkeyArticleTraits;
#define FT_DONKEY_TRAITS(W, DATA, ID) \
    template <> struct ftDonkeyArticleTraits<W> { \
        enum { ArticleId = ID }; \
        typedef DATA Data; \
    };

FT_DONKEY_TRAITS(wnDonkeyBarrelConga, wnDonkeyBarrelCongaData, 0)
FT_DONKEY_TRAITS(wnDonkeySoundEffect, wnDonkeySoundEffectData, 1)

// Every article of the fighter is built by this constructor from the data of the fighter kind; the data lookup is called
// in the argument list after the descriptor, with a second kind temporary.
template <class W>
wnArticleHolder<W>::wnArticleHolder(soModuleAccesser* acc) : soInstancePoolRoot(acc),
    m_instance(ftDonkeyArticleTraits<W>::ArticleId, ftDonkeyArticleBuildInfo(ftDonkeyArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), g_ftCommonDataAccesser.getWeaponData<typename ftDonkeyArticleTraits<W>::Data>(ftDonkeyArticleKind().getSubKind(), &ftDonkeyArticleDataTag().m_resourceGroup)) { }

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnDonkeyBarrelConga>::~wnArticleHolder();
template wnArticleHolder<wnDonkeySoundEffect>::~wnArticleHolder();
template wnArticleHolder<wnDonkeySoundEffect>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftDonkeyArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftDonkeyArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftDonkeyArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftDonkeyArticleMediator::~ftDonkeyArticleMediator() { }
#pragma dont_inline off

s32 ftDonkeyArticleMediator::getMediateNum() { return 2; }
void ftDonkeyArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 BarrelConga, 1 SoundEffect (the rest are unused).

#define FT_DONKEY_POOL_BARRELCONGA_BASE static_cast<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>&>(m_pools)
#define FT_DONKEY_POOL_BARRELCONGA FT_DONKEY_POOL_BARRELCONGA_BASE.getSub()
#define FT_DONKEY_POOL_SOUNDEFFECT_BASE static_cast<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>&>(m_pools)
#define FT_DONKEY_POOL_SOUNDEFFECT FT_DONKEY_POOL_SOUNDEFFECT_BASE.getSub()

#define FT_DONKEY_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

void ftDonkeyArticleMediator::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnDonkeyBarrelConga* weapon = FT_DONKEY_POOL_BARRELCONGA.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        wnDonkeySoundEffect* weapon = FT_DONKEY_POOL_SOUNDEFFECT.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftDonkeyArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftDonkeyActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftDonkeyArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>, ftDonkeyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>, ftDonkeyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftDonkeyArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftDonkeyArticleActivator;
template <> struct ftDonkeyArticleActivator<wnDonkeyBarrelConga> {
    static bool activate(wnDonkeyBarrelConga* weapon, soModuleAccesser* acc) { return ftDonkey::activeArticle(weapon, acc); }
};
template <> struct ftDonkeyArticleActivator<wnDonkeySoundEffect> {
    static bool activate(wnDonkeySoundEffect* weapon, soModuleAccesser* acc) { return ftDonkey::activeArticle1(weapon, acc); }
};

soArticle* ftDonkeyArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeyBarrelConga> >(static_cast<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeySoundEffect> >(static_cast<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

bool ftDonkeyArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnDonkeyBarrelConga>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnDonkeySoundEffect>(article, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(true)
    default: return false;
    }
}


// The per-fighter transactor runs after the common update (the fully charged Giant Punch glow).
#pragma pool_data off
void ftDonkey::processUpdate() {
    Fighter::processUpdate();
    static ftDonkeyTransactor instance;
    ftDonkeyTransactor* transactor = &instance;
    transactor->processUpdate(m_moduleAccesser);
}
#pragma pool_data reset

// The catch module slots after catchCut (0x2C) that so/catch/so_catch_module.h leaves to its users (as in em_bucyulus.cpp).
class ftDonkeyCatchModuleView : public soCatchModule {
public:
    virtual void unk30();
    virtual void cutConstraint();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40(int); // 0x40, called with 0 before the carried fighter is let go
};

// While Donkey Kong carries someone (statuses 0x120-0x129, the cargo hold), link event 0x453 and the cut event 9 end the hold
// (status 0x3B); event 9 first resets the catch module.
void ftDonkey::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    int kind = status.getStatusKind();
    switch (eventInfo->m_eventKind) {
    case 0x453:
        if (kind >= 0x120 && kind <= 0x129) {
            status.changeStatusRequest(0x3B, m_moduleAccesser);
            return;
        }
        break;
    case 9:
        if (kind >= 0x120 && kind <= 0x129) {
            static_cast<ftDonkeyCatchModuleView*>(static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule))->unk40(0);
            status.changeStatusRequest(0x3B, m_moduleAccesser);
            return;
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off

ftKineticEnergyController::~ftKineticEnergyController() { }

#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
#pragma dont_inline off
#pragma dont_inline on
soParamAccesser::~soParamAccesser() { }
#pragma dont_inline off
#pragma dont_inline on
soTeam::~soTeam() { }
#pragma dont_inline off
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off
soArticleMediator::~soArticleMediator() { }
