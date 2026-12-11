#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define SO_SLOW_GET_INSTANCE_OUT_OF_LINE
#define FT_KINETIC_IMPL_DTOR_INLINE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/ft_owner.h>
#include <ft/robot/ft_robot.h>
#include <so/so_module_hyp.h>
#include <ft/robot/ft_robot_extend_param_accesser.h>
#include <ft/robot/ft_robot_link_event.h>
#include <ft/robot/ft_robot_unk8.h>
#include <ft/robot/ft_robot_status_uniq_process_special_arm_spin.h>
#include <ft/robot/ft_robot_status_uniq_process_final.h>
#include <ft/robot/ft_robot_status_uniq_process_special_beam.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner_attack.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner_start.h>
#include <ft/robot/ft_robot_status_uniq_process_special_gyro.h>
#include <ft/robot/ft_robot_transactor.h>
#include <ac/ac_anim_cmd_impl.h>
#include <it/it_manager.h>
#include <so/link/so_link_event_presenter.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>

#define FT_BC ftRobotBuildConfig
#include <ft/builder/ft_builder_noinline.h>

ftRobotExtendParamAccesser g_ftRobotExtendParamAccesser;

// The fighter and Gyro status translation units each construct their own pair of article tags.
// HYPOTHESIS: their values select the two shared item/article template instances.
static ftRobotUnk8 s_unkTag0(0xff, 0);
static ftRobotUnk8 s_unkTag1(0xff, 1);

ftClassInfoImpl<Fighter_Robot, ftRobot> g_ftClassInfoRobot;

