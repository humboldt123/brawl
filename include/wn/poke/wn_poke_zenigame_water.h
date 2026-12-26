#pragma once

#include <wn/wn_weapon_builder.h>

#ifdef WN_POKE_ZENIGAME_WATER_UNIT // the article unit builds the real class; every other unit sees the call-side view below
#include <wn/wn_extend_param_accesser.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/zelda/wn_szerosuit_anim_cmd.h>
#include <wn/wn_inside_event_all_units.h>

struct wnArticleBuildInfo;

// The status unique process array of this article is the shared null array (the article never registers a process), not a vector.
template <>
class soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 3>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > {
    soSingletonHolder<soArrayNull<soStatusUniqProcess*> > m_holder;
public:
    soArraySelectHolder() { }
    soArray<soStatusUniqProcess*>* get() { return soSingletonHolder<soArrayNull<soStatusUniqProcess*> >::getInstance(); }
    ~soArraySelectHolder() { }
};

// An effect module with no continual or screen arrays of its own (the null singletons are handed in); only the word list is built.
// HYPOTHESIS: source spelling of the selection (the map name has the arguments 0,1,0,0,-1), as in the Pokemon seed.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<0, 1, 0, 0, -1, T> > {
    u8 unk0[4];
    soArrayVector<u32, 1> m_u32s; // +0x4
    T m_effectModule;             // +0x14
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        m_u32s(1, 0, 0),
        m_effectModule(acc, soSingletonHolder<soArrayNull<soEffectContinual> >::getInstance(), nodeData, &m_u32s,
                       soSingletonHolder<soArrayNull<soEffectTime> >::getInstance(), emitData, regDesc, commonData, -1,
                       screenData, soSingletonHolder<soArrayNull<efScreenHandle> >::getInstance()) { }
    // BYTES: the original destroys this builder through an out-of-line destructor (the Pokemon Trainer's articles share it).
    ~soEffectModuleBuilder() __attribute__((never_inline)) { }
    T* getModule() { return &m_effectModule; }
};

// HYPOTHESIS: parameter block of the water: six floats and two ints (the accesser's tables, by offset).
struct wnPokeZenigameWaterParam {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    s32 unk10;
    float unk14;
    float unk18;
    s32 unk1C;
};

// HYPOTHESIS: layout of the untouched part of the static article data (as the other articles' data blocks).
struct wnPokeZenigameWaterData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnPokeZenigameWaterParam* m_param; // +0x34
};

class wnPokeZenigameWaterParamAccesser : public wnExtendParamAccesser<3999, 6, 23999, 2, 0, 0> {
public:
    explicit wnPokeZenigameWaterParamAccesser(const wnPokeZenigameWaterParam* param) :
        wnExtendParamAccesser<3999, 6, 23999, 2, 0, 0>(95) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
        m_floats[3] = &param->unkC;
        m_floats[4] = &param->unk14;
        m_floats[5] = &param->unk18;
        m_ints[0] = &param->unk10;
        m_ints[1] = &param->unk1C;
    }
    virtual ~wnPokeZenigameWaterParamAccesser() { }
};
static_assert(sizeof(wnPokeZenigameWaterParamAccesser) == 0x48, "Pokemon water gun parameter accesser extent");

// The Pokemon seed's configuration (wn/poke/wn_poke_fushigisou_seed.h) with no situation or visibility module, a
// resource module, a nine-flag general work, a status transition module of two terms and a uniq command thread without
// a stack of its own (from the link map names of the builders the unit keeps or calls).
class wnPokeZenigameWaterModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<10, 18, 0, 1, 0, 0, 4, 4, 0, 0, 1, 0, 0, 0, 0, 0, 0, 6, 0,
                                                 wnAllInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef wnAllInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soModelModuleBuildConfig<1, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfigNull,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef soVisibilityModuleBuildConfigNull VisibilityModuleBuildConfig;
    typedef wnKineticModuleBuildConfigSized<wnKineticModuleImpl, soKineticMediatorNull, 2> KineticModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<9, 6, 1> GeneralWorkBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfigNull, 3,
                                      soTransitionModuleBuildConfig<soTypeList<soIntToType<2>, soTypeListNullType> > >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigFullPropertyNoUniqStack<1, 3, 0, 0, 1, 1, 3, 0, 0, 2, 1, 3, 0, 0, 2, 1, 3, 0, 0, 2>
        AnimCmdModuleSubBuildConfig;
    typedef wnEffectModuleBuildConfig<0, 1, 0, 0, -1, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
};

template <>
class soModuleAccesserBuilder<wnPokeZenigameWaterModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnPokeZenigameWaterModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd) __attribute__((never_inline));
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};

class wnPokeZenigameWater : public wnWeaponBuilder<wnPokeZenigameWaterModuleAccesserBuildConfig> {
    const wnPokeZenigameWaterParam* m_param;          // +0x1644
    wnPokeZenigameWaterParamAccesser m_paramAccesser; // +0x1648
public:
    wnPokeZenigameWater(s32 articleId, const wnArticleBuildInfo& info, const wnPokeZenigameWaterData* data);
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* pos, const Vec3f* dir, float lr,
                  float chargeRatio);
    virtual ~wnPokeZenigameWater() { }
    virtual void updateNodeSRT();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual bool reflect();
};
static_assert(sizeof(wnPokeZenigameWater) == 0x1690, "Pokemon water gun article extent");
#else
// HYPOTHESIS: the article data type the class info fetches for kind 95; only passed as a pointer, the
// layout is unreconstructed (mirror of the blaster family data role).
struct wnPokeZenigameWaterData;
struct wnArticleBuildInfo;

// Extent known from the class info createArray allocation (0x1690); the internal layout and the builder
// chain stay blob-provided until the constructor is reconstructed.
class wnPokeZenigameWater : public Weapon {
    u8 m_storage[0x1690 - sizeof(Weapon)];
public:
    // The body lives in the module blob; declared so the class info createArray can construct articles.
    wnPokeZenigameWater(s32 articleId, const wnArticleBuildInfo& info, const wnPokeZenigameWaterData* data);
    virtual ~wnPokeZenigameWater();
    virtual void updateNodeSRT();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual bool reflect();
};
static_assert(sizeof(wnPokeZenigameWater) == 0x1690, "Pokemon water gun article extent");
#endif
