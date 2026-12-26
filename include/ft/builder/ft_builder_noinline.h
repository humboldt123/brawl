// No include guard on purpose: define FT_BC (the character's BuildConfig class) and include this once in the
// character's .cpp, after ft_fighter_builder.h and before the character's constructor is defined.
// FT_NOINLINE_SKIP_SHARED_DEFS: only instantiate the builders (for a unit whose out of line helpers live in another unit).
//
// MATCH-ONLY: In the original build almost every module builder constructor ended up as a separate function
// in the REL (only the heap/param customize builders and the builders that hold a single module were inlined
// into the fighter constructor). MWCC's inliner gives up on such a big constructor, which we cannot reproduce
// by size alone, so the builder constructors are instantiated explicitly with inlining disabled instead.
#ifndef FT_BC
#error define FT_BC before including ft_builder_noinline.h
#endif

#ifndef FT_NOINLINE_SKIP_SHARED_DEFS // units that were compiled next to the one holding these definitions skip them
#ifndef FT_BUILDER_HELPERS_WEAK
// BYTES: the REL calls the module constructor out of line (it must be compiled outside of the dont_inline region)
soTransitionModuleImpl::soTransitionModuleImpl(soArray<soTransitionTermGroup>* groups) :
    m_transitionTermGroupArray(groups), m_groupID(0), m_transitionInfo(true) { }
#endif

// MATCH-ONLY: the original REL emits the vtables of these observers (their addObserver is a REL function); the code that
// needs them is not reconstructed yet, so keep them alive with a dummy user.
#ifdef FT_LINK_ORDER
// The builder constructors of this unit request the observers' vtables themselves.
#elif defined(FT_KEEP_OBSERVER_VTABLES_WEAK)
#pragma dont_inline on
template <int Dummy>
void ftKeepObserverVtables(s16 id) {
    soAnimCmdEventObserver animCmd(id);
    soSituationEventObserver situation(id);
}
template void ftKeepObserverVtables<0>(s16);
#pragma dont_inline off
#else
// FT_WEAK_KEPT_OBSERVERS: this translation unit's original object does not define the keeper (Kirby).
#if defined(FT_WEAK_KEPT_OBSERVERS) || defined(FT_OBSERVER_VTABLE_ANCHOR_WEAK)
__declspec(weak)
#endif
void ftKeepObserverVtables(s16 id) {
    soAnimCmdEventObserver animCmd(id);
    soSituationEventObserver situation(id);
}
#endif

#ifndef FT_BUILDER_HELPERS_WEAK
#pragma dont_inline on
#ifndef FT_GIMMICK_POOL_INLINE_DTOR
ftStatusGimmickUniqProcessPool::~ftStatusGimmickUniqProcessPool() { }
#endif
#ifdef FT_MARTH_RUNTIME_HELPERS
#pragma dont_inline off
#endif
#if (!defined(WN_ARTICLE_NATIVE_BUILDERS) || defined(FT_KINETIC_IMPL_DTOR_OUT_OF_LINE)) && !defined(FT_KINETIC_IMPL_DTOR_INLINE) && !defined(SO_KINETIC_MODULE_IMPL_DTOR_WEAK) // the article builders (defined together in the fighter unit) define it inline

soKineticModuleImpl::~soKineticModuleImpl() { }
#endif
#ifdef FT_MARTH_RUNTIME_HELPERS
#pragma dont_inline on
#endif
#if !defined(FT_TEAM_INLINE_DTOR)
#ifdef FT_TEAM_TYPED_INTERFACE
#pragma dont_inline off
ftTeamIndirect::~ftTeamIndirect() { }
#pragma dont_inline on
#else
#pragma dont_inline off
ftTeam::~ftTeam() { }
#pragma dont_inline on
ftTeamIndirect::~ftTeamIndirect() { }
#endif
#endif
#if !defined(FT_SOUND_GENERATOR_DTOR_INLINE)
#ifdef FT_SOUND_GENERATOR_DTOR_NOINLINE
// Retain this destructor's call while inlining its empty sound-accesser base.
#pragma dont_inline off
#endif
ftSound3dGeneratorAccesserImpl::~ftSound3dGeneratorAccesserImpl() { } // BYTES: out of line in the REL
#ifdef FT_SOUND_GENERATOR_DTOR_NOINLINE
#pragma dont_inline on
#endif
#endif
soTransitionInfo::~soTransitionInfo() { } // BYTES: out of line in the REL
soNullable::soNullable(bool isNull) { m_isNull = isNull; } // BYTES: out of line in the REL
#ifdef FT_WEAK_KINETIC_ENERGY_DTOR
__declspec(weak)
#endif
soKineticEnergy::~soKineticEnergy() { } // BYTES: out of line in the REL
#ifndef FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#ifdef FT_WEAK_KEPT_OBSERVERS
__declspec(weak)
#endif
soGeneralWorkAbstract::~soGeneralWorkAbstract() { } // BYTES: out of line in the REL
#endif
#pragma dont_inline off

