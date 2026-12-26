#define MU_MENU_MAIN_FULL
// MATCH-ONLY: process calls muMenuController::setAButtonPushedControllerData without an object.
#define MU_MENU_CONTROLLER_STATIC_A_BUTTON
#include <cm/cm_camera_controller.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_display.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <mu/menu.h>
#include <mu/mu_main_panel_ctrl.h>
#include <mu/mu_menu_main.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_object.h>
#include <mu/mu_proc_1p.h>
#include <mu/mu_proc_coll.h>
#include <mu/mu_proc_count.h>
#include <mu/mu_proc_data.h>
#include <mu/mu_proc_diagram.h>
#include <mu/mu_proc_figure.h>
#include <mu/mu_proc_info.h>
#include <mu/mu_proc_menu.h>
#include <mu/mu_proc_movie.h>
#include <mu/mu_proc_movie_adv.h>
#include <mu/mu_proc_movie_player.h>
#include <mu/mu_proc_name.h>
#include <mu/mu_proc_opt_btn.h>
#include <mu/mu_proc_opt_deflick.h>
#include <mu/mu_proc_opt_del.h>
#include <mu/mu_proc_opt_screen.h>
#include <mu/mu_proc_opt_song.h>
#include <mu/mu_proc_opt_sound.h>
#include <mu/mu_proc_opt_vib.h>
#include <mu/mu_proc_option.h>
#include <mu/mu_proc_record.h>
#include <mu/mu_proc_sound_test.h>
#include <mu/mu_proc_special.h>
#include <mu/mu_proc_stadium.h>
#include <mu/mu_proc_top.h>
#include <mu/mu_proc_vs.h>
#include <mu/mu_proc_wifi.h>
#include <mu/mu_proc_wifi_anybody.h>
#include <mu/mu_proc_wifi_friend.h>
#include <mu/mu_proc_wifi_opt.h>
#include <mu/mu_rule.h>
#include <mu/mu_scn_mdl_expand.h>
#include <nw4r/g3d/g3d_obj.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <types.h>

// HYPOTHESIS: where the menus start for a code of the scene manager: the screen that opens (an index of m_procs) and a
// flag that nothing here reads.
struct muStartCode {
    u8 m_proc;
    u8 m_unk1;
};

// The screens that are not in m_procs.
enum {
    Proc_Rule = 0x1E,       // the menu of the rules (muRuleTask)
    Proc_None = 0x22,
};

// HYPOTHESIS: module data of the scene: the screen whose controller process looks at when a proc returns 5, and the global
// the scene was started with.
static u8 s_unk78;
static GameGlobal* s_global;

// The archive of the menus and its two functions (sc_memory_change.cpp).
extern gfArchive* lbl_1_bss_1C;
extern "C" void fn_1_3AC0();
extern "C" bool fn_1_3BAC();

// The function of main.dol that makes the root of a scene out of a file of an archive.
extern "C" MenuRoot* fn_800AFBFC(const char* name, int heap, gfArchive* archive, int index);

static const muStartCode s_startTable[0x2F] = {
    { 0x00, 1 }, { 0x01, 0 }, { 0x01, 0 }, { 0x18, 0 }, { 0x02, 0 }, { 0x02, 1 }, { 0x02, 0 }, { 0x19, 0 },
    { 0x02, 0 }, { 0x19, 0 }, { 0x19, 0 }, { 0x19, 0 }, { 0x02, 0 }, { 0x04, 1 }, { 0x04, 1 }, { 0x17, 1 },
    { 0x17, 1 }, { 0x17, 1 }, { 0x17, 1 }, { 0x17, 1 }, { 0x04, 1 }, { 0x04, 1 }, { 0x0A, 1 }, { 0x19, 0 },
    { 0x1A, 0 }, { 0x1A, 0 }, { 0x1A, 0 }, { 0x1A, 0 }, { 0x1A, 0 }, { 0x1B, 0 }, { 0x1B, 0 }, { 0x1B, 0 },
    { 0x1B, 0 }, { 0x1B, 0 }, { 0x03, 0 }, { 0x03, 0 }, { 0x03, 0 }, { 0x01, 0 }, { 0x04, 1 }, { 0x04, 1 },
    { 0x00, 1 }, { 0x19, 1 }, { 0x19, 1 }, { 0x19, 1 }, { 0x19, 1 }, { 0x19, 1 }, { 0x19, 1 },
};

static inline int getStartValue(int code) {
    return s_startTable[code].m_proc;
}

muMenuMain* muMenuMain::create() {
    muMenuMain* scene = new (Heaps::GlobalMode) muMenuMain();
    scene->init();
    return scene;
}

muMenuMain::muMenuMain() : muMenu("muMenuMain") {
    m_archiveAC0 = NULL;
    m_unkAC4 = 0;
}

void muMenuMain::init() { }

