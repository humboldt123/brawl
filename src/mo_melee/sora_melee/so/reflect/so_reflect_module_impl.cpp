// BYTES: the interface's RTTI base list has no soNull, its destructor is a weak copy of this unit, the other slots of
// its vtable are null, and isCountMax takes the module accesser.
#define SO_NULL_BASE_PRIVATE
#define SO_REFLECT_DTOR_INLINE
#define SO_REFLECT_COUNT_MAX
#define SO_MODULE_PURE
// The shield module's float getters, called below.
#define SO_SHIELD_NATIVE
// MATCH-ONLY: keeps the original local order of the checks in soEventObserver::addObserverSub.
#define SO_EVENT_OBSERVER_CHECK_ORDER
// BYTES: the observers' notify slots are null in the vtables this unit emits.
#define SO_OBSERVER_PURE
// BYTES: the observer template's virtual members are defined below the class, so their instances come after the unit's
// own functions.
#define SO_EVENT_OBSERVER_DTOR_EXTERN
#define SO_EFFECT_OBSERVER_ADD_EXTERN
#define SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR
#include <so/reflect/so_reflect_module_impl.h>
#include <gf/gf_task.h>
#include <gf/gf_task_scheduler.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/collision/so_collision_search_module_impl.h>
#include <so/collision/so_collision_shield_module_impl.h>
#include <so/event/so_event_system.h>
#include <so/so_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/stageobject.h>
#include <so/stop/so_stop_module_impl.h>
#include <types.h>

soReflectModuleImpl::soReflectModuleImpl(soModuleAccesser* moduleAccesser, int kind) :
    soCollisionAttackEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    soCollisionSearchEventObserver(kind != 0 ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, (s8)-1),
    m_taskId(-1),
    m_team(-1),
    m_attackMul(1.0f),
    m_speedMul(1.0f),
    m_lifeMul(0.0f),
    m_noSpeedMul(false) { }

soReflectModuleImpl::~soReflectModuleImpl() { }

void soReflectModuleImpl::activate() {
    resetInfo();
}

void soReflectModuleImpl::initInfo() {
    m_taskId = -1;
    unk3C = 0;
}

void soReflectModuleImpl::resetInfo() {
    m_taskId = -1;
    m_attackMul = 1.0f;
    m_speedMul = 1.0f;
    m_lifeMul = 0.0f;
    m_count = 0;
    m_noSpeedMul = false;
}

bool soReflectModuleImpl::isReflect() {
    return m_taskId != -1;
}

bool soReflectModuleImpl::isCountMax(soModuleAccesser* moduleAccesser) {
    u32 countMax = soValueAccesser::getConstantInt(moduleAccesser, 0x55f5, 0);
    return m_count >= countMax;
}

void soReflectModuleImpl::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog->m_kind == 3) {
        if (m_taskId == -1) {
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
            soCollisionShieldModule* reflectorModule = soExternalValueAccesser::getCollisionReflectorModule(dynamic_cast<StageObject*>(task));
            if (power < reflectorModule->getAttackLimit(collisionLog->_35)) {
                if (isCountMax(moduleAccesser) == false) {
                    m_taskId = collisionLog->m_taskId;
                    m_team = reflectorModule->getTeam();
                    m_attackMul *= reflectorModule->getAttackMul(collisionLog->_35);
                    if (m_noSpeedMul == false) {
                        m_speedMul = reflectorModule->getSpeedMul(collisionLog->_35);
                    }
                    m_lifeMul = reflectorModule->getLifeMul(collisionLog->_35);
                } else {
                    moduleAccesser->getCollisionAttackModule().invalidLog(const_cast<soCollisionLog*>(collisionLog), 0);
                }
            } else {
                moduleAccesser->getStopModule().setHitStopFrame(1, false);
                moduleAccesser->getCollisionAttackModule().invalidLog(const_cast<soCollisionLog*>(collisionLog), 0);
            }
            m_count++;
        }
    }
}

void soReflectModuleImpl::notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog->m_kind == 3 && m_taskId == -1) {
        if (isCountMax(moduleAccesser) == false) {
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(collisionLog->m_taskCategory), collisionLog->m_taskId);
            soCollisionShieldModule* reflectorModule = soExternalValueAccesser::getCollisionReflectorModule(dynamic_cast<StageObject*>(task));
            m_taskId = collisionLog->m_taskId;
            m_team = reflectorModule->getTeam();
            m_speedMul = reflectorModule->getSpeedMul(collisionLog->_35);
            m_lifeMul = reflectorModule->getLifeMul(collisionLog->_35);
        } else {
            moduleAccesser->getCollisionSearchModule().invalidLog(const_cast<soCollisionLog*>(collisionLog), 0);
        }
        m_count++;
    }
}

void soCollisionAttackEventObserver::addObserver(short manageId, s8 p2) {
    addObserverSub(manageId, this, p2);
}

void soCollisionSearchEventObserver::addObserver(short manageId, s8 p2) {
    addObserverSub(manageId, this, p2);
}

void soReflectModuleImpl::setNoSpeedMul(bool noSpeedMul) {
    m_noSpeedMul = noSpeedMul;
}

float soReflectModuleImpl::getLifeMul() {
    return m_lifeMul;
}

float soReflectModuleImpl::getSpeedMul() {
    return m_speedMul;
}

void soReflectModuleImpl::setAttackMul(float attackMul) {
    m_attackMul = attackMul;
}

float soReflectModuleImpl::getAttackMul() {
    return m_attackMul;
}

int soReflectModuleImpl::getTeam() {
    return m_team;
}

int soReflectModuleImpl::getTaskId() {
    return m_taskId;
}

void soReflectModuleImpl::deactivate() { }

template <class T>
void soEventObserver<T>::addObserver(s16, s8) { }

template <class T>
soEventObserver<T>::~soEventObserver() {
    removeObserver(m_manageID);
}

// BYTES: the instances this unit uses, in the original order (left implicit, MWCC emits each addObserver first).
template soEventObserver<soCollisionSearchEventObserver>::~soEventObserver();
template void soEventObserver<soCollisionSearchEventObserver>::addObserver(s16, s8);
template soEventObserver<soCollisionAttackEventObserver>::~soEventObserver();
template void soEventObserver<soCollisionAttackEventObserver>::addObserver(s16, s8);
