// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_POKELIZARDON_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/poke/ft_poke_lizardon.h>
#include <ft/poke/ft_poke_lizardon_extend_param_accesser.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/poke/ft_poke_lizardon_transactor.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>

#include <so/glow/so_glow_module_simple.h>

#define FT_BC ftPokeLizardonBuildConfig
#include <ft/builder/ft_builder_noinline.h>

ftPokeLizardonExtendParamAccesser g_ftPokeLizardonExtendParamAccesser;

ftClassInfoImpl<Fighter_PokeLizardon, ftPokeLizardon> g_ftClassInfoPokeLizardon;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess lbl_27_bss_82D4;
extern soStatusUniqProcess lbl_116_bss_16C;
}

// HYPOTHESIS: the damage module of this fighter is the actor module; the constructor sets two (kind, value) pairs in it (the
// field names are unknown).
class ftPokeLizardonDamageActorView : public soDamageModule {
public:
    u8 unk[0xAC - sizeof(soDamageModule)];
    int unkAC;
    float unkB0;
    int unkB4;
    float unkB8;
};

ftPokeLizardon::ftPokeLizardon(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPokeLizardonBuildConfig>(entryId,
                                         Fighter_PokeLizardon,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_PokeLizardon)),
    m_stamina(m_data->extendParam[0], m_moduleAccesser),
    m_eventManage(entryId, m_moduleAccesser, &m_stamina),
    m_unk17FD8(false) {
    soStatusUniqProcess* processes[7] = {0};
    processes[0] = &lbl_27_bss_82D4;
    processes[1] = &lbl_116_bss_16C;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 7);

    ftPokeLizardonDamageActorView& damage = dynamic_cast<ftPokeLizardonDamageActorView&>(m_moduleAccesser->getDamageModule());
    // The extend parameter block pointer is read again for each pair: the stores may alias it.
    float scaleA = ((float*)m_data->extendParam[0])[7];
    damage.unkAC = 0x12;
    damage.unkB0 = scaleA;
    float scaleB = ((float*)m_data->extendParam[0])[8];
    damage.unkB4 = 0x11;
    damage.unkB8 = scaleB;
}

// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
ftPokeLizardonTransactor* ftPokeLizardonTransactor::getInstance() {
    static ftPokeLizardonTransactor instance;
    return &instance;
}
#pragma pool_data reset

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftPokeLizardonArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPokeLizardonArticleKind() {
        kind = 0;
        subKind = Fighter_PokeLizardon;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_148198(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER(, wnPokeLizardonBreath, wnPokeLizardonBreathData, 0, ftPokeLizardonArticleKind, fn_27_148198)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnPokeLizardonRock, const wnPokeLizardonRockData, 1, ftPokeLizardonArticleKind, getWeaponData<wnPokeLizardonRockData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnPokeLizardonRockStone, const wnPokeLizardonRockStoneData, 2, ftPokeLizardonArticleKind, getWeaponData<wnPokeLizardonRockStoneData>)

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnPokeLizardonBreath>::~wnArticleHolder();
template wnArticleHolder<wnPokeLizardonRock>::~wnArticleHolder();
template wnArticleHolder<wnPokeLizardonRockStone>::~wnArticleHolder();
template wnArticleHolder<wnPokeLizardonBreath>::wnArticleHolder(soModuleAccesser*);
template wnArticleHolder<wnPokeLizardonRock>::wnArticleHolder(soModuleAccesser*);
template wnArticleHolder<wnPokeLizardonRockStone>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftPokeLizardonArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftPokeLizardonArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftPokeLizardonArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftPokeLizardonArticleMediator::~ftPokeLizardonArticleMediator() { }
#pragma dont_inline off

s32 ftPokeLizardonArticleMediator::getMediateNum() { return 3; }
void ftPokeLizardonArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Breath, 1 Rock, 2 RockStone (the rest are unused).

#define FT_POKELIZARDON_POOL_BREATH_BASE static_cast<wnArticlePool<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool>&>(m_pools)
#define FT_POKELIZARDON_POOL_BREATH FT_POKELIZARDON_POOL_BREATH_BASE.getSub()
#define FT_POKELIZARDON_POOL_ROCK_BASE static_cast<wnArticlePool<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool>&>(m_pools)
#define FT_POKELIZARDON_POOL_ROCK FT_POKELIZARDON_POOL_ROCK_BASE.getSub()
#define FT_POKELIZARDON_POOL_ROCKSTONE_BASE static_cast<wnArticlePool<wnPokeLizardonRockStone, 4, soInstancePoolRoot>&>(m_pools)
#define FT_POKELIZARDON_POOL_ROCKSTONE FT_POKELIZARDON_POOL_ROCKSTONE_BASE.getSub()

#define FT_POKELIZARDON_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

void ftPokeLizardonArticleMediator::deactivate() {
    for (s32 i = 0; i < 5; ++i) {
        wnPokeLizardonBreath* weapon = FT_POKELIZARDON_POOL_BREATH.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 2; ++i) {
        wnPokeLizardonRock* weapon = FT_POKELIZARDON_POOL_ROCK.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        wnPokeLizardonRockStone* weapon = FT_POKELIZARDON_POOL_ROCKSTONE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftPokeLizardonArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftPokeLizardonActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftPokeLizardonArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool>, ftPokeLizardonActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool>, ftPokeLizardonActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnPokeLizardonRockStone, 4, soInstancePoolRoot>, ftPokeLizardonActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftPokeLizardonArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnPokeLizardonRockStone, 4, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftPokeLizardonArticleActivator;
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonBreath> {
    static bool activate(wnPokeLizardonBreath* weapon, soModuleAccesser* acc) { return ftPokeLizardonTransactor::getInstance()->activeArticle1(weapon, acc); }
};
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonRock> {
    static bool activate(wnPokeLizardonRock* weapon, soModuleAccesser* acc) { return ftPokeLizardon::activeArticle(weapon, acc); }
};
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonRockStone> {
    static bool activate(wnPokeLizardonRockStone* weapon, soModuleAccesser* acc) { return wnPokeLizardonRock::activeArticle(weapon, acc); }
};

soArticle* ftPokeLizardonArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonBreath> >(static_cast<wnArticlePool<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonRock> >(static_cast<wnArticlePool<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonRockStone> >(static_cast<wnArticlePool<wnPokeLizardonRockStone, 4, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <int S, int L>
inline bool ftPokeLizardonShootSlot1(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    wnPokeLizardonRock& rock = dynamic_cast<wnPokeLizardonRock&>(*article);
    rock.shoot(acc->getWorkManageModule().isFlag(0x22000013));
    return false;
}

bool ftPokeLizardonArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnPokeLizardonBreath>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPokeLizardonShootSlot1(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnPokeLizardonRockStone>(article, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(true)
    default: return false;
    }
}


// HYPOTHESIS: parameter types of the sora_melee Lizardon transactor helpers (unnamed there; the trailing names are the module map's).
extern "C" {
void fn_27_368D00(ftPokeLizardonTransactor* transactor, soModuleAccesser* moduleAccesser);            // ftPokeLizardonTransactor::initTransact
void fn_27_368DAC(ftPokeLizardonTransactor* transactor, soModuleAccesser* moduleAccesser);            // ftPokeLizardonTransactor::processUpdateTransact
}

// HYPOTHESIS: the motion data of the motion change; bit 3 of its second byte asks for the wing partial animations.
struct ftPokeLizardonMotionDataView {
    u8 unk0;
    u8 m_flags;
};

struct ftPokeLizardonLinkEvent : soLinkEventArgs {
    ftPokeLizardonLinkEvent(int kind) : soLinkEventArgs(kind) { }
};

void ftPokeLizardon::onActivate() {
    fn_27_368988(&m_stamina, fn_27_112BEC(getOwner()));
    m_eventManage.activate();
}

void ftPokeLizardon::onDeactivate() {
    m_eventManage.deactivate();
}

void ftPokeLizardon::onStart(int startKind) {
    soModuleAccesser* acc = m_moduleAccesser;
    fn_27_368D00(ftPokeLizardonTransactor::getInstance(), acc);
    Fighter::onStart(startKind);
    m_eventManage.notifyEventPokemonStart(m_taskId);
    if (startKind != 6 && startKind != 7) {
        fn_27_3689A4(&m_stamina);
    }
    float stamina = m_stamina.unkC;
    acc->getWorkManageModule().setFloat(stamina, 0x11000013);
    float staminaMax = m_stamina.unk14;
    acc->getWorkManageModule().setFloat(staminaMax, 0x11000014);
    if (!getOwner()->getSpycloak()) {
        acc->getEffectModule().reqFollow(static_cast<EfID>(0x1e0001), 0x14, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, true, 0x10, 0, -1);
    }
}

void ftPokeLizardon::change(void* work, int kind) {
    soModuleAccesser* acc = m_moduleAccesser;
    ftPokemonChangeWork* changeWork = static_cast<ftPokemonChangeWork*>(work);
    acc->getPostureModule().init(&changeWork->m_pos, changeWork->m_lr);
    acc->getDamageModule().initDamage(changeWork->m_damage);
    onStart(kind);
    fn_27_37794C(m_moduleAccesser, kind, 0x118);
    if (kind == 6) {
        Fighter::changeSucceedCore(work, -1);
    }
}

void ftPokeLizardon::processUpdate() {
    Fighter::processUpdate();
    fn_27_368DAC(ftPokeLizardonTransactor::getInstance(), m_moduleAccesser);
    if (soSlow::getInstance()->isEstimate() == true) {
        fn_27_368B30(&m_stamina);
    }
}

void ftPokeLizardon::notifyEventSetRumble(int kind, bool unk2) {
    m_moduleAccesser->getControllerModule().setRumble(kind, 0, unk2, -1);
}

void ftPokeLizardon::notifyEventStopRumble(int kind) {
    m_moduleAccesser->getControllerModule().stopRumbleKind(kind, -1);
}

void ftPokeLizardon::onDeadEnd() {
    fn_27_368AE8(&m_stamina);
    Fighter::onDeadEnd();
}

void ftPokeLizardon::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
    case 0x2d: case 0x30: case 0x33:
    case 0x112: case 0x113: case 0x114:
        fn_27_368AAC(&m_stamina);
        break;
    case 0x117:
        m_eventManage.notifyEventPokemonCollect();
        break;
    }
    fn_27_376A80(&m_eventManage, statusKind, prevStatusKind, statusData);
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void ftPokeLizardon::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x455:
        fn_27_377B30(moduleAccesser, eventInfo + 1);
        endFinal(true, true, false);
        break;
    case 0x456:
        if (moduleAccesser->getGenerateArticleManageModule().getActiveNum(1) < 2) {
            moduleAccesser->getWorkManageModule().offFlag(0x22000013);
            moduleAccesser->getGenerateArticleManageModule().shoot(1, 0, true);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

bool ftPokeLizardon::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 0x22:
        m_eventManage.notifyEventPokemonChangeCancel();
        return true;
    case 0x2c:
        if (moduleAccesser->getGenerateArticleManageModule().isExist(1)) {
            int taskId = moduleAccesser->getWorkManageModule().getInt(0x10000041);
            ftPokeLizardonLinkEvent event(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(-1, taskId, event);
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

bool ftPokeLizardon::isObserv(char kind) {
    return kind == 12 || kind == 101;
}

void ftPokeLizardon::notifyEventChangeMotion(int motionKind, int unk2, void* motionData, soModuleAccesser* moduleAccesser) {
    if (static_cast<ftPokeLizardonMotionDataView*>(motionData)->m_flags & 0x8) {
        if (!m_unk17FD8) {
            m_unk17FD8 = true;
            moduleAccesser->getMotionModule().addPartialAnimChr(1, 0x1db, 0x10, false, 0.0f, 1.0f, false);
            moduleAccesser->getMotionModule().addPartialAnimChr(2, 0x1dc, 0x2c, false, 0.0f, 1.0f, false);
        }
    } else if (m_unk17FD8 == true) {
        m_unk17FD8 = false;
        moduleAccesser->getMotionModule().removePartialAnimChr(1);
        moduleAccesser->getMotionModule().removePartialAnimChr(2);
    }
}

void ftPokeLizardon::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    fn_27_377094(&m_eventManage);
    Fighter::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
}

// HYPOTHESIS: the float at Fighter +0x114 (inside the unnamed block of the shared header) is nonzero after a hit.
bool ftPokeLizardon::notifyEventCollisionAttackCheck(u32 flags) {
    if (0.0f != *reinterpret_cast<float*>(&_272[4])) {
        fn_27_3772A8(&m_eventManage);
    }
    return Fighter::notifyEventCollisionAttackCheck(flags);
}

void ftPokeLizardon::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    if (unk2 == true) {
        fn_27_3774AC(&m_eventManage);
    }
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
}

bool ftPokeLizardon::notifyEventPokemonRequestChange(Vec3f* pos, float* lr) {
    return fn_27_3776C8(&m_eventManage, pos, lr);
}

void ftPokeLizardon::notifyEventPokemonTrainerUpdate() {
    m_eventManage.notifyEventPokemonTrainerUpdate();
}

#pragma dont_inline on
ftPokeLizardon::~ftPokeLizardon() { }
#pragma dont_inline off


// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

u8 fn_116_7384(u8* p) { return *(u8*)(p + 0x4); }
void fn_116_929C() {}
void fn_116_9718() {}
void fn_116_9A98() {}
void fn_116_9DA4() {}
void fn_116_9EC4() {}
int fn_116_A148(u8* p) { return *(int*)(p + 0x28); }
int fn_116_A150() { return 0x0; }
void fn_116_A274() {}
void fn_116_A408() {}
u8 fn_116_A40C(u8* p) { return *(u8*)(p + 0x44); }
void fn_116_A414() {}
void fn_116_A454() {}
void fn_116_A458() {}
void fn_116_A510() {}
void fn_116_A514() {}
void fn_116_A518() {}
void fn_116_A51C() {}
void fn_116_A520() {}
void fn_116_A524() {}
void fn_116_A528() {}
void fn_116_A52C() {}
void fn_116_A530() {}
void fn_116_A534() {}
void fn_116_A538() {}
void fn_116_A53C() {}
void fn_116_A540() {}
void fn_116_A56C() {}
void fn_116_A570() {}
void fn_116_A574() {}
void fn_116_A578() {}
void fn_116_A57C() {}
int fn_116_A580(u8* p) { return *(int*)(p + 0x110); }
int fn_116_A598() { return 0x0; }
void fn_116_A5A0() {}
void fn_116_A5A4() {}
void fn_116_A5A8() {}
int fn_116_A5AC() { return 0x0; }
void fn_116_A5B4() {}
void fn_116_A5B8() {}
void fn_116_A5BC() {}
void fn_116_A5C8() {}
void fn_116_A5CC() {}
void fn_116_A5D0() {}
int fn_116_A5D4() { return 0x0; }
void fn_116_A5DC() {}
int fn_116_A5E0() { return 0x0; }
void fn_116_A5E8() {}
void fn_116_A5EC() {}
int fn_116_A760(u8* p) { return *(int*)(p + 0x20); }
int fn_116_A83C(u8* p) { return *(int*)(p + 0x18); }
int fn_116_A8D4(u8* p) { return *(int*)(p + 0x10); }
int fn_116_BC58() { return 0x3; }
void fn_116_CB00() {}
void fn_116_D290() {}
int fn_116_D33C() { return 0x0; }
void fn_116_D378() {}
int fn_116_D424() { return 0x0; }
void fn_116_D460() {}
int fn_116_D50C() { return 0x0; }
void fn_116_D548() {}
int fn_116_D5F4() { return 0x0; }
void fn_116_D630() {}
int fn_116_D6DC() { return 0x0; }
void fn_116_D718() {}
int fn_116_D7C4() { return 0x0; }
void fn_116_D800() {}
int fn_116_D8AC() { return 0x0; }
void fn_116_D8E8() {}
int fn_116_D994() { return 0x0; }

}

// Deleting-destructor wrappers and trivial delete helpers of this translation unit.
extern "C" {

void* fn_116_3320(void* p, s16 flags);
void* fn_116_3468(void* p, s16 flags);
void* fn_116_4F18(void* p, s16 flags);
void* fn_116_4648(void* p, s16 flags);
void* fn_116_32C4(void* p, s16 flags);
void* fn_116_3254(void* p, s16 flags);
void* fn_116_53D8(void* p, s16 flags);
void* fn_116_4150(void* p, s16 flags);
void* fn_116_4CE8(void* p, s16 flags);
void* fn_116_45E8(void* p, s16 flags);
void* fn_116_4E4C(void* p, s16 flags);
void* fn_116_4EB8(void* p, s16 flags);
void* fn_116_3408(void* p, s16 flags);

void* fn_27_63EBC(void* p, s16 flags);
void* fn_27_5C674(void* p, s16 flags);
void* fn_27_6880C(void* p, s16 flags);
void* fn_27_1988E4(void* p, s16 flags);
void __dt__15soKineticEnergyFv(void* p, s16 flags);
void __dt__16soStopModuleImplFv(void* p, s16 flags);

// Plain delete helpers: delete the object when the flag is positive.
#pragma dont_inline on
void* fn_116_1E04(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_3C04(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_3E10(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_42CC(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_4CE8(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_53D8(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_5418(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_5458(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_116_4150(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }

#pragma dont_inline reset

// Destructor wrappers: destroy the subobject(s), then delete when the flag is positive.
void* fn_116_3254(void* p, s16 flags) {
    if (p != 0) {
        fn_116_32C4((u8*)p + 0x8, -1);
        fn_116_53D8(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_31F8(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3254(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_32C4(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3320(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3408(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3468((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_44AC(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3408((u8*)p + 0x8, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4D28(void* p, s16 flags) {
    if (p != 0) {
        fn_116_45E8((u8*)p + 0x8, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4DEC(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4E4C((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_5378(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4EB8((u8*)p + 0x8, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_6B20(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4150(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_394C(void* p, s16 flags) {
    if (p != 0) {
        static_cast<soGlowModuleSimple*>(p)->soGlowModuleSimple::~soGlowModuleSimple();
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_39A8(void* p, s16 flags) {
    if (p != 0) {
        fn_27_63EBC(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3A04(void* p, s16 flags) {
    if (p != 0) {
        fn_27_5C674(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3F84(void* p, s16 flags) {
    if (p != 0) {
        fn_27_6880C((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_6DB0(void* p, s16 flags) {
    if (p != 0) {
        fn_27_1988E4(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_37E8(void* p, s16 flags) {
    if (p != 0) {
        __dt__15soKineticEnergyFv(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_C120(void* p, s16 flags) {
    if (p != 0) {
        __dt__15soKineticEnergyFv(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3FE4(void* p, s16 flags) {
    if (p != 0) {
        __dt__16soStopModuleImplFv(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}

}

// Virtual-base thunks: subtract the subobject offset from this and tail-call the Fighter member.
extern "C" {

void* fn_116_B938(void* p, int flags);
void* fn_116_DB98(void* p, s16 flags) { return fn_116_53D8((u8*)p - 0x4, flags); }
void* fn_116_DBA0(void* p, int flags) { return fn_116_B938((u8*)p - 0x4, flags); }
void* fn_116_DBA8(void* p, s16 flags) { return fn_116_3254((u8*)p - 0x4, flags); }

bool fn_116_DBB8(u8* p, acAnimCmd* a, soModuleAccesser* m, int u) { return ((Fighter*)((u8*)p - 0x48))->Fighter::notifyEventAnimCmd(a, m, u); }
// Non-inline Fighter::isObserv symbol (the header body is inline, so the member call cannot be used here)
extern "C" bool isObserv__7FighterFc(void* self, int c);
bool fn_116_DBC0(u8* p, int c) { return isObserv__7FighterFc((u8*)p - 0x48, c); }
void fn_116_DBC8(u8* p, soLinkEventArgs* e, soModuleAccesser* m, StageObject* o, int u) { ((Fighter*)((u8*)p - 0x54))->Fighter::notifyEventLink(e, m, o, u); }
void fn_116_DBD0(u8* p, int a, int b, soStatusData* s, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0x64))->Fighter::notifyEventChangeStatus(a, b, s, m); }
bool fn_116_DBD8(u8* p, u32 f) { return ((Fighter*)((u8*)p - 0x7C))->Fighter::notifyEventCollisionAttackCheck(f); }
void fn_116_DBE0(u8* p, float pw, soCollisionLog* l, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0x7C))->Fighter::notifyEventCollisionAttack(pw, l, m); }
void fn_116_DBE8(u8* p, soDamage* d, bool b, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0xE8))->Fighter::notifyEventOnDamage(d, b, m); }
void fn_116_DC18(u8* p, SituationKind k, SituationKind pk, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0x70))->Fighter::notifyEventChangeSituation(k, pk, m); }
void fn_116_DC30(u8* p, int i, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0x88))->Fighter::notifyEventChangeCollisionHit(i, m); }
bool fn_116_DC38(u8* p) { return ((Fighter*)((u8*)p - 0x94))->Fighter::notifyEventCollisionShieldCheck(); }
void fn_116_DC40(u8* p, soCollisionSearchModule* s, soCollisionLog* l, u32 g, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0x94))->Fighter::notifyEventCollisionShieldSearch(s, l, g, m); }
bool fn_116_DC50(u8* p) { return ((Fighter*)((u8*)p - 0xA0))->Fighter::notifyEventCollisionReflectorCheck(); }
void fn_116_DC58(u8* p, soCollisionSearchModule* s, soCollisionLog* l, u32 g, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0xA0))->Fighter::notifyEventCollisionReflectorSearch(s, l, g, m); }
bool fn_116_DC68(u8* p) { return ((Fighter*)((u8*)p - 0xAC))->Fighter::notifyEventCollisionAbsorberCheck(); }
bool fn_116_DC78(u8* p) { return ((Fighter*)((u8*)p - 0xB8))->Fighter::notifyEventCollisionSearchCheck(); }
void fn_116_DC80(u8* p, soCollisionLog* l, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0xB8))->Fighter::notifyEventCollisionSearch(l, m); }
bool fn_116_DC88(u8* p, soModuleAccesser* m, int t, int a, int b) { return ((Fighter*)((u8*)p - 0xC4))->Fighter::notifyEventCaptureStatus(m, t, a, b); }
void fn_116_DC90(u8* p, BaseItem* item, int a, bool b, u8 c) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyVisibilityItem(item, a, b, c); }
void fn_116_DC98(u8* p, BaseItem* item, u32 i, bool b) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyEjectAttachItem(item, i, b); }
void fn_116_DCA0(u8* p, BaseItem* item, u32 i, bool b) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyEjectItem(item, i, b); }
void fn_116_DCA8(u8* p, BaseItem* item) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyShootBulletItem(item); }
void fn_116_DCB0(u8* p, BaseItem* item) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyDropItem(item); }
void fn_116_DCB8(u8* p, BaseItem* item, u32 n, int* ip) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyThrowItem(item, n, ip); }
void fn_116_DCC0(u8* p, BaseItem* item, u32 n, int* ip) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyUseItem(item, n, ip); }
void fn_116_DCC8(u8* p, BaseItem* item, u32 n, u32 an, bool a, bool b) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyAttachItem(item, n, an, a, b); }
void fn_116_DCD0(u8* p, itParam::SizeKind k, BaseItem* item, u32 n, u32 i, bool b) { ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyHaveItem(k, item, n, i, b); }
bool fn_116_DCD8(u8* p, BaseItem* item, bool* b) { return ((Fighter*)((u8*)p - 0xD0))->Fighter::notifyHaveItemPreCheck(item, b); }
void fn_116_DCE8(u8* p, soDamage* d, soModuleAccesser* m) { ((Fighter*)((u8*)p - 0xE8))->Fighter::notifyEventAddDamage(d, m); }

}

// Destructor chains of the soInstancePool / soArticleMediator subobjects: each step destroys one subobject, then deletes when the flag is positive.
extern "C" {

void* fn_116_4F18(void* p, s16 flags);
void* fn_116_4648(void* p, s16 flags);
void* fn_116_4E4C(void* p, s16 flags);
void* fn_116_457C(void* p, s16 flags);
void* fn_116_4D88(void* p, s16 flags);
void* fn_116_3408(void* p, s16 flags);
void* fn_116_4368(void* p, s16 flags);
void* fn_116_43D4(void* p, s16 flags);
void* fn_116_4440(void* p, s16 flags);
void* fn_116_44AC(void* p, s16 flags);
void* fn_116_45E8(void* p, s16 flags);
void* fn_116_4D28(void* p, s16 flags);
void* fn_116_4EB8(void* p, s16 flags);
void* fn_116_52A0(void* p, s16 flags);
void* fn_116_530C(void* p, s16 flags);
void* fn_116_5378(void* p, s16 flags);
void* fn_116_339C(void* p, s16 flags);
void* fn_116_450C(void* p, s16 flags);
void* fn_116_38F0(void* p, s16 flags);
void __dt__20soAnimCmdInterpreterFv(void* p, s16 flags);
void __dt__20soResourceModuleImplFv(void* p, s16 flags);
void* fn_116_4CE8(void* p, s16 flags);

void* fn_116_4EB8(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4F18((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_45E8(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4648((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4D88(void* p, s16 flags) {
    if (p != 0) {
        if (p != 0) {
            fn_116_4E4C((u8*)p + 0x4, -1);
        }
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_450C(void* p, s16 flags) {
    if (p != 0) {
        fn_116_457C((u8*)p + 0x5B98, -1);
        fn_116_4D88(p, 0);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_339C(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3408((u8*)p + 0x5958, -1);
        fn_116_4368((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4368(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3408((u8*)p + 0x4304, -1);
        fn_116_43D4((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_43D4(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3408((u8*)p + 0x2CB0, -1);
        fn_116_4440((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4440(void* p, s16 flags) {
    if (p != 0) {
        fn_116_3408((u8*)p + 0x165C, -1);
        fn_116_44AC((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_457C(void* p, s16 flags) {
    if (p != 0) {
        fn_116_45E8((u8*)p + 0x18FC, -1);
        fn_116_4D28((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4E4C(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4EB8((u8*)p + 0x44B4, -1);
        fn_116_52A0((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_52A0(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4EB8((u8*)p + 0x2DD0, -1);
        fn_116_530C((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_530C(void* p, s16 flags) {
    if (p != 0) {
        fn_116_4EB8((u8*)p + 0x16EC, -1);
        fn_116_5378((u8*)p + 0x4, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3320(void* p, s16 flags) {
    if (p != 0) {
        fn_116_339C((u8*)p + 0x8D84, -1);
        if (p != 0) {
            fn_116_450C(p, 0);
        }
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_3884(void* p, s16 flags) {
    if (p != 0) {
        fn_116_38F0((u8*)p + 0x50, -1);
        __dt__20soAnimCmdInterpreterFv(p, -1);
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}
void* fn_116_4C70(void* p, s16 flags) {
    if (p != 0) {
        __dt__20soResourceModuleImplFv((u8*)p + 0x18, -1);
        if (p != 0) {
            fn_116_4CE8(p, 0);
        }
        if (flags > 0) { ::operator delete(p); }
    }
    return p;
}

// Remaining tail-call thunks into module-27 functions and a plain setter.
void fn_116_BC60(u8* p, u8 v) { *(u8*)(p + 0xFD34) = v; }

}

// soInstancePoolSub getInstanceAt: select the pooled subobject by index.
extern "C" {
void* fn_116_BD30(u8* p, int i) {
    if (i == 1) { return p + 0x1900; }
    if (i == 0) { return p + 0x10; }
    return 0;
}
void* fn_116_BCE8(u8* p, int i) {
    if (i == 3) { return p + 0x44B8; }
    if (i == 2) { return p + 0x2DD8; }
    if (i == 1) { return p + 0x16F8; }
    if (i == 0) { return p + 0x18; }
    return 0;
}
void* fn_116_BD58(u8* p, int i) {
    if (i == 4) { return p + 0x595C; }
    if (i == 3) { return p + 0x430C; }
    if (i == 2) { return p + 0x2CBC; }
    if (i == 1) { return p + 0x166C; }
    if (i == 0) { return p + 0x1C; }
    return 0;
}
extern int g_soValueVariation;
int fn_116_AC5C() { return g_soValueVariation; }
}

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
void fn_116_DC48(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_116_DC60(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_116_DC70(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xAC))->Fighter::notifyEventCollisionAbsorber(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_116_DCF8(u8* self, float unk1, int unk2) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventPikminFinalAttack(unk1, unk2); }
void fn_116_DD20(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventChangeAdvUnit(); }
void fn_116_DD28(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventBeat(); }
void fn_116_DD30(u8* self, float unk1) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventSetDamage(unk1); }
void fn_116_DD38(u8* self, float unk1, float unk2, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x100))->Fighter::notifyEventTurn(unk1, unk2, moduleAccesser); }
} // extern "C"

#include <wn/weapon.h>
#include <ft/fighter.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
// TODO: clean up, give variables real names
namespace jj_98D8 {
struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(int, int, int, int);
};

extern "C" void fn_116_98D8(void* self, int a, int b)
{
    char* p = (char*)self;
    p = *(char**)(p + 0x60);
    p = *(char**)(p + 0xd8);
    Obj* o = *(Obj**)(p + 0x5c);
    o->v55(a, 0, b, -1);
}
}

// TODO: clean up, give variables real names
namespace jj_9F2C {
extern "C" {
extern const float lbl_116_rodata_8;
void fn_27_3772A8(void*);
void notifyEventCollisionAttackCheck__7FighterFUl(void*, unsigned int);

void fn_116_9F2C(void* self, unsigned int flags) {
    if (lbl_116_rodata_8 != *reinterpret_cast<float*>(
            static_cast<unsigned char*>(self) + 0x114)) {
        fn_27_3772A8(static_cast<unsigned char*>(self) + 0x17FBC);
    }
    notifyEventCollisionAttackCheck__7FighterFUl(self, flags);
}
}
}

// TODO: clean up, give variables real names
namespace jj_9FF0 {


struct Local {
    float x, y, z;
    Local(const Local&);
};

class Object_vptr_0 {
public:
    virtual void isNull__10soNullableCFv();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual Local slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual float slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
};

extern "C" {
extern const char __RTTI__7Fighter[], __RTTI__11StageObject[];
void* __dynamic_cast(void*, long, const void*, const void*, short);
int getTeam__7ftOwnerFv(ftOwner*);
void activate__18wnPokeLizardonRockFUlUliRC5Vec3fff(Weapon*, unsigned, unsigned, int, const Local*, float, float);
}

extern "C" int activeArticle__14ftPokeLizardonFP18wnPokeLizardonRockP16soModuleAccesser(Weapon* self, soModuleAccesser* accesser) {
    Object_vptr_0* node;
    soResourceModule* resource;
    int taskId;
    StageObject* obj;
    const soModuleEnumeration* modules = accesser->m_enumerationStart;
    node = reinterpret_cast<Object_vptr_0*>(modules->m_postureModule);
    obj = accesser->m_stageObject;
    resource = modules->m_resourceModule;
    taskId = obj->m_taskId;
    float vf;
    float cf;
    cf = soValueAccesser::getConstantFloat(accesser, 0xFB1, 0);
    vf = node->slot9();
    Local local = node->slot4();
    Fighter* fighter = static_cast<Fighter*>(__dynamic_cast(obj, 0x3C, __RTTI__7Fighter, __RTTI__11StageObject, 1));
    node = reinterpret_cast<Object_vptr_0*>(getTeam__7ftOwnerFv(fighter->getOwner()));
    int iv = resource->getResourceIdAccesser()->getEtcResId();
    activate__18wnPokeLizardonRockFUlUliRC5Vec3fff(self, taskId, iv, reinterpret_cast<int>(node), &local, vf, cf);
    int value = self->getTaskId();
    accesser->m_enumerationStart->m_workManageModule->setInt(value, 0x10000041);
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_DD08 {
extern "C" void fn_116_98D8(void*);

extern "C" void fn_116_DD08(void* self) {
    fn_116_98D8(reinterpret_cast<u8*>(self) - 0xf4);
}
}


// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
template soArrayVector<s32, 8>::~soArrayVector();
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }
