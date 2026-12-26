#pragma once

#include <StaticAssert.h>
#include <so/collision/so_collision_search_event_presenter.h>
#include <so/damage/so_damage_event_presenter.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/so_array.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/templates/so_array_value_wnPikminPikminOwnerInfo.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/wn_weapon_builder.h>
#include <mt/mt_vector.h>
#include <so/link/so_link_event_presenter.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

// The individual Pikmin that Olimar plucks, throws and leads (the article, not the fighter). The article reads its
// per-colour tables from a data block owned by the fighter (wnPikminPikminData) and a parameter block (wnPikminPikminParam).
// HYPOTHESIS: all field names; offsets and the way each field is used are verified by the native code.

// The parameter block of the article. HYPOTHESIS: field names; the accesser exposes these as ids 4000.. (floats) and
// 24000.. (integers) in the order of its constructor.
struct wnPikminPikminParam {
    float unk0, unk4, unk8, unkC, unk10, unk14;
    s32 unk18, unk1C;
    float bloomFrame1; // 0x20: frames of life after which the first (bud) bloom shows
    float bloomFrame2; // 0x24: frames after which the second (flower) bloom shows
    float unk28, unk2C, unk30, unk34, unk38;
    s32 unk3C;
    float unk40, unk44, unk48, unk4C, unk50, unk54, unk58, unk5C, unk60, unk64, unk68, unk6C;
    s32 unk70, unk74, unk78;
    float unk7C, unk80;
    s32 unk84;
    float unk88;
    s32 unk8C;
    float unk90, unk94, unk98, unk9C, unkA0, unkA4, unkA8, unkAC, unkB0;
};
static_assert(sizeof(wnPikminPikminParam) == 0xB4, "Pikmin parameter block extent");

// The per-colour parameters (one entry per variation). HYPOTHESIS: field names.
struct wnPikminPikminParamParticular {
    s32 unk0;
    float unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44, unk48;
    s32 unk4C;
    float unk50, unk54, unk58, unk5C, unk60, unk64, unk68, unk6C, unk70;
};
static_assert(sizeof(wnPikminPikminParamParticular) == 0x74, "Pikmin per-colour parameter extent");

#if defined(WN_PIKMIN_ARTICLE_UNIT) || defined(WN_PIKMIN_ANIMCMD_INLINE_DTOR)
// The per-colour table is the parameter accesser unit's instance: the article unit calls that unit's copy of the
// destructor and emits no copy of the class, so its members are declared only.
template <>
class soArrayContractibleTable<const wnPikminPikminParamParticular>
    : public soArrayContractible<const wnPikminPikminParamParticular>,
      public soConnectable<soArrayContractibleTable<const wnPikminPikminParamParticular> > {
    const wnPikminPikminParamParticular* m_elements;
    s32 m_size;

public:
    soArrayContractibleTable(const wnPikminPikminParamParticular* elmnts, s32 size);
    virtual ~soArrayContractibleTable();
    virtual const wnPikminPikminParamParticular& at(s32 index);
    virtual const wnPikminPikminParamParticular& at(s32 index) const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual s32 size() const;
    bool isNull() const;
    virtual const wnPikminPikminParamParticular& atSub(s32 index) const;
};
#endif

class wnPikminPikminParamAccesser : public wnExtendParamAccesser<3999, 65, 23999, 11, 0, 0> {
    const soArrayContractibleTable<const wnPikminPikminParamParticular> m_particular; // +0x158
    // The per-colour entries are read through the array interface (the queries call `at` through the vtable and
    // do not instantiate the table's own copy early).
    const soArrayFixed<const wnPikminPikminParamParticular>& getParticular() const { return m_particular; }
public:
    wnPikminPikminParamAccesser(const wnPikminPikminParam* param, const wnPikminPikminParamParticular* particular);
    virtual ~wnPikminPikminParamAccesser() { }
    virtual float getParamFloat(soModuleAccesser* moduleAccesser, s32 id, s32 index);
    virtual s32 getParamInt(soModuleAccesser* moduleAccesser, s32 id, s32 index);
};

