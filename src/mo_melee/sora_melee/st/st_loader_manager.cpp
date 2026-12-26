#include <gf/gf_task_scheduler.h>
#include <if/if_adv_mngr.h>
#include <if/if_mngr.h>
#include <st/loader/st_loader_manager.h>
#include <st/loader/st_loader_sand_bag.h>
#include <st/loader/st_loader_stage.h>
#include <st/loader/st_loader_stage_star_fox.h>
#include <st/loader/st_loader_stage_se.h>
#include <st/loader/st_loader_info.h>
#include <st/loader/st_loader_stage_adventure.h>
#include <st/loader/st_loader_info_wifi.h>
#include <st/loader/st_loader_info_adventure.h>
#include <st/loader/st_loader_local_adventure.h>
#include <st/loader/st_loader_info_stage_edit.h>
#include <types.h>
#include <memory.h>

// The marker of a setup sequence that has not started yet.
#pragma explicit_zero_data on
static u32 sNoTag[2] = {0, 0};
#pragma explicit_zero_data reset

// The managers (bits of stLoaderManager::unk38) each loader kind of createLoader needs, its place in m_loaders and its name.
struct stLoaderKindInfo {
    u32 m_managers;
    int m_index;
    const char* m_name;
};
static stLoaderKindInfo sLoaderKinds[21] = {
    {0x38, 0, "stLoaderPlayer1"},
    {0x38, 1, "stLoaderPlayer2"},
    {0x38, 2, "stLoaderPlayer3"},
    {0x38, 3, "stLoaderPlayer4"},
    {0x38, 4, "stLoaderPlayer5"},
    {0x38, 5, "stLoaderPlayer6"},
    {0x38, 6, "stLoaderPlayer7"},
    {0x38, 7, "stLoaderStage"},
    {0x38, 8, "stLoaderStageStarFox"},
    {0, 9, "stLoaderStageSe"},
    {0, 10, "stLoaderPokemonSe"},
    {1, 11, "stLoaderInfo"},
    {8, 12, "stLoaderSandBag"},
    {0, 13, "stLoaderStageAdventureCommon"},
    {0, 7, "stLoaderStageAdventure"},
    {0, 9, "stLoaderCommonSeAdventure"},
    {0, 10, "stLoaderStageSeAdventure"},
    {2, 11, "stLoaderInfoWifi"},
    {4, 11, "stLoaderInfoAdventure"},
    {0, 12, "stLoaderLocalAdventure"},
    {0x40, 11, "stLoaderInfoStageEdit"},
};

// HYPOTHESIS: the loader class whose constructor sits at 0x23AC74 (a stLoaderStage subclass of size 0xE4).
extern "C" stLoader* fn_27_23AC74(void* self);

// TODO: clean up - the kind numbers are bare; name the loader kinds (players 0..6, then stage, star fox, SE, info, ...).
stLoader* stLoaderManager::createLoader(u32 kind, const u32* request) {
    switch (kind) {
    case 0:
        return new (Heaps::System) stLoaderPlayer(0);
    case 1:
        return new (Heaps::System) stLoaderPlayer(1);
    case 2:
        return new (Heaps::System) stLoaderPlayer(2);
    case 3:
        return new (Heaps::System) stLoaderPlayer(3);
    case 4:
        return new (Heaps::System) stLoaderPlayer(4);
    case 5:
        return new (Heaps::System) stLoaderPlayer(5);
    case 6:
        return new (Heaps::System) stLoaderPlayer(6);
    case 7:
        return new (Heaps::System) stLoaderStage;
    case 8:
        return new (Heaps::System) stLoaderStageStarFox;
    case 9:
        return new (Heaps::System) stLoaderStageSe;
    case 10:
        return new (Heaps::System) stLoaderPokemonSe;
    case 11:
        return new (Heaps::System) stLoaderInfo;
    case 12:
        return new (Heaps::System) stLoaderSandBag(2);
    case 13: {
        stLoader* loader = static_cast<stLoader*>(operator new(0xE4, Heaps::System));
        if (loader != NULL) {
            loader = fn_27_23AC74(loader);
        }
        return loader;
    }
    case 14:
        return new (Heaps::System) stLoaderStageAdventure;
    case 15:
        return new (Heaps::System) stLoaderCommonSeAdventure;
    case 16:
        return new (Heaps::System) stLoaderStageSeAdventure;
    case 17:
        return new (Heaps::System) stLoaderInfoWifi;
    case 18:
        return new (Heaps::System) stLoaderInfoAdventure;
    case 19:
        return new (Heaps::System) stLoaderLocalAdventure;
    case 20:
        return new (Heaps::System) stLoaderInfoStageEdit;
    default:
        return NULL;
    }
}

