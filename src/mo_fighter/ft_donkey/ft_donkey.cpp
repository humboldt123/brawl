// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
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
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDonkeyBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the repeated ones are the null placeholders of the
// unused status ranges.
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalEnd;
extern "C" {
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderStart;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessThrowCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialNAttack;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialLwLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessItemLift;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessCatchWait;
}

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
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(5, false);
    pos.m_z = 0.0f;
    soWorkManageModule& work = acc->getWorkManageModule();
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), &pos, work.getFloat(0x21000005), work.getFloat(0x21000006), work.getFloat(0x21000007), work.getFloat(0x21000008), work.isFlag(0x22000011));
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


// FIXME: Test code present only to emit the shared builder functions; delete once ftDonkey is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftDonkeyInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

u8 fn_92_6E9C(u8* p) { return *(u8*)(p + 0x4); }
void fn_92_8C3C() {}
int fn_92_92F8() { return 0x0; }
void fn_92_947C() {}
void fn_92_95F4() {}
u8 fn_92_95F8(u8* p) { return *(u8*)(p + 0x44); }
void fn_92_9600() {}
void fn_92_9640() {}
void fn_92_9644() {}
void fn_92_96D4() {}
void fn_92_9700() {}
void fn_92_9704() {}
void fn_92_9708() {}
void fn_92_970C() {}
void fn_92_9710() {}
void fn_92_9714() {}
void fn_92_9718() {}
void fn_92_971C() {}
void fn_92_9720() {}
void fn_92_9724() {}
void fn_92_9728() {}
void fn_92_972C() {}
void fn_92_9730() {}
void fn_92_9734() {}
void fn_92_9738() {}
int fn_92_973C() { return 0x0; }
void fn_92_9744() {}
void fn_92_9748() {}
void fn_92_974C() {}
void fn_92_9750() {}
void fn_92_977C() {}
void fn_92_9780() {}
void fn_92_9784() {}
void fn_92_9788() {}
void fn_92_978C() {}
int fn_92_9790(u8* p) { return *(int*)(p + 0x110); }
int fn_92_97A8() { return 0x0; }
void fn_92_97B0() {}
void fn_92_97B4() {}
void fn_92_97B8() {}
void fn_92_97BC() {}
int fn_92_97C0() { return 0x0; }
int fn_92_97C8() { return 0x0; }
void fn_92_97D0() {}
void fn_92_97D4() {}
void fn_92_97D8() {}
void fn_92_97DC() {}
void fn_92_97E0() {}
int fn_92_9954(u8* p) { return *(int*)(p + 0x20); }
int fn_92_9A30(u8* p) { return *(int*)(p + 0x18); }
int fn_92_9AC8(u8* p) { return *(int*)(p + 0x10); }
int fn_92_9B88() { return 0x0; }
int fn_92_AB90() { return 0x2; }
void fn_92_B9D0() {}
void fn_92_C0E0() {}
int fn_92_C11C() { return 0x8; }
void fn_92_C164() {}
int fn_92_C210() { return 0x0; }
void fn_92_C24C() {}
int fn_92_C2F8() { return 0x0; }
void fn_92_C334() {}
int fn_92_C3E0() { return 0x0; }
void fn_92_C41C() {}
int fn_92_C4C8() { return 0x0; }
void fn_92_C504() {}
int fn_92_C5B0() { return 0x0; }
void fn_92_C5EC() {}
int fn_92_C698() { return 0x0; }
void fn_92_C6D4() {}
int fn_92_C780() { return 0x0; }
void fn_92_C7BC() {}
int fn_92_C868() { return 0x0; }

}

