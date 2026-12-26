#define MT_VEC3F_ADD_CONST // activate adds to the const mouth position
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the start position's sums (see mt_vector.h)
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_MUL_INLINE // BYTES: activate scales the direction with the paired-single Vec3f operator*
#define MT_VEC3F_SCALE_FRESH_REGS // BYTES: the scaled halves get their own registers (see mt_vector.h)
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)
#define WN_ZELDA_BUILDER_CTOR_WEAK // the module accesser builder constructor is a weak symbol of this unit
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define SO_EVENT_OBSERVER_MANAGE_S16 // the observer registration keeps the manage id as the s16 the article returns (so_event_presenter.h)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // the kinetic builder destructor this unit owns expands the empty mediator destructor
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define FT_MODULE_BUILDER
#define WN_POKE_ZENIGAME_WATER_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/poke/wn_poke_zenigame_water.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/reflect/so_reflect_module.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/work/so_work_manage_module_impl.h>
#include <math.h>
#include <wn/wn_activate_desc.h>
#include <mt/mt_prng.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// The stream starts this many times its size away from the mouth.
// BYTES: the unit's constant data starts with this value, which activate reads as a literal of its own.
// HYPOTHESIS: the name.
extern const float g_wnPokeZenigameWaterStartDistance = 3.0f;

wnPokeZenigameWater::wnPokeZenigameWater(s32 articleId, const wnArticleBuildInfo& info, const wnPokeZenigameWaterData* data) :
    wnWeaponBuilder<wnPokeZenigameWaterModuleAccesserBuildConfig>(
        "PokeZenigameWater", articleId, info,
        wnModuleAccesserBuildData(0x5f, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

// The weak builders this unit owns in the link order (the other units with the same configurations reuse them).
typedef wnPokeZenigameWaterModuleAccesserBuildConfig ZwBC;
template soStatusModuleBuilder<ZwBC::StatusModuleBuildConfig>::soStatusModuleBuilder(soModuleAccesser*, const soStatusData*, void*);

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeZenigameWaterModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// Registers the Pokemon water gun article class (kind 95) in the class info table during static initialization.
wnClassInfoImpl<95, wnPokeZenigameWater, wnPokeZenigameWaterData> g_wnPokeZenigameWaterClassInfo;

// Fires the water: the size is rolled between the two size parameters, the article starts that far along the
// direction from the mouth, and the speed and attack power grow with the charge.
void wnPokeZenigameWater::activate(int founderTaskId, int resourceId, int team, const Vec3f* pos, const Vec3f* dir,
                                   float lr, float chargeRatio) {
    float roll = randf();
    float size = m_param->unk14 + roll * (m_param->unk18 - m_param->unk14);
    Vec3f startPos = *pos + *dir * (size * g_wnPokeZenigameWaterStartDistance);
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, startPos, lr, team,
                        m_param->unk10, 5, 0x80, 0, 0x35f, 0);
    desc.flagsHigh = true;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = true;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.flagBit4 = true;
    Weapon::activate(&desc);
    m_moduleAccesser->getModelModule().setScale(size);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnKineticEnergyNormal& normal =
        dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    float speed = m_param->unk0 + m_param->unk4 * chargeRatio;
    Vec2f velocity(dir->m_x * speed, dir->m_y * speed);
    normal.m_speed = velocity;
    normal.m_speedTarget = Vec2f(3.4028235e38f, m_param->unkC);
    normal.m_accel = Vec2f(0.0f, -m_param->unk8);
    m_moduleAccesser->getCollisionAttackModule().setSpeed(&velocity);
    m_moduleAccesser->getPostureModule().setRot(&Vec3f(0.0f, 0.0f, 57.29578f * atan2f(dir->m_y, dir->m_x)), 0);
    updateNodeSRT();
    int reactionAdd = m_moduleAccesser->getCollisionAttackModule().getReactionAdd(0, false);
    reactionAdd += m_param->unk1C * chargeRatio;
    m_moduleAccesser->getCollisionAttackModule().setReactionAdd(0, reactionAdd, false);
}

// The water model follows the posture and points along its flight direction.
void wnPokeZenigameWater::updateNodeSRT() {
    float value = m_moduleAccesser->getPostureModule().getScale();
    Vec3f scale;
    scale.m_z = value;
    scale.m_y = value;
    scale.m_x = value;
    Vec3f rotation;
    Vec3f position;
    position = m_moduleAccesser->getPostureModule().getPos();
    rotation = m_moduleAccesser->getPostureModule().getRot(0);
    wnKineticEnergyNormal& normal =
        dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    Vec2f speed;
    Vec2f::copy(speed, normal.getSpeed());
    float x = speed.m_x;
    float y = speed.m_y;
    rotation.m_z = 57.29578f * (float)atan2(y, x);
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scale, &rotation, &position);
}

// A hit on a target ends the water stream (status 1).
bool wnPokeZenigameWater::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

// A reflector turns the water back: the horizontal speed by the reflector's speed factor, the vertical speed flipped.
bool wnPokeZenigameWater::reflect() {
    Vec3f speed;
    speed.m_x = -m_moduleAccesser->getReflectModule().getSpeedMul();
    speed.m_y = -1.0f;
    speed.m_z = 1.0f;
    Vec3f accel;
    accel.m_x = -m_moduleAccesser->getReflectModule().getSpeedMul();
    accel.m_y = 1.0f;
    accel.m_z = 1.0f;
    m_moduleAccesser->getKineticModule().mulSpeed(&speed, soKineticEnergy::AttributeFlag(1));
    m_moduleAccesser->getKineticModule().mulAccel(&accel, soKineticEnergy::AttributeFlag(1));
    return false;
}
