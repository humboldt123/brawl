#pragma once
// Local BrawlHeaders shadow: adds the sticker menu task's pad handling and its window classes.

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_task.h>
#include <types.h>
#ifdef MU_ADV_SEAL_IMPL
#include <gf/gf_file_io_handle.h>
#include <gf/gf_pad_status.h>
#include <mu/adv/mu_adv_seal_list.h>
#include <mu/adv/mu_adv_seal_tex_mgr.h>
#include <mu/adv/mu_adv_seal_win_notice.h>
#include <mu/adv/mu_seal_figure_status.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <ty/ty_seal_listmng.h>
#endif

class gfPadStatus;
class CameraController;
class IfSnapSaveTask;

struct muAdvSealTaskParam {
#ifdef MU_ADV_SEAL_IMPL
    u8 m_padKind; // 0x0
    char _1[3];
#else
    u32 unk0;
#endif
    u32 unk4;
};
static_assert(sizeof(muAdvSealTaskParam) == 0x8, "Size is the wrong size!");

#ifdef MU_ADV_SEAL_IMPL
typedef muSealFigureStatus::Seal muAdvSealRecord;
static_assert(sizeof(muAdvSealRecord) == 0x64, "Class is wrong size!");

// The sticker list window (owned sticker kinds and counts).
class muAdvSealWinList {
public:
    struct Item {
        muAdvSealRecord* m_data; // 0x0 HYPOTHESIS: the sticker record (its id first)
        s16 m_count;        // 0x4
        s16 m_savedCount;   // 0x6 HYPOTHESIS: the count when the menu was opened
    };

    Item m_items[0x500];        // 0x0
    int m_numItems;             // 0x2800
    Item* m_order[0x500];       // 0x2804 the shown items in their sorted order
    int m_numOrder;             // 0x3C04
    muAdvSealList m_list;       // 0x3C08 the cursor in the list of stickers
    muAdvSealList m_menuList;   // 0x3C5C the cursor in the sort and narrow windows
    int m_sortKind;             // 0x3CB0
    int m_sortOrder;            // 0x3CB4
    bool m_isNarrowOk[8];       // 0x3CB8 HYPOTHESIS: whether narrow kind n - 1 leaves any sticker ([0]: all)
    int unk3CC0;                // 0x3CC0
    int unk3CC4;                // 0x3CC4
    int unk3CC8;                // 0x3CC8
    int unk3CCC;                // 0x3CCC HYPOTHESIS: the open window: 0 the list, 1 sort, 2 narrow, 3 total
    int unk3CD0;                // 0x3CD0
    u32 m_effect3CD4;           // 0x3CD4 HYPOTHESIS
    u32 m_effect3CD8;           // 0x3CD8
    u32 m_effect3CDC[13];       // 0x3CDC the lines
    u32 m_effect3D10[13];       // 0x3D10 the stickers of the lines
    u32 m_effect3D44;           // 0x3D44
    u32 m_effect3D48;           // 0x3D48 the cursor
    u32 m_effect3D4C;           // 0x3D4C
    u32 m_effect3D50[5];        // 0x3D50
    u32 m_effect3D64;           // 0x3D64
    u32 m_effect3D68;           // 0x3D68
    u32 m_effect3D6C;           // 0x3D6C
    u32 m_effect3D70[10];       // 0x3D70
    u32 m_effect3D98;           // 0x3D98
    u32 m_effect3D9C;           // 0x3D9C the scroll bar
    u32 m_effect3DA0;           // 0x3DA0

    void list_sort(int kind, int order);
    void list_sort_kind(int kind, int order);
    bool add_seal_num(u32 id, int num) __attribute__((never_inline)); // MATCH-ONLY: the original calls it
    void init(MuMsg* msg);
    void leave(); // HYPOTHESIS: moves the hand from the list to the figure
    void change_tag(int window);
    void update(u32 held, u32 trigger, u32 stick, const gfPadStatus* pad, int isActive, u32* window, MuMsg* msg);
};
static_assert(sizeof(muAdvSealWinList) == 0x3DA4, "Class is wrong size!");

