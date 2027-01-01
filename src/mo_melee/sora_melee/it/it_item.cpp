#define SO_VISIBILITY_WHOLE_BOOL
#define IT_VEC2F_DEFAULT_OUT_OF_LINE
#define IT_GENERAL_FLAG_OOL
#define IT_GENERAL_FLAG_DEFAULT
#define IT_SET_MANAGE_ID_OOL
#define IT_ITEM_OBSERVER_CTORS
#define SO_GLOW_MODULE_ATTACK_API
#define IT_PARAM_CUSTOMIZE_CTOR_OOL
#define IT_CONTROLLER_LINK_CTOR_OOL
#define IT_ANIM_PACK_CTOR_OOL
#define IT_RESOURCE_ACCESSER_DTOR_INLINE
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_SUB_FRESH_REGS
#define IT_CLAMP_POINT_Z_FIRST
// BaseItem: the base class of every item (food, bombs, capsules, trophies' stand-ins, Pokeballs, ...). It is a
// StageObject that carries its own module set inline and asks an itCustomizer (one per item kind) for the behavior that
// differs between kinds: most of the small members below just forward to a module that is embedded in the item or to
// the customizer.
//
// Unit boundary (sora_melee): .text 0x27F4D8-0x29065C (item.cpp: the camera helpers, BaseItem and the weak helpers its
// constructor instantiates).

#define IT_GEN_SHEET_KIND_INLINE_CTOR // the item sheets are built inline here
#define SO_JOSTLE_MODULE_SET_PRIORITY_ARG
#define IT_RESOURCE_MODULE_REF_BASE // the item resource module refers to another module when the item borrows one
#define IT_CUSTOMIZER_BOOL_HOOKS // the default hooks below return values, see it/item.h
#define MT_VEC3F_MUL_INLINE // paired-single Vec3f scale, as in the original code
#define IT_ANIM_CMD_CONTROL_UNIT_CTOR_OOL
#define FT_FIGHTER_ANIMCMD_LONG // StageObject::notifyEventAnimCmd takes a long
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#define SO_ANIM_CMD_REGIST_GENERAL_FLAG
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define IT_ITEM_COLLISION_SEARCH_LOG_CONST // the search log of the handler is const, see it/item.h
#define IT_GENERAL_WORK_CTOR_OOL
#define IT_KINETIC_MODULE_IMPL_FULL
#define IT_GENERAL_FLAG_DTOR
#define SO_ARRAY_LIST_CTOR_FLAG
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define SO_ARRAY_VECTOR_ELEMENT_CTOR_SIGNED_LOOP
#define SO_LINK_MODULE_IMPL_FULL
#define SO_PHYSICS_MODULE_IMPL_FULL
#define SO_SOUND_3D_GENERATOR_ACCESSER_FULL
#include <it/it_clamp_point.h>
#include <it/item.h>
#include <gf/gf_slow_manager.h>
#define SO_GIMMICK_EVENT_PRESENTER_INLINE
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
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_status_uniq_process.h>
#include <so/resource/so_resource_module_ref.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/color/so_color_blend_module_impl.h>
#include <so/shadow/so_shadow_module_impl.h>
#include <so/physics/so_physics_module_impl.h>
#include <so/reflect/so_reflect_module_impl.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/camera/so_camera_subject.h>
#include <so/camera/so_camera_module_impl.h>
#include <so/jostle/so_jostle_module.h>
#include <it/it_resource_module_impl.h>
#include <it/it_archive.h>
#include <it/it_create.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/catch/so_catch_module.h>
#include <so/so_world.h>
#include <ft/fighter.h>
#include <ft/ft_owner.h>
#include <ft/ft_external_value_accesser.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <cm/cm_controller_ai.h>
#include <st/stage.h>
#include <mt/mt_trig.h>
#undef SO_PHYSICS_MODULE_IMPL_FULL

// MATCH-ONLY: it_manager.h cannot be included here (its customizer declarations disagree with the bool hooks of
// itCustomizerInterface below), so the two itManager members BaseItem uses are declared on their own.
class itManager {
public:
    static itManager* getInstance();
    void removeItem(BaseItem* item);
    bool isPassedProcessUpdate();
    const char* getItemKindName(int kind);
    itCustomizerInterface* getCustomizer(int kind);
    itArchive* getItemKindArchive(int kind, int variation);
    int getItemKindArchiveId(int kind, u32 variation);
    int getItemKindArchiveGroup(int kind, int variation);
    bool isUseItemModel(int kind);
    bool isCompItemGenArchive(itGenSheetKind sheet);
    itGenArchive* preloadItemGenArchive(itGenSheetKind sheet, int unk);
    bool isCompItemKindArchiveFromGenArchive(itGenSheetKind sheet);
    bool preloadItemKindArchiveFromGenArchive(itGenSheetKind sheet, int archiveType);
    int safeLotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* safePos, const Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    int safeLotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* safePos, const Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    u32 getItemNum(itKind kind, int variation, int taskId, int);
    bool removeItemOld(int kind, int variation, u32 createOwnerTaskId, u32 genId);
    BaseItem* createBaseItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation, int createOwnerTaskId, int ownerTaskId, soResourceModule*, u8 groupNo, int brresId, int texResIndex, int texResId, int teamNo);
    bool isItemSwitch(int itemKind);
    bool isWeaponItem(int kind);
    BaseItem* getItemFromIndex(u32 index);

    u8 unk0[0x6D8];
    soArrayList<BaseItem*, 64> m_itemArrayList;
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
extern char g_itValueAccesser[];
#define itValueAccesserGlobal (*reinterpret_cast<ItValueAccesserHyp*>(g_itValueAccesser))

// HYPOTHESIS: the link event (kind 0x3F) the item sends to its holder when it hit something: the item and its strongest
// attack power.
struct soLinkItemAttackEventArgs : public soLinkEventArgs {
    BaseItem* m_item;
    float m_power;
    bool m_unk10;
    inline soLinkItemAttackEventArgs(BaseItem* item, float power) : soLinkEventArgs(0x3F), m_item(item), m_power(power), m_unk10(false) { }
};

// HYPOTHESIS: the edges of the camera range the item checks itself against (CameraController 0x148..0x154).
struct cmCameraControllerHyp {
    u8 pad[0x148];
    float left;
    float right;
    float top;
    float bottom;
};

#include <so/so_singleton_concrete.h>

template<>
soArrayNull<soPhysicsIKHandle>* soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::getInstance();

static int s_noPhysicsFile = -1; // HYPOTHESIS: "no such file" index of the physics files
static u8 s_modelLoupeNo[12] = { 0xFF }; // HYPOTHESIS: the loupe number of an item's model (none); only the first byte is read

// HYPOTHESIS: the directions of a shake, and the shake data of the four shake kinds (all the same for an item).
static float s_shakeDirs[5][2] = { { -1.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -1.0f, 0.0f }, { 0.0f, -1.0f } };
static struct {
    float (*m_dirs)[2];
    int m_dirNum;
    u16 unk8;
    u16 unkA;
} s_shakeData[4] = { { s_shakeDirs, 5, 1, 0 }, { s_shakeDirs, 5, 1, 0 }, { s_shakeDirs, 5, 1, 0 }, { s_shakeDirs, 5, 1, 0 } };
static float s_jostleData[4] = { 0.3f, 0.0f, 0.1f, 1.4f }; // HYPOTHESIS: soJostleModuleImpl's data table

// MATCH-ONLY: named initial values of four work arrays; the original has them in this order in .data.
#pragma explicit_zero_data on
static u32 s_effectHandleInit = 0;
static s32 s_statusIntWorkInit = 0;
static float s_statusFloatWorkInit = 0.0f;
static s32 s_statusChangeRequestInit = -1;
#pragma explicit_zero_data reset

class itGeneralTermDecideModuleImpl;
class itSwitchDecideModuleImpl;
// itGeneralTermDisideModuleImpl::getInstance, called by its symbol.
extern "C" itGeneralTermDecideModuleImpl* getInstance__29itGeneralTermDisideModuleImplFv();
extern "C" itSwitchDecideModuleImpl* fn_27_2BDF40();

template <class T>
inline T* castTask(const int& taskId) {
    if (static_cast<u32>(taskId) == 0xFFFFFFFF) {
        return NULL;
    }
    gfTask* task = gfTask::getTask(taskId);
    if (task != NULL) {
        return dynamic_cast<T*>(task);
    }
    return NULL;
}

class soCollisionShieldModuleNull {
public:
    static void* getNullInstance();
};

class soDebugModuleNull {
public:
    static void* getNullInstance();
};

class soTerritoryModuleNull {
public:
    static void* getNullInstance();
};

class soTargetSearchModuleNull {
public:
    static void* getNullInstance();
};

class soItemManageModuleNull {
public:
    static void* getNullInstance();
};

class soCaptureModuleNull {
public:
    static void* getNullInstance();
};

class soComboModuleNull {
public:
    static void* getNullInstance();
};

class soSlopeModuleNull {
public:
    static void* getNullInstance();
};

class soAbnormalModuleNull {
public:
    static void* getNullInstance();
};

class soMotionAnimObjCacheModuleNull {
public:
    static void* getNullInstance();
};

class itDamageEffectorImpl {
public:
    static void* getInstance();
};

class itDamageTransactorImpl {
public:
    static void* getInstance();
};

// A parameter id says where it lives: the high nibble 1 or 2 means a work value (nibble below: 0 int, 1 float), ids
// below 1999 / 20000 are float parameters of the common / item tables and the rest are ints. getParamFloat and
// getParamInt convert between the two kinds. MATCH-ONLY: the original expands each into the other three levels deep, so
// the levels are spelled out as inline helpers.
#define IT_PARAM_IS_WORK(param) ((param) >> 28 != 0 && (param) >> 28 < 3)
#define IT_PARAM_FLOAT(NAME, ELSE)                                                                  \
    static inline float NAME(BaseItem* item, u32 param) {                                           \
        int kind = param >> 28;                                                                     \
        bool isWork = false;                                                                        \
        if (kind > 0 && kind < 3) {                                                                 \
            isWork = true;                                                                          \
        }                                                                                           \
        if (isWork) {                                                                               \
            if (static_cast<int>((param >> 24) & 0xF) == 0) {                                       \
                return item->m_workManageModule.getInt(param);                                                 \
            }                                                                                       \
            return item->m_workManageModule.getFloat(param);                                                   \
        } else if (static_cast<int>(param) > 19999) {                                               \
            return ELSE;                                                                            \
        } else if (static_cast<int>(param) < 1999) {                                                \
            return itValueAccesserGlobal.getCommonFloat(&item->getEmbeddedModuleAccesser(), param, 0); \
        }                                                                                           \
        return itValueAccesserGlobal.getFloat(&item->getEmbeddedModuleAccesser(), param, 0); \
    }
#define IT_PARAM_INT(NAME, ELSE)                                                                   \
    static inline int NAME(BaseItem* item, u32 param) {                                            \
        int kind = param >> 28;                                                                    \
        bool isWork = false;                                                                       \
        if (kind > 0 && kind < 3) {                                                               \
            isWork = true;                                                                         \
        }                                                                                          \
        if (isWork) {                                                                              \
            if (static_cast<int>((param >> 24) & 0xF) == 1) {                                                      \
                return static_cast<int>(item->m_workManageModule.getFloat(param));                            \
            }                                                                                      \
            return item->m_workManageModule.getInt(param);                                                    \
        } else if (static_cast<int>(param) < 19999) {                                              \
            return static_cast<int>(ELSE);                                                         \
        } else if (static_cast<int>(param) < 21999) {                                              \
            return itValueAccesserGlobal.getCommonInt(&item->getEmbeddedModuleAccesser(), param, 0);            \
        }                                                                                          \
        return itValueAccesserGlobal.getInt(&item->getEmbeddedModuleAccesser(), param, 0);                      \
    }

IT_PARAM_FLOAT(paramFloatC, item->getParamInt(param))
IT_PARAM_INT(paramIntB, paramFloatC(item, param))
IT_PARAM_FLOAT(paramFloatB, paramIntB(item, param))
IT_PARAM_INT(paramIntA, paramFloatB(item, param))
IT_PARAM_FLOAT(paramFloatA, paramIntA(item, param))

IT_PARAM_FLOAT(paramFloatY, item->getParamInt(param))
IT_PARAM_INT(paramIntY, paramFloatY(item, param))
IT_PARAM_FLOAT(paramFloatX, paramIntY(item, param))

// Links the item to its team owner (link number 6): the owner's article attack power multiplier and glow attack are taken over.
static inline void linkTeamOwner(BaseItem* item, int ownerTaskId) {
    if (item->m_linkModule.isLink(6)) {
        item->m_linkModule.unlink(6);
    }
    item->m_linkModule.link(6, ownerTaskId);
    if (item->m_linkModule.isLink(6)) {
        float powerMul = item->m_moduleAccesser->getLinkModule().getOwnerAttackPowerMulArticle(6);
        item->m_moduleAccesser->getCollisionAttackModule().setPowerMul2nd(powerMul);
        if (item->m_linkModule.isParentGlow(6)) {
            int glowAttack = item->m_linkModule.getParentWeaponGlowAttack(6);
            item->m_glowModule.setGlowAttack(glowAttack);
            item->m_linkModule.setAttribute(6, static_cast<soLinkConnection::Attribute>(10), true);
        }
    }
}

// Fills the camera range of an item from its size and returns it as a set of one range.
extern "C" soSet<soCameraRange>* fn_27_27F4D8(soSet<soCameraRange>* out, soCameraRange* range, float up, float down, float side) {
    out->m_elements = range;
    out->m_size = 1;
    range->unk0 = 0.0f;
    range->m_range.m_left = 2.0f + side;
    range->m_range.m_right = -side - 2.0f;
    range->m_range.m_up = 2.0f + up;
    range->m_range.m_down = down - 2.0f;
    return out;
}

// Fills the sphere the camera clips an item with and returns it as a set of one sphere.
extern "C" soSet<soCameraClipSphere>* fn_27_27F520(soSet<soCameraClipSphere>* out, soCameraClipSphere* sphere, float size, float offsetY) {
    out->m_elements = sphere;
    out->m_size = 1;
    sphere->m_nodeId = 0;
    sphere->m_offsetX = 0.0f;
    sphere->m_offsetY = offsetY;
    sphere->m_offsetZ = 0.0f;
    sphere->m_radius = 0.8f * size;
    sphere->m_radius += 1.0f;
    return out;
}

// Builds every module of the item inside the item itself (they are all members), with the parameter tables of its kind.
// sora_melee instances: the size constructors of these three live in their own units.
template <>
soArrayVector<soStatusUniqProcess*, 8>::soArrayVector(s32 size);
template <>
soArrayVector<soAreaInstance, 3>::soArrayVector(s32 size);
template <>
soArrayVector<soAreaContactLog, 8>::soArrayVector(s32 size);

