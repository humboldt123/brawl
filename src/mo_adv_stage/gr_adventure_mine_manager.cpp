#define GR_UNIT_CLASS_FIRST // BYTES: the so/yk classes are included in the original's definition order (below)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the hit-object arrays
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all
#define YK_DAMAGE_ARRAY_TOP_LEVEL // BYTES: weak order of the damage records (see yk_normal.h)
#define YK_STAGE_NO_BIND_TAIL // the damage transactor vtables stop at checkDownDamage in this unit
#define ST_TRIGGER_CB_VIRTUAL_UPDATES // the trigger callback vtable of this REL has the three update members
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo here
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define GR_ADVENTURE_MINE_CREATE_S16 // grAdventureMine::create takes an s16 (see gr_adventure_mine.h)
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member

#include <types.h>
#include <st/st_trigger.h>
#include <so/so_null.h>
#include <gr/gr_gimmick.h>
#include <so/so_array.h>

// BYTES: the array and so classes in the original's definition order (their RTTI and vtables are placed in reverse order
// in .data, ahead of the gimmick id strings that __sinit reads). The size checks instantiate the array classes.
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class soDamage;
static_assert(sizeof(soArray<soCollisionGroup>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitGroup>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_hit_part.h>
static_assert(sizeof(soArray<soCollisionAttackPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArrayNull<soCollisionAttackAbsolute>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_attack_part.h>
static_assert(sizeof(soArray<soDamage>) == 4, "Class is wrong size!");
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>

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
        m_hitSets[(u8)i].m_elements = &m_hits[static_cast<int>((u8)i)];
        m_hitSets[(u8)i].m_size = 1;
        m_dataGroups[(u8)i].m_hitDataSimpleSet = NULL;
        m_dataGroups[(u8)i].m_hitDataSet = (soSet<soCollisionHitData>*)&m_hitSets[(u8)i];
        m_dataGroups[(u8)i].m_hitGroupIndex = (u8)i;
        Matrix copied(true);
        Matrix matrix(true);
        m_sceneModels[0]->GetScnMtxPos(&matrix, nw4r::g3d::ScnObj::MTX_WORLD, (u8)i + 1);
        matrix.copy(&copied);
        unk174[static_cast<int>((u8)i)]->setMatrix(&copied);
        unk174[(u8)i]->updateG3dProcCalcWorld();
        unk174[(u8)i]->unk164 = unk1AC->m_mineParam;
    }
    m_ykData.m_dataGroupNum = unk1A8;
    m_ykData.m_dataGroups = m_dataGroups;

    ykInitInfo info;
    grGimmick::AttackDetails details;
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_unk8 = unk1AC->m_teamId;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 13, 0, soCollisionAttackModuleImpl, 13, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 13, 13, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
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
        setAttackGimmick(i, i, i + 1, (grGimmick::AttackData*)&attack, &details);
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
        m_isDamaged = 0;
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

void grAdventureMineManager::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_isDamaged = 1;
    if (isEnableAttackPersonAttacked((u32)damage, (u32)attackerInfo, (u32)&unk1AC->m_hitStartOffset)) {
        grAdventureMine* mine = unk174[index];
        if (mine->unk15C == 0) {
            int hp = static_cast<int>(static_cast<float>(static_cast<int>(mine->unk164)) - damage->unk4);
            mine->unk164 = hp;
            if (hp <= 0) {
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

void grAdventureMineManager::frowStandby(const int& index, float deltaFrame) { }

void grAdventureMineManager::frowExplosion(const int& index, float deltaFrame) {
    unk174[index]->setVisibility(0);
    setAttackSize(index, unk1AC->m_attackData.m_size);
    setAttackTargetCategory(index, static_cast<soCollision::CategoryMask>(0x3FF));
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

// HYPOTHESIS: the arguments are the soDamage, the attacker info and the hit record (see grYakumono); the mines also take every
// hit whose word at 0x74 has bit 15 set and every hit of a ground object.
bool grAdventureMineManager::isEnableAttackPersonAttacked(u32 unk1, u32 unk2, u32 unk3) {
    soDamage* damage = (soDamage*)unk1;
    grGimmick::HitData* hit = (grGimmick::HitData*)unk3;
    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(damage->unk32), damage->unk1c);
    u32 flags = damage->unk74;
    u32 damageAttribute = damage->unk6c & 0x1F;
    if ((flags >> 15) & 1) {
        return true;
    }
    if (task->m_taskCategory == gfTask::Category_Ground) {
        return true;
    }
    u32 hitAttribute = static_cast<u8>(hit->_29[1]);
    return isEnableAttackAttribute((u32)&damageAttribute, (u32)&hitAttribute);
}

void grAdventureMineManager::invalidatedByCameraClipping() {
    gfCameraController* controller = CameraController::getInstance()->m_currentController;
    createInvalidCameraClippingSphere();
    if (controller != NULL && controller->getCameraManager() != NULL) {
        float x, y, z, radius;
        radius = unkF8;
        z = m_clipSphereCenter.m_z;
        y = m_clipSphereCenter.m_y;
        x = m_clipSphereCenter.m_x;
        gfCamera::ClipSphere sphere;
        sphere.center.m_x = x;
        sphere.center.m_y = y;
        sphere.center.m_z = z;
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
    float lengthSquared = diff.m_x * diff.m_x + diff.m_y * diff.m_y + diff.m_z * diff.m_z;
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
