#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The scene that switches the memory layout between modes (module sora_scene).
// HYPOTHESIS: the member names; the constructor, process and the loader parts are not written yet.
class scMemoryChange : public gfScene {
public:
    void* m_unk8;   // 0x08
    int m_step;     // 0x0C
    u8 m_unk10[2];
    u8 m_unk12;     // 0x12
    u8 m_unk13_0 : 1; // 0x13
    u8 m_unk13_1 : 1;
    u8 m_unk13_2 : 1;
    u8 m_unk13_3 : 1;
    u8 m_unk13_4 : 1;
    u8 m_unk13_5 : 1;
    u8 m_unk13_6 : 1;
    u8 m_unk13_7 : 1;
    u8 m_unk14_0 : 1; // 0x14
    u8 m_unk14_1 : 1;
    u8 m_unk14_2 : 1;
    u8 m_unk14_3 : 1;
    u8 m_unk14_4 : 1;
    u8 m_unk14_5 : 1;
    u8 m_unk14_6 : 1;
    u8 : 1;
    u8 m_unk15;     // 0x15
    u8 m_unk16;     // 0x16
    int m_unk18;    // 0x18
    // The resumable part of addSlotZakoFighter: its state word, the line it goes on from, the index and the slots.
    void* m_unk1C;
    int m_unk20;
    int m_unk24;
    int m_unk28[4];
    class stDecentralizationNandLoader* m_unk38;

    scMemoryChange();
    static scMemoryChange* create();
    // HYPOTHESIS: the parameter types of the static functions; findCharacter hands back the index of the player loader
    // that holds the character (the one of index first), -1 without one.
    static int findCharacter(int index, u32 kind, u32 color);
    static void resolveNetworkCharacter();
    // HYPOTHESIS: the parameter types (the character kind and the color file number).
    static void requestPreloadCharacter(int index, u32 kind, u32 color) __attribute__((never_inline)); // MATCH-ONLY: called, not inlined
    static void requestPreloadNetworkCharacter();
    // HYPOTHESIS: the return type (false once all four slots are added and booted).
    bool addSlotZakoFighter();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
};
static_assert(sizeof(scMemoryChange) == 0x3C, "Class is wrong size!");
