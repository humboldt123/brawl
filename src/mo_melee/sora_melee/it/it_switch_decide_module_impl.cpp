#define SO_SWITCH_DECIDE_MODULE_INLINE_DTOR
#include <types.h>
#include <it/it_switch_decide_module_impl.h>

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {

} // extern "C"

// HYPOTHESIS: the unit's one shared instance (the null switch decide module the item builders hand out).
static itSwitchDecideModuleImpl s_itSwitchDecideModuleNull;

extern "C" itSwitchDecideModuleImpl* fn_27_2BDF40(void) {
    return &s_itSwitchDecideModuleNull;
}

itSwitchDecideModuleImpl::~itSwitchDecideModuleImpl() { }

int itSwitchDecideModuleImpl::decideSwitch(int kind, soArrayContractibleTable<const acCmdArgConv>* args,
                                         soModuleAccesser* acc) {
    switch (kind) {
    case 1000:
        return 1;
    default:
        return soSwitchDecideModuleImpl::decideSwitch(kind, args, acc);
    }
}
