#pragma once

// The articles Luigi owns and the mediator that hands them out: the fireballs (two, shared with Mario) and the Negative Zone
// (one). The pools are chained base first (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec2f;
class Vec3f;
struct wnMarioFireballData;
struct wnLuigiNegativeZoneData;

// The fireball pool uses its imported constructor and destructor; the full
// implementation lives in wn/luigi/wn_luigi_fireball.h.
class wnMarioFireballModuleAccesserBuildConfig;
template <typename T> class wnWeaponBuilder;
template <>
class wnWeaponBuilder<wnMarioFireballModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1F44 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnMarioFireball : public wnWeaponBuilder<wnMarioFireballModuleAccesserBuildConfig> {
public:
    virtual ~wnMarioFireball();
};
class wnLuigiFireball : public wnMarioFireball {
public:
    wnLuigiFireball(s32 articleId, const wnArticleBuildInfo& info, const wnMarioFireballData* data);
    virtual ~wnLuigiFireball();
};
static_assert(sizeof(wnLuigiFireball) == 0x1F44, "Luigi fireball layout is wrong!");

// Negative Zone teardown belongs to the fighter, so its complete type is required.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/luigi/wn_luigi_negative_zone.h>
static_assert(sizeof(wnLuigiNegativeZone) == 0x2090, "Luigi negative zone layout is wrong!");

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Luigi> ftLuigiArticleKindInfo;
typedef soInstancePoolInfo<wnLuigiFireball, 2, wnInstanceHolder, soIntToType<0> > ftLuigiFireballInfo;
typedef soInstancePoolInfo<wnLuigiNegativeZone, 1, wnInstanceHolder, soIntToType<1> > ftLuigiNegativeZoneInfo;
typedef soTypeList<ftLuigiNegativeZoneInfo, soTypeListNullType> ftLuigiArticleList1;
typedef soTypeList<ftLuigiFireballInfo, ftLuigiArticleList1> ftLuigiArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftLuigiArticleList1, soInstancePool, soInstancePoolRoot, ftLuigiArticleKindInfo, 1> ftLuigiNegativeZonePool;
typedef soLineHierarchy<ftLuigiArticleList, soInstancePool, soInstancePoolRoot, ftLuigiArticleKindInfo, 0> ftLuigiFireballPool;
typedef soInstancePool<ftLuigiFireballInfo, ftLuigiNegativeZonePool, ftLuigiArticleKindInfo, 0> ftLuigiFireballLevel;
typedef soInstancePool<ftLuigiNegativeZoneInfo, soInstancePoolRoot, ftLuigiArticleKindInfo, 1> ftLuigiNegativeZoneLevel;

// The founders of the slots, from the RTTI string.
class ftLuigi;
typedef soArticleMediatorAssignmentInfo<ftLuigi, soArticleMediatorAssignmentNull> ftLuigiArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftLuigi, ftLuigi> ftLuigiArticleAssignment1;
typedef soTypeList<ftLuigiArticleAssignment, soTypeList<ftLuigiArticleAssignment1, soTypeListNullType > > ftLuigiArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftLuigiArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftLuigiFireballPool m_pools;
private:
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    // Declared in the order of their code (the vtable order comes from the bases).
    // BYTES, link order: member templates; MWCC emits the pools' weak lookups innermost level first through them.
    template <class Pool>
    bool isGeneratableSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotIsGeneratable<Pool>(this, slot, level);
    }
    template <class Pool>
    s32 getActiveNumSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotActiveNum<Pool, wnArticleSlotCounter>(this, slot, level);
    }
    template <class W>
    bool shootSlot(soArticle* article, const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotShoot<W>(article, slot, level);
    }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftLuigiArticleList, ftLuigiArticleAssignmentList, ftLuigiArticleKindInfo, soTypeListNullType>
    ftLuigiArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftLuigiArticleMediator, 5> ftLuigiArticleManageModuleBuilder;
static_assert(sizeof(ftLuigiArticleManageModuleBuilder) == 0x6000, "Luigi article manage builder layout is wrong!");
