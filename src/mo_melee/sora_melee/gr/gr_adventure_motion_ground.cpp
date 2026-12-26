#define ST_TRIGGER_IMPL // the stTriggerCB vtable carries the three update slots (sizes the unit .data)
#include <gr/gr_adventure_motion_ground.h>
#include <gf/gf_model.h>
#include <gr/gr_visible_production_material_motion.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <st/st_trigger.h>

grAdventureMotionGround* grAdventureMotionGround::create(s16 mdlIndex, const char* taskName) {
    grAdventureMotionGround* ground = new (Heaps::StageInstance) grAdventureMotionGround(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMotionGround::grAdventureMotionGround(const char* taskName) : grYakumono(taskName) {
    m_data = NULL;
    m_transparencySettings = 0xE;
}

grAdventureMotionGround::~grAdventureMotionGround() { }

inline void setEndEffectInfo(grGimmick* gimmick, u32 index, int id, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (id > 0) {
        gimmick->m_effects[index].m_id = id;
        gimmick->m_effects[index].m_repeatFrame = 0;
        gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        gimmick->m_effects[index].m_endFrame = 0;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

void grAdventureMotionGround::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickMotionGroundData*>(m_gimmickData);
    m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    createSoundWork(11, 1);
    createEffectWork(11);
    for (u32 i = 0; i < 3; i++) {
        if (m_data->m_defaultSE[i].m_id > 0) {
            setSoundEffectInfo(this, i, &m_data->m_defaultSE[i]);
        }
        if (m_data->m_endSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 8, &m_data->m_endSE[i]);
        }
        if (m_data->m_defaultEffect[i].m_id > 0) {
            setEffectInfo(this, i, &m_data->m_defaultEffect[i]);
        }
        if (m_data->m_endEffect[i].m_id > 0) {
            setEndEffectInfo(this, i + 8, m_data->m_endEffect[i].m_id);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (m_data->m_moveSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 3, &m_data->m_moveSE[i]);
        }
        if (m_data->m_moveEffect[i].m_id > 0) {
            setEffectInfo(this, i + 3, &m_data->m_moveEffect[i]);
        }
    }
    defaultSE();
    defaultEffect();
    if (m_data->m_motionTrigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0x33, &m_data->m_motionTrigger);
        stActTriggerMotionBind* bind = new (Heaps::StageInstance) stActTriggerMotionBind(this, m_motionRatio);
        stActTriggerMotionStop* stop = new (Heaps::StageInstance) stActTriggerMotionStop(this, m_motionRatio);
        if (m_data->m_motionTrigger.m_isValid) {
            trigger->setValidEdgeCallback(bind);
            trigger->setUnValidEdgeCallback(stop);
        } else {
            trigger->setValidEdgeCallback(stop);
            trigger->setUnValidEdgeCallback(bind);
            changeNodeAnim(0, 0);
            changeTexSrtAnim(0, 0);
        }
    } else {
        changeNodeAnim(0, 0);
        changeTexSrtAnim(0, 0);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(0);
    createIsValidTrigger(&m_data->m_isValidTrigger);
    createSoundEffectVisibleProductionForExcel(m_data->m_seProduction0, 0, &m_visibleProductions[0]);
    createSoundEffectVisibleProductionForExcel(m_data->m_seProduction1, 0, &m_visibleProductions[10]);
    createEffectVisibleProductionForExcel(m_data->m_effectProduction0, 4, &m_visibleProductions[0]);
    createEffectVisibleProductionForExcel(m_data->m_effectProduction1, 4, &m_visibleProductions[10]);
    if (m_data->m_productionFlags & 1) {
        u32 animIndex = m_data->m_matAnimIndex;
        m_visibleProductions[9] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex);
        u32 animIndex2 = m_data->m_matAnimIndex;
        m_visibleProductions[19] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex2);
        if (m_data->m_matAnimIndex == 0) {
            m_modelAnims[0]->unbindMatColAnim(m_sceneModels[0]);
        }
    }
    if (m_data->m_productionFlags & 2) {
        createFadeVisibleProduction(m_data->m_matAnimIndex);
    }
}

