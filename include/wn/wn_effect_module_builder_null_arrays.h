#pragma once

#include <wn/wn_weapon_builder.h>

// An effect module with no continual or screen arrays of its own (the null singletons are handed in). The native .bss has
// the three singleton records last fetched first (soGetArrayNull instantiates them after the constructor, last first).
// HYPOTHESIS: source spelling of the selection; the only member left is the word list.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<0, 0, 0, 1, -1, T> > {
    u8 unk0[4];
    soArrayVector<u32, 1> m_u32s; // +0x4
    T m_effectModule;             // +0x14
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        m_u32s(1, 0, 0),
        m_effectModule(acc, soGetArrayNull<soEffectContinual>(), nodeData, &m_u32s, soGetArrayNull<soEffectTime>(), emitData,
                       regDesc, commonData, -1, screenData, soGetArrayNull<efScreenHandle>()) { }
#ifdef WN_POKE_FUSHIGISOU_FIGHTER_TU // BYTES: opt-in, the article teardowns in Ivysaur's own unit call this destructor out of line
    ~soEffectModuleBuilder() __attribute__((never_inline)) { }
#endif
    T* getModule() { return &m_effectModule; }
};
