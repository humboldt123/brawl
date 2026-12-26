#define IT_VEC2F_DEFAULT_OUT_OF_LINE
#define IT_GENERAL_FLAG_OOL
#define IT_GENERAL_FLAG_DEFAULT
#define IT_SET_MANAGE_ID_OOL
#define IT_ITEM_OBSERVER_CTORS
#define IT_PARAM_CUSTOMIZE_CTOR_OOL
#define IT_CONTROLLER_LINK_CTOR_OOL
#define IT_ANIM_PACK_CTOR_OOL
#define IT_RESOURCE_ACCESSER_DTOR_INLINE
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS
#define MT_VEC3F_SUB_FRESH_REGS
// BaseItem: the base class of every item (food, bombs, capsules, trophies' stand-ins, Pokeballs, ...). It is a
// StageObject that carries its own module set inline and asks an itCustomizer (one per item kind) for the behavior that
// differs between kinds: most of the small members below just forward to a module that is embedded in the item or to
// the customizer.
//
// Unit boundary (sora_melee): .text 0x27F4D8-0x29065C (item.cpp: the camera helpers, BaseItem and the weak helpers its
// constructor instantiates).

#define IT_CUSTOMIZER_BOOL_HOOKS // the default hooks below return values, see it/item.h
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define MT_VEC3F_MUL_INLINE // paired-single Vec3f scale, as in the original code
#define IT_ANIM_CMD_CONTROL_UNIT_CTOR_OOL
#define IT_GENERAL_WORK_CTOR_OOL
#include <it/item.h>
#include <gf/gf_slow_manager.h>
#define SO_GIMMICK_EVENT_PRESENTER_INLINE
#define SO_GIMMICK_EVENT_PRESENTER_LOCAL_STORE // MATCH-ONLY: the list lookup goes through a local
#include <so/so_gimmick_event_presenter.h>
#undef SO_GIMMICK_EVENT_PRESENTER_LOCAL_STORE
#undef SO_GIMMICK_EVENT_PRESENTER_INLINE
#include <so/sound/so_sound_module_impl.h>
#include <so/collision/so_collision_shield_module_impl.h>
#include <so/collision/so_collision_search_module_impl.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <mt/mt_prng.h>
#include <math.h>
#include <so/ground/so_ground_util.h>
#include <mt/mt_common.h>
#include <so/area/so_area_enviroment_element_checker_impl.h>
#include <so/so_slow.h>
#include <so/reflect/so_reflect_module_impl.h>
#include <so/damage/so_damage_util_actor.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_task.h>
#include <ft/ft_util.h>
#include <gf/gf_task_scheduler.h>
#include <ft/ft_manager.h>
#include <so/so_external_value_accesser.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/team/so_team.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/work/so_general_work.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <so/team/so_team_impl.h>
#include <so/model/so_model_virtual_node.h>
#include <so/templates/so_array_value_soPartialAnim.h>
#include <so/templates/so_array_value_soTransitionTermPack.h>
#include <so/templates/so_array_value_soEffectTime.h>
#include <so/templates/so_array_value_soPhysicsIKHandle.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_status_uniq_process.h>
#include <so/resource/so_resource_module_ref.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/color/so_color_blend_module_impl.h>
#include <so/shadow/so_shadow_module_impl.h>
#define SO_PHYSICS_MODULE_IMPL_FULL
#include <so/physics/so_physics_module_impl.h>
#undef SO_PHYSICS_MODULE_IMPL_FULL

// MATCH-ONLY: it_manager.h cannot be included here (its customizer declarations disagree with the bool hooks of
// itCustomizerInterface below), so the two itManager members BaseItem uses are declared on their own.
class itManager {
public:
    static itManager* getInstance();
    void removeItem(BaseItem* item);
    bool removeItemOld(int kind, int variation, u32 createOwnerTaskId, u32 genId);
    itGenArchive* preloadItemGenArchive(itGenSheetKind sheet, int unk);
    bool preloadItemKindArchiveFromGenArchive(itGenSheetKind sheet, int archiveType);
    bool isCompItemGenArchive(itGenSheetKind sheet);
    bool isCompItemKindArchiveFromGenArchive(itGenSheetKind sheet);
    int safeLotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    int safeLotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    u32 getItemNum(itKind kind, int variation, int taskId, int genId);
};

// HYPOTHESIS: the global item value accesser (bss 0x71C8) has a float getter at vtable offset 0x1C taking the module accesser, parameter id and a default.
struct ItValueAccesserHyp {
    u32 unk0;
    virtual void unk08();
    virtual void unk0C();
    virtual float getCommonFloat(soModuleAccesser* accesser, int id, int unk);
    virtual int getCommonInt(soModuleAccesser* accesser, int id, int unk);
    virtual void unk18();
    virtual float getFloat(soModuleAccesser* accesser, int id, int unk);
    virtual int getInt(soModuleAccesser* accesser, int id, int unk);
};
extern char itValueAccesserGlobalStorage[];
#define itValueAccesserGlobal (*reinterpret_cast<ItValueAccesserHyp*>(itValueAccesserGlobalStorage))

// HYPOTHESIS: the item's collision catch module (0x1FDC): only the slot inhaled uses is known.
struct soCatchModuleHyp {
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void clearAll();
};

// HYPOTHESIS: the glow module (module enumeration +0xC8) has a getter and a setter for the glow attack at 0x18/0x1C.
struct soGlowModuleHyp {
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual int getGlowAttack();
    virtual void setGlowAttack(int glowAttack);
};

// HYPOTHESIS: the item's collision attack module has three slots past soCollisionAttackModule that processUpdate uses to hand the throw speed power over (names guessed from their arguments).
struct soItemAttackModuleHyp {
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void sleep(bool sleep);
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual float getPower(u32 index, bool);
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void setSpeed(Vec2f* speed);
    virtual soCollisionAttackData* getData(u32 index, bool isAbsolute);
    virtual void setPowerMulStatus(float powerMulStatus);
    virtual float getPowerMulStatus();
    virtual void setSpeedPowerAdd(float);
    virtual float getSpeedPowerCoef();
    virtual void setSpeedPowerMul(float);
    virtual void setPowerMul(float powerMul);
};

// HYPOTHESIS: the link event (kind 0x3F) the item sends to its holder when it hit something: the item and its strongest
// attack power.
struct soLinkItemAttackEventArgs : public soLinkEventArgs {
    BaseItem* m_item;
    float m_power;
    bool m_unk10;
    inline soLinkItemAttackEventArgs(BaseItem* item, float power) : soLinkEventArgs(0x3F), m_item(item), m_power(power), m_unk10(false) { }
};

// MATCH-ONLY: stands in for soTeamModuleImpl (0x44 bytes), which is only known as an opaque builder type: the overrides
// are declared but never defined or constructed; the object exists only as an overlay on the item.
struct soTeamModuleView : soTeamModule {
    virtual ~soTeamModuleView();
    virtual soTeam* getTeam();
    virtual void setTeam(s32 team, bool notify);
    virtual soTeam* getHitTeam();
    virtual soTeam* getIndirectTeam();
    virtual void setHitTeam(s32 team);
    virtual void setTeamOwnerId(s32 taskId);
    virtual s32 getTeamOwnerId();
    virtual void set2nd(s32);
    virtual void setHit2nd(s32);
    virtual void activate();
    virtual void deactivate();
    virtual void reset();
    virtual void setEnableOwnerEvent(bool);
    u8 pad[0x44 - 8];
};

// MATCH-ONLY: the embedded modules of the item as real members (MWCC addresses a member of `this` differently from a
// pointer computed by hand). Only the members the code below needs; the pads are sized so that every offset is checked
// by the compiler. The offsets come from BaseItem::BaseItem.
#define IT_PAD(name, from, to) u8 name[(to) - (from)]
struct ItemView {
    u8 pad0[0xA04];
    soModelModuleImpl model; // 0xA04
    IT_PAD(pad0b, 0xA04 + sizeof(soModelModuleImpl), 0xDB4);
    soPostureModuleImpl posture; // 0xDB4
    IT_PAD(pad1, 0xDB4 + sizeof(soPostureModuleImpl), 0xE7C);
    soGroundModuleImpl ground; // 0xE7C
    IT_PAD(pad2a, 0xE7C + sizeof(soGroundModuleImpl), 0xF60);
    soTeamModuleView team; // 0xF60
    IT_PAD(pad2a2, 0xF60 + sizeof(soTeamModuleView), 0x15C0);
    soItemAttackModuleHyp attack; // 0x15C0
    IT_PAD(pad2b, 0x15C0 + sizeof(soItemAttackModuleHyp), 0x19CC);
    soCollisionHitModuleImpl hit; // 0x19CC
    IT_PAD(pad2c, 0x19CC + sizeof(soCollisionHitModuleImpl), 0x2124);
    int reflectCount; // 0x2124 HYPOTHESIS: how often the item was reflected
    Vec2f shieldNormal; // 0x2128 HYPOTHESIS: the direction the item bounces off the shield it hit
    bool isShieldNormalValid; // 0x2130
    IT_PAD(pad2d, 0x2131, 0x27A8);
    soLinkModuleImpl link; // 0x27A8
    IT_PAD(pad3a, 0x27A8 + sizeof(soLinkModuleImpl), 0x27FC);
    soVisibilityModuleSimple visibility; // 0x27FC
    IT_PAD(pad3b, 0x27FC + sizeof(soVisibilityModuleSimple), 0x284C);
    soArrayVector<soCameraSubject, 1> cameraSubjects; // 0x284C HYPOTHESIS: the capacity
    IT_PAD(pad3c, 0x284C + sizeof(soArrayVector<soCameraSubject, 1>), 0x297C);
    const soArrayVector<s32, 31> intWork; // 0x297C: only read here (the trait flags are word 8)
    IT_PAD(pad4, 0x297C + sizeof(soArrayVector<s32, 31>), 0x2AAC);
    soWorkManageModuleImpl workManage; // 0x2AAC
    IT_PAD(pad5, 0x2AAC + sizeof(soWorkManageModuleImpl), 0x2C34);
    soStatusModuleImpl status; // 0x2C34
    IT_PAD(pad6a, 0x2C34 + sizeof(soStatusModuleImpl), 0x33D0);
    soAnimCmdModuleImpl animCmd; // 0x33D0
    IT_PAD(pad6b, 0x33D0 + sizeof(soAnimCmdModuleImpl), 0x3474);
    itKineticModuleImpl kinetic; // 0x3474
    IT_PAD(pad7a, 0x3474 + sizeof(itKineticModuleImpl), 0x38CC);
    soEffectModuleImpl effect; // 0x38CC
    IT_PAD(pad7b, 0x38CC + sizeof(soEffectModuleImpl), 0x3A04);
    soPhysicsModuleImpl physics; // 0x3A04
    IT_PAD(pad7c, 0x3A04 + sizeof(soPhysicsModuleImpl), 0x3A68);
    soAreaModuleImpl area; // 0x3A68
    soArrayVector<soAreaInstance, 3> areaInstances; // 0x3AB4
    IT_PAD(pad8, 0x3AB4 + sizeof(soArrayVector<soAreaInstance, 3>), 0x3D2C);
    int unk3D2C; // HYPOTHESIS: id of a task that ends together with the item
    u8 pad9[0x2C];
    u8 slowRequestId; // 0x3D5C
};
inline ItemView& view(BaseItem* item) {
    return *reinterpret_cast<ItemView*>(item);
}


// HYPOTHESIS: the edges of the camera range the item checks itself against (CameraController 0x148..0x154).
struct cmCameraControllerHyp {
    u8 pad[0x148];
    float left;
    float right;
    float top;
    float bottom;
};

// HYPOTHESIS: the object whose vptr sits at +0x3C, reduced to the 135 slots in front of the one updateLifeTime calls.
#define IT_V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define IT_V16(n) IT_V4(n##a) IT_V4(n##b) IT_V4(n##c) IT_V4(n##d)
struct ItemVtableHypPad {
    u8 pad[0x3C];
};
// HYPOTHESIS: slot 0xB4 of the same vtable (called after the posture changed; the name is unknown).
struct ItemVtableHypB4 : ItemVtableHypPad {
    IT_V16(a0) IT_V16(a1) IT_V4(a2) IT_V4(a3) virtual void u0(); virtual void u1(); virtual void u2();
    virtual void unkB4();
};
// HYPOTHESIS: slot 0x1FC of the same vtable (called when the held link is dropped; the name is unknown).
struct ItemVtableHyp1FC : ItemVtableHypPad {
    IT_V16(a0) IT_V16(a1) IT_V16(a2) IT_V16(a3) IT_V16(a4) IT_V16(a5) IT_V16(a6) IT_V4(b0) IT_V4(b1) IT_V4(b2)
    virtual void c0();
    virtual void unk1FC();
};
struct ItemVtableHyp : ItemVtableHypPad {
    IT_V16(s0) IT_V16(s1) IT_V16(s2) IT_V16(s3) IT_V16(s4) IT_V16(s5) IT_V16(s6) IT_V16(s7)
    IT_V4(t) virtual void t4(); virtual void t5(); virtual void t6();
   
    virtual void unk224(bool prev);
    IT_V4(v) IT_V4(w) virtual void x0(); virtual void x1(); virtual void x2();
    virtual void unk254();
};

// HYPOTHESIS: setWhole and setSyncVisibility take the raw integer the caller already has. A bool parameter
// normalizes it (neg/or/srwi) and the original does not. Slots: setWhole 0x8C, setSyncVisibility 0xBC.
struct EffectByteArgs {
    IT_V16(ea) IT_V16(eb)
    virtual void ec0();
    virtual void setWhole(int);
    virtual void reqPause(int);
    virtual void ed0();
    virtual void ed1();
    virtual void ed2();
    virtual void ed3();
    virtual void ed4();
    virtual void ed5();
    virtual void ed6();
    virtual void ed7();
    virtual void ed8();
    virtual void ed9();
    virtual void setSyncVisibility(int);
    virtual int isSyncVisibility();
};

namespace {
// HYPOTHESIS: the modules that BaseItem::BaseItem builds inline, by offset in the item (module accesser at 0xCC).
const int kEventManageModule = 0x264;
const int kSituationModule = 0xF04;
const int kPostureModule = 0xDB4;
const int kTeamModule = 0xF60;
const int kLinkModule = 0x27A8;
const int kVisibilityModule = 0x27FC;
const int kWorkManageModule = 0x2AAC;
const int kStatusModule = 0x2C34;
const int kKineticModule = 0x3474;
const int kReflectModule = 0x3CD0;
const int kParamCustomizeModule = 0x3D10;
const int kGroundModule = 0xE7C;
const int kSoundModule = 0x25A0;
const int kModelModule = 0xA04;
const int kIntWork = 0x297C;
const int kAreaModule = 0x3A68;
const int kAreaInstances = 0x3AB4;
const int kPickUpAreaRequested = 0x3C68;

template <class T>
inline T& embedded(BaseItem* item, int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<u8*>(item) + offset);
}
} // namespace

// Work value ids the item keeps in its work manage module (see BaseItem::Instance::Work).
itKind BaseItem::getItKind() {
    return m_kind;
}

u32 BaseItem::getItVariation() {
    return m_variation;
}

itCustomizerInterface* BaseItem::getCustomizer() {
    return m_customizer;
}

int BaseItem::getArticleId() {
    return m_articleId;
}

s16 BaseItem::getArticleEventManageId() {
    return embedded<soEventManageModuleImpl>(this, kEventManageModule).getManageId();
}

int BaseItem::getTaskId() {
    return m_taskId;
}

int BaseItem::getLotCreateItKind() {
    return m_lotCreateKind;
}

bool BaseItem::isSyncOwnerStatus() {
    return false;
}

void BaseItem::setSyncOwnerStatus(bool) { }

soKind BaseItem::soGetKind() {
    return static_cast<soKind>(4);
}

