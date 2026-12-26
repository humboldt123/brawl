#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define IP_NULL_INPUT_CONT_NO // BYTES: this REL's null input vtable has the contact query (see ip/ip_null.h)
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
#include <gf/gf_task.h>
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
#include <gr/gr_calc_world_callback.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_yakumono.h>
#include <sora_adv_stage/gr_adventure_attack_switch.h> // BYTES: before the yk headers
#include <memory.h>
#include <yk/yk_normal.h>
#include <sora_adv_stage/gr_adventure_attack_switch.h>

grAdventureAttackSwitch* grAdventureAttackSwitch::create(s16 mdlIndex, bool* isOn, const char* taskName) {
    grAdventureAttackSwitch* ground = new (Heaps::StageInstance) grAdventureAttackSwitch(isOn, taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureAttackSwitch::grAdventureAttackSwitch(bool* isOn, const char* taskName) : grYakumonoSwitch(isOn, taskName) {
    m_coolTime = 0.0f;
    m_data = NULL;
    unk190[0] = 0;
    unk190[1] = 0;
    unk190[2] = 0;
    unk190[3] = 0;
    unk190[4] = 0;
}

grAdventureAttackSwitch::~grAdventureAttackSwitch() { }

struct HitFlags {
    u32 m_nodeIndex : 9;
    u32 m_part : 2;
    u32 m_height : 2;
    u32 m_unused : 2;
    u32 m_shape : 1;
    u32 m_rest : 16;
};

void grAdventureAttackSwitch::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumonoSwitch::startup(data, unk1, layerType);
    m_data = reinterpret_cast<grGimmickAttackSwitchData*>(m_switchData);

    // HYPOTHESIS: 0x168 holds a soCollisionHitData built from the record, 0x188 the set that points at it, 0x190 the data
    // group and 0x19c the ykData.
    reinterpret_cast<soCollisionHitData*>(&unk168[0])->m_startOffsetPos = m_data->m_hit.m_startOffsetPos;
    reinterpret_cast<soCollisionHitData*>(&unk168[0])->m_endOffsetPos = m_data->m_hit.m_endOffsetPos;
    reinterpret_cast<soCollisionHitData*>(&unk168[0])->m_size = m_data->m_hit.m_size;
    // HYPOTHESIS: the word at 0x1c of the hit data is the node index (9 bits), part (2), height (2), two unused bits, the shape
    // (1) and 16 more bits; the node and part are cleared, the height is low and the shape is set when the record's is.
    HitFlags* flags = reinterpret_cast<HitFlags*>(&unk168[0x1C]);
    flags->m_nodeIndex = 0;
    flags->m_part = 0;
    flags->m_height = 1;
    flags->m_unused = 0;
    flags->m_shape = static_cast<s8>(reinterpret_cast<u8*>(&m_data->m_hit)[0x1C]) != 0;
    reinterpret_cast<soSet<soCollisionHitData>*>(&unk168[0x20])->m_elements = reinterpret_cast<soCollisionHitData*>(&unk168[0]);
    reinterpret_cast<soSet<soCollisionHitData>*>(&unk168[0x20])->m_size = 1;
    reinterpret_cast<ykDataGroup*>(&unk190[0])->m_hitDataSimpleSet = NULL;
    reinterpret_cast<ykDataGroup*>(&unk190[0])->m_hitDataSet = reinterpret_cast<soSet<soCollisionHitData>*>(&unk168[0x20]);
    reinterpret_cast<ykDataGroup*>(&unk190[0])->m_hitGroupIndex = 0;
    reinterpret_cast<ykData*>(&unk190[3])->m_dataGroupNum = 1;
    reinterpret_cast<ykData*>(&unk190[3])->m_dataGroups = reinterpret_cast<ykDataGroup*>(&unk190[0]);

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = reinterpret_cast<ykData*>(&unk190[3]);
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    if (m_resFile.GetResAnmClrNumEntries() != 0) {
        changeMatColAnim(0, 0);
    }
}

void grAdventureAttackSwitch::update(float deltaFrame) {
    switch (m_state) {
    case 1:
        if (0.0f != reinterpret_cast<grGimmickAttackSwitchData*>(m_switchData)->m_onTime) {
            m_onTimer += deltaFrame;
            if (m_onTimer >= reinterpret_cast<grGimmickAttackSwitchData*>(m_switchData)->m_onTime) {
                setOff(1);
            }
        }
        break;
    default:
        break;
    }
    if (m_coolTime > 0.0f) {
        m_coolTime -= deltaFrame;
    }
    grYakumonoSwitch::update(deltaFrame);
}

void grAdventureAttackSwitch::setOn(int isTrigger) {
    grYakumonoSwitch::setOn(isTrigger);
    disableHit(0, 0);
    if (m_resFile.GetResAnmClrNumEntries() > 1) {
        changeMatColAnim(1, 0);
        if (isTrigger == 0) {
            gfModelAnimation* modelAnim = m_modelAnims[0];
            modelAnim->setFrame(modelAnim->getFrameCount());
        }
    }
}

void grAdventureAttackSwitch::setOff(int isTrigger) {
    grYakumonoSwitch::setOff(isTrigger);
    enableHit(0, 0);
    m_coolTime = 5.0f;
}

void grAdventureAttackSwitch::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (!(m_coolTime > 0.0f)) {
        if (grYakumono::isEnableAttackPersonAttacked((u32)damage, (u32)attackerInfo, (u32)&m_data->m_hit) &&
            damage->unk4 > 0.0f) {
            setOn(true);
        }
    }
}
