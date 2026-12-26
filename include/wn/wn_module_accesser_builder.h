#pragma once

// Generic weapon ("article") builder: wnWeaponBuilder<BC> owns a wnModuleAccesserBuilder<BC> (the shared
// soModuleAccesserBuilder<BC> module storage plus the anim cmd thread units of an article) and the two common kinetic
// energies. Each article supplies a build config BC (see wnCommonBuildConfig for the null defaults); its translation unit
// builds everything inline in the article constructor.
//
// Include this header first in an article unit, after defining WN_WEAPON_BUILDER and FT_REL_LINK_EXTERN (the sora_melee
// constructors of the event units and instance managers are called, not instantiated).

#ifndef WN_WEAPON_BUILDER
#error define WN_WEAPON_BUILDER before including wn_module_accesser_builder.h
#endif

// The fighter builder scaffolding brings the shared module builders in their required order.
#include <wn/wn_ice_pad.h> // TODO: clean up: only here to dodge the ft_poke_trainer MWCC ICE (see that header)
#include <ft/ft_fighter_builder.h>
#include <wn/weapon.h>
#include <wn/wn_kinetic_energy_normal.h>
#ifndef WN_KINETIC_ENERGY_GRAVITY_LATE
#include <wn/wn_kinetic_energy_gravity.h>
#endif
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/slow/so_slow_module_simple.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/damage/so_damage_effector_null.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/status/so_status_proc_vector.h>
#include <so/article/so_article_mediator_null.h>
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <wn/wn_article_build_info.h>
#include <wn/wn_module_accesser_build_data.h>

////////////////////////////////////////
// sora_melee instances used by the article builders (declared only: the REL calls them)
////////////////////////////////////////

#ifndef WN_MARIO_FIREBALL_UNIT
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 5);
#ifdef FT_SZEROSUIT_ARTICLE_DTORS
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
#endif
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 2);
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soTransitionTerm>, 4);
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 2);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 2);
FT_DOL_ARRAY_VECTOR(soLinkConnection, 5);
#ifndef WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 2);
#endif
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soAnimCmdControlUnit>, 6);
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soKineticEnergy*>, 8);

// An article whose status unique process vector is built by the sora_melee constructor without a size argument: declares the
// vector of N entries and the status holder that default-constructs it (the singleton null-array flavour).
// WN_STATUS_PROC_VECTOR_BOTH_CTORS (opt-in): a fighter unit whose own status vector of the same size is built with a size word.
#ifdef WN_STATUS_PROC_VECTOR_BOTH_CTORS
#define WN_STATUS_PROC_VECTOR_CTOR_LIST() ; soArrayVector(s32)
#else
#define WN_STATUS_PROC_VECTOR_CTOR_LIST()
#endif
#define WN_STATUS_PROC_VECTOR_DEFAULT_CTOR(N)                                                                              \
    SO_DECLARE_STATUS_PROC_VECTOR(N, () WN_STATUS_PROC_VECTOR_CTOR_LIST()) \
    template <>                                                                                                            \
    class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, N>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > { \
    public:                                                                                                                \
        soArrayVector<soStatusUniqProcess*, N> m_array;                                                                    \
        soArraySelectHolder() : m_array() { }                                                                              \
        ~soArraySelectHolder() { }                                                                                         \
        soArrayVector<soStatusUniqProcess*, N>* get() { return &m_array; }                                                 \
    }

// Same, for empty-vector constructors whose callers pass an unused zero word.
// BYTES: selected fighter-owned article teardowns retain this holder call. (an out-of-line call boundary)
#ifdef WN_STATUS_PROC_ARG_HOLDER_DTOR_NOINLINE
#define WN_STATUS_PROC_ARG_HOLDER_DTOR_ATTR __attribute__((never_inline))
#else
#define WN_STATUS_PROC_ARG_HOLDER_DTOR_ATTR
#endif

#define WN_STATUS_PROC_VECTOR_ARG_CTOR(N)                                                                              \
    SO_DECLARE_STATUS_PROC_VECTOR(N, (s32)) \
    template <>                                                                                                            \
    class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, N>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > { \
    public:                                                                                                                \
        soArrayVector<soStatusUniqProcess*, N> m_array;                                                                    \
        soArraySelectHolder() : m_array(0) { }                                                                              \
        ~soArraySelectHolder() WN_STATUS_PROC_ARG_HOLDER_DTOR_ATTR { }                                                                                         \
        soArrayVector<soStatusUniqProcess*, N>* get() { return &m_array; }                                                 \
    }

#ifdef WN_SHARED_ARRAYS_1
// These article builders call sora_melee-owned constructors and virtual methods.
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 1);
// The status pointer vector uses the no-argument constructor, not the size overload.
template <>
class soArrayVector<soStatusUniqProcess*, 1> : public soArrayVectorAbstract<soStatusUniqProcess*> {
    s32 m_topIndex : sizeof(bit_width<1>) + 1;
    s32 m_lastIndex : sizeof(bit_width<1>) + 1;
    s32 m_size : sizeof(bit_width<1>) + 1;
    u32 m_isFull : 1;
    soStatusUniqProcess* m_elements[1];
public:
    soArrayVector(s32);
    virtual s32 size() const;
    virtual ~soArrayVector();
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soStatusUniqProcess*& atFastAbstractSub(s32 index) const;
    virtual soStatusUniqProcess*& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
};
// Its owning status holder passes the same ignored argument.
template <>
class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 1>, soArrayNull<soStatusUniqProcess*> > {
public:
    soArrayVector<soStatusUniqProcess*, 1> m_array;
    soArraySelectHolder() : m_array(0) { }
    ~soArraySelectHolder() { }
    soArrayVector<soStatusUniqProcess*, 1>* get() { return &m_array; }
};
#if defined(WN_ARTICLE_NATIVE_BUILDERS) && !defined(WN_STATUS_HOLDER_INSTANTIATED)
// These article builders use the singleton null-array type in their status holder. (WN_STATUS_HOLDER_INSTANTIATED
// takes the primary soArraySelectHolder template instead: same layout, but its weak destructor is emitted after the
// general-work builder's, as an instantiated template rather than a full specialization.)
template <>
class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 1>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > {
public:
    soArrayVector<soStatusUniqProcess*, 1> m_array;
    soArraySelectHolder() : m_array(0) { }
    ~soArraySelectHolder() { }
    soArrayVector<soStatusUniqProcess*, 1>* get() { return &m_array; }
};
#endif
static_assert(sizeof(soArrayVector<soCollisionAttackPart, 1>) == 0x9C, "Oil attack part vector size");
static_assert(sizeof(soArrayVector<soStatusUniqProcess*, 1>) == 0x10, "Oil status pointer vector size");
#endif

#ifdef WN_OCTOPUS_ARRAYS
// Octopus imports these constructors and virtual methods from sora_melee.
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 8);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 4);
template <>
class soArrayVector<soStatusUniqProcess*, 4> : public soArrayVectorAbstract<soStatusUniqProcess*> {
    s32 m_topIndex : sizeof(bit_width<4>) + 1;
    s32 m_lastIndex : sizeof(bit_width<4>) + 1;
    s32 m_size : sizeof(bit_width<4>) + 1;
    u32 m_isFull : 1;
    soStatusUniqProcess* m_elements[4];
public:
    soArrayVector(s32);
    virtual s32 size() const;
    virtual ~soArrayVector();
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soStatusUniqProcess*& atFastAbstractSub(s32 index) const;
    virtual soStatusUniqProcess*& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
};
template <>
class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 4>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > {
public:
    soArrayVector<soStatusUniqProcess*, 4> m_array;
    soArraySelectHolder() : m_array(0) { }
    ~soArraySelectHolder() { }
    soArrayVector<soStatusUniqProcess*, 4>* get() { return &m_array; }
};
static_assert(sizeof(soArrayVector<soStatusUniqProcess*, 4>) == 0x1C, "Octopus status pointer vector extent");
#endif

// The null arrays (soArrayNull<T>) are sora_melee instances: with WN_WEAPON_BUILDER so/so_array.h declares their
// constructor and destructor only.

#ifndef WN_MARIO_FIREBALL_UNIT
// The zero-capacity absolute attack array: constructed from a default element (the sora_melee constructor ignores it).
template <>
class soArrayNull<soCollisionAttackAbsolute> : public soArray<soCollisionAttackAbsolute> {
public:
    soArrayNull(s32 size, const soCollisionAttackAbsolute& element);
    virtual bool isNull() const;
    virtual soCollisionAttackAbsolute& at(s32 index);
    virtual const soCollisionAttackAbsolute& at(s32 index) const;
    virtual s32 size() const;
    virtual ~soArrayNull();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual void unshift(const soCollisionAttackAbsolute&);
    virtual void push(const soCollisionAttackAbsolute&);
    virtual void insert(s32, const soCollisionAttackAbsolute&);
    virtual void erase(s32);
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual void set(s32 startingIndex, const soCollisionAttackAbsolute& element, s32 numIndicesToSet);
};
#endif

// Instance managers constructed in sora_melee.
#define WN_DOL_INSTANCE_MANAGER(T, C) WN_DOL_INSTANCE_MANAGER_HEAD(template <>, T, C)
// A partial specialization (template <int>) is an instantiated template, not a full specialization; MWCC emits the
// weak destructor of an instantiated member later than that of a full specialization.
#define WN_DOL_INSTANCE_MANAGER_HEAD(HEAD, T, C)                                                       \
    HEAD                                                                                               \
    class soInstanceManagerFullPropertyVector<T, C> : public soInstanceManagerFullProperty<T> {        \
        soArrayVector<soInstanceUnitFullProperty<T>, C> m_arrayVector;                                 \
        bool m_unk1;                                                                                   \
    public:                                                                                            \
        soInstanceManagerFullPropertyVector(bool p1);                                                  \
        ~soInstanceManagerFullPropertyVector() { }                                                     \
        virtual T& at(s32 id);                                                                         \
        virtual T& atIndex(s32 idx);                                                                   \
        virtual s32 getId(s32 idx);                                                                    \
        virtual u32 size() const;                                                                      \
        virtual bool isContain(s32 id) const;                                                          \
        virtual void erase(s32 id);                                                                    \
        virtual void clear();                                                                          \
        virtual void set(const T& elm, s32 id);                                                        \
        virtual s32 add(T& elm, s32 id, soAttributeFlag attr, s16 p4);                                 \
        virtual u32 capacity();                                                                        \
        virtual T& atIndexFast(s32 idx);                                                               \
        virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 idx);                               \
        virtual s32 getIndex(s32 id) const;                                                            \
        virtual void getAttributeArray(soAttributeFlag targetAttr, soArray<T*>& arr);                  \
        virtual soAttributeFlag getAttribute(s32 id) const;                                            \
        virtual void getPriorityArray(soArray<T*>& arr);                                               \
    }

