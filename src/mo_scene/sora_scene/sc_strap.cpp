#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_scene.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_task.h>
#include <mu/mu_boot_pad.h>
#include <mu/mu_controller_operator.h>
#include <mu/mu_esrb.h>
#include <mu/mu_now_loading.h>
#include <mu/mu_strap.h>
#include <revolution/sc.h>
#include <sr/sr_common.h>
#include <types.h>

// Reads a file of the main module into the archive (no name in the map).
// Something of the main module that the scene runs once the boot is over (HYPOTHESIS: restores the video mode; no name in the map).
extern "C" void fn_80024790(void* data);
extern char lbl_804221E8[0x50];
// Starts the load of the scene of the title (module sora_scene, no name in the map).
extern "C" void fn_1_4A44(void* loader, int kind, Heaps::HeapType heap, Heaps::HeapType resHeap);

// HYPOTHESIS: the loader of the scene that follows the boot (the object at lbl_1_bss_20 is made elsewhere in the module);
// only the fields that the strap scene touches are known.
struct scStrapLoader {
    void* m_unk00;
    int m_unk04;
    void* m_unk08;
    int m_unk0C;
    u8 m_unk10[0x30 - 0x10];
    u8 m_unk30;

    // BYTES: the flag of a load kind sits at 0xF + kind, which overlaps the word at 0xC.
    bool isLoaded(int kind) { return reinterpret_cast<u8*>(this)[0xF + kind] != 0; }
};
extern scStrapLoader* lbl_1_bss_20;

// HYPOTHESIS: the value the loader starts its two lists with (8 bytes of .data, no name in the map).
// BYTES: a zero-initialized object in .data (not .bss) needs an explicit section.
#pragma section ".data" ".data"
__declspec(section ".data") static void* sEmptyLink[2] = { NULL, NULL };

// The strap scene of the boot (health and safety screens, controller notice, rating notice).
class scStrap : public gfScene {
public:
    enum Step {
        Step_Create = 0,
        Step_LoadWait = 1,
        Step_CreateData = 2,
        Step_Start = 3,
        Step_StrapReady = 4,
        Step_Strap = 5,
        Step_StrapEnd = 6,
        Step_ControllerStart = 7,
        Step_ControllerReady = 8,
        Step_Controller = 9,
        Step_ControllerEnd = 10,
        Step_EsrbStart = 11,
        Step_EsrbReady = 12,
        Step_Esrb = 13,
        Step_EsrbEnd = 14,
        Step_LoadingStart = 15,
        Step_LoadingReady = 16,
        Step_Loading = 17,
        Step_LoadingEnd = 18,
        Step_Release = 19,
        Step_Finish = 20
    };

    gfArchive* m_archive;                       // 0x08
    muStrapTask* m_strapTask;                   // 0x0C
    muControllerOperatorTask* m_controllerTask; // 0x10
    muESRBTask* m_esrbTask;                     // 0x14
    muNowLoadingTask* m_nowLoadingTask;         // 0x18
    muBootPad* m_pad;                           // 0x1C
    u8 m_language;                              // 0x20
    s32 m_result;                               // 0x24 what the sequence gets: 0 when the start button skipped the screens
    u32 m_step;                                 // 0x28
    u8 m_loadKind;                              // 0x2C

    static scStrap* create();
    scStrap(const char* name) : gfScene(name), m_archive(nullptr), m_strapTask(nullptr), m_controllerTask(nullptr), m_esrbTask(nullptr), m_nowLoadingTask(nullptr), m_pad(nullptr) { }
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    void initialize();
    void release();
};

scStrap* scStrap::create() {
    return new (Heaps::GlobalMode) scStrap("scStrap");
}

void scStrap::start() {
    m_strapTask = NULL;
    m_controllerTask = NULL;
    m_esrbTask = NULL;
    m_nowLoadingTask = NULL;
    m_pad = NULL;
    m_language = SCGetLanguage();
    m_result = 2;
    m_step = Step_Create;
    if (g_gfApplication->m_e4 >> 24 == 1) {
        m_loadKind = 1;
    } else {
        m_loadKind = 3;
    }
    scStrapLoader* loader = lbl_1_bss_20;
    loader->m_unk30 = 0;
    loader->m_unk00 = sEmptyLink[0];
    loader->m_unk04 = 0;
    loader->m_unk08 = sEmptyLink[0];
    loader->m_unk0C = 0;
}

