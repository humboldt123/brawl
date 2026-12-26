#include <so/article/so_article_mediator.h>

soArticleDeactivateChecker::soArticleDeactivateChecker() : m_candidate(NULL) { }

soArticleDeactivateChecker::~soArticleDeactivateChecker() { }

bool soArticleDeactivateChecker::operator()(soArticle* article) {
    if (!article->isActiveArticle())
        return true;
    if (!m_candidate || article->getActiveGlobalFrame() < m_candidate->getActiveGlobalFrame())
        m_candidate = article;
    return false;
}
