#define IP_INPUT_BUTTON_RAW
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the controller builder destructor leaves a weak copy of the module destructor here
#define WN_ARTICLE_POOL_DTOR_IN_CLASS // the manage builder and selected mediator destructors, depth first in the builder destructor tree
#define WN_CONTROLLER_NULL_ARRAYS_FN // BYTES: .bss order, the clatter singleton precedes the controller one (as F.L.U.D.D.)
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in wn_ness_pk_fire.cpp).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_dein.h>
#include <wn/zelda/wn_zelda_dein_s.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <math.h>

// The status unique processes of the article (wn_zelda_dein_status_uniq_process_*.cpp).
extern soStatusUniqProcess g_wnZeldaDeinStatusUniqProcessMove;
extern soStatusUniqProcess g_wnZeldaDeinStatusUniqProcessTame;

wnZeldaDein::wnZeldaDein(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaDeinData* data) :
    wnWeaponBuilder<wnZeldaDeinModuleAccesserBuildConfig>(
        "ZeldaDein", articleId, info,
        wnModuleAccesserBuildData(0x29, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[2];
    uniqProcs[0] = &g_wnZeldaDeinStatusUniqProcessMove;
    uniqProcs[1] = &g_wnZeldaDeinStatusUniqProcessTame;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 2);
    Weapon::deactivate(false);
}

// Din's Fire starts attached to the caster; the work floats hold the launch angle and the speed, and the energy flies along it.
void wnZeldaDein::activate(int founderTaskId, int team, float lr, const Vec3f* position) {
    wnActivateDesc desc(founderTaskId, 0xffff, 0xffff, 0xffff, -1, -1, 0, 0, *position, lr, team, 0, 2, 0x80, 0, 0x35f, 0);
    desc.flagBit7 = true;
    desc.flagBit6 = false;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = true;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getLinkModule().setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Unknown_4, true);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
    work.setInt(team, 0x20000001);
    work.setInt(founderTaskId, 0x20000002);
    work.setFloat(m_param->unk10 * lr, 0x21000002);
    work.setFloat(m_param->unk14, 0x21000003);
    // HYPOTHESIS: a caster facing left launches half a turn around.
    float base = lr > 0.0f ? 0.0f : 3.1415927f;
    float angle = work.getFloat(0x21000002);
    Vec2f speed;
    speed.m_x = m_param->unk14 * (float)cos(base + angle);
    speed.m_y = m_param->unk14 * (float)sin(base + angle);
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    energy.m_speed.m_x = speed.m_x;
    energy.m_speed.m_y = speed.m_y;
}

// Starts the fire Din's Fire leaves behind where it is, with its facing and the time it has flown.
// HYPOTHESIS: the maps list this under wnZeldaDein (the founder of the fire); the fighter unit calls it as the fire's member.
bool wnZeldaDeinS::activeArticle(soModuleAccesser* acc) {
    soPostureModule* const posture = &acc->getPostureModule();
    soWorkManageModule* const work = &acc->getWorkManageModule();
    int founderTaskId = acc->getStageObject().getTaskId();
    float unk = work->getFloat(0x21000001);
    Vec3f position = posture->getPos();
    activate(founderTaskId, work->getInt(0x20000001), posture->getLr(), &position, unk);
    return false;
}

// A reflector marks the article for the move status before the common reflection.
bool wnZeldaDein::reflect() {
    m_moduleAccesser->getWorkManageModule().onFlag(0x22000000);
    return Weapon::reflect();
}
