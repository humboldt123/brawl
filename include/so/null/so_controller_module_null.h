#pragma once

#include <so/controller/so_controller_module_impl.h>

extern soControllerNull g_soControllerNull;

class soControllerModuleNull : public soControllerModule {
public:
    soControllerModuleNull() { }
    virtual ~soControllerModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void resetButton() { }
    virtual void resetTrigger() { }
    virtual void resetMainStickX() { }
    virtual void setMainStickX(float) { }
    virtual void resetMainStickY() { }
    virtual void setMainStickY(float) { }
    virtual void resetMainStick() { }
    virtual void resetSubStickX() { }
    virtual void resetSubStickY() { }
    virtual void resetSubStick() { }
    virtual void update(Input*, bool) { }
    virtual void resetFlickX() { }
    virtual void resetFlickY() { }
    virtual float getStickX() { return 0.0f; }
    virtual float getStickPrevX() { return 0.0f; }
    virtual float getStickY() { return 0.0f; }
    virtual float getStickPrevY() { return 0.0f; }
    virtual float getStickAngle() { return 0.0f; }
    virtual float getStickDir() { return 0.0f; }
    virtual bool isStickSide() { return false; }
    virtual u8 getFlickX() { return 0; }
    virtual s8 getFlickXDir() { return 0; }
    virtual u8 getFlickY() { return 0; }
    virtual s8 getFlickYDir() { return 0; }
    virtual u8 getFlickNoResetX() { return 0; }
    virtual u8 getFlickNoResetY() { return 0; }
    virtual u8 getFlickAfterX() { return 0; }
    virtual s8 getFlickAfterXDir() { return 0; }
    virtual u8 getFlickAfterY() { return 0; }
    virtual float getSubStickX() { return 0.0f; }
    virtual float getSubStickPrevX() { return 0.0f; }
    virtual float getSubStickY() { return 0.0f; }
    virtual float getSubStickPrevY() { return 0.0f; }
    virtual float getSubStickDir() { return 0.0f; }
    virtual bool isSubStickSide() { return false; }
    virtual int getTrigger() { return 0; }
    virtual u8 getTriggerCount(u8 index) { return 0; }
    virtual u8 getTriggerCountPrev(u8 index) { return 0; }
    virtual int getButton() { return 0; }
    virtual int getRelease() { return 0; }
    virtual void setOff(bool) { }
    virtual void setPrev(s32) { }
    virtual void clearLog() { }
    virtual s32 getLogNum() { return 0; }
    virtual void setLogActive(bool) { }
    virtual void startClatter(float, float, float, u8, u8, u32 index, bool) { }
    virtual void setClatterTime(float clatterTime, u32 index) { }
    virtual void addClatterTime(float clatterTime, u32 index) { }
    virtual float getClatterTime(u32 index) const { return 0.0f; }
    virtual void endClatter(u32 index) { }
    virtual float getClatterThreshold(u32 index) { return 0.0f; }
    virtual soController* getController() { return &g_soControllerNull; }
    virtual void setRumble(s32, s32, bool, s32) { }
    virtual void stopRumbleKind(s32, s32) { }
    virtual void stopRumble(bool) { }
    virtual void setRumbleAll(s32, s32, s32) { }
    virtual void stopRumbleAll(s32, s32) { }
    virtual void setReverseXFrame(s32, bool) { }
    virtual float getLr() { return 0.0f; }
    virtual u8 getFlickBonus() { return 0; }
    virtual u8 getFlickBonusLr() { return 0; }
    virtual void resetFlickBonus() { }
    virtual void resetFlickBonusLr() { }
};
