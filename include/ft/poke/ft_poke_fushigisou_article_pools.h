#pragma once

// The articles PokeFushigisou owns (Razor Leaf, Bullet Seed and the Vine Whip / tether vine) and the mediator that hands
// them out. The pools are chained base first (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The articles' observer lists call their shared destructors (as in ft_fox_article_pools.h).
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 10> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 10> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 18> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 18> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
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
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 1> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 1> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soCollisionShieldEventObserver, 1> : public soEventUnitImpl<soCollisionShieldEventObserver> {
    soInstanceManagerFullPropertyVector<soCollisionShieldEventObserver*, 1> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soCollisionShieldEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soTurnEventObserver, 6> : public soEventUnitImpl<soTurnEventObserver> {
    soInstanceManagerFullPropertyVector<soTurnEventObserver*, 6> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soTurnEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};

// The complete article types, because this unit keeps weak copies of their teardowns.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_ANIM_CMD_UNIQ_STACK_OF_UNIT0
#define FT_ROT_ENERGY_DTOR_OUT_OF_LINE
#define WN_POKE_FUSHIGISOU_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1); // the seed's one-entry node list is a sora_melee instance
#include <wn/poke/wn_poke_fushigisou_leaf_cutter.h>
#include <wn/poke/wn_poke_fushigisou_seed.h>
#include <wn/poke/wn_poke_fushigisou_vine.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h)
static_assert(sizeof(wnPokeFushigisouLeafCutter) == 0x1700, "wnPokeFushigisouLeafCutter extent is wrong!");
static_assert(sizeof(wnPokeFushigisouVine) == 0x1F7C, "wnPokeFushigisouVine extent is wrong!");

typedef wnArticleHierarchy<wnPokeFushigisouVine, 1, soInstancePoolRoot> ftPokeFushigisouVinePool;
typedef wnArticleHierarchy<wnPokeFushigisouSeed, 3, ftPokeFushigisouVinePool> ftPokeFushigisouSeedPool;
typedef wnArticleHierarchy<wnPokeFushigisouLeafCutter, 2, ftPokeFushigisouSeedPool> ftPokeFushigisouLeafCutterPool;

class ftPokeFushigisouArticleMediator : public soArticleMediator {
    ftPokeFushigisouLeafCutterPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPokeFushigisouArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPokeFushigisouArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftPokeFushigisouArticleMediator, 5> ftPokeFushigisouArticleManageModuleBuilder;
static_assert(sizeof(ftPokeFushigisouArticleManageModuleBuilder) == 0x9278, "PokeFushigisou article manage builder layout is wrong!");
