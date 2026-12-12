#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define WN_WEAPON_BUILDER
#define MT_VEC2F_SUB_MEMBER
#include <wn/pikmin/wn_pikmin_dolfin_kinetic_transactor.h>
#include <math.h>
#include <mt/mt_common.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <st/stage.h>
#include <wn/wn_kinetic_transactor.h>

// The Dolfin kinetic transactor: its own unit after the Dolfin article (its float literals start a new pool).

// HYPOTHESIS: the energy of the mediator's instance pool is reached through the pool's getEnergy overload selected by an
// empty soIntToType<pool level> tag; the value-initialized tag is the zero byte stored before the lookup.
static inline wnPikminDolfinKineticPools* getPools(void* pools) { return static_cast<wnPikminDolfinKineticPools*>(pools); }

static inline double fabsDouble(double x) { return __fabs(x); }
static inline float fabsFloat(float x) { return fabsDouble(x); }

static inline void setSpeedLimit(soKineticEnergyNormal* energy, const Vec2f& limit) { energy->m_speedLimit = limit; }

void wnPikminDolfinKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* moduleAccesser) {
    if (mode <= 0x1f) {
        wnKineticTransactor::changeKinetic(mode, pools, moduleAccesser);
    } else {
        switch (mode) {
        case 0x20: {
            wnPikminDolfinKineticTransactor empty = {};
            empty.changeKineticSub(pools, moduleAccesser);
            break;
        }
        case 0x21: {
            wnPikminDolfinKineticTransactor empty = {};
            empty.changeKineticSub1(pools, moduleAccesser);
            break;
        }
        case 0x22: {
            wnPikminDolfinKineticTransactor empty = {};
            break;
        }
        case 0x23: {
            wnPikminDolfinKineticTransactor empty = {};
            break;
        }
        }
    }
}

void wnPikminDolfinKineticTransactor::changeKineticSub(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    Stage* stage = Stage::getInstance();
    if (stage != NULL) {
        Vec3f target(0.0f, 0.0f, 0.0f);
        stage->getKirifudaPos(&target, 2);
        Vec3f cur3 = acc->getPostureModule().getPos();
        Vec2f diff = Vec2f(target.m_x, target.m_y) - Vec2f(cur3);
        float time = 0.0f;
        if (diff.m_y > 0.0f) {
            float height = fabsFloat(diff.m_y);
            time = mtSqrtf((height * 2.0f) / soValueAccesser::getConstantFloat(acc, 0xfa1, 0));
            if (time <= 0.0f) {
                time = 0.0f;
            }
        }
        float minTime = soValueAccesser::getConstantFloat(acc, 0xfa6, 0);
        if (time < minTime) {
            time = minTime;
        }
        float speedX = diff.m_x / time;
        soKineticEnergyNormal* normal = getPools(pools)->getEnergy(soIntToType<0>());
        *normal = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), Vec2f(0.0f, 0.0f),
                                        Vec2f(-1.0f, -1.0f), false, false);
        normal->m_speed = Vec2f(speedX, 0.0f);
        normal->m_accel = Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfa1, 0));
        setSpeedLimit(normal, Vec2f(soValueAccesser::getConstantFloat(acc, 4000, 0),
                                    soValueAccesser::getConstantFloat(acc, 0xfa2, 0)));
        normal->enable();
        float angle = stage->getKirifudaAngle(2);
        acc->getWorkManageModule().setInt((int)time, 0x20000001);
        float rate = angle / time;
        acc->getWorkManageModule().setFloat(rate, 0x21000001);
    }
}

void wnPikminDolfinKineticTransactor::changeKineticSub1(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal = getPools(pools)->getEnergy(soIntToType<0>());
    *normal = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), Vec2f(0.0f, 0.0f),
                                    Vec2f(-1.0f, -1.0f), false, false);
    normal->m_speed = Vec2f(0.0f, soValueAccesser::getConstantFloat(acc, 0xfa4, 0));
    normal->enable();
    double fallMagnitude = __fabs(normal->getSpeed().m_y);
    float fallSpeed = fallMagnitude;
    float time = acc->getPostureModule().getPos().m_y / fallSpeed;
    acc->getWorkManageModule().setInt((int)time, 0x20000000);
    Stage* stage = Stage::getInstance();
    if (stage != NULL) {
        float angle = stage->getKirifudaAngle(2);
        float minTime = soValueAccesser::getConstantFloat(acc, 0xfa6, 0);
        if (time < minTime) {
            time = minTime;
        }
        float rate = -(angle / time);
        acc->getWorkManageModule().setFloat(rate, 0x21000000);
    }
}
