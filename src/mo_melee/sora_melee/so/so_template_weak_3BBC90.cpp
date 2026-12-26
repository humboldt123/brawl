#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <so/so_type_list.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <math.h>
#include <types.h>

float randf();

// Sonic's kinetic transactor (the declaration lives in include/ft/sonic/ft_sonic.h, which pulls in the whole fighter builder);
// the updates of the Sonic specific kinetic types 100-117 (HYPOTHESIS: spin dash / Super Sonic), each tagged by its type.
class ftSonicKineticTransactor : public ftKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    static void changeKineticSpecialSDashCommon(void* pools, const Vec2f* speed, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<108>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<117>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<100>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<101>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<107>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<115>&, soModuleAccesser* acc);
};

// While work int 0x20000002 is zero the gravity is the constant 0xbcf.
static inline void updateGravityByWork(ftKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().getInt(0x20000002) == 0) {
        energy->m_gravity = -soValueAccesser::getConstantFloat(acc, 0xbcf, 0);
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

extern "C" {
void fn_27_3BC998(const soIntToType<102>&, void* pools, Vec2f* __restrict speed, soModuleAccesser* acc);
void fn_27_3BCC80(const soIntToType<104>&, void* pools, Vec2f* speed, soModuleAccesser* acc);
void fn_27_3BD2BC(const soIntToType<108>&, void* pools, const Vec2f* speed, soModuleAccesser* acc);
void fn_27_3BD914(ftKineticEnergyStop* energy, const soIntToType<104>&, soModuleAccesser* acc);
}

// The energies of the mediator pools.
static inline ftKineticEnergyGravity* getGravityEnergy(void* pools) {
    return static_cast<ftKineticPoolGravityPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyController* getControllerEnergy(void* pools) {
    return static_cast<ftKineticPoolControllerPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyStop* getStopEnergy(void* pools) {
    return static_cast<ftKineticPoolStopPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

// HYPOTHESIS: an inline sign helper; the brake step evaluates the sign as its own call (the sign is converted to float
// before the speed is fetched again, and its temporaries sit below the result's).
static inline float signOf(float x) {
    return x < 0.0f ? -1 : 1;
}

// BYTES: the gravity is read through an inline of its own (saved register order in changeKinetic).
static inline float gravityOf(const ftKineticEnergyGravity* energy) {
    return energy->m_gravity;
}

// The per-mode setups that the mode switch expands inline (selected by the mode's tag); the setups of modes 102, 104 and
// 108 are functions of their own.
// HYPOTHESIS: the meaning of the constants.
static inline void setupMode(const soIntToType<100>&, void* pools, const Vec2f* entry, soModuleAccesser* acc) {
    Vec2f speed = *entry;
    if (acc->getSituationModule().getKind() == Situation_Ground) {
        speed.m_y = acc->getConstantFloatKirby(0xfa0);
    } else {
        speed.m_y = acc->getConstantFloatKirby(0xfa1);
    }
    soKineticUtility::resetEnableEnergy(3, acc, 6, &speed, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<101>&, void* pools, const Vec2f*, soModuleAccesser* acc) {
    Vec2f speed(cosf(0.017453292f * acc->getConstantFloatKirby(0xfaf)) * acc->getConstantFloatKirby(0xfb0),
                sinf(0.017453292f * acc->getConstantFloatKirby(0xfaf)) * acc->getConstantFloatKirby(0xfb0));
    if (acc->getPostureModule().getLr() < 0.0f) {
        speed.m_x = -speed.m_x;
    }
    soKineticUtility::resetEnableEnergy(3, acc, 6, &speed, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<103>&, void* pools, const Vec2f*, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(2, acc, 0, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    getControllerEnergy(pools)->mulXAccelMul(acc->getConstantFloatKirby(0xfac));
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, acc->getConstantFloatKirby(0xfad)), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_gravity = gravityOf(gravity) * acc->getConstantFloatKirby(0xfae);
}

static inline void setupMode(const soIntToType<105>&, void* pools, const Vec2f*, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(
        3, acc, 0, &Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb2, 0) * signOf(acc->getPostureModule().getLr()), 0.0f),
        &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<106>&, void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(
        3, acc, 0, &Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb2, 0) * signOf(acc->getPostureModule().getLr()), 0.0f),
        &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speed->m_y), &Vec3f(0.0f, 0.0f, 0.0f));
}

// The jump (gravity) is only started when the spin dash was not already running.
static inline void setupMode(const soIntToType<107>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftSonicKineticTransactor::changeKineticSpecialSDashCommon(pools, speed, acc);
    soKineticUtility::resetEnableEnergy(
        3, acc, 0, &Vec2f(acc->getWorkManageModule().getFloat(0x21000004) * signOf(acc->getPostureModule().getLr()), 0.0f),
        &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb8, 0), -1.0f);
    stop->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfba, 0), -1.0f);
    if (acc->getKineticModule().getKineticType() != 0x6b && acc->getKineticModule().getKineticType() != 0x6c &&
        acc->getStatusModule().getPrevStatusKind(0) != 0x124 && acc->getStatusModule().getPrevStatusKind(0) != 0x120) {
        acc->getSituationModule().setKind(Situation_Air, false);
        acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfb6, 0)),
                                            &Vec3f(0.0f, 0.0f, 0.0f));
    }
}

