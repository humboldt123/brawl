#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <gf/gf_task.h>
#include <gf/gf_3d_scene.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <mt/mt_prng.h>
#include <snd/snd_system.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <gf/gf_file_io_handle.h>
#include <ut/ut_list.h>
#include <mu/mu_msg.h>
#include <gm/gm_global.h>
#include <if/if_simple_result_task.h>
#include <gf/gf_application.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <revolution/GX/GXTexture.h>
#include <types.h>
#include <gm/gm_result_info.h>
#include <stdio.h>
#include <string.h>

// The animation descriptors point at writable node names. The coin task changes the
// suffix of the last one. The model and message strings between them share this data pool.
char lbl_8045AF88[] = "ItrSimpleClear0001_TopN__0";
MuAnimNameData lbl_8045AFA4 = {0, 99, 0, lbl_8045AF88, 17};
char lbl_8045AFB8[] = "ItrSimpleClear0002_TopN__0";
char lbl_8045AFD4[] = "ItrSimpleClear0002_TopN__1";
static MuAnimNameData lbl_8045AFF0[] = {
    {0, 99, 0, lbl_8045AFB8, 17}, {0, 60, 1, lbl_8045AFD4, 17}
};
char lbl_8045B018[] = "ItrSimpleClear0010_TopN__0";
char lbl_8045B034[] = "ItrSimpleClear0010_TopN__1";
static MuAnimNameData lbl_8045B050[] = {
    {0, 99, 0, lbl_8045B018, 17}, {0, 60, 1, lbl_8045B034, 17}
};
char lbl_8045B078[] = "ItrSimpleClear0012_TopN__0";
char lbl_8045B094[] = "ItrSimpleClear0012_TopN__1";
static MuAnimNameData lbl_8045B0B0[] = {
    {0, 99, 0, lbl_8045B078, 1}, {0, 60, 1, lbl_8045B094, 1}, {0, 0, 0, lbl_8045B078, 3}
};

extern "C" void fn_8002F4B4(Heaps::HeapType heap, GXTexObj* texture, void** buffer);

// What a camera file name ends with. HYPOTHESIS: an inline function of a header in the original (its strings are weak data).
inline const char* getCameraSuffix(u8 isWidescreen) {
    return isWidescreen ? "Wide.brres" : ".brres";
}

ifSimpleResultTask::ifSimpleResultTask()
    : gfTask("ifSimpleResultTask", static_cast<gfTask::Category>(0x12), 14, 6, true), m_state(State_Loading),
      m_step(Step_Start), m_frame(0), m_stepFrame(0), m_isAllClear(false), m_isSkipped(false), m_shownTargets(0),
      m_screenBuffer(NULL) {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    m_isBonusStage = result->m_unk1370 == 0xFFFF;
    m_isAllClear = result->m_unk136C;
    m_totalScore = result->m_playersResultInfo[0].m_unk23C;
    m_stageScore = 0;
    if (!m_isBonusStage) {
        m_timeScore = result->m_playersResultInfo[0].m_unk240 * 100;
        m_hitScore = result->m_playersResultInfo[0].m_unk244 * 100;
    } else {
        m_timeScore = result->m_playersResultInfo[0].m_unk240 * 100;
        m_hitScore = 0;
    }
    m_timeScoreStep = static_cast<int>(m_timeScore) / 10;
    m_hitScoreStep = static_cast<int>(m_hitScore) / 10;
    for (u32 i = 0; i < 2; i++) {
        int padNo = static_cast<u8>(g_GameGlobal->m_modeMelee->m_playersInitData[i].m_controllerNo) - 1;
        if (padNo < 0) {
            m_padNos[i] = -1;
        } else {
            m_padNos[i] = padNo;
        }
    }
    u32 oldCoins = result->m_playersResultInfo[0].m_unk238;
    result->m_playersResultInfo[0].m_unk238 = oldCoins + result->m_playersResultInfo[0].m_unk234;
    m_numCoins = result->m_playersResultInfo[0].m_unk238 / 10 - oldCoins / 10;
    m_totalCoins = result->m_playersResultInfo[0].m_unk238;
    m_stageCoins = result->m_playersResultInfo[0].m_unk234;
    m_numTargets = result->m_playersResultInfo[0].m_unk248;

    muObjProcessTask* processTask = m_processTask = muObjProcessTask::create(Heaps::MenuInstance);
    processTask->m_objs = m_objects;
    processTask->m_count = 75;
    m_coinTask = NULL;
    for (u32 i = 0; i < 75; i++) {
        m_objects[i] = NULL;
    }
    for (u32 i = 0; i < 2; i++) {
        m_expands[i] = NULL;
    }
    fn_8002F4B4(Heaps::MenuInstance, &m_screenTexture, &m_screenBuffer);
    m_coinSound = -1;

    utility::Path path;
    utility::Path cameraPath;
    cameraPath.m_str[0] = 0;
    strcat(cameraPath.m_str, "/menu/defaultcamera/CharacterSelect");
    path = cameraPath;
    strcat(path.m_str, getCameraSuffix(g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen));
    m_cameraRes.request(path.m_str, Heaps::MenuInstance, 0);
    m_clearRes.request("/menu/intro/clear/clear.brres", Heaps::MenuInstance, 0);
    m_msgFile.request("/menu/msg/simple_result.msbin", Heaps::MenuInstance, 0);
    m_soundGroup = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0xD5), 0x1A, true);
}

