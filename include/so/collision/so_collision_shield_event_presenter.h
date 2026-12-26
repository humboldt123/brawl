#pragma once

#include <types.h>
#include <so/collision/so_collision_log.h>

class soModuleAccesser;
class soCollisionAttackModule;
class soCollisionSearchModule;

// The interface through which a shield module reports what hit it (soCollisionShieldModuleImpl's last pointer). Its three
// implementations forward to the shield, reflector and absorber observers.
class soCollisionShieldEventPresenter {
public:
    virtual ~soCollisionShieldEventPresenter() { }
    virtual void notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser) = 0;
    // The absorber keeps this one: nothing absorbs a search.
    virtual void notifyEventSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) { }
    virtual bool notifyEventCheck() = 0;
};