// The entry speed (raised by the share 0xfcc) is braked away over the length of the motion.
static inline void setupMode(const soIntToType<109>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(3, acc, 0, speed, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    float endFrame = acc->getMotionModule().getEndFrame();
    float share = soValueAccesser::getConstantFloat(acc, 0xfcc, 0);
    stop->m_accel = Vec2f(-(speed->m_x + speed->m_x * share) / endFrame, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<110>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(6, pools, speed, acc);
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(0.0f, -1.0f);
    stop->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfc2, 0), -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<111>&, void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(speed->m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(0.0f, -1.0f);
    stop->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfc3, 0), -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speed->m_y), &Vec3f(0.0f, 0.0f, 0.0f));
}

static inline void setupMode(const soIntToType<112>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(2, pools, speed, acc);
    if (acc->getKineticModule().getKineticType() == 0x6c || acc->getKineticModule().getKineticType() == 0x6a ||
        acc->getKineticModule().getKineticType() == 0x74) {
        ftKineticEnergyController* controller = getControllerEnergy(pools);
        controller->m_speed = Vec2f(speed->m_x * soValueAccesser::getConstantFloat(acc, 0xfcd, 0), 0.0f);
        controller->m_speedLimit = Vec2f(speed->m_x * speed->m_x * soValueAccesser::getConstantFloat(acc, 0xfcd, 0), 0.0f);
    }
}

static inline void setupMode(const soIntToType<113>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(1, pools, speed, acc);
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_speed = Vec2f(speed->m_x, 0.0f);
    controller->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfe1, 0), -1.0f);
    controller->m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfe2, 0), -1.0f);
    controller->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfe3, 0), -1.0f);
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_speedY = gravity->getSpeed().m_y * soValueAccesser::getConstantFloat(acc, 0xfe0, 0);
}

static inline void setupMode(const soIntToType<114>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(1, pools, speed, acc);
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_speed = Vec2f(0.0f, 0.0f);
    controller->mulXSpeedMax(soValueAccesser::getConstantFloat(acc, 0xfd4, 0));
    controller->mulXAccelMul(soValueAccesser::getConstantFloat(acc, 0xfd5, 0));
    float speedY = soValueAccesser::getConstantFloat(acc, 0xfd0, 0);
    if (acc->getWorkManageModule().isFlag(0x22000010)) {
        speedY *= soValueAccesser::getConstantFloat(acc, 0xfd1, 0);
    }
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_speedY = speedY;
    gravity->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfd2, 0);
}

