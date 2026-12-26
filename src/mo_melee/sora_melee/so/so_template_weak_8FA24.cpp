#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_8FA24
#include <so/event/so_event_system.h>
#include <so/templates/so_instance_manager_simple_impl.h>
#include <new>

typedef soInstanceUnit<soEventManager*> EvMgrUnit;
typedef soInstanceManagerSimple<soEventManager*, EvMgrUnit> EvMgrSimple;
typedef soArrayVector<EvMgrUnit, 500> EvMgrUnitVector;

// One line per member, in the order the original emits them.
template s32 soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::searchIndexSub(s32, s32, s32) const;
template soEventManager*& soInstanceManagerSimple<soEventManager*, EvMgrUnit>::atIndex(s32);
template soEventManager*& soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::atIndex(s32);

s16 soEventSystem::addManager(soEventManager& manager) {
    soEventManager* managerPtr = &manager;
    return m_instanceManager.add(managerPtr, -1);
}

template s32 soInstanceManagerSimple<soEventManager*, EvMgrUnit>::add(soEventManager*&, s32);

// MATCH-ONLY: constructing a record forces its weak constructor into this unit.
#pragma dont_inline on
void tw8FA24_makeUnit(void* p) { new (p) EvMgrUnit(); }
#pragma dont_inline reset

template u32 soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::size() const;
template s32 soInstanceManagerSimple<soEventManager*, EvMgrUnit>::searchInsertIndexSub(s32, s32, s32);
template EvMgrUnit soInstanceManagerSimple<soEventManager*, EvMgrUnit>::castUnitType<soEventManager* const>::cast(soEventManager* const&, s32);

void soEventSystem::eraseManager(s16 id) {
    m_instanceManager.erase(id);
}

template void soInstanceManagerSimple<soEventManager*, EvMgrUnit>::erase(s32);
template soArrayVector<EvMgrUnit, 500>::~soArrayVector();
template void soInstanceManagerSimple<soEventManager*, EvMgrUnit>::clear();
template soEventManager*& soInstanceManagerSimple<soEventManager*, EvMgrUnit>::at(s32);
template void soInstanceManagerSimple<soEventManager*, EvMgrUnit>::set(soEventManager* const&, s32);
template u32 soInstanceManagerSimple<soEventManager*, EvMgrUnit>::size() const;
template s32 soInstanceManagerSimple<soEventManager*, EvMgrUnit>::getId(s32);
template soEventManager*& soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::at(s32);
template bool soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::isContain(s32) const;
template s32 soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >::getId(s32);
