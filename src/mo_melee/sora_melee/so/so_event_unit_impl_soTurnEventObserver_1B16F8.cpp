#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soTurnEventObserver;

template s16 soEventUnitImpl<soTurnEventObserver>::addObserverSub(soTurnEventObserver*, s8);
template void soEventUnitImpl<soTurnEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soTurnEventObserver*>* soEventUnitImpl<soTurnEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soTurnEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soTurnEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soTurnEventObserver>::isNull() const;
