#pragma once

#include <wn/wn_weapon_builder.h>

// HYPOTHESIS: the article data type the Landmaster is built from (the common data record of the fighter kind).
struct wnFoxLandMasterData;
struct wnArticleBuildInfo;
class Vec3f;
class soDamage;

// The parameter block of the Landmaster (the constructor stores the data block's +0x34 pointer).
// HYPOTHESIS: meaning of the fields.
struct wnFoxLandMasterParam {
    float unk0; // horizontal acceleration per unit of stick on the ground
    float unk4;
    float unk8; // horizontal deceleration on the ground without stick input
    float unkC; // horizontal acceleration per unit of stick in the air
    float unk10;
    float unk14; // horizontal deceleration in the air without stick input
    float unk18;
    float unk1C;
    s32 unk20;
    float unk24; // speed below which the tread attacks are cleared in status 1
    float unk28; // tread attack power per unit of speed in status 1
    float unk2C; // vertical speed threshold of the tread attacks in the air statuses
    s32 unk30;
    float unk34;
    float unk38; // frames of the life counter per unit of scale (HYPOTHESIS)
    float unk3C; // life counter reduction per unit of (1 + scale)
    float unk40; // scales the attack power of a collision hit
    float unk44; // initial value of work float 0x11000008
    float unk48; // speed at or above which motion 10 starts
    float unk4C; // speed at or above which motion 9 starts
    s32 unk50;   // work int 0x10000006 level at or below which effect 0 starts
    s32 unk54;
    float unk58; // upper bound of work float 0x11000001
    float unk5C; // vertical speed added at the jump while work flag 0x12000003 is set
    float unk60; // vertical speed added at the jump otherwise, while falling
    float unk64; // horizontal speed limit at the jump
    float unk68; // vertical speed above which the jump clamps it
    float unk6C; // gravity added in the air while the vertical speed is at most unk74 (status 0x23, HYPOTHESIS)
    s32 unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80; // horizontal speed limit in the air
    float unk84; // gravity of the Landmaster kinetic mode 0x23
    float unk88; // falling speed limit
    float unk8C;
    float unk90; // work float 0x11000001 increase per frame outside status 6
    float unk94; // vertical speed threshold of the faster decrease in status 6
    float unk98; // faster decrease of work float 0x11000001
    float unk9C; // lower bound of the speed range of the vertical vibration
    float unkA0; // upper bound of the speed range of the vertical vibration
    float unkA4; // amplitude limit of the vertical vibration
    float unkA8; // vertical vibration step at the bottom of the speed range
    float unkAC; // limit of the Z slide
    float unkB0; // Z slide return step while the speed is constant
    float unkB4; // Z slide per speed change
    float unkB8; // Z slide rate scale
    float unkBC; // divisor of the landing vibration step
    float unkC0; // scales the speed into status work float 0x21000008
    float unkC4; // landing vibration rate scale
};

#if defined(WN_FOX_LAND_MASTER_UNIT) || (defined(WN_FOX_LAND_MASTER_FIGHTER_TU) && defined(WN_WEAPON_BUILDER))
// The unit that owns the constructor instantiates the builders. The fighter units that own the weak copy of the
// destructor (Fox, Wolf, Falco: their article pool headers set WN_FOX_LAND_MASTER_FIGHTER_TU) see the same class with
// inline destructors; other users keep the opaque article below.
#ifdef WN_FOX_LAND_MASTER_UNIT
// BYTES: the Landmaster unit calls these builder teardowns out of line; the fighters' weak destructor expands them.
#define WN_FOX_LAND_MASTER_UNIT_OUTLINE __attribute__((never_inline))
#else
#define WN_FOX_LAND_MASTER_UNIT_OUTLINE
// The Landmaster's kinetic module is the article generic one.
#ifndef WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#endif
#endif

#include <wn/wn_kinetic_mediator_impl.h>
#include <wn/wn_kinetic_transactor.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/wn_article_pool.h>
#include <wn/wn_article_manage_module.h>
#include <wn/fox/wn_fox_land_master_shell.h>
#include <so/damage/so_damage_event_presenter.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/builder/ft_builder_motion.h>

