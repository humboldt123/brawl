#define MU_STAGE_EDIT_UI_SETTING_NUM_U32 // BYTES: this unit uses the whole word that getSettingDataNum returns

#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <ec/ec_mgr.h>
#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <if/if_stgedit_mngr.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mu/mu_stage_edit_ui.h>
#include <snd/snd_system.h>
#include <st/loader/st_loader_info_stage_edit.h>
#include <st/loader/st_loader_player.h>
#include <st/loader/st_loader_stage.h>
#include <st/operator/st_operator_rule_edit_protocol.h>
#include <st_stageedit/st_stageedit.h>
#include <types.h>

// HYPOTHESIS: the names of the local types and of their members; the bits and offsets follow the code of this unit and of stEdit.
union stEditBlockDesc {
    u32 m_desc;
    struct {
        u32 m_cell : 8;
        u32 m_width : 3;
        u32 m_height : 3;
        u32 m_mdlWidth : 3;
        u32 m_mdlHeight : 3;
        u32 m_category : 2;
        u32 m_type : 4;
        u32 m_mirror : 1;
        u32 m_variant : 2;
        u32 m_shape : 3;
    };
};
static_assert(sizeof(stEditBlockDesc) == 4, "Union is wrong size!");

// HYPOTHESIS: the whole saved level; stEditSaveData (st_stageedit.h) is the part of it that the stage reads.
struct stEditSaveFile {
    int m_magic;
    u32 m_commentOffset;
    u32 m_thumbnailOffset;
    u32 m_thumbnailSize;
    u32 m_blockOffset;
    u8 m_theme;
    u8 m_size;
    u8 m_blockCount;
    u8 m_isWidescreen;
    u16 m_bgm;
    u16 unk1A;
    wchar_t m_name[18];
    float m_startPos[8][2];
    stEditBlockDesc m_blocks[252];
    u8 m_thumbnail[0x2000];
    wchar_t m_comment[22];
};
static_assert(offsetof(stEditSaveFile, m_startPos) == 0x40, "Start position offset");
static_assert(offsetof(stEditSaveFile, m_thumbnail) == 0x470, "Thumbnail offset");
static_assert(offsetof(stEditSaveFile, m_comment) == 0x2470, "Comment offset");

// HYPOTHESIS: what the editor is created with (size, theme, ?, number of parts, name, comment, music); scEditMenu passes the same record.
struct muStageEditUIParam {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    const char* unk10;
    const char* unk14;
    int unk18;
};

// HYPOTHESIS: byte 0x3E of gmPlayerInitData, whose second bit has no name there.
struct PadFlags {
    u8 unk7 : 1;
    u8 unk6 : 1;
    u8 : 6;
};

extern IfStgeditMngr* lbl_805A0350;
extern gfKeepFrameBuffer* lbl_805A0008;

extern "C" {
// HYPOTHESIS: the parameters of these functions; fn_5_0 is the constructor of muStageEditUI, fn_5_1123C returns the start positions.
muStageEditUI* fn_5_0(void* self, gfArchive* archive, muStageEditUIParam* param, muStageEditUI::Unk110* parts);
float (*fn_5_1123C(muStageEditUI* ui))[2];
void fn_27_22FD24(stEdit* stage);
void fn_27_23087C(stEdit* stage);
void fn_8002F9E8(int, u32, u32* size, void* heap, void**, void** buffer, GXTexObj* texture);
void fn_8010F940(IfStgeditMngr* mngr);
void fn_8010F950(IfStgeditMngr* mngr, u32 playerNo);
void fn_8011058C(gmGlobalModeMelee* mode);
}

// HYPOTHESIS: camera distance and camera height by level size, the category of each hundred of a part id, the first part id of
// each category, and the top left corner of the grid by level size.
float lbl_27_data_4F778[3] = { 250.0f, 350.0f, 450.0f };
float lbl_27_data_4F784[3] = { 25.0f, 35.0f, 45.0f };
u16 lbl_27_data_4F790[12] = { 0, 0, 0, 0, 1, 0, 0, 2, 2, 3, 0, 0 };
u16 lbl_27_data_4F7A8[4] = { 0, 400, 700, 900 };
float lbl_27_data_4F7B0[3][2] = { { -20.0f, 16.0f }, { -28.0f, 20.0f }, { -36.0f, 28.0f } };

