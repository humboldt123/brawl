#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#pragma force_active on
#include <so/event/so_event_system.h>

class soArticleEventObserver;

template s16 soEventUnitImpl<soArticleEventObserver>::addObserverSub(soArticleEventObserver*, s8);
template void soEventUnitImpl<soArticleEventObserver>::eraseObserver(s16, s16);
template soInstanceManagerFullProperty<soArticleEventObserver*>* soEventUnitImpl<soArticleEventObserver>::getObserverListSub();
template u32 soEventUnitImpl<soArticleEventObserver>::getObserverCapacity(u32);
template u32 soEventUnitImpl<soArticleEventObserver>::getObserverSize(u32);
template bool soEventUnitImpl<soArticleEventObserver>::isNull() const;
