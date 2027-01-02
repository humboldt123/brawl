#define SO_TURN_MODULE_IMPL_FULL
#define SO_EVENT_PRESENTER_UNIT_ID_ACCESSOR
#include <so/turn/so_turn_module_impl.h>
#include <so/so_module_accesser.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_value_accesser.h>
#include <so/posture/so_posture_module_simple.h>
#include <types.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/event/so_event_system.h>
#include <math.h>

inline soTurnModule::~soTurnModule() { }

// The turn presenter caches the observer list after looking up its event unit.
template <>
inline soEventPresenter<soTurnEventObserver>::soEventPresenter(s16 manageId, s16 unitId)
    : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
    if (m_manageID > 0) {
        lookupObserverList();
    }
}

soTurnModuleImpl::soTurnModuleImpl(soModuleAccesser* acc)
    : soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
      soEventPresenter<soTurnEventObserver>(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s16)0x12),
      m_moduleAccesser(acc), m_turnData(NULL), unk24(0), m_lr(0.0f), m_rotY(0.0f), unk30(0.0f),
      m_state(0), m_changeLr(0), m_lrReversed(0), m_isExtern(0), m_omitIntermediate(0) { }

soTurnModuleImpl::~soTurnModuleImpl() { }

void soTurnModuleImpl::activate() {
    end();
}

void soTurnModuleImpl::set(const soTurnData* data, bool changeLr, bool isExtern, float lr) {
    m_state = 1;
    m_turnData = data;
    m_changeLr = changeLr;
    unk24 = 0;
    m_lrReversed = false;
    m_lr = lr;
    m_isExtern = isExtern;
}

void soTurnModuleImpl::end() {
    m_state = 0;
    m_rotY = unk30 = 0.0f;
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    m_isExtern = 0;
}

// Steps the turn one frame: the y rotation follows the turn data, the facing is reversed once the rotation passes
// 90 degrees (or at the end), and the turn observers are told of the new facing.
void soTurnModuleImpl::update(bool active) {
    if (!isTurn()) {
        return;
    }
    Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
    if (active == true) {
    float lr = m_moduleAccesser->getPostureModule().getLr();
    float angle = m_turnData->angles[unk24];
    m_rotY = angle;
    unk24++;
    if (m_state == 1 && (float)fabs(angle) >= 90.0f) {
        m_state = 2;
        if (m_changeLr == true && !m_moduleAccesser->getPostureModule().isRotYLrDifferentInnerLr()) {
            m_moduleAccesser->getPostureModule().setLr(-lr);
            m_lrReversed = true;
            soInstanceManagerFullProperty<soTurnEventObserver*>* const list = getObserverList();
            int count = list->size();
            for (int i = 0; i < count; i++) {
                list->atIndex(i)->notifyEventTurn(m_lr, -lr, m_moduleAccesser);
            }
        }
    }
    // BYTES: the frame index and the end frame are compared signed.
    if ((int)unk24 >= (int)m_turnData->endFrame) {
        m_state = 0;
        m_rotY = 0.0f;
        m_moduleAccesser->getPostureModule().updateRotYLr();
        if (m_changeLr == true && m_lrReversed == false) {
            m_moduleAccesser->getPostureModule().setLr(-lr);
            soInstanceManagerFullProperty<soTurnEventObserver*>* const list = getObserverList();
            int count = list->size();
            for (int i = 0; i < count; i++) {
                list->atIndex(i)->notifyEventTurn(m_lr, -lr, m_moduleAccesser);
            }
        }
        m_moduleAccesser->getDamageModule().leaveTurnDamage();
    }
    float rotY = m_rotY;
    if (m_omitIntermediate == true) {
        if (m_state == 1) {
            rotY = 0.0f;
        } else if (m_state == 2) {
            rotY = 180.0f;
        }
    }
    rot.m_y = rotY;
    unk30 = m_rotY;
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    if (m_state == 0) {
        m_moduleAccesser->getPostureModule().fixRot();
    }
    } else {
        float rotY = unk30;
        if (m_omitIntermediate == true) {
            if (m_state == 1) {
                rotY = 0.0f;
            } else if (m_state == 2) {
                rotY = 180.0f;
            }
        }
        rot.m_y = rotY;
        m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    }
}

// The observer's default turn callback (its vtable slot in fighter.o names this copy).
void soTurnEventObserver::notifyEventTurn(float, float, soModuleAccesser*) { }

bool soTurnModuleImpl::isObserv(char group) {
    return group == 0x20;
}

// Turn commands: 0 starts a turn with the turn data the first argument names (the second argument, if present, tells
// whether the turn reverses the facing), 1 ends it.
bool soTurnModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 2) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        const soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        const soTurnData* data;
        if (acGetCmdArg(argList, 0).getArgType() == 5) {
            data = static_cast<const soTurnData*>(
                soValueAccesser::getConstantIndefinite(moduleAccesser, acGetCmdArg(argList, 0).getValueIndexData(), 0));
        } else {
            return true;
        }
        bool changeLr = true;
        // BYTES: the list is counted through its base class; a direct argList.size() is inlined.
        if (static_cast<const soArrayContractible<const acCmdArgConv>&>(argList).size() > 1) {
            if (acGetCmdArg(argList, 1).getArgType() == 3) {
                changeLr = acGetCmdArg(argList, 1).getBoolData();
            } else {
                return true;
            }
        }
        set(data, changeLr, false, moduleAccesser->getPostureModule().getLr());
        return true;
    }
    case 1:
        end();
        return true;
    }
    return false;
}
