#pragma once

#include <so/so_value_accesser.h>
#include <wn/wn_module_accesser_builder.h>
// After the weapon builder scaffolding (its fighter chain defines the helpers the builder headers use).
#include <ft/builder/ft_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/article/so_article_mediator_null.h>

struct wnArticleBuildInfo;

// HYPOTHESIS: the parameter block of the jolt: the value of two work ints (0x10000003 and 0x10000004) and the launch.
struct wnPikachuThunderJoltParam {
    s32 unk0;
    float m_angle; // +0x04
    float m_speed; // +0x08
};

// HYPOTHESIS: the Pikachu thunder jolt article data (kind 9): the class info createArray reads the
// resource group number (+0x00, cast to u8 for the module build data) and the parameter pointer
// (+0x34, stored at article +0x1F90); the middle stays unreconstructed.
struct wnPikachuThunderJoltData {
    s32 m_resGroupNo;     // 0x00
    u8 unk4[0x30];        // 0x04
    const wnPikachuThunderJoltParam* m_param;  // 0x34
};

// BYTES: the builder constructor expands the one-entry observer list constructor: __construct_array over 16 byte
// observers (the full class, SO_ARTICLE_EVENT_OBSERVER_FULL) and postInitialize.
template <>
class soArrayVector<soArticleEventObserver, 1> : public soArrayVectorAbstract<soArticleEventObserver> {
    s32 m_topIndex : sizeof(bit_width<1>) + 1;
    s32 m_lastIndex : sizeof(bit_width<1>) + 1;
    s32 m_size : sizeof(bit_width<1>) + 1;
    u32 m_isFull : 1;
    soArticleEventObserver m_elements[1];
public:
    soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
        soArrayVectorCalculator::postInitialize(*this, size, 1);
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

// HYPOTHESIS: source spelling: the config over the mediator and the builder over the config, as in the other article owners.
template <class Mediator>
class soGenerateArticleManageModuleBuildConfig {
public:
    typedef Mediator MediatorType;
    enum { ArticleCount = 1 };
};

// The jolt has no mediator of its own: the holder is empty and hands out the shared null mediator.
template <>
class soSelectInstanceHolder<soArticleMediatorNull, soArticleMediatorNull> {
public:
    soArticleMediator* getMediator() { return soSingletonHolder<soArticleMediatorNull>::getInstance(); }
};

template <class Mediator>
class soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<Mediator> > {
    typedef soGenerateArticleManageModuleBuildConfig<Mediator> BC;
    soArrayVector<soArticle*, BC::ArticleCount> m_articles;
    soArrayVector<soArticleEventObserver, BC::ArticleCount> m_observers;
    soSelectInstanceHolder<Mediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(), m_observers(BC::ArticleCount, 0),
        m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    ~soGenerateArticleManageModuleBuilder() { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

// The module set the original unit instantiates: the Mario fireball set with two changes - the
// standalone general-work builder uses <6,1,1> (the fireball keeps the shared <7,6,1> default) and
// the generate-article-manage module holds one article instead of being the null builder. The
// net effect is a builder 0x50 bytes larger than the Mario fireball's at every member after them.
class wnPikachuThunderJoltModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soVisibilityModuleBuildConfigNull VisibilityModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    // The capacity-carrying config class: link capacity 5 (the one-argument config would fix it at 7
    // and change the extent).
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    // The smaller general-work selection this weapon uses; it is what the standalone work builder
    // member instantiates (the status module keeps its own <2,2,1> selection).
    typedef soGeneralWorkBuildConfig<6, 1, 1> GeneralWorkBuildConfig;
    typedef wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfig<2, 2, 1>, 1,
                                     soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0>
        AnimCmdModuleSubBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<soArticleMediatorNull> > GenerateArticleManageModuleBuilder;
};

template <>
class soModuleAccesserBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnPikachuThunderJoltModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd) __attribute__((never_inline)); // BYTES: a call in the article constructor
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};

// The jolt article. The shared class info placement-news it with the constructor below (the 0x3D8
// createArray allocates the 0x1F94 extent and ends with the nine multiple-inheritance vptr writes).
class wnPikachuThunderJolt : public wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig> {
    const wnPikachuThunderJoltParam* m_param;  // 0x1F90
public:
    wnPikachuThunderJolt(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJoltData* data);
    virtual ~wnPikachuThunderJolt();
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    // HYPOTHESIS: argument types; kind is 3, or 0xe for Kirby's copy.
    void activate(int founderTaskId, u32 resourceId, const Vec3f& pos, int team, int kind, float lr);
    // Starts the second stage from the jolt that owns the accesser (its position and direction).
    static bool activeArticle(class wnPikachuThunderJolt2* jolt2, soModuleAccesser* acc);
};

static_assert(sizeof(soModuleAccesserBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>) == 0x1898,
              "jolt module builder extent");
static_assert(sizeof(wnModuleAccesserBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>) == 0x1E48,
              "jolt article modules extent");
static_assert(sizeof(wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>) == 0x1F90,
              "jolt weapon builder extent");
static_assert(sizeof(wnPikachuThunderJolt) == 0x1F94, "jolt article extent");
