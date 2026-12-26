#pragma once

#include <so/visibility/so_visibility_module_simple.h>

class soVisibilityModuleNull : public soVisibilityModule {
public:
    soVisibilityModuleNull() { }
    virtual ~soVisibilityModuleNull() { }
    virtual void activate() { }
    virtual void setData(soVisibilityData*) { }
    virtual void set(u32, int) { }
    virtual void setStatusDefault(u32, int, bool) { }
    virtual void setDefaultAll() { }
    virtual void update() { }
    virtual void hideAll() { }
    virtual int get(u32) { return 0; }
    virtual void setWhole(u8) { }
    virtual u8 getWhole() { return 0; }
    virtual bool isVisible() const { return false; }
};