BaseItem::BaseItem(itCreate* create) :
    StageObject(itManager::getInstance()->getItemKindName(create->m_kind), 0xB, 8, 6, true, NULL),
    soStatusEventObserver(-1, -1),
    soSituationEventObserver(-1, -1),
    soCollisionAttackEventObserver(-1, -1),
    soCollisionShieldEventObserver(-1, -1),
    soCollisionReflectorEventObserver(-1, -1),
    soCollisionSearchEventObserver(-1, -1),
    soGimmickEventObserver(-1, -1),
    soArticle(false),
    moduleAccesser(this, &m_resourceModule, &m_modelModule, &m_motionModule, &m_postureModule, &m_groundModule,
                   &m_situationModule, &m_teamModule, &m_collisionAttackModule, &m_collisionHitModule,
                   &m_collisionShieldModule, &m_collisionReflectorModule,
                   static_cast<soCollisionShieldModule*>(soCollisionShieldModuleNull::getNullInstance()),
                   &m_collisionCatchModule, &m_collisionSearchModule, &m_damageModule, &m_catchModule,
                   soCaptureModuleNull::getNullInstance(), &m_stopModule, &m_turnModule, &m_shakeModule, &m_soundModule,
                   &m_linkModule, &m_visibilityModule, &m_controllerModule, &m_cameraModule, &m_workManageModule,
                   soDebugModuleNull::getNullInstance(), &m_animCmdModule, &m_statusModule, getInstance__29itGeneralTermDisideModuleImplFv(), fn_27_2BDF40(),
                   &m_kineticModule, &m_eventManageModule, soGenerateArticleManageModuleNull::getNullInstance(),
                   &m_effectModule, soComboModuleNull::getNullInstance(), &m_areaModule,
                   soTerritoryModuleNull::getNullInstance(), soTargetSearchModuleNull::getNullInstance(), &m_physicsModule,
                   soSlopeModuleNull::getNullInstance(), soShadowModuleNull::getNullInstance(),
                   static_cast<soItemManageModule*>(soItemManageModuleNull::getNullInstance()),
                   soColorBlendModuleNull::getNullInstance(), &m_jostleModule, soAbnormalModuleNull::getNullInstance(),
                   &m_slowModule, &m_reflectModule, &m_heapModule, &m_paramCustomizeModule, &m_glowModule),
    m_eventUnits(),
    m_eventManageModule(&m_eventUnits),
    m_statusEventUnit(m_eventManageModule.getManageId(), 4),
    m_animCmdEventUnit(m_eventManageModule.getManageId(), 5),
    m_damageEventUnit(m_eventManageModule.getManageId(), 6),
    m_linkEventUnit(m_eventManageModule.getManageId(), 7),
    m_situationEventUnit(m_eventManageModule.getManageId(), 8),
    m_gimmickEventUnit(m_eventManageModule.getManageId(), 3),
    m_collisionHitEventUnit(m_eventManageModule.getManageId(), 0),
    m_collisionAttackEventUnit(m_eventManageModule.getManageId(), 1),
    m_collisionShieldEventUnit(m_eventManageModule.getManageId(), 0xE),
    m_collisionReflectorEventUnit(m_eventManageModule.getManageId(), 0xF),
    m_collisionSearchEventUnit(m_eventManageModule.getManageId(), 0x11),
    m_modelEventUnit(m_eventManageModule.getManageId(), 9),
    m_articleEventUnit(m_eventManageModule.getManageId(), 0xB),
    m_collisionCatchEventUnit(m_eventManageModule.getManageId(), 2),
    m_instanceId(create->m_index),
    m_kind(create->m_itemKind.m_kind),
    m_variation(create->m_itemKind.m_variation),
    m_createOwnerTaskId(create->m_createOwnerTaskId),
    m_lotCreateKind(static_cast<itKind>(-1)),
    m_customizer(itCustomizer<itNullCustomizer>::getInstance()),
    m_2260(0),
    m_itArchive(itManager::getInstance()->getItemKindArchive(create->m_kind, create->m_variation)),
    m_heapModule(Heaps::ItemInstance, Heaps::ItemInstance, Heaps::ItemInstance, 0),
    m_resourceIdAccesser(&moduleAccesser, m_itArchive->getBrresId(), m_itArchive->getBrresId(),
                         itManager::getInstance()->getItemKindArchiveId(create->m_kind, create->m_variation)),
    // MATCH-ONLY: the comma keeps the copy of the group before it is narrowed.
    m_resourceModule(m_itArchive, (0, itManager::getInstance()->getItemKindArchiveGroup(getItKind(), getItVariation())),
                     &m_resourceIdAccesser),
    m_modelNodeSetUps(3, 0),
    m_modelModule(&moduleAccesser, &m_modelNodeSetUps, getParam(itValueAccesser::Specialized_Param_Float_Scale), NULL,
                  soSingletonConcrete<soArrayNull<soModelVirtualNode> >::getInstance(),
                  soEventObserverRegistrationDescNull::getNullInstance()),
    m_motionTable(static_cast<const soMotionData*>(getIndefinite(0xA7F9)),
                  getParam(itValueAccesser::Anim_Param_Int_Motion_Num)),
    m_motionTransition(),
    m_otherAnims(3, 0),
    m_motionCaches(0),
    m_motionCacheModule(&m_motionCaches),
    m_motionModule(&moduleAccesser, &m_motionTable, &m_motionTransition,
                   soSingletonConcrete<soArrayNull<soPartialAnim> >::getInstance(), &m_otherAnims,
                   soSingletonConcrete<soArrayNull<soTransitionTermPack> >::getInstance(),
                   soSingletonConcrete<soArrayNull<u32> >::getInstance(), -1, false,
                   static_cast<soMotionAnimObjCacheModule*>(soMotionAnimObjCacheModuleNull::getNullInstance())),
    m_postureInterpolations(1, 0),
    m_postureModule(&moduleAccesser, &m_postureInterpolations, soEventObserverRegistrationDescNull::getNullInstance()),
    m_groundShapes(1, 0),
    m_groundModule(&moduleAccesser, &m_groundShapes, itGroundConditionCheckerImpl::getInstance(),
                   // HYPOTHESIS: the last parameter is really the ground tracer; its symbol names a registration desc.
                   reinterpret_cast<soEventObserverRegistrationDesc*>(&m_groundTracer)),
    m_groundTracer(),
    m_situationModule(m_eventManageModule.getManageId(), &moduleAccesser,
                      soEventObserverRegistrationDescNull::getNullInstance()),
    m_team(0x14),
    m_hitTeam(0x14),
    m_teamModule(&m_team, &m_hitTeam, &m_team, &moduleAccesser, soEventObserverRegistrationDescNull::getNullInstance()),
    m_attackParts(5, soCollisionAttackPart(static_cast<soCollision::Category>(3), false), 0),
    m_attackGroups(5, 0),
    m_attackAbsolutes(2, 0),
    m_collisionAttackModule(&moduleAccesser, getId(), static_cast<Category>(static_cast<u8>(getCategory())), &m_attackParts, &m_attackGroups, &m_attackAbsolutes,
                            soEventObserverRegistrationDescNull::getNullInstance(), false),
    m_hitParts(3, soCollisionHitPart(static_cast<soCollision::Category>(3), 0x3FF), 0),
    m_hitGroups(3, 0),
    m_hitGroupInfos(3, 0),
    m_collisionHitModule(&moduleAccesser, getId(), static_cast<Category>(static_cast<u8>(getCategory())), &m_hitParts, &m_hitGroups, &m_hitGroupInfos,
                         soEventObserverRegistrationDescNull::getNullInstance(), false),
    m_searchParts(1, soCollisionSearchPart(static_cast<soCollision::Category>(3)), 0),
    m_collisionSearchModule(&moduleAccesser, getId(), static_cast<u8>(getCategory()), &m_searchParts, false),
    m_shieldParts(1, soCollisionShieldPart(static_cast<soCollision::Category>(3), 2), 0),
    m_shieldGroupInfos(1, 0),
    m_shieldGroups(1, 0),
    m_shieldPresenter(&moduleAccesser),
    m_collisionShieldModule(&moduleAccesser, getId(), static_cast<u8>(getCategory()), &m_shieldParts, &m_shieldGroups, &m_shieldGroupInfos,
                            &m_shieldPresenter, 2, false),
    m_reflectorParts(1, soCollisionShieldPart(static_cast<soCollision::Category>(3), 3), 0),
    m_reflectorGroupInfos(1, 0),
    m_reflectorGroups(1, 0),
    m_catchParts(1, soCollisionCatchPart(static_cast<soCollision::Category>(1)), 0),
    m_collisionCatchModule(&moduleAccesser, getId(), static_cast<u8>(getCategory()), &m_catchParts,
                           soEventObserverRegistrationDescNull::getNullInstance(), false, true),
    m_reflectorPresenter(&moduleAccesser),
    m_collisionReflectorModule(&moduleAccesser, getId(), static_cast<u8>(getCategory()), &m_reflectorParts, &m_reflectorGroups,
                               &m_reflectorGroupInfos, &m_reflectorPresenter, 3, false),
    m_shieldReflectDir(),
    m_damages(3, 0),
    m_damageModule(&moduleAccesser, &m_damages, itDamageEffectorImpl::getInstance(), itDamageTransactorImpl::getInstance(),
                   soEventObserverRegistrationDescNull::getNullInstance()),
    m_catchModule(&moduleAccesser, -1),
    m_glowModule(&moduleAccesser),
    m_stopModule(&moduleAccesser),
    m_turnModule(&moduleAccesser),
    m_shakeTerms(4, 0),
    m_shakeModule(&moduleAccesser, &m_shakeTerms, s_shakeData),
    m_sound3dGeneratorAccesser(),
    m_soundModule(&moduleAccesser, &m_sound3dGeneratorAccesser, soSoundIdExchangerNull::getNullInstance(), true, false,
                  soEventObserverRegistrationDescNull::getNullInstance()),
    m_linkConnections(8, 0),
    m_linkModule(&moduleAccesser, &m_linkConnections),
    m_visibilityModule(&moduleAccesser, static_cast<soVisibilityData*>(getIndefinite(0xA7FE)), 2),
    m_controllerClatters(1, 0),
    m_controllerModule(&moduleAccesser, m_eventManageModule.getManageId(),
                       soSingletonConcrete<soArrayNull<soControllerImpl> >::getInstance(), &m_controllerClatters),
    m_cameraSubjects(1, 0),
    m_cameraModule(&moduleAccesser, &m_cameraSubjects,
                   fn_27_27F4D8(&m_cameraRanges, &m_cameraRange, getParam(itValueAccesser::Specialized_Param_Float_MapColl_Size_Up),
                                -getParam(itValueAccesser::Specialized_Param_Float_MapColl_Size_Down),
                                getParam(itValueAccesser::Specialized_Param_Float_MapColl_Size_HalfWidth)),
                   fn_27_27F520(&m_cameraClipSpheres, &m_cameraClipSphere,
                                getParam(itValueAccesser::Specialized_Param_Float_Clip_Sphere_R),
                                getParam(itValueAccesser::Specialized_Param_Float_Clip_Sphere_OffY)),
                   soEventObserverRegistrationDescNull::getNullInstance()),
    m_statusIntWorks(5, s_statusIntWorkInit, 0),
    m_statusFloatWorks(6, s_statusFloatWorkInit, 0),
    m_statusFlagWorks(7, soGeneralFlag<s32>(0), 0),
    m_statusWork(&m_statusIntWorks, &m_statusFloatWorks, &m_statusFlagWorks),
    m_intWorks(31, 0, 0),
    m_floatWorks(14, 0.0f, 0),
    m_flagWorks(16, soGeneralFlag<s32>(0), 0),
    m_generalWork(&m_intWorks, &m_floatWorks, &m_flagWorks),
    m_workManageModule(&moduleAccesser, soParamAccesserNull::getNullInstance()),
    m_statusTransition(),
    m_statusUniqProcesses(0),
    m_statusTable(static_cast<const soStatusData*>(getIndefinite(0xA7FA)),
                  getParam(itValueAccesser::Anim_Param_Int_Status_Num)),
    m_statusChangeRequests(1, s_statusChangeRequestInit, 0),
    m_statusModule(&moduleAccesser, &m_statusTable, &m_statusUniqProcesses, &m_statusWork, &m_statusTransition,
                   &m_statusChangeRequests, NULL, 0, 0),
    m_animCmdInterpreter1(m_eventManageModule.getManageId(), &m_animCmdStacks[1], 1, 1, -1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdInterpreter2(m_eventManageModule.getManageId(), &m_animCmdStacks[2], 2, 1, -1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdInterpreter3(m_eventManageModule.getManageId(), &m_animCmdStacks[3], 3, 1, -1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdInterpreter0(m_eventManageModule.getManageId(), &m_animCmdStacks[0], 0, 0, 1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdInterpreter4(m_eventManageModule.getManageId(), &m_animCmdStacks[4], 4, 1, -1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdInterpreter5(m_eventManageModule.getManageId(), &m_animCmdStacks[5], 5, 1, -1.0f, &soGeneralFlag<u8>(0).flag),
    m_animCmdStacks(),
    m_motionCmdTable1(static_cast<const acAnimCmdConv**>(getIndefinite(0xA801)),
                      getParam(itValueAccesser::Anim_Param_Int_Motion_Num)),
    m_motionCmdTable2(static_cast<const acAnimCmdConv**>(getIndefinite(0xA802)),
                      getParam(itValueAccesser::Anim_Param_Int_Motion_Num)),
    m_motionCmdTable3(static_cast<const acAnimCmdConv**>(getIndefinite(0xA803)),
                      getParam(itValueAccesser::Anim_Param_Int_Motion_Num)),
    m_statusCmdTable(static_cast<const acAnimCmdConv**>(getIndefinite(0xA804)),
                     getParam(itValueAccesser::Anim_Param_Int_Status_Num)),
    m_commonCmdTable1(static_cast<const acAnimCmdConv**>(getIndefinite(0xA7F8)), 0x10),
    m_commonCmdTable2(static_cast<const acAnimCmdConv**>(getIndefinite(0xA805)), 0x10),
    m_animCmdAddressPack1(&m_motionCmdTable1,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdAddressPack2(&m_motionCmdTable2,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdAddressPack3(&m_motionCmdTable3,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdAddressPack0(&m_statusCmdTable,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdAddressPack4(&m_commonCmdTable1,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdAddressPack5(&m_commonCmdTable2,
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(),
                          soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdModule(m_eventManageModule.getManageId(), &m_animCmdControlUnits),
    m_animCmdControlUnits(false),
    m_kineticModule(&moduleAccesser),
    m_effectContinuals(1, 0),
    m_effectHandles(1, s_effectHandleInit, 0),
    m_effectScreens(1, 0),
    m_effectModule(&moduleAccesser, &m_effectContinuals, getIndefinite(0xA800), &m_effectHandles,
                   soSingletonConcrete<soArrayNull<soEffectTime> >::getInstance(), NULL,
                   soEventObserverRegistrationDescNull::getNullInstance(), NULL, -1, NULL, &m_effectScreens),
    m_physicsModule(&moduleAccesser, NULL, soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::getInstance(), 1),
    m_areaElementChecker(),
    m_areaModule(&moduleAccesser, 3, &m_areaInstances, &m_areaContactLogs, &m_areaElementChecker, &m_areaWinds,
                 soEventObserverRegistrationDescNull::getNullInstance(), 1),
    m_areaInstances(0),
    m_areaContactLogs(0),
    m_areaWinds(1, 0),
    m_isPickUpArea(false),
    m_jostleModule(&moduleAccesser, 0, 0, s_jostleData),
    m_slowModule(&moduleAccesser),
    m_reflectModule(&moduleAccesser, 1),
    m_paramCustomizeModule(&moduleAccesser),
    m_articleId(-1),
    m_unk3D24(1),
    m_unk3D25(0),
    m_unk3D26(0),
    m_unk3D27(1),
    m_genId(static_cast<itGenId>(-1)),
    m_searchHitPos(),
    m_startInhaledPos(),
    m_slowHandle(),
    m_isActivatedInSlow(false) {
    setModuleAccesser(&moduleAccesser);
    m_customizer = itManager::getInstance()->getCustomizer(getItKind());
    m_unk3D2C = -1;
    soStatusEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soAnimCmdEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soLinkEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soSituationEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soCollisionAttackEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soCollisionShieldEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soCollisionReflectorEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soCollisionSearchEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soGimmickEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soEventPresenter<soArticleEventObserver>::setManageId(m_eventManageModule.getManageId());
    m_postureModule.initRot();
    bool isUseOwnModel;
    u32 brresId = create->m_brresId;
    brresId = brresId != 0xFFFF ? brresId : m_itArchive->getBrresId();
    m_resourceIdAccesser.setResIdPacked(brresId);
    m_resourceIdAccesser.setMdlResIndex(0);
    m_resourceIdAccesser.setTexResIndex(0);
    if (create->m_resourceModule != NULL) {
        if (static_cast<u32>(create->m_texResId) != 0xFFFF) {
            m_resourceIdAccesser.setTexResId(create->m_texResId);
        }
        m_resourceIdAccesser.setTexResIndex(create->m_texResIndex);
        m_resourceModule.setReference(create->m_resourceModule);
        m_resourceModule.setGroupNo(create->m_groupNo, 0xFF);
    } else {
        m_resourceModule.clearReference();
    }
    int flags = getParam(itValueAccesser::Anim_Param_Int_Model_Flag);
    int layer = getCustomizer()->onGetLayerType(this);
    m_modelModule.setDisposeInstanceImm(true);
    isUseOwnModel = false;
    if (itManager::getInstance()->isUseItemModel(getItKind()) || isUseOuterRes()) {
        isUseOwnModel = true;
    }
    int instanceKind = 2;
    if (isUseOwnModel) {
        instanceKind = 1;
    }
    m_modelModule.constructInstance(static_cast<gfSceneRoot::LayerType>(layer), flags, true, instanceKind, NULL, NULL, NULL, brresId, NULL, s_modelLoupeNo[0], 0x80);
    if (layer == 3 || layer == 5) {
        setRenderPriority(0xFF);
    }
    bool isUsePhysics = getCustomizer()->isUsePhysics(this);
    int noFile = s_noPhysicsFile;
    static_cast<soPhysicsModuleImpl*>(moduleAccesser.getPhysicsModule())->constructController(m_resourceModule.getResourceIdAccesser()->getAnmResId(), isUsePhysics ? 0 : noFile, noFile, 0, noFile, NULL, 0, -1);
    m_workManageModule.setWork(1, &m_generalWork);
    moduleAccesser.getCameraModule().setup();
    moduleAccesser.getCameraModule().setPri(0, -1);
    moduleAccesser.getCameraModule().setAdvPri(0, -1);
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter1, &m_animCmdAddressPack1), soGeneralFlag<s16>(2));
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter2, &m_animCmdAddressPack2), soGeneralFlag<s16>(2));
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter3, &m_animCmdAddressPack3), soGeneralFlag<s16>(2));
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter0, &m_animCmdAddressPack0), soGeneralFlag<s16>(1));
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter4, &m_animCmdAddressPack4), soGeneralFlag<s16>(8));
    m_animCmdModule.registInterpreter(soAnimCmdControlUnit(&m_animCmdInterpreter5, &m_animCmdAddressPack5), soGeneralFlag<s16>(8));
    soStatusUniqProcess* uniqProcesses[8] = {};
    uniqProcesses[Status::Standby] = itStatusUniqProcessStandby::getInstance();
    uniqProcesses[Status::Have] = itStatusUniqProcessHave::getInstance();
    m_statusModule.addRangeUniqProc(uniqProcesses, 8);
    getCustomizer()->onConstruct(this);
}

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

BaseItem::~BaseItem() { }

// Puts the item (new or taken from the pool) into play as the create record asks: kind, archive, resources, model,
// parameter tables, team, link to its owner, camera range and position.
void BaseItem::activate(itCreate* create) {
    m_isActivatedInSlow = false;
    if (soSlow::getInstance()->isOn()) {
        if (!itManager::getInstance()->isPassedProcessUpdate()) {
            if (soSlow::getInstance()->getKind() != 0) {
                m_isActivatedInSlow = true;
            }
        } else if (soSlow::getInstance()->getKind() != 2) {
            m_isActivatedInSlow = true;
        }
    }
    m_instanceId = create->m_index;
    m_kind = create->m_kind;
    m_variation = create->m_variation;
    m_createOwnerTaskId = create->m_createOwnerTaskId;
    m_lotCreateKind = static_cast<itKind>(-1);
    m_unk3D24 = 1;
    m_unk3D27 = 1;
    m_genId = static_cast<itGenId>(-1);
    m_2260 = 0;
    m_isShieldReflect = false;
    m_shieldReflectDir.m_x = m_shieldReflectDir.m_y = 0.0f;
    m_slowHandle.m_id = 0xFF;
    m_taskName = itManager::getInstance()->getItemKindName(m_kind);
    m_customizer = itManager::getInstance()->getCustomizer(m_kind);
    m_itArchive = itManager::getInstance()->getItemKindArchive(m_kind, m_variation);
    if (m_itArchive == NULL) {
        return;
    }
    int archiveId = itManager::getInstance()->getItemKindArchiveId(m_kind, m_variation);
    m_resourceIdAccesser.setResIdPacked(static_cast<u32>(create->m_brresId) != 0xFFFF ? create->m_brresId : m_itArchive->m_brresId);
    m_resourceIdAccesser.m_archiveId = archiveId;
    m_resourceIdAccesser.setMdlResIndex(0);
    m_resourceIdAccesser.setTexResIndex(0);
    int group = itManager::getInstance()->getItemKindArchiveGroup(m_kind, m_variation);
    if (create->m_resourceModule != NULL) {
        if (static_cast<u32>(create->m_texResId) != 0xFFFF) {
            m_resourceIdAccesser.setTexResId(create->m_texResId);
        }
        m_resourceIdAccesser.setTexResIndex(create->m_texResIndex);
        m_resourceModule.setReference(create->m_resourceModule);
        group = create->m_groupNo;
    } else {
        m_resourceModule.clearReference();
    }
    m_resourceModule.reset(m_itArchive, group);
    StageObject::activate(create->m_pos, create->m_lr, 0.0f, true);
    if (static_cast<u32>(m_createOwnerTaskId) != 0xFFFFFFFF) {
        if (m_linkModule.isLink(Link::No_CreateOwner)) {
            m_linkModule.unlink(Link::No_CreateOwner);
        }
        m_linkModule.link(Link::No_CreateOwner, m_createOwnerTaskId);
    }
    bool isUseOwnModel;
    int layer;
    u32 flags = 0x34F;
    if (m_kind == 0x86 || m_kind == 0x6B) {
        flags = 0x734F;
    }
    layer = m_customizer->onGetLayerType(this);
    m_modelModule.setDisposeInstanceImm(true);
    isUseOwnModel = false;
    if (itManager::getInstance()->isUseItemModel(m_kind) || isUseOuterRes()) {
        isUseOwnModel = true;
    }
    soModelModuleImpl::InstanceKind instanceKind = isUseOwnModel ? soModelModuleImpl::InstanceKind_Resource : soModelModuleImpl::InstanceKind_Default;
    m_modelModule.constructInstance(static_cast<gfSceneRoot::LayerType>(layer), flags, false, instanceKind, NULL, NULL, NULL, 0xFFFF, NULL, s_modelLoupeNo[0], 0x80);
    m_modelModule.activate();
    if (layer == 3 || layer == 5) {
        setRenderPriority(0xFF);
    }
    m_physicsModule.init(soValueAccesser::getConstantIndefinite(&moduleAccesser, 0xA7FF, 0), soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::getInstance());
    bool isUsePhysics = m_customizer->isUsePhysics(this);
    int noFile = s_noPhysicsFile;
    m_physicsModule.constructController(m_resourceModule.getResourceIdAccesser()->getAnmResId(), isUsePhysics ? 0 : noFile, noFile, 0, noFile, NULL, 0, -1);
    m_motionTable = soArrayContractibleTable<const soMotionData>(static_cast<const soMotionData*>(getIndefinite(0xA7F9)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B77, 0));
    m_statusTable = soArrayContractibleTable<const soStatusData>(static_cast<const soStatusData*>(getIndefinite(0xA7FA)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B78, 0));
    m_motionCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA801)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B77, 0));
    m_motionCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA802)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B77, 0));
    m_motionCmdTable3 = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA803)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B77, 0));
    m_statusCmdTable = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA804)), itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B78, 0));
    m_commonCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA7F8)), 0x10);
    m_commonCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(static_cast<const acAnimCmdConv**>(getIndefinite(0xA805)), 0x10);
    m_effectModule.unk50 = reinterpret_cast<s32>(getIndefinite(0xA800));
    m_jostleModule.unk44(0);
    m_customizer->onConstruct(this);
    m_teamModule.setTeam(create->m_teamNo, true);
    m_teamModule.setHitTeam(create->m_teamNo);
    setTeamOwnerTaskId(create->m_teamOwnerTaskId);
    reset(create->m_pos, create->m_lr, 0.0f);
    fn_27_27F4D8(&m_cameraRanges, &m_cameraRange, itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5B, 0), -itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5C, 0), itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5D, 0));
    m_cameraModule.resetCameraRange(0);
    fn_27_27F520(&m_cameraClipSpheres, &m_cameraClipSphere, itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5E, 0), itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5F, 0));
    Vec2f safePos;
    float safePosY = create->m_safePos->m_y;
    float safePosX = create->m_safePos->m_x;
    safePos.m_x = safePosX;
    safePos.m_y = safePosY;
    m_groundModule.setShapeSafePos(&safePos, 0);
    m_groundModule.update(1);
    m_cameraModule.update();
    Vec2f groundPos;
    float groundPosY = create->m_safePos->m_y;
    float groundPosX = create->m_safePos->m_x;
    groundPos.m_x = groundPosX;
    groundPos.m_y = groundPosY;
    m_groundModule.setShapeSafePos(&groundPos, 0);
    updateLogAttackInfo();
    if (m_isActivatedInSlow) {
        m_postureModule.rewind();
        m_groundModule.setGrCollisionMode(false);
        m_statusModule.changeStatusForce(0, &moduleAccesser);
    }
    if (unk2C_b5) { // HYPOTHESIS: the task is paused
        setPaused(false);
    }
}

