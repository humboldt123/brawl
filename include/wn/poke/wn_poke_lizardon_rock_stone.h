#pragma once

// The stones the Lizardon rock breaks into (article kind 0xF). The full class is only built by the unit that defines it
// (WN_WEAPON_BUILDER); everyone else sees the opaque shell declared in ft/poke/ft_poke_lizardon_article_pools.h.
// HYPOTHESIS: all names that are not in the module map, and the data layout.

#include <wn/wn_weapon_builder.h>

struct wnPokeLizardonRockStoneData;

#ifdef WN_WEAPON_BUILDER
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <wn/wn_anim_cmd_null_stack.h>

struct wnPokeLizardonRockStoneData {
    s32 m_resGroupNo;
};

// HYPOTHESIS: this article's command threads keep short interpreter stacks (the map names give 2 for threads 1 to 3, 0 for
// thread 0); the uniq thread is as in the default.
// HYPOTHESIS: thread 0 of this article owns no interpreter stack (it hands the null array in), so no storage is left between
// the table word and the address pack.
template <int Id>
class soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<Id, 1, 2, 0, 0, 0, 0, 0> > {
    typedef soAnimCmdControlUnitBuildConfig<Id, 1, 2, 0, 0, 0, 0, 0> BC;
    typedef soArrayContractibleTable<const acAnimCmdConv*> TableT;
    soAnimCmdFirstMember<TableT> m_table;                 // +0
    u32 unk10;                                            // +0x10
    soAnimCmdAddressPackArraySeparate m_pack;             // +0x14
    soAnimCmdInterpreter m_interpreter;                   // +0x30
public:
    soAnimCmdControlUnitBuilder(soModuleAccesser* acc, void* data0, void* data1, void* data2, const ftResetSlot& slot = ftResetSlot()) :
        m_table((const acAnimCmdConv**)data0, BC::Capacity),
        m_pack(&m_table.m_member, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),
        m_interpreter(ftGetManageId(acc),
                      ftNullStackWithReset<acCmdInterpreterStackData>(slot, 0),
                      BC::UnitId, BC::InterpMode, 1.0f, &slot.value) {
        soAttributeFlag attr(BC::AttrMask);
        soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
    ~soAnimCmdControlUnitBuilder() { }
};

class wnPokeLizardonRockStoneAnimCmdSubBuildConfig {
public:
    typedef soAnimCmdControlUnitBuildConfig<0, 1, 2, 0, 0, 0, 0, 0> Unit0Config;
    typedef soAnimCmdControlUnitBuildConfig<1, 2, 2, 0, 0, 1, 0, 2> Unit1Config;
    typedef soAnimCmdControlUnitBuildConfig<2, 2, 2, 0, 0, 1, 0, 2> Unit2Config;
    typedef soAnimCmdControlUnitBuildConfig<3, 2, 2, 0, 0, 1, 0, 2> Unit3Config;
    typedef soAnimCmdControlUnitBuildConfigUniq<4, 2> Unit4Config;
    enum { Unit0Enabled = 1, Unit1Enabled = 1, Unit2Enabled = 1, Unit3Enabled = 1, Unit4Enabled = 1 };
};

#include <wn/wn_effect_module_builder_null_arrays.h>
#include <so/so_singleton_concrete.h>

// HYPOTHESIS: the status module owns no unique process list (it hands in the null array), no work bank and no transitions.
// The original's config also carries the unique process count: the stone's status builder is another instantiation than
// the leaf cutter's (same kinds, data and transitions, but a two-entry process list), with its own weak destructor.
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig, s32 UniqProcCount>
class wnStatusModuleBuildConfigUniqCount {
public:
    enum { StatusKindCap = StatusKinds, DataCount = StatusDataCount, UniqProcCap = UniqProcCount };
    typedef GeneralWorkConfig GeneralWorkBuildConfig;
    typedef TransitionConfig TransitionBuildConfig;
};
typedef wnStatusModuleBuildConfigUniqCount<2, soGeneralWorkBuildConfigNull, 2, soTransitionModuleBuildConfigNull, 0>
    wnPokeLizardonRockStoneStatusBuildConfig;
// A partial specialization, so its singleton and constant are laid out where the stone's constructor first uses them.
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class soStatusModuleBuilder<wnStatusModuleBuildConfigUniqCount<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig, 0> > {
    typedef wnStatusModuleBuildConfigUniqCount<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig, 0> BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;                         // +0x00
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;              // +0x10
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;           // +0x11
    soSingletonHolder<soArrayNull<soStatusUniqProcess*> > m_uniqProcs;                  // +0x12
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;                          // +0x14
    soStatusModuleImpl m_module;                                                        // +0x28
    u32 unkD4;                                                                          // +0xD4
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)soSingletonHolder<soArrayNull<soStatusUniqProcess*> >::getInstance(),
                 m_generalWorkBuilder.getModule(), m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, BC::UniqProcCap, 1) { }
    // The status count handed in is that of the uniq process list, and the null list holds none.
    soStatusModule* getModule() { return &m_module; }
};

