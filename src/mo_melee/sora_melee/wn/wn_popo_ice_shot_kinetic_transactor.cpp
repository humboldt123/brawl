#define FT_KINETIC_STOP_IMPLEMENTATION // BYTES: the energy constructor and assignment expand inline (as in the Kinopio spore transactor)
// The article unit's modes, for the ice shot header's layout (wn_popo_ice_shot.cpp).
#define SO_COLLISION_GROUP_ALIGNED
#define FT_MODULE_BUILDER
#define SO_DAMAGE_OBSERVER_GENERIC_BASE
#define SO_DAMAGE_USER_DTOR
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_ANIMCMD_STACK_PTR
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/wn_kinetic_mediator_impl.h>
#include <wn/popo/wn_popo_ice_shot.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>

// The pool level of the ice shot's only energy (the mediator hands the pool hierarchy to the transactor as an opaque pointer).
typedef soLineInvertHierarchy<wnPopoIceShotKineticEnergyTypeList, soInstancePool, soInstancePoolRoot> wnPopoIceShotKineticPools;

// HYPOTHESIS: the facing of a value as a float (+1 or -1).
static inline float signOf(float x) {
    return x < 0.0f ? -1 : 1;
}

static inline void changeKineticSub(const soIntToType<0x20>&, void* pools, soModuleAccesser* acc) {
    wnPopoIceShotKineticPools* energies = static_cast<wnPopoIceShotKineticPools*>(pools);
    acc->getKineticModule().unableEnergyAll();
    *energies->getEnergy(soIntToType<0>()) = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), Vec2f(0.0f, 0.0f),
                                    Vec2f(-1.0f, -1.0f), false, false);
    float speed = soValueAccesser::getConstantFloat(acc, 0xfa2, 0);
    float accel = soValueAccesser::getConstantFloat(acc, 0xfa3, 0);
    float speedY = speed * acc->getPostureModule().getScale();
    float accelY = accel * acc->getPostureModule().getScale();
    energies->getEnergy(soIntToType<0>())->m_speed = Vec2f(0.0f, speedY);
    energies->getEnergy(soIntToType<0>())->m_accel = Vec2f(0.0f, accelY);
    energies->getEnergy(soIntToType<0>())->m_speedLimit = Vec2f(-1.0f, soValueAccesser::getConstantFloat(acc, 0xfa4, 0));
    energies->getEnergy(soIntToType<0>())->enable();
}

// Unless the shot already flies (modes 0x21 and 0x22), it starts at the launch speed, forward.
static inline void startLaunch(wnPopoIceShotKineticPools* energies, soModuleAccesser* acc) {
if (acc->getKineticModule().getKineticType() != 0x21 && acc->getKineticModule().getKineticType() != 0x22) {
    float speed = soValueAccesser::getConstantFloat(acc, 0xfa0, 0);
    if (acc->getPostureModule().getLr() < 0.0f) {
        speed = -speed;
    }
    speed *= acc->getPostureModule().getScale();
    energies->getEnergy(soIntToType<0>())->m_speed = Vec2f(speed, 0.0f);
}
}

static inline void changeKineticSub(const soIntToType<0x21>&, void* pools, soModuleAccesser* acc) {
    wnPopoIceShotKineticPools* energies = static_cast<wnPopoIceShotKineticPools*>(pools);
    acc->getKineticModule().unableEnergyAll();
    startLaunch(energies, acc);
    energies->getEnergy(soIntToType<0>())->enable();
    energies->getEnergy(soIntToType<0>())->m_accel = Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfa3, 0));
    energies->getEnergy(soIntToType<0>())->m_speedLimit = Vec2f(-1.0f, soValueAccesser::getConstantFloat(acc, 0xfa4, 0));
}

