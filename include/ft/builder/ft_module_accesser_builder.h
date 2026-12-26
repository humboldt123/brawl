#pragma once

// soModuleAccesserBuilder<BC> / ftModuleAccesserBuilder<BC>: the storage and construction order of every
// module of a fighter. Offsets in the comments are relative to the start of the builder (+0x194 in Fighter).
// A BuildConfig class (see ftCommonBuildConfig) selects the module implementations and capacities.

#ifndef WN_ACCESSER_BUILDER_CTOR_ATTR
#define WN_ACCESSER_BUILDER_CTOR_ATTR
#endif
#include <ft/builder/ft_module_builders.h>
#include <ft/builder/ft_builder_motion.h>
#include <ft/builder/ft_builder_general_work.h>
#include <ft/builder/ft_builder_status.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/builder/ft_builder_misc.h>
#include <so/so_module_accesser_builder.h>
#include <so/so_inside_event_manage_module_builder.h>
#include <so/article/so_article_mediator_null.h>
#include <ft/ft_param_customize_module_impl.h>
#include <ft/ft_resource_id_accesser_impl.h>

// HYPOTHESIS: the module builders of the fighter RELs receive the second null registration descriptor (sora_melee
// .bss+0xA48, named g_soEventObserverRegistrationDescNull after its first user, the team builder) instead of g_soGroundTracerNull.
#define FT_NULL_OBSERVER_DESC reinterpret_cast<soEventObserverRegistrationDesc*>(&g_soEventObserverRegistrationDescNull)

// MATCH-ONLY: routing a build data query through an inline function keeps its result in a plain temporary until the
// builder constructor arguments are set up: the area category is narrowed to u8 only there, and the heap queries
// get the original saved registers.
template <typename T> static inline T ftPassT(T v) { return v; }

// Size checks of the pieces. Fails to compile if a member layout is wrong.
#define FT_ASSERT_SIZE(T, N) typedef char ft_assert_size_##__LINE__[(sizeof(T) == (N)) ? 1 : -1]

// Storage for a part that has not been reconstructed yet (keeps the layout of the rest right).
template <u32 N>
struct ftUnknownBuilderPart {
    u8 m_data[N];
};

extern char g_soGenerateArticleManageModuleNull[];
extern char g_soCollisionSearchModuleNull[];
extern char g_soReflectModuleNull[];

class wnModuleAccesserBuildData;

// soReflectModuleBuilder: fighters have none (an empty slot after the slow module builder whose module is the null reflect
// module); articles select soReflectModuleBuildConfig<Kind, soReflectModuleImpl> (wn/wn_module_accesser_builder.h).
// HYPOTHESIS: source name of the null config.
struct soReflectModuleBuildConfigNull { };
template <typename BC>
class soReflectModuleBuilder;
template <>
class soReflectModuleBuilder<soReflectModuleBuildConfigNull> {
public:
    soReflectModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soReflectModuleNull; }
};

// soGenerateArticleManageModuleBuilder of a fighter without articles: an empty class. As a member it still takes
// 4 bytes (empty class padded to the alignment of the next member), which is what the original layout has.
// Fighters with articles select their own (large) builder through BuildConfig::GenerateArticleManageModuleBuilder.
class ftNullGenerateArticleManageModuleBuilder {
public:
    ftNullGenerateArticleManageModuleBuilder(soModuleAccesser*) { }
    void* getModule() { return g_soGenerateArticleManageModuleNull; }
};

// soCollisionSearchModuleBuilder of a fighter without a search module: an empty class, 4 bytes as a member (like the
// article builder above). Fighters with a search module select soCollisionSearchModuleBuilder<...> through
// BuildConfig::CollisionSearchModuleBuilder.
class ftNullCollisionSearchModuleBuilder {
public:
    ftNullCollisionSearchModuleBuilder(soModuleAccesser*, int, gfTask::Category) { }
    void* getModule() { return g_soCollisionSearchModuleNull; }
};