class muAdvSealWinMount {
public:
    int unk0;                   // 0x0
    int unk4;                   // 0x4
    int unk8;                   // 0x8
    s32 m_curIdx;               // 0xC 0 and 1 the buttons, 2 and up the stickers from top to bottom, -1 none
    int m_curFigure;            // 0x10 HYPOTHESIS
    int m_numFigures;           // 0x14 HYPOTHESIS
    muSealFigureWork m_figures[51]; // 0x18 HYPOTHESIS
    int unk1677C;               // 0x1677C
    int unk16780;               // 0x16780 HYPOTHESIS: the slot of the sticker that is held, -1 none
    int unk16784;               // 0x16784
    int unk16788;               // 0x16788
    float unk1678C;             // 0x1678C
    Vec2f unk16790;             // 0x16790 HYPOTHESIS: the position of the hand
    Vec2f unk16798;             // 0x16798 HYPOTHESIS: the position the hand moves to
    Vec2f unk167A0;             // 0x167A0 HYPOTHESIS: the speed of the hand
    s8 unk167A8;                // 0x167A8 HYPOTHESIS: frames until the outline models follow the cursor
    char _167A9[3];
    int m_texHandle[65];        // 0x167AC HYPOTHESIS: muAdvSealTexMgr handles of the pasted stickers, [64] the preview
    u8 m_texState[65];          // 0x168B0 HYPOTHESIS: [64] 1 registered, 2 loading by name
    u8 unk168F1;                // 0x168F1 HYPOTHESIS: the texture state of the outline models
    u8 unk168F2;                // 0x168F2 HYPOTHESIS: the animation of the held sticker: 1 it overlaps, 3 it is free, 0xFF none yet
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
    u32 m_effect16A50[4];       // 0x16A50 HYPOTHESIS: the corners of the sticker that is held

    static void set_preview(u32 effect, const muAdvSealRecord* rec, nw4r::g3d::ResFile* arc);
    void set_preview(const muAdvSealRecord* rec); // HYPOTHESIS: shows the sticker as the preview, NULL hides it
    void peel_update();
    void init();
    void enter();
    void change_cur(int cur, int dir, bool isNow);
    bool paste_start(u32 id, bool isRandom); // HYPOTHESIS: pastes a sticker
    int delete_seal(int slot, int isPeel, int se); // HYPOTHESIS: removes a sticker, returns the next cursor position
    void finish_start() __attribute__((never_inline)); // MATCH-ONLY: the original calls it.
                         // HYPOTHESIS: starts to peel all stickers off
    int change_player_no(int move); // HYPOTHESIS: changes the figure
    bool cur_mv(int* cur, u32 buttons);
    void redraw_seal(); // HYPOTHESIS: sets the models of all pasted stickers
    void update(u32 held, u32 trigger, const gfPadStatus* pad, int isActive, u32* window);
};
static_assert(sizeof(muAdvSealWinMount) == 0x16A60, "Class is wrong size!");

