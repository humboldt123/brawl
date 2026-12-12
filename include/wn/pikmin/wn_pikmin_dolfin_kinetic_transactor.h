#pragma once

#include <ft/builder/ft_builder_kinetic.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_type_list.h>
#include <types.h>

class soModuleAccesser;

// One normal energy; the mediator changes its kind through the Dolfin transactor and adds speed through the shared one.
typedef soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> >,
                   soTypeListNullType> wnPikminDolfinKineticEnergyTypeList;
typedef soLineInvertHierarchy<wnPikminDolfinKineticEnergyTypeList, soInstancePool, soInstancePoolRoot> wnPikminDolfinKineticPools;

// Kinetic transactor of the Dolfin article. HYPOTHESIS: like the other article transactors, the original passes an empty
// one-byte object as the implicit this of the changeKineticSub* helpers.
class wnPikminDolfinKineticTransactor {
    u8 unk0;

public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* moduleAccesser);

    void changeKineticSub(void* pools, soModuleAccesser* moduleAccesser);  // mode 0x20: rise to the stage's Final Smash position
    void changeKineticSub1(void* pools, soModuleAccesser* moduleAccesser); // mode 0x21: descent
};
