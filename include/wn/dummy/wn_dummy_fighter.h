#pragma once

#include <wn/wn_weapon_builder.h>

// HYPOTHESIS: the article data type the class info fetches for kind 152; only passed as a pointer, the
// layout is unreconstructed (mirror of the blaster family data role).
struct wnDummyFighterData;
struct wnArticleBuildInfo;

#ifdef WN_DUMMY_FIGHTER_FULL_BUILDER
#include <ft/ft_change_succeed_work.h>
#include <so/situation/so_situation_event_presenter.h>
// The shared null instances of the modules the dummy fighter does without (each null selection is an empty member).
extern char g_soModelModuleNull[]; // model
extern char g_soLinkModuleNull[]; // link
extern char g_soGeneralTermDecideModuleNull[]; // general term decide
extern char g_soSwitchDecideModuleNull[]; // switch decide
struct wnDummyFighterNoModelConfig { };
struct wnDummyFighterNoLinkConfig { };
struct wnDummyFighterNoMotionConfig { };
struct wnDummyFighterNoVisibilityConfig { };
struct wnDummyFighterNoAnimCmdConfig { };
// HYPOTHESIS: without animation commands the threads leave a single empty member behind the slow module.
struct wnDummyFighterNoAnimCmdSubConfig { };
template <>
class wnAnimCmdModuleSubBuilder<wnDummyFighterNoAnimCmdSubConfig> {
public:
    wnAnimCmdModuleSubBuilder(soModuleAccesser*, const wnModuleAccesserBuildData&) { }
};
template <>
class soAnimCmdModuleBuilder<wnDummyFighterNoAnimCmdConfig> {
public:
    soAnimCmdModuleBuilder(s16) { }
    soAnimCmdModule* getModule() { return (soAnimCmdModule*)g_soAnimCmdModuleNull; }
};
extern char g_soVisibilityModuleNull[]; // visibility
template <>
class soVisibilityModuleBuilder<wnDummyFighterNoVisibilityConfig> {
public:
    soVisibilityModuleBuilder(soModuleAccesser*, soVisibilityData*) { }
    soVisibilityModule* getModule() { return (soVisibilityModule*)g_soVisibilityModuleNull; }
};
template <>
class soModelModuleBuilder<wnDummyFighterNoModelConfig> {
public:
    soModelModuleBuilder(soModuleAccesser*, float, void*, soEventObserverRegistrationDesc*) { }
    static soModelModule* getModule(soModelModuleBuilder*) { return (soModelModule*)g_soModelModuleNull; }
};
template <>
class soLinkModuleBuilder<wnDummyFighterNoLinkConfig> {
public:
    soLinkModuleBuilder(soModuleAccesser*) { }
    soLinkModule* getModule() { return (soLinkModule*)g_soLinkModuleNull; }
};
template <>
class soMotionModuleBuilder<wnDummyFighterNoMotionConfig> {
public:
    soMotionModuleBuilder(soModuleAccesser*, void*) { }
    soMotionModule* getModule() { return (soMotionModule*)g_soMotionModuleNull; }
};
// HYPOTHESIS: an effect module with one continual unit and one word list but no screen handles (the null singletons are
// handed in); the disabled time selection occupies the slot between the two arrays.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 0, 0, -1, T> > :
    public soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> > {
    u8 unk38[4];
    soArrayVector<u32, 1> m_u32s; // +0x3C
    T m_effectModule;             // +0x4C
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> >(1, 0),
        m_u32s(1, 0, 0),
        m_effectModule(acc, this->get(), nodeData, &m_u32s, soSingletonHolder<soArrayNull<soEffectTime> >::getInstance(), emitData,
                       regDesc, commonData, -1, screenData, soSingletonHolder<soArrayNull<efScreenHandle> >::getInstance()) { }
    T* getModule() { return &m_effectModule; }
};
// HYPOTHESIS: the dummy fighter owns only the posture, ground, situation, team, work, kinetic, effect and slow
// modules (every other module slot of its accesser points at the shared null instances).
class wnDummyFighterModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<4, 7, 0, 1, 1, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soResourceModuleBuildConfigNull ResourceModuleBuildConfig;
    typedef wnDummyFighterNoModelConfig ModelModuleBuildConfig;
    typedef wnDummyFighterNoMotionConfig MotionModuleBuildConfig;
    typedef soPostureModuleBuildConfig<0, soPostureModuleSimple> PostureModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef wnDummyFighterNoLinkConfig LinkModuleBuildConfig;
    typedef wnDummyFighterNoVisibilityConfig VisibilityModuleBuildConfig;
    typedef wnDummyFighterNoAnimCmdConfig AnimCmdModuleBuildConfig;
    typedef soStatusModuleBuildConfigNull StatusModuleBuildConfig;
    typedef wnEffectModuleBuildConfig<1, 1, 0, 0, -1, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soSlowModuleBuildConfig<soSlowModuleImpl> SlowModuleBuildConfig;
    typedef soShakeModuleBuildConfigNull ShakeModuleBuildConfig;
    typedef wnKineticModuleBuildConfigSized<wnKineticModuleImpl, soKineticMediatorNull, 2> KineticModuleBuildConfig;
    typedef soReflectModuleBuildConfigNull ReflectModuleBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
    typedef wnDummyFighterNoAnimCmdSubConfig AnimCmdModuleSubBuildConfig;
    // The other articles of sora_melee are handed lbl_27_bss_170 and lbl_27_bss_188 in these two slots.
    static void* getGeneralTermDecideModule() { return g_soGeneralTermDecideModuleNull; }
    static void* getSwitchDecideModule() { return g_soSwitchDecideModuleNull; }
};

// HYPOTHESIS: one block of kinetic settings for situation 0 and one for the other situations.
class wnDummyFighter : public wnWeaponBuilder<wnDummyFighterModuleAccesserBuildConfig>, public soSituationEventObserver {
public:
    wnDummyFighterKineticSettingData m_settingsGround; // 0x9A8
    wnDummyFighterKineticSettingData m_settingsAir;    // 0x9C8
    s32 m_unk9E8;                                      // 0x9E8
    wnDummyFighter(s32 articleId, const wnArticleBuildInfo& info, const wnDummyFighterData* data);
    virtual ~wnDummyFighter() { }
    virtual void deactivate(bool unk);
    // placeholder name: starts the dummy fighter in the place of a transforming fighter
    void fn_27_1E3C78(const Vec3f* pos, const Vec2f* speed, const wnDummyFighterKineticSettingData* settingsGround,
                      const wnDummyFighterKineticSettingData* settingsAir, int effectId, int slowMag, int wholeSlowMag,
                      float scale, float lr);
    virtual void processFixPosition();
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(wnDummyFighter) == 0x9EC, "dummy fighter article extent");
#else
// Extent known from the class info createArray allocation (0x9EC); the internal layout and the builder
// chain stay blob-provided until the constructor is reconstructed.
class wnDummyFighter : public Weapon {
    u8 m_storage[0x9EC - sizeof(Weapon)];
public:
    // The body lives in the module blob; declared so the class info createArray can construct articles.
    wnDummyFighter(s32 articleId, const wnArticleBuildInfo& info, const wnDummyFighterData* data);
    virtual ~wnDummyFighter();
};
static_assert(sizeof(wnDummyFighter) == 0x9EC, "dummy fighter article extent");
#endif