ftRobot::ftRobot(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftRobotBuildConfig>(entryId,
                                        Fighter_Robot,
                                        instHeap,
                                        nwModelInstHeap,
                                        nwMotionInstHeap) {
    m_commonData = g_ftCommonDataAccesser.getData(Fighter_Robot);
    // Register the character-specific status processes in action order (index 6 is unused).
    soStatusUniqProcess* processes[12] = {0};
    processes[0] = &g_ftRobotStatusUniqProcessSpecialBeam;
    processes[1] = &g_ftRobotStatusUniqProcessSpecialArmSpin;
    processes[2] = &g_ftRobotStatusUniqProcessSpecialBurnerStart;
    processes[3] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[4] = &g_ftRobotStatusUniqProcessFinal;
    processes[5] = &g_ftRobotStatusUniqProcessSpecialArmSpin;
    processes[7] = &g_ftRobotStatusUniqProcessSpecialBurner;
    processes[8] = &g_ftRobotStatusUniqProcessSpecialBurnerAttack;
    processes[9] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[10] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[11] = &g_ftRobotStatusUniqProcessSpecialGyro;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 12);

    // HYPOTHESIS: the common data record points at the reflector shape groups (+0xb0); group index 2 is the one added.
    soCollisionReflectorGroupData* reflectors = *reinterpret_cast<soCollisionReflectorGroupData**>(reinterpret_cast<u8*>(m_commonData) + 0xb0);
    m_moduleAccesser->getCollisionReflectorModule().add(reflectors, 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    getPhysicsModule(m_moduleAccesser).unk54(0);
    static_cast<soSlopeModule*>(m_moduleAccesser->m_enumerationStart->m_slopeModule)->setPartNode(0x5D);
    static_cast<soSlopeModule*>(m_moduleAccesser->m_enumerationStart->m_slopeModule)->setInvalidStatus(6);
}

// Emit the event builder and shared resource accesser used by this REL, following
// the existing fighter translation units until their users are reconstructed.
void testBuilder() {
    soInsideEventManageModuleBuilder<ftRobotInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// The original article ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
ftRobotArticleHolder<W>::~ftRobotArticleHolder() { }
template <class W, int N>
ftRobotArticleSubPool<W, N>::~ftRobotArticleSubPool() { }
template <class W, int N, class Base>
inline ftRobotArticlePool<W, N, Base>::~ftRobotArticlePool() { }
template <class W, int N, class Base>
ftRobotArticleHierarchy<W, N, Base>::~ftRobotArticleHierarchy() { }
template ftRobotArticleHolder<wnRobotFinalBeam>::~ftRobotArticleHolder();
template ftRobotArticleSubPool<wnRobotFinalBeam, 1>::~ftRobotArticleSubPool();
template ftRobotArticleHolder<wnRobotGyroHolder>::~ftRobotArticleHolder();
template ftRobotArticleSubPool<wnRobotGyroHolder, 1>::~ftRobotArticleSubPool();
template ftRobotArticlePool<wnRobotGyroHolder, 1, ftRobotFinalBeamPool>::~ftRobotArticlePool();
template ftRobotArticleHolder<wnRobotBeam>::~ftRobotArticleHolder();
template ftRobotArticleSubPool<wnRobotBeam, 1>::~ftRobotArticleSubPool();
template ftRobotArticleSubPool<wnRobotBeam, 2>::~ftRobotArticleSubPool();
template ftRobotArticlePool<wnRobotBeam, 2, ftRobotGyroHolderPool>::~ftRobotArticlePool();
template ftRobotArticleHolder<wnRobotGyro>::~ftRobotArticleHolder();
template ftRobotArticleSubPool<wnRobotGyro, 1>::~ftRobotArticleSubPool();
template ftRobotArticlePool<wnRobotGyro, 1, ftRobotBeamPool>::~ftRobotArticlePool();
template ftRobotArticleHierarchy<wnRobotGyro, 1, ftRobotBeamPool>::~ftRobotArticleHierarchy();
template ftRobotArticleHierarchy<wnRobotFinalBeam, 1, soInstancePoolRoot>::~ftRobotArticleHierarchy();
ftRobotArticleMediator::~ftRobotArticleMediator() { }
ftRobotSelectedArticleMediator::~ftRobotSelectedArticleMediator() { }
ftRobotArticleManageModuleBuilder::~ftRobotArticleManageModuleBuilder() { }
#pragma dont_inline off

soArticleMediator::~soArticleMediator() { }

// Every article is built from the data of the fighter kind; the data lookup is called in the argument list, after the
// descriptor (as in ft_fox.cpp). The Beam holder is out of line (two Beam instances use it); the others are spliced into
// the article manage builder.
#define FT_ROBOT_ARTICLE_HOLDER(SPEC, W, ID, GETTER) \
    template <> SPEC ftRobotArticleHolder<W>::ftRobotArticleHolder(soModuleAccesser* acc) : soInstancePoolRoot(acc), \
        m_instance(ID, ftRobotArticleBuildInfoRef(ftRobotArticleKindInfo(), \
                           static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), \
                   reinterpret_cast<const ftRobotArticleDataAccesser*>(&g_ftCommonDataAccesser)->GETTER( \
                       static_cast<ftKind>(ftRobotArticleKindInfo().getSubKind()), &ftRobotArticleDataTag().get().m_resourceGroup)) { }

FT_ROBOT_ARTICLE_HOLDER(inline, wnRobotGyro, 0, getGyroData)
FT_ROBOT_ARTICLE_HOLDER(, wnRobotBeam, 1, getBeamData)
FT_ROBOT_ARTICLE_HOLDER(inline, wnRobotGyroHolder, 2, getGyroHolderData)
FT_ROBOT_ARTICLE_HOLDER(inline, wnRobotFinalBeam, 3, getFinalBeamData)

ftRobotArticleManageModuleBuilder::ftRobotArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(4, 0), m_mediator(acc),
    m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }

// Emit the indexed accessors used by article deactivation.
#pragma dont_inline on
template wnRobotGyro* ftRobotArticleSubPool<wnRobotGyro, 1>::getInstanceAt(s32);
template wnRobotBeam* ftRobotArticleSubPool<wnRobotBeam, 2>::getInstanceAt(s32);
template wnRobotGyroHolder* ftRobotArticleSubPool<wnRobotGyroHolder, 1>::getInstanceAt(s32);
template wnRobotFinalBeam* ftRobotArticleSubPool<wnRobotFinalBeam, 1>::getInstanceAt(s32);

#pragma dont_inline off

ftRobotUnk8::ftRobotUnk8(int a, int b) : unk0(a), unk4(b) { }

s32 ftRobotArticleMediator::getMediateNum() { return 4; }
void ftRobotArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

void ftRobotArticleMediator::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnRobotGyro* weapon = static_cast<ftRobotArticlePool<wnRobotGyro, 1, ftRobotBeamPool> &>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 2; ++i) {
        wnRobotBeam* weapon = static_cast<ftRobotArticlePool<wnRobotBeam, 2, ftRobotGyroHolderPool> &>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnRobotGyroHolder* weapon = static_cast<ftRobotArticlePool<wnRobotGyroHolder, 1, ftRobotFinalBeamPool> &>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnRobotFinalBeam* weapon = static_cast<ftRobotArticlePool<wnRobotFinalBeam, 1, soInstancePoolRoot> &>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

// The mediator walks a list of 17 article slots (only the first four are used by R.O.B.; the original code has one
// switch case per slot, see wn/wn_article_pool.h for the slot members).
#define FT_ROBOT_UNUSED_SLOTS(value)     WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value)     WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value)     WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value)     WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value)     WN_ARTICLE_UNUSED_SLOT(16, value)

typedef ftRobotArticlePool<wnRobotGyro, 1, ftRobotBeamPool> ftRobotGyroSlotPool;
typedef ftRobotArticlePool<wnRobotBeam, 2, ftRobotGyroHolderPool> ftRobotBeamSlotPool;
typedef ftRobotArticlePool<wnRobotGyroHolder, 1, ftRobotFinalBeamPool> ftRobotGyroHolderSlotPool;
typedef ftRobotArticlePool<wnRobotFinalBeam, 1, soInstancePoolRoot> ftRobotFinalBeamSlotPool;

s32 ftRobotArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftRobotArticleActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftRobotArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<ftRobotGyroSlotPool, ftRobotArticleActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<ftRobotBeamSlotPool, ftRobotArticleActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<ftRobotGyroHolderSlotPool, ftRobotArticleActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<ftRobotFinalBeamSlotPool, ftRobotArticleActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftRobotArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<ftRobotGyroSlotPool>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<ftRobotBeamSlotPool>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<ftRobotGyroHolderSlotPool>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<ftRobotFinalBeamSlotPool>(this, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(false)
    default: return false;
    }
}

