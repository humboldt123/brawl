// The fighter's energy updates call the per-type updates below with a soIntToType<type> tag (ft/iceclimber/ft_iceclimber.h).
#define FT_POPO_KINETIC_TYPE_TAGS
#define FT_FIGHTER_ANIMCMD_LONG // the real getPartner slot of Fighter (as in ft_iceclimber.cpp)
#define FT_MODULE_BUILDER // the fighter builder chain of ft/iceclimber/ft_iceclimber.h (ftPopo for the partner cast)
#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <ft/ft_kinetic_energy_gravity.h>
#include <ft/iceclimber/ft_iceclimber.h>
#include <math.h>
#include <so/so_external_value_accesser.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <so/so_type_list.h>
#include <so/so_value_accesser.h>
#include <types.h>

// The Ice Climbers' kinetic transactor: the energy setups of the climber specific kinetic types 100-114 and the
// per-type energy updates the fighter's updateEnergy<E> (ft/iceclimber/ft_iceclimber.h) calls.
// HYPOTHESIS: the type meanings, read from the constants and work variables they use: 101-104 the Squall Hammer
// (special S, work flag 0x22000011 marks the first setup of a use), 105-106 the Blizzard air brake, 108-110 Belay
// (special Hi: 108 the rise to the partner, 112-114 the partner pulled up the rope), 111 the Belay pull of the partner.

// The energies of the mediator pools.
// MATCH-ONLY: the unit's .rodata starts with two entries no code reads (20.0 and the int 3): the pool of weak functions the
// linker dropped (TIPS.md, article .rodata leftovers).
#pragma force_active on
extern const float g_ftPopoKineticDroppedWeakPool = 20.0f;
extern const int g_ftPopoKineticDroppedWeakPoolInt = 3;
#pragma force_active reset

static inline ftKineticEnergyGravity* getGravityEnergy(void* pools) {
    return static_cast<ftKineticPoolGravityPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyController* getControllerEnergy(void* pools) {
    return static_cast<ftKineticPoolControllerPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

static inline ftKineticEnergyStop* getStopEnergy(void* pools) {
    return static_cast<ftKineticPoolStopPool*>(static_cast<ftKineticPoolJostle*>(pools))->getSub().getInstanceAt(0);
}

// HYPOTHESIS: the facing as a whole number (+1 or -1), converted to float by the callers.
static inline int signOf(float x) {
    return x < 0.0f ? -1 : 1;
}

// The finite and near-zero tests of the map's mtIsNormal / mtIsZero, expanded in place.
static inline bool mtIsNormal(float value) {
    bool result = true;
    if (((*reinterpret_cast<u32*>(&value) >> 23) & 0xFF) == 0xFF) result = false;
    return result;
}

static inline bool mtIsZero(float value);

// Both components within the epsilon.
static inline bool mtIsZero(const Vec2f& v) {
    bool result = false;
    if (mtIsZero(v.m_x) && mtIsZero(v.m_y)) result = true;
    return result;
}

static inline bool mtIsZero(float value) {
    bool result = false;
    double magnitude = __fabs(value);
    value = magnitude;
    if (value < 0.00001f) result = true;
    return result;
}

// HYPOTHESIS: a float absolute value through a double one (the fabs result is rounded back to float).
static inline double fabsDouble(double x) {
    return __fabs(x);
}

static inline float fabsFloat(float x) {
    return fabsDouble(x);
}

static inline void resetStopBrake(ftKineticEnergyStop* stop) {
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
}

// The Squall Hammer: the climber moves at a constant speed (facing-corrected, only on the first setup of a use) and the
// controller adds the stick with the given target, brake and limit.
static inline void setupSpecialSGround(soModuleAccesser* acc, void* pools, const Vec2f& entry, u32 speedConst) {
    float x = entry.m_x;
    if (!acc->getWorkManageModule().isFlag(0x22000011)) {
        float speedX = soValueAccesser::getConstantFloat(acc, speedConst, 0);
        x = speedX * signOf(acc->getPostureModule().getLr());
    }
    soKineticUtility::resetEnableEnergy(2, acc, 0x11, &Vec2f(x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfac, 0), 0x21000004);
    controller->m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfaf, 0), -1.0f);
    controller->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xbbc, 0), -1.0f);
    controller->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfaf, 0), -1.0f);
    acc->getWorkManageModule().onFlag(0x22000011);
}

