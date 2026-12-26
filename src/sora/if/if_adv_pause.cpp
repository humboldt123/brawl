#include <gf/gf_pad_status.h>
#include <snd/snd_system.h>
#include <gf/gf_pad_system.h>
#include <if/if_adv_pause.h>
#include <if/if_snap_save.h>
#include <gm/gm_global.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <string.h>
#include <types.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_photo.h>
#include <gf/gf_application.h>
#include <gf/gf_task_scheduler.h>
#include <if/if_adv_radar.h>
#include <revolution/OS.h>

extern IfAdvRadar* lbl_805A0348[2];

// muMenuController::getControllerID (the map name); the adventure menus call it by this stand-in name.
extern "C" int fn_800BA3D8(muMenuController* controller);
// cmPhotoController::setMode (the map name); the figure display calls it by this stand-in name.
extern "C" void fn_800A8DA8(cmPhotoController* controller, int mode);

// HYPOTHESIS: the buttons of a controller type in the photo mode: the one that takes the photo and the one that shows the
// guide.
enum PhotoButton {
    PhotoButton_Decide = 0,
    PhotoButton_Guide = 1,
    PhotoButton_Num
};
struct PhotoButtons {
    u32 m_buttons[PhotoButton_Num];
};
static const PhotoButtons s_photoButtons[4] = {
    { 0x10, 0x200 },
    { 0xC000, 0x200 },
    { 0x200000, 0x400000 },
    { 0x100, 0x40000 },
};
// HYPOTHESIS: the functions of the photo steps: the first one starts the step, the second one returns the next step.
struct PhotoStep {
    void (*m_init)(IfAdvPause* pause);
    s32 (*m_main)(IfAdvPause* pause);
};
static const PhotoStep s_photoSteps[3] = {
    { IfAdvPause::photoStepNoneInit, NULL },
    { IfAdvPause::photoStepCameraMoveInit, IfAdvPause::photoStepCameraMoveMain },
    { IfAdvPause::photoStepSnapSaveInit, IfAdvPause::photoStepSnapSaveMain },
};

static inline gmAdvData::PadInfo getPadInfo() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (advData != NULL) {
        return advData->m_padInfo[0];
    }
    gmAdvData::PadInfo none;
    none.m_flag.m_isSet = false;
    none.m_padNo = -1;
    return none;
}

static inline s32 getPadNo() {
    gmAdvData::PadInfo pad = getPadInfo();
    return pad.m_padNo;
}

static inline gfPadStatus getPadStatus() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(getPadNo(), &status);
    return status;
}

static inline int getControllerType() {
    gfPadStatus status;
    status = getPadStatus();
    return status.m_controllerType;
}

// BYTES: the free blocks stay unset (the original stores a register that nothing wrote), and the loops of a single pass
// leave their branches behind.
inline void IfAdvPause::updateSubMediaState() {
    s32 status;
    u32 free;
    for (int i = 0; i < 1; i++) {
        if (i == 0) {
            status = 1;
            break;
        }
    }
    m_media[1].m_status = status;
    m_media[1].m_free = free;
}

inline void IfAdvPause::updateMediaFreeState() {
    u32 free;
    s32 status;
    for (int i = 0; i < 1; i++) {
        switch (i) {
        case 0:
            free = 0x80;
            status = 0;
            break;
        }
    }
    m_media[0].m_status = status;
    m_media[0].m_free = free;
}

inline int IfAdvPause::isMediaReady(int media) {
    int ready = false;
    if (m_media[media].m_status == 0 && m_media[media].m_free >= 1) {
        ready = true;
    }
    return ready;
}

inline void IfAdvPause::openNotice(int msgId) {
    unk138 = fn_800BEEB8(1, unk13C, msgId, &unk10C, unk110, 0x11, 0, Heaps::InfoInstance, Heaps::InfoInstance, 1, 1, unk134);
}

inline void IfAdvPause::closeNotice() {
    if (unk138 != NULL) {
        unk138->exit();
        unk138 = NULL;
    }
}

