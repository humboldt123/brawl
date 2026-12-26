#define WN_DEDEDE_FOLLOWER_GENERIC_BUILDER // this unit instantiates the generic weapon builder template (see the header)
#define WN_WEAPON_BUILDER
#define SO_ANIM_CMD_UNK44_ARGS // the constructor hands the three address pack lists to slot 0x44 of the command module
#define WN_WEAPON_NO_COMMON_ENERGIES // the follower builder holds no common energies (its mediator owns all five)
#define WN_WEAPON_BUILDER_CTOR_NO_FLAG
#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_DAMAGE_ACTOR_TAIL_IN_IMPL // the follower declares onHealDamage ahead of its damage-stop callback
#define WN_DAMAGE_EFFECTOR_NULL_EXTERN
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK // this article owns the weak copy of the sound accesser destructor
#define SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN // BYTES: activate calls sora_melee's copy of the table assignment
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE // this article owns the weak copy of the empty accesser base destructor
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable (empty pure slots) and its friction switches are weak copies here
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull::getButton returns the raw button mask (8 bytes, not a struct copy)
#define MT_VEC2F_MUL_NOINLINE // BYTES: the unit owns the weak copy of the Vec2f product and calls it
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_UPDATE_HELPER // BYTES: the mediator's updateEnergy passes soKineticUpdateEnergyHelper down the pools
#define WN_KINETIC_POOL_SUB_LOOPS // BYTES: link order, the per-energy update loop belongs to the sub-pool
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED // BYTES: link order, every pool level forwards clearSpeed itself
#define WN_KINETIC_MEDIATOR_LATE // BYTES: link order, the mediator template is declared after the accesser and builder templates
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR // BYTES: the upper pool levels have no destructor of their own
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the mediator and its pools are instantiated at the end of the unit
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL // BYTES: link order, the two module builders below are instantiated on use
#define WN_TEAM_MODULE_BUILDER_PARTIAL
// BYTES: link order. A parsed inline destructor of a class derived from soKineticEnergyNormal claims the base destructor's
// place among the weak functions; the fighter energies are declared without destructor bodies here.
#define FT_KINETIC_NORMAL_FAMILY_DTORS_EXTERN
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: the build data temporary's weak destructor comes right after getHeapModule
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in the Wario bike).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
// BYTES: link order, the weapon builder template is declared ahead of the parameter accesser template (the template
// members are emitted last declared first).
template <class BuildConfig> class wnWeaponBuilder;
#include <wn/dedede/wn_dedede_follower_param_accesser.h>
#include <wn/wn_module_accesser_builder.h>
// These vectors are built by their sora_melee constructors.
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 26);
FT_DOL_ARRAY_VECTOR(soAreaContactLog, 4);
FT_DOL_ARRAY_VECTOR(soAreaInstance, 2);
#include <wn/dedede/wn_dedede_follower.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

#include <mt/mt_prng.h>
#include <so/damage/so_damage_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/so_slow.h>
#include <wn/dedede/wn_dedede_waddledoo_beam.h>

// The gravity energy's weak teardown is emitted in this unit (its pool lives in the follower builder).
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }

// BYTES: the constructor calls the build data, the accessors and the module getters out of line.
#pragma dont_inline on
wnDededeFollower::wnDededeFollower(s32 articleId, const wnArticleBuildInfo& info, const wnDededeFollowerData* data) :
    wnWeaponBuilder<wnDededeFollowerModuleAccesserBuildConfig>(
        "DededeFollower", articleId, info,
        wnModuleAccesserBuildData(0x33, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_data(data), m_common(data->m_common), m_param(data->m_param), m_paramAccesser(data->m_param, data->m_common),
    m_animCmdTable0(), m_animCmdPack0(&m_animCmdTable0, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdTable1(), m_animCmdPack1(&m_animCmdTable1, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdTable2(), m_animCmdPack2(&m_animCmdTable2, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()) {
    soStatusUniqProcess* uniqProcs[26];
    uniqProcs[0] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[1] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[2] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[3] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[4] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[5] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[6] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[7] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[8] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[9] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[10] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[11] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[12] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[13] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[14] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[15] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[16] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[17] = wnDededeFollowerStatusUniqProcess::getInstance();
    uniqProcs[18] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[19] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[20] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[21] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[22] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[23] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[24] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    uniqProcs[25] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    getModuleAccesser()->getStatusModule().addRangeUniqProc(uniqProcs, 26);
    getModuleAccesser()->getCollisionHitModule().add(m_data->m_hitDataSet, 0);
    getModuleAccesser()->getAnimCmdModule().unk44(1, &m_animCmdPack0);
    getModuleAccesser()->getAnimCmdModule().unk44(2, &m_animCmdPack1);
    getModuleAccesser()->getAnimCmdModule().unk44(3, &m_animCmdPack2);
    Weapon::deactivate(false);
}
#pragma dont_inline reset

// The shared null address list of the animation command packs (sora_melee's soArrayFixedNull singleton object) behind
// the unit's own out-of-line accessor (the link map places it between the builder teardown and the follower's destructor).
#include <so/so_singleton_concrete.h>
template <>
soArrayFixedNull<const acAnimCmdConv*>* soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance() {
    return (soArrayFixedNull<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance;
}

wnDededeFollower::~wnDededeFollower() { }

// HYPOTHESIS: the kind selects the variation (parameter entry, command tables); the final follower starts at the position.
void wnDededeFollower::activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, int kind, bool isFinal) {
    int type;
    if (kind == 0) {
        type = 1;
    } else {
        type = kind == 1 ? 2 : 3;
    }
    m_moduleAccesser->getWorkManageModule().getParamAccesser();
    int life;
    if (isFinal) {
        life = m_common[kind].unk68;
    } else {
        life = m_common[kind].unk8;
    }
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, type, type, 0, 0, *pos, lr, team, life, 2, 0x80, 0, 0, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = !isFinal;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.unk44 = 0x50;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setInt(kind, 0x20000004);
    m_moduleAccesser->getWorkManageModule().setInt(kind, 0x10000005);
    wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*m_moduleAccesser->getKineticModule().getEnergy(1));
    gravity.m_speedY = 0.0f;
    gravity.m_gravity = -m_common[kind].unk38;
    gravity.m_speedLimit = -m_common[kind].unk3C;
    m_animCmdTable0 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[0][kind], 0x1c);
    m_animCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[1][kind], 0x1c);
    m_animCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[2][kind], 0x1c);
    m_moduleAccesser->getDamageModule().addDamage(m_common[kind].unk4, 0);
    m_moduleAccesser->getDamageModule().setDamageLock(true);
    if (isFinal) {
        m_moduleAccesser->getPostureModule().init(pos, lr);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000005);
        m_moduleAccesser->getStatusModule().changeStatusForce(0x15, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().onFlag(0x2200000B);
        m_moduleAccesser->getWorkManageModule().setInt(m_common[kind].unk64, 0x20000006);
    } else {
        m_moduleAccesser->getTeamModule().setHitTeam(-1);
        m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().setInt(m_common[kind].unk18, 0x20000006);
        m_moduleAccesser->getAreaModule().setWhole(false);
    }
}

void wnDededeFollower::onDeactivate() { }

void wnDededeFollower::processUpdate() {
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000001);
    Weapon::processUpdate();
}

void wnDededeFollower::processHit() {
    Weapon::processHit();
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == true &&
        moduleAccesser->getStatusModule().getStatusKind() != 0 &&
        moduleAccesser->getStatusModule().getStatusKind() != 1 &&
        moduleAccesser->getStatusModule().getStatusKind() != 8 &&
        moduleAccesser->getStatusModule().getStatusKind() != 9 &&
        moduleAccesser->getStatusModule().getStatusKind() != 0x18 &&
        moduleAccesser->getStatusModule().getStatusKind() != 0x19 &&
        moduleAccesser->getSituationModule().getKind() != 3 &&
        moduleAccesser->getAreaModule().getEnviromentElementChecker()->isWater() == true &&
        m_moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x19, moduleAccesser);
        } else {
            moduleAccesser->getStatusModule().changeStatusRequest(9, moduleAccesser);
        }
    }
}

void wnDededeFollower::toShoot(Vec3f* pos, float lr, float unk1, float unk2, bool unk3) {
    m_moduleAccesser->getPostureModule().init(pos, lr);
    m_moduleAccesser->getLinkModule().removeModelConstraint(true);
    Weapon::unlinkOwner(3);
    m_moduleAccesser->getWorkManageModule().setFloat(unk2, 0x21000005);
    m_moduleAccesser->getWorkManageModule().setFloat(unk1, 0x21000006);
    if (unk3) {
        m_moduleAccesser->getStatusModule().changeStatusForce(0x10, m_moduleAccesser);
    } else {
        m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
    }
    m_moduleAccesser->getAreaModule().setWhole(true);
}

