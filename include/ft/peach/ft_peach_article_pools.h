#pragma once

// The articles Peach owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
class BaseItem;
class soArticle;

// HYPOTHESIS: the helper of the generic article mediator that creates an item as an article of a slot.
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};
// Full article types let the fighter own their pools and teardown (Kinopio stays an opaque shell, its class is in sora_melee).
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/peach/wn_peach_kassar.h>
#include <wn/peach/wn_peach_kinopio.h>
static_assert(sizeof(wnPeachKassar) == 0x20E4, "wnPeachKassar layout is wrong!");

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id (0 Kassar the
// parasol, 1 Kinopio the Toad) over the kind info of Peach (category 0, her fighter kind).
typedef soKindInfoGeneric<0, Fighter_Peach> ftPeachArticleKindInfo;
typedef soInstancePoolInfo<wnPeachKassar, 1, wnInstanceHolder, soIntToType<0> > ftPeachKassarInfo;
typedef soInstancePoolInfo<wnPeachKinopio, 1, wnInstanceHolder, soIntToType<1> > ftPeachKinopioInfo;
typedef soTypeList<ftPeachKinopioInfo, soTypeListNullType> ftPeachArticleList1;
typedef soTypeList<ftPeachKassarInfo, ftPeachArticleList1> ftPeachArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPeachArticleList1, soInstancePool, soInstancePoolRoot, ftPeachArticleKindInfo, 1> ftPeachKinopioPool;
typedef soLineHierarchy<ftPeachArticleList, soInstancePool, soInstancePoolRoot, ftPeachArticleKindInfo, 0> ftPeachKassarPool;
typedef soInstancePool<ftPeachKassarInfo, ftPeachKinopioPool, ftPeachArticleKindInfo, 0> ftPeachKassarLevel;
typedef soInstancePool<ftPeachKinopioInfo, soInstancePoolRoot, ftPeachArticleKindInfo, 1> ftPeachKinopioLevel;

// Every article is founded by Peach. The third slot is an item (kind 0x56), not a pool.
class ftPeach;
typedef soArticleMediatorAssignmentInfo<ftPeach, soArticleMediatorAssignmentNull> ftPeachArticleAssignment;
typedef soTypeList<ftPeachArticleAssignment, soTypeList<ftPeachArticleAssignment, soTypeList<ftPeachArticleAssignment,
    soTypeListNullType> > > ftPeachArticleAssignmentList;
template <int ItemKind, int Variation> struct soArticleMediatorItemInfo { };
typedef soTypeList<soArticleMediatorItemInfo<0x56, -1>, soTypeListNullType> ftPeachArticleItemList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for Peach's article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPeachArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPeachKassarPool m_pools;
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
typedef soArticleMediatorImpl<ftPeachArticleList, ftPeachArticleAssignmentList, ftPeachArticleKindInfo, ftPeachArticleItemList>
    ftPeachArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftPeachArticleMediator, 5> ftPeachArticleManageModuleBuilder;
static_assert(sizeof(ftPeachArticleManageModuleBuilder) == 0xFEBC, "Peach article manage builder layout is wrong!");