// HYPOTHESIS: 3 for yes, 4 for no, 0 while the window is open.
inline int IfAdvPause::selectNotice() {
    u32 pressed = unk20.m_pressed;
    int result = 0;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(fn_800BA3D8(&unk20), &status);
    if (pressed & 1) {
        unk1C = 1;
    }
    if (pressed & 2) {
        unk1C = 0;
    }
    if ((status.m_buttonsPressedThisFrame.bits & 0x100) || (status.m_buttonsPressedThisFrame.bits & 0x1000)) {
        result = 4;
        if (unk1C) {
            result = 3;
        }
        unk1C = 0;
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x200) {
        result = 4;
        unk1C = 0;
    }
    return result;
}

IfAdvPause* IfAdvPause::create(int arg1, int arg2) {
    return new (Heaps::System) IfAdvPause(arg1, arg2);
}

IfAdvPause::IfAdvPause(int arg1, int arg2)
    : unk0(0), unk4(0), unk14(0), unk18(0), unk1C(0),
      unk108(NULL), unk128(0), unk12C(NULL), unk138(0), unk13C(NULL),
      unk140(0), unk144(0), unk145(1) {
    for (int i = 0; i < 3; i++) {
        unk8[i] = 0;
    }
    fn_800B96E8(&unk20, 0);
    unkC8 = 0;
    unk0 = arg2;
    int count = 0;
    unk8[count++] = 0;
    if (arg1) {
        unk8[count++] = 1;
    }
    unk8[count++] = 2;
    unk14 = count;
    for (int i = 0; i < 7; i++) {
        unkE8[i] = NULL;
    }
    unk110 = NULL;
    m_media[0].m_status = 0;
    m_media[0].m_free = 0;
    m_media[1].m_status = 0;
    m_media[1].m_free = 0;
    unk114 = 0;
    unk130 = 3;
    unk134 = 0;
}

IfAdvPause::~IfAdvPause() {
    for (int i = 0; i < 7; i++) {
        if (unkE8[i] != NULL) {
            delete unkE8[i];
            unkE8[i] = NULL;
        }
    }
    if (unk110 != NULL) {
        unk110->Destroy();
        unk110 = NULL;
    }
    if (unk12C != NULL) {
        unk12C->exit();
        unk12C = NULL;
    }
    if (unk138 != NULL) {
        unk138->exit();
        unk138 = NULL;
    }
}

void IfAdvPause::startPause() {
    drawCameraGuide(0);
    unk4 = 0;
    unk18 = 0;
    fn_800B96E8(&unk20, (u8)getPadNo());
    CameraController* camera = static_cast<CameraController*>(gfTaskScheduler::getInstance()->getTask("Camera"));
    unk130 = camera->m_currentControllerKind;
    unk134 = getPadNo();
    updateSubMediaState();
    updateMediaFreeState();
    float frame;
    if (isMediaReady(0) || isMediaReady(1)) {
        frame = 0.0f;
    } else {
        frame = 1.0f;
    }
    unkE8[0]->setFrameVisible(frame);
    gfPadStatus status;
    status = getPadStatus();
    unk114 = 1;
    MuObject* object = unkE8[0];
    if (unk144 == 0) {
        object->changeNodeAnimNIf("PauseAdvNml0000_TopN__0");
    } else {
        object->changeNodeAnimNIf("PauseAdvNml0000_TopN__1");
    }
    object->setFrameNode(0.0f);
    object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    object->changeClrAnimNIf("PauseAdvNml0000_TopN__1");
    object->setFrameMatCol(0.0f);
    object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    object->setFrameVisible(0.0f);
    if (lbl_805A0348[0] != NULL) {
        lbl_805A0348[0]->show();
    }
    g_sndSystem->playSE(static_cast<SndID>(0x22), -1, 0, 0, -1);
    unk147 = 0;
    unk145 = 1;
}

