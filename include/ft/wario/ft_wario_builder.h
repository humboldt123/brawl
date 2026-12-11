#pragma once

// Builder view of ftWario for ft_wario.cpp only. The status units include ft_wario.h, whose Fighter-based
// declaration keeps the same layout; their status-process headers cannot coexist with the builder headers.
#include <ft/ft_fighter_builder.h>
#include <ft/wario/ft_wario_param.h>
#include <so/anim/so_anim_obj.h>
#include <sr/sr_common.h>
#include <types.h>

class soModuleAccesser;
struct ftWarioData;

// Wario dispatches his own kinetic modes (changeKinetic/changeKineticSub close this translation unit) but updates
// energies through the shared fighter transactor.
class ftWarioKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    static void changeKineticSub(bool*, void* pools, Vec2f* speed, soModuleAccesser* acc);
};

////////////////////////////////////////
// Wario Build Configuration
////////////////////////////////////////

// Template arguments follow the module map's builder instance names.
typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftWarioInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftWarioHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftWarioParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftWarioResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImplVariable> ftWarioModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<305, 531> ftWarioAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<531, soMotionModuleImpl, 2, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftWarioMotionModuleBuildConfig;
typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftWarioCollisionShieldModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 20, 2, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftWarioCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<9, soLinkModuleImpl> ftWarioLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<305, soGeneralWorkBuildConfig<18, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftWarioStatusModuleBuildConfig;
typedef soCollisionSearchModuleBuilder<soCollisionSearchModuleBuildConfig<soCollisionSearchModuleImpl> > ftWarioCollisionSearchModuleBuilder;
typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, ftKineticMediatorImplT<ftWarioKineticTransactor, ftKineticTransactor> > ftWarioKineticModuleBuildConfig;

#ifdef FT_WARIO_ARTICLE_POOLS
#include <ft/wario/ft_wario_article_pools.h>
typedef ftWarioArticleManageModuleBuilder ftWarioGenerateArticleManageModuleBuilder;
#else
// HYPOTHESIS: soGenerateArticleManageModuleBuilder (wnWarioBike pools), not reconstructed yet
typedef ftOpaqueGenerateArticleManageModuleBuilder<0x4BC8, Fighter_Wario> ftWarioGenerateArticleManageModuleBuilder;
#endif

// HYPOTHESIS: Chomp uses the four additional primary item slots.
// Native builder construction selects seven primary slots and four auxiliary
// slots; the remaining fields and module interface are shared.
class ftWarioItemManageModuleBuildConfig : public soItemManageModuleBuildConfig<soItemManageModuleImpl> {
public:
    enum { ItemCapacity = 7 };
};

class ftWarioBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftWarioInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftWarioHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftWarioParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftWarioResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftWarioAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftWarioModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftWarioMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftWarioCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftWarioCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftWarioLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftWarioStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftWarioCollisionSearchModuleBuilder CollisionSearchModuleBuilder;
    typedef ftWarioKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftWarioGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef soAreaModuleBuildConfigInstances<10, ftAreaModuleImpl> AreaModuleBuildConfig;
    typedef ftWarioItemManageModuleBuildConfig ItemManageModuleBuildConfig;
};

// The owned status table, data pointer and gauge animation follow the builder.
static_assert(sizeof(ftFighterBuilder<ftWarioBuildConfig>) == 0xD2E8, "Wario builder extent");
class ftWario : public ftFighterBuilder<ftWarioBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusDataTable; // +0xD2E8
    ftWarioData* m_data; // +0xD2F8
    soAnimObj m_waftAnim; // +0xD2FC
public:
    ftWario(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    ftWarioExtendParam* getExtendParam();
    virtual void onActivate();
    virtual void onDeactivate();
    virtual void onStart(int startKind);
    virtual void toDead(Dead::Reason reason);
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);
    virtual void notifyEventChangeStatus(int, int, const soStatusData*, soModuleAccesser*);
    virtual bool notifyEventAnimCmd(acAnimCmd*, soModuleAccesser*, s32);
    virtual void notifyEventCollisionSearch(soCollisionLog*, soModuleAccesser*);
    virtual void change(void*, int);
    virtual void setupChangeSucceedWork(void*);
    virtual void changeSucceedCore(void*, int);
    virtual void processUpdate();
    static bool activeArticle(class wnWarioGarlic*, soModuleAccesser*);
};
static_assert(sizeof(ftWario) == 0xD324, "Wario allocation size is wrong!");