static inline void setupMode(const soIntToType<115>&, void* pools, const Vec2f*, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

static inline void setupMode(const soIntToType<116>&, void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    soKineticUtility::resetEnableEnergy(2, acc, 0, &Vec2f(speed->m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    getControllerEnergy(pools)->mulXAccelMul(soValueAccesser::getConstantFloat(acc, 0xfde, 0));
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speed->m_y), &Vec3f(0.0f, 0.0f, 0.0f));
}

static inline void setupMode(const soIntToType<117>&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(0x19, pools, speed, acc);
}

// Sonic's kinetic modes 0x64..0x75; the lower modes go to the common transactor. Mode 0x6b keeps the previous kind.
void ftSonicKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    bool clearKind = true;
    if (mode == 0x6b) {
        clearKind = false;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, clearKind, true);
    switch (mode) {
    case 0x64:
        setupMode(soIntToType<100>(), pools, &speed, acc);
        break;
    case 0x65:
        setupMode(soIntToType<101>(), pools, &speed, acc);
        break;
    case 0x66:
        fn_27_3BC998(soIntToType<102>(), pools, &speed, acc);
        break;
    case 0x67:
        setupMode(soIntToType<103>(), pools, &speed, acc);
        break;
    case 0x68:
        fn_27_3BCC80(soIntToType<104>(), pools, &speed, acc);
        break;
    case 0x69:
        setupMode(soIntToType<105>(), pools, &speed, acc);
        break;
    case 0x6a:
        setupMode(soIntToType<106>(), pools, &speed, acc);
        break;
    case 0x6b:
        setupMode(soIntToType<107>(), pools, &speed, acc);
        break;
    case 0x6c:
        fn_27_3BD2BC(soIntToType<108>(), pools, &speed, acc);
        break;
    case 0x6d:
        setupMode(soIntToType<109>(), pools, &speed, acc);
        break;
    case 0x6e:
        setupMode(soIntToType<110>(), pools, &speed, acc);
        break;
    case 0x6f:
        setupMode(soIntToType<111>(), pools, &speed, acc);
        break;
    case 0x70:
        setupMode(soIntToType<112>(), pools, &speed, acc);
        break;
    case 0x71:
        setupMode(soIntToType<113>(), pools, &speed, acc);
        break;
    case 0x72:
        setupMode(soIntToType<114>(), pools, &speed, acc);
        break;
    case 0x73:
        setupMode(soIntToType<115>(), pools, &speed, acc);
        break;
    case 0x74:
        setupMode(soIntToType<116>(), pools, &speed, acc);
        break;
    case 0x75:
        setupMode(soIntToType<117>(), pools, &speed, acc);
        break;
    default:
        return;
    }
    enableOutsideEnergy(acc);
}

static inline Vec2f negate(const Vec2f& v) {
    Vec2f result;
    result.m_x = -v.m_x;
    result.m_y = -v.m_y;
    return result;
}

static inline float dot(const Vec2f& a, const Vec2f& b) {
    return a.m_x * b.m_x + a.m_y * b.m_y;
}

