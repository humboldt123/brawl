#define WN_EVENT_UNIT_DTOR_INLINE
#define YK_YAKUMONO_PARTS
#define SO_GLOW_MODULE_ATTACK_API
#define WN_SIMPLE_INLINE_TEAM // the constructor expands the team (so_team_impl.h)
#define SO_EVENT_OBSERVER_MANAGE_S16 // the registration keeps the manage id as the s16 the event module returned
#include <yk/yakumono.h>
#include <gr/gr_yakumono.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/team/so_team_module_impl.h>
#include <so/so_heap_module.h>

// MATCH-ONLY: the inline virtuals are defined in reverse of their target order (MWCC emits deferred inlines backwards).
class ykHeapModuleImpl : public soHeapModule {
public:
    ykHeapModuleImpl() : soHeapModule(true) { }
    virtual ~ykHeapModuleImpl() { }
    virtual HeapType getInstanceHeap() const { return Heaps::StageInstance; }
    virtual HeapType getNWModelInstanceHeap() const { return Heaps::StageInstance; }
    virtual HeapType getNWMotionInstanceHeap() const { return Heaps::StageInstance; }
    virtual u32 getSlotNo() const { return 0; }
};
static ykHeapModuleImpl s_heapModule;

// The null instances of the modules a Yakumono does not have (so_null.cpp; named after the constructor slot they fill).
extern char g_soMotionModuleNull[]; // motion
extern char g_soGroundModuleNull[]; // ground
extern char g_soCollisionShieldModuleNull[];
extern char g_soCollisionCatchModuleNull[]; // collision catch
extern char g_soCollisionSearchModuleNull[];
extern char g_soCatchModuleNull[]; // catch
extern char g_soCaptureModuleNull[]; // capture
extern char g_soStopModuleNull[]; // stop
extern char g_soTurnModuleNull[]; // turn
extern char g_soShakeModuleNull[]; // shake
extern char g_soLinkModuleNull[]; // link
extern char g_soVisibilityModuleNull[]; // visibility
extern char g_soControllerModuleNull[]; // controller
extern char g_soCameraModuleNull[]; // camera
extern char g_soWorkManageModuleNull[]; // work manage
extern char g_soDebugModuleNull[];
extern char g_soAnimCmdModuleNull[]; // animation command
extern char g_soStatusModuleNull[]; // status
extern char lbl_27_bss_170[]; // general term decide
extern char g_soSwitchDecideModuleNull[]; // switch decide
extern char g_soKineticModuleNull[]; // kinetic
extern char g_soGenerateArticleManageModuleNull[];
extern char g_soComboModuleNull[]; // combo
extern char g_soTerritoryModuleNull[];
extern char g_soTargetSearchModuleNull[];
extern char g_soPhysicsModuleNull[]; // physics
extern char g_soSlopeModuleNull[]; // slope
extern char g_soShadowModuleNull[]; // shadow
extern char g_soItemManageModuleNull[];
extern char g_soColorBlendModuleNull[]; // color blend
extern char g_soJostleModuleNull[]; // jostle
extern char g_soAbnormalModuleNull[]; // abnormal
extern char g_soSlowModuleNull[]; // slow
extern char g_soReflectModuleNull[];
extern char g_soParamCustomizeModuleNull[]; // param customize
#include <so/so_singleton_concrete.h>
extern soEventObserverRegistrationDesc* lbl_27_data_54C60;

