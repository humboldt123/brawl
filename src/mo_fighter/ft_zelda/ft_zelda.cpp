// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define FT_ZELDA_ARTICLES_FULL
#define FT_FIGHTER_ANIMCMD_LONG // MATCH-ONLY: one ftZelda::notifyEventAnimCmd serves the stage object slot and the soAnimCmdEventObserver one (thunk at -0x48), as in ft_marth.cpp
#define WN_WEAPON_ANIMCMD_LONG // with it the weapons keep the stage object slot (no extra slot before deactivateArticle)
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // the so-level builder takes soModuleAccesserBuildData (ft/builder/ft_module_accesser_builder.h)
#define FT_STATUS_WN_SINGLETON_NULL_ARRAY // the articles' status holders use the singleton null array (map names)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the article teardowns expand the null mediator teardown (as in ft_link.cpp)
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_ZELDA_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: the module's copy of soKineticEnergyNormal::getRotation writes three float zeros
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_manager.h>
#include <ft/ft_reflector_group.h>
#include <so/so_module_hyp.h>
#include <ft/ft_class_info_impl.h>
#include <ft/zelda/ft_zelda.h>
#include <ft/zelda/ft_zelda_extend_param_accesser.h>
#include <so/article/so_article_mediator.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftZeldaBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <ft/ft_change_succeed_work.h>
#include <so/collision/so_collision_log.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_link.cpp and ft_pit.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }
// The disguise command vector uses sora_melee's shared teardown (same form as ft_link.cpp).
template <> soArrayVector<ftAnimCmdConvPtr, 284>::~soArrayVector();

// The status process instances (each defined in its own status unit; Neutral Special's is in sora_melee).
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi2;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi3;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessFinal;

ftZeldaExtendParamAccesser g_ftZeldaExtendParamAccesser;

ftClassInfoImpl<Fighter_Zelda, ftZelda> g_ftClassInfoZelda;

ftZelda::ftZelda(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftZeldaBuildConfig>(entryId,
                                         Fighter_Zelda,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Zelda)),
    unk18674(0),
    unk18675(0) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[10] = {0};
    processes[0] = &g_ftZeldaStatusUniqProcessSpecialN;
    processes[1] = &g_ftZeldaStatusUniqProcessSpecialS;
    processes[2] = &g_ftZeldaStatusUniqProcessSpecialHi;
    processes[3] = &g_ftZeldaStatusUniqProcessSpecialLw;
    processes[4] = &g_ftZeldaStatusUniqProcessFinal;
    processes[7] = &g_ftZeldaStatusUniqProcessSpecialHi2;
    processes[8] = &g_ftZeldaStatusUniqProcessSpecialHi3;
    processes[9] = &g_ftZeldaStatusUniqProcessSpecialLw;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 10);
    // The reflector (Nayru's Love): build the reflector group from the common data record (+0x90) and install it as group 2.
    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x90);
    u8 shape[0x20];
    ftReflectorGroupDraft group;
    FT_REFLECTOR_GROUP_CLEAR(group);
    ftUtil::convertReflectorData(reflectorRecord, shape, &group);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&group), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    getPhysicsModule(m_moduleAccesser).unk6C(0x4B);
}

// HYPOTHESIS: the record at +0x80 of the common data holds the offsets (in the facing direction and up) of the fireball from
// the node of the head.
struct ftZeldaDeinOffset {
    u8 unk0[0xC];
    float m_x;
    float m_y;
};

// Din's Fire starts at the head node of the fighter, moved by the offset of the data record.
bool ftZelda::activeArticle(wnZeldaDein* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    const char* name = "HeadN";
    soModelModule& model = acc->getModelModule();
    Vec3f pos = model.getNodeGlobalPosition(model.getNodeId(name), false);
    const ftZeldaDeinOffset* offset = *reinterpret_cast<const ftZeldaDeinOffset* const*>(reinterpret_cast<const u8*>(g_ftCommonDataAccesser.getData(Fighter_Zelda)) + 0x80);
    pos.m_x += offset->m_x * acc->getPostureModule().getLr();
    pos.m_y += offset->m_y;
    pos.m_z = 0.0f;
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), acc->getPostureModule().getLr(), &pos);
    return true;
}