WN_STATUS_PROC_VECTOR_ARG_CTOR(10);
FT_DOL_ARRAY_VECTOR(soArticle*, 2);
#if defined(SO_ARTICLE_EVENT_OBSERVER_FULL) && defined(WN_FOX_LAND_MASTER_UNIT)
// BYTES: the builder constructor expands the two-entry observer list constructor: __construct_array over 16 byte
// observers (the full class, SO_ARTICLE_EVENT_OBSERVER_FULL) and postInitialize.
template <>
class soArrayVector<soArticleEventObserver, 2> : public soArrayVectorAbstract<soArticleEventObserver> {
    s32 m_topIndex : sizeof(bit_width<2>) + 1;
    s32 m_lastIndex : sizeof(bit_width<2>) + 1;
    s32 m_size : sizeof(bit_width<2>) + 1;
    u32 m_isFull : 1;
    soArticleEventObserver m_elements[2];
public:
    soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
        soArrayVectorCalculator::postInitialize(*this, size, 2);
    }
    virtual s32 size() const;
    virtual ~soArrayVector() { }
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soArticleEventObserver& atFastAbstractSub(s32 index) const;
    virtual soArticleEventObserver& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
};
#else
WN_ARTICLE_EVENT_OBSERVER_VECTOR(2);
#endif
#ifdef WN_FOX_LAND_MASTER_UNIT // the fighter units declare this array themselves
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 4);
#endif
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 4);
#ifndef WN_FOX_LAND_MASTER_UNIT
// The fighters' weak destructor calls the shared (sora_melee) teardowns of these arrays.
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soAnimCmdControlUnit>, 7);
FT_DOL_ARRAY_VECTOR(soShakeTerm, 1);
FT_DOL_ARRAY_VECTOR(soModelVirtualNode, 1);
#endif

// The ground module of this article. Its constructor, destructor and update live in the ground-module unit.
class wnFoxLandMasterGroundModuleImpl : public soGroundModuleImpl {
public:
    wnFoxLandMasterGroundModuleImpl(soModuleAccesser* acc, soArray<soGroundShapeImpl>* shapes,
                                    soGroundConditionChecker* checker, soEventObserverRegistrationDesc* regDesc);
    virtual ~wnFoxLandMasterGroundModuleImpl();
    // The ground-module unit owns the constructor and this method (it moves the collision's vertices with the node).
    void updateVtxFromNode(u32 mode);
#if defined(WN_FOX_LAND_MASTER_GROUND_UNIT) || defined(WN_FOX_LAND_MASTER_UNIT)
    // HYPOTHESIS: the table that makes the collision vertices follow model nodes (two entry lists, one per facing).
    struct VtxNode {
        u32 m_vtxIndex;
        u32 m_nodeId;
    };
    struct VtxNodeData {
        const VtxNode* m_entries[2];
        u32 m_num;
    };
    virtual void update(u32 index);
    virtual float getRotateYForGrCollisionMatrix();
    void setGrColIndexData(const VtxNodeData* data);
    const VtxNodeData* m_vtxNodeData;
#else
    // HYPOTHESIS: one word past soGroundModuleImpl. The ground-module unit owns the constructor.
    u32 m_unk58;
#endif
};

// HYPOTHESIS: the static data block. Offsets follow the constructor's loads (resource group, parameter block,
// hit data, ground collision index, and the three longs handed to the module build data).
struct wnFoxLandMasterData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnFoxLandMasterParam* m_param; // +0x34
    void* m_virtualNodeData;             // +0x38
    soSet<soCollisionHitData>* m_hitData; // +0x3C
#if defined(WN_FOX_LAND_MASTER_GROUND_UNIT) || defined(WN_FOX_LAND_MASTER_UNIT)
    const wnFoxLandMasterGroundModuleImpl::VtxNodeData* m_vtxNodeData; // +0x40
#else
    const void* m_vtxNodeData; // +0x40
#endif
    s32 unk44;
    s32 unk48;
    s32 unk4C;
};

