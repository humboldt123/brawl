#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
#include <so/article/so_article_dynamic.h>
#include <types.h>

soArticleDynamicMediator::soArticleDynamicMediator(soArrayVectorAbstract<soArticleDynamicGroup>* groups) :
    soArticleMediator(0), m_current(0), m_groups(groups), m_activateTransactor(0), m_operateTransactor(0),
    m_autoRecycle(false) { }

soArticleDynamicMediator::~soArticleDynamicMediator() { }

void soArticleDynamicMediator::entryRange(s32 groupId, s32 unitId, soArray<soArticle*>* articles) {
    soArticleDynamicGroup* group = findGroup(groupId);
    if (group == 0) {
        group = findFreeGroup();
        if (group != 0) {
            group->setId(groupId);
        } else {
            return;
        }
    }
    if (group->hasUnit(unitId) != true) {
        group->addUnit(unitId, articles);
    }
}

void soArticleDynamicMediator::disposeGroup(s32 groupId) {
    soArticleDynamicGroup* group = findGroup(groupId);
    if (group != 0) {
        group->dispose();
    }
}

soArray<soArticle*>& soArticleDynamicMediator::getArticleArray(s32 groupId, s32 unitId) {
    soArticleDynamicGroup* group = findGroup(groupId);
    if (group == 0) {
        return getNullArray<soArticle*>();
    }
    return group->getArticleArray(unitId);
}

bool soArticleDynamicMediator::hasGroup(s32 groupId) {
    return findGroup(groupId) != 0;
}

void soArticleDynamicMediator::setCurrentGroup(s32 groupId) {
    if (groupId < 0) {
        m_current = 0;
    } else if (m_current == 0 || groupId != m_current->getId()) {
        soArticleDynamicGroup* group = findGroup(groupId);
        if (group != 0) {
            m_current = group;
        }
    }
}

s32 soArticleDynamicMediator::getArrayNum() {
    return m_groups->size();
}

s32 soArticleDynamicMediator::getGroupId(s32 index) {
    return m_groups->at(index).getId();
}

void soArticleDynamicMediator::deactivate() {
    s32 num = m_groups->size();
    for (s32 i = 0; i < num; i++) {
        m_groups->at(i).deactivate();
    }
}

bool soArticleDynamicMediator::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    return true;
}

s32 soArticleDynamicMediator::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    return 0;
}

s32 soArticleDynamicMediator::getGenerateMaxNum(s32 articleId) {
    return 2;
}

soArticle* soArticleDynamicMediator::generate(s32 articleId, soModuleAccesser* acc) {
    if (m_current == 0 || m_activateTransactor == 0) {
        return reinterpret_cast<soArticle*>(g_soArticleNull);
    }
    soArticle* article = m_current->getFreeArticle(articleId, m_autoRecycle);
    if (article == 0) {
        return reinterpret_cast<soArticle*>(g_soArticleNull);
    }
    if (m_activateTransactor->operate(article, acc) == true) {
        return article;
    }
    return reinterpret_cast<soArticle*>(g_soArticleNull);
}

bool soArticleDynamicMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    if (m_current == 0 || m_operateTransactor == 0) {
        return false;
    }
    return m_operateTransactor->operate(article, acc);
}

void soArticleDynamicMediator::setActivateTransactor(soArticleTransactor* transactor) {
    m_activateTransactor = transactor;
}

void soArticleDynamicMediator::setOperateTransactor(soArticleTransactor* transactor) {
    m_operateTransactor = transactor;
}

s32 soArticleDynamicMediator::getMediateNum() {
    return 0;
}

void soArticleDynamicMediator::setAutoRecycle(bool enabled) {
    m_autoRecycle = enabled;
}