void BaseItem::deactivate() {
    m_customizer->onDestruct(this);
    soGimmickEventArgs_Disable args;
    presentEventGimmick(&args, -1);
    const int& none = -1; // MATCH-ONLY: the reference keeps -1 in a register across the calls
    if (m_unk3D2C != 0xFFFFFFFF) {
        gfTask* task = gfTask::getTask(m_unk3D2C);
        if (task != NULL) {
            task->exit();
        }
        m_unk3D2C = none;
    }
    setNotifyArticleEventEject(0, m_moduleAccesser);
    m_linkModule.unlinkAll();
    m_physicsModule.destructController();
    m_modelModule.destructInstance();
    m_areaModule.clean();
    if (m_slowHandle.m_id != 0xFF) {
        const u8& ref = m_slowHandle.m_id;
        u8 request = ref;
        gfSlowManager::removeRequest(request);
        m_slowHandle.m_id = 0xFF;
    }
    StageObject::deactivate(true);
    m_groundModule.clean();
}

// Puts every module of the item back into the state it has at the start of its life and moves the item to a position.
static inline int getCameraAdvPri(int kind, int match) { int r = 0; if (kind == match) { r = 2; } return r; }

void BaseItem::reset(Vec3f* pos, float lr, float) {
    soWorkManageModuleImpl& work = m_workManageModule;
    work.clearAll(2);
    work.clearAll(1);
    work.setFloat(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD72, 0), Instance::Work::Float_Hp);
    work.setFloat(0.001f, Instance::Work::Float_Scale_Anim_Min);
    work.setFloat(1.0f, Instance::Work::Float_Scale_Anim_Max);
    work.setFloat(1.0f, Instance::Work::Float_Scale_Anim_Now);
    work.setFloat(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD71, 0), Instance::Work::Float_Base_Scale);
    work.setFloat(-1.0f, Instance::Work::Float_Inhaled_Count);
    work.setInt(-1, Instance::Work::Int_Life_Time_Max);
    work.setInt(-1, Instance::Work::Int_Life_Time);
    work.setInt(-1, Instance::Work::Int_Counter);
    work.setInt(-1, Instance::Work::Int_Counter_2);
    work.setInt(-1, Instance::Work::Int_Scale_Anim_Type);
    work.setInt(0, Instance::Work::Int_Scale_Anim_Node_Index);
    work.setInt(-1, Instance::Work::Int_Scale_Anim_Counter_Limit);
    work.setInt(-1, Instance::Work::Int_Target_Task_Id);
    work.setInt(-1, Instance::Work::Int_Child_Task_Id);
    work.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B71, 0), Instance::Work::Int_Hit_Kind);
    work.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6B, 0), Instance::Work::Int_Trait_Flag);
    int haveNodeIndex = *static_cast<int*>(getIndefinite(0xA806));
    if (isUseOuterRes()) {
        int nodeIndex = m_modelModule.getNodeId("HaveN");
        if (static_cast<u32>(nodeIndex) != 0xFFFFFFFF) {
            haveNodeIndex = nodeIndex;
        }
    } else if (!itManager::getInstance()->isUseItemModel(m_kind)) {
        haveNodeIndex = 0;
    }
    work.setInt(haveNodeIndex, Instance::Work::Int_Have_Node_Index);
    work.setInt(-1, Instance::Work::Int_No_Damage_Frame);
    work.setInt(-1, Instance::Work::Int_Throw_Frame);
    work.setInt(-1, Instance::Work::Int_Attack_Serial_Id);
    work.setInt(-1, Instance::Work::Int_Attack_Kind);
    work.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B7A, 0), Instance::Work::Int_Rotate_Node_Index);
    work.onFlag(Instance::Work::Flag_Vanish);
    m_modelModule.setTransNNodeId(m_modelModule.getNodeId("TransN"));
    m_modelModule.setScaleZ(m_customizer->isUseScaleZ(this) ? g_soWorld->m_8 : 1.0f);
    const s32& scaleTrait = static_cast<const soArray<s32>&>(m_intWorks).at(8);
    m_effectModule.ignoreScaleZ((scaleTrait >> 28) & 1);
    const s32& eatTrait = static_cast<const soArray<s32>&>(m_intWorks).at(8);
    work.setFlag((eatTrait & 0x84C00) == 0, Instance::Work::Flag_Eatable);
    int syncScale = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0);
    m_effectModule.setSyncScale(syncScale == 1);
    m_areaModule.clean();
    int areaNodeIndex = 0;
    s16 areaMask = 0;
    if (m_kind == 0x53) {
        areaNodeIndex = work.getInt(Instance::Work::Int_Have_Node_Index);
        areaMask |= soAreaData::SHAPE_MASK_LR;
    }
    {
        soAreaData& area = m_areaDatas[0];
        area.m_shapeType = soAreaInstance::Shape_Rectangle;
        area.m_group = 0x11;
        area.m_0x4 = 0x1C000000;
        area.m_0x8 = 0;
        area.m_shapeFlag.m_mask = 0;
        area.m_nodeIndex = 0;
        if (area.m_nodeIndex != 0) {
            area.m_shapeFlag.m_mask |= soAreaData::SHAPE_MASK_FOLLOW_NODE;
        }
        if (-1.0f == itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD53, 0) && -1.0f == itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD54, 0)) {
            area.m_range.m_x = 2.0f * itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5D, 0);
            area.m_range.m_y = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5B, 0) + itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5C, 0);
            area.m_offsetPos.m_x = 0.0f;
            float down = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5C, 0);
            area.m_offsetPos.m_y = 0.5f * area.m_range.m_y + -down;
        } else {
            float height = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD53, 0) - itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD54, 0);
            float width = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD56, 0) - itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD55, 0);
            area.m_range.m_x = width;
            area.m_range.m_y = height;
            area.m_offsetPos.m_x = 0.5f * width + itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD55, 0);
            area.m_offsetPos.m_y = 0.5f * height + itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD54, 0);
        }
        m_areaInstances.push(soAreaInstance());
    }
    {
        soAreaData& area = m_areaDatas[1];
        area.m_shapeType = soAreaInstance::Shape_Circle;
        area.m_group = 0x1A;
        area.m_0x4 = 0;
        area.m_0x8 = 0;
        area.m_shapeFlag.m_mask = soAreaData::SHAPE_MASK_STATUS_DISABLE;
        area.m_nodeIndex = 0;
        area.m_offsetPos.m_x = 0.0f;
        area.m_offsetPos.m_y = 0.0f;
        area.m_range.m_x = 0.0f;
        area.m_range.m_y = 0.0f;
        m_areaInstances.push(soAreaInstance());
    }
    GXColor color;
    color.r = 0x40;
    color.g = 0xC0;
    color.b = 0x40;
    color.a = 0x80;
    m_areaModule.setAreaDbgColor(1, color);
    int pickUpKind = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6A, 0);
    bool isPickUp = pickUpKind != 0 && pickUpKind != 1;
    m_isPickUpArea = isPickUp;
    bool isHeavy = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B69, 0) == 0;
    if (isPickUp) {
        soAreaData& area = m_areaDatas[2];
        area.m_shapeType = soAreaInstance::Shape_Rectangle;
        int group = 0x13;
        if (isHeavy) {
            group = 0x12;
        }
        area.m_group = group;
        area.m_0x4 = 0;
        area.m_0x8 = 0;
        area.m_shapeFlag.m_mask = areaMask;
        area.m_nodeIndex = areaNodeIndex;
        if (areaNodeIndex != 0) {
            area.m_shapeFlag.m_mask |= soAreaData::SHAPE_MASK_FOLLOW_NODE;
        }
        area.m_offsetPos.m_x = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD57, 0);
        area.m_offsetPos.m_y = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD58, 0);
        area.m_range.m_x = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD59, 0);
        area.m_range.m_y = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5A, 0);
        m_areaInstances.push(soAreaInstance());
    }
    soSet<soAreaData> areaSet;
    areaSet.m_elements = m_areaDatas;
    areaSet.m_size = m_areaInstances.size();
    m_areaModule.setup(&areaSet);
    m_areaModule.activate(m_taskId);
    m_areaModule.setLogOverThrough(true);
    m_jostleModule.unk10();
    if (0.0f == itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD53, 0) && 0.0f == itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD54, 0)) {
        work.offFlag(Instance::Work::Flag_Disable_Jostle);
        m_jostleModule.setByte47(0);
        m_jostleModule.setByte48(true);
    } else {
        m_jostleModule.setByte47(1);
        m_jostleModule.setByte48(false);
        work.onFlag(Instance::Work::Flag_Disable_Jostle);
    }
    int category = 3;
    if (getTrait() & 0x2000000) {
        category = 8;
    }
    for (int i = 0; i < m_hitParts.size(); i++) {
        m_hitParts.at(i).setSelfCategory(static_cast<soCollision::Category>(category));
    }
    void* hitData = getIndefinite(0xA7FB);
    if (hitData != NULL && (isUseOuterRes() || itManager::getInstance()->isUseItemModel(m_kind))) {
        moduleAccesser.getCollisionHitModule().add(static_cast<soSet<soCollisionHitData>*>(hitData), 0);
        moduleAccesser.getCollisionHitModule().activate(static_cast<int>(gfTask::getTaskId()), pos->m_x, m_postureModule.getScale(), lr, m_situationModule.getKind());
    } else if (itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD49, 0) > 0.0f) {
        soCollisionHitData data;
        data.m_startOffsetPos.m_x = 0.0f;
        data.m_startOffsetPos.m_y = 0.0f;
        data.m_startOffsetPos.m_z = 0.0f;
        data.m_endOffsetPos.m_x = 0.0f;
        data.m_endOffsetPos.m_y = 0.0f;
        data.m_endOffsetPos.m_z = 0.0f;
        data.m_size = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD49, 0);
        data.m_nodeIndex = 0;
        data.m_part = 0;
        data.m_height = soCollisionHitData::Height_Low;
        data.m_0x1c_3 = 0;
        data.m_shapeType = 1;
        soSet<soCollisionHitData> dataSet;
        dataSet.m_elements = &data;
        dataSet.m_size = 1;
        moduleAccesser.getCollisionHitModule().add(&dataSet, 0);
        moduleAccesser.getCollisionHitModule().activate(static_cast<int>(gfTask::getTaskId()), pos->m_x, m_postureModule.getScale(), lr, m_situationModule.getKind());
    }
    moduleAccesser.getCollisionHitModule().setCheckCatch(false, 0);
    void* shieldData = getIndefinite(0xA7FC);
    if (shieldData != NULL) {
        m_collisionReflectorModule.add(static_cast<soCollisionReflectorGroupData*>(shieldData), 0);
    }
    int taskId = m_taskId;
    float scale = m_postureModule.getScale();
    m_collisionReflectorModule.activate(taskId, pos->m_x, scale, lr);
    m_collisionReflectorModule.clearAll();
    m_reflectCount = 0;
    if (getTrait() & 0xC00) {
        int teamOwnerId = m_teamModule.getTeamOwnerId();
        if (static_cast<u32>(teamOwnerId) != 0xFFFFFFFF) {
            gfTask* task = gfTask::getTask(teamOwnerId);
            Fighter* fighter = task != NULL ? dynamic_cast<Fighter*>(task) : NULL;
            if (fighter != NULL) {
                m_collisionAttackModule.setReactionMul(1.0f + 0.25f * fighter->getOwner()->getAutoHandi());
            }
        }
    }
    m_modelModule.setScale(work.getFloat(Instance::Work::Float_Base_Scale));
    m_kineticModule.m_kineticFlag = m_customizer->getKineticFlags(this);
    m_kineticModule.setSlopeType(static_cast<itParam::SlopeType>(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6E, 0)));
    m_groundModule.clean();
    void* groundData = getIndefinite(0xA7FD);
    if (groundData != NULL) {
        m_groundModule.setup(groundData, m_taskId, 0);
    } else {
        float side = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5D, 0);
        float down = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5C, 0);
        down = -down;
        float up = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5B, 0);
        m_groundShapeData.m_kind = soGroundShapeImpl::Shape_Rhombus;
        m_groundShapeData.m_f4 = up;
        m_groundShapeData.m_f8 = down;
        m_groundShapeData.m_fC = side;
        soGroundShapeData* shapes[1] = { &m_groundShapeData };
        // HYPOTHESIS: the original set is a plain aggregate (its size comes from an initializer image); its type is unknown.
        struct {
            soGroundShapeData** m_elements;
            u32 m_size;
        } shapeSet = { shapes, 1 };
        m_groundModule.setup(&shapeSet, m_taskId, 0);
    }
    m_groundModule.activate(m_taskId, reinterpret_cast<Vec2f*>(pos));
    m_groundModule.setTargetLineCategory(static_cast<grCollisionLine::CategoryMask>(3), 0);
    static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setNodes(0, 0, 0.0f);
    int activeState;
    int pri;
    int advPri;
    int cameraKind = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B70, 0);
    switch (cameraKind) {
        case 1:
        case 3:
            activeState = 0;
            pri = 0;
            advPri = getCameraAdvPri(cameraKind, 3);
            break;
        case 2:
        case 4:
            activeState = 2;
            pri = 0;
            advPri = getCameraAdvPri(cameraKind, 4);
            break;
        case 0:
        default:
            activeState = 1;
            pri = 0;
            advPri = 0;
            break;
    }
    for (int i = 0; i < m_cameraSubjects.size(); i++) {
        m_cameraSubjects.at(i).m_activeState = activeState;
        m_cameraSubjects.at(i).setPri(pri);
        m_cameraSubjects.at(i).setAdvPri(advPri);
    }
    m_strongestAttackPower = 0.0f;
    m_hitStopFrames = 0;
    m_attackHitTaskId = -1;
    m_searchHitTaskId = -1;
    m_15672 = -1;
    m_15676 = -1;
    searchHitCollisionIndex = 0;
    m_15681 = 0;
    m_unk3D24 = 1;
    m_unk3D25 = 0;
    m_unk3D26 = 0;
    m_startInhaledPos = Vec3f(0.0f, 0.0f, 0.0f);
    if (m_kind == 0xA || m_kind == 0x98) {
        bool isCapsule = m_kind == 0xA;
        m_groundModule.constructGrCollision(m_resourceModule.getResourceIdAccesser()->getAnmResId(), 3, static_cast<Heaps::HeapType>(0xE), 0, isCapsule, isCapsule);
    }
    updateNodeSRT();
    m_motionModule.setAnimObjCacheModule(&m_motionCacheModule);
    int motionNum = m_motionModule.getNum();
    int cacheNum = 0;
    for (int i = 1; i < motionNum; i++) {
        if (cacheNum >= 4) {
            break;
        }
        m_motionModule.cacheAnimChrForce(i);
        cacheNum++;
    }
    if (getTrait() & 0x400) {
        m_soundModule.setCheckSoundGroup(m_itArchive->getSoundGroup());
    }
    m_customizer->onReset(this);
    if (!m_isActivatedInSlow) {
        if (soSlow::getInstance()->isOn()) {
            m_postureModule.rewind();
        }
        m_statusModule.changeStatusForce(1, &moduleAccesser);
    }
}

void BaseItem::remove() {
    itManager::getInstance()->removeItem(this);
}

int BaseItem::getArticleId() {
    return m_articleId;
}

s16 BaseItem::getArticleEventManageId() {
    return m_eventManageModule.getManageId();
}

// HYPOTHESIS: the item's motion module sits at 0xC08.
void BaseItem::changeMotion(int motionKind, bool keepFrame) {
    soMotionChangeParam param;
    float frame = keepFrame == true ? m_motionModule.getFrame() : 0.0f;
    param.m_kind = motionKind;
    param.m_frame = frame;
    param.m_rate = 1.0f;
    param._12 = 0;
    param._13 = 0;
    param._14 = keepFrame;
    param._15 = 0;
    m_motionModule.changeMotionRequest(&param);
}

void BaseItem::changeStatus(int statusKind) {
    m_statusModule.changeStatusRequest(statusKind, &moduleAccesser);
}

// Hides or shows the item; the effects follow it unless the "sync visibility" flag is off. The Force variant also
// pauses the effects while the item is hidden.
void BaseItem::setVisibilityWhole(bool visible) {
    m_visibilityModule.setWhole(visible);
    u32 synced = m_effectModule.isSyncVisibility();
    volatile bool* syncFlag = &m_unk3D27;
    if (*syncFlag != synced) {
        m_effectModule.setSyncVisibility(*syncFlag);
        soEffectModuleImpl& effect = m_effectModule;
        effect.setWhole(*syncFlag ? visible : true);
    }
    if (m_unk3D26 != 0) {
        m_effectModule.reqPause(false);
        m_unk3D26 = 0;
    }
}

void BaseItem::setVisibilityWholeForce(bool visible) {
    m_visibilityModule.setWhole(visible);
    if (m_effectModule.isSyncVisibility() != 1) {
        m_effectModule.setSyncVisibility(true);
        m_effectModule.setWhole(visible);
    }
    bool hidden = visible == 0;
    m_unk3D26 = hidden;
    m_effectModule.reqPause(hidden);
}

u8 BaseItem::getVisibilityWhole() {
    return m_visibilityModule.getWhole();
}

void BaseItem::setSituationKind(SituationKind kind) {
    m_situationModule.setKind(kind, false);
}

bool BaseItem::isConstraint(bool) {
    return m_linkModule.isModelConstraint();
}

void BaseItem::setConstraintTargetNode(int node) {
    moduleAccesser.getLinkModule().setModelConstraintTargetNode(node);
}

void BaseItem::setAttackPowerMulPattern(float pattern) {
    m_paramCustomizeModule.setAttackPowerMulPattern(pattern);
}

void BaseItem::setLogAttackInfo(soLogAttackInfo* __restrict info) {
    m_workManageModule.setInt(info->_0, Instance::Work::Int_Attack_Serial_Id);
    m_workManageModule.setInt(info->_4, Instance::Work::Int_Attack_Kind);
}

soLogAttackInfo BaseItem::getLogAttackInfo() const {
    BaseItem* self = const_cast<BaseItem*>(this);
    int kind = self->m_workManageModule.getInt(Instance::Work::Int_Attack_Kind);
    return soLogAttackInfo(self->m_workManageModule.getInt(Instance::Work::Int_Attack_Serial_Id), kind);
}

