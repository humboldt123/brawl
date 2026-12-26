#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <types.h>

// A file of the menu that is read when the scene starts (the handle is the only thing it holds).
struct scNetFileHandle : gfFileIOHandle {
    scNetFileHandle() { m_request = NULL; }
};

// A prize that the scene was told to show (12 bytes): what kind of prize it is (0 and 1 are the figures and stickers named by a
// 16-bit number, 2 carries a flag next to the number, 3 and 4 are named by a plain number).
struct scPrizeListEntry {
    int m_kind;
    union {
        u16 m_shortId;
        int m_id;
    };
    union {
        u8 m_flag;
        int m_word;
    };
};

// The scene of the prize information (module sora_scene): reads the files of the prize window, makes the scene root and leaves
// the window itself to a task that the scene makes later.
class scPrizeInfo : public muMenu {
public:
    u8 m_unk350[0x35C - 0x350];
    int m_step;                         // 0x35C 0: waits for the files, 2: makes the window, 3: waits until it is over
    MenuRoot* m_root;                   // 0x360
    void* m_buf364;                     // 0x364 the buffers of the menu
    void* m_buf368;
    gfTask* m_task;                     // 0x36C the prize window
    int m_numPrizes;                    // 0x370
    scPrizeListEntry m_prizes[16];      // 0x374 what the scene shows
    scNetFileHandle m_files[3];         // 0x434 the files of the menu (the last one is the camera)
    u8 m_unk440;
    int m_unk444;
    s16 m_unk448;
    s16 m_unk44A;
    int m_unk44C;
    int m_unk450;
    int m_unk454;

    scPrizeInfo();
    static scPrizeInfo* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    // Fills the window with the prizes.
    void setupPrizes();
    // Adds a prize to the list; false when the list is full.
    bool appendPrize(const scPrizeListEntry& prize) {
        if (m_numPrizes >= 16) {
            return false;
        }
        m_prizes[m_numPrizes++] = prize;
        return true;
    }
    // Tells whether all the files are read.
    bool isAllReady() {
        for (int i = 0; i < 3; i++) {
            if (!m_files[i].isReady()) {
                return false;
            }
        }
        return true;
    }
};
static_assert(sizeof(scPrizeInfo) == 0x458, "Class is wrong size!");
