#pragma once

#include <so/turn/so_turn_module.h>

inline soTurnModule::~soTurnModule() { }

class soTurnModuleNull : public soTurnModule {
public:
    soTurnModuleNull() { }
    virtual ~soTurnModuleNull() { }
    virtual void activate() { }
    virtual void set(const soTurnData* data, bool changeLr, bool isExtern, float lr) { }
    virtual void end() { }
    virtual void update(bool active) { }
    virtual bool isTurn() { return false; }
    virtual bool isExtern() { return false; }
    virtual float getRY() { return 0.0f; }
    virtual float getRYLr() { return 0.0f; }
    virtual unsigned int getEndFrame() { return 0; }
    virtual void setOmitIntermediate(bool omit) { }
};