// Takes the attack log entry and the attack power over from the item that created this one.
void BaseItem::updateLogAttackInfo() {
    BaseItem* creater = getCreaterItem();
    if (creater != NULL) {
        setLogAttackInfo(&creater->getLogAttackInfo());
        m_paramCustomizeModule.setAttackPowerMulPattern(creater->m_paramCustomizeModule.getAttackPowerMulPattern());
    } else {
        soArticle::updateLogAttackInfo(soExternalValueAccesser::getTeamOwnerId(this));
    }
}

// 'e' is the extra animation command group that items observe on top of the StageObject default.
bool BaseItem::isObserv(char group) {
    return StageObject::isObserv(group) || group == 'e';
}

// The animation commands of the item group ('e', see AnimCmd::Type); the other groups go to the StageObject.
bool BaseItem::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getGroup() != 'e' || acmd->getType() <= -1 || acmd->getType() >= 0x22) {
        return StageObject::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
    int argNum = acmd->getArgNum();
    soWorkManageModuleImpl* work = &m_workManageModule;
    switch (acmd->getType()) {
    case AnimCmd::Type_Create_Item:
    case AnimCmd::Type_Create_Item_Angle: {
        int kind = args.getInt(0);
        int variation = 0;
        if (argNum > 1) {
            variation = args.getInt(1);
        }
        Vec3f pos(0.0f, 0.0f, 0.0f);
        if (argNum > 2) {
            pos.m_x = args.getFloat(2);
        }
        if (argNum > 3) {
            pos.m_y = args.getFloat(3);
        }
        if (argNum > 4) {
            pos.m_z = args.getFloat(4);
        }
        Vec3f speed(0.0f, 0.0f, 0.0f);
        if (acmd->getType() == AnimCmd::Type_Create_Item_Angle) {
            float angle = 0.0f;
            float power = 0.0f;
            if (argNum > 5) {
                angle = args.getFloat(5);
            }
            if (argNum > 6) {
                power = args.getFloat(6);
            }
            if (argNum > 7) {
                return true;
            }
            mtSinCosf(0.0174532924f * angle, &speed.m_y, &speed.m_x);
            Vec3fScale(&speed, &speed, power);
        } else {
            if (argNum > 5) {
                speed.m_x = args.getFloat(5);
            }
            if (argNum > 6) {
                speed.m_y = args.getFloat(6);
            }
            if (argNum > 7) {
                speed.m_z = args.getFloat(7);
            }
        }
        float lr = 1.0f;
        int createOwnerTaskId = m_taskId;
        soResourceModule* resourceModule = NULL;
        u8 groupNo = 0;
        int brresId = 0xFFFF;
        int texResIndex = 0;
        int texResId = 0xFFFF;
        if (m_kind == 0x5C && isUseOuterRes()) {
            resourceModule = m_resourceModule.unk24;
            int ownGroup = itManager::getInstance()->getItemKindArchiveGroup(m_kind, m_variation);
            groupNo = m_resourceModule.getGroupNo(0) + (itManager::getInstance()->getItemKindArchiveGroup(kind, variation) - ownGroup);
            createOwnerTaskId = m_createOwnerTaskId;
            brresId = m_resourceIdAccesser.getMdlResId();
            texResIndex = m_resourceIdAccesser.getTexResIndex();
            texResId = m_resourceIdAccesser.getTexResId();
        }
        if (kind == 0xB && !itManager::getInstance()->isItemSwitch(kind)) {
            return true;
        }
        Vec3f safePos = pos;
        if ((getTrait() & 0x20000000) != 0 && itManager::getInstance()->isWeaponItem(kind)) {
            safePos = Vec3f(m_groundModule.getCenterPos(0), 0.0f);
        }
        BaseItem* item = itManager::getInstance()->createBaseItem(&safePos, &pos, lr, static_cast<itKind>(kind), variation, createOwnerTaskId,
            m_teamModule.getTeamOwnerId(), resourceModule, groupNo, brresId, texResIndex, texResId, m_teamModule.getTeam()->getNo());
        if (item != NULL) {
            item->updateOwnerScale(this);
            work->setInt(item->m_taskId, Instance::Work::Int_Child_Task_Id);
            speed.m_x *= m_postureModule.getLr();
            item->m_kineticModule.addSpeed(&speed, &this->moduleAccesser);
            if ((item->getTrait() & 0x4000) != 0) {
                if (speed.m_x > 0.0f) {
                    item->resetLr(1.0f);
                }
                if (speed.m_x < 0.0f) {
                    item->resetLr(-1.0f);
                } else {
                    item->resetLr(m_postureModule.getLr());
                }
            }
        }
        return true;
    }
    case AnimCmd::Type_Remove:
        itManager::getInstance()->removeItem(this);
        return true;
    case AnimCmd::Type_Lot_Create: {
        int genId = argNum > 0 ? args.getInt(0) : m_kind;
        Vec2f offset(0.0f, 0.0f);
        if (argNum > 1) {
            offset.m_x = args.getFloat(1);
        }
        if (argNum > 2) {
            offset.m_y = args.getFloat(2);
        }
        lotCreate(static_cast<itGenId>(genId), &offset);
        return true;
    }
    case 2: { // evaluates "id = value op value op value ..." into a work value
        float value = 0.0f;
        int op = '=';
        for (int i = 1; i < argNum; i++) {
            const acCmdArg& arg = acGetCmdArg(args.m_argList.argList, i);
            if (arg.getArgType() == 4) {
                const char* text = arg.getStringData();
                if (text != NULL) {
                    op = *text;
                    continue;
                }
                return true;
            }
            float operand;
            if (arg.getArgType() == 1) {
                operand = arg.getFloatData();
            } else if (arg.getArgType() == 0) {
                operand = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                u32 id = arg.getValueIndexData();
                if (static_cast<int>((id >> 24) & 0xF) == 0) {
                    operand = soValueAccesser::getValueInt(moduleAccesser, id);
                } else {
                    operand = soValueAccesser::getValueFloat(moduleAccesser, id);
                }
            } else {
                return true;
            }
            if (op == '=') {
                value = operand;
            } else if (op == '+') {
                value += operand;
            } else if (op == '-') {
                value -= operand;
            } else if (op == '*') {
                value *= operand;
            } else if (op == '/' && 0.0f != operand) {
                value /= operand;
            } else {
                return true;
            }
        }
        u32 id = args.getValueIndex(0);
        int idKind = id >> 28;
        bool isWork = false;
        if (idKind > 0 && idKind < 3) {
            isWork = true;
        }
        if (!isWork) {
            return true;
        }
        if (static_cast<int>((id >> 24) & 0xF) == 0) {
            work->setInt(static_cast<int>(value), id);
        } else {
            work->setFloat(value, id);
        }
        return true;
    }
    case AnimCmd::Type_Set_Rot: {
        Vec3f rot(0.0f, 0.0f, 0.0f);
        rot.m_x = args.getFloat(0);
        rot.m_y = args.getFloat(1);
        rot.m_z = argNum >= 3 ? args.getFloat(2) : 0.0f;
        if (args.m_errorOnValueFetch) {
            return true;
        }
        resetRotation(&rot);
        return true;
    }
    case AnimCmd::Type_Set_Life_Time: {
        int lifeTimeMax = work->getInt(Instance::Work::Int_Life_Time_Max);
        int lifeTime = 900;
        if (argNum > 0) {
            lifeTime = args.getInt(0);
        }
        if (work->getInt(Instance::Work::Int_Life_Time_Max) < 0) {
            work->setInt(lifeTime, Instance::Work::Int_Life_Time_Max);
        }
        work->setInt(lifeTime, Instance::Work::Int_Life_Time);
        if (lifeTimeMax >= 0 && (getTrait() & 0x4C00) == 0 && !m_visibilityModule.isVisible()) {
            m_unk3D24 = 1;
            setVisibilityWhole(1);
        }
        return true;
    }
    case AnimCmd::Type_Set_Counter: {
        int counter = 0;
        if (argNum > 0) {
            counter = args.getInt(0);
        }
        if (argNum > 1) {
            counter += randi(args.getInt(1) - counter);
        }
        work->setInt(counter, Instance::Work::Int_Counter);
        return true;
    }
    case AnimCmd::Type_Set_Scale_Anim: {
        int type = args.getInt(0);
        s32 limit = argNum > 1 ? args.getInt(1) : -1;
        float scaleMin = argNum > 2 ? args.getFloat(2) : 0.001f;
        float scaleMax = argNum > 3 ? args.getFloat(3) : 1.0f;
        float scaleNow;
        if (argNum > 4) {
            scaleNow = args.getFloat(4);
        } else {
            scaleNow = 1.0f;
        }
        work->setInt(0, Instance::Work::Int_Scale_Anim_Node_Index);
        work->setInt(type, Instance::Work::Int_Scale_Anim_Type);
        work->setInt(0, Instance::Work::Int_Scale_Anim_Counter);
        work->setInt(limit, Instance::Work::Int_Scale_Anim_Counter_Limit);
        work->setFloat(scaleMin, Instance::Work::Float_Scale_Anim_Min);
        work->setFloat(scaleMax, Instance::Work::Float_Scale_Anim_Max);
        work->setFloat(scaleNow, Instance::Work::Float_Scale_Anim_Now);
        updateNodeSRT();
        updateScaleAnim();
        return true;
    }
    case AnimCmd::Type_Search_Target: {
        int type = Target::Near_Fighter;
        if (argNum > 0) {
            type = args.getInt(0);
        }
        Vec3f pos(0.0f, 0.0f, 0.0f);
        int taskId = -1;
        if (!searchTarget(&taskId, &pos, type)) {
            work->offFlag(Instance::Work::Flag_Target_Found);
            return true;
        }
        pos.m_x += argNum > 1 ? args.getFloat(1) : 0.0f;
        pos.m_y += argNum > 2 ? args.getFloat(2) : 0.0f;
        pos.m_z += argNum > 3 ? args.getFloat(3) : 0.0f;
        work->onFlag(Instance::Work::Flag_Target_Found);
        work->setInt(taskId, Instance::Work::Int_Target_Task_Id);
        work->setFloat(pos.m_x, Instance::Work::Float_Target_Pos_X);
        work->setFloat(pos.m_y, Instance::Work::Float_Target_Pos_Y);
        bool isNewTarget = static_cast<u32>(taskId) != 0xFFFFFFFF;
        if (m_linkModule.isLink(Link::No_Target)) {
            if (static_cast<u32>(taskId) != static_cast<u32>(m_linkModule.getParentTaskId(Link::No_Target))) {
                m_linkModule.unlink(Link::No_Target);
            } else {
                isNewTarget = false;
            }
        }
        if (isNewTarget) {
            m_linkModule.link(Link::No_Target, taskId);
        }
        return true;
    }
    case AnimCmd::Type_Warp_Pos_Target:
    case AnimCmd::Type_Set_Pos_Target: {
        int type = args.getInt(0);
        Vec3f target(0.0f, 0.0f, 0.0f);
        int taskId = -1;
        if (!searchTarget(&taskId, &target, type)) {
            return true;
        }
        Vec3f pos(0.0f, 0.0f, 0.0f);
        pos.m_x = argNum > 1 ? args.getFloat(1) : 0.0f;
        pos.m_y = argNum > 2 ? args.getFloat(2) : 0.0f;
        pos.m_z = argNum > 3 ? args.getFloat(3) : 0.0f;
        pos += target;
        if (acmd->getType() == AnimCmd::Type_Warp_Pos_Target) {
            if (argNum > 4) {
                Vec2f safePos(0.0f, 0.0f);
                safePos.m_x = argNum > 4 ? args.getFloat(4) : 0.0f;
                safePos.m_y = argNum > 5 ? args.getFloat(5) : 0.0f;
                m_groundModule.relocate(reinterpret_cast<Vec2f*>(&pos), 0);
                m_postureModule.initPos(&pos);
                updateNodeSRT();
                m_groundModule.setShapeSafePos(&safePos, 0);
                m_groundModule.update(1);
                m_groundModule.setShapeSafePos(&safePos, 0);
            } else {
                warp(&pos);
            }
        } else {
            move(&pos);
        }
        return true;
    }
    case AnimCmd::Type_Subtract_Hp: {
        float damage = args.getFloat(0);
        float hp = work->getFloat(Instance::Work::Float_Hp) - damage;
        if (hp <= 0.0f) {
            work->onFlag(Status::Work::Flag_Dead);
            hp = 0.0f;
        }
        work->setFloat(hp, Instance::Work::Float_Hp);
        return true;
    }
    case AnimCmd::Type_Set_Scale:
        m_postureModule.setScale(args.getFloat(0));
        return true;
    case AnimCmd::Type_Get_Node_Global_Pos: {
        int node = args.getInt(0);
        if (node < 0) {
            return true;
        }
        Vec3f pos;
        if (argNum > 4) {
            Vec3f offset(0.0f, 0.0f, 0.0f);
            if (argNum > 4) {
                offset.m_x = args.getFloat(4);
            }
            if (argNum > 5) {
                offset.m_y = args.getFloat(5);
            }
            if (argNum > 6) {
                offset.m_z = args.getFloat(6);
            }
            pos = m_modelModule.getNodeGlobalPosition(node, &offset, false, false);
        } else {
            pos = m_modelModule.getNodeGlobalPosition(node, false);
        }
        if (argNum > 1) {
            work->setFloat(pos.m_x, args.getValueIndex(1));
        }
        if (argNum > 2) {
            work->setFloat(pos.m_y, args.getValueIndex(2));
        }
        if (argNum > 3) {
            work->setFloat(pos.m_z, args.getValueIndex(3));
        }
        return true;
    }
    case AnimCmd::Type_Get_Node_Global_Rot: {
        int node = args.getInt(0);
        if (node < 0) {
            return true;
        }
        Vec3f rot = m_modelModule.getNodeGlobalRotation(node, false);
        if (argNum > 1) {
            work->setFloat(rot.m_x, args.getValueIndex(1));
        }
        if (argNum > 2) {
            work->setFloat(rot.m_y, args.getValueIndex(2));
        }
        if (argNum > 3) {
            work->setFloat(rot.m_z, args.getValueIndex(3));
        }
        return true;
    }
    case AnimCmd::Type_Get_Dist_Vector: {
        Vec3f from(args.getFloat(0), args.getFloat(1), args.getFloat(2));
        Vec3f to(args.getFloat(3), args.getFloat(4), args.getFloat(5));
        Vec3f dist = to - from;
        dist.normalize();
        if (argNum > 9) {
            Vec3fScale(&dist, &dist, args.getFloat(9));
            if (args.m_errorOnValueFetch) {
                return true;
            }
        }
        if (argNum > 6) {
            work->setFloat(dist.m_x, args.getValueIndex(6));
        }
        if (argNum > 7) {
            work->setFloat(dist.m_y, args.getValueIndex(7));
        }
        if (argNum > 8) {
            work->setFloat(dist.m_z, args.getValueIndex(8));
        }
        return true;
    }
    case AnimCmd::Type_Shoot: {
        float lr;
        if (argNum > 0) {
            lr = args.getFloat(0);
        } else {
            lr = m_postureModule.getLr();
        }
        int count = argNum > 1 ? args.getInt(1) : 0;
        float speed = argNum > 2 ? args.getFloat(2) : 0.0f;
        if (args.m_errorOnValueFetch) {
            return true;
        }
        if (0.0f == lr && m_linkModule.isLink(Link::No_Have)) {
            lr = m_linkModule.getParentLr(Link::No_Have);
        }
        m_customizer->onShoot(this, count, lr, speed);
        return true;
    }
    case AnimCmd::Type_Set_Notify_Article_Event_Eject:
        setNotifyArticleEventEject(args.getInt(0), m_moduleAccesser);
        return true;
    case 0x13: { // draws one of the given rates and stores its index in a work value
        u32 id = args.getValueIndex(0);
        float total = 0.0f;
        float rates[10];
        int num = 0;
        for (int i = 0; i < argNum - 1 && i < 10; i++) {
            rates[i] = args.getFloat(i + 1);
            total += rates[i];
            num++;
        }
        int result = 0;
        float value = total * randf();
        float sum = 0.0f;
        for (int i = 0; i < num; i++) {
            sum += rates[i];
            if (value <= sum || i == num - 1) {
                result = i;
                break;
            }
        }
        work->setInt(result, id);
        return true;
    }
    case AnimCmd::Type_Get_Target_Pos: {
        int type = args.getInt(0);
        Vec3f pos(0.0f, 0.0f, 0.0f);
        int taskId = -1;
        if (!searchTarget(&taskId, &pos, type)) {
            return true;
        }
        if (argNum > 1) {
            work->setFloat(pos.m_x, args.getValueIndex(1));
        }
        if (argNum > 2) {
            work->setFloat(pos.m_y, args.getValueIndex(2));
        }
        if (argNum > 3) {
            work->setFloat(pos.m_z, args.getValueIndex(3));
        }
        work->onFlag(Instance::Work::Flag_Target_Found);
        return true;
    }
    case AnimCmd::Type_Remove_Eatable_Target_Item: {
        u32 taskId = work->getInt(Instance::Work::Int_Target_Task_Id);
        if (taskId != 0xFFFFFFFF) {
            BaseItem* target = castTask<BaseItem>(taskId);
            if (target != NULL && target != this && target->isEatable() && target->isActiveArticle()) {
                itManager::getInstance()->removeItem(target);
            }
        }
        return true;
    }
    case AnimCmd::Type_Disable_Eatable_Target_Item_Pickup: {
        u32 taskId = work->getInt(Instance::Work::Int_Target_Task_Id);
        if (taskId != 0xFFFFFFFF) {
            BaseItem* target = castTask<BaseItem>(taskId);
            if (target != NULL && target != this && target->isEatable() && target->isActiveArticle()) {
                target->setPickUpAreaRequest(false);
            }
        }
        return true;
    }
    case 0x17: { // sets the sound effects of the bound and of the water
        int boundSe = args.getInt(0);
        int waterSe = 0;
        if (argNum > 1) {
            waterSe = args.getInt(1);
        }
        work->setInt(boundSe, Instance::Work::Int_SE_Bound_Id);
        work->setInt(waterSe, Instance::Work::Int_SE_Water_Id);
        return true;
    }
    case 0x18: { // shifts the camera
        Vec3f rot(0.0f, 0.0f, 0.0f);
        rot.m_x = args.getFloat(0);
        rot.m_y = args.getFloat(1);
        if (argNum > 2) {
            rot.m_z = args.getFloat(2);
        }
        cmAIController* controller = g_cmAIController;
        if (controller != NULL) {
            if (g_ftManager->isProcessTechnique() == true) {
                return true;
            }
            Vec2f offset(0.0f, 0.0f);
            controller->setUserOffset(rot, offset);
        }
        return true;
    }
    case AnimCmd::Type_Request_Slow: {
        int rate = args.getInt(0);
        if (m_slowHandle.m_id == 0xFF) {
            m_slowHandle.m_id = gfSlowManager::requestSlow(rate).m_id;
        }
        return true;
    }
    case AnimCmd::Type_Remove_Slow:
        if (m_slowHandle.m_id != 0xFF) {
            const u8& ref = m_slowHandle.m_id;
            u8 request = ref;
            gfSlowManager::removeRequest(request);
            m_slowHandle.m_id = 0xFF;
        }
        return true;
    case AnimCmd::Type_Set_Team: {
        int ownerTaskId = args.getInt(0);
        int teamNo = args.getInt(1);
        StageObject* owner = castTask<StageObject>(ownerTaskId);
        if (owner != NULL) {
            setTeamOwnerTaskId(soExternalValueAccesser::getTeamOwnerId(owner));
        } else {
            setTeamOwnerTaskId(-1);
            m_teamModule.setTeam(teamNo, true);
            m_teamModule.setHitTeam(teamNo);
        }
        return true;
    }
    case AnimCmd::Type_Enable_Area:
    case AnimCmd::Type_Disable_Area: {
        int area = args.getInt(0);
        if (acmd->getType() == AnimCmd::Type_Enable_Area) {
            int unk = -1;
            if (argNum > 1) {
                unk = args.getInt(0);
            }
            if (area == Area::Pickup) {
                m_isPickUpArea = true;
                if (work->getInt(Instance::Work::Int_No_Damage_Frame) > 0) {
                    return true;
                }
            }
            m_areaModule.enableArea(area, true, unk);
        } else {
            if (area == Area::Pickup) {
                m_isPickUpArea = false;
            }
            m_areaModule.enableArea(area, false, -1);
        }
        return true;
    }
    }
    m_customizer->onNotifyEventAnimCmd(this, acmd, moduleAccesser, unk3);
    return false;
}

