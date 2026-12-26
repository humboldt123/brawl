// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the null mediator teardown is inlined (as in ft_luigi.cpp).
#define SO_SOUND_3D_GENERATOR_ACCESSER_INLINE_DTOR // BYTES: the articles' sound builder expands this empty teardown (as in ft_sonic.cpp).
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#define FT_GAMEWATCH_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
// These observer lists of the articles call their shared sora_melee destructors (as in ft_luigi.cpp).
#include <so/event/so_event_system.h>
class soStatusEventObserver;
class soAnimCmdEventObserver;
class soLinkEventObserver;
class soArticleEventObserver;
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 32> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <so/anim/so_anim_obj.h>
#include <ft/builder/ft_dol_array_list.h>
// BYTES: this command-pointer vector uses the shared sora_melee destructor.
template <> soArrayVector<ftAnimCmdConvPtr, 313>::~soArrayVector();
#include <ft/ft_class_info_impl.h>
#include <ft/gamewatch/ft_gamewatch.h>
#include <ft/gamewatch/ft_gamewatch_extend_param_accesser.h>
#include <it/it_gen_archive.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/gamewatch/ft_gamewatch_transactor.h>
#include <ft/ft_owner.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>
#include <it/it_manager.h>
#include <so/collision/so_collision_log.h>

template <> soArrayVector<soCollisionHitPart, 4>::~soArrayVector();
template <> soArrayVector<soCollisionAttackPart, 8>::~soArrayVector();
template <> soArrayVector<soStatusUniqProcess*, 4>::~soArrayVector();
#define FT_NO_REFLECTOR_INSTANTIATION
// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftGameWatchBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <ft/builder/ft_builder_article.h>
#include <wn/gamewatch/wn_game_watch_octopus_link_event_collision.h>
#include <so/so_slow.h>

void ftGameWatch::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    if (stageObject->soGetKind() == 2 && stageObject->soGetSubKind() == 0x7a) {
        switch (eventInfo->m_eventKind) {
        case 0x838:
            moduleAccesser->getWorkManageModule().offFlag(0x12000040);
            return;
        case 0x839: {
            wnGameWatchOctopusLinkEventCollision* collision = static_cast<wnGameWatchOctopusLinkEventCollision*>(eventInfo);
            m_moduleAccesser->getStopModule().setHitStop((int)collision->m_power, collision->unkC);
            moduleAccesser->getControllerModule().setRumble(13, 0, false, -1);
            return;
        }
        case 0x83a:
            moduleAccesser->getStatusModule().changeStatusRequest(0x138, moduleAccesser);
            return;
        }
    }
    switch (eventInfo->m_eventKind) {
    case 6:
        moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

void ftGameWatch::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind != prevStatusKind) {
        soGenerateArticleManageModule& articles = moduleAccesser->getGenerateArticleManageModule();
        switch (prevStatusKind) {
        case 0x24:
        case 0x25:
            if (statusKind != 0x24 && statusKind != 0x25) articles.removeExist(6, 0);
            break;
        case 0x29:
            articles.removeExist(6, 0);
            break;
        case 0x2a:
        case 0x2b:
        case 0x2c:
            if (statusKind != 0x2a && statusKind != 0x2b && statusKind != 0x2c) articles.removeExist(6, 0);
            break;
        case 0x33:
        case 0x18:
            if (statusKind != 0x33 && statusKind != 0x18) articles.removeExist(6, 0);
            break;
        case 0x116:
            if (statusKind < 0x11d || statusKind > 0x138) {
                moduleAccesser->getVisibilityModule().setWhole(1);
                articles.removeExist(5, 0);
                endFinal(true, true, false);
            }
            break;
        }
        if (prevStatusKind >= 0x11d && prevStatusKind <= 0x138 && (statusKind < 0x11d || statusKind > 0x138)) {
            moduleAccesser->getWorkManageModule().offFlag(0x12000041);
            moduleAccesser->getVisibilityModule().setWhole(1);
            articles.removeExist(5, 0);
            endFinal(true, true, false);
        }
    }
}

void ftGameWatch::processHit() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == true) {
        int statusKind = moduleAccesser->getStatusModule().getStatusKind();
        if (statusKind >= 0x11d && statusKind < 0x138) {
            Vec3f position = moduleAccesser->getModelModule().getNodeGlobalPosition(14, false);
            float surfaceY;
            if (moduleAccesser->getAreaModule().getEnviromentElementChecker()->testWater((Vec2f*)&position, &surfaceY) == true &&
                !moduleAccesser->getWorkManageModule().isFlag(0x12000041)) {
                Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(0xffff));
                if (moduleAccesser->getSituationModule().getKind() == 0) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x12f, moduleAccesser);
                    moduleAccesser->getWorkManageModule().onFlag(0x12000041);
                } else if (speed.m_y < 0.0f) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x12d, moduleAccesser);
                    moduleAccesser->getWorkManageModule().onFlag(0x12000041);
                }
            }
        }
    }
    Fighter::processHit();
}

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

