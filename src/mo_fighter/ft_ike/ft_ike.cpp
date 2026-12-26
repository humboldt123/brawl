// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_IKE_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_DOL_ARRAY_295_WHOLE
#define FT_KINETIC_IMPL_DTOR_INLINE
#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/ike/ft_ike.h>
#include <ft/ike/ft_ike_extend_param_accesser.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>

#define FT_BC ftIkeBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <mt/mt_prng.h>
#include <so/so_slow.h>
#include <gf/gf_task_scheduler.h>
#include <it/item.h>
#include <it/it_gen_archive.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_external_value_accesser.h>
#include <st/stage.h>

soLinkEventIkeFinal::soLinkEventIkeFinal(int eventKind, int unk8)
    : soLinkEventArgs(eventKind), unk8(unk8), unkC(-1), unk10(0), unk14(0.0f) {
}

float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    if (static_cast<float>(__fabs(lengthSquared)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

void ftIke::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x115 && groupIndex == 1) {
        if (!m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
            m_moduleAccesser->getWorkManageModule().setFloat(power, 0x21000004);
            soCollisionAttackData* attackData = attackModule->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute);
            float lr = m_moduleAccesser->getDamageModule().getDamageLr(posX, posY, attackModule, attackData, collisionLog->m_collsionIndex, collisionLog->m_isAbsolute);
            m_moduleAccesser->getWorkManageModule().setFloat(lr, 0x21000005);
        }
        StageObject& attacker = dynamic_cast<StageObject&>(*gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId));
        soStopModule* stop = soExternalValueAccesser::getStopModule(&attacker);
        stop->setHitStopFrameFix(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0));
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

void ftIke::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    switch (eventInfo->m_eventKind) {
    case 0x27:
        if (status.getStatusKind() == 0x116 || status.getStatusKind() == 0x122 ||
            status.getStatusKind() == 0x123 || status.getStatusKind() == 0x124) {
            soLinkEventIkeFinal* message = static_cast<soLinkEventIkeFinal*>(eventInfo);
            message->unk1C = moduleAccesser->getWorkManageModule().getFloat(0x2100000c);
            message->unk20 = moduleAccesser->getWorkManageModule().getFloat(0x2100000d);
            message->unk24 = moduleAccesser->getWorkManageModule().getFloat(0x2100000e);
            message->unk18 = soValueAccesser::getConstantInt(moduleAccesser, 0x5dc9, 0);
            message->unk14 = moduleAccesser->getWorkManageModule().getFloat(0x21000010);
        }
        break;
    case 0x28:
        break;
    case 0x29:
        if (status.getStatusKind() == 0x125) {
            status.changeStatusRequest(0x126, m_moduleAccesser);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void ftIke::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116 ||
        moduleAccesser->getStatusModule().getStatusKind() == 0x124 ||
        moduleAccesser->getStatusModule().getStatusKind() == 0x126) {
        gfTask* task = gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId);
        if (task->m_taskCategory == gfTask::Category_Fighter && collisionLog->m_kind == 1) {
            Fighter& target = dynamic_cast<Fighter&>(*task);
            if (ftExternalValueAccesser::getsoCollisionHitModule(&target)->getTotalStatus(0) == 0) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000011);
                moduleAccesser->getWorkManageModule().onFlag(0x22000014);
                if (moduleAccesser->getWorkManageModule().getInt(0x20000001) == 0) {
                    Vec3f position = getFinalTargetPosBase(moduleAccesser);
                    setFinalTargetPosBaseWork(moduleAccesser, position);
                }
                if (moduleAccesser->getWorkManageModule().getInt(0x20000001) < 6) {
                    moduleAccesser->getWorkManageModule().setInt(collisionLog->m_taskId, 0x20000002 + moduleAccesser->getWorkManageModule().getInt(0x20000001));
                    moduleAccesser->getWorkManageModule().addInt(1, 0x20000001);
                }
            }
        }
    }
}

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess lbl_27_bss_8A14;
extern soStatusUniqProcess lbl_119_bss_264;
extern soStatusUniqProcess lbl_119_bss_244;
extern soStatusUniqProcess lbl_119_bss_254;
extern soStatusUniqProcess lbl_119_bss_274;
extern soStatusUniqProcess lbl_27_bss_8A24;
extern soStatusUniqProcess lbl_27_bss_8A34;
extern soStatusUniqProcess lbl_27_bss_8A44;
}