bool BaseItem::isActiveArticle() {
    return isActive();
}

// Collects the fighters (and their sub fighters) the item may interact with; flag 1 leaves out the fighters of the item's own team.
int BaseItem::enumFighter(StageObject** out, u32 flags) {
    ftManager* manager = g_ftManager;
    int team = -1;
    if ((flags & 1) != 0) {
        team = m_teamModule.getTeam()->getNo();
    }
    StageObject* fighters[2];
    int entryIds[12];
    // HYPOTHESIS: the argument of enumEntryId is really the array that receives the entry ids.
    int entryCount = manager->enumEntryId(entryIds);
    int added = 0;
    for (int i = 0; i < entryCount; i++) {
        int entryId = entryIds[i];
        fighters[0] = manager->getFighter(entryId, -1);
        fighters[1] = manager->getSubFighter(entryId);
        int fighterTeam;
        if (team == -1 || (fighterTeam = manager->getTeam(entryId, true, true), fighterTeam != team)) { // MATCH-ONLY: the team in a local, compared first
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

// HYPOTHESIS: helper name. The squared distance between two points.
static inline float itDistanceSq(Vec3f& a, Vec3f& b) {
    return (a - b).lengthSq();
}

// HYPOTHESIS: helper name.
static inline float itApplyScale(float scale, float size) {
    return scale * size;
}

// Searches the target the type asks for (see Target::Type): fills in its position and, when it is an object, its task.
bool BaseItem::searchTarget(int* taskId, Vec3f* pos, int type) {
    *taskId = -1;
    pos->m_x = 0.0f;
    pos->m_y = 0.0f;
    pos->m_z = 0.0f;
    if (m_customizer->onSearchTarget(this, taskId, pos, type)) {
        return true;
    }
    float size; // the scaled size, shared by the two cases outside the camera
    switch (type) {
    case Target::None:
        pos->m_x = pos->m_y = pos->m_z = 0.0f;
        break;
    case Target::Current_Target: {
        soWorkManageModuleImpl* work = &m_workManageModule;
        *taskId = work->getInt(Instance::Work::Int_Target_Task_Id);
        pos->m_x = work->getFloat(Instance::Work::Float_Target_Pos_X);
        pos->m_y = work->getFloat(Instance::Work::Float_Target_Pos_Y);
        break;
    }
    case Target::Myself:
        *pos = m_postureModule.getPos();
        break;
    case Target::Near_Fighter:
    case Target::Near_Fighter_All: {
        Vec3f itemPos = m_postureModule.getPos();
        float nearest = 1.0e10f;
        int found = -1;
        StageObject* fighters[9];
        int num = enumFighter(fighters, type != Target::Near_Fighter_All);
        for (int i = 0; i < num; i++) {
            Fighter* fighter = static_cast<Fighter*>(fighters[i]);
            Vec3f fighterPos = ftExternalValueAccesser::getHipPos(fighter);
            float distance = itDistanceSq(itemPos, fighterPos);
            if (distance < nearest) {
                nearest = distance;
                found = i;
                *pos = fighterPos;
                *taskId = fighter->m_taskId;
            }
        }
        if (found < 0) {
            return searchTarget(taskId, pos, Target::Camera_Target);
        }
        break;
    }
    case Target::Random_Fighter: {
        float total = 0.0f;
        float rates[9];
        StageObject* fighters[9];
        int num = enumFighter(fighters, 1);
        for (int i = 0; i < num; i++) {
            float rate = 1.0f + static_cast<Fighter*>(fighters[i])->getOwner()->getAutoHandi() / 4.0f;
            rates[i] = rate;
            total += rate;
        }
        if (num <= 0) {
            return searchTarget(taskId, pos, Target::Camera_Target);
        }
        float value = total * randf();
        int index = -1;
        for (int i = 0; i < num; i++) {
            value -= rates[i];
            if (value <= 0.0f) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            index = randi(num);
        }
        if (index < 0 || index >= num) {
            return false;
        }
        *taskId = fighters[index]->m_taskId;
        *pos = ftExternalValueAccesser::getHipPos(static_cast<Fighter*>(fighters[index]));
        break;
    }
    case Target::Random_Out_Of_Camera: {
        cmAIController* controller = g_cmAIController;
        if (controller == NULL) {
            return false;
        }
        size = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5E, 0);
        size *= m_modelModule.getScale();
        size = itApplyScale(m_postureModule.getScale(), size);
        float offsetY = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5F, 0);
        const Rect2D& range = controller->unk16C;
        float radiusX = size + 2.0f * (range.m_right - range.m_left);
        float radiusY = offsetY + (size + 2.0f * (range.m_down - range.m_up));
        float marginX = 15.0f + size;
        float marginY = marginX + offsetY;
        float angle = 0.0174532924f * randi(360);
        Vec3f p(radiusX * mtSinf(angle), radiusY * mtCosf(angle), 0.0f);
        itClampPoint(pos, &p, &Vec3f(range.m_left - marginX, range.m_down - marginY, 0.0f),
                     &Vec3f(range.m_right + marginX, range.m_up + marginY, 0.0f));
        pos->m_z = 0.0f;
        break;
    }
    case Target::Random_Out_Of_Camera_Lr: {
        cmAIController* controller = g_cmAIController;
        if (controller == NULL) {
            return false;
        }
        size = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD5E, 0);
        size *= m_modelModule.getScale();
        float margin = 15.0f + itApplyScale(m_postureModule.getScale(), size);
        const Rect2D& range = controller->unk16C;
        pos->m_x = randi(2) != 0 ? range.m_left - margin : range.m_right + margin;
        pos->m_y = 0.5f * (range.m_down + range.m_up) + 0.8f * (range.m_down - range.m_up) * randaf();
        pos->m_z = 0.0f;
        break;
    }
    case Target::Camera_Target: {
        gfCamera* camera = CameraController::getInstance()->getCameraInternal();
        if (camera == NULL) {
            return false;
        }
        *pos = camera->m_targetPos;
        break;
    }
    case Target::Create_Owner: {
        if (static_cast<u32>(m_createOwnerTaskId) == 0xFFFFFFFF) {
            return false;
        }
        StageObject* owner = castTask<StageObject>(m_createOwnerTaskId);
        if (owner == NULL) {
            return false;
        }
        *taskId = owner->m_taskId;
        *pos = soExternalValueAccesser::getPos(owner);
        break;
    }
    case Target::Create_Owner_Target: {
        BaseItem* owner = getCreaterItem();
        if (owner == NULL) {
            return false;
        }
        return owner->searchTarget(taskId, pos, Target::Current_Target);
    }
    case Target::Target_Infield: {
        *taskId = m_workManageModule.getInt(Instance::Work::Int_Target_Task_Id);
        if (static_cast<u32>(*taskId) != 0xFFFFFFFF) {
            StageObject* target = castTask<StageObject>(*taskId);
            if (target == NULL || soExternalValueAccesser::getSituationKind(target) == Situation_Outfield) {
                *taskId = -1;
            } else {
                *pos = soExternalValueAccesser::getPos(target);
            }
        }
        if (static_cast<u32>(*taskId) == 0xFFFFFFFF) {
            return searchTarget(taskId, pos, Target::Random_Fighter);
        }
        break;
    }
    case Target::Many_Side:
    case Target::Many_Side_Fix: {
        int leftNum = 0;
        int rightNum = 0;
        Vec3f itemPos = m_postureModule.getPos();
        Vec3f left = itemPos;
        Vec3f right = itemPos;
        left.m_x -= 20.0f;
        right.m_x += 20.0f;
        StageObject* fighters[9];
        int num = enumFighter(fighters, 1);
        for (int i = 0; i < num; i++) {
            Vec3f fighterPos = ftExternalValueAccesser::getHipPos(static_cast<Fighter*>(fighters[i]));
            if (itemPos.m_x > fighterPos.m_x) {
                leftNum++;
                left = fighterPos;
            } else {
                rightNum++;
                right = fighterPos;
            }
        }
        if (rightNum > leftNum) {
            *pos = right;
        } else if (rightNum < leftNum) {
            *pos = left;
        } else if (type == Target::Many_Side_Fix) {
            *pos = m_postureModule.getLr() < 0.0f ? left : right;
        } else {
            *pos = randi(2) != 0 ? left : right;
        }
        break;
    }
    case Target::Under_Ground: {
        Vec3f itemPos = m_postureModule.getPos();
        Vec3f ray(0.0f, -1000.0f, 0.0f);
        Vec3f normal(0.0f, 1.0f, 0.0f);
        itemPos.m_z = 0.0f;
        return moduleAccesser.getGroundModule().rayCheck(&itemPos, &ray, pos, &normal, true);
    }
    case Target::Under_Ground_2: {
        Vec3f itemPos = m_postureModule.getPos();
        Vec3f ray(0.0f, -1000.0f, 0.0f);
        Vec3f normal(0.0f, 1.0f, 0.0f);
        itemPos.m_z = 0.0f;
        return moduleAccesser.getGroundModule().rayCheck(&itemPos, &ray, pos, &normal, false);
    }
    case Target::Near_Food: {
        Vec3f itemPos = m_postureModule.getPos();
        float nearest = 1.0e10f;
        BaseItem* item;
        int i; // HYPOTHESIS: declared before found (the target colours found above the index)
        bool found = false;
        for (i = 0; i < itManager::getInstance()->m_itemArrayList.size(); i++) {
            item = itManager::getInstance()->getItemFromIndex(i);
            if (item != this && item->isEatable() && item->isActiveArticle()) {
                Vec3f foodPos;
                foodPos = item->m_postureModule.getPos();
                if (!(foodPos.m_y - itemPos.m_y > 20.0f)) {
                    foodPos.m_y = 10.0f * (itemPos.m_y - foodPos.m_y);
                    float distance = itDistanceSq(itemPos, foodPos);
                    if (distance < nearest) {
                        nearest = distance;
                        *pos = item->m_postureModule.getPos();
                        found = true;
                        *taskId = item->m_taskId;
                    }
                }
            }
        }
        return found;
    }
    case Target::Ike_Final:
        g_Stage->getKirifudaPos(pos, 0);
        break;
    case Target::Random_Item_Drop_Pos:
        g_Stage->getRandItemPos(pos);
        break;
    default:
        return false;
    }
    if (type != Target::Myself) {
        pos->m_z = 0.0f;
    }
    return true;
}

BaseItem* BaseItem::getCreaterItem() {
    if (static_cast<u32>(m_createOwnerTaskId) == 0xFFFFFFFF) {
        return NULL;
    }
    return castTask<BaseItem>(m_createOwnerTaskId);
}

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

void BaseItem::requestAnimEvent(u32 frame) {
    m_animCmdModule.resetInterpreter2(0.0f, 5, &moduleAccesser, frame);
    m_animCmdModule.interpretCmd1(static_cast<s32>(frame), 5, &moduleAccesser);
}

// The status of the item changed: the boxes, the camera subjects and the pick-up area follow it (held, thrown, lost).
void BaseItem::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    m_15672 = -1;
    m_15676 = -1;
    m_15681 = 0;
    soWorkManageModuleImpl* work = &m_workManageModule;
    if (this->moduleAccesser.getStatusModule().getStatusKind() != Status::Have && work->getInt(Instance::Work::Int_No_Damage_Frame) > 0) {
        m_collisionHitModule.setWhole(2, 0);
        if (m_areaInstances.size() > 2) {
            m_areaModule.enableArea(Area::Pickup, false, -1);
        }
    }
    if (work->isFlag(Instance::Work::Flag_Reflect_Ground)) {
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
    }
    m_customizer->onNotifyEventChangeStatus(this, statusKind, prevStatusKind, statusData, moduleAccesser);
    m_physicsModule.set2ndDefault();
    if (prevStatusKind != statusKind) {
        if (prevStatusKind == Status::Have) {
            work->offFlag(Instance::Work::Flag_unk);
            int activeState;
            int pri;
            u8 advPri;
            int mode = itValueAccesserGlobal.getInt(&this->moduleAccesser, 0x5B70, 0);
            switch (mode) {
            case 1:
            case 3:
                activeState = 0;
                pri = 0;
                advPri = getCameraAdvPri(mode, 3);
                break;
            case 2:
            case 4:
                activeState = 2;
                pri = 0;
                advPri = getCameraAdvPri(mode, 4);
                break;
            case 0:
            default:
                activeState = 1;
                pri = 0;
                advPri = 0;
                break;
            }
            for (int i = 0; i < m_cameraSubjects.size(); i++) {
                m_cameraSubjects.at(i).m_activeState = activeState;
                m_cameraSubjects.at(i).setPri(pri);
                m_cameraSubjects.at(i).setAdvPri(advPri);
            }
            for (int i = 0; i < m_areaInstances.size(); i++) {
                if (i != Area::Wind) {
                    if (i == Area::Pickup) {
                        m_isPickUpArea = true;
                    }
                    m_areaModule.enableArea(i, true, -1);
                }
            }
            m_groundModule.setGrCollisionMode(true);
        } else if (statusKind == Status::Have) {
            work->setInt(0, Instance::Work::Int_Bound_Count);
            m_isPickUpArea = false;
            for (int i = 0; i < m_areaInstances.size(); i++) {
                m_areaModule.enableArea(i, false, -1);
            }
            for (int i = 0; i < m_cameraSubjects.size(); i++) {
                m_cameraSubjects.at(i).m_activeState = 1;
            }
            m_groundModule.setGrCollisionMode(false);
            if (m_linkModule.isLink(Link::No_Have)) {
                bool visible = m_linkModule.getParentAttachItemVisibility(Link::No_Have);
                if (m_kind != 0x9E) {
                    setVisibilityWhole(visible);
                }
            }
            m_reflectCount = 0;
            m_reflectModule.setAttackMul(1.0f);
            updateNodeSRT();
        }
        if (statusKind == Status::Lost || statusKind == Status::Born) {
            if (prevStatusKind == Status::Throw && statusKind == Status::Born && work->getInt(Instance::Work::Int_Throw_Frame) > 0) {
                work->onFlag(Status::Work::Flag_Use_Speed_Power);
                m_collisionAttackModule.setPowerAddStatus(itValueAccesserGlobal.getFloat(&this->moduleAccesser, 0xD6F, 0));
                m_collisionAttackModule.setPowerSpeedStatus(itValueAccesserGlobal.getFloat(&this->moduleAccesser, 0xD70, 0));
            }
            m_collisionHitModule.setWhole(3, 0);
            setPickUpAreaRequest(false);
            setVisibilityWhole(true);
            if (statusKind == Status::Born) {
                switch (m_kind) {
                case 0x2A:
                    intrudeLogAttackInfo(m_teamModule.getTeamOwnerId(), 0x6B);
                    break;
                case 0:
                    intrudeLogAttackInfo(m_teamModule.getTeamOwnerId(), 0x6C);
                    break;
                default:
                    if ((getTrait() & 0x8000) != 0) {
                        intrudeLogAttackInfo(m_teamModule.getTeamOwnerId(), 0x6D);
                    }
                    break;
                }
            }
        }
        if (prevStatusKind == Status::Throw) {
            work->setInt(-1, Instance::Work::Int_Throw_Frame);
            if (!m_workManageModule.isFlag(Status::Work::Flag_Use_Speed_Power) && (getTrait() & 0x10000F) != 0) {
                m_collisionAttackModule.setPowerAddStatus(0.0f);
                m_collisionAttackModule.setPowerSpeedStatus(0.0f);
                m_collisionAttackModule.setPowerMul(1.0f);
            }
        }
        if (statusKind == Status::Lost) {
            reqLostEffect();
        }
    }
}

// Switches the pick-up area on or off. It stays off while the item still has no-damage frames left.
void BaseItem::setPickUpAreaRequest(bool request) {
    if (m_areaInstances.size() > 2) {
        m_isPickUpArea = request;
        if (m_isPickUpArea && m_workManageModule.getInt(Instance::Work::Int_No_Damage_Frame) > 0) {
            m_areaModule.enableArea(Area::Pickup, false, -1);
        } else {
            m_areaModule.enableArea(Area::Pickup, m_isPickUpArea, -1);
        }
    }
}

// Plays the lost animation command group that fits how the item is lost, and its sound.
void BaseItem::reqLostEffect() {
    int group = -1;
    const s32* flagsPtr = &static_cast<const soArray<s32>&>(m_intWorks).at(8);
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
        m_animCmdModule.resetInterpreter2(0.0f, 4, &moduleAccesser, group);
        m_animCmdModule.interpretCmd1(group, 4, &moduleAccesser);
    }
    int soundId = m_workManageModule.getInt(0x1000001B);
    if (soundId != 0) {
        m_soundModule.playSE(static_cast<SndID>(soundId), false, true, 0);
    }
}

void BaseItem::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) { }

// Frame update: a freshly dropped item goes to its Initialize status (once, when the frame is estimated), the StageObject
// pass runs, and the per frame attack bookkeeping is cleared. An item that can hurt by speed (flag Use_Speed_Power, no
// trait that forbids it) tells its attack module the throw speed power from the parameters.
void BaseItem::processUpdate() {
    if (m_isActivatedInSlow != 0) {
        if (soSlow::getInstance()->isEstimate() == 1) {
            m_isActivatedInSlow = 0;
            m_statusModule.changeStatusRequest(Status::Initialize, &moduleAccesser);
            // slot 0x204 of the ground module
            m_groundModule.setGrCollisionMode(true);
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
        m_isShieldReflect = 0;
        if (m_collisionAttackModule.getPowerSpeedStatus() <= 0.0f &&
            m_workManageModule.isFlag(Status::Work::Flag_Use_Speed_Power) &&
            (getTrait() & 0x4C00) == 0) {
            m_collisionAttackModule.setPowerAddStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, itValueAccesser::Specialized_Param_Float_Throw_Power_Speed_Add, 0));
            m_collisionAttackModule.setPowerSpeedStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, itValueAccesser::Specialized_Param_Float_Throw_Power_Speed_Mul, 0));
        }
    }
    m_customizer->onProcessUpdate(this);
}

// Items run the customizer after the StageObject pass (and the kinetic module before it).
void BaseItem::processMapCorrection() {
    m_kineticModule.onProcessMapCorrection(m_moduleAccesser);
    StageObject::processMapCorrection();
}

// The scale animation advances one step per rendered frame (counter 0..2) when it was requested.
void BaseItem::renderPre() {
    StageObject::renderPre();
    u8& counter = m_unk3D24;
    u8& requested = m_unk3D25;
    if (requested != 0) {
        counter++;
        if (counter > 2) {
            counter = 0;
        }
        requested = 0;
    }
    m_customizer->onRenderPre(this);
}

void BaseItem::renderDebug() {
    StageObject::renderDebug();
    m_customizer->onRenderDebug(this);
}

