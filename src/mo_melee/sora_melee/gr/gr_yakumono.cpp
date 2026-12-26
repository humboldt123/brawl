#define GR_YAKUMONO_UNIT
#define SO_COLLISION_ATTACK_DATA_SETOFF_BITS
#define SO_DAMAGE_USER_DTOR
#define YK_STAGE_INLINE
#define SO_COLLISION_GROUP_ALIGNED
#define SO_AREA_ENVIROMENT_ELEMENT_CHECKER_IMPL_CT
#define SO_GIMMICK_EVENT_PRESENTER_INLINE
#define SO_GIMMICK_EVENT_OBSERVER_INLINE
#include <types.h>
#include <ft/ft_manager.h>
#include <gf/gf_memory_util.h>
#include <gr/gr_yakumono.h>
#include <so/so_gimmick_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yk_normal.h>

// MATCH-ONLY: reserves the first 0xC-byte DestructorChain slot in .bss so ykAreaNormal ctor 3 matches original .bss offsets
template soArray<soCollisionAttackAbsolute>& getNullArray<soCollisionAttackAbsolute>();

template <s32 NumInstances, s32 NumLogs, typename Checker, typename T>
class soAreaModuleBuildConfig {
public:
    typedef T ModuleType;
    typedef Checker CheckerType;
};

template <typename BC>
class soAreaModuleBuilder;

template <s32 NumInstances, s32 NumLogs, typename Checker, typename T>
class soAreaModuleBuilder<soAreaModuleBuildConfig<NumInstances, NumLogs, Checker, T> > {
    u32 m_unused;
    T m_module;
    Checker m_checker;
    soArrayVector<soAreaContactLog, NumLogs> m_contactLogs;
    soArrayVector<soAreaInstance, NumInstances> m_instances;

public:
    soAreaModuleBuilder(soModuleAccesser* acc, u8 areaCategory, soEventObserverRegistrationDesc* regDesc)
        : m_module(acc, areaCategory, &m_instances, &m_contactLogs, &m_checker, &getNullArray<soAreaWind>(), regDesc, -1),
          m_checker(), m_contactLogs(), m_instances() { }
    T* getModule() { return &m_module; }
};

inline void gfMemClear(void* dest, size_t count) {
    gfMemFill(dest, 0, count);
}

struct soCollisionHitModuleBuildConfigNull { };

struct ykEmptyNullAttackBuilder {
    ykEmptyNullAttackBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*) { }
};

struct ykEmptyNullHitBuilder {
    ykEmptyNullHitBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*) { }
};

template <class TAttackConfig>
struct ykAttackStorage {
    typedef TAttackConfig Type;
    static soCollisionAttackModule* getModule(Type& config) { return &config.m_attackModule; }
};

template <>
struct ykAttackStorage<soCollisionAttackModuleBuildConfigNull> {
    typedef ykEmptyNullAttackBuilder Type;
    static soCollisionAttackModule* getModule(Type&) {
        return reinterpret_cast<soCollisionAttackModule*>(g_soCollisionAttackModuleNull);
    }
};

template <class THitConfig>
struct ykHitStorage;

template <>
struct ykHitStorage<soCollisionHitModuleBuildConfigNull> {
    enum { HitGroupNum = 0 };
    typedef ykEmptyNullHitBuilder Type;
    static void* getModule(Type&) { return g_soCollisionHitModuleNull; }
};

template <soCollision::Category Cat, u32 P, u32 G, class M, u32 Mask, bool b1>
struct ykHitStorage<soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> > {
    enum { HitGroupNum = G };
    typedef soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> Type;
    // MATCH-ONLY: the hit module sits after the three arrays of the build config
    static M* getModule(Type& config) {
        return reinterpret_cast<M*>(reinterpret_cast<u8*>(&config) + sizeof(soArrayVector<soCollisionHitPart, P>) +
                                    sizeof(soArrayVector<soCollisionGroup, G>) +
                                    sizeof(soArrayVector<soCollisionHitGroup, G>));
    }
};

