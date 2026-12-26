#ifdef SO_EV_FWD // the unit defines StageObject before the event units
#include <so/so_instance_manager.h>
class soEventUnit;
class soEventManager;
class soEventSystem;
template <typename T>
class soEventUnitWrapper;
#else
// Shadows BrawlHeaders: retain fighter REL imports and correct empty event-unit storage.
#pragma once

#include <StaticAssert.h>
#include <so/so_array.h>
#include <so/so_instance_manager.h>
#include <so/so_instance_unit.h>
#include <so/so_null.h>
#include <types.h>

class soEventUnit : public soNullableInterface {
public:
#ifdef SO_EVENT_MANAGE_NATIVE
    // BYTES: one parameter here and none in the two getters: soEventManageModuleImpl passes nothing else.
    virtual void eraseObserver(s16 sendID) = 0;
#else
    virtual void eraseObserver(s16 id, s16 sendID) = 0;
#endif
    virtual s16 getEventId() = 0;
#ifdef SO_EVENT_MANAGE_NATIVE
    virtual u32 getObserverCapacity() = 0;
    virtual u32 getObserverSize() = 0;
#else
    virtual u32 getObserverCapacity(u32 index) = 0;
    virtual u32 getObserverSize(u32 index) = 0;
#endif
    virtual ~soEventUnit() { }
};

class soEventManager {
public:
    virtual s16 addUnit(soEventUnit*) SO_INTERFACE_PURE;
    virtual void eraseUnit(u32) SO_INTERFACE_PURE;
    virtual bool isNullUnit(u32) SO_INTERFACE_PURE;
#ifdef SO_NULL_UNIT
    virtual void eraseObserver(u32, int) SO_INTERFACE_PURE; // HYPOTHESIS: soEventManageModuleNull's (module map) overrides this slot
#else
    virtual void eraseObserver(s16 id, s16 sendID) SO_INTERFACE_PURE;
#endif
#if defined(SO_EVENT_MANAGE_NATIVE) || defined(SO_NULL_UNIT)
    // The original order (soEventManageModuleImpl's table, module map): the callers of the other branch reach isExist
    // through the name getObserverCapacity.
    // TODO: make this the only order and rename those calls.
    virtual bool isExist(short) SO_INTERFACE_PURE;
    virtual u32 getObserverCapacity(u32 index) SO_INTERFACE_PURE;
    virtual u32 getObserverSize(u32 index) SO_INTERFACE_PURE;
#else
    virtual u32 getObserverCapacity(u32 index) SO_INTERFACE_PURE;
    virtual u32 getObserverSize(u32 index) SO_INTERFACE_PURE;
    virtual bool isExist(short) SO_INTERFACE_PURE;
#endif
    virtual s16 getManageId() SO_INTERFACE_PURE;
    virtual soEventUnit* getEventUnit(short) SO_INTERFACE_PURE;
};

class soEventSystem {
public:
    soInstanceManagerSimpleEntity<soEventManager*, soArrayVector<soInstanceUnit<soEventManager*>, 500 > > m_instanceManager;

    soEventManager* getManager(s32 manageID);
    s16 addManager(soEventManager& manager);
    void eraseManager(s16 id);
    static soEventSystem* getInstance();
    soInstanceManager<soEventManager*>& getInstanceManager() { return m_instanceManager; }

};
static_assert(sizeof(soEventSystem) == 4032, "Class is wrong size!");

template <typename T>
class soEventUnitWrapper : public soEventUnit {
public:
    virtual s16 getEventId() { return m_eventID; }
#ifdef SO_EVENT_UNIT_WRAPPER_LOCAL_ID
    // MATCH-ONLY: the dispose instance manager's unit keeps the manager ID in a register across the lookup.
    virtual ~soEventUnitWrapper() {
        s16 managerId = m_managerID;
        if (managerId != -1)
            soEventSystem::getInstance()->getManager(managerId)->eraseUnit(m_eventID);
    }
#else
    virtual ~soEventUnitWrapper() {
        if (isValid())
            soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID);
    }
#endif
    virtual s16 addObserverSub(T*, s8) = 0;
    virtual soInstanceManagerFullProperty<T*>* getObserverListSub() = 0;

    soEventUnitWrapper(s16 mgrId, s16 p2) : m_managerID(mgrId), m_eventID(p2) {
        if (mgrId != -1) {
            s16 eid = soEventSystem::getInstance()->getManager(m_managerID)->addUnit(this);
            if (eid > -1)
                m_eventID = eid;
        }
    }

    bool isValid() const { return m_managerID != -1; }

    s16 m_managerID;
    s16 m_eventID;
};

// Zero-capacity event units have no registration or polymorphic storage.
// The shared weapon builder places its three disabled units at consecutive
// byte addresses and their constructors only return.
template <typename T>
class soEventUnitNull {
public:
#if defined(WN_SIMPLE_UNIT) || defined(WN_EVENT_UNIT_NULL_CTOR_OWNER)
    // The simple article calls the three disabled units' constructors and destructor out of line; the unit that owns
    // the weak constructors of a family's disabled units (Samus's bomb) emits them the same way.
    soEventUnitNull() __attribute__((never_inline)) { }
    soEventUnitNull(s16, s16) __attribute__((never_inline)) { }
#if defined(SO_EVENT_UNIT_NULL_OUTLINE_DTOR) || defined(WN_SIMPLE_UNIT)
    // opt-in: wn_poke_trainer_m_ball and wn_simple emit this destructor out of line; elsewhere it stays implicit
    ~soEventUnitNull() __attribute__((never_inline)) { }
#endif
#elif defined(WN_MARIO_FIREBALL_UNIT) && !defined(WN_ARTICLE_BUILDER_CTOR_INLINE) && !defined(WN_POKE_FUSHIGISOU_SEED_UNIT) // the bow units (and the Pokemon seed unit) expand the empty units
    soEventUnitNull();
    soEventUnitNull(s16, s16);
#if defined(WN_ARTICLE_BUILDER_DTOR_IN_CLASS) || defined(WN_EVENT_UNIT_DTOR_INLINE)
    // The unit's builder destructors are compiled with inlining on (wn/fox/wn_fox_blaster.h): nothing is left of this one.
    ~soEventUnitNull() { }
#else
    ~soEventUnitNull();
#endif
#else
    soEventUnitNull() { }
    soEventUnitNull(s16, s16) { }
#endif
};
static_assert(sizeof(soEventUnitNull<void>) == 1, "Disabled event unit extent");

