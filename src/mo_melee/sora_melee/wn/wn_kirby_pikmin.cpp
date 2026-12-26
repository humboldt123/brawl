#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_KIRBY_PIKMIN_UNIT // the complete article class (wn/pikmin/wn_kirby_pikmin.h)
#define SO_OTHER_ANIM_CTOR // the motion builder owns one other-animation slot (constructed and destroyed as an array)
#define WN_TRANSITION_CTOR_INLINE // the motion builder constructor of this unit expands the transition module constructor
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // BYTES: the interpreters' presenters keep the looked-up list in a local
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_PLAIN // BYTES: the table assignment tests the copied pointer directly (so_array.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define FT_PIKACHU_WEAPON_MOTION_DTOR // BYTES: the motion module builder destructor is a call, emitted before the parameter accesser's
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the anim cmd sub builder constructor is emitted after the module builders
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define SO_BUILD_DATA_SLOPE_LIMIT_EXTERNAL // BYTES: another unit owns the slope limit getter, so its 20.0 is not in this pool
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <so/so_value_accesser.h>
#include <wn/pikmin/wn_kirby_pikmin.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_singleton_concrete.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Kirby's Pikmin article class (kind 150) in the class info table during static initialization.
wnClassInfoImpl<150, wnKirbyPikmin, wnKirbyPikminData> g_wnKirbyPikminClassInfo;

wnKirbyPikmin::wnKirbyPikmin(s32 articleId, const wnArticleBuildInfo& info, const wnKirbyPikminData* data) :
    wnWeaponBuilder<wnKirbyPikminModuleAccesserBuildConfig>(
        "KirbyPikmin", articleId, info,
        wnModuleAccesserBuildData(150, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param), m_data(data), m_animCmdTable0(),
    m_animCmdPack0(&m_animCmdTable0, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_animCmdTable1(),
    m_animCmdPack1(&m_animCmdTable1, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_animCmdTable2(),
    m_animCmdPack2(&m_animCmdTable2, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_hitStatusTable() {
    m_moduleAccesser->getAnimCmdModule().unk44(1, &m_animCmdPack0);
    m_moduleAccesser->getAnimCmdModule().unk44(2, &m_animCmdPack1);
    m_moduleAccesser->getAnimCmdModule().unk44(3, &m_animCmdPack2);
    m_moduleAccesser->getVisibilityModule().setStatusDefault(0, 0, true);
    m_moduleAccesser->getVisibilityModule().setDefaultAll();
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000006);
    Weapon::deactivate(false);
}

template <>
soMotionModuleBuilder<wnKirbyPikminModuleAccesserBuildConfig::MotionModuleBuildConfig>::~soMotionModuleBuilder() { }
wnKirbyPikminParamAccesser::~wnKirbyPikminParamAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnKirbyPikminModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<wnKirbyPikminModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

// Starts the Pikmin on the given variation (the color): the article tables point at the animation commands of the variation, and
// the movement energy starts cleared, without limits, and switched off.
void wnKirbyPikmin::activate(int variation, const Vec3f* position, int founderTaskId, u32 resourceId, int teamNo, float lr, float motRate) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, variation, 0, *position, lr, teamNo, 0, 2, 0x80, 0,
                        0, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    desc.unk44 = 0x50;
    Weapon::activate(&desc);
    m_animCmdTable0 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTable[0][variation], 4);
    m_animCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTable[1][variation], 4);
    m_animCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTable[2][variation], 4);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getWorkManageModule().setFloat(motRate, 0x21000000);
    m_moduleAccesser->getWorkManageModule().setInt(variation, 0x10000005);
    wnKineticEnergyNormal* movement = dynamic_cast<wnKineticEnergyNormal*>(
        m_moduleAccesser->getKineticModule().getEnergy(0));
    if (movement) {
        movement->m_speed = Vec2f(0.0f, 0.0f);
        movement->m_accel = Vec2f(0.0f, 0.0f);
        movement->m_speedTarget = Vec2f(-1.0f, -1.0f);
        movement->m_brake = Vec2f(-1.0f, -1.0f);
        movement->m_speedLimit = Vec2f(-1.0f, -1.0f);
        movement->disable();
    }
}

