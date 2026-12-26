#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member

#include <cm/cm_camera_controller.h>
#include <gf/gf_camera.h>
#include <gf/gf_camera_controller.h>
#include <gf/gf_model.h>
#include <gf/gf_task_scheduler.h>
#include <gr/gr_adventure_motion_ground.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <st/st_trigger.h>
#include <yk/yk_normal.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_mine.h>
#include <sora_adv_stage/gr_adventure_mine_manager.h>
#include <sora_adv_stage/st_adventure2.h>

// Matrix::copy (the map name); mt_matrix.cpp defines it by this stand-in name.

grAdventureMineManager* grAdventureMineManager::create(s16 mdlIndex, const char* taskName) {
    grAdventureMineManager* ground = new (Heaps::StageInstance) grAdventureMineManager(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

// TODO(match): the addresses of the hit sphere, its set and its data group are in other registers than in the original.
void grAdventureMineManager::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grAdventureBlockMngData*>(m_gimmickData);
    unk1AC = static_cast<grGimmickMineData*>(m_gimmickData);
    unk1AC->m_teamId = 0x12;
    nw4r::g3d::ResMdl resMdl = m_sceneModels[0]->m_resMdl;
    unk1A8 = resMdl.GetResNodeNumEntries() - 1;
    for (u32 i = 0; (u8)i < unk1A8; i++) {
        grAdventureMine* mine = grAdventureMine::create(unk1AC->m_mineMdlIndex, "");
        mine->m_connectedTask = this;
        if (m_attachedTask == NULL) {
            m_attachedTask = mine;
        } else {
            gfTask* last = m_attachedTask;
            while (last->m_nextTask != NULL) {
                last = last->m_nextTask;
            }
            last->m_nextTask = mine;
        }
        mine->setGimmickData(unk1AC);
        mine->unk14C = i + 1;
        mine->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
        unk174[(u8)i] = mine;
        m_hits[(u8)i].m_startOffsetPos = unk1AC->m_hitStartOffset;
        m_hits[(u8)i].m_endOffsetPos = unk1AC->m_hitEndOffset;
        m_hits[(u8)i].m_size = unk1AC->m_hitSize;
        m_hits[(u8)i].m_nodeIndex = (u8)i + 1;
        m_hits[(u8)i].m_part = 0;
        m_hits[(u8)i].m_height = 1;
        m_hits[(u8)i].m_0x1c_3 = 0;
        m_hits[(u8)i].m_shapeType = unk1AC->m_hitShape != 0;
        m_hitSets[(u8)i].m_elements = &m_hits[(u8)i];
        m_hitSets[(u8)i].m_size = 1;
        m_dataGroups[(u8)i].m_hitDataSimpleSet = NULL;
        m_dataGroups[(u8)i].m_hitDataSet = reinterpret_cast<soSet<soCollisionHitData>*>(&m_hitSets[(u8)i]);
        m_dataGroups[(u8)i].m_hitGroupIndex = (u8)i;
        Matrix copied(true);
        Matrix matrix(true);
        m_sceneModels[0]->GetScnMtxPos(&matrix, nw4r::g3d::ScnObj::MTX_WORLD, (u8)i + 1);
        matrix.copy(&copied);
        // MATCH-ONLY: the int cast changes how the index is formed (startup 99.54% without it, 99.91% with it).
        unk174[static_cast<int>((u8)i)]->setMatrix(&copied);
        unk174[(u8)i]->updateG3dProcCalcWorld();
        unk174[(u8)i]->unk164 = unk1AC->m_mineParam;
    }
    m_ykData.m_dataGroupNum = unk1A8;
    m_ykData.m_dataGroups = m_dataGroups;

    ykInitInfo info;
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_unk8 = unk1AC->m_teamId;
    grGimmick::AttackDetails details;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 13, 0, soCollisionAttackModuleImpl, 13, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 13, 13, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    // The constructor of ykNormal calls postInitialize and activate.
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    details.m_unk1 = 0;
    details.m_targetSituationODD = false;
    details.m_hitStopFrame = 1.0f;
    details.m_targetCategory = static_cast<soCollision::CategoryMask>(0x41);
    details.m_lrCheck = static_cast<soCollisionAttackData::LrCheck>(5);
    for (int i = 0; i < unk1A8; i++) {
        grMineAttackData attack = unk1AC->m_attackData;
        attack.m_size = unk1AC->m_hitSize;
        setAttackGimmick(i, i, i + 1, reinterpret_cast<grGimmick::AttackData*>(&attack), &details);
    }
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    if (unk1AC->m_trigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0x32, &unk1AC->m_trigger);
        stActTriggerMotionBind* bind = new (Heaps::StageInstance) stActTriggerMotionBind(this, m_motionRatio);
        stActTriggerMotionStop* stop = new (Heaps::StageInstance) stActTriggerMotionStop(this, m_motionRatio);
        if (unk1AC->m_trigger.m_isValid) {
            trigger->setValidEdgeCallback(bind);
            trigger->setUnValidEdgeCallback(stop);
        } else {
            trigger->setValidEdgeCallback(stop);
            trigger->setUnValidEdgeCallback(bind);
            grGimmick::changeNodeAnim(0, 0);
        }
    } else {
        changeNodeAnim(0, 0);
    }
}

