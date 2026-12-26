#pragma once

#include <wn/wn_weapon_builder.h>

// Shared by the Pokemon Trainer articles that call the sora_melee copy of this builder's constructor and destructor
// (Charizard's breath, the Trainer's Final Smash).
// HYPOTHESIS: an effect module with no continual or screen arrays of its own (the null singletons are handed in); the only
// member left is the word list.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<0, 1, 0, 0, -1, T> > {
    u8 unk0[4];
    soArrayVector<u32, 1> m_u32s; // +0x4
    T m_effectModule;             // +0x14
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        m_u32s(1, 0, 0),
        m_effectModule(acc, soGetArrayNull<soEffectContinual>(), nodeData, &m_u32s,
                       soGetArrayNull<soEffectTime>(), emitData, regDesc, commonData, -1,
                       screenData, soGetArrayNull<efScreenHandle>()) { }
    T* getModule() { return &m_effectModule; }
    ~soEffectModuleBuilder() __attribute__((never_inline));
};