// Status 2: the Pikmin keeps its horizontal speed and slows down with the variation's brake.
void wnKirbyPikmin::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 2) {
        wnKineticEnergyNormal* movement = dynamic_cast<wnKineticEnergyNormal*>(
            m_moduleAccesser->getKineticModule().getEnergy(0));
        if (movement) {
            const float* parameters = m_data->m_speedTable[m_moduleAccesser->getWorkManageModule().getInt(0x10000005)];
            movement->m_speed = Vec2f(movement->getSpeed().m_x, 0.0f);
            movement->m_speedTarget = Vec2f(0.0f, 0.0f);
            movement->m_brake = Vec2f(parameters[5], -1.0f);
            movement->m_speedLimit = Vec2f(parameters[6], 0.0f);
            movement->onConsiderGroundFriction();
        }
    }
}

void wnKirbyPikmin::shoot(Vec3f* position, float lr) {
    if (m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
        m_moduleAccesser->getLinkModule().removeModelConstraint(true);
    }
    m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
    m_moduleAccesser->getPostureModule().setPos(position);
    m_moduleAccesser->getPostureModule().setLr(lr);
    updateNodeSRT();
    wnKineticEnergyNormal* movement = dynamic_cast<wnKineticEnergyNormal*>(
        m_moduleAccesser->getKineticModule().getEnergy(0));
    if (movement) {
        const float* parameters = m_data->m_speedTable[m_moduleAccesser->getWorkManageModule().getInt(0x10000005)];
        movement->m_speed = Vec2f(parameters[2] * (m_moduleAccesser->getPostureModule().getLr() < 0.0f ? -1 : 1), parameters[4]);
        float speedLimitX = parameters[3];
        movement->m_accel = Vec2f(0.0f, -parameters[0]);
        movement->m_speedLimit = Vec2f(speedLimitX, parameters[1]);
        movement->enable();
    }
}

bool wnKirbyPikmin::notifyEventCollisionAttackCheck(u32 flags) {
    if ((flags & 7) != 0) {
        return false;
    }
    int reflected = 0;
    if ((flags & 8) != 0) {
        if (m_moduleAccesser->getReflectModule().isReflect() == 1) {
            reflected = 1;
        }
    }
    if (reflected != 0) {
        Vec2f accel(1.0f, 1.0f);
        float speedY = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA0, 0);
        Vec2f speed(-m_moduleAccesser->getReflectModule().getSpeedMul(), speedY);
        return reflectRequest(&speed, &accel);
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

bool wnKirbyPikmin::reflectRequest(const Vec2f* speedMul, const Vec2f* accelMul) {
    m_moduleAccesser->getPostureModule().reverseLr();
    m_moduleAccesser->getPostureModule().updateRotYLr();
    int team = m_moduleAccesser->getReflectModule().getTeam();
    m_moduleAccesser->getTeamModule().setTeam(team, true);
    m_moduleAccesser->getTeamModule().setHitTeam(team);
    m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
    if (speedMul->m_x != 1.0f || speedMul->m_y != 1.0f) {
        m_moduleAccesser->getKineticModule().mulSpeed(&Vec3f(speedMul->m_x, speedMul->m_y, 1.0f), soKineticEnergy::AttributeFlag(1));
    }
    if (accelMul->m_x != 1.0f || accelMul->m_y != 1.0f) {
        m_moduleAccesser->getKineticModule().mulAccel(&Vec3f(accelMul->m_x, accelMul->m_y, 1.0f), soKineticEnergy::AttributeFlag(1));
    }
    return false;
}

wnKirbyPikmin::~wnKirbyPikmin() { }