// HYPOTHESIS: name; a score from 0 to 999999999.
static inline int clampScore(int score) {
    int positive = score > 0 ? score : 0;
    return positive < 999999999 ? positive : 999999999;
}

void ifSimpleResultTask::processAnim() {
    bool isPressed = false;
    for (u32 i = 0; i < 2; i++) {
        if (m_padNos[i] != 0xFFFFFFFF) {
            gfPadStatus pad;
            g_gfPadSystem->getSysPadStatus(m_padNos[i], &pad);
            pad.clamp();
            if (pad.m_buttonsPressedThisFrame.bits & (gfPadButtons::Start | gfPadButtons::B | gfPadButtons::A)) {
                isPressed = true;
                break;
            }
        }
    }
    if (m_state != State_Loading) {
        m_frame++;
        m_stepFrame++;
        if (m_frame == 35 && !m_isSkipped) {
            m_coinTask = ifSimpleResCoinTask::create(m_objects, m_numCoins);
            m_coinSound = g_sndSystem->playSE(static_cast<SndID>(0x1EF8), -1, 0, 0, -1);
        }
    }
    g_gfSceneRoot->layerUpdateFrame(gfSceneRoot::Layer_Info);
    MuObject* scoreBoard = m_objects[6];
    if (scoreBoard != NULL && !scoreBoard->isNodeAnimFinished()) {
        bool isOpening = strcmp(scoreBoard->getNodeAnimName(), "ItrSimpleClear0012_TopN__0") == 0;
        if (!isOpening || scoreBoard->m_modelAnim->m_anmObjChrRes->GetFrame() > 30.0f) {
            if (isPressed) {
                goto skip;
            }
        }
    }
    switch (m_step) {
    case Step_Start:
        m_step = Step_Load;
    case Step_Load:
        if (utility::Loader::isLoadFinish() && g_sndSystem->isFinishLoad1(0xD5)) {
            m_state = State_Running;
            initMdlData();
            if (g_GameGlobal->m_resultInfo->m_unk136C) {
                g_sndSystem->playBGM(0x26FE, 0, true);
            } else {
                g_sndSystem->playBGM(0x2705, 0, true);
            }
            m_step = Step_EndKeepScreen;
        }
        break;
    case Step_EndKeepScreen:
        g_gfApplication->unkD0.endKeepScreen();
        m_step = Step_ShowScoreBoard;
        break;
    case Step_ShowScoreBoard:
        if (m_objects[6]->m_modelAnim->getFrame() < 20.0f) {
            break;
        }
        m_stepFrame = 0;
        m_expands[0]->PushBack(m_objects[4]->m_scnMdl, "pos00");
        m_objects[1]->m_scnMdl->DetachFromParent();
        m_step = Step_SlideTitle;
        break;
    case Step_SlideTitle: {
        Vec3f trans(2.05f * m_stepFrame, 0.0f, 0.0f);
        m_objects[0]->setTrans(&trans);
        if (m_stepFrame < 10) {
            break;
        }
        m_stepFrame = 0;
        m_step = Step_ShowTotalBoard;
        break;
    }
    case Step_ShowTotalBoard:
        if (m_objects[6]->m_modelAnim->getFrame() < 70.0f) {
            break;
        }
        m_stepFrame = 0;
        m_expands[0]->PushBack(m_objects[4]->m_scnMdl, "pos00");
        m_objects[1]->m_scnMdl->DetachFromParent();
        m_step = Step_AddCoins;
        break;
    case Step_AddCoins:
        if (m_stepFrame <= 10) {
            m_stageScore += m_timeScoreStep;
        }
        if (m_stepFrame > 15 && m_stepFrame <= 25) {
            m_stageScore += m_hitScoreStep;
        }
        if (m_stepFrame < 15) {
            printScore(true, false);
        } else {
            printScore(true, true);
        }
        if (!m_objects[6]->isNodeAnimFinished()) {
            break;
        }
        m_stepFrame = 0;
        m_step = Step_OpenBonus;
        break;
    case Step_OpenBonus:
        if (m_frame < 99) {
            break;
        }
        m_objects[3]->setAnimName(&lbl_8045AFF0[1], true);
        m_objects[5]->setAnimName(&lbl_8045B050[1], true);
        if (m_isBonusStage || m_isAllClear) {
            m_shownTargets = 0;
            m_objects[6]->setAnimName(&lbl_8045B0B0[1], true);
            m_step = Step_WaitBonus;
            break;
        }
        goto resolve;
    case Step_WaitBonus:
        if (m_objects[6]->m_modelAnim->getFrame() >= 20.0f) {
            if (m_isBonusStage && m_numTargets > 0) {
                goto countTargets;
            } else {
                goto resolve;
            }
        }
        break;
    countTargets:
        m_stepFrame = 0;
        m_objects[8]->changeAnimN(0, 3, true, false);
        g_sndSystem->playSE(static_cast<SndID>(0x23), -1, 0, 0, -1);
        m_step = Step_CountBonus;
        break;
    case Step_CountBonus:
        if (!m_objects[8]->isNodeAnimFinished()) {
            break;
        }
        g_sndSystem->playSE(static_cast<SndID>(0x23), -1, 0, 0, -1);
        if (m_shownTargets < m_numTargets - 2) {
            m_shownTargets++;
            resolveTargetBonus(m_shownTargets);
            m_objects[8]->changeAnimN(m_shownTargets, 3, true, false);
            break;
        }
    resolve:
        m_stepFrame = 0;
        resolveAllBonus();
        printScore(true, true);
        m_step = Step_AddTotal;
        break;
    case Step_AddTotal:
        m_totalScore = clampScore(m_totalScore + m_stageScore / 120);
        printScore(true, true);
        if (!isPressed && m_stepFrame < 120) {
            break;
        }
    skip:
        m_stepFrame = 0;
        resolveAllBonus();
        m_totalScore = clampScore(m_stageScore + g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk23C);
        printScore(true, true);
        if (m_coinSound != 0xFFFFFFFF) {
            g_sndSystem->stopSE(static_cast<s32>(m_coinSound), 0);
            m_coinSound = -1;
        }
        m_isSkipped = true;
        m_step = Step_WaitButton;
        break;
    case Step_WaitButton:
        if (!isPressed) {
            break;
        }
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        g_sndSystem->stopBGM(30);
        g_sndSystem->resumeClear();
        m_objects[5]->setFrameFlg(0.0f, 0x11);
        m_step = Step_End;
        break;
    case Step_End:
        g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk23C = m_totalScore;
        g_gfApplication->unkD0.startKeepScreen();
        m_state = State_End;
        break;
    }
}