static inline void setupSpecialSAir(soModuleAccesser* acc, void* pools, const Vec2f& entry, u32 riseConst, u32 gravityConst,
                                    u32 fallConst) {
    float x = entry.m_x;
    if (!acc->getWorkManageModule().isFlag(0x22000011)) {
        float speedX = soValueAccesser::getConstantFloat(acc, 0xfab, 0);
        x = speedX * signOf(acc->getPostureModule().getLr());
    }
    soKineticUtility::resetEnableEnergy(2, acc, 0x12, &Vec2f(x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->m_speed = Vec2f(x, 0.0f);
    acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfad, 0), 0x21000004);
    controller->m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb0, 0), -1.0f);
    controller->m_speedLimit = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfb0, 0), -1.0f);
    controller->m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xbd6, 0), -1.0f);
    float y = entry.m_y;
    if (!acc->getWorkManageModule().isFlag(0x22000011)) {
        y = soValueAccesser::getConstantFloat(acc, riseConst, 0);
    }
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, y), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_gravity = -soValueAccesser::getConstantFloat(acc, gravityConst, 0);
    gravity->m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, fallConst, 0);
    acc->getWorkManageModule().onFlag(0x22000011);
}

void ftPopoKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 99) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 100: {
        Vec2f entry = speed;
        soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(entry.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        if (!acc->getWorkManageModule().isFlag(0x1200003d)) {
            entry.m_y = acc->getConstantFloatKirby(0xfa0);
            acc->getWorkManageModule().onFlag(0x1200003d);
        }
        soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, entry.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
        break;
    }
    case 101:
        setupSpecialSGround(acc, pools, speed, 0xfaa);
        break;
    case 102:
        setupSpecialSGround(acc, pools, speed, 0xfaa);
        break;
    case 103:
        setupSpecialSAir(acc, pools, speed, 0xfb1, 0xfb3, 0xfb5);
        break;
    case 104:
        setupSpecialSAir(acc, pools, speed, 0xfb2, 0xfb4, 0xfb6);
        break;
    case 105:
        soKineticUtility::resetEnableEnergy(3, acc, 0, &Vec2f(speed.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        acc->getWorkManageModule().onFlag(0x22000013);
        break;
    case 106: {
        soKineticUtility::resetEnableEnergy(3, acc, 0, &Vec2f(speed.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speed.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
        ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
        if (gravity->getSpeed().m_y < 0.0f && gravity->m_fallSpeedMax > gravity->getSpeed().m_y) {
            gravity->m_speedY = -gravity->m_fallSpeedMax;
        }
        acc->getWorkManageModule().onFlag(0x22000013);
        break;
    }
    case 107: {
        float x = speed.m_x;
        if (!acc->getWorkManageModule().isFlag(0x22000011)) {
            if (soValueAccesser::getConstantFloat(acc, 0xfbf, 0) > 0.0f) {
                x /= soValueAccesser::getConstantFloat(acc, 0xfbf, 0);
            }
            acc->getWorkManageModule().onFlag(0x22000011);
        }
        soKineticUtility::resetEnableEnergy(3, acc, 0, &Vec2f(x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        break;
    }
    case 108: {
        bool result = false;
        changeKineticSub(&result, pools, &speed, acc);
        break;
    }
    case 109: {
        soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(speed.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        resetStopBrake(getStopEnergy(pools));
        soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfce, 0)),
                                            &Vec3f(0.0f, 0.0f, 0.0f));
        ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
        gravity->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfcf, 0);
        gravity->m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, 0xfd0, 0);
        break;
    }
    case 110: {
        float cosAngle = cosf(soValueAccesser::getConstantFloat(acc, 0xfd5, 0) * 0.017453292f);
        soPostureModule* posture = &acc->getPostureModule();
        float x = soValueAccesser::getConstantFloat(acc, 0xfd4, 0) * cosAngle;
        soKineticUtility::resetEnableEnergy(2, acc, 0, &Vec2f(x * posture->getLr(), 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        ftKineticEnergyController* controller = getControllerEnergy(pools);
        controller->mulXAccelMul(soValueAccesser::getConstantFloat(acc, 0xfd8, 0));
        controller->mulXSpeedMax(soValueAccesser::getConstantFloat(acc, 0xfd9, 0));
        float sinAngle = sinf(soValueAccesser::getConstantFloat(acc, 0xfd5, 0) * 0.017453292f);
        soKineticUtility::resetEnableEnergy(1, acc, 0,
                                            &Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfd4, 0) * sinAngle),
                                            &Vec3f(0.0f, 0.0f, 0.0f));
        ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
        gravity->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfd6, 0);
        gravity->m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, 0xfd7, 0);
        break;
    }
    case 111: {
        bool result = false;
        changeKineticSub1(&result, pools, &speed, acc);
        break;
    }
    case 112:
        soKineticUtility::resetEnableEnergy(3, acc, 0x16, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        break;
    case 113:
        soKineticUtility::resetEnableEnergy(3, acc, 0x16, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
        break;
    case 114: {
        bool result = false;
        changeKineticSub2(&result, pools, &speed, acc);
        break;
    }
    default:
        return;
    }
    enableOutsideEnergy(acc);
}

// Type 108: the entry speed, divided by constants 0xfbf / 0xfc0 on the first setup of a use, with its own gravity.
void ftPopoKineticTransactor::changeKineticSub(bool*, void* pools, const Vec2f* speed, soModuleAccesser* acc) {
    float x = speed->m_x;
    float y = speed->m_y;
    if (!acc->getWorkManageModule().isFlag(0x22000011)) {
        if (soValueAccesser::getConstantFloat(acc, 0xfbf, 0) > 0.0f) {
            x /= soValueAccesser::getConstantFloat(acc, 0xfbf, 0);
        }
        if (soValueAccesser::getConstantFloat(acc, 0xfc0, 0) > 0.0f) {
            y /= soValueAccesser::getConstantFloat(acc, 0xfc0, 0);
        }
        acc->getWorkManageModule().onFlag(0x22000011);
    }
    soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyStop* stop = getStopEnergy(pools);
    stop->m_accel = Vec2f(0.0f, 0.0f);
    stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
    stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, y), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfc1, 0);
    gravity->m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, 0xfc2, 0);
}