void BaseItem::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) { }
void BaseItem::notifyEventCollisionShield(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }
void BaseItem::notifyEventCollisionShieldSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }
bool BaseItem::notifyEventCollisionShieldCheck() {
    return false;
}
void BaseItem::notifyEventCollisionReflector(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }
void BaseItem::notifyEventCollisionReflectorSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }

void BaseItem::updatePosture(bool honourSlow) {
    StageObject::updatePosture(honourSlow);
}

void BaseItem::deactivate() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    m_customizer->onDestruct(this);
    soGimmickEventArgs_Disable args;
    presentEventGimmick(&args, -1);
    const int& none = -1; // MATCH-ONLY: the reference keeps -1 in a register across the calls
    if (v->unk3D2C != 0xFFFFFFFF) {
        gfTask* task = gfTask::getTask(v->unk3D2C);
        if (task != NULL) {
            task->exit();
        }
        v->unk3D2C = none;
    }
    setNotifyArticleEventEject(0, m_moduleAccesser);
    v->link.unlinkAll();
    v->physics.destructController();
    v->model.destructInstance();
    v->area.clean();
    if (v->slowRequestId != 0xFF) {
        const u8& ref = v->slowRequestId;
        u8 request = ref;
        gfSlowManager::removeRequest(request);
        v->slowRequestId = 0xFF;
    }
    StageObject::deactivate(true);
    v->ground.clean();
}

void BaseItem::resetDamage() {
    // HYPOTHESIS: the original passes whatever the float argument register holds on to initDamage.
    float damage;
    moduleAccesser.getDamageModule().initDamage(damage);
}

// ---- Forwarders to the embedded modules -----------------------------------------------------------------------------

void BaseItem::changeStatus(int statusKind) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->status.changeStatusRequest(statusKind, &moduleAccesser);
}

// The item is lost (it times out, is thrown away, ...) / is born (a lot-created item appears): both are status requests.
void BaseItem::requestLost() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->status.changeStatusRequest(Status::Lost, &moduleAccesser);
}

void BaseItem::born() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->status.changeStatusRequest(Status::Born, &moduleAccesser);
}

u8 BaseItem::getVisibilityWhole() {
    return embedded<soVisibilityModule>(this, kVisibilityModule).getWhole();
}

void BaseItem::setSituationKind(SituationKind kind) {
    embedded<soSituationModule>(this, kSituationModule).setKind(kind, false);
}

bool BaseItem::isConstraint(bool) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->link.isModelConstraint();
}

void BaseItem::setConstraintTargetNode(int node) {
    moduleAccesser.getLinkModule().setModelConstraintTargetNode(node);
}

void BaseItem::setAttackPowerMulPattern(float pattern) {
    embedded<soParamCustomizeModule>(this, kParamCustomizeModule).setAttackPowerMulPattern(pattern);
}

bool BaseItem::isActiveArticle() {
    return isActive();
}

void BaseItem::deactivateArticle() {
    deactivate();
}

bool BaseItem::isVanishMode() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->workManage.isFlag(Instance::Work::Flag_Vanish);
}

void BaseItem::setVanishMode(bool vanish) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->workManage.setFlag(vanish, Instance::Work::Flag_Vanish);
}

void BaseItem::linkOwner(int index, int taskId) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->link.link(index, taskId);
}

float BaseItem::getInhaledCount() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->workManage.getFloat(Instance::Work::Float_Inhaled_Count);
}

void BaseItem::setSmashPlateFigurelized(int figurelized) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->workManage.setInt(figurelized, Instance::Work::Int_Message_Enemy);
}

void BaseItem::resetRotation(Vec3f* rotation) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->posture.setRot(rotation, 0);
}

Vec3f BaseItem::getPos() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->posture.getPos();
}

Vec3f BaseItem::getRot() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->posture.getRot(0);
}

int BaseItem::getTeamOwnerTaskId() {
    return embedded<soTeamModule>(this, kTeamModule).getTeamOwnerId();
}

// ---- Forwarders to the customizer (the per item kind behavior) ------------------------------------------------------

void BaseItem::onUpdateAiMove(Vec2f* a, Vec2f* b, Vec2f* c) {
    m_customizer->onUpdateAiMove(this, a, b, c);
}

void BaseItem::onUpdateKinetic() {
    m_customizer->onUpdateKinetic(this);
}

void BaseItem::onPreBound(Vec2f* speed, BoundMask mask) {
    m_customizer->onPreBound(this, speed, mask);
}

bool BaseItem::onPreDamageCheck(int damageStatusKind, soDamageLog* log) {
    return m_customizer->onPreDamageCheck(this, damageStatusKind, log);
}

void BaseItem::onDamage(int damageStatusKind, soDamageLog* log) {
    m_customizer->onDamage(this, damageStatusKind, log);
}

bool BaseItem::isUseTurnDamage() {
    return m_customizer->isUseTurnDamage(this);
}

bool BaseItem::isUseSpeedDamage() {
    return m_customizer->isUseSpeedDamage(this);
}

bool BaseItem::isUseShake() {
    return m_customizer->isUseShake(this);
}

bool BaseItem::isTreadPassive() {
    return m_customizer->isTreadPassive(this);
}

bool BaseItem::isSafe() {
    return m_customizer->isSafe(this);
}

void BaseItem::notifyEventGimmick(soGimmickEventArgs* eventInfo, int* taskId) {
    m_customizer->onNotifyEventGimmick(this, eventInfo, taskId);
}

void BaseItem::presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID) {
    soGimmickEventPresenter presenter(
        static_cast<soEventManager&>(moduleAccesser.getEventManageModule()).getManageId(),
        soGimmickEventObserver::m_sendID);
    presenter.presentEventGimmick(eventInfo, &moduleAccesser, sendID);
}

int BaseItem::getBullet() {
    return m_customizer->onGetBullet(this);
}

u32 BaseItem::shootBlanks(u32 count) {
    return m_customizer->onShootBlanks(this, count);
}

void BaseItem::action(u32 kind, float rate) {
    m_customizer->onAction(this, kind, rate);
}

int BaseItem::getResult() {
    return m_customizer->onResult(this);
}

// ---- Embedded module helpers, part two -------------------------------------------------------------------------------

// Bit n of this byte says that fighter / player n has held the item (see setHavedLog).
void BaseItem::setHavedLog(int index, bool haved) {
    u8& log = *(reinterpret_cast<u8*>(this) + 0x8D4);
    if (haved) {
        log |= (1 << index);
    } else {
        log &= ~(1 << index);
    }
}

int BaseItem::getTeamNo() {
    return embedded<soTeamModule>(this, kTeamModule).getTeam()->getNo();
}

bool BaseItem::isSmashPlateFigurelized() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->workManage.getInt(Instance::Work::Int_Message_Enemy) != 0;
}

// An item that is being sucked in (Kirby's inhale) counts its inhale frames in a float work value; -1 means not inhaled.
bool BaseItem::isInhaled() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    return v->workManage.getFloat(Instance::Work::Float_Inhaled_Count) >= 0.0f;
}

// Moves the item to a position: the posture follows and the model node is rewritten.
void BaseItem::move(Vec3f* pos) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->posture.setPos(pos);
    updateNodeSRT();
}

void BaseItem::resetLr(float lr) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->posture.setLr(lr);
    v->posture.updateRotYLr();
}

// 'e' is the extra animation command group that items observe on top of the StageObject default.
bool BaseItem::isObserv(char group) {
    return StageObject::isObserv(group) || group == 'e';
}

void BaseItem::remove() {
    itManager::getInstance()->removeItem(this);
}

// Back to the standby status; force skips the transition check.
void BaseItem::standby(bool force) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (force) {
        v->status.changeStatusForce(Status::Standby, &moduleAccesser);
    } else {
        v->status.changeStatusRequest(Status::Standby, &moduleAccesser);
    }
}

// Held by a fighter: either in the Have status or linked to a holder (link number 3).
bool BaseItem::isHaved() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (moduleAccesser.getStatusModule().getStatusKind() == Status::Have) {
        return true;
    }
    return v->link.isLink(Link::No_Have);
}

void BaseItem::renderDebug() {
    StageObject::renderDebug();
    m_customizer->onRenderDebug(this);
}

// ---- Pick up, eat, inhale, team and scale ----------------------------------------------------------------------------

// The pick-up area (area kind 2) is the third area of the item; it is only usable when it was requested.
bool BaseItem::isPickUp() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (!(*(reinterpret_cast<u8*>(this) + kPickUpAreaRequested) == 0 || v->areaInstances.size() <= 2)) {
        return v->area.isEnableArea(Area::Pickup);
    }
    return false;
}

// Switches the pick-up area on or off. It stays off while the item still has no-damage frames left.
void BaseItem::setPickUpAreaRequest(bool request) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (v->areaInstances.size() > 2) {
        *(reinterpret_cast<u8*>(this) + kPickUpAreaRequested) = request;
        if (*(reinterpret_cast<u8*>(this) + kPickUpAreaRequested) && v->workManage.getInt(Instance::Work::Int_No_Damage_Frame) > 0) {
            v->area.enableArea(Area::Pickup, false, -1);
        } else {
            v->area.enableArea(Area::Pickup, *(reinterpret_cast<bool*>(this) + kPickUpAreaRequested), -1);
        }
    }
}

// Food can be eaten while it is flagged eatable and nobody holds it.
bool BaseItem::isEatable() {
    if (!(reinterpret_cast<ItemView*>(this))->workManage.isFlag(Instance::Work::Flag_Eatable)) {
        return false;
    } else {
        if (isHaved() != 0) {
            return false;
        }
        return true;
    }
}

void BaseItem::warp(Vec3f* pos) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->ground.relocate(reinterpret_cast<Vec2f*>(pos), 0);
    v->posture.initPos(pos);
    updateNodeSRT();
    v->ground.update(1);
}

// The hit team follows the team until the two are told apart; then the team is set and announced.
void BaseItem::setTeam(int team) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int hitTeamNo = v->team.getHitTeam()->getNo();
    int teamNo = v->team.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        v->team.setHitTeam(team);
    }
    v->team.setTeam(team, true);
}

// Inhale (Kirby): a free item whose trait flag does not forbid it and whose customizer calls it safe can be sucked in.
bool BaseItem::isCanInhaled() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (isHaved() || !m_customizer->isSafe(this)) {
        return false;
    }
    return !(v->intWork.at(8) & 0x1000000);
}

Vec3f BaseItem::getStartInhaledPos() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (isInhaled()) {
        return m_startInhaledPos;
    }
    return v->posture.getPos();
}

// Starts a scale animation of the "keep" kind on the node the item is held with.
void BaseItem::setScale(float scale) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModule& work = v->workManage;
    work.setInt(work.getInt(Instance::Work::Int_Have_Node_Index), Instance::Work::Int_Scale_Anim_Node_Index);
    work.setInt(Scale::Anim_Keep, Instance::Work::Int_Scale_Anim_Type);
    work.setInt(0, Instance::Work::Int_Scale_Anim_Counter);
    work.setInt(-1, Instance::Work::Int_Scale_Anim_Counter_Limit);
    work.setFloat(scale, Instance::Work::Float_Scale_Anim_Now);
}

void BaseItem::unlinkOwner(int index) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (v->link.isLink(index) == 1) {
        v->link.unlink(index);
    }
}

soLogAttackInfo BaseItem::getLogAttackInfo() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int kind = v->workManage.getInt(Instance::Work::Int_Attack_Kind);
    return soLogAttackInfo(v->workManage.getInt(Instance::Work::Int_Attack_Serial_Id), kind);
}

void BaseItem::setLogAttackInfo(soLogAttackInfo* info) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->workManage.setInt(info->_0, Instance::Work::Int_Attack_Serial_Id);
    v->workManage.setInt(info->_4, Instance::Work::Int_Attack_Kind);
}

// ---- Per frame passes -------------------------------------------------------------------------------------------------

// Items run the customizer after the StageObject pass (and the kinetic module before it).
void BaseItem::processMapCorrection() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->kinetic.onProcessMapCorrection(m_moduleAccesser);
    StageObject::processMapCorrection();
}

void BaseItem::processFixCamera() {
    m_customizer->onProcessFixCamera(this);
    StageObject::processFixCamera();
}

// The scale animation advances one step per rendered frame (counter 0..2) when it was requested.
void BaseItem::renderPre() {
    StageObject::renderPre();
    u8& counter = *(reinterpret_cast<u8*>(this) + 0x3D24);
    u8& requested = *(reinterpret_cast<u8*>(this) + 0x3D25);
    if (requested != 0) {
        counter++;
        if (counter > 2) {
            counter = 0;
        }
        requested = 0;
    }
    m_customizer->onRenderPre(this);
}

// The item's remaining life time ticks down while it lies on the ground (or is marked to vanish); it blinks (the scale
// animation counter) before it is gone. While not held, it also hides itself when it leaves the camera range.
void BaseItem::updateLifeTime() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    int statusKind = v->status.getStatusKind();
    *(reinterpret_cast<u8*>(this) + 0x3D25) = 0;
    int lifeTime = work->getInt(Instance::Work::Int_Life_Time);
    if (lifeTime > 0) {
        u32 vanish = work->isFlag(Instance::Work::Flag_Vanish);
        if (vanish != 0 && (v->intWork.at(8) & 0x4C00) == 0) {
            u32 landed = v->kinetic.isTouchDown(*reinterpret_cast<int*>(reinterpret_cast<u8*>(this) + 0x60));
            if (landed != 0) {
                int held = (moduleAccesser.getStatusModule().getStatusKind() == 2) ? 1 : v->link.isLink(Link::No_Have);
                landed = (held == 0);
            }
            if (landed == 0) {
                landed = work->isFlag(Instance::Work::Flag_Ground_Lost);
            }
            vanish = landed;
        }
        bool counts = true;
        u32 shifted = statusKind - 2;
        if (shifted <= 5 && ((1 << shifted) & 0x31) != 0) {
            counts = false;
        }
        if ((counts && itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6F, 0) == 1 &&
             lifeTime < itValueAccesserGlobal.getInt(&moduleAccesser, 0x59D9, 0)) ||
            work->isFlag(Instance::Work::Flag_Auto_Play_Lost_Effect)) {
            bool prev = *(reinterpret_cast<u8*>(this) + 0x3D24) != 0;
            if (vanish == 0 && !work->isFlag(Instance::Work::Flag_Auto_Play_Lost_Effect)) {
                *(reinterpret_cast<u8*>(this) + 0x3D24) = 1;
            } else {
                *(reinterpret_cast<u8*>(this) + 0x3D25) = 1;
            }
            // HYPOTHESIS: slot 0x224 of the StageObject vtable (vptr at 0x3C) takes the previous blink state.
            reinterpret_cast<ItemVtableHyp*>(this)->unk224(prev);
        }
        if (vanish != 0) {
            work->setInt(lifeTime - 1, Instance::Work::Int_Life_Time);
            if (lifeTime - 1 <= 0) {
                v->status.changeStatusRequest(Status::Lost, &moduleAccesser);
                return;
            }
        }
    }
    const s32* flags = &v->intWork.at(8);
    if ((*flags & 0xC00) != 0 && ((flags = &v->intWork.at(8)), true) &&
        ((*flags & 0x8000000) | (*flags & 0x4000)) == 0) {
        bool held = moduleAccesser.getStatusModule().getStatusKind() == 2 ? true : v->link.isLink(Link::No_Have);
        if (!held && moduleAccesser.getStatusModule().getStatusKind() != 6 &&
            *(reinterpret_cast<u8*>(this) + 0x3D26) == 0) {
            bool visible = true;
            cmCameraControllerHyp* camera = reinterpret_cast<cmCameraControllerHyp*>(CameraController::getInstance());
            if (camera != NULL) {
                Vec3f pos = v->posture.getPos();
                pos.m_x += *reinterpret_cast<float*>(reinterpret_cast<u8*>(this) + 0x28BC);
                pos.m_y += *reinterpret_cast<float*>(reinterpret_cast<u8*>(this) + 0x28C0);
                float postureScale = v->posture.getScale();
                float modelScale = embedded<soModelModuleImpl>(this, kModelModule).getScale();
                float scaled = *reinterpret_cast<float*>(reinterpret_cast<u8*>(this) + 0x28C8) * modelScale;
                float radius = scaled * postureScale * 1.25f + 25.0f;
                camera = reinterpret_cast<cmCameraControllerHyp*>(CameraController::getInstance());
                if (pos.m_x + radius < camera->left || pos.m_x - radius > camera->right ||
                    pos.m_y - radius > camera->top || pos.m_y + radius < camera->bottom) {
                    visible = false;
                }
            }
            if (visible != v->visibility.isVisible()) {
                bool sync = false;
                switch (m_kind) {
                case 0x67:
                case 0x6A:
                    sync = true;
                    break;
                default:
                    break;
                }
                v->visibility.setWhole(visible);
                embedded<soEffectModuleImpl>(this, 0x38CC)
                    .setSyncVisibility(visible ? *reinterpret_cast<bool*>(reinterpret_cast<u8*>(this) + 0x3D27) : sync);
            }
        }
    }
}

