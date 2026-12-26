#define YK_DATA_INLINE_CTOR // the ykAreaData constructor is inline in this REL
#include <ft/ft_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_model.h>
#include <gr/gr_gimmick_motion_path.h>
#include <memory.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_truck.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

grAdventureTruck* grAdventureTruck::create(s16 mdlIndex, const char* taskName) {
    grAdventureTruck* ground = new (Heaps::StageInstance) grAdventureTruck(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureTruck::~grAdventureTruck() { }

void grAdventureTruck::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickTruckData*>(m_gimmickData);
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(2, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    m_lidRot = Vec3f(-120.0f, 0.0f, 0.0f);
    u32 nodeIndex = 0;
    if (Ground::getNodeIndex(&nodeIndex, 0, "FutaR")) {
        m_calcWorldCallBack.m_nodeCallbackDatas[1].m_nodeIndex = nodeIndex;
    }
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_flags = 2;
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_rot = m_lidRot;
    grGimmickMotionPathInfo motionPathInfo = { data, &m_data->m_motionPathData, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    createAttachMotionPath(&motionPathInfo, NULL, "path_locator");
    m_gimmickMotionPath->clearFrame();
    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = gfArea::Stage_Group_Gimmick_Normal;
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 0;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos.m_x = m_data->m_areaOffset.m_x;
    m_areaData.m_offsetPos.m_y = m_data->m_areaOffset.m_y;
    m_areaData.m_range.m_x = m_data->m_areaRange.m_x;
    m_areaData.m_range.m_y = m_data->m_areaRange.m_y;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, true);
    g_stTriggerMng->createTrigger(Gimmick::Area_Truck, -1)->setObserveYakumono(m_yakumono);
    g_gfSceneRoot->remove(m_sceneModels[1]);
    createIsValidTrigger(&m_data->m_isValidTrigger);
    startupSoundEffect();
    createEffectWork(6);
    setEffectInfo(this, 0, &m_data->m_moveEffect[0]);
    setEffectInfo(this, 1, &m_data->m_moveEffect[1]);
    setEffectInfo(this, 2, &m_data->m_moveEffect[2]);
    setEffectInfo(this, 3, &m_data->m_moveEffect[3]);
    setEffectInfo(this, 4, &m_data->m_moveEffect[4], Vec2f(5.0f, 5.0f));
    setEffectInfo(this, 5, &m_data->m_endEffect[0]);
    m_pathRot = m_gimmickMotionPath->getRot();
    m_pathPos = m_gimmickMotionPath->getPos();
}

// The running sounds follow the running effects of the record; from the second effect on, a start sound plays for the first
// 30 frames of the effect.
void grAdventureTruck::startupSoundEffect() {
    createSoundWork(11, 1);
    setBlockSoundEffect(this, 0, 0x226F);
    grAdventureMotionGroundSEData soundData;
    memset(&soundData, 0, sizeof(soundData));
    for (u32 i = 0; i < 4; i++) {
        if (m_data->m_moveEffect[i].m_id > 0) {
            soundData.m_repeatFrame = m_data->m_moveEffect[i].m_repeatFrame;
            soundData.m_endFrame = m_data->m_moveEffect[i].m_endFrame;
            if (i >= 1) {
                soundData.m_id = 0x2271;
                soundData.m_endFrame = 0;
                setSoundEffectInfo(this, i + 4, &soundData);
                soundData.m_repeatFrame += 30;
                soundData.m_endFrame = m_data->m_moveEffect[i].m_endFrame;
                soundData.m_endFrame -= 30;
            }
            soundData.m_id = 0x2270;
            setSoundEffectInfo(this, i + 1, &soundData);
        }
    }
    setBlockSoundEffect(this, 9, 0x2273);
    if (m_data->m_endEffect[0].m_id > 0) {
        setBlockSoundEffect(this, 8, 0x2272);
    }
    setSoundEffectInfo(this, 10, &m_data->m_moveSE[4]);
}

void grAdventureTruck::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_isValidTrigger, true) == false) {
        if (m_data->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_isValidTrigger.m_isValid) {
        setValid(0);
    }
}

void grAdventureTruck::setVisibilityByClipping(u32 visible) {
    if (m_resFile.ptr()) {
        Ground::setVisibilityByClipping(visible, m_modelIndex);
        m_isVisibleByClipping = visible;
    }
}

void grAdventureTruck::setVisibilityAttachedEffect(u32 visible) {
    if (visible == 1) {
        addSceneRoot(m_sceneModels[m_modelIndex], 0);
    } else {
        g_gfSceneRoot->remove(m_sceneModels[m_modelIndex]);
    }
    setVisibility(visible);
}

void grAdventureTruck::startTruck() {
    m_gimmickMotionPath->startMove();
    changeNodeAnim(0, 0);
    m_modelAnims[0]->setUpdateRate(m_data->m_motionPathData.m_motionRatio);
    Fighter* fighter = g_ftManager->getFighter(g_ftManager->getEntryId(0), -1);
    if (fighter != NULL) {
        int team = soExternalValueAccesser::getTeamNo(fighter);
        u32 owner = soExternalValueAccesser::getTeamOwnerId(fighter);
        grYakumono::setTeamYakumono(team, owner);
    }
    u32 nodeIndex = 0;
    getNodeIndex(&nodeIndex, 0, "FrontPosition");
    grYakumono::setAttackGimmick(0, 0, nodeIndex, &m_data->m_attackData, NULL);
    startGimmickSE(1);
    startGimmickSE(2);
    startGimmickSE(3);
    startGimmickSE(4);
    startGimmickSE(5);
    startGimmickSE(6);
    startGimmickSE(7);
    startGimmickSE(10);
    startGimmickEffect(0);
    startGimmickEffect(1);
    startGimmickEffect(2);
    startGimmickEffect(3);
    startGimmickEffect(4);
    g_stTriggerMng->setTriggerFlag(&m_data->m_startTrigger);
}