static inline void clearInfoLayer() {
    nw4r::g3d::ScnGroup* group = g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4;
    while (group->sceneItemsCount != 0) {
        if (group->sceneItemsCount != 0) {
            group->Remove((u32)(group->sceneItemsCount - 1));
        }
    }
}

ifSimpleResultTask::~ifSimpleResultTask() {
    if (m_coinSound != 0xFFFFFFFF) {
        g_sndSystem->stopSE(static_cast<s32>(m_coinSound), 0);
    }
    clearInfoLayer();
    for (u32 i = 0; i < 2; i++) {
        if (m_expands[i] != NULL) {
            m_expands[i]->Destroy();
            m_expands[i] = NULL;
        }
    }
    for (u32 i = 0; i < 75; i++) {
        if (m_objects[i] != NULL) {
            delete m_objects[i];
            m_objects[i] = NULL;
        }
    }
    g_gfSceneRoot->removeInfoCamResAnm();
    delete m_bonusMsg;
    delete m_scoreMsg;
    m_processTask->exit();
    m_processTask = NULL;
    if (m_coinTask != NULL) {
        m_coinTask->exit();
        m_coinTask = NULL;
    }
    if (m_screenBuffer != NULL) {
        gfHeapManager::free(m_screenBuffer);
    }
}