#pragma dont_inline on
template soCollisionShieldModuleBuilder<ftGameWatchCollisionReflectorBaseModuleBuildConfig>::soCollisionShieldModuleBuilder(soModuleAccesser*, int, gfTask::Category);
template soCollisionShieldModuleBuilder<ftGameWatchCollisionAbsorberModuleBuildConfig>::soCollisionShieldModuleBuilder(soModuleAccesser*, int, gfTask::Category);
#pragma dont_inline off

// The status process instances of the other units of the module.
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialHiStart;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessFinalStart;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialHiFall;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLwCatch;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLwShoot;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalWalk;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalDash;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalRun;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalRunBrake;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalTurn;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalTurnRun;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalLanding;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalSwim;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLw;

// HYPOTHESIS: the turn module's second interface is not declared yet; the constructor calls slot 0x30 of its vtable with 1
// (MATCH-ONLY placeholder virtuals put the called slot where the original has it).
struct ftTurnIface {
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
    virtual void slot10(int arg);
};
static inline void ftTurnModuleCall30(void* module, int arg) {
    static_cast<ftTurnIface*>(module)->slot10(arg);
}

ftGameWatchExtendParamAccesser g_ftGameWatchExtendParamAccesser;

// HYPOTHESIS: the item generation sheets of no stage (0xff) at levels 0 and 1 (as in ft_ike); nothing here reads them.
static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);

ftClassInfoImpl<Fighter_GameWatch, ftGameWatch> g_ftClassInfoGameWatch;

ftGameWatch::ftGameWatch(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftGameWatchBuildConfig>(entryId,
                                         Fighter_GameWatch,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_GameWatch)), m_animObj() {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[39] = {0};
    processes[1] = &g_ftGamewatchStatusUniqProcessSpecialS;
    processes[2] = &g_ftGamewatchStatusUniqProcessSpecialHiStart;
    processes[4] = &g_ftGamewatchStatusUniqProcessFinalStart;
    processes[5] = &g_ftGamewatchStatusUniqProcessSpecialHiFall;
    processes[7] = &g_ftGamewatchStatusUniqProcessSpecialLw;
    processes[8] = &g_ftGamewatchStatusUniqProcessSpecialLwCatch;
    processes[9] = &g_ftGamewatchStatusUniqProcessSpecialLwShoot;
    processes[12] = &g_ftGameWatchStatusUniqProcessFinalWalk;
    processes[13] = &g_ftGameWatchStatusUniqProcessFinalDash;
    processes[14] = &g_ftGameWatchStatusUniqProcessFinalRun;
    processes[15] = &g_ftGameWatchStatusUniqProcessFinalRunBrake;
    processes[16] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[17] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[18] = &g_ftGameWatchStatusUniqProcessFinalTurnRun;
    processes[25] = &g_ftGameWatchStatusUniqProcessFinalLanding;
    processes[26] = &g_ftGameWatchStatusUniqProcessFinalLanding;
    processes[27] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[28] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[29] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[30] = &g_ftGameWatchStatusUniqProcessFinalWalk;
    processes[31] = &g_ftGameWatchStatusUniqProcessFinalDash;
    processes[32] = &g_ftGameWatchStatusUniqProcessFinalRun;
    processes[33] = &g_ftGameWatchStatusUniqProcessFinalRunBrake;
    processes[34] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[35] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[36] = &g_ftGameWatchStatusUniqProcessFinalTurnRun;
    processes[37] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 39);
    // HYPOTHESIS: the common data record (+0x8c) holds a sphere (node index as a float, centre, radius) that is installed as the
    // shape of the absorber (the bucket of Oil Panic), group 0.
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    soCollisionShieldData shape;
    soCollisionShieldGroupData group;
    shape.setOffset(0, sphere[1]);
    shape.setOffset(1, sphere[2]);
    shape.setOffset(2, sphere[3]);
    shape.setOffset(3, sphere[1]);
    shape.setOffset(4, sphere[2]);
    shape.setOffset(5, sphere[3]);
    shape.m_size = sphere[4];
    shape.m_nodeIndex = (u32)sphere[0];
    shape.m_shapeType = 1;
    group.m_flags = 0;
    group.m_shieldDataSet = soSet<soCollisionShieldData>(&shape, 1);
    soCollisionShieldModule& absorber = m_moduleAccesser->getCollisionAbsorberModule();
    absorber.add(&group, 0);
    absorber.setStatus(0, 0, 0);
    ftTurnModuleCall30(m_moduleAccesser->m_enumerationStart->m_turnModule, 1);
}

void ftGameWatch::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
}