void ftRobot::onActivate() {
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000044);
}

void ftRobot::notifyEventOnDamage(soDamage* damage, bool flag, soModuleAccesser* acc) {
    Fighter::notifyEventOnDamage(damage, flag, acc);
}

// Work variables (HYPOTHESIS names, from how the statuses and this class use them):
//   float 0x11000015  Robo Burner fuel (refills on the ground)
//   int   0x10000042  frames left of the Final Smash   int 0x10000043  frames until the next beam volley
//   int   0x10000044  generation counter handed to the beam articles
//   flag  0x12000040  the arm spin partial animation has to be restarted when landing
//   flag  0x12000041  that partial animation is running
//   flag  0x12000042  the Final Smash is active   0x12000043  its beams are firing   0x12000045  volley pending
//   flag  0x12000046  the Final Smash music/camera cue was started   0x12000047  Robo Beam charge does not recover

static soGenerateArticleManageModule& ftRobotGetArticleModule(soModuleAccesser* acc) {
    return *static_cast<soGenerateArticleManageModule*>(acc->m_enumerationStart->m_generateArticleManageModule);
}

void ftRobot::onDeactivate() {
    itManager* items;
    int taskId = m_moduleAccesser->getStageObject().m_taskId;
    items = itManager::getInstance();
    // Remove every item created by this fighter, including its launched Gyro.
    items->removeItem1(taskId);
}

void ftRobot::onStart(int param) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000040);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000041);
    m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfbf, 0), 0x11000015);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000014);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000042);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000043);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000045);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000042);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000043);
    ftRobotGetArticleModule(m_moduleAccesser).removeExist(3, 0);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000046);
    Fighter::onStart(param);
    m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
    ftRobotTransactor::getInstance()->initTransact(m_moduleAccesser);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getEffectModule().removeCommon(0x26);
    m_moduleAccesser->getEffectModule().removeCommon(0x25);
    if ((u32)(param - 4) <= 1) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x12000047);
    } else {
        m_moduleAccesser->getWorkManageModule().offFlag(0x12000047);
    }
}