template <>
class ykDamageModuleBuilder<0> {
    u32 m_unused;
    ykDamageModuleImpl m_damageModule;

public:
    ykDamageModuleBuilder(soModuleAccesser* moduleAccesser, void* unk, soEventObserverRegistrationDesc* registrationDesc)
        : m_damageModule(moduleAccesser, &getNullArray<soDamage>(), unk, getNullTransactor(), registrationDesc) { }
    ykDamageModuleImpl* getModule() { return &m_damageModule; }

private:
    static soDamageTransactor* getNullTransactor() {
        static soDamageTransactorNull sNull;
        return &sNull;
    }
};

template <class TAttackConfig, class THitConfig, class TAreaConfig>
class ykAreaNormal : public Yakumono, public soGimmickEventObserver {
    typename ykAttackStorage<TAttackConfig>::Type m_attackConfig;
    typename ykHitStorage<THitConfig>::Type m_hitConfig;
    ykDamageModuleBuilder<ykHitStorage<THitConfig>::HitGroupNum> m_damageBuilder;
    soAreaModuleBuilder<TAreaConfig> m_areaBuilder;
    soEventUnitWithWorkArea<soGimmickEventObserver, 8> m_eventUnit;

public:
    ykAreaNormal(ykInitInfo* info)
        : Yakumono(info, "ykAreaNormal", ykAttackStorage<TAttackConfig>::getModule(m_attackConfig),
                   ykHitStorage<THitConfig>::getModule(m_hitConfig), m_damageBuilder.getModule(),
                   m_areaBuilder.getModule(), g_soSoundModuleNull),
          soGimmickEventObserver(-1, -1),
          m_attackConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                         ykGetObserverRegistrationDesc()),
          m_hitConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                      ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()),
          m_areaBuilder(&moduleAccesser, soAreaData::Category_Yakumono, ykGetObserverRegistrationDesc()),
          m_eventUnit(static_cast<soEventManager&>(moduleAccesser.getEventManageModule()).getManageId(), 3) {
        soGimmickEventObserver::addObserver(
            static_cast<soEventManager&>(moduleAccesser.getEventManageModule()).getManageId(), -1);
        static_cast<soAreaModule*>(m_areaBuilder.getModule())
            ->addArea(static_cast<ykAreaData*>(info->m_work)->m_areaDataSet);
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }

    virtual ~ykAreaNormal() { }

    virtual void notifyEventGimmick(soGimmickEventArgs* eventInfo, int* taskId) {
        m_ground->onGimmickEvent(eventInfo, taskId);
    }

    virtual void presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID) {
        soGimmickEventPresenter presenter(
            static_cast<soEventManager&>(moduleAccesser.getEventManageModule()).getManageId(),
            soGimmickEventObserver::m_sendID);
        presenter.presentEventGimmick(eventInfo, &moduleAccesser, sendID);
    }
};

grYakumono::grYakumono(const char* taskName) : grGimmick(taskName), m_yakumono(NULL) { }

grYakumono::~grYakumono() { }

void grYakumono::processUpdate() {
    grGimmick::processUpdate();
    if (m_yakumono != NULL) {
        Vec3f pos;
        pos = getPos();
        m_yakumono->setPos(&pos);
        float scale = getScale().m_x;
        m_yakumono->setScale(scale);
    }
}

void grYakumono::setYakumono(Yakumono* yakumono) {
    m_yakumono = yakumono;
    yakumono->m_connectedTask = this;
    gfTask* task = m_attachedTask;
    if (task == NULL) {
        m_attachedTask = yakumono;
    } else {
        while (task->m_nextTask != NULL) {
            task = task->m_nextTask;
        }
        task->m_nextTask = yakumono;
    }
}

void grYakumono::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_yakumono->getDamage();
}

void grYakumono::clearAttackerInfo() {
    m_yakumono->clearAttackerInfo();
}

void grYakumono::onInflict(const soCollisionLog* collisionLog, u32 unk2, float power) { }

