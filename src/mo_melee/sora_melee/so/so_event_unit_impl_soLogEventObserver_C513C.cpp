#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soLogEventObserver;

template s16 soEventUnitImpl<soLogEventObserver>::addObserverSub(soLogEventObserver*, s8);
template void soEventUnitImpl<soLogEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soLogEventObserver*>* soEventUnitImpl<soLogEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soLogEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soLogEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soLogEventObserver>::isNull() const;
