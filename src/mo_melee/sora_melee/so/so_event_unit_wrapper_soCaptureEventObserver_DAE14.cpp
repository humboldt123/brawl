#include <so/event/so_event_system.h>

class soCaptureEventObserver;

template s16 soEventUnitWrapper<soCaptureEventObserver>::getEventId();
template soEventUnitWrapper<soCaptureEventObserver>::~soEventUnitWrapper();
