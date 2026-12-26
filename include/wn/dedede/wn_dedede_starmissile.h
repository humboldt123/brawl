#pragma once

// The star that Dedede spits out of his inhale (article kind 0x35): flies straight until it hits, can be reflected and turns
// into the Dedede star-missile status.

#include <wn/wn_weapon_builder.h>
#ifdef WN_DEDEDE_STARMISSILE_UNIT // the article unit: the sora_melee unit mode of the module accesser builder (wn/zelda/wn_zelda_lighting_bow.h)
#include <wn/zelda/wn_zelda_lighting_bow.h>
#endif

// The parameter block of the article. HYPOTHESIS: meaning of the fields.
struct wnDededeStarmissileParam {
    float unk0;  // speed
    float unk4;  // speed lost every frame while flying
    float unk8;  // spin added every frame while flying
    float unkC;  // rhombus upper extent
    float unk10; // rhombus lower extent
    float unk14; // rhombus half width
};

// The static data block of the article (read by its wnModuleAccesserBuildData).
// HYPOTHESIS: layout of the untouched part.
struct wnDededeStarmissileData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnDededeStarmissileParam* m_param; // +0x34
};

// Units that only start the article (ftDededeTransactor) or read its data (the status process) define
// WN_DEDEDE_STARMISSILE_ACTIVATE_ONLY and see this shell.
#ifdef WN_DEDEDE_STARMISSILE_ACTIVATE_ONLY
struct wnArticleBuildInfo;
class wnDededeStarmissile : public Weapon {
    u8 m_unreconstructed[0x1FB4 - sizeof(Weapon)];
    const wnDededeStarmissileParam* m_param; // +0x1FB4
public:
    wnDededeStarmissile(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarmissileData* data);
    virtual ~wnDededeStarmissile();
    // HYPOTHESIS: parameter names beyond the position and facing. A nonzero mode keeps the previous speed.
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float unk, int unk2, int mode);
    const wnDededeStarmissileData* getData();
};
#else
class wnDededeStarmissileModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleSimple, 1> VisibilityModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfig<1, 3, 1>, 1, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> AnimCmdModuleSubBuildConfig;
#ifdef WN_DEDEDE_STARMISSILE_UNIT
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
};

#ifdef WN_DEDEDE_STARMISSILE_UNIT
// The article's own unit: the generic builder's member layout, spelled out so that the constructor can be defined by
// hand (wn/zelda/wn_zelda_lighting_bow_builder_ctor.h).
template <>
class soModuleAccesserBuilder<wnDededeStarmissileModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnDededeStarmissileModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    __declspec(weak) soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif

class wnDededeStarmissile : public wnWeaponBuilder<wnDededeStarmissileModuleAccesserBuildConfig> {
    const wnDededeStarmissileParam* m_param; // +0x1FB4
public:
    wnDededeStarmissile(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarmissileData* data);
    virtual ~wnDededeStarmissile() { }
    virtual void onDeactivate() { }
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    const wnDededeStarmissileData* getData();
    // HYPOTHESIS: parameter names beyond the position and facing. A nonzero mode keeps the previous speed.
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float unk, int unk2, int mode);
};
#endif
static_assert(sizeof(wnDededeStarmissile) == 0x1FB8, "Dedede star missile article extent");
