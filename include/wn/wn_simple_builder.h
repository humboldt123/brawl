#pragma once
#include <wn/weapon.h>
#include <ft/builder/ft_module_accesser_builder.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/slow/so_slow_module_simple.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>

// WN_SIMPLE_AFTER_ARTICLE_BUILDERS (opt-in, default off): the unit included wn/wn_module_accesser_builder.h first (a
// fighter that owns complete article types next to the simple article); the shared specializations come from there.

// Zero-capacity selections own no array; alignment before the next real member
// accounts for their four-byte occupied interval in the shared weapon builder.
template <class V, class T>
class soArraySelectHolder<0, V, soArrayNull<T> > {
    soSingletonHolder<soArrayNull<T> > m_holder;
public:
    soArraySelectHolder() { }
    soArraySelectHolder(s32, s32) { }
    explicit soArraySelectHolder(s32) { }
    soArray<T>* get() { return &getNullArray<T>(); }
    ~soArraySelectHolder() { }
};
template <class V, class T>
class soArraySelectHolder<0, V, soSingletonHolder<soArrayNull<T> > > {
    soSingletonHolder<soArrayNull<T> > m_holder;
public:
    soArraySelectHolder() { }
    soArraySelectHolder(s32, s32) { }
    explicit soArraySelectHolder(s32) { }
    soArray<T>* get() { return soSingletonHolder<soArrayNull<T> >::getInstance(); }
    ~soArraySelectHolder() { }
};

#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
template <> class soEventUnitWithWorkArea<soStatusEventObserver,16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*,16> m_observerList;
public:
    soEventUnitWithWorkArea(s16,s16);
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const;
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver,32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*,32> m_observerList;
public:
    soEventUnitWithWorkArea(s16,s16);
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const;
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver,2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*,2> m_observerList;
public:
    soEventUnitWithWorkArea(s16,s16);
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const;
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver,2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*,2> m_observerList;
public:
    soEventUnitWithWorkArea(s16,s16);
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const;
};
template <> class soEventUnitWithWorkArea<soModelEventObserver,5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*,5> m_observerList;
public:
    soEventUnitWithWorkArea(s16,s16);
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const;
};
#endif

typedef soInsideEventManageModuleBuildConfig<16,32,4,2,4,4,4,5,2,4,4,4,4,4,1,1,0,0,0,wnInsideEventManageModuleTypes> wnSimpleInsideEventManageModuleBuildConfig;

#ifdef WN_SIMPLE_UNIT
template <>
class soInsideEventManageModuleBuilder<wnSimpleInsideEventManageModuleBuildConfig, wnInsideEventManageModuleTypes> {
    typedef wnSimpleInsideEventManageModuleBuildConfig B;
    typedef wnInsideEventManageModuleTypes T;
    soInsideEventManageModuleBuilder_MEMBER_LIST
public:
    soInsideEventManageModuleBuilder() __attribute__((never_inline)) :
        m_entity(),
        m_module(this),
        m_status(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::StatusEvtId),
        m_animCmd(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::AnimCmdEvtId),
        m_damage(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::DamageEvtId),
        m_link(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::LinkEvtId),
        m_situation(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::SituationEvtId),
        m_collisionHit(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionHitEvtId),
        m_collisionAttack(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionAttackEvtId),
        m_model(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::ModelEvtId),
        m_article(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::ArticleEvtId),
        m_capture(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CaptureEvtId),
        m_collisionShield(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionShieldEvtId),
        m_collisionReflector(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionReflectorEvtId),
        m_collisionAbsorber(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionAbsorberEvtId),
        m_collisionSearch(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::CollisionSearchEvtId),
        m_itemManage(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::ItemManageEvtId),
        m_motion(m_module.getManageId(), wnSimpleInsideEventManageModuleBuildConfig::MotionEvtId),
        m_gimmick(-1, wnSimpleInsideEventManageModuleBuildConfig::GimmickEvtId),
        m_turn(-1, wnSimpleInsideEventManageModuleBuildConfig::TurnEvtId),
        m_collisionCatch(-1, wnSimpleInsideEventManageModuleBuildConfig::CollisionCatchEvtId) { }
    ~soInsideEventManageModuleBuilder() { }
    soEventManageModuleImpl* getModule() { return &m_module; }
};
#endif
static_assert(sizeof(soInsideEventManageModuleBuilder<wnSimpleInsideEventManageModuleBuildConfig,wnInsideEventManageModuleTypes>) == 0x804, "WN events");

