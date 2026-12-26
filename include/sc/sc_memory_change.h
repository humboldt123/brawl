#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <sc/sc_melee_handle.h>
#include <types.h>

class stDecentralizationNandLoader;

// The scene that switches the memory layout between modes (module sora_scene).
// HYPOTHESIS: the member names. A layout number says which heaps, modules and loaders exist; the numbers 6, 8, 10 and
// 13 to 17 are variants of the layouts 0 to 3 that only set a flag.
class scMemoryChange : public gfScene {
public:
    scMeleeHandle m_handle0;    // 0x08: process
    u8 m_prevLayout;            // 0x10
    u8 m_layout;                // 0x11
    u8 m_unk12;                 // 0x12: the player loader that process waits for
    u8 m_isLayout8 : 1;         // 0x13
    u8 m_isLayout10 : 1;
    u8 m_isAdvStageLoaded : 1;  // the module sora_adv_stage.rel
    u8 m_isEnemyLoaded : 1;     // the module sora_enemy.rel
    u8 m_isLayout6 : 1;
    u8 m_flag13_2 : 1;
    u8 m_isLayout13 : 1;
    u8 m_isFont15 : 1;
    u8 m_isFont16 : 1;          // 0x14
    u8 m_isLayout14 : 1;
    u8 m_isLayout15 : 1;
    u8 m_isLayout16 : 1;
    u8 m_flag14_3 : 1;
    u8 m_isZakoSlots : 1;       // the four slots of m_slots are made
    bool m_isLayout17 : 1;
    u8 : 1;
    u8 m_font15;                // 0x15: the slot of g_MuMsgFontMngr
    u8 m_font16;                // 0x16
    u8 m_unk17;
    int m_unk18;                // 0x18
    scMeleeHandle m_handle1;    // 0x1C: addSlotZakoFighter
    int m_slotIndex;            // 0x24
    int m_slots[4];             // 0x28
    stDecentralizationNandLoader* m_nandLoader; // 0x38

    scMemoryChange();
    static scMemoryChange* create();
    // HYPOTHESIS: the parameter types (the character kind and the color file number).
    static int findCharacter(int index, u32 kind, u32 color);
    static void resolveNetworkCharacter();
    static void requestPreloadNetworkCharacter();
    static void requestPreloadCharacter(int index, u32 kind, u32 color);
    // HYPOTHESIS: returns true while slots are left to make.
    bool addSlotZakoFighter();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
};
static_assert(sizeof(scMemoryChange) == 0x3C, "Class is wrong size!");