ftIkeExtendParamAccesser g_ftIkeExtendParamAccesser;

// HYPOTHESIS: the item generation sheets of no stage (0xff) at levels 0 and 1, as in the Enemy unit; nothing here reads them.
static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);

ftClassInfoImpl<Fighter_Ike, ftIke> g_ftClassInfoIke;

ftIke::ftIke(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftIkeBuildConfig>(entryId,
                                         Fighter_Ike,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Ike)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[21];
    processes[0] = &lbl_27_bss_8A14;
    processes[1] = &lbl_119_bss_264;
    processes[2] = &lbl_119_bss_244;
    processes[3] = &lbl_119_bss_254;
    processes[4] = &lbl_119_bss_274;
    processes[5] = &lbl_27_bss_8A24;
    processes[6] = &lbl_27_bss_8A34;
    processes[7] = &lbl_27_bss_8A44;
    processes[8] = &lbl_119_bss_264;
    processes[9] = &lbl_119_bss_264;
    processes[10] = &lbl_119_bss_264;
    processes[11] = &lbl_119_bss_264;
    processes[12] = &lbl_119_bss_244;
    processes[13] = &lbl_119_bss_244;
    processes[14] = &lbl_119_bss_244;
    processes[15] = &lbl_119_bss_254;
    processes[16] = &lbl_119_bss_274;
    processes[17] = &lbl_119_bss_274;
    processes[18] = &lbl_119_bss_274;
    processes[19] = &lbl_119_bss_274;
    processes[20] = &lbl_119_bss_274;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 21);
    // HYPOTHESIS: the common data record points at a sphere (node index, centre, radius) that is installed as the
    // fighter's shield shape group 1 (Ike's Aether/Counter shield bubble).
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    soCollisionShieldData shape;
    shape.setOffset(0, sphere[1]);
    shape.setOffset(1, sphere[2]);
    shape.setOffset(2, sphere[3]);
    shape.setOffset(3, sphere[1]);
    shape.setOffset(4, sphere[2]);
    shape.setOffset(5, sphere[3]);
    shape.m_size = sphere[4];
    shape.m_nodeIndex = *reinterpret_cast<const u32*>(sphere);
    shape.m_shapeType = 1;
    soCollisionShieldGroupData group;
    group.m_flags = 0;
    group.m_shieldDataSet = soSet<soCollisionShieldData>(&shape, 1);
    m_moduleAccesser->getCollisionShieldModule().add(&group, 1);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// Work 0x10000040 is cleared on every start (HYPOTHESIS: the state of the sword throw).
void ftIke::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
}

// The sword starts at the node "SwordN" of the fighter with the facing, the situation and the pending-change flag.
bool ftIke::activeArticle(wnIkeSword* weapon, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    soSituationModule& situation = acc->getSituationModule();
    soPostureModule& posture = acc->getPostureModule();
    const char* swordNode = "SwordN";
    soModelModule& model = acc->getModelModule();
    Vec3f pos = model.getNodeGlobalPosition(model.getNodeId(swordNode), false);
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), teamModule.getTeam()->getNo(), &pos, posture.getLr(), situation.getKind(), work.isFlag(0x1200003d), false);
    acc->getWorkManageModule().offFlag(0x1200003d);
    return true;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Ike, copied into the
// descriptor), the heap module and the data block of the fighter kind.
// HYPOTHESIS: the original builds these in the holder constructor itself.
struct ftIkeArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    ftIkeArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
};

struct ftIkeArticleKind : wnArticleKindInfo {
    ftIkeArticleKind() {
        kind = 0;
        subKind = Fighter_Ike;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind of a second temporary, as in ft_captain.cpp)
};

// The descriptor keeps the address of the kind temporary of the caller.
struct ftIkeArticleBuildInfo : wnArticleBuildInfo {
    ftIkeArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};


template <class W> struct ftIkeArticleTraits;
#define FT_IKE_TRAITS(W, DATA, ID) \
    template <> struct ftIkeArticleTraits<W> { \
        enum { ArticleId = ID }; \
        typedef DATA Data; \
    };

