#pragma once

#include <StaticAssert.h>
#ifdef GF_HOMEMENU_CPP
#include <gf/gf_file_io_handle.h>
#endif
#include <gf/gf_system_callback.h>
#include <gf/gf_trigger_callback.h>
#include <types.h>

// Local shadow of BrawlHeaders' gf/gf_homemenu.h: adds loadResource and releaseResource (names from the sora map), the home menu lifecycle and status declarations and layout.
class gfHomeMenu : public gfTriggerCallback, public gfReturnStatusCallback {
public:
    gfHomeMenu();
    bool setBan(u32 p1, u32 p2);
    void kill();
    void start();
    // HYPOTHESIS: loads the files of the HOME Menu again after releaseResource.
    void loadResource();
    // HYPOTHESIS: frees the memory of the HOME Menu (the Wi-Fi interface needs it); false while it cannot.
    bool releaseResource();
    virtual void userProc();
    // Fades the game sound out (state 1-3) and back in (state 4-5) around the HOME Menu (map name).
    void loadResourceCore();
    virtual bool returnStatus();

    // HYPOTHESIS: remaining layout and bitfield meanings are unclassified.
    // The HOME Menu library's parameters (HBMDataInfo), 0x10 to 0x50.
    void* m_layoutBuf;
    void* m_spkSeBuf;
    void* m_msgBuf;
    void* m_configBuf;
    void* m_mem;
    s32 (*m_soundCallback)(s32, s32);
    s32 m_backFlag;
    s32 m_region;
    s32 m_cursor;
    s32 m_messageFlag;
    u32 m_configBufSize;
    u32 m_memSize;
    float m_frameDelta;
    float m_adjustX;
    float m_adjustY;
    void* m_allocator;
    // The library's controller state (HBMControllerData).
    struct {
        void* m_kpad;
        float m_posX;
        float m_posY;
        u32 m_useDevtype;
    } m_controllers[4];
    void* unk90;
    void* unk94; // HYPOTHESIS: the texture palette of the "HOME Menu banned" icon
    void* unk98;
    s32 unk9C; // HYPOTHESIS: nonzero blocks the HOME Menu (setBan)
    u32 m_fadeStartTick; // 0xA0 OSGetTick() when the volume fade of loadResourceCore started
    float m_bgmVolume;   // 0xA4 sndSystem BGM volume saved when the HOME Menu opens
    float m_seVolume;    // 0xA8 sndSystem SE volume saved when the HOME Menu opens
#ifdef GF_HOMEMENU_CPP
    gfFileIOHandle unkAC;
#else
    u32 unkAC; // the gfFileIOHandle; its header clashes with the local gfRunnable of gf_pad_system.cpp
#endif
    union {
        struct {
            s32 unkB0Hi : 4;
            s32 unkB0Mode : 4;
            u32 unkB0Lo : 24;
        } unkB0;
        struct {
            u8 unkB0Byte;
            u8 m_isWide : 1; // the camera's aspect ratio is above 4:3
            u8 unkB1_40 : 1;
            u8 unkB1_20 : 1;
            u8 unkB1_10 : 1;
            u8 unkB1_08 : 1;
            u8 unkB1Lo : 3;
            u8 unkB2[2];
        };
        struct {
            u32 : 13;
            u32 m_banFlags : 7; // one bit per reason the HOME Menu is banned (setBan)
            u32 : 12;
        } unkB0Ban;
    };
    s32 unkB4; // HYPOTHESIS: a frame countdown (nonzero blocks the HOME Menu in setBan)
    s8 unkB8;
    u32 unkBC;
    u8 unkC0;
    u8 unkC1;
};
static_assert(sizeof(gfHomeMenu) == 0xC4, "Class is wrong size!");

extern gfHomeMenu* g_gfHomeMenu;
