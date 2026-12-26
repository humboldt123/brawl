#pragma once

// The articles Samus owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
#include <ft/samus/ft_samus_event_units.h>

// The G beam: the full article (generic builder), because the fighter module keeps a weak copy of its destructor chain.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
// The beam's status process list and two-entry interpreter stacks are sora_melee vectors.
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 9);
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 2);
#pragma dont_inline off
#pragma dont_inline off

// The articles' call-side views (their classes and destructors live in sora_melee).
#include <wn/samus/wn_samus_cshot.h>
#include <wn/samus/wn_samus_bomb.h>
#include <wn/samus/wn_samus_missile.h>
#include <wn/samus/wn_samus_supermissile.h>
#include <wn/samus/wn_samus_laser.h>
#include <wn/samus/wn_samus_laser2.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
struct wnSamusGunData;

// The gun (sora_melee). Opaque shell: wn/samus/wn_samus_gun.h has no call-side view yet.
// The weapon builder base is a class of its own: the casts to the article emit the type information of the whole chain.
class wnSamusGunModuleAccesserBuildConfig;
template <typename T> class wnWeaponBuilder;
template <>
class wnWeaponBuilder<wnSamusGunModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1834 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnSamusGun : public wnWeaponBuilder<wnSamusGunModuleAccesserBuildConfig> {
public:
    wnSamusGun(s32 articleId, const wnArticleBuildInfo& info, const wnSamusGunData* data);
    virtual ~wnSamusGun();
    void activate(int founderTaskId, int unk1, int unk2, int unk3, int unk4, int team);
};
static_assert(sizeof(wnSamusGun) == 0x1834, "wnSamusGun layout is wrong!");

#include <wn/samus/wn_samus_gbeam.h>
#pragma dont_inline off

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Samus> ftSamusArticleKindInfo;
typedef soInstancePoolInfo<wnSamusCShot, 4, wnInstanceHolder, soIntToType<0> > ftSamusCShotInfo;
typedef soInstancePoolInfo<wnSamusBomb, 3, wnInstanceHolder, soIntToType<1> > ftSamusBombInfo;
typedef soInstancePoolInfo<wnSamusMissile, 3, wnInstanceHolder, soIntToType<2> > ftSamusMissileInfo;
typedef soInstancePoolInfo<wnSamusLaser, 1, wnInstanceHolder, soIntToType<3> > ftSamusLaserInfo;
typedef soInstancePoolInfo<wnSamusLaser2, 4, wnInstanceHolder, soIntToType<4> > ftSamusLaser2Info;
typedef soInstancePoolInfo<wnSamusGun, 1, wnInstanceHolder, soIntToType<5> > ftSamusGunInfo;
typedef soInstancePoolInfo<wnSamusSuperMissile, 2, wnInstanceHolder, soIntToType<6> > ftSamusSuperMissileInfo;
typedef soInstancePoolInfo<wnSamusGBeam, 1, wnInstanceHolder, soIntToType<7> > ftSamusGBeamInfo;
typedef soTypeList<ftSamusGBeamInfo, soTypeListNullType> ftSamusArticleList7;
typedef soTypeList<ftSamusSuperMissileInfo, ftSamusArticleList7> ftSamusArticleList6;
typedef soTypeList<ftSamusGunInfo, ftSamusArticleList6> ftSamusArticleList5;
typedef soTypeList<ftSamusLaser2Info, ftSamusArticleList5> ftSamusArticleList4;
typedef soTypeList<ftSamusLaserInfo, ftSamusArticleList4> ftSamusArticleList3;
typedef soTypeList<ftSamusMissileInfo, ftSamusArticleList3> ftSamusArticleList2;
typedef soTypeList<ftSamusBombInfo, ftSamusArticleList2> ftSamusArticleList1;
typedef soTypeList<ftSamusCShotInfo, ftSamusArticleList1> ftSamusArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftSamusArticleList7, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 7> ftSamusGBeamPool;
typedef soLineHierarchy<ftSamusArticleList6, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 6> ftSamusSuperMissilePool;
typedef soLineHierarchy<ftSamusArticleList5, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 5> ftSamusGunPool;
typedef soLineHierarchy<ftSamusArticleList4, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 4> ftSamusLaser2Pool;
typedef soLineHierarchy<ftSamusArticleList3, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 3> ftSamusLaserPool;
typedef soLineHierarchy<ftSamusArticleList2, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 2> ftSamusMissilePool;
typedef soLineHierarchy<ftSamusArticleList1, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 1> ftSamusBombPool;
typedef soLineHierarchy<ftSamusArticleList, soInstancePool, soInstancePoolRoot, ftSamusArticleKindInfo, 0> ftSamusCShotPool;
typedef soInstancePool<ftSamusCShotInfo, ftSamusBombPool, ftSamusArticleKindInfo, 0> ftSamusCShotLevel;
typedef soInstancePool<ftSamusBombInfo, ftSamusMissilePool, ftSamusArticleKindInfo, 1> ftSamusBombLevel;
typedef soInstancePool<ftSamusMissileInfo, ftSamusLaserPool, ftSamusArticleKindInfo, 2> ftSamusMissileLevel;
typedef soInstancePool<ftSamusLaserInfo, ftSamusLaser2Pool, ftSamusArticleKindInfo, 3> ftSamusLaserLevel;
typedef soInstancePool<ftSamusLaser2Info, ftSamusGunPool, ftSamusArticleKindInfo, 4> ftSamusLaser2Level;
typedef soInstancePool<ftSamusGunInfo, ftSamusSuperMissilePool, ftSamusArticleKindInfo, 5> ftSamusGunLevel;
typedef soInstancePool<ftSamusSuperMissileInfo, ftSamusGBeamPool, ftSamusArticleKindInfo, 6> ftSamusSuperMissileLevel;
typedef soInstancePool<ftSamusGBeamInfo, soInstancePoolRoot, ftSamusArticleKindInfo, 7> ftSamusGBeamLevel;

// The founders of the slots, from the RTTI string.
class ftSamus;
typedef soArticleMediatorAssignmentInfo<ftSamus, ftSamus> ftSamusArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftSamus, soArticleMediatorAssignmentNull> ftSamusArticleAssignment1;
typedef soTypeList<ftSamusArticleAssignment, soTypeList<ftSamusArticleAssignment, soTypeList<ftSamusArticleAssignment,
    soTypeList<ftSamusArticleAssignment, soTypeList<ftSamusArticleAssignment, soTypeList<ftSamusArticleAssignment1,
    soTypeList<ftSamusArticleAssignment, soTypeList<ftSamusArticleAssignment1, soTypeListNullType > > > > > > > > ftSamusArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftSamusArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftSamusCShotPool m_pools;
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
typedef soArticleMediatorImpl<ftSamusArticleList, ftSamusArticleAssignmentList, ftSamusArticleKindInfo, soTypeListNullType>
    ftSamusArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 10);

typedef wnArticleManageModuleBuilder<ftSamusArticleMediator, 10> ftSamusArticleManageModuleBuilder;
static_assert(sizeof(ftSamusArticleManageModuleBuilder) == 0x1D7D4, "Samus article manage builder layout is wrong!");