WN_DOL_INSTANCE_MANAGER(soAnimCmdControlUnit, 6);
typedef soKineticEnergy* wnKineticEnergyPtr;
// TODO: clean up - MATCH-ONLY (compiler workaround): this macro name's length dodges the MWCC internal compiler error
// (CTemplateTools.c) in ft_poke_trainer*.cpp, both on Windows and on the server CI (177 chars; after PRs #1245-#1248 a scan of lengths 100-220 over all ft_poke_trainer*.cpp objects
// passed on both only for 141-148 and 174-180; earlier windows were 109-116 and 157-164).
#ifdef WN_KINETIC_MANAGER_INSTANTIATED_AFTER_MEDIATOR_DTOR_ORDER_POKE_TRAINER_ICE_DODGE_PAD_LENGTH_SCANNED_ON_WINDOWS_CI_AND_LINUX_SERVER_CI_WITH_WN_ICE_PAD_INCLUDE_2026_12_23_AFTER_PR_1258_M
// BYTES: the kinetic energy manager is an instantiated template in these units: its weak destructor follows the
// mediator's (soKineticModuleBuilder tears down module, manager, mediator; the original emits mediator first).
template <int C>
WN_DOL_INSTANCE_MANAGER_HEAD(, wnKineticEnergyPtr, C);
#else
WN_DOL_INSTANCE_MANAGER(wnKineticEnergyPtr, 8);
#endif
WN_DOL_INSTANCE_MANAGER(wnKineticEnergyPtr, 2);
#endif

// sora_melee modules of the articles (constructor and destructor in sora_melee; the REL only needs size and calls).
FT_DOL_POLY_BEGIN(soReflectModuleImpl, 0x40);
    soReflectModuleImpl(soModuleAccesser* acc, int kind);
FT_DOL_POLY_END;
#include <so/glow/so_glow_module_simple.h>
FT_DOL_POLY_BEGIN(soShakeModuleSimple, 0x8);
    soShakeModuleSimple(soModuleAccesser* acc, soArray<soShakeTerm>* terms, void* shakeData);
FT_DOL_POLY_END;
// The weapon kinetic module (soKineticModuleImpl plus a status observer; constructed in sora_melee).
#ifdef WN_ARTICLE_NATIVE_BUILDERS
#include <wn/wn_kinetic_module_impl.h>
#else
FT_DOL_POLY_BEGIN(wnKineticModuleImpl, 0x30);
    wnKineticModuleImpl(soModuleAccesser* acc, soInstanceManagerFullProperty<soKineticEnergy*>* energies, soKineticMediator* mediator);
FT_DOL_POLY_END;
#endif

// Null module singletons of sora_melee (the null builders hand these to the module accesser).
extern char g_soCollisionCatchModuleNull[];  // collision catch
extern char g_soCatchModuleNull[];  // catch
extern char g_soCaptureModuleNull[];  // capture
extern char g_soTurnModuleNull[];  // turn
extern char g_soControllerModuleNull[];  // controller
extern char g_soCameraModuleNull[];  // camera
extern char lbl_27_bss_170[];  // general term decide
extern char lbl_27_bss_188[];  // switch decide
extern char g_soMotionModuleNull[];  // motion
#include <so/so_singleton_concrete.h>
class soTransitionModuleNull;
extern char g_soComboModuleNull[];  // combo
extern char g_soAreaModuleNull[];  // area
extern char g_soPhysicsModuleNull[];  // physics
extern char g_soSlopeModuleNull[];  // slope
extern char g_soShadowModuleNull[];  // shadow
extern char g_soItemManageModuleNull[];  // item manage
extern char g_soColorBlendModuleNull[];  // color blend
extern char g_soJostleModuleNull[];  // jostle
extern char g_soAbnormalModuleNull[];  // abnormal
extern char g_soMotionAnimObjCacheModuleNull[];  // null motion anim obj cache module

////////////////////////////////////////
// Inside event manage module of an article: the gimmick, turn and catch collision units are disabled (their slots are
// empty and get no manage id).
////////////////////////////////////////

#if defined(WN_INSIDE_EVENT_NULL_TAIL) && !defined(WN_EVENT_UNIT_NULL_CTOR_OWNER)
// HYPOTHESIS: the three zero-capacity units are built by the shared one-instruction constructors.
extern "C" void fn_27_1E1070(void* unit, int unused, int eventId);
extern "C" void fn_27_1E1074(void* unit, int unused, int eventId);
extern "C" void fn_27_1E1078(void* unit, int unused, int eventId);
#endif

template <typename B>
class soInsideEventManageModuleBuilder<B, wnInsideEventManageModuleTypes> {
    typedef wnInsideEventManageModuleTypes T;
    soInsideEventManageModuleBuilder_MEMBER_LIST
public:
    soInsideEventManageModuleBuilder() :
        m_entity(),
        m_module(this),
        m_status(m_module.getManageId(), B::StatusEvtId),
        m_animCmd(m_module.getManageId(), B::AnimCmdEvtId),
        m_damage(m_module.getManageId(), B::DamageEvtId),
        m_link(m_module.getManageId(), B::LinkEvtId),
        m_situation(m_module.getManageId(), B::SituationEvtId),
        m_collisionHit(m_module.getManageId(), B::CollisionHitEvtId),
        m_collisionAttack(m_module.getManageId(), B::CollisionAttackEvtId),
        m_model(m_module.getManageId(), B::ModelEvtId),
        m_article(m_module.getManageId(), B::ArticleEvtId),
        m_capture(m_module.getManageId(), B::CaptureEvtId),
        m_collisionShield(m_module.getManageId(), B::CollisionShieldEvtId),
        m_collisionReflector(m_module.getManageId(), B::CollisionReflectorEvtId),
        m_collisionAbsorber(m_module.getManageId(), B::CollisionAbsorberEvtId),
        m_collisionSearch(m_module.getManageId(), B::CollisionSearchEvtId),
        m_itemManage(m_module.getManageId(), B::ItemManageEvtId),
        m_motion(m_module.getManageId(), B::MotionEvtId)
#if defined(WN_MARIO_FIREBALL_UNIT) || (defined(WN_INSIDE_EVENT_NULL_TAIL) && defined(WN_EVENT_UNIT_NULL_CTOR_OWNER))
        , m_gimmick(-1, B::GimmickEvtId)
        , m_turn(-1, B::TurnEvtId)
        , m_collisionCatch(-1, B::CollisionCatchEvtId)
#endif
    {
#if defined(WN_INSIDE_EVENT_NULL_TAIL) && !defined(WN_EVENT_UNIT_NULL_CTOR_OWNER)
        fn_27_1E1070(&m_gimmick, -1, B::GimmickEvtId);
        fn_27_1E1074(&m_turn, -1, B::TurnEvtId);
        fn_27_1E1078(&m_collisionCatch, -1, B::CollisionCatchEvtId);
#endif
    }
#ifdef FT_PIKMIN_FULL_ARTICLES
    ~soInsideEventManageModuleBuilder() __attribute__((never_inline)) { } // BYTES: the Pikmin fighter unit calls it out of line
#else
    ~soInsideEventManageModuleBuilder() { }
#endif
    soEventManageModuleImpl* getModule() { return &m_module; }
};

// Articles with a turn event unit (Ness's PK Starstorm): the units without capacity are not built at all (no manage id is asked
// for them). HYPOTHESIS: the source spelling of the selection and of the units that are absent.
struct wnTurnInsideEventManageModuleTypes {
    enum {
        hasStatus = true,
        hasAnimCmd = true,
        hasDamage = true,
        hasLink = true,
        hasSituation = true,
        hasCollisionHit = true,
        hasCollisionAttack = true,
        hasModel = true,
        hasArticle = true,
        hasCapture = true,
        hasCollisionShield = true,
        hasCollisionReflector = true,
        hasCollisionAbsorber = true,
        hasCollisionSearch = true,
        hasItemManage = true,
        hasMotion = true,
        hasGimmick = true,
        hasTurn = true,
        hasCollisionCatch = true,
    };
};

template <typename B>
class soInsideEventManageModuleBuilder<B, wnTurnInsideEventManageModuleTypes> {
    typedef wnTurnInsideEventManageModuleTypes T;
    soInsideEventManageModuleBuilder_MEMBER_LIST
public:
    soInsideEventManageModuleBuilder() :
        m_entity(),
        m_module(this),
        m_status(m_module.getManageId(), B::StatusEvtId),
        m_animCmd(m_module.getManageId(), B::AnimCmdEvtId),
        m_damage(m_module.getManageId(), B::DamageEvtId),
        m_link(m_module.getManageId(), B::LinkEvtId),
        m_situation(m_module.getManageId(), B::SituationEvtId),
        m_collisionAttack(m_module.getManageId(), B::CollisionAttackEvtId),
        m_model(m_module.getManageId(), B::ModelEvtId),
        m_article(m_module.getManageId(), B::ArticleEvtId),
        m_collisionShield(m_module.getManageId(), B::CollisionShieldEvtId),
        m_turn(m_module.getManageId(), B::TurnEvtId) { }
    ~soInsideEventManageModuleBuilder() { }
    soEventManageModuleImpl* getModule() { return &m_module; }
};

////////////////////////////////////////
// Null module builders: an empty slot (one byte in the builder) whose module is the shared null module. Their constructors
// take the same arguments as the real builders, so the build data queries still happen.
////////////////////////////////////////

// HYPOTHESIS: source names of the null build configs.
struct soCollisionShieldModuleBuildConfigNull { };
struct soCollisionReflectorModuleBuildConfigNull { };
struct soCollisionCatchModuleBuildConfigNull { };
struct soGroundModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.
struct soCollisionHitModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.
struct soDamageModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.
struct soCatchModuleBuildConfigNull { };
struct soCaptureModuleBuildConfigNull { };
struct soTurnModuleBuildConfigNull { };
struct soControllerModuleBuildConfigNull { };
struct soCameraModuleBuildConfigNull { };
// Articles without animation (the motion module is the shared null one). HYPOTHESIS: source spelling of the null configuration.
struct soMotionModuleBuildConfigNull { };
struct soComboModuleBuildConfigNull { };
struct soAreaModuleBuildConfigNull { };
struct soPhysicsModuleBuildConfigNull { };
struct soSlopeModuleBuildConfigNull { };
struct soShadowModuleBuildConfigNull { };
struct soItemManageModuleBuildConfigNull { };
struct soColorBlendModuleBuildConfigNull { };
struct soJostleModuleBuildConfigNull { };
struct soAbnormalModuleBuildConfigNull { };
struct soSituationModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.
struct soStopModuleBuildConfigNull { };       // HYPOTHESIS: null stop module (fireball family, map 0x2da26c).
struct soVisibilityModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.