class wnFoxLandMasterParamAccesser : public wnExtendParamAccesser<3999, 45, 23999, 5, 0, 0> {
public:
    explicit wnFoxLandMasterParamAccesser(const wnFoxLandMasterParam* param) :
        wnExtendParamAccesser<3999, 45, 23999, 5, 0, 0>(33) {
        // Float slots skip the five integer parameters (0x20, 0x30, 0x50, 0x54, 0x70).
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
        m_floats[3] = &param->unkC;
        m_floats[4] = &param->unk10;
        m_floats[5] = &param->unk14;
        m_floats[6] = &param->unk18;
        m_floats[7] = &param->unk1C;
        m_floats[8] = &param->unk24;
        m_floats[9] = &param->unk28;
        m_floats[10] = &param->unk2C;
        m_floats[11] = &param->unk34;
        m_floats[12] = &param->unk38;
        m_floats[13] = &param->unk3C;
        m_floats[14] = &param->unk40;
        m_floats[15] = &param->unk44;
        m_floats[16] = &param->unk48;
        m_floats[17] = &param->unk4C;
        m_floats[18] = &param->unk58;
        m_floats[19] = &param->unk5C;
        m_floats[20] = &param->unk60;
        m_floats[21] = &param->unk64;
        m_floats[22] = &param->unk68;
        m_floats[23] = &param->unk6C;
        m_floats[24] = &param->unk74;
        m_floats[25] = &param->unk78;
        m_floats[26] = &param->unk7C;
        m_floats[27] = &param->unk80;
        m_floats[28] = &param->unk84;
        m_floats[29] = &param->unk88;
        m_floats[30] = &param->unk8C;
        m_floats[31] = &param->unk90;
        m_floats[32] = &param->unk94;
        m_floats[33] = &param->unk98;
        m_floats[34] = &param->unk9C;
        m_floats[35] = &param->unkA0;
        m_floats[36] = &param->unkA4;
        m_floats[37] = &param->unkA8;
        m_floats[38] = &param->unkAC;
        m_floats[39] = &param->unkB0;
        m_floats[40] = &param->unkB4;
        m_floats[41] = &param->unkB8;
        m_floats[42] = &param->unkBC;
        m_floats[43] = &param->unkC0;
        m_floats[44] = &param->unkC4;
        m_ints[0] = &param->unk20;
        m_ints[1] = &param->unk30;
        m_ints[2] = &param->unk50;
        m_ints[3] = &param->unk54;
        m_ints[4] = &param->unk70;
    }
#ifdef WN_FOX_LAND_MASTER_UNIT
    virtual ~wnFoxLandMasterParamAccesser();
#else
    virtual ~wnFoxLandMasterParamAccesser() { }
#endif
};
static_assert(sizeof(wnFoxLandMasterParamAccesser) == 0xF0, "Landmaster parameter accesser extent");

// One normal energy then one gravity energy. The transactor methods live in the kinetic-transactor unit.
class wnFoxLandMasterKineticTransactor;
typedef soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> >,
        soTypeList<soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<1, 1> >,
        soTypeListNullType> > wnFoxLandMasterKineticEnergyTypeList;
typedef soLineInvertHierarchy<wnFoxLandMasterKineticEnergyTypeList, soInstancePool, soInstancePoolRoot>
    wnFoxLandMasterKineticPools;
typedef soKineticTransactorInfo<wnFoxLandMasterKineticTransactor, wnFoxLandMasterKineticTransactor, wnKineticTransactor,
                                soKineticTransactHelper>
    wnFoxLandMasterKineticTransactorInfo;

class wnFoxLandMasterKineticTransactor {
#ifdef WN_FOX_LAND_MASTER_GROUND_UNIT
    u8 unk0;
#endif
public:
#ifdef WN_FOX_LAND_MASTER_GROUND_UNIT
    // HYPOTHESIS: as the Pit Ikarus transactor, the per-mode helpers run on an empty one-byte object.
    void changeKineticSub(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc);
    void changeKineticSub(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) const;
    void fn_27_31A5BC(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc);
    void fn_27_31A79C(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) const;
#endif
    static void changeKinetic(int kineticType, wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc);
    static void addSpeed(void* speed, wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc);
    static void addSpeedOutside(int type, void* speed, wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc);
#ifdef WN_FOX_LAND_MASTER_TRANSACTOR_OUTLINE
    // The kinetic-transactor unit owns one update per energy type; the pool loops of the other units call them.
    static void updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc);
    static void updateEnergy(wnKineticEnergyGravity* energy, soModuleAccesser* acc);
#else
    template <typename E>
    static void updateEnergy(E* energy, soModuleAccesser* acc) {
        if (energy->isEnable() == true && !energy->isSuspend())
            energy->updateEnergy(acc);
    }
