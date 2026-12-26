#pragma once

#include <wn/snake/wn_snake_rgb6_sight_parts.h>

// The ladder Snake's final smash helicopter drops (parameter accesser kind 0x86).
// The unit mode of the sora_melee article units (WN_SNAKE_RGB6SIGHT_UNIT). ft/snake/ft_snake_article_pools.h declares the
// same class for the fighter's article pools, with the fighter's builder members.
// HYPOTHESIS: meaning of the parameter.
struct wnSnakeLadderParam {
    float unk0;
};
struct wnSnakeLadderData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeLadderParam* m_param; // +0x34
};

class wnSnakeLadderParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0> {
public:
    wnSnakeLadderParamAccesser(const wnSnakeLadderParam* param) : wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0>(0x86) {
        m_floats[0] = &param->unk0;
    }
    virtual ~wnSnakeLadderParamAccesser() { }
};

template <>
class soModuleAccesserBuilder<wnSnakeLadderModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSnakeLadderModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};

class wnSnakeLadder : public wnWeaponBuilder<wnSnakeLadderModuleAccesserBuildConfig> {
public:
    const wnSnakeLadderParam* m_param;         // +0x1EF8
    wnSnakeLadderParamAccesser m_paramAccesser; // +0x1EFC

    wnSnakeLadder(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeLadderData* data);
    virtual ~wnSnakeLadder() { }
    void activate(int founderTaskId, int finalResourceId);
    virtual void processFixCamera();
};
static_assert(sizeof(wnSnakeLadder) == 0x1F28, "wnSnakeLadder layout is wrong!");
