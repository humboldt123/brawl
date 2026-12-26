#define SO_EVENT_MANAGE_NATIVE
#include <so/event/so_event_manage_module_impl.h>
#include <types.h>

soEventManageModuleImpl::soEventManageModuleImpl(void* unitList) :
    m_unitList(static_cast<soInstanceManager<soEventUnit*>*>(unitList)), m_manageId(-1) {
    m_manageId = soEventSystem::getInstance()->addManager(*this);
}

soEventManageModuleImpl::~soEventManageModuleImpl() {
    soEventSystem::getInstance()->eraseManager(m_manageId);
}

void soEventManageModuleImpl::eraseObserver(s16 id, s16 sendID) {
    if (isExist(id) == true) {
        getEventUnit(id)->eraseObserver(sendID);
    }
}

bool soEventManageModuleImpl::isExist(short id) {
    return m_unitList->isContain(id);
}

soEventUnit* soEventManageModuleImpl::getEventUnit(short id) {
    return m_unitList->at(id);
}

s16 soEventManageModuleImpl::addUnit(soEventUnit* unit) {
    return m_unitList->add(unit, unit->getEventId());
}

void soEventManageModuleImpl::eraseUnit(u32 id) {
    if (m_unitList->isContain(id)) {
        m_unitList->erase(id);
    }
}

bool soEventManageModuleImpl::isNullUnit(u32 id) {
    if (!m_unitList->isContain(id)) {
        return true;
    }
    soEventUnit* unit = m_unitList->at(id);
    if (unit == nullptr) {
        return true;
    }
    return unit->isNull();
}

u32 soEventManageModuleImpl::getObserverCapacity(u32 id) {
    if (!m_unitList->isContain(id)) {
        return 0;
    }
    soEventUnit* unit = m_unitList->at(id);
    if (unit == nullptr) {
        return 0;
    }
    return unit->getObserverCapacity();
}

u32 soEventManageModuleImpl::getObserverSize(u32 id) {
    if (!m_unitList->isContain(id)) {
        return 0;
    }
    soEventUnit* unit = m_unitList->at(id);
    if (unit == nullptr) {
        return 0;
    }
    return unit->getObserverSize();
}
