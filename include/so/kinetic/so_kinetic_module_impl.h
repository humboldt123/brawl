// SHADOW of BrawlHeaders/so/kinetic/so_kinetic_module_impl.h: with FT_MODULE_BUILDER the destructor of soKineticModuleImpl is declared (out of line).
#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <so/so_instance_manager.h>
#include <so/event/so_event_presenter.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/anim/so_anim_cmd_event_presenter.h>

class soKineticMediator;

class soKineticModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soKineticModule(bool isNull = false) : soNullable(isNull) { }
    // BYTES: not virtual (no slot in the table); the null class destructor is then an implicit one.
    ~soKineticModule() { }
#endif
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
#ifdef SO_NULL_UNIT
    virtual int addEnergy(soKineticEnergy* kineticEnergy, int, soKineticEnergy::AttributeFlag, short) SO_INTERFACE_PURE;
#else
    virtual void addEnergy(soKineticEnergy* kineticEnergy, int, soKineticEnergy::AttributeFlag, short) SO_INTERFACE_PURE;
#endif
    virtual void eraseEnergy(int index) SO_INTERFACE_PURE;
    virtual void eraseEnergyAll() SO_INTERFACE_PURE;
    virtual soKineticEnergy* getEnergy(int index) SO_INTERFACE_PURE;
    virtual bool isContain(int index) SO_INTERFACE_PURE;
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void clearSpeedAll() SO_INTERFACE_PURE;
    virtual void suspendEnergyAll() SO_INTERFACE_PURE;
    virtual void resumeEnergyAll() SO_INTERFACE_PURE;
    virtual void unableEnergyAll() SO_INTERFACE_PURE;
    // Nonvirtual indexed helper, named by the symbol map and fighter callers.
    void unableEnergy(int index);
    void enableEnergy(int index);
    virtual Vec2f getSumSpeed(soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual Vec3f getSumSpeed3f(soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual Vec3f getSumRotation(soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void setConsiderGroundFriction(bool, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void mulAccel(Vec3f* accel, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void reflectSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void reflectAccel(Vec3f* accel, soKineticEnergy::AttributeFlag) SO_INTERFACE_PURE;
    virtual void changeKinetic(int kineticType, soModuleAccesser* moduleAccesser) SO_INTERFACE_PURE;
    virtual int getKineticType();
    virtual void addSpeed(Vec3f* speed, soModuleAccesser* moduleAccesser) SO_INTERFACE_PURE;
    virtual void addSpeedOutside(soKineticEnergy::OutsideType, Vec3f* speed) SO_INTERFACE_PURE;
};
static_assert(sizeof(soKineticModule) == 8, "Class is wrong size!");

class soKineticModuleImpl : public soKineticModule, public soAnimCmdEventObserver {
protected: // the generic article module (wnKineticModuleImpl) reads these
    soInstanceManagerFullProperty<soKineticEnergy*>* m_kineticEnergyInstanceManager;
    int m_kineticType;
    soModuleAccesser* m_moduleAccesser;

public:
    soKineticModuleImpl(soModuleAccesser* acc, soInstanceManagerFullProperty<soKineticEnergy*>* energies, soKineticMediator* mediator);
#ifdef SO_KINETIC_MODULE_IMPL_CTOR_2
    // The constructor of sora_melee reads only the accesser and the energy pool (r6 is never read); the enemy kinetic
    // module calls it with these two arguments.
    soKineticModuleImpl(soModuleAccesser* acc, soInstanceManagerFullProperty<soKineticEnergy*>* energies);
#endif
#if defined(SO_KINETIC_MODULE_IMPL_DTOR_WEAK)
    // Opt-in (Fox, Falco, Wolf): a weak out-of-line copy in the fighter unit, and no vtable there (the original's .data
    // has no soKineticModuleImpl RTTI; its copy sits among the weak functions). BYTES: never_inline keeps the call.
    virtual ~soKineticModuleImpl() __attribute__((never_inline)) { }
#elif (defined(WN_ARTICLE_NATIVE_BUILDERS) && !defined(FT_KINETIC_IMPL_DTOR_OUT_OF_LINE)) || defined(FT_KINETIC_IMPL_DTOR_INLINE) // opt-in: a fighter unit that links the articles inline but keeps this out of line; FT_KINETIC_IMPL_DTOR_INLINE: a fighter REL without its own copy

    ~soKineticModuleImpl() { }
#elif defined(FT_MODULE_BUILDER)
    // BYTES: the fighter RELs call this destructor out of line from soKineticModuleGenericImpl's (defined in ft_builder_noinline.h)
    virtual ~soKineticModuleImpl();
#endif

    virtual void activate();
    virtual void deactivate();
#ifdef SO_NULL_UNIT
    virtual int addEnergy(soKineticEnergy* kineticEnergy, int, soKineticEnergy::AttributeFlag, short);
#else
    virtual void addEnergy(soKineticEnergy* kineticEnergy, int, soKineticEnergy::AttributeFlag, short);
#endif
    virtual void eraseEnergy(int index);
    virtual void eraseEnergyAll();
    virtual soKineticEnergy* getEnergy(int index);
    virtual bool isContain(int index);
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag);
    virtual void clearSpeedAll();
    virtual void suspendEnergyAll();
    virtual void resumeEnergyAll();
    virtual void unableEnergyAll();
    virtual Vec2f getSumSpeed(soKineticEnergy::AttributeFlag);
    virtual Vec3f getSumSpeed3f(soKineticEnergy::AttributeFlag);
    virtual Vec3f getSumRotation(soKineticEnergy::AttributeFlag);
    virtual void setConsiderGroundFriction(bool, soKineticEnergy::AttributeFlag);
    virtual void mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag);
    virtual void mulAccel(Vec3f* accel, soKineticEnergy::AttributeFlag);
    virtual void reflectSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag);
    virtual void reflectAccel(Vec3f* accel, soKineticEnergy::AttributeFlag);
    virtual void changeKinetic(int kineticType, soModuleAccesser* moduleAccesser);
    virtual int getKineticType();

    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual bool isObserv(char unk1);

};
static_assert(sizeof(soKineticModuleImpl) == 32, "Class is wrong size!");