// soGenerateArticleManageModuleBuilder<...> of a fighter with articles (weapons): not reconstructed yet. The storage has the
// right size, the module (the last 0x3C bytes) is what the module accesser points at. The constructor and destructor are
// out of line in the fighter REL (declared only; Id keeps the symbols of the fighters apart).
template <u32 Size, s32 Id>
class ftOpaqueGenerateArticleManageModuleBuilder {
    u8 m_data[Size - 0x3C];
    u8 m_module[0x3C];
public:
    ftOpaqueGenerateArticleManageModuleBuilder(soModuleAccesser* acc);
    ~ftOpaqueGenerateArticleManageModuleBuilder();
    void* getModule() { return m_module; }
    // HYPOTHESIS: soSelectInstanceHolder<0, soArticleMediatorNull> - a weapon's article mediator holds no state, so
    // this builder stores none (the mediator takes no room in these sizes) and hands out the shared null mediator.
    // Evidence: the thunder jolt article's deactivateDescendantForce ignores the builder pointer and calls
    // deactivate() on the guarded singleton object's vtable slot 0x20 (sora_melee 0x326410).
    soArticleMediator* getMediator() { return soSingletonHolder<soArticleMediatorNull>::getInstance(); }
};

////////////////////////////////////////
// default build configuration shared by all fighters (override per character if it differs)
////////////////////////////////////////

class ftCommonBuildConfig {
public:
    typedef ftInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soReflectModuleBuildConfigNull ReflectModuleBuildConfig;
    typedef soGroundModuleBuildConfig<1, soGroundModuleImpl> GroundModuleBuildConfig;
    typedef soPostureModuleBuildConfig<1, soPostureModuleImpl> PostureModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 5, 2, soCollisionAttackModuleImpl, 5, true, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfig<soCollision::Category_Fighter, 20, 1, soCollisionHitModuleImpl, 0x3ff, true>
        CollisionHitModuleBuildConfig;
    typedef soCollisionShieldModuleBuildConfig<2, 2, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl>
        CollisionShieldModuleBuildConfig;
    typedef soCollisionReflectorModuleBuildConfig<3, 20, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl>
        CollisionReflectorModuleBuildConfig;
    typedef soCollisionCatchModuleBuildConfig<soCollisionCatchModuleImpl> CollisionCatchModuleBuildConfig;
    typedef soMotionModuleBuildConfig<501, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > MotionModuleBuildConfig;
    typedef soTeamModuleBuildConfig<ftTeam, soTeamModuleImpl> TeamModuleBuildConfig;
    typedef soAnimCmdModuleBuildConfig<11, soAnimCmdModuleImpl> AnimCmdModuleBuildConfig;
    typedef soStatusModuleBuildConfig<289, soGeneralWorkBuildConfig<26, 14, 7>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > StatusModuleBuildConfig;
    typedef soKineticModuleBuildConfig<soKineticModuleGenericImpl> KineticModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<77, 32, 3> GeneralWorkBuildConfig;
    typedef soComboModuleBuildConfig<ftComboModuleImpl> ComboModuleBuildConfig;
#ifdef FT_POKETRAINER_AREA_CONFIG
    typedef soAreaModuleBuildConfig<1, 4, soAreaEnviromentElementCheckerImpl, soAreaModuleImpl> AreaModuleBuildConfig;
#else
    typedef soAreaModuleBuildConfig<ftAreaModuleImpl> AreaModuleBuildConfig;
#endif
    typedef soColorBlendModuleBuildConfig<10, 1, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef soJostleModuleBuildConfig<0, 8, soJostleModuleImpl> JostleModuleBuildConfig;
    typedef soAbnormalModuleBuildConfig<ftAbnormalModuleImpl> AbnormalModuleBuildConfig;
    typedef soSlowModuleBuildConfig<soSlowModuleImpl> SlowModuleBuildConfig;
    typedef soGlowModuleBuildConfig<ftGlowModuleImpl> GlowModuleBuildConfig;
    typedef soSituationModuleBuildConfig<soSituationModuleImpl> SituationModuleBuildConfig;
    typedef soCatchModuleBuildConfig<1, soCatchModuleImpl> CatchModuleBuildConfig;
    typedef soCaptureModuleBuildConfig<soCaptureModuleImpl> CaptureModuleBuildConfig;
    typedef soStopModuleBuildConfig<ftStopModuleImpl> StopModuleBuildConfig;
    typedef soTurnModuleBuildConfig<soTurnModuleImpl> TurnModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 2> VisibilityModuleBuildConfig;
    typedef soWorkManageModuleBuildConfig<soWorkManageModuleImpl> WorkManageModuleBuildConfig;
    typedef soSlopeModuleBuildConfig<0, 1, soSlopeModuleImpl> SlopeModuleBuildConfig;
    typedef soShadowModuleBuildConfig<soShadowModuleImpl> ShadowModuleBuildConfig;
    typedef soDamageModuleBuildConfig<soDamageModuleActor> DamageModuleBuildConfig;
    typedef soShakeModuleBuildConfig<4, soShakeModuleImpl> ShakeModuleBuildConfig;
    typedef soSoundModuleBuildConfig<soSoundModuleImpl> SoundModuleBuildConfig;
    typedef soLinkModuleBuildConfig<soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soControllerModuleBuildConfig<ftControllerModuleImpl> ControllerModuleBuildConfig;
    typedef soCameraModuleBuildConfig<soCameraModuleImpl> CameraModuleBuildConfig;
    typedef soEffectModuleBuildConfig<soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soPhysicsModuleBuildConfig<soPhysicsModuleImpl> PhysicsModuleBuildConfig;
    typedef soItemManageModuleBuildConfig<soItemManageModuleImpl> ItemManageModuleBuildConfig;
    typedef ftNullGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef ftNullCollisionSearchModuleBuilder CollisionSearchModuleBuilder;
};

