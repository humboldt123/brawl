// soKineticModuleImpl (from getSumSpeed3f on; the constructor and the first methods are in so_kinetic_module_impl_87084.cpp).
#define SO_KINETIC_MODULE_IMPL_CTOR_2
#define SO_VALUE_ACCESSER_8B574
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#define AC_CMD_ARG_LIST_NONCONST
#include <so/anim/so_anim_cmd_arg_list.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_instance_manager.h>
#include <so/so_value_accesser.h>
#include <types.h>

// Runs fn on every energy of the manager up to index last (clamped to the manager's size).
// HYPOTHESIS: an inline helper of the instance manager; the member pointer is converted from the energy's base classes.
template <class T>
static inline void forEachEnergyCall(soInstanceManagerFullProperty<T*>*& manager, void (T::*fn)(), int first, int last) {
    if ((int)manager->size() <= last) {
        last = manager->size() - 1;
    }
    // MATCH-ONLY: the reference gives the bound the register before the index.
    const int& end = last;
    for (int i = first; i <= end; i++) {
        T* energy = manager->atIndex(i);
        if (energy != NULL) {
            (energy->*fn)();
        }
    }
}

template <class T>
static inline void forEachEnergy(soInstanceManagerFullProperty<T*>*& manager, void (T::*fn)()) {
    forEachEnergyCall(manager, fn, 0, manager->size() - 1);
}

// TODO: clean up: MATCH-ONLY public view of soKineticModuleImpl for the free helper below; make the helper a member
// once so/kinetic/so_kinetic_module_impl.h can change without upsetting the Pokemon Trainer units (compiler ICE).
struct soKineticModuleImplView {
    u8 _0[0x14];
    soInstanceManagerFullProperty<soKineticEnergy*>* m_kineticEnergyInstanceManager;
    int m_kineticType;
    soModuleAccesser* m_moduleAccesser;
};

Vec3f soKineticModuleImpl::getSumSpeed3f(soKineticEnergy::AttributeFlag flag) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (flag.m_mask == -1) {
        for (int i = m_kineticEnergyInstanceManager->size() - 1; i >= 0; i--) {
            soKineticEnergy* energy = m_kineticEnergyInstanceManager->atIndexFast(i);
            if (energy->isEnable()) {
                Vec3f speed = energy->getSpeed3f();
                Vec3fAdd(&sum, &sum, &speed);
            }
        }
    } else {
        int num = m_kineticEnergyInstanceManager->size();
        for (int i = 0; i < num; i++) {
            soInstanceUnitFullProperty<soKineticEnergy*>& unit = m_kineticEnergyInstanceManager->atUnitIndexFast(i);
            soAttributeFlag attribute = unit.getAttribute();
            if (attribute.m_mask & flag.m_mask) {
                soKineticEnergy* energy = unit.m_element;
                if (energy->isEnable()) {
                    Vec3f speed = energy->getSpeed3f();
                    Vec3fAdd(&sum, &sum, &speed);
                }
            }
        }
    }
    return sum;
}

Vec3f soKineticModuleImpl::getSumRotation(soKineticEnergy::AttributeFlag flag) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (flag.m_mask == -1) {
        for (int i = m_kineticEnergyInstanceManager->size() - 1; i >= 0; i--) {
            soKineticEnergy* energy = m_kineticEnergyInstanceManager->atIndexFast(i);
            if (energy->isEnable()) {
                Vec3f rotation = energy->getRotation();
                Vec3fAdd(&sum, &sum, &rotation);
            }
        }
    } else {
        int num = m_kineticEnergyInstanceManager->size();
        for (int i = 0; i < num; i++) {
            soInstanceUnitFullProperty<soKineticEnergy*>& unit = m_kineticEnergyInstanceManager->atUnitIndexFast(i);
            soAttributeFlag attribute = unit.getAttribute();
            if (attribute.m_mask & flag.m_mask) {
                soKineticEnergy* energy = unit.m_element;
                if (energy->isEnable()) {
                    Vec3f rotation = energy->getRotation();
                    Vec3fAdd(&sum, &sum, &rotation);
                }
            }
        }
    }
    return sum;
}

