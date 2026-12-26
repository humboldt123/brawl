#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soDamageEventObserver;

template s16 soEventUnitImpl<soDamageEventObserver>::addObserverSub(soDamageEventObserver*, s8);
template void soEventUnitImpl<soDamageEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soDamageEventObserver*>* soEventUnitImpl<soDamageEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soDamageEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soDamageEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soDamageEventObserver>::isNull() const;