static inline void changeKineticSub(const soIntToType<0x22>&, void* pools, soModuleAccesser* acc) {
    wnPopoIceShotKineticPools* energies = static_cast<wnPopoIceShotKineticPools*>(pools);
    acc->getKineticModule().unableEnergyAll();
    startLaunch(energies, acc);
    energies->getEnergy(soIntToType<0>())->enable();
    soKineticEnergyNormal* energy = energies->getEnergy(soIntToType<0>());
    energy->m_speed = Vec2f(energy->getSpeed().m_x, 0.0f);
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfa1, 0), -1.0f);
}

// The ice shot's kinetic modes: 0x20 starts it from a stop, 0x21 launches it forward and 0x22 lets it slide on the
// ground; the modes below 0x20 are the common weapon ones.
// HYPOTHESIS: the roles of the constants 0xFA0 (launch speed), 0xFA1 (slide speed limit), 0xFA2 / 0xFA3 (the speed and
// acceleration of mode 0x20, scaled with the article) and 0xFA4 (the fall speed limit).
void wnPopoIceShotKineticTransactor::changeKinetic(int kineticType, void* pools, soModuleAccesser* acc) {
    if (kineticType <= 0x1f) {
        wnKineticTransactor::changeKinetic(kineticType, pools, acc);
        return;
    }
    switch (kineticType) {
    case 0x20:
        changeKineticSub(soIntToType<0x20>(), pools, acc);
        break;
    case 0x21:
        changeKineticSub(soIntToType<0x21>(), pools, acc);
        break;
    case 0x22:
        changeKineticSub(soIntToType<0x22>(), pools, acc);
        break;
    }
}

// Modes 0x21 and 0x22: a wall turns the shot around (once flag 0x12000004 asks for it, or when it is slow enough), and
// each bounce counts down work int 0x10000005; flag 0x12000003 marks the shot to break. Mode 0x22 accelerates the shot
// down the floor's slope, harder when it already moves downhill.
// HYPOTHESIS: the roles of the constants 0xFAA (the speed that breaks on a wall), 0x5DC5 / 0x5DC6 (the bounce cost and
// the bounces left), 0xFA7 (the slope factor) and 0xFA8 / 0xFA9 (the uphill and downhill scales).
template <>
void wnPopoIceShotKineticTransactor::updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() == 0x22 || acc->getKineticModule().getKineticType() == 0x21) {
        if (acc->getWorkManageModule().isFlag(0x12000004)) {
            energy->m_speed = Vec2f(-1.0f * energy->getSpeed().m_x, energy->getSpeed().m_y);
            acc->getWorkManageModule().offFlag(0x12000004);
        } else if ((energy->getSpeed().m_x >= 0.0f && acc->getGroundModule().isTouch(4, 0)) ||
                   (energy->getSpeed().m_x <= 0.0f && acc->getGroundModule().isTouch(2, 0))) {
            if (energy->getSpeed().m_x >= soValueAccesser::getConstantFloat(acc, 0xfaa, 0)) {
                acc->getWorkManageModule().onFlag(0x12000003);
            } else {
                energy->m_speed = Vec2f(-1.0f * energy->getSpeed().m_x, energy->getSpeed().m_y);
                acc->getWorkManageModule().subInt(soValueAccesser::getConstantInt(acc, 0x5dc5, 0), 0x10000005);
                if (acc->getWorkManageModule().getInt(0x10000005) <= soValueAccesser::getConstantInt(acc, 0x5dc6, 0)) {
                    acc->getWorkManageModule().onFlag(0x12000003);
                }
            }
        }
    }
    if (acc->getKineticModule().getKineticType() == 0x22) {
        Vec2f accel(0.0f, 0.0f);
        if (acc->getGroundModule().isTouch(8, 0) == true) {
            Vec2f normal = acc->getGroundModule().getTouchNormal(8, 0);
            accel.m_x = normal.m_x * soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
            if (signOf(energy->getSpeed().m_x) != signOf(normal.m_x)) {
                accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfa8, 0);
            } else {
                accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfa9, 0);
            }
        }
        energy->m_accel = accel;
    }
    energy->updateEnergy(acc);
}