// HYPOTHESIS: turns the parts of the editor into block descriptors.
extern "C" void fn_27_24F820(u32 count, const muStageEditUI::Unk110* parts, stEditBlockDesc* desc) {
    for (u32 i = 0; i < count; i++, parts++, desc++) {
        desc->m_desc = 0;
        u32 row = parts->unk14;
        u32 col = parts->unk10;
        u32 id = parts->unk00;
        desc->m_cell = col + row * 18;
        u32 num = id % 1000;
        desc->m_category = lbl_27_data_4F790[num / 100];
        desc->m_type = (num - lbl_27_data_4F7A8[lbl_27_data_4F790[num / 100]]) / 10;
        desc->m_mirror = id;
        int shape = parts->unk0C;
        desc->m_shape = shape;
        int width = parts->unk18;
        int height = parts->unk1C;
        switch (shape) {
        case 1:
            width -= 2;
            height -= 2;
            break;
        case 2:
            width -= 2;
            height -= 1;
            break;
        case 3:
            height -= 2;
            break;
        case 4:
            width -= 2;
            break;
        case 5:
            height -= 1;
            break;
        }
        desc->m_width = width;
        desc->m_height = height;
        desc->m_mdlWidth = (u32)(0.001f + width / parts->unk2C.m_x);
        desc->m_mdlHeight = (u32)(0.001f + height / parts->unk2C.m_y);
        desc->m_variant = parts->unk04;
    }
}

// HYPOTHESIS: turns block descriptors into parts for the editor.
extern "C" void fn_27_24FA44(u32 theme, u32 size, u32 count, const stEditBlockDesc* desc, muStageEditUI::Unk110* parts) {
    if (size >= 3) {
        size = 0;
    }
    float originX = lbl_27_data_4F7B0[size][0];
    float originY = lbl_27_data_4F7B0[size][1];
    for (u32 i = 0; i < count; i++, desc++, parts++) {
        u32 id = lbl_27_data_4F7A8[desc->m_category] + desc->m_mirror + desc->m_type * 10;
        if (desc->m_category != 3) {
            id += theme * 1000;
        }
        parts->unk00 = id;
        parts->unk04 = desc->m_variant;
        parts->unk08 = desc->m_mirror;
        parts->unk0C = desc->m_shape;
        u32 height = desc->m_height;
        u32 width = desc->m_width;
        u32 cell = desc->m_cell;
        int col = cell % 18;
        int row = cell / 18;
        parts->unk10 = col;
        parts->unk14 = row;
        switch (desc->m_shape) {
        case 1:
            width += 2;
            height += 2;
            break;
        case 2:
            width += 2;
            height += 1;
            break;
        case 3:
            height += 2;
            break;
        case 4:
            width += 2;
            break;
        case 5:
            height += 1;
            break;
        }
        parts->unk18 = width;
        parts->unk1C = height;
        if (desc->m_shape == 2 || desc->m_shape == 5) {
            if ((desc->m_height & 1) == 0) {
                row++;
            }
        }
        parts->unk20.m_x = originX + 2.0f * (int)((desc->m_width & 1) + col * 2);
        parts->unk20.m_y = originY + -2.0f * (int)((desc->m_height & 1) + row * 2);
        parts->unk20.m_z = 0.0f;
        parts->unk2C.m_x = (float)desc->m_width / (float)desc->m_mdlWidth;
        parts->unk2C.m_y = (float)desc->m_height / (float)desc->m_mdlHeight;
        parts->unk2C.m_z = 1.0f;
    }
}

