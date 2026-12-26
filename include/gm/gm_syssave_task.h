#pragma once

// Local shadow of the header of the shared headers (this directory comes first in the include paths): adds the task that
// writes the system save, which the main menu starts when an option or a name changed.

#include <gf/gf_system_callback.h>
#include <gf/gf_task.h>
#include <sr/sr_common.h>

// The task that saves the system data (names, options, records) to the NAND.
class gmSysSaveTask : public gfTask {
public:
    enum State {
        State_None = -1,
        State_Save = 0,
        State_Wait = 1,
        State_Result = 2,
        State_End = 3,
    };

    s32 m_state;        // 0x40
    s32 m_frames;       // 0x44

    static gmSysSaveTask* s_task;       // the task that owns the recorder; gmSysSave gives way to it
    static gmSysSaveTask* s_instance;

    // HYPOTHESIS: the argument is the heap of the task and of the recorder; the main menu always passes 0x2E.
    static gmSysSaveTask* create(int heap);
    gmSysSaveTask();
    virtual void processDefault();
    virtual void init();
    virtual ~gmSysSaveTask();
};
static_assert(sizeof(gmSysSaveTask) == 0x48, "Class is the wrong size!");

// Saves the system data and then, when the friend data has changed, the Wi-Fi data. The main loop drives it.
// HYPOTHESIS: the names of the members other than create and returnStatus.
class gmSysSave : public gfReturnStatusCallback {
public:
    enum State {
        State_None = -1,
        State_SaveSystem = 0,
        State_WaitSystem = 1,
        State_SystemDone = 2,
        State_SaveWifi = 3,
        State_WaitWifi = 4,
        State_WifiDone = 5,
        State_Drop = 6,
        State_End = 7,
    };

    s32 m_state;        // 0x08
    s32 m_frames;       // 0x0C how long the current save has been running
    bool m_isDone;      // 0x10

    static gmSysSave* s_instance;

    static gmSysSave* create(Heaps::HeapType heap);
    static void destroy();
    gmSysSave();
    ~gmSysSave();
    void init() {
        m_state = State_SaveSystem;
        m_frames = 0;
    }
    void update();
    virtual bool returnStatus() const;
};
static_assert(sizeof(gmSysSave) == 0x14, "Class is the wrong size!");
