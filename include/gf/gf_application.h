// Local BrawlHeaders shadow: expose the video state at 0x0, the replay timing counter at 0x100, and the pause and low-effect skip state.
#pragma once

#include <StaticAssert.h>
#include <stddef.h>
#include <gf/gf_callback.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_video.h>
#include <types.h>
#ifdef GF_APPLICATION_LAYOUT
#include <gf/gf_display.h>

class gfMonitorThread;
class gfSceneManager;
class gfTaskScheduler;
#endif

struct vcBootParam {
    union {
        u8 unk0[0x54];
        struct {
            const char* m_arg0; // 0x0 HYPOTHESIS: argv[0], or null when the launch carried no parameter string
            char m_data[0x50]; // 0x4 HYPOTHESIS: the decoded launch parameters (the first byte is the key)
        };
    };
    void init(int argc, const char* argv[]);
};
// TODO size assertion

class gfApplication;
extern gfApplication* g_gfApplication;
class gfApplication {
public:
    gfVideo m_video;
#ifdef GF_APPLICATION_LAYOUT
    // HYPOTHESIS: the storage of the view below with the types that the constructor and init give it.
    gfFrameBuffer m_frameBuffer;      // 0x58
    gfKeepFrameBuffer unkD0;          // 0xD0
    gfSceneManager* m_sceneManager;   // 0xD4
    gfTaskScheduler* m_taskScheduler; // 0xD8
    u32 unkDC;
    gfMonitorThread* m_monitorThread; // 0xE0
    u32 unkE4 : 8; // HYPOTHESIS: 1 or 2 after a restart, from the reset code (the boot task and mo_scene switch on it)
    u32 : 24;
    u32 m_resetCode; // 0xE8 HYPOTHESIS: set when the console was restarted
    u32 m_pauseState : 5; // 0xEC HYPOTHESIS: the pause bits in effect for this frame
    u32 m_pauseFlags : 5; // HYPOTHESIS: one requested-pause bit per index.
    u8 unkED_20 : 1;
    bool m_errorSuspended : 1; // HYPOTHESIS: a copy of gfErrorManager::m_isSuspended, refreshed in frameStartInit
    bool unkED_08 : 1;
    bool m_lowEffectEnabled : 1; // HYPOTHESIS: low-effect skipping is allowed.
    bool unkED_02 : 1; // HYPOTHESIS: requests a frame-buffer capture into unk10C (IfSnapSaveTask)
    bool unkED_01 : 1; // HYPOTHESIS: set while no pause bit is in effect
    bool unkEE_80 : 1; // HYPOTHESIS: a pause request bit (the Resetti window waits while it is set)
    bool m_unkEE_40 : 1; // HYPOTHESIS: cleared in frameStartInit while unkEE_80 is set
    bool unkEE_20 : 1;
    bool unkEE_10 : 1;
    bool unkEE_08 : 1;
    bool unkEE_04 : 1;
    bool unkEE_02 : 1;
    bool m_skipLowEffect : 1; // HYPOTHESIS: the low-effect skip state published for this frame.
    bool m_lowEffectActive : 1; // 0xEF HYPOTHESIS: the low-effect skip state being tracked.
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
    u8 unkF4; // HYPOTHESIS: frames consumed per loop while low-effect skipping is off
    u8 unkF5;
    u8 unkF6;
    u8 unkF7;
    u16 m_frameRate;
    s32 unkFC; // HYPOTHESIS: frame-rate remainder, a game frame runs for every 60 that it falls behind
    u32 unk100;
    s32 m_skipCounter; // HYPOTHESIS: frames spent above or below the low-effect threshold.
    u8 unk108[0x4];
    void* unk10C; // HYPOTHESIS: the capture destination (IfSnapSaveTask)
    u8 unk110[0x4];
#else
    u8 unk54[0x7C];
    gfKeepFrameBuffer unkD0;
    u8 unkD1[0x13];
    int m_e4;
    union {
        struct {
            u8 unkE8[0x5];
            u8 unkED; // 0xED HYPOTHESIS: bit 0x2 requests a frame-buffer capture (IfSnapSaveTask)
            u8 unkEE[0xA];
        };
        struct {
            u8 _padEE[0x6];
            u8 unkEE_80 : 1; // HYPOTHESIS: a pause request bit (the Resetti window waits while it is set)
            u8 : 7;
        };
        struct {
            u8 _padFlagsED[0x5];
            u8 : 3;
            // HYPOTHESIS: a copy of gfErrorManager::m_isSuspended, refreshed every frame in frameStartInit.
            u8 m_errorSuspended : 1;
            u8 : 3;
            u8 : 1; // bit 0 of 0xED: set while no pause bit is requested (read by gameProc, not drafted)
            u8 : 1;
            // HYPOTHESIS: cleared in frameStartInit while unkEE_80 is set (the rumble is paused) and set otherwise.
            u8 m_unkEE_40 : 1;
            u8 : 6;
        };
        struct {
            u8 _padE8[0x4];
            u32 m_pauseState : 5; // HYPOTHESIS: the pause bits above this field's neighbor; IfCoinShooter::update tests it for non-zero
            // HYPOTHESIS: one requested-pause bit per index.
            u32 m_pauseFlags : 5;
            u32 : 22;
        };
        struct {
            u8 _padED[0x5];
            u8 : 5;
            // HYPOTHESIS: low-effect skipping is allowed.
            u8 m_lowEffectEnabled : 1;
            u8 : 2;
            u8 : 7;
            // HYPOTHESIS: the low-effect skip state published for this frame.
            u8 m_skipLowEffect : 1;
            // HYPOTHESIS: the low-effect skip state being tracked.
            u8 m_lowEffectActive : 1;
        };
    };
    u16 m_frameRate;
#ifdef SC_MELEE_FULL
    u16 unkFA;
    int unkFC; // HYPOTHESIS: a second frame rate, 60 when training mode changes m_frameRate to speed the game up or slow it down
#else
    u8 unkFA[2];
    u32 unkFC; // HYPOTHESIS: a second frame rate, 60 when training mode changes m_frameRate to speed the game up or slow it down
#endif
    u32 unk100; // replay recording observes changes in this application counter
    union {
        u8 unk104[0x8];
        // HYPOTHESIS: frames spent above or below the low-effect threshold.
        s32 m_skipCounter;
    };
    void* unk10C; // 0x10C HYPOTHESIS: the capture destination (IfSnapSaveTask)
    union {
        u8 unk110[0x4];
        // HYPOTHESIS: byte tested by sqSingleSimple::start.
        u8 unk110Value;
    };
#endif
    gfCallBackList m_114;
    gfCallBackList unk118;
    vcBootParam m_bootParam;

    gfApplication();
    ~gfApplication();
    void init();
    void reset();
    void restart();
    void mainLoop();
    void exit();
    void setPause(int value, int index);
    void clearPause();
    void setSkipLowEffect(u8 level);
    // HYPOTHESIS: name from the sora map (gfApplication::frameStartInit).
    void frameStartInit();
#ifdef GF_APPLICATION_LAYOUT
    // HYPOTHESIS: names from the sora map, parameter and return types from the register use.
    void initGraphic();
    void mainLoopSub();
    bool gameProc(int frame);
    void renderNormal();
#endif

    inline static gfApplication* getInstance() { return g_gfApplication; }
};
static_assert(sizeof(gfApplication) == 0x170, "Class is wrong size!");


static_assert(offsetof(gfApplication, unk100) == 0x100, "Replay timing counter offset");

void VC_launch(const char* title, int duration);
