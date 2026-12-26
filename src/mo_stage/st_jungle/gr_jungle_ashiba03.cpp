#define IP_NULL_INPUT_CONT_NO // the REL emits Input::getContNo inline (and with it the vtable of Input: .data was 0x20 short without it)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the original soDamageTransactorNull vtable of this REL has no isBindStatus/isBuryStatus/isSpeedDamage slots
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
#define YK_DAMAGE_NULL_TRANSACTOR_SHARED // BYTES: one null transactor static for every damage array size of the REL
#define SO_DAMAGE_IMPLICIT_DTOR
// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
template <u32 N> struct ykDamageArray;
#include <st_jungle/gr_jungle.h>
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
#include <ef/ef_id.h>
#include <memory.h>
#include <mt/mt_trig.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_jungle/gr_jungle.h>
#include <st_jungle/gr_jungle_anim.h>
#include <st_jungle/st_jungle.h> // BYTES: after the yk headers (GR_UNIT_CLASS_FIRST: gr_jungle.h no longer includes it)

// (inline: the original has no constructor of its own)
inline grJungleAshiba03::grJungleAshiba03(const char* taskName) : grJungleAshiba(taskName), m_snd() {
    m_stateWork = NULL;
    m_scale.m_x = 1.0f;
    m_scale.m_y = 1.0f;
    m_scale.m_z = 1.0f;
    m_scaleRate = 1.0f;
    m_node[0] = 0;
    m_node[1] = 0;
    m_node[2] = 0;
    m_node[3] = 0;
}

grJungleAshiba03* grJungleAshiba03::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grJungleAshiba03* ground = new (Heaps::StageInstance) grJungleAshiba03(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grJungleAshiba03::~grJungleAshiba03() {
    // MATCH-ONLY: the original frees these two arrays without an array cookie; deleting through u8* suppresses the cookie that a typed delete[] of a Vec3f-holding element adds
    if (m_hitData != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitData);
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple);
    }
    m_hitSimple = NULL;
    if (m_hitSet != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSet);
    }
    m_hitSet = NULL;
    if (m_dataGroup != NULL) {
        delete[] m_dataGroup;
    }
    m_dataGroup = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
}

void grJungleAshiba03::processAnim() {
    Ground::processAnim();
    if (m_isUpdate && m_posWork != NULL) {
        getNodePosition(m_posGimmickWork, 0, m_node[2]);
        getNodePosition(&m_posGimmickWork[1], 0, m_node[3]);
        getNodePosition(&m_posGimmickWork[2], 0, m_node[1]);
    }
}

void grJungleAshiba03::update(float deltaFrame) {
    grJungleAshiba::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateActive(deltaFrame);
    }
}

void grJungleAshiba03::updateYakumono(float deltaFrame) {
    if (m_yakumonoMade == 1) {
        setPos(m_posWork->m_x, m_posWork->m_y, m_posWork->m_z);
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoMade = 1;
            getNodeScale(&m_scale, 0, m_node[0]);
        }
    }
}

// The state of the button of the trap: when the trap is hit the stage state goes to 1, the trap folds away (the scale of the
// node goes from 1 to 0 in six frames) and, when the stage clears the state again, comes back.
void grJungleAshiba03::updateActive(float deltaFrame) {
    m_timer -= deltaFrame;
    if (m_timer < 0.0f) {
        m_timer = 0.0f;
    }
    switch (m_state) {
    case 0:
        m_state = 1;
        break;
    case 1:
        if (*m_stateWork != 0) {
            m_state = 3;
            m_timer = 6.0f;
        }
        break;
    case 3: {
        float x = 1.0f - m_timer / 6.0f;
        float c = grJungleClamp(x, 0.001f, 1.0f);
        m_scaleRate = 1.0f - c;
        if (c == 1.0f) {
            m_state = 4;
        }
        break;
    }
    case 4:
        if (*m_stateWork == 0) {
            m_state = 5;
            m_timer = 6.0f;
        }
        break;
    case 5: {
        float x = 1.0f - m_timer / 6.0f;
        float c = grJungleClamp(x, 0.001f, 1.0f);
        m_scaleRate = c;
        if (c == 1.0f) {
            m_state = 0;
        }
        break;
    }
    }
}