// An info window request restarts the item's anim cmd at the given frame (the same call requestAnimEvent makes).
void BaseItem::notifyEventInfoWindow(int frame) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->workManage.setInt(frame, Instance::Work::Int_Bound_Flag);
    v->animCmd.resetInterpreter2(0.0f, 5, &moduleAccesser, 1);
    v->animCmd.interpretCmd1(1.0f, 5, &moduleAccesser);
}

void BaseItem::requestAnimEvent(u32 frame) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->animCmd.resetInterpreter2(0.0f, 5, &moduleAccesser, frame);
    v->animCmd.interpretCmd1(static_cast<s32>(frame), 5, &moduleAccesser);
}

bool BaseItem::isSteal() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (m_kind == 0x53) {
        if (*(reinterpret_cast<u8*>(this) + kPickUpAreaRequested) != 0 && v->areaInstances.size() > 2) {
            return v->area.isEnableArea(2);
        }
        return false;
    }
    return false;
}

// Starts an interpolating scale animation on the given node; the lower end is the current scale unless a minimum is given.
void BaseItem::setScaleAnimation(float scaleMax, float scaleMin, int nodeIndex, int counterLimit) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModule& work = v->workManage;
    work.setInt(nodeIndex, Instance::Work::Int_Scale_Anim_Node_Index);
    work.setInt(Scale::Anim_Interpolate, Instance::Work::Int_Scale_Anim_Type);
    work.setInt(0, Instance::Work::Int_Scale_Anim_Counter);
    work.setInt(counterLimit, Instance::Work::Int_Scale_Anim_Counter_Limit);
    float low = work.getFloat(Instance::Work::Float_Scale_Anim_Now);
    if (scaleMin >= 0.0f) {
        low = scaleMin;
    }
    work.setFloat(low, Instance::Work::Float_Scale_Anim_Min);
    work.setFloat(scaleMax, Instance::Work::Float_Scale_Anim_Max);
}

// The scale of an item that was thrown or dropped by another item follows the owner's scale (or the scale of the link
// when the owner is carried), but only for items whose scale type says so.
void BaseItem::updateOwnerScale(BaseItem* owner) {
    ItemView* o = reinterpret_cast<ItemView*>(owner);
    if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1 &&
        itValueAccesserGlobal.getInt(&owner->moduleAccesser, 0x5B6D, 0) == 1) {
        float scale;
        if (itValueAccesserGlobal.getInt(&owner->moduleAccesser, 0x5B6D, 0) == 1) {
            int held;
            if (owner->moduleAccesser.getStatusModule().getStatusKind() == 2) {
                held = 1;
            } else {
                held = o->link.isLink(Link::No_Have);
            }
            if (held != 0) {
                scale = o->link.getLinkScale();
            } else {
                scale = o->posture.getOwnerScale();
            }
        } else {
            scale = 1.0f;
        }
        setOwnerScale(scale);
    }
}

void BaseItem::setOwnerScale(float scale) {
    reinterpret_cast<ItemView*>(this)->posture.setOwnerScale(scale);
    reinterpret_cast<ItemVtableHypB4*>(this)->unkB4();
}

// Tells the parent of the item (link 5) that it was touched by this item, at the given position. When nobody
// accepted the touch the "touch" work flag is cleared again.
bool BaseItem::sendTouchMessage(int taskId, const Vec3f* pos, float power) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->link.link(Link::No_Touch, taskId);
    soLinkTouchItemEventArgs args(this, const_cast<Vec3f&>(*pos), power, false);
    v->link.sendEventParents(Link::No_Touch, args);
    if (v->link.isLink(Link::No_Touch)) {
        v->link.unlink(Link::No_Touch);
    }
    if (!args.m_0x1C) {
        v->workManage.offFlag(0x22000005);
    }
    return args.m_0x1C;
}

float BaseItem::getAttackPower(int index) {
    return reinterpret_cast<ItemView*>(this)->attack.getPower(index, false);
}

void BaseItem::addSpeed(Vec3f* speed, bool unk) {
    reinterpret_cast<ItemView*>(this)->kinetic.addSpeed(speed, unk, &moduleAccesser);
}

void BaseItem::setGlowAttack(int glowAttack) {
    reinterpret_cast<soGlowModuleHyp*>(moduleAccesser.m_enumerationStart->m_glowModule)->setGlowAttack(glowAttack);
}

int BaseItem::getGlowAttack() {
    return reinterpret_cast<soGlowModuleHyp*>(moduleAccesser.m_enumerationStart->m_glowModule)->getGlowAttack();
}

void BaseItem::setSafePos(Vec2f* pos) {
    reinterpret_cast<ItemView*>(this)->ground.setShapeSafePos(pos, 0);
}

int BaseItem::getTrait() {
    return reinterpret_cast<ItemView*>(this)->intWork.at(8);
}

template <class T>
inline T* castTask(u32 taskId) {
    if (taskId == 0xFFFFFFFF) {
        return NULL;
    }
    gfTask* task = gfTask::getTask(taskId);
    if (task != NULL) {
        return dynamic_cast<T*>(task);
    }
    return NULL;
}

BaseItem* BaseItem::getCreaterItem() {
    if (static_cast<u32>(m_createOwnerTaskId) == 0xFFFFFFFF) {
        return NULL;
    }
    // The inlined task cast checks the id again; a volatile reload keeps that second test.
    u32 id = *reinterpret_cast<volatile u32*>(&m_createOwnerTaskId);
    return castTask<BaseItem>(id);
}

// HYPOTHESIS: the item's motion module sits at 0xC08.
void BaseItem::changeMotion(int motionKind, bool keepFrame) {
    soMotionChangeParam param;
    float frame = keepFrame == true ? embedded<soMotionModule>(this, 0xC08).getFrame() : 0.0f;
    param.m_kind = motionKind;
    param.m_frame = frame;
    param.m_rate = 1.0f;
    param._12 = 0;
    param._13 = 0;
    param._14 = keepFrame;
    param._15 = 0;
    embedded<soMotionModule>(this, 0xC08).changeMotionRequest(&param);
}

// Hides or shows the item; the effects follow it unless the "sync visibility" flag is off. The Force variant also
// pauses the effects while the item is hidden.
void BaseItem::setVisibilityWhole(u8 visible) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->visibility.setWhole(visible);
    u32 synced = v->effect.isSyncVisibility();
    volatile u8* syncFlag = reinterpret_cast<u8*>(this) + 0x3D27;
    if (*syncFlag != synced) {
        reinterpret_cast<EffectByteArgs*>(&v->effect)->setSyncVisibility(*syncFlag);
        EffectByteArgs* fx = reinterpret_cast<EffectByteArgs*>(&v->effect);
        int whole = 1;
        if (*syncFlag != 0) {
            whole = visible;
        }
        fx->setWhole(whole);
    }
    if (*(reinterpret_cast<u8*>(this) + 0x3D26) != 0) {
        v->effect.reqPause(false);
        *(reinterpret_cast<u8*>(this) + 0x3D26) = 0;
    }
}

void BaseItem::setVisibilityWholeForce(u8 visible) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->visibility.setWhole(visible);
    if (v->effect.isSyncVisibility() != 1) {
        v->effect.setSyncVisibility(true);
        reinterpret_cast<EffectByteArgs*>(&v->effect)->setWhole(visible);
    }
    bool hidden = visible == 0;
    *reinterpret_cast<bool*>(reinterpret_cast<u8*>(this) + 0x3D26) = hidden;
    v->effect.reqPause(hidden);
}

float BaseItem::getLinkOwnerScale() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1) {
        int held;
        if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
            held = 1;
        } else {
            held = v->link.isLink(Link::No_Have);
        }
        if (held != 0) {
            return v->link.getLinkScale();
        }
        return v->posture.getOwnerScale();
    }
    return 1.0f;
}

Vec3f BaseItem::getHavedParentSafePos() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int held;
    if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
        held = 1;
    } else {
        held = v->link.isLink(Link::No_Have);
    }
    if (held != 0) {
        Vec2f center = v->link.getParentShapeCenterPos(Link::No_Have);
        return Vec3f(center, 0.0f);
    }
    return v->posture.getPos();
}

void BaseItem::setRenderPriority(u8 priority) {
    nw4r::g3d::ScnMdl* model = embedded<soModelModuleImpl>(this, kModelModule).getScnMdl(false);
    if (model != NULL) {
        if (m_customizer->onGetLayerType(this) >= 3) {
            model->SetPriorityDrawXlu(priority);
            model->SetPriorityDrawOpa(priority);
        } else {
            model->SetPriorityDrawOpa(priority);
        }
    }
}

// Collects the fighters (and their sub fighters) the item may interact with; flag 1 leaves out the fighters of the item's own team.
int BaseItem::enumFighter(StageObject** out, u32 flags) {
    ftManager* manager = g_ftManager;
    int team = -1;
    if ((flags & 1) != 0) {
        team = embedded<soTeamModule>(this, kTeamModule).getTeam()->getNo();
    }
    StageObject* fighters[2];
    int entryIds[12];
    // HYPOTHESIS: the argument of enumEntryId is really the array that receives the entry ids.
    int entryCount = manager->enumEntryId(reinterpret_cast<int>(entryIds));
    int added = 0;
    for (int i = 0; i < entryCount; i++) {
        int entryId = entryIds[i];
        fighters[0] = manager->getFighter(entryId, -1);
        fighters[1] = manager->getSubFighter(entryId);
        if (team == -1 || manager->getTeam(entryId, true, true) != team) {
            for (u32 j = 0; j < 2; j++) {
                StageObject* fighter = fighters[j];
                if (fighter != NULL && soExternalValueAccesser::getSituationKind(fighter) != Situation_Outfield &&
                    m_customizer->onEnumFighter(this, reinterpret_cast<Fighter*>(fighter))) {
                    *out = fighter;
                    out++;
                    added++;
                }
            }
        }
    }
    return added;
}

// How the item reacts when its attack hits a shield (the mode comes from the item parameters): knocked away in the
// Lost/status 6 or 7 cases, bounced back off the shield or, in the air, bounced on the ground.
bool BaseItem::onShield() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    int mode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B73, 0);
    if (mode == 1) {
        v->status.changeStatusRequest(6, &moduleAccesser);
        return true;
    } else if (mode == 2) {
        v->status.changeStatusRequest(7, &moduleAccesser);
        return true;
    } else if (*(reinterpret_cast<u8*>(this) + 0x2130) != 0) {
        work->offFlag(0x22000003);
        float reflectX, reflectY;
        reflectY = *reinterpret_cast<float*>(reinterpret_cast<u8*>(this) + 0x212C);
        reflectX = *reinterpret_cast<float*>(reinterpret_cast<u8*>(this) + 0x2128);
        Vec3f reflect;
        reflect.m_x = reflectX;
        reflect.m_y = reflectY;
        reflect.m_z = 0.0f;
        soKineticEnergy::AttributeFlag attr(1);
        v->kinetic.reflectSpeed(&reflect, attr);
        return true;
    } else {
        if (mode == 3 && moduleAccesser.getSituationModule().getKind() != 0) {
            work->offFlag(0x22000003);
            v->kinetic.characterBound(&moduleAccesser, false);
            return true;
        }
        return false;
    }
}

// Targets the stage object with the given task id (-1 clears the target): its position is remembered in the work module.
void BaseItem::setTarget(int taskId) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    if (v->link.isLink(Link::No_Target)) {
        v->link.unlink(Link::No_Target);
    }
    if (static_cast<u32>(taskId) == 0xFFFFFFFF) {
        work->offFlag(Instance::Work::Flag_Target_Found);
    } else {
        StageObject* target = castTask<StageObject>(taskId);
        if (target != NULL) {
            Vec3f pos = soExternalValueAccesser::getPos(target);
            work->onFlag(Instance::Work::Flag_Target_Found);
            work->setInt(taskId, Instance::Work::Int_Target_Task_Id);
            work->setFloat(pos.m_x, Instance::Work::Float_Target_Pos_X);
            work->setFloat(pos.m_y, Instance::Work::Float_Target_Pos_Y);
            if (static_cast<u32>(taskId) != 0xFFFFFFFF) {
                v->link.link(Link::No_Target, taskId);
            }
        }
    }
}

// Attaches the item to a model node of another object (e.g. a fighter's hand): the link number 3 is the held link.
bool BaseItem::setModelConstraint(int taskId, int targetNode, int node) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (static_cast<u32>(taskId) == 0xFFFFFFFF || static_cast<u32>(targetNode) == 0xFFFFFFFF || static_cast<u32>(node) == 0xFFFFFFFF) {
        return false;
    }
    v->link.removeModelConstraint(true);
    if (v->link.isLink(Link::No_Have)) {
        v->link.unlink(Link::No_Have);
    }
    if (!v->link.link(Link::No_Have, taskId)) {
        return false;
    }
    if (m_customizer->isConstraintHave(this)) {
        v->link.setModelConstraintPosOrt(Link::No_Have, node, targetNode, 3, true);
        if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1) {
            v->posture.setOwnerScale(1.0f);
            v->link.setAttribute(Link::No_Have, soLinkConnection::Attribute_Reference_Parent_Scale, true);
        }
    }
    return true;
}

float BaseItem::getParam(itValueAccesser::ParamFloat param) {
    return itValueAccesserGlobal.getFloat(&moduleAccesser, param, 0);
}

int BaseItem::getParam(itValueAccesser::ParamInt param) {
    return itValueAccesserGlobal.getInt(&moduleAccesser, param, 0);
}

// A parameter id says where it lives: the high nibble 1 or 2 means a work value (nibble below: 0 int, 1 float), ids
// below 1999 / 20000 are float parameters of the common / item tables and the rest are ints. getParamFloat and
// getParamInt convert between the two kinds. MATCH-ONLY: the original expands each into the other three levels deep, so
// the levels are spelled out as inline helpers.
#define IT_PARAM_IS_WORK(param) ((param) >> 28 != 0 && (param) >> 28 < 3)
#define IT_PARAM_FLOAT(NAME, ELSE)                                                                  \
    static inline float NAME(BaseItem* item, u32 param) {                                           \
        ItemView* v = reinterpret_cast<ItemView*>(item);                                            \
        int kind = param >> 28;                                                                     \
        bool isWork = false;                                                                        \
        if (kind > 0 && kind < 3) {                                                                 \
            isWork = true;                                                                          \
        }                                                                                           \
        if (isWork) {                                                                               \
            if (static_cast<int>((param >> 24) & 0xF) == 0) {                                       \
                return v->workManage.getInt(param);                                                 \
            }                                                                                       \
            return v->workManage.getFloat(param);                                                   \
        } else if (static_cast<int>(param) > 19999) {                                               \
            return ELSE;                                                                            \
        } else if (static_cast<int>(param) < 1999) {                                                \
            return itValueAccesserGlobal.getCommonFloat((reinterpret_cast<soModuleAccesser*>(reinterpret_cast<u8*>(item) + 0xCC)), param, 0); \
        }                                                                                           \
        return itValueAccesserGlobal.getFloat((reinterpret_cast<soModuleAccesser*>(reinterpret_cast<u8*>(item) + 0xCC)), param, 0); \
    }
