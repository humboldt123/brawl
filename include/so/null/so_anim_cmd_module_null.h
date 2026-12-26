#pragma once

#include <so/anim/so_anim_cmd_module_impl.h>

class soAnimCmdModuleNull : public soAnimCmdModule {
public:
    soAnimCmdModuleNull() : soAnimCmdModule(true) { }
    virtual int registInterpreter(const soAnimCmdControlUnit& unit, const soAttributeFlag& attr) { return -1; }
    virtual void interpretCmd(float frame, int group, soModuleAccesser* moduleAccesser) { }
    virtual void interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame) { }
    virtual void interpretCmdAdjust() { }
    virtual void resetInterpreter(int group) { }
    virtual void resetInterpreter(const soAttributeFlag& attr, void* animCmdTable, soModuleAccesser* moduleAccesser, int unk1, int unk2) { }
    virtual void resetInterpreter(int group, void* animCmdTable, soModuleAccesser* moduleAccesser) { }
    virtual void resetInterpreter(float frame, int group, soModuleAccesser* moduleAccesser, u32 unk) { }
    virtual void resetInterpreter() { }
    virtual bool isInterpreterAnimCmd(int group) { return false; }
    virtual void skipNextMotionGroup() { }
    virtual bool isAnimCmdEnd() { return true; }
    virtual float getAnimCmdFrame() { return 0.0f; }
    virtual void activate(soModuleAccesser*) { }
    virtual void deactivate(soModuleAccesser*) { }
    virtual void getCmdAddressPack() { }
    virtual void setAddressPackList() { }
    virtual int getInterpreterNum() { return 0; }
    virtual ~soAnimCmdModuleNull() { }
};