// Type 111: launch toward the partner climber (aimed a little ahead of the partner's facing and up), faster the farther
// away the partner is.
void ftPopoKineticTransactor::changeKineticSub1(bool*, void* pools, Vec2f*, soModuleAccesser* acc) {
    ftPopo* popo = dynamic_cast<ftPopo*>(acc->m_stageObject);
    if (popo == NULL) {
        return;
    }
    Fighter* partner = popo->getPartner();
    if (partner == NULL) {
        return;
    }
    Vec3f partnerPos3 = soExternalValueAccesser::getPos(partner);
    Vec2f partnerPos(partnerPos3);
    Vec3f pos3 = acc->getPostureModule().getPos();
    Vec2f diff = partnerPos - Vec2f(pos3);
    Vec2f dir = diff;
    float distance = 0.0f;
    bool normal = mtIsNormal(dir.m_x) && mtIsNormal(dir.m_y);
    if (!normal || mtIsZero(dir) == true) {
        dir = Vec2f(1.0f, 0.0f);
    } else {
        distance = dir.length();
        dir += Vec2f(soValueAccesser::getConstantFloat(acc, 0xfc9, 0) * soExternalValueAccesser::getLr(partner),
                     soValueAccesser::getConstantFloat(acc, 0xfca, 0));
        float length = dir.length();
        dir.m_x /= length;
        dir.m_y /= length;
    }
    float ratio = distance / soValueAccesser::getConstantFloat(acc, 0xfc4, 0);
    float scale = ratio + soValueAccesser::getConstantFloat(acc, 0xfc3, 0);
    dir.m_x *= scale;
    dir.m_y *= scale;
    soKineticUtility::resetEnableEnergy(2, acc, 0, &Vec2f(dir.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyController* controller = getControllerEnergy(pools);
    controller->mulXAccelMul(soValueAccesser::getConstantFloat(acc, 0xfc7, 0));
    controller->mulXSpeedMax(soValueAccesser::getConstantFloat(acc, 0xfc8, 0));
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, dir.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
    ftKineticEnergyGravity* gravity = getGravityEnergy(pools);
    gravity->m_gravity = soValueAccesser::getConstantFloat(acc, 0xfc5, 0);
    gravity->m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, 0xfc6, 0);
}

// Type 114: the common type 50 setup, then a ray 20 units behind the climber (scaled) looks for a wall to slide back
// to; a hit keeps work int 0x20000002 at 3 frames and moves there in those frames.
void ftPopoKineticTransactor::changeKineticSub2(bool*, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(50, pools, speed, acc);
    Vec3f start(acc->getGroundModule().getCenterPos(0), 0.0f);
    Vec3f ray(-20.0f, 0.0f, 0.0f);
    if (acc->getPostureModule().getLr() < 0.0f) {
        ray.m_x *= -1.0f;
    }
    ray.m_x *= acc->getPostureModule().getScale();
    Vec3f hitPos = start;
    Vec3f normal(0.0f, 1.0f, 0.0f);
    acc->getWorkManageModule().setInt(-1, 0x20000002);
    if (acc->getGroundModule().rayCheck(&start, &ray, &hitPos, &normal, true) == true) {
        acc->getWorkManageModule().setInt(3, 0x20000002);
        acc->getWorkManageModule().onFlag(0x22000011);
        ftKineticEnergyStop* stop = getStopEnergy(pools);
        float speedX = hitPos.m_x - (start.m_x + ray.m_x);
        speedX /= 3.0f;
        stop->m_speedTarget = Vec2f(-1.0f, -1.0f);
        stop->m_speedLimit = Vec2f(-1.0f, -1.0f);
        stop->m_accel = Vec2f(0.0f, 0.0f);
        stop->m_speed = Vec2f(speedX, 0.0f);
        stop->enable();
    } else {
        acc->getWorkManageModule().offFlag(0x22000011);
    }
}

static inline void updateIfActive(soKineticEnergy* energy, soModuleAccesser* acc) {
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

extern "C" {

// The Squall Hammer controller (types 101-104): the stick acceleration once the hammer has spun up (value 0x3f5 against
// constant 0xfae), a push down a slope, and a bounce off walls (reversed and scaled by 0xfb9, at least 0xfba).
void fn_27_3478AC(ftKineticEnergyController* energy, soModuleAccesser* acc) {
    float accelMul = 0.0f;
    if (soValueAccesser::getValueFloat(acc, 0x3f5, 0) >= soValueAccesser::getConstantFloat(acc, 0xfae, 0)) {
        accelMul = acc->getWorkManageModule().getFloat(0x21000004);
    }
    energy->m_accelMul = accelMul;
    if (acc->getGroundModule().isTouch(8, 0) == true) {
        float slope = acc->getGroundModule().getTouchNormal(8, 0).m_x * soValueAccesser::getConstantFloat(acc, 0xfa8, 0);
        slope += energy->getSpeed().m_x;
        energy->m_speed = Vec2f(slope, 0.0f);
    }
    updateIfActive(energy, acc);
    if ((energy->getSpeed().m_x >= 0.0f && acc->getGroundModule().isTouch(4, 0)) ||
        (energy->getSpeed().m_x <= 0.0f && acc->getGroundModule().isTouch(2, 0))) {
        if (fabsFloat(energy->getSpeed().m_x) < soValueAccesser::getConstantFloat(acc, 0xfba, 0)) {
            float sign = signOf(energy->getSpeed().m_x);
            energy->m_speed = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfba, 0) * -sign, 0.0f);
        } else {
            energy->m_speed = Vec2f(energy->getSpeed().m_x * -soValueAccesser::getConstantFloat(acc, 0xfb9, 0), 0.0f);
        }
    }
}

// The Squall Hammer gravity (types 101-104): on the first frame after work flag 0x22000012 the energy takes the summed
// main speed, and while the hammer spins (work int 0x20000002 past constant 24000) a press of the button hops it up
// (0xfb7, or 0xfb8 with work flag 0x22000010) once.
void fn_27_347C5C(ftKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().isFlag(0x22000012) == true) {
        Vec2f sum = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN));
        soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, sum.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
        if (energy->getSpeed().m_y < 0.0f && energy->m_fallSpeedMax > energy->getSpeed().m_y) {
            energy->m_speedY = -energy->m_fallSpeedMax;
        }
        acc->getWorkManageModule().offFlag(0x22000012);
        acc->getWorkManageModule().onFlag(0x22000015);
    }
    if (acc->getWorkManageModule().getInt(0x20000002) >= soValueAccesser::getConstantInt(acc, 24000, 0)) {
        if ((acc->getControllerModule().getTrigger() & soController::getButtonMask(soController::Pad_Button_Special)) &&
            !acc->getWorkManageModule().isFlag(0x22000015)) {
            float hop = soValueAccesser::getConstantFloat(acc, 0xfb7, 0);
            if (acc->getWorkManageModule().isFlag(0x22000010) == true) {
                hop = soValueAccesser::getConstantFloat(acc, 0xfb8, 0);
            }
            energy->m_speedY = hop + energy->getSpeed().m_y;
            energy->enable();
            acc->getWorkManageModule().setInt(0, 0x20000002);
            acc->getSituationModule().setKind(Situation_Air, false);
        }
    }
    updateIfActive(energy, acc);
}