stOperatorRuleEditProtocol::stOperatorRuleEditProtocol() {
    unkCC = 0;
    unkD0 = 0;
    unkD4 = 0;
    m_state = 0;
    unkD8 = 0;
    unkDC = 0;
    unkE0 = 0;
    unkE4 = 0;
    unkE8 = 0;
    unkEC = 0;
    unk1FC = 0;
    unkF8 = 0;
    unkFC = 0;
    unk100 = 0;
    unk104 = 0;
    unk108 = false;
    unkF0 = 100.0f;
    unkF4 = 1000.0f;
    memset(unk12C, 0, sizeof(unk12C));
}

stOperatorRuleEditProtocol::~stOperatorRuleEditProtocol() {
    if (unkF8) {
        gfHeapManager::free(unkF8);
        unkF8 = 0;
    }
    if (unkFC) {
        gfHeapManager::free(unkFC);
        unkFC = 0;
    }
    if (unk100) {
        gfHeapManager::free(unk100);
        unk100 = 0;
    }
    if (unk104) {
        gfHeapManager::free(unk104);
        unk104 = 0;
    }
}

void stOperatorRuleEditProtocol::renderXlu() {
    if (unk108) {
        unk108 = false;
        void* heap = gfHeapManager::getHeap(Heaps::StageResource);
        u32 size = 0;
        fn_8002F9E8(2, 0x2000, &size, heap, &unk100, &unk104, &unk10C);
        stEditSaveFile* save = (stEditSaveFile*)g_GameGlobal->m_stageEditData;
        memset(save->m_thumbnail, 0, sizeof(save->m_thumbnail));
        memset(save->m_blocks, 0, sizeof(save->m_blocks));
        if (unk104) {
            memcpy(save->m_thumbnail, unk104, size);
            save->m_thumbnailOffset = offsetof(stEditSaveFile, m_thumbnail);
            save->m_thumbnailSize = size;
            save->m_isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
            if (unk104) {
                gfHeapManager::free(unk104);
                unk104 = 0;
            }
        }
    }
}

// HYPOTHESIS: the original has these five as inline functions: both allocators repeat the count check of their caller, createStage
// is expanded in two functions, and the registers of the callers follow the parameters and locals. The names are guesses.
inline void* stOperatorRuleEditProtocol::allocParts(u32 count) {
    if (unkF8) {
        gfHeapManager::free(unkF8);
        unkF8 = 0;
    }
    if (count == 0) {
        return 0;
    }
    unkF8 = gfHeapManager::alloc(Heaps::StageResource, count * sizeof(muStageEditUI::Unk110), 0x20);
    return unkF8;
}

inline stEditBlockDesc* stOperatorRuleEditProtocol::allocBlocks(u32 count) {
    if (unkFC) {
        gfHeapManager::free(unkFC);
        unkFC = 0;
    }
    if (count == 0) {
        return 0;
    }
    unkFC = static_cast<stEditBlockDesc*>(gfHeapManager::alloc(Heaps::StageResource, count * sizeof(stEditBlockDesc), 0x20));
    return unkFC;
}

inline void stOperatorRuleEditProtocol::createStage() {
    muStageEditUI::Unk110* parts = unkD4->getSettingData();
    u32 count = unkD4->getSettingDataNum();
    stEdit* stage = static_cast<stEdit*>(g_Stage);
    stage->initStageBlocks();
    if (count != 0) {
        stEditBlockDesc* blocks = allocBlocks(count);
        fn_27_24F820(count, parts, blocks);
        stage->createStageBlocks(count, &blocks->m_desc);
        stage->setItemPosition();
    }
    stage->enableBg(false);
    stage->setScene((u8)unkE4);
}

inline void stOperatorRuleEditProtocol::startStage() {
    stEdit* stage = static_cast<stEdit*>(g_Stage);
    stage->startGimmickSE();
    stage->enableGimmickBlocks();
    // HYPOTHESIS: the original passes one more argument, a zero that stEdit::setPlayerStartRestartPos ignores.
    stage->setPlayerStartRestartPos(fn_5_1123C(unkD4));
    gfCameraManager* manager = gfCameraManager::getManager();
    if (manager) {
        Vec3f pos;
        stage->getFighterStartPos(&pos, 0);
        gfCamera* camera = manager->getCamera(0);
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_targetPos = pos;
        camera->unkFA.m_mask |= 2;
        pos.m_z += unkF0;
        camera->m_centerPos = pos;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask |= 0x40;
        camera->m_fovScale = 1.0f;
        camera->calc();
    }
}