extern char g_soCollisionShieldModuleNull[];
extern char g_soDebugModuleNull[];
extern char g_ftGeneralTermDecideModuleImpl[];
extern char g_ftSwitchDecideModuleImpl[];
extern char g_soGenerateArticleManageModuleNull[];
extern char g_soTerritoryModuleNull[];
extern char g_soTargetSearchModuleNull[];
extern char g_soReflectModuleNull[];

template <class BC>
class soModuleAccesserBuilder : public utUnCopyable {
public:
    soInsideEventManageModuleBuilder<typename BC::InsideEventManageModuleBuildConfig, typename BC::InsideEventManageModuleTypes> unk194; // +0x0
    soModuleAccesser m_moduleAccsr;                                                                        // +0x9D0
    soHeapModuleBuilder<typename BC::HeapModuleBuildConfig> m_heapModuleBuilder;                           // +0xAB0
    soParamCustomizeModuleBuilder<typename BC::ParamCustomizeModuleBuildConfig> m_paramCustomizeModuleBuilder; // +0xAC8
    soResourceModuleBuilder<typename BC::ResourceModuleBuildConfig> m_resourceModuleBuilder;               // +0x115C
    soModelModuleBuilder<typename BC::ModelModuleBuildConfig> m_modelModuleBuilder;                        // +0x1180
    soMotionModuleBuilder<typename BC::MotionModuleBuildConfig> m_motionBuilder;                                                           // +0x1440
    soPostureModuleBuilder<typename BC::PostureModuleBuildConfig> m_postureModuleBuilder;                  // +0x17D4
    soGroundModuleBuilder<typename BC::GroundModuleBuildConfig> m_groundModuleBuilder;                     // +0x1888
    soSituationModuleBuilder<typename BC::SituationModuleBuildConfig> m_situationModuleBuilder;                                                               // +0x1930
    soTeamModuleBuilder<typename BC::TeamModuleBuildConfig> m_teamBuilder;                                                              // +0x196C
    soCollisionAttackModuleBuilder<typename BC::CollisionAttackModuleBuildConfig> m_attackModuleBuilder;   // +0x19E0
    soCollisionHitModuleBuilder<typename BC::CollisionHitModuleBuildConfig> m_hitModuleBuilder;            // +0x209C
    soCollisionShieldModuleBuilder<typename BC::CollisionShieldModuleBuildConfig> m_shieldModuleBuilder;   // +0x29F8
    typename ftReflectorParts<typename BC::CollisionReflectorModuleBuildConfig>::Reflector m_reflectorModuleBuilder; // +0x2DA0
    typename ftReflectorParts<typename BC::CollisionReflectorModuleBuildConfig>::Absorber m_absorberBuilder; // empty (4 bytes) unless the fighter has an absorber
    soCollisionCatchModuleBuilder<typename BC::CollisionCatchModuleBuildConfig> m_collisionCatchModuleBuilder; // +0x380C
    typename BC::CollisionSearchModuleBuilder m_searchBuilder; // after m_collisionCatchModuleBuilder (before m_damageModuleBuilder)
    soDamageModuleBuilder<typename BC::DamageModuleBuildConfig> m_damageModuleBuilder;                     // +0x3A70
    soCatchModuleBuilder<typename BC::CatchModuleBuildConfig> m_catchModuleBuilder;                                                                       // +0x3C20
    soCaptureModuleBuilder<typename BC::CaptureModuleBuildConfig> m_captureModuleBuilder;                                                                   // +0x3C84
    soStopModuleBuilder<typename BC::StopModuleBuildConfig> m_stopModuleBuilder;                                                                         // +0x3CB8
    soTurnModuleBuilder<typename BC::TurnModuleBuildConfig> m_turnModuleBuilder;                                                                         // +0x3CDC
    soShakeModuleBuilder<typename BC::ShakeModuleBuildConfig> m_shakeModuleBuilder;                        // +0x3D14
    soSoundModuleBuilder<typename BC::SoundModuleBuildConfig> m_soundModuleBuilder;                        // +0x3DAC
    soLinkModuleBuilder<typename BC::LinkModuleBuildConfig> m_linkModuleBuilder;                           // +0x3E1C
    // HYPOTHESIS: disabled selection type; the empty slot precedes visibility,
    // outside the link implementation and the visibility module builder.
    struct EmptyVisibilitySelection { } m_visibilitySelection;
    soVisibilityModuleBuilder<typename BC::VisibilityModuleBuildConfig> m_visibilityModuleBuilder;                                                             // +0x3FE8
    soControllerModuleBuilder<typename BC::ControllerModuleBuildConfig> m_controllerModuleBuilder;         // +0x4018
    soCameraModuleBuilder<typename BC::CameraModuleBuildConfig> m_cameraModuleBuilder;                     // +0x473C
    soWorkManageModuleBuilder<typename BC::WorkManageModuleBuildConfig> m_workManageModuleBuilder;                                                             // +0x47B0
    soAnimCmdModuleBuilder<typename BC::AnimCmdModuleBuildConfig> m_animCmdBuilder;                                                           // +0x47E4
    soStatusModuleBuilder<typename BC::StatusModuleBuildConfig> m_statusBuilder;                                                           // +0x48D8
#ifdef SO_STATUS_KINETIC_SLOT
    // Opt-in: the "tail word" of the status builder is an empty slot here; it packs with an empty null kinetic
    // builder (the articles' WN_STATUS_NO_TAIL layout) and pads to the next word before a real one.
    struct StatusKineticSlot { } m_statusKineticSlot;
#endif
    soKineticModuleBuilder<typename BC::KineticModuleBuildConfig> m_kineticBuilder;                                                          // +0x5790
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;                                                      // +0x5A98
    typename BC::GenerateArticleManageModuleBuilder m_generateArticleBuilder; // after m_generalWorkBuilder (before m_effectModuleBuilder)
    soEffectModuleBuilder<typename BC::EffectModuleBuildConfig> m_effectModuleBuilder;                     // +0x5C80
    soComboModuleBuilder<typename BC::ComboModuleBuildConfig> m_comboModuleBuilder;                                                              // +0x5E24
    soAreaModuleBuilder<typename BC::AreaModuleBuildConfig> m_areaBuilder;                                                             // +0x5E54
    soPhysicsModuleBuilder<typename BC::PhysicsModuleBuildConfig> m_physicsModuleBuilder;                  // +0x61C8
    soSlopeModuleBuilder<typename BC::SlopeModuleBuildConfig> m_slopeModuleBuilder;                                                                       // +0x628C
    soShadowModuleBuilder<typename BC::ShadowModuleBuildConfig> m_shadowModuleBuilder;                                                                     // +0x630C
    soItemManageModuleBuilder<typename BC::ItemManageModuleBuildConfig> m_itemManageModuleBuilder;         // +0x6354
    soColorBlendModuleBuilder<typename BC::ColorBlendModuleBuildConfig> m_colorBlendModuleBuilder;                                                        // +0x6464
    soJostleModuleBuilder<typename BC::JostleModuleBuildConfig> m_jostleModuleBuilder;                                                             // +0x65B8
    soAbnormalModuleBuilder<typename BC::AbnormalModuleBuildConfig> m_abnormalModuleBuilder;                                                           // +0x6604
    soSlowModuleBuilder<typename BC::SlowModuleBuildConfig> m_slowModuleBuilder;                                                               // +0x666C
    soReflectModuleBuilder<typename BC::ReflectModuleBuildConfig> m_reflectModuleBuilder; // empty for fighters (null reflect module)
    soGlowModuleBuilder<typename BC::GlowModuleBuildConfig> m_glowModuleBuilder;                                                              // +0x66A8
    // end: +0x6828

#ifdef FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA
    // The so-level builder takes the base build data: fbd's inherited getters name soModuleAccesserBuildData's
    // inline defaults, so MWCC emits the weak getSlopeAngleLimit() (20.0f) whose copy the linker later drops,
    // leaving the literal in the unit's pool (ft_snake). Opt-in until every fighter is checked (ft_diddy keeps a
    // tagged stand-in for the same literal).
    soModuleAccesserBuilder(const soModuleAccesserBuildData& fbd, StageObject* owner) :
#else
    soModuleAccesserBuilder(const ftFighterBuildData& fbd, StageObject* owner) :
#endif
        m_moduleAccsr(
            owner,
            (soResourceModule*)((u8*)&m_resourceModuleBuilder + sizeof(typename BC::ResourceModuleBuildConfig::IdAccesserType)), // soResourceModuleBuilder::getModule() is not inlined by MWCC
            (soModelModule*)((u8*)&m_modelModuleBuilder + sizeof(soArrayVector<soModelNodeSetUp, BC::ModelModuleBuildConfig::NodeSetUpCap>) + sizeof(soArrayVector<soModelVirtualNode, BC::ModelModuleBuildConfig::VirtualNodeCap>)),
            (soMotionModule*)m_motionBuilder.getModule(),
            (soPostureModule*)m_postureModuleBuilder.getModule(),
            (soGroundModule*)m_groundModuleBuilder.getModule(),
            (soSituationModule*)m_situationModuleBuilder.getModule(),
            (soTeamModule*)m_teamBuilder.getModule(),
#ifdef FT_POKETRAINER_HIT_CATEGORY
            // Null attack and hit builders have no ftBuilderModule specialization; they return the shared instances.
            (soCollisionAttackModule*)m_attackModuleBuilder.getModule(),
            (soCollisionHitModule*)m_hitModuleBuilder.getModule(),
#else
            (soCollisionAttackModule*)ftBuilderModule<__typeof__(m_attackModuleBuilder)>::get(&m_attackModuleBuilder),
            (soCollisionHitModule*)ftBuilderModule<__typeof__(m_hitModuleBuilder)>::get(&m_hitModuleBuilder),
#endif
            (soCollisionShieldModule*)m_shieldModuleBuilder.getModule(),
            (soCollisionShieldModule*)m_reflectorModuleBuilder.getModule(),
            m_absorberBuilder.getModule(),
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
            (void*)g_ftGeneralTermDecideModuleImpl,
            (void*)g_ftSwitchDecideModuleImpl,
            (soKineticModule*)m_kineticBuilder.getModule(),
            (soEventManageModule*)((u8*)&unk194 + 0xB8), // soInsideEventManageModuleBuilder::m_module (specialization has no getModule())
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
            (void*)g_soReflectModuleNull,
            (void*)&m_heapModuleBuilder,
            (soParamCustomizeModule*)&m_paramCustomizeModuleBuilder,
            (void*)m_glowModuleBuilder.getModule()),
#if defined(FT_LINK_ORDER) || defined(FT_POKETRAINER_HIT_CATEGORY)
        m_heapModuleBuilder(fbd.getInstanceHeap(), fbd.getNWModelInstanceHeap(), fbd.getNWMotionInstanceHeap(), fbd.getHeapSlotNo()),
#else
        // MATCH-ONLY: the comma operator and the pass-through give the two queries the original's saved registers.
        m_heapModuleBuilder(fbd.getInstanceHeap(), ((void)0, fbd.getNWModelInstanceHeap()), fbd.getNWMotionInstanceHeap(), ftPassT(fbd.getHeapSlotNo())),
#endif
        m_paramCustomizeModuleBuilder(&m_moduleAccsr),
        m_resourceModuleBuilder(
            fbd.getMdlResId(),
            fbd.getAnmResId(),
            fbd.getResGroupNo(),
            &m_moduleAccsr
        ),
        m_modelModuleBuilder(
            &m_moduleAccsr,
            fbd.getModelScale(),
            fbd.getModelExtendNodeTable(),
            FT_NULL_OBSERVER_DESC
        ),
        m_motionBuilder(&m_moduleAccsr, fbd.getMotionData()),
        m_postureModuleBuilder(&m_moduleAccsr, FT_NULL_OBSERVER_DESC),
        m_groundModuleBuilder(&m_moduleAccsr, fbd.getGroundConditionChecker()),
        m_situationModuleBuilder(ftGetManageId(&m_moduleAccsr), &m_moduleAccsr, FT_NULL_OBSERVER_DESC),
        m_teamBuilder(fbd.getTeam(), &m_moduleAccsr),
        m_attackModuleBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory)), FT_NULL_OBSERVER_DESC),
        m_hitModuleBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory)), FT_NULL_OBSERVER_DESC),
        m_shieldModuleBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory))),
        m_reflectorModuleBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory))),
        m_absorberBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory))),
        m_collisionCatchModuleBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory)), FT_NULL_OBSERVER_DESC),
        m_searchBuilder(&m_moduleAccsr, owner->m_taskId, static_cast<gfTask::Category>(static_cast<u8>(owner->m_taskCategory))),
        m_damageModuleBuilder(&m_moduleAccsr, FT_NULL_OBSERVER_DESC),
        m_catchModuleBuilder(&m_moduleAccsr),
        m_captureModuleBuilder(&m_moduleAccsr),
        m_stopModuleBuilder(&m_moduleAccsr),
        m_turnModuleBuilder(&m_moduleAccsr),
        m_shakeModuleBuilder(&m_moduleAccsr, fbd.getShakeData()),
        m_soundModuleBuilder(&m_moduleAccsr, fbd.getSoundIdExchanger(), FT_NULL_OBSERVER_DESC),
        m_linkModuleBuilder(&m_moduleAccsr),
        m_visibilityModuleBuilder(&m_moduleAccsr, fbd.getVisibilityData()),
        m_controllerModuleBuilder(&m_moduleAccsr, ftGetManageId(&m_moduleAccsr)),
        m_cameraModuleBuilder(&m_moduleAccsr, (soSet<soCameraRange>*)fbd.getCameraRangeSet(), (soSet<soCameraClipSphere>*)fbd.getCameraClipSphereSet(), FT_NULL_OBSERVER_DESC),
        m_workManageModuleBuilder(&m_moduleAccsr, fbd.getParamAccesser()),
        m_animCmdBuilder(ftGetManageId(&m_moduleAccsr)),
        m_statusBuilder(&m_moduleAccsr, fbd.getStatusData(), fbd.getPreCheckAnimCmdData()),
        m_kineticBuilder(&m_moduleAccsr),
        m_generalWorkBuilder(),
        m_generateArticleBuilder(&m_moduleAccsr),
        m_effectModuleBuilder(&m_moduleAccsr, fbd.getEffectNodeData(), fbd.getEffectEmitData(), fbd.getEffectCommonData(), fbd.getEffectScreenData(), FT_NULL_OBSERVER_DESC),
        m_comboModuleBuilder(&m_moduleAccsr),
        m_areaBuilder(&m_moduleAccsr, ftPassT(fbd.getAreaCategory()), FT_NULL_OBSERVER_DESC),
        m_physicsModuleBuilder(&m_moduleAccsr, (fbd.getTerritoryRect(), fbd.getTerritoryParam(), fbd.getTargetSearchParam(), fbd.getIkData())), // HYPOTHESIS: the territory/target search null builders have no storage
        m_slopeModuleBuilder(&m_moduleAccsr, fbd.getSlopeAngleLimit()),
        m_shadowModuleBuilder(&m_moduleAccsr),
        m_itemManageModuleBuilder(&m_moduleAccsr, fbd.getItemNodeData()),
        m_colorBlendModuleBuilder(&m_moduleAccsr),
        m_jostleModuleBuilder(&m_moduleAccsr, fbd.getJostleData()),
        m_abnormalModuleBuilder(&m_moduleAccsr),
        m_slowModuleBuilder(&m_moduleAccsr),
        m_reflectModuleBuilder(&m_moduleAccsr),
        m_glowModuleBuilder(&m_moduleAccsr) {
        // Register the common work bank only when the build config owns one.
        if (m_generalWorkBuilder.getModule()->isNull() == false)
            m_moduleAccsr.getWorkManageModule().setWork(1, m_generalWorkBuilder.getModule());
    }

    // The article (weapon) construction from its build data; defined in wn/wn_module_accesser_builder.h.
    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd) WN_ACCESSER_BUILDER_CTOR_ATTR;

