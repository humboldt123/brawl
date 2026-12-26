#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define MT_VEC3F_IMPLICIT_ASSIGN
#define ST_TRIGGER_DATA_BYTE_VIEW
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define SO_COLLISION_HIT_DATA_FLAG_WORD // startup fills the flag word of the hit sphere
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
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
#include <so/collision/templates/so_collision_hit_data.h>
#include <so/so_set.h>
#include <yk/yk_data.h>

// HYPOTHESIS: the record of the item box (sora_adv_stage map: grAdventureNewItemBox); only what the box reads is named.
struct grAdventureNewItemBoxData {
    grGimmickMotionPathData m_motionPathData; // 0x0
    soCollisionHitData::Simple m_hit; // 0x8 the hit sphere, with the attacks that break the box (isEnableAttackPersonAttacked)
    Vec2f m_pos;                    // 0x30
    u32 m_itemGenId;                // 0x38 the item table the box drops from (and the id adventureEventGetItem answers)
    u32 m_itemNum;                  // 0x3C how many items the box drops
    u8 m_unk40[4];
    stTriggerData m_gotTrigger;     // 0x44 set when the item was taken
    stTriggerData m_validTrigger;   // 0x48 the box is valid while this trigger is (not) set
    u8 m_unk4C[4];
    stTriggerData m_breakTrigger;   // 0x50 set when the box breaks
};

// The item box of the adventure mode: it shakes when hit and drops items from its item table when it breaks.
class grAdventureNewItemBox : public grYakumono {
public:
    enum Phase {
        Phase_Wait,
        Phase_ShakeUp,
        Phase_ShakeDown,
        Phase_BlinkVisible,
        Phase_BlinkInVisible,
        Phase_End,
    };

    int m_phase;                            // 0x150
    soCollisionHitData m_hitData;           // 0x154
    soSet<soCollisionHitData> m_hitSet;     // 0x174
    ykDataGroup m_dataGroup;                // 0x17C
    ykData m_ykData;                        // 0x188
    grCalcWorldCallBack m_calcWorldCallBack; // 0x190
    grAdventureNewItemBoxData* m_boxData;   // 0x1A0
    u32 m_itemGenParam;                     // 0x1A4
    u32 m_dropCount;                        // 0x1A8
    float m_unk1AC;                         // 0x1AC
    float m_shake;                          // 0x1B0
    u8 m_isHeart;                           // 0x1B4

    grAdventureNewItemBox(const char* taskName)
        : grYakumono(taskName), m_phase(Phase_Wait) {
        m_boxData = NULL;
        m_itemGenParam = 0;
        m_dropCount = 0;
        m_unk1AC = 0.0f;
        m_shake = 0.0f;
        m_isHeart = 0;
    }
    static grAdventureNewItemBox* create(s16 mdlIndex, const char* taskName);
    virtual ~grAdventureNewItemBox();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    virtual bool adventureEventGetItem(int genParamId, stTriggerData* triggerData);
    virtual void setVisibilityByClipping(u32 isVisible);
    void requestBreak();
    void phaseWait(float deltaFrame);
    void phaseShakeUp(float deltaFrame);
    void phaseShakeDown(float deltaFrame);
    void phaseBlinkVisible(float deltaFrame);
    void phaseBlinkInVisible(float deltaFrame);
    void phaseEnd(float deltaFrame);
};
static_assert(sizeof(grAdventureNewItemBox) == 0x1B8, "Class is wrong size!");
#include <gr/gr_calc_world_callback.h>
#include <gf/gf_model.h>
#include <gm/gm_global.h>
#include <gr/gr_adventure_new_item_box_unk8.h>
#include <gr/gr_yakumono.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <snd/snd_system.h>
#include <so/so_set.h>
#include <st/st_trigger.h>
#include <types.h>
#include <yk/yk_normal.h>


grAdventureNewItemBox* grAdventureNewItemBox::create(s16 mdlIndex, const char* taskName) {
    grAdventureNewItemBox* box = new (Heaps::StageInstance) grAdventureNewItemBox(taskName);
    if (box != NULL) {
        box->setMdlIndex(mdlIndex);
    }
    return box;
}

grAdventureNewItemBox::~grAdventureNewItemBox() { }

