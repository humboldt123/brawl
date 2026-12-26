#pragma once

// ft_zelda.cpp builds the real articles; every other unit that includes this keeps the opaque shells.
#ifdef FT_ZELDA_ARTICLES_FULL

// The articles Zelda owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
// Full article types let the fighter own their pools and teardown.
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
// The articles' inside-event builder teardown calls the sora_melee instances of these observer lists (as in
// ft_fox_article_pools.h).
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
// The articles' status builder: the singleton null-array type in the process holder (map names), unlike the fighter's own
// builder in the same unit (ft/builder/ft_builder_status.h).
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class soStatusModuleBuilder<wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> > {
    typedef wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, BC::StatusKindCap>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
    u32 unkEB4; // as in the primary builder
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, BC::StatusKindCap, 1) { }
    soStatusModule* getModule() { return &m_module; }
};
#include <wn/zelda/wn_zelda_dein.h>
#include <wn/zelda/wn_zelda_dein_s.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#include <wn/zelda/wn_zelda_lighting_bow.h>

typedef wnArticleHierarchy<wnZeldaLightingBowArrow, 1, soInstancePoolRoot> ftZeldaLightingBowArrowPool;
typedef wnArticleHierarchy<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool> ftZeldaLightingBowPool;
typedef wnArticleHierarchy<wnZeldaDeinS, 3, ftZeldaLightingBowPool> ftZeldaDeinSPool;
typedef wnArticleHierarchy<wnZeldaDein, 3, ftZeldaDeinSPool> ftZeldaDeinPool;

class ftZeldaArticleMediator : public soArticleMediator {
    ftZeldaDeinPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftZeldaArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftZeldaArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftZeldaArticleMediator, 5> ftZeldaArticleManageModuleBuilder;
static_assert(sizeof(ftZeldaArticleManageModuleBuilder) == 0xFF40, "Zelda article manage builder layout is wrong!");

#else

// The articles Zelda owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
struct wnZeldaDeinData;
struct wnZeldaDeinSData;
struct wnZeldaLightingBowData;
struct wnZeldaLightingBowArrowData;

// Din's Fire (the class is in the REL). Opaque shell: the full class is a weapon builder that cannot coexist with this unit.
class wnZeldaDein : public Weapon {
    u8 m_unreconstructed[0x20D8 - sizeof(Weapon)];
public:
    wnZeldaDein(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaDeinData* data);
    virtual ~wnZeldaDein();
    void activate(int founderTaskId, int team, float lr, const Vec3f* position);
};
static_assert(sizeof(wnZeldaDein) == 0x20D8, "wnZeldaDein layout is wrong!");

// The small Din's Fire (wn/zelda/wn_zelda_dein_s.h). Opaque shell for the same reason.
class wnZeldaDeinS : public Weapon {
    u8 m_unreconstructed[0x1F18 - sizeof(Weapon)];
public:
    wnZeldaDeinS(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaDeinSData* data);
    virtual ~wnZeldaDeinS();
    bool activeArticle(soModuleAccesser* acc);
};
static_assert(sizeof(wnZeldaDeinS) == 0x1F18, "wnZeldaDeinS layout is wrong!");

// The light bow of the Final Smash (the class is in sora_melee).
class wnZeldaLightingBow : public Weapon {
    u8 m_unreconstructed[0x1F28 - sizeof(Weapon)];
public:
    wnZeldaLightingBow(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaLightingBowData* data);
    virtual ~wnZeldaLightingBow();
    void activate(int founderTaskId, int resourceId, int team, int kind);
};
static_assert(sizeof(wnZeldaLightingBow) == 0x1F28, "wnZeldaLightingBow layout is wrong!");

// The light arrow of the Final Smash (the class is in sora_melee).
class wnZeldaLightingBowArrow : public Weapon {
public:
    union {
        u8 m_unreconstructed[0x1F30 - sizeof(Weapon)];
        struct {
            u8 _pad[0x1EF8 - sizeof(Weapon)];
            // HYPOTHESIS: the arrow's data record pointer sits right after the Weapon base state.
            const wnZeldaLightingBowArrowData* m_data;
        };
    };
public:
    wnZeldaLightingBowArrow(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaLightingBowArrowData* data);
    virtual ~wnZeldaLightingBowArrow();
    void activate(int founderTaskId, int resourceId, int team, int kind);
};
static_assert(sizeof(wnZeldaLightingBowArrow) == 0x1F30, "wnZeldaLightingBowArrow layout is wrong!");

typedef wnArticleHierarchy<wnZeldaLightingBowArrow, 1, soInstancePoolRoot> ftZeldaLightingBowArrowPool;
typedef wnArticleHierarchy<wnZeldaLightingBow, 1, ftZeldaLightingBowArrowPool> ftZeldaLightingBowPool;
typedef wnArticleHierarchy<wnZeldaDeinS, 3, ftZeldaLightingBowPool> ftZeldaDeinSPool;
typedef wnArticleHierarchy<wnZeldaDein, 3, ftZeldaDeinSPool> ftZeldaDeinPool;

class ftZeldaArticleMediator : public soArticleMediator {
    ftZeldaDeinPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftZeldaArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftZeldaArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftZeldaArticleMediator, 5> ftZeldaArticleManageModuleBuilder;
static_assert(sizeof(ftZeldaArticleManageModuleBuilder) == 0xFF40, "Zelda article manage builder layout is wrong!");

#endif
