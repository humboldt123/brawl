#include <so/collision/so_collision_shield_event_presenter_reflector.h>
#include <so/collision/so_collision_shield_event_presenter.h>
#include <so/so_module_accesser.h>

class soCollisionShieldEventPresenterReflector : public soCollisionShieldEventPresenter, public soEventPresenter<soCollisionReflectorEventObserver> {
public:
    soCollisionShieldEventPresenterReflector(soModuleAccesser* moduleAccesser);
    virtual ~soCollisionShieldEventPresenterReflector();
    virtual void notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser);
    virtual void notifyEventSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCheck();
};

soCollisionShieldEventPresenterReflector::soCollisionShieldEventPresenterReflector(soModuleAccesser* moduleAccesser) :
    soEventPresenter<soCollisionReflectorEventObserver>(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), 15, soEventPresenterLocalStore) { }

soCollisionShieldEventPresenterReflector::~soCollisionShieldEventPresenterReflector() { }

void soCollisionShieldEventPresenterReflector::notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soCollisionReflectorEventObserver*>* observerList = getObserverList();
    for (int i = 0; i < (int)observerList->size(); i++) {
        observerList->atIndex(i)->notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, lr, moduleAccesser);
    }
}

void soCollisionShieldEventPresenterReflector::notifyEventSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soCollisionReflectorEventObserver*>* observerList = getObserverList();
    for (int i = 0; i < (int)observerList->size(); i++) {
        observerList->atIndex(i)->notifyEventCollisionReflectorSearch(searchModule, collisionLog, groupIndex, moduleAccesser);
    }
}

bool soCollisionShieldEventPresenterReflector::notifyEventCheck() {
    soInstanceManagerFullProperty<soCollisionReflectorEventObserver*>* observerList = getObserverList();
    bool result = false;
    for (int i = 0; i < (int)observerList->size(); i++) {
        if (observerList->atIndex(i)->notifyEventCollisionReflectorCheck() == true) {
            result = true;
        }
    }
    return result;
}

bool soCollisionReflectorEventObserver::notifyEventCollisionReflectorCheck() {
    return false;
}