void muMenuMain::start() {
    gfSceneManager::getInstance();
    m_padLock = 5;
    s_global = g_GameGlobal;
    muMenu::start();
    m_exitCode = 0x2A;
    m_camera = CameraController::getInstance();
    m_taskA = NULL;
    m_ruleTask = NULL;
    m_unkAC8 = false;
    m_archiveA4 = new (Heaps::MenuInstance) gfArchive();
    m_archiveA8 = new (Heaps::MenuInstance) gfArchive();
    fn_1_3AC0();
    m_archiveAC0 = lbl_1_bss_1C;
    muMenu::loadMenuSound();
    int layout = gfSceneManager::getInstance()->m_memoryLayout;
    m_startCode = layout;
    m_unk3D0 = getStartValue(layout);
    m_unk3D4 = Proc_None;
    if (layout == 0) {
        m_unk3DC = 1;
    } else {
        m_unk3DC = 0;
    }
    switch (m_startCode) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 0xF: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x16:
    case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1D: case 0x1E: case 0x1F:
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E:
        gmSysSaveTask::create(0x2E);
        break;
    }
}

void muMenuMain::createModel() {
    m_objects[0x0] = MuObject::create(&m_resFiles80C[0x0], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x1] = MuObject::create(&m_resFiles80C[0x1], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x2] = MuObject::create(&m_resFiles80C[0x2], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x3] = MuObject::create(&m_resFiles80C[0x3], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x4] = MuObject::create(&m_resFiles80C[0x4], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x5] = MuObject::create(&m_resFiles80C[0x5], 0x11, &m_resFiles7C4[0x0], 0, Heaps::MenuInstance);
    m_objects[0x6] = MuObject::create(&m_resFiles80C[0x6], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0x7] = MuObject::create(&m_resFiles80C[0x7], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0x8] = MuObject::create(&m_resFiles80C[0x8], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0x9] = MuObject::create(&m_resFiles80C[0x9C], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0xA] = MuObject::create(&m_resFiles80C[0x9], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0xB] = MuObject::create(&m_resFiles80C[0xA], 0x12, &m_resFiles7C4[0x1], 0, Heaps::MenuInstance);
    m_objects[0xC] = MuObject::create(&m_resFiles80C[0xB], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0xD] = MuObject::create(&m_resFiles80C[0xC], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0xE] = MuObject::create(&m_resFiles80C[0xD], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0xF] = MuObject::create(&m_resFiles80C[0xE], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0x10] = MuObject::create(&m_resFiles80C[0xF], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0x11] = MuObject::create(&m_resFiles80C[0x10], 0x13, &m_resFiles7C4[0x2], 0, Heaps::MenuInstance);
    m_objects[0x12] = MuObject::create(&m_resFiles80C[0x11], 0x14, &m_resFiles7C4[0x3], 0, Heaps::MenuInstance);
    m_objects[0x13] = MuObject::create(&m_resFiles80C[0x12], 0x14, &m_resFiles7C4[0x3], 0, Heaps::MenuInstance);
    m_objects[0x14] = MuObject::create(&m_resFiles80C[0x13], 0x14, &m_resFiles7C4[0x3], 0, Heaps::MenuInstance);
    m_objects[0x15] = MuObject::create(&m_resFiles80C[0x14], 0x14, &m_resFiles7C4[0x3], 0, Heaps::MenuInstance);
    m_objects[0x16] = MuObject::create(&m_resFiles80C[0x15], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x19] = MuObject::create(&m_resFiles80C[0x16], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x1C] = MuObject::create(&m_resFiles80C[0x17], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x18] = MuObject::create(&m_resFiles80C[0x18], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x1A] = MuObject::create(&m_resFiles80C[0x19], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x17] = MuObject::create(&m_resFiles80C[0x1A], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x1B] = MuObject::create(&m_resFiles80C[0x9D], 0x15, &m_resFiles7C4[0x4], 0, Heaps::MenuInstance);
    m_objects[0x1D] = MuObject::create(&m_resFiles80C[0x1B], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x1E] = MuObject::create(&m_resFiles80C[0x1C], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x1F] = MuObject::create(&m_resFiles80C[0x1D], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x20] = MuObject::create(&m_resFiles80C[0x1E], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x21] = MuObject::create(&m_resFiles80C[0x1F], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x22] = MuObject::create(&m_resFiles80C[0x20], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x23] = MuObject::create(&m_resFiles80C[0x22], 0x16, &m_resFiles7C4[0x5], 0, Heaps::MenuInstance);
    m_objects[0x24] = MuObject::create(&m_resFiles80C[0x23], 0x17, &m_resFiles7C4[0x6], 0, Heaps::MenuInstance);
    m_objects[0x25] = MuObject::create(&m_resFiles80C[0x24], 0x17, &m_resFiles7C4[0x6], 0, Heaps::MenuInstance);
    m_objects[0x26] = MuObject::create(&m_resFiles80C[0x25], 0x17, &m_resFiles7C4[0x6], 0, Heaps::MenuInstance);
    m_objects[0x27] = MuObject::create(&m_resFiles80C[0x26], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x28] = MuObject::create(&m_resFiles80C[0x27], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x29] = MuObject::create(&m_resFiles80C[0x28], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x2A] = MuObject::create(&m_resFiles80C[0x29], 0x1B, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x2B] = MuObject::create(&m_resFiles80C[0x2A], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x2C] = MuObject::create(&m_resFiles80C[0x2B], 0x1D, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x2D; i <= 0x2F; i++) {
        m_objects[i] = m_objects[0x2C]->copy(0x1D, 0, Heaps::MenuInstance);
    }
    m_objects[0x30] = MuObject::create(&m_resFiles80C[0x2C], 0x1D, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x31; i <= 0x33; i++) {
        m_objects[i] = m_objects[0x30]->copy(0x1D, 0, Heaps::MenuInstance);
    }
    m_objects[0x34] = MuObject::create(&m_resFiles80C[0x2D], 0x1D, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x35; i <= 0x37; i++) {
        m_objects[i] = m_objects[0x34]->copy(0x1D, 0, Heaps::MenuInstance);
    }
    m_objects[0x38] = MuObject::create(&m_resFiles80C[0x2E], 0x1D, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x39; i <= 0x3B; i++) {
        m_objects[i] = m_objects[0x38]->copy(0x1D, 0, Heaps::MenuInstance);
    }
    m_objects[0x3C] = MuObject::create(&m_resFiles80C[0x2F], 0x1C, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x3D; i <= 0x43; i++) {
        m_objects[i] = m_objects[0x3C]->copy(0x1C, 0, Heaps::MenuInstance);
    }
    m_objects[0x44] = MuObject::create(&m_resFiles80C[0x30], 0x1B, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (u32 i = 0x45; i <= 0x49; i++) {
        m_objects[i] = m_objects[0x44]->copy(0x1B, 0, Heaps::MenuInstance);
    }
    m_objects[0x4A] = MuObject::create(&m_resFiles80C[0x31], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x4B] = MuObject::create(&m_resFiles80C[0x32], 0x1B, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x4C] = MuObject::create(&m_resFiles80C[0x33], 0x1B, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x4D] = MuObject::create(&m_resFileA98, "MenSelchrWbase", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x4E] = MuObject::create(&m_resFileA98, "MenSelchrWhiragana", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x4F] = MuObject::create(&m_resFileA98, "MenSelchrWkatakana", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x50] = MuObject::create(&m_resFileA98, "MenSelchrWalphabet", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x52] = MuObject::create(&m_resFileA98, "MenSelchrWeurope", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x51] = MuObject::create(&m_resFileA98, "MenSelchrWnumber", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x53] = MuObject::create(&m_resFileA98, "MenSelchrWcursor", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x54] = MuObject::create(&m_resFileA98, "MenSelchrWline", 0x1C, NULL, Heaps::MenuInstance);
    m_objects[0x55] = MuObject::create(&m_resFiles80C[0x3C], 0x25, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x56] = MuObject::create(&m_resFiles80C[0x3D], 0x27, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x57] = MuObject::create(&m_resFiles80C[0x3E], 0x25, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x58] = MuObject::create(&m_resFiles80C[0x3F], 0x25, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x59] = MuObject::create(&m_resFiles80C[0x40], 0x26, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x5A] = MuObject::create(&m_resFiles80C[0x41], 0x26, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x5B] = MuObject::create(&m_resFiles80C[0x42], 0x26, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x5C] = MuObject::create(&m_resFiles80C[0x43], 0x27, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    for (int i = 1; i < 4; i++) {
        m_objects[0x5C + i] = m_objects[0x5C]->copy(0x27, 0, Heaps::MenuInstance);
    }
    m_objects[0x60] = MuObject::create(&m_resFiles80C[0x44], 0x28, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x61] = MuObject::create(&m_resFiles80C[0x45], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x62] = MuObject::create(&m_resFiles80C[0x46], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x63] = MuObject::create(&m_resFiles80C[0x47], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x64] = MuObject::create(&m_resFiles80C[0x48], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x65] = MuObject::create(&m_resFiles80C[0x49], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x66] = MuObject::create(&m_resFiles80C[0x4A], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x67] = MuObject::create(&m_resFiles80C[0x4B], 0x1A, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x68] = MuObject::create(&m_resFiles80C[0x4C], 0x1C, &m_resFiles7C4[0x7], 0, Heaps::MenuInstance);
    m_objects[0x69] = MuObject::create(&m_resFiles80C[0x4D], 0x1A, &m_resFiles7C4[0xC], 0, Heaps::MenuInstance);
    m_objects[0x6A] = MuObject::create(&m_resFiles80C[0x4E], 0x1A, &m_resFiles7C4[0xC], 0, Heaps::MenuInstance);
    m_objects[0x6B] = MuObject::create(&m_resFiles80C[0x9F], 0x1B, &m_resFiles7C4[0xC], 0, Heaps::MenuInstance);
    m_objects[0x6C] = MuObject::create(&m_resFiles80C[0x4F], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x6D] = MuObject::create(&m_resFiles80C[0x50], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x6E] = MuObject::create(&m_resFiles80C[0x51], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x6F] = MuObject::create(&m_resFiles80C[0x53], 0x1A, &m_resFiles7C4[0xC], 0, Heaps::MenuInstance);
    m_objects[0x70] = MuObject::create(&m_resFiles80C[0x54], 0x1B, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x71] = MuObject::create(&m_resFiles80C[0x55], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    for (int i = 1; i < 4; i++) {
        m_objects[0x71 + i] = m_objects[0x71]->copy(0x1A, 0, Heaps::MenuInstance);
    }
    m_objects[0x75] = MuObject::create(&m_resFiles80C[0x56], 0x1B, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x76] = MuObject::create(&m_resFiles80C[0x57], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    for (int i = 1; i < 7; i++) {
        m_objects[0x76 + i] = m_objects[0x76]->copy(0x1A, 0, Heaps::MenuInstance);
    }
    m_objects[0x7D] = MuObject::create(&m_resFiles80C[0x58], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x7E] = MuObject::create(&m_resFiles80C[0x59], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    for (int i = 1; i < 6; i++) {
        m_objects[0x7E + i] = m_objects[0x7E]->copy(0x1A, 0, Heaps::MenuInstance);
    }
    m_objects[0x84] = MuObject::create(&m_resFiles80C[0x5A], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x85] = MuObject::create(&m_resFiles80C[0x5B], 0x1A, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x86] = MuObject::create(&m_resFiles80C[0x5C], 0x20, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x87] = MuObject::create(&m_resFiles80C[0x5D], 0x28, &m_resFiles7C4[0xA], 0, Heaps::MenuInstance);
    m_objects[0x88] = MuObject::create(&m_resFiles80C[0x5E], 0x1E, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x89] = MuObject::create(&m_resFiles80C[0x5F], 0x1F, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x8A] = MuObject::create(&m_resFiles80C[0x60], 0x1F, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x8B] = MuObject::create(&m_resFiles80C[0x61], 0x1F, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x8C] = MuObject::create(&m_resFiles80C[0x62], 0x19, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x8D] = MuObject::create(&m_resFiles80C[0x63], 0x19, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x8E] = MuObject::create(&m_resFiles80C[0x64], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    for (int i = 1; i < 6; i++) {
        m_objects[0x8E + i] = m_objects[0x8E]->copy(0x1A + i, 0, Heaps::MenuInstance);
    }
    m_objects[0x94] = MuObject::create(&m_resFiles80C[0x65], 0x21, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    for (int i = 1; i < 5; i++) {
        m_objects[0x94 + i] = m_objects[0x94]->copy(0x22, 0, Heaps::MenuInstance);
    }
    m_objects[0x99] = MuObject::create(&m_resFiles80C[0x66], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0x9A] = MuObject::create(&m_resFiles80C[0x67], 0x1B, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    for (int i = 1; i < 5; i++) {
        m_objects[0x9A + i] = m_objects[0x9A]->copy(0x1B, 0, Heaps::MenuInstance);
    }
    m_objects[0x9F] = MuObject::create(&m_resFiles80C[0x68], 0x1B, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0xA0] = MuObject::create(&m_resFiles80C[0x69], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0xA1] = MuObject::create(&m_resFiles80C[0x67], 0x1B, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0xA2] = MuObject::create(&m_resFiles80C[0x6A], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0xA3] = m_objects[0x9F]->copy(0x1B, 0, Heaps::MenuInstance);
    m_objects[0xA4] = m_objects[0xA0]->copy(0x1A, 0, Heaps::MenuInstance);
    m_objects[0xA5] = m_objects[0xA1]->copy(0x1B, 0, Heaps::MenuInstance);
    m_objects[0xA6] = m_objects[0xA2]->copy(0x1A, 0, Heaps::MenuInstance);
    m_objects[0xA7] = MuObject::create(&m_resFiles80C[0x6B], 0x1A, &m_resFiles7C4[0xB], 0, Heaps::MenuInstance);
    m_objects[0xA8] = m_objects[0xA7]->copy(0x1A, 0, Heaps::MenuInstance);
    m_objects[0xA9] = m_objects[0xA7]->copy(0x1A, 0, Heaps::MenuInstance);
    m_objects[0xAA] = MuObject::create(&m_resFiles80C[0x6E], 0x17, &m_resFiles7C4[0x9], 0, Heaps::MenuInstance);
    m_objects[0xAB] = MuObject::create(&m_resFiles80C[0x6F], 0x18, &m_resFiles7C4[0x9], 0, Heaps::MenuInstance);
    m_objects[0xAC] = MuObject::create(&m_resFiles80C[0x70], 0x19, &m_resFiles7C4[0x9], 0, Heaps::MenuInstance);
    m_objects[0xAD] = MuObject::create(&m_resFiles80C[0x71], 0x1E, &m_resFiles7C4[0x9], 0, Heaps::MenuInstance);
    m_objects[0xAE] = MuObject::create(&m_resFiles80C[0x72], 0x1E, &m_resFiles7C4[0x9], 0, Heaps::MenuInstance);
    m_objects[0xAF] = MuObject::create(&m_resFiles80C[0x73], 0x1A, &m_resFiles7C4[0xD], 0, Heaps::MenuInstance);
    m_objects[0xB0] = MuObject::create(&m_resFiles80C[0x74], 0x1A, &m_resFiles7C4[0xD], 0, Heaps::MenuInstance);
    m_objects[0xB1] = MuObject::create(&m_resFiles80C[0x75], 0x1A, &m_resFiles7C4[0xD], 0, Heaps::MenuInstance);
    m_objects[0xB2] = MuObject::create(&m_resFiles80C[0x76], 0x1A, &m_resFiles7C4[0xD], 0, Heaps::MenuInstance);
    m_objects[0xB3] = MuObject::create(&m_resFiles80C[0x77], 0x1A, &m_resFiles7C4[0xD], 0, Heaps::MenuInstance);
    m_objects[0xB4] = MuObject::create(&m_resFiles80C[0x78], 0x11, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xB5] = MuObject::create(&m_resFiles80C[0x79], 0x28, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xB6] = MuObject::create(&m_resFiles80C[0x7A], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xB7] = MuObject::create(&m_resFiles80C[0x7B], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xB8] = MuObject::create(&m_resFiles80C[0x7C], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xB9] = MuObject::create(&m_resFiles80C[0x7D], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBA] = MuObject::create(&m_resFiles80C[0x7E], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBB] = MuObject::create(&m_resFiles80C[0x9E], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBC] = MuObject::create(&m_resFiles80C[0x7F], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBD] = MuObject::create(&m_resFiles80C[0x80], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBE] = MuObject::create(&m_resFiles80C[0x81], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xBF] = MuObject::create(&m_resFiles80C[0x82], 0x1A, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xC0] = MuObject::create(&m_resFiles80C[0x83], 0x1B, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xC1] = MuObject::create(&m_resFiles80C[0x84], 0x1B, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xC2] = MuObject::create(&m_resFiles80C[0x85], 0x1B, &m_resFiles7C4[0xE], 0, Heaps::MenuInstance);
    m_objects[0xC3] = MuObject::create(&m_resFiles80C[0x86], 0x1A, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC4] = MuObject::create(&m_resFiles80C[0x87], 0x1C, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC5] = MuObject::create(&m_resFiles80C[0x88], 0x1B, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC6] = MuObject::create(&m_resFiles80C[0x89], 0x1B, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC7] = MuObject::create(&m_resFiles80C[0x8A], 0x1B, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC8] = MuObject::create(&m_resFiles80C[0x8B], 0x1B, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xC9] = MuObject::create(&m_resFiles80C[0x8D], 0x1B, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xCA] = MuObject::create(&m_resFiles80C[0x8E], 0x1C, &m_resFiles7C4[0xF], 0, Heaps::MenuInstance);
    m_objects[0xCB] = MuObject::create(&m_resFiles80C[0x8F], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xCC] = MuObject::create(&m_resFiles80C[0x90], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xCD] = MuObject::create(&m_resFiles80C[0x91], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xCE] = MuObject::create(&m_resFiles80C[0x92], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xCF] = MuObject::create(&m_resFiles80C[0x94], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xD0] = MuObject::create(&m_resFiles80C[0x95], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xD1] = MuObject::create(&m_resFiles80C[0x96], 0x1A, &m_resFiles7C4[0x10], 0, Heaps::MenuInstance);
    m_objects[0xD2] = MuObject::create(&m_resFiles80C[0x99], 0x1A, &m_resFiles7C4[0x11], 0, Heaps::MenuInstance);
    m_objects[0xD3] = MuObject::create(&m_resFiles80C[0x9A], 0x1A, &m_resFiles7C4[0x11], 0, Heaps::MenuInstance);
    m_objects[0xD4] = MuObject::create(&m_resFiles80C[0x9A], 0x1A, &m_resFiles7C4[0x11], 0, Heaps::MenuInstance);
    m_objects[0xD5] = MuObject::create(&m_resFiles80C[0x9B], 0x20, &m_resFiles7C4[0x11], 0, Heaps::MenuInstance);
}

void muMenuMain::loadCheck() {
    if (!m_unkAC8) {
        if (fn_1_3BAC()) {
            if (muMenu::isLoadFinishMenuSound()) {
                m_taskA = fn_800AFBFC("MainMenuTask", 0xD6, m_archiveAC0, 0x64);
                int size = 0;
                void* data = m_archiveAC0->getData(Data_Type_Misc, 0xD, &size, 0xFFFE);
                if (data != NULL) {
                    m_archiveA4->setFileImage(data, size, Heaps::MenuInstance);
                }
                data = m_archiveAC0->getData(Data_Type_Misc, 0xE, &size, 0xFFFE);
                if (data != NULL) {
                    m_archiveA8->setFileImage(data, size, Heaps::MenuInstance);
                }
                m_camera->changeInput(CameraController::MenuPad);
                for (u32 i = 0; i < 0x12; i++) {
                    m_resFiles7C4[i] = nw4r::g3d::ResFile(m_archiveA4->getData(Data_Type_Tex, i, 0xFFFE));
                    if (m_resFiles7C4[i].IsValid()) {
                        nw4r::g3d::ResFile::Init(&m_resFiles7C4[i]);
                    }
                }
                for (u32 i = 0; i < 0xA1; i++) {
                    m_resFiles80C[i] = nw4r::g3d::ResFile(m_archiveA4->getData(Data_Type_Model, i, 0xFFFE));
                    if (m_resFiles80C[i].IsValid()) {
                        nw4r::g3d::ResFile::Init(&m_resFiles80C[i]);
                    }
                }
                m_resFileA90 = nw4r::g3d::ResFile(m_archiveAC0->getData(0, Data_Type_Misc, 0, 0xFFFE));
                nw4r::g3d::ResFile::Init(&m_resFileA90);
                m_resFileA94 = nw4r::g3d::ResFile(m_archiveAC0->getData(0, Data_Type_Misc, 1, 0xFFFE));
                nw4r::g3d::ResFile::Init(&m_resFileA94);
                m_resFileA98 = nw4r::g3d::ResFile(m_archiveAC0->getData(0, Data_Type_Misc, 2, 0xFFFE));
                nw4r::g3d::ResFile::Init(&m_resFileA98);
                void* panelRes = m_archiveAC0->getData(0, Data_Type_Misc, 3, 0xFFFE);
                m_resFileA9C = nw4r::g3d::ResFile(m_archiveAC0->getData(0, Data_Type_Misc, 4, 0xFFFE));
                nw4r::g3d::ResFile::Init(&m_resFileA9C);
                createModel();
                registResource();
                void* msgData = m_archiveAC0->getData(0, Data_Type_Misc, 5, 0xFFFE);
                muMainPanelCtrlTask* panel = new (Heaps::MenuInstance) muMainPanelCtrlTask(panelRes, msgData);
                panel->init();
                m_taskC = panel;
                muObjProcessTask* objProcess = muObjProcessTask::create(Heaps::MenuInstance);
                m_taskB = objProcess;
                objProcess->m_objs = m_objects;
                objProcess->m_count = 0xD6;
                m_procs[0] = new (Heaps::MenuInstance) muProcTop(m_objects, m_models);
                m_procs[2] = new (Heaps::MenuInstance) muProc1p(m_objects, m_models);
                m_procs[1] = new (Heaps::MenuInstance) muProcVs(m_objects, m_models);
                m_procs[3] = new (Heaps::MenuInstance) muProcWifi(m_objects, m_models);
                m_procs[4] = new (Heaps::MenuInstance) muProcColl(m_objects, m_models);
                m_procs[5] = new (Heaps::MenuInstance) muProcOption(m_objects, m_models);
                m_procs[6] = new (Heaps::MenuInstance) muProcData(m_objects, m_models);
                m_procs[7] = new (Heaps::MenuInstance) muProcOptScreen(m_objects, m_models);
                m_procs[8] = new (Heaps::MenuInstance) muProcOptDeflick(m_objects, m_models);
                m_procs[9] = new (Heaps::MenuInstance) muProcOptVib(m_objects, m_models);
                m_procs[0xA] = new (Heaps::MenuInstance)
                    muProcOptBtn(m_objects, m_models, getBuffer(5), &m_resFiles80C[0xA0], &m_resFileA9C, getBuffer(8));
                m_procs[0xC] = new (Heaps::MenuInstance) muProcOptSong(m_objects, m_models, &m_resFileA90, getBuffer(7));
                m_procs[0xB] = new (Heaps::MenuInstance) muProcOptSound(m_objects, m_models);
                m_procs[0xD] = new (Heaps::MenuInstance)
                    muProcOptDel(m_objects, m_models, m_archiveA4->getData(Data_Type_Misc, 0, 0xFFFE));
                m_procs[0xE] = new (Heaps::MenuInstance) muProcMovie(m_objects, m_models, getBuffer(0xC));
                m_procs[0xF] = new (Heaps::MenuInstance)
                    muProcSoundTest(m_objects, m_models, getBuffer(6), getBuffer(7), m_archiveA4);
                m_procs[0x10] = new (Heaps::MenuInstance) muProcRecord(m_objects, m_models);
                m_procs[0x11] = new (Heaps::MenuInstance) muProcInfo(m_objects, m_models, getBuffer(0xB));
                m_procs[0x12] = new (Heaps::MenuInstance) muProcCount(m_objects, m_models, getBuffer(0xA));
                m_procs[0x13] = new (Heaps::MenuInstance) muProcMovieAdv(m_objects, m_models, getBuffer(0xC));
                m_procs[0x14] = new (Heaps::MenuInstance) muProcMoviePlayer(m_objects, m_models);
                m_procs[0x15] = new (Heaps::MenuInstance) muProcDiagram(m_objects, m_models, getBuffer(5));
                m_procs[0x16] = new (Heaps::MenuInstance)
                    muProcName(m_objects, m_models, getBuffer(5), &m_resFiles80C[0xA0], &m_resFileA9C, getBuffer(8));
                m_procs[0x17] = new (Heaps::MenuInstance) muProcFigure(m_objects, m_models);
                m_procs[0x18] = new (Heaps::MenuInstance)
                    muProcSpecial(m_objects, m_models, m_archiveA4->getData(Data_Type_Misc, 1, 0xFFFE));
                m_procs[0x19] = new (Heaps::MenuInstance)
                    muProcStadium(m_objects, m_models, m_archiveA4->getData(Data_Type_Misc, 2, 0xFFFE));
                m_procs[0x1A] = new (Heaps::MenuInstance) muProcWifiFriend(m_objects, m_models);
                m_procs[0x1B] = new (Heaps::MenuInstance) muProcWifiAnybody(m_objects, m_models);
                m_procs[0x1C] = new (Heaps::MenuInstance)
                    muProcOptWifi(m_objects, m_models, m_archiveA4->getData(Data_Type_Misc, 3, 0xFFFE), getBuffer(9), &m_resFileA9C);
                for (int i = 0; i < 0x1D; i++) {
                    m_procs[i]->setPanelTask(m_taskC);
                }
                addCommonObject();
                m_procs[m_unk3D0]->init(m_taskA->scene, Proc_None);
                m_unkAC8 = true;
                m_unkAAC = 2;
                lbl_805A01D8->playBGM(0x2A, m_unk3DC, 0);
            }
        }
    }
}

void muMenuMain::registResource() {
    u32 size;
    char name[0x20];
    for (u32 i = 0; i < 0xD6; i++) {
        m_objects[i]->m_modelAnim->setUpdateRate(0.0f);
    }
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    // For each model: how many objects it has room for, and the object it is made of.
    const int counts[0x1E] = { 0x10, 6, 2, 4, 2, 2, 1, 1, 1, 4, 7, 7, 1, 3, 6, 5, 5, 2, 1, 5, 1, 1, 4, 1, 1, 2, 1, 5, 1, 2 };
    const int ids[0x1E] = { 0x2A, 0x2B, 0x4A, 0x4C, 0x55, 0x58, 0x59, 0x5A, 0x5B, 0x70, 0x75, 0x7D, 0x86, 0x88, 0x8C,
                            0x8D, 0x99, 0x9F, 0xA0, 0xA3, 0xA4, 0xAA, 0xAC, 0xB4, 0xBE, 0xBF, 0xC3, 0xC4, 0xC9, 0xD2 };
    for (u32 i = 0; i < 0x1E; i++) {
        m_models[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, counts[i], m_objects[ids[i]]->m_sceneModel);
    }
    for (u32 i = 0; i < 8; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0])->PushBack(m_objects[0x3C + i]->m_sceneModel, name);
    }
    for (u32 i = 0; i < 5; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[1])->PushBack(m_objects[0x44 + i]->m_sceneModel, name);
    }
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[2])->PushBack(m_objects[0x4B]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[4])->PushBack(m_objects[0x56]->m_sceneModel, "scale00N");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[4])->PushBack(m_objects[0x57]->m_sceneModel, "scale01N");
    for (int i = 0; i < 4; i++) {
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[5 + i])->PushBack(m_objects[0x5C + i]->m_sceneModel, "pos00");
    }
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[5])->PushBack(m_objects[0x60]->m_sceneModel, "pos00");
    for (int i = 0; i < 4; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[9])->PushBack(m_objects[0x71 + i]->m_sceneModel, name);
    }
    for (int i = 0; i < 7; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xA])->PushBack(m_objects[0x76 + i]->m_sceneModel, name);
    }
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xC])->PushBack(m_objects[0x87]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xD])->PushBack(m_objects[0x89]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xD])->PushBack(m_objects[0x8A]->m_sceneModel, "pos01");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xD])->PushBack(m_objects[0x8B]->m_sceneModel, "pos02");
    for (int i = 0; i < 6; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xE])->PushBack(m_objects[0x8E + i]->m_sceneModel, name);
    }
    for (int i = 0; i < 5; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0xF])->PushBack(m_objects[0x94 + i]->m_sceneModel, name);
    }
    for (int i = 0; i < 5; i++) {
        sprintf(name, "pos%02d", i);
        static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x10])->PushBack(m_objects[0x9A + i]->m_sceneModel, name);
    }
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x11])->PushBack(static_cast<nw4r::g3d::ScnObj*>(m_models[0x12]), "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x11])->PushBack(m_objects[0xA2]->m_sceneModel, "pos01");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x12])->PushBack(m_objects[0xA1]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x13])->PushBack(static_cast<nw4r::g3d::ScnObj*>(m_models[0x14]), "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x13])->PushBack(m_objects[0xA6]->m_sceneModel, "pos01");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x14])->PushBack(m_objects[0xA5]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x15])->PushBack(m_objects[0xAB]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x17])->PushBack(m_objects[0xB5]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x19])->PushBack(m_objects[0xC1]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x19])->PushBack(m_objects[0xC2]->m_sceneModel, "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x18])->PushBack(static_cast<nw4r::g3d::ScnObj*>(m_models[0x19]), "pos00");
    static_cast<nw4r::g3d::ScnMdlExpand*>(m_models[0x1C])->PushBack(m_objects[0xCA]->m_sceneModel, "pos00");
}

