#include <sora_adv_stage/gr_adventure_break_floor.h>
#include <gf/gf_model.h>
#include <sora_adv_stage/gr_adventure_common.h>

grAdventureBreakFloor* grAdventureBreakFloor::create(s16 mdlIndex, const char* taskName) {
    grAdventureBreakFloor* ground = new (Heaps::StageInstance) grAdventureBreakFloor(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureBreakFloor::~grAdventureBreakFloor() { }

// BYTES: the "effect_locator" node name. The original's inline set-up helper keeps it in a weak @STRING group that the
// linker shares between the stage units (this one reads the copy that sits in gr_adventure_block_mng's .data); naming
// the shared string here gives the same relocation without a second copy in this unit.
extern "C" const char lbl_40_data_4BF0[];

// The sound and effect slot set-ups that the melee gimmicks share (an id of 0 or less leaves the slot unused).
inline void setSoundEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset) {
    if (data->m_id > 0) {
        gimmick->m_soundEffects[index].m_id = data->m_id;
        gimmick->m_soundEffects[index].m_repeatFrame = data->m_repeatFrame;
        gimmick->m_soundEffects[index].m_nodeIndex = (u32)data->m_nodeIndex;
        gimmick->m_soundEffects[index].m_endFrame = data->m_endFrame;
        gimmick->m_soundEffects[index].m_generatorIndex = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

inline void setEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset, float scale) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, lbl_40_data_4BF0);
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

inline void setDefaultSoundEffect(grGimmick* gimmick, u32 index, int soundId, Vec2f offset) {
    gimmick->m_soundEffects[index].m_id = soundId;
    gimmick->m_soundEffects[index].m_repeatFrame = 0;
    gimmick->m_soundEffects[index].m_nodeIndex = 0;
    gimmick->m_soundEffects[index].m_endFrame = 0;
    gimmick->m_soundEffects[index].m_offsetPos = offset;
}

void grAdventureBreakFloor::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickBreakFloorData*>(m_gimmickData);
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(0);
    unk158 = m_data->m_breakFrames[advGetDifficultyLevel()];
    createIsValidTrigger(&m_data->m_validTrigger);
    createSoundWork(5, 1);
    createEffectWork(5);
    for (u32 i = 0; i < 5; i++) {
        if (m_data->m_sounds[i].m_id > 0) {
            setSoundEffectInfo(this, i, &m_data->m_sounds[i], Vec2f(0.0f, 0.0f));
        }
        if (m_data->m_effects[i].m_id > 0) {
            setEffectInfo(this, i, &m_data->m_effects[i], Vec2f(0.0f, 0.0f), 1.0f);
        }
    }
    if (static_cast<u32>(m_data->m_sounds[0].m_id) == 0xFFFFFFFF) {
        setDefaultSoundEffect(this, 0, 0x2268, Vec2f(0.0f, 0.0f));
    }
    updateG3dProcCalcWorld();
    Vec3f pos;
    getNodePosition(&pos, 0, static_cast<u32>(0));
    setPos(&pos);
}

void grAdventureBreakFloor::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
        if (m_data->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
}

void grAdventureBreakFloor::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    switch (m_isLanded) {
    case 1:
        if (m_timer >= (float)unk158) {
            m_isLanded = 2;
        }
        break;
    case 2:
        changeNodeAnim(0, 0);
        for (u32 index = 0; index < 5; index++) {
            stopGimmickSE(index);
        }
        for (int index = 0; index < 5; index++) {
            startGimmickSE(index);
        }
        for (u32 index = 0; index < 5; index++) {
            stopGimmickEffect(index);
        }
        for (int index = 0; index < 5; index++) {
            startGimmickEffect(index);
        }
        setEnableCollisionStatus(false);
        m_isLanded = 3;
        break;
    case 3: {
        u32 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
        u32 frame = m_modelAnims[0]->m_anmObjChrRes->GetFrame();
        if (frame == animLength) {
            setVisibility(0);
        }
        if (m_data->unk1E0 != 0 && m_timer >= (float)m_data->unk1E0) {
            m_isLanded = 4;
        }
        break;
    }
    case 4:
        setVisibility(1);
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        setEnableCollisionStatus(true);
        m_isLanded = 0;
        break;
    }
    m_timer += deltaFrame;
    grGimmick::updateCallback(0);
}

void grAdventureBreakFloor::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask__6GroundFP12grCollStatusPi(this, collStatus, reinterpret_cast<int*>(&sOwnerFlags)) && isFirstContact) {
        g_stTriggerMng->setTriggerFlag(&m_data->m_breakTrigger);
        m_isLanded = 1;
        m_timer = 0.0f;
    }
}
