#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionHitEventObserver;

template s16 soEventUnitImpl<soCollisionHitEventObserver>::addObserverSub(soCollisionHitEventObserver*, s8);
template void soEventUnitImpl<soCollisionHitEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionHitEventObserver*>* soEventUnitImpl<soCollisionHitEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionHitEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionHitEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionHitEventObserver>::isNull() const;
