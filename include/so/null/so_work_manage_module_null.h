#pragma once

#include <so/work/so_work_manage_module_impl.h>

inline soWorkManageModule::~soWorkManageModule() { }

extern soParamAccesserNull g_soParamAccesserNull;

class soWorkManageModuleNull : public soWorkManageModule {
public:
    soWorkManageModuleNull() : soWorkManageModule(true) { }
    virtual ~soWorkManageModuleNull() { }
    virtual void activate() { }
    virtual void setWork(u32 index, soGeneralWorkAbstract* generalWork) { }
    virtual int getInt(u32 index) { return 0; }
    virtual void setInt(int value, u32 index) { }
    virtual void rndInt(int minValue, int maxValue, u32 index) { }
    virtual void incInt(u32 index) { }
    virtual void decInt(u32 index) { }
    virtual void addInt(int addValue, u32 index) { }
    virtual void subInt(int subtractValue, u32 index) { }
    virtual u32 countDownInt(u32 index, int threshold) { return 0; }
    virtual float getFloat(u32 index) { return 0.0f; }
    virtual void setFloat(float value, u32 index) { }
    virtual void rndFloat(float minValue, float maxValue, u32 index) { }
    virtual void addFloat(float addValue, u32 index) { }
    virtual void subFloat(float subtractValue, u32 index) { }
    virtual bool isFlag(u32 index) { return false; }
    virtual void onFlag(u32 index) { }
    virtual void offFlag(u32 index) { }
    virtual void setFlag(bool on, u32 index) { }
    virtual u32 turnOffFlag(u32 index) { return 0; }
    virtual void clearAll(u32 index) { }
    virtual void* getParamAccesser() { return &g_soParamAccesserNull; }
};
