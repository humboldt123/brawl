#pragma once

#include <wn/weapon.h>

#ifdef WN_SNAKE_RGB6BULLET_UNIT // the article unit builds the real class (as ft/snake/ft_snake_article_pools.h sees it)
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/snake/wn_snake_rgb6_sight_parts.h> // the ladder configuration
#include <so/kinetic/so_kinetic_energy_3f.h>

// The camera module without subjects of its own (as wn/snake/wn_snake_mine.h spells it for the fighter's view of the
// article; that header does not fit this unit mode).
// HYPOTHESIS: config name.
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

// The grenade launcher's grenade (parameter accesser kind 0x8A): three statuses, a camera, and its own 3D flight energy
// (kinetic energy 2).
// HYPOTHESIS: meaning of the parameters.
struct wnSnakeRgb6BulletParam {
    s32 unk0;
    float unk4;
};
struct wnSnakeRgb6BulletData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6BulletParam* m_param; // +0x34
};

class wnSnakeRgb6BulletParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 1, 0, 0> {
public:
    wnSnakeRgb6BulletParamAccesser(const wnSnakeRgb6BulletParam* param) : wnExtendParamAccesser<3999, 1, 23999, 1, 0, 0>(0x8A) {
        m_floats[0] = &param->unk4;
        m_ints[0] = &param->unk0;
    }
    virtual ~wnSnakeRgb6BulletParamAccesser() { }
};

class wnSnakeRgb6BulletModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCameraModuleBuildConfigNoSubject<soCameraModuleSimple> CameraModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 2, 1>, 3, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
};

template <>
class soModuleAccesserBuilder<wnSnakeRgb6BulletModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSnakeRgb6BulletModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};

class wnSnakeRgb6Bullet : public wnWeaponBuilder<wnSnakeRgb6BulletModuleAccesserBuildConfig> {
public:
    const wnSnakeRgb6BulletParam* m_param;         // +0x1F1C
    wnSnakeRgb6BulletParamAccesser m_paramAccesser; // +0x1F20
    soKineticEnergy3f m_energy3f;                  // +0x1F50: kinetic energy 2, the flight
    Vec3f unk1F98;                                 // HYPOTHESIS: not written by the constructor

    wnSnakeRgb6Bullet(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6BulletData* data);
    virtual ~wnSnakeRgb6Bullet() { }
    // HYPOTHESIS: name and the pointer parameters (muzzle position, aimed point).
    void activate(int founderTaskId, int finalResourceId, int team, const Vec3f* shootPos, Vec3f* target);
    virtual void onDeactivate();
    virtual void updateNodeSRT();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                         soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
};
static_assert(sizeof(wnSnakeRgb6Bullet) == 0x1FA4, "wnSnakeRgb6Bullet layout is wrong!");
#else
// HYPOTHESIS: opaque shell over the Weapon base; the weapon builder and observer bases are not modelled.
class wnSnakeRgb6Bullet : public Weapon {
public:
    virtual void onDeactivate();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                         soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual ~wnSnakeRgb6Bullet();
};
#endif
