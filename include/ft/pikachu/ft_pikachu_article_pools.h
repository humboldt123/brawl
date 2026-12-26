#pragma once

// The articles Pikachu owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
class ftPikachu;
class soCollisionAttackModule;
struct wnPikachuThunderJoltData;
struct wnPikachuCloudData;
struct wnPikachuThunderData;

// The Thunder Jolt (the class is in the REL). Opaque shell: the full class is a weapon builder that cannot coexist with this unit.
class wnPikachuThunderJolt : public Weapon {
    u8 m_unreconstructed[0x1F94 - sizeof(Weapon)];
public:
    wnPikachuThunderJolt(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJoltData* data);
    virtual ~wnPikachuThunderJolt();
};
static_assert(sizeof(wnPikachuThunderJolt) == 0x1F94, "wnPikachuThunderJolt layout is wrong!");

#ifdef WN_PIKACHU_CLOUD_UNIT
// The cloud's own unit (src/mo_fighter/ft_pikachu/wn_pikachu_cloud.cpp) defines the cloud and the thunder bolt it owns.
#include <wn/pikachu/wn_pikachu_cloud.h>
#else
// The Thunder cloud (the class is in the REL). Opaque shell for the same reason.
class wnPikachuCloud : public Weapon {
    u8 m_unreconstructed[0xA5FC - sizeof(Weapon)];
public:
    wnPikachuCloud(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuCloudData* data);
    virtual ~wnPikachuCloud();
    // Called by the Thunder status processes (names from the module map, signatures are HYPOTHESES).
    void activate(int founderTaskId, int team, const Vec3f* position, int etcResId, ftPikachu* owner);
    bool thunder_hitcheck(Vec3f* position);
    void deactive_thunder(int thunder);
    void ref_log_group(soCollisionAttackModule* attack);
    void unref_log_group(soCollisionAttackModule* attack);
    void set_pikachu_pos(float y);
    // Called by the bolts (wn_pikachu_thunder.cpp); signatures are HYPOTHESES.
    void change_head_thunder(class wnPikachuThunder* next);
    void notify_reflect(int taskId, int team);
    bool isDropGround();
    void call_pikachu_hit_effect();
    void call_ground_hit_effect(Vec3f* position);
};
static_assert(sizeof(wnPikachuCloud) == 0xA5FC, "wnPikachuCloud layout is wrong!");

#endif // WN_PIKACHU_CLOUD_UNIT

#ifndef WN_PIKACHU_THUNDER_UNIT // the bolt's own unit defines the full class (wn/pikachu/wn_pikachu_thunder.h)
#ifndef WN_PIKACHU_CLOUD_UNIT // the cloud header declares the bolt it owns
// The Thunder bolt (the class is in sora_melee). Opaque shell for the same reason.
class wnPikachuThunder : public Weapon {
    u8 m_unreconstructed[0x1FC4 - sizeof(Weapon)];
public:
    wnPikachuThunder(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderData* data);
    virtual ~wnPikachuThunder();
    bool activeArticle(soModuleAccesser* acc);
};
static_assert(sizeof(wnPikachuThunder) == 0x1FC4, "wnPikachuThunder layout is wrong!");
#endif

// The fighter owns the vortex teardown and needs its complete type.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#ifdef FT_PIKACHU_ARTICLE_POOLS
// The fighter unit calls the teardowns of the one-command builders (bolts, jolts, cloud) and defines them at its end. The
// vortex has three commands and motions, and its own teardown expands them.
template <>
wnAnimCmdModuleSubBuilder<wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> >::
    ~wnAnimCmdModuleSubBuilder();
template <class BC>
inline wnAnimCmdModuleSubBuilder<BC>::~wnAnimCmdModuleSubBuilder() { }
// Same members as the general builder of wn_module_accesser_builder.h, whose teardown is never expanded in this unit.
template <>
class soMotionModuleBuilder<soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > > {
    soTransitionModuleBuilder<soTransitionModuleBuildConfig<wnMotionTransitionTypeList> > m_transitionBuilder;
    soSingletonHolder<soArrayNull<soPartialAnim> > m_partialAnims;
    soSingletonHolder<soArrayNull<soOtherAnim> > m_otherAnims;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soSingletonHolder<soArrayNull<u32> > m_u32s;
    soArrayContractibleTable<soMotionDataConst> m_motionData;
    soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> m_cache;
    soMotionModuleImpl m_module;
public:
    ~soMotionModuleBuilder() { }
};
inline soParamAccesser::~soParamAccesser() { }
#endif
#include <wn/pikachu/wn_pikachu_vortex.h>
static_assert(sizeof(wnPikachuVortex) == 0x1FC8, "wnPikachuVortex layout is wrong!");

typedef wnArticleHierarchy<wnPikachuThunder, 3, soInstancePoolRoot> ftPikachuThunderPool;
typedef wnArticleHierarchy<wnPikachuVortex, 1, ftPikachuThunderPool> ftPikachuVortexPool;
typedef wnArticleHierarchy<wnPikachuCloud, 2, ftPikachuVortexPool> ftPikachuCloudPool;
typedef wnArticleHierarchy<wnPikachuThunderJolt, 3, ftPikachuCloudPool> ftPikachuThunderJoltPool;

class ftPikachuArticleMediator : public soArticleMediator {
    ftPikachuThunderJoltPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPikachuArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPikachuArticleMediator();
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
};

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftPikachuArticleMediator, 5> ftPikachuArticleManageModuleBuilder;
#ifndef WN_PIKACHU_CLOUD_UNIT
static_assert(sizeof(ftPikachuArticleManageModuleBuilder) == 0x22AE8, "Pikachu article manage builder layout is wrong!");
#endif
#endif // WN_PIKACHU_THUNDER_UNIT
