#pragma once

#include <so/so_null.h>
#include <types.h>

class Vec3f;

// HYPOTHESIS: parameter lists of unreferenced slots.
class soTargetSearchModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soTargetSearchModule(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_TARGET_SEARCH_MODULE_IMPL
    // Opt-in (the soTargetSearchModuleImpl unit): the implementation's destructor does not call this one, and the
    // implementation's members take these parameters (from their register use).
    virtual ~soTargetSearchModule() { }
    virtual void createTargetSearchUnitAll() = 0;
    virtual void initInterval(int index) = 0;
    virtual void resetIntervalCount(int index) = 0;
    virtual void activate() = 0;
    virtual bool isFoundTarget(int index, u32 target) = 0;
    virtual bool isLostTarget(int index, u32 target) = 0;
    virtual void update() = 0;
    virtual void rayCheckCacheInit() = 0;
    virtual bool rayCheckCacheCheck(const Vec3f* start, const Vec3f* end, Vec3f* hitPos, Vec3f* hitNormal, u8 kind,
                                    bool isHit) = 0;
    virtual void rayCheckCacheSet(const Vec3f* start, const Vec3f* end, const Vec3f* hitPos, const Vec3f* hitNormal,
                                  u8 kind, bool isHit) = 0;
};
#else
    virtual ~soTargetSearchModule();
    virtual void createTargetSearchUnitAll() = 0;
    virtual void initInterval() = 0;
    virtual void resetIntervalCount() = 0;
    virtual void activate() = 0;
    virtual bool isFoundTarget() = 0;
    virtual bool isLostTarget() = 0;
    virtual void update() = 0;
    virtual void rayCheckCacheInit() = 0;
    virtual bool rayCheckCacheCheck() = 0;
    virtual void rayCheckCacheSet() = 0;
};
#endif

#ifdef SO_NULL_UNIT
inline soTargetSearchModule::~soTargetSearchModule() { }

class soTargetSearchModuleNull : public soTargetSearchModule {
public:
    soTargetSearchModuleNull() : soTargetSearchModule(true) { }
    virtual ~soTargetSearchModuleNull() { }
    virtual void createTargetSearchUnitAll() { }
    virtual void initInterval() { }
    virtual void resetIntervalCount() { }
    virtual void activate() { }
    virtual bool isFoundTarget() { return false; }
    virtual bool isLostTarget() { return false; }
    virtual void update() { }
    virtual void rayCheckCacheInit() { }
    virtual bool rayCheckCacheCheck() { return false; }
    virtual void rayCheckCacheSet() { }
};
#else
class soTargetSearchModuleNull : public soTargetSearchModule {
public:
    virtual ~soTargetSearchModuleNull();
    virtual void createTargetSearchUnitAll();
    virtual void initInterval();
    virtual void resetIntervalCount();
    virtual void activate();
    virtual bool isFoundTarget();
    virtual bool isLostTarget();
    virtual void update();
    virtual void rayCheckCacheInit();
    virtual bool rayCheckCacheCheck();
    virtual void rayCheckCacheSet();
};
#endif