inline void stOperatorRuleEditProtocol::endTest() {
    stEdit* stage = static_cast<stEdit*>(g_Stage);
    fn_27_22FD24(stage);
    stage->disableBg();
    if (unk1FC) {
        unk1FC->removeEntity();
    }
    m_loaderPlayer->removeEntity();
    g_ecMgr->killEffectGroup(0, 0, true, true, 0);
    g_cmAIController->unk94_10 = 0;
}

void stOperatorRuleEditProtocol::processBegin() {
    switch (m_state) {
    case 1: {
        stEditSaveFile* save = (stEditSaveFile*)g_GameGlobal->m_stageEditData;
        gfArchive* archive;
        muStageEditUI* ui;
        muStageEditUI::Unk110* parts = 0;
        const char* name = 0;
        const char* comment = 0;
        unkE4 = save->m_theme;
        unkE8 = save->m_size;
        unkEC = save->m_bgm;
        u32 count = save->m_blockCount;
        if (count != 0) {
            parts = static_cast<muStageEditUI::Unk110*>(allocParts(count));
            fn_27_24FA44(unkE4, unkE8, count, save->m_blocks, parts);
        }
        if (save->m_name[0] != 0) {
            Message::utf16to8(unk16A, save->m_name);
            name = unk16A;
        }
        if (save->m_comment[0] != 0) {
            Message::utf16to8(unk1AB, save->m_comment);
            comment = unk1AB;
        }
        muStageEditUIParam param;
        param.unk00 = unkE8;
        param.unk04 = unkE4;
        param.unk0C = count;
        param.unk10 = name;
        param.unk14 = comment;
        param.unk18 = (u16)unkEC;
        param.unk08 = 0;
        archive = static_cast<stEdit*>(m_loaderStage->getStage())->m_fileData;
        ui = static_cast<muStageEditUI*>(operator new(sizeof(muStageEditUI), Heaps::MenuInstance));
        if (ui != 0) {
            ui = fn_5_0(ui, archive, &param, parts);
        }
        ui->init();
        unkD4 = ui;
        stEdit* stage = static_cast<stEdit*>(g_Stage);
        unkF0 = 160.0f;
        unkF4 = stage->getCameraParamDistanceMax();
        if (static_cast<u32>(g_sndSystem->getBGMId()) != 0x270F) {
            g_sndSystem->playBGM(0x270F, 0, true);
        }
        if (unk1FC) {
            unk1FC->removeEntity();
        }
        m_state = 2;
        break;
    }
    case 2:
        switch (unkD4->m_exitRequest) {
        case 0:
        case 1:
            break;
        case 3:
            if (unkD4) {
                fn_27_2506D4();
            }
            break;
        case 2:
            if (unkD4) {
                switch (unkD8) {
                case 0:
                    if (unkD4->getSettingDataNum() == 0) {
                        unkD4->setTestEnd();
                    } else {
                        unkEC = ((stEditSaveFile*)g_GameGlobal->m_stageEditData)->m_bgm;
                        g_sndSystem->stopBGM(0);
                        g_sndSystem->playBGM(unkEC, 0, true);
                        fn_27_250468();
                        CameraController::getInstance()->changeInput(CameraController::AI);
                        g_cmAIController->unk94_10 = 1;
                        g_cmAIController->unk95_80 = 1;
                        unkE0 = 0;
                        static_cast<stEdit*>(g_Stage)->setCameraParamDistance(unkF0, unkF4);
                        unkD8 = 1;
                    }
                    break;
                case 1:
                    unkD8 = 2;
                    break;
                case 2:
                    fn_27_23087C(static_cast<stEdit*>(g_Stage));
                    m_loaderPlayer->entryEntity();
                    unkD8 = 3;
                    break;
                case 3:
                    fn_8010F940(lbl_805A0350);
                    if (getPadProxy(1)) {
                        chengeCameraType(1);
                    } else if (getPadProxy(2)) {
                        chengeCameraType(2);
                    }
                    if (getPadProxy(3)) {
                        endTest();
                        unkD8 = 4;
                        // HYPOTHESIS: the original's fourth parameter is a bool: its zero is the one that clears unk94_10,
                        // which MWCC reuses for bool, u8 and u16 arguments but not for int.
                        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                    }
                    break;
                case 4:
                    unkD8 = 0;
                    g_sndSystem->stopBGM(0);
                    g_sndSystem->playBGM(0x270F, 0, true);
                    unkD4->setTestEnd();
                    break;
                }
            }
            break;
        case 5:
            unkD4->exit();
            m_state = 3;
            break;
        }
        break;
    case 3:
        if (unkF8) {
            gfHeapManager::free(unkF8);
            unkF8 = 0;
        }
        if (unkFC) {
            gfHeapManager::free(unkFC);
            unkFC = 0;
        }
        if (unk100) {
            gfHeapManager::free(unk100);
            unk100 = 0;
        }
        if (unk104) {
            gfHeapManager::free(unk104);
            unk104 = 0;
        }
        m_state = 4;
        break;
    }
}

