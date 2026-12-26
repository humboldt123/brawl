#define ST_TRIGGER_CB_VIRTUAL_UPDATES // the callback vtables this unit emits hold the three update functions
#include <gf/gf_model.h>
#include <gr/gr_gimmick_motion_path.h>
#include <memory.h>
#include <revolution/OS/OSError.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_shutter.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <st/st_trigger_actor_common.h>

// HYPOTHESIS: the start indices into the two visible-production arrays for the sound and effect productions (the
// first objects of the unit's .data, as in grAdventureMotionGround).
// MATCH-ONLY: the zero-initialized ones live in .data in the original, which pools all four.
#pragma section ".data" ".data"
__declspec(section ".data") static u32 sSEProductionIndex0 = 0;
__declspec(section ".data") static u32 sSEProductionIndex1 = 0;
static u32 sEffectProductionIndex0 = 4;
static u32 sEffectProductionIndex1 = 4;

grAdventureShutter* grAdventureShutter::create(s16 mdlIndex, const char* taskName) {
    grAdventureShutter* ground = new (Heaps::StageInstance) grAdventureShutter(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureShutter::~grAdventureShutter() { }

void grAdventureShutter::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_shutterData = static_cast<grAdventureShutterData*>(unk150 = static_cast<grAdventureMoveGroundData*>(m_gimmickData));
    m_shutterData->m_motionPathData.m_motionRatio = m_shutterData->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    createMoveGroundMotionPath(data);
    createSoundWork(8, 1);
    createEffectWork(8);
    // BYTES: the ids are tested here and again inside the set-up helpers (without the outer tests startup is 97.9%).
    for (u32 i = 0; i < 3; i++) {
        if (m_shutterData->m_endSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 5, &m_shutterData->m_endSE[i]);
        }
        if (m_shutterData->m_endEffect[i].m_id > 0) {
            setBlockEffect(this, i + 5, m_shutterData->m_endEffect[i].m_id);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (m_shutterData->m_moveSE[i].m_id > 0) {
            setSoundEffectInfo(this, i, &m_shutterData->m_moveSE[i]);
        }
        if (m_shutterData->m_moveEffect[i].m_id > 0) {
            setEffectInfo(this, i, &m_shutterData->m_moveEffect[i]);
        }
    }
    createIsValidTrigger(&m_shutterData->m_isValidTrigger);
    createSoundEffectVisibleProductionForExcel((u32)m_shutterData->m_seProduction0, (u32)&sSEProductionIndex0, (u32)&m_visibleProductions[0]);
    createSoundEffectVisibleProductionForExcel((u32)m_shutterData->m_seProduction1, (u32)&sSEProductionIndex1, (u32)&m_visibleProductions[10]);
    createEffectVisibleProductionForExcel(m_shutterData->m_effectProduction0, &sEffectProductionIndex0, &m_visibleProductions[0]);
    createEffectVisibleProductionForExcel(m_shutterData->m_effectProduction1, &sEffectProductionIndex1, &m_visibleProductions[10]);
    if (m_gimmickMotionPath != NULL && m_shutterData->m_motionTrigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_MotionPath, &m_shutterData->m_motionTrigger);
        trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerMotionPathMoveStart(m_gimmickMotionPath, -m_shutterData->m_returnRatio));
        OSReport("ShutterActor\n");
    }
}

void grAdventureShutter::createMoveGroundMotionPath(gfArchive* data) {
    grGimmickMotionPathInfo motionPathInfo = { NULL, NULL, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = data;
    motionPathInfo.m_motionPathData = &m_shutterData->m_motionPathData;
    createAttachMotionPath(&motionPathInfo, &m_shutterData->m_motionTrigger, "path_locator");
}

void grAdventureShutter::update(float deltaFrame) {
    float frameSpeed = m_gimmickMotionPath->m_frameSpeed;
    u8 pathState = m_gimmickMotionPath->m_state;
    u32 i;
    int j;
    int offset;
    if (frameSpeed > 0.0f && m_gimmickMotionPath->getFrame() <= frameSpeed) {
        for (i = 0; i < 5; i++) {
            stopGimmickSE(i);
        }
        if (m_shutterData->m_endSE[0].m_endFrame != 0) {
            stopGimmickSE(5);
        }
        if (m_shutterData->m_endSE[1].m_endFrame != 0) {
            stopGimmickSE(6);
        }
        for (j = 0; j < 5; j++) {
            startGimmickSE(j);
        }
    }
    if (m_gimmickMotionPath->m_frameSpeed < 0.0f && m_prevFrameSpeed >= 0.0f) {
        stopGimmickSE(5);
        stopGimmickSE(6);
        // MATCH-ONLY: m_moveSE[i] written with an explicit byte offset, and counters shared by the loops. The plain
        // for loop over m_moveSE[i] is 99.66%: only the registers of the counter and the offset are swapped.
        i = 0;
        offset = 0;
        do {
            if (reinterpret_cast<grAdventureMotionGroundSEData*>(reinterpret_cast<u8*>(m_shutterData->m_moveSE) + offset)->m_endFrame != 0) {
                stopGimmickSE(i);
            }
            i++;
            offset += sizeof(grAdventureMotionGroundSEData);
        } while (i < 5);
        startGimmickSE(5);
        startGimmickSE(6);
    }
    if (m_prevPathState == 1 && pathState == 0) {
        if (m_shutterData->m_endSE[0].m_endFrame != 0) {
            stopGimmickSE(5);
        }
        if (m_shutterData->m_endSE[1].m_endFrame != 0) {
            stopGimmickSE(6);
        }
        startGimmickSE(7);
    }
    m_prevPathState = m_gimmickMotionPath->m_state;
    m_prevFrameSpeed = m_gimmickMotionPath->m_frameSpeed;
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}
