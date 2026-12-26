// TODO: clean up - raw offset accesses kept to get a match; define the struct with named fields and replace the *(T*)(p + 0x..) casts with readable member accesses
#define IT_MANAGER_IMPL
#define IT_GEN_SHEET_KIND_INLINE_CTOR // the static sheets are set directly by the initializer
#define SO_EVENT_OBSERVER_CHECK_ORDER
#include <string.h>
#include <types.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_task_scheduler.h>
#include <ft/ft_manager.h>
#include <st/stage.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <gm/gm_global_mode_melee.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/area/so_area_module_impl.h>
#include <so/so_archive_db.h>

bool itManager::isSmashPlate(u32 taskId) {
    gfTask* task = gfTask::getTask(taskId);
    if (task != NULL && task->m_taskCategory == gfTask::Category_Item) {
        BaseItem* item = dynamic_cast<BaseItem*>(task);
        if (item != NULL && item->m_kind == Item_Adventure_SmashPlate) {
            return !item->isSmashPlateFigurelized();
        }
    }
    return false;
}

int itManager::lotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind) {
    return safeLotCreateItem(items, sheet, genId, pos, pos, createOwnerTaskId, ownerTaskId, kind);
}

int itManager::lotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind) {
    soArrayVector<BaseItem*, 1> items;
    return safeLotCreateItem(&items, sheet, genId, pos, pos, createOwnerTaskId, ownerTaskId, kind);
}

int itManager::safeLotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind) {
    soArrayVector<BaseItem*, 1> items;
    return safeLotCreateItem(&items, sheet, genId, safePos, pos, createOwnerTaskId, ownerTaskId, kind);
}

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {



// itManager::checkCreatableItem (0x2A5EE0, unnamed): whether the item kind may be created right now (match state, free
// instance slots, per-kind limits)


// itManager::initializeSmashBallFlags (0x2A95B4, unnamed) / itManager::initializeDragoonFlags (0x2A97A4, unnamed)


// gm (main module): whether a Dragoon is already in play / mark that one has been used (unnamed)
int fn_800526E4();
void fn_80052694();



// gmCheckGlobalItemSwitch (main, unnamed): whether the item may appear in the match
bool fn_8005136C(int itemKind);
extern char lbl_27_data_79068[];

// gm (main module, unnamed): gmCheckRandomCDAllAcquired, gmLotSeal(level), gmLotFigure(), gmSetRarePokemonInfo(index)
int fn_80051A6C();
u32 fn_80051844(u32 level);
u32 fn_800516F0();
void fn_80056DB0(int index);

// itManager::findLowPriorityItemInstance (0x2A8054, unnamed): an item that may be recycled when the pool is full
// itManager::removeItemAfter (0x2A7114, unnamed): bookkeeping after an item left (kind counters, lottery state)
extern const int lbl_27_rodata_47C8[NUM_IT_KINDS];
extern const u8 lbl_27_rodata_4A90[NUM_IT_KINDS];
extern const int lbl_27_rodata_4B48[NUM_IT_KINDS];

int itManager::getItemVariationNum(int kind) {
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (!valid) {
        return 0;
    }
    int count = lbl_27_rodata_47C8[kind];
    return count < 0 ? -count : count;
}

int itManager::getItemKindArchiveRefBrresItKind(int kind, bool unk) {
    if (kind == -3) {
        return kind;
    }
    if (kind < 0 || kind >= NUM_IT_KINDS) {
        return kind;
    }
    int ref = lbl_27_rodata_4B48[kind];
    if (ref == -1) {
        return kind;
    }
    return getItemKindArchiveRefBrresItKind(ref, false);
}

int itManager::getItemKindArchiveGroup(int kind, int variation) {
    if (kind < 0 || kind >= NUM_IT_KINDS) {
        return 0;
    }
    if (getItemVariationNum(kind) > 0 && (kind == 0xF || kind == 7 || kind == 3 || kind == 10 || kind == 0x14 || kind == 0x8F)) {
        return static_cast<u8>(lbl_27_rodata_4A90[kind] + variation);
    }
    getItemKindArchiveRefBrresItKind(kind, false);
    return lbl_27_rodata_4A90[kind];
}

// BYTES: the unit's per item kind tables, in .rodata order. The functions that use three or more of them address them off
// one shared base, so they are defined here rather than declared.
// per kind variation count (the sign is a flag)
extern const int lbl_27_rodata_47C8[NUM_IT_KINDS] = {
    0, 0, 0, -3, 0, 0, -2, -3, 0, 0, -3, -1000, 0, 0, 0, -3, 0, 0, 0, 0, -3, 0, 0, -1000,
    0, 0, 0, 0, 0, 0, 0, 0, -2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -1000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -29, 0, 0, 0, 0, 0, 25, 0,
    0, 0, 0, -3, -3, -12, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// per kind archive group index
extern const u8 lbl_27_rodata_4A90[NUM_IT_KINDS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3,
    4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// per kind: the kind whose Brres this kind borrows (-1 none), may chain; a second list of the same length follows
extern const int lbl_27_rodata_4B48[NUM_IT_KINDS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 20, -1, -1,
    -1, -1, -1, -1, -1, -1, 29, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, 49, -1, -1, 81, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 92, 92, 92,
    92, 92, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 134, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, 145, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 162, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
// per kind sound group of the archive
extern const int lbl_27_rodata_4E10[NUM_IT_KINDS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 135, 135, 140, 141, 142, 142, 142, 121, 127, 126,
    138, 138, 138, 120, 122, 122, 128, 128, 139, 133, 133, 145, 134, 136, 129, 125, 125, 124, 143, 143, 144, 144, 144, 146,
    137, 137, 131, 137, 137, 132, 120, 123, 130, 130,
};
// per kind lottery group (-3 and out-of-range kinds map to themselves)
extern const int lbl_27_rodata_50D8[NUM_IT_KINDS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, 98, 99, 100, 100, 102, 103, 104, 105, 106, 107, 108, 108, 110, 110, 112, 113, 114, 115, 115, 117, 118, 118,
    120, 121, 122, 123, 124, 125, 125, 127, 128, 129, 130, 131, 132, 133, 134, 134, 136, 137, 138, 138, 138, 141, 142, 143,
    144, 144, 144, 147, 148, 148, 150, 150, 152, 153, 153, 155, 156, 157, 158, 159, 159, 161, 162, 162, 164, 164, 164, 167,
    171, 171, 170, 171, 171, 173, 147, 175, 176, 176,
};
// per kind: the kinds whose archives it depends on (-2 marks a weapon, -1 ends the list)
extern const s16 lbl_27_rodata_53A0[NUM_IT_KINDS][7] = {
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 14, -1 }, { -2, -1 }, { -1, -1 },
    { 17, -1 }, { -2, -1 }, { -1, -1 }, { -1, -1 }, { 21, -1 }, { 22, -2, -1 }, { -2, -1 }, { -1, -1 },
    { 25, -1 }, { -2, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 30, -1 }, { -2, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -2, -1 }, { -1, -1 }, { 38, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 45, -1 }, { -2, -1 }, { 48, 47, -1 }, { -2, -1 },
    { -2, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { 59, -1 }, { -2, -1 }, { -1, -1 }, { 62, -1 }, { -2, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { 38, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 6, 19, 4, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 93, 94, 95, 96, 97, -1 }, { -2, -1 }, { -2, -1 }, { -2, -1 },
    { -2, -1 }, { -2, -1 }, { -1, -1 }, { 23, -1 }, { 101, -1 }, { -2, -1 }, { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 109, -1 }, { -2, -1 }, { 111, -1 }, { -2, -1 },
    { 51, -1 }, { -1, -1 }, { -1, -1 }, { 116, -1 }, { -2, -1 }, { -1, -1 }, { 119, -1 }, { -2, -1 },
    { 35, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 11, -1 }, { 126, -1 }, { -2, -1 }, { -1, -1 },
    { 47, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 135, -1 }, { -2, -1 },
    { -1, -1 }, { -1, -1 }, { 139, 140, -1 }, { -2, -1 }, { -2, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
    { 145, 146, -1 }, { -2, -1 }, { -2, -1 }, { 174, -1 }, { 149, -1 }, { -2, -1 }, { 151, -1 }, { -2, -1 },
    { -1, -1 }, { 154, -1 }, { -2, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 160, -1 },
    { -2, -1 }, { -1, -1 }, { 163, -1 }, { -2, -1 }, { 165, 166, -1 }, { -2, -1 }, { -2, -1 }, { -1, -1 },
    { 169, -2, -1 }, { -2, -1 }, { -1, -1 }, { 172, 168, 169, -1 }, { -2, -1 }, { 29, 27, 17, -1 }, { -2, -1 }, { -1, -1 },
    { 177, -1 }, { -2, -1 },
};
// per kind tables: item group (int), uses an item model (u8), name (char*), variation count (int, sign = flag), weapon
// item cache (0 unknown, 1 yes, 2 no), the weapon id lists (7 shorts per kind)
// the four item kinds a basic-gen lottery pulls in when the "all items" flag (0x14A0) is clear
extern u32 lbl_27_data_737A0[];
// the two generator sheets that are never picked as the random basic sheet (stage kind, level)
// BYTES: the unit's .bss objects, in address order (addressed off one shared base).
extern itGenSheetKind lbl_27_bss_6490(static_cast<Stages::srStageKind>(0xFF), 0);
extern itGenSheetKind lbl_27_bss_6498(static_cast<Stages::srStageKind>(0xFF), 1);
// per kind: whether it is a weapon item (0 unknown, 1 yes, 2 no)
extern int lbl_27_bss_64A0[NUM_IT_KINDS] = { 0 };
// per kind customizers and their initialization flag
extern itCustomizerInterface* lbl_27_bss_6768[NUM_IT_KINDS] = { 0 };
extern signed char lbl_27_bss_6A30 = 0;
// HYPOTHESIS: the item manager singleton (ftManager reads the same word as an "items enabled" flag).
extern itManager* g_ftItemEnabled = NULL;
itItemStartupArchive lbl_27_bss_6A38;
// the buffer the generator sheet path is built in
extern char lbl_27_bss_6A58[0x3C4] = { 0 };
// the all-clear base item switch of the Tabemono (food) lottery
extern u32 lbl_27_data_7419C;

void fprintf(void* unk1, void* unk2, ...);
void abort();
extern u8 __files[];
extern u8 lbl_27_data_7908C[];

int snprintf(char* s, size_t n, const char* format, ...);

// BYTES: the unit's .data tables, in order (the path builders address them off one shared base).
// the root folder prefix of every item archive path
extern char* lbl_27_data_71BEC = "";
// per kind item group
extern int lbl_27_data_71BF0[NUM_IT_KINDS] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 0, 8, 8, 8, 8, 8, 1, 5, 5, 5, 6, 6, 6, 6, 7, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
};
// per kind: has item archives of its own
extern u8 lbl_27_data_71EB8[NUM_IT_KINDS] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};
// per kind: uses an item model
extern u8 lbl_27_data_71F6C[NUM_IT_KINDS] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1,
    1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1,
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0,
    1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1,
    1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1,
    1, 0, 1, 1, 0, 1, 1, 1, 1, 1,
};
// per kind archive folder name
extern char* lbl_27_data_72790[NUM_IT_KINDS] = {
    "assist", "badge", "banana", "barrel", "beamsword", "bill",
    "bombhei", "box", "bumper", "capsule", "carrierbox", "cd",
    "chewing", "clacker", "clackershot", "coin", "curry", "curryshot",
    "deku", "doseisan", "dragoon", "dragoonset", "dragoonsight", "figure",
    "fireflower", "fireflowershot", "freezer", "goldenhammer", "greenshell", "hammer",
    "hammerhead", "Harisen", "heart", "homerunbat", "kusudama", "manaphyheart",
    "maximtomato", "mushd", "mushroom", "metalblock", "pasaran", "pitfall",
    "pokeball", "powderbox", "raygun", "raygunshot", "ripstick", "ripstickflower",
    "ripstickshot", "sandbag", "screw", "seal", "sensorbomb", "slow",
    "smartbomb", "smashball", "smokescreen", "spring", "starrod", "starrodshot",
    "soccerball", "superscope", "superscopeshot", "superstar", "tabemono", "teamhealing",
    "thunder", "unira", "usagihat", "warpstar", "advfigure", "key",
    "smashplate", "stock", "apple", "mbclab", "mbshell", "pellet",
    "vegetable", "sandbagHr", "aroaros", "patapata", "patapatag", "cbox",
    "diddypeanuts", "linkbomb", "peachdaikon", "robotgyro", "seed", "snakegrenade",
    "szerosuitarmor", "toonlinkbomb", "wariobike", "wariobikea", "wariobikeb", "wariobikec",
    "wariobiked", "wariobikee", "achamo", "cerebi", "chicorita", "chicoritashot",
    "entei", "fire", "gonbe", "deoxys", "groudon", "gokulin",
    "hitodeman", "hitodemanshot", "houou", "hououshot", "jirachi", "kabigon",
    "kireihana", "kyogre", "kyogreshot", "latiaslatios", "lugia", "lugiashot",
    "manaphy", "manyula", "marumine", "metagross", "mew", "nyarth",
    "nyarthshot", "pochama", "togepy", "tosakinto", "sirnight", "sonans",
    "suicune", "usohachi", "andross", "androssshot", "barbara", "cyborg",
    "customrobo", "customrobobomb", "customrobogun", "goroh", "devil", "excitebike",
    "jeff", "jeffpencilrocket", "jeffpencilbullet", "jugem", "joe", "joeshot",
    "hammerbros", "hammerbroshammer", "heririn", "katana", "katanaana", "kururi",
    "lin", "littlemac", "metroid", "nintendogs", "nintendogshi", "resetsan",
    "robin", "robinshot", "saki", "sakishot", "sakishot2", "shadow",
    "soldier", "soldiershot", "stafy", "tank", "tankshot", "tingle",
    "togezo", "waluigi", "wright", "wrightbuil",
};
// per kind archive file name
extern char* lbl_27_data_731C0[NUM_IT_KINDS] = {
    "Assist", "Badge", "Banana", "Barrel", "BeamSword", "Bill",
    "Bombhei", "Box", "Bumper", "Capsule", "CarrierBox", "Cd",
    "Chewing", "Clacker", "ClackerShot", "Coin", "Curry", "CurryShot",
    "Deku", "Doseisan", "Dragoon", "DragoonSet", "DragoonSight", "Figure",
    "FireFlower", "FireFlowerShot", "Freezer", "GoldenHammer", "GreenShell", "Hammer",
    "HammerHead", "Harisen", "Heart", "HomeRunBat", "Kusudama", "ManaphyHeart",
    "MaximTomato", "MushD", "Mushroom", "MetalBlock", "Pasaran", "Pitfall",
    "PokeBall", "PowderBox", "RayGun", "RayGunShot", "RipStick", "RipStickFlower",
    "RipStickShot", "Sandbag", "Screw", "Seal", "SensorBomb", "Slow",
    "SmartBomb", "SmashBall", "SmokeScreen", "Spring", "StarRod", "StarRodShot",
    "SoccerBall", "SuperScope", "SuperScopeShot", "SuperStar", "Tabemono", "TeamHealing",
    "Thunder", "Unira", "UsagiHat", "Warpstar", "AdvFigure", "Key",
    "SmashPlate", "Stock", "Apple", "Mbclab", "Mbshell", "Pellet",
    "Vegetable", "SandbagHr", "Aroaros", "Patapata", "PatapataG", "CBox",
    "DiddyPeanuts", "LinkBomb", "PeachDaikon", "RobotGyro", "Seed", "SnakeGrenade",
    "SZeroSuitArmor", "ToonLinkBomb", "WarioBike", "WarioBikeA", "WarioBikeB", "WarioBikeC",
    "WarioBikeD", "WarioBikeE", "Achamo", "Cerebi", "Chicorita", "Chicoritashot",
    "Entei", "Fire", "Gonbe", "Deoxys", "Groudon", "Gokulin",
    "Hitodeman", "HitodemanShot", "Houou", "HououShot", "Jirachi", "Kabigon",
    "Kireihana", "Kyogre", "Kyogreshot", "LatiasLatios", "Lugia", "LugiaShot",
    "Manaphy", "Manyula", "Marumine", "Metagross", "Mew", "Nyarth",
    "NyarthShot", "Pochama", "Togepy", "Tosakinto", "Sirnight", "Sonans",
    "Suicune", "Usohachi", "Andross", "AndrossShot", "Barbara", "Cyborg",
    "Customrobo", "CustomroboBomb", "CustomroboGun", "Goroh", "Devil", "Excitebike",
    "Jeff", "JeffPencilRocket", "JeffPencilBullet", "Jugem", "Joe", "JoeShot",
    "Hammerbros", "HammerbrosHammer", "Heririn", "Katana", "KatanaAna", "Kururi",
    "Lin", "Littlemac", "Metroid", "Nintendogs", "NintendogsHi", "Resetsan",
    "Robin", "RobinShot", "Saki", "SakiShot", "SakiShot2", "Shadow",
    "Soldier", "SoldierShot", "Stafy", "Tank", "Tankshot", "Tingle",
    "Togezo", "Waluigi", "Wright", "WrightBuil",
};
extern char lbl_27_data_73488[] = "UnknownItem";
extern char* lbl_27_data_73534[9] = {
    "SITUATION_NONE", "SITUATION_GROUND", "SITUATION_CLIFF", "SITUATION_AIR", "SITUATION_WATER", "SITUATION_RESTRAINT",
    "SITUATION_OUTFIELD", "SITUATION_LADDER", "SITUATION_ODD",
};
extern char lbl_27_data_73558[] = "itManager";
extern char* lbl_27_data_735C0[8] = {
    "NONE", "SLEEP_MAKING_COMMON", "SLEEP", "FINALIZE", "FINALIZE_LAST", "MAKING",
    "STANDBY", "RELOAD",
};
extern char lbl_27_data_735E0[] = "ERROR";
extern char lbl_27_data_735E8[] = "UNKNOWN";
extern char* lbl_27_data_7360C[5] = {
    "NONE", "MELEE", "ADV", "BREAK", "RESULT",
};

} // extern "C"

bool itManager::isItemSwitch(int unk1) {
    if ((u32)unk1 >= NUM_IT_KINDS) {
        fprintf(__files + 0xA0, lbl_27_data_7908C);
        abort();
    }
    return (((u32*)&m_itemSwitch)[(u32)unk1 >> 5] & (1 << (unk1 & 31))) != 0;
}

BaseItem* itManager::createItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation, int createOwnerTaskId, soResourceModule* resourceModule, u8 groupNo, int brresId, int texResIndex, int texResId) {
    return createBaseItem(safePos, pos, lr, kind, variation, createOwnerTaskId, -1, resourceModule, groupNo, brresId, texResIndex, texResId, 20);
}

BaseItem* itManager::createItem(Vec3f* pos, float lr, itKind kind, u32 variation, int createOwnerTaskId, soResourceModule* resourceModule, u8 groupNo, int brresId, int texResIndex, int texResId) {
    return createBaseItem(pos, pos, lr, kind, variation, createOwnerTaskId, -1, resourceModule, groupNo, brresId, texResIndex, texResId, 20);
}

BaseItem* itManager::createItem(itKind kind, u32 variation, int createOwnerTaskId, soResourceModule* resourceModule, u8 groupNo, int brresId, int texResIndex, int texResId) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    return createBaseItem(&pos, &pos, 1.0f, kind, variation, createOwnerTaskId, -1, resourceModule, groupNo, brresId, texResIndex, texResId, 20);
}

void itManager::removeItem(BaseItem* item) {
    if (item != NULL) {
        for (s32 i = 0; i < m_itemArrayList.size(); i++) {
            if (m_itemArrayList.at(i) == item) {
                m_itemArrayList.erase(i);
                removeItemSub(item, 0, 1);
                return;
            }
        }
    }
}

void itManager::removeItem1(int createOwnerTaskId) {
    if ((u32)createOwnerTaskId != -1U) {
        for (s32 i = 0; i < m_itemArrayList.size(); i++) {
            BaseItem*& item = m_itemArrayList.at(i);
            if (item != NULL && (u32)createOwnerTaskId == (u32)item->m_createOwnerTaskId) {
                m_itemArrayList.erase(i);
                removeItemSub(item, 0, 1);
                i--;
            }
        }
    }
}

