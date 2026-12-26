#define GR_COLL_DATA_BUILD_FIELDS // the stage builds the lines, joints and points of the block collision itself
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS // BYTES: the stage update uses the native paired-single register order.
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <gm/gm_stage_data.h>
#include <gm/gm_global_mode_melee.h>
#include <ft/ft_manager.h>
#include <gf/gf_archive.h>
#include <gm/gm_global.h>
#include <gr/collision/gr_collision.h>
#include <memory.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <revolution/GX.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <string.h>
#include <types.h>

#include <st_mariopast/gr_mariopast.h>
#include <st_mariopast/st_mariopast.h>




stClassInfoImpl<Stages::MarioPast, stMarioPast> stMarioPast::bss_loc_14;

// MATCH-ONLY: the first word of the AI camera controller after its base holds flags of which only the top byte is used here.
static inline u32* mpCameraFlags() {
    return reinterpret_cast<u32*>(reinterpret_cast<u8*>(g_cmAIController) + 8);
}

// MATCH-ONLY: the same word seen as a bitfield with the top byte as its first field.
struct stMarioPastCameraFlags {
    u32 m_top : 8;
    u32 m_rest : 24;
};

static inline stMarioPastCameraFlags* mpCameraFlagBits() {
    return reinterpret_cast<stMarioPastCameraFlags*>(reinterpret_cast<u8*>(g_cmAIController) + 8);
}

stMarioPast* stMarioPast::create() {
    return new (Heaps::StageInstance) stMarioPast;
}

stMarioPast::stMarioPast() : stMelee("stMarioPast", Stages::MarioPast) {
    m_frame = 0.0f;
    memset(m_limit, 0, sizeof(m_limit));
    memset(&m_unk204, 0, sizeof(m_unk204));
    memset(m_posGimmick, 0, sizeof(m_posGimmick));
    memset(&m_posPrev, 0, sizeof(m_posPrev) + sizeof(m_scroll)); // m_posPrev and m_scroll together
    m_stage = 0;
    memset(&m_blockWork, 0, sizeof(m_blockWork));
    for (int i = 0; i < 2; i++) {
        m_collWork[i].initialize();
        m_collWork[i].m_vtxLen = 4;
        m_collWork[i].m_isClosed = true;
    }
    memset(m_liftTimer, 0, sizeof(m_liftTimer));
    memset(m_liftId, 0, sizeof(m_liftId));
    m_archive = NULL;
    m_trainerState = 0;
    m_trainerAway[0] = 0;
    m_trainerAway[1] = 0;
    m_trainerAway[2] = 0;
    m_trainerAway[3] = 0;
    m_event = 0;
    m_liftSet = 0;
    m_liftSpeed = 0.0f;
    m_eventPrev = 0.0f;
    if (g_cmAIController != NULL) {
        mpCameraFlagBits()->m_top = 1;
    }
}

stMarioPast::~stMarioPast() {
    if (g_cmAIController != NULL) {
        *mpCameraFlags() = *mpCameraFlags() & 0xFFFFFF;
    }
    for (int i = 0; i < 2; i++) {
        m_collWork[i].destroy();
    }
    if (m_blockWork.m_data != NULL) {
        delete[] m_blockWork.m_data;
        m_blockWork.m_data = NULL;
    }
    memset(&m_blockWork, 0, sizeof(m_blockWork));
    if (m_archive != NULL) {
        delete m_archive;
    }
    releaseArchive();
}

bool stMarioPast::loading() {
    return true;
}

