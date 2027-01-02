#include <gf/gf_application.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/menu.h>
#include <mu/mu_vc_trial.h>
#include <revolution/vi.h>
#include <snd/snd_bgm.h>
#include <string.h>
#include <sr/sr_common.h>
#include <types.h>

// Starts a title of the Virtual Console (main module): its identifier and how long the trial lasts.
extern "C" void VC_launch__FPCci(const char* titleId, int playSec);

// HYPOTHESIS: a variable that nothing reads (the name is a guess). Its empty string is the first string of the unit,
// ahead of the identifiers below.
static const char* s_defaultTitleId = "";

// The identifiers of the titles of the vault (the same order as the titles of the menu; the empty ones have no trial).
static const char* s_titleIds[16] = {"HBDE", "HA9E", "HA8E", "HBIE", "HBAE", "HBCE", "HBEE", "HBGE",
                                     "HBFE", "HBBE", "",     "",     "",     "HBLE", "HBKE", ""};
static const char** s_titleIdTable = s_titleIds;

// The scene of the Virtual Console trial (module sora_scene): a menu scene that runs the task of the trial menu of
// sora_menu_main.rel (HYPOTHESIS: the trial is picked from the list of games in the main menu).
class scVCTrial : public muMenu {
public:
    u8 m_unk350[0x35C - 0x350];
    muVCTrialTask* m_task;              // 0x35C

    scVCTrial(const char* name) : muMenu(name), m_task(NULL) { }
    static scVCTrial* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
};
static_assert(sizeof(scVCTrial) == 0x360, "Class is wrong size!");

scVCTrial* scVCTrial::create() {
    return new (Heaps::GlobalMode) scVCTrial("scVCTrial");
}

void scVCTrial::setModule() {
    setLoadModule("sora_menu_main.rel", false);
}

// Whether a bit of the "hide" flags of the save data is set.
static inline bool isBitOn(u32* words, int bit) {
    if (words[bit / 32] & (1 << (bit % 32))) {
        return true;
    }
    return false;
}

// Starts the Home Button menu and the trial menu. When the console was started by the trial of the first title (the
// boot parameters of the Virtual Console launch), the menu starts on it. Five titles are unlocked during play: each
// has an "unlocked" and a "played" entry in the "hide" flags of the save data (two bits per entry).
void scVCTrial::start() {
    g_gfHomeMenu->start();
    int startTitle = -1;
    gfApplication* app = g_gfApplication;
    if ((app->m_e4 >> 24) == 1) {
        if (app->m_bootParam.m_arg0 != NULL) {
            char id[8];
            memcpy(id, &app->m_bootParam.m_data[1], 4);
            id[4] = 0;
            if (strcmp(s_titleIdTable[0], id) == 0) {
                startTitle = 0;
            }
            app->m_bootParam.m_arg0 = NULL;
        }
        g_gfApplication->m_e4 &= 0x00FFFFFF;
        lbl_805A01D8->playBGM(0x2A, 1, 0);
    }
    u32* hide = (u32*)g_GameGlobal->getHideEtcAppFlag();
    bool avail8 = isBitOn(hide, 3 * 2);
    bool isNew8 = !isBitOn(hide, 12 * 2);
    bool avail14 = isBitOn(hide, 4 * 2);
    bool isNew14 = !isBitOn(hide, 13 * 2);
    bool avail2 = isBitOn(hide, 5 * 2);
    bool isNew2 = !isBitOn(hide, 14 * 2);
    bool avail6 = isBitOn(hide, 6 * 2);
    bool isNew6 = !isBitOn(hide, 15 * 2);
    bool avail7 = isBitOn(hide, 7 * 2);
    bool isNew7 = !isBitOn(hide, 16 * 2);
    muVCTrialTask::Param param = {{{1}, {1}, {0}, {1}, {1}, {1}, {0}, {0}, {0}, {1}, {1}, {1}, {1}, {1}, {0}, {1}}};
    param.m_titleFlags[2].m_isAvailable = avail2;
    param.m_titleFlags[2].m_isNew = isNew2;
    param.m_titleFlags[6].m_isAvailable = avail6;
    param.m_titleFlags[6].m_isNew = isNew6;
    param.m_titleFlags[7].m_isAvailable = avail7;
    param.m_titleFlags[7].m_isNew = isNew7;
    param.m_titleFlags[8].m_isAvailable = avail8;
    param.m_titleFlags[8].m_isNew = isNew8;
    param.m_titleFlags[14].m_isAvailable = avail14;
    param.m_titleFlags[14].m_isNew = isNew14;
    param.m_title = startTitle;
    muVCTrialTask* task = muVCTrialTask::create(&param);
    if (m_task != NULL) {
        m_task->exit();
    }
    m_task = task;
}

// When the menu has a title picked, the screen goes black and the trial of the title starts.
s32 scVCTrial::process() {
    muVCTrialTask* task = m_task;
    if (task->m_isEnd == 1) {
        int title = task->m_selected;
        if (title == -1) {
            gfSceneManager* mgr = gfSceneManager::getInstance();
            mgr->unk1 = 0;
            mgr->processStep = 2;
        } else {
            int playSec = task->getPlaySec(title);
            VISetBlack(1);
            VIFlush();
            VIWaitForRetrace();
            VC_launch__FPCci(s_titleIdTable[title], playSec);
        }
    }
    return 0;
}

s32 scVCTrial::exit() {
    if (m_task != NULL) {
        m_task->exit();
    }
    m_task = NULL;
    return 0;
}
