#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/metaknight/ft_metaknight_kinetic_transactor.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

// The energies of the mediator pools.
static inline ftKineticEnergyMotion* getMotionEnergy(void* pools) {
    return static_cast<ftKineticPoolMotionPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyGravity* getGravityEnergy(void* pools) {
    return static_cast<ftKineticPoolGravityPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyController* getControllerEnergy(void* pools) {
    return static_cast<ftKineticPoolControllerPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyStop* getStopEnergy(void* pools) {
    return static_cast<ftKineticPoolStopPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

// The per-mode setups. 0x64 / 0x65 and 0x66 / 0x67 are pairs: the carried speed is rescaled only when the previous mode
// is not one of the pair, and the second of each pair also starts the gravity energy.
static inline void setupMode64(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    Vec2f carried = speed;
    if (acc->getKineticModule().getKineticType() != 0x64 && acc->getKineticModule().getKineticType() != 0x65) {
        carried.m_x *= acc->getConstantFloatKirby(0xfa1);
    }
    soKineticUtility::resetEnableEnergy(2, acc, 0x11, &Vec2f(carried.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_accelMul = acc->getConstantFloatKirby(0xfa3);
    controller->m_speedTarget = Vec2f(acc->getConstantFloatKirby(0xfa4), -1.0f);
    controller->m_brake = Vec2f(acc->getConstantFloatKirby(0xfa7), -1.0f);
}

static inline void setupMode65(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    Vec2f carried = speed;
    if (acc->getKineticModule().getKineticType() != 0x64 && acc->getKineticModule().getKineticType() != 0x65) {
        carried.m_y += acc->getConstantFloatKirby(0xfa0);
        carried.m_x *= acc->getConstantFloatKirby(0xfa1);
    }
    soKineticUtility::resetEnableEnergy(2, acc, 0, &Vec2f(carried.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_accelMul = acc->getConstantFloatKirby(0xfa5);
    controller->m_speedTarget = Vec2f(acc->getConstantFloatKirby(0xfa6), -1.0f);
    controller->m_brake = Vec2f(acc->getConstantFloatKirby(0xfa7), -1.0f);
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, carried.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_gravity = acc->getConstantFloatKirby(0xfa8);
    gravity->m_fallSpeedMax = acc->getConstantFloatKirby(0xfa9);
}

static inline void setupMode66(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    Vec2f carried = speed;
    if (acc->getKineticModule().getKineticType() != 0x66 && acc->getKineticModule().getKineticType() != 0x67) {
        carried.m_x *= soValueAccesser::getConstantFloat(acc, 0xfb1, 0);
    }
    soKineticUtility::resetEnableEnergy(3, acc, 0, &Vec2f(carried.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode67(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    Vec2f carried = speed;
    if (acc->getKineticModule().getKineticType() != 0x66 && acc->getKineticModule().getKineticType() != 0x67) {
        carried.m_x *= soValueAccesser::getConstantFloat(acc, 0xfb1, 0);
        carried.m_y = soValueAccesser::getConstantFloat(acc, 0xfb2, 0);
    }
    soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(carried.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, carried.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
    getGravityEnergy(pools)->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfb3, 0);
}

static inline void setupMode68(void* pools, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(0, acc, 5, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    getMotionEnergy(pools)->m_rotation = 0.0f;
}

static inline void setupMode69(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    Vec2f carried = speed;
    carried.m_x *= soValueAccesser::getConstantFloat(acc, 0xfb5, 0);
    carried.m_y *= soValueAccesser::getConstantFloat(acc, 0xfb6, 0);
    soKineticUtility::resetEnableEnergy(3, acc, 6, &carried, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode6A(void* pools, const Vec2f& speed, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(2, acc, 0xb, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_accelMul = soValueAccesser::getConstantFloat(acc, 0xfb7, 0);
    controller->m_unk40 = 0.0f;
    controller->m_unk44 = soValueAccesser::getConstantFloat(acc, 0xfb9, 0);
    controller->m_unk48 = 0.0f;
    controller->m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb8, 0), soValueAccesser::getConstantFloat(acc, 0xfba, 0));
    controller->m_speed = speed;
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    acc->getKineticModule().getEnergy(1)->disable();
}

void ftMetaknightKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 0x64:
        setupMode64(pools, speed, acc);
        break;
    case 0x65:
        setupMode65(pools, speed, acc);
        break;
    case 0x66:
        setupMode66(pools, speed, acc);
        break;
    case 0x67:
        setupMode67(pools, speed, acc);
        break;
    case 0x68:
        setupMode68(pools, acc);
        break;
    case 0x69:
        setupMode69(pools, speed, acc);
        break;
    case 0x6a:
        setupMode6A(pools, speed, acc);
        break;
    case 0x6b:
        ftKineticTransactor::changeKineticImpl(0x11, pools, &speed, acc);
        break;
    default:
        return;
    }
    ftKineticTransactor::enableOutsideEnergy(acc);
}

static inline void updateIfActive(soKineticEnergy* energy, soModuleAccesser* acc) {
    if (energy->isEnable() == true && energy->isSuspend() == false) {
        energy->updateEnergy(acc);
    }
}

// A wall turns the fighter around and sends it back at the same speed.
static inline void bounceOffWall(ftKineticEnergyController* energy, soModuleAccesser* acc) {
    // BYTES: declared in this order for the original registers.
    bool touch;
    bool isWall = true;
    touch = false;
    if (energy->getSpeed().m_x >= 0.0f) {
        if (acc->getGroundModule().isTouch(static_cast<grCollStatus::TouchMask>(4), 0)) {
            touch = true;
        }
    }
    if (!touch) {
        touch = false;
        if (energy->getSpeed().m_x <= 0.0f) {
            if (acc->getGroundModule().isTouch(static_cast<grCollStatus::TouchMask>(2), 0)) {
                touch = true;
            }
        }
        if (!touch) {
            isWall = false;
        }
    }
    if (isWall) {
        energy->m_speed = Vec2f(-1.0f * energy->getSpeed().m_x, 0.0f);
        soPostureModule& posture = acc->getPostureModule();
        posture.setLr(-1.0f * posture.getLr());
        acc->getPostureModule().updateRotYLr();
    }
    updateIfActive(energy, acc);
}

// After enough frames with the flag set the fall speed gets a boost once; the fall speed is capped.
void ftMetaknightKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, bool*, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    int frames = acc->getConstantIntKirby(0x5dc0);
    if (work.getInt(0x20000003) >= frames && acc->getWorkManageModule().isFlag(0x22000010)) {
        energy->m_speedY = energy->getSpeed().m_y + acc->getConstantFloatKirby(0xfaa);
        acc->getWorkManageModule().offFlag(0x22000010);
        acc->getWorkManageModule().setInt(0, 0x20000003);
    }
    if (energy->getSpeed().m_y > acc->getConstantFloatKirby(0xfab)) {
        energy->m_speedY = acc->getConstantFloatKirby(0xfab);
    }
    updateIfActive(energy, acc);
}

void ftMetaknightKineticTransactor::updateEnergySub1(ftKineticEnergyController* energy, bool*, soModuleAccesser* acc) {
    bounceOffWall(energy, acc);
}

void ftMetaknightKineticTransactor::updateEnergySub2(ftKineticEnergyController* energy, bool*, soModuleAccesser* acc) {
    bounceOffWall(energy, acc);
}

// The rotation follows the facing and the model's x rotation (degrees to radians).
void ftMetaknightKineticTransactor::updateEnergySub3(ftKineticEnergyMotion* energy, bool*, soModuleAccesser* acc) {
    int lr = acc->getPostureModule().getLr() < 0.0f ? -1 : 1;
    float facing = lr;
    Vec3f rot = acc->getPostureModule().getRot(0);
    energy->m_rotation = 0.017453292f * (-rot.m_x * facing);
    updateIfActive(energy, acc);
}

// On the ground a rise takes the fighter into the air; a fall is stopped.
void ftMetaknightKineticTransactor::updateEnergySub4(ftKineticEnergyController* energy, bool*, soModuleAccesser* acc) {
    updateIfActive(energy, acc);
    if (acc->getSituationModule().getKind() == 0) {
        if (energy->getSpeed().m_y > 0.0f) {
            acc->getSituationModule().setKind(static_cast<SituationKind>(2), false);
            acc->getGroundModule().setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
        } else if (energy->getSpeed().m_y < 0.0f) {
            energy->m_speed = Vec2f(energy->getSpeed().m_x, 0.0f);
        }
    }
}

void ftMetaknightKineticTransactor::updateEnergySub5(ftKineticEnergyMotion* energy, bool*, soModuleAccesser* acc) {
    updateIfActive(energy, acc);
    if (acc->getSituationModule().getKind() == 0) {
        bool takeOff = false;
        if (energy->getSpeed().m_y > 0.05f) {
            if (acc->getWorkManageModule().isFlag(0x22000011) == false) {
                takeOff = true;
            }
        }
        if (takeOff) {
            acc->getSituationModule().setKind(static_cast<SituationKind>(2), false);
            acc->getGroundModule().setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
        }
    }
}