#define IT_PARAM_INT(NAME, ELSE)                                                                   \
    static inline int NAME(BaseItem* item, u32 param) {                                            \
        ItemView* v = reinterpret_cast<ItemView*>(item);                                           \
        int kind = param >> 28;                                                                    \
        bool isWork = false;                                                                       \
        if (kind > 0 && kind < 3) {                                                               \
            isWork = true;                                                                         \
        }                                                                                          \
        if (isWork) {                                                                              \
            if (static_cast<int>((param >> 24) & 0xF) == 1) {                                                      \
                return static_cast<int>(v->workManage.getFloat(param));                            \
            }                                                                                      \
            return v->workManage.getInt(param);                                                    \
        } else if (static_cast<int>(param) < 19999) {                                              \
            return static_cast<int>(ELSE);                                                         \
        } else if (static_cast<int>(param) < 21999) {                                              \
            return itValueAccesserGlobal.getCommonInt((reinterpret_cast<soModuleAccesser*>(reinterpret_cast<u8*>(item) + 0xCC)), param, 0);            \
        }                                                                                          \
        return itValueAccesserGlobal.getInt((reinterpret_cast<soModuleAccesser*>(reinterpret_cast<u8*>(item) + 0xCC)), param, 0);                      \
    }

IT_PARAM_FLOAT(paramFloatC, item->getParamInt(param))
IT_PARAM_INT(paramIntB, paramFloatC(item, param))
IT_PARAM_FLOAT(paramFloatB, paramIntB(item, param))
IT_PARAM_INT(paramIntA, paramFloatB(item, param))
IT_PARAM_FLOAT(paramFloatA, paramIntA(item, param))

float BaseItem::getParamFloat(u32 param) {
    return paramFloatA(this, param);
}

IT_PARAM_FLOAT(paramFloatY, item->getParamInt(param))
IT_PARAM_INT(paramIntY, paramFloatY(item, param))
IT_PARAM_FLOAT(paramFloatX, paramIntY(item, param))

int BaseItem::getParamInt(u32 param) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int kind = param >> 28;
    bool isWork = false;
    if (kind > 0 && kind < 3) {
        isWork = true;
    }
    if (isWork) {
        if (static_cast<int>((param >> 24) & 0xF) == 1) {
            return static_cast<int>(v->workManage.getFloat(param));
        }
        return v->workManage.getInt(param);
    } else if (static_cast<int>(param) < 19999) {
        return static_cast<int>(paramFloatX(this, param));
    } else if (static_cast<int>(param) < 21999) {
        return itValueAccesserGlobal.getCommonInt(&moduleAccesser, param, 0);
    }
    return itValueAccesserGlobal.getInt(&moduleAccesser, param, 0);
}

// Prepares a throw: the customizer may change facing, speed, spin and attack power before they reach the modules.
void BaseItem::setupThrowAttack(float lr, float powerMulStatus, const Vec3f* direction) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    Vec3f spin;
    spin.m_x = 0.0f;
    spin.m_y = 0.0f;
    spin.m_z = 0.0f;
    if (m_customizer->isUseThrowRotParam(this)) {
        spin.m_x = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
        spin.m_y = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
        spin.m_z = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
        if (direction->m_x < 0.0f) {
            Vec3fScale(&spin, &spin, -1.0f);
        }
    }
    float speedMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4A, 0);
    float outLr = lr;
    float outPower = powerMulStatus;
    Vec3f speed = *direction * speedMul;
    bool unk = true;
    m_customizer->onThrowAttack(this, lr, &outLr, &speed, &spin, &outPower, &unk);
    v->attack.setPowerMulStatus(outPower);
    v->posture.setLr(outLr);
    v->kinetic.setThrowParam(&speed, &spin, &moduleAccesser, unk);
}

void BaseItem::throwAttack(float lr, Vec3f* velocity, float powerMulStatus) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    setupThrowAttack(lr, powerMulStatus, velocity);
    Vec2f speed;
    speed.m_x = velocity->m_x;
    speed.m_y = velocity->m_y;
    v->workManage.setInt(0, 0x1000001C);
    v->status.changeStatusRequest(5, &moduleAccesser);
    if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
        v->workManage.onFlag(0x22000000);
        if (v->workManage.isFlag(0x22000000) &&
            (v->intWork.at(8) & 0x4C00) == 0) {
            Vec2f arg;
            float y = speed.m_y;
            float x = speed.m_x;
            arg.m_y = y;
            arg.m_x = x;
            v->attack.setSpeed(&arg);
            v->attack.setSpeedPowerAdd(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
            v->attack.setSpeedPowerMul(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
        }
    }
}

void BaseItem::throwAttack(float lr, Vec3f* position, Vec3f* velocity, float powerMulStatus) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->posture.setPos(position);
    setupThrowAttack(lr, powerMulStatus, velocity);
    removeModelConstraint(&moduleAccesser, 5, false);
    Vec2f speed;
    speed.m_x = velocity->m_x;
    speed.m_y = velocity->m_y;
    v->workManage.setInt(0, 0x1000001C);
    v->status.changeStatusRequest(5, &moduleAccesser);
    if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
        v->workManage.onFlag(0x22000000);
        if (v->workManage.isFlag(0x22000000) &&
            (v->intWork.at(8) & 0x4C00) == 0) {
            Vec2f arg;
            float y = speed.m_y;
            float x = speed.m_x;
            arg.m_y = y;
            arg.m_x = x;
            v->attack.setSpeed(&arg);
            v->attack.setSpeedPowerAdd(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
            v->attack.setSpeedPowerMul(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
        }
    }
}

// Drops the item with the given velocity: like a throw, but the item goes into the Fall status (3) and, when moving
// fast enough, spins according to the throw parameters.

void BaseItem::fall(Vec3f* velocity, float lr) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    Vec3f spin(0.0f, 0.0f, 0.0f);
    if (m_customizer->isUseThrowRotParam(this)) {
        float lengthSquared = velocity->m_z * velocity->m_z + (velocity->m_x * velocity->m_x + velocity->m_y * velocity->m_y);
        double absolute = __fabs(lengthSquared);
        float magnitude = absolute;
        float length;
        if (magnitude <= 1.17549435e-38f) {
            length = 0.0f;
        } else {
            length = lengthSquared * rsqrtf(lengthSquared);
        }
        if (length >= 0.5f) {
            spin.m_x = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
            spin.m_y = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
            spin.m_z = -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
            if (velocity->m_x < 0.0f) {
                Vec3fScale(&spin, &spin, -1.0f);
            }
        }
    }
    float speedMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4A, 0);
    Vec3f speed = *velocity * speedMul;
    v->posture.setLr(lr);
    v->kinetic.setThrowParam(&speed, &spin, &moduleAccesser, true);
    v->status.changeStatusRequest(3, &moduleAccesser);
    v->workManage.onFlag(0x22000000);
    if (v->workManage.isFlag(0x22000000) &&
        (v->intWork.at(8) & 0x4C00) == 0) {
        float speedX = velocity->m_x;
        float speedY = velocity->m_y;
        Vec2f arg;
        arg.m_y = speedY;
        arg.m_x = speedX;
        v->attack.setSpeed(&arg);
        v->attack.setSpeedPowerAdd(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
        v->attack.setSpeedPowerMul(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
    }
}

// Plays the lost animation command group that fits how the item is lost, and its sound.
void BaseItem::reqLostEffect() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int group = -1;
    const s32* flagsPtr = &v->intWork.at(8);
    u32 flags = *flagsPtr;
    if ((flags & 0x4000) == 0) {
        if ((flags & 0x800) != 0) {
            group = 3;
        } else {
            group = 2;
            if ((flags & 0x400) != 0) {
                group = 4;
            }
        }
    }
    if (group != -1) {
        v->animCmd.resetInterpreter2(0.0f, 4, &moduleAccesser, group);
        v->animCmd.interpretCmd1(group, 4, &moduleAccesser);
    }
    int soundId = v->workManage.getInt(0x1000001B);
    if (soundId != 0) {
        embedded<soSoundModule>(this, kSoundModule).playSE(static_cast<SndID>(soundId), false, true, 0);
    }
}

// Pops the item out at the position: a random upward and sideways speed scaled by the item parameters (the mode picks
// how much of it is used), plus the spin from the throw parameters.
void BaseItem::appear(Vec3f* position, int mode, float speed) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    v->posture.setPos(position);
    Vec3f vel;
    vel.m_y = randaf() + 1.5f;
    vel.m_x = 0.0f;
    vel.m_z = 0.0f;
    float xSpeed = (0.0f == speed) ? randaf() : speed;
    vel.m_x = xSpeed;
    float limit = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD50, 0) * 30.0f;
    if (limit > itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD51, 0)) {
        limit = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD51, 0);
    }
    limit *= 0.4f;
    float horizontal = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6B, 0) * 100.0f;
    if (horizontal > 1.0f) {
        horizontal = 1.0f;
    }
    horizontal *= 0.7f * limit + 0.3f;
    vel.m_x = vel.m_x * (horizontal * 0.8f + 0.2f);
    vel.m_y = vel.m_y * (limit * 0.8f + 0.2f);
    switch (mode) {
    case 0:
        vel.m_x = 0.0f;
        vel.m_y = 0.0f;
        break;
    case 1:
        vel.m_y = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD52, 0);
        break;
    case 2:
        vel.m_y = 0.0f;
        position->m_y = position->m_y - 15.0f;
        break;
    case 3:
        vel.m_y = (randaf() * 0.7f * vel.m_y);
        break;
    }
    if ((v->intWork.at(8) & 0x800) != 0) {
        vel.m_x = 0.0f;
    }
    v->kinetic.addSpeed(&vel, &moduleAccesser);
    float spinZ = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
    float spinY = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
    float spinX = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
    Vec3f spin;
    spin.m_x = spinX;
    spin.m_y = spinY;
    spin.m_z = spinZ;
    float spinMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4F, 0);
    Vec3fScale(&spin, &spin, spinMul);
    v->kinetic.addRotation(&spin, &moduleAccesser);
    v->workManage.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DC, 0), 0x1000000A);
    v->hit.setWhole(2, 0);
    if (v->areaInstances.size() > 2) {
        v->area.enableArea(2, false, -1);
    }
}

// The same pop-out for a given rate along an existing speed (used when the speed was already decided).
void BaseItem::appear1(float rate, Vec3f* speed) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    float gravity = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD50, 0);
    float zero = 0.0f;
    if (gravity > zero) {
        float launch = 2.0f * speed->m_y;
        speed->m_y = mtSqrtf(launch * gravity);
    } else {
        speed->m_y = zero;
    }
    float limit = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD50, 0) * 30.0f;
    if (limit > itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD51, 0)) {
        limit = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD51, 0);
    }
    limit *= 0.4f;
    float horizontal = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6B, 0) * 100.0f;
    if (horizontal > 1.0f) {
        horizontal = 1.0f;
    }
    horizontal *= 0.7f * limit + 0.3f;
    float rest = 1.0f - rate;
    if (rest < 0.0f) {
        rest = 0.0f;
    }
    speed->m_x = speed->m_x * (rest + horizontal * rate);
    if ((v->intWork.at(8) & 0x800) != 0) {
        speed->m_x = 0.0f;
    }
    v->kinetic.addSpeed(speed, &moduleAccesser);
    float spinZ = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
    float spinY = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
    float spinX = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
    Vec3f spin;
    spin.m_x = spinX;
    spin.m_y = spinY;
    spin.m_z = spinZ;
    float spinMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4F, 0);
    Vec3fScale(&spin, &spin, spinMul);
    v->kinetic.addRotation(&spin, &moduleAccesser);
    v->workManage.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DC, 0), 0x1000000A);
    v->hit.setWhole(2, 0);
    if (v->areaInstances.size() > 2) {
        v->area.enableArea(2, false, -1);
    }
}

// Links the item to its team owner (link number 6): the owner's article attack power multiplier and glow attack are taken over.
static inline void linkTeamOwner(BaseItem* item, int ownerTaskId) {
    ItemView* v = reinterpret_cast<ItemView*>(item);
    if (v->link.isLink(6)) {
        v->link.unlink(6);
    }
    v->link.link(6, ownerTaskId);
    if (v->link.isLink(6)) {
        float powerMul = item->m_moduleAccesser->getLinkModule().getOwnerAttackPowerMulArticle(6);
        item->m_moduleAccesser->getCollisionAttackModule().setPowerMul2nd(powerMul);
        if (v->link.isParentGlow(6)) {
            int glowAttack = v->link.getParentWeaponGlowAttack(6);
            embedded<soGlowModuleHyp>(item, 0x2488).setGlowAttack(glowAttack);
            v->link.setAttribute(6, static_cast<soLinkConnection::Attribute>(10), true);
        }
    }
}

void BaseItem::setTeamOwnerTaskId(int taskId) {
    embedded<soTeamModule>(this, kTeamModule).setTeamOwnerId(taskId);
    linkTeamOwner(this, taskId);
}

// Takes over the team and the team owner of another item.
void BaseItem::setTeamOwnerTaskId(BaseItem* other) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    ItemView* o = reinterpret_cast<ItemView*>(other);
    int ownerTaskId = o->team.getTeamOwnerId();
    int otherTeamNo = o->team.getTeam()->getNo();
    int hitTeamNo = v->team.getHitTeam()->getNo();
    int teamNo = v->team.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        v->team.setHitTeam(otherTeamNo);
    }
    v->team.setTeam(otherTeamNo, true);
    v->team.setTeamOwnerId(ownerTaskId);
    linkTeamOwner(this, ownerTaskId);
}

// A fighter picks the item up: it is attached to the given node of the owner (mode: the node index, -1 for the first),
// and the item takes over the owner's team. The haved log remembers which player held it.
void BaseItem::have(int taskId, int node, int playerIndex) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    bool taken = m_customizer->onHave(this, taskId);
    int result = 0;
    if (static_cast<u32>(taskId) != 0xFFFFFFFF) {
        u32 nodeIndex = v->workManage.getInt(Instance::Work::Int_Have_Node_Index);
        u32 nodeCount = moduleAccesser.getModelModule().getNodeNum();
        if (nodeIndex < nodeCount) {
            if (static_cast<u32>(node) == 0xFFFFFFFF) {
                node = 0;
            }
            result = setModelConstraint(taskId, node, nodeIndex);
            if (result != 0) {
                if (taken) {
                    v->team.setTeamOwnerId(taskId);
                    linkTeamOwner(this, taskId);
                    reinterpret_cast<ItemVtableHyp*>(this)->unk254();
                    if (playerIndex >= 0) {
                        u8& log = *(reinterpret_cast<u8*>(this) + 0x8D4);
                        log |= 1 << playerIndex;
                    }
                }
                if (m_customizer->isReferenceControlerHave(this)) {
                    v->link.setAttribute(Link::No_Have, static_cast<soLinkConnection::Attribute>(4), true);
                }
                if (m_kind == 0x53) {
                    v->posture.setLr(v->link.getParentLr(Link::No_Have));
                }
            }
        }
    } else {
        result = 1;
    }
    if (result != 0) {
        reinterpret_cast<ItemVtableHyp*>(this)->unk224(true);
        *(reinterpret_cast<u8*>(this) + 0x3D24) = 1;
        v->status.changeStatusRequest(2, &moduleAccesser);
    }
}

