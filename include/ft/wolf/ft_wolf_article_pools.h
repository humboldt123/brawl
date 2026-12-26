#pragma once

// The articles Wolf owns and the mediator that hands them out: the blaster, its bullets (five), the Phantasm afterimages
// (two) and the Landmaster (Final Smash). The pools are chained base first (see include/wn/wn_article_pool.h).
// HYPOTHESIS: the type names below the mediator's (the pool lists, levels and kind info follow the RTTI strings).

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_WOLF_ARTICLE_POOLS
// These observer lists call their shared sora_melee destructors (as in ft_pit_article_pools.h): the articles'
// inside-event builder teardown calls them out of line.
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
// The Blaster's three model observers (the Blaster destructor calls this teardown out of line).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 3> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 3> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
// The Landmaster's larger lists (its weak destructor calls these teardowns out of line too).
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 17> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 17> m_observerList;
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
#endif

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_FOX_LAND_MASTER_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
#include <wn/wolf/wn_wolf_blaster.h>
#include <wn/wolf/wn_wolf_blaster_bullet.h>
#include <wn/wolf/wn_wolf_illusion.h>
#include <wn/fox/wn_fox_land_master.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id (0 blaster,
// 1 bullets, 2 afterimages, 3 Landmaster) over the kind info of Wolf (category 0, its fighter kind).
typedef soKindInfoGeneric<0, Fighter_Wolf> ftWolfArticleKindInfo;
typedef soInstancePoolInfo<wnWolfBlaster, 1, wnInstanceHolder, soIntToType<0> > ftWolfBlasterInfo;
typedef soInstancePoolInfo<wnWolfBlasterBullet, 5, wnInstanceHolder, soIntToType<1> > ftWolfBulletInfo;
typedef soInstancePoolInfo<wnWolfIllusion, 2, wnInstanceHolder, soIntToType<2> > ftWolfIllusionInfo;
typedef soInstancePoolInfo<wnFoxLandMaster, 1, wnInstanceHolder, soIntToType<3> > ftWolfLandMasterInfo;
typedef soTypeList<ftWolfLandMasterInfo, soTypeListNullType> ftWolfArticleList3;
typedef soTypeList<ftWolfIllusionInfo, ftWolfArticleList3> ftWolfArticleList2;
typedef soTypeList<ftWolfBulletInfo, ftWolfArticleList2> ftWolfArticleList1;
typedef soTypeList<ftWolfBlasterInfo, ftWolfArticleList1> ftWolfArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftWolfArticleList3, soInstancePool, soInstancePoolRoot, ftWolfArticleKindInfo, 3> ftWolfLandMasterPool;
typedef soLineHierarchy<ftWolfArticleList2, soInstancePool, soInstancePoolRoot, ftWolfArticleKindInfo, 2> ftWolfIllusionPool;
typedef soLineHierarchy<ftWolfArticleList1, soInstancePool, soInstancePoolRoot, ftWolfArticleKindInfo, 1> ftWolfBulletPool;
typedef soLineHierarchy<ftWolfArticleList, soInstancePool, soInstancePoolRoot, ftWolfArticleKindInfo, 0> ftWolfBlasterPool;
typedef soInstancePool<ftWolfBlasterInfo, ftWolfBulletPool, ftWolfArticleKindInfo, 0> ftWolfBlasterLevel;
typedef soInstancePool<ftWolfBulletInfo, ftWolfIllusionPool, ftWolfArticleKindInfo, 1> ftWolfBulletLevel;
typedef soInstancePool<ftWolfIllusionInfo, ftWolfLandMasterPool, ftWolfArticleKindInfo, 2> ftWolfIllusionLevel;
typedef soInstancePool<ftWolfLandMasterInfo, soInstancePoolRoot, ftWolfArticleKindInfo, 3> ftWolfLandMasterLevel;

// Every article is founded by Wolf.
class ftWolf;
typedef soArticleMediatorAssignmentInfo<ftWolf, soArticleMediatorAssignmentNull> ftWolfArticleAssignment;
typedef soTypeList<ftWolfArticleAssignment, soTypeList<ftWolfArticleAssignment, soTypeList<ftWolfArticleAssignment,
    soTypeList<ftWolfArticleAssignment, soTypeListNullType> > > > ftWolfArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// The Landmaster (wn/fox/wn_fox_land_master.h) defines the class template for its own shell pool; Wolf's mediator is the
// form for his article list. BYTES: it stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftWolfArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftWolfBlasterPool m_pools;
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
typedef soArticleMediatorImpl<ftWolfArticleList, ftWolfArticleAssignmentList, ftWolfArticleKindInfo, soTypeListNullType>
    ftWolfArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftWolfArticleMediator, 5> ftWolfArticleManageModuleBuilder;
static_assert(sizeof(ftWolfArticleManageModuleBuilder) == 0x14CDC, "Wolf article manage builder layout is wrong!");