void grYakumono::onInflictEach(soCollisionLog* collisionLog, float power) { }

void grYakumono::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) { }

void grYakumono::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
}

s8 grYakumono::getPlayerNumber(int* unk1) {
    int taskId = *unk1;
    ftManager* manager = ftManager::getInstance();
    int entryId = manager->getEntryIdFromTaskId(taskId, NULL);
    if (entryId == -1) {
        return -1;
    }
    int playerNo = manager->getPlayerNo(entryId);
    s8 result = -1;
    if (playerNo < 4) {
        result = playerNo;
    }
    return result;
}

bool grYakumono::isSubFighter(int* unk1) {
    ftManager* manager = ftManager::getInstance();
    int entryId = manager->getEntryIdFromTaskId(*unk1, NULL);
    if (entryId == -1) {
        return false;
    }
    Fighter* subFighter = manager->getSubFighter(entryId);
    if (subFighter == NULL) {
        return false;
    }
    return *unk1 == subFighter->m_taskId;
}

int grYakumono::getPlayerNumber(grCollStatus* collStatus) {
    int taskId = gfTask::getTask(collStatus->m_taskId)->m_taskId;
    ftManager* manager = ftManager::getInstance();
    int entryId = manager->getEntryIdFromTaskId(taskId, NULL);
    if (entryId == -1) {
        return -1;
    }
    int playerNo = manager->getPlayerNo(entryId);
    s8 result = -1;
    if (playerNo < 4) {
        result = playerNo;
    }
    return result;
}

void grYakumono::setValid(u32 unk1) {
    Ground::setValid(unk1);
    if (unk1 == 1) {
        enableHit(0, 0);
        enableArea();
    }
    if (unk1 == 0) {
        disableHit(0, 0);
        disableAttack(0);
        disableArea();
    }
}

void grYakumono::setValidAttachedEffect(u32 unk1) {
    Ground::setValidAttachedEffect(unk1);
    if (unk1 == 1) {
        enableHit(0, 0);
        enableArea();
    }
    if (unk1 == 0) {
        disableHit(0, 0);
        disableAttack(0);
        disableArea();
    }
}

bool grYakumono::enableYakumono(u32 unk1) {
    Yakumono* yakumono = m_yakumono;
    if (yakumono == NULL) {
        return false;
    }
    Vec3f pos = getPos();
    yakumono->activate(&pos, -1.0f, 0.0f);
    yakumono->setHitStatus(unk1, 0, 0);
    return true;
}

bool grYakumono::disableYakumono(u32 unk1, u32 unk2) {
    Yakumono* yakumono = m_yakumono;
    if (yakumono == NULL) {
        return false;
    }
    yakumono->setHitStatus(unk1, 3, 0);
    if ((int)unk2 >= 0) {
        yakumono->clearAttack(unk2);
    }
    yakumono->deactivate();
    return true;
}

bool grYakumono::enableHit(u32 unk1, u32 unk2) {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setHitStatus(unk1, 0, unk2);
    return true;
}

bool grYakumono::disableHit(u32 unk1, u32 unk2) {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setHitStatus(unk1, 3, unk2);
    return true;
}

bool grYakumono::disableAttack(u32 unk1) {
    if (m_yakumono == NULL) {
        return false;
    }
    if ((int)unk1 >= 0) {
        m_yakumono->clearAttack(unk1);
    }
    return true;
}

void grYakumono::setSleepAttack(bool isSleep) {
    if (m_yakumono != NULL) {
        m_yakumono->setSleepAttackAll(isSleep);
    }
}

void grYakumono::setSleepHit(bool isSleep) {
    if (m_yakumono != NULL) {
        m_yakumono->setSleepHitAll(isSleep);
    }
}

bool grYakumono::enableArea() {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setAreaEnable(true, 0, -1);
    return true;
}

bool grYakumono::disableArea() {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setAreaEnable(false, 0, -1);
    return true;
}

bool grYakumono::setSleepArea(bool isSleep) {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setAreaSleep(isSleep);
    return true;
}

