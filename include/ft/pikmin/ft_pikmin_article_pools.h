#pragma once

// The articles Pikmin owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_PIKMIN_FULL_ARTICLES
// Full article types let the fighter own their pools and teardown .
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_PIKMIN_FULL_BUILDER
#define WN_PIKMIN_ANIMCMD_INLINE_DTOR
#include <wn/wn_module_accesser_builder.h>
// The event units of the Pikmin and End of Day articles are sora_melee instances (declared only, as in ft_captain_article_pools.h).
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 32> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 18> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 18> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 33> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 33> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soCollisionAttackEventObserver, 5> : public soEventUnitImpl<soCollisionAttackEventObserver> {
    soInstanceManagerFullPropertyVector<soCollisionAttackEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soCollisionAttackEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/pikmin/wn_pikmin_dolfin.h>
#include <wn/pikmin/wn_pikmin_pikmin.h>
#include <wn/pikmin/wn_pikmin_chain.h>
#else
class Vec3f;
struct wnPikminPikminData;
struct wnPikminDolfinData;
struct wnPikminChainData;

// Olimar's Pikmin (wn/pikmin/wn_pikmin_pikmin.h). Opaque shell: the full class is a weapon builder that cannot coexist with this unit.
class wnPikminPikmin : public Weapon {
    u8 m_unreconstructed[0x3344 - sizeof(Weapon)];
public:
    wnPikminPikmin(s32 articleId, const wnArticleBuildInfo& info, const wnPikminPikminData* data);
    virtual ~wnPikminPikmin();
    void activate(float lr, int variation, Vec3f* pos, int founderTaskId, int resourceId, int team, int initStatus,
                  float pullOutMotionRate, bool pullOut, int ownerTeam, float attackPowerMulScale);
    void onStatusFlag(u32 flag);
};
static_assert(sizeof(wnPikminPikmin) == 0x3344, "wnPikminPikmin layout is wrong!");

// The End of Day article (wn/pikmin/wn_pikmin_dolfin.h). Opaque shell for the same reason.
class wnPikminDolfin : public Weapon {
    u8 m_unreconstructed[0x2428 - sizeof(Weapon)];
public:
    wnPikminDolfin(s32 articleId, const wnArticleBuildInfo& info, const wnPikminDolfinData* data);
    virtual ~wnPikminDolfin();
    void activate(int founderTaskId, int kind, int team, Vec3f* pos);
};
static_assert(sizeof(wnPikminDolfin) == 0x2428, "wnPikminDolfin layout is wrong!");

// The Pikmin Chain (wn/pikmin/wn_pikmin_chain.h). Opaque shell for the same reason.
class wnPikminChain : public Weapon {
    u8 m_unreconstructed[0x1F40 - sizeof(Weapon)];
public:
    wnPikminChain(s32 articleId, const wnArticleBuildInfo& info, const wnPikminChainData* data);
    virtual ~wnPikminChain();
    void activate(int founderTaskId, int kind, int team, float lr, bool unk, int pikminNum);
};
static_assert(sizeof(wnPikminChain) == 0x1F40, "wnPikminChain layout is wrong!");

#endif

typedef wnArticleHierarchy<wnPikminChain, 1, soInstancePoolRoot> ftPikminChainPool;
typedef wnArticleHierarchy<wnPikminDolfin, 1, ftPikminChainPool> ftPikminDolfinPool;
typedef wnArticleHierarchy<wnPikminPikmin, 6, ftPikminDolfinPool> ftPikminPikminPool;

class ftPikminArticleMediator : public soArticleMediator {
    ftPikminPikminPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPikminArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPikminArticleMediator();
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
FT_DOL_ARRAY_VECTOR(soArticle*, 10);

typedef wnArticleManageModuleBuilder<ftPikminArticleMediator, 10> ftPikminArticleManageModuleBuilder;
static_assert(sizeof(ftPikminArticleManageModuleBuilder) == 0x17878, "Pikmin article manage builder layout is wrong!");