FT_IKE_TRAITS(wnIkeSword, wnIkeSwordData, 0)

// Every article of the fighter is built by this constructor from the data of the fighter kind.
template <class W>
wnArticleHolder<W>::wnArticleHolder(soModuleAccesser* acc) : soInstancePoolRoot(acc),
    m_instance(ftIkeArticleTraits<W>::ArticleId, ftIkeArticleBuildInfo(ftIkeArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), g_ftCommonDataAccesser.getWeaponData<typename ftIkeArticleTraits<W>::Data>(ftIkeArticleKind().getSubKind(), &ftIkeArticleDataTag().m_resourceGroup)) { }

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnIkeSword>::~wnArticleHolder();
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftIkeArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftIkeArticleMediator, 1>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftIkeArticleMediator, 1>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftIkeArticleMediator::~ftIkeArticleMediator() { }
#pragma dont_inline off

s32 ftIkeArticleMediator::getMediateNum() { return 1; }
void ftIkeArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Sword (the rest are unused).

#define FT_IKE_POOL_SWORD_BASE static_cast<wnArticlePool<wnIkeSword, 1, soInstancePoolRoot>&>(m_pools)
#define FT_IKE_POOL_SWORD FT_IKE_POOL_SWORD_BASE.getSub()

#define FT_IKE_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(1, value) WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

void ftIkeArticleMediator::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnIkeSword* weapon = FT_IKE_POOL_SWORD.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftIkeArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftIkeActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftIkeArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnIkeSword, 1, soInstancePoolRoot>, ftIkeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftIkeArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnIkeSword, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftIkeArticleActivator;
template <> struct ftIkeArticleActivator<wnIkeSword> {
    static bool activate(wnIkeSword* weapon, soModuleAccesser* acc) { return ftIke::activeArticle(weapon, acc); }
};

soArticle* ftIkeArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftIkeArticleActivator<wnIkeSword> >(static_cast<wnArticlePool<wnIkeSword, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <int S, int L>
inline bool ftIkeShootSlot0(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftIke::shootArticle(&dynamic_cast<wnIkeSword&>(*article), acc);
}

bool ftIkeArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftIkeShootSlot0(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(true)
    default: return false;
    }
}


// FIXME: Test code present only to emit the shared builder functions; delete once ftIke is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftIkeInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}


// Resource-id accesser teardown is an empty out-of-line definition (same as ft_marth.cpp).
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

u8 fn_119_58E4(u8* p) { return *(u8*)(p + 0x4); }
void fn_119_7610() {}
int fn_119_91E4() { return 0; }

int fn_119_9714() { return 0; }
int fn_119_9728() { return 0; }
int fn_119_9730() { return 0; }
void fn_119_974C() {}
u8* fn_119_9810(u8* p) { return p + 0x458; }
u8* fn_119_9818(u8* p) { return p + 0x3C8; }
u8* fn_119_9820(u8* p) { return p + 0x8; }
int fn_119_9860(u8* p) { return *(int*)(p + 0x20); }
int fn_119_993C(u8* p) { return *(int*)(p + 0x18); }
int fn_119_99D4(u8* p) { return *(int*)(p + 0x10); }
int fn_119_A89C() { return 1; }
void fn_119_A8A4(u8* p, u8 v) { *(u8*)(p + 0x2318) = v; }
u8* fn_119_A8AC(u8* p) { return p + 0xA5CC; }
u8* fn_119_A8CC(u8* p) { return p + 0xA608; }
u8* fn_119_A8D8(u8* p) { return p + 0xAAC0; }
void fn_119_B690() {}
void fn_119_B778(u8* p) { *(u8*)(p + 0x31) = 0; }
void fn_119_B784(u8* p) { *(u8*)(p + 0x31) = 1; }
int fn_119_BECC() { return 0; }
int fn_119_BFB4() { return 0; }
int fn_119_C09C() { return 0; }
int fn_119_C184() { return 0; }
int fn_119_C26C() { return 0; }
int fn_119_C354() { return 0; }
int fn_119_C43C() { return 0; }
int fn_119_C524() { return 0; }

}

