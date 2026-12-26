#pragma once

// The articles Captain owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_CAPTAIN_ARTICLE_POOLS
// These observer lists call their shared sora_melee destructors (as in ft_pit_article_pools.h): the inside-event
// builder teardown calls them out of line.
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
#endif

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/captain/wn_captain_blue_falcon.h>
#include <wn/captain/wn_captain_final_bg.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Captain> ftCaptainArticleKindInfo;
typedef soInstancePoolInfo<wnCaptainBlueFalcon, 1, wnInstanceHolder, soIntToType<0> > ftCaptainBlueFalconInfo;
typedef soInstancePoolInfo<wnCaptainFinalBg, 1, wnInstanceHolder, soIntToType<1> > ftCaptainFinalBgInfo;
typedef soTypeList<ftCaptainFinalBgInfo, soTypeListNullType> ftCaptainArticleList1;
typedef soTypeList<ftCaptainBlueFalconInfo, ftCaptainArticleList1> ftCaptainArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftCaptainArticleList1, soInstancePool, soInstancePoolRoot, ftCaptainArticleKindInfo, 1> ftCaptainFinalBgPool;
typedef soLineHierarchy<ftCaptainArticleList, soInstancePool, soInstancePoolRoot, ftCaptainArticleKindInfo, 0> ftCaptainBlueFalconPool;
typedef soInstancePool<ftCaptainBlueFalconInfo, ftCaptainFinalBgPool, ftCaptainArticleKindInfo, 0> ftCaptainBlueFalconLevel;
typedef soInstancePool<ftCaptainFinalBgInfo, soInstancePoolRoot, ftCaptainArticleKindInfo, 1> ftCaptainFinalBgLevel;

// The founders of the slots, from the RTTI string.
class ftCaptain;
typedef soArticleMediatorAssignmentInfo<ftCaptain, soArticleMediatorAssignmentNull> ftCaptainArticleAssignment;
typedef soTypeList<ftCaptainArticleAssignment, soTypeList<ftCaptainArticleAssignment, soTypeListNullType > > ftCaptainArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftCaptainArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftCaptainBlueFalconPool m_pools;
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
typedef soArticleMediatorImpl<ftCaptainArticleList, ftCaptainArticleAssignmentList, ftCaptainArticleKindInfo, soTypeListNullType>
    ftCaptainArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftCaptainArticleMediator, 5> ftCaptainArticleManageModuleBuilder;
static_assert(sizeof(ftCaptainArticleManageModuleBuilder) == 0x4118, "Captain article manage builder layout is wrong!");
