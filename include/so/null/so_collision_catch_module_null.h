#pragma once

#include <so/collision/so_collision_catch_module_impl.h>

class soCollisionCatchModuleNull : public soCollisionCatchModule {
public:
    soCollisionCatchModuleNull() { }
    virtual ~soCollisionCatchModuleNull() { }
    virtual void activate(float posX, float scale, float lr, int taskId, bool isCheck) { }
    virtual void deactivate() { }
    virtual void begin() { }
    virtual void clearAll() { }
    virtual void clear(u32 partIndex) { }
    virtual void set(u32 partIndex, soCollisionCatchData* data) { }
    virtual bool isCatch(u32 partIndex) { return false; }
    virtual float getSize(u32 partIndex) { return 0.0f; }
    virtual void setSize(u32 partIndex, float size) { }
    virtual float getPosX() { return 0.0f; }
    virtual Vec3f getCenterPos(u32 partIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual soCollisionCatchData* getData(u32 partIndex) const { return 0; }
    virtual void update(float posX, float scale, float lr) { }
    virtual void renew(u32 partIndex) { }
    virtual void checkLog() { }
    virtual void renderDebug() { }
};
