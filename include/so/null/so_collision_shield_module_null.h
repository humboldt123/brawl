#pragma once

#include <so/collision/so_collision_shield_module_impl.h>

inline soCollisionShieldModule::~soCollisionShieldModule() { }

class soCollisionShieldModuleNull : public soCollisionShieldModule {
public:
    soCollisionShieldModuleNull() { }
    virtual ~soCollisionShieldModuleNull() { }
    virtual void activate(float posX, float scale, float lr, int collisionShieldGroupIndex) { }
    virtual void activate(float posX, float scale, float lr, u32 taskId) { }
    virtual void deactivate() { }
    virtual void begin() { }
    virtual void clean() { }
    virtual void add(soCollisionShieldGroupData*, u32 collisionShieldGroupIndex) { }
    virtual void add(soCollisionReflectorGroupData*, u32 collisionShieldGroupIndex) { }
    virtual void set(u32, soCollisionShieldData*, u32 collisionShieldGroupIndex) { }
    virtual void setReflectorData(soCollisionReflectorData*, u32 collisionShieldGroupIndex) { }
    virtual void update(double, double, double, u32 collisionShieldGroupIndex) { }
    virtual void update(double, double, double) { }
    virtual bool isShield(u32, u32 collisionShieldGroupIndex) { return false; }
    virtual void setStatus(u32, u32, u32) { }
    virtual void setStatusAll(u32, u32) { }
    virtual u8 isTurn(u32 collisionShieldGroupIndex) const { return 0; }
    virtual u8 isFront(u32 collisionShieldGroupIndex) const { return 0; }
    virtual bool isHop(u32 collisionShieldGroupIndex) const { return false; }
    virtual float getHopAngle(u32 collisionShieldGroupIndex) const { return 0.0f; }
    virtual bool isNoHop(u32 collisionShieldGroupIndex) const { return false; }
    virtual void setTurn(bool isTurn, u32 collisionShieldGroupIndex) { }
    virtual void setFront(bool isFront, u32 collisionShieldGroupIndex) { }
    virtual void setHop(float hopAngle, bool isHop, u32 collisionShieldGroupIndex) { }
    virtual float getAttackMul(u32 collisionShieldGroupIndex) const { return 1.0f; }
    virtual float getSpeedMul(u32 collisionShieldGroupIndex) const { return 1.0f; }
    virtual float getLifeMul(u32 collisionShieldGroupIndex) const { return 0.0f; }
    virtual float getAttackLimit(u32 collisionShieldGroupIndex) const { return 0.0f; }
    virtual u8 isNoMBall(u32 collisionShieldGroupIndex) const { return 0; }
    virtual int getPartSize(u32 collisionShieldGroupIndex) const { return 0; }
    virtual u32 getTeam() const { return -1; }
    virtual void checkLog() { }
    virtual bool check() { return false; }
    virtual void renderDebug() { }
    virtual void clearAll() { }
    virtual void clearAll(u32 collisionShieldGroupIndex) { }
    virtual Vec3f getCenterPos(u32, u32 collisionShieldGroupIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual float getLR(u32 collisionShieldGroupIndex) const { return 1.0f; }
    virtual u32 getGroupNum() { return 0; }
    virtual float getPosX(u32 collisionShieldGroupIndex) const { return 0.0f; }
    virtual void setTargetProperty(u32, u32 collisionShieldGroupIndex) { }
};
