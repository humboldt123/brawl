// SHADOW of BrawlHeaders/so/collision/so_collision_attack_module_impl.h: the module builder constructor takes the task category as u8 (MATCH-ONLY, gives the clrlwi of the original)
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <mt/mt_vector.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_group.h>
#include <so/collision/so_collision_log.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/event/so_event_presenter.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_array.h>
#ifndef SO_NULL_UNIT // so_null.cpp includes it in its own order
#include <so/team/so_team.h>
#endif
class soTeam;

class soModuleAccesser;
class StageObject;

class soCollisionAttackModule {
public:
    // TODO: Verify parameters
    virtual ~soCollisionAttackModule();
    virtual void activate(float, float lr, int taskId, Vec2f* pos, u32 index, bool);
    virtual void deactivate();
    virtual void begin();
    virtual void clearAll();
    virtual void clear(u32 index);
    virtual void sleep(bool);
    virtual void set(u32 index, u32 groupIndex, soCollisionAttackData* attackData);
    virtual void set(u32 index, u32 groupIndex);
    virtual void setAbsolute(u32 index, u32 groupIndex, soCollisionAttackAbsoluteData* attackData);
    // Target selectors are passed as full-width integers; the hit record
    // stores group/no in narrower fields inside the implementation.
    virtual void hitAbsolute(u32 index, Vec3f* nodeGlobalPos, int targetTaskId, int targetGroup, int targetNo);
    virtual void hitAbsolute(u32 index, int nodeId, int targetTaskId, int targetGroup, int targetNo);
    virtual void hitAbsolute(u32 index, const char* nodeName, int targetTaskId, int targetGroup, int targetNo);
    virtual void setWhole(u32 index, bool);
    virtual bool isAttack(u32 index, bool);
    virtual bool isInvalidInvincible(u32 index, bool);
    virtual bool isInvalidXlu(u32 index, bool);
    virtual void setPower(u32 index, int power, bool);
    virtual void setVector(u32 index, int vector);
    virtual float getSize(u32 index);
    virtual void setSize(u32 index, float size);
    virtual void setTargetCategory(u32 index, soCollision::CategoryMask categoryMask);
    virtual bool setOffset(u32 index, Vec3f* offsetPos);
    virtual bool setOffsetFromNode(u32 index, int node);
    virtual void setNode(u32 index, int node);
    virtual float getBasePower(u32 index, bool);
    virtual float getPower(u32 index, bool);
    virtual u32 getGroup(u32 index);
    virtual int getReactionEffect(u32 index, bool);
    virtual void setReactionEffect(u32 index, int reactionEffect, bool);
    virtual int getReactionFix(u32 index, bool);
    virtual void setReactionFix(u32 index, int reactionFix, bool);
    virtual int getReactionAdd(u32 index, bool);
    virtual void setReactionAdd(u32 index, int reactionAdd, bool);
    virtual float getReactionMul(u32 index);
    virtual void setPosX(u32 index, float posX);
    virtual float getPosX(u32 index, bool);
    virtual float getPosX();
    virtual Vec3f getCenterPos(u32 index, bool);
    virtual float getSpeedX();
    virtual Vec2f getSpeed();
    virtual void setSpeed(Vec2f* speed);
    virtual soCollisionAttackData* getData(u32 index, bool);
    virtual void setPowerMulStatus(float powerMulStatus);
    virtual float getPowerMulStatus();
    virtual void setPowerAddStatus(float powerAddStatus);
    virtual float getPowerSpeedStatus();
    virtual void setPowerSpeedStatus(float powerSpeedStatus);
    virtual void setPowerMul(float powerMul);
    virtual float getPowerMul();
    virtual void setPowerMul2nd(float powerMul2nd);
    virtual float getPowerMul2nd();
    virtual void setReactionMul(float reactionMul);
    virtual float getLr();
    virtual u32 getPartSize();
    virtual void update(Vec2f* pos, float scale, float lr, SituationKind kind, Vec2f* speed);
    virtual void checkLog();
    virtual bool check();
    virtual void refLogGroup(u32 groupIndex, u32 logGroupIndex);
    virtual void unRefLogGroup(u32 groupIndex);
    virtual int isInflict();
    virtual int isInflictStatus();
    virtual void setIndirectInfo(int indirectTaskId, int teamNo);
    virtual int getIndirectTaskId();
    virtual int getIndirectTeamNo();
    virtual soCollision* getCollision();
    virtual void addPastLog(void*, u32, u32 groupIndex);
    virtual void invalidLog(soCollisionLog* collisionLog, u32 groupIndex);
    virtual bool checkRebound(soModuleAccesser* moduleAccesser, StageObject*, const soCollisionLog* collisionLog, float power, float* out1, float* out2);
    virtual void setRestrict(bool isRestrict);
    virtual void renderDebug();
};
static_assert(sizeof(soCollisionAttackModule) == 4, "Class is wrong size!");

