#define GR_ADVENTURE_ENEMY_CREATOR_IMPL // the members and the data record that only this unit describes
#define ST_TRIGGER_DATA_BYTE_VIEW
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo here, so Input's vtable is in this unit's .data
#define YK_STAGE_NO_BIND_TAIL // the damage transactor vtables stop at checkDownDamage in this unit
// BYTES: the four below set the order of the weak vtables in .data (see the headers that read them)
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED
#define SO_COLLISION_HIT_DATA_FLAG_WORD // startup fills the flag word of the hit sphere

#include <cm/cm_camera_controller.h>
#include <gf/gf_model.h>
#include <gr/gr_adventure_motion_ground.h>
#include <gr/gr_gimmick_motion_path.h>
#include <mt/mt_ps_minmax.h>
#include <st/st_trigger.h>
#include <yk/yk_normal.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_enemy_creator.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>

// HYPOTHESIS: the name and parameters are from the other stage units (gr_adventure_move4_ground.cpp). The literal stays in
// this unit's own weak string group, as in the original.
inline void setEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

grAdventureEnemyCreator* grAdventureEnemyCreator::create(s16 mdlIndex, const char* taskName) {
    grAdventureEnemyCreator* ground = new (Heaps::StageInstance) grAdventureEnemyCreator(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureEnemyCreator::~grAdventureEnemyCreator() { }

// BYTES: HYPOTHESIS name; an inline helper with both corners as arguments: the getPos() temporaries are one group on the
// stack and the second corner is evaluated first.
// TODO(match): the original selects into the difference's own register (psMinInPlace / psMaxInPlace of gf_3d_scene.cpp);
// with mt_ps_minmax.h two instructions (0x6A8, 0x6B8) use f0 instead of f1.
inline void setPopArea(Rect2D* area, const Vec2f& p1, const Vec2f& p2) {
    area->m_left = psMin(p1.m_x, p2.m_x);
    area->m_right = psMin(p1.m_y, p2.m_y);
    area->m_up = psMax(p1.m_x, p2.m_x);
    area->m_down = psMax(p1.m_y, p2.m_y);
}

void grAdventureEnemyCreator::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grAdventureEnemyCreatorData*>(getGimmickData());
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(1);
    Vec3f startPos(m_data->m_pos.m_x, m_data->m_pos.m_y, 0.0f);
    setPos(&startPos);
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];

    grGimmickMotionPathInfo motionPathInfo = { 0, 0, false, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = data;
    motionPathInfo.m_motionPathData = &m_data->m_motionPathData;
    createAttachMotionPath(&motionPathInfo, &m_data->m_motionTrigger, "path_locator");

    m_hitData.m_startOffsetPos.m_x = m_data->m_hitStartOffset.m_x;
    m_hitData.m_startOffsetPos.m_y = m_data->m_hitStartOffset.m_y;
    m_hitData.m_startOffsetPos.m_z = m_data->m_hitStartOffset.m_z;
    m_hitData.m_endOffsetPos.m_x = m_data->m_hitEndOffset.m_x;
    m_hitData.m_endOffsetPos.m_y = m_data->m_hitEndOffset.m_y;
    m_hitData.m_endOffsetPos.m_z = m_data->m_hitEndOffset.m_z;
    m_hitData.m_size = m_data->m_hitSize;
    m_hitData.m_nodeIndex = 0;
    m_hitData.m_part = 0;
    m_hitData.m_height = 1;
    m_hitData.m_0x1c_3 = 0;
    m_hitData.m_shapeType = m_data->m_hitShape != 0;
    m_hitSet.m_elements = &m_hitData;
    m_hitSet.m_size = 1;
    m_dataGroup.m_hitDataSimpleSet = NULL;
    m_dataGroup.m_hitDataSet = &m_hitSet;
    m_dataGroup.m_hitGroupIndex = 0;
    m_ykData.m_dataGroupNum = 1;
    m_ykData.m_dataGroups = &m_dataGroup;

    ykInitInfo info = { 0, 0, 0x2710, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_pos = &getPos();
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Enemy, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);

    setPopArea(&unk164, Vec2f(getPos().m_x - 50.0f, getPos().m_y - 50.0f), Vec2f(getPos().m_x + 50.0f, getPos().m_y + 50.0f));

    createIsValidTrigger(&m_data->m_validTrigger);
    unk15C = m_data->m_scaledCount;
    createSoundWork(3, 1);
    if (static_cast<u32>(m_data->m_soundId0) == 0xFFFFFFFF) {
        m_data->m_soundId0 = 0x227F;
    }
    setBlockSoundEffect(this, 0, m_data->m_soundId0);
    if (static_cast<u32>(m_data->m_soundId1) == 0xFFFFFFFF) {
        m_data->m_soundId1 = 0x75;
    }
    setBlockSoundEffect(this, 1, m_data->m_soundId1);
    createEffectWork(3);
    setBlockEffect(this, 0, m_data->m_effectId0);
    grAdventureMotionGroundSEData effect1 = { 0x0103002A, 0, 0, 0 };
    effect1.m_nodeIndex = Ground::getNodeIndex(0, "Cores");
    setEffectInfo(this, 1, &effect1);
    grAdventureMotionGroundSEData effect2 = { 0x0103003A, 0, 0, 0 };
    effect2.m_nodeIndex = Ground::getNodeIndex(0, "Cores");
    setEffectInfo(this, 2, &effect2);
}

void grAdventureEnemyCreator::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true)) {
        if (m_data->m_validTrigger.m_isValid == true) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_motionTrigger, false) == true) {
        m_gimmickMotionPath->setFrame(m_gimmickMotionPath->m_frameCount);
        m_gimmickMotionPath->setFrameModelAnim();
    }
    unk174 = (stActTriggerEnemyPop*)g_stTriggerMng->getEnemyGenerator(&m_data->unkA0);
}

