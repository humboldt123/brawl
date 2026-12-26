#include <so/collision/so_collision_shield_event_presenter_absorber.h>
#include <so/collision/so_collision_shield_event_presenter.h>
#include <so/so_module_accesser.h>

class soCollisionShieldEventPresenterAbsorber : public soCollisionShieldEventPresenter, public soEventPresenter<soCollisionAbsorberEventObserver> {
public:
    soCollisionShieldEventPresenterAbsorber(soModuleAccesser* moduleAccesser);
    virtual ~soCollisionShieldEventPresenterAbsorber();
    virtual void notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCheck();
};

soCollisionShieldEventPresenterAbsorber::soCollisionShieldEventPresenterAbsorber(soModuleAccesser* moduleAccesser) :
    soEventPresenter<soCollisionAbsorberEventObserver>(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), 16, soEventPresenterLocalStore) { }

soCollisionShieldEventPresenterAbsorber::~soCollisionShieldEventPresenterAbsorber() { }

void soCollisionShieldEventPresenterAbsorber::notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soCollisionAbsorberEventObserver*>* observerList = getObserverList();
    for (int i = 0; i < (int)observerList->size(); i++) {
        observerList->atIndex(i)->notifyEventCollisionAbsorber(attackModule, power, collisionLog, groupIndex, posX, lr, moduleAccesser);
    }
}

bool soCollisionShieldEventPresenterAbsorber::notifyEventCheck() {
    soInstanceManagerFullProperty<soCollisionAbsorberEventObserver*>* observerList = getObserverList();
    bool result = false;
    for (int i = 0; i < (int)observerList->size(); i++) {
        if (observerList->atIndex(i)->notifyEventCollisionAbsorberCheck() == true) {
            result = true;
        }
    }
    return result;
}

bool soCollisionAbsorberEventObserver::notifyEventCollisionAbsorberCheck() {
    return false;
}
