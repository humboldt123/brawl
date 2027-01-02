#pragma once
// SHADOW of BrawlHeaders/so/situation/so_situation_event_presenter.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>

class soModuleAccesser;

#include <so/situation/so_situation_kind.h>

class soSituationEventObserver : public soEventObserver<soSituationEventObserver> {
public:
    soSituationEventObserver(short unitID) : soEventObserver<soSituationEventObserver>(unitID) {};
#if defined(FT_FIGHTER_FIELDS) || defined(SO_SITUATION_OBSERVER_CTOR_INLINE)
    soSituationEventObserver(short manageId, s8 priority) : soEventObserver<soSituationEventObserver>(0x8) { initialize(manageId, priority); }
#else
    soSituationEventObserver(short manageId, s8 priority);
#endif

#if defined(FT_MODULE_BUILDER) || defined(SO_SITUATION_OBSERVER_INLINE) || defined(SO_SITUATION_OBSERVER_ALL_INLINE)
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#ifdef SO_SITUATION_OBSERVER_ALL_INLINE // opt-in (fighter.cpp): the class has no out-of-line virtual, so the unit gets a weak copy of its table
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) = 0;
#else
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soSituationEventObserver) == 12, "Class is wrong size!");