#endif
};

typedef soKindInfoGeneric<2, 33> wnFoxLandMasterShellKindInfo;
typedef soInstancePoolInfo<wnFoxLandMasterShell, 1, wnInstanceHolder, soIntToType<0> > wnFoxLandMasterShellPoolInfo;
typedef soTypeList<wnFoxLandMasterShellPoolInfo, soTypeListNullType> wnFoxLandMasterShellPoolList;

// The shell is built in place: article id 0, the owner's kind pair, the owner's heap, and the shell's data block.
template <>
class wnInstanceHolder<wnFoxLandMasterShell, wnFoxLandMasterShellKindInfo, soIntToType<0> > {
public:
    virtual ~wnInstanceHolder() { }
    // Built from the owner's kind pair and heap module, and the shell data of the owner's fighter kind.
#ifdef WN_FOX_LAND_MASTER_UNIT
    wnInstanceHolder(soModuleAccesser* acc) :
        m_instance(0,
                   wnArticleBuildInfo(reinterpret_cast<const wnArticleKindInfo*>(
                                          &dynamic_cast<Weapon&>(acc->getStageObject()).getKindInfo()),
                                      &acc->getHeapModule()),
                   g_ftCommonDataAccesser.getWeaponData<wnFoxLandMasterShellData>(
                       ownerFighterKind(dynamic_cast<Weapon&>(acc->getStageObject())), &DataFlag(false).value)) { }
#else
    // BYTES: the fighter units need the body too: its casts place Weapon's type information in their .data.
    wnInstanceHolder(soModuleAccesser* acc) : m_instance(0, shellInfo(acc), shellData(acc)) { }
#endif
    wnFoxLandMasterShell* getEnergy() { return &m_instance; }
private:
#ifndef WN_FOX_LAND_MASTER_UNIT
    static wnArticleBuildInfo shellInfo(soModuleAccesser* acc) {
        Weapon* owner = &dynamic_cast<Weapon&>(acc->getStageObject());
        wnArticleBuildInfo info;
        info.kindInfo = reinterpret_cast<const wnArticleKindInfo*>(&owner->getKindInfo());
        info.heapModule = &acc->getHeapModule();
        return info;
    }
    static const wnFoxLandMasterShellData* shellData(soModuleAccesser* acc) {
        Weapon* owner = &dynamic_cast<Weapon&>(acc->getStageObject());
        bool resourceGroup = false;
        return g_ftCommonDataAccesser.getWeaponData<wnFoxLandMasterShellData>(owner->getKindInfo().subKind, &resourceGroup);
    }
#endif
    // HYPOTHESIS: a one-byte object built for the call, as in the Toad's spore holder (wn/peach/wn_peach_kinopio.h).
    struct DataFlag {
        bool value;
        DataFlag(bool v) : value(v) { }
    };
    // BYTES: by value, so the kind is read right after the first cast.
    static s32 ownerFighterKind(const Weapon& weapon) { return weapon.getKindInfo().subKind; }
    wnFoxLandMasterShell m_instance;
};

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
class soArticleMediatorImpl : public soArticleMediator {
public:
    // HYPOTHESIS: the article pool is the kinetic line hierarchy with the kind info in the holder's second argument.
    typedef soLineInvertHierarchy<PoolTL, soInstancePool, soInstancePoolRoot, KindInfo> PoolHierarchy;
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum() { return 1; }
    virtual void setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
    PoolHierarchy& getPools() { return m_pools; }
private:
    PoolHierarchy m_pools;
    bool m_autoRecycle;
};

typedef soArticleMediatorImpl<wnFoxLandMasterShellPoolList, soTypeListNullType, wnFoxLandMasterShellKindInfo,
                              soTypeListNullType>
    wnFoxLandMasterArticleMediator;

// HYPOTHESIS: the builder keeps the mediator in a soSelectInstanceHolder (as the Kinopio and Wario units model it).
template <class Mediator>
class soSelectInstanceHolder<Mediator, soArticleMediatorNull> {
    Mediator m_mediator;
public:
    soSelectInstanceHolder(soModuleAccesser* acc) : m_mediator(acc) { }
    ~soSelectInstanceHolder() { }
    soArticleMediator* getMediator() { return &m_mediator; }
};