void stMarioPast::createObj() {
    testStageDataInit(m_fileData, 0x14, 0x28);
    if (g_GameGlobal->m_modeMelee != NULL) {
        switch (g_GameGlobal->m_modeMelee->m_meleeInitData.m_subStageKind) {
        case 0:
            m_stage = 0;
            break;
        case 1:
            m_stage = 1;
            break;
        default:
            m_stage = 0;
            break;
        }
        testStageParamInit(m_fileData, 10);
        createObjBgLocator(0);
        createObjBg(1);
        createCollision(m_fileData, 2, NULL);
        createObjLift(2);
        createObjBlockPos(3);
        initCameraParam();

        void* posData = m_fileData->getData(Data_Type_Model, 100, 0xFFFE);
        if (posData) {
            nw4r::g3d::ResFile posFile(posData);
            createStagePositions(&posFile);
        } else {
            createStagePositions();
        }
        createWind2ndOnly();
        initPosPokeTrainer(4, 0);
        switch (m_stage) {
        case 0:
            createObjPokeTrainer(m_fileData, 0x65, "PokeTrainer00", m_pokeTrainerPos, &m_posGimmick[0]);
            createObjPokeTrainer(m_fileData, 0x66, "PokeTrainer01", m_pokeTrainerPos + 2, &m_posGimmick[0]);
            createObjPokeTrainer(m_fileData, 0x67, "PokeTrainer02", m_pokeTrainerPos + 4, &m_posGimmick[1]);
            createObjPokeTrainer(m_fileData, 0x68, "PokeTrainer03", m_pokeTrainerPos + 6, &m_posGimmick[1]);
            break;
        case 1:
            createObjPokeTrainer(m_fileData, 0x65, "PokeTrainer00", m_pokeTrainerPos, &m_posGimmick[0]);
            createObjPokeTrainer(m_fileData, 0x66, "PokeTrainer01", m_pokeTrainerPos + 2, &m_posGimmick[1]);
            createObjPokeTrainer(m_fileData, 0x67, "PokeTrainer02", m_pokeTrainerPos + 4, &m_posGimmick[1]);
            createObjPokeTrainer(m_fileData, 0x68, "PokeTrainer03", m_pokeTrainerPos + 6, &m_posGimmick[0]);
            break;
        }
        loadStageAttrParam(m_fileData, 0x1E);
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 0);
        if (g_GameGlobal->m_modeMelee != NULL && g_GameGlobal->m_modeMelee->m_meleeInitData.m_gameMode == 7 && g_GameGlobal->m_modeMelee->m_meleeInitData.m_event == 8) {
            m_event = 1;
        }
    }
}

void stMarioPast::createObjBgLocator(int index) {
    grMarioPastBgLocator* ground = NULL;
    switch (m_stage) {
    case 0:
        switch (index) {
        case 0:
            ground = grMarioPastBgLocator::create(2, "StgMarioPast00_Ashiba_locator", "grMarioPastBgLocator");
            break;
        }
        break;
    case 1:
        switch (index) {
        case 0:
            ground = grMarioPastBgLocator::create(2, "StgMarioPast01_Ashiba_locator", "grMarioPastBgLocator");
            break;
        }
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setStage(m_stage);
        ground->setFrameLocatorWork(&m_frame);
        ground->setPosGimmickWork(m_posGimmick);
    }
}

void stMarioPast::createObjBg(int index) {
    grMarioPastBg* ground = NULL;
    switch (m_stage) {
    case 0:
        switch (index) {
        case 1:
            ground = grMarioPastBg::create(0, "StgMarioPast00", "grMarioPastMainBg");
            break;
        }
        break;
    case 1:
        switch (index) {
        case 1:
            ground = grMarioPastBg::create(0, "StgMarioPast01", "grMarioPastMainBg");
            break;
        }
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setFrameLocatorWork(&m_frame);
        ground->setPosGimmickWork(m_posGimmick);
        ground->setStage(m_stage);
    }
}

void stMarioPast::createObjLift(int) {
    u8 i;
    switch (m_stage) {
    case 0:
        return;
    default:
        return;
    case 1:
        for (i = 0; i != 3; i++) {
            grMarioPastLift* ground = grMarioPastLift::create(4, "StgMarioPast01Lift", "grMarioPastLiftLeft");
            if (ground == NULL) {
                return;
            }
            addGround(ground);
            ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
            ground->setStageData(m_stageData);
            ground->setPosWork(&m_posGimmick[7]);
            ground->setPosLimitWork(m_limit);
            ground->setCtrlIDWork(&m_liftId[0]);
            ground->setID(i);
            createCollision(m_fileData, 5, ground);
        }
        for (i = 0; i != 3; i++) {
            grMarioPastLift* ground = grMarioPastLift::create(4, "StgMarioPast01Lift", "grMarioPastLiftRight");
            if (ground == NULL) {
                return;
            }
            addGround(ground);
            ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
            ground->setStageData(m_stageData);
            ground->setPosWork(&m_posGimmick[9]);
            ground->setPosLimitWork(m_limit);
            ground->setCtrlIDWork(&m_liftId[1]);
            ground->setID(i);
            createCollision(m_fileData, 5, ground);
        }
        break;
    }
}