void grJungleAshiba03::updateCallBack(float deltaFrame) {
    grJungleAshiba::updateCallBack(deltaFrame);
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        calcWorldCallBack->m_nodeCallbackDatas[1].m_flags |= 4;
        calcWorldCallBack->m_nodeCallbackDatas[1].m_nodeIndex = m_node[0];
        calcWorldCallBack->m_nodeCallbackDatas[1].m_scale = m_scale;
        calcWorldCallBack->m_nodeCallbackDatas[1].m_scale.m_y *= m_scaleRate;
        Vec3f pos;
        getNodePosition(&pos, 0, m_node[0]);
        m_snd.setPos(&pos);
    }
}

bool grJungleAshiba03::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_node[0], 0, "L3ButtonClick");
    getNodeIndex(&m_node[1], 0, "L3togetoge");
    getNodeIndex(&m_node[2], 0, "L3moveN");
    getNodeIndex(&m_node[3], 0, "L3stoneN");
    return result;
}

// The hit objects of the platform: two hit spheres (the button and the spikes); there is no attack.
void grJungleAshiba03::setHit() {
    m_hitData = reinterpret_cast<soCollisionHitData*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData) * 2]);
    m_hitSimple = reinterpret_cast<soCollisionHitData::Simple*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData::Simple) * 2]);
    m_hitSet = reinterpret_cast<soSet<soCollisionHitData::Simple>*>(new (Heaps::StageInstance) u8[sizeof(soSet<soCollisionHitData::Simple>) * 2]);
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup[2];
    m_data = new (Heaps::StageInstance) ykData;

    for (int i = 0; i < 2; i++) {
        m_hitData[i].m_startOffsetPos.m_x = 0.0f;
        m_hitData[i].m_startOffsetPos.m_y = 0.0f;
        m_hitData[i].m_startOffsetPos.m_z = 0.0f;
        m_hitData[i].m_endOffsetPos.m_x = 0.0f;
        m_hitData[i].m_endOffsetPos.m_y = 0.0f;
        m_hitData[i].m_endOffsetPos.m_z = 0.0f;
        m_hitData[i].m_size = 4.5f;
        m_hitData[i].m_shapeType = soCollision::Shape_Capsule;
        grJungleCopyHit(&m_hitSimple[i], &m_hitData[i]);
        m_hitSimple[i].m_height = soCollisionHitData::Height_Low;
        m_hitSimple[i].m_nodeIndex = m_node[i];
        m_hitSet[i].m_elements = &m_hitSimple[i];
        m_hitSet[i].m_size = 1;
        m_dataGroup[i].m_hitDataSimpleSet = &m_hitSet[i];
        m_dataGroup[i].m_hitGroupIndex = i;
    }
    m_data->m_dataGroups = m_dataGroup;
    m_data->m_dataGroupNum = 2;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 2, 2, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

void grJungleAshiba03::resetYakumono() {
    if (m_stateWork != NULL) {
        if (m_stateWork[1] > 1) {
            m_stateWork[1] = 4;
        }
    }
}

void grJungleAshiba03::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (m_stateWork != NULL) {
        m_yakumono->getDamage();
        if (index == 0) {
            *m_stateWork = 1;
            disableHit(0, 0);
            m_snd.playSE(static_cast<SndID>(0x1B8C), 0, 0, -1);
        }
    }
}

void grJungleAshiba03::setEnableYakumono() {
    if (m_stateWork != NULL) {
        if (*m_stateWork == 0 && m_state == 1) {
            enableHit(0, 0);
        }
        enableHit(1, 0);
    }
}

void grJungleAshiba03::setDisableYakumono() {
    disableHit(0, 0);
    disableHit(1, 0);
}

void grJungleAshiba03::setStateWork(u8* stateWork) {
    m_stateWork = stateWork;
}

int grJungleAshiba03::getCallBackNodeCount() {
    return 2;
}