void grYakumono::setAreaShape(int unk1, float* unk2, float* unk3) {
    if (m_yakumono != NULL) {
        m_yakumono->setAreaShape(unk1, unk2, unk3);
    }
}

bool grYakumono::setTeamYakumonoOwnerId(u32 teamOwnerId) {
    if (m_yakumono == NULL) {
        return false;
    }
    m_yakumono->setTeamOwnerId(teamOwnerId);
    return true;
}

bool grYakumono::setTeamYakumono(u32 teamId, u32 teamOwnerId) {
    Yakumono* yakumono = m_yakumono;
    if (yakumono == NULL) {
        return false;
    }
    yakumono->setTeam(teamId);
    yakumono->setTeamOwnerId(teamOwnerId);
    return true;
}

bool grYakumono::getTeamYakumono(int* team) {
    if (m_yakumono == NULL) {
        return false;
    }
    *team = m_yakumono->getTeam();
    return true;
}

void grYakumono::setOffsetAttack(Vec3f* offsetPos, int index) {
    if (m_yakumono != NULL) {
        m_yakumono->setOffset(offsetPos, index);
    }
}

void grYakumono::setAreaGimmick(soAreaData* areaData, soSet<soAreaData>* areaInit, ykAreaData* data, bool isAttack) {
    gfMemClear(data, sizeof(ykAreaData));
    areaInit->m_elements = areaData;
    areaInit->m_size = 1;
    data->m_areaDataSet = areaInit;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::ScnMdl*>(getModel(0));
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = data;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        AttackConfig;
    typedef soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true>
        HitConfig;
    typedef soAreaModuleBuildConfig<1, 8, soAreaEnviromentElementCheckerImpl, soAreaModuleImpl> AreaConfig;

    Yakumono* yakumono;
    if (data->m_dataGroupNum == 0 && !isAttack) {
        yakumono = new (Heaps::StageInstance)
            ykAreaNormal<soCollisionAttackModuleBuildConfigNull, soCollisionHitModuleBuildConfigNull, AreaConfig>(&info);
    } else if (!isAttack) {
        yakumono = new (Heaps::StageInstance)
            ykAreaNormal<soCollisionAttackModuleBuildConfigNull, HitConfig, AreaConfig>(&info);
    } else if (data->m_dataGroupNum == 0) {
        yakumono = new (Heaps::StageInstance)
            ykAreaNormal<AttackConfig, soCollisionHitModuleBuildConfigNull, AreaConfig>(&info);
    } else {
        yakumono = new (Heaps::StageInstance)
            ykAreaNormal<AttackConfig, HitConfig, AreaConfig>(&info);
    }
    setYakumono(yakumono);
}

void grYakumono::setAttackGimmick(int index, int groupIndex, u32 nodeIndex, AttackData* grAttackData,
                                  AttackDetails* grAttackDetails) {
    soCollisionAttackData attackData;
    grAttackData->m_nodeIndex = nodeIndex;
    setSoCollisionAttackData(&attackData, grAttackData, grAttackDetails);
    m_yakumono->setAttack(index, groupIndex, &attackData);
}