void stMarioPast::update(float deltaFrame) {
    if (m_stageData != NULL) {
        if (m_posGimmick[11].m_x < m_posPrev.m_x) {
            Vec3f scroll = m_posGimmick[11] - m_posPrev;
            m_scroll = scroll;
        }
        m_posPrev.m_x = m_posGimmick[11].m_x;
        m_posPrev.m_y = m_posGimmick[11].m_y;
        m_posPrev.m_z = m_posGimmick[11].m_z;
        updateLimit(deltaFrame);
        updateLift(deltaFrame);
        updateTrainer(deltaFrame);
    }
}

void stMarioPast::updateLimit(float deltaFrame) {
    CameraController* camera = CameraController::getInstance();
    float minX, minY, maxX, maxY;
    minY = camera->unk160;
    minX = camera->unk158;
    m_limit[0].m_x = minX;
    m_limit[0].m_y = minY;
    m_limit[0].m_z = 0.0f;
    maxY = camera->unk164;
    maxX = camera->unk15C;
    m_limit[1].m_x = maxX;
    m_limit[1].m_y = maxY;
    m_limit[1].m_z = 0.0f;
}

// The lifts of the second stage run at a speed the stage data gives for the rate of the match (HYPOTHESIS: the field of the
// match mode is the rate); it also tells the match how fast the stage scrolls.
void stMarioPast::updateLift(float deltaFrame) {
    if (m_event == 1) {
        if (m_liftSet == 0) {
            float* data = static_cast<float*>(m_stageData);
            if (data == NULL) {
                return;
            }
            if (g_GameGlobal->m_modeMelee == NULL) {
                return;
            }
            if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_gameMode != 7) {
                return;
            }
            switch (g_GameGlobal->m_modeMelee->m_meleeInitData.m_level) {
            case 0:
                m_liftSpeed = data[7];
                break;
            case 1:
                m_liftSpeed = data[8];
                break;
            case 2:
                m_liftSpeed = data[9];
                break;
            }
            m_liftSet = 1;
        }
        if (m_liftSet == 1) {
            g_GameGlobal->m_stageData->m_motionSubRatio = m_liftSpeed;
        }
    }
    updateLift1(deltaFrame, 0);
    updateLift1(deltaFrame, 1);
}

void stMarioPast::updateLift1(float deltaFrame, u8 index) {
    m_liftTimer[index] -= deltaFrame;
    if (m_liftTimer[index] < 0.0f) {
        m_liftTimer[index] = 0.0f;
    }
    if (m_liftTimer[index] != 0.0f) {
        return;
    }
    float* data = static_cast<float*>(m_stageData);
    if (data == NULL) {
        return;
    }
    m_liftId[index]++;
    if (m_liftId[index] == 3) {
        m_liftId[index] = 0;
    }
    m_liftTimer[index] = data[5];
}

// Keeps track of the Pokemon Trainer: he may only be replaced when his position is out of the camera area to the left.
void stMarioPast::updateTrainer(float deltaFrame) {
    switch (m_trainerState) {
        case 0:
            if (m_trainerAway[m_pokeTrainerPosIndex] == 0) {
                int index = m_pokeTrainerPosIndex * 2;
                float limit = m_limit[0].m_x - 10.0f;
                if (m_pokeTrainerPos[index].m_x < limit && m_pokeTrainerPos[index + 1].m_x < limit) {
                    m_trainerAway[m_pokeTrainerPosIndex] = 1;
                    m_pokeTrainerPosIndex++;
                    if (m_pokeTrainerPosIndex >= 4) {
                        m_pokeTrainerPosIndex = 0;
                    }
                    m_trainerState++;
                }
            }
            break;
        case 1: {
            // MATCH-ONLY: the reference makes the call below read the index again.
            const u8& posIndex = m_pokeTrainerPosIndex;
            int index = posIndex * 2;
            float limit = m_limit[1].m_x + 10.0f;
            if (m_pokeTrainerPos[index].m_x < limit || m_pokeTrainerPos[index + 1].m_x < limit) {
                g_ftManager->notifyReplacePokeTrainer(m_pokeTrainerPosIndex);
                m_trainerState = 0;
            }
            break;
        }
    }
    if (m_trainerAway[0] == 1) {
        if (m_pokeTrainerPos[0].m_x > m_limit[1].m_x && m_pokeTrainerPos[1].m_x > m_limit[1].m_x) {
            m_trainerAway[0] = 0;
        }
    }
    if (m_trainerAway[1] == 1) {
        if (m_pokeTrainerPos[2].m_x > m_limit[1].m_x && m_pokeTrainerPos[3].m_x > m_limit[1].m_x) {
            m_trainerAway[1] = 0;
        }
    }
    if (m_trainerAway[2] == 1) {
        if (m_pokeTrainerPos[4].m_x > m_limit[1].m_x && m_pokeTrainerPos[5].m_x > m_limit[1].m_x) {
            m_trainerAway[2] = 0;
        }
    }
    if (m_trainerAway[3] == 1) {
        if (m_pokeTrainerPos[6].m_x > m_limit[1].m_x && m_pokeTrainerPos[7].m_x > m_limit[1].m_x) {
            m_trainerAway[3] = 0;
        }
    }
}

