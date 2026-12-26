#pragma once

#include <ft/ft_fighter_builder.h>
#include <ft/sonic/ft_sonic_kinetic_transactor.h>
#include <sr/sr_common.h>
#include <types.h>

////////////////////////////////////////
// Sonic Build Configuration
////////////////////////////////////////

// Template arguments follow the module map's builder instance names.
typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftSonicInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftSonicHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftSonicParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftSonicResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImpl> ftSonicModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<295, 497> ftSonicAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<497, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftSonicMotionModuleBuildConfig;
typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftSonicCollisionShieldModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 20, 2, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftSonicCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<7, soLinkModuleImpl> ftSonicLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<295, soGeneralWorkBuildConfig<18, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftSonicStatusModuleBuildConfig;
typedef soCollisionSearchModuleBuilder<soCollisionSearchModuleBuildConfig<soCollisionSearchModuleImpl> > ftSonicCollisionSearchModuleBuilder;

// HYPOTHESIS: this fighter has its own kinetic transactor (changeKinetic is in a later translation unit)
typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, ftKineticMediatorImplT<ftSonicKineticTransactor> > ftSonicKineticModuleBuildConfig;

// HYPOTHESIS: soGenerateArticleManageModuleBuilder (weapon pools). Only the fighter unit builds the real pools; the other
// units of the REL see an opaque block of the same size.
#ifdef FT_SONIC_ARTICLE_POOLS
#include <ft/sonic/ft_sonic_article_pools.h>
typedef ftSonicArticleManageModuleBuilder ftSonicGenerateArticleManageModuleBuilder;
#else
typedef ftOpaqueGenerateArticleManageModuleBuilder<0x4FFC, Fighter_Sonic> ftSonicGenerateArticleManageModuleBuilder;
#endif

class ftSonicBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftSonicInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftSonicHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftSonicParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftSonicResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftSonicAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftSonicModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftSonicMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftSonicCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftSonicCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftSonicLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftSonicStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftSonicCollisionSearchModuleBuilder CollisionSearchModuleBuilder;
    typedef ftSonicKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftSonicGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class wnSonicGimmickJump;
class wnSonicSuperSonic;
struct ftData;

// The constructor's 0xD5D8 allocation fixes the size; the tail is the status table and the common data pointer (as for Lucas).
class ftSonic : public ftFighterBuilder<ftSonicBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusTable; // +0xD5C4
    ftData* m_commonData; // +0xD5D4
public:
    ftSonic(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    virtual void onStart(int param);
    virtual void processCollision();
    virtual void processUpdate();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
    virtual void analyzeSeal(void* seal);
    virtual void notifyEventOnDamage(soDamage* damage, bool unk, soModuleAccesser* moduleAccesser);
    virtual void onSetMetal(bool metal, float health, int frames);
    virtual void notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* moduleAccesser);
    // The hooks the article mediator calls to start an article of the pool (HYPOTHESIS: names follow the module map).
    static bool activeArticle(wnSonicGimmickJump* weapon, soModuleAccesser* acc);
    static bool activeArticle1(wnSonicSuperSonic* weapon, soModuleAccesser* acc);
};
static_assert(sizeof(ftFighterBuilder<ftSonicBuildConfig>) == 0xD5C4, "Sonic status table offset is wrong");
static_assert(sizeof(ftSonic) == 0xD5D8, "Sonic allocation size is wrong!");