// The Waddle Doo's beam starts at model node 1 moved by the work offsets, in the facing of the owner.
bool wnDededeFollower::activeArticle(wnDededeWaddledooBeam* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = acc->getWorkManageModule().getFloat(0x2100000A);
    offset.m_z = acc->getWorkManageModule().getFloat(0x21000009);
    pos = acc->getModelModule().getNodeGlobalPosition(1, &offset, false, false);
    float angle = acc->getWorkManageModule().getFloat(0x21000008);
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getAnmResId(), acc->getTeamModule().getTeam()->getNo(), &pos, lr, angle);
    return false;
}

// HYPOTHESIS: the link events of the Dedede fighter carry two floats after the event kind.
struct wnDededeFollowerLinkArgs {
    int m_eventKind;
    bool unk4;
    float m_value8;
    float m_valueC;
};

// The fighter's animation commands set the follower's flags with the events 0x838, 0x839 and 0x83C, and throw it with 0x83A and 0x83B.
void wnDededeFollower::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x838:
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    case 0x839:
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    case 0x83C:
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
        break;
    case 0x83A:
        if (moduleAccesser->getStatusModule().getStatusKind() == 1) {
            Vec3f pos = m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(3, ((const int*)Weapon::m_data)[2], true);
            pos.m_z = m_moduleAccesser->getGroundModule().getZ();
            float lr = m_moduleAccesser->getLinkModule().getParentLr(3);
            m_moduleAccesser->getPostureModule().init(&pos, lr);
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
            m_moduleAccesser->getWorkManageModule().setFloat(((wnDededeFollowerLinkArgs*)eventInfo)->m_valueC, 0x21000005);
            m_moduleAccesser->getWorkManageModule().setFloat(((wnDededeFollowerLinkArgs*)eventInfo)->m_value8, 0x21000006);
            Weapon::unlinkOwner(3);
            m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
        }
        break;
    case 0x83B:
        if (moduleAccesser->getStatusModule().getStatusKind() == 1) {
            Vec3f pos = m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(3, ((const int*)Weapon::m_data)[2], true);
            pos.m_z = m_moduleAccesser->getGroundModule().getZ();
            float lr = m_moduleAccesser->getLinkModule().getParentLr(3);
            m_moduleAccesser->getPostureModule().init(&pos, lr);
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
            Weapon::unlinkOwner(3);
            m_moduleAccesser->getStatusModule().changeStatusForce(0x10, m_moduleAccesser);
        }
        break;
    }
    Weapon::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// HYPOTHESIS: a sign helper of the original source (each sign is converted to float before the next is computed).
static inline float signOf(float value) {
    return value < 0.0f ? -1 : 1;
}

// HYPOTHESIS: small vector helpers of the original source, the ones the Link boomerang's bounce uses: the stack slots
// of notifyEventAnimCmd list the reflection's temporaries as a helper inlined through a second helper gives them.
// Mirrors v on a surface with unit normal n, given the dot product of the two.
static inline void reflect(Vec2f& v, const Vec2f& n, float dot) {
    v = v - (n * 2.0f) * dot;
}

// Mirrors v on a surface with unit normal n.
static inline void reflect(Vec2f& v, const Vec2f& n) {
    float dot = n.m_x * v.m_x + n.m_y * v.m_y;
    ::reflect(v, n, dot);
}

bool wnDededeFollower::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index) {
    if (Weapon::notifyEventAnimCmd(cmd, acc, index)) {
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
    case 6:
        // A walking follower that touched a slope or wall: its speed is turned along the surface.
        if (getModuleAccesser()->getWorkManageModule().getInt(0x20000004) == 2) {
            soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*acc->getKineticModule().getEnergy(0));
            wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*acc->getKineticModule().getEnergy(1));
            Vec2f speed = normal.getSpeed();
            Vec2f before = speed;
            Vec2f touch = acc->getGroundModule().getTouchNormal(static_cast<grCollStatus::TouchMask>(0xff), 0);
            float lr = acc->getPostureModule().getLr();
            speed.m_y = gravity.getSpeed().m_y;
            ::reflect(speed, touch);
            if (getModuleAccesser()->getWorkManageModule().isFlag(0x22000005) &&
                !acc->getWorkManageModule().isFlag(0x2200000C)) {
                const wnParamDededeFollowerCommon* common = &m_common[2];
                    speed.m_x = common->unk50 * lr;
                speed.m_y = common->unk28;
                acc->getWorkManageModule().onFlag(0x2200000C);
            } else if (signOf(speed.m_x) * signOf(before.m_x) < 0.0f) {
                acc->getPostureModule().setLr(-1.0f * lr);
                acc->getPostureModule().updateRotYLr();
                acc->getStageObject().updateNodeSRT();
            }
            normal.m_speed = Vec2f(speed.m_x * m_param->unk14, 0.0f);
            if (speed.m_y < 0.0f) {
                speed.m_y = 0.0f;
            }
            gravity.m_speedY = speed.m_y * m_param->unk18;
            acc->getSoundModule().playSE(static_cast<SndID>(0x401), false, false, 0);
        }
        return true;
    }
    return false;
}