// The article data block: three tables of animation command lists, one entry for each of the five colour variations.
struct wnPikminPikminData {
    s32 m_resGroupNoWord;                      // 0x0: the low byte is the resource group
    u8 unk4[0x18];
    int unk1C;                                 // 0x1C
    const void* waitAnimTable;                 // 0x74 of the data block of the original; kept as a pointer here
    u8 unk24[0x10];
    s32 unk34;                                 // 0x34: the animation command data of the sixth thread
    const acAnimCmdConv** animCmdTable[3][5];  // 0x38 / 0x4C / 0x60: lists for the three animation command groups
    const void* m_waitAnimTable74;             // 0x74
    const struct wnPikminPikminParam* m_param78; // 0x78
    const struct wnPikminPikminParamParticular* m_particular7C; // 0x7C
    const void* m_hitStatusData;               // 0x80
    s32 unk84;                                 // 0x84
    u8 m_hitData[8];                           // 0x88: opaque collision hit set
    s32 unk90;                                 // 0x90
    s32 unk94;                                 // 0x94
};

// Link events between the article and its leader (Olimar) and the thrown article. HYPOTHESIS: values are the sub kinds of
// soLinkEventArgs used by the native checks.
struct wnPikminLinkEvent : soLinkEventArgs {
    wnPikminLinkEvent(int kind) : soLinkEventArgs(kind) { }
};

// Link events that reach a Pikmin from its parent (HYPOTHESIS: names and layouts follow how the receiver reads them).
struct wnPikminLinkEventVisibility : soLinkEventArgs {
    u8 visible; // 0x5
    wnPikminLinkEventVisibility(int kind) : soLinkEventArgs(kind), visible(0) { }
};
struct wnPikminLinkEventBind : soLinkEventArgs {
    int nodeId; // 0x8: filled in by the receiver
    wnPikminLinkEventBind(int kind) : soLinkEventArgs(kind), nodeId(0) { }
};

// The link event 0xb a Pikmin sends to its nodes when it starts to cling to a fighter (HYPOTHESIS: names; unkC and unk10
// are filled in by the receiver).
struct wnPikminLinkEventCling : soLinkEventArgs {
    int statusKind; // 0x8
    int unkC;
    int unk10;
    int unk14;
    float unk18;
    bool unk1C;
    wnPikminLinkEventCling(int kind, int status) : soLinkEventArgs(kind), statusKind(status), unkC(-1), unk10(-1), unk14(-1), unk18(1.0f), unk1C(true) { }
};

// The article's status kinds. HYPOTHESIS: names follow what each status does in the native code.
enum wnPikminPikminStatus {
    PikminStatus_Wait = 0,
    PikminStatus_Fall = 1,
    PikminStatus_Fall2 = 6,
    PikminStatus_Thrown = 0x17,
    PikminStatus_Dead = 0x1e,
};

enum soCollisionHitStatus { soCollisionHitStatus_Unk0 };
// The article's hit status table is the sora_melee instance: the fighter module calls its constructor and destructor
// and emits no copy of the class, so its members are declared only.
template <>
class soArrayContractibleTable<const soCollisionHitStatus>
    : public soArrayContractible<const soCollisionHitStatus>,
      public soConnectable<soArrayContractibleTable<const soCollisionHitStatus> > {
    const soCollisionHitStatus* m_elements;
    s32 m_size;

public:
    soArrayContractibleTable(const soCollisionHitStatus* elmnts, s32 size);
    virtual ~soArrayContractibleTable();
    virtual const soCollisionHitStatus& at(s32 index);
    virtual const soCollisionHitStatus& at(s32 index) const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual s32 size() const;
    bool isNull() const;
    virtual const soCollisionHitStatus& atSub(s32 index) const;
};

// Kinetic energy 5 of the article (sora_melee, so_kinetic_energy_stop.cpp): it only slows the article down and is
// pushed by hits.
class soKineticEnergyStop : public soKineticEnergyNormal {
public:
    soKineticEnergyStop();
    virtual void updateEnergy(soModuleAccesser* moduleAccesser);
    virtual ~soKineticEnergyStop();
    void setStopSpeed(float speed);
    float m_stopSpeed; // 0x34
};