void ftIke::sendFinalFinishEvent(soModuleAccesser* moduleAccesser) {
    int i = 0;
    gfTask* task = gfTaskScheduler::getInstance()->getTask(gfTask::Category_Fighter, 0);
    soLinkEventIkeFinal message(0x2a, -1);
    while (task != NULL) {
        StageObject* object = dynamic_cast<StageObject*>(task);
        if (object != NULL && object->isActive() == true && task->m_taskId != -1 && task->m_taskId != m_taskId) {
            if (moduleAccesser->getLinkModule().link(6, task->m_taskId)) {
                moduleAccesser->getLinkModule().sendEventParents(6, message);
                moduleAccesser->getLinkModule().unlink(6);
            }
        }
        i++;
        task = gfTaskScheduler::getInstance()->getTask(gfTask::Category_Fighter, i);
    }
}

// Status-change override: entering status 0x126 first sends the final-finish event, then forwards to Fighter.
void ftIke::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x126:
        sendFinalFinishEvent(moduleAccesser);
        break;
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// Placeholders for weak inline methods of library classes (their names exist in sora_melee, so the REL copies cannot be renamed): the shim calls the inline method.
extern "C" {

bool fn_119_98DC(const soGeneralWorkSimple* p, u32 a0, u32 a1) { return p->soGeneralWorkSimple::isFlag(a0, a1); }
void fn_119_98F8(soGeneralWorkSimple* p, u32 a0, u32 a1) { p->soGeneralWorkSimple::offFlag(a0, a1); }
void fn_119_9910(soGeneralWorkSimple* p, u32 a0) { p->soGeneralWorkSimple::clearFlag(a0); }
void fn_119_9924(soGeneralWorkSimple* p, u32 a0, u32 a1) { p->soGeneralWorkSimple::onFlag(a0, a1); }
void fn_119_996C(soGeneralWorkSimple* p, float a0, u32 a1) { p->soGeneralWorkSimple::mulFloatWork(a0, a1); }
void fn_119_9984(soGeneralWorkSimple* p, float a0, u32 a1) { p->soGeneralWorkSimple::subFloatWork(a0, a1); }
void fn_119_999C(soGeneralWorkSimple* p, float a0, u32 a1) { p->soGeneralWorkSimple::addFloatWork(a0, a1); }
void fn_119_99B4(soGeneralWorkSimple* p, float a0, u32 a1) { p->soGeneralWorkSimple::setFloatWork(a0, a1); }
float fn_119_99C4(const soGeneralWorkSimple* p, u32 a0) { return p->soGeneralWorkSimple::getFloatWork(a0); }
void fn_119_99DC(soGeneralWorkSimple* p, u32 a0) { p->soGeneralWorkSimple::decIntWork(a0); }
void fn_119_99F4(soGeneralWorkSimple* p, u32 a0) { p->soGeneralWorkSimple::incIntWork(a0); }
void fn_119_9A0C(soGeneralWorkSimple* p, s32 a0, u32 a1) { p->soGeneralWorkSimple::divIntWork(a0, a1); }
void fn_119_9A2C(soGeneralWorkSimple* p, s32 a0, u32 a1) { p->soGeneralWorkSimple::mulIntWork(a0, a1); }
void fn_119_9A44(soGeneralWorkSimple* p, s32 a0, u32 a1) { p->soGeneralWorkSimple::subIntWork(a0, a1); }
void fn_119_9A5C(soGeneralWorkSimple* p, s32 a0, u32 a1) { p->soGeneralWorkSimple::addIntWork(a0, a1); }
void fn_119_9A74(soGeneralWorkSimple* p, s32 a0, u32 a1) { p->soGeneralWorkSimple::setIntWork(a0, a1); }
Vec2f fn_119_B7A4(soKineticEnergyNormal* p) { return p->soKineticEnergyNormal::getSpeed(); }

}

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
void* fn_119_1E6C(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }

void* fn_119_34F8(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_119_3538(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
} // extern "C"

extern "C" const int lbl_119_rodata_0[4];

int ftIke::getLoopDamageMotionVariation() {
    int variation = randi(4);
    if (variation < 0 || variation >= 4) {
        variation = 0;
    }
    return lbl_119_rodata_0[variation];
}

void ftIke::notifyEventOnDamage(soDamage* damage, bool reset, soModuleAccesser* moduleAccesser) {
    if (reset) {
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    }
    Fighter::notifyEventOnDamage(damage, reset, moduleAccesser);
}

void ftIke::setFinalTargetPosBaseWork(soModuleAccesser* moduleAccesser, const Vec3f& position) {
    moduleAccesser->getWorkManageModule().setFloat(position.m_x, 0x2100000c);
    moduleAccesser->getWorkManageModule().setFloat(position.m_y, 0x2100000d);
    moduleAccesser->getWorkManageModule().setFloat(position.m_z, 0x2100000e);
}

Vec3f ftIke::getFinalTargetPosBaseWork(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    return Vec3f(work.getFloat(0x2100000c), work.getFloat(0x2100000d), work.getFloat(0x2100000e));
}

// HYPOTHESIS: Ike's final smash target base is the stage's cut-in (kirifuda) position nearest to the fighter on the stages
// that have two of them (indexes 3 and 4), else the stage's cut-in position 1. The height is always that of position 1.
Vec3f ftIke::getFinalTargetPosBase(soModuleAccesser* moduleAccesser) {
    Vec3f fighterPos = moduleAccesser->getModelModule().getNodeGlobalPosition(0, false);
    Vec3f result;
    if (g_Stage->m_stageKind == 0x33 || g_Stage->m_stageKind == 0x23 || g_Stage->m_stageKind == 0x2a) {
        Vec3f posA;
        Vec3f posB;
        g_Stage->getKirifudaPos(&posA, 3);
        g_Stage->getKirifudaPos(&posB, 4);
        Vec3f diffA;
        posA.sub(&fighterPos, &diffA);
        float distA = diffA.length();
        Vec3f diffB;
        posB.sub(&fighterPos, &diffB);
        float distB = diffB.length();
        if (distA < distB) {
            result = posA;
        } else {
            result = posB;
        }
        g_Stage->getKirifudaPos(&posA, 1);
        result.m_y = posA.m_y;
    } else {
        g_Stage->getKirifudaPos(&result, 1);
    }
    return result;
}

bool ftIke::notifyEventCollisionSearchCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x11c, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        return true;
    }
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftIke::processFixPosition() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == true &&
        !moduleAccesser->getStopModule().isStop() &&
        moduleAccesser->getSituationModule().getKind() == 0) {
        moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    }
    Fighter::processFixPosition();
}

void ftIke::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b && collisionLog->m_kind == 1) {
        gfTask* task = gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId);
        if (task->m_taskCategory == gfTask::Category_Item) {
            BaseItem* item = dynamic_cast<BaseItem*>(task);
            if (item->m_kind == 0x31 || item->m_kind == 0x4f) {
                m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
            }
        } else {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        }
    }
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
}

bool ftIke::notifyEventCollisionShieldCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x115 &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000013);
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x121, m_moduleAccesser);
        m_moduleAccesser->getPostureModule().setLr(m_moduleAccesser->getWorkManageModule().getFloat(0x21000005));
        m_moduleAccesser->getPostureModule().updateRotYLr();
        int stopFrames = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0);
        m_moduleAccesser->getStopModule().setHitStopFrame(stopFrames, 0);
        return true;
    }
    return Fighter::notifyEventCollisionShieldCheck();
}

