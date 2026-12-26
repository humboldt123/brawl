#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: the builder destructor is emitted after the module builders, not with the constructor
#define FT_MODULE_BUILDER
#define WN_ROBOT_BEAM_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/robot/wn_robot_beam.h>
#include <wn/robot/wn_robot_beam_status_uniq_process.h>
#include <ft/robot/ft_robot_article_pools.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_module_accesser.h>
#include <math.h>
#include <memory.h>


// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnRobotBeam*) {
    return reinterpret_cast<const ftRobotArticleDataAccesser*>(&g_ftCommonDataAccesser)->getBeamData(static_cast<ftKind>(subKind), resourceGroup);
}

// The Robo Beam constructor takes the Robot's own construction descriptor (the same build data), so the generic
// article array builder is spelled out for it.
template <>
void wnClassInfoImpl<46, wnRobotBeam, wnRobotBeamData>::createArray(s32 count, s32 heapType, s32 articleId,
                                                                    const wnArticleBuildInfo& info,
                                                                    wnArticleList* list) const {
    bool found = false;
    const wnRobotBeamData* data = static_cast<const wnRobotBeamData*>(
        wnFetchBlasterBulletData(info.kindInfo->subKind, &found, static_cast<const wnRobotBeam*>(nullptr)));
    for (s32 i = 0; i < count; i++) {
        wnRobotBeam* article = new ((Heaps::HeapType)heapType)
            wnRobotBeam(articleId, static_cast<const ftRobotArticleConstructionInfo&>(info), const_cast<wnRobotBeamData*>(data));
        if (article == nullptr) {
            OSReport("wnClassInfoImpl::createArray allocation fail\n");
        } else {
            soArticle* entry = static_cast<soArticle*>(article);
            list->insert(entry);
        }
    }
}

// Registers the Robo Beam article class (kind 46) in the class info table during static initialization.
wnClassInfoImpl<46, wnRobotBeam, wnRobotBeamData> g_wnRobotBeamClassInfo;

// TODO: the last parameter is a `const wnRobotBeamData*` in the original: with it this constructor is exact (MWCC moves loads
// through a pointer-to-const parameter ahead of stores). The symbol is shared with ft_robot, so both have to change together.
wnRobotBeam::wnRobotBeam(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data)
    : wnWeaponBuilder<wnRobotBeamModuleAccesserBuildConfig>(
          "RobotBeam", articleId, info,
          wnModuleAccesserBuildData(0x2e, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              static_cast<u8>(static_cast<wnRobotBeamData*>(data)->m_resGroupNo), -1, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)) {
    m_param = static_cast<wnRobotBeamData*>(data)->m_param;
    soStatusUniqProcess* procs[1];
    procs[0] = &g_wnRobotBeamStatusUniqProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(procs, 1);
    Weapon::deactivate(false);
}

// BYTES: the .text order of the original unit is the article constructor, getModuleAccesser, the module accesser builder
// constructor, the weapon builder destructor, then the article members; MWCC emits weak copies in definition order.
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnRobotBeamModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
inline wnWeaponBuilder<wnRobotBeamModuleAccesserBuildConfig>::~wnWeaponBuilder() { }
wnRobotBeam::~wnRobotBeam() { }

// Angle between two vectors in radians (main dol).

// Work variables (from the base weapon): int 0x10000004 is the remaining life, flag 0x12000003 marks the strong beam.

