// Local BrawlHeaders shadow: the unit list at 0xC is the instance manager every member queries
// (isContain/at/add/erase through its vtable).
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_system.h>

class soEventManageModule : public soNullable, public soEventManager {
public:
#ifdef SO_NULL_UNIT
    soEventManageModule(bool isNull = false) : soNullable(isNull) { }
    // BYTES: not virtual (no slot in the table); the null class destructor is then an implicit one.
    ~soEventManageModule() { }
#else // BYTES: the original table of the interface has only the slots of the manager
    virtual s16 addUnit(soEventUnit*) SO_INTERFACE_PURE;
    virtual void eraseUnit(u32) SO_INTERFACE_PURE;
    virtual bool isNullUnit(u32) SO_INTERFACE_PURE;
#ifdef SO_EVENT_MANAGE_NATIVE
    virtual void eraseObserver(s16 id, s16 sendID) SO_INTERFACE_PURE;
#else
    virtual void eraseObserver(u32, int) SO_INTERFACE_PURE;
#endif
    virtual u32 getObserverCapacity(u32 index) SO_INTERFACE_PURE;
    virtual u32 getObserverSize(u32 index) SO_INTERFACE_PURE;
    virtual bool isExist(short) SO_INTERFACE_PURE;
    virtual s16 getManageId() SO_INTERFACE_PURE;
    virtual soEventUnit* getEventUnit(short) SO_INTERFACE_PURE;
#endif
};
static_assert(sizeof(soEventManageModule) == 12, "Class is wrong size!");

class soEventManageModuleImpl : public soEventManageModule {
public:
    soInstanceManager<soEventUnit*>* m_unitList; // 0xC; HYPOTHESIS: name
    short m_manageId;
    short _pad;

    virtual s16 addUnit(soEventUnit*);
    virtual void eraseUnit(u32);
    virtual bool isNullUnit(u32);
#ifdef SO_EVENT_MANAGE_NATIVE
    virtual void eraseObserver(s16 id, s16 sendID);
#else
    virtual void eraseObserver(u32, int);
#endif
    virtual u32 getObserverCapacity(u32 index);
    virtual u32 getObserverSize(u32 index);
    virtual bool isExist(short);
#ifdef SO_EVENT_MANAGE_NATIVE
    virtual s16 getManageId() { return m_manageId; }
#else
    virtual s16 getManageId();
#endif
    virtual soEventUnit* getEventUnit(short);

    soEventManageModuleImpl(void* p1); // TODO p1 type

    // UBFIX this should have been virtual
    ~soEventManageModuleImpl();
};
static_assert(sizeof(soEventManageModuleImpl) == 20, "Class is wrong size!");