template <typename T>
class soEventUnitImpl : public soEventUnitWrapper<T> {
public:
    soInstanceManagerFullProperty<T*>* m_observerListPtr; // 0x8

#ifdef SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
    // BYTES: opt-in for the units that own the weak copies of one instance: defined below the class, the members can be
    // instantiated one by one, in the order the original emits them.
    virtual bool isNull() const;
    virtual void eraseObserver(s16 id, s16 sendID);
    virtual u32 getObserverCapacity(u32 index);
    virtual u32 getObserverSize(u32 index);
    virtual ~soEventUnitImpl() { }
    virtual s16 addObserverSub(T* obsvr, s8 p2);
    virtual soInstanceManagerFullProperty<T*>* getObserverListSub();
#else
    virtual bool isNull() const {
        return false;
    }

    virtual void eraseObserver(s16 id, s16 sendID) {
        m_observerListPtr->erase(id);
    }

    // TODO: shouldn't need index
    virtual u32 getObserverCapacity(u32 index) {
        return m_observerListPtr->capacity();
    }

    // TODO: shouldn't need index
    virtual u32 getObserverSize(u32 index) {
        return m_observerListPtr->size();
    }

    virtual ~soEventUnitImpl() { }

    virtual s16 addObserverSub(T* obsvr, s8 p2) {
        return m_observerListPtr->add(obsvr, -1, soAttributeFlag(), p2);
    }

    virtual soInstanceManagerFullProperty<T*>* getObserverListSub() {
        return m_observerListPtr;
    }
#endif

    virtual u32 getObserverNum() const = 0;

    soEventUnitImpl(s16 mgrId, s16 p2) : soEventUnitWrapper<T>(mgrId, p2) {
        m_observerListPtr = reinterpret_cast<soInstanceManagerFullProperty<T*>*>(
                            reinterpret_cast<u8*>(this) +
                            sizeof(soEventUnitImpl<T>));
    }
};

#ifdef SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
template <typename T>
bool soEventUnitImpl<T>::isNull() const {
    return false;
}

template <typename T>
void soEventUnitImpl<T>::eraseObserver(s16 id, s16 sendID) {
    m_observerListPtr->erase(id);
}

template <typename T>
u32 soEventUnitImpl<T>::getObserverCapacity(u32 index) {
    return m_observerListPtr->capacity();
}

template <typename T>
u32 soEventUnitImpl<T>::getObserverSize(u32 index) {
    return m_observerListPtr->size();
}

template <typename T>
s16 soEventUnitImpl<T>::addObserverSub(T* obsvr, s8 p2) {
    return m_observerListPtr->add(obsvr, -1, soAttributeFlag(), p2);
}

template <typename T>
soInstanceManagerFullProperty<T*>* soEventUnitImpl<T>::getObserverListSub() {
    return m_observerListPtr;
}
#endif

template <typename T, s32 C>
class soEventUnitWithWorkArea : public soEventUnitImpl<T> {
    soInstanceManagerFullPropertyVector<T*, C> m_observerList; // 0xC
public:
// BYTES: fighter RELs call sora_melee's global constructor/destructor of each instantiation (and use its vtable);
// with FT_REL_LINK_EXTERN these are declarations only, so the unit emits no weak copy (the destructor
// is then the key function and the vtable is not emitted either).
// The Pokemon seed article unit expands the units its inside event builder owns (WN_POKE_FUSHIGISOU_SEED_UNIT).
#ifdef SO_EVENT_UNIT_WORK_AREA_OWNER
    // BYTES: the unit owns the weak copies of an event unit; its inside event builder calls the constructor.
    soEventUnitWithWorkArea(s16 mgrId, s16 p2) __attribute__((never_inline));
    virtual ~soEventUnitWithWorkArea();
#elif defined(FT_REL_LINK_EXTERN) && !defined(WN_POKE_FUSHIGISOU_SEED_UNIT)
    soEventUnitWithWorkArea(s16 mgrId, s16 p2);
#ifdef WN_EVENT_UNIT_DTOR_INLINE
    // The unit's inside event builder destructor expands the unit destructors (Samus's articles in sora_melee).
    virtual ~soEventUnitWithWorkArea() { }
#else
    virtual ~soEventUnitWithWorkArea();
#endif
#else
    soEventUnitWithWorkArea(s16 mgrId, s16 p2) :
        soEventUnitImpl<T>(mgrId, p2) { }

    virtual ~soEventUnitWithWorkArea() { }
#endif
    virtual u32 getObserverNum() const {
        return m_observerList.size();
    }
};
#ifdef SO_EVENT_UNIT_WORK_AREA_OWNER
template <typename T, s32 C>
soEventUnitWithWorkArea<T, C>::soEventUnitWithWorkArea(s16 mgrId, s16 p2) : soEventUnitImpl<T>(mgrId, p2) { }
template <typename T, s32 C>
soEventUnitWithWorkArea<T, C>::~soEventUnitWithWorkArea() { }
#endif
#endif
