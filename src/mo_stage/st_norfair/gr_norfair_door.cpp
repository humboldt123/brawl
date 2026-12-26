#define IP_NULL_INPUT_CONT_NO // the REL emits Input::getContNo inline (and with it the vtable of Input)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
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
#include <st_norfair/gr_norfair.h>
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
#include <gf/gf_model.h>
#include <gr/collision/gr_collision.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_system.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_norfair/gr_norfair.h>
#include <st_norfair/st_norfair.h> // BYTES: after the yk headers (GR_UNIT_CLASS_FIRST: gr_norfair.h no longer includes it)
#include <st_norfair/gr_norfair_anim.h>

grNorfairDoor* grNorfairDoor::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grNorfairDoor* ground = new (Heaps::StageInstance) grNorfairDoor(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    ground->setupMelee();
    return ground;
}

grNorfairDoor::grNorfairDoor(const char* taskName) : grNorfair(taskName), m_snd() {
    m_posWork = NULL;
    m_posIndex = NULL;
    m_eventIDWork = NULL;
    m_stateWork = NULL;
    m_scaleY = 0.001f;
    m_motion = 3;
    m_frameCount = 0.0f;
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
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 4;
}

grNorfairDoor::~grNorfairDoor() {
    if (m_hitData != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitData); // BYTES: raw storage (no array cookie), see setHit
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple);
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

void grNorfairDoor::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The hit object is made the first time this is called.
void grNorfairDoor::updateYakumono(float deltaFrame) {
    if (m_hasHit != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The door opens when the event of the zone (the wave, event 4) comes and closes again after it. A hit opens it at once.
void grNorfairDoor::updateActive(float deltaFrame) {
    stNorfairData* data = static_cast<stNorfairData*>(getStageData());
    if (data != NULL) {
        m_timer = m_timer - deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        m_frameCount = m_frameCount - deltaFrame;
        if (m_frameCount < 0.0f) {
            m_frameCount = 0.0f;
        }
        switch (m_state) {
        case 0:
            setMotion(1, false, true, NULL);
            setVisibility(0);
            setEnableCollisionStatus(false);
            disableHit(0, 0);
            disableHit(1, 0);
            m_state = 1;
            break;
        case 1:
            if (*m_eventIDWork == 4) {
                m_timer = data->unk48;
                m_scaleY = 0.001f;
                m_state = 12;
            }
            break;
        case 12:
            if (m_timer == 0.0f) {
                setVisibility(1);
                setEnableCollisionStatus(true);
                enableHit(0, 0);
                enableHit(1, 0);
                m_timer = data->unk4C;
                m_state = 6;
            }
            break;
        case 6:
            m_scaleY += deltaFrame * 0.041f;
            if (m_scaleY >= 1.0f) {
                m_scaleY = 1.0f;
            }
            if (m_timer == 0.0f) {
                setMotion(1, false, false, NULL);
                setEnableCollisionStatus(true);
                disableHit(0, 0);
                disableHit(1, 0);
                *m_stateWork = 7;
                m_snd.playSE(static_cast<SndID>(0x1BCD), 0, 0, -1);
                m_snd.setPos(&m_posWork[*m_posIndex]);
                m_state = 7;
            }
            break;
        case 7:
            if (*m_eventIDWork != 4) {
                m_timer = data->unk58;
                m_state = 8;
            }
            break;
        case 8:
            if (m_timer == 0.0f) {
                setMotion(0, false, true, &m_frameCount);
                setEnableCollisionStatus(false);
                *m_stateWork = 6;
                m_snd.playSE(static_cast<SndID>(0x1BCC), 0, 0, -1);
                m_snd.setPos(&m_posWork[*m_posIndex]);
                m_state = 9;
            }
            break;
        case 9:
            if (getMotionFrame(0) >= m_frameCount) {
                m_state = 0;
            }
            break;
        }
    }
}

void grNorfairDoor::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            Vec3f* posWork = m_posWork;
            if (posWork != NULL) {
                Vec3f* pos = &posWork[*m_posIndex];
                Vec3f* dst = &calcWorldCallBack->m_nodeCallbackDatas->m_pos;
                dst->m_x = pos->m_x;
                dst->m_y = pos->m_y;
                dst->m_z = pos->m_z;
            }
            float scaleY = m_scaleY;
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = 1.0f;
            data->m_scale.m_y = scaleY;
            data->m_scale.m_z = 1.0f;
        }
    }
}

