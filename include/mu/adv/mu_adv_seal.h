#pragma once
// Local BrawlHeaders shadow: adds the sticker menu task's pad handling and its window classes.

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_task.h>
#include <types.h>
#ifdef MU_ADV_SEAL_IMPL
#include <mu/adv/mu_adv_seal_tex_mgr.h>
#include <mu/adv/mu_adv_seal_win_notice.h>
#include <mu/adv/mu_seal_figure_status.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_object.h>
#include <ty/ty_seal_listmng.h>
#endif

class CameraController;
class gfPadStatus;
class MuMsg;

struct muAdvSealTaskParam {
    u32 unk0;
    u32 unk4;
};
static_assert(sizeof(muAdvSealTaskParam) == 0x8, "Size is the wrong size!");

#ifdef MU_ADV_SEAL_IMPL
// HYPOTHESIS: a sticker record of the sticker list data (0x64 bytes each).
struct muAdvSealRecord {
    muAdvSealTexMgr::Key m_key; // 0x0
    u32 m_nameLine;             // 0xC the line of the sticker's name in the message data
    char _10[0x28 - 0x10];
    u8 unk28;                   // 0x28 HYPOTHESIS: set for a sticker that has no count in the status window
    char _29[3];
    int m_effKind;              // 0x2C the bonus kind, also the line of its text
    float m_effValue;           // 0x30
    float unk34;                // 0x34 HYPOTHESIS: below 0.5 the bonus has no value to show
    char _38[0x52 - 0x38];
    s16 unk52;                  // 0x52 HYPOTHESIS: the height of the sticker's top above its position
    s16 m_width;                // 0x54
    s16 m_height;               // 0x56
};

// The sticker list window (owned sticker kinds and counts).
class muAdvSealWinList {
public:
    struct Item {
        const u32* m_data;  // 0x0 HYPOTHESIS: the sticker record (its id first)
        s16 m_count;        // 0x4
        s16 m_savedCount;   // 0x6 HYPOTHESIS: the count when the menu was opened
    };

    Item m_items[0x500];        // 0x0
    int m_numItems;             // 0x2800
    char _2804[0x3C09 - 0x2804];
    u8 m_flags;                 // 0x3C09 0x8 | 0x4: the list must be redrawn
    char _3C0A[0x3C50 - 0x3C0A];
    float unk3C50;              // 0x3C50 HYPOTHESIS: the scrolled cursor row of the list (part of its muAdvSealList)
    char _3C54[0x3CA4 - 0x3C54];
    float unk3CA4;              // 0x3CA4 HYPOTHESIS: the same of the sort menu
    char _3CA8[0x3CB0 - 0x3CA8];
    int m_sortKind;             // 0x3CB0
    int m_sortOrder;            // 0x3CB4
    char _3CB8[0x3CC0 - 0x3CB8];
    int unk3CC0;                // 0x3CC0
    int unk3CC4;                // 0x3CC4
    char _3CC8[0x3CCC - 0x3CC8];
    int m_menu;                 // 0x3CCC HYPOTHESIS: 0 the list, 1 the sort kinds, 2 the sort orders, 3 the last button
    char _3CD0[0x3CD4 - 0x3CD0];
    u32 m_effect3CD4;           // 0x3CD4 HYPOTHESIS
    u32 m_effect3CD8;           // 0x3CD8 HYPOTHESIS
    char _3CDC[0x3D4C - 0x3CDC];
    u32 m_effect3D4C;           // 0x3D4C HYPOTHESIS
    char _3D50[0x3DA4 - 0x3D50];

    void list_sort(int kind, int order);
    void list_sort_kind(int kind, int order);
    // BYTES: fn_27_2D0530 calls it, the automatic inlining would expand it there.
    bool add_seal_num(u32 id, int num) __attribute__((never_inline));
};
static_assert(sizeof(muAdvSealWinList) == 0x3DA4, "Class is wrong size!");

// HYPOTHESIS: one fighter's trophy stand (0x70C bytes).
struct muAdvSealFigure {
    muSealFigureWork m_status;  // 0x0
    char _4C8[0x648 - 0x4C8];
    s8 m_orderX[64];            // 0x648 the stickers sorted from left to right
    s8 m_orderY[64];            // 0x688 the stickers sorted from top to bottom, the order of the cursor
    s8 m_pasteOrder[64];        // 0x6C8 HYPOTHESIS: the stickers in the order they were pasted
    int m_chara;                // 0x708 fighter kind + 1

