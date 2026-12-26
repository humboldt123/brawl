#pragma once

// The article pools of a stage object that owns articles, under the template names of the original (opt-in per unit; the
// invented wnArticle* family of wn/wn_article_pool.h has other names and shorter RTTI strings). The names and parameter
// lists are read from the RTTI name strings of the units that use them (Mario's F.L.U.D.D., Pit's Parthena, the hookshots):
//   soArticleMediatorImpl<soTypeList<soInstancePoolInfo<Article, N, wnInstanceHolder, soIntToType<0>>, soTypeListNullType>,
//     soTypeList<soArticleMediatorAssignmentInfo<Founder, soArticleMediatorAssignmentNull>, soTypeListNullType>,
//     soKindInfoGeneric<2, Kind>, soTypeListNullType>
//   soLineHierarchy<list, soInstancePool, soInstancePoolRoot, soKindInfoGeneric<2, Kind>, 0>
//   soInstancePool<info, soInstancePoolRoot, soKindInfoGeneric<2, Kind>, 0>
//   soInstancePoolSub<soInstancePoolInfo<Article, N, wnInstanceHolder, soIntToType<0>>, soKindInfoGeneric<2, Kind>> (N .. 1)
//   wnInstanceHolder<Article, soKindInfoGeneric<2, Kind>, soIntToType<0>>
// The members of the mediator are out-of-line members of a class template, so the compiler instantiates them after the
// vtable batch of the unit; their switch jump tables then land after the unit's RTTI records, as in the original.
//
// The unit defines FT_POOL_ROOT_NONPOLYMORPHIC, includes <wn/wn_article_pool.h> (the holder and the slot helpers) and the
// builders with soLineHierarchy renamed (ft/builder/ft_builder_transition.h declares a 3-parameter template of that
// name for the transition term pools; both cannot be declared in one unit; see wn_peach_kinopio.cpp).

#include <wn/wn_article_pool.h>

#ifdef WN_ARTICLE_POOL_LAZY_GENERIC_SUBS
// Opt-in, for a unit with the generic kinetic mediator (wn/wn_kinetic_mediator_impl.h; its sub pool template has no
// single-instance form): every sub pool, the last one too, comes from one template over an empty end of the chain. The
// instance lookup is defined outside the class, so its weak copy comes after the mediator's members.
template <class E>
class wnArticlePoolLazyEnd {
    u32 m_terminal;
public:
    wnArticlePoolLazyEnd(soModuleAccesser*) { }
    E* getInstanceAt(s32) { return NULL; }
    template <class Predicate>
    E* find(Predicate&) { return NULL; }
};
template <class Info, class KindInfo, int N>
struct wnArticlePoolLazyPrev {
    typedef soInstancePoolSub<typename Info::PrevInfo, KindInfo> Type;
};
template <class Info, class KindInfo>
struct wnArticlePoolLazyPrev<Info, KindInfo, 1> {
    typedef wnArticlePoolLazyEnd<typename Info::Type> Type;
};
template <class Info, int Kind>
class soInstancePoolSub<Info, soKindInfoGeneric<2, Kind> > {
    typedef soKindInfoGeneric<2, Kind> KindInfo;
    typedef typename Info::Type E;
public:
    virtual ~soInstancePoolSub() WN_ARTICLE_POOL_LAZY_DTOR_ATTR { }
private:
    typename wnArticlePoolLazyPrev<Info, KindInfo, Info::Count>::Type m_next;
    typename Info::template HolderOf<KindInfo>::Type m_holder;
public:
    soInstancePoolSub(soModuleAccesser* acc) : m_next(acc), m_holder(acc) { }
    typename Info::Type* getInstanceAt(s32 index);
    template <class Predicate>
    E* find(Predicate& predicate) {
        if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {
            return m_holder.getEnergy();
        }
        return m_next.find(predicate);
    }
};
template <class Info, int Kind>
typename Info::Type* soInstancePoolSub<Info, soKindInfoGeneric<2, Kind> >::getInstanceAt(s32 index) {
    if (index == Info::Count - 1) {
        return m_holder.getEnergy();
    }
    return m_next.getInstanceAt(index);
}
#elif !defined(WN_ARTICLE_POOL_LAZY_SINGLE_ONLY) // a unit with only single-article pools (WN_ARTICLE_POOL_LAZY_SINGLE below): MWCC
                                        // cannot order the two partial specializations of the sub pool
