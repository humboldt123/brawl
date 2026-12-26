#pragma once

#include <mt/mt_vector.h>
#include <so/motion/so_motion_event_presenter.h>
#include <wn/snake/wn_snake_rgb6_sight_parts.h>

// The grenade launcher Snake fires in his final smash (parameter accesser kind 0x87). It listens for motion changes.
// The unit mode of the sora_melee article units (WN_SNAKE_RGB6SIGHT_UNIT). ft/snake/ft_snake_article_pools.h declares the
// same class for the fighter's article pools, with the fighter's builder members.
// HYPOTHESIS: meaning of the parameters.
struct wnSnakeRgb6Param {
    float unk0;
    float unk4;
    float unk8;
};
struct wnSnakeRgb6Data {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6Param* m_param; // +0x34
};

class wnSnakeRgb6ParamAccesser : public wnExtendParamAccesser<3999, 3, 23999, 0, 0, 0> {
public:
    wnSnakeRgb6ParamAccesser(const wnSnakeRgb6Param* param) : wnExtendParamAccesser<3999, 3, 23999, 0, 0, 0>(0x87) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
    }
    virtual ~wnSnakeRgb6ParamAccesser() { }
};

class wnSnakeRgb6ModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0> AnimCmdModuleSubBuildConfig;
};

template <>
class soModuleAccesserBuilder<wnSnakeRgb6ModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSnakeRgb6ModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};

class wnSnakeRgb6 : public wnWeaponBuilder<wnSnakeRgb6ModuleAccesserBuildConfig>, public soMotionEventObserver {
public:
    const wnSnakeRgb6Param* m_param;         // +0x1F20
    wnSnakeRgb6ParamAccesser m_paramAccesser; // +0x1F24

    wnSnakeRgb6(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6Data* data);
    virtual ~wnSnakeRgb6() { }
    void activate(int founderTaskId, int resourceId, int team);
    virtual void notifyEventChangeMotion(int motionKind, int prevMotionKind, void* data, soModuleAccesser* moduleAccesser);
    virtual void processFixCamera();
    // HYPOTHESIS: no arguments besides the article (only the result slot and this are read).
    Vec3f getShootPos();
};
static_assert(sizeof(wnSnakeRgb6) == 0x1F58, "wnSnakeRgb6 layout is wrong!");
