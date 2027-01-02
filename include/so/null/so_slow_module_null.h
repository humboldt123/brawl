#pragma once

#include <so/slow/so_slow_module_simple.h>

inline soSlowModule::~soSlowModule() { }

class soSlowModuleNull : public soSlowModule {
public:
    soSlowModuleNull() : soSlowModule(true) { }
    virtual ~soSlowModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void update(bool) { }
    virtual void resetSkip() { }
    virtual bool isSlow() { return false; }
    virtual void set(int mag, int frame) { }
    virtual int getMag() { return 1; }
    virtual int getFrame() { return 0; }
    virtual void clear() { }
    virtual float getRate() { return 1.0f; }
    virtual bool isSkip() { return false; }
    virtual void setWhole(int, int wholeFrame) { }
    virtual void clearWhole() { }
    virtual int getWholeMag() { return 1; }
    virtual void setWholeFrame(int wholeFrame) { }
    virtual int getWholeFrame() { return 0; }
};
