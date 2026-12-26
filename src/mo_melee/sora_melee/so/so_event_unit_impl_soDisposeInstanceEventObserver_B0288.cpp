#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soDisposeInstanceEventObserver;

template s16 soEventUnitImpl<soDisposeInstanceEventObserver>::addObserverSub(soDisposeInstanceEventObserver*, s8);
template void soEventUnitImpl<soDisposeInstanceEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* soEventUnitImpl<soDisposeInstanceEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soDisposeInstanceEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soDisposeInstanceEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soDisposeInstanceEventObserver>::isNull() const;
