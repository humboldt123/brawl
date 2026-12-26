#pragma once

#ifdef WN_WEAPON_BUILDER // the article unit builds the real class; every other unit sees the call-side view below
#include <wn/wn_module_accesser_builder.h>
#else
#include <mt/mt_vector.h>
#include <wn/weapon.h>
#endif

// Peanut parameters: the members follow their use in the status process and in activate.
struct wnDiddyPeanutsParam {
    float m_itemRate; // chance that a stopped peanut leaves an item behind
    s32 m_itemMax;    // most peanut items one owner can have out
    float m_rotSpeed; // spin added every frame while flying
    s32 m_life;       // HYPOTHESIS: initial value of the work variable 0x10000005
};

// Only the observed prefix of the article data is described here.
struct wnDiddyPeanutsData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnDiddyPeanutsParam* m_param;
};
static_assert(sizeof(wnDiddyPeanutsData) == 0x38, "Peanuts observed data prefix");

#ifdef WN_WEAPON_BUILDER
#ifdef WN_MARIO_FIREBALL_UNIT
// BYTES: the sora_melee unit mode of the module accesser builder is shared with the Light Bow (wn/zelda/wn_zelda_lighting_bow.h).
#include <wn/zelda/wn_zelda_lighting_bow.h>
#endif

class wnDiddyPeanutsModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                  wnInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0,
                                      soTransitionModuleBuildConfig<soTypeList<soIntToType<4>, soTypeListNullType> >,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<2, soGeneralWorkBuildConfig<1, 1, 1>, 2, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
#ifdef WN_MARIO_FIREBALL_UNIT
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
};
#ifdef WN_MARIO_FIREBALL_UNIT
template <>
class soModuleAccesserBuilder<wnDiddyPeanutsModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnDiddyPeanutsModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif
static_assert(sizeof(wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>) == 0x1FB0, "Peanuts builder extent");

class wnDiddyPeanuts : public wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig> {
    const wnDiddyPeanutsParam* m_param; // +0x1FB0
public:
    wnDiddyPeanuts(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyPeanutsData* data);
    virtual ~wnDiddyPeanuts();
    void activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed);
    virtual void onDeactivate();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    const wnDiddyPeanutsData* getData();
};
#else
struct wnArticleBuildInfo;

class wnDiddyPeanuts : public Weapon {
    u8 m_storage[0x1FB0 - sizeof(Weapon)];
    const wnDiddyPeanutsParam* m_param; // +0x1FB0
public:
    wnDiddyPeanuts(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyPeanutsData* data);
    virtual ~wnDiddyPeanuts();
    void activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed);
    virtual void onDeactivate();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    const wnDiddyPeanutsData* getData();
};
#endif
static_assert(sizeof(wnDiddyPeanuts) == 0x1FB4, "Peanuts object extent");
