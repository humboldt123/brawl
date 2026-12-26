#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the weak anim cmd sub builder constructor is emitted after the module builders
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value (so_event_presenter.h)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/yoshi/wn_yoshi_tamago.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <memory.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Yoshi egg article class (kind 60) in the class info table during static initialization.
wnClassInfoImpl<60, wnYoshiTamago, wnYoshiTamagoData> g_wnYoshiTamagoClassInfo;

// BYTES: the module accesser builder destructor is defined before the article constructor, so the status and motion builder
// destructors are emitted right after the weapon builder's. Inlining is off here so that it calls them.
#define WN_ARTICLE_BUILDER_DTOR_IN_CLASS // the shared constructor header below leaves this destructor to the unit
#pragma dont_inline on
inline soModuleAccesserBuilder<wnYoshiTamagoModuleAccesserBuildConfig>::~soModuleAccesserBuilder() { }
#pragma dont_inline reset

wnYoshiTamago::wnYoshiTamago(s32 articleId, const wnArticleBuildInfo& info, const wnYoshiTamagoData* data) :
    wnWeaponBuilder<wnYoshiTamagoModuleAccesserBuildConfig>(
        "YoshiTamago", articleId, info,
        wnModuleAccesserBuildData(60, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnYoshiTamagoModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<wnYoshiTamagoModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

// Shells use a model constraint on the captured fighter. A free egg instead
// starts at Yoshi's mouth and is given its trajectory by shoot().
void wnYoshiTamago::activate(int founderTaskId, int resourceId, int team,
                            const Vec3f* position, u32 captureNode, float lr) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *position, lr, team, 0, 2,
                        0x80, 0, 0x35f, 0);
    desc.flagBit7 = true;
    desc.flagBit6 = captureNode == 0xffffffffu;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = true;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    if (captureNode != 0xffffffffu) {
        soLinkModule& link = m_moduleAccesser->getLinkModule();
        link.setModelConstraintPosOrt(3, 1, captureNode, 8, true);
        link.setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Scale, true);
        link.setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Visibility, false);
        m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
    } else {
        m_moduleAccesser->getWorkManageModule().offFlag(0x12000003);
    }
    m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
    updateNodeSRT();
}

// The side a horizontal value points to: -1 or 1.
static inline float getSide(float x) {
    return x < 0.0f ? -1 : 1;
}

void wnYoshiTamago::shoot(const Vec3f* position, const Vec2f* speed, float spinFactor) {
    soPostureModule* posture = &m_moduleAccesser->getPostureModule();
    soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
    wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    soKineticEnergyRotNormal& rotation = dynamic_cast<soKineticEnergyRotNormal&>(*kinetic.getEnergy(1));
    removeConstraint();
    posture->setPos(const_cast<Vec3f*>(position));
    updateNodeSRT();
    m_moduleAccesser->getStatusModule().changeStatusRequest(0, m_moduleAccesser);

    // Preserve the native percent/radian/degree conversions and their rounding.
    Vec3f spin;
    spin.m_x = 0.0f;
    spin.m_y = 0.0f;
    float spinRadians = 0.0f;
    if (m_param->spinPercent != 0.0f) {
        spinRadians = (0.01f * m_param->spinPercent) * (0.017453292f * spinFactor);
    }
    spin.m_z = 57.29578f * spinRadians;
    float facingSign = getSide(posture->getLr());
    float velocitySign = getSide(speed->m_x);
    if (velocitySign != facingSign) spin.m_z = -spin.m_z;
    spin.m_z *= -posture->getLr();
    rotation.m_rotSpeed = spin;
    Vec2f accel(0.0f, -m_param->gravity);
    Vec2f limit = movement.m_speedLimit;
    limit.m_x = speed->m_x;
    limit.m_y = m_param->speedLimitY;
    movement.m_speed = *speed;
    movement.m_accel = accel;
    movement.m_speedTarget = limit;
    movement.m_speedLimit = limit;
}

struct wnYoshiTamagoReleaseEvent : soLinkEventArgs {
    wnYoshiTamagoReleaseEvent() : soLinkEventArgs(0x837) { }
};

void wnYoshiTamago::onDeactivate() {
    // Only a shell that is still holding a victim must send the release event.
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000003)) {
        wnYoshiTamagoReleaseEvent event;
        m_moduleAccesser->getLinkModule().sendEventParents(3, event);
    }
}

void wnYoshiTamago::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc,
                                   StageObject* sender, int selector) {
    switch (event->m_eventKind) {
    case 0x20: {
        Vec3f pos, rot, posRange, rotRange;
        rotRange.m_x = 0.0f; rotRange.m_y = 0.0f; rotRange.m_z = 0.0f;
        posRange.m_x = 0.0f; posRange.m_y = 0.0f; posRange.m_z = 0.0f;
        rot.m_x = 0.0f; rot.m_y = 0.0f; rot.m_z = 0.0f;
        pos.m_x = 0.0f; pos.m_y = 0.0f; pos.m_z = 0.0f;
        acc->getEffectModule().req(static_cast<EfID>(0x50003), 1, &pos, &rot,
                                   1.0f, &posRange, &rotRange, false, 0);
        // Fall through: the event also removes the shell.
    }
    case 0:
    case 2:
        m_moduleAccesser->getWorkManageModule().offFlag(0x12000003);
        soArticle::setNotifyArticleEventRemove(acc);
        if (isActive() == true) deactivate(false);
        break;
    default:
        Weapon::notifyEventLink(event, acc, sender, selector);
        break;
    }
}

bool wnYoshiTamago::notifyEventCollisionAttackCheck(u32 flags) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        if (flags & 3) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
            return false;
        }
        if (flags & 0x10) return false;
        if (flags & 4) {
            if (unkA4Bit7 == 1) return hop();
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
            return false;
        }
        if ((flags & 8) && m_moduleAccesser->getReflectModule().isReflect() == true) {
            reflectSettingTeam();
            wnKineticEnergyNormal& movement = dynamic_cast<wnKineticEnergyNormal&>(
                *m_moduleAccesser->getKineticModule().getEnergy(0));
            Vec2f speed = movement.getSpeed();
            // Reflection turns downward motion upward before the generic speed
            // reflection is applied. Upward motion retains its vertical sign.
            if (speed.m_y < 0.0f) {
                speed.m_y *= -1.0f;
                movement.m_speed = speed;
            }
            return reflect();
        }
    }
    return false;
}