class soCollisionAttackModuleImpl : public soCollisionAttackModule, public soStatusEventObserver, public soAnimCmdEventObserver, public soEventPresenter<soCollisionAttackEventObserver> {
public:
    soModuleAccesser* m_moduleAccesser;
    soTeam* m_indirectTeam;
    soArray<soCollisionAttackPart>* m_collisionAttackPart;
    soArray<soCollisionAttackAbsolute>* m_collisionAttackAbsoluteArray;
    Vec2f m_pos;
    Vec2f m_speed;
    float m_powerMulStatus;
    float m_powerAdd;
    float m_powerSpeedStatus;
    float m_powerMul;
    float m_powerMul2nd;
    float m_reactionMul;
    float m_0x60;
    soArray<soCollisionGroup>* m_collisionGroupArray;
    soCollision m_collision;
    char _128[8];
    soCollision::Situation m_situation;
    float m_lr;
    int m_isInflict;
    int m_isInflictStatus;
    int m_indirectTaskId;
    u32 unk9c_0 : 1;
    u32 m_isSleep : 1;
    // HYPOTHESIS: set by begin, cleared by setSpeed.
    u32 unk9c_2 : 1;
    u32 m_isRestrict : 1;
    u32 unk9c_4 : 1;
    u32 unk9c_5 : 1;
    u32 unk9c_6 : 26;