s32 scStrap::process() {
    if (m_pad) {
        m_pad->update();
    }
    switch (m_step) {
    case Step_Create:
        initialize();
        if (!m_controllerTask) {
            g_gfHomeMenu->kill();
        }
        m_step = Step_LoadWait;
        break;
    case Step_LoadWait:
        if (m_archive->unk9) {
            m_step = Step_CreateData;
        }
        break;
    case Step_CreateData:
        if (m_strapTask) {
            m_strapTask->createData(m_archive);
        }
        if (m_controllerTask) {
            m_controllerTask->createData(m_archive);
        }
        if (m_esrbTask) {
            m_esrbTask->createData(m_archive);
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->createData(m_archive);
        }
        CameraController::getInstance()->changeInput(CameraController::MenuFixed);
        if (g_gfApplication->m_e4 >> 24 == 1) {
            m_step = Step_LoadingStart;
        } else {
            m_step = Step_Start;
        }
        break;
    case Step_Start:
        if (m_strapTask) {
            m_step = Step_StrapReady;
        } else {
            m_step = Step_ControllerStart;
        }
        break;
    case Step_StrapReady:
        g_gfApplication->unkD0.endKeepScreen();
        if (m_strapTask) {
            m_strapTask->removeModel();
        }
        if (m_controllerTask) {
            m_controllerTask->removeModel();
        }
        if (m_esrbTask) {
            m_esrbTask->removeModel();
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->removeModel();
        }
        m_strapTask->addModel();
        m_strapTask->m_state = 1;
        m_step = Step_Strap;
        break;
    case Step_Strap:
        if (m_strapTask->isNextMode() == true && m_pad->isPressStrapSkipButton() == true) {
            if (m_result != 0) {
                if (m_pad->isPressStartButton() == true) {
                    m_result = 0;
                } else {
                    m_result = 1;
                }
            }
            m_strapTask->setNextMode();
        }
        if (m_strapTask->m_state == 0xB) {
            m_step = Step_StrapEnd;
        }
        break;
    case Step_StrapEnd:
        m_step = Step_ControllerStart;
        break;
    case Step_ControllerStart:
        if (m_controllerTask) {
            m_step = Step_ControllerReady;
        } else {
            m_step = Step_EsrbStart;
        }
        break;
    case Step_ControllerReady:
        g_gfApplication->unkD0.endKeepScreen();
        if (m_strapTask) {
            m_strapTask->removeModel();
        }
        if (m_controllerTask) {
            m_controllerTask->removeModel();
        }
        if (m_esrbTask) {
            m_esrbTask->removeModel();
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->removeModel();
        }
        m_controllerTask->addModel();
        m_controllerTask->m_state = 1;
        m_step = Step_Controller;
        break;
    case Step_Controller:
        if (m_controllerTask->isNextMode() == true && m_pad->isPressBootSkipButton() == true) {
            if (m_result != 0) {
                if (m_pad->isPressStartButton() == true) {
                    m_result = 0;
                } else {
                    m_result = 1;
                }
            }
            m_controllerTask->setLastFrame();
            m_controllerTask->setNextMode();
        }
        if (m_controllerTask->m_state == 6) {
            m_step = Step_ControllerEnd;
        }
        break;
    case Step_ControllerEnd:
        m_step = Step_EsrbStart;
        break;
    case Step_EsrbStart:
        if (m_esrbTask) {
            m_step = Step_EsrbReady;
        } else {
            m_step = Step_LoadingStart;
        }
        break;
    case Step_EsrbReady:
        g_gfApplication->unkD0.endKeepScreen();
        if (m_strapTask) {
            m_strapTask->removeModel();
        }
        if (m_controllerTask) {
            m_controllerTask->removeModel();
        }
        if (m_esrbTask) {
            m_esrbTask->removeModel();
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->removeModel();
        }
        m_esrbTask->addModel();
        m_esrbTask->m_state = 1;
        m_step = Step_Esrb;
        break;
    case Step_Esrb:
        if (m_esrbTask->isNextMode() == true && m_pad->isPressBootSkipButton() == true) {
            if (m_result != 0) {
                if (m_pad->isPressStartButton() == true) {
                    m_result = 0;
                } else {
                    m_result = 1;
                }
            }
            m_esrbTask->setNextMode();
        }
        if (m_esrbTask->m_state == 0xB) {
            m_step = Step_EsrbEnd;
        }
        break;
    case Step_EsrbEnd:
        m_step = Step_LoadingStart;
        break;
    case Step_LoadingStart:
        if (m_nowLoadingTask) {
            m_step = Step_LoadingReady;
        } else {
            m_step = Step_Release;
        }
        break;
    case Step_LoadingReady:
        if (m_strapTask) {
            m_strapTask->removeModel();
        }
        if (m_controllerTask) {
            m_controllerTask->removeModel();
        }
        if (m_esrbTask) {
            m_esrbTask->removeModel();
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->removeModel();
        }
        m_nowLoadingTask->addModel();
        m_nowLoadingTask->m_state = 1;
        m_step = Step_Loading;
        g_gfHomeMenu->start();
        g_gfHomeMenu->setBan(1, 0);
        break;
    case Step_Loading:
        g_gfHomeMenu->setBan(1, 0);
        if (lbl_1_bss_20->isLoaded(m_loadKind)) {
            m_step = Step_LoadingEnd;
        }
        break;
    case Step_LoadingEnd:
        if (g_gfHomeMenu->setBan(0, 0) == true) {
            m_step = Step_Release;
        }
        break;
    case Step_Release:
        if (m_strapTask) {
            m_strapTask->removeModel();
        }
        if (m_controllerTask) {
            m_controllerTask->removeModel();
        }
        if (m_esrbTask) {
            m_esrbTask->removeModel();
        }
        if (m_nowLoadingTask) {
            m_nowLoadingTask->removeModel();
        }
        release();
        g_gfApplication->unkD0.endKeepScreen();
        m_step = Step_Finish;
        break;
    case Step_Finish: {
        fn_80024790(lbl_804221E8);
        s32 result = m_result;
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = result;
        manager->processStep = 2;
        break;
    }
    }
    if (static_cast<s32>(m_step) >= Step_StrapReady && !m_controllerTask) {
        fn_1_4A44(lbl_1_bss_20, m_loadKind, Heaps::InfoExtraResource, Heaps::MenuResource);
    }
    return 0;
}

