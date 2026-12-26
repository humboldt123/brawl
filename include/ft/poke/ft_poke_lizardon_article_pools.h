#pragma once

// The articles PokeLizardon owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_POKELIZARDON_ARTICLE_POOLS // Lizardon's own unit keeps weak copies of its articles' destructors, so it needs the complete classes
// The articles' observer lists call their shared destructors (as in ft_fox_article_pools.h).
#define FT_POKELIZARDON_EVENT_UNIT(Observer, Count)                                                                              \
    template <> class soEventUnitWithWorkArea<Observer, Count> : public soEventUnitImpl<Observer> {                              \
        soInstanceManagerFullPropertyVector<Observer*, Count> m_observerList;                                                    \
    public:                                                                                                                      \
        soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<Observer>(managerId, eventId) { }                  \
        virtual ~soEventUnitWithWorkArea();                                                                                      \
        virtual u32 getObserverNum() const { return m_observerList.size(); }                                                     \
    }
FT_POKELIZARDON_EVENT_UNIT(soStatusEventObserver, 11);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 17);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 18);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 20);
FT_POKELIZARDON_EVENT_UNIT(soLinkEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soLinkEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soCollisionHitEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soCollisionAttackEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soArticleEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soCollisionShieldEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soTurnEventObserver, 7);
FT_POKELIZARDON_EVENT_UNIT(soTurnEventObserver, 8);
#undef FT_POKELIZARDON_EVENT_UNIT

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_POKE_LIZARDON_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
#include <wn/samus/wn_szerosuit_stack_vector.h>
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
#include <wn/poke/wn_poke_lizardon_breath.h>
#include <wn/poke/wn_poke_lizardon_rock.h>
#include <wn/poke/wn_poke_lizardon_rock_stone.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h)
#else
#include <wn/poke/wn_poke_lizardon_breath.h>
#include <wn/poke/wn_poke_lizardon_rock_stone.h>
#endif

class Vec3f;
class wnPokeLizardonRockStone;
struct wnPokeLizardonRockData;
struct wnPokeLizardonRockStoneData;

#ifndef WN_POKE_LIZARDON_ROCK_DEFINED
// The rock of the down special (wn_poke_lizardon_rock). Opaque shell for the same reason.
class wnPokeLizardonRock : public Weapon {
    u8 m_unreconstructed[0x18EC - sizeof(Weapon)];
public:
    wnPokeLizardonRock(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonRockData* data);
    virtual ~wnPokeLizardonRock();
    void shoot(bool unk);
    void activate(u32 founderTaskId, u32 resourceId, int team, const Vec3f& pos, float lr, float unk);
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index);
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc, StageObject* sender, int index);
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData* data, u32 index, int kind,
                                         soModuleAccesser* acc, soCollisionLog* log);
    static bool activeArticle(wnPokeLizardonRockStone* stone, soModuleAccesser* acc);
};
static_assert(sizeof(wnPokeLizardonRock) == 0x18EC, "wnPokeLizardonRock layout is wrong!");
#endif

// The stones the rock breaks into (wn_poke_lizardon_rock_stone). Opaque shell outside its own unit.
#ifndef WN_WEAPON_BUILDER
class wnPokeLizardonRockStone : public Weapon {
    u8 m_unreconstructed[0x16DC - sizeof(Weapon)];
public:
    wnPokeLizardonRockStone(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonRockStoneData* data);
    virtual ~wnPokeLizardonRockStone();
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index);
    // HYPOTHESIS: parameter names and types, from the call in wnPokeLizardonRock::activeArticle.
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float angle, float speed, int life, int variant);
};
static_assert(sizeof(wnPokeLizardonRockStone) == 0x16DC, "wnPokeLizardonRockStone layout is wrong!");
#endif

typedef wnArticleHierarchy<wnPokeLizardonRockStone, 4, soInstancePoolRoot> ftPokeLizardonRockStonePool;
typedef wnArticleHierarchy<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool> ftPokeLizardonRockPool;
typedef wnArticleHierarchy<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool> ftPokeLizardonBreathPool;

class ftPokeLizardonArticleMediator : public soArticleMediator {
    ftPokeLizardonBreathPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPokeLizardonArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPokeLizardonArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftPokeLizardonArticleMediator, 5> ftPokeLizardonArticleManageModuleBuilder;
#ifndef WN_WEAPON_BUILDER
static_assert(sizeof(ftPokeLizardonArticleManageModuleBuilder) == 0xFDF0, "PokeLizardon article manage builder layout is wrong!");
#endif
