#define SO_PRESENTER_CTOR_CHECKED_LOOKUP
#define SO_LOG_EVENT_PRESENTER_FULL
#define SO_ARRAY_VECTOR_NATIVE
#include <so/event/so_log_event_presenter.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <new>
#include <so/so_null.h>

inline soLogEventPresenter::soLogEventPresenter()
    : soEventPresenter<soLogEventObserver>(g_soLogEventManager.m_module.getManageId(), 0, soEventPresenterLocalStore) { }

soLogEventPresenter g_soLogEventPresenter;

void soLogEventPresenter::notifyLogEventCollisionHit(float damage, int attackerTaskId, int defenderId, int unk) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventCollisionHit(damage, attackerTaskId, defenderId, unk);
    }
}

void soLogEventObserver::notifyLogEventCollisionHit(float, int, int, int) { }

void soLogEventPresenter::notifyLogEventGroundDamage(float damage, StageObject* stageObject) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventGroundDamage(damage, stageObject);
    }
}

void soLogEventObserver::notifyLogEventGroundDamage(float, StageObject*) { }

void soLogEventPresenter::notifyLogEventDead(int entryId1, int entryId2, int unk1, int unk2) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventDead(entryId1, entryId2, unk1, unk2);
    }
}

void soLogEventObserver::notifyLogEventDead(int, int, int, int) { }