void grYakumono::setSoCollisionAttackData(soCollisionAttackData* attackData, AttackData* grAttackData,
                                          AttackDetails* grAttackDetails) {
    attackData->m_nodeIndex = grAttackData->m_nodeIndex;
    attackData->m_power = grAttackData->m_power;
    attackData->m_vector = grAttackData->m_vector;
    attackData->m_reactionEffect = grAttackData->m_reactionEffect;
    attackData->m_reactionFix = grAttackData->m_reactionFix;
    attackData->m_reactionAdd = grAttackData->m_reactionAdd;
    attackData->m_size = grAttackData->m_size;
    attackData->m_offsetPos = grAttackData->m_offsetPos;
    attackData->m_noScale = grAttackData->m_noScale;
    attackData->m_attribute = grAttackData->m_attribute;
    attackData->m_isSetOffOn = grAttackData->m_isSetOffOn;
    attackData->m_noSetOffThru = grAttackData->m_noSetOffThru;
    attackData->m_soundLevel = grAttackData->m_soundLevel;
    attackData->m_soundAttribute = grAttackData->m_soundAttribute;
    attackData->m_lrCheck = soCollisionAttackData::Lr_Check_Pos;
    attackData->m_shapeType = grAttackData->m_shapeType;
    attackData->m_subShield = 1;
    attackData->m_targetSituation = 0;
    attackData->m_targetSituation |= (grAttackData->m_targetSituationAir ? soCollision::SITUATION_MASK_AIR : 0);
    attackData->m_targetSituation |= ((u8)grAttackData->m_targetSituationGround ? soCollision::SITUATION_MASK_GROUND : 0);
    attackData->m_isDirect = false;
    attackData->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attackData->m_targetLr = 0;
    attackData->m_isShieldable = true;
    attackData->m_isReflectable = false;
    attackData->m_targetPart = soCollision::PART_MASK_ALL;
    attackData->m_isAbsorbable = false;
    attackData->m_serialHitFrame = grAttackData->m_serialHitFrame;
    attackData->m_slipChance = 0.0f;
    attackData->m_isInvalidInvincible = false;
    attackData->m_isInvalidXlu = false;
    attackData->m_isCatch = false;
    attackData->m_noTeam = false;
    attackData->m_noHitStop = false;
    attackData->m_noEffect = false;
    attackData->m_noTransaction = false;
    attackData->m_hitStopFrame = 1.0f;
    attackData->m_hitStopDelay = 1.0f;
    attackData->m_region = soCollisionAttackData::Region_None;
    if (grAttackDetails != NULL) {
        attackData->m_targetCategory = grAttackDetails->m_targetCategory;
        attackData->m_targetSituation |= (grAttackDetails->m_targetSituationODD ? soCollision::SITUATION_MASK_ODD : 0);
        attackData->m_lrCheck = grAttackDetails->m_lrCheck;
        attackData->m_hitStopFrame = grAttackDetails->m_hitStopFrame;
    }
}

void grYakumono::setAttackSize(int index, float size) {
    m_yakumono->setAttackSize(index, size);
}

void grYakumono::setAttackTargetCategory(int index, soCollision::CategoryMask categoryMask) {
    m_yakumono->setAttackTargetCategory(index, categoryMask);
}

void grYakumono::setAttackGimmickDetails(soCollisionAttackData* attackData, float size, float tripRate,
                                          float hitstopMultiplier, float sdiMultiplier, int power, Vec3f* offsetPos,
                                          int vector, int reactionEffect, int reactionFix, int reactionAdd,
                                          u32 nodeIndex, soCollision::CategoryMask collisionCategoryMask,
                                          soCollision::SituationMask collisionSituationMask, bool unk1,
                                          soCollision::PartMask collisionPartMask,
                                          soCollisionAttackData::Attribute attribute,
                                          soCollisionAttackData::SoundLevel soundLevel,
                                          soCollisionAttackData::SoundAttribute soundAttr, bool isClankable, bool unk2,
                                          bool unk3, bool isShieldable, bool isReflectable, bool isAbsorbable,
                                          u32 addedShieldDamage, u32 detectionRate, bool unk5, bool ignoreInvincibility,
                                          bool ignoreIntangibility, soCollisionAttackData::LrCheck lrCheck, bool unk6,
                                          bool unk7, bool disableHitstop, bool disableHitGfx, bool disableFlinch,
                                          soCollisionAttackData::Region region, bool isShapeCapsule) {
    if (attackData != NULL) {
        attackData->m_power = power;
        attackData->m_offsetPos = *offsetPos;
        attackData->m_size = size;
        attackData->m_vector = vector;
        attackData->m_reactionEffect = reactionEffect;
        attackData->m_reactionFix = reactionFix;
        attackData->m_reactionAdd = reactionAdd;
        attackData->m_slipChance = tripRate;
        attackData->m_hitStopFrame = hitstopMultiplier;
        attackData->m_hitStopDelay = sdiMultiplier;
        attackData->m_nodeIndex = nodeIndex;
        attackData->m_targetCategory = collisionCategoryMask;
        attackData->m_targetSituation = collisionSituationMask;
        attackData->m_targetLr = unk1;
        attackData->m_targetPart = collisionPartMask;
        attackData->m_attribute = attribute;
        attackData->m_soundLevel = soundLevel;
        attackData->m_soundAttribute = soundAttr;
        attackData->m_setOffOn = isClankable;
        attackData->m_setOffThru = unk2;
        attackData->m_noScale = unk3;
        attackData->m_isShieldable = isShieldable;
        attackData->m_isReflectable = isReflectable;
        attackData->m_isAbsorbable = isAbsorbable;
        attackData->m_subShield = addedShieldDamage;
        attackData->m_serialHitFrame = detectionRate;
        attackData->m_isDirect = unk5;
        attackData->m_isInvalidInvincible = ignoreInvincibility;
        attackData->m_isInvalidXlu = ignoreIntangibility;
        attackData->m_lrCheck = lrCheck;
        attackData->m_isCatch = unk6;
        attackData->m_noTeam = unk7;
        attackData->m_noHitStop = disableHitstop;
        attackData->m_noEffect = disableHitGfx;
        attackData->m_noTransaction = disableFlinch;
        attackData->m_region = region;
        attackData->m_shapeType = isShapeCapsule;
    }
}