u32 itManager::getItemNum(itKind kind, int variation, int taskId, int genId) {
    u32 count = 0;
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem* item = itemAt(i);
        if (item != NULL && (((s32) kind == (s32) item->m_kind) || ((s32) kind == -1)) &&
            ((variation == 0) || (variation == (s32) item->m_variation)) &&
            (((u32) (taskId + 0x10000) == 0xFFFF) || ((u32) taskId == (u32) item->m_createOwnerTaskId)) &&
            (((u32) (genId + 0x10000) == 0xFFFF) || ((u32) genId == (u32) item->m_genId))) {
            count++;
        }
    }
    return count;
}

BaseItem* itManager::getItemFromInstanceId(int instanceId) {
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem* item = m_itemArrayList.at(i);
        if (item != NULL && (u32)instanceId == (u32)item->m_instanceId) {
            return item;
        }
    }
    return NULL;
}

itManager* itManager::getInstance() {
    return g_ftItemEnabled;
}

bool itManager::isCreatableItem(itKind kind, int variation) {
    return checkCreatableItem(kind, variation, false) != 0;
}

u32 itManager::getItemNum(itKind kind) {
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (valid) {
        return m_itemNums[kind];
    }
    return 0;
}

// HYPOTHESIS: virtual slots of BaseItem past the declared ones (0x1F8: place the item, 0x258: finish before it is reused);
// the item vtable pointer sits at +0x3C, the first virtual at vtable offset 8.
#define IT_V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define IT_V16(n) IT_V4(n##a) IT_V4(n##b) IT_V4(n##c) IT_V4(n##d)
struct ItemSlotPad {
    u8 pad[0x3C];
};
struct ItemSlot1F8 : ItemSlotPad {
    IT_V16(a0) IT_V16(a1) IT_V16(a2) IT_V16(a3) IT_V16(a4) IT_V16(a5) IT_V16(a6) IT_V4(b0) IT_V4(b1) IT_V4(b2)
    virtual void unk1F8(Vec3f* pos, float lr, float unk);
};
struct ItemSlot258 : ItemSlotPad {
    IT_V16(a0) IT_V16(a1) IT_V16(a2) IT_V16(a3) IT_V16(a4) IT_V16(a5) IT_V16(a6) IT_V16(a7) IT_V16(a8) IT_V4(b0)
    virtual void unk258();
};

template <class T> static inline T& itManagerField(itManager* manager, int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(manager) + offset);
}
template <class T> static inline const T& itManagerField(const itManager* manager, int offset) {
    return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(manager) + offset);
}

// Kinds that share another kind's lottery group map to that group's kind (-3 and out-of-range kinds map to themselves).
static inline int lotGroupKindOf(int kind) {
    int group;
    if (kind == -3) {
        group = kind;
    } else if (kind < 0 || kind >= NUM_IT_KINDS) {
        group = kind;
    } else {
        group = lbl_27_rodata_50D8[kind];
    }
    return group;
}

BaseItem* itManager::createItemInstance(itCreate* create) {
    BaseItem* pooled;
    BaseItem* created;
    if (itManagerField<u8>(this, 0x14A2) != 0) {
        if (m_itemArrayList3.size() <= 0) {
            int group, kind, variation, lotKind;
            BaseItem* old = findLowPriorityItemInstance();
            if (old == NULL) {
                return NULL;
            }
            kind = old->m_kind;
            variation = old->m_variation;
            if (kind == -3) {
                group = kind;
            } else if (kind < 0 || kind >= 0xB2) {
                group = kind;
            } else {
                group = lbl_27_rodata_50D8[kind];
            }
            if (kind == 0x2A) {
                lotKind = old->getLotCreateItKind();
            } else {
                lotKind = -1;
            }
            old->reqLostEffect();
            if (kind == 0x37) {
                itManagerField<int>(this, 0x1480) = itManagerField<int>(this, 0x1490);
            } else if (kind == 0x14) {
                setExistDragoonParts(variation, 0);
            } else if (kind == 0x15) {
                u32 flags = itManagerField<u32>(this, 0x1494) & ~0x10;
                itManagerField<u32>(this, 0x1494) = flags;
                if (itManagerField<u8>(this, 0x149C) != 0) {
                    itManagerField<u32>(this, 0x1494) = flags | 1;
                }
            }
            reinterpret_cast<ItemSlot258*>(old)->unk258();
            removeItemAfter(kind, variation, group, lotKind);
            old->activate(create);
            return old;
        }
        pooled = m_itemArrayList3.at(0);
        m_itemArrayList3.erase(0);
        pooled->activate(create);
        m_itemArrayList.push(pooled);
        return pooled;
    }
    created = NULL;
    created = new (Heaps::ItemInstance) BaseItem(create);
    if (created == NULL) {
        return NULL;
    }
    created->init();
    created->activate(create->m_pos, create->m_lr, 0.0f, false);
    Vec3f* source = create->m_safePos;
    Vec2f safePos;
    float y = source->m_y;
    float x = source->m_x;
    safePos.m_x = x;
    safePos.m_y = y;
    created->setSafePos(&safePos);
    reinterpret_cast<ItemSlot1F8*>(created)->unk1F8(create->m_pos, create->m_lr, 0.0f);
    m_itemArrayList.push(created);
    return created;
}

void itManager::setItemGenLevel(itGenParam::Level level) {
    m_genLevel = level;
}

void itManager::processDefault() {
    m_needsToProcess = false;
}

void itManager::processUpdate() {
    m_needsToProcess = true;
}

void itManager::preStartSettingSmashBallDropFrame(int frame1, int frame2) {
    if (frame1 < 0) {
        frame1 = -1;
    }
    if (frame2 < 0) {
        frame2 = -1;
    }
    m_smashBallDropFrame1 = frame1;
    m_smashBallDropFrame2 = frame2;
}

const char* itManager::getItemKindName(int kind) {
    if (kind < 0 || kind >= NUM_IT_KINDS) {
        return lbl_27_data_73488;
    }
    return lbl_27_data_731C0[kind];
}

void itManager::setLotRate(int kind, float rate) {
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (!valid) {
        return;
    }
    m_itemLotRates[kind] = rate;
}

float itManager::getLotRate(int kind) {
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (valid) {
        return m_itemLotRates[kind];
    }
    return 0.0f;
}

u8 itManager::isUseItemModel(int kind) {
    if (kind == -3) {
        return 1;
    }
    if (kind < 0 || kind >= NUM_IT_KINDS) {
        return 0;
    }
    return lbl_27_data_71F6C[kind];
}

int itManager::getItemGroup(int kind) {
    if (kind == -3) {
        return 1;
    }
    if (kind < 0 || kind >= NUM_IT_KINDS) {
        return -1;
    }
    return lbl_27_data_71BF0[kind];
}


BaseItem* itManager::getItemFromIndex(u32 index) {
    if (index >= static_cast<u32>(m_itemArrayList.size())) {
        return NULL;
    }
    return m_itemArrayList.at(index);
}

bool itManager::isWeaponItem(int kind) {
    if (lbl_27_bss_64A0[kind] != 0) {
        return lbl_27_bss_64A0[kind] == 1;
    }
    const s16* weapon = lbl_27_rodata_53A0[kind];
    for (int i = 0; i < 7 && *weapon != -1; weapon++, i++) {
        if (*weapon == -2) {
            lbl_27_bss_64A0[kind] = 1;
            return true;
        }
    }
    lbl_27_bss_64A0[kind] = 2;
    return false;
}

void itManager::notifyDrawDone() {
    m_drawDone = true;
}

void itManager::processDebug() { }

void itManager::renderDebug() { }

void itManager::notifyDisposeInstance(bool, int, int taskId) { }

BaseItem* itManager::getSafeItemFromIndex(u32 index) {
    if (index >= static_cast<u32>(m_itemArrayList.size())) {
        return NULL;
    }
    BaseItem* item = m_itemArrayList.at(index);
    if (item == NULL || item->isSafe() == 0) {
        return NULL;
    }
    return item;
}

BaseItem* itManager::getItemFromKind(int kind) {
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem* item = m_itemArrayList.at(i);
        if (item != NULL && kind == item->m_kind) {
            return item;
        }
    }
    return NULL;
}

int itManager::getGenItemNum() {
    int count = 0;
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem* item = itemAt(i);
        if (item != NULL && (u32)item->m_genId != 0xFFFFFFFF) {
            count++;
        }
    }
    return count;
}

int itManager::getItemShotNum() {
    int count = 0;
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem* item = itemAt(i);
        if (item != NULL && isWeaponItem(item->m_kind)) {
            count++;
        }
    }
    return count;
}

void itManager::removeItemAll() {
    for (s32 i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem*& item = m_itemArrayList.at(i);
        if (item != NULL) {
            m_itemArrayList.erase(i);
            removeItemSub(item, 0, 1);
            i--;
        }
    }
    m_itemArrayList.clear();
}

BaseItem* itManager::findLowPriorityItemInstance() {
    BaseItem* best = NULL;
    int bestPriority = 10000;
    int count = m_itemArrayList.size();
    for (int i = 0; i < count; i++) {
        BaseItem* item = itemAt(i);
        int priority = getPriorityItemInstance(item);
        if (priority < 10000) {
            if (priority == bestPriority) {
                if (best == NULL || (u32)best->m_instanceId > (u32)item->m_instanceId) {
                    bestPriority = priority;
                    best = item;
                }
            } else if (priority < bestPriority) {
                bestPriority = priority;
                best = item;
            }
        }
    }
    return best;
}

int itManager::getItemKindArchiveId(int kind, u32 variation) {
    if (itManagerField<u8>(this, 0x14A0) != 0) {
        if (kind == -3) {
            return -1;
        }
        u8 usesArchive;
        if (kind < 0 || kind >= NUM_IT_KINDS) {
            usesArchive = 0;
        } else {
            usesArchive = lbl_27_data_71EB8[kind];
        }
        if (usesArchive == 0) {
            return -1;
        }
        int group = getItemGroup(kind);
        if (group < 6) {
            if (group == 1) {
                goto returnKind;
            }
        } else if (group < 8) {
        returnKind:
            return kind;
        }
    }
    return -1;
}

void itManager::setExistDragoonParts(int part, int exist) {
    u32& flags = itManagerField<u32>(this, 0x1494);
    if (exist != 0) {
        switch (part) {
        case 0:
            flags |= 2;
            break;
        case 1:
            flags |= 4;
            break;
        case 2:
            flags |= 8;
            break;
        }
    } else {
        switch (part) {
        case 0:
            flags &= ~2;
            break;
        case 1:
            flags &= ~4;
            break;
        case 2:
            flags &= ~8;
            break;
        }
    }
}

int itManager::createManaphyHeart(Vec3f* pos, int createOwnerTaskId, int targetTaskId) {
    BaseItem* item = createBaseItem(pos, pos, 1.0f, static_cast<itKind>(0x23), 0, createOwnerTaskId, -1, NULL, 0, 0xFFFF, 0, 0xFFFF, 20);
    int result;
    if (item != NULL) {
        item->setTarget(targetTaskId);
        result = item->m_instanceId;
    } else {
        result = 0;
    }
    return result;
}

// getItemKindArchiveId as a file-local inline (the original inlines it into its callers)
static inline int archiveIdOf(itManager* manager, int kind) {
    if (itManagerField<u8>(manager, 0x14A0) != 0) {
        if (kind == -3) {
            return -1;
        }
        u8 usesArchive;
        if (kind < 0 || kind >= NUM_IT_KINDS) {
            usesArchive = 0;
        } else {
            usesArchive = lbl_27_data_71EB8[kind];
        }
        if (usesArchive == 0) {
            return -1;
        }
        int group = manager->getItemGroup(kind);
        if (group < 6) {
            if (group == 1) {
                goto returnKind;
            }
        } else if (group < 8) {
        returnKind:
            return kind;
        }
    }
    return -1;
}

// The loaded item archive for a kind and variation (NULL if none): kinds that share another kind's archive are looked
// up under the shared id (-3), and the variation is zeroed for kinds that do not have variation archives.
static inline itArchive* findKindArchive(itManager* manager, int kind, int variation) {
    bool valid;
    int k;
    int i;
    itArchive* archive;
    int var;
    valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (!valid) {
        var = 0;
    } else if (variation == 5000) {
        var = 5000;
    } else {
        var = variation & ~(lbl_27_rodata_47C8[kind] >> 31);
    }
    k = kind;
    if (archiveIdOf(manager, kind) >= 0) {
        k = -3;
    }
    for (i = 0; i < manager->m_itArchiveArrayList.size(); i++) {
        archive = manager->itArchiveAt(i);
        if (archive != NULL && k == archive->m_itKind && var == (int)archive->m_itVariation) {
            return archive;
        }
    }
    return NULL;
}

// Loads the archive of an item kind (all of its variations when variation is 5000), then the kinds it depends on.
itArchive* itManager::preloadItemKindArchive(itKind kind, u32 variation, itArchive::Type archiveType, bool withGroup) {
    int state = itManagerField<int>(this, 0x4C);
    if (state == 3 || state == 4) {
        return NULL;
    }
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (!valid && kind != -3) {
        return NULL;
    }
    bool hasTable = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        hasTable = true;
    }
    if (!hasTable) {
        variation = 0;
    } else if ((int)variation == 5000) {
        variation = 5000;
    } else {
        variation = variation & ~(lbl_27_rodata_47C8[kind] >> 31);
    }
    if ((int)variation == 5000) {
        int num;
        bool hasNum = false;
        if (kind > -1 && kind < NUM_IT_KINDS) {
            hasNum = true;
        }
        if (!hasNum) {
            num = 0;
        } else {
            num = lbl_27_rodata_47C8[kind];
            num = num & ~(num >> 31);
        }
        if (num <= 0) {
            variation = 0;
        } else {
            itArchive* first = NULL;
            for (int i = 0; i < num; i++) {
                itArchive* loaded = preloadItemKindArchive(kind, i, archiveType, withGroup);
                if (first == NULL) {
                    first = loaded;
                }
            }
            return first;
        }
    }
    itArchive* archive = findKindArchive(this, kind, variation);
    if (archive != NULL) {
        return archive->m_4 != 0 ? NULL : archive;
    }
    int count = getItemVariationNum(kind);
    if (count > 0 && (int)variation < 0) {
        variation = 0;
    }
    if (m_itArchiveArrayList.size() >= m_itArchiveArrayList.capacity()) {
        return NULL;
    }
    const char* ext;
    const char* dir;
    const char* name;
    const char* refDir;
    const char* refName;
    int archiveKind = kind;
    int refKind = getItemKindArchiveRefBrresItKind(kind, false);
    if (kind == -3 || archiveIdOf(this, kind) >= 0) {
        dir = "";
        refDir = "";
        refName = "Common";
        archiveKind = -3;
        name = "Common";
    } else {
        dir = lbl_27_data_72790[kind];
        name = lbl_27_data_731C0[kind];
        refDir = lbl_27_data_72790[refKind];
        refName = lbl_27_data_731C0[refKind];
    }
    const char* folder = "";
    const char* prefix = "";
    int groupKind = lotGroupKindOf(kind);
    Heaps::HeapType heap = Heaps::ItemResource;
    switch (getItemGroup(kind)) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
        folder = "item";
        prefix = "Itm";
        break;
    case 7:
        folder = "item";
        prefix = "Wpn";
        break;
    case 2:
        folder = "item";
        prefix = "Asf";
        heap = Heaps::AssistFigureResource;
        if (groupKind == kind) {
            HeapInfo* info = &g_HeapInfos[Heaps::AssistFigureResource];
            if (info != NULL && info->m_name != NULL) {
                if (static_cast<gfMemoryPool*>(gfHeapManager::getHeap(Heaps::AssistFigureResource))->getMaxFreeBlockSize() < 0x5A000) {
                    return NULL;
                }
            }
        }
        break;
    case 3:
        folder = "item";
        prefix = "Pkm";
        heap = Heaps::PokemonResource;
        if (groupKind == kind) {
            HeapInfo* info = &g_HeapInfos[Heaps::PokemonResource];
            if (info != NULL && info->m_name != NULL) {
                if (static_cast<gfMemoryPool*>(gfHeapManager::getHeap(Heaps::PokemonResource))->getMaxFreeBlockSize() < 0x32000) {
                    return NULL;
                }
            }
        }
        break;
    }
    ext = "pac";
    char brresPath[255] = { 0 };
    char paramPath[255] = { 0 };
    if (archiveKind == -3) {
        snprintf(brresPath, sizeof(brresPath), "%s/item/ItmCommonBrres.%s", lbl_27_data_71BEC, ext);
        snprintf(paramPath, sizeof(paramPath), "%s/item/ItmCommonParam.%s", lbl_27_data_71BEC, ext);
    } else {
        if (isUseItemModel(kind)) {
            bool inTable;
            // MATCH-ONLY: the table test stands inside the condition (the original inlined a helper here).
            if (count > 0
                && (inTable = false, inTable = (kind > -1 && kind < NUM_IT_KINDS) ? true : inTable, !inTable ? 0 : lbl_27_rodata_47C8[kind] >= 0) > 0) {
                snprintf(brresPath, sizeof(brresPath), "%s/%s/%s/%s%s%02dBrres.%s", lbl_27_data_71BEC, folder, refDir, prefix, refName, variation, ext);
            } else {
                snprintf(brresPath, sizeof(brresPath), "%s/%s/%s/%s%sBrres.%s", lbl_27_data_71BEC, folder, refDir, prefix, refName, ext);
            }
        }
        u8 ownArchive;
        if (kind < 0 || kind >= NUM_IT_KINDS) {
            ownArchive = 0;
        } else {
            ownArchive = lbl_27_data_71EB8[kind];
        }
        if (ownArchive == 0) {
            dir = "homerunbat";
            name = "HomeRunBat";
        }
        snprintf(paramPath, sizeof(paramPath), "%s/%s/%s/%s%sParam.%s", lbl_27_data_71BEC, "item", dir, "Itm", name, ext);
    }
    char commonParamPath[255] = { 0 };
    snprintf(commonParamPath, sizeof(commonParamPath), "%s/item/ItmParam.%s", lbl_27_data_71BEC, ext);
    bool shared = false;
    if (kind == -3 || groupKind != kind) {
        shared = true;
    }
    int soundGroup = shared ? -1 : lbl_27_rodata_4E10[kind];
    archive = new (heap) itArchive(archiveType, (itKind)archiveKind, variation, commonParamPath, paramPath, brresPath, soundGroup);
    if (archive == NULL) {
        return NULL;
    }
    itManagerField<u8>(this, 0x14AC) = 0;
    m_itArchiveArrayList.push(archive);
    if (kind != -3) {
        const s16* weapon = lbl_27_rodata_53A0[kind];
        for (int i = 0; i < 7 && weapon[i] != -1 && weapon[i] != -2; i++) {
            preloadItemKindArchive((itKind)weapon[i], 0, archiveType, false);
        }
        if (withGroup && groupKind != -1 && groupKind != kind) {
            preloadItemKindArchive((itKind)groupKind, 0, archiveType, withGroup);
        }
    }
    return archive;
}

// How important an item is to keep when the instance pool is full: lower values are recycled first, 10000 and above never.
int itManager::getPriorityItemInstance(BaseItem* item) {
    int priority;
    if (item == NULL) {
        return -1;
    }
    priority = 0;
    if (item->isHaved() != 0) {
        return 10000;
    }
    if (item->isVanishMode() == 0) {
        return 10000;
    }
    int kind = item->m_kind;
    int group = getItemGroup(kind);
    switch (group) {
    case 0:
    case 5:
        return 10000;
    case 2:
    case 3: {
        int mapped;
        if (kind == -3) {
            mapped = kind;
        } else if (kind < 0 || kind >= 0xB2) {
            mapped = kind;
        } else {
            mapped = lbl_27_rodata_50D8[kind];
        }
        if (mapped == kind) {
            return 10000;
        }
        priority = 5000;
        break;
    }
    case 4:
    case 6:
    case 7:
        return 10000;
    case 8:
        priority = 4000;
        break;
    default:
        if (kind == 0x37) {
            return 10000;
        }
        if (kind == 0x17 || kind == 0x33 || kind == 0xB) {
            priority = 1000;
        }
        // HYPOTHESIS: the situation module sits in slot 5 of the item's module enumeration (item + 0x1A4).
        soSituationModule* situation = *reinterpret_cast<soSituationModule**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(item) + 0x1A4) + 0x14);
        if (situation->getKind() == 2) {
            priority += 1000;
        }
        if (isWeaponItem(kind)) {
            priority += 1000;
        }
        int param = item->getParamInt(0x10000009);
        if (param < 0 || param > 1000) {
            priority += 1000;
        } else {
            priority += param;
        }
        break;
    }
    return priority;
}