template <>
class soCollisionShieldModuleBuilder<soCollisionShieldModuleBuildConfigNull> {
public:
    soCollisionShieldModuleBuilder(soModuleAccesser*, int, gfTask::Category) { }
    soCollisionShieldModule* getModule() { return (soCollisionShieldModule*)g_soCollisionShieldModuleNull; }
};
// As in the fighter builders the absorber selection is folded into the reflector slot: two empty selections.
// HYPOTHESIS: the source has a separate (empty) absorber builder member; the extent is verified by the next member.
struct soCollisionAbsorberModuleBuilderNull { };
template <>
class soCollisionReflectorModuleBuilder<soCollisionReflectorModuleBuildConfigNull> {
    struct Empty { } m_reflector;
public:
    soCollisionReflectorModuleBuilder(soModuleAccesser*, int, gfTask::Category) { }
    soCollisionShieldModule* getModule() { return (soCollisionShieldModule*)g_soCollisionShieldModuleNull; }
};
template <>
struct ftReflectorBase<soCollisionReflectorModuleBuildConfigNull> {
    static soCollisionShieldModule* getAbsorber(soCollisionReflectorModuleBuilder<soCollisionReflectorModuleBuildConfigNull>*) {
        return (soCollisionShieldModule*)g_soCollisionShieldModuleNull;
    }
};
template <>
class soCollisionCatchModuleBuilder<soCollisionCatchModuleBuildConfigNull> {
public:
#ifdef WN_MARIO_FIREBALL_UNIT
    soCollisionCatchModuleBuilder(soModuleAccesser*, int, u8) { }
#else
    soCollisionCatchModuleBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*) { }
#endif
    void* getModule() { return g_soCollisionCatchModuleNull; }
};
// These shared instances are selected directly by the article enumeration.
extern char g_soGroundModuleNull[];
extern char g_soCollisionHitModuleNull[];
template <>
class soGroundModuleBuilder<soGroundModuleBuildConfigNull> {
public:
    soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*) { }
    soGroundModule* getModule() { return (soGroundModule*)g_soGroundModuleNull; }
};
template <>
class soCollisionHitModuleBuilder<soCollisionHitModuleBuildConfigNull> {
public:
    soCollisionHitModuleBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*) { }
    soCollisionHitModule* getModule() { return (soCollisionHitModule*)g_soCollisionHitModuleNull; }
};

// Oil's module enumeration selects the shared null damage instance.
extern char g_soDamageModuleNull[];
template <>
class soDamageModuleBuilder<soDamageModuleBuildConfigNull> {
public:
    soDamageModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*) { }
    soDamageModule* getModule() { return (soDamageModule*)g_soDamageModuleNull; }
};

template <>
class soCatchModuleBuilder<soCatchModuleBuildConfigNull> {
public:
    soCatchModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soCatchModuleNull; }
};
template <>
class soCaptureModuleBuilder<soCaptureModuleBuildConfigNull> {
public:
    soCaptureModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soCaptureModuleNull; }
};
template <>
class soTurnModuleBuilder<soTurnModuleBuildConfigNull> {
public:
    soTurnModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soTurnModuleNull; }
};
template <>
class soControllerModuleBuilder<soControllerModuleBuildConfigNull> {
public:
    soControllerModuleBuilder(soModuleAccesser*, s16) { }
    soControllerModule* getModule() { return (soControllerModule*)g_soControllerModuleNull; }
};
// Controller of an article that reads its owner's controller (the Pikmin articles): no controller or clatter slots of its own.
// HYPOTHESIS: the source spelling is soControllerModuleBuildConfig<Module, Controllers, Clatters> (map name); the fighters'
// one-argument placeholder owns that template name.
template <typename T, s32 Controllers, s32 Clatters>
class wnControllerModuleBuildConfig {
public:
    typedef T ModuleType;
};

template <typename T>
class soControllerModuleBuilder<wnControllerModuleBuildConfig<T, 0, 0> > {
    soSingletonHolder<soArrayNull<soControllerImpl> > m_controllers;
    soSingletonHolder<soArrayNull<soControllerClatter> > m_clatters;
    T m_controllerModule;
public:
    soControllerModuleBuilder(soModuleAccesser* acc, s16 manageId) :
#ifdef WN_CONTROLLER_NULL_ARRAYS_FN
        // Fetched through the function template: its getInstance copies are instantiated after the constructor, last
        // one first, so the clatter singleton takes its .bss place before the controller one (Super Sonic).
        m_controllerModule(acc, manageId, soGetArrayNull<soControllerImpl>(), soGetArrayNull<soControllerClatter>()) { }
#else
        m_controllerModule(acc, manageId, soSingletonHolder<soArrayNull<soControllerImpl> >::getInstance(),
                           soSingletonHolder<soArrayNull<soControllerClatter> >::getInstance()) { }
#endif
#ifdef WN_CONTROLLER_BUILDER_EXPLICIT_DTOR
    // WN_CONTROLLER_BUILDER_EXPLICIT_DTOR (opt-in, ft_ness): a fighter unit holds the weak copy of this destructor, so it
    // defines and instantiates it by hand (the article builders that need it live in the article units).
    ~soControllerModuleBuilder();
#endif
    T* getModule() { return &m_controllerModule; }
};
template <>
class soCameraModuleBuilder<soCameraModuleBuildConfigNull> {
public:
    soCameraModuleBuilder(soModuleAccesser*, soSet<soCameraRange>*, soSet<soCameraClipSphere>*, soEventObserverRegistrationDesc*) { }
    soCameraModule* getModule() { return (soCameraModule*)g_soCameraModuleNull; }
};
template <>
class soMotionModuleBuilder<soMotionModuleBuildConfigNull> {
    u8 unk0[4]; // HYPOTHESIS: the null selection owns a few bytes (the next builder starts a word later)
public:
    soMotionModuleBuilder(soModuleAccesser*, void*) { }
    soMotionModule* getModule() { return (soMotionModule*)g_soMotionModuleNull; }
};
template <>
class soComboModuleBuilder<soComboModuleBuildConfigNull> {
public:
    soComboModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soComboModuleNull; }
};
template <>
class soAreaModuleBuilder<soAreaModuleBuildConfigNull> {
#ifndef WN_MARIO_FIREBALL_UNIT
    // HYPOTHESIS: the null territory and target search builders (which use the shared null modules) follow the area builder;
    // only their storage (one byte each) is visible in the layout.
    u8 unkTerritory;
    u8 unkTargetSearch;
#endif
public:
    soAreaModuleBuilder(soModuleAccesser*, u8, soEventObserverRegistrationDesc*) { }
    void* getModule() { return g_soAreaModuleNull; }
};
template <>
class soPhysicsModuleBuilder<soPhysicsModuleBuildConfigNull> {
public:
    soPhysicsModuleBuilder(soModuleAccesser*, void*) { }
    void* getModule() { return g_soPhysicsModuleNull; }
};
template <>
class soSlopeModuleBuilder<soSlopeModuleBuildConfigNull> {
public:
    soSlopeModuleBuilder(soModuleAccesser*, float) { }
    void* getModule() { return g_soSlopeModuleNull; }
};
template <>
class soShadowModuleBuilder<soShadowModuleBuildConfigNull> {
public:
    soShadowModuleBuilder(soModuleAccesser*) { }
    soShadowModule* getModule() { return (soShadowModule*)g_soShadowModuleNull; }
};
template <>
class soItemManageModuleBuilder<soItemManageModuleBuildConfigNull> {
public:
    soItemManageModuleBuilder(soModuleAccesser*, void*) { }
    soItemManageModule* getModule() { return (soItemManageModule*)g_soItemManageModuleNull; }
};
template <>
class soColorBlendModuleBuilder<soColorBlendModuleBuildConfigNull> {
public:
    soColorBlendModuleBuilder(soModuleAccesser*) { }
    soColorBlendModule* getModule() { return (soColorBlendModule*)g_soColorBlendModuleNull; }
};
template <>
class soJostleModuleBuilder<soJostleModuleBuildConfigNull> {
public:
    soJostleModuleBuilder(soModuleAccesser*, void*) { }
    void* getModule() { return g_soJostleModuleNull; }
};
extern char g_soSituationModuleNull[]; // situation
extern char g_soVisibilityModuleNull[]; // visibility
template <>
class soSituationModuleBuilder<soSituationModuleBuildConfigNull> {
public:
#ifdef WN_MARIO_FIREBALL_UNIT
    soSituationModuleBuilder(soModuleAccesser*, s16, soEventObserverRegistrationDesc*) { }
#else
    soSituationModuleBuilder(s16, soModuleAccesser*, soEventObserverRegistrationDesc*) { }
#endif
    soSituationModule* getModule() { return (soSituationModule*)g_soSituationModuleNull; }
};

// The shared null posture, collision attack and kinetic modules of the articles that own none of them (the Jet Hammer, Mario's
// cape, Kirby's hammer ...).
extern char g_soPostureModuleNull[]; // posture
extern char g_soCollisionAttackModuleNull[]; // collision attack
extern char g_soKineticModuleNull[]; // kinetic
struct soPostureModuleBuildConfigNull { };
template <>
class soPostureModuleBuilder<soPostureModuleBuildConfigNull> {
public:
    soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*) { }
    soPostureModule* getModule() { return (soPostureModule*)g_soPostureModuleNull; }
};

// No interpolation entries are owned when the simple posture module follows its owner.
template <typename T>
class soPostureModuleBuilder<soPostureModuleBuildConfig<0, T> > {
    soSingletonHolder<soArrayNull<soInterpolation<Vec3f> > > m_interpolations;
    T m_module;
public:
    soPostureModuleBuilder(soModuleAccesser* acc, soEventObserverRegistrationDesc* desc) :
        m_module(acc, soSingletonHolder<soArrayNull<soInterpolation<Vec3f> > >::getInstance(), desc) {
        getModule()->initRot();
    }
    soPostureModule* getModule() { return &m_module; }
};

struct soCollisionAttackModuleBuildConfigNull { };
template <>
class soCollisionAttackModuleBuilder<soCollisionAttackModuleBuildConfigNull> {
public:
    soCollisionAttackModuleBuilder(soModuleAccesser*, int, u8, soEventObserverRegistrationDesc*) { }
    soCollisionAttackModule* getModule() { return (soCollisionAttackModule*)g_soCollisionAttackModuleNull; }
};

