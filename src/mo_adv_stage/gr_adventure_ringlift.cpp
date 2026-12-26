#define ST_ADVENTURE2_IMPL // Stage::helperStarWarp takes the force flag
#include <gf/gf_model.h>
#include <gr/gr_gimmick.h>
#include <sora_adv_stage/gr_adventure_notify_gimmick_trigger_status.h>
#include <gr/gr_adventure_motion_ground.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_ringlift.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

// HYPOTHESIS: the ring lift record continues the moving-ground record: 0x1EC is unknown, 0x1F0 tells whether the lift plays
// its node animation while it moves.
struct grAdventureRingLiftRecord : public grAdventureMoveGroundData {
    u32 unk1EC;
    u8 m_hasNodeAnim; // 0x1F0
};

// gfTask::addChild, inline in this unit
static inline void addChildTask(gfTask* parent, gfTask* child) {
    child->m_connectedTask = parent;
    if (parent->m_attachedTask == NULL) {
        parent->m_attachedTask = child;
        return;
    }
    gfTask* task = parent->m_attachedTask;
    while (task->m_nextTask != NULL) {
        task = task->m_nextTask;
    }
    task->m_nextTask = child;
}

grAdventureRingLift* grAdventureRingLift::create(s16 mdlIndex, const char* taskName) {
    grAdventureRingLift* ground = new (Heaps::StageInstance) grAdventureRingLift(taskName);
    ground->setMdlIndex(mdlIndex);
    return ground;
}

void grAdventureRingLift::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    unk150 = static_cast<grAdventureMoveGroundData*>(m_gimmickData);
    m_animSpeed = unk150->m_motionPathData.m_motionRatio;
    m_hasNodeAnim = static_cast<grAdventureRingLiftRecord*>(unk150)->m_hasNodeAnim != 0;
    makeCalcuCallback(2, Heaps::StageInstance);
    setCalcuCallbackRoot(1);
    grAdventureMoveGroundData* record = unk150;
    if (static_cast<u8>(record->m_motionPathData.m_mdlIndex) > 9 || static_cast<u8>(record->m_motionPathData.m_mdlIndex) != 0xFF) {
        m_gimmickMotionPath = grGimmickMotionPath::create(static_cast<u8>(record->m_motionPathData.m_mdlIndex), "path_locator", "grGimmickMotionPath");
        m_motionPathFlags = 3;
        m_gimmickMotionPath->setGimmickData(record);
        addChildTask(this, m_gimmickMotionPath);
        m_gimmickMotionPath->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
    }
    createIsValidTrigger(&unk150->m_isValidTrigger);
    u32 nodeIndex = 0;
    Ground::getNodeIndex(&nodeIndex, 0, "ringlift_joint");
    grNodeCallbackData* nodeData = m_calcWorldCallBack.m_nodeCallbackDatas;
    nodeData[1].m_nodeIndex = nodeIndex;
    nodeData[1].m_flags = 2;
    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    if (unk150->m_motionTrigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x32), &unk150->m_motionTrigger);
        createGimmickStatusTrigger(this, trigger, &unk150->m_motionTrigger, 1, 0);
        createGimmickStatusTrigger(this, trigger, &unk150->m_motionTrigger, 0, 0);
    }
    createSoundWork(3, 1);
    createEffectWork(3);
    setSoundEffectInfo(this, 0, &static_cast<grAdventureMoveGroundData*>(m_gimmickData)->m_moveSE[0]);
    setSoundEffectInfo(this, 1, &static_cast<grAdventureMoveGroundData*>(m_gimmickData)->m_moveSE[1]);
    setSoundEffectInfo(this, 2, &static_cast<grAdventureMoveGroundData*>(m_gimmickData)->m_moveSE[2]);
}

void grAdventureRingLift::update(float deltaFrame) {
    void (grAdventureRingLift::*frows[6])(float) = {
        &grAdventureRingLift::frowPreparation, &grAdventureRingLift::frowEntry, &grAdventureRingLift::frowStandby,
        &grAdventureRingLift::frowStart, &grAdventureRingLift::frowMoving, &grAdventureRingLift::frowStop,
    };
    (this->*frows[m_state])(deltaFrame);
    grGimmick::update(deltaFrame);
    updateCallback(0);
}

void grAdventureRingLift::frowPreparation(float deltaFrame) { }

void grAdventureRingLift::frowEntry(float deltaFrame) {
    unk150->m_motionPathData.m_motionRatio = static_cast<grAdventureRingLiftData*>(m_gimmickData)->m_motionSpeeds[advGetDifficultyLevel()];
    if (m_gimmickMotionPath->isMoveEnd()) {
        m_state = 2;
        m_gimmickMotionPath->changeNodeAnim(1, 0);
        m_gimmickMotionPath->applyEndFrame();
        m_gimmickMotionPath->m_frame = 0.0f;
    }
}

void grAdventureRingLift::frowStandby(float deltaFrame) { }

void grAdventureRingLift::frowStart(float deltaFrame) {
    m_gimmickMotionPath->startMove();
    changeNodeAnim(0, 0);
    float updateRate = m_modelAnims[0]->m_anmObjChrRes->GetUpdateRate();
    m_state = 4;
    m_motionRatio = m_animSpeed * updateRate;
    if (m_hasNodeAnim) {
        m_animFrame = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
        m_modelAnims[0]->setFrame(m_animFrame);
    }
    startGimmickSE(1);
    startGimmickEffect(1);
}

void grAdventureRingLift::frowMoving(float deltaFrame) {
    if (m_gimmickMotionPath->isMoveEnd()) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        m_state = 5;
    }
    if (m_hasNodeAnim) {
        m_animFrame -= deltaFrame * m_animSpeed;
        if (m_animFrame <= 0.0f) {
            m_animFrame = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
        }
        m_modelAnims[0]->setFrame(m_animFrame);
    }
}

void grAdventureRingLift::frowStop(float deltaFrame) {
    unk150->m_motionPathData.m_motionRatio = 1.0f;
    m_gimmickMotionPath->changeNodeAnim(0, 0);
    m_gimmickMotionPath->applyEndFrame();
    m_gimmickMotionPath->m_frame = 0.0f;
    m_gimmickMotionPath->setFrameModelAnim();
    m_state = 0;
    g_stTriggerMng->getAdvTriggerFromID(&unk150->m_motionTrigger)->setObserveFlag(false);
    stopGimmickSE(1);
    stopGimmickEffect(1);
}

void grAdventureRingLift::updateCallback(u32 index) {
    if (m_gimmickMotionPath != NULL && (m_motionPathFlags & 1) && (m_motionPathFlags & 2)) {
        grNodeCallbackData* nodeData = m_calcWorldCallBack.m_nodeCallbackDatas;
        nodeData[1].m_rot = m_gimmickMotionPath->getRot();
    }
    grGimmick::updateCallback(0);
}

void grAdventureRingLift::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static int sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, &sOwnerFlags) && static_cast<s8>(getPlayerNumber(collStatus)) == 0 && m_state == 2) {
        m_state = 3;
        lbl_40_bss_15C->helperStarWarp(true);
    }
}

void grAdventureRingLift::notifyEventOnTrigger(int flag) {
    if (m_state == 0) {
        m_state = 1;
        m_gimmickMotionPath->setFrame(0.0f);
        m_gimmickMotionPath->startMove();
        startGimmickSE(0);
        startGimmickEffect(0);
    }
}

void grAdventureRingLift::notifyEventOffTrigger(int flag) { }

grAdventureRingLift::~grAdventureRingLift() { }