inline stLoaderManager::stLoaderManager()
    : unk38(0), unk3C(0), m_isRequested(false), m_isSetupDone(false) {
    m_sequence.m_tag = sNoTag[0];
    m_sequence.m_line = 0;
    unk40 = new (Heaps::System) u32(0);
    m_request = new (Heaps::System) u32(0);
    for (int player = 0; player < MAX_PLAYERS; ++player) {
        m_loaderPlayers[player] = NULL;
    }
    m_loaderStage = NULL;
    m_loaderStageAlt = NULL;
    m_loaderStageSe = NULL;
    m_loaderPokemonSe = NULL;
    m_loaderInfo = NULL;
    m_loaderSandbag = NULL;
    m_loaderStageAdvCommon = NULL;
}

void stLoaderManager::create() {
    if (g_stLoaderManager == NULL) {
        g_stLoaderManager = new (Heaps::System) stLoaderManager;
    }
}

// The markers of the coroutine of sqSetupSyncDo.
ST_OPERATOR_TAG(0x106);
ST_OPERATOR_TAG(0x10C);
ST_OPERATOR_TAG(0x129);

// TODO: clean up - placeholder names of the function that destroys the manager of the stage builder HUD (main) and of the
// one that creates the managers.
extern "C" void fn_800FC290();
extern "C" void fn_8010F39C();
extern "C" void fn_27_23A92C(char* self, u32 flags, const u32* request);

// Locks the loaders of these kinds; false when there are none.
inline bool stLoaderManager::lockLoaders(u32 kinds) {
    bool isLocked = false;
    int i;
    u32 kind;
    for (i = 0, kind = 1; i < 21; i++, kind <<= 1) {
        if ((kinds & kind) && m_loaders[sLoaderKinds[i].m_index]) {
            m_loaders[sLoaderKinds[i].m_index]->setLockRequested();
            isLocked = true;
        }
    }
    return isLocked;
}

// True while a loader of these kinds is not finished.
inline bool stLoaderManager::isRemoving(u32 kinds) {
    bool isBusy = false;
    int i;
    u32 kind;
    for (i = 0, kind = 1; i < 21; i++, kind <<= 1) {
        if ((kinds & kind) && m_loaders[sLoaderKinds[i].m_index] && !m_loaders[sLoaderKinds[i].m_index]->isFinish()) {
            isBusy = true;
        }
    }
    return isBusy;
}

// Removes the loaders of these kinds.
inline void stLoaderManager::removeLoaders(u32 kinds) {
    int i;
    u32 kind;
    for (i = 0, kind = 1; i < 21; i++, kind <<= 1) {
        if (kinds & kind) {
            int index = sLoaderKinds[i].m_index;
            if (m_loaders[index]) {
                m_loaders[index]->exit();
                m_loaders[index] = NULL;
            }
            unk3C &= ~kind;
        }
    }
}

// The managers these kinds need.
static inline u32 getManagers(u32 kinds) {
    u32 managers = 0;
    int i;
    u32 kind;
    for (i = 0, kind = 1; i < 21; i++, kind <<= 1) {
        if (kinds & kind) {
            managers |= sLoaderKinds[i].m_managers;
        }
    }
    return managers;
}

// Destroys these managers.
inline void stLoaderManager::destroyManagers(u32 managers) {
    if (managers & 4) {
        IfAdvMngr::destroy();
        unk38 &= ~4;
    }
    if (managers & 2) {
        fn_800FC290();
        unk38 &= ~2;
    }
    if (managers & 0x40) {
        fn_8010F39C();
        unk38 &= ~0x40;
    }
    if (managers & 1) {
        IfMngr::destroy();
        unk38 &= ~1;
    }
}

// Creates the loaders of these kinds.
inline void stLoaderManager::createLoaders(u32 kinds, const u32* request) {
    int i;
    u32 kind;
    for (i = 0, kind = 1; i < 21; i++, kind <<= 1) {
        if (kinds & kind) {
            stLoader* loader = createLoader(i, request);
            if (loader) {
                m_loaders[sLoaderKinds[i].m_index] = loader;
                unk3C |= kind;
            }
        }
    }
}

static stLoaderSandBagMarker sMarkerA(0xFF, 0);
static stLoaderSandBagMarker sMarkerB(0xFF, 1);

