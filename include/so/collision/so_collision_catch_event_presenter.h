#pragma once
// SHADOW of BrawlHeaders/so/collision/so_collision_catch_event_presenter.h: the slot after addObserver is the catch
// notification, not notifyEventTurn (opt-in, SO_CATCH_OBSERVER_NATIVE).

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>
#include <so/so_common_data_accesser.h>

class soModuleAccesser;
#ifdef SO_CATCH_OBSERVER_NATIVE
class soCollisionLog;
#endif

class soCollisionCatchEventObserver : public soEventObserver<soCollisionCatchEventObserver> {
public:
    soCollisionCatchEventObserver(s16 unitID) :
        soEventObserver<soCollisionCatchEventObserver>(unitID) { }

#ifdef SO_CATCH_OBSERVER_NATIVE
    // HYPOTHESIS: the order argument is the distance by which soCatchManager sorts the catch checks.
    soCollisionCatchEventObserver(s16 manageId, s8 p2) : soEventObserver<soCollisionCatchEventObserver>(2) { addObserver(manageId, p2); }
    virtual void addObserver(s16 param1, s8 param2);
    virtual void notifyEventCollisionCatch(float order, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
#else
    virtual void addObserver(s16 param1, s8 param2);
    virtual void notifyEventTurn(float, float, soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soCollisionCatchEventObserver) == 0xC, "Class is wrong size!");
