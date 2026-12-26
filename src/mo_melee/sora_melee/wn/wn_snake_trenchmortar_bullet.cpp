#define MT_VEC3F_ADD_CONST // activate adds to the const muzzle position
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the start position's sums (see mt_vector.h)
#define MT_VEC3F_SCALE_XY_IN_PLACE // BYTES: the offset's x/y half is scaled in place (see mt_vector.h)
#define MT_VEC3F_MUL_INLINE // MATCH-ONLY: activate scales the muzzle offset with the inline paired-single multiply.
#define WN_SNAKE_TRENCHMORTAR_BULLET_UNIT // the shell's own unit: the real class and its builders
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_EVENT_UNIT_DTOR_INLINE
#define WN_STATUS_MODULE_KIND_COUNT_ZERO
#define SO_EVENT_OBSERVER_MANAGE_S16
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_COLLISION_GROUP_ALIGNED
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR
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
#include <wn/wn_module_accesser_builder.h>
#include <wn/snake/wn_snake_trench_mortar_bullet_def.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/collision/so_collision_log.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/reflect/so_reflect_module.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <so/so_kinetic_energy_rot_normal.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnSnakeTrenchMortarBullet::wnSnakeTrenchMortarBullet(s32 articleId, const wnArticleBuildInfo& info,
                                                     const wnSnakeTrenchMortarBulletData* data) :
    wnWeaponBuilder<wnSnakeTrenchMortarBulletModuleAccesserBuildConfig>(
        "SnakeTrenchMortarBullet", articleId, info,
        wnModuleAccesserBuildData(0x14, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    soCollisionSearchEventObserver(static_cast<soEventManager&>(m_moduleAccesser->getEventManageModule()).getManageId(), -1),
    m_param(data->m_param), m_flyProcess(data->m_param), unk220C(0.0f, 0.0f, 0.0f),
    m_energyGravity(0.0f, -data->m_param->m_gravity, data->m_param->m_speedLimit), unk222C(0.0f) {
    m_moduleAccesser->getKineticModule().addEnergy(&m_energyGravity, 2, soKineticEnergy::AttributeFlag(1), -1);
    soStatusUniqProcess* uniqProcs[1];
    uniqProcs[0] = &m_flyProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 1);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSnakeTrenchMortarBulletModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// A shell leaves the muzzle: it starts at the muzzle plus the parameter offset (mirrored with the facing), takes a
// random horizontal speed and a vertical speed blended between the two parameter ends by the mortar's charge value, and
// spins on its own.
// TODO(wave10): 92%. The original keeps a dead stack copy of the muzzle position and needs one saved register less.
void wnSnakeTrenchMortarBullet::activate(int founderTaskId, int etcResourceId, int team, const Vec3f* pos, const Vec3f* dir, float lr, float charge) {
    unk220C = *dir;
    unk222C = charge;
    wnActivateDesc desc(founderTaskId, etcResourceId, etcResourceId, etcResourceId, -1, -1, 0, 0, Vec3f(*pos), lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    Vec3f offset(m_param->m_offsetX, m_param->m_offsetY, m_param->m_offsetZ);
    if (lr < 0.0f) {
        offset.m_x = -offset.m_x;
    }
    float scale = m_moduleAccesser->getPostureModule().getScale();
    Vec3fScale(&offset, &offset, scale);
    m_moduleAccesser->getPostureModule().setPos(&(*pos + offset));
    m_moduleAccesser->getWorkManageModule().setInt(m_param->m_life, 0x10000005);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnKineticEnergyNormal* normal = dynamic_cast<wnKineticEnergyNormal*>(m_moduleAccesser->getKineticModule().getEnergy(0));
    wnKineticEnergyGravity* gravity = dynamic_cast<wnKineticEnergyGravity*>(m_moduleAccesser->getKineticModule().getEnergy(2));
    if (normal != NULL && gravity != NULL) {
        Vec2f speed(randaf() * m_param->m_speedRand, 0.0f);
        normal->m_speed = speed;
        gravity->m_speedY = (1.0f - unk222C) * m_param->m_speedA + unk222C * m_param->m_speedB;
        gravity->enable();
    }
    soKineticEnergyRotNormal* rotation = dynamic_cast<soKineticEnergyRotNormal*>(m_moduleAccesser->getKineticModule().getEnergy(1));
    if (rotation != NULL) {
        rotation->m_rotSpeed = Vec3f(0.0f, 0.0f, m_param->m_rotSpeed);
        rotation->m_speedTarget = Vec3f(0.0f, 0.0f, 0.0f);
        rotation->m_brake = Vec3f(0.0f, 0.0f, m_param->m_rotBrake);
    }
    m_moduleAccesser->getPostureModule().setRot(&unk220C, 2);
    Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
    rot.m_z = rot.m_z + 90.0f * randf();
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    updateNodeSRT();
}

void wnSnakeTrenchMortarBullet::updateNodeSRT() {
    float scale = m_moduleAccesser->getPostureModule().getScale();
    Vec3f scaleVec(scale, scale, scale);
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    Vec3f rot1 = m_moduleAccesser->getPostureModule().getRot(1);
    Vec3f rot0 = m_moduleAccesser->getPostureModule().getRot(0);
    Vec3f rot2 = m_moduleAccesser->getPostureModule().getRot(2);
    m_moduleAccesser->getModelModule().setNodeRotate(2, &rot0);
    m_moduleAccesser->getModelModule().setNodeRotate(1, &rot1);
    m_moduleAccesser->getModelModule().setNodeRotate(0, &rot2);
    m_moduleAccesser->getModelModule().setNodeScale(0, &scaleVec);
    m_moduleAccesser->getModelModule().setNodeTranslate(0, &pos);
}

void wnSnakeTrenchMortarBullet::processHit() {
    StageObject::processHit();
}

void wnSnakeTrenchMortarBullet::processCollision() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000004);
    }
    StageObject::processCollision();
}

void wnSnakeTrenchMortarBullet::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser*) {
    if (collisionLog == nullptr) {
        return;
    }
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        if (collisionLog->m_kind == 3) {
            if (collisionLog->m_teamNo != m_moduleAccesser->getTeamModule().getTeam()->getNo() &&
                m_moduleAccesser->getReflectModule().isReflect() == 1) {
                m_moduleAccesser->getWorkManageModule().onFlag(0x22000005);
            }
        } else {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
    }
}

bool wnSnakeTrenchMortarBullet::notifyEventCollisionSearchCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000005);
            m_moduleAccesser->getPostureModule().reverseLr();
            m_moduleAccesser->getPostureModule().updateRotYLr();
            int team = m_moduleAccesser->getReflectModule().getTeam();
            m_moduleAccesser->getTeamModule().setTeam(team, true);
            m_moduleAccesser->getTeamModule().setHitTeam(team);
            m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
            m_moduleAccesser->getKineticModule().mulSpeed(&Vec3f(-m_moduleAccesser->getReflectModule().getSpeedMul(), 1.0f, 1.0f),
                                                          soKineticEnergy::AttributeFlag(1));
        }
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
            return true;
        }
    }
    return false;
}

bool wnSnakeTrenchMortarBullet::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