const char* itManager::getGenArchiveLoadPathFromStepID(itGenSheetKind sheet) {
    const char* ext = "pac";
    if (sheet.m_stageKind == 0xFF) {
        if (sheet.m_levelId == 0) {
            snprintf(lbl_27_bss_6A58, 0x100, "%s/item_gen/ItmCommonGen.%s", lbl_27_data_71BEC, ext);
        } else {
            snprintf(lbl_27_bss_6A58, 0x100, "%s/item_gen/ItmCommonAdvGen.%s", lbl_27_data_71BEC, ext);
        }
        return lbl_27_bss_6A58;
    }
    if (sheet.m_stageKind >= 0x3B && sheet.m_stageKind <= 0x3F) {
        u32 level = sheet.m_levelId;
        u32 world = level >> 24;
        u32 area = (level >> 16) & 0xFF;
        u32 room = (level >> 8) & 0xFF;
        u32 variation = level & 0xFF;
        char suffix[32] = { 0 };
        if (variation != 0) {
            suffix[0] = variation + 0x60;
        }
        snprintf(lbl_27_bss_6A58, 0x100, "%s/item_gen/Itm%02d%02d%02d%sGen.%s", lbl_27_data_71BEC, world, area, room, suffix, ext);
        return lbl_27_bss_6A58;
    }
    int id = 0;
    if (sheet.m_stageKind >= 0 && sheet.m_stageKind <= 0x3B) {
        id = sheet.m_stageKind;
    }
    snprintf(lbl_27_bss_6A58, 0x100, "%s/item_gen/ItmMelee%03dGen.%s", lbl_27_data_71BEC, id, ext);
    return lbl_27_bss_6A58;
}

// HYPOTHESIS: the match phase of the task scheduler is a signed 8-bit field behind its first byte.
struct gfTaskSchedulerView {
    s32 unk0 : 8;
    s32 phase : 8;
};

// Takes an item out of play. Items normally go back to the pool for reuse (returnToPool) unless the match is in a phase
// where they are destroyed; immediate skips the bookkeeping and exits the task right away.
void itManager::removeItemSub(BaseItem* item, int immediate, int returnToPool) {
    BaseItem* removed = item;
    if (item == NULL) {
        return;
    }
    int kind = item->m_kind;
    int variation = item->m_variation;
    int group = lotGroupKindOf(kind);
    int lotKind;
    if (kind == 0x2A) {
        lotKind = item->getLotCreateItKind();
    } else {
        lotKind = -1;
    }
    bool destroy = false;
    if (itManagerField<u8>(this, 0x14B5) != 0 || immediate != 0) {
        destroy = true;
    }
    if (returnToPool != 0) {
        if (kind == 0x37) {
            itManagerField<int>(this, 0x1480) = itManagerField<int>(this, 0x1490);
        } else if (kind == 0x14) {
            setExistDragoonParts(variation, 0);
        } else if (kind == 0x15) {
            u32 flags = itManagerField<u32>(this, 0x1494) & ~0x10;
            itManagerField<u32>(this, 0x1494) = flags;
            if (itManagerField<u8>(this, 0x149C) != 0) {
                itManagerField<u32>(this, 0x1494) = flags | 1;
            }
        }
        if (!destroy) {
            if (removed->isUseOuterRes() != 0 || getItemGroup(kind) == 6) {
                gfTaskSchedulerView* scheduler = reinterpret_cast<gfTaskSchedulerView*>(gfTaskScheduler::getInstance());
                if (scheduler != NULL) {
                    s8 phase = scheduler->phase;
                    if (phase <= 1 || phase >= 6) {
                        destroy = true;
                    }
                }
            }
        }
    }
    if (!destroy) {
        m_itemArrayList2.push(removed);
    } else {
        reinterpret_cast<ItemSlot258*>(removed)->unk258();
        if (immediate != 0 || itManagerField<u8>(this, 0x14A2) == 0) {
            removed->exit();
        } else {
            m_itemArrayList3.push(removed);
        }
        if (immediate == 0) {
            removeItemAfter(kind, variation, group, lotKind);
        }
    }
}

// The lottery weight of an item kind: the base weight plus the per-kind lot rate. During a versus match the weight of some
// kinds is cut to zero once the field already holds too many items of the same group (the counters at 0xFF8..0x1000).
float itManager::getLotValue(float base, int kind) {
    if (itManagerField<int>(this, 0x50) == 2 && itManagerField<u8>(this, 0x1008) != 0) {
        bool valid = false;
        if (kind > -1 && kind < NUM_IT_KINDS) {
            valid = true;
        }
        if (valid && kind != 0x46) {
            int category;
            switch (kind) {
            case 0x46:
                category = 2;
                break;
            case 0xB:
            case 0x17:
            case 0x33:
                category = 1;
                break;
            default: {
                int group;
                if (kind == -3) {
                    group = 1;
                } else if (kind < 0 || kind >= NUM_IT_KINDS) {
                    group = -1;
                } else {
                    group = lbl_27_data_71BF0[kind];
                }
                switch (group) {
                case 5:
                    category = 2;
                    break;
                case 0:
                case 1:
                case 8:
                    category = 0;
                    break;
                default:
                    category = 3;
                    break;
                }
                break;
            }
            }
            switch (category) {
            case 0:
                if (itManagerField<int>(this, 0xFF8) + itManagerField<int>(this, 0x1000) > 5) {
                    return 0.0f;
                }
            case 1:
                if (itManagerField<int>(this, 0xFF8) + itManagerField<int>(this, 0xFFC) + itManagerField<int>(this, 0x1000) > 8) {
                    return 0.0f;
                }
            }
        }
    }
    float result = 0.0f;
    if (base > 0.0f) {
        bool valid = false;
        if (kind > -1 && kind < NUM_IT_KINDS) {
            valid = true;
        }
        float rate;
        if (valid) {
            rate = m_itemLotRates[kind];
        } else {
            rate = 0.0f;
        }
        result = base + rate;
    }
    if (kind == 0x37) {
        result = result * itManagerField<float>(this, 0x1484);
    }
    return result;
}

// The item Kirby gets from a Pokemon-less basic lottery: the item switch minus the kinds Kirby cannot copy.
ItemKind itManager::getLotKirbyNormalItemKind() const {
    const u32* open = reinterpret_cast<const u32*>(&m_itemSwitch);
    u32 words[6];
    words[1] = open[1];
    words[0] = open[0];
    words[2] = open[2];
    words[3] = open[3];
    words[4] = open[4];
    words[5] = open[5];
    words[2] &= ~1;        // Item_Food
    words[1] &= ~0x800;    // Item_BlastBox
    words[1] &= ~0x80000;  // Item_Sticker
    words[0] &= ~0x800;    // Item_CD
    words[0] &= ~0x800000; // Item_Trophy
    itGenSheetKind sheet = getRandBasicItemSheet();
    ItemKind item = getLotOneItemKind(sheet, static_cast<itGenId>(10000), reinterpret_cast<ItemSwitch*>(words), false);
    return item;
}

// The food item Kirby gets for his Tabemono (eat) lottery: only the food kinds the item switch allows.
ItemKind itManager::getLotKirbyTabemonoItemKind() const {
    const u32* open = reinterpret_cast<const u32*>(&m_itemSwitch);
    u32 words[6];
    words[0] = lbl_27_data_7419C;
    words[1] = lbl_27_data_7419C;
    words[2] = lbl_27_data_7419C;
    words[3] = lbl_27_data_7419C;
    words[4] = lbl_27_data_7419C;
    words[5] = lbl_27_data_7419C;
    if ((open[2] & 1) != 0) {
        words[2] |= 1;
    }
    if ((open[1] & 1) != 0) {
        words[1] |= 1;
    }
    if ((open[0] & 0x10000) != 0) {
        words[0] |= 0x10000;
    }
    if ((open[1] & 0x10) != 0) {
        words[1] |= 0x10;
    }
    itGenSheetKind sheet = getRandBasicItemSheet();
    ItemKind item = getLotOneItemKind(sheet, static_cast<itGenId>(10000), reinterpret_cast<ItemSwitch*>(words), false);
    return item;
}

static inline bool isSameSheetStage(itGenArchive* cur, const itGenSheetKind& sheet) {
    itGenSheetKind kind = cur->m_sheetKind;
    return sheet.m_stageKind == kind.m_stageKind;
}

static inline bool isSameSheetLevel(itGenArchive* cur, const itGenSheetKind& sheet) {
    itGenSheetKind kind = cur->m_sheetKind;
    return (u32)sheet.m_levelId == (u32)kind.m_levelId;
}

static inline itGenArchive* findGenArchive(const soArrayFixed<itGenArchive*>& list, const itGenSheetKind& sheet) {
    itGenArchive* cur;
    bool stageMatches;
    bool found;
    for (int i = 0; i < list.size(); i++) {
        cur = list.at(i);
        found = false;
        stageMatches = false;
        if (cur != NULL && isSameSheetStage(cur, sheet)) {
            stageMatches = true;
        }
        if (stageMatches && isSameSheetLevel(cur, sheet)) {
            found = true;
        }
        if (found) {
            return cur;
        }
    }
    return NULL;
}

// MATCH-ONLY: the random sheet searches keep their own copy of the sheet (stack slot order).
static inline itGenArchive* findGenArchive(const itGenSheetKind& wanted, const soArrayFixed<itGenArchive*>& list) {
    itGenSheetKind sheet = wanted;
    itGenArchive* cur;
    bool stageMatches;
    bool found;
    for (int i = 0; i < list.size(); i++) {
        cur = list.at(i);
        found = false;
        stageMatches = false;
        if (cur != NULL && isSameSheetStage(cur, sheet)) {
            stageMatches = true;
        }
        if (stageMatches && ((u32)sheet.m_levelId == (u32)itGenSheetKind(cur->m_sheetKind).m_levelId)) {
            found = true;
        }
        if (found) {
            return cur;
        }
    }
    return NULL;
}

// MATCH-ONLY: the same search with its own copy of the sheet and the two flags declared the other way round.
static inline itGenArchive* findGenArchive(const soArrayFixed<itGenArchive*>* list, itGenSheetKind sheet) {
    bool found;
    bool stageMatches;
    itGenArchive* cur;
    for (int i = 0; i < list->size(); i++) {
        cur = list->at(i);
        found = false;
        stageMatches = false;
        if (cur != NULL && isSameSheetStage(cur, sheet)) {
            stageMatches = true;
        }
        if (stageMatches && isSameSheetLevel(cur, sheet)) {
            found = true;
        }
        if (found) {
            return cur;
        }
    }
    return NULL;
}

// The generator parameter of a sheet at the match's level, or at level 0 when the level has none.
static inline itGenParam* findLotGenParam(const itManager& manager, const itGenSheetKind& sheet, int id) {
    itGenArchive* archive = findGenArchive(&manager.m_genArchiveArrayList, sheet);
    if (archive == NULL) {
        return NULL;
    }
    int level = manager.m_genLevel;
    if (manager.unk50 != 2) {
        level = 0;
    }
    itGenParam* param = archive->getGenParam(id, level);
    if (param == NULL && (param = archive->getGenParam(id, 0)) == NULL) {
        return NULL;
    }
    return param;
}

// Whether every item archive referenced by the generator sheet's parameters has finished loading. The result is cached
// in the sheet archive once everything is complete.
bool itManager::isCompItemKindArchiveFromGenArchive(itGenSheetKind sheet) {
    itGenSheetKind target = sheet;
    itGenArchive* archive = findGenArchive(m_genArchiveArrayList, target);
    if (archive == NULL) {
        return false;
    }
    if (!archive->isComp()) {
        return false;
    }
    if (archive->m_itemArchivesChecked) {
        return true;
    }
    if (archive->isFailed()) {
        return true;
    }
    u32 off;
    const u32* kinds;
    for (u32 level = 0; level < 5; level++) {
        u32 numParams = archive->getGenParamNum(level);
        for (u32 p = 0; p < numParams; p++) {
            itGenParam* param = archive->getGenParamFromIndex(p, level);
            if (param == NULL) {
                continue;
            }
            if ((u32)param->m_id == (u32)Item_Gen_Basic && itManagerField<u8>(this, 0x14A0) == 0) {
                continue;
            }
            u32 e = 0;
            off = 0;
            for (; e < param->m_numEntries; off += 0x10, e++) {
                itGenParam::Entry* entry = (itGenParam::Entry*)((u8*)param->m_entries + off);
                int kind = entry->m_kind;
                if (kind == -1) {
                    break;
                }
                switch (kind) {
                case 0x7D1:
                    kind = 0x40;
                    break;
                case 0x7D2:
                case 0x7D3:
                    if (itManagerField<u8>(this, 0x14A0) != 0) {
                        if (!isCompItemKindArchive((itKind)0x3E, 5000, true)) {
                            return false;
                        }
                    } else {
                        kinds = lbl_27_data_737A0;
                        for (u32 j = 0; j < 4; j++, kinds++) {
                            if (!isCompItemKindArchive((itKind)*kinds, 5000, true)) {
                                return false;
                            }
                        }
                    }
                    continue;
                case 0x7D4:
                case 0x7D5:
                    continue;
                }
                int group;
                if (kind == -3) {
                    group = 1;
                } else if (kind < 0 || kind >= 0xB2) {
                    group = -1;
                } else {
                    group = lbl_27_data_71BF0[kind];
                }
                switch (group) {
                case 5:
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                    continue;
                }
                if (kind == 0x46) {
                    int variation = entry->m_variation;
                    if (variation != 5000 && !isCompItemKindArchive((itKind)kind, variation, true)) {
                        return false;
                    }
                } else if (!isCompItemKindArchive((itKind)kind, 5000, true)) {
                    return false;
                }
            }
        }
    }
    archive->m_itemArchivesChecked = true;
    return true;
}

// Whether every preloaded item archive has finished loading; the answer is cached once it turns true.
bool itManager::isCompItemKindArchivePreloadAll() {
    if (itManagerField<u8>(this, 0x14AC) != 0) {
        return true;
    }
    itManagerField<u8>(this, 0x14AC) = 0;
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive* archive = m_itArchiveArrayList.at(i);
        if (archive == NULL || !archive->isComp()) {
            return false;
        }
    }
    itManagerField<u8>(this, 0x14AC) = 1;
    return true;
}

// The live item that owns the given area id (its area module reports a valid index for it), or NULL.
BaseItem* itManager::getItemFromAreaId(int areaId) {
    for (int i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem*& item = m_itemArrayList.at(i);
        if (item != NULL && item->m_moduleAccesser->getAreaModule().getAreaIndexFromId(areaId) >= 0) {
            return item;
        }
    }
    return NULL;
}

// Whether Manaphy's heart item must be exclusive right now: a Manaphy is already queued for the Pokeball pool
// (checked only when requested), or a Heart Swap / technique-practice process is running.
bool itManager::isExclusiveManaphy(bool checkPokemonList) {
    if (checkPokemonList) {
        for (int i = 0; i < m_pokemonInfoArrayList.size(); i++) {
            // HYPOTHESIS: the queue holds bare itKind words in vanilla, so compare the whole word
            if (*(int*)&pokemonInfoAt(i) == 0x78) {
                return true;
            }
        }
    }
    int heartSwapActive = itManagerField<u8>(this, 0x1081);
    if (heartSwapActive > 0) {
        return true;
    }
    if (g_ftManager->isProcessHeartSwap()) {
        return true;
    }
    int techniqueActive = itManagerField<u8>(this, 0x1040);
    if (techniqueActive > 0 || g_ftManager->isProcessTechnique()) {
        return true;
    }
    return false;
}

// Whether the generator sheet's archive has finished loading (false if it was never requested).
bool itManager::isCompItemGenArchive(itGenSheetKind sheet) {
    itGenSheetKind target = sheet;
    itGenArchive* archive = findGenArchive(m_genArchiveArrayList, target);
    if (archive == NULL) {
        return false;
    }
    return archive->isComp();
}

// Sudden death re-arms the Smash Ball and the Dragoon parts.
void itManager::startSuddenDeath() {
    itManagerField<u8>(this, 0xBC) = 0;
    initializeSmashBallFlags();
    initializeDragoonFlags(0, true);
}

// HYPOTHESIS: the scheduler's first word packs two signed bytes; the second is the process phase counter.
struct gfTaskSchedulerHead {
    s32 unk0_1 : 8;
    s32 phase : 8;
    u32 unk2 : 16;
};

// Whether the scheduler has run past its first update passes since the manager asked to process.
bool itManager::isPassedProcessUpdate() {
    bool passed = false;
    if (itManagerField<u8>(this, 0x14B4) != 0 && ((gfTaskSchedulerHead*)gfTaskScheduler::getInstance())->phase >= 3) {
        passed = true;
    }
    return passed;
}

bool itManager::isCompFigureTexPreloadAll() {
    u32 state = itManagerField<u32>(this, 0x50) - 2;
    if (state <= 1) {
        return static_cast<itFigureManager*>(m_figureManager)->isCompFigureTexPreloadAll();
    }
    return true;
}

static inline bool isSameSheetKind(itGenSheetKind a, const itGenSheetKind& b) {
    return a.m_stageKind == b.m_stageKind && (u32)a.m_levelId == (u32)b.m_levelId;
}

static inline bool isSameSheetKindRef(const itGenSheetKind& a, const itGenSheetKind& b) {
    return a.m_stageKind == b.m_stageKind && (u32)a.m_levelId == (u32)b.m_levelId;
}

// Picks a stage's generator sheet at random from the loaded ones, skipping the two defaults, whose basic-item
// parameters exist; falls back to the default sheet.
itGenSheetKind itManager::getRandBasicItemSheet() const {
    itGenSheetKind result = lbl_27_bss_6490;
    int level = m_genLevel;
    if (itManagerField<int>(this, 0x50) == 2) {
        result = lbl_27_bss_6498;
    } else {
        level = 0;
    }
    if (m_genArchiveArrayList.size() > 1) {
        for (int i = 0; i < m_genArchiveArrayList.size(); i++) {
            itGenArchive* archive = genArchiveAt(i);
            if (archive != NULL && archive->isComp()) {
                itGenSheetKind kind = (0, itGenSheetKind(archive->m_sheetKind)); // MATCH-ONLY: the copy of a copy (stack slots)
                if (!(kind.m_stageKind == lbl_27_bss_6490.m_stageKind && (u32)kind.m_levelId == (u32)lbl_27_bss_6490.m_levelId) &&
                    !(kind.m_stageKind == lbl_27_bss_6498.m_stageKind && (u32)kind.m_levelId == (u32)lbl_27_bss_6498.m_levelId) && archive->getGenParam(10000, level) != NULL) {
                    result = kind;
                    break;
                }
            }
        }
    }
    return result;
}

// Sum of the lottery values of a parameter's entries (the weight base for the percentage split); stops at the first
// terminator entry. Entries whose kind is switched off in the item switch are skipped.
float itManager::getPerBase(itGenParam* param, ItemSwitch* itemSwitch) {
    float total = 0.0f;
    u32 off;
    u32 i;
    for (i = 0, off = 0; i < param->m_numEntries; off += 0x10, i++) {
        itGenParam::Entry* entry = (itGenParam::Entry*)((u8*)param->m_entries + off);
        int kind = entry->m_kind;
        if (kind == -1) {
            break;
        }
        if (kind == 0x7D1) {
            kind = 0x40;
        }
        bool valid = false;
        if (kind >= 0 && kind < NUM_IT_KINDS) {
            valid = true;
        }
        if (valid) {
            if ((u32)kind >= NUM_IT_KINDS) {
                fprintf(__files + 0xA0, lbl_27_data_7908C);
                abort();
            }
            if ((((u32*)itemSwitch)[(u32)kind >> 5] & (1 << (kind & 31))) == 0) {
                continue;
            }
        }
        total += getLotValue(entry->m_rate, kind);
    }
    return total;
}