#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
#ifndef WN_SIMPLE_UNIT
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp,5);
FT_DOL_ARRAY_VECTOR(soLinkConnection,5);
#endif
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soTransitionTerm>,4);
#ifndef WN_SIMPLE_UNIT
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soAnimCmdControlUnit>,6);
#else
// BYTES: the inline destructor lets MWCC emit the member-array cleanup in the manager destructor.
template <>
class soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 6>
    : public soArrayVectorAbstract<soInstanceUnitFullProperty<soAnimCmdControlUnit> > {
    s32 m_topIndex : sizeof(bit_width<6>) + 1;
    s32 m_lastIndex : sizeof(bit_width<6>) + 1;
    s32 m_size : sizeof(bit_width<6>) + 1;
    u32 m_isFull : 1;
    soInstanceUnitFullProperty<soAnimCmdControlUnit> m_elements[6];
public:
    soArrayVector(s32 size = 0) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) { }
    soArrayVector(s32 size, s32);
    soArrayVector(s32 size, const soInstanceUnitFullProperty<soAnimCmdControlUnit>& element, s32);
    virtual s32 size() const;
    virtual ~soArrayVector() { }
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atFastAbstractSub(s32 index) const;
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
};
#endif

// Six-unit weapon manager retains its trailing flag.
template <>
class soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 6> : public soInstanceManagerFullProperty<soAnimCmdControlUnit> {
    soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 6> m_arrayVector; // 0x10
    bool m_unk1;
public:
    // BYTES: this unit expands the six-unit manager and its inline vector constructor in the builder.
    soInstanceManagerFullPropertyVector(bool p1) : m_unk1(p1) { }
    virtual soAnimCmdControlUnit& at(s32 id);
    virtual soAnimCmdControlUnit& atIndex(s32 idx);
    virtual s32 getId(s32 idx);
    virtual u32 size() const;
    virtual bool isContain(s32 id) const;
    virtual void erase(s32 id);
    virtual void clear();
    virtual void set(const soAnimCmdControlUnit& elm, s32 id);
    virtual s32 add(soAnimCmdControlUnit& elm, s32 id, soAttributeFlag attr, s16 p4);
    virtual u32 capacity();
    virtual soAnimCmdControlUnit& atIndexFast(s32 idx);
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 idx);
    virtual s32 getIndex(s32 id) const;
    virtual void getAttributeArray(soAttributeFlag targetAttr, soArray<soAnimCmdControlUnit*>& arr);
    virtual soAttributeFlag getAttribute(s32 id) const;
    virtual void getPriorityArray(soArray<soAnimCmdControlUnit*>& arr);
    ~soInstanceManagerFullPropertyVector() { }
};
#endif

// Native motion construction registers one group of four transition terms.
typedef soTransitionModuleBuildConfig<soTypeList<soIntToType<4>,soTypeListNullType> > wnSimpleMotionTransitionBuildConfig;
// HYPOTHESIS: source name of this build-config adapter; the selected components
// and all occupied offsets are independently verified.
struct wnSimpleMotionBuildConfig {
    typedef soMotionModuleImpl ModuleType;
    typedef wnSimpleMotionTransitionBuildConfig TransitionBuildConfig;
    enum { MotionDataNum=1,PartialAnimNum=0,OtherAnimNum=1 };
};
#ifdef WN_SIMPLE_UNIT
#include <so/so_singleton_concrete.h>
extern char g_soMotionAnimObjCacheModuleNull[];
// BYTES: this unit expands the DOL array and motion-table constructors inside its motion builder.
inline soArrayVector<soTransitionTermGroup, 1>::soArrayVector(s32 size) :
    m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) { }
inline soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, 4>::soArrayVector(s32 size) :
    m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) { }
