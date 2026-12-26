// SHADOW of BrawlHeaders/so/area/so_area_enviroment_element_checker_impl.h: adds the constructor declaration (FT_MODULE_BUILDER)
#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <so/so_enable.h>
#include <mt/mt_vector.h>
#include <types.h>

class soModuleAccesser;

class soAreaEnviromentElementChecker : SO_NULL_BASE_ACCESS soNull, public soNullable {
public:
#ifdef SO_NULL_UNIT
    soAreaEnviromentElementChecker(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soAreaEnviromentElementChecker() {}
    virtual void check(soModuleAccesser*) SO_INTERFACE_PURE;
    virtual void clearWaterInfo() SO_INTERFACE_PURE;
    virtual void clear() SO_INTERFACE_PURE;
    virtual void enable() SO_INTERFACE_PURE;
    virtual void unable() SO_INTERFACE_PURE;
    virtual bool isEnable() SO_INTERFACE_PURE;
    virtual bool isWater() SO_INTERFACE_PURE;
    virtual bool isWaterAreaIndex(int) SO_INTERFACE_PURE;
    virtual int getWaterAreaId() SO_INTERFACE_PURE;
    virtual float getWaterSurfaceY() SO_INTERFACE_PURE;
    virtual u32 getOnMovementGroundArea() SO_INTERFACE_PURE;
    virtual bool testWater(Vec2f*, float* surfaceY) SO_INTERFACE_PURE;
};
static_assert(sizeof(soAreaEnviromentElementChecker) == 0xC, "Class is wrong size!");

class soAreaEnviromentElementCheckerImpl : public soAreaEnviromentElementChecker, public soEnable {
    char _0xd[3];
    int m_waterAreaId;
    int m_waterAreaIndex;
    u8 m_onMovementGroundArea;
    char _0x19[3];
public:
#if defined(FT_MODULE_BUILDER) || defined(SO_AREA_ENVIROMENT_ELEMENT_CHECKER_IMPL_CT)
    soAreaEnviromentElementCheckerImpl(); // constructor lives in sora_melee
#endif
    virtual ~soAreaEnviromentElementCheckerImpl();
    virtual void check(soModuleAccesser*);
    virtual void clearWaterInfo();
    virtual void clear();
    virtual void enable();
    virtual void unable();
    virtual bool isEnable();
    virtual bool isWater();
    virtual bool isWaterAreaIndex(int);
    virtual int getWaterAreaId();
    virtual float getWaterSurfaceY();
    virtual u32 getOnMovementGroundArea();
    virtual bool testWater(Vec2f*, float* surfaceY);
};
static_assert(sizeof(soAreaEnviromentElementCheckerImpl) == 0x1C, "Class is wrong size!");

typedef soAreaEnviromentElementChecker soAreaEnvironmentElementChecker;
typedef soAreaEnviromentElementCheckerImpl soAreaEnvironmentElementCheckerImpl;
