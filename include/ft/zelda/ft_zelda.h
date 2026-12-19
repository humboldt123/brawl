#pragma once

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_fighter_builder.h>
#include <sr/sr_common.h>
#include <types.h>

////////////////////////////////////////
// Zelda Build Configuration
////////////////////////////////////////

typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftZeldaInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftZeldaHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftZeldaParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftZeldaResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImpl> ftZeldaModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<284, 480> ftZeldaAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<480, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftZeldaMotionModuleBuildConfig;
typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 5, 10, soCollisionAttackModuleImpl, 5, true, true> ftZeldaCollisionAttackModuleBuildConfig;
typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftZeldaCollisionShieldModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 13, 3, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftZeldaCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<6, soLinkModuleImpl> ftZeldaLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<284, soGeneralWorkBuildConfig<34, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftZeldaStatusModuleBuildConfig;
typedef soCollisionSearchModuleBuilder<soCollisionSearchModuleBuildConfig<soCollisionSearchModuleImpl> > ftZeldaCollisionSearchModuleBuilder;

// HYPOTHESIS: this fighter has its own kinetic transactor (changeKinetic is in a later translation unit)
FT_KINETIC_TRANSACTOR(ftZeldaKineticTransactor);
typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, ftKineticMediatorImplT<ftZeldaKineticTransactor, ftKineticTransactor> > ftZeldaKineticModuleBuildConfig;

// HYPOTHESIS: soGenerateArticleManageModuleBuilder (the article pools). Only the fighter unit builds the real pools; the other
// units of the REL see an opaque block of the same size.
#ifdef FT_ZELDA_ARTICLE_POOLS
#include <ft/zelda/ft_zelda_article_pools.h>
typedef ftZeldaArticleManageModuleBuilder ftZeldaGenerateArticleManageModuleBuilder;
#else
typedef ftOpaqueGenerateArticleManageModuleBuilder<0xFF40, Fighter_Zelda> ftZeldaGenerateArticleManageModuleBuilder;
#endif

class ftZeldaBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftZeldaInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftZeldaHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftZeldaParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftZeldaResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftZeldaAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftZeldaModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftZeldaMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftZeldaCollisionAttackModuleBuildConfig CollisionAttackModuleBuildConfig;
    typedef ftZeldaCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftZeldaCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftZeldaLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftZeldaStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftZeldaCollisionSearchModuleBuilder CollisionSearchModuleBuilder;
    typedef ftZeldaKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftZeldaGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class wnZeldaDein;
class wnZeldaLightingBow;
class wnZeldaLightingBowArrow;

class ftZelda : public ftFighterBuilder<ftZeldaBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusDataTable;
    ftData* m_data;
    u8 unk18674;
    u8 unk18675;
    u8 unkTail[0x18678 - 0x18676];
public:
    ftZelda(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    void** getExtendParam();
    virtual void onStart(int startKind);
    virtual void processUpdate();
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
    virtual void changeSucceedCore(void* work, int status);
    virtual void change(void* work, int startKind);
    virtual bool notifyEventCollisionReflectorCheck();
    virtual void notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionSearchCheck();
    virtual void setupChangeSucceedWork(void* work);
    virtual u32 getChangeSucceedOption() { return 0x7ffe; }
    // The hooks the article mediator calls to start an article of the pool (HYPOTHESIS: names follow the module map).
    static bool activeArticle(wnZeldaDein* weapon, soModuleAccesser* acc);
    static bool activeArticle1(wnZeldaLightingBow* weapon, soModuleAccesser* acc);
    static bool activeArticle2(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc);
};