// The sub pool of N articles: the sub pool of the first N - 1, then the holder of the Nth. Only pools of the article
// kind info soKindInfoGeneric<2, K> match; the kinetic energy pools of the same unit keep the generic templates.
template <class E, int N, template <class, class, class> class H, class Init, int Kind>
class soInstancePoolSub<soInstancePoolInfo<E, N, H, Init>, soKindInfoGeneric<2, Kind> > {
    typedef soKindInfoGeneric<2, Kind> KindInfo;
    typedef soInstancePoolInfo<E, N, H, Init> Info;
public:
#ifdef WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
    // The fighter unit expands the pool teardown into the founder's destructor (Mario's F.L.U.D.D.).
    virtual ~soInstancePoolSub() { }
#elif defined(WN_ARTICLE_POOL_LAZY_DTORS_IN_CLASS)
    virtual ~soInstancePoolSub() WN_ARTICLE_POOL_LAZY_DTOR_ATTR { } // wn/wn_article_pool.h
#else
    virtual ~soInstancePoolSub(); // BYTES: defined out of line under dont_inline by the unit (the pool teardowns call each other)
#endif
private:
    soInstancePoolSub<typename Info::PrevInfo, KindInfo> m_next;
    H<E, KindInfo, Init> m_holder;
public:
    soInstancePoolSub(soModuleAccesser* acc) : m_next(acc), m_holder(acc) { }
    E* getInstanceAt(s32 index) {
        if (index == N - 1) {
            return m_holder.getEnergy();
        }
        return m_next.getInstanceAt(index);
    }
    template <class Predicate>
    E* find(Predicate& predicate) {
        if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {
            return m_holder.getEnergy();
        }
        return m_next.find(predicate);
    }
};

#endif

#ifdef WN_ARTICLE_POOL_LAZY_DTORS_IN_CLASS // wn/wn_article_pool.h
#define WN_ARTICLE_SUB_POOL_LAST_DTOR virtual ~soInstancePoolSub() WN_ARTICLE_POOL_LAZY_DTOR_ATTR { }
#else
#define WN_ARTICLE_SUB_POOL_LAST_DTOR virtual ~soInstancePoolSub();
#endif
// The last sub pool owns only the empty tail word, then its holder. An explicit specialization (WN_ARTICLE_POOL_LAZY), since
// the single-instance sub pool of ft/builder/ft_builder_kinetic.h would match the entry too.
#ifdef WN_ARTICLE_POOL_LAZY_GENERIC_SUBS
#define WN_ARTICLE_SUB_POOL_LAST(Article, Init, KindInfo)
#else
#define WN_ARTICLE_SUB_POOL_LAST(Article, Init, KindInfo)                                                \
    template <>                                                                                           \
    class soInstancePoolSub<soInstancePoolInfo<Article, 1, wnInstanceHolder, Init>, KindInfo> {           \
    public:                                                                                               \
        WN_ARTICLE_SUB_POOL_LAST_DTOR                                                                     \
    private:                                                                                              \
        u32 m_terminal;                                                                                   \
        wnInstanceHolder<Article, KindInfo, Init> m_holder;                                               \
    public:                                                                                               \
        soInstancePoolSub(soModuleAccesser* acc) : m_holder(acc) { }                                      \
        Article* getInstanceAt(s32 index) {                                                               \
            if (index == 0) {                                                                             \
                return m_holder.getEnergy();                                                              \
            }                                                                                             \
            return NULL;                                                                                  \
        }                                                                                                 \
        template <class Predicate>                                                                        \
        Article* find(Predicate& predicate) {                                                             \
            if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {                     \
                return m_holder.getEnergy();                                                              \
            }                                                                                             \
            return NULL;                                                                                  \
        }                                                                                                 \
    };
#endif

// WN_ARTICLE_POOL_LAZY_OWN_POOL (opt-in): a unit built with the generic kinetic mediator (wn/wn_kinetic_mediator_impl.h,
// whose soInstancePool walks energies and has no search) gives the article pool level its own form: the same layout
// (vptr, then the sub pool) with the search of the mediator.
#ifdef WN_ARTICLE_POOL_LAZY_OWN_POOL
template <class E, int N, int K, class Parent, int Index>
class soInstancePool<soInstancePoolInfo<E, N, wnInstanceHolder, soIntToType<0> >, Parent, soKindInfoGeneric<2, K>, Index>
    : public Parent {
public:
    virtual ~soInstancePool() { }
private:
    soInstancePoolSub<soInstancePoolInfo<E, N, wnInstanceHolder, soIntToType<0> >, soKindInfoGeneric<2, K> > m_sub;
public:
    soInstancePool(soModuleAccesser* acc) : Parent(acc), m_sub(acc) { }
    soInstancePoolSub<soInstancePoolInfo<E, N, wnInstanceHolder, soIntToType<0> >, soKindInfoGeneric<2, K> >& getSub() { return m_sub; }
    template <class Predicate, int L>
    E* find(Predicate& predicate, const soIntToType<L>&) { return m_sub.find(predicate); }
};
#endif

