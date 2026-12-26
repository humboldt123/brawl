#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <sc/sc_melee_handle.h>
#include <sr/sr_common.h>
#include <types.h>

class gfArchive;
class stDecentralizationNandLoader;

// The loader that the memory change scene makes (module sora_scene).
extern stDecentralizationNandLoader* lbl_1_bss_20;

// Reads the common packs of the scenes and copies big files to the console's memory, one step for each call.
// HYPOTHESIS: the member names; m_isLoaded[kind - 1] is set when loadFiles is done with a kind.
class stDecentralizationNandLoader {
public:
    scMeleeHandle m_handle0;    // 0x00: loadFiles
    scMeleeHandle m_handle1;    // 0x08: loadFiles2
    u8 m_isLoaded[3];           // 0x10
    u8 m_unk13;
    gfArchive* m_archive0;      // 0x14
    gfArchive* m_archive1;      // 0x18
    gfFileIOHandle m_nandHandle; // 0x1C
    gfFileIOHandle m_readHandle; // 0x20
    u32 m_fileIndex;            // 0x24
    u32 m_unk28;
    u32 m_moduleIndex;          // 0x2C
    u8 m_unk30;
    void* m_buffer;             // 0x34

#ifdef SC_MELEE_FULL
    stDecentralizationNandLoader() {
        lbl_1_bss_20 = this;
        m_handle0 = scMeleeHandle();
        m_isLoaded[0] = 0;
        m_isLoaded[1] = 0;
        m_isLoaded[2] = 0;
        m_unk13 = 0;
        m_fileIndex = 0;
        m_unk28 = 0;
        m_moduleIndex = 0;
        m_unk30 = 0;
        m_buffer = NULL;
    }
#endif
    void loadFiles2(u32 kind, Heaps::HeapType heap, Heaps::HeapType tmpHeap);
    void loadFiles(u32 kind, Heaps::HeapType heap, Heaps::HeapType tmpHeap);
};
static_assert(sizeof(stDecentralizationNandLoader) == 0x38, "Class is wrong size!");
