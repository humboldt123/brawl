#pragma once

#include <ac/ac_cmd_interpreter.h>
#include <so/effect/so_effect_screen.h>
#include <so/so_general_flag.h>

class soAnimCmdInterpreterEffect : public acCmdInterpreter {
    soEffectScreen* m_effectScreen;

public:
    // HYPOTHESIS: the screen-effect interpreter has no fixed time step (-1.0f) and no reset mode.
    soAnimCmdInterpreterEffect(soArrayVector<acCmdInterpreterStackData, 8>* stack, soEffectScreen* effectScreen,
        const soGeneralFlag<u8>& resetMode = soGeneralFlag<u8>(0)) :
        acCmdInterpreter(stack, 1, -1.0f, 0, &resetMode.flag), m_effectScreen(effectScreen) { }
    virtual void interpretNotSystemCmd();
};