#ifdef WN_PIKMIN_FULL_BUILDER
// The full builder (the Pikmin unit itself; the other units only see the opaque storage below).
#include <wn/pikmin/wn_pikmin_pikmin_kinetic_transactor.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <wn/wn_kinetic_transactor.h>
#include <ft/ft_kinetic_energy.h>
#ifdef WN_KINETIC_MEDIATOR_LATE // BYTES: link order, the mediator template follows the accesser and builder templates
#include <wn/wn_kinetic_mediator.h>
#include <so/so_singleton_concrete.h>
#endif

// sora_melee instance the attack builder calls (declared only).
#ifndef WN_PIKMIN_ATTACK_PART_ARRAY_3
#define WN_PIKMIN_ATTACK_PART_ARRAY_3
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 3);
#endif
// More sora_melee instances the builders call (declared only).
FT_DOL_ARRAY_VECTOR(soControllerImpl, 1);
FT_DOL_ARRAY_VECTOR(soControllerClatter, 1);
FT_DOL_ARRAY_VECTOR(soAreaContactLog, 4);
// The status process vector's sora_melee constructor takes an unused zero word.
WN_STATUS_PROC_VECTOR_ARG_CTOR(52);

// The controller of the Pikmin reads its owner's controller through the link (one controller and one clatter slot).
// HYPOTHESIS: same builder as Snake's C4 charge.
template <>
class soControllerModuleBuilder<wnControllerModuleBuildConfig<soControllerModuleLinkRef, 1, 1> > :
    public soArraySelectHolder<1, soArrayVector<soControllerImpl, 1>, soArrayNull<soControllerImpl> > {
    soArraySelectHolder<1, soArrayVector<soControllerClatter, 1>, soSingletonHolder<soArrayNull<soControllerClatter> > > m_clatters;
    soControllerModuleLinkRef m_controllerModule;
public:
    soControllerModuleBuilder(soModuleAccesser* acc, s16 manageId) :
        soArraySelectHolder<1, soArrayVector<soControllerImpl, 1>, soArrayNull<soControllerImpl> >(1, 0), m_clatters(1, 0),
        m_controllerModule(acc, manageId, this->get(), &clatters()) { }
    soArray<soControllerClatter>& clatters() { return m_clatters.m_array; }
    soControllerModuleLinkRef* getModule() { return &m_controllerModule; }
};

// The effect module of the article: like the fighters' builder (own time array), with 5 where the other articles pass -1.
// HYPOTHESIS: layout follows the fighter builder; the 5 is the module's unknown constructor argument.
template <typename T>
class soEffectModuleBuilder<wnEffectModuleBuildConfig<1, 1, 0, 1, 5, T> > :
    public soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> > {
    u8 unk38[4]; // the disabled time selection
    typedef soArrayNull<efScreenHandle> ScreenNullHolder;
    soArraySelectHolder<1, soArrayVector<efScreenHandle, 1>, ScreenNullHolder> m_screens;
    soArrayVector<u32, 1> m_u32s;
    T m_effectModule;
public:
    soEffectModuleBuilder(soModuleAccesser* acc, void* nodeData, void* emitData, void* commonData, void* screenData,
                          soEventObserverRegistrationDesc* regDesc) :
        soArraySelectHolder<1, soArrayVector<soEffectContinual, 1>, soArrayNull<soEffectContinual> >(1, 0), 
        m_screens(1, 0), m_u32s(1, 0, 0),
        m_effectModule(acc, this->get(), nodeData, &m_u32s, soSingletonHolder<soArrayNull<soEffectTime> >::getInstance(), emitData, regDesc, commonData, 5, screenData, m_screens.get()) { }
    T* getModule() { return &m_effectModule; }
};

// The six energies of the article: normal, gravity, ground movement, wind, jostle and stop.
// HYPOTHESIS: the init info numbers of ground movement and wind (the others are in the module map).
typedef soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> >,
        soTypeList<soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<1, 1> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyGroundMovement, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<2, 8> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyWindNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<3, 4> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyJostle, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<4, 4> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyStop, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<5, 2> >,
        soTypeListNullType> > > > > > wnPikminPikminKineticEnergyTypeList;