// The initial state of a node callback record, as in sora_melee's gr_calc_world_callback.cpp.
// BYTES: the vectors are set by components (this unit sees the word-copying Vec3f assignment).
static inline void resetNodeCallbackData(grNodeCallbackData* data) {
    data->m_nodeIndex = 0;
    data->m_flags = 0;
    const Vec3f& pos = Vec3f(0.0f, 0.0f, 0.0f);
    data->m_pos.set(pos.m_x, pos.m_y, pos.m_z);
    const Vec3f& rot = Vec3f(0.0f, 0.0f, 0.0f);
    data->m_rot.set(rot.m_x, rot.m_y, rot.m_z);
    const Vec3f& scale = Vec3f(1.0f, 1.0f, 1.0f);
    data->m_scale.set(scale.m_x, scale.m_y, scale.m_z);
    const Vec3f& offsetPos = Vec3f(0.0f, 0.0f, 0.0f);
    data->m_offsetPos.set(offsetPos.m_x, offsetPos.m_y, offsetPos.m_z);
    const Vec3f& offsetRot = Vec3f(0.0f, 0.0f, 0.0f);
    data->m_offsetRot.set(offsetRot.m_x, offsetRot.m_y, offsetRot.m_z);
    const Vec3f& offsetScale = Vec3f(1.0f, 1.0f, 1.0f);
    data->m_offsetScale.set(offsetScale.m_x, offsetScale.m_y, offsetScale.m_z);
    data->m_matrix.setIdentity();
}

void grAdventureNewItemBox::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1 | 0x40, layerType);
    m_boxData = static_cast<grAdventureNewItemBoxData*>(m_gimmickData);
    if (m_boxData->m_gotTrigger.m_keepKind == stTriggerData::Keep_Global ||
        m_boxData->m_breakTrigger.m_keepKind == stTriggerData::Keep_Global) {
        m_isHeart = 1;
    }
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);

    grGimmickMotionPathInfo motionPathInfo = { data, &m_boxData->m_motionPathData, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    createAttachMotionPath(&motionPathInfo, NULL, "path_locator");

    m_hitData.m_startOffsetPos.m_x = m_boxData->m_hit.m_startOffsetPos.m_x;
    m_hitData.m_startOffsetPos.m_y = m_boxData->m_hit.m_startOffsetPos.m_y;
    m_hitData.m_startOffsetPos.m_z = m_boxData->m_hit.m_startOffsetPos.m_z;
    m_hitData.m_endOffsetPos.m_x = m_boxData->m_hit.m_endOffsetPos.m_x;
    m_hitData.m_endOffsetPos.m_y = m_boxData->m_hit.m_endOffsetPos.m_y;
    m_hitData.m_endOffsetPos.m_z = m_boxData->m_hit.m_endOffsetPos.m_z;
    m_hitData.m_size = m_boxData->m_hit.m_size;
    m_hitData.m_size += 4.0f;
    m_hitData.m_nodeIndex = 0;
    m_hitData.m_part = 0;
    m_hitData.m_height = 1;
    m_hitData.m_0x1c_3 = 0;
    m_hitData.m_shapeType = 1;
    m_hitSet.m_elements = &m_hitData;
    m_hitSet.m_size = 1;
    m_dataGroup.m_hitDataSimpleSet = NULL;
    m_dataGroup.m_hitDataSet = &m_hitSet;
    m_dataGroup.m_hitGroupIndex = 0;
    m_ykData.m_dataGroupNum = 1;
    m_ykData.m_dataGroups = &m_dataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_pos = &getPos();
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    setYakumono(new (Heaps::StageInstance) Config(&info));
    createIsValidTrigger(&m_boxData->m_validTrigger);
    Vec3f boxPos(m_boxData->m_pos.m_x, m_boxData->m_pos.m_y, 0.0f);
    setPos(&boxPos);
    changeNodeAnim(0, 0);
    m_sceneModels[1]->SetScnObjOption(0x10001, 1); // HYPOTHESIS: option meaning
    m_itemGenParam = g_GameGlobal->m_advData->m_itemGenKind;

    m_calcWorldCallBack.m_numNodeCallbackData = 1;
    m_calcWorldCallBack.m_index = 0;
    m_calcWorldCallBack.m_nodeCallbackDatas = new (Heaps::StageInstance) grNodeCallbackData[1];
    resetNodeCallbackData(m_calcWorldCallBack.m_nodeCallbackDatas);

    static u32 visibleProductionIndex = 4;
    SimpleEffectData simpleEffectData;
    if (!m_isHeart) {
        createSimpleEffectData(&simpleEffectData, 0x1030026, "effect_locator");
    } else {
        createSimpleEffectData(&simpleEffectData, 0x1030028, "effect_locator");
    }
    createEffectVisibleProductionForExcel(&simpleEffectData, &visibleProductionIndex, m_visibleProductions);
    createEffectWork(1);
    if (!m_isHeart) {
        setBlockEffect(this, 0, 0x1030027);
    } else {
        setBlockEffect(this, 0, 0x1030029);
    }
}

void grAdventureNewItemBox::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&m_boxData->m_validTrigger, true)) {
        if (m_boxData->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_boxData->m_validTrigger.m_isValid) {
        setValid(0);
    }
    if (g_stTriggerMng->getTriggerFlag(&m_boxData->m_gotTrigger, false) == true) {
        setValid(0);
        m_phase = Phase_End;
    }
}