bool ifSimpleResultTask::isEnd() {
    return m_state == State_End;
}

extern "C" char* lbl_8045B674[19];

void ifSimpleResultTask::printScore(bool isTimeEnd, bool isHitEnd) {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    m_bonusMsg->printf(0, "%d", m_stageScore);
    if (result->m_gameMode == 4) {
        m_bonusMsg->printIndex(1, 8, m_msgFile.m_handle.getBuffer());
    } else if (isTimeEnd) {
        m_bonusMsg->printf(1, "%d", m_timeScore);
    } else {
        m_bonusMsg->printf(1, "%d%s%d", m_timeScore / 100, lbl_8045B674[16], 100);
    }
    if (m_isBonusStage) {
        m_bonusMsg->printIndex(2, 8, m_msgFile.m_handle.getBuffer());
    } else if (isHitEnd) {
        m_bonusMsg->printf(2, "%d", m_hitScore);
    } else {
        m_bonusMsg->printf(2, "%d%s%d", m_hitScore / 100, lbl_8045B674[16], 100);
    }
    m_scoreMsg->printf(0, "%d", m_totalScore);
}

void ifSimpleResultTask::initMdlData() {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    m_objects[0] = MuObject::create(&m_clearRes, "ItrSimpleClear0000_TopN", 16, NULL, Heaps::MenuInstance);
    m_objects[1] = MuObject::create(&m_clearRes, "ItrSimpleClear0030_TopN", 16, NULL, Heaps::MenuInstance);
    m_objects[2] = MuObject::create(&m_clearRes, "ItrSimpleClear0001_TopN", 17, NULL, Heaps::MenuInstance);
    if (result->m_unk136C) {
        m_objects[3] = MuObject::create(&m_clearRes, "ItrSimpleClear0003_TopN", 18, NULL, Heaps::MenuInstance);
        m_objects[5] = MuObject::create(&m_clearRes, "ItrSimpleClear0011_TopN", 22, NULL, Heaps::MenuInstance);
        for (u32 i = 0; i < 2; i++) {
            sprintf(const_cast<char*>(lbl_8045AFF0[i].m_name), "ItrSimpleClear0003_TopN__%d", i);
            sprintf(const_cast<char*>(lbl_8045B050[i].m_name), "ItrSimpleClear0011_TopN__%d", i);
        }
    } else {
        m_objects[3] = MuObject::create(&m_clearRes, "ItrSimpleClear0002_TopN", 18, NULL, Heaps::MenuInstance);
        m_objects[5] = MuObject::create(&m_clearRes, "ItrSimpleClear0010_TopN", 22, NULL, Heaps::MenuInstance);
        for (u32 i = 0; i < 2; i++) {
            sprintf(const_cast<char*>(lbl_8045AFF0[i].m_name), "ItrSimpleClear0002_TopN__%d", i);
            sprintf(const_cast<char*>(lbl_8045B050[i].m_name), "ItrSimpleClear0010_TopN__%d", i);
        }
    }
    m_objects[4] = MuObject::create(&m_clearRes, "ItrSimpleClear0004_TopN", 19, NULL, Heaps::MenuInstance);
    m_objects[6] = MuObject::create(&m_clearRes, "ItrSimpleClear0012_TopN", 22, NULL, Heaps::MenuInstance);
    m_objects[7] = MuObject::create(&m_clearRes, "ItrSimpleClear0020_TopN", 20, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < 64; i++) {
        m_objects[i + 11] = MuObject::create(&m_clearRes, "ItrSimpleClear0021_TopN", 21, NULL, Heaps::MenuInstance);
    }

    u32 size;
    nw4r::g3d::ResAnmScn camera(NULL);
    camera = m_cameraRes.GetResAnmScn(0);
    camera.Bind();
    g_gfSceneRoot->setInfoCamResAnm(&camera);

    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    int capacities[] = { 2, 2 };
    int bases[] = { 0, 6 };
    for (u32 i = 0; i < 2; i++) {
        m_expands[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, capacities[i], m_objects[bases[i]]->m_scnMdl);
    }
    m_expands[0]->PushBack(m_objects[2]->m_scnMdl, "pos00");
    if (m_isBonusStage) {
        m_objects[8] = MuObject::create(&m_clearRes, "ItrSimpleClear0015_TopN", 23, NULL, Heaps::MenuInstance);
        m_objects[8]->changeAnimN(0, 4, false, false);
        m_objects[8]->setFrameTex(result->m_unk1374);
        m_expands[1]->PushBack(m_objects[8]->m_scnMdl, "pos00");
    }
    if (m_isBonusStage || m_isAllClear) {
        m_objects[9] = MuObject::create(&m_clearRes, "ItrSimpleClear0013_TopN", 23, NULL, Heaps::MenuInstance);
        m_expands[1]->PushBack(m_objects[9]->m_scnMdl, "pos00");
    }
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    sceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_expands[0]));
    sceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_expands[1]));
    sceneRoot->add(gfSceneRoot::Layer_Info, m_objects[1]->m_scnMdl);
    sceneRoot->add(gfSceneRoot::Layer_Info, m_objects[3]->m_scnMdl);
    sceneRoot->add(gfSceneRoot::Layer_Info, m_objects[5]->m_scnMdl);
    m_objects[2]->setAnimName(&lbl_8045AFA4, true);
    m_objects[3]->setAnimName(&lbl_8045AFF0[0], true);
    m_objects[5]->setAnimName(&lbl_8045B050[0], true);
    m_objects[6]->setAnimName(&lbl_8045B0B0[2], true);
    m_objects[6]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objects[6]->setFrameVisible(0.0f);
    m_objects[6]->setAnimName(&lbl_8045B0B0[0], true);
    m_objects[1]->changeAnimN(0, 2, false, false);
    m_objects[4]->changeAnimN(0, 2, false, false);
    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_objects[1]->setFrameVisible(1.0f);
        m_objects[4]->setFrameVisible(1.0f);
    } else {
        m_objects[1]->setFrameVisible(0.0f);
        m_objects[4]->setFrameVisible(0.0f);
    }
    GXInvalidateTexAll();
    m_objects[1]->changeMaterialTex("screenMat", &m_screenTexture);
    m_objects[4]->changeMaterialTex("screenMat", &m_screenTexture);

    m_scoreMsg = MuMsg::create(2, Heaps::MenuInstance, Heaps::MenuInstance);
    m_scoreMsg->allocMsgBuf(0x80, 2);
    m_scoreMsg->attachScnMdlSimple(1, m_objects[5]->m_sceneModel, 0, 0.0625f);
    m_scoreMsg->setAlignMode(1, MuMsg::Align_Center);
    m_scoreMsg->setFontColor(1, 0xFF, 0xF4, 0x3F, 0xFF);
    m_scoreMsg->setFontType(1, 1);
    m_scoreMsg->setFontWidthModeAuto(1);
    m_scoreMsg->setEdgeEnable(1, true);
    m_scoreMsg->setEdge(1, 0, 0, 0, 4.0f);
    if (!m_isBonusStage) {
        if (!result->m_unk136C) {
            m_scoreMsg->printf(1, "STAGE %d", result->m_unk1370);
        }
    } else {
        m_scoreMsg->printf(1, "BONUS STAGE");
    }
    m_scoreMsg->attachScnMdlSimple(0, m_objects[6]->m_sceneModel, 3, 0.0625f);
    m_scoreMsg->setAlignMode(0, MuMsg::Align_Right);
    m_scoreMsg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    m_scoreMsg->setFontType(0, 1);
    m_scoreMsg->setFontWidthModeFixed(0, 30.0f);

    m_bonusMsg = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuInstance);
    m_bonusMsg->allocMsgBuf(0x400, 7);
    for (int i = 0; i <= 2; i++) {
        m_bonusMsg->attachScnMdlSimple(i, m_objects[6]->m_sceneModel, i, 0.0625f);
        m_bonusMsg->setAlignMode(i, MuMsg::Align_Right);
        m_bonusMsg->setFontColor(i, 0x32, 0x32, 0x32, 0xFF);
        m_bonusMsg->setFontWidthModeAuto(i);
    }
    m_bonusMsg->setEdgeEnable(0, true);
    m_bonusMsg->setEdge(0, 0xE6, 0xE6, 0xE6, 4.0f);
    printScore(false, false);
    if (m_isBonusStage || m_isAllClear) {
        // The first line of the two bonuses on the board, for the target bonus and the clear bonus.
        int lines[2][2] = { { 0, 4 }, { 0, 1 } };
        for (int column = 0; column < 2; column++) {
            for (int i = 0; i < 2; i++) {
                m_bonusMsg->attachScnMdlSimple(column * 2 + 3 + i, m_objects[9]->m_sceneModel, column * 10 + lines[m_isAllClear][i], 1.0f / 22.0f);
                m_bonusMsg->setFontColor(column * 2 + 3 + i, 0xFF, 0xFF, 0xFF, 0xFF);
                m_bonusMsg->setFontWidthModeAuto(column * 2 + 3 + i);
                if (column == 0) {
                    m_bonusMsg->setAlignMode(i + 3, MuMsg::Align_Left);
                } else {
                    m_bonusMsg->setAlignMode(i + 5, MuMsg::Align_Right);
                }
            }
        }
    }
}