void ftRobot::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == 1 && acc->getStopModule().isStop() == 0 && acc->getSlowModule().isSkip() == 0) {
        if (!acc->getWorkManageModule().isFlag(0x12000042)) {
            ftRobotTransactor::getInstance()->processUpdateSpecialNTransact(acc);
        }
        updateSpecialHi(acc);
    }
    Fighter::processUpdate();
}

// The Robo Burner fuel refills while standing on the ground.
void ftRobot::updateSpecialHi(soModuleAccesser* acc) {
    if (acc->getSituationModule().getKind() == 0) {
        if (acc->getWorkManageModule().getFloat(0x11000015) < soValueAccesser::getConstantFloat(acc, 0xfbf, 0)) {
            acc->getWorkManageModule().addFloat(soValueAccesser::getConstantFloat(acc, 0xfcc, 0), 0x11000015);
        }
    }
}

void ftRobot::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* acc) {
    if (acc->getStatusModule().getStatusKind() == 0x113) {
        g_ftRobotStatusUniqProcessSpecialArmSpin.setEventCollisionAttack(acc);
    }
}

void ftRobot::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* acc, StageObject* object, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x456:
        if (acc->getWorkManageModule().isFlag(0x12000042)) {
            acc->getControllerModule().setRumble(0xe, 0, false, 8);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, acc, object, unk4);
}

void ftRobot::notifyArticleEventRemove(int unk1, int* unk2) {
    StageObject::notifyArticleEventRemove(unk1, unk2);
}

// HYPOTHESIS: a motion whose data has flag 8 set makes the physics module run its slot 0x4c with 1.
void ftRobot::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* acc) {
    if (static_cast<u8*>(motionData)[1] & 0x8) {
        getPhysicsModule(m_moduleAccesser).unk4C(1);
    }
}

// HYPOTHESIS: layout of the seal record: a kind and a float amount.
struct ftRobotSealInfo {
    s32 kind;
    float amount;
};

void ftRobot::analyzeSeal(void* sealInfo) {
    ftRobotSealInfo* info = static_cast<ftRobotSealInfo*>(sealInfo);
    if (info->kind == 0x3f) {
        s32 generation = (s32)(info->amount / 2.0f);
        m_moduleAccesser->getWorkManageModule().setInt(generation, 0x10000044);
    }
}

void ftRobot::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == 1 && acc->getStopModule().isStop() == 0) {
        if (acc->getSlowModule().isSkip() == 0) {
            if (acc->getWorkManageModule().isFlag(0x12000042)) {
                updateFinal(acc);
            }
            ftRobotTransactor::getInstance()->processUpdateEffectTransact(acc);
        }
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000041) && m_moduleAccesser->getMotionModule().isEndPartial(2)) {
            m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
            m_moduleAccesser->getWorkManageModule().offFlag(0x12000041);
        }
    }
    Fighter::processFixPosition();
}

void ftRobot::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().isFlag(0x12000042)) {
        const soModuleEnumeration* modules = acc->m_enumerationStart;
        soGenerateArticleManageModule& articles = *static_cast<soGenerateArticleManageModule*>(modules->m_generateArticleManageModule);
        modules->m_collisionHitModule->setWhole(2, 0);
        // Damage, capture and related interruptions remove the Final Smash beam.
        switch (statusKind) {
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x6e:
        case 0x6f:
        case 0x70:
        case 0xbd:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xe6:
        case 0xe7:
        case 0xe8:
        case 0xe9:
        case 0xea:
        case 0xeb:
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef:
        case 0xf0:
            articles.removeExist(3, 0);
            acc->getControllerModule().stopRumbleKind(2, 8);
            break;
        default:
            if (articles.isGeneratable(3)) {
                soArticle* beam = articles.generate(3, false, false);
                if (!beam->isNull()) {
                    articles.entry(beam);
                }
            }
            break;
        }
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, acc);
}