// The light bow of the Final Smash starts at the stage object of the fighter with its team.
bool ftZelda::activeArticle1(wnZeldaLightingBow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x45);
    return true;
}

// The light arrow of the Final Smash starts the same way.
bool ftZelda::activeArticle2(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x63);
    return true;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftZeldaArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftZeldaArticleKind() {
        kind = 0;
        subKind = Fighter_Zelda;
    }
};


// The light bow and arrow teardowns expand their parameter accessers' empty destructors (as in sora_melee's
// wn_zelda_lighting_bow.cpp).
inline wnZeldaLightingBowParamAccesser::~wnZeldaLightingBowParamAccesser() { }
// Din's Fire's teardown expands the controller link's empty destructor (same form as ft_mario.cpp).
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline wnZeldaLightingBowArrowParamAccesser::~wnZeldaLightingBowArrowParamAccesser() { }

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnZeldaDein, const wnZeldaDeinData, 0, ftZeldaArticleKind, getWeaponData<wnZeldaDeinData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnZeldaDeinS, const wnZeldaDeinSData, 1, ftZeldaArticleKind, getWeaponData<wnZeldaDeinSData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBow, const wnZeldaLightingBowData, 2, ftZeldaArticleKind, getWeaponData<wnZeldaLightingBowData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBowArrow, const wnZeldaLightingBowArrowData, 3, ftZeldaArticleKind, getWeaponData<wnZeldaLightingBowArrowData>)

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnZeldaDein>::~wnArticleHolder();
template wnArticleHolder<wnZeldaDeinS>::~wnArticleHolder();
template wnArticleHolder<wnZeldaLightingBow>::~wnArticleHolder();
template wnArticleHolder<wnZeldaLightingBowArrow>::~wnArticleHolder();
template wnArticleHolder<wnZeldaDein>::wnArticleHolder(soModuleAccesser*);
template wnArticleHolder<wnZeldaDeinS>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftZeldaArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftZeldaArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftZeldaArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftZeldaArticleMediator::~ftZeldaArticleMediator() { }
#pragma dont_inline off
inline wnZeldaLightingBow::~wnZeldaLightingBow() { }
inline wnZeldaLightingBowArrow::~wnZeldaLightingBowArrow() { }

s32 ftZeldaArticleMediator::getMediateNum() { return 4; }
void ftZeldaArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Dein, 1 DeinS, 2 LightingBow, 3 LightingBowArrow (the rest are unused).

#define FT_ZELDA_POOL_DEIN_BASE static_cast<wnArticlePool<wnZeldaDein, 3, ftZeldaDeinSPool>&>(m_pools)
#define FT_ZELDA_POOL_DEIN FT_ZELDA_POOL_DEIN_BASE.getSub()
#define FT_ZELDA_POOL_DEINS_BASE static_cast<wnArticlePool<wnZeldaDeinS, 3, ftZeldaLightingBowPool>&>(m_pools)
#define FT_ZELDA_POOL_DEINS FT_ZELDA_POOL_DEINS_BASE.getSub()
#define FT_ZELDA_POOL_LIGHTINGBOW_BASE static_cast<wnArticlePool<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool>&>(m_pools)
#define FT_ZELDA_POOL_LIGHTINGBOW FT_ZELDA_POOL_LIGHTINGBOW_BASE.getSub()
#define FT_ZELDA_POOL_LIGHTINGBOWARROW_BASE static_cast<wnArticlePool<wnZeldaLightingBowArrow, 1, soInstancePoolRoot>&>(m_pools)
#define FT_ZELDA_POOL_LIGHTINGBOWARROW FT_ZELDA_POOL_LIGHTINGBOWARROW_BASE.getSub()

#define FT_ZELDA_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