// Advances the scale animation one step (when the game is estimating a frame) and applies the scale to the model node.
void BaseItem::updateScaleAnim() {
    soWorkManageModuleImpl* work = &m_workManageModule;
    m_statusModule.getStatusKind();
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
        case Scale::Anim_Keep:
            break;
        case Scale::Anim_Loop:
            {
                float wave = cos(static_cast<float>(static_cast<int>(counter)) * 0.7f);
                scale = 0.9f + wave * 0.3f;
            }
            break;
        case 2: {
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
        }
        float size = scale;
        if (node == 0) {
            size = scale * m_postureModule.getScale();
        }
        Vec3f nodeScale(size, size, size);
        moduleAccesser.getModelModule().setNodeScale(node, &nodeScale);
        work->setFloat(scale, Instance::Work::Float_Scale_Anim_Now);
        if (static_cast<int>(limit) >= 0 && static_cast<int>(counter) >= static_cast<int>(limit)) {
            work->setInt(Scale::Anim_Keep, Instance::Work::Int_Scale_Anim_Type);
            work->setInt(0, Instance::Work::Int_Scale_Anim_Counter);
            work->setInt(-1, Instance::Work::Int_Scale_Anim_Counter_Limit);
        }
    }
}

// The position pass of the item: runs the customizer, counts down the timers kept in the work values (the two animation
// timers, the life time, the reflect counter) and decides when a reflecting item is lost.
void BaseItem::processFixPosition() {
    if (moduleAccesser.getStatusModule().getStatusKind() == 0) {
        StageObject::processFixPosition();
        return;
    }
    if (!m_customizer->onProcessFixPosition(this)) {
        return;
    }
    soWorkManageModuleImpl* work = &m_workManageModule;
    if (soSlow::getInstance()->isAdjust() == 1) {
        m_kineticModule.updateGroundFlag(&moduleAccesser, true);
    }
    if (soSlow::getInstance()->isEstimate() == 1) {
        int timer = work->getInt(0x1000000B);
        if (0 < timer) {
            work->setInt(--timer, 0x1000000B);
            if (timer == 0) {
                work->setInt(1, Instance::Work::Int_Bound_Flag);
                m_animCmdModule.resetInterpreter2(0.0f, 5, &moduleAccesser, 2);
                m_animCmdModule.interpretCmd1(2.0f, 5, &moduleAccesser);
            }
        }
        timer = work->getInt(0x1000000C);
        if (0 < timer) {
            work->setInt(--timer, 0x1000000C);
            if (timer == 0) {
                work->setInt(2, Instance::Work::Int_Bound_Flag);
                m_animCmdModule.resetInterpreter2(0.0f, 5, &moduleAccesser, 2);
                m_animCmdModule.interpretCmd1(2.0f, 5, &moduleAccesser);
            }
        }
        int frames = work->getInt(0x1000001C);
        if (0 < frames + 1) {
            work->setInt(frames + 1, 0x1000001C);
        }
        if (work->isFlag(Instance::Work::Flag_Reflect_Ground)) {
            int reflectCount = work->getInt(0x10000017);
            work->setInt(++reflectCount, 0x10000017);
            if ((getTrait() & 0x4000) == 0) {
                m_animCmdModule.resetInterpreter2(0.0f, 4, &moduleAccesser, 1);
            }
            if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
                bool scaled = (getTrait() & 0x10000F) != 0;
                if (m_kind == 0x57) {
                    scaled = false;
                }
                if (scaled) {
                    float power = m_collisionAttackModule.getPowerMulStatus();
                    float mul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD62, 0);
                    m_collisionAttackModule.setPowerMulStatus(power * mul);
                }
                if ((getTrait() & 0x815D01) == 0) {
                    int limit = itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DA, 0);
                    if (reflectCount >= limit || (reflectCount > 1 && randi(100) < itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DB, 0))) {
                        m_statusModule.changeStatusRequest(6, &moduleAccesser);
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
                    m_collisionHitModule.setWhole(0, 0);
                    diff = 0;
                }
                if (diff == 0 && m_areaInstances.size() > 2) {
                    m_areaModule.enableArea(2, m_isPickUpArea, -1);
                }
            }
        }
    }
}

// Entering water plays the item's water sound once (the Water flag remembers it); then the customizer and the life time run.
void BaseItem::processHit() {
    StageObject::processHit();
    bool standby = moduleAccesser.getStatusModule().getStatusKind() == Status::Standby;
    soSlow* slow = soSlow::getInstance();
    bool run = false;
    if (slow->isEstimate() == 1 && !standby) {
        run = true;
    }
    if (run) {
        soWorkManageModuleImpl* work = &m_workManageModule;
        if (m_areaModule.getEnviromentElementChecker()->isWater()) {
            if (!work->isFlag(Instance::Work::Flag_Water)) {
                work->setFlag(true, Instance::Work::Flag_Water);
                int soundId = work->getInt(Instance::Work::Int_SE_Water_Id);
                if (soundId != 0) {
                    m_soundModule.playSE(static_cast<SndID>(soundId), false, 0, 0);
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

void BaseItem::processFixCamera() {
    m_customizer->onProcessFixCamera(this);
    StageObject::processFixCamera();
}

// Items that end up outside the dead area (or too high, or far away in the "Free" mode) are lost; the mode comes from the
// item manager (the field at +0x50) and the item parameters.
static inline float itemFAbs(float v) {
    return __fabs(v);
}
// Dead (or not checked by the mode: -1), or too high.
static inline bool isOutside(BaseItem* item, int dead) {
    bool outside = false;
    if (dead != -1 || item->m_postureModule.getPos().m_z > 300.0f) {
        outside = true;
    }
    return outside;
}

// The dead area counts in the first mode, or when the item is set to vanish.
static inline bool isCheckDead(soWorkManageModuleImpl* work) {
    bool checked = true;
    if (*reinterpret_cast<int*>(reinterpret_cast<u8*>(itManager::getInstance()) + 0x50) != 1 && !work->isFlag(BaseItem::Instance::Work::Flag_Vanish)) {
        checked = false;
    }
    return checked;
}

void BaseItem::processGameProc() {
    m_customizer->onProcessGameProc(this);
    if (soSlow::getInstance()->isEstimate() == 1 && moduleAccesser.getStatusModule().getStatusKind() != 0 &&
        m_situationModule.getKind() != Situation_Outfield) {
        // MATCH-ONLY: the value is kept as it is read and declared before work; deadMode is its int copy.
        s32 value;
        soWorkManageModuleImpl* work = &m_workManageModule;
        if (isCheckDead(work) && m_customizer->isSafe(this)) {
            // MATCH-ONLY: the comma and the type of the local keep its register apart from the flags below.
            s32 deadMode = (0, itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B74, 0));
            if (deadMode != 0 && moduleAccesser.getStatusModule().getStatusKind() != 6) {
                Vec3f posCheck = m_postureModule.getPos();
                int dead = soGroundUtil::checkDeadArea(&posCheck, 0.0f, 0.0f);
                if (dead == 0 && deadMode != 3) {
                    dead = -1;
                }
                if (isOutside(this, dead)) {
                    int held;
                    if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
                        held = 1;
                    } else {
                        held = m_linkModule.isLink(Link::No_Have);
                    }
                    if (held == 0) {
                        bool keep = false;
                        if (deadMode == 2 && work->getInt(0x1000000A) > 0) {
                            keep = true;
                        }
                        if (!keep) {
                            m_statusModule.changeStatusRequest(6, &moduleAccesser);
                            return;
                        }
                    }
                }
            }
        }
        if (*reinterpret_cast<int*>(reinterpret_cast<u8*>(itManager::getInstance()) + 0x50) == 2) {
            Vec3f far = m_postureModule.getPos();
            if (itemFAbs(far.m_x) > 4096.0f || itemFAbs(far.m_y) > 4096.0f ||
                itemFAbs(far.m_z) > 4096.0f) {
                m_statusModule.changeStatusRequest(6, &moduleAccesser);
            }
        }
    }
}

// The item's remaining life time ticks down while it lies on the ground (or is marked to vanish); it blinks (the scale
// animation counter) before it is gone. While not held, it also hides itself when it leaves the camera range.
void BaseItem::updateLifeTime() {
    soWorkManageModuleImpl* work = &m_workManageModule;
    int statusKind = m_statusModule.getStatusKind();
    m_unk3D25 = 0;
    int lifeTime = work->getInt(Instance::Work::Int_Life_Time);
    if (lifeTime > 0) {
        u32 vanish = work->isFlag(Instance::Work::Flag_Vanish);
        if (vanish != 0 && (getTrait() & 0x4C00) == 0) {
            u32 landed = m_kineticModule.isTouchDown(m_moduleAccesser);
            if (landed != 0) {
                int held = (moduleAccesser.getStatusModule().getStatusKind() == 2) ? 1 : m_linkModule.isLink(Link::No_Have);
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
            bool prev = m_unk3D24 != 0;
            if (vanish == 0 && !work->isFlag(Instance::Work::Flag_Auto_Play_Lost_Effect)) {
                m_unk3D24 = 1;
            } else {
                m_unk3D25 = 1;
            }
            setVisibilityWhole(prev);
        }
        if (vanish != 0) {
            work->setInt(lifeTime - 1, Instance::Work::Int_Life_Time);
            if (lifeTime - 1 <= 0) {
                m_statusModule.changeStatusRequest(Status::Lost, &moduleAccesser);
                return;
            }
        }
    }
    const s32* flags = &static_cast<const soArray<s32>&>(m_intWorks).at(8);
    if ((*flags & 0xC00) != 0 && ((flags = &static_cast<const soArray<s32>&>(m_intWorks).at(8)), true) &&
        ((*flags & 0x8000000) | (*flags & 0x4000)) == 0) {
        bool held = moduleAccesser.getStatusModule().getStatusKind() == 2 ? true : m_linkModule.isLink(Link::No_Have);
        if (!held && moduleAccesser.getStatusModule().getStatusKind() != 6 &&
            m_unk3D26 == 0) {
            bool visible = true;
            cmCameraControllerHyp* camera = reinterpret_cast<cmCameraControllerHyp*>(CameraController::getInstance());
            if (camera != NULL) {
                Vec3f pos = m_postureModule.getPos();
                pos.m_x += m_cameraClipSphere.m_offsetX;
                pos.m_y += m_cameraClipSphere.m_offsetY;
                float postureScale = m_postureModule.getScale();
                float modelScale = m_modelModule.getScale();
                float scaled = m_cameraClipSphere.m_radius * modelScale;
                float radius = scaled * postureScale * 1.25f + 25.0f;
                camera = reinterpret_cast<cmCameraControllerHyp*>(CameraController::getInstance());
                if (pos.m_x + radius < camera->left || pos.m_x - radius > camera->right ||
                    pos.m_y - radius > camera->top || pos.m_y + radius < camera->bottom) {
                    visible = false;
                }
            }
            if (visible != m_visibilityModule.isVisible()) {
                bool sync = false;
                switch (m_kind) {
                case 0x67:
                case 0x6A:
                    sync = true;
                    break;
                default:
                    break;
                }
                m_visibilityModule.setWhole(visible);
                m_effectModule.setSyncVisibility(visible ? m_unk3D27 : sync);
            }
        }
    }
}

void BaseItem::updatePosture(bool honourSlow) {
    StageObject::updatePosture(honourSlow);
}

// Pushes the posture (scale, position, rotation) to the model: node 0 gets everything at once, or, when the item is
// attached to another node (work value 0x10000015), the node 0 gets position and facing and the node gets the rotation.
void BaseItem::updateNodeSRT() {
    float postureScale = m_postureModule.getScale();
    Vec3f scale;
    scale.m_x = scale.m_y = scale.m_z = postureScale;
    Vec3f rot;
    Vec3f pos;
    Vec3f posTemp = m_postureModule.getPos();
    pos = posTemp;
    Vec3f rotTemp = m_postureModule.getRot(0);
    rot = rotTemp;
    int node = m_workManageModule.getInt(0x10000015);
    if (node == 0) {
        rot.m_y = rot.m_y + m_postureModule.getRotYLr();
        m_modelModule.setNodeSRT(0, &scale, &rot, &pos);
    } else {
        m_modelModule.setNodeTranslate(0, &pos);
        m_modelModule.setNodeScale(0, &scale);
        Vec3f facing;
        facing.m_y = m_postureModule.getRotYLr();
        facing.m_x = 0.0f;
        facing.m_z = 0.0f;
        m_modelModule.setNodeRotate(0, &facing);
        m_modelModule.setNodeRotate(node, &rot);
    }
}

// An attack box of the item touched something: remember the strongest hit, work out how the item bounces off a shield
// and, when it was thrown, the hit stop of a rebound.
void BaseItem::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (power > m_strongestAttackPower) {
        m_strongestAttackPower = power;
        m_attackHitTaskId = collisionLog->m_taskId;
    } else if (static_cast<u32>(m_attackHitTaskId) == 0xFFFFFFFF) {
        m_attackHitTaskId = collisionLog->m_taskId;
    }
    switch (collisionLog->m_kind) {
    case 2: {
        float lengthSq; float x; float angle;
        m_isShieldReflect = false;
        if (m_moduleAccesser->getSituationModule().getKind() == Situation_Air) {
            soCollisionAttackModule& attack = m_moduleAccesser->getCollisionAttackModule();
            if (!attack.getData(collisionLog->m_damageIndex, false)->m_shapeType) {
                soCollisionShieldModule* shield = soExternalValueAccesser::getCollisionShieldModule(
                    dynamic_cast<StageObject*>(gfTask::getTask(collisionLog->m_taskId)));
                if (shield->isHop(collisionLog->_35) == true) {
                    angle = 0.0174532924f * shield->getHopAngle(collisionLog->_35);
                    x = cos(angle);
                    m_shieldReflectDir.m_x = x * shield->getLR(0);
                    m_shieldReflectDir.m_y = sin(angle);
                    m_isShieldReflect = true;
                } else {
                    Vec3f center = shield->getCenterPos(collisionLog->m_collsionIndex, collisionLog->_35);
                    Vec3f hitPos;
 hitPos.m_x = collisionLog->m_pos.m_x; hitPos.m_y = collisionLog->m_pos.m_y; hitPos.m_z = collisionLog->m_pos.m_z;
                    Vec2f dir;
 dir.m_x = hitPos.m_x - center.m_x;
 dir.m_y = hitPos.m_y - center.m_y;
                    lengthSq = dir.m_x * dir.m_x + dir.m_y * dir.m_y;
                    float length;
                    if (static_cast<float>(__fabs(lengthSq)) <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = lengthSq * rsqrtf(lengthSq);
                    }
                    if (length > 0.00001f) {
                        dir *= 1.0f / length;
                        Vec2f speed = attack.getSpeed();
                        if (57.2957802f * dir.angle(&speed) < 135.0f) {
                            m_shieldReflectDir.m_x = dir.m_x;
                            m_shieldReflectDir.m_y = dir.m_y;
                            m_isShieldReflect = true;
                        }
                    }
                }
            }
        }
        break;
    }
    case 0:
        if (this->moduleAccesser.getStatusModule().getStatusKind() == Status::Throw || (getTrait() & 0x4000) != 0) {
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
                static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
            if (task != NULL) {
                float rebound1 = 0.0f;
                float rebound2 = 0.0f;
                if (!moduleAccesser->getCollisionAttackModule().checkRebound(moduleAccesser, &dynamic_cast<StageObject&>(*task), collisionLog, power, &rebound1, &rebound2)) {
                    return;
                }
            }
        }
        break;
    case 1:
        break;
    }
    int frame = soDamageUtilActor::calcHitStopFrame(moduleAccesser, power, 1.0f, 1.0f,
        m_collisionAttackModule.getData(collisionLog->m_damageIndex, collisionLog->m_isAbsolute), 0);
    if (m_hitStopFrames < frame) {
        m_hitStopFrames = frame;
    }
}

// After the attack boxes hit something: the hit stop of the target is shared with the holder, the item may bounce
// (shield / reflector) or be lost, as the item parameters say. Returns true when the item reacted.
bool BaseItem::notifyEventCollisionAttackCheck(u32 hitMask) {
    if (static_cast<u32>(m_attackHitTaskId) == 0xFFFFFFFF) {
        return false;
    }
    soWorkManageModuleImpl* work = &m_workManageModule;
    if (m_strongestAttackPower != 0.0f) {
        int hitMode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B75, 0);
        if (hitMode != 0 && 0 < m_hitStopFrames) {
            m_moduleAccesser->getStopModule().setHitStopFrame(m_hitStopFrames, 0);
            if (hitMode == 2) {
                int held;
                if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
                    held = 1;
                } else {
                    held = m_linkModule.isLink(Link::No_Have);
                }
                if (held != 0) {
                    m_linkModule.setParentHitStopFrame(Link::No_Have, m_hitStopFrames, 0);
                    soLinkItemAttackEventArgs args(this, m_strongestAttackPower);
                    m_linkModule.sendEventParents(Link::No_Have, args);
                }
            }
        }
        if ((hitMask & 2) != 0) {
            work->onFlag(0x22000003);
            if (moduleAccesser.getStatusModule().getStatusKind() == 5 &&
                (static_cast<u32>(itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6C, 0)) & 0x10) != 0) {
                m_kineticModule.characterBound(&moduleAccesser, false);
            }
        }
    }
    m_customizer->onNotifyEventCollisionAttackCheck(this, m_attackHitTaskId);
    if (moduleAccesser.getStatusModule().getStatusKind() == 2 || moduleAccesser.getStatusModule().getStatusKind() == 7) {
        return false;
    }
    {
        if ((hitMask & 0x10) != 0) {
            m_statusModule.changeStatusRequest(6, &moduleAccesser);
            return true;
        }
        if ((hitMask & 4) != 0) {
            if (onShield()) {
                return true;
            }
        } else if ((hitMask & 1) != 0) {
            if (moduleAccesser.getStatusModule().getStatusKind() == 5 ||
                (getTrait() & 0x4000) != 0) {
                if (onShield()) {
                    return true;
                }
                u32 flags = getTrait();
                if ((flags & 0x10000F) != 0) {
                    m_kineticModule.characterBound(&moduleAccesser, false);
                }
            }
        } else if ((hitMask & 8) != 0 && m_moduleAccesser->getReflectModule().isReflect() == 1 && onReflect()) {
            return true;
        }
        return false;
    }
    return false;
}

// How the item reacts when its attack hits a shield (the mode comes from the item parameters): knocked away in the
// Lost/status 6 or 7 cases, bounced back off the shield or, in the air, bounced on the ground.
bool BaseItem::onShield() {
    soWorkManageModuleImpl* work = &m_workManageModule;
    int mode = itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B73, 0);
    if (mode == 1) {
        m_statusModule.changeStatusRequest(6, &moduleAccesser);
        return true;
    } else if (mode == 2) {
        m_statusModule.changeStatusRequest(7, &moduleAccesser);
        return true;
    } else if (m_isShieldReflect != 0) {
        work->offFlag(0x22000003);
        float reflectX, reflectY;
        reflectY = m_shieldReflectDir.m_y;
        reflectX = m_shieldReflectDir.m_x;
        Vec3f reflect;
        reflect.m_x = reflectX;
        reflect.m_y = reflectY;
        reflect.m_z = 0.0f;
        soKineticEnergy::AttributeFlag attr(1);
        m_kineticModule.reflectSpeed(&reflect, attr);
        return true;
    } else {
        if (mode == 3 && moduleAccesser.getSituationModule().getKind() != 0) {
            work->offFlag(0x22000003);
            m_kineticModule.characterBound(&moduleAccesser, false);
            return true;
        }
        return false;
    }
}

// The item hit a reflector: it turns around, takes over the team and owner of the reflector (the same linking as when
// it is thrown), mirrors its speed and acceleration and may have its life time scaled. Mode 2 of the item parameters
// makes it vanish instead of flying back.
bool BaseItem::onReflect() {
    soWorkManageModuleImpl* work = &m_workManageModule;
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
        m_teamModule.setTeamOwnerId(owner);
        linkTeamOwner(this, owner);
        Vec3f mirror(-1.0f, 1.0f, 1.0f);
        m_moduleAccesser->getKineticModule().mulSpeed(&mirror, soKineticEnergy::AttributeFlag(1));
        m_moduleAccesser->getKineticModule().mulAccel(&mirror, soKineticEnergy::AttributeFlag(1));
        if ((getTrait() & 0x4000) != 0 &&
            m_reflectCount < 5 &&
            (getTrait() & 0xC00) == 0) {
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
        m_reflectCount += 1;
        if (mode == 2) {
            m_statusModule.changeStatusRequest(7, &moduleAccesser);
            return true;
        }
        if (m_customizer->onReflect(this)) {
            return true;
        }
    }
    return false;
}