// While the gyro is out the arms keep the "holding" animation; landing starts the partial animation of the second hand.
void ftRobot::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* acc) {
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x115:
    case 0x11b:
    case 0x11c:
    case 0x11d:
        if (kind == 2) {
            ftRobotGyroLinkEvent event(0x83d);
            acc->getLinkModule().sendEventNodes(-1, event, 0);
        } else {
            ftRobotGyroLinkEvent event(0x83c);
            acc->getLinkModule().sendEventNodes(-1, event, 0);
        }
        break;
    }
    if (acc->getWorkManageModule().isFlag(0x12000040) && kind == 0) {
        m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
        acc->getMotionModule().addPartialAnimChr(2, 0x1d9, 0x60, 0, 0.0f, 1.0f, 0);
        acc->getWorkManageModule().offFlag(0x12000040);
        acc->getWorkManageModule().onFlag(0x12000041);
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, acc);
}

bool ftRobot::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index) {
    bool result;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        result = false;
    } else {
        switch (cmd->getType()) {
        case ')':
            acc->getVisibilityModule().set(0, 1);
            result = true;
            break;
        default:
            result = Fighter::notifyEventAnimCmd(cmd, acc, index);
            break;
        }
    }
    return result;
}

bool ftRobotArticleActivator<wnRobotBeam>::activate(wnRobotBeam* weapon, soModuleAccesser* acc) {
    u32 resourceId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return ftRobotTransactor::getInstance()->activeArticle1(weapon, acc, resourceId);
}