void grAdventureMotionGround::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&m_data->m_isValidTrigger, true)) {
        if (m_data->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    } else {
        if (!m_data->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    }
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_motionTrigger, false) == true) {
        grGimmick::changeNodeAnim(0, 0);
        m_modelAnims[0]->m_anmObjChrRes->SetFrame(m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength);
    }
}

void grAdventureMotionGround::update(float deltaFrame) {
    Vec3f pos;
    getNodePosition(&pos, 0, (u32)0);
    setPos(&pos);
    updateSEandEffect();
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureMotionGround::updateSEandEffect() {
    nw4r::g3d::AnmObjChrRes* anmChr = m_modelAnims[0]->m_anmObjChrRes;
    if (anmChr != NULL && anmChr->m_anmChrFile.ptr()->m_animLength > 1) {
        float frame = anmChr->GetFrame();
        u16 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
        if (m_modelAnims[0]->getUpdateRate() > 0.0f && frame < m_motionRatio) {
            startMoveSE();
            startMoveEffect();
            if (m_modelAnims[0]->m_resFile.GetResAnmChr((u32)0).ptr()->m_loopMode == 1) {
                setMotionAttack();
            }
        }
        if (frame + m_motionRatio >= animLength && frame < animLength) {
            if (m_modelAnims[0]->m_resFile.GetResAnmChr((u32)0).ptr()->m_loopMode == 1) {
                m_modelAnims[0]->m_anmObjChrRes->SetFrame(frame - animLength);
                disableAttack(0);
            }
        }
    }
}

void grAdventureMotionGround::setMotionAttack() { }

void grAdventureMotionGround::changeNodeAnim(u32 chrIndex, u32 modelAnimIndex) {
    grGimmick::changeNodeAnim(chrIndex, modelAnimIndex);
    startMoveSE();
    startMoveEffect();
}

void grAdventureMotionGround::defaultSE() {
    startGimmickSE(0);
    startGimmickSE(1);
    startGimmickSE(2);
}

void grAdventureMotionGround::defaultEffect() {
    startGimmickEffect(0);
    startGimmickEffect(1);
    startGimmickEffect(2);
}

void grAdventureMotionGround::startMoveSE() {
    for (u32 i = 0; i < 5; i++) {
        stopGimmickSE(i + 3);
    }
    for (int i = 0; i < 5; i++) {
        startGimmickSE(i + 3);
    }
}

void grAdventureMotionGround::startMoveEffect() {
    for (u32 i = 0; i < 5; i++) {
        stopGimmickEffect(i + 3);
    }
    for (int i = 0; i < 5; i++) {
        startGimmickEffect(i + 3);
    }
}

void grAdventureMotionGround::endMoveSE() {
    for (u32 i = 0; i < 3; i++) {
        stopGimmickSE(i + 8);
    }
    for (int i = 0; i < 3; i++) {
        startGimmickSE(i + 8);
    }
}

void grAdventureMotionGround::endMoveEffect() {
    for (u32 i = 0; i < 3; i++) {
        stopGimmickEffect(i + 8);
    }
    for (int i = 0; i < 3; i++) {
        startGimmickEffect(i + 8);
    }
}

void grAdventureMotionGround::setVisibility(u32 unk1) {
    Ground::setVisibility(unk1);
}

void grAdventureMotionGround::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static int sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, &sOwnerFlags)) {
        if ((s8)getPlayerNumber(collStatus) == 0 && isFirstContact) {
            g_stTriggerMng->setTriggerFlag(&m_data->m_landingTrigger);
        }
    }
}

void grAdventureMotionGround::dbDispInvalidatedByCameraClippingSphere() {
    grGimmick::dbDispInvalidatedByCameraClippingSphere();
}