void ftZeldaArticleMediator::deactivate() {
    for (s32 i = 0; i < 3; ++i) {
        wnZeldaDein* weapon = FT_ZELDA_POOL_DEIN.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 3; ++i) {
        wnZeldaDeinS* weapon = FT_ZELDA_POOL_DEINS.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnZeldaLightingBow* weapon = FT_ZELDA_POOL_LIGHTINGBOW.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnZeldaLightingBowArrow* weapon = FT_ZELDA_POOL_LIGHTINGBOWARROW.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftZeldaArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftZeldaActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftZeldaArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnZeldaDein, 3, ftZeldaDeinSPool>, ftZeldaActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnZeldaDeinS, 3, ftZeldaLightingBowPool>, ftZeldaActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool>, ftZeldaActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<wnArticlePool<wnZeldaLightingBowArrow, 1, soInstancePoolRoot>, ftZeldaActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftZeldaArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnZeldaDein, 3, ftZeldaDeinSPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnZeldaDeinS, 3, ftZeldaLightingBowPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnZeldaLightingBowArrow, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftZeldaArticleActivator;
template <> struct ftZeldaArticleActivator<wnZeldaDein> {
    static bool activate(wnZeldaDein* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle(weapon, acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaDeinS> {
    static bool activate(wnZeldaDeinS* weapon, soModuleAccesser* acc) { return weapon->activeArticle(acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaLightingBow> {
    static bool activate(wnZeldaLightingBow* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle1(weapon, acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaLightingBowArrow> {
    static bool activate(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle2(weapon, acc); }
};

soArticle* ftZeldaArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaDein> >(static_cast<wnArticlePool<wnZeldaDein, 3, ftZeldaDeinSPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaDeinS> >(static_cast<wnArticlePool<wnZeldaDeinS, 3, ftZeldaLightingBowPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaLightingBow> >(static_cast<wnArticlePool<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaLightingBowArrow> >(static_cast<wnArticlePool<wnZeldaLightingBowArrow, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

bool ftZeldaArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnZeldaDein>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnZeldaDeinS>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnZeldaLightingBow>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotShoot<wnZeldaLightingBowArrow>(article, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(true)
    default: return false;
    }
}


// FIXME: Test code present only to emit the shared builder functions; delete once ftZelda is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftZeldaInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {


// Field getters.

// Sub-object pointers.

// Byte flags.

// Bit flags in the u32 array at +0x1C.

// Float array at +0x14.

// Int array at +0x0C.

// Conditional sub-object pointers selected by an index.

// Single-store and pointer-chain accessors.


// Polymorphic view used only to emit virtual calls; the slots are never defined in this unit.
struct ftZeldaFlagByte {
    u8 flag : 1;
    u8 rest : 7;
};
struct ftZeldaVirtualSlots {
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

// Calls the slot-1 virtual of the object when byte 5 bit 7 is set and byte 6 is clear.

// Tail-call virtual slot (offset 0x58) of the object.

}

// The empty parameter-accesser base destructor is out of line in the fighter RELs (FT_PARAM_ACCESSER_TYPED_DTOR); the
// article destructors in this REL call this copy.
#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
soParamAccesser::~soParamAccesser() { }
soTeam::~soTeam() { }
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off

// BYTES: the original keeps a weak copy of this empty destructor that ftZeldaArticleMediator's destructor calls; the inline
// header form (FT_ARTICLE_MEDIATOR_DTOR_INLINE) would inline it there, so it is defined out of line here.
soArticleMediator::~soArticleMediator() { }

void** ftZelda::getExtendParam() {
    return m_data->extendParam;
}

// The transformation frame count is cleared on every start.
void ftZelda::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
}

void ftZelda::processUpdate() {
    Fighter::processUpdate();
    unk18675 = 0;
    unk18674 = 0;
}

bool ftZelda::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        // HYPOTHESIS: command 5 switches to Sheik (the transformation).
        if (static_cast<u8>(g_ftManager->getFighterCount(m_entryId)) > 1) {
            int fighterNo = g_ftManager->getFighterNo(m_entryId, m_taskId);
            u8 other = (u8)fighterNo == 0 ? 1 : 0;
            g_ftManager->toChange(m_entryId, other, 1, 0);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void ftZelda::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    int count = work.getInt(0x20000000);
    if (count < 8) {
        work.setInt(collisionLog->m_taskId, 0x20000001 + count);
        work.setInt(collisionLog->_35, 0x20000009 + count);
        work.setInt(collisionLog->m_collsionIndex, 0x20000011 + count);
        ++count;
    }
    work.setInt(count, 0x20000000);
}

bool ftZelda::notifyEventCollisionSearchCheck() {
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftZelda::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk18675 = 1;
            return;
        }
        unk18674 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftZelda::notifyEventCollisionReflectorCheck() {
    if (unk18674 == 1) {
        return true;
    }
    if (unk18675 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

void ftZelda::change(void* work, int startKind) {
    onStart(startKind);
    changeSucceedCore(work, 0x11B);
}

void ftZelda::changeSucceedCore(void* work, int status) {
    Fighter::changeSucceedCore(work, status);
    m_moduleAccesser->getWorkManageModule().setInt(static_cast<ftChangeSucceedWork*>(work)->unk100[0], 0x10000040);
}

// The dummy fighter that carries the motion over during the transformation gets the fall parameters of the fourth extend
// parameter group (hurt) and a fixed set (hit); the frame count is handed over to Sheik.
void ftZelda::setupChangeSucceedWork(void* work) {
    Fighter::setupChangeSucceedWork(work);
    soModuleAccesser* acc = m_moduleAccesser;
    float* param = static_cast<float*>(m_data->extendParam[3]);
    wnDummyFighterKineticSettingData hurt;
    hurt.point[0][0] = 0.0f;
    hurt.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbd6, 0);
    hurt.point[2][0] = 0.0f;
    hurt.point[3][0] = soValueAccesser::getConstantFloat(acc, 0xbd8, 0);
    hurt.point[0][1] = -param[2];
    hurt.point[1][1] = soValueAccesser::getConstantFloat(acc, 0xbd1, 0);
    hurt.point[2][1] = param[3];
    hurt.point[3][1] = param[3];
    wnDummyFighterKineticSettingData hit;
    hit.point[0][0] = 0.0f;
    hit.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbbc, 0);
    hit.point[2][0] = 0.0f;
    hit.point[3][0] = -1.0f;
    hit.point[0][1] = 0.0f;
    hit.point[1][1] = 0.0f;
    hit.point[2][1] = 0.0f;
    hit.point[3][1] = 0.0f;
    Vec2f* speed = &acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(0xFFFF));
    soPostureModule& posture = acc->getPostureModule();
    static_cast<ftChangeSucceedWork*>(work)->activateDummyFighter(&posture.getPos(), posture.getScale(), posture.getLr(), speed, &hit.point[0][0], &hurt.point[0][0], 0xe0013);
    static_cast<ftChangeSucceedWork*>(work)->unk100[0] = acc->getWorkManageModule().getInt(0x10000040);
}

// BYTES: defined after its first user (see ft/ft_change_succeed_work.h).
inline wnDummyFighterKineticSettingData::wnDummyFighterKineticSettingData() { }

ftKineticEnergyController::~ftKineticEnergyController() { }
// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off

// TODO: clean up, give variables real names

// TODO: clean up, give variables real names
namespace jj_D4BC {
struct Vec2f;
class soModuleAccesser;

extern "C" void addSpeed__19ftKineticTransactorFPvPvP16soModuleAccesser(const Vec2f* vector, void* state, soModuleAccesser* accesser);

extern "C" void addSpeed__21ftKineticMediatorImplFPvP16soModuleAccesser(void* object, const Vec2f* vector, soModuleAccesser* accesser) {
    addSpeed__19ftKineticTransactorFPvPvP16soModuleAccesser(vector, static_cast<unsigned char*>(object) + 4, accesser);
}
}

// TODO: clean up, give variables real names
namespace jj_DD58 {
struct FtClassInfoObj {
    const void* vtable;
    unsigned int baseState;
    const void* typeInfo;
};

extern "C" {
extern const unsigned char lbl_104_data_7184[];
extern unsigned char g_ftClassInfoNull[];
void setClassInfo__11ftClassInfoF6ftKindP11ftClassInfo(FtClassInfoObj*, int, void*);
void __dt__11ftClassInfoFv(FtClassInfoObj*, short);
void __dl__FPv(void*);
}

}

// TODO: clean up, give variables real names
namespace jj_DDDC {
extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void __ct__7ftZeldaFlQ25Heaps8HeapTypeQ25Heaps8HeapTypeQ25Heaps8HeapType(void*, void*, int, void*, void*);
}

}