void grAdventureMineManager::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    void (grAdventureMineManager::*flows[4])(const int&, float) = {
        &grAdventureMineManager::frowStandby,
        &grAdventureMineManager::frowExplosion,
        &grAdventureMineManager::frowExploding,
        &grAdventureMineManager::frowEnding
    };
    for (u8 i = 0; i < unk1A8; i++) {
        unk174[i]->m_isUpdate = true;
        if (unk174[i]->unk15C == 0) {
            Matrix copied(true);
            Matrix matrix(true);
            m_sceneModels[0]->GetScnMtxPos(&matrix, nw4r::g3d::ScnObj::MTX_WORLD, i + 1);
            matrix.copy(&copied);
            unk174[static_cast<int>(i)]->setMatrix(&copied);
        }
        (this->*flows[unk174[i]->unk15C])(i, deltaFrame);
    }
    chSympatheticDetonation();
    chWarning();
    if (m_isDamaged) {
        m_isDamaged = false;
        clearAttackerInfo();
    }
}

// HYPOTHESIS: a mine that is exploding sets off every other mine closer than the two reaches together (the distance math is
// not matched yet).
void grAdventureMineManager::chSympatheticDetonation() {
    for (int i = 0; i < unk1A8; i++) {
        if (unk174[i]->unk15C == 2) {
            Matrix matrixA(true);
            unk174[i]->getMatrix(&matrixA);
            Vec3f posA = matrixA.getTranslation();
            float reachA = unk1AC->m_attackData.m_size;
            float reachB = unk1AC->m_hitSize;
            for (int j = 0; j < unk1A8; j++) {
                if (i != j) {
                    Matrix matrixB(true);
                    unk174[j]->getMatrix(&matrixB);
                    Vec3f posB = matrixB.getTranslation();
                    Vec3f diff = posB - posA;
                    float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                    double absolute = __fabs(lengthSquared);
                    float magnitude = absolute;
                    float length;
                    if (magnitude <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = lengthSquared * rsqrtf(lengthSquared);
                    }
                    if (length < reachA + reachB) {
                        if (unk174[j]->unk15C == 0) {
                            unk174[j]->unk15C = 1;
                        }
                    }
                }
            }
        }
    }
}

extern stAdventure2* lbl_40_bss_15C;

void grAdventureMineManager::chWarning() {
    if (unk1AC != NULL) {
        float reach = unk1AC->unk88;
        Vec3f fighterPos;
        if (lbl_40_bss_15C->getFighterPos(0, &fighterPos)) {
            for (int i = 0; i < unk1A8; i++) {
                if (unk174[i]->unk15C == 0) {
                    Vec3f minePos;
                    minePos = unk174[i]->getPos();
                    Vec3f diff = fighterPos - minePos;
                    float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                    double absolute = __fabs(lengthSquared);
                    float magnitude = absolute;
                    float length;
                    if (magnitude <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = lengthSquared * rsqrtf(lengthSquared);
                    }
                    if (length <= reach) {
                        unk174[i]->callWarning();
                    } else {
                        unk174[i]->callCancelWarning();
                    }
                }
            }
        }
    }
}

// The damage of a mine is subtracted from its hit points; at zero it explodes.
void grAdventureMineManager::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_isDamaged = true;
    if (isEnableAttackPersonAttacked(reinterpret_cast<u32>(damage), reinterpret_cast<u32>(attackerInfo),
                                     reinterpret_cast<u32>(&unk1AC->m_hitStartOffset))) {
        grAdventureMine* mine = unk174[index];
        if (mine->unk15C == 0) {
            int hitPoint = static_cast<int>(static_cast<float>(static_cast<int>(mine->unk164)) - damage->unk4);
            mine->unk164 = hitPoint;
            if (hitPoint <= 0) {
                mine->unk15C = 1;
            }
        }
    }
}

void grAdventureMineManager::onInflict(const soCollisionLog* collisionLog, u32 unk2, float power) {
    grAdventureMine* mine = unk174[collisionLog->m_damageIndex];
    if (mine->unk15C == 0) {
        mine->unk15C = 1;
    }
}

// HYPOTHESIS: Yakumono::setAttackSize and setAttackTargetCategory of grYakumono (sora_melee gr_yakumono.o, unnamed); the
// shared header declares setAttackSize with one more parameter than the call passes.
extern "C" void fn_27_267914(grYakumono* self, int index, float size);
extern "C" void fn_27_26791C(grYakumono* self, int index, int categoryMask);

