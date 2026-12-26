#define WN_ARTICLE_ANIMCMD_INT // the callback of so/anim/so_anim_cmd_event_presenter.h takes an int, as the module does
#include <mt/mt_prng.h>
#include <so/work/so_work_manage_module_impl.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_value_accesser.h>
#include <stdlib.h>

// A work variable ID packs which general work holds it (top nibble) and the variable number (low 24 bits).
// Flag IDs address a single bit: the low 8 bits are the bit number, 32 bits to a word.
#define WORK_OF(index) m_generalWorks[(index) >> 28]
#define WORK_VAR(index) ((index) & 0xFFFFFF)

// Clears every general work and releases the lock counters.
void soWorkManageModuleImpl::activate() {
    for (int i = 0; i < 3; i++) {
        if (m_generalWorks[i] != NULL)
            m_generalWorks[i]->clearWorkAll();
    }
    soLockable::reset();
}

void soWorkManageModuleImpl::setWork(u32 index, soGeneralWorkAbstract* generalWork) {
    m_generalWorks[index] = generalWork;
}

int soWorkManageModuleImpl::getInt(u32 index) {
    return WORK_OF(index)->getIntWork(WORK_VAR(index));
}

void soWorkManageModuleImpl::setInt(int value, u32 index) {
    WORK_OF(index)->setIntWork(value, WORK_VAR(index));
}

// Sets the variable to a random value in [minValue, maxValue]; does nothing for an empty range.
void soWorkManageModuleImpl::rndInt(int minValue, int maxValue, u32 index) {
    if (maxValue < minValue)
        return;
    int value;
    if (maxValue == minValue)
        value = maxValue;
    else
        value = minValue + randi(maxValue - minValue + 1);
    setInt(value, index);
}

void soWorkManageModuleImpl::incInt(u32 index) {
    WORK_OF(index)->incIntWork(WORK_VAR(index));
}

void soWorkManageModuleImpl::decInt(u32 index) {
    WORK_OF(index)->decIntWork(WORK_VAR(index));
}

void soWorkManageModuleImpl::addInt(int addValue, u32 index) {
    WORK_OF(index)->addIntWork(addValue, WORK_VAR(index));
}

void soWorkManageModuleImpl::subInt(int subtractValue, u32 index) {
    WORK_OF(index)->subIntWork(subtractValue, WORK_VAR(index));
}

// Counts the variable down by one while it is above the threshold; true on the step that reaches the threshold.
u32 soWorkManageModuleImpl::countDownInt(u32 index, int threshold) {
    int value = getInt(index);
    if (value > threshold) {
        setInt(value - 1, index);
        return value - 1 == threshold;
    }
    return 0;
}

float soWorkManageModuleImpl::getFloat(u32 index) {
    return WORK_OF(index)->getFloatWork(WORK_VAR(index));
}

void soWorkManageModuleImpl::setFloat(float value, u32 index) {
    WORK_OF(index)->setFloatWork(value, WORK_VAR(index));
}

// Sets the variable to a random value in [minValue, maxValue]; does nothing for an empty range.
void soWorkManageModuleImpl::rndFloat(float minValue, float maxValue, u32 index) {
    if (maxValue < minValue)
        return;
    float value;
    if (maxValue == minValue)
        value = maxValue;
    else
        value = minValue + (1.17549435e-38f + (maxValue - minValue)) * randf();
    setFloat(value, index);
}

void soWorkManageModuleImpl::addFloat(float addValue, u32 index) {
    WORK_OF(index)->addFloatWork(addValue, WORK_VAR(index));
}

void soWorkManageModuleImpl::subFloat(float subtractValue, u32 index) {
    WORK_OF(index)->subFloatWork(subtractValue, WORK_VAR(index));
}

bool soWorkManageModuleImpl::isFlag(u32 index) {
    return WORK_OF(index)->isFlag(1 << (index & 0x1F), (int)(index & 0xFF) / 32);
}