void BaseItem::notifyEventCollisionShield(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }

void BaseItem::notifyEventCollisionShieldSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }

bool BaseItem::notifyEventCollisionShieldCheck() {
    return false;
}

void BaseItem::notifyEventCollisionReflector(soCollisionAttackModule*, float, soCollisionLog*, int, float, float, soModuleAccesser*) { }

void BaseItem::notifyEventCollisionReflectorSearch(soCollisionSearchModule*, soCollisionLog*, u32, soModuleAccesser*) { }

bool BaseItem::notifyEventCollisionReflectorCheck() {
    int soundId = m_workManageModule.getInt(0x1000001A);
    if (soundId != 0) {
        m_soundModule.playSE(static_cast<SndID>(soundId), false, false, 0);
    }
    return false;
}

// A search box (the item looks for targets) touched something: remember what it touched, except the hits that must be
// ignored (the same shield / reflector hit again, or an attack that does no damage and cannot be countered).
// HYPOTHESIS: the attack data is only read through the offsets (+0 power, +0x38 bit 5 flag).
void BaseItem::notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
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
    if (static_cast<u32>(m_searchHitTaskId) == 0xFFFFFFFF) {
        return false;
    }
    u32 flags = m_collisionSearchModule.isInflict();
    if ((flags & 0x10) != 0) {
        m_statusModule.changeStatusRequest(6, &moduleAccesser);
        return true;
    }
    if (static_cast<u32>(m_15672) != 0xFFFFFFFF && (flags & 8) != 0) {
        if (m_moduleAccesser->getReflectModule().isReflect() && onReflect()) {
            return true;
        }
    } else if (static_cast<u32>(m_15676) != 0xFFFFFFFF && (flags & 4) != 0) {
        if (m_15681 != 0 && itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B73, 0) == 3 &&
            (getTrait() & 0x8000) != 0) {
            m_workManageModule.onFlag(0x22000005);
            if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
                return true;
            }
        }
        if (onShield()) {
            return true;
        }
    } else {
        m_workManageModule.onFlag(0x22000005);
        if (m_customizer->onNotifyEventCollisionSearchCheck(this, m_searchHitTaskId, searchHitCollisionIndex, &m_searchHitPos)) {
            return true;
        }
    }
    return false;
}

// Link events: the item reacts to being dropped (event 2), to the death of a linked object and to the touch events.
// HYPOTHESIS: event kinds 0x37/0x38 are only known by number, and event 0x38 carries a float.
struct UnkLinkEvent38 : public soLinkEventArgs {
    float unk8; // 0x8
};
void BaseItem::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* other, int linkNo) {
    StageObject::notifyEventLink(eventInfo, moduleAccesser, other, linkNo);
    m_customizer->onNotifyEventLink(this, eventInfo, moduleAccesser, other, linkNo);
    switch (eventInfo->m_eventKind) {
    case 2: {
        u32 taskId;
        soWorkManageModuleImpl* work = &m_workManageModule;
        if (linkNo == 4) {
            taskId = other->m_taskId;
            if (taskId == work->getInt(Instance::Work::Int_Target_Task_Id)) {
                work->setInt(-1, Instance::Work::Int_Target_Task_Id);
            }
            if (m_linkModule.isLink(Link::No_Target)) {
                m_linkModule.unlink(Link::No_Target);
            }
        } else if (linkNo == 3) {
            m_linkModule.removeModelConstraint(true);
            if (m_linkModule.isLink(Link::No_Have)) {
                m_linkModule.unlink(Link::No_Have);
            }
            remove();
        }
        break;
    }
    case 0x37:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            setVisibilityWhole(eventInfo->unk5);
        }
        break;
    case 0x38:
        if (linkNo == 3 && (m_kind == 0xC || m_kind == 0x38)) {
            Vec3f zero;
            zero.m_x = 0.0f;
            zero.m_y = 0.0f;
            zero.m_z = 0.0f;
            fall(&zero, static_cast<UnkLinkEvent38*>(eventInfo)->unk8);
        }
        break;
    case 0x3D:
        if (linkNo == 4) {
            m_workManageModule.setInt(-1, Instance::Work::Int_Target_Task_Id);
        } else if (linkNo == 7) {
            m_createOwnerTaskId = -1;
        }
        break;
    }
}

bool BaseItem::isTreadPassive() const {
    return m_customizer->isTreadPassive(const_cast<BaseItem*>(this));
}

// An info window request restarts the item's anim cmd at the given frame (the same call requestAnimEvent makes).
void BaseItem::notifyEventInfoWindow(int frame) {
    m_workManageModule.setInt(frame, Instance::Work::Int_Bound_Flag);
    m_animCmdModule.resetInterpreter2(0.0f, 5, &moduleAccesser, 1);
    m_animCmdModule.interpretCmd1(1.0f, 5, &moduleAccesser);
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

// Attaches the item to a model node of another object (e.g. a fighter's hand): the link number 3 is the held link.
bool BaseItem::setModelConstraint(int taskId, int targetNode, int node) {
    if (static_cast<u32>(taskId) == 0xFFFFFFFF || static_cast<u32>(targetNode) == 0xFFFFFFFF || static_cast<u32>(node) == 0xFFFFFFFF) {
        return false;
    }
    m_linkModule.removeModelConstraint(true);
    if (m_linkModule.isLink(Link::No_Have)) {
        m_linkModule.unlink(Link::No_Have);
    }
    bool isLinked = m_linkModule.link(Link::No_Have, taskId);
    if (!isLinked) {
        return false;
    }
    if (m_customizer->isConstraintHave(this)) {
        m_linkModule.setModelConstraintPosOrt(Link::No_Have, node, targetNode, 3, true);
        if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1) {
            m_postureModule.setOwnerScale(1.0f);
            m_linkModule.setAttribute(Link::No_Have, soLinkConnection::Attribute_Reference_Parent_Scale, true);
        }
    }
    return true;
}

// Lets go of the model node the item is attached to. The item keeps its facing (and its position when asked to).
void BaseItem::removeModelConstraint(soModuleAccesser* accesser, int statusKind, bool adjustPosture) {
    BaseItem& item = dynamic_cast<BaseItem&>(*accesser->m_stageObject);
    if (accesser->getLinkModule().isModelConstraint() == true && item.m_kind != 0) {
        if (adjustPosture == true) {
            accesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        } else {
            accesser->getLinkModule().adjustModelConstraintPosture(2, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        }
        if (itValueAccesserGlobal.getInt(&item.moduleAccesser, 0x5B6D, 0) == 1) {
            float scale = 1.0f;
            if ((item.getTrait() & 0x1000) != 0) {
                scale = accesser->getLinkModule().getLinkScale();
            }
            accesser->getPostureModule().setOwnerScale(scale);
            accesser->getLinkModule().setAttribute(Link::No_Have, static_cast<soLinkConnection::Attribute>(2), false);
        }
        accesser->getLinkModule().removeModelConstraint(true);
        if (item.m_customizer->onRemoveModelConstraint(&item, statusKind)) {
            Vec3f rot(0.0f, 0.0f, 0.0f);
            if (statusKind == Status::Throw && (item.getTrait() & 4) != 0) {
                rot.m_z -= 75.0f * accesser->getPostureModule().getLr();
            }
            accesser->getPostureModule().setRot(&rot, 0);
        }
        if (adjustPosture == true) {
            accesser->getPostureModule().updateRotYLr();
            item.updateNodeSRT();
            Vec3f pos = accesser->getPostureModule().getPos();
            int node = accesser->getWorkManageModule().getInt(Instance::Work::Int_Have_Node_Index);
            Vec3f nodePos = accesser->getModelModule().getNodeGlobalPosition(node, false);
            accesser->getPostureModule().setPos(&(pos + (pos - nodePos)));
        } else {
            accesser->getPostureModule().updateRotYLr();
            item.updateNodeSRT();
        }
    }
}

bool BaseItem::isVanishMode() {
    return m_workManageModule.isFlag(Instance::Work::Flag_Vanish);
}

void BaseItem::setVanishMode(bool vanish) {
    m_workManageModule.setFlag(vanish, Instance::Work::Flag_Vanish);
}

int BaseItem::getTrait() {
    return static_cast<const soArray<s32>&>(m_intWorks).at(8);
}

float BaseItem::getParam(itValueAccesser::ParamFloat param) {
    return itValueAccesserGlobal.getFloat(&moduleAccesser, param, 0);
}

int BaseItem::getParam(itValueAccesser::ParamInt param) {
    return itValueAccesserGlobal.getInt(&moduleAccesser, param, 0);
}

float BaseItem::getParamFloat(u32 param) {
    return paramFloatA(this, param);
}

int BaseItem::getParamInt(u32 param) {
    int kind = param >> 28;
    bool isWork = false;
    if (kind > 0 && kind < 3) {
        isWork = true;
    }
    if (isWork) {
        if (static_cast<int>((param >> 24) & 0xF) == 1) {
            return static_cast<int>(m_workManageModule.getFloat(param));
        }
        return m_workManageModule.getInt(param);
    } else if (static_cast<int>(param) < 19999) {
        return static_cast<int>(paramFloatX(this, param));
    } else if (static_cast<int>(param) < 21999) {
        return itValueAccesserGlobal.getCommonInt(&moduleAccesser, param, 0);
    }
    return itValueAccesserGlobal.getInt(&moduleAccesser, param, 0);
}

// Pops the item out at the position: a random upward and sideways speed scaled by the item parameters (the mode picks
// how much of it is used), plus the spin from the throw parameters.
void BaseItem::appear(Vec3f* position, int mode, float speed) {
    m_postureModule.setPos(position);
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
    if ((getTrait() & 0x800) != 0) {
        vel.m_x = 0.0f;
    }
    m_kineticModule.addSpeed(&vel, &moduleAccesser);
    float spinZ = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
    float spinY = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
    float spinX = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
    Vec3f spin;
    spin.m_x = spinX;
    spin.m_y = spinY;
    spin.m_z = spinZ;
    float spinMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4F, 0);
    Vec3fScale(&spin, &spin, spinMul);
    m_kineticModule.addRotation(&spin, &moduleAccesser);
    m_workManageModule.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DC, 0), 0x1000000A);
    m_collisionHitModule.setWhole(2, 0);
    if (m_areaInstances.size() > 2) {
        m_areaModule.enableArea(2, false, -1);
    }
}

// The same pop-out for a given rate along an existing speed (used when the speed was already decided).
void BaseItem::appear1(Vec3f* speed, float rate) {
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
    if ((getTrait() & 0x800) != 0) {
        speed->m_x = 0.0f;
    }
    m_kineticModule.addSpeed(speed, &moduleAccesser);
    float spinZ = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4E, 0);
    float spinY = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4D, 0);
    float spinX = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4C, 0);
    Vec3f spin;
    spin.m_x = spinX;
    spin.m_y = spinY;
    spin.m_z = spinZ;
    float spinMul = itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD4F, 0);
    Vec3fScale(&spin, &spin, spinMul);
    m_kineticModule.addRotation(&spin, &moduleAccesser);
    m_workManageModule.setInt(itValueAccesserGlobal.getInt(&moduleAccesser, 0x59DC, 0), 0x1000000A);
    m_collisionHitModule.setWhole(2, 0);
    if (m_areaInstances.size() > 2) {
        m_areaModule.enableArea(2, false, -1);
    }
}

void BaseItem::linkOwner(int index, int taskId) {
    m_linkModule.link(index, taskId);
}

void BaseItem::unlinkOwner(int index) {
    if (m_linkModule.isLink(index) == 1) {
        m_linkModule.unlink(index);
    }
}

// A fighter picks the item up: it is attached to the given node of the owner (mode: the node index, -1 for the first),
// and the item takes over the owner's team. The haved log remembers which player held it.
void BaseItem::have(int taskId, int node, int playerIndex) {
    bool taken = m_customizer->onHave(this, taskId);
    int result = 0;
    if (static_cast<u32>(taskId) != 0xFFFFFFFF) {
        u32 nodeIndex = m_workManageModule.getInt(Instance::Work::Int_Have_Node_Index);
        u32 nodeCount = moduleAccesser.getModelModule().getNodeNum();
        if (nodeIndex < nodeCount) {
            if (static_cast<u32>(node) == 0xFFFFFFFF) {
                node = 0;
            }
            result = setModelConstraint(taskId, node, nodeIndex);
            if (result != 0) {
                if (taken) {
                    m_teamModule.setTeamOwnerId(taskId);
                    linkTeamOwner(this, taskId);
                    updateLogAttackInfo();
                    if (playerIndex >= 0) {
                        u8& log = m_2260;
                        log |= 1 << playerIndex;
                    }
                }
                if (m_customizer->isReferenceControlerHave(this)) {
                    m_linkModule.setAttribute(Link::No_Have, static_cast<soLinkConnection::Attribute>(4), true);
                }
                if (m_kind == 0x53) {
                    m_postureModule.setLr(m_linkModule.getParentLr(Link::No_Have));
                }
            }
        }
    } else {
        result = 1;
    }
    if (result != 0) {
        setVisibilityWhole(true);
        m_unk3D24 = 1;
        m_statusModule.changeStatusRequest(2, &moduleAccesser);
    }
}

// Bit n of this byte says that fighter / player n has held the item (see setHavedLog).
void BaseItem::setHavedLog(int index, bool haved) {
    u8& log = m_2260;
    if (haved) {
        log |= (1 << index);
    } else {
        log &= ~(1 << index);
    }
}

// Held by a fighter: either in the Have status or linked to a holder (link number 3).
bool BaseItem::isHaved() {
    if (moduleAccesser.getStatusModule().getStatusKind() == Status::Have) {
        return true;
    }
    return m_linkModule.isLink(Link::No_Have);
}

bool BaseItem::isSteal() {
    if (m_kind == 0x53) {
        if (m_isPickUpArea != 0 && m_areaInstances.size() > 2) {
            return m_areaModule.isEnableArea(2);
        }
        return false;
    }
    return false;
}

// The pick-up area (area kind 2) is the third area of the item; it is only usable when it was requested.
bool BaseItem::isPickUp() {
    if (!(m_isPickUpArea == 0 || m_areaInstances.size() <= 2)) {
        return m_areaModule.isEnableArea(Area::Pickup);
    }
    return false;
}

// Food can be eaten while it is flagged eatable and nobody holds it.
bool BaseItem::isEatable() {
    if (!m_workManageModule.isFlag(Instance::Work::Flag_Eatable)) {
        return false;
    } else {
        if (isHaved() != 0) {
            return false;
        }
        return true;
    }
}

bool BaseItem::isSafe() {
    return m_customizer->isSafe(this);
}

// Back to the standby status; force skips the transition check.
void BaseItem::standby(bool force) {
    if (force) {
        m_statusModule.changeStatusForce(Status::Standby, &moduleAccesser);
    } else {
        m_statusModule.changeStatusRequest(Status::Standby, &moduleAccesser);
    }
}

void BaseItem::warp(Vec3f* pos) {
    m_groundModule.relocate(reinterpret_cast<Vec2f*>(pos), 0);
    m_postureModule.initPos(pos);
    updateNodeSRT();
    m_groundModule.update(1);
}

// Moves the item to a position: the posture follows and the model node is rewritten.
void BaseItem::move(Vec3f* pos) {
    m_postureModule.setPos(pos);
    updateNodeSRT();
}

// Prepares a throw: the customizer may change facing, speed, spin and attack power before they reach the modules.
void BaseItem::setupThrowAttack(float lr, float powerMulStatus, Vec3f* __restrict direction) {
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
    m_customizer->onThrowAttack(this, &outLr, &speed, &spin, &outPower, &unk);
    m_collisionAttackModule.setPowerMulStatus(outPower);
    m_postureModule.setLr(outLr);
    m_kineticModule.setThrowParam(&speed, &spin, &moduleAccesser, unk);
}

void BaseItem::throwAttack(float lr, Vec3f* velocity, float powerMulStatus) {
    setupThrowAttack(lr, powerMulStatus, velocity);
    Vec2f speed;
    speed.m_x = velocity->m_x;
    speed.m_y = velocity->m_y;
    m_workManageModule.setInt(0, 0x1000001C);
    m_statusModule.changeStatusRequest(5, &moduleAccesser);
    if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
        m_workManageModule.onFlag(0x22000000);
        if (m_workManageModule.isFlag(0x22000000) &&
            (getTrait() & 0x4C00) == 0) {
            Vec2f arg;
            float y = speed.m_y;
            float x = speed.m_x;
            arg.m_y = y;
            arg.m_x = x;
            m_collisionAttackModule.setSpeed(&arg);
            m_collisionAttackModule.setPowerAddStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
            m_collisionAttackModule.setPowerSpeedStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
        }
    }
}

void BaseItem::throwAttack(Vec3f* pos, float lr, Vec3f* velocity, float powerMulStatus) {
    m_postureModule.setPos(pos);
    setupThrowAttack(lr, powerMulStatus, velocity);
    removeModelConstraint(&moduleAccesser, 5, false);
    Vec2f speed;
    speed.m_x = velocity->m_x;
    speed.m_y = velocity->m_y;
    m_workManageModule.setInt(0, 0x1000001C);
    m_statusModule.changeStatusRequest(5, &moduleAccesser);
    if (moduleAccesser.getStatusModule().getStatusKind() == 5) {
        m_workManageModule.onFlag(0x22000000);
        if (m_workManageModule.isFlag(0x22000000) &&
            (getTrait() & 0x4C00) == 0) {
            Vec2f arg;
            float y = speed.m_y;
            float x = speed.m_x;
            arg.m_y = y;
            arg.m_x = x;
            m_collisionAttackModule.setSpeed(&arg);
            m_collisionAttackModule.setPowerAddStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
            m_collisionAttackModule.setPowerSpeedStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
        }
    }
}

// Drops the item with the given velocity: like a throw, but the item goes into the Fall status (3) and, when moving
// fast enough, spins according to the throw parameters.
void BaseItem::fall(Vec3f* __restrict velocity, float lr) {
    Vec3f spin;
    spin.m_x = 0.0f;
    spin.m_y = 0.0f;
    spin.m_z = 0.0f;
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
    m_postureModule.setLr(lr);
    m_kineticModule.setThrowParam(&speed, &spin, &moduleAccesser, true);
    m_statusModule.changeStatusRequest(3, &moduleAccesser);
    m_workManageModule.onFlag(0x22000000);
    if (m_workManageModule.isFlag(0x22000000) &&
        (getTrait() & 0x4C00) == 0) {
        Vec2f arg(velocity->m_x, velocity->m_y);
        m_collisionAttackModule.setSpeed(&arg);
        m_collisionAttackModule.setPowerAddStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD6F, 0));
        m_collisionAttackModule.setPowerSpeedStatus(itValueAccesserGlobal.getFloat(&moduleAccesser, 0xD70, 0));
    }
}

void BaseItem::setRenderPriority(u8 priority) {
    nw4r::g3d::ScnMdl* model = m_modelModule.getScnMdl(false);
    if (model != NULL) {
        if (m_customizer->onGetLayerType(this) >= 3) {
            model->SetPriorityDrawXlu(priority);
            model->SetPriorityDrawOpa(priority);
        } else {
            model->SetPriorityDrawOpa(priority);
        }
    }
}

