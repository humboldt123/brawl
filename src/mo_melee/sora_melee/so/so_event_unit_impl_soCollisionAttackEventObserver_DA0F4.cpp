#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soCollisionAttackEventObserver;

template s16 soEventUnitImpl<soCollisionAttackEventObserver>::addObserverSub(soCollisionAttackEventObserver*, s8);
template void soEventUnitImpl<soCollisionAttackEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soCollisionAttackEventObserver*>* soEventUnitImpl<soCollisionAttackEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soCollisionAttackEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soCollisionAttackEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soCollisionAttackEventObserver>::isNull() const;
