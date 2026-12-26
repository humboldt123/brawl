#define SC_MELEE_FULL
#define FT_MANAGER_LOADER_ARGS
#define MU_MENU_EXCHANGE_GM_CHARACTER_KIND
#include <ec/ec_mgr.h>
#include <ft/ft_manager.h>
#include <ft/ft_system.h>
#include <gf/gf_archive.h>
#include <gf/gf_boot_task.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_module.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <it/it_manager.h>
#include <memory.h>
#include <ms/ms_resfont.h>
#include <mu/menu.h>
#include <mu/mu_msg_font_mngr.h>
#include <mu/mu_resource_loader.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <sc/sc_melee_local.h>
#include <sc/sc_memory_change.h>
#include <snd/snd_system.h>
#include <st/loader/st_loader_info.h>
#include <st/loader/st_loader_player.h>
#include <st/loader/st_loader_stage.h>
#include <st/st_decentralization_nand_loader.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <revolution/os.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>

// Functions of the main module without a name in the map: make and remove the heaps of a table, read a file into an
// archive (gfArchive::readFileRequest), hand an effect pack to the effect manager and tell the online play whether the
// fighters are loaded.
extern "C" void fn_800244C4(const void* heapInfos);
extern "C" void fn_80024790(const void* heapInfos);
extern "C" void fn_800151FC(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset, int size, u32 id);
extern "C" void fn_8005EA4C(ecMgr* mgr, int resourceId, void* data, u32 size, int unk1, int unk2);
extern "C" void fn_800DA0B4(u8 status);

// The heap tables of the memory layouts (sora, gf_heap_layout).
extern const char lbl_80421AD8[];
extern const char lbl_80421CB8[];
extern const char lbl_80421DB0[];
extern const char lbl_80421E60[];
extern const char lbl_80421E80[];
extern const char lbl_80421F20[];
extern const char lbl_80421FF0[];
extern const char lbl_804220A0[];
extern const char lbl_804220C0[];
extern const char lbl_804220E0[];
extern const char lbl_804221A0[];
extern const char lbl_804221E8[];
extern const char lbl_80422238[];
extern const char lbl_80422288[];
extern const char lbl_804222D8[];
extern const char lbl_80422378[];
extern const char lbl_804223B8[];
extern const char lbl_80422498[];

extern gfBootItemArchive* lbl_8059FFB8;

// sora_melee: a helper of stLoaderPlayer without a name yet.
// TODO: clean up - name it.
extern "C" bool fn_27_23EB6C(stLoaderPlayer* loader);
extern "C" bool fn_1_385C(bool wait);
extern "C" u32 fn_1_3C68(scResourceLoader* loader, int heap, const char* path, gfArchive* archive, int size);

// A static pair of the module that its initializer function fills in (the same shape as the one of scCharacterRoll).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scMemoryChangeEntry {
    int m_id;
    int m_shown;
    scMemoryChangeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scMemoryChangeEntry s_entryHidden(0xFF, 0);
static scMemoryChangeEntry s_entryShown(0xFF, 1);

// HYPOTHESIS: the loader and the archive of the menu pack that the scene module keeps, and the loader of the common packs.
scResourceLoader* lbl_1_bss_18;
gfArchive* lbl_1_bss_1C;
stDecentralizationNandLoader* lbl_1_bss_20;

scMemoryChange* scMemoryChange::create() {
    return new (Heaps::GlobalMode) scMemoryChange();
}

scMemoryChange::scMemoryChange() : gfScene("scMemoryChange") {
    m_unk18 = 0;
    m_prevLayout = 2;
    m_layout = 2;
    m_isLayout8 = 0;
    m_isLayout10 = 0;
    m_isAdvStageLoaded = 0;
    m_isEnemyLoaded = 0;
    m_isLayout6 = 0;
    m_flag13_2 = 0;
    m_isLayout13 = 0;
    m_isFont15 = 0;
    m_isFont16 = 0;
    m_isLayout14 = 0;
    m_isLayout15 = 0;
    m_isLayout16 = 0;
    m_flag14_3 = 0;
    m_isZakoSlots = 0;
    m_isLayout17 = 0;
    m_font15 = 0;
    m_font16 = 0;
    m_unk12 = 0;
    lbl_1_bss_18 = NULL;
    lbl_1_bss_1C = NULL;
    m_nandLoader = NULL;
    lbl_1_bss_18 = new (Heaps::GlobalMode) scResourceLoader();
    lbl_1_bss_1C = new (Heaps::GlobalMode) gfArchive();
    m_nandLoader = new (Heaps::GlobalMode) stDecentralizationNandLoader();
    m_handle1 = scMeleeHandle();
    for (int i = 0; i < 4; i++) {
        m_slots[i] = -1;
    }
}

void scMemoryChange::start() {
    stLoaderManager::create();
    m_handle0 = scMeleeHandle();
    m_unk12 = 0;
}

