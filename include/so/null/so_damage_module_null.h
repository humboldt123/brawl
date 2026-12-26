#pragma once

#include <so/damage/so_damage_module_impl.h>
#define soDamageEffectorNull soDamageEffectorNull_header_decl
#include <so/damage/so_damage_effector_null.h>
#undef soDamageEffectorNull

class soDamageEffectorNull : public soDamageEffector {
public:
    soDamageEffectorNull() { }
    virtual ~soDamageEffectorNull() { }
    virtual void reqShake(soModuleAccesser*, int, Vec2f*, soCollisionAttackData*, int) { }
    virtual void reqCommonEffect(float, float, float, soModuleAccesser*, soCollisionAttackData*, soCollisionLog*) { }
    virtual void reqUniqEffect(soModuleAccesser*, int, soCollisionAttackData*) { }
    virtual void reqInvincibleEffect(soModuleAccesser*, const soCollisionLog*) { }
    virtual void reqEffectScreen(float, float, soModuleAccesser*, soCollisionAttackData*) { }
    virtual void reqDamageGroundBeatDownEffect(soModuleAccesser*, Vec2f*) { }
    virtual void reqQuake(float, soModuleAccesser*, int) { }
    virtual void reqStop() { }
    virtual void reqTipEffect(soModuleAccesser*, const soCollisionLog*) { }
};
extern soDamageEffectorNull g_soDamageEffectorNull;

#include <so/damage/so_damage_transactor_null.h>

inline soDamageModule::~soDamageModule() { }

class soDamageModuleNull : public soDamageModule {
public:
    soDamageModuleNull() : soDamageModule(true) { }
    virtual ~soDamageModuleNull() { }
    virtual void activate(float damage) { }
    virtual void deactivate() { }
    virtual void sleep(bool) { }
    virtual void update() { }
    virtual void initDamage(float damage) { }
    virtual void initInfo() { }
    virtual void setInfo() { }
    virtual void storeDamage(soDamage* damage, float addedDamage) { }
    virtual bool check(bool) { return false; }
    virtual float getDamageLr(float posX, float lr, soCollisionAttackModule* attackModule, const soCollisionAttackData* attackData, int index, bool isAbsolute) { return -1.0f; }
    virtual bool setForceDamage(StageObject* stageObject, Vec3f* pos, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) { return false; }
    virtual bool setForceDamage(StageObject* stageObject, int nodeId, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) { return false; }
    virtual bool setForceDamage(StageObject* stageObject, const char* nodeName, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) { return false; }
    virtual void addDamage(float damage, u32 damageIndex) { }
    virtual float getDamage(u32 damageIndex) { return 0.0f; }
    virtual float getReaction(u32 damageIndex) { return 0.0f; }
    virtual float getPowerMax(u32 damageIndex) { return 0.0f; }
    virtual bool checkNoReaction(const void*) { return false; }
    virtual void setNoReactionModeStatus(float, float, int mode) { }
    virtual void setNoReactionMode2nd(float, float, int mode) { }
    virtual void resetNoReactionModeStatus() { }
    virtual void setNoReactionMode(int mode) { }
    virtual void resetNoReactionMode() { }
    virtual void setNoReactionModeAlways(bool) { }
    virtual void setNoReactionModePerfect(bool) { }
    virtual bool isNoReactionModePerfect() { return false; }
    virtual void toTurnDamage() { }
    virtual void leaveTurnDamage() { }
    virtual soDamageLog* getDamageLog() { return 0; }
    virtual void clearDamageLog() { }
    virtual void getAttackerInfo(soDamageAttackerInfo* attackerInfo) { }
    virtual soDamageAttackerInfo* getAttackerInfo() { return 0; }
    virtual void restoreAttackerInfo(soDamageAttackerInfo* attackerInfo) { }
    virtual void clearAttackerInfo() { }
    virtual soDamageEffector* getEffector() {
        return &g_soDamageEffectorNull;
    }
    virtual soDamageTransactor* getTransactor() {
        static soDamageTransactorNull s_transactor;
        return &s_transactor;
    }
    virtual bool isReaction() { return false; }
    virtual bool isCatchCut() { return false; }
    virtual float getCaptureDamage() { return 0.0f; }
    virtual bool isCaptureCut() { return false; }
    virtual bool isCaptureCut(void*) { return false; }
    virtual void setDamageMul(float damageMul) { }
    virtual void setReactionMul(float reactionMul) { }
    virtual void setReactionMul2nd(float reactionMul2nd) { }
    virtual void setDamageLock(bool) { }
    virtual bool isDamageLock() { return false; }
    virtual void heal(float healAmount, u32 damageIndex) { }
    virtual void updateAttackerInfo() { }
};