struct soKineticModuleBuildConfigNull { };
template <>
class soKineticModuleBuilder<soKineticModuleBuildConfigNull> {
public:
    soKineticModuleBuilder(soModuleAccesser*) { }
    soKineticModule* getModule() { return (soKineticModule*)g_soKineticModuleNull; }
};
template <>
class soVisibilityModuleBuilder<soVisibilityModuleBuildConfigNull> {
#ifndef WN_MARIO_FIREBALL_UNIT
    u8 unk0[4]; // HYPOTHESIS: the null selection owns a few bytes (the next builder starts a word later)
#endif
public:
    soVisibilityModuleBuilder(soModuleAccesser*, soVisibilityData*) { }
    soVisibilityModule* getModule() { return (soVisibilityModule*)g_soVisibilityModuleNull; }
};
extern char g_soStopModuleNull[]; // stop
template <>
class soStopModuleBuilder<soStopModuleBuildConfigNull> {
public:
    soStopModuleBuilder(soModuleAccesser*) { }
    soStopModule* getModule() { return (soStopModule*)g_soStopModuleNull; }
};
// The shared null sound module of the articles that own none (Ivysaur's vine).
extern u8 g_soSoundModuleNull[];
struct soSoundModuleBuildConfigNull { };
template <>
class soSoundModuleBuilder<soSoundModuleBuildConfigNull> {
public:
    soSoundModuleBuilder(soModuleAccesser*, soSoundIdExchanger*, soEventObserverRegistrationDesc*) { }
    soSoundModule* getModule() { return (soSoundModule*)g_soSoundModuleNull; }
};
template <>
class soAbnormalModuleBuilder<soAbnormalModuleBuildConfigNull> {
public:
    soAbnormalModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soAbnormalModuleNull; }
};

////////////////////////////////////////
// Module builders of the articles
////////////////////////////////////////

// Parameter customization: the plain module (no per-fighter customization).
#ifdef WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL
// BYTES: as a partial specialization its members are instantiated on use, which places the out-of-line module
// destructors after the inside event builder's teardown (Diddy barrel order) and the module's weak destructors right
// before this builder's teardown (R.O.B. Gyro order).
template <class M>
class soParamCustomizeModuleBuilder<soParamCustomizeModuleBuildConfig<M> > {
    M m_paramCustomizeModule;
#else
template <>
class soParamCustomizeModuleBuilder<soParamCustomizeModuleBuildConfig<soParamCustomizeModuleImpl> > {
    soParamCustomizeModuleImpl m_paramCustomizeModule;
#endif
public:
    soParamCustomizeModuleBuilder(soModuleAccesser*) { }
#ifdef FT_PARAM_CUSTOMIZE_BUILDER_DTOR_NOINLINE
    ~soParamCustomizeModuleBuilder() __attribute__((never_inline)) { }
#endif
#ifdef WN_MARIO_FIREBALL_UNIT
    soParamCustomizeModule* getModule() { return &m_paramCustomizeModule; }
#endif
};

// A motion module without transitions uses the shared null transition module of sora_melee.
struct soTransitionModuleBuildConfigNull { };
template <>
class soTransitionModuleBuilder<soTransitionModuleBuildConfigNull> {
public:
    soTransitionModuleBuilder() { }
    soTransitionModule* getModule() { return (soTransitionModule*)&soSingletonConcrete<soTransitionModuleNull>::ms_instance; }
};

// Motion without partial / other animations or an anim obj cache: the null arrays come from singletons, the null cache
// module is sora_melee's.
class soMotionAnimObjCacheModuleNull;

#ifdef WN_MARIO_FIREBALL_UNIT
#pragma push
#pragma pool_data off
#endif
template <u32 DataNum, typename T, typename TransitionConfig>
class soMotionModuleBuilder<soMotionModuleBuildConfig<DataNum, T, 0, 0, TransitionConfig,
                                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > > {
    soTransitionModuleBuilder<TransitionConfig> m_transitionBuilder;  // +0
    soSingletonHolder<soArrayNull<soPartialAnim> > m_partialAnims;
    soSingletonHolder<soArrayNull<soOtherAnim> > m_otherAnims;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soSingletonHolder<soArrayNull<u32> > m_u32s;
    soArrayContractibleTable<soMotionDataConst> m_motionData;         // +0x88
    soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> m_cache;
    T m_module;                                                       // +0x9C
public:
#ifdef WN_MOTION_BUILDER_OUT_OF_LINE // BYTES: the article unit calls this builder's constructor and getModule out of line
    soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) __attribute__((never_inline)) :
#else
    soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) :
#endif
        m_transitionBuilder(),
        m_motionData((const soMotionData*)motionData, DataNum),
        m_module(acc, &m_motionData, m_transitionBuilder.getModule(), soGetArrayNull<soPartialAnim>(),
                 soGetArrayNull<soOtherAnim>(), (soArray<soTransitionTermPack>*)&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance,
                 soGetArrayNull<u32>(),
                 static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), false,
                 (soMotionAnimObjCacheModule*)g_soMotionAnimObjCacheModuleNull) {
        acc->getModelModule().isNull();
    }
#ifdef FT_PIKACHU_WEAPON_MOTION_DTOR
    ~soMotionModuleBuilder() __attribute__((never_inline));
#else
    ~soMotionModuleBuilder() { }
#endif
#ifdef WN_MOTION_BUILDER_OUT_OF_LINE
    soMotionModule* getModule() __attribute__((never_inline)) { return &m_module; }
#else
    soMotionModule* getModule() { return &m_module; }
#endif
};
#ifdef WN_MARIO_FIREBALL_UNIT
#pragma pop
#endif

// Articles with one other-animation slot still use the shared null cache.
template <u32 DataNum, typename T, typename TransitionConfig>
class soMotionModuleBuilder<soMotionModuleBuildConfig<DataNum, T, 0, 1, TransitionConfig,
                                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > > {
    soTransitionModuleBuilder<TransitionConfig> m_transitionBuilder;
    soSingletonHolder<soArrayNull<soPartialAnim> > m_partialAnims;
    soArraySelectHolder<1, soArrayVector<soOtherAnim, 1>, soSingletonHolder<soArrayNull<soOtherAnim> > > m_otherAnims;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soSingletonHolder<soArrayNull<u32> > m_u32s;
#if defined(FT_POKETRAINER_MOTION_DTOR) && !defined(WN_POKE_TRAINER_M_BALL_UNIT) && !defined(WN_POKE_TRAINER_FINAL_UNIT)
    // The weapon teardown never destroys this table. A real soArrayContractibleTable would emit that call.
    u32 m_motionDataPad[4];
#else
    soArrayContractibleTable<soMotionDataConst> m_motionData;
#endif
    soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> m_cache;
    T m_module;
public:
    soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) :
        m_transitionBuilder(), m_otherAnims(1, 0),
#if defined(FT_POKETRAINER_MOTION_DTOR) && !defined(WN_POKE_TRAINER_M_BALL_UNIT) && !defined(WN_POKE_TRAINER_FINAL_UNIT)
        m_module(acc, (soArrayContractibleTable<soMotionDataConst>*)m_motionDataPad, m_transitionBuilder.getModule(),
#else
        m_motionData((const soMotionData*)motionData, DataNum),
        m_module(acc, &m_motionData, m_transitionBuilder.getModule(),
#endif
                 soGetArrayNull<soPartialAnim>(), m_otherAnims.get(),
                 (soArray<soTransitionTermPack>*)&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance,
                 soGetArrayNull<u32>(),
                 static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), false,
                 (soMotionAnimObjCacheModule*)g_soMotionAnimObjCacheModuleNull) {
        acc->getModelModule().isNull();
    }
#if defined(FT_POKETRAINER_MOTION_DTOR) || defined(FT_PIKACHU_WEAPON_MOTION_DTOR)
    // The Poke Ball, the Final Smash and Kirby's Pikmin each own an out-of-line copy of this teardown.
    ~soMotionModuleBuilder() __attribute__((never_inline));
#else
    ~soMotionModuleBuilder() { }
#endif
    soMotionModule* getModule() { return &m_module; }
};

// Articles with two other-animation slots use the shared null cache as well.
template <u32 DataNum, typename T, typename TransitionConfig>
class soMotionModuleBuilder<soMotionModuleBuildConfig<DataNum, T, 0, 2, TransitionConfig,
                                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > > {
    soTransitionModuleBuilder<TransitionConfig> m_transitionBuilder;
    soSingletonHolder<soArrayNull<soPartialAnim> > m_partialAnims;
    soArraySelectHolder<1, soArrayVector<soOtherAnim, 2>, soSingletonHolder<soArrayNull<soOtherAnim> > > m_otherAnims;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soSingletonHolder<soArrayNull<u32> > m_u32s;
    soArrayContractibleTable<soMotionDataConst> m_motionData;
    soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> m_cache;
    T m_module;
public:
    soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) :
        m_transitionBuilder(), m_otherAnims(2, 0),
        m_motionData((const soMotionData*)motionData, DataNum),
        m_module(acc, &m_motionData, m_transitionBuilder.getModule(),
                 soGetArrayNull<soPartialAnim>(), m_otherAnims.get(),
                 (soArray<soTransitionTermPack>*)&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance,
                 soGetArrayNull<u32>(),
                 static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), false,
                 (soMotionAnimObjCacheModule*)g_soMotionAnimObjCacheModuleNull) {
        acc->getModelModule().isNull();
    }
    ~soMotionModuleBuilder() { }
    soMotionModule* getModule() { return &m_module; }
};

// Model without virtual nodes: see so/so_module_accesser_builder.h.