    // TODO: Verify parameters
    virtual ~soCollisionAttackModuleImpl();
    virtual void activate(float, float lr, int taskId, Vec2f* pos, u32 index, bool);
    virtual void deactivate();
    virtual void begin();
    virtual void clearAll();
    virtual void clear(u32 index);
    virtual void sleep(bool);
    virtual void set(u32 index, u32 groupIndex, soCollisionAttackData* attackData);
    virtual void set(u32 index, u32 groupIndex);
    virtual void setAbsolute(u32 index, u32 groupIndex, soCollisionAttackAbsoluteData* attackData);
    virtual void hitAbsolute(u32 index, Vec3f* nodeGlobalPos, int targetTaskId, int targetGroup, int targetNo);
    virtual void hitAbsolute(u32 index, int nodeId, int targetTaskId, int targetGroup, int targetNo);
    virtual void hitAbsolute(u32 index, const char* nodeName, int targetTaskId, int targetGroup, int targetNo);
    virtual void setWhole(u32 index, bool);
    virtual bool isAttack(u32 index, bool);
    virtual bool isInvalidInvincible(u32 index, bool);
    virtual bool isInvalidXlu(u32 index, bool);
    virtual void setPower(u32 index, int power, bool);
    virtual void setVector(u32 index, int vector);
    virtual float getSize(u32 index);
    virtual void setSize(u32 index, float size);
    virtual void setTargetCategory(u32 index, soCollision::CategoryMask categoryMask);
    virtual bool setOffset(u32 index, Vec3f* offsetPos);
    virtual bool setOffsetFromNode(u32 index, int node);
    virtual void setNode(u32 index, int node);
    virtual float getBasePower(u32 index, bool);
    virtual float getPower(u32 index, bool);
    virtual u32 getGroup(u32 index);
    virtual int getReactionEffect(u32 index, bool);
    virtual void setReactionEffect(u32 index, int reactionEffect, bool);
    virtual int getReactionFix(u32 index, bool);
    virtual void setReactionFix(u32 index, int reactionFix, bool);
    virtual int getReactionAdd(u32 index, bool);
    virtual void setReactionAdd(u32 index, int reactionAdd, bool);
    virtual float getReactionMul(u32 index);
    virtual void setPosX(u32 index, float posX);
    virtual float getPosX(u32 index, bool);
    virtual float getPosX();
    virtual Vec3f getCenterPos(u32 index, bool);
    virtual float getSpeedX();
    virtual Vec2f getSpeed();
    virtual void setSpeed(Vec2f* speed);
    virtual soCollisionAttackData* getData(u32 index, bool);
    virtual void setPowerMulStatus(float powerMulStatus);
    virtual float getPowerMulStatus();
    virtual void setPowerAddStatus(float powerAddStatus);
    virtual float getPowerSpeedStatus();
    virtual void setPowerSpeedStatus(float powerSpeedStatus);
    virtual void setPowerMul(float powerMul);
    virtual float getPowerMul();
    virtual void setPowerMul2nd(float powerMul2nd);
    virtual float getPowerMul2nd();
    virtual void setReactionMul(float reactionMul);
    virtual float getLr();
    virtual u32 getPartSize();
    virtual void update(Vec2f* pos, float scale, float lr, SituationKind kind, Vec2f* speed);
    virtual void checkLog();
    virtual bool check();
    virtual void refLogGroup(u32 groupIndex, u32 logGroupIndex);
    virtual void unRefLogGroup(u32 groupIndex);
    virtual int isInflict();
    virtual int isInflictStatus();
    virtual void setIndirectInfo(int indirectTaskId, int teamNo);
    virtual int getIndirectTaskId();
    virtual int getIndirectTeamNo();
    virtual soCollision* getCollision();
    virtual void addPastLog(void*, u32, u32 groupIndex);
    virtual void invalidLog(soCollisionLog* collisionLog, u32 groupIndex);
    virtual bool checkRebound(soModuleAccesser* moduleAccesser, StageObject*, const soCollisionLog* collisionLog, float power, float* out1, float* out2);
    virtual void setRestrict(bool isRestrict);
    virtual void renderDebug();

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);

    void extractAnimCmd(acAnimCmd* command, soCollisionAttackData* attackData, u32* index, u32* groupIndex, soModuleAccesser* moduleAccesser);
    // HYPOTHESIS: the leading byte parameters are general flags passed by value.
    static void extractAnimCmdArg(soGeneralFlag<bool> flag, soModuleAccesser* moduleAccesser, soArrayContractibleTable<const acCmdArgConv>* args, u32* index, u32* groupIndex, soCollisionAttackData* attackData);
    static void extractAnimCmdArg(soGeneralFlag<bool> flag, soModuleAccesser* moduleAccesser, soArrayContractibleTable<const acCmdArgConv>* args, soCollisionAttackData* attackData);

    soCollisionAttackModuleImpl(soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory,
                                soArray<soCollisionAttackPart>*, soArray<soCollisionGroup>*,
                                        soArray<soCollisionAttackAbsolute>*, soEventObserverRegistrationDesc*, bool);
};
static_assert(sizeof(soCollisionAttackModuleImpl) == 160, "Class is wrong size!");

#ifdef YK_STAGE_INLINE
template <u32 N>
struct soCollisionAbsoluteArray {
    typedef soArrayVector<soCollisionAttackAbsolute, N> Type;
};
template <>
struct soCollisionAbsoluteArray<0> {
    typedef soArrayNull<soCollisionAttackAbsolute> Type;
};
#endif

// Opt-in (off by default): the number of collision groups of the build config follows the number of parts (the mine group of
// sora_adv_stage holds 13 groups for 13 parts although its config names one group).
#ifdef YK_ATTACK_GROUPS_PER_PART
#define SO_ATTACK_GROUP_COUNT(parts, groups) (parts)
#else
#define SO_ATTACK_GROUP_COUNT(parts, groups) (groups)
#endif