// The lottery value of one kind in the random sheet's basic-item parameter (0 when the kind is not listed or is
// switched off).
float itManager::getRandBasicItemValue(int kind, ItemSwitch* itemSwitch) {
    itGenSheetKind sheet = getRandBasicItemSheet();
    itGenParam* param = findLotGenParam(*this, sheet, Item_Gen_Basic);
    if (param == NULL) {
        return 0.0f;
    }
    u32 count = param->m_numEntries;
    for (u32 i = 0; i < count; i++) {
        itGenParam::Entry* entry = &param->m_entries[i];
        int entryKind = entry->m_kind;
        if (entryKind == -1) {
            break;
        }
        if (entryKind == 0x7D1) {
            entryKind = 0x40;
        }
        if (entryKind == kind) {
            bool valid = false;
            if (entryKind >= 0 && entryKind < NUM_IT_KINDS) {
                valid = true;
            }
            if (valid) {
                if ((u32)entryKind >= NUM_IT_KINDS) {
                    fprintf(__files + 0xA0, lbl_27_data_7908C);
                    abort();
                }
                if ((((u32*)itemSwitch)[(u32)entryKind >> 5] & (1 << (entryKind & 31))) == 0) {
                    continue;
                }
            }
            return getLotValue(entry->m_rate, entryKind);
        }
    }
    return 0.0f;
}

// The variation the random sheet's basic-item parameter lists for a kind (0 when the kind is not listed).
int itManager::getRandBasicItemVariation(int kind) {
    itGenSheetKind sheet = getRandBasicItemSheet();
    itGenArchive* archive = findGenArchive(sheet, m_genArchiveArrayList);
    itGenParam* param;
    if (archive == NULL) {
        param = NULL;
    } else {
        int level = m_genLevel;
        if (itManagerField<int>(this, 0x50) != 2) {
            level = 0;
        }
        param = archive->getGenParam(10000, level);
        if (param == NULL) {
            param = archive->getGenParam(10000, 0);
            if (param == NULL) {
                param = NULL;
            }
        }
    }
    if (param == NULL) {
        return 0;
    }
    for (u32 i = 0; i < param->m_numEntries; i++) {
        itGenParam::Entry* entry = &param->m_entries[i];
        int entryKind = entry->m_kind;
        if (entryKind == -1) {
            break;
        }
        if (entryKind == 0x7D1) {
            entryKind = 0x40;
        }
        if (entryKind == kind) {
            return entry->m_variation;
        }
    }
    return 0;
}

// Whether no loaded item archive or generator archive of the given type is left (true once the type is fully removed).
bool itManager::isRemovedItemArchive(int archiveType) {
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive*& archive = m_itArchiveArrayList.at(i);
        if (archive != NULL && archiveType == archive->m_type) {
            return false;
        }
    }
    for (int i = 0; i < m_genArchiveArrayList.size(); i++) {
        itGenArchive*& archive = m_genArchiveArrayList.at(i);
        if (archive != NULL && archiveType == archive->m_itArchiveType) {
            return false;
        }
    }
    return true;
}

// Removes the most recently created live item that matches the filters (kind -1, variation 0, owner task -1 and
// generator id -1 mean "any"); returns whether one was removed.
bool itManager::removeItemOld(int kind, int variation, u32 createOwnerTaskId, u32 genId) {
    BaseItem* target = NULL;
    int i;
    for (i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem*& item = m_itemArrayList.at(i);
        if (item != NULL && (kind == item->m_kind || kind == -1) && (variation == 0 || variation == (int)item->m_variation) &&
            (createOwnerTaskId == 0xFFFFFFFF || createOwnerTaskId == item->m_createOwnerTaskId) &&
            (genId == 0xFFFFFFFF || genId == item->m_genId) &&
            (target == NULL || (u32)target->m_instanceId < (u32)item->m_instanceId)) {
            target = item;
        }
    }
    if (target == NULL) {
        return false;
    }
    if (target != NULL) {
        for (i = 0; i < m_itemArrayList.size(); i++) {
            if (m_itemArrayList.at(i) == target) {
                m_itemArrayList.erase(i);
                removeItemSub(target, 0, 1);
                break;
            }
        }
    }
    return true;
}

// Frees every item archive and generator archive of the given type; archives still in use are only flagged for
// removal. Archives of other types lose their "checked" marks, and the preload-complete cache is cleared.
void itManager::removeItemArchive(int archiveType) {
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive*& archive = m_itArchiveArrayList.at(i);
        if (archive != NULL && archiveType == archive->m_type) {
            if (archive->isRemovable()) {
                delete archive;
                m_itArchiveArrayList.erase(i);
                i--;
            } else {
                archive->m_4 = 1;
            }
        }
    }
    for (int i = 0; i < m_genArchiveArrayList.size(); i++) {
        itGenArchive*& archive = m_genArchiveArrayList.at(i);
        if (archive != NULL) {
            if (archiveType != archive->m_itArchiveType) {
                archive->m_17 = 0;
                archive->m_itemArchivesChecked = 0;
            } else {
                if (archive->isRemovable()) {
                    delete archive;
                    m_genArchiveArrayList.erase(i);
                    i--;
                } else {
                    archive->m_16 = 1;
                }
            }
        }
    }
    itManagerField<u8>(this, 0x14AC) = 0;
}

// Starts loading the generator archive for a stage sheet (unless the manager is in a state that skips it) and returns
// it; an archive that is already queued is returned as is unless it has been flagged for removal.
itGenArchive* itManager::preloadItemGenArchive(itGenSheetKind sheet, int unk) {
    if (itManagerField<int>(this, 0x4C) == 3 || itManagerField<int>(this, 0x4C) == 4) {
        return NULL;
    }
    itGenSheetKind target = sheet;
    itGenArchive* archive = findGenArchive(m_genArchiveArrayList, target);
    if (archive != NULL) {
        if (archive->m_16 != 0) {
            return NULL;
        }
        return archive;
    }
    archive = new (Heaps::ItemResource) itGenArchive(sheet, getGenArchiveLoadPathFromStepID(sheet), unk);
    if (archive == NULL) {
        return NULL;
    }
    m_genArchiveArrayList.push(archive);
    return archive;
}

itManager::itManager() :
    gfTask("itManager", gfTask::Category_Item, 8, 4, true),
    unk4C(0), unk50(0), unk54(0xFF), unkBC(true), unkBD(false),
    m_frameCount(0), m_numItems(0), m_drawDone(false),
    unkFF0(0), unkFF4(0), unkFF5(0), m_unk1008(0),
    m_nextAssistKind(static_cast<itKind>(-1)), m_numAssists(0), m_preloadAssistTimer(0),
    m_nextPokemonIndex(0), m_numPokemon(0), m_numPokeballs(0), m_preloadPokemonTimer(0),
    m_crateVariation(0), m_smashBallDropTimer(-1) {
    itManagerField<float>(this, 0x1484) = 0.0f;
    itManagerField<int>(this, 0x1488) = 0;
    m_smashBallDropFrame1 = -1;
    m_smashBallDropFrame2 = -1;
    itManagerField<u32>(this, 0x1494) = 0;
    itManagerField<int>(this, 0x1498) = 0;
    itManagerField<u8>(this, 0x149C) = 0;
    itManagerField<u8>(this, 0x149D) = 0;
    itManagerField<u8>(this, 0x149E) = 1;
    itManagerField<u8>(this, 0x149F) = 1;
    itManagerField<u8>(this, 0x14A0) = 1;
    itManagerField<u8>(this, 0x14A1) = 1;
    itManagerField<u8>(this, 0x14A2) = 1;
    itManagerField<u8>(this, 0x14A3) = 0;
    itManagerField<int>(this, 0x14A4) = -1;
    itManagerField<int>(this, 0x14A8) = 0;
    itManagerField<u8>(this, 0x14AC) = 0;
    m_genLevel = static_cast<itGenParam::Level>(0);
    m_needsToProcess = false;
    itManagerField<u8>(this, 0x14B5) = 0;
    m_figureManager = NULL;
    itManagerField<int>(this, 0x14BC) = 0;
    // the dispose instance manager's event module (an soEventManageModuleImpl) is at +0x60, as ftManager reads it
    s16 manageId = reinterpret_cast<soEventManageModuleImpl*>(reinterpret_cast<u8*>(g_soDisposeInstanceManager) + 0x60)->getManageId();
    addObserverSub(manageId, &static_cast<soDisposeInstanceEventObserver&>(*this), -1);
    // every item kind is on until the match's rules say otherwise
    u32* itemSwitch = reinterpret_cast<u32*>(&m_itemSwitch);
    itemSwitch[0] = 0xFFFFFFFF;
    itemSwitch[1] = 0xFFFFFFFF;
    itemSwitch[2] = 0xFFFFFFFF;
    itemSwitch[3] = 0xFFFFFFFF;
    itemSwitch[4] = 0xFFFFFFFF;
    itemSwitch[5] = 0xFFFFFFFF;
    itemSwitch[5] &= 0x3FFFF;
    memset(_4088, 0, sizeof(_4088));
    memset(m_itemNums, 0, sizeof(m_itemNums));
    memset(m_itemLotRates, 0, sizeof(m_itemLotRates));
}

// itManager::create (0x2A1EC0, unnamed): makes the item manager with its archives' database, loads the common generator
// sheets and preloads the one kind that is always there.
void itManager::create() {
    if (g_ftItemEnabled == NULL && soArchiveDb::create(2, 0x111)) {
        itManager* created = new (Heaps::System) itManager();
        g_ftItemEnabled = created;
        if (created == NULL) {
            soArchiveDb::release(2);
            itManagerField<int>(g_ftItemEnabled, 0x4C) = -1;
        } else {
            itManagerField<u8>(created, 0x149D) = 0;
            itManagerField<u8>(created, 0x149E) = 1;
            itManagerField<u8>(created, 0x149F) = 1;
            itManagerField<u8>(created, 0x14A0) = 1;
            itManagerField<u8>(created, 0x14A1) = 1;
            itManagerField<u8>(created, 0x14A2) = 1;
            itManagerField<u8>(created, 0x14A3) = 0;
            itManager* manager = g_ftItemEnabled;
            if (manager->m_figureManager == NULL) {
                manager->m_figureManager = new (Heaps::System) itFigureManager(lbl_27_bss_6A38.m_data, lbl_27_bss_6A38.m_size);
            }
            itManagerField<int>(manager, 0x4C) = 1;
            manager->preloadItemGenArchive(lbl_27_bss_6490, 2);
            manager->preloadItemGenArchive(lbl_27_bss_6498, 2);
            if (itManagerField<u8>(manager, 0x14A2) != 0) {
                manager->preloadItemKindArchive(static_cast<itKind>(0x3E), 0, itArchive::Common, true);
            }
        }
    }
}

static inline itArchive* findBaseArchive(itManager* manager, int kind) {
    for (int i = 0; i < manager->m_itArchiveArrayList.size(); i++) {
        itArchive* cur = manager->itArchiveAt(i);
        if (cur != NULL && kind == cur->m_itKind && cur->m_itVariation == 0) {
            return cur;
        }
    }
    return NULL;
}

static inline bool isCompItemGenArchive(const soArrayFixed<itGenArchive*>& list, const itGenSheetKind& sheet) {
    itGenArchive* archive = findGenArchive(&list, sheet);
    return archive != NULL ? archive->isComp() : false;
}

void itManager::processBegin() {
    int pending = 0;
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive*& archive = m_itArchiveArrayList.at(i);
        if (archive != NULL && archive->m_4 != 0) {
            if (archive->isRemovable()) {
                delete archive;
                m_itArchiveArrayList.erase(i);
                i--;
            } else {
                pending++;
            }
        }
    }
    if (g_Stage != NULL && g_Stage->isAppear()) {
        if ((m_nextAssistKind == Item_Assist_MrResetti || m_nextAssistKind == Item_Assist_Nintendog) && m_preloadAssistTimer == 0 &&
            (int)getItemNum(Item_AssistTrophy) <= 0 && (int)getItemNum(m_nextAssistKind) <= 0 && (int)getItemNum(Item_Assist_Nintendog_Full) <= 0) {
            ItemKind lot = getLotOneItemKind(lbl_27_bss_6490, Item_Gen_Assist, NULL, false);
            if (lot.m_kind != -1) {
                preloadAssist(lot.m_kind);
            }
        }
        if ((int)getItemNum(Item_Dragoon_Set) > 0 || (int)getItemNum(Item_Assist_Nintendog_Full) > 0 ||
            (int)getItemNum(Item_Assist_MrResetti) > 0 || g_ftManager->isProcessTechnique()) {
            if (g_Stage->getAppearTask() != NULL) {
                g_Stage->getAppearTask()->stop(0);
            }
        }
    }
    if (unkFF5 && unk149F && unk50 == 1 && unk4C == 6) {
        if (::isCompItemGenArchive(m_genArchiveArrayList, lbl_27_bss_6490)) {
            if (m_nextAssistKind == -1) {
                if (m_preloadAssistTimer > 0) {
                    m_preloadAssistTimer--;
                }
                if (pending <= 0 && m_preloadAssistTimer == 0) {
                    ItemKind lot = getLotOneItemKind(lbl_27_bss_6490, Item_Gen_Assist, NULL, false);
                    if (lot.m_kind != -1 && !preloadAssist(lot.m_kind)) {
                        lot.m_kind = static_cast<itKind>(-1);
                    }
                    if (lot.m_kind == -1) {
                        m_preloadAssistTimer = 60;
                    }
                }
            }
            if (m_pokemonInfoArrayList.size() < 5 && m_pokemonInfoArrayList.size() != m_pokemonInfoArrayList.capacity()) {
                if (m_preloadPokemonTimer > 0) {
                    m_preloadPokemonTimer--;
                }
                if (pending <= 0 && m_preloadPokemonTimer == 0) {
                    ItemKind lot = getLotOneItemKind(lbl_27_bss_6490, Item_Gen_Pokemon, NULL, false);
                    if (lot.m_kind != -1 && !preloadPokemon(lot.m_kind)) {
                        lot.m_kind = static_cast<itKind>(-1);
                    }
                    if (lot.m_kind == -1) {
                        m_preloadPokemonTimer = 60;
                    }
                }
            }
        }
    }
    m_drawDone = false;
    unk14B5 = false;
    if (unk4C == 7) {
        if (isCompItemKindArchivePreloadAll()) {
            unk4C = 6;
            int kind = 0x3E;
            if (archiveIdOf(this, 0x3E) >= 0) {
                kind = -3;
            }
            itArchive* archive = findBaseArchive(this, kind);
            if (archive != NULL) {
                unk58 = **static_cast<__typeof__(unk58)**>(archive->getAllParam(0x3E, archiveIdOf(this, 0x3E)));
            }
        } else {
            return;
        }
    }
    if (unk4C == 1 || unk4C == 5) {
        if (unk149E) {
            if (::isCompItemGenArchive(m_genArchiveArrayList, lbl_27_bss_6490)) {
                if (!isCompItemKindArchiveFromGenArchive(lbl_27_bss_6490)) {
                    preloadItemKindArchiveFromGenArchive(lbl_27_bss_6490, itArchive::Common);
                }
            }
            if (::isCompItemGenArchive(m_genArchiveArrayList, lbl_27_bss_6498)) {
                if (!isCompItemKindArchiveFromGenArchive(lbl_27_bss_6498)) {
                    preloadItemKindArchiveFromGenArchive(lbl_27_bss_6498, itArchive::Common);
                }
            }
        }
        if (unk4C == 1) {
            bool isCompSheets =
                ::isCompItemGenArchive(m_genArchiveArrayList, lbl_27_bss_6490) && ::isCompItemGenArchive(m_genArchiveArrayList, lbl_27_bss_6498);
            if (isCompSheets) {
                if (isCompItemKindArchiveFromGenArchive(lbl_27_bss_6490) && isCompItemKindArchiveFromGenArchive(lbl_27_bss_6498)) {
                    unk4C = 2;
                }
            }
        }
    }
    if (unk4C == 5) {
        if (unk14A2 && !unkFF4) {
            int kind = 0x3E;
            if (archiveIdOf(this, 0x3E) >= 0) {
                kind = -3;
            }
            itArchive* archive = findBaseArchive(this, kind);
            if (archive != NULL && archive->isComp() && g_HeapInfos[Heaps::ItemInstance].m_name != NULL && !unkFF4) {
                for (int i = 0; i < unkFF0; i++) {
                    Vec3f pos(0.0f, 0.0f, 0.0f);
                    itCreate create;
                    create.m_index = -1;
                    create.m_createOwnerTaskId = -1;
                    create.m_teamOwnerTaskId = -1;
                    create.m_kind = static_cast<itKind>(0x3E);
                    create.m_variation = 0;
                    create.m_safePos = &pos;
                    create.m_pos = &pos;
                    create.m_lr = 1.0f;
                    create.m_teamNo = 20;
                    create.m_resourceModule = NULL;
                    create.m_groupNo = 0;
                    create.m_brresId = 0xFFFF;
                    create.m_texResIndex = 0;
                    create.m_texResId = 0xFFFF;
                    BaseItem* item = new (Heaps::ItemInstance) BaseItem(&create);
                    if (item != NULL) {
                        item->init();
                        item->deactivate();
                        m_itemArrayList3.push(item);
                    }
                }
                unkFF4 = m_itemArrayList3.size() > 0;
                if (unkFF4) {
                    unk58 = **static_cast<__typeof__(unk58)**>(archive->getAllParam(0x3E, archiveIdOf(this, 0x3E)));
                }
            }
        }
        if (!unk14A2 || unkFF4) {
            bool isComp = m_genArchiveArrayList.size() == m_genArchiveArrayList.capacity();
            for (int i = 0; i < m_genArchiveArrayList.size(); i++) {
                itGenArchive* archive = m_genArchiveArrayList.at(i);
                if (archive == NULL || !archive->isComp()) {
                    isComp = false;
                    break;
                }
                itGenSheetKind sheet = (0, itGenSheetKind(archive->m_sheetKind)); // MATCH-ONLY: the copy of a copy (stack slots)
                if (!unk149E && ((sheet.m_stageKind == lbl_27_bss_6490.m_stageKind && (u32)sheet.m_levelId == (u32)lbl_27_bss_6490.m_levelId) || (sheet.m_stageKind == lbl_27_bss_6498.m_stageKind && (u32)sheet.m_levelId == (u32)lbl_27_bss_6498.m_levelId))) {
                    continue;
                }
                if (!isCompItemKindArchiveFromGenArchive(sheet)) {
                    itArchive::Type type = archive->m_itArchiveType;
                    isComp = false;
                    preloadItemKindArchiveFromGenArchive(sheet, type);
                    break;
                }
            }
            bool isFigureComp = true;
            if (static_cast<u32>(unk50 - 2) <= 1) {
                isFigureComp = static_cast<itFigureManager*>(m_figureManager)->isCompFigureTexPreloadAll();
            }
            if (isComp && isFigureComp) {
                unk4C = 6;
            }
        }
        if (unk4C == 6) {
            m_crateVariation = getRandBasicItemVariation(7);
            initializeSmashBallFlags();
            initializeDragoonFlags(0, false);
        }
    }
    if (unk4C == 6) {
        if (m_smashBallDropTimer > 0 && m_frameCount != 0 && !g_ftManager->isProcessTechnique()) {
            m_smashBallDropTimer--;
        }
        if (m_smashBallDropTimer <= -1 || m_smashBallDropTimer > 0) {
            unk1484 = 0.0f;
        } else if (unk1488 != 0) {
            float span = (float)unk1488 - (float)m_smashBallDropFrame1;
            if (span > 0.0f) {
                unk1484 = ((float)m_frameCount - (float)m_smashBallDropFrame1) / span;
                if (unk1484 < 0.0f) {
                    unk1484 = 0.0f;
                } else if (unk1484 > 1.0f) {
                    unk1484 = 1.0f;
                    unk1488 = 0;
                }
            }
        } else {
            unk1484 = 1.0f;
        }
    }
}

itArchive* itManager::getItemKindArchive(int kind, int variation) {
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    int var;
    if (!valid) {
        var = 0;
    } else if (variation == 5000) {
        var = 5000;
    } else {
        var = variation & ~(lbl_27_rodata_47C8[kind] >> 31);
    }
    int k = kind;
    if (archiveIdOf(this, k) >= 0) {
        k = -3;
    }
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive* archive = itArchiveAt(i);
        if (archive != NULL && k == archive->m_itKind && var == (int)archive->m_itVariation) {
            return archive;
        }
    }
    return NULL;
}