    int getSortedSlot(int n) const { return m_orderY[n]; } // HYPOTHESIS: inline, the slot at a cursor position
};
static_assert(sizeof(muAdvSealFigure) == 0x70C, "Class is wrong size!");

class muAdvSealWinMount {
public:
    int m_state;                // 0x0 HYPOTHESIS: 1 while the cursor is moved to the sticker that is taken off
    char _4[0xC - 0x4];
    s32 m_curIdx;               // 0xC
    int m_curFigure;            // 0x10 HYPOTHESIS
    int m_numFigures;           // 0x14 HYPOTHESIS
    muAdvSealFigure m_figures[51]; // 0x18 HYPOTHESIS
    int m_stateFrame;           // 0x1677C HYPOTHESIS: the frames left of the state
    int unk16780;               // 0x16780 HYPOTHESIS: the sticker that is held, -1 none
    int m_heldTimer;            // 0x16784 HYPOTHESIS: 120 after a sticker was pasted at a random place
    int unk16788;               // 0x16788
    float unk1678C;             // 0x1678C
    Vec2f m_pointer;            // 0x16790 HYPOTHESIS
    char _16798[0x167A0 - 0x16798];
    Vec2f unk167A0;             // 0x167A0
    char _167A8[0x167AC - 0x167A8];
    int m_texHandle[65];        // 0x167AC HYPOTHESIS: muAdvSealTexMgr handles of the pasted stickers, [64] the preview
    u8 m_texState[65];          // 0x168B0 HYPOTHESIS: [64] 1 registered, 2 loading by name
    char _168F1;
    u8 unk168F2;                // 0x168F2
    char _168F3;
    const muAdvSealRecord* m_previewKey; // 0x168F4 HYPOTHESIS
    u8 m_peelTimer[64];         // 0x168F8 HYPOTHESIS
    int m_peelCount;            // 0x16938 HYPOTHESIS
    bool m_isFinish;            // 0x1693C
    char _1693D[3];
    u32 m_effect16940;          // 0x16940
    u32 m_effect16944;          // 0x16944 HYPOTHESIS
    u32 m_effect16948;          // 0x16948 HYPOTHESIS
    u32 m_sealEffect[65];       // 0x1694C HYPOTHESIS: the effect of each pasted sticker, [64] the preview
    u32 m_frameEffect[4];       // 0x16A50 HYPOTHESIS: the marks at the four sides of the sticker under the cursor

    void peel_update();
    static void set_preview(u32 effect, const muAdvSealRecord* rec, void** arc);
    void fn_27_2D1E44(const muAdvSealRecord* rec); // HYPOTHESIS: shows the sticker as the preview, NULL hides it
    void fn_27_2D09F4();

    muSealFigureStatus::Entry* getSortedSeal(int n); // HYPOTHESIS: inlines of the unit
    int getNearestSeal();
    bool startPeel(int slot);
    void removeSeal(int slot);
    void setSealTex(int slot, const muAdvSealRecord* rec);
};
static_assert(sizeof(muAdvSealWinMount) == 0x16A60, "Class is wrong size!");