inline soArrayVector<soOtherAnim, 1>::soArrayVector(s32 size, s32) :
    m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayContractibleTable<soMotionDataConst>::soArrayContractibleTable(soMotionDataConst* elements, s32 size) :
    m_elements(elements), m_size(size) {
    if (!elements) {
        m_size = 0;
    }
}
#endif
template <>
class soMotionModuleBuilder<wnSimpleMotionBuildConfig> {
public:
    soTransitionModuleBuilder<wnSimpleMotionTransitionBuildConfig> m_transition;
    soArraySelectHolder<0,soArrayVector<soPartialAnim,0>,soSingletonHolder<soArrayNull<soPartialAnim> > > m_partial;
    soArraySelectHolder<1,soArrayVector<soOtherAnim,1>,soSingletonHolder<soArrayNull<soOtherAnim> > > m_other;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soArraySelectHolder<0,soArrayVector<u32,0>,soSingletonHolder<soArrayNull<u32> > > m_u32s;
    soArrayContractibleTable<const soMotionData> m_motionData;
    // Disabled motion cache: no per-animation objects are owned.
    struct EmptyCache { } m_cache;
    soMotionModuleImpl m_module;
#ifdef WN_SIMPLE_UNIT // BYTES: the article constructor calls it out of line
    soMotionModuleBuilder(soModuleAccesser*, void*) __attribute__((never_inline));
#else
    soMotionModuleBuilder(soModuleAccesser*, void*);
#endif
    ~soMotionModuleBuilder() { }
};
#ifdef WN_SIMPLE_UNIT
soMotionModuleBuilder<wnSimpleMotionBuildConfig>::soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) :
    m_transition(), m_other(1, 0), m_motionData((const soMotionData*)motionData, 1),
    m_module(acc, &m_motionData, m_transition.getModule(), m_partial.get(), m_other.get(),
             (soArray<soTransitionTermPack>*)&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance, m_u32s.get(),
             static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), false,
             (soMotionAnimObjCacheModule*)g_soMotionAnimObjCacheModuleNull) {
    acc->getModelModule().isNull();
}
#endif
static_assert(sizeof(soMotionModuleBuilder<wnSimpleMotionBuildConfig>) == 0x248, "WN motion extent");
static_assert(sizeof(soModelModuleBuilder<soModelModuleBuildConfig<5,0,soModelModuleImpl> >) == 0x1E0, "WN model extent");

// Empty interpolation storage selects the shared null array.
#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
template <>
class soPostureModuleBuilder<soPostureModuleBuildConfig<0,soPostureModuleSimple> > :
    public soArraySelectHolder<0,soArrayVector<soInterpolation<Vec3f>,0>,soArrayNull<soInterpolation<Vec3f> > > {
public:
    soPostureModuleSimple m_module;
#ifdef WN_SIMPLE_UNIT // BYTES: as the motion builder
    soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*) __attribute__((never_inline));
#else
    soPostureModuleBuilder(soModuleAccesser*,soEventObserverRegistrationDesc*);
#endif
    ~soPostureModuleBuilder() { }
};
#endif
static_assert(sizeof(soPostureModuleBuilder<soPostureModuleBuildConfig<0,soPostureModuleSimple> >) == 0x48, "WN posture extent");

typedef soTeamModuleBuildConfig<soTeamImpl,soTeamModuleImpl> wnSimpleTeamBuildConfig;
#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
template <>
class soTeamModuleBuilder<wnSimpleTeamBuildConfig> {
public:
    soTeamImpl m_primary;
    soTeamImpl m_secondary;
    soTeamModuleImpl m_module;
#ifdef WN_SIMPLE_UNIT // BYTES: as the motion builder
    soTeamModuleBuilder(s32, soModuleAccesser*) __attribute__((never_inline));
#else
    soTeamModuleBuilder(s32,soModuleAccesser*);
#endif
    ~soTeamModuleBuilder() { }
};
#endif
static_assert(sizeof(soTeamModuleBuilder<wnSimpleTeamBuildConfig>) == 0x64, "WN team extent");

