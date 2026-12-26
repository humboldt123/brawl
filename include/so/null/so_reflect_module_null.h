#pragma once

#include <so/reflect/so_reflect_module.h>

inline soReflectModule::~soReflectModule() { }

class soReflectModuleNull : public soReflectModule {
public:
    soReflectModuleNull() : soReflectModule(true) { }
    virtual ~soReflectModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void initInfo() { }
    virtual void resetInfo() { }
    virtual int getTaskId() { return -1; }
    virtual int getTeam() { return -1; }
    virtual float getAttackMul() { return 1.0f; }
    virtual void setAttackMul(float) { }
    virtual float getSpeedMul() { return 1.0f; }
    virtual float getLifeMul() { return 0.0f; }
    virtual bool isReflect() { return false; }
    virtual bool isCountMax() { return false; }
    virtual void setNoSpeedMul(bool) { }
};
