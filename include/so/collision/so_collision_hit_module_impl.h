// SHADOW of BrawlHeaders/so/collision/so_collision_hit_module_impl.h: the module builder constructor takes the task category as u8 (MATCH-ONLY, gives the clrlwi of the original)
#pragma once

#include <StaticAssert.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_hit_group.h>
#include <so/so_array.h>
#include <so/event/so_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_null.h>
#include <types.h>

struct soCollisionAttackData;
class soModuleAccesser;
// The hit event observer is complete after this module in the original (the type information order of the sora_enemy
// damage unit); a unit that needs it includes so/collision/so_collision_hit_event_presenter.h.
class soCollisionHitEventObserver;
class soCollisionAttackModule;
class soCollisionLog;

class soCollisionHitModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soCollisionHitModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soCollisionHitModule();
    virtual void activate(float, float, float, u32 collisionIndex, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    // The situation comes before the facing direction: Fighter::onStart evaluates the facing direction first.
    virtual void activate(int taskId, float posX, float scale, u32 situationKind, float lr) SO_INTERFACE_PURE;
    virtual void reset(float, float, u32 collisionIndex, float, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void begin() SO_INTERFACE_PURE;
    virtual void clean() SO_INTERFACE_PURE;
    virtual void sleep(bool) SO_INTERFACE_PURE;
    virtual void add(soSet<soCollisionHitData>*, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void add(soSet<soCollisionHitData::Simple>*, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void resetStatusAll(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void set(u32 collisionHitPartIndex, soCollisionHitData* hitData, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void set(soSet<soCollisionHitData>*, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void set(soSet<soCollisionHitData::Simple>*, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setStatus(u32 collisionHitPartIndex, int status, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setStatusNode(int, int status, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setStatusNodeDefault(int, int status, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setStatusAll(int status, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setWhole(int, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual int getWhole(u32 collisionHitGroupIndex) const SO_INTERFACE_PURE;
    virtual void setCheckCatch(bool, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void update(float posX, float scale, float lr, SituationKind, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void update(float posX, float scale, float lr, SituationKind) SO_INTERFACE_PURE;
    virtual void resetStatusGlobal(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setXluGlobal(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void cancelXluGlobal(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setXluFrameGlobal(int xluFrameGlobal, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setInvincibleGlobal(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void cancelInvincibleGlobal(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setInvincibleFrameGlobal(int invincibleFrameGlobal, bool override, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual int getInvincibleFrameGlobal(u32 collisionHitGroupIndex) const SO_INTERFACE_PURE;
    virtual int getGlobal(u32 collisionHitGroupIndex) const SO_INTERFACE_PURE;
    virtual int getStatus(u32 collisionHitPartIndex, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual int getTotalStatus(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual float getDurabilityMulFromAttackData(soCollisionAttackData* attackData, u32 partId) SO_INTERFACE_PURE;
    virtual int getPartSize(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual u32 getPartHeight(u32 collisionHitPartIndex, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setNoTeam(bool) SO_INTERFACE_PURE;
    virtual void setGlobalOffset(u8, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setMultiSituation(SituationKind situationKind, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void initMultiSituation(u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setOpponentCategory(u32 categoryMask, bool, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void setSelfCategory(soCollision::Category, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void checkLog() SO_INTERFACE_PURE;
    virtual u32 getGroupNum() SO_INTERFACE_PURE;
    virtual bool isReactionFrame() SO_INTERFACE_PURE;
    // The stored s16 frame is returned sign-extended; native callers consume a full int.
    virtual int getReactionFrame() SO_INTERFACE_PURE;
    virtual void setReactionFrame(int reactionFrame) SO_INTERFACE_PURE;
    virtual void setPosX(float posX, u32 collisionGroupIndex) SO_INTERFACE_PURE;
    virtual float getPosX(u32 collisionGroupIndex) SO_INTERFACE_PURE;
    virtual Vec3f getCenterPos(u16 index, u32 collisionHitGroupIndex) SO_INTERFACE_PURE;
    virtual void renderDebug() SO_INTERFACE_PURE;
};
static_assert(sizeof(soCollisionHitModule) == 8, "Class is wrong size!");

class soCollisionHitModuleImpl : public soCollisionHitModule, public soStatusEventObserver, public soAnimCmdEventObserver, public soEventPresenter<soCollisionHitEventObserver> {

public:
    soModuleAccesser* m_moduleAccesser;
#ifdef SO_COLLISION_HIT_MODULE_IMPL_FIELDS
    soArray<soCollisionHitPart>* m_collisionHitPartArray;
    u32 m_hitPartCount;
    soCollision m_collision;
    char _80[8];
    soArray<soCollisionHitGroup>* m_collisionHitGroupArray;
    int m_5c;
    int m_prevTotalStatus;
    short m_reactionFrame;
    u16 unk66_0 : 1;
    u16 m_isSleep : 1;
    u16 unk66_2 : 1;
    u16 unk66_3 : 13;
#else
    char _48[8];
    soCollision m_collision;
    char _80[8];
    soArray<soCollisionHitGroup>* m_collisionHitGroupArray;
    char _92[8];
    short m_reactionFrame;
    char _102[2];
#endif

    virtual ~soCollisionHitModuleImpl();
    virtual void activate(float, float, float, u32 collisionIndex, u32 collisionHitGroupIndex);
    virtual void activate(int taskId, float posX, float scale, u32 situationKind, float lr);
    virtual void reset(float, float, u32 collisionIndex, float, u32 collisionHitGroupIndex);
    virtual void deactivate();
    virtual void begin();
    virtual void clean();
    virtual void sleep(bool);
    virtual void add(soSet<soCollisionHitData>*, u32 collisionHitGroupIndex);
    virtual void add(soSet<soCollisionHitData::Simple>*, u32 collisionHitGroupIndex);
    virtual void resetStatusAll(u32 collisionHitGroupIndex);
    virtual void set(u32 collisionHitPartIndex, soCollisionHitData* hitData, u32 collisionHitGroupIndex);
    virtual void set(soSet<soCollisionHitData>*, u32 collisionHitGroupIndex);
    virtual void set(soSet<soCollisionHitData::Simple>*, u32 collisionHitGroupIndex);
    virtual void setStatus(u32 collisionHitPartIndex, int status, u32 collisionHitGroupIndex);
    virtual void setStatusNode(int, int status, u32 collisionHitGroupIndex);
    virtual void setStatusNodeDefault(int, int status, u32 collisionHitGroupIndex);
    virtual void setStatusAll(int status, u32 collisionHitGroupIndex);
    virtual void setWhole(int, u32 collisionHitGroupIndex);
    virtual int getWhole(u32 collisionHitGroupIndex) const;
    virtual void setCheckCatch(bool, u32 collisionHitGroupIndex);
    virtual void update(float posX, float scale, float lr, SituationKind, u32 collisionHitGroupIndex);
    virtual void update(float posX, float scale, float lr, SituationKind);
    virtual void resetStatusGlobal(u32 collisionHitGroupIndex);
    virtual void setXluGlobal(u32 collisionHitGroupIndex);
    virtual void cancelXluGlobal(u32 collisionHitGroupIndex);
    virtual void setXluFrameGlobal(int xluFrameGlobal, u32 collisionHitGroupIndex);
    virtual void setInvincibleGlobal(u32 collisionHitGroupIndex);
    virtual void cancelInvincibleGlobal(u32 collisionHitGroupIndex);
    virtual void setInvincibleFrameGlobal(int invincibleFrameGlobal, bool override, u32 collisionHitGroupIndex);
    virtual int getInvincibleFrameGlobal(u32 collisionHitGroupIndex) const;
    virtual int getGlobal(u32 collisionHitGroupIndex) const;
    virtual int getStatus(u32 collisionHitPartIndex, u32 collisionHitGroupIndex);
    virtual int getTotalStatus(u32 collisionHitGroupIndex);
    virtual float getDurabilityMulFromAttackData(soCollisionAttackData* attackData, u32 partId);
    virtual int getPartSize(u32 collisionHitGroupIndex);
    virtual u32 getPartHeight(u32 collisionHitPartIndex, u32 collisionHitGroupIndex);
    virtual void setNoTeam(bool);
    virtual void setGlobalOffset(u8, u32 collisionHitGroupIndex);
    virtual void setMultiSituation(SituationKind situationKind, u32 collisionHitGroupIndex);
    virtual void initMultiSituation(u32 collisionHitGroupIndex);
    virtual void setOpponentCategory(u32 categoryMask, bool, u32 collisionHitGroupIndex);
    virtual void setSelfCategory(soCollision::Category, u32 collisionHitGroupIndex);
    virtual void checkLog();
    virtual u32 getGroupNum();
    virtual bool isReactionFrame();
    virtual int getReactionFrame();
    virtual void setReactionFrame(int reactionFrame);
    virtual void setPosX(float posX, u32 collisionGroupIndex);
    virtual float getPosX(u32 collisionGroupIndex);
    virtual Vec3f getCenterPos(u16 index, u32 collisionHitGroupIndex);
    virtual void renderDebug();

    // event2nd is the non-virtual helper from the map (soCollisionHitModuleImpl::event2nd), added by agent/damage
    void event(soCollisionAttackModule* attackModule, void* attackerGlowModule, soCollisionLog* collisionLog, u32 groupIndex);
    void event2nd(soCollisionAttackModule* attackModule, void* attackerGlowModule, soCollisionLog* collisionLog, u32 groupIndex);

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);

    soCollisionHitModuleImpl(soModuleAccesser*, int taskId, gfTask::Category taskCategory, soArray<soCollisionHitPart>*,
            soArray<soCollisionGroup>*, soArray<soCollisionHitGroup>*, soEventObserverRegistrationDesc*, bool);
};
static_assert(sizeof(soCollisionHitModuleImpl) == 104, "Class is wrong size!");

template <soCollision::Category TSelfCategory, u32 TNumParts, u32 TNumGroups, class TCollisionHitModule, u32 TOpponentCategoryMask, bool TBool1>
class soCollisionHitModuleBuildConfig {
    soArrayVector<soCollisionHitPart, TNumParts> m_hitPartArrayVector;
    soArrayVector<soCollisionGroup, TNumGroups> m_collisionGroupArrayVector;
    soArrayVector<soCollisionHitGroup, TNumGroups> m_hitGroupArrayVector;
    TCollisionHitModule m_hitModule;
public:
#ifdef SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
    // BYTES: defined below the class (opt-in): the constructor is generated with the pending template functions, so the
    // weak copies it needs (part constructor, array accessors) follow the owner's destructor, as in the REL that owns them.
    soCollisionHitModuleBuildConfig(soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory,
                                    soEventObserverRegistrationDesc* registrationDesc);
#else
    soCollisionHitModuleBuildConfig(soModuleAccesser* moduleAccesser,
                                    int taskId,
                                    gfTask::Category taskCategory,
                                    soEventObserverRegistrationDesc* registrationDesc) :
                                    m_hitPartArrayVector(TNumParts, soCollisionHitPart(TSelfCategory, TOpponentCategoryMask), 0),
                                    m_collisionGroupArrayVector(TNumGroups, 0),
                                    m_hitGroupArrayVector(TNumGroups, 0),
                                    m_hitModule(moduleAccesser, taskId, taskCategory, &m_hitPartArrayVector, &m_collisionGroupArrayVector, &m_hitGroupArrayVector, registrationDesc, TBool1) {};
#endif
};

#ifdef SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
template <soCollision::Category TSelfCategory, u32 TNumParts, u32 TNumGroups, class TCollisionHitModule, u32 TOpponentCategoryMask, bool TBool1>
soCollisionHitModuleBuildConfig<TSelfCategory, TNumParts, TNumGroups, TCollisionHitModule, TOpponentCategoryMask, TBool1>::soCollisionHitModuleBuildConfig(
    soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory, soEventObserverRegistrationDesc* registrationDesc) :
    m_hitPartArrayVector(TNumParts, soCollisionHitPart(TSelfCategory, TOpponentCategoryMask), 0),
    m_collisionGroupArrayVector(TNumGroups, 0),
    m_hitGroupArrayVector(TNumGroups, 0),
    m_hitModule(moduleAccesser, taskId, taskCategory, &m_hitPartArrayVector, &m_collisionGroupArrayVector, &m_hitGroupArrayVector, registrationDesc, TBool1) { }
#endif

template <class TCollisionHitBuildConfig>
class soCollisionHitModuleBuilder {
    TCollisionHitBuildConfig m_buildConfig;
public:

    soCollisionHitModule* getModule() {
        return &m_buildConfig.m_hitModule;
    };

    soCollisionHitModuleBuilder(soModuleAccesser* moduleAccesser,
                                   int taskId,
                                   u8 taskCategory,
                                   soEventObserverRegistrationDesc* registrationDesc) :
                                   m_buildConfig(moduleAccesser, taskId, (gfTask::Category)taskCategory, registrationDesc) { } ;
};