void IfAdvPause::exitPause() {
    OSReport("PauseExit\n");
    unk147 = 0;
    unk110->Remove(unkE8[0]->m_sceneModel);
    if (unk12C != NULL) {
        unk12C->exit();
        unk12C = NULL;
    }
    CameraController* camera = static_cast<CameraController*>(gfTaskScheduler::getInstance()->getTask("Camera"));
    camera->changeInput(static_cast<CameraController::Kind>(unk130));
    if (lbl_805A0348[0] != NULL) {
        lbl_805A0348[0]->hide();
    }
}

void IfAdvPause::photoMain() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(fn_800BA3D8(&unk20), &status);
    s32 photoStep = unk114;
    if (s_photoSteps[photoStep].m_main != NULL) {
        unk114 = s_photoSteps[photoStep].m_main(this);
    }
    if (unk114 != photoStep) {
        if (s_photoSteps[unk114].m_init != NULL) {
            s_photoSteps[unk114].m_init(this);
        }
    }
    if (unk114 == 1 && (status.m_buttonsCurrentFrame2.bits & 0x1000)) {
        unk147 = 1;
        OSReport("photo start\n");
    }
}

s32 IfAdvPause::main() {
    s32 result = 0;
    fn_800B9984(&unk20);
    s32 step = unk4;
    switch (step) {
    case 0: {
        int selection;
        int state = topMenuMain(&selection);
        unk110->Insert(unk110->sceneItemsCount, unkE8[0]->m_sceneModel);
        drawCameraGuide(0);
        if (state == 1) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            if (selection == 0) {
                CameraController* camera = static_cast<CameraController*>(gfTaskScheduler::getInstance()->getTask("Camera"));
                unk130 = camera->m_currentControllerKind;
                camera->changeInput(CameraController::Photo);
                cmPhotoController* controller = dynamic_cast<cmPhotoController*>(camera->m_currentController);
                controller->setSeamless(true);
                fn_800A8DA8(controller, 2);
            }
            unk110->Remove(unkE8[0]->m_sceneModel);
            if (selection == 0) {
                unk4 = 4;
            }
            if (selection == 1) {
                unk4 = 3;
                openNotice(1);
            }
            if (selection == 2) {
                unk4 = 2;
                openNotice(2);
            }
        }
        if (state == 2) {
            result = 1;
        }
        break;
    }
    case 1: {
        int select = selectNotice();
        if (select == 4) {
            unk147 = 1;
            result = 3;
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            closeNotice();
        }
        if (select == 3) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            unk4 = 7;
            closeNotice();
        }
        break;
    }
    case 2: {
        int select = selectNotice();
        if (select == 4) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            unk4 = 0;
            unk110->Insert(unk110->sceneItemsCount, unkE8[0]->m_sceneModel);
            closeNotice();
        }
        if (select == 3) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            if (unk0) {
                unk4 = 1;
                closeNotice();
                openNotice(0);
            } else {
                unk147 = 1;
                result = 3;
                closeNotice();
            }
        }
        break;
    }
    case 3: {
        int select = selectNotice();
        if (select == 4) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            unk4 = 0;
            unk110->Insert(unk110->sceneItemsCount, unkE8[0]->m_sceneModel);
            closeNotice();
        }
        if (select == 3) {
            unk147 = 1;
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            result = 2;
            closeNotice();
        }
        break;
    }
    case 4:
        photoMain();
        break;
    case 5:
    case 6:
        break;
    case 7:
        result = 4;
        break;
    }
    if (lbl_805A0348[0] != NULL && unk4 != step) {
        if (unk4 == 0) {
            lbl_805A0348[0]->show();
        } else {
            lbl_805A0348[0]->hide();
        }
    }
    return result;
}

