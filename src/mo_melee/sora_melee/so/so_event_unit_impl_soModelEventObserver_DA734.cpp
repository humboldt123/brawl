#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soModelEventObserver;

template s16 soEventUnitImpl<soModelEventObserver>::addObserverSub(soModelEventObserver*, s8);
template void soEventUnitImpl<soModelEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soModelEventObserver*>* soEventUnitImpl<soModelEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soModelEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soModelEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soModelEventObserver>::isNull() const;
