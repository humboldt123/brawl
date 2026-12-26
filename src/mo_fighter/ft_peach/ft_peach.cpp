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
#define FT_PEACH_ARTICLE_POOLS
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_MARTH_PHOTO_CALLBACK_NOINLINE // BYTES: the photo callback base is torn down by sora_melee's destructor
// The full Toad class (wn/peach/wn_peach_kinopio.h): this unit has weak copies of ~wnPeachKinopio() and of the spore holder
// destructor, built from the generic article builders and the generic kinetic module of the spore.
#define WN_PEACH_KINOPIO_UNIT
#define WN_PEACH_KINOPIO_IN_FIGHTER_TU
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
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
#define FT_ARTICLE_KIND_INFO ftPeachArticleKindInfo
#define WN_ARTICLE_BUILDER_USER_DTORS
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define MT_VEC2F_FROM_VEC3_CTOR_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
// The status transition list of Peach holds eighteen terms, and its status process table 287 entries: the REL takes the
// constructors and destructors of both from sora_melee.
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soTransitionTerm>, 18);
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 287);
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 7);
FT_DOL_ARRAY_VECTOR(soInterpolation<Vec3f>, 2); // the posture module builder's interpolation vector
// The destructor of the 287-entry animation command conversion vector is sora_melee's as well: the select holder
// destructor calls it out of line.
template <>
soArrayVector<ftAnimCmdConvPtr, 287>::~soArrayVector();
#include <ft/peach/ft_peach.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/peach/ft_peach_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/peach/ft_peach_transactor.h>
#include <so/so_module_hyp.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>
#include <ft/peach/ft_peach_status_uniq_process_final.h>
#include <gf/gf_task_scheduler.h>
#include <mt/mt_prng.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftPeachBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The parasol's sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
// The Toad's link-ref controller module is torn down inside its weak destructor (as in ft_snake.cpp).
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }


// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftPeachNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

ftPeachExtendParamAccesser g_ftPeachExtendParamAccesser;

ftClassInfoImpl<Fighter_Peach, ftPeach> g_ftClassInfoPeach;

// Peach's status processes (each is defined in its own unit, with its class).
extern soStatusUniqProcess g_ftPeachStatusUniqProcessAttackS4Start;
extern soStatusUniqProcess g_ftPeachStatusUniqProcessSpecialLw;


// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftPeachArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPeachArticleKind() {
        kind = 0;
        subKind = Fighter_Peach;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_148F4C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_148F64(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER(inline, wnPeachKassar, wnPeachKassarData, 0, ftPeachArticleKind, fn_27_148F4C)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPeachKinopio, wnPeachKinopioData, 1, ftPeachArticleKind, fn_27_148F64)

ftPeach::ftPeach(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPeachBuildConfig>(entryId,
                                         Fighter_Peach,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Peach)) {
    // HYPOTHESIS: flag 0x10000040 of the work module selects one of three random variations at spawn.
    m_moduleAccesser->getWorkManageModule().setInt(randi(3), 0x10000040);
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[5] = {0};
    processes[3] = &g_ftPeachStatusUniqProcessSpecialLw;
    processes[4] = &g_ftPeachStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 5);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2A, &g_ftPeachStatusUniqProcessAttackS4Start);
    // HYPOTHESIS: the common data record holds the fighter's shield shape group at +0x9c (the bubble of the parasol).
    m_moduleAccesser->getCollisionShieldModule().add(reinterpret_cast<soCollisionShieldGroupData*>(reinterpret_cast<u8*>(m_data) + 0x9c), 1);
}

void ftPeach::onEndFinal() {
    g_ftPeachStatusUniqProcessFinal.destroyInfo(m_moduleAccesser);
}

void** ftPeach::getExtendParam() {
    return m_data->extendParam;
}

// The Toad's help of the transactor runs while the fighter is in status 0x112.
void ftPeach::processUpdate() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x112) {
        ftPeachTransactor::getInstance()->updateStatus112(m_moduleAccesser);
    }
    Fighter::processUpdate();
}

// BYTES: inline, so its static is a weak object at the end of .bss, after the null array's (link order).
inline ftPeachTransactor* ftPeachTransactor::getInstance() {
    static ftPeachTransactor instance;
    return &instance;
}

// Leaving status 0x11b resets the two work floats from the constants and raises a flag.
// HYPOTHESIS: the status and the meaning of the work values.
void ftPeach::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (prevStatusKind == 0x11b) {
        soWorkManageModule& work1 = m_moduleAccesser->getWorkManageModule();
        work1.setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBC, 0), 0x11000000);
        soWorkManageModule& work2 = m_moduleAccesser->getWorkManageModule();
        work2.setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0), 0x11000001);
        m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
    }
}

void ftPeach::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    if (kind != 2 && kind != 1) {
        moduleAccesser->getWorkManageModule().offFlag(0x1200003E);
    }
    ftPeachTransactor::getInstance()->notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

void ftPeach::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (collisionLog != NULL) {
        ftPeachTransactor::getInstance()->notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftPeach::notifyEventCollisionShieldCheck() {
    if (ftPeachTransactor::getInstance()->notifyEventCollisionShieldCheck(m_moduleAccesser) == true) {
        return true;
    }
    return Fighter::notifyEventCollisionShieldCheck();
}

// The parasol (status 0x116) places two nodes of the model.
// HYPOTHESIS: node 0x69 is the parasol node.
void ftPeach::updateNodeSRT() {
    StageObject::updateNodeSRT();
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        soModelModule& model = m_moduleAccesser->getModelModule();
        Vec3f rotation = posture.getRot(1);
        model.setNodeRotate(0x69, &rotation);
        soModuleAccesser* acc = m_moduleAccesser;
        soModelModule& translateModel = acc->getModelModule();
        translateModel.setNodeTranslate(0x69, &Vec3f(soValueAccesser::getConstantFloat(acc, 0xFC0, 0), soValueAccesser::getConstantFloat(acc, 0xFC1, 0), soValueAccesser::getConstantFloat(acc, 0xFC2, 0)));
    }
}