int IfAdvPause::topMenuMain(int* out) {
    gfPadStatus status;
    u32 pressed = unk20.m_trigger;
    g_gfPadSystem->getSysPadStatus(fn_800BA3D8(&unk20), &status);
    s32 old = unk18;
    if ((pressed & 1) && old > 0) {
        if (unk144 != 0) {
            unk18 = unk18 - 1;
        } else if (unk18 == 0 || unk18 == 2) {
            unk18 = unk18 - 2;
        }
    }
    if (pressed & 2) {
        s32 index = unk18;
        if (index < unk14 - 1) {
            if (unk144 != 0) {
                unk18 = index + 1;
            } else if (index == 0 || index == 2) {
                unk18 = unk18 + 2;
            }
        }
    }
    if (old != unk18) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    }
    MuObject* object = unkE8[0];
    unk140 = unk140 + 1;
    if (unk140 == 30) {
        unk140 = 0;
    }
    object->changeClrAnimNIf("PauseAdvNml0000_TopN__1");
    object->setFrameMatCol((float)unk140);
    object->setFrameVisible((float)unk18);
    if (status.m_buttonsPressedThisFrame.bits & 0x100) {
        *out = unk8[unk18];
        return 1;
    }
    if (9.0f == object->m_modelAnim->m_anmObjChrRes->GetFrame()) {
        u32 buttons = unk20.m_pressed;
        if ((buttons & 0x200) || (buttons & 0x1000)) {
            OSReport("topMenuMain Start\n");
            unk147 = 1;
            g_gfApplication->setPause(0, 0);
            return 2;
        }
    }
    return 0;
}

// HYPOTHESIS: shared model table layout follows IfStgedit's UnkModelNodeInfo.
struct UnkModelNodeInfo {
    const char* m_name;
    u8 unk4;
    u8 unk5;
    u8 unk6;
};

// The models of the pause menu and of the camera guides (one for each kind of controller).
static const UnkModelNodeInfo s_menuNodes[1] = {
    { "PauseAdvNml0000_TopN", 0, 0, 16 },
};
static const UnkModelNodeInfo s_guideNodes[5] = {
    { "PauseAdvCam0000_TopN", 2, 2, 16 },
    { "PauseAdvCam0001_TopN", 3, 3, 16 },
    { "PauseAdvCam0002_TopN", 4, 4, 16 },
    { "PauseAdvCam0003_TopN", 5, 5, 16 },
    { "PauseAdvCam0004_TopN", 6, 6, 16 },
};

// The buttons that reset the camera of the photo mode, by controller type.
static const u32 s_resetButtons[4] = { 0x1160, 0xD100, 0x1340, 0x11210 };

void IfAdvPause::drawCameraGuide(int visible) {
    MuObject* object;
    for (int i = 2; i < 7; i++) {
        unk110->Remove(unkE8[i]->m_sceneModel);
    }
    if (visible) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(fn_800BA3D8(&unk20), &status);
        int index;
        switch (status.m_controllerType) {
        case 0: index = 2; break;
        case 1: index = 3; break;
        case 3: index = 4; break;
        case 2: index = 5; break;
        default: index = 6; break;
        }
        object = unkE8[index];
        unk110->Insert(unk110->sceneItemsCount, object->m_sceneModel);
        int ready = false;
        if (m_media[0].m_status == 0 && m_media[0].m_free >= 1) {
            ready = true;
        }
        if (ready) {
            goto available;
        }
        {
            int ready2 = false;
            if (m_media[1].m_status == 0 && m_media[1].m_free >= 1) {
                ready2 = true;
            }
            if (!ready2) {
                goto unavailable;
            }
        }
    available:
        object->setFrameVisible(0.0f);
        return;
    unavailable:
        object->setFrameVisible(1.0f);
    }
}