// HYPOTHESIS: source spelling of these disabled module selections.
// Separate empty members account for the native byte slots, not padding arrays.
struct wnDisabledModuleBuilder { };
#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
// Storage and base identity verified through construction, teardown and RTTI.
// Remaining shake virtual methods are not yet declared here; this view is used
// only as owned storage with an imported destructor.
class soShakeModule {
public:
    virtual ~soShakeModule() { }
};
class soShakeModuleSimple : public soShakeModule {
    soModuleAccesser* m_accesser;
public:
    soShakeModuleSimple(soModuleAccesser*, soArray<soShakeTerm>*, void*);
    virtual ~soShakeModuleSimple();
};
template <> class soShakeModuleBuilder<soShakeModuleBuildConfig<0,soShakeModuleSimple> > : public soArraySelectHolder<0,soArrayVector<soShakeTerm,0>,soArrayNull<soShakeTerm> > {
public: soShakeModuleSimple m_module;
#ifdef WN_SIMPLE_UNIT
    soShakeModuleBuilder(soModuleAccesser*, void*) __attribute__((never_inline));
#else
    soShakeModuleBuilder(soModuleAccesser*, void*);
#endif
};
#endif
static_assert(sizeof(soShakeModuleBuilder<soShakeModuleBuildConfig<0,soShakeModuleSimple> >)==0xC,"WN shake extent");
// HYPOTHESIS: visibility config's node-selection parameter is still unresolved.
struct wnSimpleVisibilityBuilder {
    soVisibilityModuleSimple m_module;
#ifdef WN_SIMPLE_UNIT
    wnSimpleVisibilityBuilder(soModuleAccesser* acc, soVisibilityData* data) : m_module(acc, data, 1) { }
#endif
};
static_assert(sizeof(wnSimpleVisibilityBuilder)==0x14,"WN visibility extent");
#ifndef WN_SIMPLE_AFTER_ARTICLE_BUILDERS
template <> class soSlowModuleBuilder<soSlowModuleBuildConfig<soSlowModuleSimple> > {
public:
    soSlowModuleSimple m_module;
#ifdef WN_SIMPLE_UNIT
    soSlowModuleBuilder(soModuleAccesser* acc) : m_module(acc) { }
    ~soSlowModuleBuilder() __attribute__((never_inline)) { }
#endif
};
#endif
static_assert(sizeof(soSlowModuleBuilder<soSlowModuleBuildConfig<soSlowModuleSimple> >)==0x18,"WN slow extent");
// HYPOTHESIS: use a named prototype until the full effect config schema is recovered.
struct wnSimpleEffectBuilder {
    soAnimCmdFirstMember<soArrayVector<soEffectContinual,1> > m_continual;
    soArraySelectHolder<1,soArrayVector<soEffectTime,1>,soArrayNull<soEffectTime> > m_times;
    soArraySelectHolder<0,soArrayVector<efScreenHandle,0>,soArrayNull<efScreenHandle> > m_screens;
    soArrayVector<u32,1> m_u32s;
    soEffectModuleImpl m_module;
};
static_assert(sizeof(wnSimpleEffectBuilder)==0x19C,"WN effect extent");
#ifdef WN_SIMPLE_UNIT
// Map name is soEffectModuleBuilder<soEffectModuleBuildConfig<1, 1, 1, 0, -1, soEffectModuleImpl>>.
// The fighter header owns the one-argument soEffectModuleBuildConfig, so the article spelling is separate.
template <s32 Continual, s32 Screen, s32 Time, s32 U32, s32 Num, typename T>
class wnEffectModuleBuildConfig {
public:
    typedef T ModuleType;
};
// BYTES: this unit expands the DOL vector constructors inside its simple effect builder constructor.
inline soArrayVector<soEffectContinual, 1>::soArrayVector(s32 size)
    : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayVector<soEffectTime, 1>::soArrayVector(s32 size)
    : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayVector<soEffectTime, 1>::soArrayVector(s32 size, s32)
    : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayVector<u32, 1>::soArrayVector(s32 size, const u32& element, s32) {
    m_topIndex = 0;
    m_lastIndex = 0;
    m_size = 0;
    m_isFull = false;
    size = soArrayVectorCalculator::resize(*this, size, this->isEmpty(), this->isFull(), this->capacity(),
                                            this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 1, 0, -1, T> > {
public:
    soAnimCmdFirstMember<soArrayVector<soEffectContinual, 1> > m_continual;
    soArraySelectHolder<1, soArrayVector<soEffectTime, 1>, soArrayNull<soEffectTime> > m_times;
    soArraySelectHolder<0, soArrayVector<efScreenHandle, 0>, soArrayNull<efScreenHandle> > m_screens;
    soArrayVector<u32, 1> m_u32s;
    T m_module;
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) __attribute__((never_inline)) :
        m_continual(1), m_times(1, 0), m_u32s(1, 0, 0),
        m_module(acc, (soArray<soEffectContinual>*)&m_continual.m_member, nodeData, &m_u32s, m_times.get(), emitData,
                 regDesc, commonData, -1, screenData, m_screens.get()) { }
    T* getModule() { return &m_module; }
};
static_assert(sizeof(soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 1, 0, -1, soEffectModuleImpl> >) == 0x19C, "WN effect extent");
#endif
static_assert(sizeof(soGeneralWorkBuilder<soGeneralWorkBuildConfig<7,6,1> >)==0x5C,"WN work extent");
// HYPOTHESIS: the four thread-selection configs are still unnamed.
// Native construction enables only thread2, with command table capacity2.
struct wnSimpleAnimCmdSubBuilder {
    wnDisabledModuleBuilder m_unit0,m_unit1;
    soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<2,2,2,0,0,1,0,8> > m_unit2;
    wnDisabledModuleBuilder m_unit3;
#ifdef WN_SIMPLE_UNIT
    wnSimpleAnimCmdSubBuilder(soModuleAccesser* acc, void* data0, void* data1, void* data2) :
        m_unit2(acc, data0, data1, data2) { }
#endif
    ~wnSimpleAnimCmdSubBuilder() { }
};
static_assert(sizeof(wnSimpleAnimCmdSubBuilder)==0x134,"WN ACMD subbuilder extent");
class wnSimpleModuleAccesserBuildConfig { };
// A unit can spell the color blend config another way (Snake's map names it <-1, 0>).
#ifndef WN_SIMPLE_VISIBILITY_BUILDER // a unit can use the article visibility builder type (Snake, by the map)
#define WN_SIMPLE_VISIBILITY_BUILDER wnSimpleVisibilityBuilder
#endif
#ifndef WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG
#define WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG soColorBlendModuleBuildConfig<1,1,soColorBlendModuleImpl>
#endif
#ifdef WN_SIMPLE_UNIT
#include <wn/wn_module_accesser_build_data.h>
extern char g_soGroundModuleNull[];
extern char g_soSituationModuleNull[];
extern char g_soCollisionAttackModuleNull[];
extern char g_soCollisionHitModuleNull[];
extern char g_soCollisionCatchModuleNull[];
extern char g_soDamageModuleNull[];
extern char g_soCatchModuleNull[];
extern char g_soCaptureModuleNull[];
extern char g_soStopModuleNull[];
extern char g_soTurnModuleNull[];
extern char g_soSoundModuleNull[];
extern char g_soControllerModuleNull[];
extern char g_soCameraModuleNull[];
extern char g_soStatusModuleNull[];
extern char g_soKineticModuleNull[];
extern char g_soComboModuleNull[];
extern char g_soAreaModuleNull[];
extern char g_soSlopeModuleNull[];
extern char g_soJostleModuleNull[];
extern char g_soAbnormalModuleNull[];
extern char g_soGlowModuleNull[];
extern char g_soMotionAnimObjCacheModuleNull[];
extern char g_soItemManageModuleNull[];
#endif
template <> class soModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig> {
public:
    soInsideEventManageModuleBuilder<wnSimpleInsideEventManageModuleBuildConfig,wnInsideEventManageModuleTypes> m_event;
    soModuleAccesser m_accesser;
    soHeapModuleBuilder<soHeapModuleBuildConfig<soHeapModuleImpl> > m_heap;
    soParamCustomizeModuleBuilder<soParamCustomizeModuleBuildConfig<soParamCustomizeModuleImpl> > m_param;
    soResourceModuleBuilder<soResourceModuleBuildConfig<0,soResourceIdAccesserImpl,soResourceModuleImpl> > m_resource;
    soModelModuleBuilder<soModelModuleBuildConfig<5,0,soModelModuleImpl> > m_model;
    soMotionModuleBuilder<wnSimpleMotionBuildConfig> m_motion;
    soPostureModuleBuilder<soPostureModuleBuildConfig<0,soPostureModuleSimple> > m_posture;
    wnDisabledModuleBuilder m_ground, m_situation;
    soTeamModuleBuilder<wnSimpleTeamBuildConfig> m_team;
    wnDisabledModuleBuilder m_attack,m_hit,m_shield,m_reflector,m_catchCollision,m_search,m_damage,m_catch,m_capture,m_stop,m_turn;
    soShakeModuleBuilder<soShakeModuleBuildConfig<0,soShakeModuleSimple> > m_shake;
    wnDisabledModuleBuilder m_sound;
    soLinkModuleBuilder<soLinkModuleBuildConfigCap<5,soLinkModuleImpl> > m_link;
    // HYPOTHESIS: disabled selection type; extent and ownership are verified.
    wnDisabledModuleBuilder m_visibilitySelection;
    WN_SIMPLE_VISIBILITY_BUILDER m_visibility;
    wnDisabledModuleBuilder m_controller,m_camera;
    soWorkManageModuleBuilder<soWorkManageModuleBuildConfig<soWorkManageModuleImpl> > m_workManage;
    soAnimCmdModuleBuilder<soAnimCmdModuleBuildConfig<6,soAnimCmdModuleImpl> > m_animCmd;
    wnDisabledModuleBuilder m_status,m_kinetic;
    soGeneralWorkBuilder<soGeneralWorkBuildConfig<7,6,1> > m_generalWork;
    wnDisabledModuleBuilder m_article;
#ifdef WN_SIMPLE_UNIT
    soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 1, 0, -1, soEffectModuleImpl> > m_effect;
#else
    wnSimpleEffectBuilder m_effect;
#endif
    wnDisabledModuleBuilder m_combo,m_area;
    soPhysicsModuleBuilder<soPhysicsModuleBuildConfigCap<0,soPhysicsModuleImpl> > m_physics;
    wnDisabledModuleBuilder m_slope;
    soShadowModuleBuilder<soShadowModuleBuildConfig<soShadowModuleImpl> > m_shadow;
    wnDisabledModuleBuilder m_item;
    soColorBlendModuleBuilder<WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG> m_color;
    wnDisabledModuleBuilder m_jostle,m_abnormal;
    soSlowModuleBuilder<soSlowModuleBuildConfig<soSlowModuleSimple> > m_slow;
    wnDisabledModuleBuilder m_glow;
#ifdef WN_SIMPLE_UNIT
    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd) :
        m_event(),
        m_accesser(
            owner,
            soResourceModuleBuilder<soResourceModuleBuildConfig<0, soResourceIdAccesserImpl, soResourceModuleImpl> >::getModule(&m_resource),
            soModelModuleBuilder<soModelModuleBuildConfig<5, 0, soModelModuleImpl> >::getModule(&m_model),
            (soMotionModule*)&m_motion.m_module,
            (soPostureModule*)&m_posture.m_module,
            (soGroundModule*)g_soGroundModuleNull,
            (soSituationModule*)g_soSituationModuleNull,
            (soTeamModule*)&m_team.m_module,
            (soCollisionAttackModule*)g_soCollisionAttackModuleNull,
            (soCollisionHitModule*)g_soCollisionHitModuleNull,
            (soCollisionShieldModule*)g_soCollisionCatchModuleNull,
            (soCollisionShieldModule*)g_soCollisionShieldModuleNull,
            (soCollisionShieldModule*)g_soCollisionShieldModuleNull,
            (void*)g_soDamageModuleNull,
            (soCollisionSearchModule*)g_soCollisionSearchModuleNull,
            (soDamageModule*)g_soCatchModuleNull,
            (void*)g_soCaptureModuleNull,
            (void*)g_soStopModuleNull,
            (soStopModule*)g_soTurnModuleNull,
            (void*)g_soSoundModuleNull,
            (void*)&m_shake.m_module,
            (soSoundModule*)g_soControllerModuleNull,
            m_link.getModule(),
            (soVisibilityModule*)&m_visibility.m_module,
            (soControllerModule*)g_soCameraModuleNull,
            (soCameraModule*)g_soStatusModuleNull,
            m_workManage.getModule(),
            (void*)g_soDebugModuleNull,
            m_animCmd.getModule(),
            (soStatusModule*)g_soStatusModuleNull,
            (void*)g_ftGeneralTermDecideModuleImpl,
            (void*)g_ftSwitchDecideModuleImpl,
            (soKineticModule*)g_soKineticModuleNull,
            m_event.getModule(),
            (void*)g_soGenerateArticleManageModuleNull,
            m_effect.getModule(),
            (void*)g_soComboModuleNull,
            (soAreaModule*)g_soAreaModuleNull,
            (void*)g_soTerritoryModuleNull,
            (void*)g_soTargetSearchModuleNull,
            m_physics.getModule(),
            (void*)g_soSlopeModuleNull,
            m_shadow.getModule(),
            (soItemManageModule*)g_soItemManageModuleNull,
            m_color.getModule(),
            (void*)g_soJostleModuleNull,
            (void*)g_soAbnormalModuleNull,
            (soSlowModule*)&m_slow.m_module,
            (void*)g_soReflectModuleNull,
            (void*)&m_heap,
            (soParamCustomizeModule*)&m_param,
            (void*)g_soGlowModuleNull),
        m_heap(bd.getInstanceHeap(), bd.getNWModelInstanceHeap(), bd.getNWMotionInstanceHeap(), bd.getHeapSlotNo()),
        m_param(&m_accesser),
        m_resource(bd.getMdlResId(), bd.getAnmResId(), bd.getResGroupNo(), &m_accesser),
        m_model(&m_accesser, bd.getModelScale(), bd.getModelExtendNodeTable(), FT_NULL_OBSERVER_DESC),
        m_motion(&m_accesser, bd.getMotionData()),
        m_posture(&m_accesser, FT_NULL_OBSERVER_DESC),
        m_team(bd.getTeam(), &m_accesser),
        m_shake(&m_accesser, bd.getShakeData()),
        m_link(&m_accesser),
        m_visibility(&m_accesser, bd.getVisibilityData()),
        m_workManage(&m_accesser, bd.getParamAccesser()),
        m_animCmd(ftGetManageId(&m_accesser)),
        m_generalWork(),
        m_effect(&m_accesser, bd.getEffectNodeData(), bd.getEffectEmitData(), bd.getEffectCommonData(), bd.getEffectScreenData(), FT_NULL_OBSERVER_DESC),
        m_physics(&m_accesser, bd.getIkData()),
        m_shadow(&m_accesser),
        m_color(&m_accesser),
        m_slow(&m_accesser) { }
#endif
    ~soModuleAccesserBuilder() { }
};
template <class BC> class wnModuleAccesserBuilder;
template <> class wnModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig> : public soModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig> {
public:
    wnSimpleAnimCmdSubBuilder m_animCmdSub;
#ifdef WN_SIMPLE_UNIT
    wnModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd) :
        soModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig>(owner, bd),
        m_animCmdSub(&m_accesser, bd.getAnimCmdData(2, 2), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 0)) { }