void ftGameWatch::analyzeSeal(void* seal) {
    ftOwnerSeal* record = static_cast<ftOwnerSeal*>(seal);
    if (record->m_kind == 0x3d) {
        int count = static_cast<int>(record->m_value / 2.0f);
        m_moduleAccesser->getWorkManageModule().setInt(count, 0x10000046);
    }
}

void ftGameWatch::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != Situation_Air && moduleAccesser->getStatusModule().getStatusKind() != 0x114) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    }
}

void ftGameWatch::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getMotionModule().getKind() == 0x1d6 &&
        !moduleAccesser->getWorkManageModule().isFlag(0x1200003f) &&
        collisionLog->m_taskCategory == 0xa) {
        moduleAccesser->getWorkManageModule().onFlag(0x1200003f);
        Vec3f offset(0.0f, 5.0f, 0.0f);
        Vec3f position = moduleAccesser->getModelModule().getNodeGlobalPosition(0x1d, &offset, false, false);
        float facing = moduleAccesser->getPostureModule().getLr();
        itManager::getInstance()->createItem(&position, facing, static_cast<itKind>(0x40), 0, -1, NULL, 0, 0xffff, 0, 0xffff);
    }
}

// The sausage starts through the transactor with the model resource of the fighter.
// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
bool ftGameWatch::activeArticle(wnGameWatchSausage* weapon, soModuleAccesser* acc) {
    static ftGameWatchTransactor instance;
    u32 mdlResId = acc->getResourceModule().getResourceIdAccesser()->getMdlResId();
    return instance.activeArticle(weapon, acc, mdlResId);
}
#pragma pool_data reset

// The rescue article starts at the position of the fighter with its team and color.
bool ftGameWatch::activeArticle1(wnGameWatchRescue* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f position = acc->getPostureModule().getPos();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), position, fighter.getOwner()->getFighterColor());
    return true;
}

// The parachute starts with the team and color of the fighter.
bool ftGameWatch::activeArticle2(wnGameWatchParachute* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), fighter.getOwner()->getFighterColor());
    return true;
}

// The panel starts with the facing, the selector kept in the work of the fighter and its color.
bool ftGameWatch::activeArticle3(wnGameWatchPanel* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soWorkManageModule& work = acc->getWorkManageModule();
    soPostureModule& posture = acc->getPostureModule();
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), posture.getLr(), work.getInt(0x10000043), fighter.getOwner()->getFighterColor());
    return true;
}

// The oil starts with the team and color of the fighter.
bool ftGameWatch::activeArticle4(wnGameWatchOil* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), fighter.getOwner()->getFighterColor());
    return true;
}

// The octopus starts at the position of the fighter with its facing, a constant and its color.
bool ftGameWatch::activeArticle5(wnGameWatchOctopus* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soPostureModule& posture = acc->getPostureModule();
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), posture.getPos(), posture.getLr(), soValueAccesser::getConstantFloat(acc, 0xdb2, 0), fighter.getOwner()->getFighterColor());
    return true;
}

// The side special weapon starts with the selector kept in the work of the fighter and its color.
bool ftGameWatch::activeArticle6(wnGameWatchNormalWeapon* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soWorkManageModule& work = acc->getWorkManageModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), work.getInt(0x10000045), fighter.getOwner()->getFighterColor());
    return true;
}

