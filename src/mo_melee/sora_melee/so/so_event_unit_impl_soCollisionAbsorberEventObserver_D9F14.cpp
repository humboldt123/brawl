#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionAbsorberEventObserver;

template s16 soEventUnitImpl<soCollisionAbsorberEventObserver>::addObserverSub(soCollisionAbsorberEventObserver*, s8);
template void soEventUnitImpl<soCollisionAbsorberEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionAbsorberEventObserver*>* soEventUnitImpl<soCollisionAbsorberEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionAbsorberEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionAbsorberEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionAbsorberEventObserver>::isNull() const;
