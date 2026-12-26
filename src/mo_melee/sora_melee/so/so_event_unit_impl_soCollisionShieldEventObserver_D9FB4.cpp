#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionShieldEventObserver;

template s16 soEventUnitImpl<soCollisionShieldEventObserver>::addObserverSub(soCollisionShieldEventObserver*, s8);
template void soEventUnitImpl<soCollisionShieldEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionShieldEventObserver*>* soEventUnitImpl<soCollisionShieldEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionShieldEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionShieldEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionShieldEventObserver>::isNull() const;