// Queues a Pokemon kind for preloading (Pokeball pool): at most 5 stay queued; when the queue is full the oldest
// one is dropped, together with its live items and loaded archives, and the preload is retried later.
bool itManager::preloadPokemon(int kind) {
    int queued = kind;
    int state = itManagerField<int>(this, 0x4C);
    if ((u32)(state - 3) <= 1) {
        return false;
    }
    if (state == 7) {
        return false;
    }
    if (getItemGroup(kind) != 3) {
        return false;
    }
    if (m_pokemonInfoArrayList.size() < 5) {
        int capacity = m_pokemonInfoArrayList.capacity();
        if (m_pokemonInfoArrayList.size() < capacity) {
            goto preload;
        }
    }
    {
        int oldest = *(int*)&m_pokemonInfoArrayList.at(0);
        if (itManagerField<int>(this, 0x1160) > 0) {
            if (itManagerField<int>(this, 0x1160) > 0) {
                itManagerField<int>(this, 0x1160)--;
            }
        }
        m_pokemonInfoArrayList.erase(0);
        for (int i = 0; i < m_itemArrayList.size(); i++) {
            BaseItem*& item = m_itemArrayList.at(i);
            if (item != NULL) {
                int itemKind = item->m_kind;
                if (oldest == lotGroupKindOf(itemKind) || itemKind == 0x2A) {
                    m_itemArrayList.erase(i);
                    removeItemSub(item, 0, 1);
                    i--;
                }
            }
        }
        bool flagged = false;
        for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
            itArchive*& archive = m_itArchiveArrayList.at(i);
            if (archive != NULL) {
                if (oldest == lotGroupKindOf(archive->m_itKind)) {
                    archive->m_4 = 1;
                    flagged = true;
                }
            }
        }
        if (flagged) {
            if (!(m_preloadPokemonTimer > 0)) {
                m_preloadPokemonTimer = 16;
            }
            return false;
        }
    }
preload:
    itArchive* archive = preloadItemKindArchive((itKind)queued, 5000, (itArchive::Type)1, true);
    if (archive == NULL) {
        return false;
    }
    m_pokemonInfoArrayList.push(*(ItemInfo*)&queued);
    return true;
}

// Follows the chain of "borrows another kind's Brres" links to its end (the original unrolls the recursion).

// The archive group of a kind. A handful of kinds with variation archives (Smash Ball style crates and barrels) add
// the caller's group to the table value; every other kind first resolves its borrowed-Brres chain.

// 0x5D78, between the pool constants of the functions around it; no function of the unit reads it.
extern const float lbl_27_rodata_5D78 = 0.01f;

// Arms the Smash Ball timers at the start of a match (HYPOTHESIS: 0x148C/0x1490 are the first-drop and re-drop frame
// counts, derived from the item parameter floats at 0x64/0x70 when still unset; 0x1488 is the latest drop frame, a
// fraction (param 0x68) of the match length).
void itManager::initializeSmashBallFlags() {
    if (itManagerField<int>(this, 0x148C) < 0) {
        float seconds = itManagerField<float>(this, 0x64);
        itManagerField<int>(this, 0x148C) = (int)(60.0f * seconds);
    }
    if (itManagerField<int>(this, 0x1490) < 0) {
        float seconds = itManagerField<float>(this, 0x70);
        itManagerField<int>(this, 0x1490) = (int)(60.0f * seconds);
    }
    itManagerField<int>(this, 0x1480) = itManagerField<int>(this, 0x148C);
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee != NULL) {
        u32 timeLimit = melee->m_meleeInitData.m_timeLimitFrames;
        switch (melee->m_meleeInitData.m_gameRule) {
        case 1:
        case 2:
            timeLimit = 0x1C20;
            break;
        }
        u32 matchFrames = (u32)(itManagerField<float>(this, 0x6C) * 60.0f * 60.0f);
        if (timeLimit == 0 || timeLimit > matchFrames) {
            timeLimit = matchFrames;
        }
        float ratio = itManagerField<float>(this, 0x68);
        itManagerField<float>(this, 0x1484) = 0.0f;
        u32 latest = (u32)((float)timeLimit * ratio);
        itManagerField<u32>(this, 0x1488) = latest;
        if (latest <= itManagerField<u32>(this, 0x1480)) {
            itManagerField<u32>(this, 0x1488) = 0;
        }
    }
}

// Decides whether the Dragoon (the machine from Kirby Air Ride) shows up this match and when. HYPOTHESIS: 0x1494 bit 0
// = a Dragoon is scheduled, 0x1498 = the frame it arrives, 0x149C = forced; the chance comes from the item parameter
// floats (0x74 time rule, 0x78 coin rule, 0x7C stock rule), scaled by the basic-item lottery value of kind 0x14.
void itManager::initializeDragoonFlags(int forced, bool disabled) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee != NULL) {
        itManagerField<u32>(this, 0x1498) = 0;
        itManagerField<u32>(this, 0x1494) = 0;
        itManagerField<u8>(this, 0x149C) = 0;
        if (itManagerField<int>(this, 0x50) != 4 && !disabled && (forced != 0 || fn_800526E4() == 0)) {
            float rate = itManagerField<float>(this, 0x74);
            int rule = melee->m_meleeInitData.m_gameRule;
            u32 frames = melee->m_meleeInitData.m_timeLimitFrames;
            switch (rule) {
            case 1: {
                rate = itManagerField<float>(this, 0x7C);
                frames = *(int*)((u8*)melee + 0x24) * (itManagerField<int>(this, 0xAC) * 60);
                u32 minFrames = itManagerField<int>(this, 0xB0) * 60;
                if (frames < minFrames) {
                    frames = minFrames;
                }
                break;
            }
            case 2:
                rate = itManagerField<float>(this, 0x78);
                break;
            }
            if (forced != 0) {
                frames = frames / 3;
                itManagerField<u8>(this, 0x149C) = 1;
            }
            u32 maxFrames = itManagerField<int>(this, 0xB4) * 3600;
            if (frames == 0 || frames > maxFrames) {
                frames = maxFrames;
            }
            float base = 0.1f;
            if (itManagerField<u8>(this, 0x149E) != 0) {
                base = getRandBasicItemValue(0x14, reinterpret_cast<ItemSwitch*>(&itManagerField<u32>(this, 0x119C)));
            }
            float chance = base * rate;
            if (forced != 0 || randf() < chance) {
                itManagerField<u32>(this, 0x1498) = frames;
                itManagerField<u32>(this, 0x1494) |= 1;
                fn_80052694();
            }
        }
    }
}

// Per-frame fix-position pass. After setup (state > 2) it drops the items queued for removal, counts the archives still
// flagged for removal and retires the removable generator archives; state 3 (unloading) moves on to 4 once nothing is
// left, state 4 returns to 2 (idle). Loading archives get their wait processing run.
void itManager::processFixPosition() {
    u32 state = itManagerField<u32>(this, 0x4C);
    itManagerField<u8>(this, 0x14B5) = 1;
    if (state > 2) {
        for (int i = 0; i < m_itemArrayList2.size(); i++) {
            BaseItem*& item = m_itemArrayList2.at(i);
            if (item != NULL) {
                m_itemArrayList2.erase(i);
                removeItemSub(item, 0, 0);
                i--;
            }
        }
        int pendingArchives = 0;
        for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
            itArchive*& archive = m_itArchiveArrayList.at(i);
            if (archive != NULL && archive->m_4 != 0) {
                pendingArchives++;
            }
        }
        int pendingGenArchives = 0;
        for (int i = 0; i < m_genArchiveArrayList.size(); i++) {
            itGenArchive*& archive = m_genArchiveArrayList.at(i);
            if (archive != NULL && archive->m_16 != 0) {
                if (archive->isRemovable()) {
                    delete archive;
                    m_genArchiveArrayList.erase(i);
                    i--;
                } else {
                    pendingGenArchives++;
                }
            }
        }
        bool allClear = false;
        if (!(pendingArchives > 0) && !(pendingGenArchives > 0)) {
            allClear = true;
        }
        if (m_figureManager != NULL && !static_cast<itFigureManager*>(m_figureManager)->onProcessFixPosition()) {
            allClear = false;
        }
        if (itManagerField<int>(this, 0x4C) == 3) {
            if (allClear) {
                itManagerField<int>(this, 0x4C) = 4;
            }
        } else if (itManagerField<int>(this, 0x4C) == 4) {
            itManagerField<int>(this, 0x4C) = 2;
        }
        for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
            itArchive*& archive = m_itArchiveArrayList.at(i);
            if (archive != NULL) {
                archive->procWait();
            }
        }
    }
}

// Ends a match: removes every live item and recycled item instance, drops the Assist Trophy / Pokemon queues and the
// figure textures, and resets the item-spawn bookkeeping (Smash Ball / Dragoon timers, lot rates, item switch).
void itManager::finish() {
    for (int i = 0; i < m_itemArrayList2.size(); i++) {
        BaseItem*& item = m_itemArrayList2.at(i);
        if (item != NULL) {
            m_itemArrayList2.erase(i);
            removeItemSub(item, 0, 0);
            i--;
        }
    }
    for (int i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem*& item = m_itemArrayList.at(i);
        if (item != NULL) {
            m_itemArrayList.erase(i);
            removeItemSub(item, 0, 1);
            i--;
        }
    }
    m_itemArrayList.clear();
    for (int i = 0; i < m_itemArrayList3.size(); i++) {
        BaseItem*& item = m_itemArrayList3.at(i);
        if (item != NULL) {
            m_itemArrayList3.erase(i);
            removeItemSub(item, 1, 0);
            i--;
        }
    }
    m_itemArrayList3.clear();
    itManagerField<u8>(this, 0xFF4) = 0;
    removeItemArchive(1);
    m_numAssists = 0;
    itManagerField<int>(this, 0x10BC) = -1;
    m_preloadAssistTimer = 0;
    m_nextPokemonIndex = 0;
    m_numPokemon = 0;
    m_numPokeballs = 0;
    m_pokemonInfoArrayList.clear();
    m_preloadPokemonTimer = 0;
    if (m_figureManager != NULL) {
        static_cast<itFigureManager*>(m_figureManager)->removeFigureTexAll();
    }
    itManagerField<int>(this, 0x4C) = 3;
    m_frameCount = 0;
    m_numItems = 0;
    itManagerField<int>(this, 0xFF0) = 0;
    itManagerField<int>(this, 0x147C) = 0;
    itManagerField<int>(this, 0x1480) = -1;
    itManagerField<float>(this, 0x1484) = 0.0f;
    itManagerField<int>(this, 0x1488) = 0;
    itManagerField<int>(this, 0x148C) = -1;
    itManagerField<int>(this, 0x1490) = -1;
    itManagerField<int>(this, 0x1494) = 0;
    itManagerField<int>(this, 0x1498) = 0;
    itManagerField<u8>(this, 0x149C) = 0;
    itManagerField<int>(this, 0x50) = 0;
    itManagerField<int>(this, 0x54) = 0xFF;
    itManagerField<u8>(this, 0xBC) = 1;
    memset(m_itemLotRates, 0, sizeof(m_itemLotRates));
    memset(&itManagerField<u8>(this, 0xFF8), 0, 0x10);
    memset(&itManagerField<u8>(this, 0x1009), 0, 0xB2);
    itManagerField<u8>(this, 0x1008) = 0;
}

// Starts a match of the given mode: opens the item switch from the global item settings, and sets how many figure
// textures to preload and the spawn bookkeeping for the mode (HYPOTHESIS: 0xFF0 = preload frame budget).
void itManager::start(int mode) {
    unk4C = 5;
    unk50 = mode;
    unkBC = 0;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    u32 stageKind;
    if (melee != NULL) {
        stageKind = melee->m_meleeInitData.m_stageKind;
    } else {
        stageKind = 0xFF;
    }
    unk54 = stageKind;
    u32 i = 0;
    itManagerField<u32>(this, 0x119C) = lbl_27_data_7419C;
    itManagerField<u32>(this, 0x11A0) = lbl_27_data_7419C;
    itManagerField<u32>(this, 0x11A4) = lbl_27_data_7419C;
    itManagerField<u32>(this, 0x11A8) = lbl_27_data_7419C;
    itManagerField<u32>(this, 0x11AC) = lbl_27_data_7419C;
    itManagerField<u32>(this, 0x11B0) = lbl_27_data_7419C;
    do {
        bool allowed = fn_8005136C(i);
        if (i >= NUM_IT_KINDS) {
            fprintf(__files + 0xA0, lbl_27_data_79068);
            abort();
        }
        u32 index = i >> 5;
        u32 bit = 1 << (i & 31);
        if (allowed) {
            reinterpret_cast<u32*>(&m_itemSwitch)[index] |= bit;
        } else {
            reinterpret_cast<u32*>(&m_itemSwitch)[index] &= ~bit;
        }
        i++;
    } while ((int)i < NUM_IT_KINDS);
    m_crateVariation = 0;
    m_unk1008 = 0;
    switch (mode) {
    case 3: {
        unkFF0 = 0x2D;
        itFigureManager* figureManager = static_cast<itFigureManager*>(m_figureManager);
        figureManager->m_preloadMax = 6;
        if (figureManager->m_preloadMax > figureManager->m_archives.capacity()) {
            figureManager->m_preloadMax = figureManager->m_archives.capacity();
        } else if (figureManager->m_preloadMax < 0) {
            figureManager->m_preloadMax = 0;
        }
        m_genLevel = itGenParam::Level_Normal;
        static_cast<itFigureManager*>(m_figureManager)->preloadFigureTex(-16, true);
        break;
    }
    case 2: {
        m_unk1008 = true;
        unkFF0 = 0x28;
        itFigureManager* figureManager = static_cast<itFigureManager*>(m_figureManager);
        figureManager->m_preloadMax = 6;
        if (figureManager->m_preloadMax > figureManager->m_archives.capacity()) {
            figureManager->m_preloadMax = figureManager->m_archives.capacity();
        } else if (figureManager->m_preloadMax < 0) {
            figureManager->m_preloadMax = 0;
        }
        break;
    }
    case 4: {
        unkFF0 = 10;
        itFigureManager* figureManager = static_cast<itFigureManager*>(m_figureManager);
        figureManager->m_preloadMax = 0;
        if (figureManager->m_preloadMax > figureManager->m_archives.capacity()) {
            figureManager->m_preloadMax = figureManager->m_archives.capacity();
        } else if (figureManager->m_preloadMax < 0) {
            figureManager->m_preloadMax = 0;
        }
        break;
    }
    case 1:
    default: {
        unkFF0 = 0x28;
        itFigureManager* figureManager = static_cast<itFigureManager*>(m_figureManager);
        figureManager->m_preloadMax = 6;
        if (figureManager->m_preloadMax > figureManager->m_archives.capacity()) {
            figureManager->m_preloadMax = figureManager->m_archives.capacity();
        } else if (figureManager->m_preloadMax < 0) {
            figureManager->m_preloadMax = 0;
        }
        m_genLevel = itGenParam::Level_Normal;
        break;
    }
    }
}

// Remembers the startup archive description (HYPOTHESIS: seven words; the figure manager constructor reads two of them).
// MATCH-ONLY: __restrict lets the argument loads move above the store that opens the function.
void itManager::setStartupArchive(itItemStartupArchive* __restrict archive) {
    lbl_27_bss_6A38 = *archive;
}

// Starts loading every item archive that the generator sheet's parameters reference (Assist Trophies and Pokemon are
// skipped, they have their own queues). Returns false while the sheet archive itself is still loading.
bool itManager::preloadItemKindArchiveFromGenArchive(itGenSheetKind sheet, int archiveType) {
    itGenSheetKind target = sheet;
    itGenArchive* archive = findGenArchive(m_genArchiveArrayList, target);
    if (archive == NULL) {
        return false;
    }
    if (!archive->isComp()) {
        return false;
    }
    if (archive->m_17 != 0) {
        return true;
    }
    u32 off;
    for (u32 level = 0; level < 5; level++) {
        u32 numParams = archive->getGenParamNum(level);
        for (u32 p = 0; p < numParams; p++) {
            itGenParam* param = archive->getGenParamFromIndex(p, level);
            if (param == NULL) {
                continue;
            }
            if ((u32)param->m_id == (u32)Item_Gen_Basic && itManagerField<u8>(this, 0x14A0) == 0) {
                continue;
            }
            u32 e = 0;
            off = 0;
            for (; e < param->m_numEntries; off += 0x10, e++) {
                itGenParam::Entry* entry = (itGenParam::Entry*)((u8*)param->m_entries + off);
                int kind = entry->m_kind;
                if (kind == -1) {
                    break;
                }
                switch (kind) {
                case 0x7D1:
                    kind = 0x40;
                    break;
                case 0x7D2:
                case 0x7D3:
                    if (itManagerField<u8>(this, 0x14A0) != 0) {
                        preloadItemKindArchive((itKind)0x3E, 5000, (itArchive::Type)0, true);
                    } else {
                        for (u32 j = 0; j < 4; j++) {
                            preloadItemKindArchive((itKind)lbl_27_data_737A0[j], 5000, (itArchive::Type)archiveType, true);
                        }
                    }
                    continue;
                case 0x7D4:
                case 0x7D5:
                    continue;
                }
                if (getItemGroup(kind) != 2) {
                    if (getItemGroup(kind) != 3) {
                        if (kind == 0x46) {
                            int variation = entry->m_variation;
                            if (variation != 5000) {
                                preloadItemKindArchive((itKind)kind, variation, (itArchive::Type)archiveType, true);
                            }
                        } else {
                            preloadItemKindArchive((itKind)kind, 5000, (itArchive::Type)archiveType, true);
                        }
                    }
                }
            }
        }
    }
    archive->m_17 = 1;
    return true;
}

// The archive of this kind that has variation 0 (an inline loop of getResFileData and isExclusiveSpecialItem).
// The resource file data of the common (kind 0x26) item archive for the given set (0 or 1); NULL while it is missing
// or flagged for removal.
nw4r::g3d::ResFile itManager::getResFileData(int set) {
    switch (set) {
    case 0:
    case 1: {
        int kind = 0x26;
        if (archiveIdOf(this, 0x26) >= 0) {
            kind = -3;
        }
        itArchive* archive = findBaseArchive(this, kind);
        if (archive != NULL && archive->m_4 == 0) {
            return nw4r::g3d::ResFile(archive->getResFileFromId((ARCNodeType)4, set == 1, 0x28));
        }
        break;
    }
    default:
        return nw4r::g3d::ResFile((void*)NULL);
    }
    return nw4r::g3d::ResFile((void*)NULL);
}

// Removes every live item of the given kind; returns how many were removed.
static inline int removeItemsOfKind(itManager* manager, int kind) {
    int removed = 0;
    for (int i = 0; i < manager->m_itemArrayList.size(); i++) {
        BaseItem*& item = manager->m_itemArrayList.at(i);
        if (item != NULL && item->m_kind == kind) {
            manager->m_itemArrayList.erase(i);
            manager->removeItemSub(item, 0, 1);
            i--;
            removed++;
        }
    }
    return removed;
}