void grAdventureTruck::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    s8 player = getPlayerNumber(taskId);
    if (kind == Gimmick::Event_Exit) {
        if (player == 0) {
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
        }
        return;
    }
    if (kind <= 0x1B || kind >= 0x22) {
        return;
    }
    switch (kind) {
        case Gimmick::Truck_Event_In:
            if (m_state == 0) {
                Vec3f pos = getPos();
                m_isLidOpening = 0;
                m_state = 1;
                m_timer = 0.0f;
                if (player == 0) {
                    lbl_40_bss_15C->setFighterPos(1, &pos);
                }
                startGimmickSE(0);
                lbl_40_bss_15C->setCameraAdvCameraOffset(&m_data->m_cameraOffset);
                static_cast<soGimmickTruckEventArgs*>(eventInfo)->m_pos = pos;
            }
            m_riderNum++;
            break;
        case Gimmick::Truck_Event_Ride:
            break;
        case Gimmick::Truck_Event_Exit:
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
            m_isLidOpening = 1;
            m_riderNum--;
            break;
    }
}

void grAdventureTruck::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isLidOpening) {
        m_lidRot.m_x -= 20.0f;
    } else {
        m_lidRot.m_x += 20.0f;
    }
    if (m_lidRot.m_x < -120.0f) {
        if (m_riderNum) {
            startGimmickSE(0);
            m_isLidOpening = 0;
        }
        m_lidRot.m_x = -120.0f;
    }
    if (m_lidRot.m_x > 0.0f) {
        m_lidRot.m_x = 0.0f;
    }
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_rot = m_lidRot;
    if (m_state == 3) {
        disableAttack(0);
        m_modelIndex = 1;
        g_gfSceneRoot->remove(m_sceneModels[0]);
        m_calcWorldCallBack.m_nodeCallbackDatas[1].m_flags = 0;
        g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, m_sceneModels[1]);
        startGimmickSE(8);
        startGimmickEffect(5);
        m_state = 4;
    }
    grGimmick::updateCallback(m_modelIndex);
}

// HYPOTHESIS: the names of the present*Event and setCrashAttack steps.
// Puts the riders 4 above the floor of the truck.
inline void grAdventureTruck::presentPosEvent() {
    soGimmickTruckEventArgs_Pos args(Vec3f(0.0f, 0.0f, 0.0f));
    args.m_pos = getPos();
    args.m_pos.m_y += 4.0f;
    m_yakumono->presentEventGimmick(&args, -1);
}

inline void grAdventureTruck::presentStartRunEvent() {
    soGimmickTruckEventArgs_StartRun args;
    m_yakumono->presentEventGimmick(&args, -1);
}

inline void grAdventureTruck::presentCrashEvent() {
    soGimmickTruckEventArgs_Crash args;
    m_yakumono->presentEventGimmick(&args, -1);
}

inline void grAdventureTruck::setCrashAttack() {
    // BYTES: the constant image holds the integer 100 at 0x30, where the header has the float m_slipChance.
    grAdventureTruckAttackData attackData = {
        { 1.0f, Vec3f(0.0f, 0.0f, 0.0f), 15.0f, 90, 20, 0, 100, { 0 }, soCollisionAttackData::Attribute_Normal,
          false, false, true, true, 1.4012985e-43f, 0.0f, 0.0f, 0,
          static_cast<soCollisionAttackData::SoundLevel>(0), static_cast<soCollisionAttackData::SoundAttribute>(0),
          false, soCollision::Shape_Sphere, { 0 }, { { 0x100, 0 } }, 0, 0 },
        0
    };
    grYakumono::setTeamYakumono(0x10, -1);
    grYakumono::setAttackGimmick(0, 0, 0, &attackData.m_attackData, NULL);
}

// TODO(match): the switch tests state 3 first in the original, the position temporaries of the two "pos" events are swapped,
// and the constant image of the crash attack is in .data (ours is in .rodata).
void grAdventureTruck::processFixPosition() {
    float deltaFrame = g_stGameFrame.m_frameDelta;
    switch (m_state) {
    case 1: {
        presentPosEvent();
        if (m_timer > 30.0f) {
            startTruck();
            m_state = 2;
            m_timer = 0.0f;
            presentStartRunEvent();
            // BYTES: the manager is loaded before the area id is asked for (96.9% without the local, 98.6% with it).
            stTriggerMng* triggerMng = g_stTriggerMng;
            triggerMng->changeGimmickKindfromAreaID(m_yakumono->getAreaID(0), 0x3B);
        }
        break;
    }
    case 2: {
        presentPosEvent();
        Vec3f pathPos = m_gimmickMotionPath->getPos();
        m_pathPos = pathPos;
        if (m_gimmickMotionPath->isMoveEnd()) {
            presentCrashEvent();
            m_gimmickMotionPath->setFrameUpdate(0.0f);
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
            setCrashAttack();
            stopGimmickSE(1);
            stopGimmickSE(2);
            stopGimmickSE(3);
            stopGimmickSE(4);
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
            m_state = 3;
        }
        break;
    }
    case 3:
        break;
    default:
        break;
    }
    m_timer += deltaFrame;
}
