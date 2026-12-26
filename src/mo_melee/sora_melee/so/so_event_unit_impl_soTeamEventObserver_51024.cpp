#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soTeamEventObserver;

template s16 soEventUnitImpl<soTeamEventObserver>::addObserverSub(soTeamEventObserver*, s8);
template void soEventUnitImpl<soTeamEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soTeamEventObserver*>* soEventUnitImpl<soTeamEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soTeamEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soTeamEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soTeamEventObserver>::isNull() const;
