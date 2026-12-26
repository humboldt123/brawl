#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soAnimCmdEventObserver;

template s16 soEventUnitImpl<soAnimCmdEventObserver>::addObserverSub(soAnimCmdEventObserver*, s8);
template void soEventUnitImpl<soAnimCmdEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soAnimCmdEventObserver*>* soEventUnitImpl<soAnimCmdEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soAnimCmdEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soAnimCmdEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soAnimCmdEventObserver>::isNull() const;