// HYPOTHESIS: the music each exit code stops before the next scene (1 cuts it, 2 fades it out).
static const u8 s_exitBgm[0x2A] = {
    2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2,
    2, 2, 2, 2, 2, 2, 0, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0,
};

// HYPOTHESIS: the three functions below are inline (process has the code of the last one twice).
static inline void setClearColor(u8 r, u8 g, u8 b, u8 a) {
    gfFrameBuffer* buffer = gfFrameBuffer::getInstance();
    buffer->m_clearColor.r = r;
    buffer->m_clearColor.g = g;
    buffer->m_clearColor.b = b;
    buffer->m_clearColor.a = a;
}

static inline muRuleTask* createRuleTask(nw4r::g3d::ScnGroup* group, gfArchive* archive, muPanelCtrlTask* panel, int mode,
                                         int priority) {
    muRuleTask* task = new (Heaps::MenuInstance) muRuleTask(group, archive, panel, mode, priority);
    task->init();
    return task;
}

// Opens a screen: the menu of the rules is a task of its own, the others are in m_procs.
static inline void openProc(muMenuMain* scene, int proc) {
    scene->m_unk3D4 = scene->m_unk3D0;
    scene->m_unk3D0 = proc;
    if (proc == Proc_Rule) {
        scene->m_ruleTask = createRuleTask(scene->m_taskA->scene, scene->m_archiveA8, scene->m_taskC, 0, 0x17);
        scene->m_ruleTask->setStartButtonIsCancel(false);
    } else {
        scene->m_procs[proc]->init(scene->m_taskA->scene, scene->m_unk3D4);
    }
}

