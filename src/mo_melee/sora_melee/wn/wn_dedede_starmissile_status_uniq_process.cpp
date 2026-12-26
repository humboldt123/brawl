#define WN_DEDEDE_STARMISSILE_ACTIVATE_ONLY
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <so/so_module_accesser.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/link/so_link_event_star_shot.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <math.h>
#include <types.h>
#include <wn/dedede/wn_dedede_starmissile.h>
#include <wn/wn_kinetic_energy_normal.h>

// The star Dedede spits out: it slows down and spins while it flies, bounces off walls and tells its owner when it turns
// back or ends (the same process as Kirby's star, wn_kirby_starmissile_status_uniq_process.cpp).
class wnDededeStarmissileStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnDededeStarmissileStatusUniqProcess() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

wnDededeStarmissileStatusUniqProcess g_wnDededeStarmissileStatusUniqProcess;

void wnDededeStarmissileStatusUniqProcess::initStatus(soModuleAccesser*) { }

void wnDededeStarmissileStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    wnDededeStarmissile& missile = dynamic_cast<wnDededeStarmissile&>(moduleAccesser->getStageObject());
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
    Vec2f speed = energy.getSpeed();
    float brake = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
    moduleAccesser->getPostureModule().getLr();
    float length = speed.length();
    if (length > brake) {
        speed.m_x = speed.m_x * (length - brake) / length;
        speed.m_y = speed.m_y * (length - brake) / length;
    } else {
        speed.m_x = 0.0f;
    }
    energy.m_speed = speed;
    Vec3f rot = moduleAccesser->getModelModule().getNodeRotate(1);
    float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
    angle += missile.getData()->m_param->unk8;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    rot.m_x = angle;
    moduleAccesser->getModelModule().setNodeRotate(1, &rot);
    moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000002);
}

void wnDededeStarmissileStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    Vec3f rot = moduleAccesser->getModelModule().getNodeRotate(1);
    rot.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
    moduleAccesser->getModelModule().setNodeRotate(1, &rot);
}

// HYPOTHESIS: the native speed store after the bounce expands this member setter, as in Kirby's star.
inline void soKineticEnergyNormal::setSpeed(Vec2f* speed) {
    m_speed.m_x = speed->m_x;
    m_speed.m_y = speed->m_y;
}

// HYPOTHESIS: the bounce reflects the speed through two inline levels, as in Kirby's star.
static inline void reflectVec(Vec2f& out, const Vec2f& v, const Vec2f& n) {
    float dot = n.m_x * v.m_x + n.m_y * v.m_y;
    out = v - n * 2.0f * dot;
}

static inline void reflectSpeed(Vec2f& speed, const Vec2f& n) {
    reflectVec(speed, speed, n);
}

// The side a surface faces: -1 left, 1 right.
static inline int getSide(float normalX) {
    return normalX < 0.0f ? -1 : 1;
}

void wnDededeStarmissileStatusUniqProcess::execFixPos(soModuleAccesser* moduleAccesser) {
    int power = moduleAccesser->getWorkManageModule().getInt(0x20000000);
    for (int i = 0; i < (int)moduleAccesser->getCollisionAttackModule().getPartSize(); i++) {
        if (moduleAccesser->getCollisionAttackModule().isAttack(i, false)) {
            moduleAccesser->getCollisionAttackModule().setPower(i, power, false);
        }
    }
    if (moduleAccesser->getGroundModule().isTouch(static_cast<grCollStatus::TouchMask>(0xf7), 0)) {
        Vec2f prevSpeed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        Vec2f speed = prevSpeed;
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(0xff, 0);
        if (normal.length()) {
            reflectSpeed(speed, normal);
            wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
            energy.setSpeed(&Vec2f(speed.m_x, speed.m_y));
            if (prevSpeed.m_x * speed.m_x + prevSpeed.m_y * speed.m_y < 0.0f) {
                soLinkEventStarShot event(0x1a);
                event.m_lr = getSide(normal.m_x);
                moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
            }
        }
    }
}

void wnDededeStarmissileStatusUniqProcess::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (!moduleAccesser->getWorkManageModule().isFlag(0x22000000)) {
        soLinkEventStarShot event(0x1a);
        moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
        moduleAccesser->getWorkManageModule().onFlag(0x22000000);
    }
}