int stMarioPast::getScrollDir(Vec3f* dir) {
    dir->m_x = m_scroll.m_x;
    dir->m_y = m_scroll.m_y;
    dir->m_z = m_scroll.m_z;
    return 1;
}

bool stMarioPast::isEventEnd(int param1, int* eventState, int* eventDecision) {
    if (m_event == 0) {
        return false;
    }
    if (m_eventPrev > 0.0f && m_posGimmick[12].m_x <= 0.0f) {
        *eventState = 6;
        *eventDecision = 4;
        return true;
    }
    m_eventPrev = m_posGimmick[12].m_x;
    return false;
}

void stMarioPast::getBamperVector(Vec3f* vec) {
    if (vec == NULL) {
        return;
    }
    vec->m_x = m_scroll.m_x;
    vec->m_y = m_scroll.m_y;
    vec->m_z = m_scroll.m_z;
}

// Builds the two block grounds (one per model node group): the blocks are read from the model nodes, their collision is
// built from the nodes' positions and the ground gets pointers to both.
void stMarioPast::createObjBlockPos(int) {
    float* stageData = static_cast<float*>(m_stageData);
    if (stageData != NULL) {
        nw4r::g3d::ResMdl model;
        nw4r::g3d::ResFile file(m_fileData->getData(Data_Type_Model, 1, 0xFFFE));
        bool found;
        if (!file.IsValid()) {
            found = false;
        } else {
            nw4r::g3d::ResMdl mdl = file.GetResMdl(0);
            if (!mdl.IsValid()) {
                found = false;
            } else {
                model = mdl;
                found = true;
            }
        }
        if (found) {
            float scale = stageData[3];
            switch (m_stage) {
                case 0:
                    setupBlockWork(scale, &m_blockWork, &model, 0x2C);
                    break;
                case 1:
                    setupBlockWork(scale, &m_blockWork, &model, 0x107);
                    break;
            }
            for (u32 i = 0; i < 2; i++) {
                grMarioPastBlockPosLite* ground = grMarioPastBlockPosLite::create(0x5A, "grMarioPastBlockPosLt");
                if (ground != NULL) {
                    addGround(ground);
                    ground->m_stage = m_stage;
                    ground->m_group = i;
                    ground->setStageData(m_stageData);
                    ground->m_posGimmick = &m_posGimmick[i];
                    ground->m_limit = m_limit;
                    stMarioPastBlockDt* blocks = m_blockWork.m_start[i];
                    u32 count = m_blockWork.m_num[i];
                    ground->m_num = count;
                    ground->m_blocks = blocks;
                    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
                    grCollision* collision;
                    stCollisionWork* work = &m_collWork[i];
                    // MATCH-ONLY: both are read again after the startup call.
                    blocks = m_blockWork.m_start[i];
                    count = m_blockWork.m_num[i];
                    if (work == NULL) {
                        collision = NULL;
                    } else if (ground == NULL) {
                        collision = NULL;
                    } else {
                        grCollData* collData = new (Heaps::StageInstance) grCollData;
                        if (collData == NULL) {
                            collision = NULL;
                        } else {
                            initCollDatafromCollWorkBlock(collData, work, ground, count, blocks);
                            collision = grCollision::create(this, collData, ground, 1);
                            delete collData;
                        }
                    }
                    if (collision != NULL) {
                        ground->m_joints = collision->getJoint(0);
                        ground->initCollisionJoint();
                    }
                    ground->initYaku();
                }
            }
        }
    }
}