s32 muMenuMain::process() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0, &pad);
    if (m_exitCode != 0x2A) {
        if (--m_exitState <= 0) {
            exitScene(m_exitCode);
        }
        return 0;
    }
    muMenu::process();
    if (!m_unkAC8) {
        loadCheck();
        return 0;
    }
    if (--m_padLock < 0) {
        m_padLock = 0;
    }
    if (m_unkAAC != 0 && --m_unkAAC == 0) {
        g_gfApplication->unkD0.endKeepScreen();
        gfFrameBuffer* buffer = gfFrameBuffer::getInstance();
        m_color.r = buffer->m_clearColor.r;
        m_color.g = buffer->m_clearColor.g;
        m_color.b = buffer->m_clearColor.b;
        m_color.a = buffer->m_clearColor.a;
        setClearColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    int state;
    int result;
    if (m_unk3D0 == Proc_Rule) {
        if (m_ruleTask->m_end) {
            state = 1;
            result = 1;
        } else {
            state = 0;
        }
    } else {
        state = m_procs[m_unk3D0]->proc();
        if (state != 0) {
            result = m_procs[m_unk3D0]->m_result;
            m_padNo = muMenuController::getAButtonPushedControllerID();
            if (m_unk3D4 != Proc_None) {
                if (m_unk3D4 == Proc_Rule) {
                    m_ruleTask->removeObj();
                    m_ruleTask->exit();
                    m_ruleTask = NULL;
                    m_unk3D4 = Proc_None;
                } else {
                    m_procs[m_unk3D4]->exit();
                    m_unk3D4 = Proc_None;
                }
            }
        }
    }
    if (m_unk3D4 != Proc_None) {
        if (m_unk3D4 == Proc_Rule) {
            if (m_ruleTask->isProcessEnd()) {
                m_ruleTask->removeObj();
                m_ruleTask->exit();
                m_ruleTask = NULL;
                m_unk3D4 = Proc_None;
            }
        } else if (m_procs[m_unk3D4]->proc() == 3) {
            m_procs[m_unk3D4]->exit();
            m_unk3D4 = Proc_None;
        }
    }
    switch (state) {
    case 1:
        openProc(this, result);
        muMenuController::setAButtonPushedControllerData();
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        break;
    case 2:
        openProc(this, result);
        muMenuController::setAButtonPushedControllerData();
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        break;
    case 5:
        muMainExit(m_procs[s_unk78]->m_unk630);
        break;
    }
    return 0;
}

