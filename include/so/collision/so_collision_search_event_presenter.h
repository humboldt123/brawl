#pragma once
// SHADOW of BrawlHeaders/so/collision/so_collision_search_event_presenter.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>
#include <so/collision/so_collision_log.h>

class soModuleAccesser;

#ifdef WN_EM_SIMPLE_UNIT
// BYTES: wnemSimple calls the sora_melee constructor and initialize of this base.
class soCollisionSearchEventObserver;
template <>
class soEventObserver<soCollisionSearchEventObserver> {
public:
    virtual void addObserver(s16 param1, s8 param2) { }
    s16 m_manageID;
    s16 m_unitID;
    s16 m_sendID;
    s32 getObserverId() const { return m_sendID; }
    soEventObserver(s16 unitID);
    ~soEventObserver();
    void addObserverSub(s32 manageId, soCollisionSearchEventObserver* obsvr, s8 p3);
    void initialize(s16 param1, s8 param2);
};
#endif

class soCollisionSearchEventObserver : public soEventObserver<soCollisionSearchEventObserver> {
public:
    soCollisionSearchEventObserver() : soEventObserver<soCollisionSearchEventObserver>(0x11) {};
    soCollisionSearchEventObserver(short unitID) : soEventObserver<soCollisionSearchEventObserver>(unitID) {};
#ifdef SO_OBSERVER_BASE_INLINE_DTOR // opt-in (the Enemy): an explicit empty destructor, its weak copy follows the constructor that needs it
    ~soCollisionSearchEventObserver() { }
#endif
#ifdef WN_EM_SIMPLE_UNIT
    ~soCollisionSearchEventObserver();
#endif
#if defined(EM_ENEMY_BUILDER) || defined(SO_COLLISION_SEARCH_OBSERVER_INLINE) || defined(SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR) || defined(FT_FIGHTER_FIELDS)
    // The Enemy constructor and Snake's C4 (opt-in SO_COLLISION_SEARCH_OBSERVER_INLINE) expand it; Snake's mine
    // (SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR) expands only this constructor, without the weak default check below.
    soCollisionSearchEventObserver(short manageId, s8 p2) : soEventObserver<soCollisionSearchEventObserver>(0x11) { initialize(manageId, p2); }
#else
    soCollisionSearchEventObserver(short, s8)
#ifdef WN_EM_SIMPLE_UNIT
        __attribute__((never_inline))
#endif
        ;
#endif

#if defined(FT_MODULE_BUILDER) || defined(SO_COLLISION_SEARCH_OBSERVER_ALL_INLINE) // the second: opt-in (fighter.cpp), the class has no out-of-line virtual, so the unit gets a weak copy of its table
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#if defined(SO_EVENT_OBSERVER_DEFAULTS_INLINE) || defined(SO_COLLISION_SEARCH_OBSERVER_INLINE) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_COLLISION_SEARCH_OBSERVER_ALL_INLINE)
    // Opt-in per unit (the Enemy, and Snake's C4 for this presenter only): a null vtable slot for the handler, a weak copy of the default check (see
    // so_capture_event_presenter.h).
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) = 0;
    virtual bool notifyEventCollisionSearchCheck() { return false; }
#elif defined(SO_OBSERVER_PURE)
    // Opt-in per unit (SO_OBSERVER_PURE, the reflect module): the handler alone is pure.
    // BYTES: its log is const, like the attack observer's: the native handler loads the log before saving registers.
    virtual void notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) = 0;
    virtual bool notifyEventCollisionSearchCheck();
#elif defined(IT_ITEM_COLLISION_SEARCH_LOG_CONST)
    // Opt-in for it_item.cpp: BaseItem's handler takes a const log, so the one it overrides does too.
    virtual void notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionSearchCheck();
#else
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionSearchCheck();
#endif
};
static_assert(sizeof(soCollisionSearchEventObserver) == 12, "Class is wrong size!");
