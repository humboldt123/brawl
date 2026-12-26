#define IP_NULL_INPUT_CONT_NO // the REL emits Input::getContNo inline (and with it the vtable of Input)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define SO_DAMAGE_STAGE_CTOR_OUT_OF_LINE
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all

#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_DAMAGE_IMPLICIT_DTOR

// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
template <u32 N> struct ykDamageArray;
#include <st_ice/gr_ice.h>
#include <so/so_array.h>

// MATCH-ONLY: never called. The original instantiates these array classes first, in this order: their RTTI follow the
// vector instances in .data in reverse order, and the isEmpty copies of the fixed arrays come out in the same order.
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class clTarget;
class soDamage;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiateHitPartArray(soArray<soCollisionHitPart>* array) { return array->size(); }
inline s32 instantiateHitGroupArray(soArray<soCollisionHitGroup>* array) { return array->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }
#include <so/collision/so_collision_hit_part.h> // BYTES: the hit part (its target vector) between the hit and attack arrays
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) before the damage array
inline s32 instantiateDamageArray(soArray<soDamage>* array) { return array->size(); }

// BYTES: the so classes in the original's definition order (their RTTI and vtables are placed in reverse order)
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
// MATCH-ONLY: never called. The event unit's RTTI name follows the anim command observer's in .data.
inline soEventUnit* toEventUnit(soEventObserver<soAnimCmdEventObserver>* observer) { return dynamic_cast<soEventUnit*>(observer); }
#include <ec/ec_mgr.h>
#include <gf/gf_model.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_system.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_ice/gr_ice.h>
#include <st_ice/st_ice.h> // BYTES: after the yk headers (GR_UNIT_CLASS_FIRST: gr_ice.h no longer includes it)
#include <st_ice/gr_ice_hit.h>

// Yakumono::getDamage (sora_melee, unnamed)

// The icicle of the stage is shown, and its hit sphere is on, while the stage says the state of it (8 - 10, one for each
// of the three).
#define ICE_TURARA_IS_MINE(state) \
    ((state == 8 && m_type == 0) || (state == 9 && m_type == 1) || (state == 10 && m_type == 2))

grIceTurara* grIceTurara::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grIceTurara* ground = new (Heaps::StageInstance) grIceTurara(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grIceTurara::grIceTurara(const char* taskName) : grIce(taskName), m_snd() {
    m_mtxWork = NULL;
    m_posLimitWork = NULL;
    m_stateWork = NULL;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
    m_type = 3;
    m_hpWork = NULL;
    m_fallSpeed = 0.0f;
    m_hitTimer = 0.0f;
    m_hasHit = 0;
    m_attackSet = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grIceTurara::~grIceTurara() {
    if (m_hitData != NULL) {
        delete m_hitData;
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete m_hitSimple;
    }
    m_hitSimple = NULL;
    if (m_hitSet != NULL) {
        delete m_hitSet;
    }
    m_hitSet = NULL;
    if (m_dataGroup != NULL) {
        delete m_dataGroup;
    }
    m_dataGroup = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
}

void grIceTurara::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
        m_hasUpdatedG3dCalcWorld = false;
        updateG3dProcCalcWorld();
    }
}

