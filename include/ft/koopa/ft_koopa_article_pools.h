#pragma once

// The articles Koopa owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h). The fighter unit builds the full breath article: its weak destructor chain is emitted there.
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#ifdef FT_KOOPA_ARTICLE_POOLS // the fighter unit: the inside-event builder teardown calls these lists out of line
#include <ft/koopa/ft_koopa_event_units.h>
#endif
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/koopa/wn_koopa_breath.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Koopa> ftKoopaArticleKindInfo;
typedef soInstancePoolInfo<wnKoopaBreath, 6, wnInstanceHolder, soIntToType<0> > ftKoopaBreathInfo;
typedef soTypeList<ftKoopaBreathInfo, soTypeListNullType> ftKoopaArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftKoopaArticleList, soInstancePool, soInstancePoolRoot, ftKoopaArticleKindInfo, 0> ftKoopaBreathPool;
typedef soInstancePool<ftKoopaBreathInfo, soInstancePoolRoot, ftKoopaArticleKindInfo, 0> ftKoopaBreathLevel;

// The founders of the slots, from the RTTI string.
class ftKoopa;
typedef soArticleMediatorAssignmentInfo<ftKoopa, soArticleMediatorAssignmentNull> ftKoopaArticleAssignment;
typedef soTypeList<ftKoopaArticleAssignment, soTypeListNullType > ftKoopaArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftKoopaArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftKoopaBreathPool m_pools;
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
typedef soArticleMediatorImpl<ftKoopaArticleList, ftKoopaArticleAssignmentList, ftKoopaArticleKindInfo, soTypeListNullType>
    ftKoopaArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftKoopaArticleMediator, 5> ftKoopaArticleManageModuleBuilder;
static_assert(sizeof(ftKoopaArticleManageModuleBuilder) == 0xBDFC, "Koopa article manage builder layout is wrong!");
