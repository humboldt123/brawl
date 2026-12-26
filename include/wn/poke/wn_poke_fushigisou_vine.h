#pragma once

// Ivysaur's Vine Whip (article kind 75): the lasso-style vine of the Pokemon Trainer's Ivysaur. It shares the lasso statuses
// of the sora_melee module with Lucas's Rope Snake and Link's clawshot. HYPOTHESIS: all field names; offsets follow the
// native code.

#include <wn/wn_weapon_builder.h>
#include <wn/wn_extend_param_accesser.h>

// The parameter block of the vine: two floats (ids 4000..). HYPOTHESIS: meaning of the parameters.
struct wnPokeFushigisouVineParam {
    float unk0, unk4;
};

// The static data block of the article (read by its wnModuleAccesserBuildData). HYPOTHESIS: layout of the untouched part.
struct wnPokeFushigisouVineData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnPokeFushigisouVineParam* m_param; // +0x34
};

class wnPokeFushigisouVineParamAccesser : public wnExtendParamAccesser<3999, 2, 23999, 0, 0, 0> {
public:
    wnPokeFushigisouVineParamAccesser(const wnPokeFushigisouVineParam* param) : wnExtendParamAccesser<3999, 2, 23999, 0, 0, 0>(75) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
    }
    virtual ~wnPokeFushigisouVineParamAccesser() { }
};

// The status process pointer vector uses the no-argument constructor, not the size overload.
WN_STATUS_PROC_VECTOR_ARG_CTOR(9);

struct wnPokeFushigisouVineModuleAccesserBuildConfig : wnCommonBuildConfig {
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef soKineticModuleBuildConfigNull KineticModuleBuildConfig;
    typedef soReflectModuleBuildConfigNull ReflectModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soPhysicsModuleBuildConfigCap<0, soPhysicsModuleImpl> PhysicsModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<9, soGeneralWorkBuildConfig<3, 3, 1>, 9, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 9, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
};

#ifdef WN_POKE_FUSHIGISOU_FIGHTER_TU
// The article unit builds the vine with WN_STATUS_NO_TAIL and WN_WEAPON_NO_COMMON_ENERGIES unit-wide. Ivysaur's own unit
// keeps the tail word and the common energies for the other articles, so it specializes just this configuration (as
// wn/fox/wn_fox_illusion.h does).
template <>
class soStatusModuleBuilder<wnPokeFushigisouVineModuleAccesserBuildConfig::StatusModuleBuildConfig> {
    typedef wnPokeFushigisouVineModuleAccesserBuildConfig::StatusModuleBuildConfig BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<BC::GeneralWorkBuildConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<BC::TransitionBuildConfig> m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 9>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, 9),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, 9, 1) { }
    soStatusModule* getModule() { return &m_module; }
};

template <>
class wnWeaponBuilder<wnPokeFushigisouVineModuleAccesserBuildConfig> : public Weapon {
protected:
    wnModuleAccesserBuilder<wnPokeFushigisouVineModuleAccesserBuildConfig> m_modules;
    u32 m_modulesPad;
public:
    // A member template so the module builders are not instantiated in this unit, which never constructs the vine itself.
    template <class BuildData>
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const BuildData& bd,
                    bool weaponFlag = true) :
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), weaponFlag),
        m_modules(this, bd) {
        Weapon::initialize();
    }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() {
        wnDeactivateArticleDescendants(this->m_modules.m_generateArticleBuilder);
    }
};
#endif

class wnPokeFushigisouVine : public wnWeaponBuilder<wnPokeFushigisouVineModuleAccesserBuildConfig> {
public:
    const wnPokeFushigisouVineParam* m_param;          // +0x1F48
    wnPokeFushigisouVineParamAccesser m_paramAccesser; // +0x1F4C

    wnPokeFushigisouVine(s32 articleId, const wnArticleBuildInfo& info, const wnPokeFushigisouVineData* data);
    virtual ~wnPokeFushigisouVine() { }
    // HYPOTHESIS: parameter meanings and the position of the float among them (register use only); the three ints after the
    // resource id fill descriptor words 0xC..0x14, the flag attaches the vine to the founder.
    void activate(int founderTaskId, int resourceId, int unkC, int unk10, int unk14, int team, Vec3f* position, float lr,
                  bool attach);
    virtual bool notifyEventCollisionAttackCheck(u32) { return false; }
};
