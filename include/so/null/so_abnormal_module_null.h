#pragma once

#include <so/so_null.h>
#include <types.h>

#if defined(SO_ABNORMAL_MODULE_SONULL_BASE) || defined(SO_NULL_UNIT)
// Opt-in (the collision attack module): its virtual calls reach the table at +8 like the reflect module, so the
// interface has separate soNull and soNullable bases there.
class soAbnormalModule : SO_NULL_BASE_ACCESS soNull, public soNullable {
#else
class soAbnormalModule : public soNullable {
#endif
public:
#ifdef SO_NULL_UNIT
    soAbnormalModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soAbnormalModule();
    virtual void activate() = 0;
    virtual void update() = 0;
    virtual float getAttackPowerMul() = 0;
    virtual float getDamageReactionMul() = 0;
    virtual bool isStatus(int) = 0;
    virtual void set(int) = 0;
    virtual void clear(int) = 0;
    virtual void clearAll() = 0;
};

#ifdef SO_NULL_UNIT
inline soAbnormalModule::~soAbnormalModule() { }

class soAbnormalModuleNull : public soAbnormalModule {
public:
    soAbnormalModuleNull() : soAbnormalModule(true) { }
    virtual ~soAbnormalModuleNull() { }
    virtual void activate() { }
    virtual void update() { }
    virtual float getAttackPowerMul() { return 1.0f; }
    virtual float getDamageReactionMul() { return 1.0f; }
    virtual bool isStatus(int) { return false; }
    virtual void set(int) { }
    virtual void clear(int) { }
    virtual void clearAll() { }
};
#else
class soAbnormalModuleNull : public soAbnormalModule {
public:
    virtual ~soAbnormalModuleNull();
    virtual void activate();
    virtual void update();
    virtual float getAttackPowerMul();
    virtual float getDamageReactionMul();
    virtual bool isStatus(int);
    virtual void set(int);
    virtual void clear(int);
    virtual void clearAll();
};
#endif
