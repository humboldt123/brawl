#include <cm/cm_camera_controller.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/menu.h>
#include <it/it_manager.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_prize_wnd.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <sc/sc_prize_info.h>
#include <sr/sr_common.h>
#include <string.h>
#include <types.h>

// Makes the prize window of the main module (the arguments are the model file, the texts, the scene group, ...).
extern "C" gfTask* fn_800C001C(void* resFile, void* msgData, void* group, int unk, void* unk2, int unk3);

// An entry of the prize list of the window: the number of the prize and whether it is shown.
// HYPOTHESIS: the names follow how the window uses the entries.
struct scPrizeEntry {
    int m_id;
    int m_shown;
    scPrizeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scPrizeEntry s_prizeHidden(0xFF, 0);
static scPrizeEntry s_prizeShown(0xFF, 1);

// HYPOTHESIS: the entry that the prize window takes (muPrizeWndEntry has the same four words), written the way each kind needs it.
struct scPrizeWndEntry {
    int m_kind;
    int m_unk4;
    union {
        u16 m_shortId;
        int m_id;
    };
    union {
        u8 m_flag;
        int m_word;
    };
};

// Makes the window look up the word of a prize of the last kind (the table of the main module), and closes the list.
extern "C" void fn_800C1B20(muPrizeWndTask* task, scPrizeWndEntry* entry);
extern "C" void fn_800C07D0(muPrizeWndTask* task);

scPrizeInfo* scPrizeInfo::create() {
    return new (Heaps::GlobalMode) scPrizeInfo();
}

scPrizeInfo::scPrizeInfo()
    : muMenu("scPrizeInfo"), m_step(0), m_root(NULL), m_buf364(NULL), m_buf368(NULL), m_task(NULL), m_numPrizes(0) {
    m_unk440 = 0;
    m_unk444 = 0;
    m_unk448 = 1;
    m_unk44A = 1;
    m_unk44C = 0x26F9;
    m_unk450 = 9;
    m_unk454 = 0;
    m_buf364 = NULL;
    memset(m_prizes, 0, sizeof(m_prizes));
}

void scPrizeInfo::start() {
    m_unk440 = 0;
    m_root = MenuRoot::create("prizeInfoMenuRoot", 0x100, NULL);
    u32 wide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    m_files[2].readRequest(wide ? "/menu/defaultcamera/characterselectWide.brres" : "/menu/defaultcamera/characterselect.brres",
                           Heaps::MenuResource, 0, 0);
    m_files[0].readRequest("/menu/cmnwindow/prize_wnd.brres", Heaps::MenuResource, 0, 0);
    m_files[1].readRequest("/menu/msg/info.msbin", Heaps::MenuResource, 0, 0);
    m_step = 0;
    m_task = NULL;
    CameraController::getInstance()->changeInput(CameraController::MenuFixed);
}

s32 scPrizeInfo::exit() {
    g_gfApplication->unkD0.startKeepScreen();
    if (m_task != NULL) {
        m_task->exit();
        m_task = NULL;
    }
    if (m_root != NULL) {
        m_root->exit();
        m_root = NULL;
    }
    if (m_buf364 != NULL) {
        gfHeapManager::free(m_buf364);
        m_buf364 = NULL;
    }
    if (m_buf368 != NULL) {
        gfHeapManager::free(m_buf368);
        m_buf368 = NULL;
    }
    for (int i = 0; i < 3; i++) {
        m_files[i].cancelRequest();
    }
    return 0;
}

// TODO(match): 83.6%, the code is the same but the saved registers rotate: the target keeps the list pointer and the index in r30/r31
// (this in r29, the kinds 0..4 in r24..r28); ours puts this in r31.
void scPrizeInfo::setupPrizes() {
    scPrizeListEntry* prizes = m_prizes;
    for (int i = 0; i < m_numPrizes; i++, prizes++) {
        switch (prizes->m_kind) {
        case 0: {
            muPrizeWndTask* task = static_cast<muPrizeWndTask*>(m_task);
            scPrizeWndEntry entry;
            u16 id = prizes->m_shortId;
            entry.m_kind = 0;
            entry.m_shortId = id;
            int bgm = 0x75;
            if ((id >= 0x5D && id <= 0x7B) || (id >= 0x17F && id <= 0x18A)) {
                bgm = 0x76;
            }
            task->setBgmID(bgm, reinterpret_cast<muPrizeWndEntry*>(&entry));
            task->appendPrizeList(reinterpret_cast<muPrizeWndEntry*>(&entry));
            break;
        }
        case 1: {
            muPrizeWndTask* task = static_cast<muPrizeWndTask*>(m_task);
            scPrizeWndEntry entry;
            entry.m_kind = 1;
            entry.m_shortId = prizes->m_shortId;
            task->setBgmID(0x77, reinterpret_cast<muPrizeWndEntry*>(&entry));
            task->appendPrizeList(reinterpret_cast<muPrizeWndEntry*>(&entry));
            break;
        }
        case 2: {
            muPrizeWndTask* task = static_cast<muPrizeWndTask*>(m_task);
            scPrizeWndEntry entry;
            entry.m_kind = 2;
            entry.m_id = prizes->m_id;
            entry.m_flag = prizes->m_flag != 0;
            task->setBgmID(0x79, reinterpret_cast<muPrizeWndEntry*>(&entry));
            task->appendPrizeList(reinterpret_cast<muPrizeWndEntry*>(&entry));
            break;
        }
        case 3: {
            muPrizeWndTask* task = static_cast<muPrizeWndTask*>(m_task);
            scPrizeWndEntry entry;
            int id = prizes->m_id;
            entry.m_kind = 3;
            entry.m_id = id;
            task->setBgmID(id, reinterpret_cast<muPrizeWndEntry*>(&entry));
            task->appendPrizeList(reinterpret_cast<muPrizeWndEntry*>(&entry));
            break;
        }
        case 4: {
            muPrizeWndTask* task = static_cast<muPrizeWndTask*>(m_task);
            scPrizeWndEntry entry;
            int id = prizes->m_id;
            entry.m_kind = 4;
            entry.m_id = id;
            fn_800C1B20(task, &entry);
            task->setBgmID(id, reinterpret_cast<muPrizeWndEntry*>(&entry));
            task->appendPrizeList(reinterpret_cast<muPrizeWndEntry*>(&entry));
            break;
        }
        }
    }
    fn_800C07D0(static_cast<muPrizeWndTask*>(m_task));
}

s32 scPrizeInfo::process() {
    switch (m_step) {
    case 0:
        if (isAllReady()) {
            m_step = 2;
        }
        break;
    case 1:
        m_step = 2;
        break;
    case 2: {
        void* firstArg = NULL;
        m_root->attachScnAnm(&m_files[2]);
        m_files[2].release();
        nw4r::g3d::ResFile resFile(static_cast<void*>(NULL));
        void* buffer;
        if (m_files[0].getReturnStatus() == 0x15) {
            buffer = NULL;
        } else {
            buffer = m_files[0].getBuffer();
            m_files[0].release();
        }
        if (buffer != NULL) {
            resFile = nw4r::g3d::ResFile(buffer);
            nw4r::g3d::ResFile::Init(&resFile);
        }
        m_buf364 = resFile.ptr();
        void* buffer1;
        if (m_files[1].getReturnStatus() == 0x15) {
            buffer1 = NULL;
        } else {
            buffer1 = m_files[1].getBuffer();
            m_files[1].release();
        }
        m_buf368 = buffer1;
        void** list = *reinterpret_cast<void***>(reinterpret_cast<u8*>(itManager::getInstance()) + 0x14B8);
        if (list != NULL) {
            firstArg = list[1];
        }
        m_task = fn_800C001C(&m_buf364, m_buf368, m_root->scene, 1, firstArg, 10);
        setupPrizes();
        g_gfApplication->unkD0.endKeepScreen();
        m_step = 3;
        break;
    }
    case 3:
        if (*reinterpret_cast<int*>(reinterpret_cast<u8*>(m_task) + 0x10C) == 5) {
            gfSceneManager* mgr = gfSceneManager::getInstance();
            mgr->unk1 = 0;
            mgr->processStep = 2;
        }
        break;
    }
    return 0;
}
