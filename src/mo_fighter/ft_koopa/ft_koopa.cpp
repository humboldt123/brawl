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
#define FT_KOOPA_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftKoopaArticleKindInfo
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
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: the module's copy of soKineticEnergyNormal::getRotation writes three float zeros
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <so/so_null.h>
#include <gf/gf_task.h>
#include <so/event/so_event_system.h>
#include <ft/ft_class_info.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 291);
#include <ft/koopa/ft_koopa.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/koopa/ft_koopa_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/koopa/ft_koopa_transactor.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/koopa/ft_koopa_special_s.h>
#include <ft/ft_change_succeed_work.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <so/so_slow.h>
#include <so/so_module_hyp.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftKoopaBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftKoopaNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftKoopaArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftKoopaExtendParamAccesser g_ftKoopaExtendParamAccesser;

ftClassInfoImpl<Fighter_Koopa, ftKoopa> g_ftClassInfoKoopa;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessBreath;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialHiG;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialHiA;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialLwG;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialLwA;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialSSquat;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialSJump;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialSFall;
extern soStatusUniqProcess g_ftKoopaStatusUniqProcessSpecialSLanding;
}

// ---- the article holders --------------------------------------------------------------------------------------------
#include <ft/builder/ft_builder_article.h>
struct ftKoopaArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftKoopaArticleKind() {
        kind = 0;
        subKind = Fighter_Koopa;
    }
};
// The data block of the breath comes from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_1496F0(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
FT_DEFINE_ARTICLE_HOLDER(inline, wnKoopaBreath, wnKoopaBreathData, 0, ftKoopaArticleKind, fn_27_1496F0)

ftKoopa::ftKoopa(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftKoopaBuildConfig>(entryId,
                                         Fighter_Koopa,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Koopa)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[17] = {0};
    processes[0] = &g_ftKoopaStatusUniqProcessBreath;
    processes[5] = &g_ftKoopaStatusUniqProcessSpecialHiG;
    processes[6] = &g_ftKoopaStatusUniqProcessSpecialHiA;
    processes[7] = &g_ftKoopaStatusUniqProcessSpecialLwG;
    processes[8] = &g_ftKoopaStatusUniqProcessSpecialLwA;
    processes[10] = &g_ftKoopaStatusUniqProcessSpecialS;
    processes[11] = &g_ftKoopaStatusUniqProcessSpecialS;
    processes[12] = &g_ftKoopaStatusUniqProcessSpecialSSquat;
    processes[13] = &g_ftKoopaStatusUniqProcessSpecialSJump;
    processes[14] = &g_ftKoopaStatusUniqProcessSpecialSFall;
    processes[15] = &g_ftKoopaStatusUniqProcessSpecialSLanding;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 17);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// HYPOTHESIS: the works 0x10000040 / 0x11000013 / 0x11000014 hold the state of the breath (its charge and two parameters of
// the fighter), reset on every start together with the pending-change flags 0x1200003d / 0x1200003e.
void ftKoopa::onStart(int startKind) {
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000040);
    float first = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa6, 0);
    m_moduleAccesser->getWorkManageModule().setFloat(first, 0x11000014);
    float second = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa8, 0);
    m_moduleAccesser->getWorkManageModule().setFloat(second, 0x11000013);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    Fighter::onStart(startKind);
}

// Clamps value to [minimum, maximum] with two floating selects (the link map lists it as this file's CLAMP<float>;
// Giga Bowser's file calls this copy). HYPOTHESIS: written as an asm block, as Game & Watch's clampf: nw4r's FSelect is
// not expanded at the fighter units' optimization level and the __fsel intrinsic adds two frsp.
template <class T> T (CLAMP)(register T value, register T minimum, register T maximum) {
    register T lower;
    register T result;
    asm {
        fsubs lower, value, minimum
        fsel lower, lower, value, minimum
        fsubs result, lower, maximum
        fsel result, result, maximum, lower
    }
    return result;
}

void ftKoopa::processUpdate() {
    Fighter::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true && !m_moduleAccesser->getStopModule().isStop()) {
        float first = m_moduleAccesser->getWorkManageModule().getFloat(0x11000014);
        float second = m_moduleAccesser->getWorkManageModule().getFloat(0x11000013);
        if (m_moduleAccesser->getStatusModule().getStatusKind() != 0x112) {
            first += soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfaa, 0);
            second += soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfab, 0);
        } else if (m_moduleAccesser->getWorkManageModule().getInt(0x20000002) == 1) {
            first -= soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfac, 0);
            second -= soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfad, 0);
        }
        float firstMinimum = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa7, 0);
        float firstMaximum = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa6, 0);
        first = CLAMP<float>(first, firstMinimum, firstMaximum);
        m_moduleAccesser->getWorkManageModule().setFloat(first, 0x11000014);
        float secondMinimum = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa9, 0);
        float secondMaximum = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa8, 0);
        second = CLAMP<float>(second, secondMinimum, secondMaximum);
        m_moduleAccesser->getWorkManageModule().setFloat(second, 0x11000013);
    }
}

