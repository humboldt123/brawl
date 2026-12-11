#pragma once

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_fighter_builder.h>
#include <sr/sr_common.h>
#include <types.h>

////////////////////////////////////////
// Pit Build Configuration
////////////////////////////////////////

typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftPitInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftPitHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftPitParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftPitResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImpl> ftPitModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<289, 500> ftPitAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<500, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftPitMotionModuleBuildConfig;
typedef soCollisionHitModuleBuildConfig<soCollision::Category_Fighter, 11, 1, soCollisionHitModuleImpl, 0x3ff, true> ftPitCollisionHitModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 14, 4, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftPitCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<6, soLinkModuleImpl> ftPitLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<289, soGeneralWorkBuildConfig<18, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftPitStatusModuleBuildConfig;

// HYPOTHESIS: this fighter has its own kinetic transactor (updateEnergy and changeKinetic)
FT_KINETIC_TRANSACTOR(ftPitKineticTransactor);
typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, ftKineticMediatorImplT<ftPitKineticTransactor> > ftPitKineticModuleBuildConfig;

// HYPOTHESIS: soGenerateArticleManageModuleBuilder (bow, arrow and Final Smash pools). Only the fighter unit builds the real
// pools; the other units of the REL see an opaque block of the same size.
#ifdef FT_PIT_ARTICLE_POOLS
#include <ft/pit/ft_pit_article_pools.h>
typedef ftPitArticleManageModuleBuilder ftPitGenerateArticleManageModuleBuilder;
#else
typedef ftOpaqueGenerateArticleManageModuleBuilder<0x2163C, Fighter_Pit> ftPitGenerateArticleManageModuleBuilder;
#endif

class ftPitBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftPitInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftPitHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftPitParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftPitResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftPitAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftPitModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftPitMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftPitCollisionHitModuleBuildConfig CollisionHitModuleBuildConfig;
    typedef ftPitCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftPitLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftPitStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftPitKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftPitGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class wnPitBow;
class wnPitParthena;

class ftPit : public ftFighterBuilder<ftPitBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusDataTable;
    ftData* m_data;
    s32 unk297B0;
    u8 unk297B4;
    u8 unk297B5;
public:
    ftPit(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    virtual void onStart(int kind);
    virtual void processUpdate();
    virtual bool notifyEventCollisionShieldCheck();
    virtual bool notifyEventCollisionReflectorCheck();
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4);
    virtual void notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    // The hooks the article mediator calls to start an article of the pool (HYPOTHESIS: names follow the module map).
    static bool activeArticle(wnPitBow* weapon, soModuleAccesser* acc);
    static bool activeArticle1(wnPitParthena* weapon, soModuleAccesser* acc);
};