Yakumono::Yakumono(ykInitInfo* info, const char* name, soCollisionAttackModule* attackModule, void* hitModule,
                   void* damageModule, void* areaModule, void* soundModule) :
    StageObject(name, 6, 3, 2, true, NULL),
    soCollisionAttackEventObserver(-1, 0),
    m_ground(info->m_ground),
    m_syncAttackPosX(false),
    m_syncHitPosX(false),
    moduleAccesser(
        this,
        &g_soResourceModuleNull,
        &m_modelModule,
        (soMotionModule*)g_soMotionModuleNull,
        &m_postureModule,
        (soGroundModule*)g_soGroundModuleNull,
        &m_situationModule,
        &m_teamModule,
        attackModule,
        (soCollisionHitModule*)hitModule,
        (soCollisionShieldModule*)g_soCollisionShieldModuleNull,
        (soCollisionShieldModule*)g_soCollisionShieldModuleNull,
        (soCollisionShieldModule*)g_soCollisionShieldModuleNull,
        g_soCollisionCatchModuleNull,
        (soCollisionSearchModule*)g_soCollisionSearchModuleNull,
        (soDamageModule*)damageModule,
        g_soCatchModuleNull,
        g_soCaptureModuleNull,
        (soStopModule*)g_soStopModuleNull,
        g_soTurnModuleNull,
        g_soShakeModuleNull,
        (soSoundModule*)soundModule,
        (soLinkModule*)g_soLinkModuleNull,
        (soVisibilityModule*)g_soVisibilityModuleNull,
        (soControllerModule*)g_soControllerModuleNull,
        (soCameraModule*)g_soCameraModuleNull,
        (soWorkManageModule*)g_soWorkManageModuleNull,
        g_soDebugModuleNull,
        (soAnimCmdModule*)g_soAnimCmdModuleNull,
        (soStatusModule*)g_soStatusModuleNull,
        lbl_27_bss_170,
        g_soSwitchDecideModuleNull,
        (soKineticModule*)g_soKineticModuleNull,
        &m_eventManageModule,
        g_soGenerateArticleManageModuleNull,
        &m_effectModule,
        g_soComboModuleNull,
        (soAreaModule*)areaModule,
        g_soTerritoryModuleNull,
        g_soTargetSearchModuleNull,
        g_soPhysicsModuleNull,
        g_soSlopeModuleNull,
        (soShadowModule*)g_soShadowModuleNull,
        (soItemManageModule*)g_soItemManageModuleNull,
        (soColorBlendModule*)g_soColorBlendModuleNull,
        g_soJostleModuleNull,
        g_soAbnormalModuleNull,
        (soSlowModule*)g_soSlowModuleNull,
        g_soReflectModuleNull,
        &s_heapModule,
        (soParamCustomizeModule*)g_soParamCustomizeModuleNull,
        &m_glowModule),
    m_data(static_cast<ykData*>(info->m_work)),
    m_eventManageModule(&m_eventUnitList),
    m_hitEventUnit(m_eventManageModule.getManageId(), 0),
    m_attackEventUnit(m_eventManageModule.getManageId(), 1),
    m_postureModule(&moduleAccesser, (soArray<soInterpolation<Vec3f> >*)&soSingletonConcrete<soArrayNull<soInterpolation<Vec3f> > >::ms_instance,
                    (soEventObserverRegistrationDesc*)&g_soEventObserverRegistrationDescNull),
    m_team(info->m_unk8),
    m_teamModule(&m_team, &m_team, &m_team, &moduleAccesser, lbl_27_data_54C60),
    m_situationModule(-1, &moduleAccesser, lbl_27_data_54C60),
    m_glowModule(&moduleAccesser) {
    m_moduleAccesser = &moduleAccesser;
    soCollisionAttackEventObserver::addObserverSubS16(m_eventManageModule.getManageId(), *this, -1);
    m_modelModule.setScnMdlExtern(static_cast<nw4r::g3d::ScnMdl*>(info->m_node));
    m_teamModule.setEnableOwnerEvent(false);
}

Yakumono::~Yakumono() { }

void Yakumono::postInitialize() {
    if (m_data->m_dataGroups != NULL) {
        for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
            if (m_data->m_dataGroups[i].m_hitDataSimpleSet != NULL) {
                moduleAccesser.getCollisionHitModule().add(m_data->m_dataGroups[i].m_hitDataSimpleSet, m_data->m_dataGroups[i].m_hitGroupIndex);
            } else if (m_data->m_dataGroups[i].m_hitDataSet != NULL) {
                moduleAccesser.getCollisionHitModule().add(m_data->m_dataGroups[i].m_hitDataSet, m_data->m_dataGroups[i].m_hitGroupIndex);
            }
        }
    }
    moduleAccesser.getSituationModule().setKind(SituationKind(2), false);
}