void wnDededeFollower::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    float minPower = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
    if (minPower < power) {
        m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000001);
    }
    Weapon::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
}

bool wnDededeFollower::notifyEventCollisionAttackCheck(u32 flags) {
    bool result = false;
    bool checkHitStop = true;
    if (m_moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        if (flags & 2) {
            deactivate(false);
            result = true;
        } else if (flags & 1) {
            result = false;
        } else if (flags & 0x10) {
            result = false;
        } else if (flags & 4) {
            if (unkA4Bit7 == 1) {
                result = hop();
                checkHitStop = false;
            } else {
                deactivate(false);
                result = true;
            }
        } else if (flags & 8) {
            if (m_moduleAccesser->getReflectModule().isReflect() == true) {
                m_moduleAccesser->getPostureModule().reverseLr();
                m_moduleAccesser->getPostureModule().updateRotYLr();
                int team = m_moduleAccesser->getReflectModule().getTeam();
                m_moduleAccesser->getTeamModule().setTeam(team, true);
                m_moduleAccesser->getTeamModule().setHitTeam(team);
                m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                result = reflect();
                checkHitStop = false;
            }
        }
    } else {
        result = false;
    }

    if (checkHitStop) {
        if (m_moduleAccesser->getWorkManageModule().getFloat(0x11000001) > 0.0f) {
            float hitStop = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
            setHitStop(hitStop, 0, 1.0f);
        }
    }
    return result;
}

void wnDededeFollower::notifyEventCollisionHit(float power, soCollisionAttackData* attackData, u32 index, int unk, soModuleAccesser* moduleAccesser, soCollisionLog* log) {
    Weapon::notifyEventCollisionHit(power, attackData, index, unk, moduleAccesser, log);
}

void wnDededeFollower::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    updateAttackInfoStatus();
}

bool wnDededeFollower::isPickup() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return false;
    }
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
        return false;
    }
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
        return false;
    }
    return true;
}

void wnDededeFollower::had(int ownerTaskId, int nodeId, int teamNo) {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (moduleAccesser->getLinkModule().link(3, ownerTaskId)) {
        // HYPOTHESIS: the second word of the article data block is the model node of the constraint.
        m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, ((const int*)Weapon::m_data)[1], nodeId, 3, true);
        moduleAccesser->getWorkManageModule().setInt(ownerTaskId, 0x20000007);
        m_moduleAccesser->getTeamModule().setTeam(teamNo, true);
        m_moduleAccesser->getTeamModule().setHitTeam(-1);
        m_moduleAccesser->getTeamModule().setTeamOwnerId(ownerTaskId);
        moduleAccesser->getStatusModule().changeStatusForce(1, moduleAccesser);
    }
}

bool wnDededeFollower::isFinal() {
    return m_moduleAccesser->getWorkManageModule().isFlag(0x22000005);
}

bool wnDededeFollower::isPossibleDeadChange() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
    case 9:
        return false;
    }
    return !isInhaled();
}

void wnDededeFollower::toDead() {
    m_moduleAccesser->getStatusModule().changeStatusForce(8, m_moduleAccesser);
}

void wnDededeFollower::updateAttackInfoStatus() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 1:
        updateLogAttackInfo();
    }
}

bool wnDededeFollower::isCanInhaled() const {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 8:
    case 9:
        return false;
    }
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
        return false;
    }
    return Weapon::isCanInhaled();
}

bool wnDededeFollower::isCanEat() {
    if (m_moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return false;
    }
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
    case 9:
    case 0x17:
    case 0x18:
    case 0x19:
        return false;
    }
    return !isInhaled();
}