// The Pikmin transactor changes the kinetic, updates the energies and adds the speeds (the RTTI name of the mediator
// spells all three).
typedef soKineticTransactorInfo<wnPikminPikminKineticTransactor, wnPikminPikminKineticTransactor, wnPikminPikminKineticTransactor,
                                soKineticTransactHelper>
    wnPikminPikminKineticTransactorInfo;

// HYPOTHESIS: the status transition holds one group of sixteen terms (the extent of the original's builder).
typedef soTypeList<soIntToType<16>, soTypeListNullType> wnPikminStatusTransitionTypeList;

// The inside event manage module of the article: the wn selection plus one collision catch unit.
typedef soInsideEventManageModuleBuildConfig<18, 33, 4, 2, 4, 4, 5, 5, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 1,
                                             wnInsideEventManageModuleTypes>
    wnPikminInsideEventManageModuleBuildConfig;
template <>
class soInsideEventManageModuleBuilder<wnPikminInsideEventManageModuleBuildConfig, wnInsideEventManageModuleTypes> {
    typedef wnPikminInsideEventManageModuleBuildConfig B;
    typedef wnInsideEventManageModuleTypes T;
    soInsideEventManageModuleBuilder_MEMBER_LIST
public:
    soInsideEventManageModuleBuilder() :
        m_entity(),
        m_module(this),
        m_status(m_module.getManageId(), B::StatusEvtId),
        m_animCmd(m_module.getManageId(), B::AnimCmdEvtId),
        m_damage(m_module.getManageId(), B::DamageEvtId),
        m_link(m_module.getManageId(), B::LinkEvtId),
        m_situation(m_module.getManageId(), B::SituationEvtId),
        m_collisionHit(m_module.getManageId(), B::CollisionHitEvtId),
        m_collisionAttack(m_module.getManageId(), B::CollisionAttackEvtId),
        m_model(m_module.getManageId(), B::ModelEvtId),
        m_article(m_module.getManageId(), B::ArticleEvtId),
        m_capture(m_module.getManageId(), B::CaptureEvtId),
        m_collisionShield(m_module.getManageId(), B::CollisionShieldEvtId),
        m_collisionReflector(m_module.getManageId(), B::CollisionReflectorEvtId),
        m_collisionAbsorber(m_module.getManageId(), B::CollisionAbsorberEvtId),
        m_collisionSearch(m_module.getManageId(), B::CollisionSearchEvtId),
        m_itemManage(m_module.getManageId(), B::ItemManageEvtId),
        m_motion(m_module.getManageId(), B::MotionEvtId),
        m_collisionCatch(m_module.getManageId(), B::CollisionCatchEvtId) { }
    ~soInsideEventManageModuleBuilder() { }
    soEventManageModuleImpl* getModule() { return &m_module; }
};

// Motion of the article: one other-animation slot and the real animation object cache (five units).
template <u32 DataNum, typename T, typename TransitionConfig>
class soMotionModuleBuilder<soMotionModuleBuildConfig<DataNum, T, 0, 1, TransitionConfig,
                                                      soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > > {
    soTransitionModuleBuilder<TransitionConfig> m_transitionBuilder;
    soSingletonHolder<soArrayNull<soPartialAnim> > m_partialAnims;
    soArraySelectHolder<1, soArrayVector<soOtherAnim, 1>, soSingletonHolder<soArrayNull<soOtherAnim> > > m_otherAnims;
    soSingletonHolder<soArrayNull<soTransitionTermPack> > m_termPacks;
    soSingletonHolder<soArrayNull<u32> > m_u32s;
    soArrayContractibleTable<soMotionDataConst> m_motionData;
    soMotionAnimObjCacheModuleBuilder<soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > m_cacheBuilder;
    T m_module;
public:
    soMotionModuleBuilder(soModuleAccesser* acc, void* motionData) :
        m_transitionBuilder(), m_otherAnims(1, 0),
        m_motionData((const soMotionData*)motionData, DataNum), m_cacheBuilder(),
        m_module(acc, &m_motionData, m_transitionBuilder.getModule(),
                 soGetArrayNull<soPartialAnim>(), m_otherAnims.get(),
                 (soArray<soTransitionTermPack>*)&soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance,
                 soGetArrayNull<u32>(),
                 static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), false,
                 (soMotionAnimObjCacheModule*)&m_cacheBuilder.m_module) {
        acc->getModelModule().isNull();
    }
    ~soMotionModuleBuilder() { }
    soMotionModule* getModule() { return &m_module; }
};