bool ftKoopa::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        // HYPOTHESIS: command 5 switches to Giga Bowser (the transformation of the final smash).
        if (static_cast<u8>(g_ftManager->getFighterCount(m_entryId)) > 1) {
            int fighterNo = g_ftManager->getFighterNo(m_entryId, m_taskId);
            u8 other = (u8)fighterNo == 0 ? 1 : 0;
            g_ftManager->toChange(m_entryId, other, true, true);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

// HYPOTHESIS: the events of the Flying Slam: 8 with the catch request 0xee grabs the victim during the start statuses
// (0x11c/0x11d), 0xe releases it from the slam statuses (0x11e-0x121).
struct ftKoopaLinkEventView {
    int kind;
    bool done;
    int value;
    int request;
};

void ftKoopa::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftKoopaLinkEventView* event = reinterpret_cast<ftKoopaLinkEventView*>(eventInfo);
    switch (event->kind) {
    case 8:
        if (event->request == 0xee) {
            switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
            case 0x11c:
            case 0x11d:
                event->value = m_moduleAccesser->getModelModule().getCorrectNodeId(0x12c);
                event->done = true;
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x11e, m_moduleAccesser);
                m_moduleAccesser->getWorkManageModule().setInt(m_moduleAccesser->getLinkModule().getNodeTaskId(0), 0x20000002);
                m_moduleAccesser->getWorkManageModule().onFlag(0x22000011);
                return;
            }
        }
        break;
    case 0xe:
        switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x11e:
        case 0x11f:
        case 0x120:
        case 0x121:
            if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000011)) {
                getCatchView(m_moduleAccesser).unk38(0);
                m_moduleAccesser->getWorkManageModule().offFlag(0x22000011);
                m_moduleAccesser->getWorkManageModule().offFlag(0x12000001);
                if (m_moduleAccesser->getStatusModule().getStatusKind() != 0x121 ||
                    m_moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
                    if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003e)) {
                        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
                    } else if (m_moduleAccesser->getSituationModule().getKind() == 0) {
                        m_moduleAccesser->getStatusModule().changeStatusRequest(0, m_moduleAccesser);
                    } else {
                        m_moduleAccesser->getStatusModule().changeStatusRequest(0xe, m_moduleAccesser);
                    }
                }
            }
            return;
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

bool ftKoopa::activeArticle(wnKoopaBreath* weapon, soModuleAccesser* acc) {
    return ftKoopaTransactor::getInstance()->activeArticle(weapon, acc);
}

// BYTES: inline, and defined after its first user: the static is a weak object at the end of .bss, after the null array's (link order).
inline ftKoopaTransactor* ftKoopaTransactor::getInstance() {
    static ftKoopaTransactor instance;
    return &instance;
}

void ftKoopa::change(void* work, int startKind) {
    onStart(startKind);
    Fighter::changeSucceedCore(work, 0x122);
}

// The kinetic settings of the dummy fighter that takes over the move while Bowser transforms.
void ftKoopa::setupChangeSucceedWork(void* work) {
    Fighter::setupChangeSucceedWork(work);
    soModuleAccesser* acc = m_moduleAccesser;
    wnDummyFighterKineticSettingData hurt;
    hurt.point[0][0] = 0.0f;
    hurt.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbd6, 0);
    hurt.point[2][0] = 0.0f;
    hurt.point[3][0] = soValueAccesser::getConstantFloat(acc, 0xbd8, 0);
    hurt.point[0][1] = 0.0f;
    hurt.point[1][1] = soValueAccesser::getConstantFloat(acc, 0xbd1, 0);
    hurt.point[2][1] = 0.0f;
    hurt.point[3][1] = 0.0f;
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
    soPostureModule* const posture = &acc->getPostureModule();
    static_cast<ftChangeSucceedWork*>(work)->activateDummyFighter(&posture->getPos(), posture->getScale(), posture->getLr(), speed, &hit.point[0][0], &hurt.point[0][0], 0xc000b);
}

// BYTES: defined after its first user (see ft/ft_change_succeed_work.h).
inline wnDummyFighterKineticSettingData::wnDummyFighterKineticSettingData() { }

#define FT_POOL_ROOT_NONPOLYMORPHIC

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Breath (the rest are unused).

#define FT_KOOPA_POOL_BREATH_BASE static_cast<ftKoopaBreathLevel&>(m_pools)
#define FT_KOOPA_POOL_BREATH FT_KOOPA_POOL_BREATH_BASE.getSub()

#define FT_KOOPA_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(1, value) WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftKoopaArticleActivator;
template <> struct ftKoopaArticleActivator<wnKoopaBreath> {
    static bool activate(wnKoopaBreath* weapon, soModuleAccesser* acc) { return ftKoopa::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftKoopaArticleActivator<wnKoopaBreath> >(static_cast<ftKoopaBreathLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_KOOPA_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftKoopaBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_KOOPA_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftKoopaBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_KOOPA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(6, WN_ARTICLE_SLOT_TAGS);
    FT_KOOPA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnKoopaBreath>(article, WN_ARTICLE_SLOT_TAGS);
    FT_KOOPA_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 1; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