extern int lbl_80408B20[][2];

void ifSimpleResultTask::resolveTargetBonus(int count) {
    u32 difficulty = g_GameGlobal->m_resultInfo->m_unk1374;
    u32 length;
    u32 offset;
    u32 extraOffset;
    int points = lbl_80408B20[difficulty][0];
    int bonus = lbl_80408B20[difficulty][1];
    struct {
        char data[128];
        u32 size;
    } line, extra, number;
    line.size = 0;
    u32 size;
    char* text;
    Message::getPrintIndexData(m_msgFile.m_handle.getBuffer(), 14, &text, &size);
    number.data[0] = 0;
    sprintf(number.data + strlen(number.data), "%d", points);
    length = strlen(number.data);
    offset = line.size;
    memcpy(line.data + offset, number.data, length);
    line.size = offset + length;
    length = size;
    offset = line.size;
    memcpy(line.data + offset, text, length);
    line.size = offset + length;
    m_bonusMsg->printData(3, line.data, line.size);

    m_stageScore = m_timeScore + m_hitScore;
    if (m_numTargets > 0) {
        m_stageScore += count * points;
        if (count == 10 && m_numTargets == 10) {
            m_stageScore += bonus;
            extra.size = 0;
            u32 bonusSize;
            char* bonusText;
            Message::getPrintIndexData(m_msgFile.m_handle.getBuffer(), difficulty + 9, &bonusText, &bonusSize);
            extraOffset = extra.size;
            u32 extraLength = bonusSize;
            memcpy(extra.data + extraOffset, bonusText, extraLength);
            extra.size = extraOffset + extraLength;
            m_bonusMsg->printData(4, extra.data, extra.size);
            m_bonusMsg->printf(6, "%d", bonus);
        }
    }
}