struct muAdvSealTask : public gfTask {
    u32 unk40;                  // 0x40
    u8 m_padKind;               // 0x44 HYPOTHESIS: 1 when the menu is driven by the Wii Remote held sideways
    u8 unk45;                   // 0x45 HYPOTHESIS: the step of the loading, 0 done
    gfFileIOHandle m_fileHandle; // 0x48
    void* unk4C;                // 0x4C
    void* unk50;                // 0x50
    int unk54;                  // 0x54
    muMenuController m_controller; // 0x58
    gfPadStatus m_pad;          // 0x100
    CameraController* unk140;   // 0x140
    muAdvSealTexMgr m_texMgr;   // 0x144
    nw4r::g3d::ResFile unk668;  // 0x668
    nw4r::g3d::ResFile unk66C;  // 0x66C
    nw4r::g3d::ResFile unk670;  // 0x670
    nw4r::g3d::ResFile unk674;  // 0x674
    nw4r::g3d::ResFile unk678;  // 0x678 HYPOTHESIS: archive data the sticker textures are loaded with
    nw4r::g3d::ResFile unk67C;  // 0x67C
    muObjProcessTask* unk680;   // 0x680
    MuMsg* unk684;              // 0x684
    MuMsg* unk688;              // 0x688
    MuMsg* unk68C;              // 0x68C
    MuMsg* unk690;              // 0x690
    void* unk694;               // 0x694
    void* unk698;               // 0x698
    void* unk69C;               // 0x69C
    tySealListDataManager* m_sealList; // 0x6A0
    u8 unk6A4;                  // 0x6A4
    u8 unk6A5;                  // 0x6A5
    u8 unk6A6;                  // 0x6A6
    muAdvSealWinNoticeSeal m_notice; // 0x6A8
    u32 unk6D4;                 // 0x6D4
    muAdvSealWinList m_winList; // 0x6D8
    muAdvSealWinMount m_winMount; // 0x447C
    nw4r::g3d::ScnGroup* unk1AEDC; // 0x1AEDC
    MuObject* m_models[11];     // 0x1AEE0
    MuObject** m_modelPtr0;     // 0x1AF0C the outline of the sticker (8)
    MuObject** m_modelPtr1;     // 0x1AF10 the hand (1)
    MuObject** m_modelPtr2;     // 0x1AF14 the fighter (2)
    IfSnapSaveTask* unk1AF18;   // 0x1AF18
    nw4r::g3d::ResFile unk1AF1C; // 0x1AF1C
    void* unk1AF20;             // 0x1AF20
    nw4r::g3d::ScnGroup* unk1AF24; // 0x1AF24
    s8 m_resultState;           // 0x1AF28
    s8 unk1AF29;                // 0x1AF29
    s8 unk1AF2A;                // 0x1AF2A
    u8 m_resultTimer;           // 0x1AF2B
    u8 unk1AF2C;                // 0x1AF2C HYPOTHESIS: the automatic choice was cancelled
    u8 unk1AF2D;                // 0x1AF2D HYPOTHESIS: it went once through the whole list
    char _1AF2E[2];
    int unk1AF30;               // 0x1AF30 HYPOTHESIS: the tries that are left
    int unk1AF34;               // 0x1AF34
    int unk1AF38;               // 0x1AF38 HYPOTHESIS: the place in the sorted list
    muAdvSealList unk1AF3C;     // 0x1AF3C
    u32 m_effect1AF90;          // 0x1AF90
    u32 m_effect1AF94;          // 0x1AF94
    u32 m_effect1AF98;          // 0x1AF98
    u32 m_effect1AF9C;          // 0x1AF9C
    u32 m_effect1AFA0;          // 0x1AFA0
    u32 m_effect1AFA4;          // 0x1AFA4
    u32 m_effect1AFA8[12];      // 0x1AFA8
    u32 m_effect1AFD8;          // 0x1AFD8
    u32 m_effect1AFDC;          // 0x1AFDC
    u32 m_effect1AFE0;          // 0x1AFE0
    u32 m_effect1AFE4;          // 0x1AFE4
    u32 m_effect1AFE8;          // 0x1AFE8 HYPOTHESIS
    u32 m_effect1AFEC[5];       // 0x1AFEC the faces of the fighters that can use the sticker
    s32 m_infoAnmState;         // 0x1B000
    Vec2f unk1B004;             // 0x1B004 HYPOTHESIS: where the held sticker was
    s32 m_savedSortKind;        // 0x1B00C
    s32 m_savedSortOrder;       // 0x1B010
    gfArchive* m_archive;       // 0x1B014

    static void getResourcePackData(const char** ppath, u32* psize);
    static muAdvSealTask* create(const muAdvSealTaskParam* param, gfArchive* arc);
    static void set_info_anm(int idx);
    void end_result();
    void set_pad_type(const gfPadStatus* pad);
    muAdvSealTask(gfArchive* arc);
    virtual ~muAdvSealTask();
    virtual void processDefault();
    bool load_process(); // HYPOTHESIS: loads the data, true when it is done
    void init_process(); // HYPOTHESIS: makes the models
    void write_savedata(); // HYPOTHESIS: writes the stands to the save data
    static void set_info(const muAdvSealRecord* rec, int num); // HYPOTHESIS: shows the text of a sticker, or line num without one
    void start_result(int state); // HYPOTHESIS: opens a result window
    void get_cur_base(float* x, float* y, int idx);
    void fn_27_2CAAA4(const gfPadStatus* pad); // HYPOTHESIS: shows the buttons of the controller type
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
