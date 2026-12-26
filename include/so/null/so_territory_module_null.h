#pragma once

#include <so/territory/so_territory_module_impl.h>

inline soTerritoryModule::~soTerritoryModule() { }

class soTerritoryModuleNull : public soTerritoryModule {
public:
    soTerritoryModuleNull() : soTerritoryModule(true) { }
    soHyp::soTerritoryRect m_rect;
    virtual ~soTerritoryModuleNull() { }
    virtual void createAreaDataSetAll() { }
    virtual void initAreaInstance() { }
    virtual void activate() { }
    virtual void createTerritory(int) { }
    virtual void setEnable(int) { }
    virtual bool isTouch(int area) { return false; }
    virtual bool isOutSide() { return false; }
    virtual soHyp::soTerritoryRect* getRect() { return &m_rect; }
    virtual void setRect(soHyp::soTerritoryRect* rect) { }
    virtual bool checkArea(u32 area) { return false; }
    virtual bool isDoCreate() { return false; }
};
