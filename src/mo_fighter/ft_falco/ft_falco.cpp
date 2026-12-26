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
// BYTES: the trail's vector (soArrayVector<ftFalco::PostureInfo, 4>) lives in sora_melee: its constructor, destructor
// and members are called there, so this unit defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
#define SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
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
#define FT_FALCO_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftFalcoArticleKindInfo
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
// The anim-command conversion list (capacity 285) is torn down by sora_melee's copy of its destructor.
template <>
soArrayVector<ftAnimCmdConvPtr, 285>::~soArrayVector();
// The model builder's node storage uses the shared sora_melee vector.
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 10);
#include <ft/falco/ft_falco.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/falco/ft_falco_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/falco/ft_falco_transactor.h>
#include <so/so_module_hyp.h>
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
#define FT_BC ftFalcoBuildConfig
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
static inline ftClassInfo* ftFalcoNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

ftFalcoExtendParamAccesser g_ftFalcoExtendParamAccesser;

ftClassInfoImpl<Fighter_Falco, ftFalco> g_ftClassInfoFalco;


// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftFalcoArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftFalcoArticleKind() {
        kind = 0;
        subKind = Fighter_Falco;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (the numbers of its getters are their
// order in the module; only declared here).
// BYTES: the link map names these ftCommonDataAccesser::getWeaponData51/53/54, but sora_melee's
// ft_common_data_accesser.cpp still defines them under these fn_27_ names; renaming must happen there first.
extern "C" void* fn_27_1484BC(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_14858C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);
extern "C" void* fn_27_148620(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER(inline, wnFalcoBlaster, wnFalcoBlasterData, 0, ftFalcoArticleKind, fn_27_14858C)
FT_DEFINE_ARTICLE_HOLDER(inline, wnFalcoBlasterBullet, wnFalcoBlasterBulletData, 1, ftFalcoArticleKind, fn_27_148620)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnFalcoIllusion, const wnFalcoIllusionData, 2, ftFalcoArticleKind, getWeaponData<wnFalcoIllusionData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnFoxLandMaster, wnFoxLandMasterData, 3, ftFalcoArticleKind, fn_27_1484BC)

ftFalco::ftFalco(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftFalcoBuildConfig>(entryId,
                                         Fighter_Falco,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_commonData(g_ftCommonDataAccesser.getData(Fighter_Falco)),
    unk1D090(0),
    unk1D091(0) {
    // Falco shares Fox's special move processes (blaster, Phantasm, Fire Bird and the Landmaster); the reflector is set up
    // by its own unit.
    soStatusUniqProcess* processes[11] = {0};
    processes[0] = &g_ftFoxStatusUniqProcessBlaster;
    processes[1] = &g_ftFoxStatusUniqProcessIllusion;
    processes[2] = &g_ftFoxStatusUniqProcessFire;
    processes[4] = &g_ftFoxStatusUniqProcessFinal;
    processes[5] = &g_ftFoxStatusUniqProcessFire;
    processes[6] = &g_ftFoxStatusUniqProcessFire;
    processes[7] = &g_ftFoxStatusUniqProcessFire;
    processes[8] = &g_ftFoxStatusUniqProcessFinal;
    processes[9] = &g_ftFoxStatusUniqProcessFinal;
    processes[10] = &g_ftFoxStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 11);

    // The reflector (the shine) is built from the sixth extend-parameter record of the common data (+0x90).
    u8 reflectorShape[0x20];
    ftReflectorGroupDraft reflectorGroup;
    void* reflectorRecord = m_commonData->extendParam[5];
    FT_REFLECTOR_GROUP_CLEAR(reflectorGroup);
    ftUtil::convertReflectorData(reflectorRecord, reflectorShape, &reflectorGroup);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&reflectorGroup), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

// The trail of positions is emptied when a stock starts.
void ftFalco::onStart(int param) {
    m_postureTrail.getArray()->clear();
    Fighter::onStart(param);
}

void ftFalco::processUpdate() {
    Fighter::processUpdate();
    unk1D091 = 0;
    unk1D090 = 0;
}

// While the Phantasm is running (status 0x113) the fighter records its position and rotation every frame (not during a hit pause
// or slow motion); the afterimage articles ask for the samples with link event 0x455.
void ftFalco::processFixPosition() {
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
bool ftFalco::activeArticle(wnFalcoBlaster* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    u32 texResId = resources.getResourceIdAccesser()->getTexResId();
    u32 mdlResId = resources.getResourceIdAccesser()->getMdlResId();
    return ftFalcoTransactor::getInstance()->activeArticle1(weapon, acc, mdlResId, texResId, true, false);
}

// BYTES: inline, so its static is a weak object at the end of .bss, after the null array's (link order).
inline ftFalcoTransactor* ftFalcoTransactor::getInstance() {
    static ftFalcoTransactor instance;
    return &instance;
}

// The Phantasm afterimage: it starts with the situation and facing of the fighter and a flag that tells it whether an earlier
// afterimage already ran (the work int 0x20000003 counts them).
bool ftFalco::activeArticle1(wnFalcoIllusion* weapon, soModuleAccesser* acc) {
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
bool ftFalco::activeArticle2(wnFoxLandMaster* weapon, soModuleAccesser* acc) {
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
struct ftFalcoLinkEventView {
    int kind;
    u8 flag;
    u8 pad[3];
    u32 value;
    Vec3f pos;
    float rotX;
};

// The part of the event that the rumble case copies (the base arguments and the strength class).
struct ftFalcoLinkEventRumble : soLinkEventArgs {
    u32 value;
};

void ftFalco::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftFalcoLinkEventView* event = reinterpret_cast<ftFalcoLinkEventView*>(eventInfo);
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
            case 0x11a:
            case 0x11b:
                moduleAccesser->getStatusModule().changeStatusRequest(0x11c, moduleAccesser);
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
            ftFalcoLinkEventRumble copy = *reinterpret_cast<ftFalcoLinkEventRumble*>(event);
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

// The reflector (the shine) keeps two flags for the frame: the hit was too weak for it (unk1D090) or it stopped it (unk1D091).
void ftFalco::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk1D091 = 1;
            return;
        }
        unk1D090 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftFalco::notifyEventCollisionReflectorCheck() {
    if (unk1D090 == 1) {
        // The hit was too weak for the reflector: the shine keeps a flash on the fighter.
        soEffectModule& effect = m_moduleAccesser->getEffectModule();
        effect.reqFollow(static_cast<EfID>(0x14000C), 0x12, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, false, 0, 0, -1);
        return true;
    }
    if (unk1D091 == 1) {
        // The reflector stopped the hit: its effects end and the reflector is rearmed.
        m_moduleAccesser->getEffectModule().killAll(1, true, true);
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 blaster, 1 blaster bullet, 2 Phantasm afterimage, 3 Landmaster (the rest are unused).

#define FT_FALCO_POOL_BLASTER_BASE static_cast<ftFalcoBlasterLevel&>(m_pools)
#define FT_FALCO_POOL_BLASTER FT_FALCO_POOL_BLASTER_BASE.getSub()
#define FT_FALCO_POOL_BULLET_BASE static_cast<ftFalcoBulletLevel&>(m_pools)
#define FT_FALCO_POOL_BULLET FT_FALCO_POOL_BULLET_BASE.getSub()
#define FT_FALCO_POOL_ILLUSION_BASE static_cast<ftFalcoIllusionLevel&>(m_pools)
#define FT_FALCO_POOL_ILLUSION FT_FALCO_POOL_ILLUSION_BASE.getSub()
#define FT_FALCO_POOL_LAND_MASTER_BASE static_cast<ftFalcoLandMasterLevel&>(m_pools)
#define FT_FALCO_POOL_LAND_MASTER FT_FALCO_POOL_LAND_MASTER_BASE.getSub()

#define FT_FALCO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftFalcoArticleActivator;
template <> struct ftFalcoArticleActivator<wnFalcoBlaster> {
    static bool activate(wnFalcoBlaster* weapon, soModuleAccesser* acc) { return ftFalco::activeArticle(weapon, acc); }
};
template <> struct ftFalcoArticleActivator<wnFalcoBlasterBullet> {
    static bool activate(wnFalcoBlasterBullet* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftFalcoTransactor::getInstance()->activeArticle2(weapon, acc, 0x41, etcResId, 0x14000A);
    }
};
template <> struct ftFalcoArticleActivator<wnFalcoIllusion> {
    static bool activate(wnFalcoIllusion* weapon, soModuleAccesser* acc) { return ftFalco::activeArticle1(weapon, acc); }
};
template <> struct ftFalcoArticleActivator<wnFoxLandMaster> {
    static bool activate(wnFoxLandMaster* weapon, soModuleAccesser* acc) { return ftFalco::activeArticle2(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftFalcoArticleActivator<wnFalcoBlaster> >(static_cast<ftFalcoBlasterLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftFalcoArticleActivator<wnFalcoBlasterBullet> >(static_cast<ftFalcoBulletLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftFalcoArticleActivator<wnFalcoIllusion> >(static_cast<ftFalcoIllusionLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftFalcoArticleActivator<wnFoxLandMaster> >(static_cast<ftFalcoLandMasterLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_FALCO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftFalcoBlasterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftFalcoBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftFalcoIllusionLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftFalcoLandMasterLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_FALCO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftFalcoBlasterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftFalcoBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftFalcoIllusionLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftFalcoLandMasterLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_FALCO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_FALCO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the article; the unused slots accept anything.
template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnFalcoBlaster>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnFalcoBlasterBullet>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnFalcoIllusion>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnFoxLandMaster>(article, WN_ARTICLE_SLOT_TAGS);
    FT_FALCO_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftFalcoArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