struct muAdvSealTask : public gfTask {
    u32 unk40;                  // 0x40
    u8 m_padKind;               // 0x44 HYPOTHESIS: 1 when the menu is driven by the Wii Remote held sideways
    u8 unk45;                   // 0x45
    char _46[0x48 - 0x46];
    gfFileIOHandle m_fileHandle; // 0x48
    u32 unk4C;                  // 0x4C
    u32 unk50;                  // 0x50
    int m_effectResourceId;     // 0x54
    muMenuController m_controller; // 0x58
    char _100[0x140 - 0x100];
    CameraController* m_camera; // 0x140
    muAdvSealTexMgr m_texMgr;   // 0x144
    u32 unk668;                 // 0x668
    u32 unk66C;                 // 0x66C
    nw4r::g3d::ResFile m_faceTex; // 0x670 HYPOTHESIS: the textures of the fighters' faces and names
    void* m_unk674;             // 0x674
    void* m_unk678;             // 0x678 HYPOTHESIS: archive data the sticker textures are loaded with
    void* m_unk67C;             // 0x67C HYPOTHESIS: archive data with the stock icons
    muObjProcessTask* m_objProcess; // 0x680 updates the models of m_models
    MuMsg* m_nameMsg;           // 0x684
    MuMsg* m_effMsg;            // 0x688
    MuMsg* m_countMsg;          // 0x68C
    MuMsg* m_helpMsg;           // 0x690
    u32 unk694;                 // 0x694
    u32 unk698;                 // 0x698
    u32 unk69C;                 // 0x69C
    tySealListDataManager* m_sealList; // 0x6A0
    u8 unk6A4;                  // 0x6A4
    u8 unk6A5;                  // 0x6A5
    u8 unk6A6;                  // 0x6A6
    char _6A7;
    muAdvSealWinNoticeSeal m_winNotice; // 0x6A8
    char _6D4[0x6D8 - 0x6D4];
    muAdvSealWinList m_winList; // 0x6D8
    muAdvSealWinMount m_winMount; // 0x447C
    nw4r::g3d::G3dObj* m_group; // 0x1AEDC the scene group of the menu
    MuObject* m_models[11];     // 0x1AEE0
    MuObject** m_modelPtr0;     // 0x1AF0C
    MuObject** m_modelPtr1;     // 0x1AF10
    MuObject** m_modelPtr2;     // 0x1AF14
    gfTask* unk1AF18;           // 0x1AF18 HYPOTHESIS
    u32 unk1AF1C;               // 0x1AF1C
    u32 unk1AF20;               // 0x1AF20
    nw4r::g3d::G3dObj* unk1AF24; // 0x1AF24 HYPOTHESIS
    s8 m_resultState;           // 0x1AF28
    char _1AF29[2];
    u8 m_resultTimer;           // 0x1AF2B
    char _1AF2C[0x1AF94 - 0x1AF2C];
    u32 m_effect1AF94;          // 0x1AF94
    u32 m_effect1AF98;          // 0x1AF98
    u32 m_effect1AF9C;          // 0x1AF9C
    u32 m_effect1AFA0;          // 0x1AFA0
    u32 m_effect1AFA4;          // 0x1AFA4
    char _1AFA8[0x1AFDC - 0x1AFA8];
    u32 m_effect1AFDC;          // 0x1AFDC
    char _1AFE0[0x1AFE8 - 0x1AFE0];
    u32 m_effect1AFE8;          // 0x1AFE8 HYPOTHESIS
    u32 m_charaEffect[5];       // 0x1AFEC the icons of the fighters that can use the sticker
    s32 m_infoAnmState;         // 0x1B000
    Vec2f m_heldPos;            // 0x1B004 HYPOTHESIS: where the sticker that is held was pasted
    s32 m_savedSortKind;        // 0x1B00C
    s32 m_savedSortOrder;       // 0x1B010
    gfArchive* m_archive;       // 0x1B014

    muAdvSealTask(gfArchive* arc);
    virtual ~muAdvSealTask();
    static void getResourcePackData(const char** ppath, u32* psize);
    static muAdvSealTask* create(const muAdvSealTaskParam* param, gfArchive* arc);
    static void set_info_anm(int idx);
    void end_result();
    void write_savedata();
    void set_pad_type(const gfPadStatus* pad);
};
static_assert(sizeof(muAdvSealTask) == 0x1B018, "Size is the wrong size!");
#else
struct muAdvSealTask : public gfTask {
    u32 unk40;
    u8 m_padKind; // 0x44 HYPOTHESIS: 1 when the menu is driven by the Wii Remote held sideways

    static void getResourcePackData(const char** ppath, u32* psize);
    static muAdvSealTask* create(const muAdvSealTaskParam* param, gfArchive* arc);
    void set_pad_type(const gfPadStatus* pad);
};
// TODO size

// The sticker list window (owned sticker kinds and counts).
class muAdvSealWinList {
public:
    struct Item {
        const u32* m_data;  // 0x0 HYPOTHESIS: the sticker record (its id first)
        s16 m_count;        // 0x4
    };

    Item m_items[0x500];    // 0x0
    int m_numItems;         // 0x2800
    char _2804[0x3C09 - 0x2804];
    u8 m_flags;             // 0x3C09 0x8 | 0x4: the list must be redrawn
    char _3C0A[0x3CB0 - 0x3C0A];
    int m_sortKind;         // 0x3CB0
    int m_sortOrder;        // 0x3CB4

    void list_sort(int kind, int order);
    void list_sort_kind(int kind, int order);
    bool add_seal_num(u32 id, int num);
};
#endif