// ---- the article holders --------------------------------------------------------------------------------------------
struct ftGameWatchArticleKind : wnArticleKindInfo {
    ftGameWatchArticleKind() {
        kind = 0;
        subKind = Fighter_GameWatch;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (as in ft_dedede.cpp)
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_149844(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Every article of the fighter is built from the data of the fighter kind.
FT_DEFINE_ARTICLE_HOLDER(, wnGameWatchSausage, wnGameWatchSausageData, 0, ftGameWatchArticleKind, fn_27_149844)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchRescue, const wnGameWatchRescueData, 1, ftGameWatchArticleKind, getWeaponData<wnGameWatchRescueData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchParachute, const wnGameWatchParachuteData, 2, ftGameWatchArticleKind, getWeaponData<wnGameWatchParachuteData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchPanel, const wnGameWatchPanelData, 3, ftGameWatchArticleKind, getWeaponData<wnGameWatchPanelData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchOil, const wnGameWatchOilData, 4, ftGameWatchArticleKind, getWeaponData<wnGameWatchOilData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchOctopus, const wnGameWatchOctopusData, 5, ftGameWatchArticleKind, getWeaponData<wnGameWatchOctopusData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchNormalWeapon, const wnGameWatchNormalWeaponData, 6, ftGameWatchArticleKind, getWeaponData<wnGameWatchNormalWeaponData>)

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnGameWatchSausage>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchRescue>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchParachute>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchPanel>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchOil>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchOctopus>::~wnArticleHolder();
template wnArticleHolder<wnGameWatchNormalWeapon>::~wnArticleHolder();
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftGameWatchArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftGameWatchArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftGameWatchArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftGameWatchArticleMediator::~ftGameWatchArticleMediator() { }
#pragma dont_inline off

s32 ftGameWatchArticleMediator::getMediateNum() { return 7; }
void ftGameWatchArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Sausage, 1 Rescue, 2 Parachute, 3 Panel, 4 Oil, 5 Octopus, 6 NormalWeapon (the rest are unused).

#define FT_GAMEWATCH_POOL_SAUSAGE_BASE static_cast<wnArticlePool<wnGameWatchSausage, 5, ftGameWatchRescuePool>&>(m_pools)
#define FT_GAMEWATCH_POOL_SAUSAGE FT_GAMEWATCH_POOL_SAUSAGE_BASE.getSub()
#define FT_GAMEWATCH_POOL_RESCUE_BASE static_cast<wnArticlePool<wnGameWatchRescue, 1, ftGameWatchParachutePool>&>(m_pools)
#define FT_GAMEWATCH_POOL_RESCUE FT_GAMEWATCH_POOL_RESCUE_BASE.getSub()
#define FT_GAMEWATCH_POOL_PARACHUTE_BASE static_cast<wnArticlePool<wnGameWatchParachute, 1, ftGameWatchPanelPool>&>(m_pools)
#define FT_GAMEWATCH_POOL_PARACHUTE FT_GAMEWATCH_POOL_PARACHUTE_BASE.getSub()
#define FT_GAMEWATCH_POOL_PANEL_BASE static_cast<wnArticlePool<wnGameWatchPanel, 1, ftGameWatchOilPool>&>(m_pools)
#define FT_GAMEWATCH_POOL_PANEL FT_GAMEWATCH_POOL_PANEL_BASE.getSub()
#define FT_GAMEWATCH_POOL_OIL_BASE static_cast<wnArticlePool<wnGameWatchOil, 1, ftGameWatchOctopusPool>&>(m_pools)
#define FT_GAMEWATCH_POOL_OIL FT_GAMEWATCH_POOL_OIL_BASE.getSub()
#define FT_GAMEWATCH_POOL_OCTOPUS_BASE static_cast<wnArticlePool<wnGameWatchOctopus, 1, ftGameWatchNormalWeaponPool>&>(m_pools)
#define FT_GAMEWATCH_POOL_OCTOPUS FT_GAMEWATCH_POOL_OCTOPUS_BASE.getSub()
#define FT_GAMEWATCH_POOL_NORMALWEAPON_BASE static_cast<wnArticlePool<wnGameWatchNormalWeapon, 1, soInstancePoolRoot>&>(m_pools)
#define FT_GAMEWATCH_POOL_NORMALWEAPON FT_GAMEWATCH_POOL_NORMALWEAPON_BASE.getSub()

#define FT_GAMEWATCH_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

void ftGameWatchArticleMediator::deactivate() {
    for (s32 i = 0; i < 5; ++i) {
        wnGameWatchSausage* weapon = FT_GAMEWATCH_POOL_SAUSAGE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchRescue* weapon = FT_GAMEWATCH_POOL_RESCUE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchParachute* weapon = FT_GAMEWATCH_POOL_PARACHUTE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchPanel* weapon = FT_GAMEWATCH_POOL_PANEL.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchOil* weapon = FT_GAMEWATCH_POOL_OIL.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchOctopus* weapon = FT_GAMEWATCH_POOL_OCTOPUS.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnGameWatchNormalWeapon* weapon = FT_GAMEWATCH_POOL_NORMALWEAPON.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftGameWatchArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftGameWatchActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftGameWatchArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchSausage, 5, ftGameWatchRescuePool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchRescue, 1, ftGameWatchParachutePool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchParachute, 1, ftGameWatchPanelPool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchPanel, 1, ftGameWatchOilPool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchOil, 1, ftGameWatchOctopusPool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchOctopus, 1, ftGameWatchNormalWeaponPool>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotActiveNum<wnArticlePool<wnGameWatchNormalWeapon, 1, soInstancePoolRoot>, ftGameWatchActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftGameWatchArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchSausage, 5, ftGameWatchRescuePool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchRescue, 1, ftGameWatchParachutePool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchParachute, 1, ftGameWatchPanelPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchPanel, 1, ftGameWatchOilPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchOil, 1, ftGameWatchOctopusPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchOctopus, 1, ftGameWatchNormalWeaponPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotIsGeneratable<wnArticlePool<wnGameWatchNormalWeapon, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftGameWatchArticleActivator;
template <> struct ftGameWatchArticleActivator<wnGameWatchSausage> {
    static bool activate(wnGameWatchSausage* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchRescue> {
    static bool activate(wnGameWatchRescue* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle1(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchParachute> {
    static bool activate(wnGameWatchParachute* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle2(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchPanel> {
    static bool activate(wnGameWatchPanel* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle3(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchOil> {
    static bool activate(wnGameWatchOil* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle4(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchOctopus> {
    static bool activate(wnGameWatchOctopus* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle5(weapon, acc); }
};
template <> struct ftGameWatchArticleActivator<wnGameWatchNormalWeapon> {
    static bool activate(wnGameWatchNormalWeapon* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle6(weapon, acc); }
};

soArticle* ftGameWatchArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchSausage> >(static_cast<wnArticlePool<wnGameWatchSausage, 5, ftGameWatchRescuePool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchRescue> >(static_cast<wnArticlePool<wnGameWatchRescue, 1, ftGameWatchParachutePool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchParachute> >(static_cast<wnArticlePool<wnGameWatchParachute, 1, ftGameWatchPanelPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchPanel> >(static_cast<wnArticlePool<wnGameWatchPanel, 1, ftGameWatchOilPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchOil> >(static_cast<wnArticlePool<wnGameWatchOil, 1, ftGameWatchOctopusPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchOctopus> >(static_cast<wnArticlePool<wnGameWatchOctopus, 1, ftGameWatchNormalWeaponPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchNormalWeapon> >(static_cast<wnArticlePool<wnGameWatchNormalWeapon, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

bool ftGameWatchArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnGameWatchSausage>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnGameWatchRescue>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnGameWatchParachute>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotShoot<wnGameWatchPanel>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotShoot<wnGameWatchOil>(article, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotShoot<wnGameWatchOctopus>(article, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotShoot<wnGameWatchNormalWeapon>(article, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(true)
    default: return false;
    }
}


// FIXME: Test code present only to emit the shared builder functions; delete once ftGameWatch is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftGameWatchInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}



void ftGameWatch::onDeactivate() {
    m_animObj.remove();
    m_animObj.destroy();
}

void* ftGameWatch::getExtendParam() { return reinterpret_cast<u8*>(m_data) + 0x7C; }

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

u8 fn_107_8720(u8* p) { return *(u8*)(p + 0x4); }
void fn_107_A810() {}
void fn_107_B648() {}
int fn_107_BEAC() { return 0x0; }
void fn_107_BFB8() {}
void fn_107_C140() {}
u8 fn_107_C144(u8* p) { return *(u8*)(p + 0x44); }
void fn_107_C14C() {}
void fn_107_C18C() {}
void fn_107_C190() {}
void fn_107_C220() {}
void fn_107_C24C() {}
void fn_107_C250() {}
void fn_107_C254() {}
void fn_107_C258() {}
void fn_107_C25C() {}
void fn_107_C260() {}
void fn_107_C264() {}
void fn_107_C268() {}
void fn_107_C26C() {}
void fn_107_C270() {}
void fn_107_C274() {}
void fn_107_C278() {}
void fn_107_C27C() {}
void fn_107_C280() {}
void fn_107_C284() {}
int fn_107_C288() { return 0x0; }
void fn_107_C290() {}
void fn_107_C294() {}
void fn_107_C298() {}
void fn_107_C29C() {}
void fn_107_C2C8() {}
void fn_107_C2CC() {}
void fn_107_C2D0() {}
void fn_107_C2D4() {}
void fn_107_C2D8() {}
int fn_107_C2DC(u8* p) { return *(int*)(p + 0x110); }
int fn_107_C2F4() { return 0x0; }
void fn_107_C2FC() {}
void fn_107_C300() {}
int fn_107_C304() { return 0x0; }
int fn_107_C30C() { return 0x0; }
void fn_107_C314() {}
void fn_107_C318() {}
void fn_107_C31C() {}
void fn_107_C320() {}
void fn_107_C324() {}
void fn_107_C328() {}
int fn_107_C49C(u8* p) { return *(int*)(p + 0x20); }
int fn_107_C578(u8* p) { return *(int*)(p + 0x18); }
int fn_107_C610(u8* p) { return *(int*)(p + 0x10); }
int fn_107_C6D0() { return 0x0; }
int fn_107_DFFC() { return 0x7; }
void fn_107_EEC8() {}
void fn_107_F5D4() {}
int fn_107_F610() { return 0x8; }
void fn_107_F658() {}
int fn_107_F704() { return 0x0; }
void fn_107_F740() {}
int fn_107_F7EC() { return 0x0; }
void fn_107_F828() {}
int fn_107_F8D4() { return 0x0; }
void fn_107_F910() {}
int fn_107_F9BC() { return 0x0; }
void fn_107_F9F8() {}
int fn_107_FAA4() { return 0x0; }
void fn_107_FAE0() {}
int fn_107_FB8C() { return 0x0; }
void fn_107_FBC8() {}
int fn_107_FC74() { return 0x0; }
void fn_107_FCB0() {}
int fn_107_FD5C() { return 0x0; }

}

// Fighter event thunks: adjust `this` back to the Fighter base, then tail-call the Fighter method.
extern "C" {
void fn_107_FFAC(u8* self, soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) { ((Fighter*)(self - 0x54))->Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4); }
void fn_107_FFB4(u8* self, int statusKind, int prevStatusKind, soStatusData* statusData, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x64))->Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser); }
void fn_107_FFBC(u8* self, SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x70))->Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser); }
void fn_107_FFCC(u8* self, soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xE8))->Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser); }
bool fn_107_10004(u8* self, u32 flags) { return ((Fighter*)(self - 0x7C))->Fighter::notifyEventCollisionAttackCheck(flags); }
void fn_107_1000C(u8* self, float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x7C))->Fighter::notifyEventCollisionAttack(power, collisionLog, moduleAccesser); }
void fn_107_10014(u8* self, int index, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x88))->Fighter::notifyEventChangeCollisionHit(index, moduleAccesser); }
bool fn_107_1001C(u8* self) { return ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShieldCheck(); }
bool fn_107_10034(u8* self) { return ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflectorCheck(); }
bool fn_107_1004C(u8* self) { return ((Fighter*)(self - 0xAC))->Fighter::notifyEventCollisionAbsorberCheck(); }
bool fn_107_1005C(u8* self) { return ((Fighter*)(self - 0xB8))->Fighter::notifyEventCollisionSearchCheck(); }
void fn_107_10064(u8* self, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xB8))->Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser); }
bool fn_107_1006C(u8* self, soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) { return ((Fighter*)(self - 0xC4))->Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3); }
void fn_107_10074(u8* self, BaseItem* item, int unk2, bool unk3, u8 unk4) { ((Fighter*)(self - 0xD0))->Fighter::notifyVisibilityItem(item, unk2, unk3, unk4); }
void fn_107_1007C(u8* self, BaseItem* item, u32 index, bool unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyEjectAttachItem(item, index, unk3); }
void fn_107_10084(u8* self, BaseItem* item, u32 index, bool unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyEjectItem(item, index, unk3); }
void fn_107_1008C(u8* self, BaseItem* item) { ((Fighter*)(self - 0xD0))->Fighter::notifyShootBulletItem(item); }
void fn_107_10094(u8* self, BaseItem* item) { ((Fighter*)(self - 0xD0))->Fighter::notifyDropItem(item); }
void fn_107_1009C(u8* self, BaseItem* item, u32 nodeIndex, int* unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyThrowItem(item, nodeIndex, unk3); }
void fn_107_100A4(u8* self, BaseItem* item, u32 nodeIndex, int* unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyUseItem(item, nodeIndex, unk3); }
void fn_107_100AC(u8* self, BaseItem* item, u32 nodeIndex, u32 attachNodeIndex, bool unk4, bool unk5) { ((Fighter*)(self - 0xD0))->Fighter::notifyAttachItem(item, nodeIndex, attachNodeIndex, unk4, unk5); }
void fn_107_100B4(u8* self, itParam::SizeKind sizeKind, BaseItem* item, u32 nodeIndex, u32 index, bool unk5) { ((Fighter*)(self - 0xD0))->Fighter::notifyHaveItem(sizeKind, item, nodeIndex, index, unk5); }
bool fn_107_100BC(u8* self, BaseItem* item, bool* unk2) { return ((Fighter*)(self - 0xD0))->Fighter::notifyHaveItemPreCheck(item, unk2); }
void fn_107_100C4(u8* self, soDamage* damage, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xE8))->Fighter::notifyEventAddDamage(damage, moduleAccesser); }
void fn_107_100D4(u8* self, float unk1, int unk2) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventPikminFinalAttack(unk1, unk2); }
void fn_107_100DC(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventChangeAdvUnit(); }
void fn_107_100E4(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventBeat(); }
void fn_107_100EC(u8* self, float unk1) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventSetDamage(unk1); }
void fn_107_100F4(u8* self, float unk1, float unk2, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x100))->Fighter::notifyEventTurn(unk1, unk2, moduleAccesser); }
void fn_107_FFC4(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xAC))->Fighter::notifyEventCollisionAbsorber(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
bool fn_107_FFDC(u8* self, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) { return ((Fighter*)(self - 0x48))->Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3); }
void fn_107_10024(u8* self, soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShieldSearch(searchModule, collisionLog, groupIndex, moduleAccesser); }
void fn_107_1002C(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_107_1003C(u8* self, soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflectorSearch(searchModule, collisionLog, groupIndex, moduleAccesser); }
void fn_107_10044(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
} // extern "C"

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
void* fn_107_1F34(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
} // extern "C"
#pragma dont_inline on
soParamAccesser::~soParamAccesser() { }
#pragma dont_inline off
extern "C" {
void* fn_107_3DC4(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_107_4158(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
} // extern "C"
ftKineticEnergyController::~ftKineticEnergyController() { }
// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off
#pragma dont_inline on
soTeam::~soTeam() { }
#pragma dont_inline off
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off
soArticleMediator::~soArticleMediator() { }
extern "C" {
void* fn_107_6800(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* fn_107_6840(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
} // extern "C"

#include <mt/mt_vector.h>
#include <nw4r/ut/ut_algorithm.h>
#include <math.h>
// TODO: clean up, give variables real names
namespace jj_A8D4 {

extern "C" {
int getSpycloak__7ftOwnerCFv(void* owner);
unsigned char getFighterColor__7ftOwnerFv(void* owner);
void create__9soAnimObjFRCQ34nw4r3g3d7ResFileRCQ34nw4r3g3d6ResMdlQ25Heaps8HeapTypePCc(void* self, int* a, int* b, int c, int d);
void set__9soAnimObjFPQ34nw4r3g3d6ScnMdl(void* self, void* target);
void setFrame__9soAnimObjFf(void* self, float value);
extern const float lbl_107_rodata_C;
}

#define DUMMY(n) virtual void d##n() = 0;
#define DUMMY10(p) DUMMY(p##0) DUMMY(p##1) DUMMY(p##2) DUMMY(p##3) DUMMY(p##4) DUMMY(p##5) DUMMY(p##6) DUMMY(p##7) DUMMY(p##8) DUMMY(p##9)

struct Prefix8 {
    unsigned int fields[2];
};

class Inner0 {
public:
    DUMMY10(0)
    virtual int g12() = 0;
};

class Obj0 : public Prefix8 {
public:
    DUMMY(0) DUMMY(1) DUMMY(2) DUMMY(3)
    virtual Inner0* f6() = 0;
    DUMMY(5) DUMMY(6) DUMMY(7) DUMMY(8) DUMMY(9) DUMMY(10)
    virtual int f13(int a, unsigned int b, unsigned int c) = 0;
};

struct Inner2 {
    char pad0[0xE8];
    int unkE8;
};

class Obj4 : public Prefix8 {
public:
    DUMMY10(0) DUMMY(10) DUMMY(11) DUMMY(12)
    virtual Inner2* f15() = 0;
    DUMMY(14) DUMMY(15) DUMMY(16) DUMMY(17) DUMMY(18) DUMMY(19)
    DUMMY10(2) DUMMY10(3) DUMMY10(4)
    DUMMY(50) DUMMY(51) DUMMY(52) DUMMY(53) DUMMY(54) DUMMY(55)
    virtual void f58() = 0;
};

class Obj_C0 {
public:
    DUMMY(0) DUMMY(1) DUMMY(2) DUMMY(3) DUMMY(4)
    virtual int f7() = 0;
};

class Obj8 {
public:
    DUMMY10(0) DUMMY10(1) DUMMY10(2) DUMMY10(3) DUMMY10(4) DUMMY10(5) DUMMY10(6) DUMMY10(7) DUMMY10(8) DUMMY10(9)
    DUMMY(100) DUMMY(101)
    virtual void f104(int v) = 0;
};

class WorkModule {
public:
    DUMMY(0) DUMMY(1) DUMMY(2) DUMMY(3) DUMMY(4)
    virtual void setInt(int value, unsigned int index) = 0;
    DUMMY(6) DUMMY(7) DUMMY(8) DUMMY(9) DUMMY(10) DUMMY(11) DUMMY(12)
    virtual void setFloat(float value, unsigned int index) = 0;
};

struct Modules {
    Obj0* o0;
    Obj4* o4;
    Obj8* o8;
    char pad0C[0x64 - 0x0C];
    WorkModule* work;
    char pad68[0xC0 - 0x68];
    Obj_C0* oC0;
};

struct Accesser {
    char pad0[0xD8];
    Modules* modules;
};

struct FighterPrefix {
    char pad[0x3c];
};

class Fighter : public FighterPrefix {
public:
    DUMMY10(0) DUMMY10(1) DUMMY10(2) DUMMY10(3) DUMMY10(4) DUMMY10(5) DUMMY10(6) DUMMY10(7) DUMMY10(8) DUMMY10(9)
    DUMMY10(10) DUMMY10(11) DUMMY10(12) DUMMY10(13) DUMMY10(14) DUMMY10(15) DUMMY10(16) DUMMY10(17)
    DUMMY(180) DUMMY(181) DUMMY(182) DUMMY(183) DUMMY(184)
    virtual void* getOwner() = 0;
    char pad40[0x60 - 0x40];
    Accesser* accesser;
};

extern "C" void fn_107_A8D4(Fighter* self, int param) {
    Obj4* o4 = self->accesser->modules->o4;
    Accesser* accesser = self->accesser;
    soValueAccesser::getConstantFloat(reinterpret_cast<soModuleAccesser*>(accesser), 0xFB7, 0);
    o4->f58();
    if (getSpycloak__7ftOwnerCFv(self->getOwner()) == 0) {
        unsigned char k = getFighterColor__7ftOwnerFv(self->getOwner());
        if (k != 0xD && k != 0xC) {
            int arr[4];
            Obj0* o0 = accesser->modules->o0;
            arr[3] = o0->f13(o0->f6()->g12(), 4, 0);
            Obj_C0* c0 = accesser->modules->oC0;
            int e8 = accesser->modules->o4->f15()->unkE8;
            arr[0] = e8;
            arr[1] = e8;
            arr[2] = arr[3];
            int c = c0->f7();
            create__9soAnimObjFRCQ34nw4r3g3d7ResFileRCQ34nw4r3g3d6ResMdlQ25Heaps8HeapTypePCc(reinterpret_cast<char*>(self) + 0x1FDBC, &arr[2], &arr[1], c, 0);
            set__9soAnimObjFPQ34nw4r3g3d6ScnMdl(reinterpret_cast<char*>((int)self + 0x1FDBC), accesser->modules->o4->f15());
            setFrame__9soAnimObjFf(reinterpret_cast<char*>((unsigned int)self + 0x1FDBC), (float)k);
        }
    }
    accesser->modules->o8->f104(1);
    WorkModule* work = accesser->modules->work;
    work->setFloat(lbl_107_rodata_C, 0x11000013);
    work->setFloat(lbl_107_rodata_C, 0x21000006);
    work->setInt(0, 0x10000046);
}
}

// TODO: clean up, give variables real names
namespace jj_B198 {


struct Work {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual float getFloat(unsigned long);
    virtual void v13();
    virtual void v14();
    virtual void setFloat(float, unsigned long);
    virtual void v15();
    virtual bool isFlag(unsigned long);
    virtual void onFlag(unsigned long);
};

struct Status {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void change(int, void*);
};

struct Base {
    int a, b;
};

struct Model : Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual Vec3f position(int, Vec3f*, bool, bool);
};

struct Effect {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void create(int, Vec3f*, Vec3f*, float, int, int);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void set(int, float);
};

struct Modules {
    char p0[4];
    Model* model;
    char p1[0x5c];
    Work* work;
    char p2[8];
    Status* status;
    char p3[0x14];
    Effect* effect;
};

struct Access {
    char p[0xd8];
    Modules* modules;
};

extern "C" {
extern const float lbl_107_rodata_0[];
Vec3f* __ct__5Vec3fFfff(Vec3f*, float, float, float);
Vec3f* fn_107_B454(Vec3f*, const void*);
}

extern "C" void fn_107_B198(char* self, float amount, int unused,
                            char* input, int flag, Access* access) {
    const float* c = lbl_107_rodata_0;
    if (flag == 0) {
        Work* work = access->modules->work;
        Status* status = access->modules->status;
        if (work->getFloat(0x11000013) < c[8]) {
            float* param = *(float**)(*(char**)(self + 0x1fdb8) + 0x88);
            float value = amount * param[5];
            if (value > param[7])
                value = param[7];

            work->setFloat(value, 0x11000014);
            work->setFloat(c[1], 0x11000013);
            status->change(0x11a, access);

            Vec3f offset;
            __ct__5Vec3fFfff(&offset, c[3], c[9], c[10]);
            Vec3f pos = access->modules->model->position(0x1d, &offset, 0, 0);
            Vec3f diff;
            Vec3f rot;
            Vec3f tmp;
            Vec3fSub(&diff, &pos, fn_107_B454(&tmp, input + 0x10));

            double x = diff.m_x;
            double y = diff.m_y;
            float angle = atan2(y, x);
            rot.m_x = c[3];
            rot.m_y = c[3];
            rot.m_z = angle;

            float sq = diff.m_z * diff.m_z +
                       (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            float len;
            if ((float)(double)nw4r::ut::Abs(sq) <= c[11])
                len = c[3];
            else
                len = sq * rsqrtf(sq);

            float scale = len / c[0];
            Effect* effect = access->modules->effect;
            Vec3f tmp2;
            effect->create(0x7a, fn_107_B454(&tmp2, input + 0x10),
                           &rot, scale, 0, -1);

            if (work->getFloat(0x11000013) >= c[8] &&
                !work->isFlag(0x1200003d)) {
                work->onFlag(0x1200003d);
                access->modules->effect->set(0x1a, c[3]);
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_B454 {
extern "C" void fn_107_B454(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
}

// TODO: clean up, give variables real names
namespace jj_10054 {
extern "C" void fn_107_B198(void*);

extern "C" void fn_107_10054(void* self) {
    fn_107_B198(reinterpret_cast<u8*>(self) - 0xac);
}
}