void stOperatorRuleEditProtocol::fn_27_250468() {
    createStage();
    startStage();
    int playerNo = g_GameGlobal->m_setRule->m_ctrlNamePlayerNo;
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    mode->m_playersInitData[0].m_padNo = playerNo + 1;
    mode->m_playersInitData[0].m_controllerNo = playerNo + 1;
    mode->m_playersInitData[0].m_0x3E_7 = 1;
    ((PadFlags*)&mode->m_playersInitData[0]._0x3C[2])->unk6 = 0;
    mode->m_playersInitData[0].m_nameIndex = 0x78;
    for (int i = 1; i < 4; i++) {
        mode->m_playersInitData[i].m_controllerNo = 0;
        mode->m_playersInitData[i].m_padNo = 0;
    }
    fn_8011058C(mode);
    if (unk1FC) {
        unk1FC->m_isVisible = true;
        unk1FC->m_isVisibleZoomHelp = true;
        unk1FC->entryEntity();
        if (lbl_805A0350) {
            fn_8010F950(lbl_805A0350, playerNo);
        }
    }
}

void stOperatorRuleEditProtocol::fn_27_2506D4() {
    switch (unkDC) {
    case 0: {
        if (unk100) {
            gfHeapManager::free(unk100);
            unk100 = 0;
        }
        if (unk104) {
            gfHeapManager::free(unk104);
            unk104 = 0;
        }
        createStage();
        stEdit* stage = static_cast<stEdit*>(g_Stage);
        stage->setPlayerStartRestartPos(fn_5_1123C(unkD4));
        CameraController::getInstance()->changeInput(CameraController::AI);
        g_cmAIController->unk94_10 = 0;
        gfCameraManager* manager = gfCameraManager::getManager();
        if (manager) {
            Vec3f pos(0.0f, 0.0f, 0.0f);
            gfCamera* camera = manager->getCamera(0);
            camera->m_transformFlag.m_mask = 0x43;
            camera->m_targetPos = pos;
            camera->unkFA.m_mask |= 2;
            pos.m_y += lbl_27_data_4F784[unkE8];
            pos.m_z += lbl_27_data_4F778[unkE8];
            camera->m_centerPos = pos;
            camera->m_rot.m_z = 0.0f;
            camera->unkFA.m_mask |= 0x40;
            camera->m_fovScale = 1.0f;
            camera->calc();
        }
        unkDC++;
        break;
    }
    case 1:
        unk108 = true;
        unkDC++;
        break;
    case 2: {
        fn_27_23087C(static_cast<stEdit*>(g_Stage));
        stEditSaveFile* save = (stEditSaveFile*)g_GameGlobal->m_stageEditData;
        u32 count = unkD4->getSettingDataNum();
        save->m_blockOffset = offsetof(stEditSaveFile, m_blocks);
        save->m_blockCount = count;
        stEditBlockDesc* blocks = unkFC;
        for (u32 i = 0; i < count; i++) {
            save->m_blocks[i] = blocks[i];
        }
        save->m_magic = *(int*)"ED01"; // BYTES: copied as one word
        save->m_commentOffset = offsetof(stEditSaveFile, m_comment);
        stEdit* stage = static_cast<stEdit*>(g_Stage);
        for (u32 i = 0; i < 4; i++) {
            Vec3f pos;
            stage->getFighterStartPos(&pos, i);
            save->m_startPos[i][0] = pos.m_x;
            save->m_startPos[i][1] = pos.m_y;
            save->m_startPos[i + 4][0] = 0.0f;
            save->m_startPos[i + 4][1] = 0.0f;
        }
        stage = static_cast<stEdit*>(g_Stage);
        fn_27_22FD24(stage);
        stage->disableBg();
        unkD4->setStageThumbnail(&unk10C);
        lbl_805A0008->endKeepScreen();
        unkD4->setSaveProcess();
        unkDC = 0;
        break;
    }
    }
}