// Mode 102: the entry speed is turned to its mirror image about the touched surface's normal, keeping its length; each
// component is capped (constants 0xfa9 and 0xfaa) and the vertical one gets the extra 0xfab.
void fn_27_3BC998(const soIntToType<102>&, void* pools, Vec2f* __restrict speed, soModuleAccesser* acc) {
    Vec2f dir = negate(*speed);
    dir.normalize();
    Vec2f normal = acc->getGroundModule().getTouchNormal(0xff, 0);
    normal.normalize();
    Vec2f reflected = normal * (2.0f * dot(normal, dir)) - dir;
    reflected *= speed->length();
    double magnitudeX = fabs(reflected.m_x);
    float absX = magnitudeX;
    if (absX > acc->getConstantFloatKirby(0xfa9)) {
        reflected.m_x = acc->getConstantFloatKirby(0xfa9) * signOf(reflected.m_x);
    }
    double magnitudeY = fabs(reflected.m_y);
    float absY = magnitudeY;
    if (absY > acc->getConstantFloatKirby(0xfaa)) {
        reflected.m_y = acc->getConstantFloatKirby(0xfaa) * signOf(reflected.m_y);
    }
    reflected.m_y += acc->getConstantFloatKirby(0xfab);
    soKineticUtility::resetEnableEnergy(3, acc, 6, &reflected, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

// Mode 104: starts towards the position in work floats 0x21000004/0x21000005, turned by a random angle between the
// constants 0xfa3 and 0xfa4 with the speed 0xfa5; work int 0x20000002 takes the frames needed to get there.
void fn_27_3BCC80(const soIntToType<104>&, void* pools, Vec2f*, soModuleAccesser* acc) {
    Vec2f dir(acc->getWorkManageModule().getFloat(0x21000004), acc->getWorkManageModule().getFloat(0x21000005));
    dir.sub(&Vec2f(acc->getPostureModule().getPos()), &dir);
    dir.normalize();
    float angle = acc->getConstantFloatKirby(0xfa3) +
                  randf() * (acc->getConstantFloatKirby(0xfa4) - acc->getConstantFloatKirby(0xfa3));
    if (dir.m_x < 0.0f) {
        angle = -angle;
    }
    dir.rot(0.017453292f * angle, &dir);
    dir *= acc->getConstantFloatKirby(0xfa5);
    soKineticUtility::resetEnableEnergy(3, acc, 6, &dir, &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
    Vec2f target(acc->getWorkManageModule().getFloat(0x21000004), acc->getWorkManageModule().getFloat(0x21000005));
    Vec2f diff = target - Vec2f(acc->getPostureModule().getPos());
    float speed = stop->getSpeed().length();
    float frames = 1.0f;
    if (speed > 0.0f) {
        frames = diff.length() / speed;
        frames += 0.5f;
    }
    acc->getWorkManageModule().setInt(frames, 0x20000002);
}

// The spin dash speed (kinetic types 0x6b/0x6c keep theirs): the previous status 0x120 keeps the current x speed, the
// others grow with the charge in work int 0x20000002 (capped by 0x5dc7 unless coming from status 0x124). Work floats
// 0x21000004/0x21000005 take the speed and its 0xfb5 share, capped by 0xfba (HYPOTHESIS: the second cap test reads 0xfbb
// but clamps with 0xfba, as the original does).
void ftSonicKineticTransactor::changeKineticSpecialSDashCommon(void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() != 0x6b && acc->getKineticModule().getKineticType() != 0x6c) {
        float dashSpeed;
        if (acc->getStatusModule().getPrevStatusKind(0) == 0x120) {
            double absX = fabs(speed->m_x);
            dashSpeed = absX;
        } else {
            int charge = acc->getWorkManageModule().getInt(0x20000002);
            if (charge < 0) {
                charge = 0;
            } else if (acc->getStatusModule().getPrevStatusKind(0) != 0x124) {
                if (charge > soValueAccesser::getConstantInt(acc, 0x5dc7, 0)) {
                    charge = soValueAccesser::getConstantInt(acc, 0x5dc7, 0);
                }
            }
            dashSpeed = soValueAccesser::getConstantFloat(acc, 0xfb3, 0) + charge * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        }
        acc->getWorkManageModule().setFloat(dashSpeed, 0x21000004);
        if (acc->getWorkManageModule().getFloat(0x21000004) > soValueAccesser::getConstantFloat(acc, 0xfba, 0)) {
            acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfba, 0), 0x21000004);
        }
        acc->getWorkManageModule().setFloat(dashSpeed * soValueAccesser::getConstantFloat(acc, 0xfb5, 0), 0x21000005);
        if (acc->getWorkManageModule().getFloat(0x21000005) > soValueAccesser::getConstantFloat(acc, 0xfbb, 0)) {
            acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfba, 0), 0x21000005);
        }
    }
}