// The status changed: the camera subjects, the pick up areas and the hit state follow (a held item is not a camera subject
// of its own), the throw power starts or ends, and the player who threw a capsule or the like gets the credit.
void BaseItem::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* accesser) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    m_15672 = -1;
    m_15676 = -1;
    m_15681 = 0;
    if (moduleAccesser.getStatusModule().getStatusKind() != Status::Have && work->getInt(0x1000000A) > 0) {
        v->hit.setWhole(2, 0);
        if (v->areaInstances.size() > 2) {
            v->area.enableArea(2, false, -1);
        }
    }
    if (work->isFlag(0x12000005)) {
        accesser->getSituationModule().setKind(static_cast<SituationKind>(2), false);
    }
    m_customizer->onNotifyEventChangeStatus(this, statusKind, prevStatusKind, const_cast<soStatusData*>(statusData), accesser);
    v->physics.set2ndDefault();
    if (prevStatusKind != statusKind) {
        if (prevStatusKind == Status::Have) {
            work->offFlag(0x12000009);
            u32 activeState;
            int priority;
            int advPriority;
            int cameraType = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B70, 0);
            switch (cameraType) {
                case 1:
                case 3:
                    activeState = 0;
                    priority = 0;
                    advPriority = 0;
                    if (cameraType == 3) {
                        advPriority = 2;
                    }
                    break;
                case 2:
                case 4:
                    activeState = 2;
                    priority = 0;
                    advPriority = 0;
                    if (cameraType == 4) {
                        advPriority = 2;
                    }
                    break;
                case 0:
                default:
                    activeState = 1;
                    priority = 0;
                    advPriority = 0;
                    break;
            }
            for (int i = 0; i < v->cameraSubjects.size(); i++) {
                v->cameraSubjects.at(i).m_activeState = activeState;
                v->cameraSubjects.at(i).setPri(priority);
                v->cameraSubjects.at(i).setAdvPri(advPriority);
            }
            for (int i = 0; i < v->areaInstances.size(); i++) {
                if (i != 1) {
                    if (i == 2) {
                        embedded<bool>(this, kPickUpAreaRequested) = true;
                    }
                    v->area.enableArea(i, true, -1);
                }
            }
            v->ground.setGrCollisionMode(true);
        } else if (statusKind == Status::Have) {
            work->setInt(0, 0x10000017);
            embedded<bool>(this, kPickUpAreaRequested) = false;
            for (int i = 0; i < v->areaInstances.size(); i++) {
                v->area.enableArea(i, false, -1);
            }
            for (int i = 0; i < v->cameraSubjects.size(); i++) {
                v->cameraSubjects.at(i).m_activeState = 1;
            }
            v->ground.setGrCollisionMode(false);
            if (v->link.isLink(Link::No_Have)) {
                int visibility = v->link.getParentAttachItemVisibility(Link::No_Have);
                if (m_kind != Item_Assist_Metroid) {
                    setVisibilityWhole(visibility);
                }
            }
            v->reflectCount = 0;
            embedded<soReflectModuleImpl>(this, kReflectModule).setAttackMul(1.0f);
            reinterpret_cast<ItemVtableHypB4*>(this)->unkB4();
        }
        if (static_cast<u32>(statusKind - Status::Lost) <= 1) {
            if (prevStatusKind == 5 && statusKind == 7 && work->getInt(0x1000001C) > 0) {
                work->onFlag(0x22000000);
                v->attack.setSpeedPowerAdd(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
                v->attack.setSpeedPowerMul(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
            }
            v->hit.setWhole(3, 0);
            setPickUpAreaRequest(false);
            setVisibilityWhole(true);
            if (statusKind == 7) {
                switch (m_kind) {
                    case Item_PokeBall:
                        intrudeLogAttackInfo(v->team.getTeamOwnerId(), 0x6B);
                        break;
                    case Item_AssistTrophy:
                        intrudeLogAttackInfo(v->team.getTeamOwnerId(), 0x6C);
                        break;
                    default:
                        if ((v->intWork.at(8) & 0x8000) != 0) {
                            intrudeLogAttackInfo(v->team.getTeamOwnerId(), 0x6D);
                        }
                        break;
                }
            }
        }
        if (prevStatusKind == 5) {
            work->setInt(-1, 0x1000001C);
            if (!v->workManage.isFlag(0x22000000) && (v->intWork.at(8) & 0x10000F) != 0) {
                v->attack.setSpeedPowerAdd(0.0f);
                v->attack.setSpeedPowerMul(0.0f);
                v->attack.setPowerMul(1.0f);
            }
        }
        if (statusKind == Status::Lost) {
            reqLostEffect();
        }
    }
}

// The item's attack hit something: the strongest hit of the frame is remembered; off a shield the direction the item
// bounces in is worked out. A hit that is only a rebound of two attacks ends here, everything else causes hit stop.
void BaseItem::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* accesser) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (power > m_strongestAttackPower) {
        m_strongestAttackPower = power;
        m_attackHitTaskId = collisionLog->m_taskId;
    } else if (static_cast<u32>(m_attackHitTaskId) == 0xFFFFFFFF) {
        m_attackHitTaskId = collisionLog->m_taskId;
    }
    switch (collisionLog->m_kind) {
        case 1:
            break;
        case 2:
            v->isShieldNormalValid = false;
            if (m_moduleAccesser->getSituationModule().getKind() == 2) {
                soCollisionAttackModule& attack = m_moduleAccesser->getCollisionAttackModule();
                if (attack.getData(collisionLog->m_damageIndex, false)->m_shapeType == 0) {
                    soCollisionShieldModule* shield = soExternalValueAccesser::getCollisionShieldModule(
                        dynamic_cast<StageObject*>(gfTask::getTask(collisionLog->m_taskId)));
                    if (shield->isHop(collisionLog->_35) == true) {
                        float cosAngle;
                        float angle = 0.017453292f * shield->getHopAngle(collisionLog->_35);
                        cosAngle = cos(angle);
                        v->shieldNormal.m_x = cosAngle * shield->getLR(0);
                        v->shieldNormal.m_y = static_cast<float>(sin(angle));
                        v->isShieldNormalValid = true;
                    } else {
                        Vec3f center = shield->getCenterPos(collisionLog->m_collsionIndex, collisionLog->_35);
                        Vec3f hitPos;
                        hitPos.m_x = collisionLog->m_pos.m_x;
                        hitPos.m_y = collisionLog->m_pos.m_y;
                        hitPos.m_z = collisionLog->m_pos.m_z;
                        Vec2f normal;
                        normal.m_x = hitPos.m_x - center.m_x;
                        normal.m_y = hitPos.m_y - center.m_y;
                        float length = normal.length();
                        if (length > 0.00001f) {
                            normal *= 1.0f / length;
                            Vec2f speed = attack.getSpeed();
                            if (57.29578f * normal.angle(&speed) < 135.0f) {
                                v->shieldNormal.m_x = normal.m_x;
                                v->shieldNormal.m_y = normal.m_y;
                                v->isShieldNormalValid = true;
                            }
                        }
                    }
                }
            }
            break;
        case 0:
            if (moduleAccesser.getStatusModule().getStatusKind() == 5 || (v->intWork.at(8) & 0x4000) != 0) {
                gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
                    static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
                if (task != NULL) {
                    float reboundX = 0.0f;
                    float reboundY = 0.0f;
                    if (!accesser->getCollisionAttackModule().checkRebound(accesser, &dynamic_cast<StageObject&>(*task), collisionLog, power,
                                                                          &reboundX, &reboundY)) {
                        return;
                    }
                }
            }
            break;
    }
    int hitStop = soDamageUtilActor::calcHitStopFrame(accesser, power, 1.0f, 1.0f,
                                                     v->attack.getData(collisionLog->m_damageIndex, collisionLog->m_isAbsolute), 0);
    if (m_hitStopFrames < hitStop) {
        m_hitStopFrames = hitStop;
    }
}

// The item breaks open: what it contains is drawn from the common item sheet and created at the given offset from the item.
// The sheet is loaded in steps, one per call. A peanut hands its scale to what it creates, and at most four seeds of the
// same owner are kept.
void BaseItem::lotCreate(itGenId genId, const Vec2f* offset) {
    itGenSheetKind sheet(static_cast<Stages::srStageKind>(0xFF), 0);
    if (!itManager::getInstance()->isCompItemGenArchive(sheet)) {
        itManager::getInstance()->preloadItemGenArchive(sheet, 0);
    } else if (!itManager::getInstance()->isCompItemKindArchiveFromGenArchive(sheet)) {
        itManager::getInstance()->preloadItemKindArchiveFromGenArchive(sheet, 2);
    } else {
        ItemView* v = reinterpret_cast<ItemView*>(this);
        soWorkManageModuleImpl* work = &v->workManage;
        int createOwnerTaskId = m_createOwnerTaskId;
        int ownerTaskId = -1;
        Vec2f center = v->ground.getCenterPos(0);
        Vec3f pos;
        pos.m_y = center.m_y + offset->m_y;
        pos.m_x = center.m_x + offset->m_x;
        pos.m_z = 0.0f;
        if (m_kind == Item_PokeBall || m_kind == Item_AssistTrophy) {
            ownerTaskId = v->team.getTeamOwnerId();
        }
        if (m_kind == Item_DiddyKong_Peanut) {
            soArrayVector<BaseItem*, 10> items;
            if (itManager::getInstance()->safeLotCreateItem(&items, sheet, genId, &Vec3f(center, 0.0f), &pos,
                                                            createOwnerTaskId, ownerTaskId, m_lotCreateKind) == 3) {
                for (int i = 0; i < items.size(); i++) {
                    float scale = v->posture.getOwnerScale();
                    BaseItem* item = items.at(i);
                    reinterpret_cast<ItemView*>(item)->posture.setOwnerScale(scale);
                    reinterpret_cast<ItemVtableHypB4*>(item)->unkB4();
                }
                int i;
                int excess = itManager::getInstance()->getItemNum(Item_DiddyKong_Peanut_Seed, 0, createOwnerTaskId, -1) - 4;
                for (i = 0; i < excess; i++) {
                    itManager::getInstance()->removeItemOld(Item_DiddyKong_Peanut_Seed, 0, createOwnerTaskId, -1);
                }
            }
        } else if (itManager::getInstance()->safeLotCreateItem(sheet, genId, &Vec3f(center, 0.0f), &pos,
                                                               createOwnerTaskId, ownerTaskId, m_lotCreateKind) == 2) {
            work->onFlag(0x22000006);
        }
    }
}

// Link events: the item reacts to being dropped (event 2), to the death of a linked object and to the touch events.
// HYPOTHESIS: event kinds 0x37/0x38 are only known by number.
void BaseItem::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* other, int linkNo) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    StageObject::notifyEventLink(eventInfo, moduleAccesser, other, linkNo);
    m_customizer->onNotifyEventLink(this, eventInfo, moduleAccesser, other, linkNo);
    switch (eventInfo->m_eventKind) {
    case 2: {
        u32 taskId;
        soWorkManageModuleImpl* work = &v->workManage;
        if (linkNo == 4) {
            taskId = other->m_taskId;
            if (taskId == work->getInt(Instance::Work::Int_Target_Task_Id)) {
                work->setInt(-1, Instance::Work::Int_Target_Task_Id);
            }
            if (v->link.isLink(Link::No_Target)) {
                v->link.unlink(Link::No_Target);
            }
        } else if (linkNo == 3) {
            v->link.removeModelConstraint(true);
            if (v->link.isLink(Link::No_Have)) {
                v->link.unlink(Link::No_Have);
            }
            reinterpret_cast<ItemVtableHyp1FC*>(this)->unk1FC();
        }
        break;
    }
    case 0x37:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            reinterpret_cast<ItemVtableHyp*>(this)->unk224(*(reinterpret_cast<bool*>(eventInfo) + 5));
        }
        break;
    case 0x38:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            Vec3f zero;
            zero.m_x = 0.0f;
            zero.m_y = 0.0f;
            zero.m_z = 0.0f;
            fall(&zero, *reinterpret_cast<float*>(reinterpret_cast<u8*>(eventInfo) + 8));
        }
        break;
    case 0x3D:
        if (linkNo == 4) {
            v->workManage.setInt(-1, Instance::Work::Int_Target_Task_Id);
        } else if (linkNo == 7) {
            m_createOwnerTaskId = -1;
        }
        break;
    }
}

// Pushes the posture (scale, position, rotation) to the model: node 0 gets everything at once, or, when the item is
// attached to another node (work value 0x10000015), the node 0 gets position and facing and the node gets the rotation.
void BaseItem::updateNodeSRT() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    float postureScale = v->posture.getScale();
    Vec3f scale;
    scale.m_x = scale.m_y = scale.m_z = postureScale;
    Vec3f rot;
    Vec3f pos;
    Vec3f posTemp = v->posture.getPos();
    pos = posTemp;
    Vec3f rotTemp = v->posture.getRot(0);
    rot = rotTemp;
    int node = v->workManage.getInt(0x10000015);
    if (node == 0) {
        rot.m_y = rot.m_y + v->posture.getRotYLr();
        v->model.setNodeSRT(0, &scale, &rot, &pos);
    } else {
        v->model.setNodeTranslate(0, &pos);
        v->model.setNodeScale(0, &scale);
        Vec3f facing;
        facing.m_y = v->posture.getRotYLr();
        facing.m_x = 0.0f;
        facing.m_z = 0.0f;
        v->model.setNodeRotate(0, &facing);
        v->model.setNodeRotate(node, &rot);
    }
}

// Kirby's inhale: a free item that may be inhaled is pulled to the given position; on the first call it is made
// inert (no collision, no correction, no hit/attack boxes, air situation) and its start position is remembered.
bool BaseItem::inhaled(float step, Vec3f* pos) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int held;
    if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
        held = 1;
    } else {
        held = v->link.isLink(Link::No_Have);
    }
    u32 canInhale;
    if (held != 0 || !m_customizer->isSafe(this)) {
        canInhale = 0;
    } else {
        canInhale = !(v->intWork.at(8) & 0x1000000);
    }
    if (canInhale == 0) {
        return false;
    }
    soWorkManageModuleImpl* work = &v->workManage;
    float count = work->getFloat(Instance::Work::Float_Inhaled_Count);
    if (count < 0.0f) {
        m_startInhaledPos = v->posture.getPos();
        m_moduleAccesser->getStopModule().setSpecialStop(1);
        v->area.setWhole(0);
        v->ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(0), 0);
        v->ground.setGrCollisionMode(false);
        embedded<soSituationModule>(this, kSituationModule).setKind(Situation_Air, false);
        v->hit.setWhole(3, 0);
        v->attack.sleep(true);
        embedded<soCollisionShieldModuleImpl>(this, 0x1D6C).clearAll();
        embedded<soCollisionShieldModuleImpl>(this, 0x20D0).clearAll();
        embedded<soCatchModuleHyp>(this, 0x1FDC).clearAll();
        embedded<soCollisionSearchModuleImpl>(this, 0x1AA0).clearAll();
    } else {
        v->ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(0), 0);
    }
    work->setFloat(count + step, Instance::Work::Float_Inhaled_Count);
    v->posture.setPos(pos);
    return true;
}