#ifdef FT_POKETRAINER_HIT_CATEGORY
    ~soModuleAccesserBuilder() __attribute__((never_inline)) { } // BYTES: the Pokemon Trainer's destructor calls it
#else
    ~soModuleAccesserBuilder() { }
#endif
    soModuleAccesser* getModuleAccesser() { return &m_moduleAccsr; }
};

template <typename BC>
class ftModuleAccesserBuilder : public soModuleAccesserBuilder<BC> {
public:
    typedef typename BC::StatusModuleBuildConfig StatusConfig;
    // Character entries follow the common status table in the configured capacity.
    enum { CommonStatusCount = StatusConfig::DataCount,
           UniqueStatusCount = StatusConfig::StatusKindCap - CommonStatusCount };
    soArrayContractibleTable<const soStatusData> unkTable;
    ftAnimCmdModuleSubBuilder<typename BC::AnimCmdModuleSubBuildConfig> unkAnimCmdModuleSubBuilder;

    ftModuleAccesserBuilder(const ftFighterBuildData& fbd, StageObject* owner) :
        soModuleAccesserBuilder<BC>(fbd, owner),
        unkTable((const soStatusData*)fbd.getFtData()->uniqStatusData, UniqueStatusCount),
#ifdef FT_POKETRAINER_HIT_CATEGORY
        unkAnimCmdModuleSubBuilder(this->getModuleAccesser(), fbd,
#else
        unkAnimCmdModuleSubBuilder(&this->m_moduleAccsr, fbd,
#endif
        CommonStatusCount, UniqueStatusCount) {
        this->m_moduleAccsr.getStatusModule().connectStatusDataList(&unkTable);
        // Apply fighter-specific area dimensions before registering the areas.
        soSet<soAreaData>* areas = static_cast<soSet<soAreaData>*>(
            soValueAccesser::getConstantIndefinite(&this->m_moduleAccsr, 0xA805, 0));
        ftAreaModuleImpl* fighterArea = dynamic_cast<ftAreaModuleImpl*>(&this->m_moduleAccsr.getAreaModule());
        if (fighterArea) fighterArea->setAreaData(areas);
        this->m_moduleAccsr.getAreaModule().addArea(areas);
    }
};