void stOperatorRuleEditProtocol::chengeCameraType(int type) {
    if (type == 1) {
        if (unkE0 == 0) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            return;
        }
        g_sndSystem->playSE(static_cast<SndID>(0x1D94), -1, 0, 0, -1);
        unkE0 = 0;
    } else {
        if (unkE0 == 1) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            return;
        }
        g_sndSystem->playSE(static_cast<SndID>(0x1D95), -1, 0, 0, -1);
        unkE0 = 1;
    }
    if (g_Stage) {
        if (unkE0 == 0) {
            static_cast<stEdit*>(g_Stage)->setCameraParamDistance(unkF0, unkF4);
            g_cmAIController->unk95_80 = 0;
        } else {
            static_cast<stEdit*>(g_Stage)->setCameraParamDistance(lbl_27_data_4F778[unkE8], 1000.0f);
            g_cmAIController->unk95_80 = 0;
        }
    }
}

bool stOperatorRuleEditProtocol::getPadProxy(int type) {
    gfPadStatus pad;
    for (int i = 0; i < 8; i++) {
        g_gfPadSystem->getSysPadStatus(i, &pad);
        if (pad.m_error == 0) {
            switch (type) {
            case 1:
                switch (pad.m_controllerType) {
                case gfPadType::GCC:
                case gfPadType::WII_CLASSIC:
                    if (pad.m_buttonsPressedThisFrame.bits & 0x20) return true;
                    break;
                case gfPadType::WIIMOTE:
                    if ((pad.m_buttonsCurrentFrame2.bits & 0x80000) &&
                        (pad.m_buttonsPressedThisFrame.bits & 8)) return true;
                    break;
                case gfPadType::NUNCHUK:
                    if (pad.m_buttonsPressedThisFrame.bits & 8) return true;
                    break;
                }
                break;
            case 2:
                switch (pad.m_controllerType) {
                case gfPadType::GCC:
                case gfPadType::WII_CLASSIC:
                    if (pad.m_buttonsPressedThisFrame.bits & 0x40) return true;
                    break;
                case gfPadType::WIIMOTE:
                    if ((pad.m_buttonsCurrentFrame2.bits & 0x80000) &&
                        (pad.m_buttonsPressedThisFrame.bits & 4)) return true;
                    break;
                case gfPadType::NUNCHUK:
                    if (pad.m_buttonsPressedThisFrame.bits & 4) return true;
                    break;
                }
                break;
            case 3:
                if (pad.m_buttonsPressedThisFrame.bits & 0x1000) {
                    g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = i;
                    return true;
                }
                break;
            }
        }
    }
    return false;
}

bool stOperatorRuleEditProtocol::isEnd() {
    return m_state == 4;
}

void stOperatorRuleEditProtocol::startOperator() {
    m_state = 1;
}
