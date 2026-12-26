#define IP_NULL_INPUT_CONT_NO // the REL emits Input::getContNo inline (and with it the vtable of Input)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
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
#include <mt/mt_trig.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_system.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_ice/gr_ice.h>
#include <st_ice/st_ice.h> // BYTES: after the yk headers (GR_UNIT_CLASS_FIRST: gr_ice.h no longer includes it)
#include <st_ice/gr_ice_hit.h>

// Yakumono::getDamage (sora_melee, unnamed)
// translate a matrix (main, unnamed)
extern "C" void fn_8003F074(float x, float y, float z, Matrix* matrix);

grIceBreak* grIceBreak::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grIceBreak* ground = new (Heaps::StageInstance) grIceBreak(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grIceBreak::grIceBreak(const char* taskName) : grIce(taskName), m_snd() {
    m_mtxWork = NULL;
    m_preBuild = 0.0f;
    m_hitTimer = 0.0f;
    m_hp = 0.0f;
    m_shakeTimer = 0.0f;
    m_shake.m_x = 0.0f;
    m_shake.m_y = 0.0f;
    m_shake.m_z = 0.0f;
    m_hasHit = 0;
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
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

grIceBreak::~grIceBreak() {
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

void grIceBreak::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    float timer = m_timer;
    m_timer = timer - deltaFrame;
    if (timer - deltaFrame < 0.0f) {
        m_timer = 0.0f;
    }
    timer = m_hitTimer;
    m_hitTimer = timer - deltaFrame;
    if (timer - deltaFrame < 0.0f) {
        m_hitTimer = 0.0f;
    }
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updatePreBuild(deltaFrame);
        updateShake(deltaFrame);
        updateCallBack(deltaFrame);
        m_hasUpdatedG3dCalcWorld = false;
        updateG3dProcCalcWorld();
    }
}

// The hit object is made the first time this is called; after that the floor is built up again when it is broken and the
// time of the stage data went by.
void grIceBreak::updateYakumono(float deltaFrame) {
    if (m_hasHit == 1) {
        if (m_hp == 0.0f && m_timer == 0.0f) {
            stIceData* data = static_cast<stIceData*>(getStageData());
            if (data != NULL) {
                m_hp = data->unk0C;
                setVisibility(1);
                setEnableCollisionStatus(1);
                enableHit(0, 0);
            }
        }
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The floor blinks while it builds up (in the last second).
void grIceBreak::updatePreBuild(float deltaFrame) {
    if (m_hp == 0.0f) {
        if (m_timer > 60.0f) {
            m_preBuild = 4.0f;
        } else {
            m_preBuild = m_preBuild - deltaFrame;
            if (m_preBuild < 0.0f) {
                m_preBuild = 0.0f;
            }
            if (m_preBuild > 2.0f) {
                setVisibility(1);
            } else {
                setVisibility(0);
            }
            if (m_preBuild == 0.0f) {
                m_preBuild = 4.0f;
            }
        }
    }
}

// The floor shakes a bit in a random direction every third frame while the shake timer runs.
void grIceBreak::updateShake(float deltaFrame) {
    float timer = m_shakeTimer - deltaFrame;
    m_shakeTimer = timer;
    if (timer <= 0.0f) {
        m_shakeTimer = 0.0f;
    }
    if (m_shakeTimer > 0.0f) {
        if ((float)((u32)m_shakeTimer % 3) == 0.0f) {
            float sine;
            float cosine;
            float angle = randf() * 360.0f;
            mtSinCosf(angle * 0.017453292f, &sine, &cosine);
            float scale = randf() * 0.8f + 0.5f;
            m_shake.m_x = scale * cosine;
            m_shake.m_y = scale * sine;
            m_shake.m_z = 0.0f;
        }
    } else {
        m_shake.m_x = 0.0f;
        m_shake.m_y = 0.0f;
        m_shake.m_z = 0.0f;
    }
}

void grIceBreak::updateCallBack(float deltaFrame) {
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
            if (m_mtxWork != NULL) {
                Matrix matrix = *m_mtxWork;
                fn_8003F074(m_shake.m_x, m_shake.m_y, m_shake.m_z, &matrix);
                calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = matrix;
                Vec3f pos = matrix.getTranslation();
                m_snd.setPos(&pos);
            }
        }
    }
}

// The hit object of the floor: one hit sphere (a box that starts at (5, -2.5) and ends at (20, -7.5), size 6) and the damage
// module. It has no attack.
void grIceBreak::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 5.0f;
    m_hitData->m_startOffsetPos.m_y = -2.5f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 20.0f;
    m_hitData->m_endOffsetPos.m_y = -7.5f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 6.0f;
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
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Wall, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// The floor was hit: its hit points go down (by the damage, multiplied by the factor of the stage data). When the last one is
// gone it breaks (the effect, the sound, no collision) for the time of the stage data.
void grIceBreak::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    stIceData* data = static_cast<stIceData*>(getStageData());
    if (data != NULL) {
        float amount = damage->unk4;
        m_yakumono->getDamage();
        float hp = m_hp - amount * data->unk10;
        m_hp = hp;
        if (hp < 0.0f) {
            m_hp = 0.0f;
        }
        if (m_hp == 0.0f) {
            u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x480002));
            g_ecMgr->setParent(effect, m_sceneModels[0], "kowareyuka", 0);
            m_snd.playSE(static_cast<SndID>(0x1C81), 0, 0, -1);
            setVisibility(0);
            setEnableCollisionStatus(0);
            disableHit(0, 0);
            m_timer = data->unk24;
        } else {
            if (m_hitTimer == 0.0f) {
                u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x480004));
                g_ecMgr->setParent(effect, m_sceneModels[0], "kowareyuka", 0);
                m_hitTimer = randf() * 5.0f + 10.0f;
            }
            m_snd.playSE(static_cast<SndID>(0x1C80), 0, 0, -1);
            m_shakeTimer = randf() * 2.5f + 2.5f;
        }
    }
}