// Runs the change of the memory layout step by step: waits for the fighters, removes what the new layout has no heaps
// for, makes the new heaps and loads the modules and the loaders again.
// HYPOTHESIS: the original is a coroutine whose steps are source line numbers (they are kept).
s32 scMemoryChange::process() {
    u32 request[1];
    request[0] = *g_stLoaderManager->unk40;
    switch (m_handle0.m_val) {
    case 0:
        m_handle0 = scMeleeHandle(1, 0xF8);
    case 0xF8:
        m_layout = gfSceneManager::getInstance()->m_memoryLayout;
        m_flag14_3 = 0;
        if (m_layout != 2) {
            lbl_1_bss_1C->release();
            lbl_1_bss_18->freeResource();
        }
        if (m_layout == 8) {
            m_layout = 0;
            m_isLayout8 = 1;
        } else {
            if (m_isLayout8) {
                if (g_stLoaderManager != NULL) {
                    for (int i = 0; i < 7; i++) {
                        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
                            g_stLoaderManager->m_loaderPlayers[i]->_0x54[1] = 0;
                        }
                    }
                }
            }
            m_isLayout8 = 0;
        }
        if (m_layout == 10) {
            m_layout = 0;
            m_isLayout10 = 1;
        } else {
            m_isLayout10 = 0;
        }
        if (m_layout == 6) {
            m_layout = 1;
            m_isLayout6 = 1;
        } else {
            m_isLayout6 = 0;
        }
        if (m_layout == 17) {
            m_layout = 13;
            m_isLayout17 = 1;
        } else {
            m_isLayout17 = 0;
        }
        if (m_layout == 13) {
            m_layout = 3;
            m_isLayout13 = 1;
        } else {
            m_isLayout13 = 0;
        }
        if (m_layout == 14) {
            m_layout = 3;
            m_isLayout14 = 1;
        } else {
            m_isLayout14 = 0;
        }
        if (m_layout == 15) {
            m_layout = 2;
            m_isLayout15 = 1;
        } else if (m_isLayout15 == 1) {
            m_flag14_3 = 1;
            m_isLayout15 = 0;
        }
        if (m_layout == 16) {
            m_layout = 2;
            m_isLayout16 = 1;
        } else if (m_isLayout16 == 1) {
            m_flag14_3 = 1;
            m_isLayout16 = 0;
        }
        if (m_layout == 2) {
            if (g_ftManager != NULL) {
                g_ftManager->removeResourceAll();
                while (!g_ftManager->isResourceRemoveSync()) {
                    m_handle0 = scMeleeHandle(1, 0x150);
                    goto wait;
                case 0x150:;
                }
            }
        }
        for (m_unk12 = 0; m_unk12 < 7; m_unk12++) {
            if (g_stLoaderManager->m_loaderPlayers[m_unk12] != NULL && !g_stLoaderManager->m_loaderPlayers[m_unk12]->isEmpty()) {
                while (g_stLoaderManager->m_loaderPlayers[m_unk12]->isLoading() == true) {
                    m_handle0 = scMeleeHandle(1, 0x15B);
                    goto wait;
                case 0x15B:;
                }
            }
        }
        if (m_isZakoSlots == 1 && m_layout != 9) {
            for (int i = 0; i < 4; i++) {
                if (m_slots[i] != -1) {
                    g_ftManager->removeSlot(m_slots[i]);
                    m_slots[i] = -1;
                }
            }
            m_isZakoSlots = 0;
        }
        request[0] &= ~0x100;
        request[0] &= ~0x1000;
        request[0] &= ~0x100000;
        request[0] &= ~0x80;
        request[0] &= ~0x200;
        if ((m_layout == 1 || m_layout == 4 || m_layout == 5) && (m_prevLayout == 3 || m_prevLayout == 0 || m_prevLayout == 9)) {
            request[0] &= ~0xF;
            request[0] &= ~0x280;
        }
        if ((m_layout == 3 || m_layout == 0 || m_layout == 9) && (m_prevLayout == 1 || m_prevLayout == 4 || m_prevLayout == 5)) {
            request[0] &= ~0xF;
            request[0] &= ~0x280;
        }
        switch (m_layout) {
        case 12:
            request[0] &= ~0x800;
            request[0] &= ~0x20000;
            muMenu::freeMenuSound();
        case 2:
            request[0] &= ~0xDE000;
            request[0] &= ~0x280;
            request[0] &= ~0x7F;
            request[0] &= ~0x20000;
            break;
        case 3:
            request[0] &= ~0x200;
        case 0:
        case 9:
            request[0] &= ~0xDE000;
            if (m_isLayout8) {
                request[0] &= ~0x800;
            } else {
                request[0] &= ~0x20000;
            }
            muMenu::freeMenuSound();
            break;
        case 11:
            request[0] &= ~0xDE000;
            if (m_isLayout8) {
                request[0] &= ~0x800;
            } else {
                request[0] &= ~0x20000;
            }
            request[0] &= ~0x800;
            muMenu::freeMenuSound();
            break;
        case 1:
        case 5:
        case 7:
            request[0] &= ~0x4000;
            request[0] &= ~0x10000;
            request[0] &= ~0xA80;
            request[0] &= ~0x20280;
            request[0] &= ~0x7C;
            request[0] &= ~0x400;
            if (m_isLayout6) {
                request[0] &= ~0x40000;
                request[0] |= 0x800;
            }
            if (m_layout != 5) {
                muMenu::freeMenuSound();
            }
            break;
        case 4:
            request[0] &= ~0x4000;
            request[0] &= ~0x10000;
            request[0] &= ~0xA80;
            request[0] &= ~0x20280;
            request[0] &= ~0x78;
            request[0] &= ~0x400;
            muMenu::freeMenuSound();
            break;
        }
        g_stLoaderManager->sqSetupRequest(request);
        while (!g_stLoaderManager->sqSetupSync(false)) {
            m_handle0 = scMeleeHandle(1, 0x1C9);
            goto wait;
        case 0x1C9:;
        }
        if ((m_layout != 0 && m_layout != 9 && m_layout != 3) || m_isLayout13 == 1) {
            if (g_ftManager != NULL) {
                g_ftManager->removeTechniqResourceAll();
                while (!g_ftManager->isResourceRemoveSync()) {
                    m_handle0 = scMeleeHandle(1, 0x1D2);
                    goto wait;
                case 0x1D2:;
                }
            }
        }
        if (m_layout != 1 && m_layout != 7 && m_layout != 4 && m_layout != 5 && m_isAdvStageLoaded == 1) {
            g_gfModuleManager->destroy("sora_adv_stage.rel");
            m_isAdvStageLoaded = 0;
        }
        if (m_layout != 1 && m_layout != 7 && m_layout != 5 && m_isEnemyLoaded == 1) {
            g_gfModuleManager->destroy("sora_enemy.rel");
            m_isEnemyLoaded = 0;
        }
        switch (m_layout) {
    case 11:
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
        }
        if (m_prevLayout == 4) {
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
        }
        fn_800244C4(lbl_804220C0);
        if (!m_isFont16) {
            g_MuMsgFontMngr.m_locked = false;
            m_font16 = g_MuMsgFontMngr.loadFont(4, 0x31, 0);
            g_MuMsgFontMngr.m_locked = true;
            m_isFont16 = 1;
        }
        fn_800244C4(lbl_804223B8);
        break;
    case 2:
    case 12:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
        }
        if (m_prevLayout == 4) {
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 7) {
            fn_80024790(lbl_80421FF0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        fn_800244C4(lbl_804220C0);
        if (!m_isFont16) {
            g_MuMsgFontMngr.m_locked = false;
            m_font16 = g_MuMsgFontMngr.loadFont(4, 0x31, 0);
            g_MuMsgFontMngr.m_locked = true;
            m_isFont16 = 1;
        }
        if (m_layout == 12) {
            fn_80024790(lbl_804221E8);
            fn_800244C4(lbl_80422498);
            break;
        }
        if (m_isLayout15 == 1) {
            fn_80024790(lbl_804221E8);
            fn_800244C4(lbl_80422238);
            break;
        }
        if (m_isLayout16 == 1) {
            fn_80024790(lbl_804221E8);
            fn_800244C4(lbl_80422288);
            break;
        }
        if (m_flag14_3 == 1) {
            fn_80024790(lbl_804221E8);
        }
        fn_800244C4(lbl_804221E8);
        break;
    case 5:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
        }
        if (m_prevLayout == 4) {
            g_ftManager->set2PGamesHeapLayout();
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
        }
        if (m_prevLayout == 7) {
            fn_80024790(lbl_80421FF0);
        }
        fn_800244C4(lbl_80421DB0);
        fn_800244C4(lbl_80421E60);
        fn_800244C4(lbl_804220C0);
        if (!m_isFont16) {
            g_MuMsgFontMngr.m_locked = false;
            m_font16 = g_MuMsgFontMngr.loadFont(4, 0x31, 0);
            g_MuMsgFontMngr.m_locked = true;
            m_isFont16 = 1;
        }
        fn_800244C4(lbl_804221A0);
        break;
    case 4:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
            fn_80024790(lbl_80421E60);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
        }
        if (m_prevLayout == 7) {
            fn_80024790(lbl_80421FF0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
        }
        fn_800244C4(lbl_80421DB0);
        fn_800244C4(lbl_80421E80);
        fn_800244C4(lbl_804220E0);
        break;
    case 1:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 4) {
            g_ftManager->set2PGamesHeapLayout();
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 7) {
            fn_80024790(lbl_80421FF0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        fn_800244C4(lbl_80421DB0);
        fn_800244C4(lbl_80421E60);
        fn_800244C4(lbl_80421F20);
        break;
    case 7:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
            fn_80024790(lbl_80421AD8);
        }
        if (m_prevLayout == 4) {
            g_ftManager->set2PGamesHeapLayout();
            fn_80024790(lbl_804220E0);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
        }
        fn_800244C4(lbl_80421DB0);
        fn_800244C4(lbl_80421E60);
        fn_800244C4(lbl_804220C0);
        if (!m_isFont16) {
            g_MuMsgFontMngr.m_locked = false;
            m_font16 = g_MuMsgFontMngr.loadFont(4, 0x31, 0);
            g_MuMsgFontMngr.m_locked = true;
            m_isFont16 = 1;
        }
        fn_800244C4(lbl_80421FF0);
        break;
    case 0:
    case 9:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 4) {
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
            fn_80024790(lbl_80421E60);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
            if (m_isFont15 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font15);
                g_MuMsgFontMngr.m_locked = true;
                m_font15 = 0;
                m_isFont15 = 0;
            }
            fn_80024790(lbl_804220A0);
        }
        fn_800244C4(lbl_80421AD8);
        fn_800244C4(lbl_80421CB8);
        break;
    case 3:
        if (m_prevLayout == 11) {
            fn_80024790(lbl_804223B8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 12) {
            fn_80024790(lbl_80422498);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 2) {
            fn_80024790(lbl_804221E8);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
        }
        if (m_prevLayout == 4) {
            fn_80024790(lbl_804220E0);
            fn_80024790(lbl_80421E80);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 1) {
            fn_80024790(lbl_80421F20);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 5) {
            fn_80024790(lbl_804221A0);
            if (m_isFont16 == 1) {
                g_MuMsgFontMngr.m_locked = false;
                g_MuMsgFontMngr.unloadFont(m_font16);
                g_MuMsgFontMngr.m_locked = true;
                m_font16 = 0;
                m_isFont16 = 0;
            }
            fn_80024790(lbl_804220C0);
            fn_80024790(lbl_80421E60);
            fn_80024790(lbl_80421DB0);
        }
        if (m_prevLayout == 3) {
            fn_80024790(lbl_80422378);
            fn_80024790(lbl_804222D8);
        }
        if (m_prevLayout == 0 || m_prevLayout == 9) {
            fn_80024790(lbl_80421CB8);
        }
        fn_800244C4(lbl_80421AD8);
        bool watch = m_isLayout17;
        fn_800244C4(lbl_804220A0);
        if (!m_isFont15) {
            g_MuMsgFontMngr.m_locked = false;
            m_font15 = g_MuMsgFontMngr.loadFont(1, 0x2F, watch);
            g_MuMsgFontMngr.m_locked = true;
            m_isFont15 = 1;
        }
        if (m_isLayout13) {
            fn_800244C4(lbl_80422378);
            break;
        }
        fn_800244C4(lbl_804222D8);
        break;
        }
        while (!FontData::isNormalFontLoadedEx()) {
            m_handle0 = scMeleeHandle(1, 0x35F);
            goto wait;
        case 0x35F:;
        }
        while (!FontData::isNormal2FontLoadedEx()) {
            m_handle0 = scMeleeHandle(1, 0x360);
            goto wait;
        case 0x360:;
        }
        switch (m_layout) {
        case 12:
            request[0] |= 0x280;
            break;
        case 2:
            request[0] |= 0x800;
            break;
        case 0:
        case 3:
            if (m_isLayout8) {
                request[0] |= 0x20280;
            } else {
                request[0] |= 0xA80;
            }
            if (m_isLayout14 == 1) {
                request[0] &= ~0x800;
                request[0] &= ~0x20000;
            }
            request[0] |= 0x40F;
            if (m_isLayout10) {
                request[0] |= 0x1000;
            }
            if (m_layout == 3) {
                request[0] &= ~0x200;
            }
            if (m_isLayout13) {
                request[0] &= ~0x80;
            }
            break;
        case 11:
            if (m_isLayout8) {
                request[0] |= 0x20280;
            } else {
                request[0] |= 0xA80;
            }
            request[0] |= 0x40F;
            request[0] &= ~0x800;
            request[0] |= 0x100000;
            break;
        case 4:
            request[0] |= 0xDE000;
            request[0] |= 0xF;
            break;
        case 1:
        case 5:
        case 7:
            request[0] |= 0xDE000;
            request[0] |= 0x3;
            if (m_isLayout6) {
                request[0] &= ~0x40000;
                request[0] |= 0x800;
            }
            break;
        case 9:
            if (m_isLayout8) {
                request[0] |= 0x20280;
            } else {
                request[0] |= 0xA80;
            }
            request[0] |= 0x47F;
            break;
        }
        if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind == 0x13 || g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind == 0x19) {
            request[0] |= 0x100;
        }
        g_stLoaderManager->sqSetupRequest(request);
        while (!g_stLoaderManager->sqSetupSync(false)) {
            m_handle0 = scMeleeHandle(1, 0x3B3);
            goto wait;
        case 0x3B3:;
        }
        if (m_layout == 3) {
            stLoaderStage* stage = static_cast<stLoaderStage*>(g_stLoaderManager->m_loaderStage);
            if (stage != NULL) {
                stage->unk99 = 1;
            }
        } else {
            stLoaderStage* stage = static_cast<stLoaderStage*>(g_stLoaderManager->m_loaderStage);
            if (stage != NULL) {
                stage->unk99 = 0;
            }
        }
        if ((m_layout == 1 || m_layout == 4 || m_layout == 5) && !m_isAdvStageLoaded) {
            if (g_HeapInfos[Heaps::MenuResource].m_name != NULL) {
                g_gfModuleManager->setTempolaryLoadHeap(Heaps::MenuResource);
            }
            if (g_HeapInfos[Heaps::StageResource].m_name != NULL) {
                g_gfModuleManager->setTempolaryLoadHeap(Heaps::StageResource);
            }
            gfModuleManager::LoadRequestResult result;
            gfModuleManager::loadModuleRequest(&result, g_gfModuleManager, "sora_adv_stage.rel", Heaps::OverlayStage, true, false);
            while (!g_gfModuleManager->isLoaded("sora_adv_stage.rel")) {
                m_handle0 = scMeleeHandle(1, 0x3C6);
                goto wait;
            case 0x3C6:;
            }
            m_isAdvStageLoaded = 1;
        }
        if ((m_layout == 1 || m_layout == 5) && !m_isEnemyLoaded) {
            if (g_HeapInfos[Heaps::MenuResource].m_name != NULL) {
                g_gfModuleManager->setTempolaryLoadHeap(Heaps::MenuResource);
            }
            if (g_HeapInfos[Heaps::StageResource].m_name != NULL) {
                g_gfModuleManager->setTempolaryLoadHeap(Heaps::StageResource);
            }
            if (g_HeapInfos[Heaps::StageResource].m_name != NULL) {
                g_gfModuleManager->setTempolaryLoadHeap(Heaps::StageResource);
            }
            gfModuleManager::LoadRequestResult result;
            gfModuleManager::loadModuleRequest(&result, g_gfModuleManager, "sora_enemy.rel", Heaps::OverlayEnemy, true, false);
            while (!g_gfModuleManager->isLoaded("sora_enemy.rel")) {
                m_handle0 = scMeleeHandle(1, 0x3E2);
                goto wait;
            case 0x3E2:;
            }
            m_isEnemyLoaded = 1;
        }
        if (m_layout == 9 && !m_isZakoSlots) {
            m_handle1 = scMeleeHandle();
            for (int i = 0; i < 4; i++) {
                m_slots[i] = -1;
            }
            while (addSlotZakoFighter()) {
                m_handle0 = scMeleeHandle(1, 0x3EF);
                goto wait;
            case 0x3EF:;
            }
            m_isZakoSlots = 1;
        }
        m_prevLayout = m_layout;
        if (g_stLoaderManager->m_loaderStage != NULL) {
            static_cast<stLoaderStage*>(g_stLoaderManager->m_loaderStage)->m_commonLoader =
                static_cast<stLoaderStage*>(g_stLoaderManager->m_loaderStageAdvCommon);
        }
        if (g_stLoaderManager->m_loaderInfo != NULL) {
            static_cast<stLoaderInfo*>(g_stLoaderManager->m_loaderInfo)->m_commonLoader =
                static_cast<stLoader*>(g_stLoaderManager->m_loaderStageAdvCommon);
        }
        for (int i = 0; i < 7; i++) {
            if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
                g_stLoaderManager->m_loaderPlayers[i]->requestOnce();
            }
            if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
                g_stLoaderManager->m_loaderPlayers[i]->checkPokemonTrainer();
            }
            if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
                g_stLoaderManager->m_loaderPlayers[i]->m_5d_5 = false;
            }
            if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
                g_stLoaderManager->m_loaderPlayers[i]->m_5d_4 = m_layout == 9;
            }
        }
        if (g_stLoaderManager->m_loaderStage != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderStage)->requestOnce();
        }
        if (g_stLoaderManager->m_loaderStageSe != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderStageSe)->requestOnce();
        }
        if (g_stLoaderManager->m_loaderPokemonSe != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderPokemonSe)->requestOnce();
        }
        if (g_stLoaderManager->m_loaderInfo != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderInfo)->requestOnce();
        }
        if (g_stLoaderManager->m_loaderSandbag != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderSandbag)->requestOnce();
        }
        if (g_stLoaderManager->m_loaderStageAdvCommon != NULL) {
            static_cast<stLoader*>(g_stLoaderManager->m_loaderStageAdvCommon)->requestOnce();
        }
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 0;
        manager->processStep = 2;
        m_handle0 = scMeleeHandle(2, 0x40F);
    }