// Training mode asks to spawn an item: makes room for it first (kinds 0x14 / 0x37 and the Assist Trophy preload replace
// each other). Returns 0 if the request must wait (something was removed or is still unloading), 1 if the item can be
// created without further checks, 2 if it can be created and the normal creatable-item check passed.
int itManager::removeRequestTrainingItem(int kind) {
    if ((u32)(itManagerField<int>(this, 0x4C) - 3) <= 1) {
        return 1;
    }
    if (itManagerField<int>(this, 0x4C) == 7) {
        return 1;
    }
    bool removedAny = false;
    bool paired = false;
    switch (kind) {
    case 0x37:
        paired = true;
        if (removeItemsOfKind(this, 0x14) > 0) {
            removedAny = true;
        }
        break;
    case 0x14:
        paired = true;
        if (removeItemsOfKind(this, 0x37) > 0) {
            removedAny = true;
        }
        break;
    case 0:
        if (itManagerField<int>(this, 0x10BC) == 0xA1) {
            if (removeItemsOfKind(this, 0x37) > 0) {
                removedAny = true;
            }
            if (removeItemsOfKind(this, 0x14) > 0) {
                removedAny = true;
            }
        }
        break;
    }
    if (paired) {
        if (itManagerField<int>(this, 0x10BC) == 0xA1) {
            if (itManagerField<int>(this, 0x10C0) > 0) {
                for (int i = 0; i < m_itemArrayList.size(); i++) {
                    BaseItem*& item = m_itemArrayList.at(i);
                    if (item != NULL) {
                        int itemKind = item->m_kind;
                        if (getItemGroup(itemKind) == 2 || itemKind == 0) {
                            m_itemArrayList.erase(i);
                            removeItemSub(item, 0, 1);
                            i--;
                        }
                    }
                }
            }
            bool erased = false;
            bool stillUnloading = false;
            for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
                itArchive*& archive = m_itArchiveArrayList.at(i);
                if (archive != NULL) {
                    if (getItemGroup(archive->m_itKind) == 2) {
                        if (archive->isRemovable()) {
                            m_itArchiveArrayList.erase(i);
                            delete archive;
                            erased = true;
                            i--;
                        } else {
                            archive->m_4 = 1;
                            stillUnloading = true;
                        }
                    }
                }
            }
            if (erased || stillUnloading) {
                itManagerField<int>(this, 0x10BC) = -1;
                itManagerField<int>(this, 0x10C4) = -1;
                if (stillUnloading) {
                    return 0;
                }
            }
        }
        if (itManagerField<int>(this, 0x10BC) == -1) {
            if (findKindArchive(this, 0xA1, 0) != NULL) {
                return 0;
            }
        }
    } else if (itManagerField<int>(this, 0x10BC) == -1) {
        if (itManagerField<int>(this, 0x10C4) < 0) {
            itManagerField<int>(this, 0x10C4) = 0x10;
        }
        removedAny = true;
    }
    if (removedAny) {
        return 0;
    }
    int creatable = checkCreatableItem(kind, 0, true);
    int result = 1;
    if (creatable != 0) {
        result = 2;
    }
    return result;
}

// Whether the item archive for a kind (and variation, 5000 meaning "all variations") has finished loading, including the
// archives it depends on (the short list at lbl_27_rodata_53A0 and, with recurseGroup, the lottery group's kind).
bool itManager::isCompItemKindArchive(itKind kind, u32 variation, bool recurseGroup) {
    if ((int)variation == 5000) {
        bool valid = false;
        if (kind > -1 && kind < NUM_IT_KINDS) {
            valid = true;
        }
        int v;
        int count;
        if (!valid) {
            count = 0;
        } else {
            int value = lbl_27_rodata_47C8[kind];
            count = value & ~(value >> 31);
        }
        if (!(count > 0)) {
            variation = 0;
        } else {
            for (v = 0; v < count; v++) {
                if (!isCompItemKindArchive(kind, v, recurseGroup)) {
                    return false;
                }
            }
            return true;
        }
    }
    itArchive* archive = findKindArchive(this, kind, variation);
    if (archive == NULL) {
        return false;
    }
    if (archive->m_4 != 0) {
        return false;
    }
    const s16* dep = lbl_27_rodata_53A0[kind];
    for (int n = 0; n < 7 && *dep != -1; dep++, n++) {
        int depKind = *dep;
        if (depKind != -2 && !isCompItemKindArchive((itKind)depKind, 0, false)) {
            return false;
        }
    }
    if (recurseGroup) {
        int group = lotGroupKindOf(kind);
        if (group != -1 && group != kind && !isCompItemKindArchive((itKind)group, 0, recurseGroup)) {
            return false;
        }
    }
    return archive->isComp();
}

// Removes every live item and the temporary (type 0) item archives.
void itManager::removeItemAllTempArchive() {
    for (int i = 0; i < m_itemArrayList.size(); i++) {
        BaseItem*& item = m_itemArrayList.at(i);
        if (item != NULL) {
            m_itemArrayList.erase(i);
            removeItemSub(item, 0, 1);
            i--;
        }
    }
    m_itemArrayList.clear();
    removeItemArchive(0);
    itManagerField<u8>(this, 0x14AC) = 0;
}

// archiveIdOf(manager, 0xA1) with a single shared return for the kind (the shape isExclusiveSpecialItem inlines).
static inline int specialArchiveId(itManager* manager) {
    int kind = 0xA1;
    if (itManagerField<u8>(manager, 0x14A0) != 0) {
        if (lbl_27_data_71EB8[kind] == 0) {
            return -1;
        }
        int group = manager->getItemGroup(kind);
        if (group < 6) {
            if (group == 1) {
                goto found;
            }
        } else if (group < 8) {
        found:
            return kind;
        }
    }
    return -1;
}

// HYPOTHESIS: view of the Stage object that is only used to call the unnamed virtual at vtable offset 0x1A8 (a
// stage-wide yes/no query used to block item spawns). The vtable pointer sits at +0x3C, so the pointer is not adjusted.
struct itStageQueryPad {
    u8 unk0[0x3C];
};
// 13 groups of 8 placeholder virtuals pad the vtable up to slot 0x1A8.
#define IT_STAGE_QUERY_UNKNOWN_8(p) \
    virtual void unk##p##0(); \
    virtual void unk##p##1(); \
    virtual void unk##p##2(); \
    virtual void unk##p##3(); \
    virtual void unk##p##4(); \
    virtual void unk##p##5(); \
    virtual void unk##p##6(); \
    virtual void unk##p##7();
struct itStageQuery : public itStageQueryPad {
    IT_STAGE_QUERY_UNKNOWN_8(A)
    IT_STAGE_QUERY_UNKNOWN_8(B)
    IT_STAGE_QUERY_UNKNOWN_8(C)
    IT_STAGE_QUERY_UNKNOWN_8(D)
    IT_STAGE_QUERY_UNKNOWN_8(E)
    IT_STAGE_QUERY_UNKNOWN_8(F)
    IT_STAGE_QUERY_UNKNOWN_8(G)
    IT_STAGE_QUERY_UNKNOWN_8(H)
    IT_STAGE_QUERY_UNKNOWN_8(I)
    IT_STAGE_QUERY_UNKNOWN_8(J)
    IT_STAGE_QUERY_UNKNOWN_8(K)
    IT_STAGE_QUERY_UNKNOWN_8(L)
    IT_STAGE_QUERY_UNKNOWN_8(M)
    virtual bool blocksSpecialItem();
};

#undef IT_STAGE_QUERY_UNKNOWN_8

static inline bool stageBlocksSpecialItem(Stage* stage) {
    return ((itStageQuery*)stage)->blocksSpecialItem();
}

// Whether a special item (Assist Trophy 0xA1, Smash Ball 0x37, Dragoon 0x14, ...) must not spawn right now because
// another exclusive one is active or pending: Heart Swap / technique practice, the queued Assist Trophy preload, the
// Dragoon / Smash Ball bookkeeping bits (0x1494) and the per-kind counts.
bool itManager::isExclusiveSpecialItem(int kind, bool unk) {
    bool blocked = false;
    int techniqueActive = itManagerField<u8>(this, 0x1040);
    if (techniqueActive > 0) {
        blocked = true;
    }
    if (kind != 0xA1) {
        if (itManagerField<int>(this, 0x10BC) != 0xA1) {
            if (itManagerField<int>(this, 0x10BC) != -1) {
                goto checkTechnique;
            }
            int archiveKind = 0xA1;
            int archiveId = specialArchiveId(this);
            if (archiveId >= 0) {
                archiveKind = -3;
            }
            if (findBaseArchive(this, archiveKind) == NULL) {
                goto checkTechnique;
            }
        }
        blocked = true;
    }
checkTechnique:
    if (g_ftManager->isProcessTechnique() == 1) {
        blocked = true;
    }
    if ((kind == 0xA1 || kind == 0x37) && g_Stage != NULL && stageBlocksSpecialItem(g_Stage)) {
        blocked = true;
    }
    u32 flags = itManagerField<u32>(this, 0x1494);
    int count = 0;
    if ((flags & 2) != 0) {
        count = 1;
    }
    if ((flags & 4) != 0) {
        count++;
    }
    if ((flags & 8) != 0) {
        count++;
    }
    if (itManagerField<u8>(this, 0x101D) > count) {
        count = itManagerField<u8>(this, 0x101D);
    }
    if (kind == 0x14) {
        if ((flags & 0x10) != 0 || (count >= 2 && g_Stage != NULL && stageBlocksSpecialItem(g_Stage))) {
            blocked = true;
        } else if (count < 2) {
            blocked = false;
        }
    } else if (count >= 3 || (flags & 0x10) != 0) {
        blocked = true;
    }
    return blocked;
}

// Queues an Assist Trophy kind for preloading. Only one is kept at a time (0x10BC): the previous one's archive must be
// complete first, and when a different kind is requested the live Assist items and loaded Assist archives are dropped
// before the new archive is loaded.
bool itManager::preloadAssist(itKind kind) {
    if ((u32)(itManagerField<int>(this, 0x4C) - 3) <= 1) {
        return false;
    }
    if (itManagerField<int>(this, 0x4C) == 7) {
        return false;
    }
    if (getItemGroup(kind) != 2) {
        return false;
    }
    if (itManagerField<int>(this, 0x10BC) != -1 && !isCompItemKindArchive((itKind)itManagerField<int>(this, 0x10BC), 0, true)) {
        return false;
    }
    if (kind == 0xA1 && isExclusiveSpecialItem(kind, true)) {
        return false;
    }
    if (itManagerField<int>(this, 0x10C0) > 0) {
        for (int i = 0; i < m_itemArrayList.size(); i++) {
            BaseItem*& item = m_itemArrayList.at(i);
            if (item != NULL) {
                int itemKind = item->m_kind;
                if (getItemGroup(itemKind) == 2 || itemKind == 0) {
                    m_itemArrayList.erase(i);
                    removeItemSub(item, 0, 1);
                    i--;
                }
            }
        }
    }
    bool flagged = false;
    for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
        itArchive*& archive = m_itArchiveArrayList.at(i);
        if (archive != NULL) {
            if (getItemGroup(archive->m_itKind) == 2) {
                archive->m_4 = 1;
                flagged = true;
            }
        }
    }
    itManagerField<int>(this, 0x10BC) = -1;
    if (flagged) {
        if (!(itManagerField<int>(this, 0x10C4) > 0)) {
            itManagerField<int>(this, 0x10C4) = 0x10;
        }
        return false;
    }
    if (preloadItemKindArchive(kind, 5000, (itArchive::Type)1, true) == NULL) {
        return false;
    }
    itManagerField<int>(this, 0x10BC) = kind;
    return true;
}

