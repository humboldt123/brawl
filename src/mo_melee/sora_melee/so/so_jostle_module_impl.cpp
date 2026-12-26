#define SO_NULL_BASE_PRIVATE
#define SO_JOSTLE_MODULE_INLINE_DTOR
#define SO_JOSTLE_NATIVE
#include <so/area/so_area_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/jostle/so_jostle.h>
#include <so/jostle/so_jostle_manager.h>
#include <so/jostle/so_jostle_module.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_event_presenter.h>
#include <types.h>

struct soStatusData;

class soJostleModuleImpl : public soJostleModule, public soStatusEventObserver {
    enum { Layer_All = 5 }; // HYPOTHESIS: update queues the entry in all four lists

    soModuleAccesser* m_moduleAccesser;
    soJostle m_jostle;
    s16 m_areaIndex; // the area module's area the entry pushes with
    s8 m_layer;   // -1: update's own layer
    u8 m_status;
    u8 m_fix;
    u8 m_refer;
    u8 m_sleep;
    u8 m_ignoreSpeedX;

public:
    soJostleModuleImpl(soModuleAccesser* moduleAccesser, int areaIndex, int priority, void* jostleData);
    virtual ~soJostleModuleImpl();
    virtual void activate();
    virtual void setStatus(u8 status);
    virtual void setLayer(s8 layer);
    virtual void setFix(u8 fix);
    virtual void setIgnoreSpeedX(u8 ignore);
    virtual void sleep(u8 sleep);
    virtual void update(s32 layer);
    virtual float getSpeedX();
    virtual void setRefer(u8 refer);
    virtual float getPosZ();
    virtual void setPushSpeedX(float speed);
    virtual void setPriority(u8 priority);
    virtual void setJostleData(s32 data);
    virtual void setForceGap(u8 gap);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
};

static inline soJostleManager* getJostleManager() {
    if (soJostleManager::m_instance == NULL) {
        soJostleManager::m_instance = new (Heaps::System) soJostleManager();
    }
    return soJostleManager::m_instance;
}

soJostleModuleImpl::soJostleModuleImpl(soModuleAccesser* moduleAccesser, int areaIndex, int priority, void* jostleData) :
    soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    m_moduleAccesser(moduleAccesser),
    m_jostle(priority, reinterpret_cast<s32>(jostleData)),
    m_areaIndex(areaIndex),
    m_layer(-1),
    m_status(0),
    m_fix(0),
    m_refer(0),
    m_sleep(0),
    m_ignoreSpeedX(0) { }

soJostleModuleImpl::~soJostleModuleImpl() {
}

void soJostleModuleImpl::activate() {
    if (m_moduleAccesser->getAreaModule().isExistAreaInstance(m_areaIndex) == true) {
        m_jostle.m_area = m_moduleAccesser->getAreaModule().getAreaInstance(m_areaIndex);
    } else {
        m_jostle.m_area = NULL;
    }
    m_status = 0;
    m_layer = -1;
    m_jostle.reset();
    m_sleep = 0;
}

void soJostleModuleImpl::update(s32 layer) {
    if (m_sleep == 0) {
        bool isAdded = false;
        m_jostle.initLog();
        if (m_status == 1) {
            s32 checkLayer = layer;
            if (m_layer != -1) {
                checkLayer = m_layer;
            }
            if (checkLayer == Layer_All) {
                if (m_refer == 0) {
                    for (s32 i = 0; i < 4; i++) {
                        getJostleManager()->addCheckList(&m_jostle, i);
                    }
                } else {
                    for (s32 i = 0; i < 4; i++) {
                        getJostleManager()->addReferList(&m_jostle, i);
                    }
                }
                isAdded = true;
            } else {
                if (layer == 0) {
                    m_jostle.m_0x14 = m_moduleAccesser->getGroundModule().getDownLineId(0);
                }
                if (m_refer == 0) {
                    getJostleManager()->addCheckList(&m_jostle, checkLayer);
                } else {
                    getJostleManager()->addReferList(&m_jostle, checkLayer);
                }
                isAdded = true;
            }
            m_jostle.m_0x1B = layer;
        }
        if (isAdded == false) {
            m_jostle.updatePosZ(NULL);
        }
    }
}

float soJostleModuleImpl::getSpeedX() {
    if (m_fix == 0 && m_ignoreSpeedX == 0) {
        return m_jostle.m_0x8;
    }
    return 0.0f;
}

float soJostleModuleImpl::getPosZ() {
    if (m_fix == 0) {
        return m_jostle.m_0x10;
    }
    return 0.0f;
}

void soJostleModuleImpl::setPushSpeedX(float speed) {
    m_jostle.m_0xC = speed;
}

void soJostleModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    m_status = (*(const u32*)((const char*)statusData + 0xC) >> 1) & 1;
}

void soJostleModuleImpl::setForceGap(u8 gap) {
    m_jostle.m_0x1A = gap;
}

void soJostleModuleImpl::setJostleData(s32 data) {
    m_jostle.m_0x4 = data;
}

void soJostleModuleImpl::setPriority(u8 priority) {
    m_jostle.setPriority(priority);
}

void soJostleModuleImpl::setRefer(u8 refer) {
    m_refer = refer;
}

void soJostleModuleImpl::sleep(u8 sleep) {
    m_sleep = sleep;
}

void soJostleModuleImpl::setIgnoreSpeedX(u8 ignore) {
    m_ignoreSpeedX = ignore;
}

void soJostleModuleImpl::setFix(u8 fix) {
    m_fix = fix;
}

void soJostleModuleImpl::setLayer(s8 layer) {
    m_layer = layer;
}

void soJostleModuleImpl::setStatus(u8 status) {
    m_status = status;
}