void Yakumono::activate(Vec3f* pos, float lr, float unk) {
    StageObject::activate(pos, lr, unk, false);
    m_collisionPower = 0.0f;
    SituationKind situationKind = moduleAccesser.getSituationModule().getKind();
    float scale = moduleAccesser.getPostureModule().getScale();
    for (u32 i = 1; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().activate(pos->m_x, scale, lr, (u32)situationKind, i);
    }
    int multiSituation = -1;
    if (situationKind == 0) {
        multiSituation = 2;
    } else if (situationKind == 2) {
        multiSituation = 0;
    }
    for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setMultiSituation((SituationKind)multiSituation, i);
    }
    m_glowModule.setGlowAttack(8);
}

// HYPOTHESIS: the disable notice is a plain gimmick event; the base keeps its constructor protected.
struct ykDisableEventArgs : soGimmickEventArgs {
    ykDisableEventArgs() : soGimmickEventArgs(Gimmick::Event_Disable, 0) { }
};

void Yakumono::deactivate() {
    ykDisableEventArgs args;
    presentEventGimmick(&args, -1);
    StageObject::deactivate(true);
}

void Yakumono::processFixPosition() {
    m_collisionPower = 0.0f;
}

void Yakumono::processPreCollision() {
    StageObject::processPreCollision();
    if (m_syncAttackPosX == true) {
        int partNum = moduleAccesser.getCollisionAttackModule().getPartSize();
        for (int i = 0; i < partNum; i++) {
            if (moduleAccesser.getCollisionAttackModule().isAttack(i, false) == true) {
                soCollisionAttackModule& attackModule = moduleAccesser.getCollisionAttackModule();
                attackModule.setPosX(i, getAttackPosX(i));
            }
        }
    }
    if (m_syncHitPosX == true) {
        int groupNum = moduleAccesser.getCollisionHitModule().getGroupNum();
        for (int i = 0; i < groupNum; i++) {
            soCollisionHitModule& hitModule = moduleAccesser.getCollisionHitModule();
            hitModule.setPosX(getHitPosX(i), i);
        }
    }
}

void Yakumono::renderDebug() { }

void Yakumono::updateNodeSRT() { }

float Yakumono::getAttackPosX(int index) {
    return moduleAccesser.getPostureModule().getPos().m_x;
}

float Yakumono::getHitPosX(int index) {
    return moduleAccesser.getPostureModule().getPos().m_x;
}

void Yakumono::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (!damage->m_attackData.m_noTransaction) {
        m_ground->onDamage(index, damage, attackerInfo);
    }
}

void Yakumono::clearAttackerInfo() {
    moduleAccesser.getDamageModule().clearAttackerInfo();
}

void Yakumono::setAttack(int index, int groupIndex, soCollisionAttackData* attackData) {
    moduleAccesser.getCollisionAttackModule().set(index, groupIndex, attackData);
}

void Yakumono::setAttackSize(int index, float size) {
    moduleAccesser.getCollisionAttackModule().setSize(index, size);
}

void Yakumono::setAttackTargetCategory(int index, soCollision::CategoryMask categoryMask) {
    moduleAccesser.getCollisionAttackModule().setTargetCategory(index, categoryMask);
}

void Yakumono::clearAttackAll() {
    moduleAccesser.getCollisionAttackModule().clearAll();
}

void Yakumono::clearAttack(int index) {
    moduleAccesser.getCollisionAttackModule().clear(index);
}

void Yakumono::setSleepAttackAll(bool sleep) {
    moduleAccesser.getCollisionAttackModule().sleep(sleep);
}

void Yakumono::setSleepHitAll(bool sleep) {
    moduleAccesser.getCollisionHitModule().sleep(sleep);
    moduleAccesser.getDamageModule().sleep(sleep);
}

