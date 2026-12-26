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
// BYTES: the trail's vector (soArrayVector<ftWolf::PostureInfo, 4>) lives in sora_melee: its constructor, destructor
// and members are called there, so this unit defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
#define SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
#define FT_FOX_REFLECTOR_INLINE_DTOR
#define SO_STATUS_KINETIC_SLOT // BYTES: the Landmaster shell's kinetic builder sits a word after its status builder
#define WN_ANIMCMD_UNIT5_SELECT // the Landmaster runs a fifth command thread
#define WN_KINETIC_GRAVITY_INLINE_DTOR // BYTES: the Landmaster destructor expands its gravity energy teardown
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_WOLF_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftWolfArticleKindInfo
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
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
// Wolf's twelve hurtbox parts: the collision hit builder calls the sora_melee vector constructor.
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 12);
// The model builder's node storage uses the shared sora_melee vector.
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 10);
#include <ft/wolf/ft_wolf_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/wolf/ft_wolf_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/wolf/ft_wolf_transactor.h>
#include <so/so_module_hyp.h>
#include <ft/wolf/ft_wolf_status_uniq_process_reflector.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/ft_reflector_group.h>
#include <ft/fox/ft_fox_status_uniq_process.h>
#include <so/article/so_article_mediator.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftWolfBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
// The Landmaster's link-ref controller module is torn down inside its weak destructor (as in ft_snake.cpp).
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
// So is its damage observer base (as in ft_pit.cpp).
inline soDamageEventObserver::~soDamageEventObserver() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }


// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftWolfNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

ftWolfExtendParamAccesser g_ftWolfExtendParamAccesser;

ftClassInfoImpl<Fighter_Wolf, ftWolf> g_ftClassInfoWolf;

class ftWolfStatusUniqProcessReflectorImpl : public ftFoxStatusUniqProcessReflector {
public:
    virtual void setTurn(soModuleAccesser* moduleAccesser);
};

