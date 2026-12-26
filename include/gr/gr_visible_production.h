#pragma once

// BYTES: the flow members of grVisibleProduction are inline in the original: gr_gimmick.cpp emits each as a weak function after
// its first caller, and the class has no key function, so every unit that constructs one compiles its own weak vtable. Most of
// those copies are stripped; the one of gr_visible_production_sound_effect.cpp stays, because its .data is kept whole.
#include <gr/gr_gimmick.h>
#include <types.h>

// BYTES: the flow steps are called through a constant table of member functions indexed by the state; every step gets
// the frame, only productFlowProducing takes it.
inline void grVisibleProduction::updateProduct(float deltaFrame) {
    union {
        struct {
            void (grVisibleProduction::*standby)();
            void (grVisibleProduction::*start)();
            void (grVisibleProduction::*producing)(float);
            void (grVisibleProduction::*end)();
        } steps;
        void (grVisibleProduction::*table[4])(float);
    } flows = {{
        &grVisibleProduction::productFlowStandby,
        &grVisibleProduction::productFlowStart,
        &grVisibleProduction::productFlowProducing,
        &grVisibleProduction::productFlowEnd,
    }};
    (this->*flows.table[m_0x4])(deltaFrame);
}

inline bool grVisibleProduction::isFinished() {
    return m_0x4 == VisibleProduction_Finished;
}

inline bool grVisibleProduction::isStandby() {
    return m_0x4 == VisibleProduction_Standby;
}

inline void grVisibleProduction::setStart() {
    setEnable(true);
    setState(1);
}

inline void grVisibleProduction::setEnable(const bool& enable) {
    m_enabled = enable;
}
