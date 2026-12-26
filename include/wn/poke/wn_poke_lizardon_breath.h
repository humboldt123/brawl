#pragma once

#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything

// WN_POKE_LIZARDON_FIGHTER_TU: Lizardon's own unit keeps a weak copy of the destructor, so it needs the complete class.
#if defined(WN_POKE_LIZARDON_BREATH_BUILD) || defined(WN_POKE_LIZARDON_FIGHTER_TU)
#include <wn/wn_weapon_builder.h>
#ifndef WN_POKE_LIZARDON_FIGHTER_TU
// BYTES: the sora_melee unit mode of the module accesser builder is shared with the Light Bow (wn/zelda/wn_zelda_lighting_bow.h).
#define WN_ZELDA_LIGHTING_BOW_UNIT
#include <wn/zelda/wn_zelda_lighting_bow.h>
#endif
#include <wn/wn_anim_cmd_full_property.h>
#include <wn/wn_anim_cmd_null_stack.h>
#include <wn/wn_inside_event_all_units.h>

// HYPOTHESIS: same layout as the Bowser breath parameter block.
struct wnPokeLizardonBreathParam {
    float m_groundOffsetY;
    int m_work5;
    int m_work6;
    float m_speedRandMin;
    float m_speedRandMax;
};
struct wnPokeLizardonBreathData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnPokeLizardonBreathParam* m_param; // +0x34
};

// HYPOTHESIS: thread 0 of this article owns no interpreter stack (it hands the null array in), so no storage is left between
// the table word and the address pack.
// BYTES: a template, so that the null stack singleton is instantiated with the anim cmd sub builder (the last .bss record).
template <int Id>
class soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<Id, 1, 1, 0, 0, 0, 0, 0> > {
    typedef soAnimCmdControlUnitBuildConfig<Id, 1, 1, 0, 0, 0, 0, 0> BC;
    typedef soArrayContractibleTable<const acAnimCmdConv*> TableT;
    soAnimCmdFirstMember<TableT> m_table;     // +0
    u32 unk10;                                // +0x10
    soAnimCmdAddressPackArraySeparate m_pack; // +0x14
    soAnimCmdInterpreter m_interpreter;       // +0x30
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

#ifdef WN_POKE_LIZARDON_FIGHTER_TU
#include <wn/wn_effect_module_builder_null_arrays.h>
#else
#include <wn/poke/wn_poke_effect_module_builder.h>
#include <so/so_singleton_concrete.h>
#endif

// HYPOTHESIS: the status module owns no unique process list (it hands in the null array), no work bank and no transitions.
typedef wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfigNull, 1, soTransitionModuleBuildConfigNull> wnPokeLizardonBreathStatusBuildConfig;
template <s32 StatusKinds>
class soStatusModuleBuilder<wnStatusModuleBuildConfig<StatusKinds, soGeneralWorkBuildConfigNull, 1, soTransitionModuleBuildConfigNull> > {
    typedef wnStatusModuleBuildConfig<StatusKinds, soGeneralWorkBuildConfigNull, 1, soTransitionModuleBuildConfigNull> BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;
    soSingletonHolder<soArrayNull<soStatusUniqProcess*> > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
#ifdef WN_POKE_LIZARDON_FIGHTER_TU
    u32 unkD4; // BYTES: room of the two decide module builders, which this unit's module accesser builder does not list
#endif
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)soSingletonHolder<soArrayNull<soStatusUniqProcess*> >::getInstance(),
                 m_generalWorkBuilder.getModule(), m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, (s32)0, 1) { }
#ifdef WN_ARTICLE_BUILDER_DTOR_OWNER
    ~soStatusModuleBuilder() __attribute__((never_inline)); // BYTES: the unit defines it, where the original emits it
#endif
    soStatusModule* getModule() { return &m_module; }
};

class wnPokeLizardonBreathModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<11, 17, 0, 1, 0, 0, 4, 4, 1, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, wnAllInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef wnAllInsideEventManageModuleTypes InsideEventManageModuleTypes;
    typedef soModelModuleBuildConfig<1, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfigNull,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soResourceModuleBuildConfigNull ResourceModuleBuildConfig;
    typedef soGroundModuleBuildConfig<1, soGroundModuleImpl> GroundModuleBuildConfig;
    typedef soGlowModuleBuildConfig<soGlowModuleSimple> GlowModuleBuildConfig;
#ifndef WN_POKE_LIZARDON_FIGHTER_TU // the fighter unit keeps the common configuration's builder
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfigNull VisibilityModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<11, 7, 1> GeneralWorkBuildConfig;
    typedef wnPokeLizardonBreathStatusBuildConfig StatusModuleBuildConfig;
    typedef wnKineticModuleBuildConfigSized<wnKineticModuleImpl, soKineticMediatorNull, 2> KineticModuleBuildConfig;
#ifdef WN_POKE_LIZARDON_FIGHTER_TU // all three articles of the fighter unit tear down through one builder destructor
    typedef wnEffectModuleBuildConfig<0, 0, 0, 1, -1, soEffectModuleImpl> EffectModuleBuildConfig;
#else
    typedef wnEffectModuleBuildConfig<0, 1, 0, 0, -1, soEffectModuleImpl> EffectModuleBuildConfig;
#endif
    typedef wnAnimCmdModuleSubBuildConfigFullProperty<1, 1, 0, 0, 0, 1, 1, 0, 0, 2, 1, 1, 0, 0, 2, 1, 1, 0, 0, 2>
        AnimCmdModuleSubBuildConfig;
};

#ifndef WN_POKE_LIZARDON_FIGHTER_TU
template <>
class soModuleAccesserBuilder<wnPokeLizardonBreathModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnPokeLizardonBreathModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif

class wnPokeLizardonBreath : public wnWeaponBuilder<wnPokeLizardonBreathModuleAccesserBuildConfig> {
public:
    const wnPokeLizardonBreathParam* m_param;
    wnPokeLizardonBreath(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonBreathData* data);
#ifdef WN_POKE_LIZARDON_FIGHTER_TU
    virtual ~wnPokeLizardonBreath() { }
#else
    virtual ~wnPokeLizardonBreath(); // BYTES: the unit defines it, where the original emits it
#endif
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* moduleAccesser, int index);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual bool reflect();
    void activate(int founderTaskId, int team, const Vec3f& position, int variation,
                  float lr, float speed, float scale, float speedMul, float angle);
};
#else
struct wnPokeLizardonBreathData;

// The flame breath of Lizardon. Opaque shell: its fields are not reconstructed yet.
class wnPokeLizardonBreath : public Weapon {
    union {
        u8 m_unreconstructed[0x164C - sizeof(Weapon)];
        struct {
            u8 unkCC[0x1648 - sizeof(Weapon)];
            const struct {
                float unk0;
                int unk4;
                int unk8;
                float unkC;
                float unk10;
            }* unk1648;
        };
    };
public:
    wnPokeLizardonBreath(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonBreathData* data);
    virtual ~wnPokeLizardonBreath();
    virtual void updateNodeSRT();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual bool reflect();
    void activate(int founderTaskId, int team, const Vec3f& position, int variation,
                  float lr, float speed, float scale, float speedMul, float angle);
};
#endif
//TMPASSERT
