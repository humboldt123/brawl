#pragma once

#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/kinetic/so_kinetic_energy_null.h>

extern soKineticEnergyNull g_soKineticEnergyNull;

inline int soKineticModule::getKineticType() { return -1; }

class soKineticModuleNull : public soKineticModule {
public:
    soKineticModuleNull() : soKineticModule(true) { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag) { }
    virtual int addEnergy(soKineticEnergy* kineticEnergy, int, soKineticEnergy::AttributeFlag, short) { return -1; }
    virtual soKineticEnergy* getEnergy(int index) { return &g_soKineticEnergyNull; }
    virtual bool isContain(int index) { return false; }
    virtual void clearSpeedAll() { }
    virtual void suspendEnergyAll() { }
    virtual void resumeEnergyAll() { }
    virtual void unableEnergyAll() { }
    virtual void eraseEnergy(int index) { }
    virtual void eraseEnergyAll() { }
    virtual Vec2f getSumSpeed(soKineticEnergy::AttributeFlag) { return Vec2f(0.0f, 0.0f); }
    virtual Vec3f getSumSpeed3f(soKineticEnergy::AttributeFlag) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getSumRotation(soKineticEnergy::AttributeFlag) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void changeKinetic(int kineticType, soModuleAccesser* moduleAccesser) { }
    virtual int getKineticType() { return -1; }
    virtual void setConsiderGroundFriction(bool, soKineticEnergy::AttributeFlag) { }
    virtual void mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag) { }
    virtual void mulAccel(Vec3f* accel, soKineticEnergy::AttributeFlag) { }
    virtual void reflectSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag) { }
    virtual void reflectAccel(Vec3f* accel, soKineticEnergy::AttributeFlag) { }
    virtual void addSpeed(Vec3f* speed, soModuleAccesser* moduleAccesser) { }
    virtual void addSpeedOutside(soKineticEnergy::OutsideType, Vec3f* speed) { }
};