// Inhale (Kirby): a free item whose trait flag does not forbid it and whose customizer calls it safe can be sucked in.
bool BaseItem::isCanInhaled() {
    if (isHaved() || !m_customizer->isSafe(this)) {
        return false;
    }
    return !(getTrait() & 0x1000000);
}

// An item that is being sucked in (Kirby's inhale) counts its inhale frames in a float work value; -1 means not inhaled.
bool BaseItem::isInhaled() {
    return m_workManageModule.getFloat(Instance::Work::Float_Inhaled_Count) >= 0.0f;
}

Vec3f BaseItem::getStartInhaledPos() {
    if (isInhaled()) {
        return m_startInhaledPos;
    }
    return m_postureModule.getPos();
}

float BaseItem::getInhaledCount() {
    return m_workManageModule.getFloat(Instance::Work::Float_Inhaled_Count);
}

// Kirby's inhale: a free item that may be inhaled is pulled to the given position; on the first call it is made
// inert (no collision, no correction, no hit/attack boxes, air situation) and its start position is remembered.
bool BaseItem::inhaled(Vec3f* pos, float step) {
    int held;
    if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
        held = 1;
    } else {
        held = m_linkModule.isLink(Link::No_Have);
    }
    u32 canInhale;
    if (held != 0 || !m_customizer->isSafe(this)) {
        canInhale = 0;
    } else {
        canInhale = !(getTrait() & 0x1000000);
    }
    if (canInhale == 0) {
        return false;
    }
    soWorkManageModuleImpl* work = &m_workManageModule;
    float count = work->getFloat(Instance::Work::Float_Inhaled_Count);
    if (count < 0.0f) {
        m_startInhaledPos = m_postureModule.getPos();
        m_moduleAccesser->getStopModule().setSpecialStop(1);
        m_areaModule.setWhole(0);
        m_groundModule.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(0), 0);
        m_groundModule.setGrCollisionMode(false);
        m_situationModule.setKind(Situation_Air, false);
        m_collisionHitModule.setWhole(3, 0);
        m_collisionAttackModule.sleep(true);
        m_collisionShieldModule.clearAll();
        m_collisionReflectorModule.clearAll();
        m_collisionCatchModule.clearAll();
        m_collisionSearchModule.clearAll();
    } else {
        m_groundModule.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(0), 0);
    }
    work->setFloat(count + step, Instance::Work::Float_Inhaled_Count);
    m_postureModule.setPos(pos);
    return true;
}

// The item is lost (it times out, is thrown away, ...) / is born (a lot-created item appears): both are status requests.
void BaseItem::requestLost() {
    m_statusModule.changeStatusRequest(Status::Lost, &moduleAccesser);
}

void BaseItem::born() {
    m_statusModule.changeStatusRequest(Status::Born, &moduleAccesser);
}

int BaseItem::getLotCreateItKind() {
    return m_lotCreateKind;
}

// The item breaks open: the items of its sheet are created around the centre of its ground shape.
void BaseItem::lotCreate(itGenId genId, const Vec2f* offset) {
    itGenSheetKind sheet(static_cast<Stages::srStageKind>(0xFF), 0);
    if (!itManager::getInstance()->isCompItemGenArchive(sheet)) {
        itManager::getInstance()->preloadItemGenArchive(sheet, 0);
        return;
    }
    if (!itManager::getInstance()->isCompItemKindArchiveFromGenArchive(sheet)) {
        itManager::getInstance()->preloadItemKindArchiveFromGenArchive(sheet, 2);
        return;
    }
    soWorkManageModuleImpl* work = &m_workManageModule;
    int createOwnerTaskId = m_createOwnerTaskId;
    int ownerTaskId = -1;
    Vec2f center = m_groundModule.getCenterPos(0);
    Vec3f pos(center.m_x + offset->m_x, center.m_y + offset->m_y, 0.0f);
    if (m_kind == 0x2A || m_kind == 0) {
        ownerTaskId = m_teamModule.getTeamOwnerId();
    }
    if (m_kind == 0x54) {
        soArrayVector<BaseItem*, 10> items;
        Vec3f safePos(center, 0.0f);
        if (itManager::getInstance()->safeLotCreateItem(&items, sheet, genId, &safePos, &pos, createOwnerTaskId, ownerTaskId, m_lotCreateKind) == 3) {
            for (int i = 0; i < items.size(); i++) {
                float scale = m_postureModule.getOwnerScale();
                BaseItem* item = items.at(i);
                item->m_postureModule.setOwnerScale(scale);
                item->updateNodeSRT();
            }
            const int& num = itManager::getInstance()->getItemNum(static_cast<itKind>(0x58), 0, createOwnerTaskId, -1) - 4;
            for (int i = 0; i < num; i++) {
                itManager::getInstance()->removeItemOld(0x58, 0, createOwnerTaskId, -1);
            }
        }
    } else {
        Vec3f safePos(center, 0.0f);
        if (itManager::getInstance()->safeLotCreateItem(sheet, genId, &safePos, &pos, createOwnerTaskId, ownerTaskId, m_lotCreateKind) == 2) {
            work->onFlag(Status::Work::Flag_Lot_Create_Bomb);
        }
    }
}

void BaseItem::setTeamOwnerTaskId(int taskId) {
    m_teamModule.setTeamOwnerId(taskId);
    linkTeamOwner(this, taskId);
}

// Takes over the team and the team owner of another item.
void BaseItem::setTeamOwnerTaskId(BaseItem* other) {
    int ownerTaskId = other->m_teamModule.getTeamOwnerId();
    int otherTeamNo = other->m_teamModule.getTeam()->getNo();
    int hitTeamNo = m_teamModule.getHitTeam()->getNo();
    int teamNo = m_teamModule.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        m_teamModule.setHitTeam(otherTeamNo);
    }
    m_teamModule.setTeam(otherTeamNo, true);
    m_teamModule.setTeamOwnerId(ownerTaskId);
    linkTeamOwner(this, ownerTaskId);
}

// The hit team follows the team until the two are told apart; then the team is set and announced.
void BaseItem::setTeam(int team) {
    int hitTeamNo = m_teamModule.getHitTeam()->getNo();
    int teamNo = m_teamModule.getTeam()->getNo();
    if (teamNo == hitTeamNo) {
        m_teamModule.setHitTeam(team);
    }
    m_teamModule.setTeam(team, true);
}

int BaseItem::getTeamNo() {
    return m_teamModule.getTeam()->getNo();
}

int BaseItem::getTeamOwnerTaskId() {
    return m_teamModule.getTeamOwnerId();
}

int BaseItem::getBullet() {
    return m_customizer->onGetBullet(this);
}

u32 BaseItem::shootBlanks(u32 count) {
    return m_customizer->onShootBlanks(this, count);
}

void BaseItem::resetRotation(Vec3f* rotation) {
    m_postureModule.setRot(rotation, 0);
}

void BaseItem::resetDamage() {
    // HYPOTHESIS: the original passes whatever the float argument register holds on to initDamage.
    float damage;
    moduleAccesser.getDamageModule().initDamage(damage);
}

void BaseItem::resetLr(float lr) {
    m_postureModule.setLr(lr);
    m_postureModule.updateRotYLr();
}

void BaseItem::addSpeed(Vec3f* speed, bool unk) {
    m_kineticModule.addSpeed(speed, unk, &moduleAccesser);
}

// Starts an interpolating scale animation on the given node; the lower end is the current scale unless a minimum is given.
void BaseItem::setScaleAnimation(float scaleMax, float scaleMin, int nodeIndex, int counterLimit) {
    soWorkManageModule& work = m_workManageModule;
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

// Starts a scale animation of the "keep" kind on the node the item is held with.
void BaseItem::setScale(float scale) {
    soWorkManageModule& work = m_workManageModule;
    work.setInt(work.getInt(Instance::Work::Int_Have_Node_Index), Instance::Work::Int_Scale_Anim_Node_Index);
    work.setInt(Scale::Anim_Keep, Instance::Work::Int_Scale_Anim_Type);
    work.setInt(0, Instance::Work::Int_Scale_Anim_Counter);
    work.setInt(-1, Instance::Work::Int_Scale_Anim_Counter_Limit);
    work.setFloat(scale, Instance::Work::Float_Scale_Anim_Now);
}

void BaseItem::setModelScale(float scale) {
    m_modelModule.setScale(scale * m_workManageModule.getFloat(Instance::Work::Float_Base_Scale));
}

void BaseItem::setOwnerScale(float scale) {
    m_postureModule.setOwnerScale(scale);
    updateNodeSRT();
}

// The scale of an item that was thrown or dropped by another item follows the owner's scale (or the scale of the link
// when the owner is carried), but only for items whose scale type says so.
void BaseItem::updateOwnerScale(BaseItem* owner) {
    if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1 &&
        itValueAccesserGlobal.getInt(&owner->moduleAccesser, 0x5B6D, 0) == 1) {
        setOwnerScale(owner->getLinkOwnerScale());
    }
}

float BaseItem::getLinkOwnerScale() {
    if (itValueAccesserGlobal.getInt(&moduleAccesser, 0x5B6D, 0) == 1) {
        int held;
        if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
            held = 1;
        } else {
            held = m_linkModule.isLink(Link::No_Have);
        }
        if (held != 0) {
            return m_linkModule.getLinkScale();
        }
        return m_postureModule.getOwnerScale();
    }
    return 1.0f;
}

void BaseItem::action(int kind, float rate) {
    m_customizer->onAction(this, kind, rate);
}

int BaseItem::getResult() {
    return m_customizer->onResult(this);
}

// Targets the stage object with the given task id (-1 clears the target): its position is remembered in the work module.
void BaseItem::setTarget(int taskId) {
    soWorkManageModuleImpl* work = &m_workManageModule;
    if (m_linkModule.isLink(Link::No_Target)) {
        m_linkModule.unlink(Link::No_Target);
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
                m_linkModule.link(Link::No_Target, taskId);
            }
        }
    }
}

void BaseItem::setGlowAttack(int glowAttack) {
    static_cast<soGlowModule*>(moduleAccesser.m_enumerationStart->m_glowModule)->setGlowAttack(glowAttack);
}

void BaseItem::setSmashPlateFigurelized(int figurelized) {
    m_workManageModule.setInt(figurelized, Instance::Work::Int_Message_Enemy);
}

bool BaseItem::isSmashPlateFigurelized() {
    return m_workManageModule.getInt(Instance::Work::Int_Message_Enemy) != 0;
}

int BaseItem::getGlowAttack() {
    return static_cast<soGlowModule*>(moduleAccesser.m_enumerationStart->m_glowModule)->getGlowAttack();
}

// Tells the parent of the item (link 5) that it was touched by this item, at the given position. When nobody
// accepted the touch the "touch" work flag is cleared again.
bool BaseItem::sendTouchMessage(int taskId, Vec3f* __restrict pos, float power) {
    m_linkModule.link(Link::No_Touch, taskId);
    soLinkTouchItemEventArgs args(this, *pos, power, false);
    m_linkModule.sendEventParents(Link::No_Touch, args);
    if (m_linkModule.isLink(Link::No_Touch)) {
        m_linkModule.unlink(Link::No_Touch);
    }
    if (!args.m_0x1C) {
        m_workManageModule.offFlag(0x22000005);
    }
    return args.m_0x1C;
}

void BaseItem::setSafePos(Vec2f* pos) {
    m_groundModule.setShapeSafePos(pos, 0);
}

Vec3f BaseItem::getHavedParentSafePos() {
    int held;
    if (moduleAccesser.getStatusModule().getStatusKind() == 2) {
        held = 1;
    } else {
        held = m_linkModule.isLink(Link::No_Have);
    }
    if (held != 0) {
        Vec2f center = m_linkModule.getParentShapeCenterPos(Link::No_Have);
        return Vec3f(center, 0.0f);
    }
    return m_postureModule.getPos();
}

Vec3f BaseItem::getPos() {
    return m_postureModule.getPos();
}

Vec3f BaseItem::getRot() {
    return m_postureModule.getRot(0);
}

float BaseItem::getAttackPower(int index) {
    return m_collisionAttackModule.getPower(index, false);
}

int BaseItem::getTaskId() {
    return m_taskId;
}

void BaseItem::deactivateArticle() {
    deactivate();
}

bool BaseItem::isSyncOwnerStatus() {
    return false;
}

void BaseItem::setSyncOwnerStatus(bool) { }

soKind BaseItem::soGetKind() {
    return static_cast<soKind>(4);
}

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
void itCustomizerInterface::onNotifyEventChangeStatus(BaseItem*, int, int, const soStatusData*, soModuleAccesser*) { }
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
bool itCustomizerInterface::onSearchTarget(BaseItem*, int*, Vec3f*, int) { return false; }
u32 itCustomizerInterface::onShoot(BaseItem*, u32, float, float) { return 0; }
u32 itCustomizerInterface::onShootBlanks(BaseItem*, u32) { return 0; }
int itCustomizerInterface::onGetBullet(BaseItem*) { return 0; }
void itCustomizerInterface::onThrowAttack(BaseItem*, float*, Vec3f*, Vec3f*, float*, bool*) { }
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
    if (0.0f == lr && m_linkModule.isLink(Link::No_Have)) {
        lr = m_linkModule.getParentLr(Link::No_Have);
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
bool BaseItem::isUseOuterRes() {
    return m_resourceModule.unk24 != &m_resourceModule.unkC;
}

extern char g_soCollisionShieldModuleNull[];
extern char g_soDebugModuleNull[];
extern char g_soGenerateArticleManageModuleNull[];
extern char g_soTerritoryModuleNull[];
extern char g_soTargetSearchModuleNull[];
extern char g_soItemManageModuleNull[];

void* soCollisionShieldModuleNull::getNullInstance() {
    return g_soCollisionShieldModuleNull;
}

void* soDebugModuleNull::getNullInstance() {
    return g_soDebugModuleNull;
}

soGenerateArticleManageModuleNull* soGenerateArticleManageModuleNull::getNullInstance() {
    return reinterpret_cast<soGenerateArticleManageModuleNull*>(g_soGenerateArticleManageModuleNull);
}

void* soTerritoryModuleNull::getNullInstance() {
    return g_soTerritoryModuleNull;
}

void* soTargetSearchModuleNull::getNullInstance() {
    return g_soTargetSearchModuleNull;
}

void* soItemManageModuleNull::getNullInstance() {
    return g_soItemManageModuleNull;
}

soEventObserverRegistrationDesc* soEventObserverRegistrationDescNull::getNullInstance() {
    return reinterpret_cast<soEventObserverRegistrationDesc*>(&g_soEventObserverRegistrationDescNull);
}

soSoundIdExchangerNull* soSoundIdExchangerNull::getNullInstance() {
    return &g_soSoundIdExchangerNull;
}

soParamAccesserNull* soParamAccesserNull::getNullInstance() {
    return &g_soParamAccesserNull;
}

extern char g_soCaptureModuleNull[];
extern char g_soComboModuleNull[];
extern char g_soSlopeModuleNull[];
extern char g_soShadowModuleNull[];
extern char g_soColorBlendModuleNull[];
extern char g_soAbnormalModuleNull[];
extern char g_soMotionAnimObjCacheModuleNull[];
extern itGroundConditionCheckerImpl lbl_27_bss_6414;
extern itDamageEffectorImpl g_itDamageEffectorImpl; // defined in it_damage_effector_impl.cpp
extern itDamageTransactorImpl g_itDamageTransactorImpl;
extern itStatusUniqProcessStandby lbl_27_bss_6404;
extern itStatusUniqProcessHave lbl_27_bss_63F4;

void* soCaptureModuleNull::getNullInstance() { return g_soCaptureModuleNull; }

void* soComboModuleNull::getNullInstance() { return g_soComboModuleNull; }

void* soSlopeModuleNull::getNullInstance() { return g_soSlopeModuleNull; }

soShadowModuleNull* soShadowModuleNull::getNullInstance() {
    return reinterpret_cast<soShadowModuleNull*>(g_soShadowModuleNull);
}

soColorBlendModuleNull* soColorBlendModuleNull::getNullInstance() {
    return reinterpret_cast<soColorBlendModuleNull*>(g_soColorBlendModuleNull);
}

void* soAbnormalModuleNull::getNullInstance() { return g_soAbnormalModuleNull; }

void* soMotionAnimObjCacheModuleNull::getNullInstance() { return g_soMotionAnimObjCacheModuleNull; }

itGroundConditionCheckerImpl* itGroundConditionCheckerImpl::getInstance() {
    return &lbl_27_bss_6414;
}

void* itDamageEffectorImpl::getInstance() { return &g_itDamageEffectorImpl; }

void* itDamageTransactorImpl::getInstance() { return &g_itDamageTransactorImpl; }

itStatusUniqProcessStandby* itStatusUniqProcessStandby::getInstance() {
    return &lbl_27_bss_6404;
}

itStatusUniqProcessHave* itStatusUniqProcessHave::getInstance() {
    return &lbl_27_bss_63F4;
}

template<>
itNullCustomizer* itCustomizer<itNullCustomizer>::getInstance() {
    return &unk0;
}

Vec2f::Vec2f() { }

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

soParamCustomizeModuleImpl::soParamCustomizeModuleImpl(soModuleAccesser*)
    : m_attackPowerMulPattern(1.0f), m_attackPowerMulScale(1.0f) { }

soControllerModuleLinkRef::soControllerModuleLinkRef(soModuleAccesser* acc, s16 manageID, soArray<soControllerImpl>* controllers, soArray<soControllerClatter>* clatters)
    : soControllerModuleImpl(manageID, (int)controllers, clatters), m_moAccessor(acc), m_lkController(0) { }

#include <so/so_singleton_concrete.h>

template<>
soArrayNull<soModelVirtualNode>* soSingletonConcrete<soArrayNull<soModelVirtualNode> >::getInstance() {
    return reinterpret_cast<soArrayNull<soModelVirtualNode>*>(&soSingletonConcrete<soArrayNull<soModelVirtualNode> >::ms_instance);
}
template<>
soArrayNull<soPartialAnim>* soSingletonConcrete<soArrayNull<soPartialAnim> >::getInstance() {
    return reinterpret_cast<soArrayNull<soPartialAnim>*>(&soSingletonConcrete<soArrayNull<soPartialAnim> >::ms_instance);
}
template<>
soArrayNull<soTransitionTermPack>* soSingletonConcrete<soArrayNull<soTransitionTermPack> >::getInstance() {
    return reinterpret_cast<soArrayNull<soTransitionTermPack>*>(&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance);
}
template<>
soArrayNull<unsigned long>* soSingletonConcrete<soArrayNull<unsigned long> >::getInstance() {
    return reinterpret_cast<soArrayNull<unsigned long>*>(&soSingletonConcrete<soArrayNull<u32> >::ms_instance);
}
template<>
soArrayNull<soControllerImpl>* soSingletonConcrete<soArrayNull<soControllerImpl> >::getInstance() {
    return reinterpret_cast<soArrayNull<soControllerImpl>*>(&soSingletonConcrete<soArrayNull<soControllerImpl> >::ms_instance);
}
template<>
soArrayFixedNull<const acAnimCmdConv*>* soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance() {
    return reinterpret_cast<soArrayFixedNull<const acAnimCmdConv*>*>(&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance);
}
template<>
soArrayNull<soEffectTime>* soSingletonConcrete<soArrayNull<soEffectTime> >::getInstance() {
    return reinterpret_cast<soArrayNull<soEffectTime>*>(&soSingletonConcrete<soArrayNull<soEffectTime> >::ms_instance);
}
template<>
soArrayNull<soPhysicsIKHandle>* soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::getInstance() {
    return reinterpret_cast<soArrayNull<soPhysicsIKHandle>*>(&soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::ms_instance);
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

// HYPOTHESIS: the parameter; the item passes false.
soArticle::soArticle(bool isNull) : soNullable(isNull), soEventPresenter<soArticleEventObserver>(-1, 11, soEventPresenterLocalStoreTag()) { }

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