extern int lbl_80408B48[5];

void ifSimpleResultTask::resolveAllBonus() {
    m_stageScore = m_timeScore + m_hitScore;
    MuObject* object = m_objects[6];
    if (m_isBonusStage || m_isAllClear) {
        object->setAnimName(&lbl_8045B0B0[1], true);
    }
    object->setFrameNode(object->getNodeAnimLength());
    m_objects[3]->setAnimName(&lbl_8045AFF0[1], true);
    m_objects[5]->setAnimName(&lbl_8045B050[1], true);
    if (m_isBonusStage && m_numTargets > 0) {
        if (m_numTargets == 10 && m_shownTargets != m_numTargets - 1) {
            g_sndSystem->playSE(static_cast<SndID>(0x27), -1, 0, 0, -1);
        }
        m_shownTargets = m_numTargets - 1;
        MuObject* counter = m_objects[8];
        counter->changeAnimN(m_shownTargets, 3, false, false);
        counter->setFrameFlg(counter->getNodeAnimLength(), 3);
        resolveTargetBonus(m_numTargets);
    }
    if (m_isAllClear) {
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        u32 label = 3;
        u32 value = 5;
        u8 flags = ((u8*)result)[0xE];
        bool perfect = (flags >> 6) & 1;
        bool cleared = (flags >> 4) & 1;
        bool penalty = !((flags >> 5) & 1);
        if (perfect) {
            m_bonusMsg->printIndex(label++, 0, m_msgFile.m_handle.getBuffer());
            m_bonusMsg->printf(value++, "%d", 300000);
            m_stageScore += 300000;
        } else if (cleared) {
            m_bonusMsg->printIndex(label++, 1, m_msgFile.m_handle.getBuffer());
            m_bonusMsg->printf(value++, "%d", 10000);
            m_stageScore += 10000;
        } else if (penalty) {
            m_bonusMsg->printIndex(label++, 2, m_msgFile.m_handle.getBuffer());
            m_bonusMsg->printf(value++, "%d", -20000);
            m_stageScore -= 20000;
        }
        const u32& difficulty = u32(result->m_unk1374);
        u32 indices[] = {3, 4, 5, 6, 7};
        void* buffer = m_msgFile.m_handle.getBuffer();
        u32 message = indices[difficulty];
        m_bonusMsg->printIndex(label, message, buffer);
        int bonus = lbl_80408B48[difficulty];
        m_bonusMsg->printf(value, "%d", bonus);
        m_stageScore += bonus;
    }
}

