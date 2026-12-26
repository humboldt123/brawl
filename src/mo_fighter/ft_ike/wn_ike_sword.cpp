#define WN_IKE_SWORD_DTOR_EXTERNAL // the destructor is defined out of line here, after the constructor
#define SO_BUILDER_HELPERS_WEAK
#define IP_INPUT_BUTTON_RAW
#define WN_IKE_SWORD_ATTACK_CHECK
#define WN_WEAPON_BUILDER
#define SO_TEAM_DTOR_WEAK // BYTES: the original's soTeam destructor is a weak out-of-line copy here, between the soTeamImpl constructor and destructor
#define WN_KINETIC_MANAGER_INSTANTIATED_AFTER_MEDIATOR_DTOR_ORDER_POKE_TRAINER_ICE_DODGE_PAD_LENGTH_SCANNED_ON_WINDOWS_CI_AND_LINUX_SERVER_CI_WITH_WN_ICE_PAD_INCLUDE_2026_12_23_AFTER_PR_1258_M // BYTES: the kinetic manager destructor comes out after the mediator's (as wn_link_boomerang.cpp)
#define WN_BOOMERANG_LAZY_STATUS_HOLDER
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL
#define WN_TEAM_MODULE_BUILDER_PARTIAL
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE // this article owns the weak copy of the empty accesser base destructor (as wn_link_boomerang.cpp)
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
// BYTES: the weak virtuals of the builder parts come out in reverse order of class definition; the original defines
// these seven in this order, ahead of the builder headers (as wn_link_boomerang.cpp).
#include <ip/ip_null.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/ike/wn_ike_sword.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <types.h>
#include <wn/ike/wn_ike_sword_status_uniq_process.h> // the status unique process lives in wn_ike_sword_status_uniq_process.cpp
#include <so/so_value_accesser.h>

// The status unique process of the sword (slot 3). HYPOTHESIS: unknown status.
extern wnIkeSwordStatusUniqProcess g_wnIkeSwordStatusUniqProcessUnk3;

wnIkeSword::wnIkeSword(s32 articleId, const wnArticleBuildInfo& info, const wnIkeSwordData* data) :
    wnWeaponBuilder<wnIkeSwordModuleAccesserBuildConfig>(
        "IkeSword", articleId, info,
        wnModuleAccesserBuildData(0x3A, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[4];
    uniqProcs[0] = 0;
    uniqProcs[1] = 0;
    uniqProcs[2] = 0;
    uniqProcs[3] = &g_wnIkeSwordStatusUniqProcessUnk3;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 4);
    Weapon::deactivate(false);
}

wnIkeSword::~wnIkeSword() { }

#include <so/stageobject.h>
// HYPOTHESIS: parameter names. The sword is either thrown (status 2) or held at the hand (status 0 or 1, attached to node 3).
void wnIkeSword::activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, int holdKind, bool thrown,
                          bool unk14) {
    if (thrown) {
        wnActivateDesc desc(founderTaskId, resourceId, true, *pos, lr, team, 0, 0, 0, 2, -1, 0xFFFF, 0xFFFF, 0, true, 0x80);
        desc.unk14 = unk14;
        Weapon::activate(&desc);
        m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
    } else {
        wnActivateDesc desc(founderTaskId, resourceId, false, *pos, lr, team, 0, 0, 0, 2, -1, 0xFFFF, 0xFFFF, 0, true, 0x80);
        desc.unk14 = unk14;
        Weapon::activate(&desc);
        m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, 0, 0, 3, true);
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000001);
        if (holdKind == 0) {
            m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
        } else {
            m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
        }
    }
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
}

wnActivateDesc::wnActivateDesc(u32 founderTaskId_, u32 resourceId_, bool flagBit6_, const Vec3f& pos_, float lr_,
                             int team_, int life_, int unk18_, int unk1C_, int unk38_, int unk10_,
                             u32 unkC_, u32 unk8_, int unk48_, bool flagBit3_, int unk3C_)
    : founderTaskId(founderTaskId_), resourceId(resourceId_),
      unk8(unk8_ == 0xFFFF ? resourceId_ : unk8_), unkC(unkC_ == 0xFFFF ? resourceId_ : unkC_),
      unk10(unk10_), unk14(unk10_), unk18(unk18_), unk1C(unk1C_), pos(pos_), lr(lr_),
      team(team_), life(life_), unk38(unk38_), unk3C(unk3C_), unk40(0), unk44(0x35F), unk48(unk48_) {
    flagBit7 = true;
    flagBit6 = flagBit6_;
    flagsMidPair = 0;
    flagBit3 = flagBit3_;
    flagsLow = 0;
    unk4DHigh = 0;
}

void wnIkeSword::toShoot(Vec3f* start, Vec3f* mid, Vec3f* end, int frames, float lr, float angle) {
    getModuleAccesser()->getPostureModule().init(start, lr);
    getModuleAccesser()->getLinkModule().removeModelConstraint(true);
    getModuleAccesser()->getWorkManageModule().setFloat(end->m_x, 0x21000000);
    getModuleAccesser()->getWorkManageModule().setFloat(end->m_y, 0x21000001);
    getModuleAccesser()->getWorkManageModule().setFloat(angle, 0x21000007);
    Vec3f p0;
    Vec3f p1;
    Vec3f p2;
    p0 = *start;
    p1 = *mid;
    p2 = *end;
    float det = (p0.m_x - p2.m_x) * (p0.m_x * p0.m_x - p1.m_x * p1.m_x)
              - (p0.m_x - p1.m_x) * (p0.m_x * p0.m_x - p2.m_x * p2.m_x);
    if (0.0f == det || __fabsf(p0.m_x - p2.m_x) < 0.1f) {
        p1.m_x = 0.05f + p0.m_x;
        p2.m_x = 0.05f + p1.m_x;
        getModuleAccesser()->getWorkManageModule().onFlag(0x22000000);
        getModuleAccesser()->getWorkManageModule().setFloat(p0.m_x, 0x21000006);
    }
    float step = (p2.m_x - p0.m_x) / (float)frames;
    float quadratic = (p2.m_y * (p0.m_x - p1.m_x) + ((p0.m_y - p1.m_y) * (p0.m_x - p2.m_x) - p0.m_y * (p0.m_x - p1.m_x)))
                    / ((p0.m_x - p2.m_x) * (p0.m_x * p0.m_x - p1.m_x * p1.m_x) - (p0.m_x - p1.m_x) * (p0.m_x * p0.m_x - p2.m_x * p2.m_x));
    float linear = ((p0.m_y - p2.m_y) - quadratic * (p0.m_x * p0.m_x - p2.m_x * p2.m_x)) / (p0.m_x - p2.m_x);
    float constant = p0.m_y - p0.m_x * (quadratic * p0.m_x) - linear * p0.m_x;
    getModuleAccesser()->getStatusModule().changeStatusForce(3, getModuleAccesser());
    getModuleAccesser()->getWorkManageModule().setFloat(quadratic, 0x21000002);
    getModuleAccesser()->getWorkManageModule().setFloat(linear, 0x21000003);
    getModuleAccesser()->getWorkManageModule().setFloat(constant, 0x21000004);
    getModuleAccesser()->getWorkManageModule().setFloat(step, 0x21000005);
}

bool wnIkeSword::notifyEventCollisionAttackCheck(u32) { return false; }
