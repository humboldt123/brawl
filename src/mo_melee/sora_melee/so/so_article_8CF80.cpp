#define SO_ARTICLE_DTOR_INLINE // Emit the destructor thunk for the event presenter base.
#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define SO_ARTICLE_EVENT_OBSERVER_ACCESSER
#define SO_ARTICLE_LOG_UNIT
#include <so/article/so_article_mediator.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_log_transactor.h>
#include <gf/gf_task_scheduler.h>
#include <it/it_manager.h>
#pragma dont_inline reset

void soArticle::changeMotion(int, bool) { }

// StageObject declares the event payload as int*. Both callbacks receive the article module accesser.
void soArticle::setNotifyArticleEventRemove(soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soArticleEventObserver*>* list = getObserverList();
    s32 count = list->size();
    for (s32 i = 0; i < count; ++i) {
        const int& articleId = getArticleId();
        list->atIndex(i)->m_moduleAccesser->getStageObject().notifyArticleEventRemove(
            articleId, static_cast<int*>(static_cast<void*>(moduleAccesser)));
    }
}

void soArticle::setNotifyArticleEventEject(int event, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soArticleEventObserver*>* list = getObserverList();
    s32 count = list->size();
    for (s32 i = 0; i < count; ++i) {
        const int& articleId = getArticleId();
        list->atIndex(i)->m_moduleAccesser->getStageObject().notifyArticleEventEject(
            articleId, event, static_cast<int*>(static_cast<void*>(moduleAccesser)));
    }
}

bool soArticle::setDeactivateDescendant() {
    if (isActiveArticle() == true)
        deactivateArticle();
    else
        deactivateDescendantForce();
    return true;
}

void soArticle::updateLogAttackInfo() { }

// soArticle::updateLogAttackInfo(u32), called by Weapon and BaseItem.
void soArticle::fn_27_8D454(u32 teamOwnerId) {
    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Fighter, teamOwnerId);
    Fighter* fighter = dynamic_cast<Fighter*>(task);
    if (!fighter) {
        setLogAttackInfo(&soLogAttackInfo(0, 0));
        return;
    }
    ftOwner* owner = fighter->getOwner();
    const ftLogActionInfo& action = ftLogActionInfo(owner->getLog().m_logActionInfo);
    if (static_cast<int>(action.unk0) == 2) {
        soLogAttackInfo info(soExternalValueAccesser::getWorkInt(fighter, 0x10000035), action.unk4);
        setLogAttackInfo(&info);
        setAttackPowerMulPattern(owner->getLog().m_logPatternModule.getPowerMul(info));
    }
}

soLogAttackInfo::~soLogAttackInfo() { }

void soArticle::intrudeLogAttackInfo(u32 teamOwnerId, int actionId) {
    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Fighter, teamOwnerId);
    Fighter* fighter = dynamic_cast<Fighter*>(task);
    if (!fighter) {
        setLogAttackInfo(&soLogAttackInfo(0, 0));
        return;
    }
    ftOwner* owner = fighter->getOwner();
    soLogAttackInfo info(ftLogTransactor::intrudeLogAttackInfo(actionId, teamOwnerId, owner), actionId);
    setLogAttackInfo(&info);
    setAttackPowerMulPattern(owner->getLog().m_logPatternModule.getPowerMul(info));
}

// HYPOTHESIS: two unused eight-byte tag objects, (0xff, 0) and (0xff, 1), built by this unit's static initializer.
struct soArticleHelperTag {
    int unk0;
    int unk4;
    soArticleHelperTag(int a, int b) : unk0(a), unk4(b) { }
};
static soArticleHelperTag s_helperTag0(0xff, 0);
static soArticleHelperTag s_helperTag1(0xff, 1);

// Declarations shared by the fighter article pools.
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};

BaseItem* soArticleMediatorHelper::createItem(int itemKind, int articleId, int ownerTaskId) {
    BaseItem* item = itManager::getInstance()->createItem(static_cast<itKind>(itemKind), 0, ownerTaskId, NULL, 0, 0xffff, 0, 0xffff);
    if (!item)
        return NULL;
    item->setArticleId(articleId);
    return item;
}

void BaseItem::setArticleId(int articleId) { m_articleId = articleId; }

soArticle* soArticleMediatorHelper::castArticle(BaseItem* item) {
    return &static_cast<soArticle&>(*item);
}

soArticleDeactivateChecker::soArticleDeactivateChecker() : m_candidate(NULL) { }
soArticleDeactivateChecker::~soArticleDeactivateChecker() { }

bool soArticleDeactivateChecker::operator()(soArticle* article) {
    if (!article->isActiveArticle())
        return true;
    if (!m_candidate || article->getActiveGlobalFrame() < m_candidate->getActiveGlobalFrame())
        m_candidate = article;
    return false;
}