// The collision catch of the article keeps a single part (the fighters keep four).
template <typename T>
class wnCollisionCatchModuleBuildConfigOnePart : public soCollisionCatchModuleBuildConfig<T> { };
template <typename T>
class soCollisionCatchModuleBuilder<wnCollisionCatchModuleBuildConfigOnePart<T> > {
    soArrayVector<soCollisionCatchPart, 1> m_parts;
    T m_catchModule;
public:
    soCollisionCatchModuleBuilder(soModuleAccesser* acc, int taskId, u8 category,
                                  soEventObserverRegistrationDesc* regDesc) :
        m_parts(1, soCollisionCatchPart(soCollision::Category_Fighter), 0),
        m_catchModule(acc, taskId, category, &m_parts, regDesc, false, true) { }
    T* getModule() { return &m_catchModule; }
};

#if defined(WN_PIKMIN_ARTICLE_UNIT) || defined(WN_PIKMIN_ANIMCMD_INLINE_DTOR)
template <typename T> class soArrayContractibleNull;
template <typename T> class soSingletonConcrete;
// The holder of the second command table of thread 0. The fighter unit of the module has the copy of its destructor
// and the builder's destructor calls it by name, so it is declared only here.
// HYPOTHESIS: the last template argument; the link map cuts the name after `soSingletonConcrete<42so` and
// soArrayContractibleNull<const acAnimCmdConv*> is the sora_melee class of that length.
template <>
class soSelectInstanceHolder<1, soArrayContractibleTable<const acAnimCmdConv*>,
                             soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> > > {
public:
    soArrayContractibleTable<const acAnimCmdConv*> m_instance;
    soSelectInstanceHolder(const acAnimCmdConv** elements, s32 size) : m_instance(elements, size) { }
#ifdef WN_PIKMIN_ANIMCMD_INLINE_DTOR
    ~soSelectInstanceHolder() __attribute__((never_inline)) { }
#else
    ~soSelectInstanceHolder();
#endif
};
typedef soSelectInstanceHolder<1, soArrayContractibleTable<const acAnimCmdConv*>,
                               soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> > > wnPikminAnimCmdSecondTable;
#else
// The other units of the module only need the extent.
struct wnPikminAnimCmdSecondTable {
    soArrayContractibleTable<const acAnimCmdConv*> m_instance;
    wnPikminAnimCmdSecondTable(const acAnimCmdConv** elements, s32 size) : m_instance(elements, size) { }
};
#endif