// Team of an article: the team number from the build data, both team views are plain soTeamImpl.
#ifdef WN_TEAM_MODULE_BUILDER_PARTIAL
// BYTES: as a partial specialization its members are instantiated on use, which places the out-of-line soTeamImpl
// constructor and destructor after the posture builder's teardown (boomerang order).
template <class T>
class soTeamModuleBuilder<soTeamModuleBuildConfig<T, soTeamModuleImpl> > {
    T m_team;
    T m_teamIndirect;
#else
template <>
class soTeamModuleBuilder<soTeamModuleBuildConfig<soTeamImpl, soTeamModuleImpl> > {
    soTeamImpl m_team;
    soTeamImpl m_teamIndirect;
#endif
    soTeamModuleImpl m_module;
public:
    soTeamModuleBuilder(s32 team, soModuleAccesser* acc)
// BYTES: the dummy fighter and the Landmaster call the team builder constructor out of line
#if defined(WN_DUMMY_FIGHTER_FULL_BUILDER) || defined(WN_FOX_LAND_MASTER_UNIT)
        __attribute__((never_inline))
#endif
        :
        m_team(team), m_teamIndirect(team), m_module(&m_team, &m_teamIndirect, &m_team, acc, &g_soEventObserverRegistrationDescNull) { }
    ~soTeamModuleBuilder() { }
    soTeamModuleImpl* getModule() { return &m_module; }
};

// Attack collision without absolute attacks: the absolute array is the null array.
template <soCollision::Category Cat, u32 P, class M, u32 G, bool b1, bool b2>
class soCollisionAttackModuleBuilder<soCollisionAttackModuleBuildConfig<Cat, P, 0, M, G, b1, b2> > {
    soArrayVector<soCollisionAttackPart, P> m_attackPartArrayVector;
    soArrayVector<soCollisionGroup, G> m_collisionGroupArrayVector;
    soArrayNull<soCollisionAttackAbsolute> m_attackAbsoluteArray;
    M m_attackModule;
public:
    soCollisionAttackModuleBuilder(soModuleAccesser* moduleAccesser, int taskId, u8 taskCategory,
                                   soEventObserverRegistrationDesc* registrationDesc) :
        m_attackPartArrayVector(P, soCollisionAttackPart(Cat, b1), 0),
        m_collisionGroupArrayVector(G, 0),
        m_attackAbsoluteArray(0, soCollisionAttackAbsolute()),
        m_attackModule(moduleAccesser, taskId, (gfTask::Category)taskCategory, &m_attackPartArrayVector, &m_collisionGroupArrayVector,
                       &m_attackAbsoluteArray, registrationDesc, b2) { }
#ifdef WN_ARTICLE_BUILDER_USER_DTORS
    // BYTES: opt-in; Fox's fighter unit tears this builder down through an out-of-line weak copy.
    ~soCollisionAttackModuleBuilder() __attribute__((never_inline)) { }
#endif
    soCollisionAttackModule* getModule() { return &m_attackModule; }
};

#ifdef FT_POKETRAINER_ATTACK_SEVEN
// The Final Smash names one group and then stores one group per part. The zero-absolute slot is four bytes and is not torn down.
template <>
class soCollisionAttackModuleBuilder<soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 7, 0, soCollisionAttackModuleImpl, 1, false, true> > {
    soArrayVector<soCollisionAttackPart, 7> m_attackPartArrayVector;
    soArrayVector<soCollisionGroup, 7> m_collisionGroupArrayVector;
#ifdef WN_POKE_TRAINER_FINAL_UNIT // the article unit builds the (empty) absolute array; the fighter never tears it down
    soArrayNull<soCollisionAttackAbsolute> m_attackAbsoluteArray;
#else
    u32 m_attackAbsolutePad;
#endif
    soCollisionAttackModuleImpl m_attackModule;
public:
    soCollisionAttackModuleBuilder(soModuleAccesser* moduleAccesser, int taskId, u8 taskCategory,
                                   soEventObserverRegistrationDesc* registrationDesc) :
        m_attackPartArrayVector(7, soCollisionAttackPart(soCollision::Category_Fighter, false), 0),
        m_collisionGroupArrayVector(7, 0),
#ifdef WN_POKE_TRAINER_FINAL_UNIT
        m_attackAbsoluteArray(0, soCollisionAttackAbsolute()),
        m_attackModule(moduleAccesser, taskId, (gfTask::Category)taskCategory, &m_attackPartArrayVector, &m_collisionGroupArrayVector,
                       &m_attackAbsoluteArray, registrationDesc, true) { }
#else
        m_attackAbsolutePad(0),
        m_attackModule(moduleAccesser, taskId, (gfTask::Category)taskCategory, &m_attackPartArrayVector, &m_collisionGroupArrayVector,
                       (soArray<soCollisionAttackAbsolute>*)0, registrationDesc, true) { }
#endif
    ~soCollisionAttackModuleBuilder() __attribute__((never_inline));
    soCollisionAttackModule* getModule() { return &m_attackModule; }
};
#endif

// Damage of an article: null effector and transactor singletons.
// HYPOTHESIS: the source config is soDamageModuleBuildConfig<Module, 1, soSingletonHolder<Transactor>, ...> (map name); that
// template name is taken by the fighters' placeholder, so the article form is spelled separately.
template <typename T, s32 N, typename TransactorHolder, typename EffectorHolder>
class wnDamageModuleBuildConfig {
public:
    typedef T ModuleType;
};

template <typename T, s32 N, typename TransactorHolder, typename EffectorHolder>
class soDamageModuleBuilder<wnDamageModuleBuildConfig<T, N, TransactorHolder, EffectorHolder> > :
    public soArraySelectHolder<1, soArrayVector<soDamage, 1>, soArrayNull<soDamage> > {
    T m_damageModule;
public:
    soDamageModuleBuilder(soModuleAccesser* acc, soEventObserverRegistrationDesc* regDesc) :
        soArraySelectHolder<1, soArrayVector<soDamage, 1>, soArrayNull<soDamage> >(1, 0),
        m_damageModule(acc, this->get(), EffectorHolder::getInstance(), TransactorHolder::getInstance(), regDesc) { }
    T* getModule() { return &m_damageModule; }
};

// Shake without terms.
template <typename T>
class soShakeModuleBuilder<soShakeModuleBuildConfig<0, T> > {
    soSingletonHolder<soArrayNull<soShakeTerm> > m_terms;
    T m_shakeModule;
public:
    soShakeModuleBuilder(soModuleAccesser* acc, void* shakeData) :
        m_shakeModule(acc, soSingletonHolder<soArrayNull<soShakeTerm> >::getInstance(), shakeData) { }
    T* getModule() { return &m_shakeModule; }
};

// Sound with the single-generator accesser.
// HYPOTHESIS: source form soSoundModuleBuildConfig<0, soSound3dGeneratorAccesserImpl, soSoundModuleImpl> (map name); the
// fighters' placeholder owns that template name.
template <s32 N, typename G, typename T>
class wnSoundModuleBuildConfig {
public:
    typedef G GeneratorType;
    typedef T ModuleType;
};

template <s32 N, typename G, typename T>
class soSoundModuleBuilder<wnSoundModuleBuildConfig<N, G, T> > {
    G m_generator;
    T m_soundModule;
public:
    soSoundModuleBuilder(soModuleAccesser* acc, soSoundIdExchanger* exchanger, soEventObserverRegistrationDesc* regDesc) :
        m_generator(), m_soundModule(acc, &m_generator, exchanger, true, false, regDesc) { }
    T* getModule() { return &m_soundModule; }
};

// Visibility with the simple module.
template <s32 N>
class soVisibilityModuleBuilder<soVisibilityModuleBuildConfig<soVisibilityModuleSimple, N> > {
    soVisibilityModuleSimple m_module;
public:
    soVisibilityModuleBuilder(soModuleAccesser* acc, soVisibilityData* data) : m_module(acc, data, N) { }
    soVisibilityModuleSimple* getModule() { return &m_module; }
};

// A status without its own work bank uses the shared empty work instance.
// Native Mario water construction passes g_soGeneralWork to the status module.
// HYPOTHESIS: original build-config spelling follows the preserved destructor map.
#include <so/work/so_general_work.h>
struct soGeneralWorkBuildConfigNull { };
template <>
class soGeneralWorkBuilder<soGeneralWorkBuildConfigNull> {
public:
    soGeneralWorkBuilder() { }
    soGeneralWorkAbstract* getModule() { return &g_soGeneralWork; }
};

// Articles such as Mario's cape have no animation-command or status module.
// HYPOTHESIS: source config spellings; native module enumeration establishes the null instances.
struct soAnimCmdModuleBuildConfigNull { };
extern char g_soAnimCmdModuleNull[];
template <>
class soAnimCmdModuleBuilder<soAnimCmdModuleBuildConfigNull> {
    // HYPOTHESIS: the null selection retains a word of storage. Mario's cape's
    // work-bank and effect construction establish this extent, but not its contents.
    u32 unk0;
public:
    soAnimCmdModuleBuilder(s16) { }
    soAnimCmdModule* getModule() { return (soAnimCmdModule*)g_soAnimCmdModuleNull; }
};
struct soStatusModuleBuildConfigNull { };
extern char g_soStatusModuleNull[];
template <>
class soStatusModuleBuilder<soStatusModuleBuildConfigNull> {
public:
    soStatusModuleBuilder(soModuleAccesser*, const soStatusData*, void*) { }
    soStatusModule* getModule() { return (soStatusModule*)g_soStatusModuleNull; }
};

// Status of an article.
// HYPOTHESIS: the source spelling is soStatusModuleBuildConfig<Kinds, GeneralWork, DataCount, Transition> (map name); that
// template name is taken by the fighters' five-argument placeholder.
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class wnStatusModuleBuildConfig {
public:
    enum { StatusKindCap = StatusKinds, DataCount = StatusDataCount };
    typedef GeneralWorkConfig GeneralWorkBuildConfig;
    typedef TransitionConfig TransitionBuildConfig;
};

// The article selection constructs its module with an unassigned blend index.
// Kinetic module of an article: the weapon kinetic module, eight energies, the given mediator.
template <typename M>
class soKineticModuleBuilder<soKineticModuleBuildConfigMediator<wnKineticModuleImpl, M> > {
    wnKineticModuleImpl m_module;                                  // +0x0
    soInstanceManagerFullPropertyVector<soKineticEnergy*, 8> m_manager; // +0x30
    M m_mediator;                                                  // +0xB0
public:
    soKineticModuleBuilder(soModuleAccesser* acc) :
        m_module(acc, &m_manager, &m_mediator), m_manager(false), m_mediator() { }
#ifdef WN_ARTICLE_BUILDER_USER_DTORS
    // BYTES: opt-in; Fox's fighter unit tears this builder down through an out-of-line weak copy.
    ~soKineticModuleBuilder() __attribute__((never_inline)) { }
#endif
    soKineticModule* getModule() { return (soKineticModule*)&m_module; }
};

// Kinetic module of an article with another energy capacity (two for Ness's/Lucas's PK Starstorm, twelve for
// Kirby's Nabe).
// HYPOTHESIS: source spelling; the builder map name is the same as the eight-energy one.
template <typename Impl, typename M, int Capacity>
class wnKineticModuleBuildConfigSized { };

template <typename M, int Capacity>
class soKineticModuleBuilder<wnKineticModuleBuildConfigSized<wnKineticModuleImpl, M, Capacity> > {
    wnKineticModuleImpl m_module;                                              // +0x0
    soInstanceManagerFullPropertyVector<soKineticEnergy*, Capacity> m_manager; // +0x30
    M m_mediator;
public:
    soKineticModuleBuilder(soModuleAccesser* acc) :
        m_module(acc, &m_manager, &m_mediator), m_manager(false), m_mediator() { }
    soKineticModule* getModule() { return (soKineticModule*)&m_module; }
};

// Effect of an article.
// HYPOTHESIS: source spelling soEffectModuleBuildConfig<Continual, Screen, Time, U32, ScreenNum, Module> (map name); the
// fighters' placeholder owns that template name.
template <s32 Continual, s32 Screen, s32 Time, s32 U32, s32 Num, typename T>
class wnEffectModuleBuildConfig {
public:
    typedef T ModuleType;
};

template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 0, 1, -1, T> > :
    public soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> > {
    // HYPOTHESIS: the disabled time selection occupies this slot (its array is the null singleton).
    u8 unk38[4];
#ifdef FT_EFFECT_SCREEN_SINGLETON_HOLDER
    typedef soSingletonHolder<soArrayNull<efScreenHandle> > ScreenNullHolder;
#else
    typedef soArrayNull<efScreenHandle> ScreenNullHolder;
#endif
    soArraySelectHolder<1, soArrayVector<efScreenHandle, 1>, ScreenNullHolder> m_screens; // +0x3C
    soArrayVector<u32, 1> m_u32s;                                                                     // +0x48
    T m_effectModule;                                                                                 // +0x58
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> >(1, 0),
        m_screens(1, 0), m_u32s(1, 0, 0),
        m_effectModule(acc, this->get(), nodeData, &m_u32s, soSingletonHolder<soArrayNull<soEffectTime> >::getInstance(), emitData,
                       regDesc, commonData, -1, screenData, m_screens.get()) { }
    T* getModule() { return &m_effectModule; }
#ifdef FT_ARTICLE_BUILDER_DTOR_OUTLINE
    ~soEffectModuleBuilder();
#elif defined(WN_ARTICLE_BUILDER_DTORS) // MATCH-ONLY: the fighter REL calls these builder destructors out of line
    ~soEffectModuleBuilder() { }
#endif
};

// The Oil article selects the shared null Glow instance in its enumeration.
// HYPOTHESIS: the null build-config spelling is not preserved in module RTTI.
struct soGlowModuleBuildConfigNull { };
extern char g_soGlowModuleNull[];
template <>
class soGlowModuleBuilder<soGlowModuleBuildConfigNull> {
public:
    soGlowModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soGlowModuleNull; }
};