// HYPOTHESIS: the stones build neither the damage, situation nor hit event unit (no capacity, no manage id query).
struct wnPokeLizardonRockStoneInsideEventManageModuleTypes {
    enum {
        hasStatus = true,
        hasAnimCmd = true,
        hasDamage = true,
        hasLink = true,
        hasSituation = true,
        hasCollisionHit = true,
        hasCollisionAttack = true,
        hasModel = true,
        hasArticle = true,
        hasCapture = true,
        hasCollisionShield = true,
        hasCollisionReflector = true,
        hasCollisionAbsorber = true,
        hasCollisionSearch = true,
        hasItemManage = true,
        hasMotion = true,
        hasGimmick = true,
        hasTurn = true,
        hasCollisionCatch = true,
    };
};

template <typename B>
class soInsideEventManageModuleBuilder<B, wnPokeLizardonRockStoneInsideEventManageModuleTypes> {
    typedef wnPokeLizardonRockStoneInsideEventManageModuleTypes T;
    soInsideEventManageModuleBuilder_MEMBER_LIST
public:
    soInsideEventManageModuleBuilder() :
        m_entity(),
        m_module(this),
        m_status(m_module.getManageId(), B::StatusEvtId),
        m_animCmd(m_module.getManageId(), B::AnimCmdEvtId),
        m_link(m_module.getManageId(), B::LinkEvtId),
        m_collisionAttack(m_module.getManageId(), B::CollisionAttackEvtId),
        m_model(m_module.getManageId(), B::ModelEvtId),
        m_article(m_module.getManageId(), B::ArticleEvtId),
        m_collisionShield(m_module.getManageId(), B::CollisionShieldEvtId),
        m_turn(m_module.getManageId(), B::TurnEvtId) { }
    ~soInsideEventManageModuleBuilder() { }
    soEventManageModuleImpl* getModule() { return &m_module; }
};

class wnPokeLizardonRockStoneModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<11, 18, 0, 1, 0, 0, 4, 4, 1, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, wnPokeLizardonRockStoneInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef wnPokeLizardonRockStoneInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soModelModuleBuildConfig<2, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfigNull,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnPokeLizardonRockStoneStatusBuildConfig StatusModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef wnKineticModuleBuildConfigSized<wnKineticModuleImpl, soKineticMediatorNull, 2> KineticModuleBuildConfig;
    typedef wnEffectModuleBuildConfig<0, 0, 0, 1, -1, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<9, 7, 1> GeneralWorkBuildConfig;
    typedef wnPokeLizardonRockStoneAnimCmdSubBuildConfig AnimCmdModuleSubBuildConfig;
};

class wnPokeLizardonRockStone : public wnWeaponBuilder<wnPokeLizardonRockStoneModuleAccesserBuildConfig> {
public:
    wnPokeLizardonRockStone(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonRockStoneData* data);
    virtual ~wnPokeLizardonRockStone() { }
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index);
    // Same declaration as the opaque shell in ft/poke/ft_poke_lizardon_article_pools.h (wnPokeLizardonRock calls it).
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float angle, float speed, int life, int variant);
};
#ifndef WN_POKE_TRAINER_FINAL_UNIT // the Final Smash unit includes this header for the shared builders only
static_assert(sizeof(wnPokeLizardonRockStone) == 0x16DC, "wnPokeLizardonRockStone layout is wrong!");
#endif
#endif
