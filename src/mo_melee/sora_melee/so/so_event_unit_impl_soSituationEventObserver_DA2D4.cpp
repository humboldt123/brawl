#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soSituationEventObserver;

template s16 soEventUnitImpl<soSituationEventObserver>::addObserverSub(soSituationEventObserver*, s8);
template void soEventUnitImpl<soSituationEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soSituationEventObserver*>* soEventUnitImpl<soSituationEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soSituationEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soSituationEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soSituationEventObserver>::isNull() const;