// Builds the collision of the blocks of one model: every block gets a closed square of 8.5 units around its position (four
// points, four lines, one joint).
void stMarioPast::initCollDatafromCollWorkBlock(grCollData* data, stCollisionWork* work, Ground* ground, u32 count,
                                                stMarioPastBlockDt* blocks) {
    if (data != NULL && work != NULL && ground != NULL && count != 0 && blocks != NULL && work->isValid()) {
        u16 vtxNum = work->m_vtxLen * count;
        u16 jointNum = count;
        float minX, maxX, minY, maxY;
        minX = maxX = minY = maxY = 0.0f;
        work->m_vtxDatas = new (Heaps::StageInstance) grCollData::VtxData[vtxNum];
        work->m_lineDatas = new (Heaps::StageInstance) grCollData::LineData[vtxNum];
        work->m_jointDatas = new (Heaps::StageInstance) grCollData::JointData[jointNum];
        memset(work->m_vtxDatas, 0, vtxNum * sizeof(grCollData::VtxData));
        memset(work->m_lineDatas, 0, vtxNum * sizeof(grCollData::LineData));
        memset(work->m_jointDatas, 0, jointNum * sizeof(grCollData::JointData));
        grCollData::VtxData* vtx = work->m_vtxDatas;
        for (u32 i = 0; i < count; i++, vtx += 4) {
            float x = blocks->m_posOrg.m_x;
            float y = blocks->m_posOrg.m_y;
            float left = x - 4.25f;
            float right = x + 4.25f;
            float bottom = y - 4.25f;
            float top = y + 4.25f;
            vtx[0].m_pos.m_x = left;
            vtx[0].m_pos.m_y = top;
            vtx[1].m_pos.m_x = right;
            vtx[1].m_pos.m_y = top;
            vtx[2].m_pos.m_x = right;
            vtx[2].m_pos.m_y = bottom;
            vtx[3].m_pos.m_x = left;
            vtx[3].m_pos.m_y = bottom;
            if (i == 0) {
                minX = left;
                maxX = right;
                minY = bottom;
                maxY = top;
            } else {
                if (left < minX) {
                    minX = left;
                }
                if (right > maxX) {
                    maxX = right;
                }
                if (bottom < minY) {
                    minY = bottom;
                }
                if (top > maxY) {
                    maxY = top;
                }
            }
            blocks++;
        }
        grCollData::LineData* line = work->m_lineDatas;
        for (u32 i = 0, first = 0; i < count; i++, first += 4) {
            static u16 sLineFlags[4] = { 0x11, 0x14, 0x12, 0x18 };
            for (u32 k = 0, point = first; k < 4; k++, point++) {
                line->m_pointX = point;
                line->m_pointY = (k == 3) ? static_cast<u16>(first) : static_cast<u16>(point + 1);
                line->m_prevLine = (k == 0) ? static_cast<s16>(first + 3) : static_cast<s16>(point - 1);
                line->m_nextLine = (k == 3) ? static_cast<s16>(first) : static_cast<s16>(point + 1);
                line->m_unk8 = -1;
                line->m_unkA = -1;
                line->m_flags = sLineFlags[k];
                line->m_kind = 0;
                line++;
            }
        }
        grCollData::JointData* joint = work->m_jointDatas;
        for (u32 i = 0, first = 0; i < count; i++, first += 4) {
            joint->m_lineStart = first;
            joint->m_lineLen = 4;
            joint->m_aabBox.m_unk1 = 0.0f;
            joint->m_aabBox.m_unk2 = 0.0f;
            joint->m_aabBox.m_unk3 = 1.0f;
            joint->m_aabBox.m_unk4 = 1.0f;
            joint->m_vtxStart = first;
            joint->m_vtxLen = 4;
            joint++;
        }
        data->m_vtxLen = vtxNum;
        data->m_lineLen = vtxNum;
        data->m_jointLen = jointNum;
        data->m_unk1 = 0;
        data->m_vtxDatas = work->m_vtxDatas;
        data->m_lineDatas = work->m_lineDatas;
        data->m_jointDatas = work->m_jointDatas;
    }
}

// Counts the blocks (nodes that contain "block_dummy" or "hatena_dummy" in their name) below the given node.
int stMarioPast::countBlockNum(nw4r::g3d::ResMdl* model, int node) {
    int count = 0;
    u32 num = model->GetResNodeNumEntries();
    for (u32 i = 0; i < num; i++) {
        nw4r::g3d::ResNode resNode = model->GetResNode(i);
        nw4r::g3d::ResNode parent = resNode.GetParentNode();
        if (!parent.IsValid()) {
            continue;
        }
        if (node != parent.GetID()) {
            continue;
        }
        const char* name = resNode.GetName();
        if (strstr(name, "block_dummy") != NULL || strstr(name, "hatena_dummy") != NULL) {
            count++;
        }
    }
    return count;
}

