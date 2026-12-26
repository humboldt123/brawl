#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <types.h>

class soModuleAccesser;

// HYPOTHESIS: member names follow the update code (the layout is the one of soKineticEnergyNormal).

class itKineticEnergyInterface : public soKineticEnergy {
public:
    virtual void updateEnergy(soModuleAccesser* moduleAccesser) = 0;
    virtual Vec2f getSpeed() const = 0;
    virtual Vec3f getRotation() const = 0;
    virtual void resetEnergy(int, const Vec2f& speed, const Vec3f&, soModuleAccesser* moduleAccesser) = 0;
    virtual void clearSpeed() = 0;
    virtual void clearRotSpeed() = 0;
    virtual void mulSpeed(Vec3f* speed) = 0;
    virtual void mulAccel(Vec3f* accel) = 0;
    virtual void reflectSpeed(const Vec3f& normal) = 0;
    virtual void reflectAccel(const Vec3f& normal) = 0;
    virtual ~itKineticEnergyInterface() { }
};

class itKineticEnergy : public itKineticEnergyInterface {
public:
    enum LimitFlag {
        Limit_PlusX = 0x1,
        Limit_MinusX = 0x2,
        Limit_PlusY = 0x4,
        Limit_MinusY = 0x8,
        Limit_PlusZ = 0x10,
        Limit_MinusZ = 0x20,
        Limit_Length = 0x40,
    };

#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN // BYTES: the module's constructor builds the default vectors as arguments
    itKineticEnergy(const Vec2f& speed = Vec2f(0.0f, 0.0f), const Vec2f& accel = Vec2f(0.0f, 0.0f),
                    const Vec2f& stableSpeed = Vec2f(-1.0f, -1.0f), const Vec2f& brake = Vec2f(0.0f, 0.0f),
                    const Vec2f& limit = Vec2f(-1.0f, -1.0f))
        : m_speed(speed), m_accel(accel), m_stableSpeed(stableSpeed), m_brake(brake), m_limit(limit),
          m_isFollowGroundNormal(false), m_considerGroundFriction(false), m_limitFlags(0x3F) { }
#else
    itKineticEnergy() {
        Vec2f limit(-1.0f, -1.0f);
        Vec2f brake(0.0f, 0.0f);
        Vec2f stableSpeed(0.0f, 0.0f);
        Vec2f accel(0.0f, 0.0f);
        Vec2f speed(0.0f, 0.0f);
        Vec2f::copy(m_speed, speed);
        Vec2f::copy(m_accel, accel);
        Vec2f::copy(m_stableSpeed, stableSpeed);
        Vec2f::copy(m_brake, brake);
        Vec2f::copy(m_limit, limit);
        m_isFollowGroundNormal = false;
        m_considerGroundFriction = false;
        m_limitFlags = 0x3F;
    }
#endif

    virtual void updateEnergy(soModuleAccesser* moduleAccesser);
    virtual Vec2f getSpeed() const { return m_speed; }
    virtual Vec3f getRotation() const { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void resetEnergy(int, const Vec2f& speed, const Vec3f&, soModuleAccesser*) {
        m_speed.m_x = speed.m_x;
        m_speed.m_y = speed.m_y;
    }
    virtual void clearSpeed() { m_speed = Vec2f(0.0f, 0.0f); }
    virtual void clearRotSpeed() { }
    virtual void mulSpeed(Vec3f* speed);
    virtual void mulAccel(Vec3f* accel);
    virtual void reflectSpeed(const Vec3f& normal);
    virtual void reflectAccel(const Vec3f& normal);
    virtual void onConsiderGroundFriction() { m_considerGroundFriction = true; }
    virtual void offConsiderGroundFriction() { m_considerGroundFriction = false; }
    virtual ~itKineticEnergy() { }
    // HYPOTHESIS: parameter order (the map gives no parameter types).
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, float rate);