#include <so/so_module_accesser.h>
#include <cmath>
#include <mt/mt_vector.h>
// TODO: clean up, give variables real names
namespace jj_7980 {

extern "C" {
extern const float lbl_119_rodata_1C;
extern const float lbl_119_rodata_20;
void __as__5Vec3fFRC5Vec3f(Vec3f*, const Vec3f&);
Vec3f getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(soModuleAccesser*);
float fn_119_7C5C(float);
// wnIkeSword::toShoot(start, middle, end, frames, lr, angle).
// MATCH-ONLY: declared with the argument order of the call (self, start, lr, middle, end, angle, frames) instead of the
// member's; the register assignment is the same, and only this order gives the original scheduling of the float moves.
void toShoot__10wnIkeSwordFP5Vec3fP5Vec3fP5Vec3fiff(void*, Vec3f*, float, Vec3f*, Vec3f*, float, int);
}

extern "C" int shootArticle__5ftIkeFP10wnIkeSwordP16soModuleAccesser(void* self, soModuleAccesser* accesser) {
    float scale = accesser->getPostureModule().getLr();
    Vec3f start;
    Vec3f offset;
    offset.m_x = lbl_119_rodata_1C;
    offset.m_y = soValueAccesser::getConstantFloat(accesser, 0xfcd, 0);
    offset.m_z = soValueAccesser::getConstantFloat(accesser, 0xfcc, 0);
    __as__5Vec3fFRC5Vec3f(&start, accesser->getModelModule().getNodeGlobalPosition(0, &offset, false, false));
    Vec3f end = getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(accesser);
    float lr = accesser->getPostureModule().getScale();
    float work = accesser->getWorkManageModule().getFloat(0x2100000b);
    float x = lr * soValueAccesser::getConstantFloat(accesser, 0xfc3, 0);
    end.m_x += x * work;
    end.m_y += lr * soValueAccesser::getConstantFloat(accesser, 0xfc4, 0);
    Vec3f middle;
    middle.m_x = start.m_x + lbl_119_rodata_20 * (end.m_x - start.m_x);
    float high;
    float low = start.m_y;
    if (low > end.m_y) {
        high = low;
        low = end.m_y;
    } else {
        high = end.m_y;
    }
    float limit = soValueAccesser::getConstantFloat(accesser, 0xfca, 0);
    if (fn_119_7C5C(end.m_y - start.m_y) >= limit) {
        middle.m_y = high + soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
    } else {
        middle.m_y = low + soValueAccesser::getConstantFloat(accesser, 0xfca, 0);
        float other = soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
        if (fn_119_7C5C(high - middle.m_y) < other)
            middle.m_y = high + soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
    }
    middle.m_z = start.m_z;
    float value = soValueAccesser::getConstantFloat(accesser, 0xfce, 0);
    int id = soValueAccesser::getConstantInt(accesser, 0x5dc9, 0);
    toShoot__10wnIkeSwordFP5Vec3fP5Vec3fP5Vec3fiff(self, &start, scale, &middle, &end, value, id);
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_7C40 {
struct Vec3f {
    float m_x;
    float m_y;
    float m_z;
};

extern "C" void __as__5Vec3fFRC5Vec3f(Vec3f* object, const Vec3f* value) {
    object->m_x = value->m_x;
    object->m_y = value->m_y;
    object->m_z = value->m_z;
}
}

// TODO: clean up, give variables real names
namespace jj_7C5C {

extern "C" float fn_119_7C5C(float value) {
    return __fabsf(value);
}
}

// TODO: clean up, give variables real names
namespace jj_8398 {

struct IkeEvent {
    int kind;
    char flag;
    char pad[3];
    int target;
    int action;
    int owner;
    float value;
    char extra[8];
};

extern "C" {
extern const float lbl_119_rodata_0[];
extern char __RTTI__11StageObject[], __RTTI__6gfTask[];

void* __dynamic_cast(void*, long, const void*, const void*, short);
void sub__5Vec3fFPC5Vec3fP5Vec3f(const Vec3f*, const Vec3f*, Vec3f*);
float length__5Vec3fFv(Vec3f*);
void __ct__19soLinkEventIkeFinalFii(IkeEvent*, int, int);

Vec3f getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(soModuleAccesser*);
float getTargetLr__27ftIkeStatusUniqProcessFinalFP5Vec3fP5Vec3fP16soModuleAccesser(Vec3f*, Vec3f*, soModuleAccesser*);
}
}

bool ftIke::notifyEventCollisionAttackCheck(u32 flags) {
    using namespace jj_8398;
    const float* constants = jj_8398::lbl_119_rodata_0;
    soModuleAccesser* accesser = m_moduleAccesser;

    if (accesser->getWorkManageModule().isFlag(0x22000014)) {
        if (accesser->getStatusModule().getStatusKind() == 0x116 ||
            accesser->getStatusModule().getStatusKind() == 0x124) {
            Vec3f position = accesser->getPostureModule().getPos();
            int count = accesser->getWorkManageModule().getInt(0x20000001);
            IkeEvent event;
            unsigned int ids[6];
            float distances[6];

            long i = 0;
            while (i < count) {
                (ids + i)[0] =
                    accesser->getWorkManageModule().getInt(0x20000002 + i);
                gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
                    (gfTask::Category)10, i[ids]);
                StageObject* object = (StageObject*)__dynamic_cast(
                    task, 0x3c, jj_8398::__RTTI__11StageObject, jj_8398::__RTTI__6gfTask, 1);
                Vec3f target = soExternalValueAccesser::getPos(object);
                Vec3f delta;
                sub__5Vec3fFPC5Vec3fP5Vec3f(&target, &position, &delta);
                delta.m_z = constants[7];
                delta.m_y = constants[7];
                i[distances] = length__5Vec3fFv(&delta);
                i++;
            }

            __ct__19soLinkEventIkeFinalFii(&event, 0x28, -1);
            if (accesser->getWorkManageModule().isFlag(0x22000015)) {
                event.action = 0xf9;
                accesser->getWorkManageModule().offFlag(0x22000015);
            } else if (accesser->getStatusModule().getStatusKind() == 0x116) {
                event.action = 0xf7;
                if (count > 1) {
                    unsigned int id;
                    for (long i = 0; i < count - 1; i++) {
                        int j = i + 1;
                        float distance;
                        while (j < count) {
                            if (distances[j] < distances[i]) {
                                id = i[ids];
                                distance = distances[i];
                                i[ids] = ids[j];
                                distances[i] = distances[j];
                                ids[j] = id;
                                distances[j] = distance;
                            }
                            j++;
                        }
                    }
                }

                Vec3f point = getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(accesser);
                soWorkManageModule& work = accesser->getWorkManageModule();
                work.setFloat(
                    getTargetLr__27ftIkeStatusUniqProcessFinalFP5Vec3fP5Vec3fP16soModuleAccesser(&point, &position, accesser), 0x21000011);
            } else if (accesser->getStatusModule().getStatusKind() == 0x124) {
                event.action = 0xf8;
            }

            if (accesser->getWorkManageModule().isFlag(0x22000017))
                event.target = accesser->getWorkManageModule().getInt(0x20000008);

            event.owner = *(int*)((char*)accesser->m_stageObject + 0x28);
            float multiplier =
                accesser->getWorkManageModule().getFloat(0x21000011);
            float previous = constants[5];

            for (int i = 0;
                 i < accesser->getWorkManageModule().getInt(0x20000001);
                 i++) {
                accesser->getLinkModule().link(6, i[ids]);

                if (accesser->getWorkManageModule().isFlag(0x22000018))
                    event.target = getLoopDamageMotionVariation();

                if (i == 0) {
                    accesser->getWorkManageModule().setFloat(
                        constants[7], 0x21000010);
                } else {
                    float offset =
                        accesser->getWorkManageModule().getFloat(0x21000010);
                    previous = constants[8] *
                        (previous + accesser->getLinkModule().getParentScale(6));
                    float result = offset + multiplier *
                        (previous * soValueAccesser::getConstantFloat(
                            accesser, 0xfc2, 0));
                    accesser->getWorkManageModule().setFloat(result, 0x21000010);
                }

                previous = accesser->getLinkModule().getParentScale(6);
                accesser->getLinkModule().sendEventParents(
                    6, *(soLinkEventArgs*)&event);
                accesser->getLinkModule().unlink(6);
            }
        } else {
            accesser->getStatusModule().getStatusKind();
        }

        accesser->getWorkManageModule().setInt(0, 0x20000001);
        accesser->getWorkManageModule().offFlag(0x22000014);
    }

    return Fighter::notifyEventCollisionAttackCheck(flags);
}

// TODO: clean up, give variables real names
namespace jj_8958 {

extern "C" void sub__5Vec3fFPC5Vec3fP5Vec3f(const Vec3f* lhs, const Vec3f* rhs, Vec3f* pOut)
{
    Vec3fSub(pOut, lhs, rhs);
}
}


void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_ACB0 {
extern "C" void* __dt__15soKineticEnergyFv(void*, short);

extern "C" void* __dt__25ftKineticEnergyControllerFv(void* object, short deleting) {
    if (object != 0) {
        if (object != 0) {
            short baseDeleting = 0;
            __dt__15soKineticEnergyFv(object, baseDeleting);
        }
        if (deleting > 0) {
            operator delete(object);
        }
    }
    return object;
}
}

