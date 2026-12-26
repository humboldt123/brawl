#pragma once

#include <so/event/so_event_system.h>

class soEventUnitPureNull : public soEventUnit {
public:
    soEventUnitPureNull() { }
    virtual void eraseObserver(s16 id, s16 sendID) { }
    virtual s16 getEventId() { return -1; }
    virtual u32 getObserverCapacity(u32 index) { return 0; }
    virtual u32 getObserverSize(u32 index) { return 0; }
    virtual bool isNull() const { return true; }
    virtual ~soEventUnitPureNull() { }
};
extern soEventUnitPureNull g_soEventUnitPureNull;
