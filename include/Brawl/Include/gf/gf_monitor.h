#pragma once

#include <gf/gf_thread.h>
#include <types.h>

// TODO: fields might be public and/or volatile
class gfMonitorThread : public gfThread {
    friend class gfApplication;

    OSThread* unk340; // HYPOTHESIS: the thread that draws (gfApplication::init stores the current one)
    u8 unk344[0x4];
    s64 m_lastDrawTime;
    bool unk350_b7 : 1;
    bool unk350_b6 : 1;
    bool unk350_b5 : 1;
    bool unk350_b4 : 1;
    u16 unk352;
public:
    gfMonitorThread() :
        gfThread(this, 0, 0x1000, Heaps::SystemFW),
        unk340(NULL),
        unk350_b7(true),
        unk350_b6(false),
        unk350_b5(true),
        unk350_b4(true),
        unk352(3000) { }
    virtual void run();
};
// TODO size assertion
