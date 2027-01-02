#pragma once
// SHADOW of BrawlHeaders/so/collision/so_collision_shield_event_presenter_shield.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>
#include <so/collision/so_collision_log.h>

class soModuleAccesser;
class soCollisionAttackModule;
class soCollisionSearchModule;

class soCollisionShieldEventObserver : public soEventObserver<soCollisionShieldEventObserver> {
public:
    soCollisionShieldEventObserver() : soEventObserver<soCollisionShieldEventObserver>(0xe) {};
    soCollisionShieldEventObserver(short unitID) : soEventObserver<soCollisionShieldEventObserver>(unitID) {};
#if defined(FT_FIGHTER_FIELDS) || defined(SO_EFFECT_NATIVE_PARAMS)
    soCollisionShieldEventObserver(short manageId, s8 p2) : soEventObserver<soCollisionShieldEventObserver>(0xe) { initialize(manageId, p2); }
#else
    soCollisionShieldEventObserver(short, s8);
#endif

#if defined(FT_MODULE_BUILDER) || defined(SO_COLLISION_SHIELD_OBSERVER_ALL_INLINE) // the second: opt-in (fighter.cpp), the class has no out-of-line virtual, so the unit gets a weak copy of its table
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
// SO_OBSERVER_INTERFACES_NATIVE (opt-in, so_effect_module_impl): both handlers are pure, the original vtable has 0 in their slots.
#if defined(SO_OBSERVER_INTERFACES_NATIVE)
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, const soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) = 0;
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, const soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) = 0;
#elif defined(SO_COLLISION_SHIELD_OBSERVER_ALL_INLINE)
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) = 0;
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) = 0;
#elif defined(SO_EFFECT_NATIVE_PARAMS)
    // Opt-in: see so/effect/so_effect_module_impl.h.
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, const soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, const soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
#else
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
#endif
#ifdef SO_COLLISION_SHIELD_OBSERVER_ALL_INLINE
    virtual bool notifyEventCollisionShieldCheck() { return false; }
#else
    virtual bool notifyEventCollisionShieldCheck();
#endif
};
static_assert(sizeof(soCollisionShieldEventObserver) == 12, "Class is wrong size!");

