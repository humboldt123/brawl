#define WN_SNAKE_RGB6BULLET_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_SNAKE_RGB6SIGHT_UNIT // the sight parts header in this unit mode (as the clip unit sees it)
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_EVENT_UNIT_DTOR_INLINE
#define WN_STATUS_MODULE_KIND_COUNT_ZERO
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_COLLISION_GROUP_ALIGNED
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define SO_KINETIC_ENERGY_3F_FULL
#define SO_KINETIC_ENERGY_3F_DEFAULT_CTOR // the energy member is constructed in this unit
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_SHARED_ARRAYS_1
#define SO_OTHER_ANIM_CTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define SO_NULLABLE_INTERFACE_TWO_LEVELS // HYPOTHESIS: see so/so_null.h; the constructor of the article shows the two levels

#include <wn/wn_module_accesser_builder.h>
#include <wn/snake/wn_snake_status_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/snake/wn_snake_rgb6_bullet.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/kinetic/so_kinetic_energy_3f.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/wn_activate_desc.h>
#include <math.h>
#include <memory.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnSnakeRgb6Bullet::wnSnakeRgb6Bullet(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6BulletData* data) :
    wnWeaponBuilder<wnSnakeRgb6BulletModuleAccesserBuildConfig>(
        "SnakeRgb6Bullet", articleId, info,
        wnModuleAccesserBuildData(0x8a, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    m_moduleAccesser->getKineticModule().addEnergy(&m_energy3f, 2, soKineticEnergy::AttributeFlag(1), -1);
    Weapon::deactivate(false);
}

#define WN_ZELDA_BUILDER_CTOR_WEAK
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSnakeRgb6BulletModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// BYTES: a division through the paired-single scale of PSVECScale, expanded here: the x/y pair is scaled before z is loaded, in the same
// two registers (Vec3fScale loads both halves first).
static inline void divideVec3f(register const Vec3f* in, register Vec3f* out, float divisor) {
    register f32 scale = 1.0f / divisor;
    register f32 result, source;
    // clang-format off
    asm {
        psq_l    source, Vec3f.m_x(in), 0, 0
        ps_muls0 result, source, scale
        psq_l    source, Vec3f.m_z(in), 1, 0
        psq_st   result, Vec3f.m_x(out), 0, 0
        ps_muls0 result, source, scale
        psq_st   result, Vec3f.m_z(out), 1, 0
    }
    // clang-format on
}

// Fires the grenade from the muzzle so that it reaches the target after a fixed number of frames (constant 0x5DC0): the
// flight speed is even in x and z, and y follows a parabola whose peak lies above the higher of the two points.
void wnSnakeRgb6Bullet::activate(int founderTaskId, int finalResourceId, int team, const Vec3f* shootPos, Vec3f* target) {
    wnActivateDesc desc(founderTaskId, finalResourceId, finalResourceId, finalResourceId, -1, -1, 0, 0, *shootPos, 0.0f, team, 0, 2,
                        0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getModelModule().setScaleZ(1.0f);
    m_moduleAccesser->getEffectModule().ignoreScaleZ(true);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
    m_moduleAccesser->getWorkManageModule().setFloat(target->m_x, 0x11000001);
    m_moduleAccesser->getWorkManageModule().setFloat(target->m_y, 0x11000002);
    soKineticEnergy3f* energy = dynamic_cast<soKineticEnergy3f*>(m_moduleAccesser->getKineticModule().getEnergy(2));
    if (energy != nullptr) {
        Vec3f speed = *target - *shootPos;
        Vec3f accel(0.0f, 0.0f, 0.0f);
        float height = speed.m_y;
        speed.m_y = 0.0f;
        divideVec3f(&speed, &speed, soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc0, 0));
        float minHeight = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa0, 0);
        float peak;
        if ((float)__fabs(height) <= minHeight) {
            if (height <= 0.0f) {
                peak = target->m_y + minHeight;
            } else {
                peak = shootPos->m_y + minHeight;
            }
        } else {
            if (height <= 0.0f) {
                peak = 0.1f + shootPos->m_y;
            } else {
                peak = 0.1f + target->m_y;
            }
        }
        // The upward speed solves a * v^2 + b * v + c = 0.
        float frames = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc0, 0);
        float a = frames * frames / (4.0f * (peak - shootPos->m_y));
        float b = -frames;
        float c = -(shootPos->m_y - target->m_y);
        speed.m_y = (-b + mtSqrtf(b * b - 4.0f * a * c)) / (2.0f * a);
        accel.m_y = -(speed.m_y * speed.m_y) / (2.0f * (peak - shootPos->m_y));
        energy->m_speed3f = speed;
        energy->m_accel3f = accel;
        energy->enable();
    }
    m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc0, 0), 0x10000005);
    m_moduleAccesser->getEffectModule().req(static_cast<EfID>(0x1010004), target, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

void wnSnakeRgb6Bullet::onDeactivate() {
    m_moduleAccesser->getEffectModule().killAll(0, false, true);
}

// Turns the root node along the flight speed.
void wnSnakeRgb6Bullet::updateNodeSRT() {
    soKineticEnergy* energy = m_moduleAccesser->getKineticModule().getEnergy(2);
    Vec3f speed = energy->getSpeed3f();
    if (0.0f == energy->getSpeed3f().lengthSq()) {
        speed = Vec3f(0.0f, 0.0f, 1.0f);
    }
    float rotX = atan2f(speed.m_y, speed.m_z);
    float rotY = atan2f(speed.m_x, -speed.m_z);
    Vec3f rot(-(57.29578f * rotX), -(57.29578f * rotY), 0.0f);
    Vec3f scale;
    scale.m_x = scale.m_y = scale.m_z = m_moduleAccesser->getPostureModule().getScale();
    Vec3f pos;
    pos = m_moduleAccesser->getPostureModule().getPos();
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scale, &rot, &pos);
}

void wnSnakeRgb6Bullet::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 1) {
        Vec3f pos(m_moduleAccesser->getWorkManageModule().getFloat(0x11000001),
                  m_moduleAccesser->getWorkManageModule().getFloat(0x11000002), 0.0f);
        m_moduleAccesser->getPostureModule().setPos(&pos);
        updateNodeSRT();
        soKineticEnergy3f* energy = dynamic_cast<soKineticEnergy3f*>(m_moduleAccesser->getKineticModule().getEnergy(2));
        if (energy != nullptr) {
            energy->clearSpeed();
            energy->disable();
        }
    }
}

bool wnSnakeRgb6Bullet::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