wait:
    return 0;
}

// The loader that has the fighter already (the wanted one first, then any with the same color, then any with the same
// character), -1 when there is none.
int scMemoryChange::findCharacter(int index, u32 kind, u32 color) {
    if (g_stLoaderManager->m_loaderPlayers[index]->m_slotId == -1) {
        return -1;
    }
    if (kind == g_stLoaderManager->m_loaderPlayers[index]->m_characterKind && color == g_stLoaderManager->m_loaderPlayers[index]->m_colorFileNo &&
        index == g_stLoaderManager->m_loaderPlayers[index]->m_slotId) {
        OSReport("Hit All same\n");
        return index;
    }
    for (int i = 0; i < 4; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i]->m_slotId != -1 && kind == g_stLoaderManager->m_loaderPlayers[i]->m_characterKind &&
            color == g_stLoaderManager->m_loaderPlayers[i]->m_colorFileNo) {
            OSReport("Hit color & cKind\n");
            return i;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i]->m_slotId != -1 && kind == g_stLoaderManager->m_loaderPlayers[i]->m_characterKind) {
            OSReport("Hit cKind\n");
            return i;
        }
    }
    return -1;
}

// Swaps the loaders until each of the first four has the fighter of its player.
void scMemoryChange::resolveNetworkCharacter() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            g_stLoaderManager->m_loaderPlayers[i]->m_5d_3 = false;
        }
    }
    gmPlayerInitData* players = melee->m_playersInitData;
    for (int i = 0; i < 4; i++) {
        OSReport("index %d cKind %d color %d\n", i, players[i].m_characterKind, static_cast<u8>(players[i].m_colorFileNo));
        int found = findCharacter(i, players[i].m_characterKind, static_cast<u8>(players[i].m_colorFileNo));
        if (found != -1) {
            u8 kind = g_stLoaderManager->m_loaderPlayers[i]->m_characterKind;
            u8 color = g_stLoaderManager->m_loaderPlayers[i]->m_colorFileNo;
            int slotId = g_stLoaderManager->m_loaderPlayers[i]->m_slotId;
            u8 unk56 = g_stLoaderManager->m_loaderPlayers[i]->m_56;
            g_stLoaderManager->m_loaderPlayers[i]->m_characterKind = g_stLoaderManager->m_loaderPlayers[found]->m_characterKind;
            g_stLoaderManager->m_loaderPlayers[i]->m_colorFileNo = g_stLoaderManager->m_loaderPlayers[found]->m_colorFileNo;
            g_stLoaderManager->m_loaderPlayers[i]->m_slotId = g_stLoaderManager->m_loaderPlayers[found]->m_slotId;
            g_stLoaderManager->m_loaderPlayers[i]->m_56 = g_stLoaderManager->m_loaderPlayers[found]->m_56;
            g_stLoaderManager->m_loaderPlayers[found]->m_characterKind = kind;
            g_stLoaderManager->m_loaderPlayers[found]->m_colorFileNo = color;
            g_stLoaderManager->m_loaderPlayers[found]->m_slotId = slotId;
            g_stLoaderManager->m_loaderPlayers[found]->m_56 = unk56;
        }
    }
}