void grAdventureEnemyCreator::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (CameraController::getInstance()) {
        stActTriggerEnemyPopData* popData = unk174->m_data;
        popData->unk28[0] = m_data->m_enemyOffset.m_x + getPos().m_x;
        popData = unk174->m_data;
        popData->unk28[1] = m_data->m_enemyOffset.m_y + getPos().m_y;
        if (CameraController::getInstance()->isIntersect(&unk164) == true) {
            if (static_cast<int>(m_state) == 0) {
                m_state = 1;
            }
        } else if (m_state == 2) {
            m_state = 3;
        }
        switch (m_state) {
        case 0:
        case 2:
            if (unk154 > 0.0f) {
                unk154 -= deltaFrame;
                if (unk154 <= 0.0f) {
                    unk154 = 0.0f;
                    changeNodeAnim(0, 0);
                }
            }
            if (unk174->isEnemyCreate()) {
                Vec3f pos = getPos();
                pos.m_x += m_data->m_enemyOffset.m_x;
                startGimmickSE(0);
                startGimmickEffect(0);
                setPosGimmickEffect(0, &pos);
            }
            break;
        case 1:
            m_data->unkA0.m_isValid = true;
            g_stTriggerMng->setTriggerFlag(&m_data->unkA0);
            m_state = 2;
            break;
        case 3:
            m_data->unkA2 &= ~1; // BYTES: a byte mask, not the bit-field store of m_isValid = false
            g_stTriggerMng->setTriggerFlag(&m_data->unkA0);
            m_state = 0;
            break;
        case 4:
            if (unk158 > 0.0f) {
                unk158 -= deltaFrame;
                if (unk158 <= 0.0f) {
                    unk158 = 0.0f;
                    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
                    setVisibility(0);
                }
            }
            break;
        }
    }
    grGimmick::updateCallback(0);
}

void grAdventureEnemyCreator::setValid(u32 unk1) {
    grYakumono::setValid(unk1);
    if (unk1 == 0) {
        m_state = 5;
    } else {
        m_state = 0;
    }
}

void grAdventureEnemyCreator::setValidAttachedEffect(u32 unk1) {
    grYakumono::setValidAttachedEffect(unk1);
    if (unk1 == 0) {
        m_state = 5;
    } else {
        m_state = 0;
    }
}

// MATCH-ONLY: __restrict lets the damage be loaded before the registers are saved, without a change of the symbol.
void grAdventureEnemyCreator::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    unk15C -= static_cast<int>(damage->unk4);
    changeNodeAnim(1, 0);
    changeMatColAnim(0, 0);
    unk154 = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (unk15C <= 0) {
        startGimmickSE(1);
        startGimmickEffect(1);
        Vec3f pos = getPos();
        setPosGimmickEffect(1, &pos);
        disableHit(0, 0);
        m_state = 4;
        m_data->unkA2 &= ~1; // BYTES: a byte mask, not the bit-field store of m_isValid = false
        g_stTriggerMng->setTriggerFlag(&m_data->unkA0);
        g_stTriggerMng->setTriggerFlag(&m_data->unk9C);
        changeMatColAnim(1, 0);
        unk158 = m_modelAnims[0]->m_anmObjMatClrRes->m_anmMatClrFile.ptr()->m_animLength;
    } else {
        // The sound level of the attack.
        switch (static_cast<int>(damage->unk70 >> 30)) {
        case 0:
            setBlockSoundEffect(this, 2, 0xC6);
            break;
        case 1:
            setBlockSoundEffect(this, 2, 0xC7);
            break;
        case 2:
            setBlockSoundEffect(this, 2, 0xC8);
            break;
        case 3:
            setBlockSoundEffect(this, 2, 0xC9);
            break;
        }
        startGimmickSE(2);
        startGimmickEffect(2);
    }
}