void soWorkManageModuleImpl::onFlag(u32 index) {
    WORK_OF(index)->onFlag(1 << (index & 0x1F), (int)(index & 0xFF) / 32);
}

void soWorkManageModuleImpl::offFlag(u32 index) {
    WORK_OF(index)->offFlag(1 << (index & 0x1F), (int)(index & 0xFF) / 32);
}

u32 soWorkManageModuleImpl::turnOffFlag(u32 index) {
    return WORK_OF(index)->turnOffFlag(1 << (index & 0x1F), (int)(index & 0xFF) / 32);
}

void soWorkManageModuleImpl::clearAll(u32 index) {
    m_generalWorks[index]->clearWorkAll();
}

// Work variable anim cmds (group 0x12). An integer or float argument is a literal or a value-accesser variable;
// the target variable is the value index of the next argument. Types: 0 set, 1 add, 2 sub, 13 mul, 14 div,
// 17 set the absolute value (int); 3 inc, 4 dec; 5 random int; 6 set, 7 add, 8 sub, 15 mul, 16 div, 18 set the
// absolute value (float); 9 random float; 10 on, 11 off (flag); 12 clear the third general work.
bool soWorkManageModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x13) {
        return false;
    }
    switch (acmd->getType()) {
    case 0:
    case 1:
    case 2:
    case 13:
    case 14:
    case 17: {
        acCmdArg valueArg;
        if (!acmd->getArg(&valueArg, 0)) {
            return true;
        }
        int value;
        if (valueArg.getArgType() == 0) {
            value = valueArg.getIntData();
        } else if (valueArg.getArgType() == 5) {
            value = soValueAccesser::getValueInt(moduleAccesser, valueArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        u32 index = 0;
        acCmdArg indexArg;
        if (!acmd->getArg(&indexArg, 1)) {
            return true;
        }
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        if (acmd->getType() == 0) {
            setInt(value, index);
        } else if (acmd->getType() == 1) {
            addInt(value, index);
        } else if (acmd->getType() == 2) {
            subInt(value, index);
        } else if (acmd->getType() == 13) {
            WORK_OF(index)->mulIntWork(value, WORK_VAR(index));
        } else if (acmd->getType() == 14) {
            WORK_OF(index)->divIntWork(value, WORK_VAR(index));
        } else {
            if (value < 0) {
                value = -value;
            }
            setInt(value, index);
        }
        return true;
    }
    case 3:
    case 4: {
        u32 index = 0;
        acCmdArg indexArg;
        if (!acmd->getArg(&indexArg, 0)) {
            return true;
        }
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        if (acmd->getType() == 3) {
            incInt(index);
        } else {
            decInt(index);
        }
        return true;
    }
    case 6:
    case 7:
    case 8:
    case 15:
    case 16:
    case 18: {
        acCmdArg valueArg;
        if (!acmd->getArg(&valueArg, 0)) {
            return true;
        }
        float value;
        if (valueArg.getArgType() == 1) {
            value = valueArg.getFloatData();
        } else if (valueArg.getArgType() == 5) {
            value = soValueAccesser::getValueFloat(moduleAccesser, valueArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        u32 index = 0;
        acCmdArg indexArg;
        if (!acmd->getArg(&indexArg, 1)) {
            return true;
        }
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        if (acmd->getType() == 6) {
            setFloat(value, index);
        } else if (acmd->getType() == 7) {
            addFloat(value, index);
        } else if (acmd->getType() == 8) {
            subFloat(value, index);
        } else if (acmd->getType() == 15) {
            WORK_OF(index)->mulFloatWork(value, WORK_VAR(index));
        } else if (acmd->getType() == 16) {
            WORK_OF(index)->divFloatWork(value, WORK_VAR(index));
        } else {
            if (value < 0.0f) {
                value = -value;
            }
            setFloat(value, index);
        }
        return true;
    }
    case 10:
    case 11: {
        // HYPOTHESIS: a literal (type 0) flag argument leaves the index unset, as in the original.
        u32 index;
        acCmdArg indexArg;
        if (!acmd->getArg(&indexArg, 0)) {
            return true;
        }
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        if (acmd->getType() == 10) {
            onFlag(index);
        } else {
            offFlag(index);
        }
        return true;
    }
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int minValue;
        if (acGetCmdArg(args, 0).getArgType() == 0) {
            minValue = acGetCmdArg(args, 0).getIntData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            minValue = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        int maxValue;
        // MATCH-ONLY: the original reads the second argument once more without using it (one extra list lookup).
        acGetCmdArg(args, 1);
        if (acGetCmdArg(args, 1).getArgType() == 0) {
            maxValue = acGetCmdArg(args, 1).getIntData();
        } else if (acGetCmdArg(args, 1).getArgType() == 5) {
            maxValue = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else {
            return true;
        }
        u32 index = 0;
        acCmdArg indexArg = acGetCmdArg(args, 2);
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        rndInt(minValue, maxValue, index);
        return true;
    }
    case 9: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float minValue;
        if (acGetCmdArg(args, 0).getArgType() == 1) {
            minValue = acGetCmdArg(args, 0).getFloatData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            minValue = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        float maxValue;
        if (acGetCmdArg(args, 1).getArgType() == 1) {
            maxValue = acGetCmdArg(args, 1).getFloatData();
        } else if (acGetCmdArg(args, 1).getArgType() == 5) {
            maxValue = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else {
            return true;
        }
        u32 index = 0;
        acCmdArg indexArg = acGetCmdArg(args, 2);
        if (indexArg.getArgType() != 0) {
            if (indexArg.getArgType() == 5) {
                index = indexArg.getValueIndexData();
            } else {
                return true;
            }
        }
        rndFloat(minValue, maxValue, index);
        return true;
    }
    case 12:
        clearAll(2);
        return true;
    }
    return false;
}

// The module listens for anim cmd type 0x12 (work variable commands).
bool soWorkManageModuleImpl::isObserv(char kind) {
    return kind == 0x12;
}

void* soWorkManageModuleImpl::getParamAccesser() {
    return m_paramAccesser;
}

void soWorkManageModuleImpl::setFlag(bool on, u32 index) {
    if (on == true)
        onFlag(index);
    else
        offFlag(index);
}

#include <so/anim/so_anim_cmd_event_presenter.h>
// TODO: clean up, give variables real names
namespace jj_A1DA4 {


extern "C" u8 __vt__18soWorkManageModule[];
extern "C" u8 lbl_27_data_1550C[];
extern "C" u8 __vt__22soAnimCmdEventObserver[];

struct Module {
    u8 pad[0x80];
    void* object;
};

struct Owner {
    u8 pad[0xD8];
    Module* module;
};

struct Getter {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual s16 target(Owner*, s32, void*);
};

struct Self {
    void* vtable;
    u8 flag;
    u8 pad05[3];
    s32 f8;
    s32 fC;
    soAnimCmdEventObserver observer;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 field_28;
    s32 f2C;
};

extern "C" Self* __ct__22soWorkManageModuleImplFP16soModuleAccesserPv(Self* self, Owner* owner, s32 arg2) {
    self->flag = 0;
    self->f8 = 0;
    self->fC = 0;
    self->vtable = &__vt__18soWorkManageModule;

    s16 id = ((Getter*)((u8*)owner->module->object + 8))->target(owner, arg2, &__vt__18soWorkManageModule);

    self->observer.m_manageID = -1;
    self->observer.m_unitID = 5;
    self->observer.m_sendID = -1;
    *(void**)&self->observer = __vt__22soAnimCmdEventObserver;
    self->observer.addObserver((short)id, -1);

    self->field_28 = arg2;
    self->vtable = &lbl_27_data_1550C;
    *(void**)&self->observer = lbl_27_data_1550C + 0x68;
    self->f2C = 0;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    return self;
}
}

// MATCH-ONLY: the original inlines the empty base destructor here (the header only declares it).
inline soWorkManageModule::~soWorkManageModule() { }
soWorkManageModuleImpl::~soWorkManageModuleImpl() { }