void IfAdvPause::createObjResFile(const void* nodeInfo, s32 nodeCount, nw4r::g3d::ResFile* resFile) {
    int num;
    int i;
    int j;
    const UnkModelNodeInfo* info = static_cast<const UnkModelNodeInfo*>(nodeInfo);
    MuObject* object;
    for (i = 0; i < nodeCount; i++, info++) {
        num = 1;
        if (info->unk4 < info->unk5) {
            num = info->unk5 - info->unk4 + 1;
        }
        for (j = 0; j < num; j++) {
            object = MuObject::create(resFile, info->m_name, info->unk6, NULL, Heaps::InfoInstance);
            unkE8[info->unk4 + j] = object;
            char animName[0x40];
            strcpy(animName, info->m_name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// nw4r::g3d::ScnGroup::Construct (the map name); other files call it by this stand-in name.
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);

void IfAdvPause::createModel(nw4r::g3d::ResFile* resFile1, nw4r::g3d::ResFile* resFile2) {
    createObjResFile(s_menuNodes, 1, resFile1);
    createObjResFile(s_guideNodes, 5, resFile2);
    unk110 = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::InfoInstance), NULL, 7);
}

void IfAdvPause::destroyModel() {
    for (int i = 0; i < 7; i++) {
        if (unkE8[i] != NULL) {
            delete unkE8[i];
            unkE8[i] = NULL;
        }
    }
    if (unk110 != NULL) {
        unk110->Destroy();
        unk110 = NULL;
    }
}

void IfAdvPause::photoStepNoneInit(IfAdvPause* pause) {
    nw4r::g3d::ScnGroup* group = pause->unk110;
    while (group->sceneItemsCount != 0) {
        if (group->sceneItemsCount != 0) {
            group->Remove((u32)(group->sceneItemsCount - 1));
        }
    }
}

void IfAdvPause::photoStepCameraMoveInit(IfAdvPause* pause) {
    pause->updateSubMediaState();
    pause->updateMediaFreeState();
    float frame;
    if (pause->isMediaReady(0) || pause->isMediaReady(1)) {
        frame = 0.0f;
    } else {
        frame = 1.0f;
    }
    pause->unkE8[0]->setFrameVisible(frame);
    getControllerType();
}

static inline u32 getPhotoButton(int button) {
    int type = getControllerType();
    if (type == 4) {
        return 0;
    }
    return s_photoButtons[type].m_buttons[button];
}

static inline bool isPhotoButtonOnEdge(int button) {
    u32 mask = getPhotoButton(button);
    if (mask == 0) {
        return false;
    }
    gfPadStatus status;
    status = getPadStatus();
    return (status.m_buttonsPressedThisFrame.bits & mask) != 0;
}

inline bool IfAdvPause::isReset() {
    gfPadStatus status;
    status = getPadStatus();
    int type = getControllerType();
    if (type == 4) {
        return false;
    }
    u32 mask = s_resetButtons[type];
    if ((mask & status.m_buttonsCurrentFrame2.bits) == mask) {
        unk128 = 1;
        return true;
    }
    return false;
}

s32 IfAdvPause::photoStepCameraMoveMain(IfAdvPause* pause) {
    CameraController* camera = static_cast<CameraController*>(gfTaskScheduler::getInstance()->getTask("Camera"));
    pause->updateSubMediaState();
    if (pause->isReset()) {
        OSReport("RESET!\n");
        return pause->unk114;
    }
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(camera->m_currentController);
    gfPadStatus status = getPadStatus();
    controller->updateControl(&status, false);
    if ((pause->isMediaReady(0) || pause->isMediaReady(1)) && isPhotoButtonOnEdge(PhotoButton_Decide)) {
        g_sndSystem->playSE(static_cast<SndID>(4), -1, 0, 0, -1);
        memset(controller->unk14, 0, sizeof(controller->unk14));
        return 2;
    }
    if (isPhotoButtonOnEdge(PhotoButton_Guide)) {
        pause->unk145 = !pause->unk145;
    }
    pause->drawCameraGuide(pause->unk145);
    return pause->unk114;
}

void IfAdvPause::photoStepSnapSaveInit(IfAdvPause* pause) {
    pause->unk12C = IfSnapSaveTask::create(&pause->unk104, &pause->unk10C, pause->unk108, pause->unk110, 1,
        Heaps::InfoInstance, Heaps::MenuInstance, Heaps::Network);
    pause->drawCameraGuide(0);
}

s32 IfAdvPause::photoStepSnapSaveMain(IfAdvPause* pause) {
    if (pause->unk12C->getState() != 0) {
        pause->unk12C->exit();
        pause->unk12C = NULL;
        return 1;
    }
    return pause->unk114;
}