// Second placeholder batch: field accessors, flag/array helpers, delete-if-flag destructors and virtual tail calls.
extern "C" {

struct ftDonkeyFlagByte {
    u8 flag : 1;
    u8 rest : 7;
};
struct ftDonkeyVirtualSlots {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
};

// Delete-if-flag virtual destructors.
void* fn_92_1EA4(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_395C(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_3CA4(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_3D80(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4114(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_448C(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4708(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4748(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4F04(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4F44(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_4F84(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_92_6048(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }

// Subobject getters (this + constant).
u8* fn_92_98A4(u8* p) { return p + 0x458; }
u8* fn_92_98AC(u8* p) { return p + 0x3C8; }
u8* fn_92_98B4(u8* p) { return p + 0x8; }
u8* fn_92_98BC(u8* p) { return p + 0x84; }
u8* fn_92_98C4(u8* p) { return p + 0x70; }
u8* fn_92_98CC(u8* p) { return p + 0x5C; }
u8* fn_92_98D4(u8* p) { return p + 0x48; }
u8* fn_92_98DC(u8* p) { return p + 0x34; }
u8* fn_92_98E4(u8* p) { return p + 0x20; }
u8* fn_92_98EC(u8* p) { return p + 0x8; }
u8* fn_92_ABA4(u8* p) { return p + 0x11FEC; }
u8* fn_92_ABC4(u8* p) { return p + 0x12028; }
u8* fn_92_ABD0(u8* p) { return p + 0x124E0; }
u8* fn_92_AC68(u8* p, int x) { return x == 0 ? p + 0xC : 0; }
u8* fn_92_AC20(u8* p, int x) {
    if (x == 3) {
        return p + 0x5F88;
    }
    if (x == 2) {
        return p + 0x3FB8;
    }
    if (x == 1) {
        return p + 0x1FE8;
    }
    if (x == 0) {
        return p + 0x18;
    }
    return 0;
}

// Bit flags in the u32 array at +0x1C.
bool fn_92_99D0(u8* p, u32 mask, u32 idx) { u32* a = *(u32**)(p + 0x1C); return (a[idx] & mask) != 0; }
void fn_92_99EC(u8* p, u32 mask, u32 idx) { u32* a = *(u32**)(p + 0x1C); a[idx] &= ~mask; }
void fn_92_9A04(u8* p, u32 idx) { u32* a = *(u32**)(p + 0x1C); a[idx] = 0; }
void fn_92_9A18(u8* p, u32 mask, u32 idx) { u32* a = *(u32**)(p + 0x1C); a[idx] |= mask; }

// Float array at +0x14.
void fn_92_9A38(u8* p, u32 idx, float d) {
    if (d == 0.0f) {
        return;
    }
    float* a = *(float**)(p + 0x14);
    a[idx] /= d;
}
void fn_92_9A60(u8* p, u32 idx, float v) { float* a = *(float**)(p + 0x14); a[idx] *= v; }
void fn_92_9A90(u8* p, u32 idx, float v) { float* a = *(float**)(p + 0x14); a[idx] += v; }
void fn_92_9AA8(u8* p, u32 idx, float v) { float* a = *(float**)(p + 0x14); a[idx] = v; }
float fn_92_9AB8(u8* p, u32 idx) { float* a = *(float**)(p + 0x14); return a[idx]; }

// Int array at +0x0C.
void fn_92_9AD0(u8* p, u32 idx) { int* a = *(int**)(p + 0xC); a[idx]--; }
void fn_92_9AE8(u8* p, u32 idx) { int* a = *(int**)(p + 0xC); a[idx]++; }
void fn_92_9B00(u8* p, int d, u32 idx) {
    if (d == 0) {
        return;
    }
    int* a = *(int**)(p + 0xC);
    a[idx] /= d;
}
void fn_92_9B20(u8* p, int d, u32 idx) { int* a = *(int**)(p + 0xC); a[idx] *= d; }
void fn_92_9B38(u8* p, int d, u32 idx) { int* a = *(int**)(p + 0xC); a[idx] -= d; }
void fn_92_9B50(u8* p, int d, u32 idx) { int* a = *(int**)(p + 0xC); a[idx] += d; }
void fn_92_9B68(u8* p, int v, u32 idx) { int* a = *(int**)(p + 0xC); a[idx] = v; }

// Byte flags and small copies.
void fn_92_AB98(u8* p, u8 v) { *(u8*)(p + 0x9FF4) = v; }
void fn_92_BAB8(u8* p) { *(u8*)(p + 0x31) = 0; }
void fn_92_BAC4(u8* p) { *(u8*)(p + 0x31) = 1; }
void fn_92_C124(s16* dst, s16* src) { *dst = *src; }

// Virtual tail calls.
void fn_92_AC10(void* p) { return ((ftDonkeyVirtualSlots*)p)->slot20(); }
void fn_92_ABB0(u8* p) { return ((ftDonkeyVirtualSlots*)(p + 0x11FEC))->slot2(); }










}

// Stage-object thunks: this adjusted by a constant, then a tail call to the Fighter notify method of that base.
extern "C" {

void fn_92_CA8C(u8* p, soLinkEventArgs* a0, soModuleAccesser* a1, StageObject* a2, int a3) { return ((Fighter*)(p - 0x54))->Fighter::notifyEventLink(a0, a1, a2, a3); }
bool fn_92_CA94(u8* p, soModuleAccesser* a0, int a1, int a2, int a3) { return ((Fighter*)(p - 0xC4))->Fighter::notifyEventCaptureStatus(a0, a1, a2, a3); }
void fn_92_CABC(u8* p, int a0, int a1, soStatusData* a2, soModuleAccesser* a3) { return ((Fighter*)(p - 0x64))->Fighter::notifyEventChangeStatus(a0, a1, a2, a3); }
void fn_92_CAC4(u8* p, SituationKind a0, SituationKind a1, soModuleAccesser* a2) { return ((Fighter*)(p - 0x70))->Fighter::notifyEventChangeSituation(a0, a1, a2); }
bool fn_92_CACC(u8* p, u32 a0) { return ((Fighter*)(p - 0x7C))->Fighter::notifyEventCollisionAttackCheck(a0); }
void fn_92_CAD4(u8* p, float a0, soCollisionLog* a1, soModuleAccesser* a2) { return ((Fighter*)(p - 0x7C))->Fighter::notifyEventCollisionAttack(a0, a1, a2); }
void fn_92_CADC(u8* p, int a0, soModuleAccesser* a1) { return ((Fighter*)(p - 0x88))->Fighter::notifyEventChangeCollisionHit(a0, a1); }
bool fn_92_CAE4(u8* p) { return ((Fighter*)(p - 0x94))->Fighter::notifyEventCollisionShieldCheck(); }
void fn_92_CAEC(u8* p, soCollisionSearchModule* a0, soCollisionLog* a1, u32 a2, soModuleAccesser* a3) { return ((Fighter*)(p - 0x94))->Fighter::notifyEventCollisionShieldSearch(a0, a1, a2, a3); }
void fn_92_CAF4(u8* p, soCollisionAttackModule* a0, float a1, soCollisionLog* a2, int a3, float a4, float a5, soModuleAccesser* a6) { return ((Fighter*)(p - 0x94))->Fighter::notifyEventCollisionShield(a0, a1, a2, a3, a4, a5, a6); }
bool fn_92_CAFC(u8* p) { return ((Fighter*)(p - 0xA0))->Fighter::notifyEventCollisionReflectorCheck(); }
void fn_92_CB04(u8* p, soCollisionSearchModule* a0, soCollisionLog* a1, u32 a2, soModuleAccesser* a3) { return ((Fighter*)(p - 0xA0))->Fighter::notifyEventCollisionReflectorSearch(a0, a1, a2, a3); }
void fn_92_CB0C(u8* p, soCollisionAttackModule* a0, float a4, soCollisionLog* a1, int a2, float a5, float a6, soModuleAccesser* a3) { return ((Fighter*)(p - 0xA0))->Fighter::notifyEventCollisionReflector(a0, a4, a1, a2, a5, a6, a3); }
bool fn_92_CB14(u8* p) { return ((Fighter*)(p - 0xAC))->Fighter::notifyEventCollisionAbsorberCheck(); }
void fn_92_CB1C(u8* p, soCollisionAttackModule* a0, float a4, soCollisionLog* a1, int a2, float a5, float a6, soModuleAccesser* a3) { return ((Fighter*)(p - 0xAC))->Fighter::notifyEventCollisionAbsorber(a0, a4, a1, a2, a5, a6, a3); }
bool fn_92_CB24(u8* p) { return ((Fighter*)(p - 0xB8))->Fighter::notifyEventCollisionSearchCheck(); }
void fn_92_CB2C(u8* p, soCollisionLog* a0, soModuleAccesser* a1) { return ((Fighter*)(p - 0xB8))->Fighter::notifyEventCollisionSearch(a0, a1); }
void fn_92_CB3C(u8* p, BaseItem* a0, int a1, bool a2, u8 a3) { return ((Fighter*)(p - 0xD0))->Fighter::notifyVisibilityItem(a0, a1, a2, a3); }
void fn_92_CB44(u8* p, BaseItem* a0, u32 a1, bool a2) { return ((Fighter*)(p - 0xD0))->Fighter::notifyEjectAttachItem(a0, a1, a2); }
void fn_92_CB4C(u8* p, BaseItem* a0, u32 a1, bool a2) { return ((Fighter*)(p - 0xD0))->Fighter::notifyEjectItem(a0, a1, a2); }
void fn_92_CB54(u8* p, BaseItem* a0) { return ((Fighter*)(p - 0xD0))->Fighter::notifyShootBulletItem(a0); }
void fn_92_CB5C(u8* p, BaseItem* a0) { return ((Fighter*)(p - 0xD0))->Fighter::notifyDropItem(a0); }
void fn_92_CB64(u8* p, BaseItem* a0, u32 a1, int* a2) { return ((Fighter*)(p - 0xD0))->Fighter::notifyThrowItem(a0, a1, a2); }
bool fn_92_CB6C(u8* p, BaseItem* a0, u32 a1, int* a2) { return ((Fighter*)(p - 0xD0))->Fighter::notifyUseItem(a0, a1, a2); }
void fn_92_CB74(u8* p, BaseItem* a0, u32 a1, u32 a2, bool a3, bool a4) { return ((Fighter*)(p - 0xD0))->Fighter::notifyAttachItem(a0, a1, a2, a3, a4); }
void fn_92_CB7C(u8* p, itParam::SizeKind a0, BaseItem* a1, u32 a2, u32 a3, bool a4) { return ((Fighter*)(p - 0xD0))->Fighter::notifyHaveItem(a0, a1, a2, a3, a4); }
bool fn_92_CB84(u8* p, BaseItem* a0, bool* a1) { return ((Fighter*)(p - 0xD0))->Fighter::notifyHaveItemPreCheck(a0, a1); }
void fn_92_CB8C(u8* p, soDamage* a0, soModuleAccesser* a1) { return ((Fighter*)(p - 0xE8))->Fighter::notifyEventAddDamage(a0, a1); }
void fn_92_CB94(u8* p, soDamage* a0, bool a1, soModuleAccesser* a2) { return ((Fighter*)(p - 0xE8))->Fighter::notifyEventOnDamage(a0, a1, a2); }
void fn_92_CB9C(u8* p, float a0, int a1) { return ((Fighter*)(p - 0xF4))->Fighter::notifyEventPikminFinalAttack(a0, a1); }
void fn_92_CBA4(u8* p) { return ((Fighter*)(p - 0xF4))->Fighter::notifyEventChangeAdvUnit(); }
void fn_92_CBAC(u8* p) { return ((Fighter*)(p - 0xF4))->Fighter::notifyEventBeat(); }
void fn_92_CBB4(u8* p, float a0) { return ((Fighter*)(p - 0xF4))->Fighter::notifyEventSetDamage(a0); }
void fn_92_CBBC(u8* p, float a0, float a1, soModuleAccesser* a2) { return ((Fighter*)(p - 0x100))->Fighter::notifyEventTurn(a0, a1, a2); }

}

// Fighter event thunks: adjust `this` back to the Fighter base, then tail-call the Fighter method.
extern "C" {
bool fn_92_CAA4(u8* self, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) { return ((Fighter*)(self - 0x48))->Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3); }
} // extern "C"

// TODO: clean up, give variables real names
namespace jj_3AA4 {
extern "C" void* __dt__19soReflectModuleImplFv(void*, short);
extern "C" void __dl__FPv(void*);

extern "C" void* fn_92_3AA4(void* object, short flag) {
    if (object != 0) {
        __dt__19soReflectModuleImplFv(object, -1);
        if (flag > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}

// TODO: clean up, give variables real names
namespace jj_8E5C {
struct Blob {
    void* vptr;
};

struct Dispatch {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};

extern "C" {
extern signed char lbl_92_bss_1AC;
extern Blob lbl_92_bss_1B0;
extern char lbl_92_bss_198[];
void processUpdate__7FighterFv(void*);
void __ct__18ftDonkeyTransactorFv(void*);
void* __dt__18ftDonkeyTransactorFv(void*, int);
void* __register_global_object(void* object, void* destructor, void* chain);
}

extern "C" void fn_92_8E5C(void* obj) {
    processUpdate__7FighterFv(obj);
    if (lbl_92_bss_1AC == 0) {
        __ct__18ftDonkeyTransactorFv(&lbl_92_bss_1B0);
        __register_global_object(&lbl_92_bss_1B0, (void*)__dt__18ftDonkeyTransactorFv, &lbl_92_bss_198);
        lbl_92_bss_1AC = 1;
    }
    reinterpret_cast<Dispatch*>(&lbl_92_bss_1B0)
        ->v3(*reinterpret_cast<void**>(reinterpret_cast<char*>(obj) + 0x60));
}
}

// TODO: clean up, give variables real names
namespace jj_8EE4 {
struct DonkeyAccesser;

struct DonkeyEventHandler {
    unsigned char padding[0x60];
    DonkeyAccesser* accesser;
};

class DonkeyStatusModule {
public:
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual bool changeStatusRequest(int, DonkeyAccesser*);
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual int getStatusKind();
};

class DonkeyModule {
public:
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void set(int);
};

struct DonkeyModules {
    unsigned char padding00[0x3C];
    DonkeyModule* module;
    unsigned char padding40[0x30];
    DonkeyStatusModule* status;
};

struct DonkeyAccesser {
    unsigned char padding[0xD8];
    DonkeyModules* modules;
};

extern "C" void notifyEventLink__7FighterFP15soLinkEventArgsP16soModuleAccesserP11StageObjecti(
    DonkeyEventHandler*, int*, DonkeyAccesser*, void*, int);

extern "C" void fn_92_8EE4(
    DonkeyEventHandler* self,
    int* event,
    DonkeyAccesser* accesser,
    void* object,
    int eventType)
{
    DonkeyStatusModule* status = accesser->modules->status;
    int kind = status->getStatusKind();

    switch (*event) {
    case 0x453:
        if (kind >= 0x120 && kind <= 0x129) {
            status->changeStatusRequest(0x3B, self->accesser);
            return;
        }
        break;

    case 9:
        if (kind >= 0x120 && kind <= 0x129) {
            accesser->modules->module->set(0);
            status->changeStatusRequest(0x3B, self->accesser);
            return;
        }
        break;
    }

    notifyEventLink__7FighterFP15soLinkEventArgsP16soModuleAccesserP11StageObjecti(self, event, accesser, object, eventType);
}
}

// TODO: clean up, give variables real names
namespace jj_9E50 {
extern "C" s32 g_soValueVariation;

extern "C" s32 getValueVariation__15soValueAccesserFv() {
    return g_soValueVariation;
}
}

// TODO: clean up, give variables real names
namespace jj_AFF0 {
extern "C" void* __dt__15soKineticEnergyFv(void*, short);
extern "C" void __dl__FPv(void*);

extern "C" void* __dt__25ftKineticEnergyControllerFv(void* object, short deleting) {
    if (object != 0) {
        if (object != 0) {
            short baseDeleting = 0;
            __dt__15soKineticEnergyFv(object, baseDeleting);
        }
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}

// TODO: clean up, give variables real names
namespace jj_CAB4 {
extern "C" void fn_92_8EE4(void*);

extern "C" void fn_92_CAB4(void* self) {
    fn_92_8EE4(reinterpret_cast<u8*>(self) - 0x54);
}
}

void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_42E4 {

extern "C" void* __dt__17soSoundModuleImplFv(void*, short);

extern "C" void* fn_92_42E4(void* object, short deleting) {
    if (object != 0) {
        __dt__17soSoundModuleImplFv(static_cast<unsigned char*>(object) + 0xC, -1);
        if (deleting > 0) {
            operator delete(object);
        }
    }
    return object;
}
}