    Vec2f m_speed;                 // +0x08
    Vec2f m_accel;                 // +0x10
    Vec2f m_stableSpeed;           // +0x18
    Vec2f m_brake;                 // +0x20
    Vec2f m_limit;                 // +0x28
    bool m_isFollowGroundNormal;   // +0x30
    bool m_considerGroundFriction; // +0x31
    u32 m_limitFlags;              // +0x34
};
static_assert(sizeof(itKineticEnergy) == 0x38, "Class is wrong size!");

class itKineticEnergy3f : public itKineticEnergyInterface {
public:
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN // BYTES: as itKineticEnergy's
    itKineticEnergy3f(const Vec3f& speed = Vec3f(0.0f, 0.0f, 0.0f), const Vec3f& accel = Vec3f(0.0f, 0.0f, 0.0f),
                      const Vec3f& stableSpeed = Vec3f(-1.0f, -1.0f, -1.0f), const Vec3f& brake = Vec3f(0.0f, 0.0f, 0.0f),
                      const Vec3f& limit = Vec3f(-1.0f, -1.0f, -1.0f))
        : m_speed(speed), m_accel(accel), m_stableSpeed(stableSpeed), m_brake(brake), m_limit(limit),
          m_isFollowGroundNormal(false), m_considerGroundFriction(false), m_limitFlags(0x3F) { }
#endif
    virtual void updateEnergy(soModuleAccesser* moduleAccesser);
    virtual Vec2f getSpeed() const { return Vec2f(m_speed.m_x, m_speed.m_y); }
    virtual Vec3f getSpeed3f() const { return m_speed; }
    // Declared ahead of getRotation: the original emits this inline after it (inlines come out last declared first).
    virtual void resetEnergy(int, const Vec2f& speed, const Vec3f&, soModuleAccesser*) {
        float y;
        float x = speed.m_x;
        y = speed.m_y;
        m_speed.m_x = x;
        m_speed.m_y = y;
    }
    virtual Vec3f getRotation() const { return Vec3f(0.0f, 0.0f, 0.0f); }
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN
    // HYPOTHESIS: overload, as the one-argument one of itKineticEnergyGravity: the normal motion resets the 3D speed and
    // builds a rotation that is not used.
    void resetEnergy(const Vec3f& speed, const Vec3f&) { m_speed = speed; }
    // HYPOTHESIS: overload that resets the planar speed only.
    void resetEnergy(const Vec2f& speed) {
        m_speed.m_x = speed.m_x;
        m_speed.m_y = speed.m_y;
    }
#endif
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN // BYTES: the original stores Z, Y then X straight into the member
    virtual void clearSpeed() { m_speed.m_x = m_speed.m_y = m_speed.m_z = 0.0f; }
#else
    virtual void clearSpeed() { m_speed = Vec3f(0.0f, 0.0f, 0.0f); }
#endif
    virtual void clearRotSpeed() { }
    virtual void mulSpeed(Vec3f* speed);
    virtual void mulAccel(Vec3f* accel);
    virtual void reflectSpeed(const Vec3f& normal);
    virtual void reflectAccel(const Vec3f& normal);
    virtual void onConsiderGroundFriction() { m_considerGroundFriction = true; }
    virtual void offConsiderGroundFriction() { m_considerGroundFriction = false; }
    virtual ~itKineticEnergy3f() { }
    // HYPOTHESIS: parameter order, as itKineticEnergy::updateEnergy(soModuleAccesser*, float).
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, float rate);

    Vec3f m_speed;                 // +0x08
    Vec3f m_accel;                 // +0x14
    Vec3f m_stableSpeed;           // +0x20
    Vec3f m_brake;                 // +0x2C
    Vec3f m_limit;                 // +0x38
    bool m_isFollowGroundNormal;   // +0x44
    bool m_considerGroundFriction; // +0x45
    u32 m_limitFlags;              // +0x48
};
static_assert(sizeof(itKineticEnergy3f) == 0x4C, "Class is wrong size!");

