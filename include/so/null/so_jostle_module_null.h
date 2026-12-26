#pragma once

#include <so/jostle/so_jostle_module.h>

inline soJostleModule::~soJostleModule() { }

class soJostleModuleNull : public soJostleModule {
public:
    soJostleModuleNull() : soJostleModule(true) { }
    virtual ~soJostleModuleNull() { }
    virtual void activate() { }
    virtual void setStatus(u8) { }
    virtual void setLayer(int) { }
    virtual void setFix(bool) { }
    virtual void setIgnoreSpeedX(u8) { }
    virtual void sleep(bool) { }
    virtual void update() { }
    virtual float getSpeedX() { return 0.0f; }
    virtual float getPosZ() { return 0.0f; }
    virtual void setRefer(int) { }
    virtual void setPushSpeedX(float) { }
    virtual void setPriority(int) { }
    virtual void setJostleData(void*) { }
    virtual void setForceGap(float) { }
};
