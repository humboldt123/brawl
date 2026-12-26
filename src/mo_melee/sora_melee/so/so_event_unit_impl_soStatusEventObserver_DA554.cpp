#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soStatusEventObserver;

template s16 soEventUnitImpl<soStatusEventObserver>::addObserverSub(soStatusEventObserver*, s8);
template void soEventUnitImpl<soStatusEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soStatusEventObserver*>* soEventUnitImpl<soStatusEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soStatusEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soStatusEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soStatusEventObserver>::isNull() const;