// Reads the blocks from the nodes of the model ("blockLocatorA" and "blockLocatorB" are the two groups) into one array.
// A "hatena_dummy" is a ? block, "block_dummy" a brick; "_item" and "_hide" tell that it holds an item or is hidden, and the
// rest of the name which item ("pwup", "1up", "10coin", "star").
bool stMarioPast::setupBlockWork(float scale, stMarioPastBlockWork* work, nw4r::g3d::ResMdl* model, int count) {
    static const char* sGroupNames[2] = { "blockLocatorA", "blockLocatorB" };
    if (work->m_total != 0) {
        if (work->m_data != NULL) {
            delete[] work->m_data;
            work->m_data = NULL;
        }
        memset(work, 0, 0x18);
    }
    if (model->ptr() == NULL || count == 0) {
        return false;
    }
    int groupId[2];
    int total = 0;
    for (int i = 0; i < 2; i++) {
        nw4r::g3d::ResNode group = model->GetResNode(sGroupNames[i]);
        if (group.ptr() == NULL) {
            return false;
        }
        groupId[i] = group.GetID();
        int num = countBlockNum(model, groupId[i]);
        work->m_num[i] = num;
        total += num;
    }
    work->m_total = total;
    work->m_data = new (Heaps::StageInstance) stMarioPastBlockDt[total];
    memset(work->m_data, 0, count << 6);
    work->m_start[0] = work->m_data;
    work->m_start[1] = work->m_data + work->m_num[0];
    u32 num = model->GetResNodeNumEntries();
    stMarioPastBlockDt* cursor[2];
    cursor[0] = work->m_start[0];
    cursor[1] = work->m_start[1];
    for (u32 i = 0; i < num; i++) {
        nw4r::g3d::ResNode node = model->GetResNode(i);
        const char* name = node.GetName();
        int group = -1;
        nw4r::g3d::ResNode parent = node.GetParentNode();
        if (parent.IsValid()) {
            u32 id = parent.GetID();
            for (int j = 0; j < 2; j++) {
                if (id == groupId[j]) {
                    group = j;
                    break;
                }
            }
            if (group >= 0) {
                float bump = scale;
                u8 kind;
                if (strstr(name, "block_dummy") != NULL) {
                    kind = 0;
                    if (strstr(name, "block_dummy_item") != NULL) {
                        kind = 1;
                    }
                } else if (strstr(name, "hatena_dummy") != NULL) {
                    bump = 0.0f;
                    kind = 2;
                    if (strstr(name, "hatena_dummy_hide") != NULL) {
                        kind = 3;
                    }
                } else {
                    continue;
                }
                u32 item = 9;
                u8 hits = 0;
                if (kind != 0) {
                    hits = 1;
                    if (strstr(name, "pwup") != NULL) {
                        item = 4;
                    } else if (strstr(name, "1up") != NULL) {
                        item = 5;
                    } else if (strstr(name, "10coin") != NULL) {
                        item = 6;
                        hits = 3;
                    } else {
                        item = 7 + (strstr(name, "star") != NULL);
                    }
                }
                Vec3f pos;
                pos = node.ptr()->m_translation;
                stMarioPastBlockDt* block = cursor[group];
                block->m_pos = block->m_posOrg = pos;
                block->m_group = group;
                block->m_zone = 0;
                block->m_kind = kind;
                block->m_item = item;
                block->m_state = 1;
                block->m_count = hits;
                block->m_timer = 0.0f;
                block->m_bump = bump;
                block->m_index = 0;
                block->m_row = 0;
                cursor[group] = block + 1;
            }
        }
    }
    return true;
}

GXColor stMarioPast::getFinalTechniqColor() {
    u32 packed = 0x14000496;
    if (m_stage == 0) {
        packed = 0x140004B8;
    }
    return *reinterpret_cast<GXColor*>(&packed);
}

bool stMarioPast::isBamperVector() {
    return true;
}

// TODO: clean up, give variables real names
namespace jj_1F20 {
extern "C" void setMdlIndex__6GroundFi(void* self, u16 value) {
    *reinterpret_cast<u16*>(reinterpret_cast<u8*>(self) + 0x5c) = value;
}
}

