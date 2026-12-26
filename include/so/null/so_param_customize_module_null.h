#pragma once

// The null object of soParamCustomizeModule.
// Included at the end of the interface's own header, as before; so_null.cpp includes it at its place in the original
// class order (the weak copies come out class by class, the last defined first).

class soParamCustomizeModuleNull : public soParamCustomizeModule {
public:
#ifdef SO_NULL_UNIT
    soParamCustomizeModuleNull() : soParamCustomizeModule(true) { }
#endif
    virtual ~soParamCustomizeModuleNull() { }
    virtual void activate() { }
    virtual void setDefault() { }
    virtual void addCustomize(u8) { }
    virtual void removeCustomize(u8) { }
    virtual bool isCustomize(u32) const { return false; }
    virtual float getAttackPowerMul(void* p1) { return 1.0f; }
    virtual void setAttackPowerMulPattern(float) { }
    virtual float getAttackPowerMulPattern() { return 1.0f; }
    virtual void setAttackPowerMulScale(float) { }
    virtual float getAttackPowerMulScale() { return 1.0f; }
    virtual float getAttackPowerMulArticle() { return 1.0f; }
    virtual float getAttackReactionMul() { return 1.0f; }
    virtual float getWalkSpeedMul() { return 1.0f; }
    virtual int getParamInt(u32, u32) { return 0; }
    virtual float getParamFloat(u32, u32) { return 0.0f; }
    virtual void* getParamIndefinite(u32, u32) { return nullptr; }
};
static_assert(sizeof(soParamCustomizeModuleNull) == 0x8, "Class is the wrong size!");
