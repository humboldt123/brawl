#pragma once

#include <so/color/so_color_blend_module_impl.h>

class soColorBlendModuleNull : public soColorBlendModule {
public:
    soColorBlendModuleNull() : soColorBlendModule(true) { }
    virtual ~soColorBlendModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void update() { }
    virtual void updateMaterial() { }
    virtual void offAll(bool) { }
    virtual void setFlash(const GXColor& color, bool) { }
    virtual void setFlashColorFrame(const GXColor& color, float, bool) { }
    virtual void offFlash(bool) { }
    virtual void setLight(float, float, const GXColor& color, bool, bool) { }
    virtual void setLightColor(const GXColor& color, bool) { }
    virtual void setLightColorFrame(const GXColor& color, float, bool) { }
    virtual void setLightDir(float, float, bool) { }
    virtual void offLight(bool) { }
    virtual void setPri(u32, bool) { }
    virtual void setSubColor(GXColor color, char enabled) { }
    virtual u8 isEnableSubColor() { return false; }
    virtual GXColor getSubColor() { GXColor color = { 0, 0, 0, 0 }; return color; }
    virtual soColorBlend * getColorBlend() { return nullptr; }
    virtual u8 getLightSet() { return 0; }
};