void muMenuMain::exitScene(int code) {
    switch (s_exitBgm[code]) {
    case 0:
        break;
    case 1:
        g_sndSystem->stopBGM(0);
        break;
    case 2:
        g_sndSystem->stopBGM(0x1E);
        break;
    }
    setClearColor(m_color.r, m_color.g, m_color.b, m_color.a);
    gfSceneManager* manager = gfSceneManager::getInstance();
    manager->unk1 = code;
    manager->processStep = 2;
    g_gfApplication->unkD0.startKeepScreen();
}

s32 muMenuMain::exit() {
    if (m_taskA != NULL) {
        m_taskA->exit();
        m_taskA = NULL;
    }
    m_taskB->exit();
    m_taskB = NULL;
    m_taskC->exit();
    m_taskC = NULL;
    for (u32 i = 0; i < 0x1D; i++) {
        delete m_procs[i];
        m_procs[i] = NULL;
    }
    for (u32 i = 0; i < 0x1E; i++) {
        m_models[i]->Destroy();
        m_models[i] = NULL;
    }
    for (u32 i = 0; i < 0xD6; i++) {
        delete m_objects[i];
        m_objects[i] = NULL;
    }
    delete m_archiveA4;
    delete m_archiveA8;
    if (m_ruleTask != NULL) {
        m_ruleTask->removeObj();
        m_ruleTask->exit();
        m_ruleTask = NULL;
    }
    return 0;
}

void muMenuMain::setModule() {
    setLoadModule("sora_menu_name.rel", false);
    setLoadModule("sora_menu_rule.rel", false);
    setLoadModule("sora_menu_sel_char_access.rel", false);
    setLoadModule("sora_menu_sel_stage.rel", false);
    setLoadModule("sora_menu_main.rel", false);
}

// MATCH-ONLY: the original calls this empty function out of line from process; MWCC removes the call without the pragma.
#pragma dont_inline on
void muMenuMain::muMainExit(u8 unk) { }
#pragma dont_inline reset