void grAdventureNewItemBox::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    void (grAdventureNewItemBox::*phases[])(float) = {
        &grAdventureNewItemBox::phaseWait,         &grAdventureNewItemBox::phaseShakeUp,
        &grAdventureNewItemBox::phaseShakeDown,    &grAdventureNewItemBox::phaseBlinkVisible,
        &grAdventureNewItemBox::phaseBlinkInVisible, &grAdventureNewItemBox::phaseEnd,
    };
    (this->*phases[m_phase])(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureNewItemBox::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (grYakumono::isEnableAttackPersonAttacked(reinterpret_cast<u32>(damage), reinterpret_cast<u32>(attackerInfo),
                                     reinterpret_cast<u32>(&m_boxData->m_hit))) {
        requestBreak();
    }
}

// One break drops one item of the box's table above the box; the last one also hides the core node and shakes the box.
void grAdventureNewItemBox::requestBreak() {
    if (m_dropCount < m_boxData->m_itemNum) {
        itGenSheetKind sheet(Stages::Adventure, m_itemGenParam);
        Vec3f pos(getPos().m_x, getPos().m_y + 10.0f, 0.0f);
        itManager::getInstance()->lotCreateItem(sheet, static_cast<itGenId>(m_boxData->m_itemGenId), &pos, -1, -1,
                                                static_cast<itKind>(-1));
        m_calcWorldCallBack.m_nodeCallbackDatas[0] = grGimmick::m_calcWorldCallBack.m_nodeCallbackDatas[0];
        nw4r::g3d::ScnMdl* model = m_sceneModels[1];
        grGimmick::m_calcWorldCallBack.m_index = 0;
        model->m_calcWorldCallBack = &(grGimmick::m_calcWorldCallBack);
        model->EnableScnMdlCallbackTiming(1);
        model->m_nodeIndex = grGimmick::m_calcWorldCallBack.m_nodeCallbackDatas[0].m_nodeIndex;
        m_sceneModels[1]->SetScnObjOption(0x10001, 0); // HYPOTHESIS: option meaning
        m_modelAnims[1]->setFrame(0.0f);
        m_hasUpdatedG3dCalcWorld = false;
        updateG3dProcCalcWorld();
        m_hasUpdatedG3dCalcWorld = false;
        m_dropCount++;
        if (m_dropCount >= m_boxData->m_itemNum) {
            disableHit(0, 0);
            Ground::setNodeVisibility(false, 0, "core", false, false);
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
            m_phase = Phase_ShakeUp;
            m_unk1AC = 0.0f;
        }
        if (!m_isHeart) {
            g_sndSystem->playSE(static_cast<SndID>(0x226d), -1, 0, 0, -1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0x2286), -1, 0, 0, -1);
        }
        startGimmickEffect(0);
        g_stTriggerMng->setTriggerFlag(&m_boxData->m_breakTrigger);
    }
}

void grAdventureNewItemBox::phaseWait(float deltaFrame) { }

void grAdventureNewItemBox::phaseShakeUp(float deltaFrame) {
    Vec3f pos = getPos();
    m_shake += 0.5f;
    if (m_shake >= 5.0f) {
        m_phase = Phase_ShakeDown;
        m_shake = 0.0f;
    }
    pos.m_y += 0.5f;
    setPos(&pos);
}

void grAdventureNewItemBox::phaseShakeDown(float deltaFrame) {
    Vec3f pos = getPos();
    m_shake += 0.5f;
    if (m_shake >= 5.0f) {
        m_phase = Phase_End;
        m_shake = 0.0f;
        setValid(0);
    }
    pos.m_y -= 0.5f;
    setPos(&pos);
}

void grAdventureNewItemBox::phaseBlinkVisible(float deltaFrame) { }

void grAdventureNewItemBox::phaseBlinkInVisible(float deltaFrame) { }

void grAdventureNewItemBox::phaseEnd(float deltaFrame) { }

bool grAdventureNewItemBox::adventureEventGetItem(int genParamId, stTriggerData* triggerData) {
    if (m_boxData->m_itemGenId == genParamId) {
        g_stTriggerMng->setTriggerFlag(&m_boxData->m_gotTrigger);
        // TODO: clean up - the trigger is copied by its parts (u16 id, two bytes).
        struct TriggerParts {
            u16 m_id;
            u8 m_flags;
            u8 m_keepKind;
        };
        *reinterpret_cast<TriggerParts*>(triggerData) = *reinterpret_cast<TriggerParts*>(&m_boxData->m_gotTrigger);
        return true;
    }
    return false;
}

void grAdventureNewItemBox::setVisibilityByClipping(u32 isVisible) {
    if (m_resFile.ptr() != NULL) {
        Ground::setVisibilityByClipping(isVisible, 0);
        m_isVisibleByClipping = isVisible;
    }
}

static grAdventureNewItemBoxUnk8 s_unk8A(0xff, 0);
static grAdventureNewItemBoxUnk8 s_unk8B(0xff, 1);