stLoaderManager* g_stLoaderManager;

// The kinds of loaders the current request removes. HYPOTHESIS: name.
static u32 sRemovedKinds;

void stLoaderManager::sqSetupRequest(const u32* request) {
    *m_request = *request;
    m_isSetupDone = false;
    m_isRequested = true;
}

bool stLoaderManager::sqSetupSync(bool wait) {
    bool isDone;
    while (!(isDone = sqSetupSyncDo()) && wait) {
        gfTaskScheduler::getInstance()->updateStatus();
    }
    return isDone;
}

// Brings the loaders in line with the requested set: locks the loaders that are not wanted any more, waits until they are
// finished, removes them and the managers only they needed, then creates the missing managers and loaders. True when there
// is nothing left to do. The function is a coroutine: each resume point is a "case" in the middle of it.
bool stLoaderManager::sqSetupSyncDo() {
    switch (m_sequence.m_line) {
    case 0:
        ST_OPERATOR_SAVE(m_sequence, 0x106);
        // FALL-THROUGH
    case 0x106:
        while (true) {
            while (!m_isRequested) {
                m_isSetupDone = true;
                ST_OPERATOR_SAVE(m_sequence, 0x10C);
                goto end;
    case 0x10C:;
            }
            m_isSetupDone = false;
            m_isRequested = false;
            *unk40 = *m_request;
            sRemovedKinds = unk3C & (unk3C ^ *unk40);
            if (lockLoaders(sRemovedKinds)) {
                while (isRemoving(sRemovedKinds)) {
                    ST_OPERATOR_SAVE(m_sequence, 0x129);
                    goto end;
    case 0x129:;
                }
            }
            u32 request = *unk40;
            u32 changed = request ^ unk3C;
            removeLoaders(unk3C & changed);
            u32 managers = getManagers(*unk40) | 0x38;
            u32 changedManagers = managers ^ unk38;
            destroyManagers(unk38 & changedManagers);
            fn_27_23A92C(reinterpret_cast<char*>(this), managers & changedManagers, unk40);
            createLoaders(request & changed, unk40);
        }
    }
end:
    return m_isSetupDone;
}

// TODO: clean up, give variables real names
namespace jj_23A92C {
struct Pair { int a; int b; };

extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long size, int heap);
void* __ct__9clManagerFv(void* p);
void init__9clManagerFPi(void* a, void* b);
void fn_27_3AD0(int a, int b, int c, int d);
void create__13gfAreaManagerFQ25Heaps8HeapType(int a);
void __ct__18grCollisionManagerFv(void* p);
void create__6IfMngrFv();
void create__12IfWifiprMngrFv();
void fn_8010F310();
void create__9IfAdvMngrFii(int a, int b);
void create__9itManagerFv();
void create__9ftManagerFv();
extern void* lbl_27_bss_8;
extern Pair lbl_27_rodata_3970;
}

extern "C" void fn_27_23A92C(char* self, u32 flags, const u32* request) {
    if (flags & 0x20) {
        Pair data = lbl_27_rodata_3970;
        if (lbl_27_bss_8 == 0) {
            void* p = __nw__FUlQ25Heaps8HeapType(0x28, 2);
            if (p != 0) {
                p = __ct__9clManagerFv(p);
            }
            lbl_27_bss_8 = p;
        }
        init__9clManagerFPi(lbl_27_bss_8, &data);
        fn_27_3AD0(200, 10, 1, 0);
        create__13gfAreaManagerFQ25Heaps8HeapType(1);
        void* q = __nw__FUlQ25Heaps8HeapType(0x4F8, 2);
        if (q != 0) {
            __ct__18grCollisionManagerFv(q);
        }
        *(u32*)(self + 0x38) |= 0x20;
    }
    if (flags & 1) {
        create__6IfMngrFv();
        *(u32*)(self + 0x38) |= 1;
    }
    if (flags & 2) {
        create__12IfWifiprMngrFv();
        *(u32*)(self + 0x38) |= 2;
    }
    if (flags & 0x40) {
        fn_8010F310();
        *(u32*)(self + 0x38) |= 0x40;
    }
    if (flags & 4) {
        create__9IfAdvMngrFii(1, 1);
        *(u32*)(self + 0x38) |= 4;
    }
    if (flags & 8) {
        create__9itManagerFv();
        *(u32*)(self + 0x38) |= 8;
    }
    if (flags & 0x10) {
        create__9ftManagerFv();
        *(u32*)(self + 0x38) |= 0x10;
    }
}
}

