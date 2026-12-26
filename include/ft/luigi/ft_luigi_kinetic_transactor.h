#pragma once

#include <mt/mt_vector.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_kinetic.h>

class soModuleAccesser;

class ftLuigiKineticTransactor : public ftKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* moduleAccesser);
    static void changeKineticSub(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub1(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub2(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub3(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub4(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub5(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub6(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub7(bool* result, void* pools, Vec2f* speed, soModuleAccesser* moduleAccesser);

    using ftKineticTransactor::updateEnergy; // every other energy
    static void updateEnergy(ftKineticEnergyStop* energy, soModuleAccesser* moduleAccesser);
    static void updateEnergy(ftKineticEnergyGravity* energy, soModuleAccesser* moduleAccesser);
};