// Advances the scale animation one step (when the game is estimating a frame) and applies the scale to the model node.
void BaseItem::updateScaleAnim() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    v->status.getStatusKind();
    int type = work->getInt(Instance::Work::Int_Scale_Anim_Type);
    if (type != Scale::Anim_None) {
        int node = work->getInt(Instance::Work::Int_Scale_Anim_Node_Index);
        float scale = work->getFloat(Instance::Work::Float_Scale_Anim_Now);
        u32 counter = work->getInt(Instance::Work::Int_Scale_Anim_Counter);
        u32 limit = work->getInt(Instance::Work::Int_Scale_Anim_Counter_Limit);
        if (limit == 0) {
            limit = 1;
        }
        if (soSlow::getInstance()->isEstimate() == 1) {
            work->setInt(counter + 1, Instance::Work::Int_Scale_Anim_Counter);
        }
        float low = work->getFloat(Instance::Work::Float_Scale_Anim_Min);
        float high = work->getFloat(Instance::Work::Float_Scale_Anim_Max);
        switch (type) {
            case Scale::Anim_Loop:
                scale = static_cast<float>(cos(static_cast<float>(static_cast<int>(counter)) * 0.7f)) * 0.3f + 0.9f;
                break;
            case Scale::Anim_Small_To_Normal: {
                float rate = static_cast<float>(static_cast<int>(counter)) * 0.05f;
                if (rate < 1.0f) {
                    rate = 1.0f - (1.0f - rate) * (1.0f - rate);
                }
                scale = rate * 0.5f + 0.5f;
                if (scale >= 1.0f) {
                    scale = 1.0f;
                    work->setInt(Scale::Anim_None, Instance::Work::Int_Scale_Anim_Type);
                    work->setInt(0, Instance::Work::Int_Scale_Anim_Counter);
                }
                break;
            }
            case Scale::Anim_Interpolate: {
                float rate = static_cast<float>(static_cast<int>(counter)) / static_cast<float>(static_cast<int>(limit));
                scale = low * (1.0f - rate) + high * rate;
                break;
            }
            case Scale::Anim_Keep:
                break;
        }
        float axisScale = scale;
        if (node == 0) {
            axisScale = scale * v->posture.getScale();
        }
        Vec3f nodeScale(axisScale, axisScale, axisScale);
        moduleAccesser.getModelModule().setNodeScale(node, &nodeScale);
        work->setFloat(scale, Instance::Work::Float_Scale_Anim_Now);
        if (static_cast<int>(limit) >= 0 && static_cast<int>(counter) >= static_cast<int>(limit)) {
            work->setInt(Scale::Anim_Keep, Instance::Work::Int_Scale_Anim_Type);
            work->setInt(0, Instance::Work::Int_Scale_Anim_Counter);
            work->setInt(-1, Instance::Work::Int_Scale_Anim_Counter_Limit);
        }
    }
}

// Items that end up outside the dead area (or too high, or far away in the "Free" mode) are lost; the mode comes from the
// item manager (the field at +0x50) and the item parameters.
// The absolute value as MSL's <cmath> writes it (a double helper under the float one); <math.h> only declares fabsf.
static inline double absoluteDouble(double x) {
    return __fabs(x);
}
static inline float absolute(float x) {
    return absoluteDouble(x);
}

void BaseItem::processGameProc() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    m_customizer->onProcessGameProc(this);
    if (soSlow::getInstance()->isEstimate() == 1 && moduleAccesser.getStatusModule().getStatusKind() != 0 &&
        embedded<soSituationModule>(this, kSituationModule).getKind() != Situation_Outfield) {
        soWorkManageModuleImpl* work = &v->workManage;
        bool checked = true;
        if (*reinterpret_cast<int*>(reinterpret_cast<u8*>(itManager::getInstance()) + 0x50) != 1 &&
            !work->isFlag(Instance::Work::Flag_Vanish)) {
            checked = false;
        }
        int deadMode;
        if (checked && m_customizer->isSafe(this) &&
            (deadMode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B74, 0)) != 0 &&
            moduleAccesser.getStatusModule().getStatusKind() != 6) {
            Vec3f posCheck = v->posture.getPos();
            int dead = soGroundUtil::checkDeadArea(&posCheck, 0.0f, 0.0f);
            if (dead == 0 && deadMode != 3) {
                dead = -1;
            }
            bool outside = false;
            if (dead != -1 || v->posture.getPos().m_z > 300.0f) {
                outside = true;
            }
            if (outside) {
                int held;
                if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
                    held = 1;
                } else {
                    held = v->link.isLink(Link::No_Have);
                }
                if (held == 0) {
                    bool keep = false;
                    if (deadMode == 2 && work->getInt(0x1000000A) > 0) {
                        keep = true;
                    }
                    if (!keep) {
                        v->status.changeStatusRequest(6, &moduleAccesser);
                        return;
                    }
                }
            }
        }
        if (*reinterpret_cast<int*>(reinterpret_cast<u8*>(itManager::getInstance()) + 0x50) == 2) {
            Vec3f far = v->posture.getPos();
            if (absolute(far.m_x) > 4096.0f || absolute(far.m_y) > 4096.0f || absolute(far.m_z) > 4096.0f) {
                v->status.changeStatusRequest(6, &moduleAccesser);
            }
        }
    }
}

// The position pass of the item: runs the customizer, counts down the timers kept in the work values (the two animation
// timers, the life time, the reflect counter) and decides when a reflecting item is lost.
void BaseItem::processFixPosition() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (moduleAccesser.getStatusModule().getStatusKind() == 0) {
        StageObject::processFixPosition();
        return;
    }
    if (!m_customizer->onProcessFixPosition(this)) {
        return;
    }
    soWorkManageModuleImpl* work = &v->workManage;
    if (soSlow::getInstance()->isAdjust() == 1) {
        v->kinetic.updateGroundFlag(&moduleAccesser, true);
    }
    if (soSlow::getInstance()->isEstimate() == 1) {
        int timer = work->getInt(0x1000000B);
        if (timer > 0) {
            work->setInt(--timer, 0x1000000B);
            if (timer == 0) {
                work->setInt(1, Instance::Work::Int_Bound_Flag);
                v->animCmd.resetInterpreter2(0.0f, 5, &moduleAccesser, 2);
                v->animCmd.interpretCmd1(2.0f, 5, &moduleAccesser);
            }
        }
        timer = work->getInt(0x1000000C);
        if (timer > 0) {
            work->setInt(--timer, 0x1000000C);
            if (timer == 0) {
                work->setInt(2, Instance::Work::Int_Bound_Flag);
                v->animCmd.resetInterpreter2(0.0f, 5, &moduleAccesser, 2);
                v->animCmd.interpretCmd1(2.0f, 5, &moduleAccesser);
            }
        }
        int frames = work->getInt(0x1000001C);
        if (0 < frames + 1) {
            work->setInt(frames + 1, 0x1000001C);
        }
        if (work->isFlag(Instance::Work::Flag_Reflect_Ground)) {
            int reflectCount = work->getInt(0x10000017);
            work->setInt(++reflectCount, 0x10000017);
            if ((v->intWork.at(8) & 0x4000) == 0) {
                v->animCmd.resetInterpreter2(0.0f, 4, &moduleAccesser, 1);
            }
            if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
                bool scaled = (v->intWork.at(8) & 0x10000F) != 0;
                if (m_kind == 0x57) {
                    scaled = false;
                }
                if (scaled) {
                    float power = v->attack.getPowerMulStatus();
                    float mul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD62, 0);
                    v->attack.setPowerMulStatus(power * mul);
                }
                if ((v->intWork.at(8) & 0x815D01) == 0) {
                    int limit = itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DA, 0);
                    if (reflectCount >= limit ||
                        (reflectCount > 1 && randi(100) < itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DB, 0))) {
                        v->status.changeStatusRequest(6, &moduleAccesser);
                        return;
                    }
                }
            }
        }
    }
    StageObject::processFixPosition();
    if (m_alive) {
        updateScaleAnim();
        int life;
        if (soSlow::getInstance()->isEstimate() == 1 && (life = work->getInt(0x1000000A)) > 0) {
            work->setInt(--life, 0x1000000A);
            if (moduleAccesser.getStatusModule().getStatusKind() != 2) {
                int a = itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DD, 0);
                int b = itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DC, 0);
                int diff = life - (b - a);
                if (life == 0) {
                    v->hit.setWhole(0, 0);
                    diff = 0;
                }
                if (diff == 0 && v->areaInstances.size() > 2) {
                    v->area.enableArea(2, embedded<bool>(this, kPickUpAreaRequested), -1);
                }
            }
        }
    }
}

// A search box (the item looks for targets) touched something: remember what it touched, except the hits that must be
// ignored (the same shield / reflector hit again, or an attack that does no damage and cannot be countered).
// HYPOTHESIS: the attack data is only read through the offsets (+0 power, +0x38 bit 5 flag).
void BaseItem::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    u8 kind = collisionLog->m_kind;
    if (kind == 3) {
        if (static_cast<u32>(m_15672) == static_cast<u32>(collisionLog->m_taskId)) {
            return;
        }
    } else if (kind == 2) {
        if (static_cast<u32>(m_15676) == static_cast<u32>(collisionLog->m_taskId)) {
            return;
        }
    } else if (kind == 0) {
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
            static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
        if (task != NULL) {
            StageObject& attacker = dynamic_cast<StageObject&>(*task);
            soCollisionAttackModule* attack = soExternalValueAccesser::getCollisionAttackModule(&attacker);
            int* data = reinterpret_cast<int*>(attack->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute));
            if (data[0] <= 0 && ((static_cast<u32>(data[14]) >> 5) & 1) != 0) {
                return;
            }
        }
    }
    if (m_customizer->onNotifyEventCollisionSearch(this, collisionLog)) {
        m_searchHitTaskId = collisionLog->m_taskId;
        searchHitCollisionIndex = collisionLog->m_collsionIndex;
        m_searchHitPos.m_x = collisionLog->m_pos.m_x;
        m_searchHitPos.m_y = collisionLog->m_pos.m_y;
        m_searchHitPos.m_z = collisionLog->m_pos.m_z;
        m_15672 = collisionLog->m_kind == 3 ? m_searchHitTaskId : -1;
        if (collisionLog->m_kind == 2) {
            m_15676 = collisionLog->m_kind == 2 ? m_searchHitTaskId : -1;
            m_15681 = ftUtil::isCounterShield(collisionLog);
        } else {
            m_15676 = -1;
            m_15681 = 0;
        }
    }
}

// After the search box found something: depending on what it touched (a shield, a reflector, a plain target) the item is
// lost, knocked back or reflected. Returns true when the item reacted.
bool BaseItem::notifyEventCollisionSearchCheck() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (static_cast<u32>(m_searchHitTaskId) == 0xFFFFFFFF) {
        return false;
    }
    u32 flags = embedded<soCollisionSearchModuleImpl>(this, 0x1AA0).isInflict();
    if ((flags & 0x10) != 0) {
        v->status.changeStatusRequest(6, &moduleAccesser);
        return true;
    }
    if (static_cast<u32>(m_15672) != 0xFFFFFFFF && (flags & 8) != 0) {
        if (m_moduleAccesser->getReflectModule().isReflect() && onReflect()) {
            return true;
        }
    } else if (static_cast<u32>(m_15676) != 0xFFFFFFFF && (flags & 4) != 0) {
        if (m_15681 != 0 && itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B73, 0) == 3 &&
            (v->intWork.at(8) & 0x8000) != 0) {
            v->workManage.onFlag(0x22000005);
            if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
                return true;
            }
        }
        if (onShield()) {
            return true;
        }
    } else {
        v->workManage.onFlag(0x22000005);
        if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
            return true;
        }
    }
    return false;
}

// The item hit a reflector: it turns around, takes over the team and owner of the reflector (the same linking as when
// it is thrown), mirrors its speed and acceleration and may have its life time scaled. Mode 2 of the item parameters
// makes it vanish instead of flying back.
bool BaseItem::onReflect() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    soWorkManageModuleImpl* work = &v->workManage;
    int mode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B72, 0);
    if (mode != 0) {
        work->offFlag(0x22000003);
        m_moduleAccesser->getPostureModule().reverseLr();
        m_moduleAccesser->getPostureModule().updateRotYLr();
        int team = m_moduleAccesser->getReflectModule().getTeam();
        int hitTeamNo = m_moduleAccesser->getTeamModule().getTeam()->getNo();
        int teamNo = m_moduleAccesser->getTeamModule().getHitTeam()->getNo();
        if (hitTeamNo == teamNo) {
            m_moduleAccesser->getTeamModule().setHitTeam(team);
        }
        m_moduleAccesser->getTeamModule().setTeam(team, true);
        int owner = m_moduleAccesser->getReflectModule().getTaskId();
        v->team.setTeamOwnerId(owner);
        linkTeamOwner(this, owner);
        Vec3f mirror(-1.0f, 1.0f, 1.0f);
        m_moduleAccesser->getKineticModule().mulSpeed(&mirror, soKineticEnergy::AttributeFlag(1));
        m_moduleAccesser->getKineticModule().mulAccel(&mirror, soKineticEnergy::AttributeFlag(1));
        if ((v->intWork.at(8) & 0x4000) != 0 &&
            *reinterpret_cast<int*>(reinterpret_cast<u8*>(this) + 0x2124) < 5 &&
            (v->intWork.at(8) & 0xC00) == 0) {
            u32 baseLife = work->getInt(0x10000006);
            int life = work->getInt(0x10000009);
            if (0 < static_cast<int>(baseLife) && 0 < life) {
                float lifeMul = m_moduleAccesser->getReflectModule().getLifeMul();
                int scaled = static_cast<int>(static_cast<float>(static_cast<int>(baseLife)) * lifeMul);
                if (scaled < 1) {
                    scaled = 1;
                }
                work->setInt(scaled, 0x10000009);
            }
        }
        *reinterpret_cast<int*>(reinterpret_cast<u8*>(this) + 0x2124) += 1;
        if (mode == 2) {
            v->status.changeStatusRequest(7, &moduleAccesser);
            return true;
        }
        if (m_customizer->onReflect(this)) {
            return true;
        }
    }
    return false;
}

// After the attack boxes hit something: the hit stop of the target is shared with the holder, the item may bounce
// (shield / reflector) or be lost, as the item parameters say. Returns true when the item reacted.
bool BaseItem::notifyEventCollisionAttackCheck(u32 hitMask) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (static_cast<u32>(m_attackHitTaskId) == 0xFFFFFFFF) {
        return false;
    }
    soWorkManageModuleImpl* work = &v->workManage;
    if (m_strongestAttackPower != 0.0f) {
        int hitMode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B75, 0);
        if (hitMode != 0 && 0 < m_hitStopFrames) {
            m_moduleAccesser->getStopModule().setHitStopFrame(m_hitStopFrames, 0);
            if (hitMode == 2) {
                int held;
                if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
                    held = 1;
                } else {
                    held = v->link.isLink(Link::No_Have);
                }
                if (held != 0) {
                    v->link.setParentHitStopFrame(Link::No_Have, m_hitStopFrames, 0);
                    soLinkItemAttackEventArgs args(this, m_strongestAttackPower);
                    v->link.sendEventParents(Link::No_Have, args);
                }
            }
        }
        if ((hitMask & 2) != 0) {
            work->onFlag(0x22000003);
            if (moduleAccesser.getStatusModule().getStatusKind() == 5 &&
                (static_cast<u32>(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6C, 0)) & 0x10) != 0) {
                v->kinetic.characterBound(&moduleAccesser, false);
            }
        }
    }
    m_customizer->onNotifyEventCollisionAttackCheck(this, m_attackHitTaskId);
    if (moduleAccesser.getStatusModule().getStatusKind() == 2 || moduleAccesser.getStatusModule().getStatusKind() == 7) {
        return false;
    }
    {
        if ((hitMask & 0x10) != 0) {
            v->status.changeStatusRequest(6, &moduleAccesser);
            return true;
        }
        if ((hitMask & 4) != 0) {
            if (onShield()) {
                return true;
            }
        } else if ((hitMask & 1) != 0) {
            if (moduleAccesser.getStatusModule().getStatusKind() == 5 ||
                (v->intWork.at(8) & 0x4000) != 0) {
                if (onShield()) {
                    return true;
                }
                u32 flags = v->intWork.at(8);
                if ((flags & 0x10000F) != 0) {
                    v->kinetic.characterBound(&moduleAccesser, false);
                }
            }
        } else if ((hitMask & 8) != 0 && m_moduleAccesser->getReflectModule().isReflect() == 1 && onReflect()) {
            return true;
        }
        return false;
    }
    return false;
}

void BaseItem::setModelScale(float scale) {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    embedded<soModelModuleImpl>(this, kModelModule).setScale(scale * v->workManage.getFloat(Instance::Work::Float_Base_Scale));
}

bool BaseItem::notifyEventCollisionReflectorCheck() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    int soundId = v->workManage.getInt(0x1000001A);
    if (soundId != 0) {
        embedded<soSoundModule>(this, kSoundModule).playSE(static_cast<SndID>(soundId), false, false, 0);
    }
    return false;
}