void ftPeach::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventCollisionSearch(collisionLog, m_moduleAccesser);
    if (collisionLog != NULL && m_moduleAccesser->getStatusModule().getStatusKind() == 0x117) {
        if (collisionLog->m_kind == 2 && collisionLog->_35 == 0 && collisionLog->m_taskCategory == 0xA && collisionLog->m_collsionIndex == 0) {
            return;
        }
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000011);
    }
}

bool ftPeach::notifyEventCollisionSearchCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x117 && m_moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x118, m_moduleAccesser);
        return true;
    }
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftPeach::endFinalRequest() {
    Fighter::endFinal(true, true, false);
    soPhotoCallBack::removeCallBack();
}

// Kassar starts with the effect and texture resources of the fighter and with his team.
// Every argument is read through the accesser in place (no locals): named locals for the resource module or the task id
// swap their callee-saved registers.
bool ftPeach::activeArticle(wnPeachKassar* weapon, soModuleAccesser* acc) {
    weapon->activate(acc->getStageObject().getTaskId(), acc->getResourceModule().getResourceIdAccesser()->getEtcResId(),
                     acc->getResourceModule().getResourceIdAccesser()->getTexResId(), acc->getTeamModule().getTeam()->getNo());
    return true;
}

// Final Smash blossom windows: the fighter keeps their task ids in work slots.
void ftPeach::photoMoved() {
    int taskId = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
    if (taskId != 0) {
        IfPeachFinalTask* window = dynamic_cast<IfPeachFinalTask*>(gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Info, taskId));
        if (window != NULL) {
            window->setVisibilityWhole(false);
        }
    }
    int effectId = m_moduleAccesser->getWorkManageModule().getInt(0x10000042);
    if (effectId != 0) {
        m_moduleAccesser->getEffectModule().setVisible(effectId, false);
    }
}

void ftPeach::photoExit() {
    int taskId = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
    if (taskId != 0) {
        IfPeachFinalTask* window = dynamic_cast<IfPeachFinalTask*>(gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Info, taskId));
        if (window != NULL) {
            window->setVisibilityWhole(true);
        }
    }
    int effectId = m_moduleAccesser->getWorkManageModule().getInt(0x10000042);
    if (effectId != 0) {
        m_moduleAccesser->getEffectModule().setVisible(effectId, true);
    }
}

void ftPeach::onDeactivate() {
    Fighter::endFinal(true, true, false);
    soPhotoCallBack::removeCallBack();
    Fighter::onDeactivate();
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Kassar, 1 Kinopio (the rest are unused).

#define FT_PEACH_POOL_KASSAR_BASE static_cast<ftPeachKassarLevel&>(m_pools)
#define FT_PEACH_POOL_KASSAR FT_PEACH_POOL_KASSAR_BASE.getSub()
#define FT_PEACH_POOL_KINOPIO_BASE static_cast<ftPeachKinopioLevel&>(m_pools)
#define FT_PEACH_POOL_KINOPIO FT_PEACH_POOL_KINOPIO_BASE.getSub()

#define FT_PEACH_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPeachArticleActivator;
template <> struct ftPeachArticleActivator<wnPeachKassar> {
    static bool activate(wnPeachKassar* weapon, soModuleAccesser* acc) { return ftPeach::activeArticle(weapon, acc); }
};
template <> struct ftPeachArticleActivator<wnPeachKinopio> {
    static bool activate(wnPeachKinopio* weapon, soModuleAccesser* acc) {
        soResourceModule& resources = acc->getResourceModule();
        u32 etcResId = resources.getResourceIdAccesser()->getEtcResId();
        return ftPeachTransactor::getInstance()->activeArticle1(weapon, acc, etcResId);
    }
};

template <int S, int L>
inline soArticle* ftPeachGenerateSlot2(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    BaseItem* item = soArticleMediatorHelper::createItem(0x56, 2, acc->getStageObject().getTaskId());
    if (item == NULL) {
        return wnGetNullArticle();
    }
    acc->getItemManageModule().haveItem(item, 0, false, true);
    return wnGetNullArticle();
}

template <int S, int L>
inline bool ftPeachIsGeneratableSlot2(const soIntToType<S>&, const soIntToType<L>&) {
        return true;
}

template <int S, int L>
inline bool ftPeachShootSlot2(const soIntToType<S>&, const soIntToType<L>&) {
    return true;
}

// Defined in the order of the original code.
// Slot 2 reads the owner task id through gfTask::getTaskId() (as Snake's item slots do); the direct member read loads it
// after createItem's constant arguments.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPeachArticleActivator<wnPeachKassar> >(static_cast<ftPeachKassarLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPeachArticleActivator<wnPeachKinopio> >(static_cast<ftPeachKinopioLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return ftPeachGenerateSlot2(acc, WN_ARTICLE_SLOT_TAGS);
    FT_PEACH_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPeachKassarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPeachKinopioLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return ftPeachIsGeneratableSlot2(WN_ARTICLE_SLOT_TAGS);
    FT_PEACH_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPeachKassarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPeachKinopioLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(0, WN_ARTICLE_SLOT_TAGS);
    FT_PEACH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOT(2, 1)
    FT_PEACH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the article; the unused slots accept anything.
template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPeachKassar>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnPeachKinopio>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return ftPeachShootSlot2(WN_ARTICLE_SLOT_TAGS);
    FT_PEACH_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 3; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