// The hit object is made the first time this is called.
void grIceTurara::updateYakumono(float deltaFrame) {
    if (m_hasHit != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The icicle waits (hidden), is shown when the stage says its state, falls (the state 0x13) and goes away below the
// bottom of the screen. The icicle with the type 2 is the one that hurts a fighter it falls on.
void grIceTurara::updateActive(float deltaFrame) {
    float timer = m_timer - deltaFrame;
    m_timer = timer;
    if (timer < 0.0f) {
        m_timer = 0.0f;
    }
    timer = m_hitTimer - deltaFrame;
    m_hitTimer = timer;
    if (timer < 0.0f) {
        m_hitTimer = 0.0f;
    }
    switch (m_state) {
        case 0:
            setVisibility(0);
            disableHit(0, 0);
            disableAttack(0);
            m_attackSet = 0;
            m_state = 1;
            break;
        case 1:
            if (*m_stateWork != 0xE) {
                if (ICE_TURARA_IS_MINE(*m_stateWork)) {
                    setVisibility(1);
                    enableHit(0, 0);
                }
                m_state = 7;
            }
            break;
        case 7:
            if (*m_stateWork == 0xB) {
                m_fallSpeed = 0.0f;
                disableHit(0, 0);
                if (m_type == 2) {
                    setAttack();
                    m_snd.playSE(static_cast<SndID>(0x1C8A), 0, 0, -1);
                }
                m_state = 0x13;
            } else if (*m_stateWork == 0xE) {
                m_state = 0;
            } else if (ICE_TURARA_IS_MINE(*m_stateWork)) {
                setVisibility(1);
                enableHit(0, 0);
            } else {
                setVisibility(0);
                disableHit(0, 0);
            }
            break;
        case 0x13:
            if (m_pos.m_y < m_posLimitWork[1].m_y) {
                *m_stateWork = 0xE;
                setVisibility(0);
                if (m_type == 2) {
                    disableAttack(0);
                    m_attackSet = 0;
                }
                m_state = 0;
            }
            break;
    }
}

// Scales the three angles in place (radians to degrees here); the original reads all three first and writes y first.
static inline void scaleRot(Vec3f* rot, float scale) {
    float x = rot->m_x;
    float y = rot->m_y;
    float z = rot->m_z;
    rot->m_y = scale * y;
    rot->m_x = scale * x;
    rot->m_z = scale * z;
}

void grIceTurara::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            Matrix* mtx = m_mtxWork;
            if (mtx != NULL) {
                switch (m_state) {
                case 0x13:
                    m_fallSpeed += 0.2f;
                    if (m_fallSpeed > 1.0f) {
                        m_fallSpeed = 1.0f;
                    }
                    m_pos.m_y -= m_fallSpeed;
                    if (m_rot.m_z != 0.0f) {
                        m_rot.m_z *= 0.025f;
                    }
                    break;
                default: {
                    float z = mtx->m[2][3];
                    float y = mtx->m[1][3];
                    float x = mtx->m[0][3];
                    m_pos.m_x = x;
                    m_pos.m_y = y;
                    m_pos.m_z = z;
                    mtx->getRotate(&m_rot);
                    scaleRot(&m_rot, 57.29578f);
                    break;
                }
                }

                m_pos.m_z = 0.0f;
                grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = m_pos.m_x;
                data->m_pos.m_y = m_pos.m_y;
                data->m_pos.m_z = m_pos.m_z;
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_rot.m_x = m_rot.m_x;
                data->m_rot.m_y = m_rot.m_y;
                data->m_rot.m_z = m_rot.m_z;
                m_snd.setPos(&m_pos);
            }
        }
    }
}

// The hit object of the icicle: one hit sphere (size 5) and the damage module (it reports its damage to onDamage).
void grIceTurara::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 0.0f;
    m_hitData->m_startOffsetPos.m_y = 0.0f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 0.0f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 5.0f;
    m_hitData->m_shapeType = soCollision::Shape_Capsule;
    *m_hitSimple = *m_hitData;
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = m_nodeIndex;

    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 1;
    m_dataGroup->m_hitDataSimpleSet = m_hitSet;
    m_dataGroup->m_hitGroupIndex = 0;
    m_data->m_dataGroupNum = 1;
    m_data->m_dataGroups = m_dataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// The attack of the falling icicle (power 20, it throws the fighter straight up).
void grIceTurara::setAttack() {
    if (m_attackSet != 1) {
        soCollisionAttackData attack(1.0f);
        Vec3f offset;
        offset.m_x = 0.0f;
        offset.m_y = 0.0f;
        offset.m_z = 0.0f;
        setAttackGimmickDetails(&attack, 6.0f, 1.0f, 1.0f, 1.0f,
            20, &offset, 270, 70, 0, 70, m_nodeIndex,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Small, soCollisionAttackData::Sound_Attribute_Cutup,
            false, false, false, true, false, false, 0, 60,
            false, false, false, soCollisionAttackData::Lr_Check_Pos,
            false, false, false, false, false, soCollisionAttackData::Region_None, true);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackSet = 1;
    }
}

// The icicle is hit: the hit points of the icicles go down by the damage (they are shared by the three), and a shard flies
// off the place that was hit.
void grIceTurara::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    stIceData* data = static_cast<stIceData*>(getStageData());
    if (data != NULL) {
        float amount = damage->unk4;
        m_yakumono->getDamage();
        *m_hpWork = *m_hpWork - amount;
        if (*m_hpWork < 0.0f) {
            *m_hpWork = 0.0f;
        }
        if (m_hitTimer == 0.0f) {
            u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x480005));
            if (*m_stateWork == 8 && m_type == 0) {
                g_ecMgr->setParent(effect, m_sceneModels[0], "Turara1", 0);
            }
            if (*m_stateWork == 9 && m_type == 1) {
                g_ecMgr->setParent(effect, m_sceneModels[0], "Turara2", 0);
            }
            if (*m_stateWork == 10 && m_type == 2) {
                g_ecMgr->setParent(effect, m_sceneModels[0], "Turara3", 0);
            }
            m_hitTimer = randf() * 5.0f + 10.0f;
        }
    }
}
