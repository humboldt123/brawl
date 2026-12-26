#pragma once

#include <so/slope/so_slope_module_impl.h>

inline soSlopeModule::~soSlopeModule() { }

class soSlopeModuleNull : public soSlopeModule {
public:
    soSlopeModuleNull() { }
    virtual ~soSlopeModuleNull() { }
    virtual void activate() { }
    virtual void setStatus(u32 statusMask, int, bool) { }
    virtual soSlopeStatusParam::StatusMask getStatus() { return (soSlopeStatusParam::StatusMask)0; }
    virtual void update(bool) { }
    virtual void updateModelTopAngle() { }
    virtual void setTopAngleUnlimit(bool) { }
    virtual void setPartNode(int) { }
    virtual void setInvalidStatus(u32 statusMask) { }
};
