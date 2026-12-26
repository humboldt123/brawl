#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soMotionEventObserver;

template s16 soEventUnitImpl<soMotionEventObserver>::addObserverSub(soMotionEventObserver*, s8);
template void soEventUnitImpl<soMotionEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soMotionEventObserver*>* soEventUnitImpl<soMotionEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soMotionEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soMotionEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soMotionEventObserver>::isNull() const;