// HYPOTHESIS: the three arguments are really soDamage*, soDamageAttackerInfo* and the gimmick's hit record (callers cast
// them to u32); isEnableAttackAttribute likewise takes the addresses of two attribute words.
bool grYakumono::isEnableAttackPersonAttacked(u32 unk1, u32 unk2, u32 unk3) {
    soDamage* damage = reinterpret_cast<soDamage*>(unk1);
    soDamageAttackerInfo* attackerInfo = reinterpret_cast<soDamageAttackerInfo*>(unk2);
    soCollisionHitData::Simple* hit = reinterpret_cast<soCollisionHitData::Simple*>(unk3);
    u8 noTargetFlag = hit->m_noTargetFlag;
    switch (attackerInfo->m_directSoKind) {
        case StageObject_Fighter:
            if (noTargetFlag & 1) {
                return false;
            }
            break;
        case StageObject_Weapon:
            // a weapon's indirect hit (not a direct attack) is refused by flag 8
            if (!damage->m_attackData.m_isDirect && (noTargetFlag & 8)) {
                return false;
            }
            break;
        case StageObject_Enemy:
            if (noTargetFlag & 2) {
                return false;
            }
            break;
        case StageObject_Yakumono:
            if (noTargetFlag & 4) {
                return false;
            }
            break;
        default:
            break;
    }
    u32 damageAttribute = damage->m_attackData.m_attribute;
    u32 hitAttribute = hit->m_attribute;
    return isEnableAttackAttribute(reinterpret_cast<u32>(&damageAttribute), reinterpret_cast<u32>(&hitAttribute));
}

bool grYakumono::isEnableAttackAttribute(u32 unk1, u32 unk2) {
    u32 targetAttr = *reinterpret_cast<u32*>(unk2);
    if (targetAttr == 0) {
        return true;
    }
    return *reinterpret_cast<u32*>(unk1) == targetAttr;
}

void grYakumono::setTransparency(u32 unk1, u32 unk2) {
    grGimmick::setTransparency(unk1, unk2);
    if (unk2 & 2) {
        setSleepAttack(unk1 == 0);
    }
    if (unk2 & 4) {
        setSleepHit(unk1 == 0);
    }
    if (unk2 & 8) {
        setSleepArea(unk1 == 0);
    }
}

void grYakumono::preExit() {
    Ground::preExit();
    if (m_yakumono != NULL) {
        m_yakumono->deactivate();
    }
}

void grYakumono::setSituationODD() {
    m_yakumono->setSituationKind(Situation_ODD);
}
