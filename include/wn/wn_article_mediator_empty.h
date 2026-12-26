#pragma once

// The article mediator of an article that generates nothing itself: soArticleMediatorImpl over two empty type lists (the
// name and its parameters come from the RTTI string in Din's Fire's unit). It answers every one of the 17 article slots
// with the neutral value. The mediators that own pools are in wn/wn_article_pool.h and wn/wn_article_pool_lazy.h.

#include <so/article/so_article_mediator.h>
#include <so/so_type_list.h>
#include <types.h>
#include <wn/wn_article_pool.h>

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
class soArticleMediatorImpl;

// HYPOTHESIS: the pool hierarchy over an empty type list; it takes one byte in the mediator.
class soInstancePoolHierarchyEmpty { };

template <class KindInfo>
class soArticleMediatorImpl<soTypeListNullType, soTypeListNullType, KindInfo, soTypeListNullType> : public soArticleMediator {
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate() { }
    virtual s32 getMediateNum() { return 0; }
    virtual void setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

private:
    soInstancePoolHierarchyEmpty m_pools;
    bool m_autoRecycle;
};

#define WN_ARTICLE_MEDIATOR_EMPTY soArticleMediatorImpl<soTypeListNullType, soTypeListNullType, KindInfo, soTypeListNullType>

template <class KindInfo>
soArticle* WN_ARTICLE_MEDIATOR_EMPTY::generate(s32 articleId, soModuleAccesser*) {
    switch (articleId) {
    WN_ARTICLE_UNUSED_SLOT(0, wnGetNullArticle())
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class KindInfo>
bool WN_ARTICLE_MEDIATOR_EMPTY::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    WN_ARTICLE_UNUSED_SLOT(0, false)
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(false)
    default: return false;
    }
}

template <class KindInfo>
s32 WN_ARTICLE_MEDIATOR_EMPTY::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    WN_ARTICLE_UNUSED_SLOT(0, 0)
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}

template <class KindInfo>
s32 WN_ARTICLE_MEDIATOR_EMPTY::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    WN_ARTICLE_UNUSED_SLOT(0, 0)
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}

template <class KindInfo>
bool WN_ARTICLE_MEDIATOR_EMPTY::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    WN_ARTICLE_UNUSED_SLOT(0, true)
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(true)
    default: return false;
    }
}

#undef WN_ARTICLE_MEDIATOR_EMPTY