// Entering water plays the item's water sound once (the Water flag remembers it); then the customizer and the life time run.
void BaseItem::processHit() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    StageObject::processHit();
    bool standby = moduleAccesser.getStatusModule().getStatusKind() == Status::Standby;
    soSlow* slow = soSlow::getInstance();
    bool run = false;
    if (slow->isEstimate() == 1 && !standby) {
        run = true;
    }
    if (run) {
        soWorkManageModuleImpl* work = &v->workManage;
        if (v->area.getEnviromentElementChecker()->isWater()) {
            if (!work->isFlag(Instance::Work::Flag_Water)) {
                work->setFlag(true, Instance::Work::Flag_Water);
                int soundId = work->getInt(Instance::Work::Int_SE_Water_Id);
                if (soundId != 0) {
                    embedded<soSoundModule>(this, kSoundModule).playSE(static_cast<SndID>(soundId), false, 0, 0);
                }
            }
        } else {
            work->setFlag(false, Instance::Work::Flag_Water);
        }
    }
    m_customizer->onProcessHit(this);
    if (run) {
        updateLifeTime();
    }
}

// Frame update: a freshly dropped item goes to its Initialize status (once, when the frame is estimated), the StageObject
// pass runs, and the per frame attack bookkeeping is cleared. An item that can hurt by speed (flag Use_Speed_Power, no
// trait that forbids it) tells its attack module the throw speed power from the parameters.
void BaseItem::processUpdate() {
    ItemView* v = reinterpret_cast<ItemView*>(this);
    if (*(reinterpret_cast<u8*>(this) + 0x3D5D) != 0) {
        if (soSlow::getInstance()->isEstimate() == 1) {
            *(reinterpret_cast<u8*>(this) + 0x3D5D) = 0;
            v->status.changeStatusRequest(Status::Initialize, &moduleAccesser);
            // slot 0x204 of the ground module
            v->ground.setGrCollisionMode(true);
        }
    }
    StageObject::processUpdate();
    if (soSlow::getInstance()->isEstimate() == 1) {
        m_strongestAttackPower = 0.0f;
        m_hitStopFrames = 0;
        m_attackHitTaskId = -1;
        m_searchHitTaskId = -1;
        searchHitCollisionIndex = 0;
        m_15681 = 0;
        *(reinterpret_cast<u8*>(this) + 0x2130) = 0;
        if (v->attack.getSpeedPowerCoef() <= 0.0f &&
            v->workManage.isFlag(Status::Work::Flag_Use_Speed_Power) &&
            (v->intWork.at(8) & 0x4C00) == 0) {
            v->attack.setSpeedPowerAdd(itValueAccesserGlobal.getFloat(&moduleAccesser, itValueAccesser::Specialized_Param_Float_Throw_Power_Speed_Add, 0));
            v->attack.setSpeedPowerMul(itValueAccesserGlobal.getFloat(&moduleAccesser, itValueAccesser::Specialized_Param_Float_Throw_Power_Speed_Mul, 0));
        }
    }
    m_customizer->onProcessUpdate(this);
}

// ---- itCustomizerInterface: what an item does when its kind does not override a hook ---------------------------------
// An item that does not customize anything (itNullCustomizer) behaves like this: no per-frame work, the damage and
// speed-damage hooks accept the hit, the item uses its z scale, can be held by the usual constraint, is safe to pick up
// and has no bullets / results.

void itCustomizerInterface::onConstruct(BaseItem*) { }
void itCustomizerInterface::onDestruct(BaseItem*) { }
void itCustomizerInterface::onReset(BaseItem*) { }
void itCustomizerInterface::onProcessUpdate(BaseItem*) { }
bool itCustomizerInterface::onProcessFixPosition(BaseItem*) { return true; }
void itCustomizerInterface::onProcessHit(BaseItem*) { }
void itCustomizerInterface::onProcessFixCamera(BaseItem*) { }
void itCustomizerInterface::onProcessGameProc(BaseItem*) { }
void itCustomizerInterface::onRenderPre(BaseItem*) { }
void itCustomizerInterface::onRenderDebug(BaseItem*) { }
void itCustomizerInterface::onNotifyEventChangeStatus(BaseItem*, int, int, soStatusData*, soModuleAccesser*) { }
bool itCustomizerInterface::onNotifyEventAnimCmd(BaseItem*, acAnimCmd*, soModuleAccesser*, int) { return false; }
void itCustomizerInterface::onNotifyEventCollisionAttackCheck(BaseItem*, int) { }
bool itCustomizerInterface::onNotifyEventCollisionSearch(BaseItem*, const soCollisionLog*) { return true; }
bool itCustomizerInterface::onNotifyEventCollisionSearchCheck(BaseItem*, int, u8, Vec3f*) { return false; }
void itCustomizerInterface::onNotifyEventLink(BaseItem*, void*, soModuleAccesser*, StageObject*, int) { }
bool itCustomizerInterface::onNotifyEventCaptureStatus(BaseItem*) { return false; }
void itCustomizerInterface::onNotifyEventGimmick(BaseItem*, soGimmickEventArgs*, int*) { }
void itCustomizerInterface::onUpdateKinetic(BaseItem*) { }
void itCustomizerInterface::onUpdateAiDir(BaseItem*, Vec2f*, Vec2f*, Vec2f*, Vec2f*) { }
void itCustomizerInterface::onUpdateAiMove(BaseItem*, Vec2f*, Vec2f*, Vec2f*) { }
bool itCustomizerInterface::onSearchTarget(BaseItem*, int*, Vec3f, int) { return false; }
u32 itCustomizerInterface::onShoot(BaseItem*, u32, float, float) { return 0; }
u32 itCustomizerInterface::onShootBlanks(BaseItem*, u32) { return 0; }
int itCustomizerInterface::onGetBullet(BaseItem*) { return 0; }
void itCustomizerInterface::onThrowAttack(BaseItem*, float, float*, Vec3f*, Vec3f*, float*, bool*) { }
void itCustomizerInterface::onAction(BaseItem*, u32, float) { }
int itCustomizerInterface::onResult(BaseItem*) { return -1; }
bool itCustomizerInterface::onHave(BaseItem*, int) { return true; }
bool itCustomizerInterface::onPreDamageCheck(BaseItem*, int, soDamageLog*) { return true; }
bool itCustomizerInterface::onDamage(BaseItem*, int, soDamageLog*) { return true; }
bool itCustomizerInterface::onReflect(BaseItem*) { return false; }
void itCustomizerInterface::onPreBound(BaseItem*, Vec2f*, BaseItem::BoundMask) { }
bool itCustomizerInterface::onRemoveModelConstraint(BaseItem*, int) { return true; }
bool itCustomizerInterface::onEnumFighter(BaseItem*, Fighter*) { return true; }
bool itCustomizerInterface::isTreadPassive(BaseItem*) { return false; }
bool itCustomizerInterface::isUseTurnDamage(BaseItem*) { return false; }
bool itCustomizerInterface::isUseSpeedDamage(BaseItem*) { return true; }
bool itCustomizerInterface::isUseShake(BaseItem*) { return true; }
bool itCustomizerInterface::isUseScaleZ(BaseItem*) { return true; }
bool itCustomizerInterface::isUseThrowRotParam(BaseItem*) { return true; }
bool itCustomizerInterface::isSafe(BaseItem*) { return true; }
bool itCustomizerInterface::isConstraintHave(BaseItem*) { return true; }
bool itCustomizerInterface::isReferenceControlerHave(BaseItem*) { return false; }
itParam::KineticFlag itCustomizerInterface::getKineticFlags(BaseItem*) { return itParam::KineticFlag(0); }
bool itCustomizerInterface::isUsePhysics(BaseItem*) { return false; }

void itStatusUniqProcessStandby::exitStatus(soModuleAccesser* accesser, int nextStatus) {
    if (nextStatus == 0) return;
    accesser->getVisibilityModule().setWhole(1);
    accesser->getCollisionHitModule().setWhole(0, 0);
    accesser->getAreaModule().setWhole(true);
    accesser->getCameraModule().setWhole(true);
    accesser->getJostleModule().setByte47(true);
    accesser->getShadowModule().setActiveStatus(true);
    dynamic_cast<BaseItem&>(*accesser->m_stageObject).setVisibilityWholeForce(1);
}

void itStatusUniqProcessStandby::initStatus(soModuleAccesser* accesser) {
    accesser->getVisibilityModule().setWhole(0);
    accesser->getCollisionHitModule().setWhole(2, 0);
    accesser->getAreaModule().setWhole(false);
    accesser->getCameraModule().setWhole(false);
    accesser->getSituationModule().setKind(static_cast<SituationKind>(5), false);
    accesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
    soMotionChangeParam motion;
    motion.m_kind = -1;
    motion.m_frame = 0.0f;
    motion.m_rate = 1.0f;
    motion._12 = 0;
    motion._13 = 0;
    motion._14 = 0;
    motion._15 = 0;
    accesser->getMotionModule().changeMotionRequest(&motion);
    accesser->getJostleModule().setByte47(false);
    accesser->getShadowModule().setActiveStatus(false);
    dynamic_cast<BaseItem&>(*accesser->m_stageObject).setVisibilityWholeForce(0);
}

bool itGroundConditionCheckerImpl::isConditionNoCliffStop(soModuleAccesser* accesser) {
    soKineticEnergy* groundEnergy = accesser->getKineticModule().getEnergy(9);
    bool moving = false;
    if (groundEnergy->isEnable() == true) {
        if (groundEnergy->getSpeed().lengthSq() > 0.1f * 0.1f) moving = true;
    }
    if (moving) return true;
    soKineticEnergy* stopEnergy = accesser->getKineticModule().getEnergy(7);
    bool stopping = false;
    if (stopEnergy->isEnable() == true) {
        if (stopEnergy->getSpeed().lengthSq() > 0.1f * 0.1f) stopping = true;
    }
    return stopping;
}

soCollisionShieldEventObserver::soCollisionShieldEventObserver(short manageId, s8 priority)
    : soEventObserver<soCollisionShieldEventObserver>(0xe) {
    initialize(manageId, priority);
}

soCollisionReflectorEventObserver::soCollisionReflectorEventObserver(short manageId, s8 priority)
    : soEventObserver<soCollisionReflectorEventObserver>(0xf) {
    initialize(manageId, priority);
}

void itStatusUniqProcessHave::exitStatus(soModuleAccesser* accesser, int statusKind) {
    if (statusKind != BaseItem::Status::Have) {
        if (accesser->getLinkModule().isLink(BaseItem::Link::No_Have) == true) {
            if (accesser->getLinkModule().isModelConstraint() == true) {
                BaseItem::removeModelConstraint(accesser, statusKind, true);
            }
            accesser->getLinkModule().unlink(BaseItem::Link::No_Have);
        }
    }
}

u32 BaseItem::shoot(u32 count, float lr, float speed) {
    ItemView* modules = reinterpret_cast<ItemView*>(this);
    if (0.0f == lr && modules->link.isLink(Link::No_Have)) {
        lr = modules->link.getParentLr(Link::No_Have);
    }
    return m_customizer->onShoot(this, count, lr, speed);
}


itResourceIdAccesserImpl::itResourceIdAccesserImpl(soModuleAccesser* moduleAccesser, u32 modelId, u32 animationId, u32 archiveId)
    : soResourceIdAccesserImpl(modelId, modelId, animationId),
      m_moduleAccsr(moduleAccesser), m_archiveId(archiveId) {
}

void BaseItem::onUpdateAiDir(Vec2f* direction, Vec2f* target, Vec2f* position, Vec2f* speed) {
    m_customizer->onUpdateAiDir(this, direction, target, position, speed);
}

itStatusUniqProcessStandby::~itStatusUniqProcessStandby() {
}

itStatusUniqProcessHave::~itStatusUniqProcessHave() {
}

soSituationEventObserver::soSituationEventObserver(short manageId, s8 priority)
    : soEventObserver<soSituationEventObserver>(8) {
    initialize(manageId, priority);
}

gfTask::Category gfTask::getCategory() {
    return m_taskCategory;
}

int gfTask::getId() {
    return m_taskId;
}

int itArchive::getBrresId() const {
    return m_brresId;
}

void StageObject::setModuleAccesser(soModuleAccesser* moduleAccesser) {
    m_moduleAccesser = moduleAccesser;
}

void soResourceModuleRef::setReference(soResourceModule* resource) {
    unk24 = resource;
}

void soResourceModuleRef::clearReference() {
    unk24 = &unkC;
}

void* soModuleAccesser::getPhysicsModule() const {
    return m_enumerationStart->m_physicsModule;
}

void* BaseItem::getIndefinite(u32 id) {
    return soValueAccesser::getConstantIndefinite(&moduleAccesser, id, 0);
}