// Mode 108 (the air spin dash): the controller energy carries the dash speed in the facing direction.
void fn_27_3BD2BC(const soIntToType<108>&, void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    ftSonicKineticTransactor::changeKineticSpecialSDashCommon(pools, speed, acc);
    acc->getKineticModule().unableEnergyAll();
    soKineticUtility::resetEnableEnergy(2, acc, 0xb, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_accelMul = soValueAccesser::getConstantFloat(acc, 0xfbc, 0);
    controller->m_unk40 = 0.0f;
    controller->m_unk44 = soValueAccesser::getConstantFloat(acc, 0xfbd, 0);
    controller->m_unk48 = 0.0f;
    controller->m_speed = Vec2f(acc->getWorkManageModule().getFloat(0x21000005) * signOf(acc->getPostureModule().getLr()), 0.0f);
    controller->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb9, 0), 0.0f);
    controller->m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfbb, 0), soValueAccesser::getConstantFloat(acc, 0xfbb, 0));
    controller->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfbb, 0), soValueAccesser::getConstantFloat(acc, 0xfbb, 0));
    float speedY = speed->m_y;
    if (acc->getKineticModule().getKineticType() != 0x6b && acc->getKineticModule().getKineticType() != 0x6c &&
        acc->getStatusModule().getPrevStatusKind(0) != 0x124 && acc->getStatusModule().getPrevStatusKind(0) != 0x120) {
        speedY = soValueAccesser::getConstantFloat(acc, 0xfb7, 0);
    }
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speedY), &Vec3f(0.0f, 0.0f, 0.0f));
}

// The x speed is scaled by the Kirby-relative constant 0xfa2 before the update.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<100>&, soModuleAccesser* acc) {
    energy->m_speed = Vec2f(energy->getSpeed().m_x * acc->getConstantFloatKirby(0xfa2), energy->getSpeed().m_y);
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// Until work int 0x20000002 passes the Kirby-relative count 0x5dc5, the speed loses 0xfb1 of its length (stopping at zero).
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<101>&, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    if (work.getInt(0x20000002) <= acc->getConstantIntKirby(0x5dc5)) {
        float speed = energy->getSpeed().length();
        if (speed <= acc->getConstantFloatKirby(0xfb1)) {
            energy->m_speed = Vec2f(0.0f, 0.0f);
        } else {
            speed -= acc->getConstantFloatKirby(0xfb1);
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            dir *= speed;
            energy->m_speed = dir;
        }
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}