// Whether an item of this kind may be created right now (0 = no, 1 = yes, 2 = yes but over the Dragoon's quota window).
// Checks the match state, free item slots, the per-kind live counts / special-item limits and, for Assist Trophies and
// Pokemon, that their preloaded archives are ready.
int itManager::checkCreatableItem(int kind, u32 variation, bool force) {
    int result = 1;
    if (itManagerField<int>(this, 0x4C) != 6) {
        return 0;
    }
    if (itManagerField<u8>(this, 0xBC) != 0) {
        return 0;
    }
    bool valid = false;
    if (kind > -1 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    if (!valid) {
        return 0;
    }
    int group = getItemGroup(kind);
    if (itManagerField<u8>(this, 0x14A2) != 0) {
        if (m_itemArrayList3.size() <= 0) {
            bool full = true;
            if (findLowPriorityItemInstance() != NULL) {
                full = false;
            }
            if (full) {
                return 0;
            }
        }
    }
    if (m_itemArrayList.size() >= m_itemArrayList.capacity()) {
        return 0;
    }
    switch (kind) {
    case 0:
        if (itManagerField<int>(this, 0x10C0) > 0 || (int)getItemNum((itKind)kind) > 0) {
            return 0;
        }
        if (itManagerField<int>(this, 0x10BC) == -1 || !isCompItemKindArchive((itKind)itManagerField<int>(this, 0x10BC), 0, true)) {
            return 0;
        }
        break;
    case 0x2A: {
        int ready = 0;
        for (int i = 0; i < m_pokemonInfoArrayList.size(); i++) {
            const itKind& queued = *(const itKind*)&pokemonInfoAt(i);
            if (isCompItemKindArchive(queued, 0, true)) {
                ready++;
            }
        }
        if (ready <= 0) {
            return 0;
        }
        if (m_numPokemon + m_numPokeballs >= 3) {
            return 0;
        }
        break;
    }
    case 0x37:
        if (!force && (itManagerField<int>(this, 0x1480) <= -1 || itManagerField<int>(this, 0x1480) > 0)) {
            return 0;
        }
        if (isExclusiveSpecialItem(kind, true)) {
            return 0;
        }
        break;
    case 0xA1:
        if (!force && (itManagerField<int>(this, 0x1480) <= -1 || itManagerField<int>(this, 0x1480) > 0)) {
            return 0;
        }
        if (isExclusiveSpecialItem(kind, true)) {
            return 0;
        }
        break;
    case 0x14: {
        u32 deadline;
        u32 frame;
        u32 flags = itManagerField<u32>(this, 0x1494);
        int count = 0;
        if ((flags & 2) != 0) {
            count = 1;
        }
        if ((flags & 4) != 0) {
            count++;
        }
        if ((flags & 8) != 0) {
            count++;
        }
        int live = m_itemNums[0x14];
        if (live > count) {
            count = live;
        }
        if (count >= 3) {
            return 0;
        }
        if (!force) {
            bool allowed = false;
            if ((flags & 1) != 0 && count < 3) {
                float lo0;
                float hi0;
                float lo1;
                float hi1;
                float lo2;
                float hi2;
                lo0 = itManagerField<float>(this, 0x80);
                hi0 = itManagerField<float>(this, 0x84);
                lo1 = itManagerField<float>(this, 0x88);
                hi1 = itManagerField<float>(this, 0x8C);
                lo2 = itManagerField<float>(this, 0x90);
                hi2 = itManagerField<float>(this, 0x94);
                float windows[3][2] = { { lo0, hi0 }, { lo1, hi1 }, { lo2, hi2 } };
                int inWindow = 0;
                int pastWindow = 0;
                deadline = itManagerField<u32>(this, 0x1498);
                frame = m_frameCount;
                for (int i = 0; i < 3; i++) {
                    if ((float)frame >= (float)deadline * windows[i][0] && (float)frame <= (float)deadline * windows[i][1]) {
                        inWindow++;
                    }
                    if ((float)frame > (float)deadline * windows[i][1]) {
                        pastWindow++;
                    }
                }
                if (count < pastWindow) {
                    allowed = true;
                    result = 2;
                }
                if (count < inWindow) {
                    allowed = true;
                }
            }
            if (!allowed) {
                return 0;
            }
        }
        if (isExclusiveSpecialItem(kind, true)) {
            return 0;
        }
        break;
    }
    case 0x44:
        if ((int)m_itemNums[0x44] >= 8) {
            return 0;
        }
        break;
    case 0x22: {
        int live = m_itemNums[0x22];
        int others = m_itemNums[0x44] + m_itemNums[0x2F];
        if (live >= 3 || (others >= 5 && live >= 1)) {
            return 0;
        }
        break;
    }
    case 6:
    case 10:
    case 12:
    case 0x12:
    case 0x13:
    case 0x1C:
    case 0x2B:
    case 0x36:
    case 0x3C:
    case 0x43:
        if (m_itemNums[0x3C] + m_itemNums[0x43] + m_itemNums[0x1C] + m_itemNums[0x51] + m_itemNums[0x52] + m_itemNums[0x36] +
                m_itemNums[0x13] + m_itemNums[0x6] + m_itemNums[0x12] + m_itemNums[0xC] + m_itemNums[0x2B] + m_itemNums[0xA] >= 5) {
            return 0;
        }
        break;
    }
    if (group == 2) {
        int shared = lotGroupKindOf(kind);
        int assist = itManagerField<int>(this, 0x10BC);
        if (assist != shared) {
            return 0;
        }
        if (!force && kind == shared && itManagerField<int>(this, 0x10C0) > 0) {
            return 0;
        }
        if ((u32)(kind - 0x9F) <= 2 && (int)getItemNum((itKind)kind) > 0) {
            return 0;
        }
    } else if (group == 3) {
        int shared = lotGroupKindOf(kind);
        bool found = false;
        for (int i = 0; i < m_pokemonInfoArrayList.size(); i++) {
            itKind queued = *(const itKind*)&pokemonInfoAt(i);
            if (shared == queued && isCompItemKindArchive(queued, 0, true)) {
                found = true;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    if (m_itemArrayList.size() >= m_itemArrayList.capacity()) {
        return 0;
    }
    bool complete = isCompItemKindArchive((itKind)kind, variation, true);
    int creatable = 0;
    if (complete) {
        creatable = result;
    }
    return creatable;
}

// The loaded archive of a kind and variation (variations are zeroed for kinds without variation archives, and kinds that
// borrow another kind's archive are looked up under -3).
void itManager::removeItemAfter(int kind, u32 variation, int lotKind, int lotCreateKind) {
    itArchive* archive = findKindArchive(this, kind, variation);
    if (archive != NULL) {
        archive->m_numItemsActive--;
    }
    int other = lotKind;
    if (kind == 0x2A && lotCreateKind != -1) {
        other = lotCreateKind;
    }
    u32 lastUser = 0;
    if (other != -1) {
        itArchive* otherArchive = findKindArchive(this, other, variation);
        if (otherArchive != NULL) {
            int remaining = otherArchive->m_numItemsActive - 1;
            otherArchive->m_numItemsActive = remaining;
            lastUser = remaining <= 0;
        }
    }
    if (getItemGroup(kind) == 2) {
        if (--itManagerField<int>(this, 0x10C0) <= 0) {
            itManagerField<int>(this, 0x10BC) = -1;
            if (itManagerField<int>(this, 0x10C4) >= 0) {
                itManagerField<int>(this, 0x10C4) = 0x1E;
            }
            for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
                itArchive*& cur = m_itArchiveArrayList.at(i);
                if (cur != NULL) {
                    if (getItemGroup(cur->m_itKind) == 2) {
                        if (cur->isRemovable()) {
                            m_itArchiveArrayList.erase(i);
                            delete cur;
                            i--;
                        } else {
                            cur->m_4 = 1;
                        }
                    }
                }
            }
        }
    } else if (getItemGroup(kind) == 3 || other != lotKind) {
        if (other == kind) {
            itManagerField<int>(this, 0x1164)--;
        }
        if (lastUser != 0) {
            int queuedCount = 0;
            for (int i = 0; i < m_pokemonInfoArrayList.size(); i++) {
                int queued = *(int*)&m_pokemonInfoArrayList.at(i);
                if (other == queued) {
                    if (queuedCount == 0) {
                        m_pokemonInfoArrayList.erase(i);
                        int nextIndex = itManagerField<int>(this, 0x1160);
                        if (nextIndex > i && nextIndex > 0) {
                            itManagerField<int>(this, 0x1160) = nextIndex - 1;
                        }
                        i--;
                    }
                    queuedCount++;
                }
            }
            if (queuedCount == 1) {
                for (int i = 0; i < m_itArchiveArrayList.size(); i++) {
                    itArchive*& cur = m_itArchiveArrayList.at(i);
                    int group = lotGroupKindOf(cur->m_itKind);
                    if (group == other) {
                        if (cur->isRemovable()) {
                            m_itArchiveArrayList.erase(i);
                            delete cur;
                            i--;
                        } else {
                            cur->m_4 = 1;
                        }
                    }
                }
            }
            if (itManagerField<int>(this, 0x116C) >= 0) {
                itManagerField<int>(this, 0x116C) = 0x10;
            }
        }
    } else if (itManagerField<int>(this, 0x50) == 2) {
        if (!isWeaponItem(kind)) {
            int slot;
            switch (kind) {
            case 0x46:
                slot = 2;
                break;
            case 0xB:
            case 0x17:
            case 0x33:
                slot = 1;
                break;
            default:
                switch (getItemGroup(kind)) {
                case 5:
                    slot = 2;
                    break;
                case 0:
                case 1:
                case 8:
                    slot = 0;
                    break;
                default:
                    slot = 3;
                    break;
                }
                break;
            }
            (&itManagerField<int>(this, 0xFF8))[slot]--;
        }
    }
    if (kind == 0x2A) {
        itManagerField<int>(this, 0x1168)--;
    }
    m_itemNums[kind]--;
}

// Creates an item of the given kind: resolves the variation for kinds that pick one at random (CDs, stickers, figures,
// the Dragoon part order), checks the spawn gate and that the kind's archives (and its lottery group's) are loaded,
// builds the itCreate record, spawns the instance and updates the live counts.
BaseItem* itManager::createBaseItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation, int createOwnerTaskId, int ownerTaskId, soResourceModule* resourceModule, u8 groupNo, int brresId, int texResIndex, int texResId, int teamNo) {
    if (itManagerField<int>(this, 0x4C) != 6) {
        return NULL;
    }
    if (itManagerField<u8>(this, 0xBC) != 0) {
        return NULL;
    }
    if ((int)variation == 5000) {
        switch (kind) {
        case 0x40:
            variation = randi(getItemVariationNum(kind) - 1);
            break;
        case 0xB:
            variation = 0;
            if (itManagerField<u8>(this, 0xBD) == 0 && fn_80051A6C() != 0) {
                if ((itManagerField<u32>(this, 0x11A0) & 0x80000) != 0) {
                    kind = (itKind)0x33;
                    variation = fn_80051844(itManagerField<u32>(this, 0x14B0) & 0xFF) & 0xFFFF;
                } else {
                    return NULL;
                }
            }
            break;
        case 0x33:
            variation = fn_80051844(itManagerField<u32>(this, 0x14B0) & 0xFF) & 0xFFFF;
            break;
        case 0x17:
            variation = fn_800516F0() & 0xFFFF;
            break;
        case 3:
        case 7:
        case 10:
            variation = itManagerField<u32>(this, 0x147C);
            break;
        default:
            variation = 0;
            break;
        }
    } else if (kind == 0x33 && (int)variation == 0) {
        variation = fn_80051844(itManagerField<u32>(this, 0x14B0) & 0xFF) & 0xFFFF;
    } else if (kind == 0x17 && (int)variation == 0) {
        variation = fn_800516F0() & 0xFFFF;
    }
    if (kind == 0x14) {
        if ((int)variation == 0 && (itManagerField<u32>(this, 0x1494) & 2) != 0) {
            variation = 1;
        }
        if ((int)variation == 1 && (itManagerField<u32>(this, 0x1494) & 4) != 0) {
            variation = 2;
        }
        if ((int)variation == 2 && (itManagerField<u32>(this, 0x1494) & 8) != 0) {
            variation = 0;
        }
        if ((int)variation == 0 && (itManagerField<u32>(this, 0x1494) & 2) != 0) {
            return NULL;
        }
    }
    if (checkCreatableItem(kind, variation, true) == 0) {
        return NULL;
    }
    itArchive* archive = findKindArchive(this, kind, variation);
    if (archive == NULL) {
        return NULL;
    }
    itArchive* groupArchive = NULL;
    int shared = lotGroupKindOf(kind);
    if (shared != -1) {
        groupArchive = findKindArchive(this, shared, variation);
        if (groupArchive == NULL) {
            return NULL;
        }
    }
    itCreate create;
    create.m_index = ++m_numItems;
    create.m_createOwnerTaskId = createOwnerTaskId;
    create.m_teamOwnerTaskId = ownerTaskId;
    create.m_kind = kind;
    create.m_variation = variation;
    create.m_safePos = safePos;
    create.m_pos = pos;
    create.m_lr = lr;
    create.m_teamNo = teamNo;
    create.m_resourceModule = resourceModule;
    create.m_groupNo = groupNo;
    create.m_brresId = brresId;
    create.m_texResIndex = texResIndex;
    create.m_texResId = texResId;
    BaseItem* item = createItemInstance(&create);
    if (item == NULL) {
        return NULL;
    }
    m_itemNums[kind]++;
    if (archive != NULL) {
        archive->m_numItemsActive++;
    }
    if (groupArchive != NULL) {
        groupArchive->m_numItemsActive++;
        if (shared == kind) {
            if (getItemGroup(kind) == 3) {
                itManagerField<int>(this, 0x1164)++;
                switch (kind) {
                case 0x7C:
                    fn_80056DB0(0);
                    break;
                case 99:
                    fn_80056DB0(1);
                    break;
                case 0x70:
                    fn_80056DB0(2);
                    break;
                }
            }
        }
    }
    if (itManagerField<int>(this, 0x50) == 2) {
        if (!isWeaponItem(kind)) {
            int slot;
            switch (kind) {
            case 0x46:
                slot = 2;
                break;
            case 0xB:
            case 0x17:
            case 0x33:
                slot = 1;
                break;
            default:
                switch (getItemGroup(kind)) {
                case 5:
                    slot = 2;
                    break;
                case 0:
                case 1:
                case 8:
                    slot = 0;
                    break;
                default:
                    slot = 3;
                    break;
                }
                break;
            }
            (&itManagerField<int>(this, 0xFF8))[slot]++;
        }
    }
    if (getItemGroup(kind) == 2) {
        itManagerField<int>(this, 0x10C0)++;
    }
    if (kind == 0x2A) {
        itManagerField<int>(this, 0x1168)++;
    } else if (kind == 0x14) {
        setExistDragoonParts(variation, 1);
    } else if (kind == 0x15) {
        itManagerField<u32>(this, 0x1494) = (itManagerField<u32>(this, 0x1494) & ~1) | 0x10;
    }
    return item;
}

extern "C" {
extern itCustomizerInterface lbl_27_bss_6430;
extern itCustomizerInterface lbl_27_bss_6E1C;
extern itCustomizerInterface lbl_27_bss_6E28;
extern itCustomizerInterface lbl_27_bss_6E34;
extern itCustomizerInterface lbl_27_bss_6E40;
extern itCustomizerInterface lbl_27_bss_6E4C;
extern itCustomizerInterface lbl_27_bss_6E58;
extern itCustomizerInterface lbl_27_bss_6E64;
extern itCustomizerInterface lbl_27_bss_6E70;
extern itCustomizerInterface lbl_27_bss_6E7C;
extern itCustomizerInterface lbl_27_bss_6E88;
extern itCustomizerInterface lbl_27_bss_6E94;
extern itCustomizerInterface lbl_27_bss_6EA0;
extern itCustomizerInterface lbl_27_bss_6EAC;
extern itCustomizerInterface lbl_27_bss_6EB8;
extern itCustomizerInterface lbl_27_bss_6EC4;
extern itCustomizerInterface lbl_27_bss_6ED0;
extern itCustomizerInterface lbl_27_bss_6EDC;
extern itCustomizerInterface lbl_27_bss_6EE8;
extern itCustomizerInterface lbl_27_bss_6EF4;
extern itCustomizerInterface lbl_27_bss_6F00;
extern itCustomizerInterface lbl_27_bss_6F0C;
extern itCustomizerInterface lbl_27_bss_6F18;
extern itCustomizerInterface lbl_27_bss_6F24;
extern itCustomizerInterface lbl_27_bss_6F30;
extern itCustomizerInterface lbl_27_bss_6F3C;
extern itCustomizerInterface lbl_27_bss_6F48;
extern itCustomizerInterface lbl_27_bss_6F54;
extern itCustomizerInterface lbl_27_bss_6F60;
extern itCustomizerInterface lbl_27_bss_6F6C;
extern itCustomizerInterface lbl_27_bss_6F78;
extern itCustomizerInterface lbl_27_bss_6F84;
extern itCustomizerInterface lbl_27_bss_6F90;
extern itCustomizerInterface lbl_27_bss_6F9C;
extern itCustomizerInterface lbl_27_bss_6FA8;
extern itCustomizerInterface lbl_27_bss_6FB4;
extern itCustomizerInterface lbl_27_bss_6FC0;
extern itCustomizerInterface lbl_27_bss_6FCC;
extern itCustomizerInterface lbl_27_bss_6FD8;
extern itCustomizerInterface lbl_27_bss_6FE4;
extern itCustomizerInterface lbl_27_bss_6FF0;
extern itCustomizerInterface lbl_27_bss_6FFC;
extern itCustomizerInterface lbl_27_bss_7008;
extern itCustomizerInterface lbl_27_bss_7014;
extern itCustomizerInterface lbl_27_bss_7020;
extern itCustomizerInterface lbl_27_bss_702C;
extern itCustomizerInterface lbl_27_bss_7038;
extern itCustomizerInterface lbl_27_bss_7044;
extern itCustomizerInterface lbl_27_bss_7050;
extern itCustomizerInterface lbl_27_bss_705C;
extern itCustomizerInterface lbl_27_bss_7068;
extern itCustomizerInterface lbl_27_bss_7074;
extern itCustomizerInterface lbl_27_bss_7080;
extern itCustomizerInterface lbl_27_bss_708C;
extern itCustomizerInterface lbl_27_bss_7098;
extern itCustomizerInterface lbl_27_bss_70A4;
extern itCustomizerInterface lbl_27_bss_70B0;
extern itCustomizerInterface lbl_27_bss_70BC;
extern itCustomizerInterface lbl_27_bss_70C8;
}

itCustomizerInterface* itManager::getCustomizer(int kind) {
    if (!lbl_27_bss_6A30) {
        lbl_27_bss_6768[0] = &lbl_27_bss_6430;
        lbl_27_bss_6768[1] = &lbl_27_bss_6E4C;
        lbl_27_bss_6768[2] = &lbl_27_bss_70B0;
        lbl_27_bss_6768[3] = &lbl_27_bss_6430;
        lbl_27_bss_6768[4] = &lbl_27_bss_7008;
        lbl_27_bss_6768[5] = &lbl_27_bss_6EAC;
        lbl_27_bss_6768[6] = &lbl_27_bss_6F00;
        lbl_27_bss_6768[7] = &lbl_27_bss_6430;
        lbl_27_bss_6768[8] = &lbl_27_bss_6430;
        lbl_27_bss_6768[9] = &lbl_27_bss_6430;
        lbl_27_bss_6768[10] = &lbl_27_bss_6430;
        lbl_27_bss_6768[11] = &lbl_27_bss_6430;
        lbl_27_bss_6768[12] = &lbl_27_bss_6FCC;
        lbl_27_bss_6768[13] = &lbl_27_bss_7044;
        lbl_27_bss_6768[14] = &lbl_27_bss_6430;
        lbl_27_bss_6768[15] = &lbl_27_bss_6EAC;
        lbl_27_bss_6768[16] = &lbl_27_bss_6430;
        lbl_27_bss_6768[17] = &lbl_27_bss_6F3C;
        lbl_27_bss_6768[18] = &lbl_27_bss_6430;
        lbl_27_bss_6768[19] = &lbl_27_bss_6EDC;
        lbl_27_bss_6768[20] = &lbl_27_bss_6430;
        lbl_27_bss_6768[21] = &lbl_27_bss_6F6C;
        lbl_27_bss_6768[22] = &lbl_27_bss_6F60;
        lbl_27_bss_6768[23] = &lbl_27_bss_6FFC;
        lbl_27_bss_6768[24] = &lbl_27_bss_7068;
        lbl_27_bss_6768[25] = &lbl_27_bss_6430;
        lbl_27_bss_6768[26] = &lbl_27_bss_6430;
        lbl_27_bss_6768[27] = &lbl_27_bss_6F24;
        lbl_27_bss_6768[28] = &lbl_27_bss_6F0C;
        lbl_27_bss_6768[29] = &lbl_27_bss_6F30;
        lbl_27_bss_6768[30] = &lbl_27_bss_6430;
        lbl_27_bss_6768[31] = &lbl_27_bss_6F48;
        lbl_27_bss_6768[32] = &lbl_27_bss_6430;
        lbl_27_bss_6768[33] = &lbl_27_bss_6430;
        lbl_27_bss_6768[34] = &lbl_27_bss_6E58;
        lbl_27_bss_6768[35] = &lbl_27_bss_6430;
        lbl_27_bss_6768[36] = &lbl_27_bss_6430;
        lbl_27_bss_6768[37] = &lbl_27_bss_6F9C;
        lbl_27_bss_6768[38] = &lbl_27_bss_6F9C;
        lbl_27_bss_6768[39] = &lbl_27_bss_6F84;
        lbl_27_bss_6768[40] = &lbl_27_bss_6F18;
        lbl_27_bss_6768[41] = &lbl_27_bss_6430;
        lbl_27_bss_6768[42] = &lbl_27_bss_6430;
        lbl_27_bss_6768[43] = &lbl_27_bss_6430;
        lbl_27_bss_6768[44] = &lbl_27_bss_705C;
        lbl_27_bss_6768[45] = &lbl_27_bss_7050;
        lbl_27_bss_6768[46] = &lbl_27_bss_7038;
        lbl_27_bss_6768[47] = &lbl_27_bss_702C;
        lbl_27_bss_6768[48] = &lbl_27_bss_6430;
        lbl_27_bss_6768[49] = &lbl_27_bss_7080;
        lbl_27_bss_6768[50] = &lbl_27_bss_6430;
        lbl_27_bss_6768[51] = &lbl_27_bss_6430;
        lbl_27_bss_6768[52] = &lbl_27_bss_6430;
        lbl_27_bss_6768[53] = &lbl_27_bss_6E28;
        lbl_27_bss_6768[54] = &lbl_27_bss_6FB4;
        lbl_27_bss_6768[55] = &lbl_27_bss_70A4;
        lbl_27_bss_6768[56] = &lbl_27_bss_6FC0;
        lbl_27_bss_6768[57] = &lbl_27_bss_6FE4;
        lbl_27_bss_6768[58] = &lbl_27_bss_7020;
        lbl_27_bss_6768[59] = &lbl_27_bss_7014;
        lbl_27_bss_6768[60] = &lbl_27_bss_6430;
        lbl_27_bss_6768[61] = &lbl_27_bss_7074;
        lbl_27_bss_6768[62] = &lbl_27_bss_6430;
        lbl_27_bss_6768[63] = &lbl_27_bss_6F9C;
        lbl_27_bss_6768[64] = &lbl_27_bss_6430;
        lbl_27_bss_6768[65] = &lbl_27_bss_6ED0;
        lbl_27_bss_6768[66] = &lbl_27_bss_6F90;
        lbl_27_bss_6768[67] = &lbl_27_bss_6430;
        lbl_27_bss_6768[68] = &lbl_27_bss_6E64;
        lbl_27_bss_6768[69] = &lbl_27_bss_6F54;
        lbl_27_bss_6768[70] = &lbl_27_bss_6430;
        lbl_27_bss_6768[71] = &lbl_27_bss_6430;
        lbl_27_bss_6768[72] = &lbl_27_bss_6430;
        lbl_27_bss_6768[73] = &lbl_27_bss_6430;
        lbl_27_bss_6768[74] = &lbl_27_bss_6430;
        lbl_27_bss_6768[75] = &lbl_27_bss_6430;
        lbl_27_bss_6768[76] = &lbl_27_bss_6430;
        lbl_27_bss_6768[77] = &lbl_27_bss_6430;
        lbl_27_bss_6768[78] = &lbl_27_bss_6430;
        lbl_27_bss_6768[79] = &lbl_27_bss_7080;
        lbl_27_bss_6768[80] = &lbl_27_bss_70BC;
        lbl_27_bss_6768[81] = &lbl_27_bss_6F0C;
        lbl_27_bss_6768[82] = &lbl_27_bss_6F0C;
        lbl_27_bss_6768[83] = &lbl_27_bss_6E94;
        lbl_27_bss_6768[84] = &lbl_27_bss_6E40;
        lbl_27_bss_6768[85] = &lbl_27_bss_6EF4;
        lbl_27_bss_6768[86] = &lbl_27_bss_6430;
        lbl_27_bss_6768[87] = &lbl_27_bss_6F78;
        lbl_27_bss_6768[88] = &lbl_27_bss_6430;
        lbl_27_bss_6768[89] = &lbl_27_bss_6430;
        lbl_27_bss_6768[90] = &lbl_27_bss_6430;
        lbl_27_bss_6768[91] = &lbl_27_bss_6EF4;
        lbl_27_bss_6768[92] = &lbl_27_bss_6FD8;
        lbl_27_bss_6768[93] = &lbl_27_bss_6430;
        lbl_27_bss_6768[94] = &lbl_27_bss_6430;
        lbl_27_bss_6768[95] = &lbl_27_bss_6430;
        lbl_27_bss_6768[96] = &lbl_27_bss_6430;
        lbl_27_bss_6768[97] = &lbl_27_bss_6430;
        lbl_27_bss_6768[98] = &lbl_27_bss_6430;
        lbl_27_bss_6768[99] = &lbl_27_bss_6430;
        lbl_27_bss_6768[100] = &lbl_27_bss_6430;
        lbl_27_bss_6768[101] = &lbl_27_bss_6430;
        lbl_27_bss_6768[102] = &lbl_27_bss_6430;
        lbl_27_bss_6768[103] = &lbl_27_bss_6430;
        lbl_27_bss_6768[104] = &lbl_27_bss_6430;
        lbl_27_bss_6768[105] = &lbl_27_bss_6430;
        lbl_27_bss_6768[106] = &lbl_27_bss_6430;
        lbl_27_bss_6768[107] = &lbl_27_bss_6EC4;
        lbl_27_bss_6768[108] = &lbl_27_bss_6430;
        lbl_27_bss_6768[109] = &lbl_27_bss_6430;
        lbl_27_bss_6768[110] = &lbl_27_bss_6430;
        lbl_27_bss_6768[111] = &lbl_27_bss_6430;
        lbl_27_bss_6768[112] = &lbl_27_bss_6430;
        lbl_27_bss_6768[113] = &lbl_27_bss_6430;
        lbl_27_bss_6768[114] = &lbl_27_bss_6430;
        lbl_27_bss_6768[115] = &lbl_27_bss_6430;
        lbl_27_bss_6768[116] = &lbl_27_bss_6430;
        lbl_27_bss_6768[117] = &lbl_27_bss_6430;
        lbl_27_bss_6768[118] = &lbl_27_bss_6430;
        lbl_27_bss_6768[119] = &lbl_27_bss_6430;
        lbl_27_bss_6768[120] = &lbl_27_bss_6E88;
        lbl_27_bss_6768[121] = &lbl_27_bss_6430;
        lbl_27_bss_6768[122] = &lbl_27_bss_6430;
        lbl_27_bss_6768[123] = &lbl_27_bss_6430;
        lbl_27_bss_6768[124] = &lbl_27_bss_6430;
        lbl_27_bss_6768[125] = &lbl_27_bss_6430;
        lbl_27_bss_6768[126] = &lbl_27_bss_6430;
        lbl_27_bss_6768[127] = &lbl_27_bss_6430;
        lbl_27_bss_6768[128] = &lbl_27_bss_6430;
        lbl_27_bss_6768[129] = &lbl_27_bss_6430;
        lbl_27_bss_6768[130] = &lbl_27_bss_6430;
        lbl_27_bss_6768[131] = &lbl_27_bss_708C;
        lbl_27_bss_6768[132] = &lbl_27_bss_6430;
        lbl_27_bss_6768[133] = &lbl_27_bss_6430;
        lbl_27_bss_6768[134] = &lbl_27_bss_6430;
        lbl_27_bss_6768[135] = &lbl_27_bss_6430;
        lbl_27_bss_6768[136] = &lbl_27_bss_6430;
        lbl_27_bss_6768[137] = &lbl_27_bss_6430;
        lbl_27_bss_6768[138] = &lbl_27_bss_6430;
        lbl_27_bss_6768[139] = &lbl_27_bss_6430;
        lbl_27_bss_6768[140] = &lbl_27_bss_6430;
        lbl_27_bss_6768[141] = &lbl_27_bss_6430;
        lbl_27_bss_6768[142] = &lbl_27_bss_6EE8;
        lbl_27_bss_6768[143] = &lbl_27_bss_6430;
        lbl_27_bss_6768[144] = &lbl_27_bss_6E7C;
        lbl_27_bss_6768[145] = &lbl_27_bss_6E70;
        lbl_27_bss_6768[146] = &lbl_27_bss_6E70;
        lbl_27_bss_6768[147] = &lbl_27_bss_6430;
        lbl_27_bss_6768[148] = &lbl_27_bss_6430;
        lbl_27_bss_6768[149] = &lbl_27_bss_6430;
        lbl_27_bss_6768[150] = &lbl_27_bss_6430;
        lbl_27_bss_6768[151] = &lbl_27_bss_6430;
        lbl_27_bss_6768[152] = &lbl_27_bss_6EB8;
        lbl_27_bss_6768[153] = &lbl_27_bss_6430;
        lbl_27_bss_6768[154] = &lbl_27_bss_7098;
        lbl_27_bss_6768[155] = &lbl_27_bss_6430;
        lbl_27_bss_6768[156] = &lbl_27_bss_6430;
        lbl_27_bss_6768[157] = &lbl_27_bss_6E34;
        lbl_27_bss_6768[158] = &lbl_27_bss_6FA8;
        lbl_27_bss_6768[159] = &lbl_27_bss_6430;
        lbl_27_bss_6768[160] = &lbl_27_bss_6FF0;
        lbl_27_bss_6768[161] = &lbl_27_bss_70C8;
        lbl_27_bss_6768[162] = &lbl_27_bss_6430;
        lbl_27_bss_6768[163] = &lbl_27_bss_6430;
        lbl_27_bss_6768[164] = &lbl_27_bss_6430;
        lbl_27_bss_6768[165] = &lbl_27_bss_6430;
        lbl_27_bss_6768[166] = &lbl_27_bss_6430;
        lbl_27_bss_6768[167] = &lbl_27_bss_6E1C;
        lbl_27_bss_6768[168] = &lbl_27_bss_6430;
        lbl_27_bss_6768[169] = &lbl_27_bss_6430;
        lbl_27_bss_6768[170] = &lbl_27_bss_6430;
        lbl_27_bss_6768[171] = &lbl_27_bss_6430;
        lbl_27_bss_6768[172] = &lbl_27_bss_6430;
        lbl_27_bss_6768[173] = &lbl_27_bss_6EA0;
        lbl_27_bss_6768[174] = &lbl_27_bss_6430;
        lbl_27_bss_6768[175] = &lbl_27_bss_6430;
        lbl_27_bss_6768[176] = &lbl_27_bss_6430;
        lbl_27_bss_6768[177] = &lbl_27_bss_6430;
        lbl_27_bss_6A30 = 1;
    }
    if (kind < 0 || kind >= NUM_IT_KINDS) return &lbl_27_bss_6430;
    return lbl_27_bss_6768[kind];
}

// A kind of dropped money: the bill, then the gold, silver and bronze coins.
struct itMoneyKind {
    int m_kind;
    int m_variation;
    int m_amount;
    float m_speedScaleX;
    float m_speedScaleY;
};

// Drops the amount as bills and coins that fly off around the speed's direction; returns how much was dropped.
int itManager::createMoney(int createOwnerTaskId, Vec3f* pos, const Vec2f* speed, int amountToDrop, bool isPickable, bool isOnlyBill) {
    int amount = amountToDrop;
    const itMoneyKind kinds[] = {
        { Item_Bill, 0, 10, 0.7f, 0.3f },
        { Item_Coin, 0, 6, 1.3f, 1.3f },
        { Item_Coin, 1, 3, 1.4f, 1.4f },
        { Item_Coin, 2, 1, 1.5f, 1.5f },
    };
    if (itManagerField<u8>(this, 0x14A0) == 0) {
        bool isReady = true;
        for (u32 i = 0; i < 4; i++) {
            if (!isCompItemKindArchive(static_cast<itKind>(kinds[i].m_kind), kinds[i].m_variation, true)) {
                preloadItemKindArchive(static_cast<itKind>(kinds[i].m_kind), kinds[i].m_variation, itArchive::Temp, true);
                isReady = false;
            }
        }
        if (!isReady) {
            return 0;
        }
    }
    Vec2f direction = *speed;
    float length = direction.length();
    direction.m_x *= length > 0.0f ? 1.0f / length : 1.0f;
    direction.m_y *= length > 0.0f ? 1.0f / length : 1.0f;
    direction += Vec2f(0.0f, 1.0f);
    direction.normalize();

    int numCreated = 0;
    int maxCreate = m_itemArrayList3.size() - 12;
    if (maxCreate >= 3) {
        maxCreate -= m_itemNums[17];
        if (maxCreate < 3) {
            maxCreate = 3;
        }
    }
    int dropped = 0;
    while (amount > 0 && numCreated < maxCreate) {
        int index = randi(4);
        if (index > 1 && maxCreate - numCreated < 10) {
            if (amount < kinds[2].m_amount) {
                index = 3;
            } else {
                index = (amount < kinds[1].m_amount) + 1;
            }
        }
        itMoneyKind money = kinds[index];
        if (money.m_amount > amount) {
            for (u32 i = 0; i < 4; i++) {
                const itMoneyKind& kind = kinds[i];
                if (kind.m_amount <= amount) {
                    money = kind;
                    break;
                }
            }
            if (money.m_amount > amount) {
                break;
            }
        }
        if (isOnlyBill) {
            // looks like a bill, but is worth what it stands for
            int moneyAmount = money.m_amount;
            money = kinds[0];
            money.m_amount = moneyAmount;
        }
        BaseItem* item = createBaseItem(pos, pos, 1.0f, static_cast<itKind>(money.m_kind), money.m_variation, createOwnerTaskId, -1, NULL, 0, 0xFFFF, 0, 0xFFFF, 20);
        if (item == NULL) {
            break;
        }
        soWorkManageModule& work = item->m_moduleAccesser->getWorkManageModule();
        work.setInt(item->getParam(static_cast<itValueAccesser::ParamInt>(0x59DC)), BaseItem::Instance::Work::Int_No_Damage_Frame);
        if (!isPickable) {
            item->action(0, 1.0f);
        }
        float angle = randaf();
        angle *= 0.34906584f;
        direction.rot(angle, &direction);
        float power = length + randf();
        Vec2f moneySpeed = direction * power;
        moneySpeed.m_x *= money.m_speedScaleX;
        moneySpeed.m_y *= money.m_speedScaleY;
        Vec3f itemSpeed(moneySpeed.m_x, moneySpeed.m_y, 0.0f);
        item->addSpeed(&itemSpeed, true);
        numCreated++;
        amount -= money.m_amount;
        dropped += money.m_amount;
    }
    return dropped;
}

static inline bool isSwitchedOn(const itManager::ItemSwitch& itemSwitch, u32 kind) {
    if (kind >= NUM_IT_KINDS) {
        fprintf(__files + 0xA0, lbl_27_data_7908C);
        abort();
    }
    return (reinterpret_cast<const u32*>(&itemSwitch)[kind >> 5] & (1 << (kind & 31))) != 0;
}

static inline void switchOff(itManager::ItemSwitch& itemSwitch, u32 kind) {
    if (kind >= NUM_IT_KINDS) {
        fprintf(__files + 0xA0, lbl_27_data_79068);
        abort();
    }
    reinterpret_cast<u32*>(&itemSwitch)[kind >> 5] &= ~(1 << (kind & 31));
}

static inline bool isItemKindInRange(int kind) {
    bool valid = false;
    if (kind >= 0 && kind < NUM_IT_KINDS) {
        valid = true;
    }
    return valid;
}

// The archive's parameter of the given id, at the match's level if the parameter has one for it.
static inline itGenParam* findLotGenParam(const itManager* manager, itGenArchive* archive, int id) {
    if (archive == NULL) {
        return NULL;
    }
    int level = manager->m_genLevel;
    if (manager->unk50 != 2) {
        level = 0;
    }
    itGenParam* param = archive->getGenParam(id, level);
    if (param == NULL && (param = archive->getGenParam(id, 0)) == NULL) {
        return NULL;
    }
    return param;
}

// Draws one item kind (and its variation) from a generator sheet's parameter, weighted by the entries' lottery values.
// Kind -1 means that nothing was drawn.
ItemKind itManager::getLotOneItemKind(itGenSheetKind sheet, itGenId genId, ItemSwitch* itemSwitch, bool allowContainers) const {
    itManager* manager = const_cast<itManager*>(this);
    ItemKind result;
    result.m_kind = static_cast<itKind>(-1);
    result.m_variation = 5000;
    itGenParam* param = findLotGenParam(this, findGenArchive(sheet, m_genArchiveArrayList), genId);
    if (param == NULL) {
        return result;
    }
    ItemSwitch lotSwitch = m_itemSwitch;
    if (itemSwitch != NULL) {
        lotSwitch = *itemSwitch;
    }
    if ((u32)genId == 10000) {
        if (!allowContainers) {
            switchOff(lotSwitch, 7);
            switchOff(lotSwitch, 10);
            switchOff(lotSwitch, 3);
            switchOff(lotSwitch, 9);
            switchOff(lotSwitch, 0x22);
            switchOff(lotSwitch, 0x31);
        }
        if (isSwitchedOn(lotSwitch, 0x37)) {
            if (!manager->isCreatableItem(static_cast<itKind>(0x37), 0)) {
                switchOff(lotSwitch, 0x37);
            }
        }
        if (isSwitchedOn(lotSwitch, 0x14)) {
            int creatable = manager->checkCreatableItem(0x14, 0, false);
            if (creatable == 0) {
                switchOff(lotSwitch, 0x14);
            } else if (creatable == 2) {
                result.m_kind = static_cast<itKind>(0x14);
                return result;
            }
        }
    } else if (genId == Item_Gen_Assist) {
        if (manager->isExclusiveSpecialItem(0xA1, true)) {
            switchOff(lotSwitch, 0xA1);
        }
        if (g_Stage != NULL && g_Stage->isAppear()) {
            switchOff(lotSwitch, 0x9F);
        }
    }
    float base = manager->getPerBase(param, &lotSwitch);
    if ((u32)genId == 10000 && isSwitchedOn(lotSwitch, 0x33)) {
        float value = 100.0f * randf();
        float rate = itManagerField<float>(this, 0x58);
        if (value < rate) {
            result.m_kind = static_cast<itKind>(0x33);
            return result;
        }
        if (value < rate + itManagerField<float>(this, 0x5C) && unk50 == 1 && isSwitchedOn(lotSwitch, 0xB)) {
            result.m_kind = static_cast<itKind>(0xB);
            return result;
        }
    } else if ((u32)genId == 0x2A && sheet.m_stageKind == lbl_27_bss_6490.m_stageKind &&
               (u32)sheet.m_levelId == (u32)lbl_27_bss_6490.m_levelId) {
        float value = 100.0f * randf();
        float rate = itManagerField<float>(this, 0x60);
        if (value < rate) {
            int kinds[3] = { 124, 99, 112 };
            int kind = kinds[randi(3)];
            if (isSwitchedOn(lotSwitch, kind)) {
                result.m_kind = static_cast<itKind>(kind);
                return result;
            }
        }
        if (manager->isExclusiveManaphy(true)) {
            switchOff(lotSwitch, 0x78);
        }
    }
    float target = base * randf();
    float sum = 0.0f;
    for (u32 i = 0; i < param->m_numEntries; i++) {
        itGenParam::Entry* entry = &param->m_entries[i];
        int kind = entry->m_kind;
        if (kind == -1) {
            break;
        }
        if (kind == 0x7D1) {
            kind = 0x40;
        }
        if (isItemKindInRange(kind) && !isSwitchedOn(lotSwitch, kind)) {
            continue;
        }
        sum += manager->getLotValue(entry->m_rate, kind);
        if (target < sum) {
            u32 variation = entry->m_variation;
            if ((u32)genId == 10000 && !manager->isCompItemKindArchive(static_cast<itKind>(kind), 0, true)) {
                // the drawn kind is not loaded: take any loaded common item instead
                variation = 5000;
                int count = 0;
                do {
                    count++;
                    if (count >= 1000) {
                        result.m_kind = static_cast<itKind>(-1);
                        return result;
                    }
                    kind = randi(0x46);
                } while (manager->getItemGroup(kind) != 1 || manager->isWeaponItem(kind) || kind == 0x37 || !isSwitchedOn(lotSwitch, kind) ||
                         !manager->isCompItemKindArchive(static_cast<itKind>(kind), 0, true));
            }
            result.m_kind = static_cast<itKind>(kind);
            result.m_variation = variation;
            return result;
        }
    }
    result.m_kind = static_cast<itKind>(-1);
    return result;
}

int itManager::safeLotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind) {
    int num;
    int entryKind;
    u32 variation;
    int j;
    int lotKind;
    int next;
    int k;
    itGenParam* param = findLotGenParam(*this, sheet, genId);
    if (param == NULL) {
        return 0;
    }
    if (kind != -1) {
        BaseItem* item = createBaseItem(safePos, pos, 1.0f, kind, 0, createOwnerTaskId, ownerTaskId, NULL, 0, 0xFFFF, 0, 0xFFFF, 20);
        if (item != NULL) {
            item->m_genId = genId;
            item->setVanishMode(param->m_lifeType == itGenParam::Life_Normal);
            Vec3f appearPos = *pos;
            item->appear(&appearPos, param->m_appearKind, 0.0f);
            return 3;
        }
        return 1;
    }
    ItemSwitch mask = m_itemSwitch;
    bool isCreatable = checkCreatableItem(Item_SmashBall, 0, false);
    if (!isCreatable) {
        switchOff(mask, 55);
    }
    if (m_nextAssistKind == -1 || !isCompItemKindArchive(m_nextAssistKind, 0, true)) {
        switchOff(mask, 0); // Item_AssistTrophy
    }
    int index;
    if (m_pokemonInfoArrayList.size() <= 0 || (index = m_nextPokemonIndex) < 0 || index >= m_pokemonInfoArrayList.size() ||
        !isCompItemKindArchive(*(itKind*)&m_pokemonInfoArrayList.at(index), 0, true)) {
        switchOff(mask, 42); // Item_PokeBall
    }
    float total = 0.0f;
    float base;
    if (static_cast<u32>(genId) == Item_Gen_Basic) {
        base = -1.0f;
    } else {
        base = getPerBase(param, &mask);
        base *= randf();
    }
    for (u32 i = 0; i < param->m_numEntries; i++) {
        itGenParam::Entry* entry = &param->m_entries[i];
        entryKind = entry->m_kind;
        if (entryKind == -1) {
            break;
        }
        if (entryKind == Item_Lot_Food) {
            entryKind = Item_Food;
        }
        bool valid = false;
        if (entryKind >= 0 && entryKind < NUM_IT_KINDS) {
            valid = true;
        }
        if (valid) {
            if (!isSwitchedOn(mask, entryKind)) {
                continue;
            }
        }
        total += getLotValue(entry->m_rate, entryKind);
        if (base < total) {
            if (entryKind == Item_Lot_Bomb) {
                return 2;
            }
            if (entryKind == Item_Lot_Empty) {
                return 1;
            }
            int range = static_cast<s16>(entry->m_maxSpawn) - static_cast<s16>(entry->m_minSpawn);
            num = range > 0 ? randi(range + 1) : 0;
            int min = static_cast<s16>(entry->m_minSpawn);
            if (min > 0) {
                num += min;
            }
            if (num <= 0) {
                break;
            }
            if (num >= unkFF0) {
                return 0;
            }
            lotKind = -1;
            bool isKind = false;
            if (entryKind > -1 && entryKind < NUM_IT_KINDS) {
                isKind = true;
            }
            if (isKind) {
                lotKind = entryKind;
            } else if (entryKind == Item_Lot_Food) {
                lotKind = Item_Food;
            }
            variation = entry->m_variation;
            for (j = 0; j < num; j++) {
                if (static_cast<u32>(genId) == Item_Gen_Basic || entryKind == Item_Lot_Basic || (entryKind == Item_Lot_Unk3 && lotKind == -1)) {
                    itGenSheetKind basicSheet = getRandBasicItemSheet();
                    ItemKind lot = getLotOneItemKind(basicSheet, Item_Gen_Basic, &mask, genId == Item_Gen_Basic);
                    lotKind = lot.m_kind;
                    variation = lot.m_variation;
                    if (lotKind == -1) {
                        return 0;
                    }
                }
                if (getItemGroup(lotKind) == 2) {
                    if (m_nextAssistKind == -1 || !isCompItemKindArchive(m_nextAssistKind, 0, true)) {
                        return 1;
                    }
                    lotKind = m_nextAssistKind;
                }
                if (lotKind == Item_AssistTrophy) {
                    if (m_nextAssistKind == -1 || !isCompItemKindArchive(m_nextAssistKind, 0, true)) {
                        return 1;
                    }
                }
                if (getItemGroup(lotKind) == 3) {
                    if (m_pokemonInfoArrayList.size() > 0) {
                        lotKind = *(itKind*)&m_pokemonInfoArrayList.at(m_nextPokemonIndex);
                        if (!isCompItemKindArchive(*(itKind*)&m_pokemonInfoArrayList.at(m_nextPokemonIndex), 0, true)) {
                            return 1;
                        }
                        m_nextPokemonIndex++;
                        if (static_cast<int>(m_nextPokemonIndex) >= m_pokemonInfoArrayList.size()) {
                            m_nextPokemonIndex = 0;
                        }
                    } else {
                        return 1;
                    }
                }
                if (lotKind == Item_PokeBall) {
                    next = *(itKind*)&m_pokemonInfoArrayList.at(m_nextPokemonIndex);
                    if (next == Item_Pokemon_Manaphy && isExclusiveManaphy(false)) {
                        if (static_cast<int>(m_nextPokemonIndex) >= 0) {
                            for (k = m_nextPokemonIndex + 1; k < m_pokemonInfoArrayList.size(); k++) {
                                if (*(itKind*)&m_pokemonInfoArrayList.at(k) != Item_Pokemon_Manaphy &&
                                    isCompItemKindArchive(*(itKind*)&m_pokemonInfoArrayList.at(k), 0, true)) {
                                    m_pokemonInfoArrayList.at(m_nextPokemonIndex) = m_pokemonInfoArrayList.at(k);
                                    *(itKind*)&m_pokemonInfoArrayList.at(k) = static_cast<itKind>(next);
                                    next = *(itKind*)&m_pokemonInfoArrayList.at(m_nextPokemonIndex);
                                    break;
                                }
                            }
                        }
                    }
                    if (m_pokemonInfoArrayList.size() <= 0 || !isCompItemKindArchive(static_cast<itKind>(next), 0, true)) {
                        return 1;
                    }
                }
                int variationNum = getItemVariationNum(lotKind);
                if (static_cast<int>(variation) == 5000) {
                    switch (lotKind) {
                    case Item_Dragoon: {
                        int parts = 0;
                        if ((unk1494 & 2) == 0) {
                            parts++;
                        }
                        if ((unk1494 & 4) == 0) {
                            parts++;
                        }
                        if ((unk1494 & 8) == 0) {
                            parts++;
                        }
                        if (parts <= 0) {
                            variation = 0;
                        } else {
                            int part = randi(parts);
                            if (part == 0 && (unk1494 & 2) != 0) {
                                part++;
                            }
                            if (part == 1 && (unk1494 & 4) != 0) {
                                part++;
                            }
                            if (part == 2 && (unk1494 & 8) != 0) {
                                part = 0;
                            }
                            variation = part;
                        }
                        break;
                    }
                    case Item_CD:
                    case Item_Trophy:
                    case Item_Sticker:
                    case Item_Food:
                        variation = 5000;
                        break;
                    default:
                        variation = 0;
                        break;
                    }
                } else if (static_cast<int>(variation) > 5001 && static_cast<int>(variation) < 5008) {
                    variation = 0;
                }
                if ((static_cast<int>(variation) < 0 || (variationNum > 0 && static_cast<int>(variation) >= variationNum)) &&
                    lotKind != Item_CD && lotKind != Item_Sticker && lotKind != Item_Trophy && lotKind != Item_Food) {
                    return 0;
                }
                if (lotKind == Item_Sticker && static_cast<int>(variation) != 5000 && static_cast<int>(variation) == 0) {
                    variation = 5000;
                }
                BaseItem* item = createBaseItem(safePos, pos, 1.0f, static_cast<itKind>(lotKind), variation, createOwnerTaskId, ownerTaskId, NULL, 0, 0xFFFF, 0, 0xFFFF, 20);
                if (item != NULL) {
                    item->m_genId = genId;
                    item->setVanishMode(param->m_lifeType == itGenParam::Life_Normal);
                    float speed;
                    if (num > 1) {
                        speed = static_cast<float>(1 - (j % 2) * 2) * randf();
                    } else {
                        speed = randaf();
                    }
                    Vec3f appearPos = *pos;
                    item->appear(&appearPos, param->m_appearKind, speed);
                    if (items->size() < items->capacity()) {
                        items->push(item);
                    }
                } else {
                    return 1;
                }
                if (lotKind == Item_Dragoon || lotKind == Item_CD) {
                    switchOff(mask, lotKind);
                    lotKind = -1;
                } else if (lotKind == Item_SmashBall) {
                    m_smashBallDropTimer = -1;
                    switchOff(mask, 55);
                }
            }
            return 3;
        }
    }
    return 1;
}

// Tears down the item, archive and lottery lists (members), then leaves the task list.
itManager::~itManager() { }