// The color of each team in the fighter colors (red, blue, green).
static const u8 sTeamColors[] = { 0, 1, 3 };

// Starts to load the fighters that the online players picked.
void scMemoryChange::requestPreloadNetworkCharacter() {
    if (g_muWifiInterfaceTask == NULL) {
        return;
    }
    u8 num = 0;
    u8 kinds[4];
    u8 colors[4];
    for (int i = 0; i < 4; i++) {
        colors[i] = 0;
        kinds[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        int kind;
        u8 color = 0;
        bool connected = false;
        bool isOwn = g_muWifiInterfaceTask->getWifiPlayerInfo(i, &kind, &color, &connected);
        if (connected && kind != 0x3E && isOwn != true) {
            if (g_muWifiInterfaceTask->unk6CData == 7) {
                int team = g_muWifiInterfaceTask->getAssignedTeamColor(i);
                if (team >= 3) {
                    team = 0;
                }
                if (team < 0) {
                    team = 0;
                }
                u8 teamColor = (0, sTeamColors[team]); // MATCH-ONLY: comma expression
                int selchkind = muMenu::exchangeGmCharacterKind2MuSelchkind(kind);
                int colorNo;
                if (selchkind == 0x28) {
                    colorNo = 0;
                } else {
                    colorNo = muMenu::getCharColorNo(selchkind, teamColor);
                    colorNo = colorNo < 0 ? 0 : colorNo;
                }
                colors[num] = color = colorNo;
            } else {
                colors[num] = color;
            }
            kinds[num++] = kind;
        }
    }
    u8 slots[4];
    u8 numSlots = 0;
    for (int i = 0; i < 4; i++) {
        if (!g_stLoaderManager->m_loaderPlayers[i]->m_5d_2) {
            slots[numSlots++] = i;
        }
    }
    int i;
    int count = numSlots;
    if (numSlots > num) {
        count = num;
    }
    for (i = 0; i < count; i++) {
        u8 color = (0, colors[i]); // MATCH-ONLY: comma expression
        int selchkind = muMenu::exchangeGmCharacterKind2MuSelchkind(kinds[i]);
        u8 fileNo = selchkind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchkind, color);
        requestPreloadCharacter(slots[i], kinds[i], fileNo);
    }
    fn_800DA0B4(fn_1_385C(true));
}