// soLineHierarchy<list, Unit, Root, KindInfo, Depth>: only the one-entry list is needed.
// WN_ARTICLE_POOL_LAZY_HIERARCHY: a fighter unit that keeps the array chain's soLineHierarchy (ft/builder/ft_builder_transition.h)
// under that name and only needs the holder teardown of these pools (F.L.U.D.D.'s water holder in Mario's unit) gives this
// level another C++ name there; it emits nothing of the level, so no symbol carries that name.
#ifndef WN_ARTICLE_POOL_LAZY_HIERARCHY
#define WN_ARTICLE_POOL_LAZY_HIERARCHY soLineHierarchy
#endif
template <class TL, template <class, class, class, int> class Unit, class Root, class KindInfo, int Depth>
class WN_ARTICLE_POOL_LAZY_HIERARCHY;
template <class H, template <class, class, class, int> class Unit, class Root, class KindInfo, int Depth>
class WN_ARTICLE_POOL_LAZY_HIERARCHY<soTypeList<H, soTypeListNullType>, Unit, Root, KindInfo, Depth> : public Unit<H, Root, KindInfo, Depth> {
public:
    WN_ARTICLE_POOL_LAZY_HIERARCHY(soModuleAccesser* acc) : Unit<H, Root, KindInfo, Depth>(acc) { }
    ~WN_ARTICLE_POOL_LAZY_HIERARCHY() WN_ARTICLE_POOL_LAZY_DTOR_ATTR { }
};

