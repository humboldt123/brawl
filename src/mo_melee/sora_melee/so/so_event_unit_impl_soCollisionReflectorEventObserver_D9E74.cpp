#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionReflectorEventObserver;

template s16 soEventUnitImpl<soCollisionReflectorEventObserver>::addObserverSub(soCollisionReflectorEventObserver*, s8);
template void soEventUnitImpl<soCollisionReflectorEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionReflectorEventObserver*>* soEventUnitImpl<soCollisionReflectorEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionReflectorEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionReflectorEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionReflectorEventObserver>::isNull() const;