char lbl_8045B34C[] = "ItrSimpleClear0020_TopN__0";
static MuAnimNameData lbl_8045B368 = {0, 45, 0, lbl_8045B34C, 19};

ifSimpleResCoinTask::ifSimpleResCoinTask(MuObject** objects, u32 count)
    : gfTask("ifSimpleResultCoinTask", Category_Info, 14, 6, true) {
    unk40 = 0;
    unkD50 = 0;
    unk48 = count;
    unk44 = count;
    unk4C = objects;
    for (u32 i = 0; i < 64; ++i) {
        unk50[i].unk0 = 0;
    }
    unk4C[7]->getPos(&unkD54, "pos00");

    u32 thresholds[] = {6, 17, 33, 55, 80};
    u32 value = g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk238 / 10;
    u32 index = 0;
    for (; index < 5; ++index) {
        if (value < thresholds[index]) {
            break;
        }
    }
    sprintf((char*)lbl_8045B368.m_name, "ItrSimpleClear0020_TopN__%d", index);
}

ifSimpleResCoinTask::~ifSimpleResCoinTask() {}

// BYTES: the original small-data constants for rotation, emission timing and gravity.
extern const float lbl_805A2564;
extern const float lbl_805A2570;
extern const float lbl_805A2574;
extern const float lbl_805A2578;
extern const float lbl_805A2580;