// Wolf's reflector process: the shared one with Wolf's own turn.
inline void ftWolfStatusUniqProcessReflectorImpl::setTurn(soModuleAccesser* moduleAccesser) {
    ftWolfData* data = dynamic_cast<ftWolf&>(moduleAccesser->getStageObject()).m_commonData;
    const soModuleEnumeration& modules = *moduleAccesser->m_enumerationStart;
    soTurnModule& turn = *static_cast<soTurnModule*>(modules.m_turnModule);
    // The shared process requests this when the stick opposes Wolf's facing.
    // Start his reflector rotation using the current facing and character turn data.
    turn.set(&data->reflectorTurnData, true, false, modules.m_postureModule->getLr());
}
ftWolfStatusUniqProcessReflectorImpl g_ftWolfStatusUniqProcessReflector;

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftWolfArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftWolfArticleKind() {
        kind = 0;
        subKind = Fighter_Wolf;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (the numbers of its getters are their
// order in the module; only declared here).
// BYTES: the link map names these ftCommonDataAccesser::getWeaponData51/56/57, but sora_melee's
// ft_common_data_accesser.cpp still defines them under these fn_27_ names; renaming must happen there first.
extern "C" void* fn_27_1484BC(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_1486C8(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_14875C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER(inline, wnWolfBlaster, wnWolfBlasterData, 0, ftWolfArticleKind, fn_27_1486C8)
FT_DEFINE_ARTICLE_HOLDER(inline, wnWolfBlasterBullet, wnWolfBlasterBulletData, 1, ftWolfArticleKind, fn_27_14875C)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnWolfIllusion, const wnWolfIllusionData, 2, ftWolfArticleKind, getWeaponData<wnWolfIllusionData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnFoxLandMaster, wnFoxLandMasterData, 3, ftWolfArticleKind, fn_27_1484BC)

ftWolf::ftWolf(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftWolfBuildConfig>(entryId,
                                         Fighter_Wolf,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_commonData(static_cast<ftWolfData*>(g_ftCommonDataAccesser.getData(Fighter_Wolf))),
    unk1CC88(0),
    unk1CC89(0),
    m_postureTrail(4, PostureInfo()) {
    // Wolf owns the special move processes (blaster, Phantasm, Fire Bird and the Landmaster); the reflector is set up
    // by its own unit.
    soStatusUniqProcess* processes[14] = {0};
    processes[0] = &g_ftFoxStatusUniqProcessBlaster;
    processes[1] = &g_ftFoxStatusUniqProcessIllusion;
    processes[2] = &g_ftFoxStatusUniqProcessFire;
    processes[3] = &g_ftWolfStatusUniqProcessReflector;
    processes[5] = &g_ftFoxStatusUniqProcessFire;
    processes[6] = &g_ftFoxStatusUniqProcessFire;
    processes[7] = &g_ftFoxStatusUniqProcessFire;
    processes[8] = &g_ftWolfStatusUniqProcessReflector;
    processes[9] = &g_ftWolfStatusUniqProcessReflector;
    processes[10] = &g_ftWolfStatusUniqProcessReflector;
    processes[11] = &g_ftFoxStatusUniqProcessFinal;
    processes[12] = &g_ftFoxStatusUniqProcessFinal;
    processes[13] = &g_ftFoxStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 14);

    // The reflector (the shine) is built from the sixth extend-parameter record of the common data (+0x90).
    u8 reflectorShape[0x20];
    ftReflectorGroupDraft reflectorGroup;
    void* reflectorRecord = m_commonData->extendParam[5];
    FT_REFLECTOR_GROUP_CLEAR(reflectorGroup);
    ftUtil::convertReflectorData(reflectorRecord, reflectorShape, &reflectorGroup);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&reflectorGroup), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    getPhysicsModule(m_moduleAccesser).unk54(0);
    getPhysicsModule(m_moduleAccesser).unk6C(0x14);
}

// The trail of positions is emptied when a stock starts.
void ftWolf::onStart(int param) {
    m_postureTrail.getArray()->clear();
    Fighter::onStart(param);
}

void ftWolf::processUpdate() {
    Fighter::processUpdate();
    unk1CC89 = 0;
    unk1CC88 = 0;
}

// While the Phantasm is running (status 0x113) the fighter records its position and rotation every frame (not during a hit pause
// or slow motion); the afterimage articles ask for the samples with link event 0x455.
void ftWolf::processFixPosition() {
    Fighter::processFixPosition();
    if (soSlow::getInstance()->isEstimate() == true && m_moduleAccesser->getStopModule().isStop() == 0
        && m_moduleAccesser->getStatusModule().getStatusKind() == 0x113) {
        PostureInfo sample;
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        sample.m_pos = pos;
        sample.m_rotX = m_moduleAccesser->getPostureModule().getRot(0).m_x;
        if (m_postureTrail.getArray()->isFull() == true) {
            m_postureTrail.getArray()->pop();
        }
        m_postureTrail.getArray()->unshift(sample);
    }
}

// ---- the activators of the articles ---------------------------------------------------------------------------------

// The blaster article starts through the transactor with the model and the texture resource of the fighter.
bool ftWolf::activeArticle(wnWolfBlaster* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    u32 texResId = resources.getResourceIdAccesser()->getTexResId();
    u32 mdlResId = resources.getResourceIdAccesser()->getMdlResId();
    return ftWolfTransactor::getInstance()->activeArticle1(weapon, acc, mdlResId, texResId, true, false);
}

// BYTES: inline, so its static is a weak object at the end of .bss, after the null array's (link order).
inline ftWolfTransactor* ftWolfTransactor::getInstance() {
    static ftWolfTransactor instance;
    return &instance;
}

// The Phantasm afterimage: it starts with the situation and facing of the fighter and a flag that tells it whether an earlier
// afterimage already ran (the work int 0x20000003 counts them).
bool ftWolf::activeArticle1(wnWolfIllusion* weapon, soModuleAccesser* acc) {
    int count = acc->getWorkManageModule().getInt(0x20000003);
    bool followUp = count != 0 ? true : false;
    soSituationModule& situation = acc->getSituationModule();
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), teamModule.getTeam()->getNo(), situation.getKind(), lr, followUp);
    acc->getWorkManageModule().setInt(count + 1, 0x20000003);
    return false;
}

// The Landmaster of the Final Smash: it starts at the fighter and takes it along (link 6).
bool ftWolf::activeArticle2(wnFoxLandMaster* weapon, soModuleAccesser* acc) {
    soPostureModule* const posture = &acc->getPostureModule();
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = wnOwnerTaskId(&acc->getStageObject());
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), teamModule.getTeam()->getNo(), &posture->getPos(), posture->getLr(), soValueAccesser::getConstantFloat(acc, 0xdb2, 0), 0x1f);
    acc->getLinkModule().link(6, weapon->m_taskId);
    return true;
}

// HYPOTHESIS: the view of the link events this fighter answers: the kind, a flag, and for the trail query (0x455) the index of
// the sample followed by the position and the rotation to fill in; for the rumble event (0x83a) the strength class.
struct ftWolfLinkEventView {
    int kind;
    u8 flag;
    u8 pad[3];
    u32 value;
    Vec3f pos;
    float rotX;
};

// The part of the event that the rumble case copies (the base arguments and the strength class).
struct ftWolfLinkEventRumble : soLinkEventArgs {
    u32 value;
};

