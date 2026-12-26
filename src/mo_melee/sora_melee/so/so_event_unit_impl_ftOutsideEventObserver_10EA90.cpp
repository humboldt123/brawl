#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class ftOutsideEventObserver;

template s16 soEventUnitImpl<ftOutsideEventObserver>::addObserverSub(ftOutsideEventObserver*, s8);
template void soEventUnitImpl<ftOutsideEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<ftOutsideEventObserver*>* soEventUnitImpl<ftOutsideEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<ftOutsideEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<ftOutsideEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<ftOutsideEventObserver>::isNull() const;