// Starts the beam: it flies along the head tilt (angle, degrees) at the speed of the weak or the strong shot.
void wnRobotBeam::activate(float lr, float angle, s32 founderTaskId, u32 resourceId, s32 team, const Vec3f* position,
                           bool fullCharge, s32 variant) {
    s32 life = fullCharge ? m_param->strongLife : m_param->weakLife;
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = 0xFFFF;
    desc.unk8 = 0xFFFF;
    desc.unkC = 0xFFFF;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *position;
    desc.lr = lr;
    desc.team = team;
    desc.life = life;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk44 = 0x35F;
    desc.unk48 = 0;
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.unk40 = variant;
    Weapon::activate(&desc);
    float speed;
    if (fullCharge) {
        speed = m_param->strongSpeed;
        m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
    } else {
        speed = m_param->weakSpeed;
    }
    float shotAngle = -angle;
    if (shotAngle < 0.0f) {
        shotAngle += 360.0f;
    }
    float radians = shotAngle * 0.017453292f;
    wnKineticEnergyNormal& normal = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    normal.m_speed = Vec2f(lr * (speed * (float)cos(radians)), speed * (float)sin(radians));
    // Point the model along the new velocity.
    Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
    Vec2f velocity;
    Vec2f::copy(velocity, normal.getSpeed());
    velocity.normalize();
    float forward = velocity.m_x * m_moduleAccesser->getPostureModule().getLr();
    float vertical = velocity.m_y;
    rot.m_x = -(float)atan2(vertical, forward) * 57.29578f;
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    // Begin flight immediately, bypassing ordinary transition restrictions.
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

static inline float wnRobotBeamDot(const Vec2f& a, const Vec2f& b) {
    return a.m_x * b.m_x + a.m_y * b.m_y;
}

// Reflects the velocity about the surface normal in place.
// BYTES: two inline levels, as in the Mario fireball and the Samus bomb (they decide the order of the stack temporaries).
static inline void wnRobotBeamReflectImpl(Vec2f& velocity, const Vec2f& normal) {
    velocity = velocity - normal * 2.0f * wnRobotBeamDot(normal, velocity);
}
static inline void wnRobotBeamReflect(Vec2f& velocity, const Vec2f& normal) {
    wnRobotBeamReflectImpl(velocity, normal);
}

static inline float wnRobotBeamDegToRad(float degrees) {
    return 0.017453292f * degrees;
}

static inline float wnRobotBeamSign(float value) {
    return value < 0.0f ? -1 : 1;
}

// Anim cmd type 6 is the wall check: the beam bounces off a surface it meets at a shallow enough angle for as long as
// it has life left, and breaks up otherwise.
bool wnRobotBeam::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* moduleAccesser, int index) {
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
        wnKineticEnergyNormal& energy =
            dynamic_cast<wnKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
        Vec2f velocity = energy.getSpeed();
        Vec2f speed = velocity;
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(static_cast<grCollStatus::TouchMask>(0xff), 0);
        float lr = moduleAccesser->getPostureModule().getLr();
        float incidence = velocity.angle(&normal);
        if (incidence - 1.5707964f > wnRobotBeamDegToRad(m_param->ricochetAngle)) {
            deactivate(false);
            return true;
        }
        if (moduleAccesser->getWorkManageModule().getInt(0x10000004) - m_param->ricochetLife <= 0) {
            moduleAccesser->getStatusModule().changeStatusRequest(1, moduleAccesser);
            return true;
        }
        wnRobotBeamReflect(velocity, normal);
        // Turn around when the bounce reverses the horizontal direction.
        if (wnRobotBeamSign(velocity.m_x) * wnRobotBeamSign(speed.m_x) < 0.0f) {
            moduleAccesser->getPostureModule().setLr(lr * -1.0f);
            moduleAccesser->getPostureModule().updateRotYLr();
            moduleAccesser->getStageObject().updateNodeSRT();
        }
        // BYTES: the speed assignment goes through a constructed XY pair (the Mario fireball does the same).
        energy.m_speed = Vec2f(velocity.m_x, velocity.m_y);
        return true;
    }
    }
    return false;
}

bool wnRobotBeam::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 0x13) {
        return false;
    }
    if (flags & 4) {
        if ((((u32)unkA4 >> 7) & 1) == 1) {
            return hop();
        }
        return false;
    }
    if ((flags & 8) && m_moduleAccesser->getReflectModule().isReflect() == true) {
        m_moduleAccesser->getPostureModule().reverseLr();
        m_moduleAccesser->getPostureModule().updateRotYLr();
        int team = m_moduleAccesser->getReflectModule().getTeam();
        m_moduleAccesser->getTeamModule().setTeam(team, true);
        m_moduleAccesser->getTeamModule().setHitTeam(team);
        soTeamModule& teamModule = m_moduleAccesser->getTeamModule();
        teamModule.setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
        return reflect();
    }
    return false;
}