void ftWolf::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftWolfLinkEventView* event = reinterpret_cast<ftWolfLinkEventView*>(eventInfo);
    // Events of the Landmaster (an article of subkind 0x21): its start, its end and the hits it takes.
    if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x21) {
        switch (event->kind) {
        case 0x838:
            moduleAccesser->getControllerModule().resetFlickY();
            return;
        case 0x839:
        case 0x3c: {
            int status = moduleAccesser->getStatusModule().getStatusKind();
            switch (status) {
            case 0x116:
            case 0x11d:
            case 0x11e:
                moduleAccesser->getStatusModule().changeStatusRequest(0x11f, moduleAccesser);
                moduleAccesser->getLinkModule().unlink(6);
                break;
            }
            if (event->kind == 0x3c) {
                endFinal(true, true, false);
                break;
            }
            return;
        }
        case 0x83a: {
            moduleAccesser->getControllerModule().stopRumble(true);
            ftWolfLinkEventRumble copy = *reinterpret_cast<ftWolfLinkEventRumble*>(event);
            switch (copy.value) {
            case 0:
            case 9:
                break;
            case 1:
                moduleAccesser->getControllerModule().setRumble(2, 0, true, -1);
                break;
            case 5:
                moduleAccesser->getControllerModule().setRumble(0xf, 0, true, -1);
                break;
            case 6:
                moduleAccesser->getControllerModule().setRumble(8, 0, true, -1);
                break;
            case 7:
                moduleAccesser->getControllerModule().setRumble(5, 0, true, -1);
                break;
            case 8:
                moduleAccesser->getControllerModule().setRumble(0xe, 0, true, -1);
                break;
            }
            return;
        }
        }
    }
    switch (event->kind) {
    case 0x455:
        event->pos = m_postureTrail.getArray()->at(event->value).m_pos;
        event->rotX = m_postureTrail.getArray()->at(event->value).m_rotX;
        break;
    default:
        Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
        break;
    }
}

// The reflector (the shine) keeps two flags for the frame: the hit was too weak for it (unk1CC88) or it stopped it (unk1CC89).
void ftWolf::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk1CC89 = 1;
            return;
        }
        unk1CC88 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftWolf::notifyEventCollisionReflectorCheck() {
    if (unk1CC88 == 1) {
        // The hit was too weak for the reflector: the shine is restarted once its animation has run for a while.
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b) {
            if (m_moduleAccesser->getMotionModule().getFrame() >= 10.0f) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x11b, m_moduleAccesser);
            }
        } else {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x11b, m_moduleAccesser);
        }
        return true;
    }
    if (unk1CC89 == 1) {
        // The reflector stopped the hit: its effects end and the reflector is rearmed.
        m_moduleAccesser->getEffectModule().killAll(1, true, true);
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 blaster, 1 blaster bullet, 2 Phantasm afterimage, 3 Landmaster (the rest are unused).

#define FT_WOLF_POOL_BLASTER_BASE static_cast<ftWolfBlasterLevel&>(m_pools)
#define FT_WOLF_POOL_BLASTER FT_WOLF_POOL_BLASTER_BASE.getSub()
#define FT_WOLF_POOL_BULLET_BASE static_cast<ftWolfBulletLevel&>(m_pools)
#define FT_WOLF_POOL_BULLET FT_WOLF_POOL_BULLET_BASE.getSub()
#define FT_WOLF_POOL_ILLUSION_BASE static_cast<ftWolfIllusionLevel&>(m_pools)
#define FT_WOLF_POOL_ILLUSION FT_WOLF_POOL_ILLUSION_BASE.getSub()
#define FT_WOLF_POOL_LAND_MASTER_BASE static_cast<ftWolfLandMasterLevel&>(m_pools)
#define FT_WOLF_POOL_LAND_MASTER FT_WOLF_POOL_LAND_MASTER_BASE.getSub()

#define FT_WOLF_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftWolfArticleActivator;
template <> struct ftWolfArticleActivator<wnWolfBlaster> {
    static bool activate(wnWolfBlaster* weapon, soModuleAccesser* acc) { return ftWolf::activeArticle(weapon, acc); }
};
template <> struct ftWolfArticleActivator<wnWolfBlasterBullet> {
    static bool activate(wnWolfBlasterBullet* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftWolfTransactor::getInstance()->activeArticle2(weapon, acc, 0x3c, etcResId, 0x2D0004);
    }
};
template <> struct ftWolfArticleActivator<wnWolfIllusion> {
    static bool activate(wnWolfIllusion* weapon, soModuleAccesser* acc) { return ftWolf::activeArticle1(weapon, acc); }
};
template <> struct ftWolfArticleActivator<wnFoxLandMaster> {
    static bool activate(wnFoxLandMaster* weapon, soModuleAccesser* acc) { return ftWolf::activeArticle2(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftWolfArticleActivator<wnWolfBlaster> >(static_cast<ftWolfBlasterLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftWolfArticleActivator<wnWolfBlasterBullet> >(static_cast<ftWolfBulletLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftWolfArticleActivator<wnWolfIllusion> >(static_cast<ftWolfIllusionLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftWolfArticleActivator<wnFoxLandMaster> >(static_cast<ftWolfLandMasterLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_WOLF_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftWolfBlasterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftWolfBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftWolfIllusionLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftWolfLandMasterLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_WOLF_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftWolfBlasterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftWolfBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftWolfIllusionLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftWolfLandMasterLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_WOLF_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_WOLF_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the article; the unused slots accept anything.
template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnWolfBlaster>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnWolfBlasterBullet>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnWolfIllusion>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnFoxLandMaster>(article, WN_ARTICLE_SLOT_TAGS);
    FT_WOLF_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
