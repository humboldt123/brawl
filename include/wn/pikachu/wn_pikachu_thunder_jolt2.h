#pragma once

#include <wn/wn_weapon_builder.h>

#ifdef WN_PIKACHU_THUNDER_JOLT2_UNIT // the article unit builds the real class; every other unit sees the call-side view below
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <so/status/so_status_uniq_process.h>

struct wnArticleBuildInfo;

// HYPOTHESIS: parameter block of the second jolt stage; the status process reads the int at +0x10, activate the int at +0.
struct wnPikachuThunderJolt2Param {
    s32 unk0;
    u8 unk4[0xC];
    s32 unk10;
};

// HYPOTHESIS: layout of the untouched part of the static article data (as the other articles' data blocks).
struct wnPikachuThunderJolt2Data {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnPikachuThunderJolt2Param* m_param; // +0x34
};

// The regular status process of the jolt (its initStatus lives in the next unit, so_template_weak_328704.cpp).
class wnPikachuThunderJolt2StatusUniqProcessRegular : public soStatusUniqProcess {
    const wnPikachuThunderJolt2Param* m_param; // HYPOTHESIS: kept but unused, the process reads the article's copy
public:
    wnPikachuThunderJolt2StatusUniqProcessRegular(const wnPikachuThunderJolt2Param* param) : m_param(param) { }
    virtual ~wnPikachuThunderJolt2StatusUniqProcessRegular() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
};

// The first jolt's configuration (wn/pikachu/wn_pikachu_thunder_jolt.h) with two attack parts and the null generate
// article module (from the member offsets of the module builder constructor).
class wnPikachuThunderJolt2ModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soVisibilityModuleBuildConfigNull VisibilityModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 2, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<6, 1, 1> GeneralWorkBuildConfig;
    typedef wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfig<2, 2, 1>, 1,
                                     soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0>
        AnimCmdModuleSubBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
};

template <>
class soModuleAccesserBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnPikachuThunderJolt2ModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
static_assert(sizeof(soModuleAccesserBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig>) == 0x18C0,
              "jolt 2 module builder extent");

class wnPikachuThunderJolt2 : public wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> {
    const wnPikachuThunderJolt2Param* m_param;                   // +0x1FB8
    wnPikachuThunderJolt2StatusUniqProcessRegular m_uniqRegular; // +0x1FBC
public:
    wnPikachuThunderJolt2(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJolt2Data* data);
    virtual ~wnPikachuThunderJolt2() { }
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    void setPosition(Vec3f* position, const Vec2f* direction, bool resetFrame, float lr);
};
#else
// HYPOTHESIS: the article data type the class info fetches for kind 10; only passed as a pointer, the
// layout is unreconstructed (mirror of the blaster family data role).
struct wnPikachuThunderJolt2Data;
struct wnArticleBuildInfo;

// Extent known from the class info createArray allocation (0x1FC4); the internal layout and the builder
// chain stay blob-provided until the constructor is reconstructed.
class wnPikachuThunderJolt2 : public Weapon {
    u8 m_storage[0x1FC4 - sizeof(Weapon)];
public:
    // The body lives in the module blob; declared so the class info createArray can construct articles.
    wnPikachuThunderJolt2(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJolt2Data* data);
    virtual ~wnPikachuThunderJolt2();
    void activate(int founderTaskId, int resourceId, const Vec3f* pos, int team, float lr);
    void setPosition(Vec3f* position, const Vec2f* direction, bool resetFrame, float lr);
};
#endif
static_assert(sizeof(wnPikachuThunderJolt2) == 0x1FC4, "Pikachu thunder jolt 2 article extent");
