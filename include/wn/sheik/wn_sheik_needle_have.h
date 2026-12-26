#pragma once

#include <wn/wn_weapon_builder.h>

#if defined(WN_SHEIK_NEEDLE_HAVE_UNIT) || defined(FT_SHEIK_FULL_ARTICLES) // the article unit and the fighter unit (its destructor) build the real class; every other unit sees the call-side view below
#include <wn/wn_extend_param_accesser.h>
#ifdef WN_SHEIK_NEEDLE_HAVE_UNIT
#include <wn/zelda/wn_zelda_lighting_bow.h>
#endif
#include <wn/wn_anim_cmd_full_property.h>
#include <wn/wn_inside_event_all_units.h>

struct wnArticleBuildInfo;

// HYPOTHESIS: parameter block of the held needle: one float (the accesser's only table entry).
struct wnSheikNeedleHaveParam {
    float unk0;
};

// HYPOTHESIS: layout of the untouched part of the static article data (as the other articles' data blocks).
struct wnSheikNeedleHaveData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSheikNeedleHaveParam* m_param; // +0x34
};

class wnSheikNeedleHaveParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0> {
public:
    explicit wnSheikNeedleHaveParamAccesser(const wnSheikNeedleHaveParam* param) :
        wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0>(69) {
        m_floats[0] = &param->unk0;
    }
#ifdef WN_ARTICLE_BUILDER_DTOR_OWNER
    virtual ~wnSheikNeedleHaveParamAccesser(); // BYTES: the unit defines it after the module builders' destructors
#else
    virtual ~wnSheikNeedleHaveParamAccesser() { }
#endif
};
static_assert(sizeof(wnSheikNeedleHaveParamAccesser) == 0x2C, "Sheik held needle parameter accesser extent");

// The thrown needle's configuration (wn/sheik/wn_sheik_needle.h) with one motion, no ground or attack collision
// module, a full visibility module, a sound module, two article event work areas, a status module with the uniq
// process vector of four and one status, and the common effect, kinetic and general work modules (from the link map
// names of the builders the unit keeps or calls).
class wnSheikNeedleHaveModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<12, 20, 0, 1, 4, 0, 4, 4, 2, 0, 1, 0, 0, 0, 0, 0, 0, 6, 0, wnAllInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef wnAllInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    // HYPOTHESIS: the map name has one status kind and one status datum; the uniq process vector holds four.
    typedef wnStatusModuleBuildConfig<4, soGeneralWorkBuildConfig<2, 2, 1>, 1, soTransitionModuleBuildConfig<soTypeList<soIntToType<2>, soTypeListNullType> > >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigFullProperty<1, 1, 0, 0, 2, 1, 1, 0, 0, 2, 1, 1, 0, 0, 2, 1, 1, 0, 0, 2> AnimCmdModuleSubBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
#ifdef WN_SHEIK_NEEDLE_HAVE_UNIT
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
};

#ifdef WN_SHEIK_NEEDLE_HAVE_UNIT
template <>
class soModuleAccesserBuilder<wnSheikNeedleHaveModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSheikNeedleHaveModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    __declspec(weak) soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif

class wnSheikNeedleHave : public wnWeaponBuilder<wnSheikNeedleHaveModuleAccesserBuildConfig> {
    const wnSheikNeedleHaveParam* m_param;          // +0x17C4
    wnSheikNeedleHaveParamAccesser m_paramAccesser; // +0x17C8
public:
    wnSheikNeedleHave(s32 articleId, const wnArticleBuildInfo& info, const wnSheikNeedleHaveData* data);
    virtual ~wnSheikNeedleHave() { }
    // HYPOTHESIS: parameter names; the transactor passes the founder, resource and team as for the Pit arrow.
    void activate(int founderTaskId, int resourceId, int team);
};
#else
// HYPOTHESIS: the article data type the class info fetches for kind 69; only passed as a pointer, the
// layout is unreconstructed (mirror of the blaster family data role).
struct wnSheikNeedleHaveData;
struct wnArticleBuildInfo;

// Extent known from the class info createArray allocation (0x17F4); the internal layout and the builder
// chain stay blob-provided until the constructor is reconstructed.
class wnSheikNeedleHave : public Weapon {
    u8 m_storage[0x17F4 - sizeof(Weapon)];
public:
    // The body lives in the module blob; declared so the class info createArray can construct articles.
    wnSheikNeedleHave(s32 articleId, const wnArticleBuildInfo& info, const wnSheikNeedleHaveData* data);
    virtual ~wnSheikNeedleHave();
    // HYPOTHESIS: parameter names; the transactor passes the founder, resource and team as for the Pit arrow.
    void activate(int founderTaskId, int resourceId, int team);
};
#endif
static_assert(sizeof(wnSheikNeedleHave) == 0x17F4, "Sheik held needle article extent");
