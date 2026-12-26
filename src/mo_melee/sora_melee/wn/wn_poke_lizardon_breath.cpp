#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // BYTES: the interpreters' presenters keep the looked-up list in a local, as in the Mario fireball
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: activate copies the Vec3f position as an aggregate (word moves), see mt_vector.h
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define WN_ARTICLE_BUILDER_DTOR_OWNER // BYTES: this unit defines the builder destructors, in the original order
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the anim cmd sub builder constructor is emitted after the module builders
#define WN_POKE_LIZARDON_BREATH_BUILD
#include <wn/wn_module_accesser_builder.h>
#include <so/reflect/so_reflect_module.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>
#include <wn/poke/wn_poke_lizardon_breath.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <memory.h>
// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <wn/wn_class_info_impl.h>
#include <mt/mt_prng.h>
#include <math.h>

// Registers the Charizard breath article class (kind 13) in the class info table during static initialization.
wnClassInfoImpl<13, wnPokeLizardonBreath, wnPokeLizardonBreathData> g_wnPokeLizardonBreathClassInfo;

wnPokeLizardonBreath::wnPokeLizardonBreath(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonBreathData* data) :
    wnWeaponBuilder<wnPokeLizardonBreathModuleAccesserBuildConfig>(
        "PokeLizardonBreath", articleId, info,
        wnModuleAccesserBuildData(13, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    Weapon::deactivate(false);
}

// BYTES: the destructors that the article destructors call, in the original order.
typedef wnPokeLizardonBreathModuleAccesserBuildConfig PlBC;
template <>
soEffectModuleBuilder<PlBC::EffectModuleBuildConfig>::~soEffectModuleBuilder() { }
template <>
soStatusModuleBuilder<PlBC::StatusModuleBuildConfig>::~soStatusModuleBuilder() { }
template <>
soInsideEventManageModuleBuilder<PlBC::InsideEventManageModuleBuildConfig, PlBC::InsideEventManageModuleTypes>::~soInsideEventManageModuleBuilder() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeLizardonBreathModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<PlBC::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

// The energy's speed setter is an inline member in the original (expanded here, a weak copy in the fighter modules).
inline void soKineticEnergyNormal::setSpeed(Vec2f* speed) {
    m_speed.m_x = speed->m_x;
    m_speed.m_y = speed->m_y;
}

void wnPokeLizardonBreath::activate(int founderTaskId, int team, const Vec3f& position, int variation,
                                    float lr, float speed, float scale, float speedMul, float angle) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, position,
                        lr, team, m_param->m_work5, 5, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setInt(variation, 0x10000006);
    m_moduleAccesser->getWorkManageModule().setInt(m_param->m_work6, 0x10000005);
    m_moduleAccesser->getWorkManageModule().setFloat(scale, 0x11000001);
    m_moduleAccesser->getGroundModule().setOffsetY(m_param->m_groundOffsetY, 0);
    m_moduleAccesser->getPostureModule().setScale(scale);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    float randomSpeed = m_param->m_speedRandMin + (m_param->m_speedRandMax - m_param->m_speedRandMin) * randf();
    speedMul *= speed * randomSpeed;
    energy.m_speed = Vec2f(lr * (speedMul * (float)cos(angle)), speedMul * (float)sin(angle));
    updateNodeSRT();
}

void wnPokeLizardonBreath::updateNodeSRT() {
    Vec3f scaling;
    float scale = m_moduleAccesser->getPostureModule().getScale();
    scaling.m_z = scale;
    scaling.m_y = scale;
    scaling.m_x = scale;
    Vec3f position = m_moduleAccesser->getPostureModule().getPos();
    Vec2f speed = m_moduleAccesser->getKineticModule().getSumSpeed(1);
    Vec3f rotation;
    float lr = m_moduleAccesser->getPostureModule().getLr();
    rotation.m_x = 57.29578f * -atan2f(speed.m_y, speed.m_x * lr);
    rotation.m_y = lr == 1.0f ? 90.0f : -90.0f;
    rotation.m_z = 0.0f;
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scaling, &rotation, &position);
}

bool wnPokeLizardonBreath::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* moduleAccesser, int index) {
    if (Weapon::notifyEventAnimCmd(cmd, moduleAccesser, index)) {
        return true;
    }
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    // Only command types 0 to 10 belong to the article.
    if (cmd->getType() <= -1 || cmd->getType() >= 11) {
        return false;
    }
    switch (cmd->getType()) {
    case 6: {
        // The flame turns toward the slope it touched, a little per command.
        wnKineticEnergyNormal& energy =
            dynamic_cast<wnKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
        Vec2f speed = energy.getSpeed();
        float magnitude = speed.length();
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(static_cast<grCollStatus::TouchMask>(0xff), 0);
        float diff = atan2f(normal.m_x, normal.m_y);
        float speedAngle = atan2f(speed.m_x, speed.m_y);
        diff = speedAngle - diff;
        moduleAccesser->getPostureModule().getLr();
        while (diff > 3.1415927f) {
            diff -= 6.2831855f;
        }
        while (diff < -3.1415927f) {
            diff += 6.2831855f;
        }
        float turn = 0.0f;
        if (diff != 0.0f) {
            float between = normal.angle(&speed);
            // BYTES: the right angle is also kept in a local that the compare does not read (the compare takes the
            // literal): that local's initialisation is what places PI/2 ahead of the two rates in the constant pool.
            // HYPOTHESIS: the original compared against a macro constant next to its three local constants.
            float half = 1.5707964f;
            double wide = fabs(between);
            float rate = wide;
            const float near = 0.02f;
            const float far = 0.5f;
            if (rate < 1.5707964f) {
                rate = near * (rate / 3.1415927f);
            } else {
                rate = far * (rate / 3.1415927f);
            }
            if (diff < 0.0f) {
                rate = -rate;
            }
            turn = between * rate;
        }
        speedAngle -= turn;
        while (speedAngle < -3.1415927f) {
            speedAngle += 6.2831855f;
        }
        while (speedAngle > 3.1415927f) {
            speedAngle -= 6.2831855f;
        }
        energy.setSpeed(&Vec2f(magnitude * sinf(speedAngle), magnitude * cosf(speedAngle)));
        return true;
    }
    }
    return false;
}

bool wnPokeLizardonBreath::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

bool wnPokeLizardonBreath::reflect() {
    int life = m_moduleAccesser->getWorkManageModule().getInt(0x10000005);
    if (life > 0) {
        float multiplier = m_moduleAccesser->getReflectModule().getLifeMul();
        life = (int)(life * multiplier);
        m_moduleAccesser->getWorkManageModule().setInt(life, 0x10000005);
    }
    return Weapon::reflect();
}

wnPokeLizardonBreath::~wnPokeLizardonBreath() { }