// Slow / reflect / glow of an article.
#ifdef WN_ARTICLE_NULL_BUILDERS_FIRST
// BYTES: as a partial specialization its members are emitted with the other instantiated builders, after the null ones.
template <class M>
class soSlowModuleBuilder<soSlowModuleBuildConfig<M> > {
    M m_module;
#else
template <>
class soSlowModuleBuilder<soSlowModuleBuildConfig<soSlowModuleSimple> > {
    soSlowModuleSimple m_module;
#endif
public:
    soSlowModuleBuilder(soModuleAccesser* acc) : m_module(acc) { }
#ifdef WN_ARTICLE_BUILDER_DTORS // MATCH-ONLY: the fighter REL calls these builder destructors out of line
    ~soSlowModuleBuilder();
#endif
    soSlowModuleSimple* getModule() { return &m_module; }
};

template <s32 Kind, typename T>
class soReflectModuleBuildConfig {
public:
    typedef T ModuleType;
};

template <s32 Kind, typename T>
class soReflectModuleBuilder<soReflectModuleBuildConfig<Kind, T> > {
    T m_module;
public:
    soReflectModuleBuilder(soModuleAccesser* acc) : m_module(acc, Kind) { }
#ifdef FT_ARTICLE_BUILDER_DTOR_OUTLINE
    ~soReflectModuleBuilder();
#elif defined(WN_ARTICLE_BUILDER_DTORS) // MATCH-ONLY: the fighter REL calls these builder destructors out of line
    ~soReflectModuleBuilder() { }
#endif
    T* getModule() { return &m_module; }
};

#ifdef WN_ARTICLE_NULL_BUILDERS_FIRST
template <class M>
class soGlowModuleBuilder<soGlowModuleBuildConfig<M> > {
    M m_module;
#else
template <>
class soGlowModuleBuilder<soGlowModuleBuildConfig<soGlowModuleSimple> > {
    soGlowModuleSimple m_module;
#endif
public:
    soGlowModuleBuilder(soModuleAccesser* acc) : m_module(acc) { }
#ifdef WN_ARTICLE_BUILDER_DTORS // MATCH-ONLY: the fighter REL calls these builder destructors out of line
    ~soGlowModuleBuilder();
#endif
    soGlowModuleSimple* getModule() { return &m_module; }
};

////////////////////////////////////////
// Anim cmd threads of an article
////////////////////////////////////////

// Disabled thread: no storage of its own, the command data queries still happen.
template <class BC>
class soAnimCmdControlUnitBuilderNull {
public:
    soAnimCmdControlUnitBuilderNull(soModuleAccesser*, void*, void*, void*) { }
};

template <bool Enabled, class BC>
struct wnAnimCmdControlUnitSelect {
    typedef soAnimCmdControlUnitBuilder<BC> Type;
};
template <class BC>
struct wnAnimCmdControlUnitSelect<false, BC> {
    typedef soAnimCmdControlUnitBuilderNull<BC> Type;
};

// Four command threads (each: enabled, table capacity, two unknown values) and the uniq interpreter thread 4.
// HYPOTHESIS: meaning of the per-thread values beyond the command table capacity.
template <int E0, int C0, int A0, int B0, int E1, int C1, int A1, int B1, int E2, int C2, int A2, int B2, int E3, int C3, int A3, int B3>
class wnAnimCmdModuleSubBuildConfigDefault {
public:
    typedef soAnimCmdControlUnitBuildConfig<0, 1, C0, A0, B0, 0, 0, 8> Unit0Config;
    typedef soAnimCmdControlUnitBuildConfig<1, 2, C1, A1, B1, 1, 0, 8> Unit1Config;
    typedef soAnimCmdControlUnitBuildConfig<2, 2, C2, A2, B2, 1, 0, 8> Unit2Config;
    typedef soAnimCmdControlUnitBuildConfig<3, 2, C3, A3, B3, 1, 0, 8> Unit3Config;
    typedef soAnimCmdControlUnitBuildConfigUniq<4, 8> Unit4Config;
    // HYPOTHESIS: thread 5 (attribute 0x10, one command table entry) is off unless a configuration enables it.
    typedef soAnimCmdControlUnitBuildConfig<5, 0x10, 1, 0, 0, 1, 0, 8> Unit5Config;
    enum { Unit0Enabled = E0, Unit1Enabled = E1, Unit2Enabled = E2, Unit3Enabled = E3, Unit4Enabled = 1, Unit5Enabled = 0 };
};

// The same four command threads without the uniq interpreter thread 4 (the Kirby hammer builds only thread 0).
template <int E0, int C0, int A0, int B0, int E1, int C1, int A1, int B1, int E2, int C2, int A2, int B2, int E3, int C3, int A3, int B3>
class wnAnimCmdModuleSubBuildConfigNoUniq : public wnAnimCmdModuleSubBuildConfigDefault<E0, C0, A0, B0, E1, C1, A1, B1, E2, C2, A2, B2, E3, C3, A3, B3> {
public:
    enum { Unit4Enabled = 0 };
};

class soAnimCmdControlUnitBuilderUniqNull {
public:
    soAnimCmdControlUnitBuilderUniqNull(soModuleAccesser*) { }
};

template <bool Enabled, class BC>
struct wnAnimCmdUniqSelect {
    typedef soAnimCmdControlUnitBuilderUniq<BC> Type;
};
template <class BC>
struct wnAnimCmdUniqSelect<false, BC> {
    typedef soAnimCmdControlUnitBuilderUniqNull Type;
};

template <class BC>
class wnAnimCmdModuleSubBuilder {
    typename wnAnimCmdControlUnitSelect<BC::Unit0Enabled != 0, typename BC::Unit0Config>::Type m_unit0; // +0
    typename wnAnimCmdControlUnitSelect<BC::Unit1Enabled != 0, typename BC::Unit1Config>::Type m_unit1; // +0x12C
    typename wnAnimCmdControlUnitSelect<BC::Unit2Enabled != 0, typename BC::Unit2Config>::Type m_unit2; // +0x258
    typename wnAnimCmdControlUnitSelect<BC::Unit3Enabled != 0, typename BC::Unit3Config>::Type m_unit3; // +0x384
    typename wnAnimCmdUniqSelect<BC::Unit4Enabled != 0, typename BC::Unit4Config>::Type m_unit4;       // +0x4B0
#ifdef WN_ANIMCMD_UNIT5_SELECT // only a config that declares Unit5Config can use this
    typename wnAnimCmdControlUnitSelect<BC::Unit5Enabled != 0, typename BC::Unit5Config>::Type m_unit5;
#else
    soAnimCmdControlUnitBuilderNull<void> m_unit5;
#endif
public:
#ifdef WN_ANIMCMD_SUB_BUILDER_EXTERN
    // The unit calls the weak constructor another unit owns in the link order and emits no copy (nor its constants).
    wnAnimCmdModuleSubBuilder(soModuleAccesser* acc, const soModuleAccesserBuildData& bd);
#elif defined(WN_ANIMCMD_SUB_BUILDER_LATE)
    // The unit defines the (never inlined) constructor after the module builders: the original emits it there.
    wnAnimCmdModuleSubBuilder(soModuleAccesser* acc, const soModuleAccesserBuildData& bd) __attribute__((never_inline));
#else
    wnAnimCmdModuleSubBuilder(soModuleAccesser* acc, const soModuleAccesserBuildData& bd)
#ifdef WN_ACCESSER_CTOR_INLINE
        __attribute__((always_inline))
#elif defined(WN_MARIO_FIREBALL_UNIT)
        // BYTES: emitted as a standalone weak constructor in sora_melee rather than inlining into wnModuleAccesserBuilder.
        __attribute__((never_inline))
#endif
        :
        m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
        m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
        m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
        m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
        m_unit4(acc),
        m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }
#endif
#ifdef FT_ANIMCMD_SUB_DTOR_NOINLINE
    // The fighter unit calls this teardown out of line (the cloud article's command builder).
    ~wnAnimCmdModuleSubBuilder() __attribute__((never_inline)) { }
#elif defined(WN_ANIMCMD_SUB_DTOR_LATE)
    ~wnAnimCmdModuleSubBuilder(); // the unit defines it right after the constructor (the original emits the pair together)
#else
    ~wnAnimCmdModuleSubBuilder() { }
#endif
};

////////////////////////////////////////
// Common build config of the articles (null modules everywhere); an article config derives from it.
////////////////////////////////////////

typedef soTypeList<soIntToType<4>, soTypeListNullType> wnMotionTransitionTypeList;
typedef soTypeList<soIntToType<6>, soTypeListNullType> wnStatusTransitionTypeList;

#ifdef FT_POKETRAINER_MOTION_DTOR
// The type list still says soIntToType<4>. The Poke Ball and Final Smash store one term, and the module tail is not torn down.
template <>
class soArrayPool<soIntToType<4>, soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> > > :
    public soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> > {
    soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, 1> m_array;
public:
    enum { Depth = 1 };
#if defined(WN_POKE_TRAINER_M_BALL_UNIT) || defined(WN_POKE_TRAINER_FINAL_UNIT) || defined(FT_POKETRAINER_MOTION) // these units default-construct the term array
    soArrayPool() : m_array() { }
#else
    soArrayPool() : m_array(0) { }
#endif
    soArray<soInstanceUnitFullProperty<soTransitionTerm> >* getArray(int index, int total) {
        if (index == total - Depth) {
            return &m_array;
        }
        return soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> >::getArray(index, total);
    }
};

#if !defined(WN_POKE_TRAINER_M_BALL_UNIT) && !defined(WN_POKE_TRAINER_FINAL_UNIT) // the Poke Ball and Final Smash units build the generic transition module over the one-term arrays
template <>
class soTransitionModuleBuilder<soTransitionModuleBuildConfig<wnMotionTransitionTypeList> > {
    soArrayVector<soTransitionTermGroup, 1> m_groups;
    soJagArray<soInstanceUnitFullProperty<soTransitionTerm>, wnMotionTransitionTypeList> m_termArrays;
    u8 m_moduleBytes[0x18];
public:
    soTransitionModuleBuilder() : m_groups(0) {
        for (int i = 0; i < 1; i++) {
            soTransitionTermGroup group(m_termArrays.getArrayAt(i));
            soArray<soTransitionTermGroup>* groups = &m_groups;
            groups->push(group);
        }
    }
#ifdef WN_MOTION_TRANSITION_BUILDER_DTOR_EXTERN
    // Opt-in (Pikmin article): the module keeps the fighter unit's copy of this destructor; the article unit only calls it.
    ~soTransitionModuleBuilder();
#else
    ~soTransitionModuleBuilder() { }
#endif
    soTransitionModule* getModule() { return (soTransitionModule*)m_moduleBytes; }
};
// The Poke Ball's own type list, which says soIntToType<1>: its builders are not the soIntToType<4> ones of the Fox Blaster.
template <>
class soTransitionModuleBuilder<soTransitionModuleBuildConfig<soTypeList<soIntToType<1>, soTypeListNullType> > > {
    soArrayVector<soTransitionTermGroup, 1> m_groups;
    soJagArray<soInstanceUnitFullProperty<soTransitionTerm>, soTypeList<soIntToType<1>, soTypeListNullType> > m_termArrays;
    u8 m_moduleBytes[0x18];
public:
    soTransitionModuleBuilder() : m_groups(0) {
        soTransitionTermGroup group(m_termArrays.getArrayAt(0));
        m_groups.push(group);
    }
    ~soTransitionModuleBuilder() { }
    soTransitionModule* getModule() { return (soTransitionModule*)m_moduleBytes; }
};
#endif
#endif

class wnCommonBuildConfig {
public:
    typedef wnInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soHeapModuleBuildConfig<soHeapModuleImpl> HeapModuleBuildConfig;
    typedef soParamCustomizeModuleBuildConfig<soParamCustomizeModuleImpl> ParamCustomizeModuleBuildConfig;
    typedef soResourceModuleBuildConfig<0, soResourceIdAccesserImpl, soResourceModuleImpl> ResourceModuleBuildConfig;
    typedef soPostureModuleBuildConfig<1, soPostureModuleImpl> PostureModuleBuildConfig;
    typedef soGroundModuleBuildConfig<1, soGroundModuleImpl> GroundModuleBuildConfig;
    typedef soSituationModuleBuildConfig<soSituationModuleImpl> SituationModuleBuildConfig;
    typedef soTeamModuleBuildConfig<soTeamImpl, soTeamModuleImpl> TeamModuleBuildConfig;
    typedef soCollisionShieldModuleBuildConfigNull CollisionShieldModuleBuildConfig;
    typedef soCollisionReflectorModuleBuildConfigNull CollisionReflectorModuleBuildConfig;
    typedef soCollisionCatchModuleBuildConfigNull CollisionCatchModuleBuildConfig;
    typedef ftNullCollisionSearchModuleBuilder CollisionSearchModuleBuilder;
    typedef soCatchModuleBuildConfigNull CatchModuleBuildConfig;
    typedef soCaptureModuleBuildConfigNull CaptureModuleBuildConfig;
    typedef soStopModuleBuildConfig<soStopModuleImpl> StopModuleBuildConfig;
    typedef soTurnModuleBuildConfigNull TurnModuleBuildConfig;
    typedef soShakeModuleBuildConfig<0, soShakeModuleSimple> ShakeModuleBuildConfig;
    typedef wnSoundModuleBuildConfig<0, soSound3dGeneratorAccesserImpl, soSoundModuleImpl> SoundModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleSimple, 1> VisibilityModuleBuildConfig;
    typedef soControllerModuleBuildConfigNull ControllerModuleBuildConfig;
    typedef soCameraModuleBuildConfigNull CameraModuleBuildConfig;
    typedef soWorkManageModuleBuildConfig<soWorkManageModuleImpl> WorkManageModuleBuildConfig;
    typedef soAnimCmdModuleBuildConfig<6, soAnimCmdModuleImpl> AnimCmdModuleBuildConfig;
    typedef soKineticModuleBuildConfigMediator<wnKineticModuleImpl, soKineticMediatorNull> KineticModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<7, 6, 1> GeneralWorkBuildConfig;
    typedef ftNullGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef wnEffectModuleBuildConfig<1, 1, 0, 1, -1, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soComboModuleBuildConfigNull ComboModuleBuildConfig;
    typedef soAreaModuleBuildConfigNull AreaModuleBuildConfig;
    typedef soPhysicsModuleBuildConfigNull PhysicsModuleBuildConfig;
    typedef soSlopeModuleBuildConfigNull SlopeModuleBuildConfig;
    typedef soShadowModuleBuildConfigNull ShadowModuleBuildConfig;
    typedef soItemManageModuleBuildConfigNull ItemManageModuleBuildConfig;
    typedef soColorBlendModuleBuildConfigNull ColorBlendModuleBuildConfig;
    typedef soJostleModuleBuildConfigNull JostleModuleBuildConfig;
    typedef soAbnormalModuleBuildConfigNull AbnormalModuleBuildConfig;
    typedef soSlowModuleBuildConfig<soSlowModuleSimple> SlowModuleBuildConfig;
    typedef soReflectModuleBuildConfig<0, soReflectModuleImpl> ReflectModuleBuildConfig;
    typedef soGlowModuleBuildConfig<soGlowModuleSimple> GlowModuleBuildConfig;
};

////////////////////////////////////////
// soModuleAccesserBuilder<BC>: the article constructor (declared in ft_module_accesser_builder.h)
////////////////////////////////////////

// MATCH-ONLY: the owner's task id is read through a helper; it changes the order in which the register allocator sees the values the
// attack module builder takes from the owner (the category goes to r20, the task id to r22 as in the target).
inline int wnOwnerTaskId(StageObject* owner) { return owner->m_taskId; }

template <class BC>
inline soModuleAccesserBuilder<BC>::soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bdRef) :
    m_moduleAccsr(
        owner,
        soResourceModuleBuilder<typename BC::ResourceModuleBuildConfig>::getModule(&m_resourceModuleBuilder),
        soModelModuleBuilder<typename BC::ModelModuleBuildConfig>::getModule(&m_modelModuleBuilder),
        (soMotionModule*)m_motionBuilder.getModule(),
        (soPostureModule*)m_postureModuleBuilder.getModule(),
        (soGroundModule*)m_groundModuleBuilder.getModule(),
        (soSituationModule*)m_situationModuleBuilder.getModule(),
        (soTeamModule*)m_teamBuilder.getModule(),
        (soCollisionAttackModule*)m_attackModuleBuilder.getModule(),
        (soCollisionHitModule*)m_hitModuleBuilder.getModule(),
        (soCollisionShieldModule*)m_shieldModuleBuilder.getModule(),
        (soCollisionShieldModule*)m_reflectorModuleBuilder.getModule(),
        ftReflectorBase<typename BC::CollisionReflectorModuleBuildConfig>::getAbsorber(&m_reflectorModuleBuilder),
        (void*)m_collisionCatchModuleBuilder.getModule(),
        (soCollisionSearchModule*)m_searchBuilder.getModule(),
        (soDamageModule*)m_damageModuleBuilder.getModule(),
        (void*)m_catchModuleBuilder.getModule(),
        (void*)m_captureModuleBuilder.getModule(),
        (soStopModule*)m_stopModuleBuilder.getModule(),
        (void*)m_turnModuleBuilder.getModule(),
        (void*)m_shakeModuleBuilder.getModule(),
        (soSoundModule*)m_soundModuleBuilder.getModule(),
        (soLinkModule*)m_linkModuleBuilder.getModule(),
        (soVisibilityModule*)m_visibilityModuleBuilder.getModule(),
        (soControllerModule*)m_controllerModuleBuilder.getModule(),
        (soCameraModule*)m_cameraModuleBuilder.getModule(),
        (soWorkManageModule*)m_workManageModuleBuilder.getModule(),
        (void*)g_soDebugModuleNull,
        (soAnimCmdModule*)m_animCmdBuilder.getModule(),
        (soStatusModule*)m_statusBuilder.getModule(),
#ifdef WN_BUILD_CONFIG_DECIDE_MODULES // opt-in (Pikmin): the build configuration names the article's own decide modules
        BC::getGeneralTermDecideModule(),
        BC::getSwitchDecideModule(),
#else
        (void*)lbl_27_bss_170, // HYPOTHESIS: the articles' null general term decide module
        (void*)lbl_27_bss_188, // HYPOTHESIS: the articles' null switch decide module
#endif
        (soKineticModule*)m_kineticBuilder.getModule(),
        (soEventManageModule*)unk194.getModule(),
        (void*)m_generateArticleBuilder.getModule(),
        (soEffectModule*)m_effectModuleBuilder.getModule(),
        (void*)m_comboModuleBuilder.getModule(),
        (soAreaModule*)m_areaBuilder.getModule(),
        (void*)g_soTerritoryModuleNull,
        (void*)g_soTargetSearchModuleNull,
        (void*)m_physicsModuleBuilder.getModule(),
        (void*)m_slopeModuleBuilder.getModule(),
        (soShadowModule*)m_shadowModuleBuilder.getModule(),
        (soItemManageModule*)m_itemManageModuleBuilder.getModule(),
        (soColorBlendModule*)m_colorBlendModuleBuilder.getModule(),
        (void*)m_jostleModuleBuilder.getModule(),
        (void*)m_abnormalModuleBuilder.getModule(),
        (soSlowModule*)m_slowModuleBuilder.getModule(),
        (void*)m_reflectModuleBuilder.getModule(),
        (void*)&m_heapModuleBuilder,
        (soParamCustomizeModule*)&m_paramCustomizeModuleBuilder,
        (void*)m_glowModuleBuilder.getModule()),
    m_heapModuleBuilder(bdRef.getInstanceHeap(), bdRef.getNWModelInstanceHeap(), bdRef.getNWMotionInstanceHeap(), bdRef.getHeapSlotNo()),
    m_paramCustomizeModuleBuilder(&m_moduleAccsr),
    m_resourceModuleBuilder(bdRef.getMdlResId(), bdRef.getAnmResId(), bdRef.getResGroupNo(), &m_moduleAccsr),
    m_modelModuleBuilder(&m_moduleAccsr, bdRef.getModelScale(), bdRef.getModelExtendNodeTable(), FT_NULL_OBSERVER_DESC),
    m_motionBuilder(&m_moduleAccsr, bdRef.getMotionData()),
    m_postureModuleBuilder(&m_moduleAccsr, FT_NULL_OBSERVER_DESC),
    m_groundModuleBuilder(&m_moduleAccsr, bdRef.getGroundConditionChecker()),
    m_situationModuleBuilder(ftGetManageId(&m_moduleAccsr), &m_moduleAccsr, FT_NULL_OBSERVER_DESC),
    m_teamBuilder(bdRef.getTeam(), &m_moduleAccsr),
    m_attackModuleBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory, FT_NULL_OBSERVER_DESC),
    m_hitModuleBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory, FT_NULL_OBSERVER_DESC),
    m_shieldModuleBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory),
    m_reflectorModuleBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory),
    m_absorberBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory),
    m_collisionCatchModuleBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory, FT_NULL_OBSERVER_DESC),
    m_searchBuilder(&m_moduleAccsr, wnOwnerTaskId(owner), owner->m_taskCategory),
    m_damageModuleBuilder(&m_moduleAccsr, FT_NULL_OBSERVER_DESC),
    m_catchModuleBuilder(&m_moduleAccsr),
    m_captureModuleBuilder(&m_moduleAccsr),
    m_stopModuleBuilder(&m_moduleAccsr),
    m_turnModuleBuilder(&m_moduleAccsr),
    m_shakeModuleBuilder(&m_moduleAccsr, bdRef.getShakeData()),
    m_soundModuleBuilder(&m_moduleAccsr, bdRef.getSoundIdExchanger(), FT_NULL_OBSERVER_DESC),
    m_linkModuleBuilder(&m_moduleAccsr),
    m_visibilityModuleBuilder(&m_moduleAccsr, bdRef.getVisibilityData()),
    m_controllerModuleBuilder(&m_moduleAccsr, ftGetManageId(&m_moduleAccsr)),
    m_cameraModuleBuilder(&m_moduleAccsr, (soSet<soCameraRange>*)bdRef.getCameraRangeSet(), (soSet<soCameraClipSphere>*)bdRef.getCameraClipSphereSet(), FT_NULL_OBSERVER_DESC),
    m_workManageModuleBuilder(&m_moduleAccsr, bdRef.getParamAccesser()),
    m_animCmdBuilder(ftGetManageId(&m_moduleAccsr)),
    m_statusBuilder(&m_moduleAccsr, bdRef.getStatusData(), bdRef.getPreCheckAnimCmdData()),
    m_kineticBuilder(&m_moduleAccsr),
    m_generalWorkBuilder(),
    m_generateArticleBuilder(&m_moduleAccsr),
    m_effectModuleBuilder(&m_moduleAccsr, bdRef.getEffectNodeData(), bdRef.getEffectEmitData(), bdRef.getEffectCommonData(), bdRef.getEffectScreenData(), FT_NULL_OBSERVER_DESC),
    m_comboModuleBuilder(&m_moduleAccsr),
    m_areaBuilder(&m_moduleAccsr, bdRef.getAreaCategory(), FT_NULL_OBSERVER_DESC),
    m_physicsModuleBuilder(&m_moduleAccsr, (bdRef.getTerritoryRect(), bdRef.getTerritoryParam(), bdRef.getTargetSearchParam(), bdRef.getIkData())),
    m_slopeModuleBuilder(&m_moduleAccsr, bdRef.getSlopeAngleLimit()),
    m_shadowModuleBuilder(&m_moduleAccsr),
    m_itemManageModuleBuilder(&m_moduleAccsr, bdRef.getItemNodeData()),
    m_colorBlendModuleBuilder(&m_moduleAccsr),
    m_jostleModuleBuilder(&m_moduleAccsr, bdRef.getJostleData()),
    m_abnormalModuleBuilder(&m_moduleAccsr),
    m_slowModuleBuilder(&m_moduleAccsr),
    m_reflectModuleBuilder(&m_moduleAccsr),
    m_glowModuleBuilder(&m_moduleAccsr) {
    // Register the common work bank only when the build config owns one.
    if (m_generalWorkBuilder.getModule()->isNull() == false)
        m_moduleAccsr.getWorkManageModule().setWork(1, m_generalWorkBuilder.getModule());
}

