#include <so/event/so_event_system.h>

class soMotionEventObserver;

template s16 soEventUnitWrapper<soMotionEventObserver>::getEventId();
template soEventUnitWrapper<soMotionEventObserver>::~soEventUnitWrapper();
