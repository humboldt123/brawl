#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // the model index of a path record is read as an unsigned byte
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#include <yk/yk_normal.h>
#include <yk/yk_no_hit_normal.h>
#include <gf/gf_model.h>
#include <mt/mt_common.h>
#include <mt/mt_matrix.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_firepillar.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <sora_adv_stage/yk_normal_attack_only.h>

extern "C" int lbl_40_data_9550;
extern "C" int lbl_40_data_9554;
extern "C" int lbl_40_data_9558;
extern "C" int lbl_40_data_955C;

grAdventureFirePillar* grAdventureFirePillar::create(s16 mdlIndex, const char* taskName) {
    grAdventureFirePillar* ground = new (Heaps::StageInstance) grAdventureFirePillar(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

void grAdventureFirePillar::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    grGimmickFirePillarData* pillarData = static_cast<grGimmickFirePillarData*>(m_gimmickData);
    m_attackGroundData = pillarData;
    m_data = &pillarData->m_motionGroundData;
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    m_motionRatio = pillarData->m_motionGroundData.m_motionRatios[advGetDifficultyLevel()];
    createSoundWork(11, 1);
    createEffectWork(11);
    for (u32 i = 0; i < 3; i++) {
        if (m_attackGroundData->m_motionGroundData.m_defaultSE[i].m_id > 0) {
            setSoundEffectInfo(this, i, &m_attackGroundData->m_motionGroundData.m_defaultSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_endSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 8, &m_attackGroundData->m_motionGroundData.m_endSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_defaultEffect[i].m_id > 0) {
            setEffectInfo(this, i, &m_attackGroundData->m_motionGroundData.m_defaultEffect[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_endEffect[i].m_id > 0) {
            setBlockEffect(this, i + 8, m_attackGroundData->m_motionGroundData.m_endEffect[i].m_id);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (m_attackGroundData->m_motionGroundData.m_moveSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 3, &m_attackGroundData->m_motionGroundData.m_moveSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_moveEffect[i].m_id > 0) {
            setEffectInfo(this, i + 3, &m_attackGroundData->m_motionGroundData.m_moveEffect[i]);
        }
    }
    defaultSE();
    defaultEffect();
    unk184 = pillarData->m_animKind;
    unk178 = pillarData->m_startFrame;
    unk174 = pillarData->m_stopFrame;
    Vec3f pillarPos(pillarData->m_pos.m_x, pillarData->m_pos.m_y, 0.0f);
    Vec3f pillarRot(0.0f, 0.0f, pillarData->m_rotZ);
    setPos(&pillarPos);
    setRot(&pillarRot);
    if (pillarData->m_motionGroundData.m_motionTrigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0x32, &pillarData->m_motionGroundData.m_motionTrigger);
        createGimmickStatusTrigger(this, trigger, &pillarData->m_motionGroundData.m_motionTrigger, 1, 0);
        createGimmickStatusTrigger(this, trigger, &pillarData->m_motionGroundData.m_motionTrigger, 0, 0);
    }
    // BYTES: the whole byte of the valid bit is tested here (lbz, cmpwi), not the bit alone.
    if (reinterpret_cast<u8*>(&pillarData->m_motionGroundData.m_motionTrigger)[2] != 0) {
        notifyEventOffTrigger(0);
    } else {
        notifyEventOnTrigger(0);
    }

    // HYPOTHESIS: unk158/unk15C are the ykData of the hit object.
    unk158 = 0;
    unk15C = 0;
    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = reinterpret_cast<ykData*>(&unk158);
    typedef ykNormal<
        soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
        soCollisionHitModuleBuildConfigNull>
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    if (pillarData->m_motionPathData.m_mdlIndex != 0xFF) {
        pillarData->m_motionPathData.m_motionRatio = pillarData->m_pathMotionRatios[advGetDifficultyLevel()];
        grGimmickMotionPathInfo motionPathInfo = { data, &pillarData->m_motionPathData, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
        createAttachMotionPath(&motionPathInfo, &pillarData->m_pathTrigger, "path_locator");
    }
}

void grAdventureFirePillar::gimmickStop() {
    unk180 = lbl_40_data_9558 + unk184 * 2;
    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    unk180 = lbl_40_data_955C + unk184 * 2;
    changeNodeAnim(unk180, 0);
    changeTexSrtAnim(0, 0);
    m_modelAnims[0]->setFrame(0.0f);
    for (u32 i = 0; i < 5; i++) {
        stopGimmickSE(i + 3);
    }
    for (u32 i = 0; i < 5; i++) {
        stopGimmickEffect(i + 3);
    }
    endMoveSE();
    endMoveEffect();
    m_state = 2;
    unk17C = 0.0f;
}

void grAdventureFirePillar::update(float deltaFrame) {
    void (grAdventureFirePillar::*frows[4])(float) = {
        &grAdventureFirePillar::frowStarting,
        &grAdventureFirePillar::frowStarted,
        &grAdventureFirePillar::frowStopping,
        &grAdventureFirePillar::frowStopped,
    };
    (this->*frows[m_state])(deltaFrame);
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureFirePillar::frowStarting(float deltaFrame) {
    u16 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (m_modelAnims[0]->m_anmObjChrRes->GetFrame() >= animLength) {
        m_state = 1;
        unk17C = 0.0f;
    }
    float scale;
    Matrix mtx(true);
    if (getNodeMatrix(&mtx, 0, (u32)0)) {
        Quat res[2];
        Quat q[2];
        res[0].m_x = mtx.m[0][0];
        res[0].m_y = mtx.m[0][1];
        res[0].m_z = mtx.m[0][2];
        res[0].m_w = mtx.m[0][3];
        q[0] = res[0];
        res[1].m_x = mtx.m[1][0];
        res[1].m_y = mtx.m[1][1];
        res[1].m_z = mtx.m[1][2];
        res[1].m_w = mtx.m[1][3];
        q[1] = res[1];
        float sx = mtSqrtf(q[0].m_z * q[0].m_z + (q[0].m_x * q[0].m_x + q[0].m_y * q[0].m_y));
        float sy = mtSqrtf(q[1].m_z * q[1].m_z + (q[1].m_x * q[1].m_x + q[1].m_y * q[1].m_y));
        if (sx < sy) {
            scale = sx;
        } else {
            scale = sy;
        }
    } else {
        scale = 1.0f;
    }
    if (unk194 < scale) {
        Ground::setVisibility(1);
        grGimmickFirePillarData* data = static_cast<grGimmickFirePillarData*>(m_gimmickData);
        if (data->unk24D == 0) {
            grYakumono::setAttackGimmick(0, 0, 0, &data->m_attackData, NULL);
        }
    }
}

void grAdventureFirePillar::frowStarted(float deltaFrame) {
    if (unk178 > 0.0f) {
        if (unk178 > unk17C) {
            unk17C += deltaFrame;
        } else {
            gimmickStop();
        }
    }
}

void grAdventureFirePillar::frowStopping(float deltaFrame) {
    u16 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (m_modelAnims[0]->m_anmObjChrRes->GetFrame() >= animLength) {
        m_state = 3;
        unk17C = 0.0f;
    }
    float scale;
    Matrix mtx(true);
    if (getNodeMatrix(&mtx, 0, (u32)0)) {
        Quat res[2];
        Quat q[2];
        res[0].m_x = mtx.m[0][0];
        res[0].m_y = mtx.m[0][1];
        res[0].m_z = mtx.m[0][2];
        res[0].m_w = mtx.m[0][3];
        q[0] = res[0];
        res[1].m_x = mtx.m[1][0];
        res[1].m_y = mtx.m[1][1];
        res[1].m_z = mtx.m[1][2];
        res[1].m_w = mtx.m[1][3];
        q[1] = res[1];
        float sx = mtSqrtf(q[0].m_z * q[0].m_z + (q[0].m_x * q[0].m_x + q[0].m_y * q[0].m_y));
        float sy = mtSqrtf(q[1].m_z * q[1].m_z + (q[1].m_x * q[1].m_x + q[1].m_y * q[1].m_y));
        if (sx < sy) {
            scale = sx;
        } else {
            scale = sy;
        }
    } else {
        scale = 1.0f;
    }
    if (unk198 > scale) {
        Ground::setVisibility(0);
        grYakumono::disableAttack(0);
    }
}

void grAdventureFirePillar::frowStopped(float deltaFrame) {
    if (unk174 > unk17C) {
        unk17C += deltaFrame;
    } else if (unk188 == 0) {
        unk180 = lbl_40_data_9550 + unk184 * 2;
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        unk180 = lbl_40_data_9554 + unk184 * 2;
        changeNodeAnim(unk180, 0);
        changeTexSrtAnim(0, 0);
        m_modelAnims[0]->setFrame(0.0f);
        startMoveSE();
        startMoveEffect();
        m_state = 0;
        unk17C = 0.0f;
    }
}

void grAdventureFirePillar::updateStatus() { }

void grAdventureFirePillar::notifyEventOnTrigger(int flag) {
    unk188 = 1;
    if (m_state != 2) {
        gimmickStop();
    }
    unk17C = 0.0f;
}

void grAdventureFirePillar::notifyEventOffTrigger(int flag) {
    unk188 = 0;
    unk180 = lbl_40_data_9550 + unk184 * 2;
    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    unk180 = lbl_40_data_9554 + unk184 * 2;
    changeNodeAnim(unk180, 0);
    changeTexSrtAnim(0, 0);
    m_modelAnims[0]->setFrame(0.0f);
    startMoveSE();
    startMoveEffect();
    m_state = 0;
    unk17C = 0.0f;
}

void grAdventureFirePillar::dbDispInvalidatedByCameraClippingSphere() {
    grGimmick::dbDispInvalidatedByCameraClippingSphere();
}

grAdventureFirePillar::~grAdventureFirePillar() { }
