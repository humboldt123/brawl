#define SO_ANIM_CMD_MODULE_IMPL_UNIT
#define SO_ANIM_CMD_MODULE_IMPL_CARVED
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_GET_ATTRIBUTE

#include <ac/ac_anim_cmd_impl.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/so_module_accesser.h>
#include <types.h>

soAnimCmdModuleImpl::soAnimCmdModuleImpl(short unitId, void* controlUnits) :
    soStatusEventObserver(unitId, (s8)-1),
    soAnimCmdEventObserver(unitId, (s8)-1),
    m_animCmdThreads(static_cast<soInstanceManagerFullProperty<soAnimCmdControlUnit>*>(controlUnits)) { }

soAnimCmdModule::~soAnimCmdModule() { }

void soAnimCmdModuleImpl::activate(soModuleAccesser* moduleAccesser) {
    soAnimCmdModuleImpl::stopInterpreterAll(moduleAccesser);
}

void soAnimCmdModuleImpl::deactivate(soModuleAccesser* moduleAccesser) {
    soAnimCmdModuleImpl::stopInterpreterAll(moduleAccesser);
}

void soAnimCmdModuleImpl::stopInterpreterAll(soModuleAccesser* moduleAccesser) {
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(2), moduleAccesser);
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(1), moduleAccesser);
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(4), moduleAccesser);
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(8), moduleAccesser);
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(0x20), moduleAccesser);
    soAnimCmdModuleImpl::stopInterpreter(soAttributeFlag(0x10), moduleAccesser);
}

void soAnimCmdModuleImpl::interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame) {
    if (attr.m_mask != 0) {
        s32 size = m_animCmdThreads->size();
        for (s32 i = 0; i < size; i++) {
            soInstanceUnitFullProperty<soAnimCmdControlUnit>& unit = m_animCmdThreads->atUnitIndexFast(i);
            soAttributeFlag flag = unit.getAttribute();
            if ((flag.m_mask & attr.m_mask) != 0) {
                unit.m_element.m_animCmdInterpreter->interpretCmd(moduleAccesser, frame);
            }
        }
    }
}