#endif
    ~wnModuleAccesserBuilder() { }
};
template <class BC> class wnWeaponBuilder;
template <> class wnWeaponBuilder<wnSimpleModuleAccesserBuildConfig> : public Weapon {
public:
    wnModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig> m_modules;
    // HYPOTHESIS: flag meanings unresolved. Native constructor writes +169A.
    u16 unk1698;
    bool unk169A;
    u8 unk169B;
#ifdef WN_SIMPLE_UNIT
    wnWeaponBuilder(const char* name, s32 subKind, const void* data, s32 articleId, const void* kindInfo,
                    int unkA4Bits, const wnModuleAccesserBuildData& bd, bool flag) :
        Weapon(name, subKind, data, articleId, kindInfo, &m_modules.m_accesser, unkA4Bits),
        m_modules(this, bd),
        unk1698(0), unk169A(flag), unk169B(0) { }
#endif
    virtual ~wnWeaponBuilder() { }
    // HYPOTHESIS: no own article generator; the descendants resolve to the shared null mediator.
    virtual void deactivateDescendantForce() {
        soSingletonHolder<soArticleMediatorNull>::getInstance()->deactivate();
    }
};
static_assert(sizeof(wnWeaponBuilder<wnSimpleModuleAccesserBuildConfig>)==0x169C,"WN weapon builder extent");

static_assert(sizeof(soModuleAccesserBuilder<wnSimpleModuleAccesserBuildConfig>)==0x1498,"Simple weapon module storage");