// HYPOTHESIS: name; clears the speed of the energies of the attribute (clearSpeedAll passes every attribute).
void soKineticModuleImplClearSpeed(soKineticModuleImpl* module, soKineticEnergy::AttributeFlag flag) {
    soKineticModuleImplView* view = (soKineticModuleImplView*)module;
    if (soValueAccesser::isEnableSpeedOperation(view->m_moduleAccesser)) {
        soArrayVector<soKineticEnergy**, 24> energies;
        view->m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
        int num = energies.size();
        for (int i = 0; i < num; i++) {
            (*energies.at(i))->clearSpeed();
        }
    }
}

void soKineticModuleImpl::clearSpeedAll() {
    soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(-1));
}

void soKineticModuleImpl::suspendEnergyAll() {
    forEachEnergy(m_kineticEnergyInstanceManager, static_cast<void (soKineticEnergy::*)()>(&soSuspendable::suspend));
}

void soKineticModuleImpl::resumeEnergyAll() {
    forEachEnergy(m_kineticEnergyInstanceManager, static_cast<void (soKineticEnergy::*)()>(&soSuspendable::resume));
}

void soKineticModuleImpl::unableEnergyAll() {
    forEachEnergy(m_kineticEnergyInstanceManager, static_cast<void (soKineticEnergy::*)()>(&soEnable::disable));
}

void soKineticModuleImpl::setConsiderGroundFriction(bool consider, soKineticEnergy::AttributeFlag flag) {
    soArrayVector<soKineticEnergy**, 24> energies;
    m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
    if (consider == true) {
        int num = energies.size();
        for (int i = 0; i < num; i++) {
            (*energies.at(i))->onConsiderGroundFriction();
        }
    } else {
        int num = energies.size();
        for (int i = 0; i < num; i++) {
            (*energies.at(i))->offConsiderGroundFriction();
        }
    }
}

void soKineticModuleImpl::mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag flag) {
    soArrayVector<soKineticEnergy**, 24> energies;
    m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
    int num = energies.size();
    for (int i = 0; i < num; i++) {
        (*energies.at(i))->mulSpeed(speed);
    }
}

void soKineticModuleImpl::mulAccel(Vec3f* accel, soKineticEnergy::AttributeFlag flag) {
    soArrayVector<soKineticEnergy**, 24> energies;
    m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
    int num = energies.size();
    for (int i = 0; i < num; i++) {
        (*energies.at(i))->mulAccel(accel);
    }
}

void soKineticModuleImpl::reflectSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag flag) {
    soArrayVector<soKineticEnergy**, 24> energies;
    m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
    int num = energies.size();
    for (int i = 0; i < num; i++) {
        (*energies.at(i))->reflectSpeed(*speed);
    }
}

void soKineticModuleImpl::reflectAccel(Vec3f* accel, soKineticEnergy::AttributeFlag flag) {
    soArrayVector<soKineticEnergy**, 24> energies;
    m_kineticEnergyInstanceManager->getAttributeArray(soAttributeFlag(flag.m_mask), energies);
    int num = energies.size();
    for (int i = 0; i < num; i++) {
        (*energies.at(i))->reflectAccel(*accel);
    }
}

bool soKineticModuleImpl::isObserv(char group) {
    return group == 0xE;
}

