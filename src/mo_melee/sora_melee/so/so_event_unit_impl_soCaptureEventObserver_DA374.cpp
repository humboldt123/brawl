#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCaptureEventObserver;

template s16 soEventUnitImpl<soCaptureEventObserver>::addObserverSub(soCaptureEventObserver*, s8);
template void soEventUnitImpl<soCaptureEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCaptureEventObserver*>* soEventUnitImpl<soCaptureEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCaptureEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCaptureEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCaptureEventObserver>::isNull() const;
