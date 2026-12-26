#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soLinkEventObserver;

template s16 soEventUnitImpl<soLinkEventObserver>::addObserverSub(soLinkEventObserver*, s8);
template void soEventUnitImpl<soLinkEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soLinkEventObserver*>* soEventUnitImpl<soLinkEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soLinkEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soLinkEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soLinkEventObserver>::isNull() const;
