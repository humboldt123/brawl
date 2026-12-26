#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soGimmickEventObserver;

template s16 soEventUnitImpl<soGimmickEventObserver>::addObserverSub(soGimmickEventObserver*, s8);
template void soEventUnitImpl<soGimmickEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soGimmickEventObserver*>* soEventUnitImpl<soGimmickEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soGimmickEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soGimmickEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soGimmickEventObserver>::isNull() const;