// Type 110 controller: a wall bounce that also turns the climber around.
void fn_27_347F90(ftKineticEnergyController* energy, const soIntToType<110>&, soModuleAccesser* acc) {
    if ((energy->getSpeed().m_x >= 0.0f && acc->getGroundModule().isTouch(4, 0)) ||
        (energy->getSpeed().m_x <= 0.0f && acc->getGroundModule().isTouch(2, 0))) {
        energy->m_speed = Vec2f(energy->getSpeed().m_x * -soValueAccesser::getConstantFloat(acc, 0xfd3, 0), 0.0f);
        soPostureModule* posture = &acc->getPostureModule();
        posture->setLr(posture->getLr() * -1.0f);
        acc->getPostureModule().updateRotYLr();
    }
    updateIfActive(energy, acc);
}

// Type 112 stop: close the gap to the target position (work floats 0x21000004 / 0x21000005) by the share 1 - 0xfda.
void fn_27_34819C(ftKineticEnergyStop* energy, const soIntToType<112>&, soModuleAccesser* acc) {
    Vec2f gap(acc->getWorkManageModule().getFloat(0x21000004) - acc->getPostureModule().getPos().m_x,
              acc->getWorkManageModule().getFloat(0x21000005) - acc->getPostureModule().getPos().m_y);
    gap *= 1.0f - soValueAccesser::getConstantFloat(acc, 0xfda, 0);
    energy->m_speed = gap;
}

