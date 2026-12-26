#pragma once

#include <so/stop/so_stop_module_impl.h>

inline soStopModule::~soStopModule() { }

class soStopModuleNull : public soStopModule {
public:
    soStopModuleNull() { }
    virtual ~soStopModuleNull() { }
    virtual void setSpecialStop(u32 duration) { }
    virtual void activate() { }
    virtual void end(s32) { }
    virtual void setHitStop(float frame, int unk) { }
    virtual void cancelHitStop() { }
    virtual void setOtherStop(u32 duration) { }
    virtual void cancelOtherStop() { }
    virtual void setLinkStop(u32 duration) { }
    virtual bool isStop() { return false; }
    virtual bool isSpecialStop() { return false; }
    virtual bool isHit() { return false; }
    virtual bool isDamage() { return false; }
    virtual void update() { }
    virtual s32 getHitStopFrame() { return 0; }
    virtual s32 getHitStopRealFrame() { return 0; }
    virtual void setHitStopFrame(u32 duration, bool allowSDI) { }
    virtual void setHitStopFrameFix(s32) { }
};
