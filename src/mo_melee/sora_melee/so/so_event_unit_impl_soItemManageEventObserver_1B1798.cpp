#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soItemManageEventObserver;

template s16 soEventUnitImpl<soItemManageEventObserver>::addObserverSub(soItemManageEventObserver*, s8);
template void soEventUnitImpl<soItemManageEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soItemManageEventObserver*>* soEventUnitImpl<soItemManageEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soItemManageEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soItemManageEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soItemManageEventObserver>::isNull() const;