soArticle* ftRobotArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotGyro> >(static_cast<ftRobotGyroSlotPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotBeam> >(static_cast<ftRobotBeamSlotPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotGyroHolder> >(static_cast<ftRobotGyroHolderSlotPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotFinalBeam> >(static_cast<ftRobotFinalBeamSlotPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

// Shooting only type-checks the article; the unused slots accept anything.
bool ftRobotArticleMediator::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnRobotGyro>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnRobotBeam>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnRobotGyroHolder>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotShoot<wnRobotFinalBeam>(article, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(true)
    default: return false;
    }
}

// The abstract matrix pool still needs its base destructor for derived pools.
#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
#pragma dont_inline off

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

bool ftRobotArticleActivator<wnRobotGyro>::activate(wnRobotGyro* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    const soModuleEnumeration* modules = acc->m_enumerationStart;
    soPostureModule& posture = *modules->m_postureModule;
    soResourceModule& resources = *modules->m_resourceModule;
    s32 founderTaskId = founder.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(),
                     founder.getOwner()->getTeam(), Vec3f(0.0f, 0.0f, 0.0f),
                     posture.getLr(), modules->m_workManageModule->getFloat(0x11000014));
    return true;
}

#include <mt/mt_prng.h>
#include <so/so_value_accesser.h>

// The SDK's team module is opaque. Only these observed virtual slots are used;
// neither view is constructed, and no fields or replacement vtables are emitted.
class ftRobotTeamAbiView {
public:
    virtual ~ftRobotTeamAbiView();
    virtual void reserved0C();
    virtual s32 getTeam(); // +0x10
};
class ftRobotTeamModuleAbiView {
public:
    virtual ~ftRobotTeamModuleAbiView();
    virtual void reserved0C();
    virtual ftRobotTeamAbiView* getTeam(); // +0x10
};
bool ftRobotArticleActivator<wnRobotGyroHolder>::activate(wnRobotGyroHolder* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    (void)founder.getOwner()->getFighterColor();
    const soModuleEnumeration* modules = acc->m_enumerationStart;
    soPostureModule& posture = *modules->m_postureModule;
    void* teamModule = modules->m_teamModule;
    soResourceModule& resources = *modules->m_resourceModule;
    s32 founderTaskId = acc->m_stageObject->m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(),
                     reinterpret_cast<ftRobotTeamModuleAbiView*>(teamModule)->getTeam()->getTeam(),
                     posture.getLr(), Vec3f(0.0f, 0.0f, 0.0f),
                     modules->m_situationModule->getKind());
    return true;
}

bool ftRobotArticleActivator<wnRobotFinalBeam>::activate(wnRobotFinalBeam* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec3f position(0.0f, 0.0f, 0.0f);
    s32 selection = 0;
    if (soValueAccesser::getConstantInt(acc, 0x5DCB, 0) > 1) {
        selection = randi(soValueAccesser::getConstantInt(acc, 0x5DCB, 0));
        if (selection == 0 || selection == 2) {
            acc->getControllerModule().setRumble(2, 0, false, 8);
        }
    }
    const soModuleEnumeration* modules = acc->m_enumerationStart;
    void* teamModule = modules->m_teamModule;
    soResourceModule& resources = *modules->m_resourceModule;
    s32 founderTaskId = acc->m_stageObject->m_taskId;
    s32 count = soValueAccesser::getConstantInt(acc, 0x5DCB, 0);
    s32 team = reinterpret_cast<ftRobotTeamModuleAbiView*>(teamModule)->getTeam()->getTeam();
    u32 resourceId = resources.getResourceIdAccesser()->getEtcResId();
    weapon->activate(founderTaskId, resourceId, team, &position, lr, count, selection);
    return true;
}

// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
ftRobotTransactor* ftRobotTransactor::getInstance() {
    static ftRobotTransactor instance;
    return &instance;
}
#pragma pool_data reset

// Final Smash (Diffusion Beam) driver, run every frame while flag 0x12000042 is set: R.O.B. is invincible, the beam
// article is started once the opening animation raises flag 0x12000044, then the volleys follow until the timer
// (int 0x10000042) runs out.
void ftRobot::updateFinal(soModuleAccesser* acc) {
    soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
    acc->getDamageModule().setReactionMul(soValueAccesser::getConstantFloat(acc, 0xfd4, 0));
    acc->getCollisionHitModule().setWhole(2, 0);
    if (acc->getWorkManageModule().isFlag(0x12000043) && acc->getWorkManageModule().getInt(0x10000042) > 0) {
        acc->getWorkManageModule().subInt(1, 0x10000042);
        soWorkManageModule& timerWork = acc->getWorkManageModule();
        int cueFrames = soValueAccesser::getConstantInt(acc, 0x5dca, 0);
        if (timerWork.getInt(0x10000042) <= cueFrames && !acc->getWorkManageModule().isFlag(0x12000046)) {
            acc->getWorkManageModule().onFlag(0x12000046);
            acc->getEffectModule().reqCommon(0x25, 0.0f);
        }
        if (acc->getWorkManageModule().getInt(0x10000042) == 0) {
            acc->getWorkManageModule().offFlag(0x12000042);
            acc->getWorkManageModule().offFlag(0x12000043);
            acc->getWorkManageModule().offFlag(0x12000045);
            articles.removeExist(3, 0);
            acc->getCollisionHitModule().setWhole(0, 0);
            acc->getEffectModule().removeCommon(0x26);
            acc->getEffectModule().removeCommon(0x25);
            endFinal(true, true, false);
            acc->getControllerModule().stopRumbleKind(2, 8);
        } else if (acc->getWorkManageModule().getInt(0x10000042) == 1) {
            ftRobotGyroLinkEvent event(0x838);
            acc->getLinkModule().sendEventNodes(1, event, 0);
        }
    }
    if (acc->getWorkManageModule().isFlag(0x12000044)) {
        soArticle* beam = articles.generate(3, false, false);
        if (!beam->isNull()) {
            articles.entry(beam);
        }
        acc->getWorkManageModule().offFlag(0x12000044);
        acc->getWorkManageModule().onFlag(0x12000045);
    }
    if (acc->getWorkManageModule().isFlag(0x12000045) && soValueAccesser::getConstantInt(acc, 0x5dcb, 0) > 1) {
        acc->getWorkManageModule().subInt(1, 0x10000043);
        if (acc->getWorkManageModule().getInt(0x10000043) <= 0) {
            ftRobotFinalLinkEvent event(0x839);
            acc->getLinkModule().sendEventNodes(1, event, 0);
            acc->getControllerModule().stopRumbleKind(2, 8);
            if (event.result != 1) {
                acc->getControllerModule().setRumble(2, 0, false, 8);
            }
            m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(acc, 0x5dcc, 0), 0x10000043);
        }
    }
}

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
void fn_120_C48C() {}
} // extern "C"

// TODO: clean up, give variables real names
namespace jj_9E7C {
extern "C" s32 g_soValueVariation;

extern "C" s32 getValueVariation__15soValueAccesserFv() {
    return g_soValueVariation;
}
}

