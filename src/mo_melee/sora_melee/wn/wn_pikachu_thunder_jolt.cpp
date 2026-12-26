#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define SO_COLLISION_GROUP_ALIGNED // BYTES: the attack builder of this unit places its group array 4-aligned
#define SO_ARTICLE_EVENT_OBSERVER_FULL // the builder constructor expands the full observer list constructor
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: this unit defines the weapon builder destructor after the builder constructors
#define WN_ZELDA_BUILDER_CTOR_AT_FIRST_USE // BYTES: the module builder constructor and its callees follow the article constructor
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt2.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/team/so_team_module.h>
#include <math.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPikachuThunderJoltModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

wnPikachuThunderJolt::wnPikachuThunderJolt(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJoltData* data) :
    wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>(
        "PikachuThunderJolt", articleId, info,
        wnModuleAccesserBuildData(9, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    Weapon::deactivate(false);
}

// Registers the Pikachu thunder jolt article (kind 9) in the class info table during static initialization.
wnClassInfoImpl<9, wnPikachuThunderJolt, wnPikachuThunderJoltData> g_wnPikachuThunderJoltClassInfo;

// BYTES: the destructors sit after the builder constructors and after activate in the original.
template <>
wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>::~wnWeaponBuilder() { }

// Launches the jolt along the angle of its parameters, mirrored by the facing.
void wnPikachuThunderJolt::activate(int founderTaskId, u32 resourceId, const Vec3f& pos, int team, int kind, float lr) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, pos, lr, team, 0, 2, 0x80, 0,
                        0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    Weapon::activate(&desc);
    soModuleAccesser* acc = getModuleAccesser();
    soWorkManageModule& work = acc->getWorkManageModule();
    work.setInt(m_param->unk0, 0x10000003);
    work.setInt(m_param->unk0, 0x10000004);
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*acc->getKineticModule().getEnergy(0));
    float angle = m_param->m_angle;
    float power = m_param->m_speed;
    float speedY = power * (float)sin(angle);
    float speedX = lr * (power * (float)cos(angle));
    energy.m_speed = Vec2f(speedX, speedY);
    acc->getStatusModule().changeStatusForce(0, acc);
    acc->getWorkManageModule().setInt(kind, 0x10000005);
}

wnPikachuThunderJolt::~wnPikachuThunderJolt() { }

// HYPOTHESIS: the command of type 6 hangs the generated article of this kind on the parent link, the type is the
// command's own and the group is the filter the weapon base class applies.
bool wnPikachuThunderJolt::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    if (Weapon::notifyEventAnimCmd(acmd, moduleAccesser, unk3)) {
        return true;
    }
    s8 type = acmd->getType();
    s8 group = acmd->getGroup();
    if (isObserv(group) == false) {
        return false;
    }
    if (type <= -1 || type >= 0xb) {
        return false;
    }
    switch (type) {
    case 6: {
        soModuleAccesser* acc = m_moduleAccesser;
        int id = acc->getWorkManageModule().getInt(0x10000005);
        if (id != -1) {
            acc->getLinkModule().generateArticleLinkParents(3, id, acc);
        }
        return true;
    }
    }
    return false;
}

// HYPOTHESIS: the second stage starts at the ground position, facing out of a wall when the ground normal is nearly flat.
bool wnPikachuThunderJolt::activeArticle(wnPikachuThunderJolt2* jolt2, soModuleAccesser* acc) {
    if (dynamic_cast<wnPikachuThunderJolt*>(&acc->getStageObject()) == NULL) {
        return false;
    }
    soPostureModule& posture = acc->getPostureModule();
    soGroundModule& ground = acc->getGroundModule();
    float lr = posture.getLr();
    Vec3f pos = ground.getCorrectPos(0);
    Vec2f normal = ground.getTouchNormal(0xff, 0);
    Vec2f dir = normal;
    if (-0.05f <= dir.m_y && dir.m_y <= 0.05f) {
        lr *= -1.0f;
    }
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resourceModule = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    jolt2->activate(founderTaskId, resourceModule.getResourceIdAccesser()->getAnmResId(), &pos, teamModule.getTeam()->getNo(), lr);
    jolt2->setPosition(&pos, &dir, true, lr);
    return false;
}