// HYPOTHESIS: source spelling. The module map names soGenerateArticleManageModuleBuilder over this config, and the
// config's argument is the article mediator. The module keeps a list of two article slots for the one shell.
template <class Mediator>
class soGenerateArticleManageModuleBuildConfig {
public:
    typedef Mediator MediatorType;
    enum { ArticleCount = 2 };
};

template <class BC>
class soGenerateArticleManageModuleBuilder {
    soArrayVector<soArticle*, BC::ArticleCount> m_articles;
    soArrayVector<soArticleEventObserver, BC::ArticleCount> m_observers;
    // The fighter unit's teardown tests the holder and then the mediator for null (two checks on one address), as
    // the Kinopio builder does; the map's config argument is longer than the mediator type alone.
    soSelectInstanceHolder<typename BC::MediatorType, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(0), m_observers(BC::ArticleCount, 0), m_mediator(acc),
        m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    // BYTES: the weapon builder destructor calls this one out of line.
    ~soGenerateArticleManageModuleBuilder() WN_FOX_LAND_MASTER_UNIT_OUTLINE { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

typedef soGenerateArticleManageModuleBuildConfig<wnFoxLandMasterArticleMediator> wnFoxLandMasterArticleBuildConfig;
typedef soGenerateArticleManageModuleBuilder<wnFoxLandMasterArticleBuildConfig> wnFoxLandMasterArticleManageModuleBuilder;

// Fifth effect value is 5 (the common article configuration uses -1). The builder is otherwise the common one.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 0, 1, 5, T> > :
    public soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> > {
    u8 unk38[4];
    typedef soArrayNull<efScreenHandle> ScreenNullHolder;
    soArraySelectHolder<1, soArrayVector<efScreenHandle, 1>, ScreenNullHolder> m_screens;
    soArrayVector<u32, 1> m_u32s;
    T m_effectModule;
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> >(1, 0),
        m_screens(1, 0), m_u32s(1, 0, 0),
        m_effectModule(acc, this->get(), nodeData, &m_u32s, soSingletonHolder<soArrayNull<soEffectTime> >::getInstance(),
                       emitData, regDesc, commonData, 5, screenData, m_screens.get()) { }
    T* getModule() { return &m_effectModule; }
    // BYTES: the weapon builder destructor calls this one out of line.
    ~soEffectModuleBuilder() WN_FOX_LAND_MASTER_UNIT_OUTLINE { }
};

class wnFoxLandMasterAnimCmdModuleSubBuildConfig :
    public wnAnimCmdModuleSubBuildConfigDefault<1, 10, 0, 0, 1, 11, 0, 0, 1, 11, 0, 0, 1, 11, 0, 0> {
public:
    enum { Unit5Enabled = 1 };
};

struct wnFoxLandMasterModuleAccesserBuildConfig : public wnCommonBuildConfig {
#ifdef WN_FOX_LAND_MASTER_UNIT
    typedef soKineticModuleBuildConfig<soKineticModuleGenericImpl,
#else
    // The fighter units keep their own one-argument kinetic config; the builder (expanded in the weak destructor) is
    // the same with the mediator spelled through the two-argument form.
    typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl,
#endif
                                       soKineticMediatorImpl<wnFoxLandMasterKineticEnergyTypeList,
                                                             wnFoxLandMasterKineticTransactorInfo> >
        KineticModuleBuildConfig;
    typedef soInsideEventManageModuleBuildConfig<17, 33, 4, 2, 4, 4, 4, 5, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 1, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<11, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soGroundModuleBuildConfig<1, wnFoxLandMasterGroundModuleImpl> GroundModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 4, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfig<soCollision::Category_Fighter, 4, 1, soCollisionHitModuleImpl, 0x3FF, true>
        CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soShakeModuleBuildConfig<1, soShakeModuleImpl> ShakeModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnControllerModuleBuildConfig<soControllerModuleLinkRef, 0, 0> ControllerModuleBuildConfig;
    typedef soAnimCmdModuleBuildConfig<7, soAnimCmdModuleImpl> AnimCmdModuleBuildConfig;
    typedef wnFoxLandMasterAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    // The shared weapon list carries six terms. This status builds one group of eight.
    typedef soTypeList<soIntToType<8>, soTypeListNullType> StatusTransitionTypeList;
    typedef wnStatusModuleBuildConfig<10, soGeneralWorkBuildConfig<4, 10, 1>, 10,
                                      soTransitionModuleBuildConfig<StatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<11, 14, 1> GeneralWorkBuildConfig;
    typedef wnFoxLandMasterArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef wnEffectModuleBuildConfig<1, 1, 0, 1, 5, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soShadowModuleBuildConfig<soShadowModuleImpl> ShadowModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<5, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
};

template <>
class wnWeaponBuilder<wnFoxLandMasterModuleAccesserBuildConfig> : public Weapon {
protected:
    wnModuleAccesserBuilder<wnFoxLandMasterModuleAccesserBuildConfig> m_modules; // +0xCC
    u32 m_modulesPad;
public:
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd);
#ifdef WN_FOX_LAND_MASTER_UNIT
    virtual ~wnWeaponBuilder();
    virtual void deactivateDescendantForce();
#else
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() {
        wnDeactivateArticleDescendants(m_modules.m_generateArticleBuilder);
    }
#endif
};

class wnFoxLandMaster : public wnWeaponBuilder<wnFoxLandMasterModuleAccesserBuildConfig>, public soDamageEventObserver {
public:
    const wnFoxLandMasterParam* m_param; // +0x4870
    const wnFoxLandMasterParam* getParam() const { return m_param; }
    wnFoxLandMaster(s32 articleId, const wnArticleBuildInfo& info, const wnFoxLandMasterData* data);
#ifdef WN_FOX_LAND_MASTER_UNIT
    virtual ~wnFoxLandMaster();
#else
    virtual ~wnFoxLandMaster() { }
#endif
    void activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, float scale, int heapType);
    virtual void processUpdate();
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData* attackData, u32 index, int,
                                         soModuleAccesser* moduleAccesser, soCollisionLog* collisionLog);
    virtual void notifyEventOnDamage(soDamage* damage, bool isReaction, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                         soModuleAccesser* moduleAccesser);
