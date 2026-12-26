#pragma once

#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_module_accesser.h>
#include <types.h>

// Sonic's own updateEnergy<E>: with the ordinary kinetic types the energy is updated if it is enabled and not suspended;
// with the Sonic specific types (100-117, HYPOTHESIS: the spin dash / Super Sonic kinetic types) it is updated unconditionally,
// by the energy's ordinary updateEnergy or, for some energy and type pairs, by a type specific update that lives in sora_melee
// (the original passes it a one-byte tag object; HYPOTHESIS: an empty soIntToType<type> tag).
class ftKineticEnergyGravity;
class ftKineticEnergyController;
class ftKineticEnergyStop;
extern "C" {
void fn_27_3BD914(ftKineticEnergyStop* energy, const soIntToType<104>& tag, soModuleAccesser* acc);
}

// Every case hands its update a value-initialized soIntToType<type> tag (the first zero byte each case stores); the type
// specific updates build a tag of their own for the sora_melee function (the second zero byte of those cases).
template <class E, int Type>
struct ftSonicKineticUpdate {
    static void run(E* energy, const soIntToType<Type>&, soModuleAccesser* acc) { energy->updateEnergy(acc); }
};
#define FT_SONIC_KINETIC_SPECIAL(E, Type, Fn)                                                                    \
    template <>                                                                                                  \
    struct ftSonicKineticUpdate<E, Type> {                                                                       \
        static void run(E* energy, soIntToType<Type> tag, soModuleAccesser* acc) { Fn(energy, tag, acc); } \
    }
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyStop, 104, fn_27_3BD914);
#define FT_SONIC_KINETIC_CASE(n) \
    case n: ftSonicKineticUpdate<E, n>::run(energy, soIntToType<n>(), acc); break;
class ftSonicKineticTransactor : public ftKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    // The type specific updates (sora_melee so_template_weak_3BBC90).
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<100>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<101>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<107>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<108>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<115>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<117>&, soModuleAccesser* acc);
    template <typename E>
    static void updateEnergy(E* energy, soModuleAccesser* acc) {
        if (acc->getKineticModule().getKineticType() <= 99) {
            ftKineticTransactor::updateEnergy(energy, acc);
        } else {
            switch (acc->getKineticModule().getKineticType()) {
                FT_SONIC_KINETIC_CASE(100)
                FT_SONIC_KINETIC_CASE(101)
                FT_SONIC_KINETIC_CASE(102)
                FT_SONIC_KINETIC_CASE(103)
                FT_SONIC_KINETIC_CASE(104)
                FT_SONIC_KINETIC_CASE(105)
                FT_SONIC_KINETIC_CASE(106)
                FT_SONIC_KINETIC_CASE(107)
                FT_SONIC_KINETIC_CASE(108)
                FT_SONIC_KINETIC_CASE(109)
                FT_SONIC_KINETIC_CASE(110)
                FT_SONIC_KINETIC_CASE(111)
                FT_SONIC_KINETIC_CASE(112)
                FT_SONIC_KINETIC_CASE(113)
                FT_SONIC_KINETIC_CASE(114)
                FT_SONIC_KINETIC_CASE(115)
                FT_SONIC_KINETIC_CASE(116)
                FT_SONIC_KINETIC_CASE(117)
            }
        }
    }
};

FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyGravity, 103, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyGravity, 114, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyController, 108, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyController, 117, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyStop, 100, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyStop, 101, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyStop, 107, ftSonicKineticTransactor::updateEnergySub);
FT_SONIC_KINETIC_SPECIAL(ftKineticEnergyStop, 115, ftSonicKineticTransactor::updateEnergySub);
