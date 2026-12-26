#include <gr/gr_gimmick_motion_path.h>
#include <gf/gf_model.h>
#include <gr/gr_visible_production_material_motion.h>
#include <mt/mt_prng.h>
#include <sora_adv_stage/gr_adventure_move_ground.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: the start indices into the two visible-production arrays, as in grAdventureMotionGround.
// MATCH-ONLY: the zero-initialized ones live in .data in the original, which pools all four.
#pragma section ".data" ".data"
__declspec(section ".data") static u32 sSEProductionIndex0 = 0;
__declspec(section ".data") static u32 sSEProductionIndex1 = 0;
static u32 sEffectProductionIndex0 = 4;
static u32 sEffectProductionIndex1 = 4;

grAdventureMoveGround* grAdventureMoveGround::create(s16 mdlIndex, const char* taskName) {
    grAdventureMoveGround* ground = new (Heaps::StageInstance) grAdventureMoveGround(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMoveGround::grAdventureMoveGround(const char* taskName) : grYakumono(taskName) {
    unk150 = NULL;
    m_transparencySettings = 0xE;
}

grAdventureMoveGround::~grAdventureMoveGround() { }

void grAdventureMoveGround::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    unk150 = static_cast<grAdventureMoveGroundData*>(m_gimmickData);
    unk150->m_motionPathData.m_motionRatio = unk150->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    createMoveGroundMotionPath(data);
    createIsValidTrigger(&unk150->m_isValidTrigger);
    createSoundEffectVisibleProductionForExcel((u32)unk150->m_seProduction0, (u32)&sSEProductionIndex0, (u32)&m_visibleProductions[0]);
    createSoundEffectVisibleProductionForExcel((u32)unk150->m_seProduction1, (u32)&sSEProductionIndex1, (u32)&m_visibleProductions[10]);
    createEffectVisibleProductionForExcel(unk150->m_effectProduction0, &sEffectProductionIndex0, &m_visibleProductions[0]);
    createEffectVisibleProductionForExcel(unk150->m_effectProduction1, &sEffectProductionIndex1, &m_visibleProductions[10]);
    if (unk150->m_productionFlags & 1) {
        u32 animIndex = unk150->m_matAnimIndex;
        m_visibleProductions[9] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex);
        u32 animIndex2 = unk150->m_matAnimIndex;
        m_visibleProductions[19] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex2);
    }
    if (unk150->m_productionFlags & 2) {
        createFadeVisibleProduction(unk150->m_matAnimIndex);
    }
}

void grAdventureMoveGround::createMoveGroundMotionPath(gfArchive* data) {
    grGimmickMotionPathInfo motionPathInfo = { NULL, NULL, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = data;
    motionPathInfo.m_motionPathData = &unk150->m_motionPathData;
    motionPathInfo.m_0xc = unk150->m_defaultSE;
    motionPathInfo.m_0x10 = reinterpret_cast<grGimmick::SimpleEffectData*>(unk150->m_moveSE);
    motionPathInfo.m_0x14 = reinterpret_cast<grGimmick::SimpleEffectData*>(unk150->m_endSE);
    motionPathInfo.m_0x18 = unk150->m_defaultEffect;
    motionPathInfo.m_0x1c = reinterpret_cast<grGimmick::SimpleEffectData*>(unk150->m_moveEffect);
    motionPathInfo.m_0x20 = reinterpret_cast<grGimmick::SimpleEffectData*>(unk150->m_endEffect);
    createAttachMotionPath(&motionPathInfo, &unk150->m_motionTrigger, "path_locator");
}

void grAdventureMoveGround::changeMotionPathRandomSE(u32 range) {
    int id;
    int offset;
    if (range >= 1) {
        offset = (int)(randf() * range) % (int)range;
        for (int i = 0; i < 5; i++) {
            if (unk150->m_moveSE[i].m_id > 0) {
                id = offset + unk150->m_moveSE[i].m_id;
                grGimmickMotionPath* path = m_gimmickMotionPath;
                if (id > 0) {
                    path->m_soundEffects[i + 3].m_id = id;
                }
            }
        }
        if (unk150->m_endSE[0].m_id > 0) {
            id = offset + unk150->m_endSE[0].m_id;
            grGimmickMotionPath* path = m_gimmickMotionPath;
            if (id > 0) {
                path->m_soundEffects[8].m_id = id;
            }
        }
        if (unk150->m_endSE[1].m_id > 0) {
            id = offset + unk150->m_endSE[1].m_id;
            grGimmickMotionPath* path = m_gimmickMotionPath;
            if (id > 0) {
                path->m_soundEffects[9].m_id = id;
            }
        }
        if (unk150->m_endSE[2].m_id > 0) {
            id = offset + unk150->m_endSE[2].m_id;
            grGimmickMotionPath* path = m_gimmickMotionPath;
            if (id > 0) {
                path->m_soundEffects[10].m_id = id;
            }
        }
    }
}

void grAdventureMoveGround::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&unk150->m_isValidTrigger, true)) {
        if (unk150->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    } else {
        if (!unk150->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    }
    if (g_stTriggerMng->getTriggerFlag(&unk150->m_motionTrigger, false) == true) {
        m_gimmickMotionPath->setFrame((float)m_gimmickMotionPath->m_frameCount);
        m_gimmickMotionPath->setFrameModelAnim();
    }
}

void grAdventureMoveGround::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

// TODO: clean up, give variables real names
namespace jj_272C78 {
extern "C" void setVisibility__6GroundFUl(void);

extern "C" void setVisibility__21grAdventureMoveGroundFUl(void) {
    setVisibility__6GroundFUl();
}
}

void grAdventureMoveGround::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, reinterpret_cast<int*>(&sOwnerFlags))) {
        if ((s8)getPlayerNumber(collStatus) == 0) {
            g_stTriggerMng->setTriggerFlag(&unk150->m_landingTrigger);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_272CEC {
extern "C" void dbDispInvalidatedByCameraClippingSphere__21grAdventureMoveGroundFv(void) {}
}