private:
    wnFoxLandMasterParamAccesser m_paramAccesser; // +0x4874
    nw4r::math::MTX34 m_virtualNodeMtx[9]; // +0x4964: the model module's virtual nodes (not constructed)
};

static_assert(sizeof(wnWeaponBuilder<wnFoxLandMasterModuleAccesserBuildConfig>) == 0x4864,
              "Landmaster weapon builder extent");
static_assert(offsetof(wnFoxLandMaster, m_param) == 0x4870, "Landmaster parameter offset");

#else

// Fox's Final Smash vehicle. Extent known from the fighter's article pool; the internal layout stays opaque until the
// constructor (in sora_melee) is reconstructed.
class wnFoxLandMaster : public Weapon {
    // HYPOTHESIS: the opaque part holds the module builders of the weapon builder and the soDamageEventObserver base at
    // +0x4864 (the map's notifyEventOnDamage thunk adjusts by 18532).
    u8 m_storage[0x4870 - sizeof(Weapon)];
public:
    const wnFoxLandMasterParam* m_param; // +0x4870
    // HYPOTHESIS: accessor spelling; the status helpers read the block through an inline accessor (a direct member
    // read allocates their registers differently).
    const wnFoxLandMasterParam* getParam() const { return m_param; }
private:
    u8 m_storage4874[0x4B14 - 0x4874];
public:
    wnFoxLandMaster(s32 articleId, const wnArticleBuildInfo& info, const wnFoxLandMasterData* data);
    virtual ~wnFoxLandMaster();
    // HYPOTHESIS: parameter meanings follow the call in the fighters' article hooks (founder, resource id, team, position,
    // facing, two floats, life/frame count).
    void activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, float scale, int heapType);
    virtual void processUpdate();
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData* attackData, u32 index, int,
                                         soModuleAccesser* moduleAccesser, soCollisionLog* collisionLog);
    // HYPOTHESIS: the soDamageEventObserver override; the opaque shell does not model that base.
    virtual void notifyEventOnDamage(soDamage* damage, bool isReaction, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                         soModuleAccesser* moduleAccesser);
};

#endif

static_assert(sizeof(wnFoxLandMaster) == 0x4B14, "Landmaster article extent");
