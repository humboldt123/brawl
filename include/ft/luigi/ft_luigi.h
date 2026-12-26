#pragma once

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_fighter_builder.h>
#include <ft/luigi/ft_luigi_kinetic_transactor.h>
#include <sr/sr_common.h>
#include <types.h>

////////////////////////////////////////
// Luigi Build Configuration
////////////////////////////////////////

typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftLuigiInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftLuigiHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftLuigiParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftLuigiResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<11, 3, soModelModuleImpl> ftLuigiModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<285, 482> ftLuigiAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<482, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftLuigiMotionModuleBuildConfig;
typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftLuigiCollisionShieldModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 12, 3, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftLuigiCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<6, soLinkModuleImpl> ftLuigiLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<285, soGeneralWorkBuildConfig<18, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftLuigiStatusModuleBuildConfig;

// HYPOTHESIS: soGenerateArticleManageModuleBuilder (weapon pools). Only the fighter unit builds the real pools; the other
// units of the REL see an opaque block of the same size.
#ifdef FT_LUIGI_ARTICLE_POOLS
#include <ft/luigi/ft_luigi_article_pools.h>
typedef ftLuigiArticleManageModuleBuilder ftLuigiGenerateArticleManageModuleBuilder;
#else
typedef ftOpaqueGenerateArticleManageModuleBuilder<0x6000, Fighter_Luigi> ftLuigiGenerateArticleManageModuleBuilder;
#endif

typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, FT_KINETIC_MEDIATOR_SPEED_T(ftLuigiKineticTransactor, ftLuigiKineticTransactor, ftKineticTransactor, soKineticTransactHelper) > ftLuigiKineticModuleBuildConfig;

class ftLuigiBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftLuigiKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftLuigiInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftLuigiHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftLuigiParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftLuigiResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftLuigiAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftLuigiModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftLuigiMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftLuigiCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftLuigiCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftLuigiLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftLuigiStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftLuigiGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class wnLuigiFireball;
class wnLuigiNegativeZone;

static_assert(sizeof(ftFighterBuilder<ftLuigiBuildConfig>) == 0xE1F4, "Luigi base extent");
class ftLuigi : public ftFighterBuilder<ftLuigiBuildConfig> {
    // HYPOTHESIS: status table at 0xE1F4 (destroyed before the base in the target destructor); contents unidentified.
    soArrayContractibleTable<const soStatusData> unkE1F4;
    ftData* m_data;
public:
    ftLuigi(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    // BYTES: inline; the original emits it among the vtable's weak copies, and the destructor tree of the builder right after
    // the constructor.
    virtual ~ftLuigi() { }
    virtual void onStart(int startKind);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
    // The hooks the article mediator calls to start an article of the pool (HYPOTHESIS: names follow the module map).
    static bool activeArticle(wnLuigiFireball* weapon, soModuleAccesser* acc);
    static bool activeArticle1(wnLuigiNegativeZone* weapon, soModuleAccesser* acc);
};
