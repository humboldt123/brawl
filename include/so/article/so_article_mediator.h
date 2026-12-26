#pragma once

// SO_ARTICLE_MEDIATOR_FORWARD_DECLS (opt-in): the mediator interface only names the article and the accesser. BYTES: link
// order, a unit whose weak mediator classes are seen before the classes so_article.h pulls in (Pikmin article).
#ifdef SO_ARTICLE_MEDIATOR_FORWARD_DECLS
#include <StaticAssert.h>
#include <types.h>
class soArticle;
class soModuleAccesser;
#else
#include <so/article/so_article.h>
#endif

// Shared checker preserves the inactive/oldest-active selection policy.
class soArticleDeactivateChecker {
    soArticle* m_candidate;
public:
    soArticleDeactivateChecker();
    ~soArticleDeactivateChecker();
    bool operator()(soArticle* article);
    soArticle* getCandidate() const { return m_candidate; }
};
static_assert(sizeof(soArticleDeactivateChecker) == 4, "Article checker is wrong!");
// The shared null article has a 0x24-byte implementation; only its address is used.
#ifndef SO_NULL_UNIT
extern u8 g_soArticleNull[0x24];
#endif

class soArticleGenerator {
public:
    virtual ~soArticleGenerator() { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc) = 0;
};
class soArticleOperator {
public:
    virtual ~soArticleOperator() { }
    virtual bool shoot(soModuleAccesser* acc, soArticle* article) = 0;
};
class soArticleMediator : public soArticleGenerator, public soArticleOperator {
public:
    soArticleMediator(soModuleAccesser*) { }
#ifdef FT_LINK_ORDER
    // BYTES: FT_LINK_ORDER (opt-in, fighter main units): a weak copy inside the builder's destructor tree, called out of line.
    virtual ~soArticleMediator() __attribute__((never_inline)) { }
#elif defined(FT_ARTICLE_MEDIATOR_DTOR_INLINE)
    // Opt-in: this unit inlines the empty base and the next teardown is soEventUnit's.
    virtual ~soArticleMediator() { }
#else
    virtual ~soArticleMediator();
#endif
    virtual void deactivate() = 0;
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId) = 0;
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId) = 0;
    virtual s32 getGenerateMaxNum(s32 articleId) = 0;
    virtual s32 getMediateNum() = 0;
    virtual void setAutoRecycle(bool enabled) = 0;
#if !defined(FT_LINK_ORDER) && !defined(SO_NULL_UNIT) // BYTES: the weak vtable of the fighter units ends at setAutoRecycle; shoot is only the operator's
    virtual bool shoot(soModuleAccesser* acc, soArticle* article) = 0;
#endif
};

