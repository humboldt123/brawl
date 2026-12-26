#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class ftEntryEventObserver;

template s16 soEventUnitImpl<ftEntryEventObserver>::addObserverSub(ftEntryEventObserver*, s8);
template void soEventUnitImpl<ftEntryEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<ftEntryEventObserver*>* soEventUnitImpl<ftEntryEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<ftEntryEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<ftEntryEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<ftEntryEventObserver>::isNull() const;