void grAdventureMineManager::frowStandby(const int& index, float deltaFrame) { }

void grAdventureMineManager::frowExplosion(const int& index, float deltaFrame) {
    unk174[index]->setVisibility(0);
    fn_27_267914(this, index, unk1AC->m_attackData.m_size);
    fn_27_26791C(this, index, 0x3FF);
    grYakumono::setTeamYakumono(0x11, -1);
    unk174[index]->unk15C = 2;
    unk174[index]->unk168 = 20.0f;
    unk174[index]->callBreak();
}

void grAdventureMineManager::frowExploding(const int& index, float deltaFrame) {
    float& time = unk174[index]->unk168;
    time -= deltaFrame;
    if (time < 0.0f) {
        unk174[index]->unk15C = 3;
    }
    if (time < 16.0f) {
        grYakumono::disableAttack(index);
        grYakumono::disableHit(index, 0);
        grYakumono::setTeamYakumono(0x12, -1);
    }
}

void grAdventureMineManager::frowEnding(const int& index, float deltaFrame) { }

// A mine takes every hit with the flag at bit 15 of the attack data and every hit of a ground task; other hits must have an
// attribute that the hit data of the record accepts.
bool grAdventureMineManager::isEnableAttackPersonAttacked(u32 unk1, u32 unk2, u32 unk3) {
    soDamage* damage = reinterpret_cast<soDamage*>(unk1);
    grAdventureBlockMngData* hit = reinterpret_cast<grAdventureBlockMngData*>(unk3);
    // The collision log of the damage holds the attacker's task: category at 0x32, id at 0x1C.
    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(damage->unk32), damage->unk1c);
    u32 flags = damage->unk74;
    u32 damageAttribute = damage->unk6c & 0x1F;
    if ((flags >> 15) & 1) {
        return true;
    }
    if (task->m_taskCategory == gfTask::Category_Ground) {
        return true;
    }
    u32 hitAttribute = hit->m_attribute;
    return isEnableAttackAttribute(reinterpret_cast<u32>(&damageAttribute), reinterpret_cast<u32>(&hitAttribute));
}

void grAdventureMineManager::invalidatedByCameraClipping() {
    gfCameraController* controller = CameraController::getInstance()->m_currentController;
    createInvalidCameraClippingSphere();
    if (controller != NULL && controller->getCameraManager() != NULL) {
        float radius = unkF8;
        gfCamera::ClipSphere sphere;
        sphere.center.set(m_clipSphereCenter.m_x, m_clipSphereCenter.m_y, m_clipSphereCenter.m_z);
        sphere.radius = radius;
        if (!controller->getCameraManager()->getCamera(0)->isClipIn(&sphere)) {
            if (getTransparencyFlag()) {
                for (int i = 0; i < unk1A8; i++) {
                    unk174[i]->setTransparency(0, m_transparencySettings);
                }
                setSleepAttack(true);
                setSleepHit(true);
                setTransparencyFlag(0);
            }
        } else {
            if (!getTransparencyFlag()) {
                for (int i = 0; i < unk1A8; i++) {
                    unk174[i]->setTransparency(1, m_transparencySettings);
                }
            }
            setSleepAttack(false);
            setSleepHit(false);
            setTransparencyFlag(1);
        }
    }
}

// The clipping sphere holds the box around every mine, 50 wider.
void grAdventureMineManager::createInvalidCameraClippingSphere() {
    Vec3f max(0.0f, 0.0f, 0.0f);
    Vec3f min(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < unk1A8; i++) {
        if (unk174[i] != NULL) {
            Matrix matrix(true);
            unk174[i]->getMatrix(&matrix);
            Vec3f pos = matrix.getTranslation();
            if (pos.m_x > max.m_x) {
                max.m_x = pos.m_x;
            }
            if (pos.m_y > max.m_y) {
                max.m_y = pos.m_y;
            }
            if (pos.m_x < min.m_x) {
                min.m_x = pos.m_x;
            }
            if (pos.m_y < min.m_y) {
                min.m_y = pos.m_y;
            }
        }
    }
    Vec3f center(0.0f, 0.0f, 0.0f);
    Vec3f diff = max - min;
    // BYTES: the length is computed in place (Vec3f::length is a call in this REL).
    float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    float length;
    if (magnitude <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSquared * rsqrtf(lengthSquared);
    }
    float radius = 0.5f * length;
    diff.normalize();
    center = min + diff * radius;
    m_clipSphereCenter = center;
    unkF8 = 50.0f + radius;
}

void grAdventureMineManager::dbDispInvalidatedByCameraClippingSphere() {
    grGimmick::dbDispInvalidatedByCameraClippingSphere();
}
