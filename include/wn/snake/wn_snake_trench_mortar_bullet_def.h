#pragma once

// Snake's Trench Mortar shell (wnSnakeTrenchMortarBullet, article kind 0x14): its parameters, build configuration and the
// complete class. Shared by the launcher's unit (wn/snake/wn_snake_trench_mortar.h) and the shell's own unit
// (src/mo_melee/sora_melee/wn/wn_snake_trenchmortar_bullet.cpp, which defines WN_SNAKE_TRENCHMORTAR_BULLET_UNIT).

#include <so/collision/so_collision_search_event_presenter.h>
#include <wn/wn_weapon_builder.h>
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/wn_article_manage_module.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/weapon.h>
#include <ft/ft_common_data_accesser.h>
// WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER: the sora_melee module builder of the shell (its own unit, and the launcher's unit,
// which expands the shell's whole teardown in its pooled destructor).
#if defined(WN_SNAKE_TRENCHMORTAR_BULLET_UNIT) && !defined(WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER)
#define WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER
#endif
#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/wn_collision_search_module_builder.h>

// The camera module without subjects of its own (as wn/snake/wn_snake_mine.h spells it for the fighter's view of the
// article; that header does not fit this unit mode). HYPOTHESIS: config name.
template <typename T>
class soCameraModuleBuildConfigNoSubject {
public:
    typedef T ModuleType;
};

template <typename T>
class soCameraModuleBuilder<soCameraModuleBuildConfigNoSubject<T> > {
    soSingletonHolder<soArrayNull<soCameraSubject> > m_subjects;
    T m_cameraModule;
public:
    soCameraModuleBuilder(soModuleAccesser* acc, soSet<soCameraRange>* rangeSet, soSet<soCameraClipSphere>* clipSet,
                          soEventObserverRegistrationDesc* regDesc) :
        m_cameraModule(acc, soSingletonHolder<soArrayNull<soCameraSubject> >::getInstance(), rangeSet, clipSet, regDesc) { }
    T* getModule() { return &m_cameraModule; }
};
#else
#include <wn/snake/wn_snake_mine.h>
#endif

class Vec3f;
class soArticle;
class soCollisionLog;

// HYPOTHESIS: meaning of the parameter block beyond the gravity values the shell constructor reads (+0x18, +0x1C).
struct wnSnakeTrenchMortarBulletParam {
    float m_offsetX;    // +0x00, HYPOTHESIS: the shell's start offset from the muzzle (x mirrored with the facing)
    float m_offsetY;    // +0x04
    float m_offsetZ;    // +0x08
    s32 m_life;         // +0x0C, HYPOTHESIS: copied to work int 0x10000005
    float m_speedA;     // +0x10, HYPOTHESIS: the two ends of the initial vertical speed
    float m_speedB;     // +0x14
    float m_gravity;    // +0x18 (negated)
    float m_speedLimit; // +0x1C
    float m_rotSpeed;   // +0x20, HYPOTHESIS: spin of the rotation energy
    float m_rotBrake;   // +0x24
    u8 unk28[0xC];
    float m_speedRand;  // +0x34, HYPOTHESIS: scale of the random horizontal speed
};

// HYPOTHESIS: the static data block of the shell (same role as the other articles').
struct wnSnakeTrenchMortarBulletData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeTrenchMortarBulletParam* m_param; // +0x34
};

class wnSnakeTrenchMortarBulletModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soPostureModuleBuildConfig<3, soPostureModuleImpl> PostureModuleBuildConfig;
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER
    typedef soCollisionSearchModuleBuilder<wnCollisionSearchModuleBuildConfigArticle<soCollisionSearchModuleImpl> >
        CollisionSearchModuleBuilder;
#else
    typedef soCollisionSearchModuleBuilder<soCollisionSearchModuleBuildConfigWeapon<soCollisionSearchModuleImpl> >
        CollisionSearchModuleBuilder;
#endif
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef soCameraModuleBuildConfigNoSubject<soCameraModuleSimple> CameraModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 2, 1>, 3, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef soReflectModuleBuildConfig<1, soReflectModuleImpl> ReflectModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
};

#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_BUILDER // the real module accesser builder of the shell
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/wn_collision_search_module_builder.h>

// The shell has a real search collision builder; this unit owns its code.
template <>
struct wnArticleSearchSelect<wnSnakeTrenchMortarBulletModuleAccesserBuildConfig> {
    typedef soCollisionSearchModuleBuilder<wnCollisionSearchModuleBuildConfigArticle<soCollisionSearchModuleImpl> > Builder;
    typedef u8 Category;
};

template <>
class soModuleAccesserBuilder<wnSnakeTrenchMortarBulletModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSnakeTrenchMortarBulletModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif

#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_UNIT
// HYPOTHESIS: the fly status process the shell owns (its body is in wn_snake_trenchmortar_bullet_status_uniq_process_fly.cpp).
class wnSnakeTrenchMortarBulletStatusUniqProcessFly : public soStatusUniqProcess {
public:
    const wnSnakeTrenchMortarBulletParam* m_param; // 0x04
    float m_tipStep;                               // 0x08
    wnSnakeTrenchMortarBulletStatusUniqProcessFly(const wnSnakeTrenchMortarBulletParam* param) : m_param(param), m_tipStep(0.0f) { }
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual ~wnSnakeTrenchMortarBulletStatusUniqProcessFly() { }
};

#endif

class wnSnakeTrenchMortarBullet : public wnWeaponBuilder<wnSnakeTrenchMortarBulletModuleAccesserBuildConfig>,
                                  public soCollisionSearchEventObserver {
public:
    const wnSnakeTrenchMortarBulletParam* m_param; // +0x21FC
#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_UNIT
    wnSnakeTrenchMortarBulletStatusUniqProcessFly m_flyProcess; // +0x2200 (the process object, then the parameter block, then the tip step)
#else
    u32 unk2200;
    const wnSnakeTrenchMortarBulletParam* unk2204; // HYPOTHESIS: the parameter block again
    float unk2208;
#endif
    Vec3f unk220C;
    wnKineticEnergyGravity m_energyGravity; // +0x2218: kinetic energy 2
    float unk222C;

    // The constructor lives in the shell's own unit.
    wnSnakeTrenchMortarBullet(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeTrenchMortarBulletData* data);
#ifdef WN_SNAKE_TRENCHMORTAR_BULLET_UNIT
    virtual ~wnSnakeTrenchMortarBullet() { }
#else
    // The launcher destroys each pooled shell through the same out-of-line destructor.
    virtual ~wnSnakeTrenchMortarBullet() __attribute__((never_inline)) { }
#endif
    // HYPOTHESIS: parameter meanings; the mortar's generate hands the founder, the etc resource id, the team, the muzzle
    // position and direction, and the two floats the mortar keeps (+0x7CE0, +0x7CE4). The body is in the shell's unit.
    void activate(int founderTaskId, int etcResourceId, int team, const Vec3f* pos, const Vec3f* dir, float unk1, float unk2);
    virtual void updateNodeSRT();
    virtual void processHit();
    virtual void processCollision();
    void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    bool notifyEventCollisionSearchCheck();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
};
static_assert(sizeof(wnSnakeTrenchMortarBullet) == 0x2230, "wnSnakeTrenchMortarBullet layout is wrong!");
