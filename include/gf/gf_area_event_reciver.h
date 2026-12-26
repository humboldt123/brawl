#pragma once // needs gfArea: include gf/gf_area.h first

class gfAreaEventReciver {
public:
    virtual void reciveEvent(gfArea*, gfArea*);
};

typedef gfAreaEventReciver gfAreaEventReceiver;

class gfAreaEventReciverNull : public gfAreaEventReciver {
public:
    virtual void reciveEvent(gfArea*, gfArea*) { }
};
