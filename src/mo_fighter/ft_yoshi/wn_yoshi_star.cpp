#define IP_INPUT_BUTTON_RAW
#define MT_VEC2F_ASSIGN_NOINLINE
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
// BYTES: link order, the classes are defined in this order (weak copies come out in reverse definition order).
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/yoshi/wn_yoshi_star_build.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <ac/ac_anim_cmd_impl.h>

wnYoshiStar::wnYoshiStar(s32 articleId, const wnArticleBuildInfo& info, const wnYoshiStarData* data) :
    wnWeaponBuilder<wnYoshiStarModuleAccesserBuildConfig>(
        "YoshiStar", articleId, info,
        wnModuleAccesserBuildData(0x3b, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

void wnYoshiStar::activate(int founderTaskId, int team, float lr, Vec3f* pos) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    // The consumer reads only the upper two bits of the second flag byte.
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnKineticEnergyNormal& normal = dynamic_cast<wnKineticEnergyNormal&>(
        *m_moduleAccesser->getKineticModule().getEnergy(0));
    // Preserve the default horizontal limit while applying the spawn tunings.
    Vec2f speed;
    Vec2f accel;
    Vec2f limit = normal.m_speedLimit;
    speed.m_x = m_param->horizontalSpeed * lr;
    speed.m_y = m_param->verticalSpeed;
    accel.m_x = m_param->horizontalAcceleration * lr;
    accel.m_y = -m_param->gravity;
    limit.m_y = m_param->verticalSpeedLimit;
    normal.m_speed = speed;
    normal.m_accel = accel;
    normal.m_speedTarget = limit;
    normal.m_speedLimit = limit;
}

bool wnYoshiStar::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 0x13) return true;
    if (flags & 4) {
        if (unkA4Bit7 == 1) return hop();
        return true;
    }
    // Reflection changes both facing and attack ownership before the inherited
    // projectile response. Keep the reflector queries in their native order.
    if ((flags & 8) && m_moduleAccesser->getReflectModule().isReflect() == true) {
        m_moduleAccesser->getPostureModule().reverseLr();
        m_moduleAccesser->getPostureModule().updateRotYLr();
        int team = m_moduleAccesser->getReflectModule().getTeam();
        m_moduleAccesser->getTeamModule().setTeam(team, true);
        m_moduleAccesser->getTeamModule().setHitTeam(team);
        soReflectModule& reflector = m_moduleAccesser->getReflectModule();
        soTeamModule& teamModule = m_moduleAccesser->getTeamModule();
        teamModule.setTeamOwnerId(reflector.getTaskId());
        return reflect();
    }
    return false;
}

bool wnYoshiStar::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* a, int index) {
    if (Weapon::notifyEventAnimCmd(cmd, a, index)) return true;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) return false;
    if (cmd->getType() > -1) cmd->getType();
    return false;
}

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
int fn_95_172AC(u8* p) { return *(int*)(p + 0xC0); }
int fn_95_172B4(u8* p) { return *(int*)(p + 0x28); }
int fn_95_17414(u8* p) { return *(int*)(p + 0xb8); }
} // extern "C"

void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_16D78 {
extern "C" void* __dt__15soParamAccesserFv(void*, short);

extern "C" void* fn_95_16D78(void* object, short deleting) {
    if (object != 0) {
        if (object != 0) {
            short baseDeleting = 0;
            __dt__15soParamAccesserFv(object, baseDeleting);
        }
        if (deleting > 0) {
            operator delete(object);
        }
    }
    return object;
}
}


// TODO(link): every section has the original's size and every relocation target name matches (testlink, wave 9). What is left
// is the order of the weak copies: the original emits the vtable groups of soParamCustomizeModuleImpl, soArticleMediatorNull,
// soKineticMediatorNull, soTeamImpl, soResourceIdAccesserImpl, Input and IpNull in that order (reverse definition order), but here
// soParamCustomizeModuleImpl is defined inside the include chain of so/kinetic/so_kinetic_mediator_null.h (so/so_module_accesser.h),
// so it can not be defined after the mediators; and the Weapon thunk @136@updateLogAttackInfo comes out last instead of third
// (declaration order in wn/weapon.h, shared). The .data order follows the same groups.