void ifSimpleResCoinTask::processAnim() {
    if (unk40 == (u32)(1.5f * unk44)) {
        unk4C[7]->setAnimName(&lbl_8045B368, false);
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk4C[7]->m_scnMdl);
    }
    if (unk40 == unkD50) {
        for (u32 i = 0; i < 64; ++i) {
            if (!unk50[i].unk0) {
                unk50[i].unk0 = true;
                unk50[i].unk10 = unkD54;
                unk50[i].unk10.m_x += 12.0f * randaf();
                unk50[i].unk10.m_y += 4.0f + 8.0f * randaf();
                unk50[i].unk4.set(lbl_805A2564 * randaf(), lbl_805A2564 * randaf(), 0.0f);
                unk50[i].unk1C = false;
                unk50[i].unk20 = -15.0f + 5.0f * randaf();
                unk50[i].unk30 = 0;
                g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk4C[i + 11]->m_scnMdl);
                --unk48;
                break;
            }
        }
        if (unk48 != 0) {
            unkD50 += (u32)(lbl_805A2570 * unk44) / unk48;
        }
    }

    for (u32 i = 0; i < 64; ++i) {
        struct unk50& coin = unk50[i];
        if (!coin.unk0) {
            continue;
        }
        Vec3f pos;
        if (!coin.unk1C) {
            u16 frame = coin.unk30;
            float fall = lbl_805A2574 * (frame * frame);
            fall = fall * lbl_805A2578;
            pos = coin.unk10;
            pos.m_y += fall;
            if (pos.m_y <= coin.unk20) {
                coin.unk1C = true;
                coin.unk28 = lbl_805A2574 * -coin.unk30 / 1.5f + 0.6f * randaf();
                float lateral = randaf();
                coin.unk24 = lateral * lbl_805A2580;
                coin.unk10 = pos;
                Vec3fScale(&coin.unk4, &coin.unk4, 2.0f);
                coin.unk30 = 0;
            }
        } else {
            u16 frame = coin.unk30;
            float velocity = coin.unk28 * frame;
            float fall = -0.12f * (frame * frame);
            fall = fall * lbl_805A2578;
            fall = velocity + fall;
            pos = coin.unk10;
            pos.m_y += fall;
            pos.m_x += coin.unk24 * coin.unk30;
            if (pos.m_y <= -23.0f) {
                coin.unk0 = false;
                g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4->Remove(unk4C[i + 11]->m_scnMdl);
            }
        }
        unk4C[i + 11]->setTrans(&pos);
        Vec3f rotation;
        rotation = unk4C[i + 11]->unk48;
        Vec3fAdd(&rotation, &rotation, &coin.unk4);
        unk4C[i + 11]->setObjRotate(&rotation);
        ++coin.unk30;
    }
    ++unk40;
}
