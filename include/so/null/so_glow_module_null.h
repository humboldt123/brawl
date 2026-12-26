#pragma once

#include <so/glow/so_glow_module_simple.h>

class soGlowModuleNull : public soGlowModule {
public:
    soGlowModuleNull() : soGlowModule(true) { }
    virtual ~soGlowModuleNull() { }
    virtual void activate() { }
    virtual void setup() { }
    virtual s32 getGlowAttack() { return 0; }
    virtual s32 getGlowAttack(soCollisionAttackData*) { return 0; }
    virtual void setGlowAttack(s32 attack) { }
    virtual bool isGlow() { return false; }
    virtual s32 getGlowDefense() { return 0; }
    virtual s32 getGlowDefense(int) { return 0; }
    virtual void setGlowDefense(s32 defense) { }
    virtual void setGlowPower(float, float, float) { }
    virtual float getGlowPowerEff() { return 0.0f; }
    virtual float getGlowPowerMin() { return 0.0f; }
    virtual float getGlowPowerMax() { return 0.0f; }
    virtual void setGlowAttackMax(int) { }
    virtual int getGlowAttackMax() { return 999; }
    virtual void setGlowAttackAttr(int) { }
    virtual void setGlowAttackRegion(int) { }
    virtual void clearGlowAttackStatus() { }
    virtual void setGlowAttackStatus(int) { }
    virtual void addGlowAttackStatus(int) { }
    virtual int getGlowAttackAdd(soCollisionAttackData*) { return 0; }
    virtual void setWeaponGlowAttack(int) { }
    // HYPOTHESIS: the map lists both names here; the bodies tell which slot returns a value.
    virtual int getWeaponGlowAttack() { return 0; }
    virtual void setWeaponGlowAttackStatus(int) { }
    virtual void setGlowDefenseAttr(int) { }
    virtual float getPower(float power, soCollisionAttackData*, soGlowModule*) { return power; }
    virtual float getPower(float power, soCollisionAttackData*, int) { return power; }
    virtual void setRefLinkNo(s32) { }
    virtual void dbgReport() { }
};