struct soArticleMediatorAssignmentNull { };
template <class Founder, class ShootAssignment>
struct soArticleMediatorAssignmentInfo {
    typedef Founder FounderType;
};

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
class soArticleMediatorImpl : public soArticleMediator {
public:
    typedef WN_ARTICLE_POOL_LAZY_HIERARCHY<PoolTL, soInstancePool, soInstancePoolRoot, KindInfo, 0> PoolHierarchy;
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() WN_ARTICLE_POOL_LAZY_DTOR_ATTR { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
private:
    typedef typename PoolTL::Head PoolInfo;
    typedef typename PoolInfo::Type Article;
    typedef typename AssignTL::Head::FounderType Founder;
    // HYPOTHESIS: the switch of each virtual hands slot 0 to a member overloaded on two empty soIntToType tags.
    template <int S, int L>
    inline soArticle* generateSlot(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&);
    template <int S, int L>
    inline bool isGeneratableSlot(const soIntToType<S>&, const soIntToType<L>&);
    template <int S, int L>
    inline s32 getActiveNumSlot(const soIntToType<S>&, const soIntToType<L>&);
    PoolHierarchy m_pools;
    bool m_autoRecycle;
};

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline soArticle* soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::generateSlot(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    soArticleDeactivateChecker checker;
    Article* weapon = m_pools.find(checker, soIntToType<0>());
    if (weapon == NULL) {
        weapon = static_cast<Article*>(checker.getCandidate());
        if (weapon == NULL) {
            return wnGetNullArticle();
        }
        weapon->deactivateArticle();
    }
    if (Founder::activeArticle(weapon, acc) == true) {
        return &static_cast<soArticle&>(*weapon);
    }
    return wnGetNullArticle();
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::isGeneratableSlot(const soIntToType<S>&, const soIntToType<L>&) {
    bool allActive;
    s32 i;
    for (i = 0; i < PoolInfo::Count; ++i) {
        if (static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i)).isActiveArticle() == false) {
            allActive = false;
            goto done;
        }
    }
    allActive = true;
done:
    return allActive == false;
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getActiveNumSlot(const soIntToType<S>&, const soIntToType<L>&) {
    wnArticleSlotCounter counter;
    counter.m_isActive = wnArticleIsActive;
    counter.m_activeNum = 0;
    counter.m_inactiveNum = 0;
    for (s32 i = 0; i < PoolInfo::Count; ++i) {
        wnArticleSlotCounter* c = &counter;
        if (c->m_isActive(&static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i))) == true) {
            ++c->m_activeNum;
        } else {
            ++c->m_inactiveNum;
        }
    }
    return counter.m_activeNum;
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return generateSlot(acc, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(false)
    default: return false;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(PoolInfo::Count, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<Article>(article, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(true)
    default: return false;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
void soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::deactivate() {
    for (s32 i = 0; i < PoolInfo::Count; ++i) {
        if (!static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i)).setDeactivateDescendant()) return;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getMediateNum() { return 1; }
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
void soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// WN_ARTICLE_POOL_LAZY_LIST_SIZE (opt-in): the capacity of the module's article and observer lists.
#ifndef WN_ARTICLE_POOL_LAZY_LIST_SIZE
#define WN_ARTICLE_POOL_LAZY_LIST_SIZE 1
#endif
// HYPOTHESIS: source spelling: the config over the mediator and the builder over the config.
template <class Mediator>
class soGenerateArticleManageModuleBuildConfig {
public:
    typedef Mediator MediatorType;
    enum { ArticleCount = WN_ARTICLE_POOL_LAZY_LIST_SIZE };
};
template <class Mediator>
class soSelectInstanceHolder<Mediator, soArticleMediatorNull> {
    Mediator m_mediator;
public:
    soSelectInstanceHolder(soModuleAccesser* acc) : m_mediator(acc) { }
    ~soSelectInstanceHolder() { }
    soArticleMediator* getMediator() { return &m_mediator; }
};
template <class BC>
class soGenerateArticleManageModuleBuilder;
template <class Mediator>
class soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<Mediator> > {
    typedef soGenerateArticleManageModuleBuildConfig<Mediator> BC;
    soArrayVector<soArticle*, BC::ArticleCount> m_articles;
    soArrayVector<soArticleEventObserver, BC::ArticleCount> m_observers;
    soSelectInstanceHolder<Mediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(0), m_observers(BC::ArticleCount, 0), m_mediator(acc),
        m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    ~soGenerateArticleManageModuleBuilder() { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

// One pool of Count articles of the type Article, owned by Founder (kind info <2, Kind>): the mediator, its config and builder.
#define WN_ARTICLE_POOL_LAZY_TYPES(Prefix, Founder)                                                                      \
    typedef soTypeList<Prefix##PoolInfo, soTypeListNullType> Prefix##PoolList;                                           \
    typedef soArticleMediatorImpl<Prefix##PoolList,                                                                      \
        soTypeList<soArticleMediatorAssignmentInfo<Founder, soArticleMediatorAssignmentNull>, soTypeListNullType>,       \
        Prefix##KindInfo, soTypeListNullType> Prefix##Mediator;                                                          \
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<Prefix##Mediator> >            \
        Prefix##ArticleManageModuleBuilder
#define WN_ARTICLE_POOL_LAZY(Prefix, Article, Count, Founder, Kind)                                                      \
    typedef soKindInfoGeneric<2, Kind> Prefix##KindInfo;                                                                 \
    typedef soInstancePoolInfo<Article, Count, wnInstanceHolder, soIntToType<0> > Prefix##PoolInfo;                      \
    WN_ARTICLE_SUB_POOL_LAST(Article, soIntToType<0>, Prefix##KindInfo)                                                  \
    WN_ARTICLE_POOL_LAZY_TYPES(Prefix, Founder)

// A pool of a single article (the hookshots' claw tips): the one sub pool is a partial specialization over the entry for
// this one kind info, so that its members are instantiated lazily (its teardown and lookup are expanded into the pool's).
#define WN_ARTICLE_SUB_POOL_SINGLE(KindInfo)                                                                             \
    template <class E, template <class, class, class> class H, class Init>                                               \
    class soInstancePoolSub<soInstancePoolInfo<E, 1, H, Init>, KindInfo> {                                               \
    public:                                                                                                              \
        virtual ~soInstancePoolSub() { }                                                                                 \
    private:                                                                                                             \
        u32 m_terminal;                                                                                                  \
        H<E, KindInfo, Init> m_holder;                                                                                   \
    public:                                                                                                              \
        soInstancePoolSub(soModuleAccesser* acc) : m_holder(acc) { }                                                     \
        E* getInstanceAt(s32 index) {                                                                                    \
            if (index == 0) {                                                                                            \
                return m_holder.getEnergy();                                                                             \
            }                                                                                                            \
            return NULL;                                                                                                 \
        }                                                                                                                \
        template <class Predicate>                                                                                       \
        E* find(Predicate& predicate) {                                                                                  \
            if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {                                    \
                return m_holder.getEnergy();                                                                             \
            }                                                                                                            \
            return NULL;                                                                                                 \
        }                                                                                                                \
    };
#define WN_ARTICLE_POOL_LAZY_SINGLE(Prefix, Article, Founder, Kind)                                                      \
    typedef soKindInfoGeneric<2, Kind> Prefix##KindInfo;                                                                 \
    typedef soInstancePoolInfo<Article, 1, wnInstanceHolder, soIntToType<0> > Prefix##PoolInfo;                          \
    WN_ARTICLE_SUB_POOL_SINGLE(Prefix##KindInfo)                                                                         \
    WN_ARTICLE_POOL_LAZY_TYPES(Prefix, Founder)