// A rotation energy: it keeps the rotation speed in the speed vector of itKineticEnergy3f and has no translation speed.
class itKineticRotEnergy3f : public itKineticEnergy3f {
public:
    virtual Vec2f getSpeed() const { return Vec2f(0.0f, 0.0f); }
    virtual Vec3f getSpeed3f() const { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getRotation() const { return m_speed; }
    virtual void resetEnergy(int, const Vec2f&, const Vec3f& rot, soModuleAccesser*) { m_speed = rot; }
    virtual void clearSpeed() { }
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN
    virtual void clearRotSpeed() { m_speed.m_x = m_speed.m_y = m_speed.m_z = 0.0f; }
#else
    virtual void clearRotSpeed() { m_speed = Vec3f(0.0f, 0.0f, 0.0f); }
#endif
    virtual ~itKineticRotEnergy3f() { }
};
static_assert(sizeof(itKineticRotEnergy3f) == 0x4C, "Class is wrong size!");

class itKineticEnergyGravity : public itKineticEnergyInterface {
public:
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN // BYTES: the original reads the five defaults from .data (bound references)
    itKineticEnergyGravity(const float& speed = 0.0f, const float& accel = 0.0f, const float& stableSpeed = -1.0f,
                           const float& brake = 0.0f, const float& limit = -1.0f)
        : m_speed(speed), m_accel(accel), m_stableSpeed(stableSpeed), m_brake(brake), m_limit(limit), m_limitFlags(0x3F) { }
#endif
    virtual void updateEnergy(soModuleAccesser* moduleAccesser);
    virtual Vec2f getSpeed() const { return Vec2f(0.0f, m_speed); }
    virtual Vec3f getRotation() const { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void clearSpeed() { m_speed = 0.0f; }
    virtual void clearRotSpeed() { }
    // Declared after clearRotSpeed: the original emits the resetEnergy inlines ahead of it.
    virtual void resetEnergy(int, const Vec2f& speed, const Vec3f&, soModuleAccesser*) { m_speed = speed.m_y; }
    virtual void mulSpeed(Vec3f* speed);
    virtual void mulAccel(Vec3f* accel);
    virtual void reflectSpeed(const Vec3f& normal);
    virtual void reflectAccel(const Vec3f& normal);
    virtual ~itKineticEnergyGravity() { }
    // HYPOTHESIS: the only argument is the new vertical speed (stored as is).
    virtual void resetEnergy(float speed) { m_speed = speed; }
#ifdef IT_KINETIC_ENERGY3F_CLEAR_CHAIN
    // HYPOTHESIS: overload, as the one of itKineticEnergy3f.
    void resetEnergy(const Vec2f& speed) { m_speed = speed.m_y; }
#endif
    // HYPOTHESIS: parameter order, as itKineticEnergy::updateEnergy(soModuleAccesser*, float).
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, float rate);

    float m_speed;       // +0x08
    float m_accel;       // +0x0C
    float m_stableSpeed; // +0x10
    float m_brake;       // +0x14
    float m_limit;       // +0x18
    u32 m_limitFlags;    // +0x1C
};
static_assert(sizeof(itKineticEnergyGravity) == 0x20, "Class is wrong size!");

class itKineticEnergyStop : public itKineticEnergy {
public:
    itKineticEnergyStop();
    virtual void updateEnergy(soModuleAccesser* moduleAccesser);
    virtual void resetEnergy(int mode, const Vec2f& speed, const Vec3f&, soModuleAccesser* moduleAccesser);
    virtual ~itKineticEnergyStop() { }
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, float rate) {
        itKineticEnergy::updateEnergy(moduleAccesser, rate);
    }

    int m_mode; // +0x38
};
static_assert(sizeof(itKineticEnergyStop) == 0x3C, "Class is wrong size!");