// BYTES: the REL calls soGeneralWorkSimple's work area constructor out of line (defined here, not in the class).
#ifndef SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
soGeneralWorkSimple::soGeneralWorkSimple(s32* ints, u32 numInts, float* floats, u32 numFloats, u32* flags, u32 numFlags) :
    soGeneralWorkAbstract(false), m_intWorks(ints), m_intWorkSize(numInts), m_floatWorks(floats), m_floatWorkSize(numFloats),
    m_flagWorks(flags), m_flagWorkSize(numFlags) { }
#endif
#endif // FT_BUILDER_HELPERS_WEAK
#endif

#if !defined(FT_LINK_ORDER) && !defined(FT_POKETRAINER_HIT_CATEGORY)
#pragma dont_inline on
template soInsideEventManageModuleBuilder<FT_BC::InsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes>::soInsideEventManageModuleBuilder();
template soDamageModuleBuilder<FT_BC::DamageModuleBuildConfig>::soDamageModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soCameraModuleBuilder<FT_BC::CameraModuleBuildConfig>::soCameraModuleBuilder(soModuleAccesser*, soSet<soCameraRange>*, soSet<soCameraClipSphere>*, soEventObserverRegistrationDesc*);
template soResourceModuleBuilder<FT_BC::ResourceModuleBuildConfig>::soResourceModuleBuilder(u32, u32, u8, soModuleAccesser*);
template soModelModuleBuilder<FT_BC::ModelModuleBuildConfig>::soModelModuleBuilder(soModuleAccesser*, float, void*, soEventObserverRegistrationDesc*);
template soPostureModuleBuilder<FT_BC::PostureModuleBuildConfig>::soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soGroundModuleBuilder<FT_BC::GroundModuleBuildConfig>::soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*);
#ifndef FT_POKETRAINER_HIT_CATEGORY
// Explicit instantiation of the null attack specialization crashes MWCC (CTemplateTools.c).
template soCollisionAttackModuleBuilder<FT_BC::CollisionAttackModuleBuildConfig>::soCollisionAttackModuleBuilder(soModuleAccesser*, int, u8, soEventObserverRegistrationDesc*);
#endif
#ifdef FT_POKETRAINER_HIT_CATEGORY
template soCollisionHitModuleBuilder<FT_BC::CollisionHitModuleBuildConfig>::soCollisionHitModuleBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*);
#else
template soCollisionHitModuleBuilder<FT_BC::CollisionHitModuleBuildConfig>::soCollisionHitModuleBuilder(soModuleAccesser*, int, u8, soEventObserverRegistrationDesc*);
#endif
template soCollisionShieldModuleBuilder<FT_BC::CollisionShieldModuleBuildConfig>::soCollisionShieldModuleBuilder(soModuleAccesser*, int, gfTask::Category);
#ifndef FT_NO_REFLECTOR_INSTANTIATION // the builder with the folded in absorber instantiates its builders itself
template soCollisionReflectorModuleBuilder<FT_BC::CollisionReflectorModuleBuildConfig>::soCollisionReflectorModuleBuilder(soModuleAccesser*, int, gfTask::Category);
#endif
template soCollisionCatchModuleBuilder<FT_BC::CollisionCatchModuleBuildConfig>::soCollisionCatchModuleBuilder(soModuleAccesser*, int, gfTask::Category, soEventObserverRegistrationDesc*);
template soShakeModuleBuilder<FT_BC::ShakeModuleBuildConfig>::soShakeModuleBuilder(soModuleAccesser*, void*);
template soSoundModuleBuilder<FT_BC::SoundModuleBuildConfig>::soSoundModuleBuilder(soModuleAccesser*, soSoundIdExchanger*, soEventObserverRegistrationDesc*);
template soLinkModuleBuilder<FT_BC::LinkModuleBuildConfig>::soLinkModuleBuilder(soModuleAccesser*);
template soControllerModuleBuilder<FT_BC::ControllerModuleBuildConfig>::soControllerModuleBuilder(soModuleAccesser*, s16);
template soEffectModuleBuilder<FT_BC::EffectModuleBuildConfig>::soEffectModuleBuilder(soModuleAccesser*, void*, void*, void*, void*, soEventObserverRegistrationDesc*);
template soPhysicsModuleBuilder<FT_BC::PhysicsModuleBuildConfig>::soPhysicsModuleBuilder(soModuleAccesser*, void*);
template soItemManageModuleBuilder<FT_BC::ItemManageModuleBuildConfig>::soItemManageModuleBuilder(soModuleAccesser*, void*);
template soMotionModuleBuilder<FT_BC::MotionModuleBuildConfig>::soMotionModuleBuilder(soModuleAccesser*, void*);
template soTeamModuleBuilder<FT_BC::TeamModuleBuildConfig>::soTeamModuleBuilder(s32, soModuleAccesser*);
template soAnimCmdModuleBuilder<FT_BC::AnimCmdModuleBuildConfig>::soAnimCmdModuleBuilder(s16);
template soStatusModuleBuilder<FT_BC::StatusModuleBuildConfig>::soStatusModuleBuilder(soModuleAccesser*, const soStatusData*, void*);
template soKineticModuleBuilder<FT_BC::KineticModuleBuildConfig>::soKineticModuleBuilder(soModuleAccesser*);
template soGeneralWorkBuilder<FT_BC::GeneralWorkBuildConfig>::soGeneralWorkBuilder();
template soAreaModuleBuilder<FT_BC::AreaModuleBuildConfig>::soAreaModuleBuilder(soModuleAccesser*, u8, soEventObserverRegistrationDesc*);
#ifdef FT_NOINLINE_SEARCH_BUILDER // fighters with a collision search module (Link, Toon Link, Zelda, Peach, ...)
template FT_BC::CollisionSearchModuleBuilder::soCollisionSearchModuleBuilder(soModuleAccesser*, int, gfTask::Category);
#endif
#pragma dont_inline off
#elif defined(FT_POKETRAINER_HIT_CATEGORY)
// MWCC can fail with an internal error (CTemplateTools.c:256) at an explicit instantiation of a constructor that the unit
// already instantiated; which one, or none, depends on the names seen before. The Poke Trainer units instantiate only the others.
#pragma dont_inline on
template soCameraModuleBuilder<FT_BC::CameraModuleBuildConfig>::soCameraModuleBuilder(soModuleAccesser*, soSet<soCameraRange>*, soSet<soCameraClipSphere>*, soEventObserverRegistrationDesc*);
template soResourceModuleBuilder<FT_BC::ResourceModuleBuildConfig>::soResourceModuleBuilder(u32, u32, u8, soModuleAccesser*);
template soPostureModuleBuilder<FT_BC::PostureModuleBuildConfig>::soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soGroundModuleBuilder<FT_BC::GroundModuleBuildConfig>::soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*);
template soSoundModuleBuilder<FT_BC::SoundModuleBuildConfig>::soSoundModuleBuilder(soModuleAccesser*, soSoundIdExchanger*, soEventObserverRegistrationDesc*);
template soLinkModuleBuilder<FT_BC::LinkModuleBuildConfig>::soLinkModuleBuilder(soModuleAccesser*);
template soTeamModuleBuilder<FT_BC::TeamModuleBuildConfig>::soTeamModuleBuilder(s32, soModuleAccesser*);
template soAnimCmdModuleBuilder<FT_BC::AnimCmdModuleBuildConfig>::soAnimCmdModuleBuilder(s16);
template soEffectModuleBuilder<FT_BC::EffectModuleBuildConfig>::soEffectModuleBuilder(soModuleAccesser*, void*, void*, void*, void*, soEventObserverRegistrationDesc*);
#pragma dont_inline off
#endif