// The animations of the door are bound with all their parts, the character animation first.
void grNorfairDoor::setMotion(u32 animId, bool loop, bool force, float* frameCount) {
    if (m_motion == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
    if (modelAnim == NULL) {
        return;
    }

    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }

    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    m_motion = animId;

    if (animId >= 3) {
        return;
    }

    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
    if (result) {
        grNorfairSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
    if (result) {
        grNorfairSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
    if (result) {
        grNorfairSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
    if (result) {
        grNorfairSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
    if (result) {
        grNorfairSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    gfModelAnimation::bind(sceneMdl, modelAnim);
    modelAnim->setFrame(0.0);
    modelAnim->setUpdateRate(1.0);
    modelAnim->setLoop(loop);

    if (frameCount != NULL) {
        *frameCount = modelAnim->getFrameCount();
    }
}

// The hit object of the door: two hit spheres, one on each side of it (at x = -20 and x = 20), and an attack module.
void grNorfairDoor::setHit() {
    // BYTES: raw storage (no element construction, no array cookie). grEarthPelletFlower and grGWChefEtc
    // array-construct the same types, so this unit's original allocated untyped bytes.
    m_hitData = reinterpret_cast<soCollisionHitData*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData) * 2]);
    m_hitSimple = reinterpret_cast<soCollisionHitData::Simple*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData::Simple) * 2]);
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData[0].m_startOffsetPos.m_x = -20.0f;
    m_hitData[0].m_startOffsetPos.m_y = 2.0f;
    m_hitData[0].m_startOffsetPos.m_z = 0.0f;
    m_hitData[0].m_endOffsetPos.m_x = -20.0f;
    m_hitData[0].m_endOffsetPos.m_y = 22.0f;
    m_hitData[0].m_endOffsetPos.m_z = 0.0f;
    m_hitData[0].m_size = 4.0f;
    m_hitData[0].m_shapeType = soCollision::Shape_Capsule;
    m_hitSimple[0] = m_hitData[0];
    m_hitSimple[0].m_height = soCollisionHitData::Height_Low;
    m_hitSimple[0].m_nodeIndex = m_nodeIndex;

    m_hitData[1].m_startOffsetPos.m_x = 20.0f;
    m_hitData[1].m_startOffsetPos.m_y = 2.0f;
    m_hitData[1].m_startOffsetPos.m_z = 0.0f;
    m_hitData[1].m_endOffsetPos.m_x = 20.0f;
    m_hitData[1].m_endOffsetPos.m_y = 22.0f;
    m_hitData[1].m_endOffsetPos.m_z = 0.0f;
    m_hitData[1].m_size = 4.0f;
    m_hitData[1].m_shapeType = soCollision::Shape_Capsule;
    m_hitSimple[1] = m_hitData[1];
    m_hitSimple[1].m_height = soCollisionHitData::Height_Low;
    m_hitSimple[1].m_nodeIndex = m_nodeIndex;

    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 2;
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
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 2, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    if (false) {
        // MATCH-ONLY: zero code; the absolute attack part destructor is first used here (weak copy order, as in grJungleAshiba01)
        soCollisionAttackAbsolute absolute;
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off

void grNorfairDoor::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_yakumono->getDamage();
    setMotion(0, false, false, &m_frameCount);
    setEnableCollisionStatus(false);
    disableHit(0, 0);
    disableHit(1, 0);
    *m_stateWork = 6;
    m_snd.playSE(static_cast<SndID>(0x1BCC), 0, 0, -1);
    m_snd.setPos(&m_posWork[*m_posIndex]);
}