// MATCH-ONLY: the original keeps the call to this function in requestPreloadNetworkCharacter.
#pragma auto_inline off
void scMemoryChange::requestPreloadCharacter(int index, u32 kind, u32 color) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (kind != melee->m_playersInitData[index].m_characterKind || color != (u8)melee->m_playersInitData[index].m_colorFileNo) {
        melee->m_playersInitData[index].m_state = 0;
        melee->m_playersInitData[index].m_characterKind = kind;
        melee->m_playersInitData[index].m_colorFileNo = color;
        melee->m_playersInitData[index]._0x1D[0] &= ~0x18;
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->requestOnce();
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->m_mode = stLoaderPlayer::Mode_Entry;
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            fn_27_23BB10(g_stLoaderManager->m_loaderPlayers[index]);
        }
    }
}
#pragma auto_inline reset

extern "C" bool fn_1_385C(bool wait) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            if (!g_stLoaderManager->m_loaderPlayers[i]->isEmpty()) {
                if (!wait) {
                    if (!g_stLoaderManager->m_loaderPlayers[i]->isLoad()) {
                        return false;
                    }
                } else {
                    if (!fn_27_23EB6C(g_stLoaderManager->m_loaderPlayers[i])) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

// Makes four empty fighter slots for the enemies that fight as fighters.
bool scMemoryChange::addSlotZakoFighter() {
    switch (m_handle1.m_val) {
    case 0:
        m_handle1 = scMeleeHandle(1, 0x50A);
    case 0x50A:
        for (m_slotIndex = 0; m_slotIndex < 4; m_slotIndex++) {
            m_slots[m_slotIndex] = g_ftManager->addSlot(m_slotIndex + 0x2E, 0, 0, m_slotIndex + 3);
            while (!g_ftManager->isReadyRemoveSlot(m_slots[m_slotIndex])) {
                m_handle1 = scMeleeHandle(1, 0x513);
                goto wait;
            case 0x513:;
            }
            g_ftManager->addBootResource(m_slots[m_slotIndex], 0);
            while (!g_ftManager->isReadyRemoveSlot(m_slots[m_slotIndex])) {
                m_handle1 = scMeleeHandle(1, 0x518);
                goto wait;
            case 0x518:;
            }
        }
        m_handle1 = scMeleeHandle(2, 0x51D);
    }
wait:
    return m_slotIndex < 4;
}

// Starts to read the pack of the main menu into the kept archive.
extern "C" void fn_1_3AC0() {
    fn_1_3C68(lbl_1_bss_18, Heaps::InfoExtraResource, "menu2/mu_menumain.pac", lbl_1_bss_1C, 0);
}

// Tells whether the kept loader has read the menu main pack.
extern "C" bool fn_1_3BAC() {
    scResourceLoader* loader = lbl_1_bss_18;
    if (!loader->m_flagC) {
        return false;
    }
    if (loader->m_flagA == 1) {
        return true;
    }
    if (!loader->m_handle.isReady()) {
        return false;
    }
    loader->m_unk0C = CXGetUncompressedSize((void*)loader->m_unk04);
    CXUncompressLZ((void*)loader->m_unk04, (void*)loader->m_unk10);
    DCFlushRange((void*)loader->m_unk10, loader->m_unk0C);
    if (loader->m_unk18 != 0) {
        ((gfArchive*)loader->m_unk18)->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    }
    loader->m_flagA = 1;
    return true;
}

// HYPOTHESIS: the original hands back the buffer word (the callers ignore it).
extern "C" u32 fn_1_3C68(scResourceLoader* loader, int heap, const char* path, gfArchive* archive, int size) {
    if (!loader->m_flagC) {
        loader->m_unk08 = gfHeapManager::getMaxFreeSize((Heaps::HeapType)heap) - 0x800 - size;
        loader->m_unk10 = (u32)gfHeapManager::alloc((Heaps::HeapType)heap, loader->m_unk08);
        int fileSize = gfFileIO::getFileSize(path);
        loader->m_unk04 = loader->m_unk10 + loader->m_unk08 - fileSize;
        if (loader->m_flagB) {
            loader->m_handle.readRequestCached(path, (void*)loader->m_unk04, 0, 0);
        } else {
            loader->m_handle.readRequest(path, (void*)loader->m_unk04, 0, 0);
        }
        loader->m_flagA = 0;
        loader->m_unk14 = heap;
        loader->m_unk18 = (u32)archive;
        loader->m_flagC = 1;
    }
    return loader->m_unk10;
}

void* scResourceLoader::loadResourceFullWork(Heaps::HeapType heap, const char* path, gfArchive* archive, int size) {
    if (!m_flagC) {
        u32 fileSize = gfFileIO::getFileSize(path);
        if (size == 0) {
            size = (static_cast<u32>(2.5f * fileSize) & ~0x1F) + 0x800;
        }
        m_unk08 = size;
        m_unk10 = reinterpret_cast<u32>(gfHeapManager::alloc(heap, size));
        m_unk04 = m_unk10 + m_unk08 - fileSize;
        if (m_flagB) {
            m_handle.readRequestCached(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        } else {
            m_handle.readRequest(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        }
        m_unk14 = heap;
        m_flagA = 0;
        m_flagC = 1;
        m_unk18 = reinterpret_cast<u32>(archive);
    }
    return reinterpret_cast<void*>(m_unk10);
}

bool scResourceLoader::isLoaded() {
    if (!m_flagC) {
        return false;
    }
    if (m_flagA == 1) {
        return true;
    }
    if (!m_handle.isReady()) {
        return false;
    }
    m_unk0C = CXGetUncompressedSize(reinterpret_cast<void*>(m_unk04));
    CXUncompressLZ(reinterpret_cast<void*>(m_unk04), reinterpret_cast<void*>(m_unk10));
    DCFlushRange(reinterpret_cast<void*>(m_unk10), m_unk0C);
    if (m_unk18) {
        reinterpret_cast<gfArchive*>(m_unk18)->setFileImage(reinterpret_cast<void*>(m_unk10), m_unk0C,
                                                            static_cast<Heaps::HeapType>(m_unk14));
    }
    m_flagA = 1;
    return true;
}

static inline void resolveResource(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F04(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F84(scResourceLoader* loader, gfArchive* archive, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    gfArchive* tmp = new (Heaps::HeapType(loader->m_unk14)) gfArchive();
    tmp->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    resolveResource(loader, archive, tmp, index);
    delete tmp;
}

// HYPOTHESIS: m_unk04 is the end of the file data inside the buffer, m_unk08 the buffer size, m_unk0C the size
// once uncompressed, m_unk10 the buffer, m_unk14 its heap and m_unk18 the archive the pack is handed to;
// m_flagC says the read was requested, m_flagA that it is done, m_flagB that it goes through the cache.
void scResourceLoader::freeResource() {
    if (m_unk10) {
        gfHeapManager::free(reinterpret_cast<void*>(m_unk10));
    }
    u8 flagB = m_flagB;
    m_unk04 = 0;
    m_unk08 = 0;
    m_unk0C = 0;
    m_unk10 = 0;
    m_flagA = 0;
    m_unk18 = 0;
    m_flagB = flagB;
    m_unk14 = 0xFF;
    m_flagC = 0;
}

s32 scMemoryChange::exit() {
    return 0;
}

// HYPOTHESIS: the player loader byte 0x5D has a pause bit at 0x04 (bit 26) that the scene sets for every loader.
struct scLoaderPauseFlags {
    u8 m_unk0[0x5D];
    u8 m_unk5D_b7 : 1;
    u8 m_unk5D_b6 : 1;
    u8 m_pause : 1;
    u8 m_unk5D_rest : 5;
};

extern "C" void fn_1_40E0(int pause) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            static_cast<scLoaderPauseFlags*>(static_cast<void*>(g_stLoaderManager->m_loaderPlayers[i]))->m_pause = pause;
        }
    }
}

static const char* sCommonPack[] = { "/system/common3.pac" };
static const char* sFontFiles[] = { "/system/font/font_latin1.arc", "/system/font/font_latin12.arc" };
static const char* sResidentModules[] = {
    "sora_menu_sel_stage.rel", "sora_menu_rule.rel", "sora_menu_sel_char.rel", "sora_menu_sel_char_access.rel", "sora_menu_name.rel",
};

// Reads common3.pac and hands its files to the systems that use them.
void stDecentralizationNandLoader::loadFiles2(u32 kind, Heaps::HeapType heap, Heaps::HeapType tmpHeap) {
    if (m_isLoaded[0] == 1) {
        return;
    }
    int nodeSize;
    gfSceneManager::getInstance()->loadModule();
    switch (m_handle1.m_val) {
    case 0:
        m_handle1 = scMeleeHandle(1, 0x5E5);
    case 0x5E5:
        m_readHandle.readRequest(sCommonPack[0], tmpHeap, 0, 0);
        while (!m_readHandle.isReady()) {
            m_handle1 = scMeleeHandle(1, 0x5E8);
            return;
        case 0x5E8:;
        }
        nodeSize = CXGetUncompressedSize(m_readHandle.getBuffer());
        m_buffer = gfHeapManager::alloc(heap, nodeSize);
        CXUncompressLZ(m_readHandle.getBuffer(), m_buffer);
        DCFlushRange(m_buffer, nodeSize);
        gfHeapManager::free(m_readHandle.getBuffer());
        m_readHandle.release();
        m_archive1 = new (heap) gfArchive();
        m_archive1->m_Heap = gfHeapManager::getHeap(heap);
        m_archive1->setFileImage(m_buffer, nodeSize, heap);
        while (!g_sndSystem->m_initFinished) {
            m_handle1 = scMeleeHandle(1, 0x5FC);
            return;
        case 0x5FC:;
        }
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0xD6), 0, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0x76), 2, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0), 0, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0xD5), 0, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0xD7), 0, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0xD8), 0, true);
        g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0x27), 0, true);
        for (m_moduleIndex = 0; m_moduleIndex < 5; m_moduleIndex++) {
            gfModuleHeader* header = static_cast<gfModuleHeader*>(m_archive1->getData(Data_Type_Misc, m_moduleIndex + 11, &nodeSize, 0xFFFE));
            // BYTES: the callee's mangled name says int*, but the original passes the size itself.
            g_gfModuleManager->loadModuleRequestOnImage(sResidentModules[m_moduleIndex], Heaps::OverlayCommon, header, reinterpret_cast<int*>(nodeSize));
            gfSceneManager::getInstance()->setLoadModuleName(sResidentModules[m_moduleIndex], "Residing", true, false);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 6, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::CommonResource, nodeSize);
            memcpy(copy, data, nodeSize);
            g_ftSystem.setCommonResourceData(reinterpret_cast<u32>(copy), nodeSize);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 7, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::CommonResource, nodeSize);
            memcpy(copy, data, nodeSize);
            fn_8005EA4C(g_ecMgr, 0, copy, nodeSize, 0, 0xFF);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 8, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::CommonResource, nodeSize);
            memcpy(copy, data, nodeSize);
            fn_8005EA4C(g_ecMgr, 0x104, copy, nodeSize, 0, 0xFF);
        }
        lbl_8059FFB8->m_archive0.m_Heap = gfHeapManager::getHeap(Heaps::ItemResource);
        lbl_8059FFB8->m_archive1.m_Heap = gfHeapManager::getHeap(Heaps::ItemResource);
        lbl_8059FFB8->m_archive2.m_Heap = gfHeapManager::getHeap(Heaps::ItemResource);
        lbl_8059FFB8->m_archive3.m_Heap = gfHeapManager::getHeap(Heaps::ItemResource);
        lbl_8059FFB8->m_archive4.m_Heap = gfHeapManager::getHeap(Heaps::ItemResource);
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 0, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_data = copy;
            lbl_8059FFB8->m_size = nodeSize;
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 1, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_archive4.setFileImage(copy, nodeSize, Heaps::ItemResource);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 2, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_archive3.setFileImage(copy, nodeSize, Heaps::ItemResource);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 3, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_archive1.setFileImage(copy, nodeSize, Heaps::ItemResource);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 4, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_archive0.setFileImage(copy, nodeSize, Heaps::ItemResource);
        }
        {
            void* copy;
            void* data = m_archive1->getData(Data_Type_Misc, 5, &nodeSize, 0xFFFE);
            copy = gfHeapManager::alloc(Heaps::ItemResource, nodeSize);
            memcpy(copy, data, nodeSize);
            lbl_8059FFB8->m_archive2.setFileImage(copy, nodeSize, Heaps::ItemResource);
        }
        globalGetItemArchive();
        itItemStartupArchive startup(&lbl_8059FFB8->m_archive0, &lbl_8059FFB8->m_archive1, &lbl_8059FFB8->m_archive2,
                                     &lbl_8059FFB8->m_archive3, &lbl_8059FFB8->m_archive4, lbl_8059FFB8->m_data, lbl_8059FFB8->m_size);
        itManager::setStartupArchive(&startup);
        for (m_fileIndex = 0; m_fileIndex < 2; m_fileIndex++) {
            void* data = m_archive1->getData(Data_Type_Misc, m_fileIndex + 9, &nodeSize, 0xFFFE);
            m_nandHandle.writeNAND(data, nodeSize, sFontFiles[m_fileIndex]);
            while (!m_nandHandle.isReady()) {
                m_handle1 = scMeleeHandle(1, 0x63A);
                return;
            case 0x63A:;
            }
            m_nandHandle.release();
        }
        delete m_archive1;
        gfHeapManager::free(m_buffer);
        m_buffer = NULL;
        while (!g_sndSystem->isFinishLoad1(0xD6)) {
            m_handle1 = scMeleeHandle(1, 0x646);
            return;
        case 0x646:;
        }
        while (!g_sndSystem->isFinishLoad1(0x76)) {
            m_handle1 = scMeleeHandle(1, 0x647);
            return;
        case 0x647:;
        }
        while (!g_sndSystem->isFinishLoad1(0)) {
            m_handle1 = scMeleeHandle(1, 0x648);
            return;
        case 0x648:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD5)) {
            m_handle1 = scMeleeHandle(1, 0x649);
            return;
        case 0x649:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD7)) {
            m_handle1 = scMeleeHandle(1, 0x64A);
            return;
        case 0x64A:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD8)) {
            m_handle1 = scMeleeHandle(1, 0x64B);
            return;
        case 0x64B:;
        }
        while (!g_sndSystem->isFinishLoad1(0x27)) {
            m_handle1 = scMeleeHandle(1, 0x64C);
            return;
        case 0x64C:;
        }
        m_isLoaded[0] = 1;
        m_handle1 = scMeleeHandle(2, 0x651);
    }
}

