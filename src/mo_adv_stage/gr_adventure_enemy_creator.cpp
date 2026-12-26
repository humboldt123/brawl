#define ST_TRIGGER_DATA_BYTE_VIEW // BYTES: the valid bit of a trigger is written as a byte field here
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define SO_COLLISION_HIT_DATA_FLAG_WORD // startup fills the flag word of the hit sphere
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED
#include <cm/cm_camera_controller.h>
#include <gf/gf_model.h>
#include <gr/gr_gimmick_motion_path.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/g3d/g3d_anmchr.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <so/damage/so_damage.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_enemy_creator.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <yk/yk_normal.h>

grAdventureEnemyCreator* grAdventureEnemyCreator::create(s16 mdlIndex, const char* taskName) {
    grAdventureEnemyCreator* ground = new (Heaps::StageInstance) grAdventureEnemyCreator(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureEnemyCreator::~grAdventureEnemyCreator() { }

// HYPOTHESIS: the name. The box around two corners, in any order.
inline void setAABBox(clAABBox2D* box, const Vec2f& p0, const Vec2f& p1) {
    box->m_unk1 = psMin(p0.m_x, p1.m_x);
    box->m_unk2 = psMin(p0.m_y, p1.m_y);
    box->m_unk3 = psMax(p0.m_x, p1.m_x);
    box->m_unk4 = psMax(p0.m_y, p1.m_y);
}

void grAdventureEnemyCreator::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grAdventureEnemyCreatorData*>(getGimmickData());
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(1);
    Vec3f creatorPos(m_data->m_pos.m_x, m_data->m_pos.m_y, 0.0f);
    setPos(&creatorPos);
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    grGimmickMotionPathInfo motionPathInfo = { data, &m_data->m_motionPathData, false, true, NULL, NULL, NULL, NULL, NULL, NULL };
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

    ykInitInfo info = { 0, 0, 10000, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_pos = &getPos();
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Enemy, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    setYakumono(new (Heaps::StageInstance) Config(&info));

    setAABBox(&m_area, Vec2f(getPos().m_x - 50.0f, getPos().m_y - 50.0f), Vec2f(getPos().m_x + 50.0f, getPos().m_y + 50.0f));
    createIsValidTrigger(&m_data->m_validTrigger);
    m_hp = m_data->m_hp;
    createSoundWork(3, 1);
    if (m_data->m_popSE == -1) {
        m_data->m_popSE = 0x227F;
    }
    setBlockSoundEffect(this, 0, m_data->m_popSE);
    if (m_data->m_breakSE == -1) {
        m_data->m_breakSE = 0x75;
    }
    setBlockSoundEffect(this, 1, m_data->m_breakSE);
    createEffectWork(3);
    setBlockEffect(this, 0, m_data->m_popEffect);
    grAdventureMotionGroundSEData breakEffect = { 0x103002A, 0, 0, 0 };
    breakEffect.m_nodeIndex = Ground::getNodeIndex(0, "Cores");
    setEffectInfo(this, 1, &breakEffect);
    grAdventureMotionGroundSEData damageEffect = { 0x103003A, 0, 0, 0 };
    damageEffect.m_nodeIndex = Ground::getNodeIndex(0, "Cores");
    setEffectInfo(this, 2, &damageEffect);
}

// BYTES: the valid bit is cleared with a byte mask (rlwinm 24..30); "m_isValid = false" gives the mask of a whole word.
static inline void clearIsValid(stTriggerData* trigger) {
    reinterpret_cast<u8*>(trigger)[2] &= 0xFE;
}

void grAdventureEnemyCreator::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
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
    m_enemyPop = reinterpret_cast<stActTriggerEnemyPop*>(g_stTriggerMng->getEnemyGenerator(&m_data->m_enemyTrigger));
}

void grAdventureEnemyCreator::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (CameraController::getInstance()) {
        stActTriggerEnemyPopData* popData = m_enemyPop->m_data;
        popData->unk28[0] = m_data->m_popOffset.m_x + getPos().m_x;
        popData = m_enemyPop->m_data;
        popData->unk28[1] = m_data->m_popOffset.m_y + getPos().m_y;
        if (CameraController::getInstance()->isIntersect(reinterpret_cast<const Rect2D*>(&m_area)) == true) {
            if (static_cast<int>(m_state) == State_Wait) {
                m_state = State_Start;
            }
        } else if (m_state == State_Create) {
            m_state = State_Stop;
        }
        switch (m_state) {
        case State_Wait:
        case State_Create:
            if (m_damageFrame > 0.0f) {
                m_damageFrame -= deltaFrame;
                if (m_damageFrame <= 0.0f) {
                    m_damageFrame = 0.0f;
                    changeNodeAnim(0, 0);
                }
            }
            if (m_enemyPop->isEnemyCreate()) {
                Vec3f pos = getPos();
                pos.m_x += m_data->m_popOffset.m_x;
                startGimmickSE(0);
                startGimmickEffect(0);
                setPosGimmickEffect(0, &pos);
            }
            break;
        case State_Start:
            m_data->m_enemyTrigger.m_isValid = true;
            g_stTriggerMng->setTriggerFlag(&m_data->m_enemyTrigger);
            m_state = State_Create;
            break;
        case State_Stop:
            clearIsValid(&m_data->m_enemyTrigger);
            g_stTriggerMng->setTriggerFlag(&m_data->m_enemyTrigger);
            m_state = State_Wait;
            break;
        case State_Break:
            if (m_breakFrame > 0.0f) {
                m_breakFrame -= deltaFrame;
                if (m_breakFrame <= 0.0f) {
                    m_breakFrame = 0.0f;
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
        m_state = State_Invalid;
    } else {
        m_state = State_Wait;
    }
}

void grAdventureEnemyCreator::setValidAttachedEffect(u32 unk1) {
    grYakumono::setValidAttachedEffect(unk1);
    if (unk1 == 0) {
        m_state = State_Invalid;
    } else {
        m_state = State_Wait;
    }
}

// HYPOTHESIS: the top two bits of unk70 are the strength of the hit; each strength has its own sound.
void grAdventureEnemyCreator::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    int power = static_cast<int>(damage->unk4);
    m_hp -= power;
    changeNodeAnim(1, 0);
    changeMatColAnim(0, 0);
    m_damageFrame = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (m_hp <= 0) {
        startGimmickSE(1);
        startGimmickEffect(1);
        Vec3f pos = getPos();
        setPosGimmickEffect(1, &pos);
        disableHit(0, 0);
        m_state = State_Break;
        clearIsValid(&m_data->m_enemyTrigger);
        g_stTriggerMng->setTriggerFlag(&m_data->m_enemyTrigger);
        g_stTriggerMng->setTriggerFlag(&m_data->m_breakTrigger);
        changeMatColAnim(1, 0);
        m_breakFrame = m_modelAnims[0]->m_anmObjMatClrRes->m_anmMatClrFile.ptr()->m_animLength;
    } else {
        switch (damage->unk70 >> 30) {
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
