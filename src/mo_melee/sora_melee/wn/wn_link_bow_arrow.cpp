#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: the builder destructor is emitted after the module builders, not with the constructor
#define WN_ANIMCMD_SUB_DTOR_LATE // BYTES: the destructor follows the constructor in the original
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the weak anim cmd sub builder constructor is emitted after the module builders
#define FT_LINK_BOW_ARROW_DTOR_EXTERNAL // BYTES: the article destructor sits between activate and getData in the original .text (not in the deferred inline group)
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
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
#define WN_SITUATION_BUILDER_GENERIC // BYTES: the situation module builder is emitted in turn with the other module builders
#define WN_LINK_BOW_ARROW_FULL_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/link/wn_link_bow_arrow.h>
#include <wn/wn_class_info_impl.h>
#include <ft/ft_kinetic_energy.h>
#include <wn/wn_kinetic_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_prng.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Link bow arrow article class (kind 5) in the class info table during static initialization.
wnClassInfoImpl<5, wnLinkBowArrow, wnLinkBowArrowData> g_wnLinkBowArrowClassInfo;

// The status unique process of the arrow (wn_link_bow_arrow_status_uniq_process.cpp).
extern soStatusUniqProcess g_wnLinkBowArrowStatusUniqProcess;

wnLinkBowArrow::wnLinkBowArrow(s32 articleId, const wnArticleBuildInfo& info, const wnLinkBowArrowData* data)
    : wnWeaponBuilder<wnLinkBowArrowModuleAccesserBuildConfig>(
          "LinkBowArrow", articleId, info,
          wnModuleAccesserBuildData(5, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              static_cast<u8>(data->m_resGroupNo), 0, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)),
      m_energyGround() {
    soStatusUniqProcess* uniqProcs[3];
    uniqProcs[0] = &g_wnLinkBowArrowStatusUniqProcess;
    uniqProcs[1] = &g_wnLinkBowArrowStatusUniqProcess;
    uniqProcs[2] = &g_wnLinkBowArrowStatusUniqProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 3);
    m_moduleAccesser->getKineticModule().addEnergy(&m_energyGround, 2, soKineticEnergy::AttributeFlag(8), -1);
    wnKineticModuleImpl::setOutsideMovementGroundEnergyId(&m_moduleAccesser->getKineticModule(), 2);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnLinkBowArrowModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<wnLinkBowArrowModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }
template <>
inline wnAnimCmdModuleSubBuilder<wnLinkBowArrowModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::~wnAnimCmdModuleSubBuilder() { }
inline wnWeaponBuilder<wnLinkBowArrowModuleAccesserBuildConfig>::~wnWeaponBuilder() { }
wnLinkBowArrow::~wnLinkBowArrow() { }

void wnLinkBowArrow::activate(int founderTaskId, int resourceId, int team, float lr) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = pos;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35F;
    desc.unk48 = 0;
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getKineticModule().enableEnergy(2);
}

void wnLinkBowArrow::deactivate(bool force) {
    m_moduleAccesser->getEffectModule().killAll(0, true, true);
    Weapon::deactivate(force);
}

const wnLinkBowArrowData* wnLinkBowArrow::getData() {
    return static_cast<const wnLinkBowArrowData*>(m_data);
}

void wnLinkBowArrow::toFly(float lr, float unk2, float unk1) {
    Vec3f pos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(2, false);
    pos.m_z = m_moduleAccesser->getGroundModule().getZ();
    m_moduleAccesser->getPostureModule().init(&pos, lr);
    removeConstraint();
    m_moduleAccesser->getWorkManageModule().setFloat(unk1, 0x11000001);
    m_moduleAccesser->getWorkManageModule().setFloat(unk2, 0x11000002);
    m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
    updateNodeSRT();
}

void wnLinkBowArrow::setFlyPose() {
    soModuleAccesser* acc = m_moduleAccesser;
    float scale = acc->getPostureModule().getScale();
    Vec3f pos = acc->getPostureModule().getPos();
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*acc->getKineticModule().getEnergy(0));
    float lr = acc->getPostureModule().getLr();
    Vec2f speed = energy.getSpeed();
    float angle = speed.length() > 1.1920929e-7f ? -static_cast<float>(atan2(speed.m_y, speed.m_x * lr)) : 0.0f;
    Vec3f rot(57.29578f * angle, lr == 1.0f ? 90.0f : -90.0f, 0.0f);
    Vec3f scaleVec(scale, scale, scale);
    acc->getModelModule().setNodeSRT(0, &scaleVec, &rot, &pos);
    acc->getPostureModule().setRot(&rot, 0);
}

void wnLinkBowArrow::updateNodeSRT() {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    if (status == 1) {
        setFlyPose();
    } else if (status == 2) {
        float scale = m_moduleAccesser->getPostureModule().getScale();
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
        float table[2][8] = {{2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f},
                             {2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f}};
        u32 index = m_moduleAccesser->getWorkManageModule().getInt(0x20000000);
        switch (index) {
        case 0:
        case 2:
        case 4:
        case 6:
            rot.m_x += table[0][index] + table[1][index] * randf();
            break;
        case 1:
        case 3:
        case 5:
            rot.m_x -= table[0][index] + table[1][index] * randf();
            break;
        }
        Vec3f scaleVec(scale, scale, scale);
        m_moduleAccesser->getModelModule().setNodeSRT(0, &scaleVec, &rot, &pos);
    } else {
        StageObject::updateNodeSRT();
    }
}

bool wnLinkBowArrow::reflect() {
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
