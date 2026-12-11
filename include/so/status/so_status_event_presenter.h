#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>
#include <so/so_common_data_accesser.h>

class soModuleAccesser;

#if defined(FT_MODULE_BUILDER) && !defined(WN_MARIO_FIREBALL_UNIT) && !defined(SO_EVENT_OBSERVER_DTOR_INLINE)
// BYTES: the destructor of this base is an out-of-line function in sora_melee (fighter RELs call it), so the
// class is specialized with the destructor declared only.
class soStatusEventObserver;
template <>
class soEventObserver<soStatusEventObserver> {
public:
    virtual void addObserver(s16 param1, s8 param2) { }
    s16 m_manageID;
    s16 m_unitID;
    s16 m_sendID;
    s32 getObserverId() const { return m_sendID; }
#ifdef EM_ENEMY_BUILDER
    // BYTES: the Enemy unit calls the sora_melee copies of the constructor and of initialize.
    soEventObserver(s16 unitID);
    void initialize(s16 param1, s8 param2);
#else
    soEventObserver(s16 unitID) {
        m_manageID = -1;
        m_unitID = unitID;
        m_sendID = -1;
    }
    void initialize(s16 param1, s8 param2) { addObserver(param1, param2); }
#endif
    ~soEventObserver();
    void addObserverSub(s32 manageId, soStatusEventObserver* obsvr, s8 p3); // sora_melee
};
#endif

class soStatusEventObserver : public soEventObserver<soStatusEventObserver> {
public:
    soStatusEventObserver() : soEventObserver<soStatusEventObserver>(0x4) {};
    soStatusEventObserver(short unitID) : soEventObserver<soStatusEventObserver>(unitID) {};
    // NOTE: shadows the BrawlHeaders copy; (manageId, p2) constructor added by agent/damage
#ifdef IT_ITEM_OBSERVER_CTORS
    soStatusEventObserver(short manageId, s8 p2);
#else
    soStatusEventObserver(short manageId, s8 p2) : soEventObserver<soStatusEventObserver>(0x4) { initialize(manageId, p2); }
#endif

#if defined(FT_MODULE_BUILDER) && !defined(WN_MARIO_FIREBALL_UNIT)
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#ifdef SO_EVENT_OBSERVER_DEFAULTS_INLINE
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) { } // Opt-in per unit (the Enemy): see so_capture_event_presenter.h
#else
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soStatusEventObserver) == 12, "Class is wrong size!");
