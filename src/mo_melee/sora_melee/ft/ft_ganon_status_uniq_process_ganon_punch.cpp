#include <ft/ganon/ft_ganon_status_uniq_process_ganon_punch.h>
#include <ft/ft_kinetic_energy.h>
#include <math.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

// TODO: clean up - the work ids below are bare numbers; name them once the Warlock Punch work layout is known.
// HYPOTHESIS: 0x20000000 is the punch variant (0 ground, 1 air charge, 2 air), 0x20000002 the last situation,
// 0x21000004 the facing, 0x22000012..0x22000015 one-shot flags.

// MATCH-ONLY: the original inlines these members here without emitting an out-of-line copy.
inline void soKineticEnergyNormal::setSpeed(Vec2f* speed) {
    m_speed.m_x = speed->m_x;
    m_speed.m_y = speed->m_y;
}
inline void soKineticEnergyNormal::setStableSpeed(Vec2f* speed) {
    m_speedTarget.m_x = speed->m_x;
    m_speedTarget.m_y = speed->m_y;
}
inline void soKineticEnergyNormal::setBrake(Vec2f* brake) {
    m_brake.m_x = brake->m_x;
    m_brake.m_y = brake->m_y;
}

static void updateAirSpeed(soModuleAccesser* moduleAccesser);
static void applyPunchEnd(soModuleAccesser* moduleAccesser);

void ftGanonStatusUniqProcessGanonPunch::initStatus(soModuleAccesser* moduleAccesser) {
    float lr = moduleAccesser->getPostureModule().getLr();
    moduleAccesser->getWorkManageModule().setFloat(lr, 0x21000004);
}

void ftGanonStatusUniqProcessGanonPunch::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getSituationModule().getKind() == 2) {
        applyPunchEnd(moduleAccesser);
    }
}

void ftGanonStatusUniqProcessGanonPunchTurn::initStatus(soModuleAccesser* moduleAccesser) {
}

void ftGanonStatusUniqProcessGanonPunchTurn::execStatus(soModuleAccesser* moduleAccesser) {
    soSituationModule& situation = moduleAccesser->getSituationModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    int kind = situation.getKind();
    int prevKind = work.getInt(0x20000002);
    work.setInt(kind, 0x20000002);
    if (kind != prevKind) {
        ftKineticEnergyMotion& motion = dynamic_cast<ftKineticEnergyMotion&>(*moduleAccesser->getKineticModule().getEnergy(0));
        float facing = work.getFloat(0x21000004);
        if (facing != motion.m_facing) {
            motion.m_prevMotionSpeed.m_x = -motion.m_prevMotionSpeed.m_x;
            motion.m_facing = facing;
        }
    }
    if (moduleAccesser->getSituationModule().getKind() == 2) {
        applyPunchEnd(moduleAccesser);
    }
}

static void applyPunchEnd(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    soKineticModule& kinetic = moduleAccesser->getKineticModule();
    dynamic_cast<soKineticEnergyNormal&>(*kinetic.getEnergy(3));
    updateAirSpeed(moduleAccesser);
    switch (work.getInt(0x20000000)) {
    case 0:
        if (!work.isFlag(0x22000014)) {
            kinetic.changeKinetic(10, moduleAccesser);
            work.onFlag(0x22000014);
        }
        break;
    case 1: {
        float scale = moduleAccesser->getConstantFloatKirby(0xfa4);
        Vec3f speed(scale, scale, 1.0f);
        soKineticEnergy::AttributeFlag all(-1);
        kinetic.mulSpeed(&speed, all);
        break;
    }
    case 2:
        if (!work.isFlag(0x22000015)) {
            kinetic.changeKinetic(0, moduleAccesser);
            work.onFlag(0x22000015);
        }
        break;
    }
}

// BYTES: a float absolute value through an inline function (as in ft_captain_status_uniq_process_falcon_punch.cpp).
static inline float absInline(float x) { return __fabsf(x); }

static void updateAirSpeed(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& workManage = moduleAccesser->getWorkManageModule();
    if (workManage.isFlag(0x22000012) && !workManage.isFlag(0x22000013)) {
        soKineticModule& kinetic = moduleAccesser->getKineticModule();
        soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*kinetic.getEnergy(3));
        ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*kinetic.getEnergy(1));
        kinetic.changeKinetic(0, moduleAccesser);
        float stickY = moduleAccesser->getControllerModule().getStickY();
        float tiltMax = moduleAccesser->getConstantFloatKirby(0xfa1);
        float tiltMin = moduleAccesser->getConstantFloatKirby(0xfa0);
        float angleMax = moduleAccesser->getConstantFloatKirby(0xfa2);
        float tilt = absInline(stickY);
        if (tilt > tiltMax) {
            tilt = tiltMax;
        }
        float range;
        float amount = tilt - tiltMin;
        if (amount < 0.0f) {
            amount = 0.0f;
        }
        if (stickY < 0.0f) {
            amount = -amount;
        }
        range = tiltMax - tiltMin;
        float angle = 0.017453292f * (amount * angleMax / range); // degrees to radians
        float lr = moduleAccesser->getPostureModule().getLr();
        float speed = moduleAccesser->getConstantFloatKirby(0xfa3);
        Vec2f horizontal(cosf(angle), 0.0f);
        horizontal *= speed;
        horizontal.m_x *= lr;
        normal.m_speed = horizontal;
        normal.m_speedLimit = horizontal;
        normal.m_speedTarget = horizontal;
        normal.m_brake = Vec2f(0.0f, 0.0f);
        normal.enable();
        gravity.m_speedY = speed * sinf(angle);
        workManage.onFlag(0x22000013);
    }
}

ftGanonStatusUniqProcessGanonPunch g_ftGanonStatusUniqProcessGanonPunch;
ftGanonStatusUniqProcessGanonPunchTurn g_ftGanonStatusUniqProcessGanonPunchTurn;
