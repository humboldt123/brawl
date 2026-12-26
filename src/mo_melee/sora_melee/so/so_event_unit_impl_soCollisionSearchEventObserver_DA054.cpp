#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionSearchEventObserver;

template s16 soEventUnitImpl<soCollisionSearchEventObserver>::addObserverSub(soCollisionSearchEventObserver*, s8);
template void soEventUnitImpl<soCollisionSearchEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionSearchEventObserver*>* soEventUnitImpl<soCollisionSearchEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionSearchEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionSearchEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionSearchEventObserver>::isNull() const;