////////////////////////////////////////
// wnModuleAccesserBuilder<BC> / wnWeaponBuilder<BC>
////////////////////////////////////////

template <class BC>
class wnModuleAccesserBuilder : public soModuleAccesserBuilder<BC> {
    wnAnimCmdModuleSubBuilder<typename BC::AnimCmdModuleSubBuildConfig> m_animCmdSubBuilder;
#ifdef WN_EM_SIMPLE_UNIT
    // The enabled anim-cmd threads omit their command tables. This keeps the accesser the same size.
    u8 m_wnemAnimCmdPad[0x20];
#endif
public:
    wnModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd)
#ifdef WN_ACCESSER_CTOR_INLINE
        __attribute__((always_inline))
#endif
        :
        soModuleAccesserBuilder<BC>(owner, bd),
#ifdef WN_FOX_LAND_MASTER_UNIT
        m_animCmdSubBuilder(this->getModuleAccesser(), bd) { } // MATCH-ONLY: keeps the accesser's address in a register
#else
        m_animCmdSubBuilder(&this->m_moduleAccsr, bd) { }
#endif
#ifdef WN_MODULE_ACCESSER_BUILDER_DTOR_OUT_OF_LINE // BYTES: opt-in, the weapon builder destructor calls this one out of line
    ~wnModuleAccesserBuilder() __attribute__((never_inline)) { }
