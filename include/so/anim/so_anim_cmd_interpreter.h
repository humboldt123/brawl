#pragma once

#include <StaticAssert.h>
#include <ac/ac_cmd_interpreter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/event/so_event_presenter.h>
#include <so/so_array.h>
#include <types.h>

#ifdef SO_ACC_FWD // included on its own (ft/builder/ft_class_order.h); so_anim_cmd_module_impl.h declares both itself
class soModuleAccesser;
struct soAnimCmdAddressPackConv;
#endif

// Fighter RELs: the real class. The vtable lives in sora_melee; the constructor and destructor are inline.
class soAnimCmdInterpreter : public acCmdInterpreter, public soEventPresenter<soAnimCmdEventObserver> {
public:
    int m_kind; // 0x40
    soModuleAccesser* m_moduleAccesser; // 0x44: set by interpretCmd, read by dispatchCmdIf
    u32 unk48;
    u32 unk4C;

    soAnimCmdInterpreter(s16 manageId, soArrayVector<acCmdInterpreterStackData, 8>* stack, int kind, int mode, float fixedTimeStep, const u8* resetMode)
#ifdef WN_EM_SIMPLE_UNIT
        __attribute__((never_inline))
#endif
        :
        acCmdInterpreter(stack, mode, nullptr, resetMode, fixedTimeStep),
#if defined(WN_MARIO_FIREBALL_UNIT) && !defined(WN_ANIMCMD_PRESENTER_LOCAL_STORE) // the Mario fireball opts back in
        soEventPresenter<soAnimCmdEventObserver>(manageId, 5),
#else
        soEventPresenter<soAnimCmdEventObserver>(manageId, 5, soEventPresenterLocalStore),
#endif
        m_kind(kind), m_moduleAccesser(nullptr), unk48(0), unk4C(0) { }
    ~soAnimCmdInterpreter() { }
    virtual bool dispatchCmdIf(const acAnimCmd* cmd);
    virtual s32 dispatchCmdSwitch(const acAnimCmd* cmd) const;
    virtual void interpretNotSystemCmd();
    virtual bool isBreakInterpret();
    virtual bool isSleepStackData(s32 kind) const;
    virtual bool isSkipEnd() const;
    void interpretCmd(soModuleAccesser* moduleAccesser, float timeStep);
    void resetInterpreter(const soAnimCmdAddressPackConv& pack, soModuleAccesser* moduleAccesser, float frame);
    void resetInterpreter(const acAnimCmdConv* initCmd, soModuleAccesser* moduleAccesser, u32 flag, float frame);
    void skipNextMotionGroup(soModuleAccesser* moduleAccesser);
    void systemCmdFuncWaitLoop();
    void systemCmdFuncWaitMotionTransition();
    void systemCmdFuncSyncMotionFrame();
    void systemCmdFuncWaitRnadi();
    void systemCmdFuncWaitRnadf();
};
static_assert(sizeof(soAnimCmdInterpreter) == 0x50, "Class is the wrong size!");
