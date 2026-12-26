#define SO_ARTICLE_DTOR_INLINE // Emit the destructor thunk for the event presenter base.
#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define SO_ARTICLE_EVENT_OBSERVER_ACCESSER
#define SO_ARTICLE_LOG_UNIT
#include <so/article/so_article_mediator.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_log_transactor.h>
#include <gf/gf_task_scheduler.h>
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

// Called by Weapon and BaseItem.
void soArticle::updateLogAttackInfo(u32 teamOwnerId) {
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

void soArticle::updateLogAttackInfo() { }
