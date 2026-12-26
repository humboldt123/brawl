// Local shadow: the empty customization teardown inlines in weapon owners.
#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soParamCustomizeModule : public soNullable {
public:
    soParamCustomizeModule() : soNullable(false) { }
#if defined(WN_WEAPON_BUILDER) && !defined(WN_PARAM_CUSTOMIZE_INLINE_DTOR)
    // BYTES: not inlined into the derived destructor (weak copy in the article units).
    virtual ~soParamCustomizeModule() __attribute__((never_inline)) { }
#else
    virtual ~soParamCustomizeModule() { }
#endif
    virtual void activate() = 0;
    virtual void setDefault() = 0;
    virtual void addCustomize(u8) = 0;
    virtual void removeCustomize(u8) = 0;
    virtual bool isCustomize(u32) const = 0;
    virtual float getAttackPowerMul(void* p1) = 0; // TODO type, see ftLucarioParamCustomizeModule
    virtual void setAttackPowerMulPattern(float) = 0;
    virtual float getAttackPowerMulPattern() = 0;
    virtual void setAttackPowerMulScale(float) = 0;
    virtual float getAttackPowerMulScale() = 0;
    virtual float getAttackPowerMulArticle() = 0;
    virtual float getAttackReactionMul() = 0;
    virtual float getWalkSpeedMul() = 0;
    virtual int getParamInt(u32, u32) = 0;
    virtual float getParamFloat(u32, u32) = 0;
    virtual void* getParamIndefinite(u32, u32) = 0;
};
static_assert(sizeof(soParamCustomizeModule) == 8, "Class is wrong size!");

class soModuleAccesser;

class soParamCustomizeModuleImpl : public soParamCustomizeModule {
    float m_attackPowerMulPattern;
    float m_attackPowerMulScale;

public:
#ifdef IT_PARAM_CUSTOMIZE_CTOR_OOL
    soParamCustomizeModuleImpl(soModuleAccesser*);
#else
    soParamCustomizeModuleImpl() : m_attackPowerMulPattern(1.0f), m_attackPowerMulScale(1.0f) { }
#endif
#ifdef WN_SIMPLE_UNIT
    // The shared builder passes the module accesser; this module does not store it.
    soParamCustomizeModuleImpl(soModuleAccesser*) : m_attackPowerMulPattern(1.0f), m_attackPowerMulScale(1.0f) { }
#endif
    virtual ~soParamCustomizeModuleImpl() { }
#ifdef SO_PARAM_CUSTOMIZE_IMPL_LATE
    // HYPOTHESIS: declaration order of the original overrides (the weak copies come out in reverse declaration order;
    // the vtable keeps the base's slot order).
    virtual float getAttackPowerMul(void* p1) { return m_attackPowerMulPattern * m_attackPowerMulScale; }
    virtual void setAttackPowerMulPattern(float pattern) { m_attackPowerMulPattern = pattern; }
    virtual float getAttackPowerMulPattern() { return m_attackPowerMulPattern; }
    virtual void setAttackPowerMulScale(float scale) { m_attackPowerMulScale = scale; }
    virtual float getAttackPowerMulScale() { return m_attackPowerMulScale; }
    virtual void activate() { m_attackPowerMulPattern = m_attackPowerMulScale = 1.0f; }
    virtual void setDefault() { }
    virtual void addCustomize(u8) { }
    virtual void removeCustomize(u8) { }
    virtual bool isCustomize(u32) const { return false; }
    virtual float getAttackReactionMul() { return 1.0f; }
    virtual float getWalkSpeedMul() { return 1.0f; }
    virtual int getParamInt(u32, u32) { return 0; }
    virtual float getParamFloat(u32, u32) { return 0.0f; }
    virtual void* getParamIndefinite(u32, u32) { return nullptr; }
    virtual float getAttackPowerMulArticle() { return 1.0f; }
#else
    virtual void activate() { m_attackPowerMulPattern = m_attackPowerMulScale = 1.0f; }
    virtual void setDefault() { }
    virtual void addCustomize(u8) { }
    virtual void removeCustomize(u8) { }
    virtual bool isCustomize(u32) const { return false; }
    virtual float getAttackPowerMul(void* p1) { return m_attackPowerMulPattern * m_attackPowerMulScale; }
    virtual void setAttackPowerMulPattern(float pattern) {
        m_attackPowerMulPattern = pattern;
    }

    virtual float getAttackPowerMulPattern() {
        return m_attackPowerMulPattern;
    }

    virtual void setAttackPowerMulScale(float scale) {
        m_attackPowerMulScale = scale;
    }

    virtual float getAttackPowerMulScale() {
        return m_attackPowerMulScale;
    }
    virtual float getAttackPowerMulArticle() { return 1.0f; }
    virtual float getAttackReactionMul() { return 1.0f; }
    virtual float getWalkSpeedMul() { return 1.0f; }
    virtual int getParamInt(u32, u32) { return 0; }
    virtual float getParamFloat(u32, u32) { return 0.0f; }
    virtual void* getParamIndefinite(u32, u32) { return nullptr; }
#endif
};
static_assert(sizeof(soParamCustomizeModuleImpl) == 16, "Class is wrong size!");

class soParamCustomizeModuleNull : public soParamCustomizeModule {
public:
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