// Type 113 stop: move straight to the target position, at most 0xfcb per frame.
void fn_27_3482C8(ftKineticEnergyStop* energy, const soIntToType<113>&, soModuleAccesser* acc) {
    Vec2f step(acc->getWorkManageModule().getFloat(0x21000004) - acc->getPostureModule().getPos().m_x,
               acc->getWorkManageModule().getFloat(0x21000005) - acc->getPostureModule().getPos().m_y);
    if (step.length() > soValueAccesser::getConstantFloat(acc, 0xfcb, 0)) {
        step.normalize();
        float maxStep = soValueAccesser::getConstantFloat(acc, 0xfcb, 0);
        step.m_x *= maxStep;
        step.m_y *= maxStep;
    }
    energy->m_speed = step;
}

// Type 114 stop: the wall slide of changeKineticSub2 runs for its frame count, then stops.
void fn_27_348450(ftKineticEnergyStop* energy, const soIntToType<114>&, soModuleAccesser* acc) {
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        energy->m_speed = Vec2f(0.0f, 0.0f);
        energy->disable();
    } else {
        acc->getWorkManageModule().decInt(0x20000002);
        if (acc->getWorkManageModule().getInt(0x20000002) < 0) {
            energy->m_speed = Vec2f(0.0f, 0.0f);
        }
    }
}

}