bool soKineticModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 12) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        int kineticType;
        if (arg.getArgType() == 0) {
            kineticType = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            kineticType = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        changeKinetic(kineticType, m_moduleAccesser);
        return true;
    }
    case 1: {
        // MATCH-ONLY: the detour over the base class orders the registers of the inlined list copy.
        soAnimCmdArgList args(m_moduleAccesser, static_cast<const soArrayContractibleTable<acCmdArgConv>&>(
                                                    static_cast<const soArrayFixed<acCmdArgConv>&>(acmd->getArgList())));
        float z = 0.0f;
        if (args.m_argList.argList.size() >= 3) {
            z = args.getFloat(2);
        }
        addSpeed(&Vec3f(args.getFloat(0), args.getFloat(1), z), moduleAccesser);
        return true;
    }
    case 2:
    case 3: {
        acCmdArg arg;
        if (acmd->isArgEmpty() == true) {
            soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(-1));
            return true;
        }
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        if (acmd->getType() == 2) {
            if (!m_kineticEnergyInstanceManager->isContain(arg.getIntData())) {
                return true;
            }
            m_kineticEnergyInstanceManager->at(arg.getIntData())->clearSpeed();
        } else {
            soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(arg.getIntData()));
        }
        return true;
    }
    case 8: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        float z = 0.0f;
        // BYTES: the size is read with virtual calls, through the base class.
        if (static_cast<const soArrayFixed<acCmdArgConv>&>(args).size() >= 3) {
            acCmdArg zArg = acGetCmdArg(args, 2);
            z = zArg.getFloatData();
            if (static_cast<const soArrayFixed<acCmdArgConv>&>(args).size() >= 4) {
                acCmdArg attributeArg = acGetCmdArg(args, 3);
                soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(attributeArg.getIntData()));
            } else {
                soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(-1));
            }
        } else {
            soKineticModuleImplClearSpeed(this, soKineticEnergy::AttributeFlag(-1));
        }
        acCmdArg xArg = acGetCmdArg(args, 0);
        float x = xArg.getFloatData();
        acCmdArg yArg = acGetCmdArg(args, 1);
        addSpeed(&Vec3f(x, yArg.getFloatData(), z), moduleAccesser);
        return true;
    }
    case 4:
    case 5:
    case 6:
    case 7: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int index = arg.getIntData();
        switch (acmd->getType()) {
        case 4:
            if (!m_kineticEnergyInstanceManager->isContain(index)) {
                return true;
            }
            m_kineticEnergyInstanceManager->at(index)->enable();
            return true;
        case 5:
            if (!m_kineticEnergyInstanceManager->isContain(index)) {
                return true;
            }
            m_kineticEnergyInstanceManager->at(index)->disable();
            return true;
        case 6:
            if (index != -1) {
                if (!m_kineticEnergyInstanceManager->isContain(index)) {
                    return true;
                }
                m_kineticEnergyInstanceManager->at(index)->suspend();
            } else {
                suspendEnergyAll();
            }
            return true;
        case 7:
            if (index != -1) {
                if (!m_kineticEnergyInstanceManager->isContain(index)) {
                    return true;
                }
                m_kineticEnergyInstanceManager->at(index)->resume();
            } else {
                resumeEnergyAll();
            }
            return true;
        }
        return true;
    }
    case 9:
    case 10: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int index = arg.getIntData();
        if (!m_kineticEnergyInstanceManager->isContain(index)) {
            return true;
        }
        if (acmd->getType() == 9) {
            m_kineticEnergyInstanceManager->at(index)->onConsiderGroundFriction();
        } else {
            m_kineticEnergyInstanceManager->at(index)->offConsiderGroundFriction();
        }
        return true;
    }
    case 11: {
        acCmdArg considerArg;
        if (!acmd->getArg(&considerArg, 0) || considerArg.getArgType() != 3) {
            return true;
        }
        acCmdArg attributeArg;
        if (!acmd->getArg(&attributeArg, 1) || attributeArg.getArgType() != 0) {
            return true;
        }
        setConsiderGroundFriction(considerArg.getBoolData(), soKineticEnergy::AttributeFlag(attributeArg.getIntData()));
        return true;
    }
    }
    return false;
}