// WN_PIKMIN_ANIMCMD_INLINE_DTOR (opt-in, the fighter unit): the article's destructor expands the thread teardowns there.
#ifdef WN_PIKMIN_ANIMCMD_INLINE_DTOR
#define WN_PIKMIN_ANIMCMD_DTOR
#else
#define WN_PIKMIN_ANIMCMD_DTOR __attribute__((never_inline))
#endif
// Thread 0 is soAnimCmdControlUnitBuildConfig<0, 1, 52, 52, 0, 0, 0, 8>, but it keeps two command tables
// (the second behind a holder with one more word). HYPOTHESIS: the shared builder's single table is not this thread.
template <>
class soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<0, 1, 52, 52, 0, 0, 0, 8> > {
    typedef soArrayContractibleTable<const acAnimCmdConv*> TableT;
    typedef soArrayVector<acCmdInterpreterStackData, 8> StackT;
    soAnimCmdFirstMember<TableT> m_table;                                                                 // +0
    wnPikminAnimCmdSecondTable m_table2;                                                                  // +0x10
    u32 unk20;                                                                                            // +0x20
    soArraySelectHolder<1, StackT, soSingletonHolder<soArrayNull<acCmdInterpreterStackData> > > m_stack; // +0x24
    soAnimCmdAddressPackArraySeparate m_pack;                                                             // +0xD0
    soAnimCmdInterpreter m_interpreter;                                                                   // +0xEC
public:
    soAnimCmdControlUnitBuilder(soModuleAccesser* acc, void* data0, void* data1, void* data2) :
        m_table((const acAnimCmdConv**)data0, 0x34), m_table2((const acAnimCmdConv**)data1, 0x34), m_stack(),
        m_pack(&m_table.m_member, &m_table2.m_instance, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),
        m_interpreter(ftGetManageId(acc), &m_stack.m_array, 0, 0, 1.0f, ftAddressOf((u8)0)) {
        soAttributeFlag attr(1);
        soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
    // Out of line in the article unit: the module destructor calls this instantiation by name.
    ~soAnimCmdControlUnitBuilder() WN_PIKMIN_ANIMCMD_DTOR { }
};

// Threads 1 to 3 have no command table (capacity 0). The first word is unused and the data arguments are dropped.
// HYPOTHESIS: same registration as the shared builder's empty-table threads.
#define WN_PIKMIN_ANIMCMD_NOTABLE(Id)                                                                                      \
    template <>                                                                                                            \
    class soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<Id, 2, 0, 0, 0, 1, 0, 8> > {                        \
        typedef soArrayVector<acCmdInterpreterStackData, 8> StackT;                                                       \
        u32 unk0;                                                                                                          \
        soArraySelectHolder<1, StackT, soSingletonHolder<soArrayNull<acCmdInterpreterStackData> > > m_stack;              \
        soAnimCmdAddressPackArraySeparate m_pack;                                                                          \
        soAnimCmdInterpreter m_interpreter;                                                                                \
    public:                                                                                                                \
        soAnimCmdControlUnitBuilder(soModuleAccesser* acc, void*, void*, void*) :                                         \
            m_stack(),                                                                                                     \
            m_pack((soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance,                                         \
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance,                                         \
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),                                        \
            m_interpreter(ftGetManageId(acc), &m_stack.m_array, Id, 1, 1.0f, ftAddressOf((u8)0)) {                        \
            soAttributeFlag attr(2);                                                                                      \
            soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };                                                      \
            acc->getAnimCmdModule().registInterpreter(unit, attr);                                                        \
        }                                                                                                                  \
        ~soAnimCmdControlUnitBuilder() WN_PIKMIN_ANIMCMD_DTOR { }                                                          \
    };
WN_PIKMIN_ANIMCMD_NOTABLE(1)
WN_PIKMIN_ANIMCMD_NOTABLE(2)
WN_PIKMIN_ANIMCMD_NOTABLE(3)
#undef WN_PIKMIN_ANIMCMD_NOTABLE

// The sixth animation command thread of the article is real (16 entries), unlike the shared builder's.
typedef wnAnimCmdModuleSubBuildConfigDefault<1, 52, 52, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0> wnPikminAnimCmdModuleSubBuildConfig;
template <>
class wnAnimCmdModuleSubBuilder<wnPikminAnimCmdModuleSubBuildConfig> {
    typedef wnPikminAnimCmdModuleSubBuildConfig BC;
    soAnimCmdControlUnitBuilder<BC::Unit0Config> m_unit0;
    soAnimCmdControlUnitBuilder<BC::Unit1Config> m_unit1;
    soAnimCmdControlUnitBuilder<BC::Unit2Config> m_unit2;
    soAnimCmdControlUnitBuilder<BC::Unit3Config> m_unit3;
    soAnimCmdControlUnitBuilderUniq<BC::Unit4Config> m_unit4;
    soAnimCmdControlUnitBuilder<soAnimCmdControlUnitBuildConfig<5, 16, 1, 0, 0, 1, 0, 8> > m_unit5;
public:
    // A function of its own in the original object, emitted after the module accesser builder's constructor: the
    // article unit defines it right after the article constructor.
    wnAnimCmdModuleSubBuilder(soModuleAccesser* acc, const soModuleAccesserBuildData& bd);
    ~wnAnimCmdModuleSubBuilder() { }
};

// The article's own damage effector and decide modules (defined in their own units).
class wnPikminPikminDamageEffectorImpl;
class wnPikminPikminGeneralTermDecideModuleImpl;
class wnPikminPikminSwitchDecideModuleImpl;
extern wnPikminPikminDamageEffectorImpl g_wnPikminPikminDamageEffectorImpl;
extern wnPikminPikminGeneralTermDecideModuleImpl lbl_113_bss_1DC;
extern wnPikminPikminSwitchDecideModuleImpl g_wnPikminPikminSwitchDecideModuleImpl;
// HYPOTHESIS: the map names the effector class itself as the damage configuration's last argument; how the original
// builder reached the instance is unknown. The effector class is complete only in its own unit, hence the cast.
struct wnPikminPikminDamageEffectorInstance {
    static soDamageEffector* getInstance() { return reinterpret_cast<soDamageEffector*>(&g_wnPikminPikminDamageEffectorImpl); }
};

struct wnPikminPikminModuleAccesserBuildConfig : wnCommonBuildConfig {
    static void* getGeneralTermDecideModule() { return &lbl_113_bss_1DC; }
    static void* getSwitchDecideModule() { return &g_wnPikminPikminSwitchDecideModuleImpl; }
    typedef soKineticModuleBuildConfig<soKineticModuleGenericImpl,
                                       soKineticMediatorImpl<wnPikminPikminKineticEnergyTypeList, wnPikminPikminKineticTransactorInfo> >
        KineticModuleBuildConfig;
    typedef wnPikminInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<59, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> >
        MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 3, 2, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfig<soCollision::Category_Fighter, 2, 1, soCollisionHitModuleImpl, 0x3ff, true>
        CollisionHitModuleBuildConfig;
    typedef wnCollisionCatchModuleBuildConfigOnePart<soCollisionCatchModuleImpl> CollisionCatchModuleBuildConfig;
    typedef soCatchModuleBuildConfig<1, soCatchModuleImpl> CatchModuleBuildConfig;
    typedef soCollisionSearchModuleBuilder<soCollisionSearchModuleBuildConfig<soCollisionSearchModuleImpl> > CollisionSearchModuleBuilder;
    typedef wnDamageModuleBuildConfig<soDamageModuleImpl, 1, soSingletonHolder<soDamageTransactorNull>,
                                      wnPikminPikminDamageEffectorInstance>
        DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnControllerModuleBuildConfig<soControllerModuleLinkRef, 1, 1> ControllerModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<52, soGeneralWorkBuildConfig<5, 2, 1>, 52, soTransitionModuleBuildConfig<wnPikminStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<21, 14, 1> GeneralWorkBuildConfig;
    typedef wnEffectModuleBuildConfig<1, 1, 0, 1, 5, soEffectModuleImpl> EffectModuleBuildConfig;
    typedef soAreaModuleBuildConfigWeapon<1, 4> AreaModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<5, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef soJostleModuleBuildConfig<0, 0, soJostleModuleImpl> JostleModuleBuildConfig;
    typedef soReflectModuleBuildConfig<1, soReflectModuleImpl> ReflectModuleBuildConfig;
    typedef wnPikminAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
};
#else
struct wnPikminPikminModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnPikminPikminModuleAccesserBuildConfig> : public Weapon {
    // The module storage of the generic article builder (the builder is reconstructed with the constructors).
    u8 unkCC[0x3118 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
    virtual void deactivateDescendantForce();
};
static_assert(sizeof(wnWeaponBuilder<wnPikminPikminModuleAccesserBuildConfig>) == 0x3118, "Pikmin builder extent");
#endif

class wnPikminPikmin : public wnWeaponBuilder<wnPikminPikminModuleAccesserBuildConfig>,
                       public soDamageEventObserver,
                       public soCollisionSearchEventObserver,
                       public soSituationEventObserver {
public:
    // The unit's constant pool opens with these three, unread: the hit stop call in notifyEventOnDamage uses its own
    // copies of the values. HYPOTHESIS: the names (the arguments of soStopModuleImpl::calcHitStopFrame they feed).
    static const float s_hitStopRate;
    static const float s_hitStopBase;
    static const float s_hitStopMax;

    const wnPikminPikminData* m_data;     // 0x313C
    const void* m_waitAnimTable;          // 0x3140
    const wnPikminPikminParam* m_param;   // 0x3144
#ifdef WN_PIKMIN_FULL_BUILDER
    wnPikminPikminParamAccesser m_paramAccesser; // 0x3148
#else
    u8 unk3148[0x168];                    // the parameter accesser
#endif
    // The animation command lists of the colour in use, one table and one address pack for each animation command group.
    soArrayContractibleTable<const acAnimCmdConv*> m_animCmdTable0; // 0x32B0
    soAnimCmdAddressPackArraySeparate m_animCmdPack0;               // 0x32C0
    soArrayContractibleTable<const acAnimCmdConv*> m_animCmdTable1; // 0x32DC
    soAnimCmdAddressPackArraySeparate m_animCmdPack1;               // 0x32EC
    soArrayContractibleTable<const acAnimCmdConv*> m_animCmdTable2; // 0x3308
    soAnimCmdAddressPackArraySeparate m_animCmdPack2;               // 0x3318
    soArrayContractibleTable<const soCollisionHitStatus> m_hitStatusTable; // 0x3334

#ifdef WN_PIKMIN_FULL_BUILDER
    wnPikminPikmin(s32 articleId, const wnArticleBuildInfo& info, const wnPikminPikminData* data);
    virtual ~wnPikminPikmin() { }
#endif
    void activate(float lr, int variation, Vec3f* pos, int founderTaskId, int resourceId, int team, int initStatus,
                  float pullOutMotionRate, bool pullOut, int ownerTeam, float attackPowerMulScale);
    virtual void onDeactivate();
    virtual void processUpdate();
    virtual void processHit();
    virtual void processFixPosition();
    virtual void updatePosture(bool unk1);
    virtual void renderDebug();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventLink(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4);
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void changeStatus(int statusKind);
    virtual void linkOwner(int, int);
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionSearchCheck();
    virtual void notifyEventOnDamage(soDamage* damage, bool unk1, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);

    void setOwnerPos(Vec2f* pos);
    void setTargetPos(Vec2f* pos);
    void setOwnerConditionCurrent(int condition);
    void setOwnerConditionFollow(int condition);
    void setOwnerLrCurrent(float lr);
    void setOwnerLrFollow(float lr);
    bool isLiberty();
    bool isEnableHold();
    float getParamFloat(int index);
    const void* getWaitAnimTable();
    void syncLr(float lr);
    void syncPos(Vec2f* pos);
    bool attachGround();
    int getVariation();
    bool isEnableSort();
    bool isNeedSortRepond();
    Vec2f getTargetDiffVec();
    void onStatusFlag(u32 flag);
    void setStatusFloat(float value, u32 index);
    void onInstanceFlag(u32 flag);
    bool isAutonomy();
    bool isEnableDrownTrigger(int status);
    bool isEnableReflect();
    void updateHitStatus();
    void updateAttackInfoStatus();
    void detachConstraint(bool unk1);
    void setPowerMulStatus(float power);
    bool isHitStopStatus();
    bool isConstraintTarget(u32 taskId);
    void resetTeamOwnerId();
    void setTeam(int team, int teamOwnerId);
    bool isAcceptDamage(soDamage* damage);
    bool reflectRequest(Vec2f* speedMul, Vec2f* accelMul);
    void attachChain(int unk1, int unk2, int logGroup);
    void detachChain(int status);
    void unRefLogGroup();
    int getCatchKind();
    void setJostlePriority(int priority);
    void setVisible(u8 visible);
    void setOwnerInfo(wnPikminPikminOwnerInfo* owner, wnPikminPikminOwnerInfo* follow);
    void updateBloomState();
    void updateAutonomy();
};
