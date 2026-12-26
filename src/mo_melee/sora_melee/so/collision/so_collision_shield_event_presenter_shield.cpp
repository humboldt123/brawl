#include <so/collision/so_collision_shield_event_presenter_shield.h>
#include <so/collision/so_collision_shield_event_presenter.h>
#include <so/so_module_accesser.h>

class soCollisionShieldEventPresenterShield : public soCollisionShieldEventPresenter, public soEventPresenter<soCollisionShieldEventObserver> {
public:
    soCollisionShieldEventPresenterShield(soModuleAccesser* moduleAccesser);
    virtual ~soCollisionShieldEventPresenterShield();
    virtual void notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser);
    virtual void notifyEventSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCheck();
};

soCollisionShieldEventPresenterShield::soCollisionShieldEventPresenterShield(soModuleAccesser* moduleAccesser) :
    soEventPresenter<soCollisionShieldEventObserver>(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), 14, soEventPresenterLocalStore) { }

soCollisionShieldEventPresenterShield::~soCollisionShieldEventPresenterShield() { }

void soCollisionShieldEventPresenterShield::notifyEventHit(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float lr, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soCollisionShieldEventObserver*>* observerList = getObserverList();
    for (int i = 0; i < (int)observerList->size(); i++) {
        observerList->atIndex(i)->notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, lr, moduleAccesser);
    }
}

void soCollisionShieldEventPresenterShield::notifyEventSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soCollisionShieldEventObserver*>* observerList = getObserverList();
    for (int i = 0; i < (int)observerList->size(); i++) {
        observerList->atIndex(i)->notifyEventCollisionShieldSearch(searchModule, collisionLog, groupIndex, moduleAccesser);
    }
}

bool soCollisionShieldEventPresenterShield::notifyEventCheck() {
    soInstanceManagerFullProperty<soCollisionShieldEventObserver*>* observerList = getObserverList();
    bool result = false;
    for (int i = 0; i < (int)observerList->size(); i++) {
        if (observerList->atIndex(i)->notifyEventCollisionShieldCheck() == true) {
            result = true;
        }
    }
    return result;
}

bool soCollisionShieldEventObserver::notifyEventCollisionShieldCheck() {
    return false;
}