void Yakumono::setHitStatus(u32 partIndex, int status, u32 groupIndex) {
    moduleAccesser.getCollisionHitModule().setStatus(partIndex, status, groupIndex);
}

void Yakumono::setGlobalOffset(u8 offset, u32 groupIndex) {
    moduleAccesser.getCollisionHitModule().setGlobalOffset(offset, groupIndex);
}

void Yakumono::setOffset(Vec3f* offsetPos, int index) {
    moduleAccesser.getCollisionAttackModule().setOffset(index, offsetPos);
}

void Yakumono::setReactionFrame(int reactionFrame) {
    moduleAccesser.getCollisionHitModule().setReactionFrame(reactionFrame);
}

void Yakumono::setCollisionHitOpponentCategory(int unk1, bool unk2) {
    for (int i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setOpponentCategory(unk1, unk2, i);
    }
}

void Yakumono::setCollisionHitSelfCatagory(soCollision::Category category) {
    for (int i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setSelfCategory(category, i);
    }
}

void Yakumono::setPos(Vec3f* pos) {
    moduleAccesser.getPostureModule().setPos(pos);
}

void Yakumono::setScale(float scale) {
    moduleAccesser.getPostureModule().setScale(scale);
}

void Yakumono::setLr(float lr) {
    moduleAccesser.getPostureModule().setLr(lr);
}

float Yakumono::getDamage() {
    return moduleAccesser.getDamageModule().getDamage(0);
}

void Yakumono::setTeamOwnerId(int teamOwnerId) {
    moduleAccesser.getTeamModule().setTeamOwnerId(teamOwnerId);
}

void Yakumono::setTeam(int teamId) {
    moduleAccesser.getTeamModule().setTeam(teamId, true);
}

int Yakumono::getTeam() {
    return moduleAccesser.getTeamModule().getTeam()->getNo();
}

void Yakumono::setAreaShape(int index, float* unk2, float* unk3) {
    moduleAccesser.getAreaModule().setAreaShape(index, (Vec2f*)unk2, (Vec2f*)unk3);
}

void Yakumono::setAreaSleep(u32 sleep) {
    if (sleep == 1) {
        moduleAccesser.getAreaModule().setWhole(0);
    } else {
        moduleAccesser.getAreaModule().setWhole(1);
    }
}

void Yakumono::setAreaEnable(u32 enable, int index, int unk) {
    if (enable == 1) {
        moduleAccesser.getAreaModule().enableArea(index, true, unk);
    } else {
        moduleAccesser.getAreaModule().enableArea(index, false, unk);
    }
}

int Yakumono::getAreaID(int index) {
    return moduleAccesser.getAreaModule().getAreaId(index);
}

int Yakumono::getEventManageID() {
    return m_eventManageModule.getManageId();
}

void Yakumono::presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID) { }

void Yakumono::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (m_collisionPower < power) {
        m_collisionLog = *collisionLog;
        m_collisionPower = power;
    }
    m_ground->onInflictEach(const_cast<soCollisionLog*>(collisionLog), power);
}

bool Yakumono::notifyEventCollisionAttackCheck(u32 flags) {
    m_ground->onInflict(&m_collisionLog, flags, m_collisionPower);
    m_collisionPower = 0.0f;
    return false;
}

void Yakumono::setSituationKind(int situationKind) {
    moduleAccesser.getSituationModule().setKind((SituationKind)situationKind, true);
    if (situationKind == 7) {
        for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
            moduleAccesser.getCollisionHitModule().initMultiSituation(i);
        }
    }
}

void Yakumono::initHitPosXWork(int unk1, int unk2) { }

void Yakumono::initAttackPosXWork(int unk1, int unk2) { }

int Yakumono::soGetSubKind() {
    return -1;
}

soKind Yakumono::soGetKind() {
    return StageObject_Yakumono;
}

void Yakumono::updatePosture(bool) { }