static const char* sNandPacks[] = { "/system/common.pac", "/system/common5.pac", "/system/common4.pac" };
static const char* sNandFiles[] = {
    "/fighter/szerosuit/FitSZerosuitMotionEtc.pac",
    "/fighter/samus/FitSamusMotionEtc.pac",
    "/fighter/sheik/FitSheikMotionEtc.pac",
    "/fighter/zelda/FitZeldaMotionEtc.pac",
    "/fighter/pokelizardon/FitPokeLizardonMotionEtc.pac",
    "/fighter/pokezenigame/FitPokeZenigameMotionEtc.pac",
    "/menu2/sc_selcharacter2.pac",
    "/menu2/sc_selcharacter.pac",
    "/menu2/sc_selmap.pac",
    "/fighter/gkoopa/FitGKoopaMotion.pac",
    "/fighter/kirby/FitKirbyMotionEtc.pac",
    "/fighter/koopa/FitKoopaMotion.pac",
    "/fighter/pokefushigisou/FitPokeFushigisouMotionEtc.pac",
};

// Reads the common packs of the kind and copies the files of the three big ones to the console's memory (kind 3).
void stDecentralizationNandLoader::loadFiles(u32 kind, Heaps::HeapType heap, Heaps::HeapType tmpHeap) {
    if (m_isLoaded[2] == 1) {
        return;
    }
    int nodeSize;
    gfSceneManager::getInstance()->loadModule();
    loadFiles2(kind, heap, tmpHeap);
    switch (m_handle0.m_val) {
    case 0:
        m_handle0 = scMeleeHandle(1, 0x675);
    case 0x675:
        while (!m_isLoaded[0]) {
            m_handle0 = scMeleeHandle(1, 0x677);
            return;
        case 0x677:;
        }
        if (kind == 3) {
            m_archive0 = new (heap) gfArchive();
            m_archive1 = new (tmpHeap) gfArchive();
            fn_800151FC(m_archive0, sNandPacks[0], heap, 0, 0, 0xFF);
            while (!m_archive0->unk9) {
                m_handle0 = scMeleeHandle(1, 0x67F);
                return;
            case 0x67F:;
            }
            fn_800151FC(m_archive1, sNandPacks[1], tmpHeap, 0, 0, 0xFF);
            for (m_fileIndex = 0; m_fileIndex < 4; m_fileIndex++) {
                void* data = m_archive0->getData(Data_Type_Misc, m_fileIndex, &nodeSize, 0xFFFE);
                m_nandHandle.writeNAND(data, nodeSize, sNandFiles[m_fileIndex]);
                while (!m_nandHandle.isReady()) {
                    m_handle0 = scMeleeHandle(1, 0x686);
                    return;
                case 0x686:;
                }
                m_nandHandle.release();
            }
            delete m_archive0;
            while (!m_archive1->unk9) {
                m_handle0 = scMeleeHandle(1, 0x68A);
                return;
            case 0x68A:;
            }
            gfArchive* archive = new (heap) gfArchive();
            m_archive0 = archive;
            fn_800151FC(archive, sNandPacks[2], heap, 0, 0, 0xFF);
            for (m_fileIndex = 0; m_fileIndex < 5; m_fileIndex++) {
                void* data = m_archive1->getData(Data_Type_Misc, m_fileIndex, &nodeSize, 0xFFFE);
                m_nandHandle.writeNAND(data, nodeSize, sNandFiles[static_cast<u32>(m_fileIndex + 4)]);
                while (!m_nandHandle.isReady()) {
                    m_handle0 = scMeleeHandle(1, 0x691);
                    return;
                case 0x691:;
                }
                m_nandHandle.release();
            }
            delete m_archive1;
            while (!m_archive0->unk9) {
                m_handle0 = scMeleeHandle(1, 0x695);
                return;
            case 0x695:;
            }
            for (m_fileIndex = 0; m_fileIndex < 4; m_fileIndex++) {
                void* data = m_archive0->getData(Data_Type_Misc, m_fileIndex, &nodeSize, 0xFFFE);
                m_nandHandle.writeNAND(data, nodeSize, sNandFiles[static_cast<u32>(m_fileIndex + 9)]);
                while (!m_nandHandle.isReady()) {
                    m_handle0 = scMeleeHandle(1, 0x69A);
                    return;
                case 0x69A:;
                }
                m_nandHandle.release();
            }
            delete m_archive0;
            m_isLoaded[1] = 1;
            m_isLoaded[2] = 1;
            m_handle0 = scMeleeHandle(2, 0x6A1);
        }
    }
}