// Homes in on the position in work floats 0x21000004/0x21000005: the speed turns by its share of the angle still
// missing (at most 0xfa8 degrees); once the frames in work int 0x20000002 have run out it is capped by 0xfa6 and loses
// 0xfa7 of its length.
void fn_27_3BD914(ftKineticEnergyStop* energy, const soIntToType<104>&, soModuleAccesser* acc) {
    Vec2f target(acc->getWorkManageModule().getFloat(0x21000004), acc->getWorkManageModule().getFloat(0x21000005));
    // BYTES: a dead product; the original still loads its constant.
    float unused = 57.29578f * target.m_x;
    Vec2f diff = target - Vec2f(acc->getPostureModule().getPos());
    Vec2f speedDir = energy->getSpeed();
    speedDir.normalize();
    float speedAngle = atan2f(speedDir.m_y, speedDir.m_x);
    if (speedAngle < 0.0f) {
        speedAngle += 6.2831855f;
    }
    Vec2f diffDir = diff;
    diffDir.normalize();
    float diffAngle = atan2f(diffDir.m_y, diffDir.m_x);
    if (diffAngle < 0.0f) {
        diffAngle += 6.2831855f;
    }
    float turn = diffAngle - speedAngle;
    if (turn >= 3.1415927f) {
        turn -= 6.2831855f;
    }
    float length = energy->getSpeed().length();
    float frames = 1.0f;
    if (length > 0.0f) {
        frames = diff.length() / length;
    }
    if (frames > 0.0f) {
        turn /= frames;
    }
    Vec2f speed = energy->getSpeed();
    if (acc->getWorkManageModule().getInt(0x20000002) <= 0) {
        float speedSq = speed.lengthSq();
        float limit = acc->getConstantFloatKirby(0xfa6);
        if (speedSq > limit * limit) {
            speed.normalize();
            speed *= acc->getConstantFloatKirby(0xfa6);
        }
        float lengthSq = speed.lengthSq();
        float brake = acc->getConstantFloatKirby(0xfa7);
        if (lengthSq <= brake * brake) {
            speed.m_x = 0.0f;
            speed.m_y = 0.0f;
        } else {
            float remaining = speed.length();
            speed.normalize();
            speed *= remaining - brake;
        }
        double magnitude = fabs(turn);
        float absTurn = magnitude;
        if (absTurn > 0.017453292f * acc->getConstantFloatKirby(0xfa8)) {
            turn = 0.017453292f * acc->getConstantFloatKirby(0xfa8) * signOf(turn);
        }
    }
    speed.rot(turn, &speed);
    energy->m_speed = speed;
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// On the ground (touch mask 8) the acceleration and the speed limit follow the floor normal, scaled by 0xfc6/0xfc7 when
// moving along it and by 0xfc8/0xfc9 against it; the speed then brakes towards zero and the facing follows the speed.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<107>&, soModuleAccesser* acc) {
    float limit = 0.0f;
    Vec2f accel(0.0f, 0.0f);
    if (acc->getGroundModule().isTouch(8, 0) == true) {
        Vec2f normal = acc->getGroundModule().getTouchNormal(8, 0);
        double absX = fabs(normal.m_x);
        limit = absX;
        accel.m_x = normal.m_x;
        float speedDir = energy->getSpeed().m_x < 0.0f ? -1 : 1;
        float normalDir = normal.m_x < 0.0f ? -1 : 1;
        if (speedDir != normalDir) {
            accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfc8, 0);
            limit *= -soValueAccesser::getConstantFloat(acc, 0xfc9, 0);
        } else {
            accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfc6, 0);
            limit *= soValueAccesser::getConstantFloat(acc, 0xfc7, 0);
        }
    }
    energy->m_accel = accel;
    energy->m_speedLimit = Vec2f(limit + energy->m_speedLimit.m_x, -1.0f);
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
    if ((float)fabs(energy->getSpeed().m_x) <= energy->m_brake.m_x) {
        energy->m_speed = Vec2f(0.0f, 0.0f);
    } else {
        energy->m_speed = Vec2f(energy->getSpeed().m_x - energy->m_brake.m_x * signOf(energy->getSpeed().m_x), 0.0f);
    }
    float speedDir = energy->getSpeed().m_x < 0.0f ? -1 : 1;
    float lrDir = acc->getPostureModule().getLr() < 0.0f ? -1 : 1;
    if (lrDir != speedDir) {
        acc->getPostureModule().reverseLr();
        acc->getPostureModule().updateRotYLr();
    }
    double speed = fabs(energy->getSpeed().m_x);
    acc->getWorkManageModule().setFloat(speed, 0x21000004);
}

// The update runs first; the absolute x speed is then kept in work float 0x21000005.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyController* energy, const soIntToType<108>&, soModuleAccesser* acc) {
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
    double speed = fabs(energy->getSpeed().m_x);
    acc->getWorkManageModule().setFloat(speed, 0x21000005);
}

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}

// Work flag 0x22000016 asks (once) for the brake to be scaled by the constant 0xfe4.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyController* energy, const soIntToType<117>&, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().isFlag(0x22000016) == true) {
        acc->getWorkManageModule().offFlag(0x22000016);
        energy->m_brake = energy->m_brake * soValueAccesser::getConstantFloat(acc, 0xfe4, 0);
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// The speed heads for the position in work floats 0x21000004/0x21000005, spread over work int 0x20000003 frames
// (at least one); the energy is not updated here.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<115>&, soModuleAccesser* acc) {
    int frames = acc->getWorkManageModule().getInt(0x20000003);
    if (frames <= 0) {
        frames = 1;
    }
    Vec2f pos(acc->getPostureModule().getPos().m_x, acc->getPostureModule().getPos().m_y);
    Vec2f dir = Vec2f(acc->getWorkManageModule().getFloat(0x21000004), acc->getWorkManageModule().getFloat(0x21000005)) - pos;
    float dist = dir.length();
    if (frames > 1) {
        dir.normalize();
        dir.m_x *= dist / frames;
        dir.m_y *= dist / frames;
    }
    energy->m_speed = dir;
}
