#pragma once

#include <types.h>

class soModuleAccesser;
class soKineticEnergy;
#include <ft/builder/ft_kinetic_mediator.h>

class soKineticMediatorNull : public soKineticMediator {
public:
    soKineticMediatorNull() { }
    virtual void changeKinetic(int, soModuleAccesser*) { }
    virtual void updateEnergy2(soArray<soKineticEnergy**>*, soModuleAccesser*) { }
    virtual void updateEnergy1(soModuleAccesser*, soKineticAttributeMask) { }
    virtual void updateEnergy(soModuleAccesser*) { }
    virtual void postUpdateEnergy() { }
    virtual void addSpeed(void*, soModuleAccesser*) { }
    virtual void addSpeedOutside(int, void*, soModuleAccesser*) { }
    virtual void notifyEventChangeStatus(void*, void*, const void*, void*) { }
    virtual int getMediateNum() { return 0; }
};
