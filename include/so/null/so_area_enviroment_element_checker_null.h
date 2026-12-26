#pragma once

#include <so/area/so_area_enviroment_element_checker_impl.h>

class soAreaEnviromentElementCheckerNull : public soAreaEnviromentElementChecker {
public:
    soAreaEnviromentElementCheckerNull() : soAreaEnviromentElementChecker(true) { }
    virtual ~soAreaEnviromentElementCheckerNull() { }
    virtual void check(soModuleAccesser*) { }
    virtual void clearWaterInfo() { }
    virtual void clear() { }
    virtual void enable() { }
    virtual void unable() { }
    virtual bool isEnable() { return false; }
    virtual bool isWater() { return false; }
    virtual bool isWaterAreaIndex(int) { return false; }
    virtual int getWaterAreaId() { return -1; }
    virtual float getWaterSurfaceY() { return 0.0f; }
    virtual u32 getOnMovementGroundArea() { return 0; }
    virtual bool testWater(Vec2f*, float* surfaceY) { return false; }
};

extern soAreaEnviromentElementCheckerNull g_soAreaEnviromentElementCheckerNull;