#else
    ~wnModuleAccesserBuilder() { }
#endif
};

#include <wn/wn_article_build_info.h>

// WN_DAMAGE_TRANSACTOR_NULL_ACCESSOR (opt-in, the articles that build a damage module): the null transactor the article
// damage modules share.
// BYTES: link order. Every such article unit emits the weak destructor of soDamageTransactorNull before the effector's
// two, although its damage builder sets the effector singleton up first, and the destructor record of this singleton
// is the first one in the unit's .bss, ahead of the null article mediator's below: the transactor holder is already
// used by an inline function at this point (MWCC emits weak functions and static records in the order their users
// were compiled).
// HYPOTHESIS: the original accessor's name is unknown.
#ifdef WN_DAMAGE_TRANSACTOR_NULL_ACCESSOR
inline soDamageTransactor* wnDamageTransactorNull() {
    return soSingletonHolder<soDamageTransactorNull>::getInstance();
}
#endif

// The descendants of an article are the articles its own article module generated (none for most articles).
inline void wnDeactivateArticleDescendants(ftNullGenerateArticleManageModuleBuilder&) {
    soSingletonHolder<soArticleMediatorNull>::getInstance()->deactivate();
}
template <class Builder>
inline void wnDeactivateArticleDescendants(Builder& builder) {
    builder.getMediator()->deactivate();
}

// The module set a weapon builder is made of: its own configuration, unless an article reuses the modules of another
// one under its own builder name (Wolf's illusion is built from Fox's wnModuleAccesserBuilder; see wn_wolf_illusion.h).
template <class BC>
struct wnWeaponBuilderModules {
    typedef BC Config;
};

template <class BC>
class wnWeaponBuilder : public Weapon {
protected:
    wnModuleAccesserBuilder<typename wnWeaponBuilderModules<BC>::Config> m_modules; // +0xCC
#ifdef WN_WEAPON_NO_COMMON_ENERGIES
    // HYPOTHESIS: the article keeps its only energy in its own kinetic mediator; the native module storage ends one word
    // later than the generic builder (padding of its last animation command unit), the word is kept here.
    u32 m_modulesPad;
#elif defined(WN_EM_SIMPLE_UNIT)
    // BYTES: the energies are constructed and then left alive. A raw buffer keeps their storage without a destructor call.
    u8 m_energyNormalBytes[sizeof(wnKineticEnergyNormal)];
    u8 m_energyRotBytes[sizeof(soKineticEnergyRotNormal)];
#else
    wnKineticEnergyNormal m_energyNormal;       // the main movement energy (index 0)
    soKineticEnergyRotNormal m_energyRotNormal; // the rotation energy (index 1)
#endif
public:
#ifdef WN_WEAPON_BUILDER_CTOR_EXTERN // the article unit defines the constructor (the fighter unit only calls it)
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd,
                    bool weaponFlag = true);
#elif defined(WN_EM_SIMPLE_UNIT)
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd)
        __attribute__((never_inline))
        :
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), true),
        m_modules(this, bd) {
        wnKineticEnergyNormal* energyNormal = new (m_energyNormalBytes) wnKineticEnergyNormal();
        soKineticEnergyRotNormal* energyRot = new (m_energyRotBytes) soKineticEnergyRotNormal();
        Weapon::initialize();
        m_moduleAccesser->getKineticModule().addEnergy(energyNormal, 0, soKineticEnergy::AttributeFlag(1), -1);
        m_moduleAccesser->getKineticModule().addEnergy(energyRot, 1, soKineticEnergy::AttributeFlag(1), -1);
    }
#elif defined(WN_WEAPON_BUILDER_CTOR_NO_FLAG) // the Ikarus builder: no weapon flag parameter, no common energies
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd) :
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), true),
        m_modules(this, bd) {
        Weapon::initialize();
    }
#else
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd,
                    bool weaponFlag = true) :
#ifdef WN_WEAPON_NO_COMMON_ENERGIES
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), weaponFlag),
        m_modules(this, bd) {
        Weapon::initialize();
    }
#else
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), weaponFlag),
        m_modules(this, bd), m_energyNormal(), m_energyRotNormal() {
        Weapon::initialize();
        m_moduleAccesser->getKineticModule().addEnergy(&m_energyNormal, 0, soKineticEnergy::AttributeFlag(1), -1);
        m_moduleAccesser->getKineticModule().addEnergy(&m_energyRotNormal, 1, soKineticEnergy::AttributeFlag(1), -1);
    }
#endif
#endif
#if defined(WN_MARIO_FIREBALL_UNIT) && !defined(WN_ARTICLE_BUILDER_DTOR_IN_CLASS)
#pragma push
#pragma inline_max_size(10000)
#pragma inline_max_total_size(20000)
#pragma inline_depth(8)
#endif
#ifdef WN_WEAPON_BUILDER_DTOR_EXTERN // opt-in: the article unit defines the destructor after the builder constructors
    virtual ~wnWeaponBuilder();
#else
    virtual ~wnWeaponBuilder() { }
#endif
#if defined(WN_MARIO_FIREBALL_UNIT) && !defined(WN_ARTICLE_BUILDER_DTOR_IN_CLASS)
#pragma pop
#endif
    virtual void deactivateDescendantForce() {
        wnDeactivateArticleDescendants(this->m_modules.m_generateArticleBuilder);
    }
};