template <soCollision::Category TCategory, u32 TNumParts, u32 TNumAbsolutes, class TCollisionAttackModule, u32 TNumGroups, bool TBool1, bool TBool2>
class soCollisionAttackModuleBuildConfig {
public: // the stage-side builder (ykNoHitNormal) reaches the members through soCollisionAttackModuleBuilder::getModule()
    soArrayVector<soCollisionAttackPart, TNumParts> m_attackPartArrayVector;
    soArrayVector<soCollisionGroup, SO_ATTACK_GROUP_COUNT(TNumParts, TNumGroups)> m_collisionGroupArrayVector;
#ifdef YK_STAGE_INLINE // HYPOTHESIS: the stage RELs' zero-absolute configs hold an soArrayNull (its default element is a temporary of the call)
    typename soCollisionAbsoluteArray<TNumAbsolutes>::Type m_attackAbsoluteArrayVector;
#else
    soArrayVector<soCollisionAttackAbsolute, TNumAbsolutes> m_attackAbsoluteArrayVector;
#endif
    TCollisionAttackModule m_attackModule;
public:
#ifdef SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS
    // BYTES: defined below the class (opt-in): the constructor is generated with the pending template functions, so the
    // weak copies it needs (part constructor, array accessors) follow the owner's destructor, as in the REL that owns them.
    soCollisionAttackModuleBuildConfig(soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory,
                                       soEventObserverRegistrationDesc* registrationDesc);
#else
    soCollisionAttackModuleBuildConfig(soModuleAccesser* moduleAccesser,
                                       int taskId,
                                       gfTask::Category taskCategory,
                                       soEventObserverRegistrationDesc* registrationDesc) :
                                       m_attackPartArrayVector(TNumParts, soCollisionAttackPart(TCategory, TBool1), 0),
                                       m_collisionGroupArrayVector(SO_ATTACK_GROUP_COUNT(TNumParts, TNumGroups), 0),
#ifdef YK_STAGE_INLINE
                                       m_attackAbsoluteArrayVector(TNumAbsolutes, soCollisionAttackAbsolute(), 0),
#else
                                       m_attackAbsoluteArrayVector(TNumAbsolutes, 0),
#endif
                                       m_attackModule(moduleAccesser, taskId, taskCategory, &m_attackPartArrayVector, &m_collisionGroupArrayVector, &m_attackAbsoluteArrayVector, registrationDesc, TBool2) {};
#endif

};

#ifdef SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS
template <soCollision::Category TCategory, u32 TNumParts, u32 TNumAbsolutes, class TCollisionAttackModule, u32 TNumGroups, bool TBool1, bool TBool2>
soCollisionAttackModuleBuildConfig<TCategory, TNumParts, TNumAbsolutes, TCollisionAttackModule, TNumGroups, TBool1, TBool2>::soCollisionAttackModuleBuildConfig(
    soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory, soEventObserverRegistrationDesc* registrationDesc) :
    m_attackPartArrayVector(TNumParts, soCollisionAttackPart(TCategory, TBool1), 0),
    m_collisionGroupArrayVector(SO_ATTACK_GROUP_COUNT(TNumParts, TNumGroups), 0),
#ifdef YK_STAGE_INLINE
    m_attackAbsoluteArrayVector(TNumAbsolutes, soCollisionAttackAbsolute(), 0),
#else
    m_attackAbsoluteArrayVector(TNumAbsolutes, 0),
#endif
    m_attackModule(moduleAccesser, taskId, taskCategory, &m_attackPartArrayVector, &m_collisionGroupArrayVector, &m_attackAbsoluteArrayVector, registrationDesc, TBool2) { }
#endif

template <class TCollisionAttackBuildConfig>
class soCollisionAttackModuleBuilder {
    TCollisionAttackBuildConfig m_buildConfig;
public:

    soCollisionAttackModule* getModule() {
        return &m_buildConfig.m_attackModule;
    };

    soCollisionAttackModuleBuilder(soModuleAccesser* moduleAccesser,
                                   int taskId,
                                   u8 taskCategory,
                                   soEventObserverRegistrationDesc* registrationDesc) :
                                   m_buildConfig(moduleAccesser, taskId, (gfTask::Category)taskCategory, registrationDesc) { } ;
};
