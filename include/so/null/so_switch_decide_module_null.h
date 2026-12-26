#pragma once

#include <em/em_switch_decide_module_impl.h>

class soSwitchDecideModuleNull : public soSwitchDecideModule {
public:
    soSwitchDecideModuleNull() : soSwitchDecideModule(true) { }
    virtual int decideSwitch(int kind, soArrayContractibleTable<const acCmdArgConv>* args, soModuleAccesser* acc) { return 0; }
    virtual ~soSwitchDecideModuleNull() { }
};
