#pragma once

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <types.h>

// HYPOTHESIS: the five resident item archives created with the boot task.
struct gfBootItemArchive {
    gfArchive m_archive0;
    gfArchive m_archive1;
    gfArchive m_archive2;
    gfArchive m_archive3;
    gfArchive m_archive4;
    union {
        u8 unk280[0x8];
        struct {
            // HYPOTHESIS: the file that loadFiles2 keeps next to the archives, and its size.
            void* m_data;
            u32 m_size;
        };
    };
};

gfBootItemArchive* globalGetItemArchive();

// HYPOTHESIS: a pair of file handles with two cleared 8-bit fields; the boot step that loads the common
// resources (map class name gfBootLoadCommonResource).
struct gfBootLoadCommonResource {
    s32 unk0 : 8;
    gfFileIOHandle m_handle4;
    gfFileIOHandle m_handle8;
    u32 unkC : 8;
    u32 unk10;

    gfBootLoadCommonResource() : unk0(0), unkC(0), unk10(0) { }
    // fn_800182A4
    void proc();
};

class gfBootTask : public gfTask {
public:
    u8 unk40_b7 : 1;
    u8 unk40_b6 : 1;
    u32 unk40_x : 8;
    u8 unk42;
    gfFileIOHandle m_handle44;
    gfFileIOHandle m_handle48;
    u32 unk4C;
    u32 unk50;
    gfArchive* unk54;
    u8 unk58[0x4];
    u32 unk5C;
    u32 unk60;
    gfBootLoadCommonResource unk64;
    u8 unk78[0x4];
    s32 unk7C;
    s32 unk80;
    void* unk84;
    u8 unk88[0x8];

    // HYPOTHESIS: preload buffer address and size returned by getPreLoadDataBuffer.
    struct PreLoadDataBuffer {
        u8* addr;
        u32 size;
        PreLoadDataBuffer() { }
        PreLoadDataBuffer(const PreLoadDataBuffer& other) : addr(other.addr), size(other.size) { }
    };

    // HYPOTHESIS: parameter type from the callee's register use; the map has none.
    static gfBootTask* create(bool flag);
    // HYPOTHESIS: parameter and return types from callers and register use.
    static PreLoadDataBuffer getPreLoadDataBuffer(s32 index);
    gfBootTask(bool flag);
    virtual void processDefault();
    virtual ~gfBootTask();
};
static_assert(sizeof(gfBootTask) == 0x90, "Class is the wrong size!");