s32 scStrap::exit() {
    return 0;
}

void scStrap::setModule() {
    setLoadModule("sora_menu_title.rel", false);
}

// Makes the tasks of the screens that the scene shows: the strap and the rating notice when the game starts
// (or after a reset), the controller notice after the strap was left out, and the sign of the loading.
void scStrap::initialize() {
    m_archive = new (Heaps::MenuInstance) gfArchive();
    if (gfSceneManager::getInstance()->m_memoryLayout == 0 || gfSceneManager::getInstance()->m_memoryLayout == -1) {
        m_strapTask = muStrapTask::create();
        m_strapTask->initialize(m_language);
    }
    if (gfSceneManager::getInstance()->m_memoryLayout == 1 || gfSceneManager::getInstance()->m_memoryLayout == -2) {
        m_controllerTask = muControllerOperatorTask::create();
        m_controllerTask->initialize();
    }
    if (gfSceneManager::getInstance()->m_memoryLayout == 0 || gfSceneManager::getInstance()->m_memoryLayout == -1) {
        m_esrbTask = muESRBTask::create();
        m_esrbTask->initialize(m_language);
    }
    if (gfSceneManager::getInstance()->m_memoryLayout == 0 || gfSceneManager::getInstance()->m_memoryLayout == -1) {
        m_nowLoadingTask = muNowLoadingTask::create();
        m_nowLoadingTask->initialize();
    }
    m_pad = new (Heaps::MenuInstance) muBootPad;
    if (m_strapTask) {
        switch (m_language) {
        case 0:
            m_archive->readFileRequest("/menu/strap/StrapJp.pac", Heaps::MenuResource, 0, false, (Heaps::HeapType)0xFF);
            break;
        case 2:
        default:
            m_archive->readFileRequest("/menu/strap/StrapEn.pac", Heaps::MenuResource, 0, false, (Heaps::HeapType)0xFF);
            break;
        case 3:
            m_archive->readFileRequest("/menu/strap/StrapFr.pac", Heaps::MenuResource, 0, false, (Heaps::HeapType)0xFF);
            break;
        case 4:
            m_archive->readFileRequest("/menu/strap/StrapSp.pac", Heaps::MenuResource, 0, false, (Heaps::HeapType)0xFF);
            break;
        }
    } else {
        m_archive->readFileRequest("/menu/controller/Controller.pac", Heaps::MenuResource, 0, false, (Heaps::HeapType)0xFF);
    }
}

void scStrap::release() {
    delete m_archive;
    m_archive = nullptr;
    if (m_strapTask) {
        m_strapTask->release();
        m_strapTask->exit();
        m_strapTask = nullptr;
    }
    if (m_controllerTask) {
        m_controllerTask->release();
        m_controllerTask->exit();
        m_controllerTask = nullptr;
    }
    if (m_esrbTask) {
        m_esrbTask->release();
        m_esrbTask->exit();
        m_esrbTask = nullptr;
    }
    if (m_nowLoadingTask) {
        m_nowLoadingTask->release();
        m_nowLoadingTask->exit();
        m_nowLoadingTask = nullptr;
    }
    delete m_pad;
    m_pad = nullptr;
}
