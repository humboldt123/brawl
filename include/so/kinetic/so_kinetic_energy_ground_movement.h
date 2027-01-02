#pragma once

// The ground movement energy. It has its own header so that a unit can define it before the fighter energies
// (type information comes out in reverse class-definition order).
#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <types.h>

class soModuleAccesser;

class soKineticEnergyGroundMovement : public soKineticEnergy {
public:
    soKineticEnergyGroundMovement();
#ifdef SO_KINETIC_CONTACT_IMPLEMENTATION
    virtual ~soKineticEnergyGroundMovement();
#elif defined(FT_MODULE_BUILDER)
    virtual ~soKineticEnergyGroundMovement() { }
#endif
    virtual void updateEnergy(soModuleAccesser*);
    virtual Vec2f getSpeed() const;
    virtual Vec3f getRotation() const;
    virtual void resetEnergy(int, const Vec2f&, const Vec3f&, soModuleAccesser*);
    virtual void clearSpeed();
    virtual void clearRotSpeed();
    virtual void mulSpeed(Vec3f*);
    virtual void mulAccel(Vec3f*);
    virtual void reflectSpeed(const Vec3f&);
    virtual void reflectAccel(const Vec3f&);
    void enableRot(const Vec2f& normal);

    // HYPOTHESIS: names of the per-frame external movement inputs, cleared after update.
    Vec2f m_outsideSpeed; // 0x08
    Vec2f m_speed; // 0x10
    float m_brake; // 0x18
    float m_brakeThreshold; // 0x1C
    float m_outsideRotation; // 0x20
    float m_rotation; // 0x24, degrees this frame
    float m_prevGroundAngle; // 0x28, radians
    bool m_brakeEnabled; // 0x2C
    bool m_rotationEnabled; // 0x2D
};
static_assert(sizeof(soKineticEnergyGroundMovement) == 0x30, "Ground movement energy extent");