// The resource reference lives at 0x920: its embedded module is at 0x92C and the active pointer at 0x944.
// Outer when that pointer does not address the embedded module.
// The item leaves the node it was attached to (thrown, dropped, ...): its posture is taken over from the node, its scale
// from the holder, and with adjustPosture it is placed so that its hold node stays where it was.
void BaseItem::removeModelConstraint(soModuleAccesser* accesser, int statusKind, bool adjustPosture) {
    BaseItem& item = dynamic_cast<BaseItem&>(*accesser->m_stageObject);
    if (accesser->getLinkModule().isModelConstraint() == true && item.m_kind != Item_AssistTrophy) {
        ItemView* v = reinterpret_cast<ItemView*>(&item);
        if (adjustPosture == true) {
            accesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        } else {
            accesser->getLinkModule().adjustModelConstraintPosture(2, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        }
        if (itValueAccesserGlobal.getInt(&item.moduleAccesser, 0x5B6D, 0) == 1) {
            float scale = 1.0f;
            if ((v->intWork.at(8) & 0x1000) != 0) {
                scale = accesser->getLinkModule().getLinkScale();
            }
            accesser->getPostureModule().setOwnerScale(scale);
            accesser->getLinkModule().setAttribute(Link::No_Have, static_cast<soLinkConnection::Attribute>(2), false);
        }
        accesser->getLinkModule().removeModelConstraint(true);
        if (item.m_customizer->onRemoveModelConstraint(&item, statusKind)) {
            Vec3f rot(0.0f, 0.0f, 0.0f);
            if (statusKind == 5 && (v->intWork.at(8) & 4) != 0) {
                rot.m_z -= 75.0f * accesser->getPostureModule().getLr();
            }
            accesser->getPostureModule().setRot(&rot, 0);
        }
        if (adjustPosture == true) {
            accesser->getPostureModule().updateRotYLr();
            reinterpret_cast<ItemVtableHypB4*>(&item)->unkB4();
            Vec3f pos = accesser->getPostureModule().getPos();
            int node = accesser->getWorkManageModule().getInt(0x10000007);
            Vec3f nodePos = accesser->getModelModule().getNodeGlobalPosition(node, false);
            accesser->getPostureModule().setPos(&(pos + (pos - nodePos)));
        } else {
            accesser->getPostureModule().updateRotYLr();
            reinterpret_cast<ItemVtableHypB4*>(&item)->unkB4();
        }
    }
}

bool BaseItem::isUseOuterRes() {
    soResourceModule* active = *reinterpret_cast<soResourceModule**>(reinterpret_cast<u8*>(this) + 0x944);
    soResourceModule* embeddedRes = reinterpret_cast<soResourceModule*>(reinterpret_cast<u8*>(this) + 0x92C);
    return active != embeddedRes;
}

extern char g_soCollisionAbsorberModuleNull[];
extern char g_soDebugModuleNull[];
extern char g_soGenerateArticleManageModuleNull[];
extern char g_soTerritoryModuleNull[];
extern char g_soTargetSearchModuleNull[];
extern char g_soItemManageModuleNull[];
extern char g_soTeamModuleNullArg[];

class soCollisionShieldModuleNull {
public:
    static void* getNullInstance();
};
void* soCollisionShieldModuleNull::getNullInstance() {
    return g_soCollisionAbsorberModuleNull;
}

class soDebugModuleNull {
public:
    static void* getNullInstance();
};
void* soDebugModuleNull::getNullInstance() {
    return g_soDebugModuleNull;
}

soGenerateArticleManageModuleNull* soGenerateArticleManageModuleNull::getNullInstance() {
    return reinterpret_cast<soGenerateArticleManageModuleNull*>(g_soGenerateArticleManageModuleNull);
}

class soTerritoryModuleNull {
public:
    static void* getNullInstance();
};
void* soTerritoryModuleNull::getNullInstance() {
    return g_soTerritoryModuleNull;
}

class soTargetSearchModuleNull {
public:
    static void* getNullInstance();
};
void* soTargetSearchModuleNull::getNullInstance() {
    return g_soTargetSearchModuleNull;
}

class soItemManageModuleNull {
public:
    static void* getNullInstance();
};
void* soItemManageModuleNull::getNullInstance() {
    return g_soItemManageModuleNull;
}

soEventObserverRegistrationDesc* soEventObserverRegistrationDescNull::getNullInstance() {
    return reinterpret_cast<soEventObserverRegistrationDesc*>(g_soTeamModuleNullArg);
}

soSoundIdExchangerNull* soSoundIdExchangerNull::getNullInstance() {
    return &g_soSoundIdExchangerNull;
}

soParamAccesserNull* soParamAccesserNull::getNullInstance() {
    return &g_soParamAccesserNull;
}

extern char lbl_27_bss_404[];
extern char lbl_27_bss_584[];
extern char lbl_27_bss_604[];
extern char lbl_27_bss_614[];
extern char lbl_27_bss_640[];
extern char lbl_27_bss_66C[];
extern char lbl_27_bss_DBC[];
extern char lbl_27_bss_6414[];
extern char lbl_27_bss_7164[];
extern char lbl_27_bss_6404[];
extern char lbl_27_bss_63F4[];
extern char lbl_27_bss_6430[];

class soCaptureModuleNull {
public:
    static void* getNullInstance();
};
void* soCaptureModuleNull::getNullInstance() { return lbl_27_bss_404; }

class soComboModuleNull {
public:
    static void* getNullInstance();
};
void* soComboModuleNull::getNullInstance() { return lbl_27_bss_584; }

class soSlopeModuleNull {
public:
    static void* getNullInstance();
};
void* soSlopeModuleNull::getNullInstance() { return lbl_27_bss_604; }

soShadowModuleNull* soShadowModuleNull::getNullInstance() {
    return reinterpret_cast<soShadowModuleNull*>(lbl_27_bss_614);
}

soColorBlendModuleNull* soColorBlendModuleNull::getNullInstance() {
    return reinterpret_cast<soColorBlendModuleNull*>(lbl_27_bss_640);
}

class soAbnormalModuleNull {
public:
    static void* getNullInstance();
};
void* soAbnormalModuleNull::getNullInstance() { return lbl_27_bss_66C; }

class soMotionAnimObjCacheModuleNull {
public:
    static void* getNullInstance();
};
void* soMotionAnimObjCacheModuleNull::getNullInstance() { return lbl_27_bss_DBC; }

itGroundConditionCheckerImpl* itGroundConditionCheckerImpl::getInstance() {
    return reinterpret_cast<itGroundConditionCheckerImpl*>(lbl_27_bss_6414);
}

class itDamageEffectorImpl {
public:
    static void* getInstance();
};
extern itDamageEffectorImpl g_itDamageEffectorImpl; // it_damage_effector_impl.cpp
void* itDamageEffectorImpl::getInstance() { return &g_itDamageEffectorImpl; }

class itDamageTransactorImpl {
public:
    static void* getInstance();
};
void* itDamageTransactorImpl::getInstance() { return lbl_27_bss_7164; }

itStatusUniqProcessStandby* itStatusUniqProcessStandby::getInstance() {
    return reinterpret_cast<itStatusUniqProcessStandby*>(lbl_27_bss_6404);
}

itStatusUniqProcessHave* itStatusUniqProcessHave::getInstance() {
    return reinterpret_cast<itStatusUniqProcessHave*>(lbl_27_bss_63F4);
}

template<>
itNullCustomizer* itCustomizer<itNullCustomizer>::getInstance() {
    return reinterpret_cast<itNullCustomizer*>(lbl_27_bss_6430);
}

Vec2f::Vec2f() { }

// HYPOTHESIS: gfSlowHandle's constructor stores 0xFF in its first byte (an invalid slow-request id).
class gfSlowHandle {
    u8 m_id;
public:
    gfSlowHandle();
};
gfSlowHandle::gfSlowHandle() : m_id(0xFF) { }

template <typename T>
soGeneralFlag<T>::soGeneralFlag(T init) : flag(init) { }

template <typename T>
soGeneralFlag<T>::soGeneralFlag() : flag(0) { }

template soGeneralFlag<long>::soGeneralFlag(long);
template soGeneralFlag<long>::soGeneralFlag();
template soGeneralFlag<short>::soGeneralFlag(short);
template soGeneralFlag<unsigned char>::soGeneralFlag(unsigned char);

template <typename T>
void soEventPresenter<T>::setManageId(s16 id) {
    if (m_manageID != id) {
        m_manageID = id;
        if (id > -1)
            m_obsrvrList = nullptr;
    }
}
template void soEventPresenter<soArticleEventObserver>::setManageId(s16);

// Call sites keep the inline body. Returning the address emits the out-of-line copy.
__declspec(weak) soCameraModule& (soModuleAccesser::*itItemCameraModule())() const {
    return &soModuleAccesser::getCameraModule;
}

soAnimCmdAddressPackArraySeparate::soAnimCmdAddressPackArraySeparate(soArrayFixed<const acAnimCmdConv*>* addrs1,
                                                                     soArrayFixed<const acAnimCmdConv*>* addrs2,
                                                                     soArrayFixed<const acAnimCmdConv*>* addrs3)
    : m_addrArr1(addrs1), m_addrArr2(addrs2), m_addrArr3(addrs3) { }

__declspec(weak) void itItemDeleteResource(itResourceIdAccesserImpl* accesser) {
    delete accesser;
}

soStatusEventObserver::soStatusEventObserver(short manageId, s8 p2)
    : soEventObserver<soStatusEventObserver>(0x4) {
    initialize(manageId, p2);
}

soCollisionAttackEventObserver::soCollisionAttackEventObserver(short manageId, s8 p2)
    : soEventObserver<soCollisionAttackEventObserver>(0x1) {
    initialize(manageId, p2);
}

soCollisionSearchEventObserver::soCollisionSearchEventObserver(short manageId, s8 p2)
    : soEventObserver<soCollisionSearchEventObserver>(0x11) {
    initialize(manageId, p2);
}

soGimmickEventObserver::soGimmickEventObserver(short manageId, s8 p2)
    : soEventObserver<soGimmickEventObserver>(0x3) {
    initialize(manageId, p2);
}

soParamCustomizeModuleImpl::soParamCustomizeModuleImpl()
    : m_attackPowerMulPattern(1.0f), m_attackPowerMulScale(1.0f) { }

soControllerModuleLinkRef::soControllerModuleLinkRef(soModuleAccesser* acc, s16 manageID, soArray<soControllerImpl>* controllers, soArray<soControllerClatter>* clatters)
    : soControllerModuleImpl(manageID, (int)controllers, clatters), m_moAccessor(acc), m_lkController(0) { }

// HYPOTHESIS: each null array lives in this unit's bss, and the singleton accessor returns that object.
template <typename T>
class soSingletonConcrete {
public:
    static T* getInstance();
};

extern char lbl_27_bss_91C[];
extern char lbl_27_bss_A14[];
extern char lbl_27_bss_9BC[];
extern char g_u32ArrayNull[];
extern char lbl_27_bss_9E4[];
extern char lbl_27_bss_8B4[];
extern char lbl_27_bss_99C[];
extern char lbl_27_bss_A6C[];

template<>
soArrayNull<soModelVirtualNode>* soSingletonConcrete<soArrayNull<soModelVirtualNode> >::getInstance() {
    return reinterpret_cast<soArrayNull<soModelVirtualNode>*>(lbl_27_bss_91C);
}
template<>
soArrayNull<soPartialAnim>* soSingletonConcrete<soArrayNull<soPartialAnim> >::getInstance() {
    return reinterpret_cast<soArrayNull<soPartialAnim>*>(lbl_27_bss_A14);
}
template<>
soArrayNull<soTransitionTermPack>* soSingletonConcrete<soArrayNull<soTransitionTermPack> >::getInstance() {
    return reinterpret_cast<soArrayNull<soTransitionTermPack>*>(lbl_27_bss_9BC);
}
template<>
soArrayNull<unsigned long>* soSingletonConcrete<soArrayNull<unsigned long> >::getInstance() {
    return reinterpret_cast<soArrayNull<unsigned long>*>(g_u32ArrayNull);
}
template<>
soArrayNull<soControllerImpl>* soSingletonConcrete<soArrayNull<soControllerImpl> >::getInstance() {
    return reinterpret_cast<soArrayNull<soControllerImpl>*>(lbl_27_bss_9E4);
}
template<>
soArrayFixedNull<const acAnimCmdConv*>* soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance() {
    return reinterpret_cast<soArrayFixedNull<const acAnimCmdConv*>*>(lbl_27_bss_8B4);
}
template<>
soArrayNull<soEffectTime>* soSingletonConcrete<soArrayNull<soEffectTime> >::getInstance() {
    return reinterpret_cast<soArrayNull<soEffectTime>*>(lbl_27_bss_99C);
}
template<>
soArrayNull<soPhysicsIKHandle>* soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::getInstance() {
    return reinterpret_cast<soArrayNull<soPhysicsIKHandle>*>(lbl_27_bss_A6C);
}

__declspec(weak) void itItemEmitTeamImpl(soTeamImpl* team, int no) {
    new (team) soTeamImpl(no);
}

soResourceIdAccesser* soResourceModuleRef::getResourceIdAccesser() {
    return unk24->getResourceIdAccesser();
}

void soResourceModuleRef::setGroupNo(u8 group, u16 index) {
    unk28 = group;
    soResourceModule* resource = &unkC;
    resource->setGroupNo(group, index);
}

u32 soResourceModuleRef::getGroupNo(int index) {
    if (unk28 >= 0) {
        return static_cast<u8>(unk28);
    }
    return unk24->getGroupNo(index);
}

soAnimCmdControlUnit::soAnimCmdControlUnit(soAnimCmdInterpreter* interpreter, soAnimCmdAddressPackArraySeparate* pack)
    : m_animCmdInterpreter(interpreter), m_animCmdAddressPackArraySeparate(pack) { }

// HYPOTHESIS: the item builds its general work as not-null. The out-of-line default constructor stores true.
soGeneralWork::soGeneralWork(soArray<s32>* ints, soArray<float>* floats, soArray<soGeneralFlag<s32> >* flags)
    : soGeneralWorkAbstract(false), m_ints(ints), m_floats(floats), m_flags(flags) { }

void itKineticModuleImpl::addSpeed(Vec3f* speed, soModuleAccesser* moduleAccesser) {
    addSpeed(speed, true, moduleAccesser);
}

// TODO: clean up, give variables real names
namespace jj_27F4D8 {
struct FnOut {
    void *ptr;
    int flag;
};

extern const float lbl_27_rodata_4614;
extern const float lbl_27_rodata_4610;

extern "C" {
void fn_27_27F4D8(FnOut *out, float *v, float f1, float f2, float f3)
{
    float one = lbl_27_rodata_4614;
    out->ptr = v;
    out->flag = 1;
    float zero = lbl_27_rodata_4610;
    v[0] = zero;
    v[1] = one + f3;
    v[2] = -f3 - one;
    v[3] = one + f1;
    v[4] = f2 - one;
}
}
}

// TODO: clean up, give variables real names
namespace jj_27F520 {
extern const unsigned char lbl_27_rodata_4610[];
struct Entry { int a; float b,c,d,e; };
struct Self { Entry* ptr; int count; };
extern "C" void fn_27_27F520(Self* self, Entry* entry, float x, float y) {
const float* k = (const float*)lbl_27_rodata_4610;
self->ptr = entry;
self->count = 1;
float t = k[2] * x;
float zero = k[0];
entry->a = 0;
entry->b = zero;
entry->c = y;
entry->d = zero;
entry->e = t + k[3];
}
}

// TODO: clean up, give variables real names
namespace jj_281308 {
extern "C" {
extern char __vt__10soNullable[];
extern char lbl_27_data_C940[];
extern char lbl_27_data_C910[];
extern char __RTTI__11soEventUnit[];
extern char lbl_27_data_13A70[];

void* getInstance__13soEventSystemFv();
void* getManager__13soEventSystemFl(void*, long);
void* __dynamic_cast(void*, long, const void*, const void*, long);
}

struct Sys {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int check(int);
};

struct Mgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int has(int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* get(int);
};

struct Unit {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int value();
};

struct Self {
    void* vt;
    unsigned char flag;
    void* vt2;
    short id;
    short kind;
    int value;
};

extern "C" Self* fn_27_281308(Self* self, unsigned char flag) {
    self->vt = __vt__10soNullable;
    self->flag = flag;
    self->vt2 = lbl_27_data_C940;
    self->id = -1;
    self->kind = 11;
    int result = 0;
    self->value = result;

    if (self->id > 0 && self->id > -1) {
        if (((Sys*)getInstance__13soEventSystemFv())->check(self->id) != 0) {
            if (((Mgr*)getManager__13soEventSystemFl(
                getInstance__13soEventSystemFv(), self->id))->has(self->kind) == 0) {
                self->value = result;
            } else {
                Mgr* m;
                short type;
                type = self->kind;
                m = (Mgr*)getManager__13soEventSystemFl(
                    getInstance__13soEventSystemFv(), self->id);
                if (m->has(type) == 0) {
                    result = 0;
                } else {
                    Unit* u = (Unit*)__dynamic_cast(
                        m->get(type), 0, lbl_27_data_C910, __RTTI__11soEventUnit, 0);
                    if (u == 0) {
                        result = 0;
                    } else {
                        result = u->value();
                    }
                }
                self->value = result;
            }
        }
    }

    self->vt = lbl_27_data_13A70;
    self->vt2 = lbl_27_data_13A70 + 12;
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_2852B0 {
typedef unsigned int u32;

struct Vec3 {
    float x, y, z;
};

struct Module {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setScale(float);
    virtual float getScale();
};

struct ObjectBase {
    char pad[0x3C];
};

struct Object : ObjectBase {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();

    virtual void setPos(const Vec3&);
    virtual Vec3 getPos();

    char pad1[0x888];
    u32 id;
    char pad2[0x3444];
    Module module;
};

extern "C" void* getTask__6gfTaskFi(int);
extern "C" void* __dynamic_cast(void*, long, const void*, const void*, short);
extern "C" u32 __RTTI__8BaseItem[];
extern "C" u32 __RTTI__6gfTask[];
extern "C" void* getTeamOwnerId__23soExternalValueAccesserFPC11StageObject(Object*);
extern "C" void fn_27_8D454(void*, void*);

inline Object* resolve(const u32& id) {
    if (id == 0xFFFFFFFF)
        return 0;

    void* task = getTask__6gfTaskFi(id);
    if (task)
        return (Object*)__dynamic_cast(task, 0x3C, __RTTI__8BaseItem, __RTTI__6gfTask, 0);

    return 0;
}

inline Object* linked(Object* self) {
    if (self->id == 0xFFFFFFFF)
        return 0;

    return resolve(self->id);
}

extern "C" void fn_27_2852B0(Object* self) {
    Object* other = linked(self);
    if (other) {
        const Vec3& pos = other->getPos();
        self->setPos(pos);
        self->module.setScale(other->module.getScale());
    } else {
        fn_27_8D454((char*)self + 0xB8, getTeamOwnerId__23soExternalValueAccesserFPC11StageObject(self));
    }
}
}

// TODO: clean up, give variables real names
namespace jj_2905F0 {
extern "C" void* fn_27_2905F0(void* p, s32 size) {
    if (p != nullptr) {
        if (size > 0) {
            ::operator delete(p);
        }
    }
    return p;
}
}

