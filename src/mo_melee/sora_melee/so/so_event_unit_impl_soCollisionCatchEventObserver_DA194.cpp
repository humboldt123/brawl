#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionCatchEventObserver;

template s16 soEventUnitImpl<soCollisionCatchEventObserver>::addObserverSub(soCollisionCatchEventObserver*, s8);
template void soEventUnitImpl<soCollisionCatchEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionCatchEventObserver*>* soEventUnitImpl<soCollisionCatchEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionCatchEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionCatchEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionCatchEventObserver>::isNull() const;
