#pragma once

#include <so/so_array.h>
#include <types.h>

#ifdef SO_ACC_FWD // included on its own (ft/builder/ft_class_order.h); ft_builder_kinetic.h has both
class soKineticEnergy;
class soModuleAccesser;
#endif

// HYPOTHESIS: the energy attribute mask as seen by the mediator (signed 16 bit, user destructor).
struct soKineticAttributeMask {
    s16 m_mask;
    soKineticAttributeMask(s16 mask) : m_mask(mask) { }
    ~soKineticAttributeMask() { }
};

template <typename Transactor>
class soKineticUpdateEnergyHolderHelper {
public:
    typedef Transactor TransactorType;
    soKineticAttributeMask m_flag;
    soKineticUpdateEnergyHolderHelper(soKineticAttributeMask flag) : m_flag(flag) { }
};

// Interface of the mediator (vtable at the start of soKineticMediatorImpl); there is no virtual destructor.
class soKineticMediator {
public:
#ifdef FT_LINK_ORDER
    soKineticMediator() { }
#endif
#ifdef SO_NULL_UNIT
    // BYTES: not virtual (no slot in the table); the null class destructor is then an implicit one.
    ~soKineticMediator() { }
#endif
    virtual void changeKinetic(int mode, soModuleAccesser* acc) = 0;
    virtual void updateEnergy(soModuleAccesser* acc) = 0;
    virtual void updateEnergy1(soModuleAccesser* acc, soKineticAttributeMask flag) = 0;
    virtual void updateEnergy2(soArray<soKineticEnergy**>* energies, soModuleAccesser* acc) = 0;
#ifdef FT_KINETIC_MEDIATOR_POST_UPDATE
    // Captain Falcon's mediator forwards this slot to its transactor together with the module accesser it receives.
    // HYPOTHESIS: every mediator takes the accesser here; the empty ones give no evidence and keep the old spelling.
    virtual void postUpdateEnergy(soModuleAccesser* acc) = 0;
#else
    virtual void postUpdateEnergy() = 0;
#endif
    virtual void addSpeed(void* speed, soModuleAccesser* acc) = 0;
    virtual void addSpeedOutside(int type, void* speed, soModuleAccesser* acc) = 0;
    virtual void notifyEventChangeStatus(void* a, void* b, const void* c, void* d) = 0;
    virtual int getMediateNum() = 0;
};
