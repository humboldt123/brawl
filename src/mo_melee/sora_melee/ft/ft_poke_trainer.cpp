#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
// TODO: clean up - MATCH-ONLY (compiler workaround): unused names dodging the MWCC internal compiler error (CTemplateTools.c)
// in this unit and the wrapper units that include it; change the count if the ICE returns.
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_0
#endif
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_1
#endif
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_2
#endif
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_3
#endif
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_4
#endif
#ifdef FT_POKETRAINER_MAIN_ICE_DODGE_5
#endif
// The trainer's long animation-command override puts an extra Fighter virtual before getOwner.
#define FT_FIGHTER_ANIMCMD_LONG
#define FT_POKETRAINER_DISGUISE_PUSH_RANGE
#define FT_POKETRAINER_ARTICLE_POOLS
#define FT_ANIMCMD_ARRAY_NULL_INLINE_CTOR
#define WN_WEAPON_ANIMCMD_LONG
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define SO_EVENT_PRESENTER_STORE_NULL_LIST
#define FT_PRESENTER_RELOAD_MANAGE_ID
#define FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
#define FT_NULL_TAIL_MODULES
#define FT_SOUND_GENERATOR_DTOR_INLINE
#define FT_GIMMICK_POOL_INLINE_DTOR
#define FT_VIRTUAL_NODE_POOL_INLINE_DTOR
#define FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#define FT_TEAM_INLINE_DTOR
#define FT_MODULE_BUILDER
#define FT_POKETRAINER_NULL_SHAKE
#define FT_POKETRAINER_AREA_CONFIG
#define FT_POKETRAINER_MOTION
#define FT_POKETRAINER_HIT_CATEGORY
#define FT_POKETRAINER_ARRAY_NULL_INLINE
#define FT_POKETRAINER_MOTION_DTOR
#define FT_POKETRAINER_ATTACK_SEVEN
#define SO_OTHER_ANIM_CTOR
#define FT_POKETRAINER_KINETIC_ENERGY_DTOR_INLINE
#define FT_KINETIC_IMPL_DTOR_INLINE
#define SO_EVENT_OBSERVER_DTOR_INLINE
#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_EVENT_UNIT_NULL_OUTLINE_DTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_EFFECT_TIME_CTOR
#define WN_FOX_LAND_MASTER_EFSCREEN
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_UNIT_CTOR_OUTLINE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_DTOR
// The Final Smash attack array stores soCollisionGroup 4-aligned (header 0xC, elements at +0x408).
#define SO_COLLISION_GROUP_ALIGNED
#define WN_WEAPON_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_EXTEND_PARAM_EX_SETUP_OUT_OF_LINE
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define FT_EXTEND_PARAM_EX_DTOR_OUT_OF_LINE
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_event_unit_instance.h>
#include <ft/poke/ft_poke_trainer.h>
// The original keeps the disguise list setup out of line.
template void soAnimCmdControlUnitBuilderDisguise<soAnimCmdControlUnitBuildConfigDisguise<0, 1, 299, 299, 0, 1, 0, 8> >::setupDisguiseList(int, soAnimCmdDisguiseListEntry*);
#pragma force_active on
template void soAnimCmdControlUnitBuilderDisguise<soAnimCmdControlUnitBuildConfigDisguise<0, 1, 299, 299, 0, 1, 0, 8> >::pushRange(int, const acAnimCmdConv* const*, s32);
#pragma force_active off
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>
#include <so/motion/so_motion_change_param.h>
#include <mt/mt_prng.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_external_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <types.h>
#include <so/templates/so_array_value_wnPokeTrainerMBall_BallInfo.h>
#ifdef FT_POKETRAINER_KINETIC_ENERGY_DTOR_INLINE // BYTES: the kinetic pool destructors of the 384EEC text range inline it
inline soKineticEnergy::~soKineticEnergy() { }
inline ftKineticEnergyController::~ftKineticEnergyController() { }
#endif

#define FT_NOINLINE_SKIP_SHARED_DEFS
#define FT_BC ftPokeTrainerBuildConfig

#define WN_VEC_FLL(T, C)                                                                                               \
    inline __attribute__((always_inline)) soArrayVector<T, C>::soArrayVector(s32 size, s32)                           \
        : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {                                              \
        soArrayVectorCalculator::postInitialize(*this, size, C);                                                      \
    }
#define WN_VEC_FL_EMPTY(T, C)                                                                                          \
    inline __attribute__((always_inline)) soArrayVector<T, C>::soArrayVector(s32)                                     \
        : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
#define WN_VEC_FILL(T, C)                                                                                              \
    inline __attribute__((always_inline)) soArrayVector<T, C>::soArrayVector(s32 size, const T& element, s32)         \
        : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {                                                 \
        size = soArrayVectorCalculator::resize(*this, size, this->isEmpty(), this->isFull(), this->capacity(),       \
                                                this->getTopIndex(), this->getLastIndex());                           \
        for (s32 i = 0; i < size; i++) {                                                                              \
            this->push(element);                                                                                      \
        }                                                                                                             \
    }
WN_VEC_FL_EMPTY(acCmdInterpreterStackData, 8)
WN_VEC_FL_EMPTY(acCmdInterpreterStackData, 10)
WN_VEC_FL_EMPTY(ftAnimCmdConvPtr, 299)

inline __attribute__((always_inline))
soArrayContractibleTable<acAnimCmdConvPtr>::soArrayContractibleTable(acAnimCmdConvPtr* elements, s32 size)
    : m_elements(elements), m_size(size) {
    if (!elements) {
        m_size = 0;
    }
}
WN_VEC_FLL(soOtherAnim, 1)
WN_VEC_FLL(soLinkConnection, 7)
WN_VEC_FLL(soCameraSubject, 1)
WN_VEC_FLL(soEffectContinual, 1)
WN_VEC_FLL(soEffectTime, 1)
WN_VEC_FLL(efScreenHandle, 1)
WN_VEC_FILL(u32, 1)
WN_VEC_FILL(s32, 1)
typedef soInstanceUnitFullProperty<soTransitionTerm> ftPokeTrainerTransitionTermUnit;
typedef soInstanceUnitFullProperty<soKineticEnergy*> ftPokeTrainerKineticEnergyUnit;
WN_VEC_FL_EMPTY(ftPokeTrainerTransitionTermUnit, 2)
WN_VEC_FL_EMPTY(ftPokeTrainerTransitionTermUnit, 8)
WN_VEC_FL_EMPTY(ftPokeTrainerKineticEnergyUnit, 12)

inline __attribute__((always_inline))
soInstanceManagerFullPropertyVector<soKineticEnergy*, 12>::soInstanceManagerFullPropertyVector(bool p1)
    : m_arrayVector(0), m_unk1(p1) { }

inline __attribute__((always_inline))
soArrayContractibleTable<const soStatusData>::soArrayContractibleTable(const soStatusData* elements, s32 size)
    : m_elements(elements), m_size(size) {
    if (!elements) {
        m_size = 0;
    }
}
typedef soInstanceUnitFullProperty<soAnimCmdControlUnit> ftPokeTrainerAnimCmdControlUnit;
WN_VEC_FL_EMPTY(ftPokeTrainerAnimCmdControlUnit, 11)
WN_VEC_FL_EMPTY(soArticle*, 2)
WN_VEC_FL_EMPTY(soAreaInstance, 1)
inline __attribute__((always_inline))
soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11>::soInstanceManagerFullPropertyVector(bool p1)
    : m_arrayVector(0), m_unk1(p1) { }
inline __attribute__((always_inline)) soArrayNull<soAreaWind>::soArrayNull() { }
WN_VEC_FL_EMPTY(soTransitionTermPack, 1)
WN_VEC_FL_EMPTY(ftMotionAnimObjCacheUnitChrRes, 5)
inline __attribute__((always_inline))
soArrayContractibleTable<soMotionDataConst>::soArrayContractibleTable(soMotionDataConst* elements, s32 size)
    : m_elements(elements), m_size(size) {
    if (!elements) {
        m_size = 0;
    }
}
template <>
WN_VEC_FLL(soArticleEventObserver, 2)
template <>
inline soArrayVector<soEffectContinual, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soEffectTime, 1>::~soArrayVector() { }
template <>
inline soArrayVector<efScreenHandle, 1>::~soArrayVector() { }
template <>
inline soArrayVector<u32, 1>::~soArrayVector() { }
template <>
inline soArrayVector<s32, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soCameraSubject, 1>::~soArrayVector() { }
template <>
inline soArrayVector<ftPokeTrainerTransitionTermUnit, 8>::~soArrayVector() { }
template <>
inline soArrayVector<ftPokeTrainerTransitionTermUnit, 2>::~soArrayVector() { }
template <>
inline soArrayVector<ftPokeTrainerKineticEnergyUnit, 12>::~soArrayVector() { }
template <>
inline soArrayVector<ftPokeTrainerAnimCmdControlUnit, 11>::~soArrayVector() { }
template <>
inline soArrayVector<soStatusUniqProcess*, 299>::~soArrayVector() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
inline soStatusModuleImpl::~soStatusModuleImpl() { }
template <>
inline soArrayContractibleTable<const soStatusData>::~soArrayContractibleTable() { }
template <>
inline soArrayContractibleTable<const soMotionData>::~soArrayContractibleTable() { }
WN_VEC_FL_EMPTY(soStatusUniqProcess*, 299)
inline soTransitionInfo::~soTransitionInfo() { }
template <>
inline soArrayVector<ftMotionAnimObjCacheUnitChrRes, 5>::~soArrayVector() { }
template <>
inline soArrayVector<soTransitionTermPack, 1>::~soArrayVector() { }
template soInsideEventManageModuleBuilder<FT_BC::InsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes>::soInsideEventManageModuleBuilder();
template soCameraModuleBuilder<FT_BC::CameraModuleBuildConfig>::soCameraModuleBuilder(soModuleAccesser*, soSet<soCameraRange>*, soSet<soCameraClipSphere>*, soEventObserverRegistrationDesc*);
template soResourceModuleBuilder<FT_BC::ResourceModuleBuildConfig>::soResourceModuleBuilder(u32, u32, u8, soModuleAccesser*);
template soPostureModuleBuilder<FT_BC::PostureModuleBuildConfig>::soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soGroundModuleBuilder<FT_BC::GroundModuleBuildConfig>::soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*);
template soSoundModuleBuilder<FT_BC::SoundModuleBuildConfig>::soSoundModuleBuilder(soModuleAccesser*, soSoundIdExchanger*, soEventObserverRegistrationDesc*);
template soLinkModuleBuilder<FT_BC::LinkModuleBuildConfig>::soLinkModuleBuilder(soModuleAccesser*);
template soTeamModuleBuilder<FT_BC::TeamModuleBuildConfig>::soTeamModuleBuilder(s32, soModuleAccesser*);
template soAnimCmdModuleBuilder<FT_BC::AnimCmdModuleBuildConfig>::soAnimCmdModuleBuilder(s16);
template soEffectModuleBuilder<FT_BC::EffectModuleBuildConfig>::soEffectModuleBuilder(soModuleAccesser*, void*, void*, void*, void*, soEventObserverRegistrationDesc*);


template <u32 T1, u32 NumFloats, u32 T3, u32 NumInts>
void ftExtendParamAccesserEx<T1, NumFloats, T3, NumInts>::setup(const u8*) { }

template <u32 T1, u32 NumFloats, u32 T3, u32 NumInts>
ftExtendParamAccesserEx<T1, NumFloats, T3, NumInts>::~ftExtendParamAccesserEx() { }

#pragma force_active on
template void ftExtendParamAccesserEx<3999, 9, 23999, 4>::setup(const u8*);
template ftExtendParamAccesserEx<3999, 9, 23999, 4>::~ftExtendParamAccesserEx();
#pragma force_active off

// The third argument is passed as the raw int. The declared bool would normalize it.
extern "C" void toChange__9ftManagerFiibb(ftManager*, int, int, int, int);

// The trainer's status processes; each is defined in its own *_status_uniq_process_*.cpp.
extern soStatusUniqProcess g_ftPokeTrainerStatusUniqProcessMove;
extern soStatusUniqProcess g_ftPokeTrainerStatusUniqProcessRun;
extern soStatusUniqProcess g_ftPokeTrainerStatusUniqProcessTurn;
extern soStatusUniqProcess g_ftStatusUniqProcessWin;

ftPokeTrainer::ftPokeTrainer(s32 entryId, Heaps::HeapType instHeap, Heaps::HeapType nwModelInstHeap, Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPokeTrainerBuildConfig>(entryId, Fighter_PokeTrainer, instHeap, static_cast<Heaps::HeapType>(g_ftManager->getPokeTrainerInstanceHeap(entryId)), nwMotionInstHeap),
    m_statusTable(NULL, 0),
    m_commonData(g_ftCommonDataAccesser.getData(Fighter_PokeTrainer)),
    m_entryEventPresenter(g_ftManager->getEntryEventManageId(entryId)),
    m_wandering(g_ftManager->getPlayerNo(entryId)) {
    // The processes of the trainer's own statuses, which start at status 0x112.
    soStatusUniqProcess* processes[0x18] = { };
    processes[0x11E - 0x112] = &g_ftPokeTrainerStatusUniqProcessMove;
    processes[0x11F - 0x112] = &g_ftPokeTrainerStatusUniqProcessRun;
    processes[0x121 - 0x112] = &g_ftPokeTrainerStatusUniqProcessTurn;
    processes[0x128 - 0x112] = &g_ftStatusUniqProcessWin;
    processes[0x129 - 0x112] = &g_ftStatusUniqProcessWin;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 0x18);
}

// HYPOTHESIS: only the module slots called here are known.
class soDebugModuleTrainerView {
public:
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1c();
    virtual void unk20(int);
};

struct soTwoWords {
    int unk0;
    int unk4;
};

// The jostle module keeps its vtable pointer behind two words.
class soJostleModuleTrainerView : public soTwoWords {
public:
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1c();
    virtual void unk20(int);
};

extern "C" {
extern u8 lbl_27_data_93910;
extern char lbl_27_data_9391C[];
}

// HYPOTHESIS: the trainer's part of ftData::extendParam (offsets in the common data record of the Pokemon Trainer). The sound
// table holds three voice lines per Pokemon (picked by how much damage the player took), the tiers are damage thresholds, the two
// index tables pick the reaction motion for the special moves.
struct ftPokeTrainerVoiceEntry {
    int* ids;
    int unk4;
};

struct ftPokeTrainerVoiceTable {
    ftPokeTrainerVoiceEntry* entries;
};

struct ftPokeTrainerDamageTiers {
    float high;
    float low;
};

struct ftPokeTrainerMotionRow {
    int motions[3];
};

struct ftPokeTrainerExtendView {
    u8 unk0[0x84];
    ftPokeTrainerVoiceTable* voice; // 0x84
    ftPokeTrainerDamageTiers* tiers; // 0x88
    u8 unk8C[8];
    ftPokeTrainerMotionRow* specialMotions; // 0x94: one row per Pokemon
    ftPokeTrainerMotionRow* specialMotionsSide; // 0x98: one row per stick side
};

// Work slots of the trainer fighter (the names are HYPOTHESES from how the slots are used): LA-Int 0x4A holds the handle of the
// effect that is live while the trainer follows the fight, LA-Int 0x42 counts down after a reaction, LA-Float 0x13..0x15 hold
// the position and facing that the next Pokemon appears with.
enum {
    Work_Int_ChangePose = 0x10000040,
    Work_Int_ReactionCooldown = 0x10000042,
    Work_Int_TrainerEffect = 0x1000004A,
    Work_Flag_NoVoice = 0x12000033,
    Work_Flag_ChangeRequested = 0x1200003D,
    Work_Flag_PartnerDown = 0x1200003E,
    Work_Flag_NoPartnerLeft = 0x12000043,
};

void ftPokeTrainer::onActivate() {
    ftOwner& owner = *getOwner();
    soModuleAccesser* const& acc = static_cast<soModuleAccesser*>(m_moduleAccesser);
    reinterpret_cast<soDebugModuleTrainerView*>(acc->m_enumerationStart->m_debugModule)->unk20(1);
    acc->getVisibilityModule().activate();
    acc->getVisibilityModule().setStatusDefault(0, -1, true);
    acc->getWorkManageModule().setFloat(acc->getPostureModule().getLr(), 0x11000015);
    acc->getWorkManageModule().offFlag(Work_Flag_NoPartnerLeft);
    acc->getCameraModule().setPri(1, -1);
    reinterpret_cast<soJostleModuleTrainerView*>(acc->m_enumerationStart->m_jostleModule)->unk20(3);
    acc->getWorkManageModule().setInt(-1, 0x10000040);
    acc->getGroundModule().setTestDynamicCollision(false, 0);
    acc->getGroundModule().setEventToGround(false, 0);
    acc->getWorkManageModule().setFlag(owner.isNoVoice(), Work_Flag_NoVoice);
    acc->getShadowModule().setGroundPokemon(1);
}

void ftPokeTrainer::onDeactivate() {
    soModuleAccesser* acc = m_moduleAccesser;
    int effectHandle = acc->getWorkManageModule().getInt(Work_Int_TrainerEffect);
    if (effectHandle != 0) {
        acc->getEffectModule().remove(effectHandle);
        acc->getWorkManageModule().setInt(0, Work_Int_TrainerEffect);
    }
}

void ftPokeTrainer::attachInstance() {
    ftData* data = g_ftCommonDataAccesser.getData(getKindDirect());
    int layer = g_Stage->getPokeTrainerDrawLayer();
    bool spycloak = getOwner()->getSpycloak();
    m_moduleAccesser->getShadowModule().setYOffset(8.0f);
    void* extra = (spycloak == 1) ? NULL : *reinterpret_cast<void**>(reinterpret_cast<u8*>(data) + 0x48);
    const char* name = (spycloak == 1) ? lbl_27_data_9391C : NULL;
    m_moduleAccesser->getModelModule().constructInstance(
        (spycloak == 1) ? static_cast<gfSceneRoot::LayerType>(5) : static_cast<gfSceneRoot::LayerType>(layer), 0x735B, true, 1, NULL,
        name, NULL, 0xFFFF, extra, lbl_27_data_93910, 0);
}

void ftPokeTrainer::detachInstance() {
    Fighter::detachInstance();
}

// Same slots as soVisibilityModule. Whole is a full register here: the caller does not mask it.
class ftPokeTrainerVisibilityView {
public:
    virtual void activate();
    virtual void setData(void*);
    virtual void set(u32, int);
    virtual void setStatusDefault(u32, int, bool);
    virtual void setDefaultAll();
    virtual void update();
    virtual void hideAll();
    virtual void setWhole(int);
    virtual unsigned int getWhole();
};

void ftPokeTrainer::setVisibility(int visibility) {
    soModuleAccesser* acc = m_moduleAccesser;
    unsigned int whole = reinterpret_cast<ftPokeTrainerVisibilityView&>(acc->getVisibilityModule()).getWhole();
    if (whole != visibility) {
        reinterpret_cast<ftPokeTrainerVisibilityView&>(acc->getVisibilityModule()).setWhole(visibility);
        struct {
            Vec3f rotRange;
            Vec3f posRange;
            Vec3f rot;
            Vec3f pos;
        } zero;
        zero.rotRange.m_x = 0.0f;
        zero.rotRange.m_y = 0.0f;
        zero.rotRange.m_z = 0.0f;
        zero.posRange.m_x = 0.0f;
        zero.posRange.m_y = 0.0f;
        zero.posRange.m_z = 0.0f;
        zero.rot.m_x = 0.0f;
        zero.rot.m_y = 0.0f;
        zero.rot.m_z = 0.0f;
        zero.pos.m_x = 0.0f;
        zero.pos.m_y = 0.0f;
        zero.pos.m_z = 0.0f;
        acc->getEffectModule().req(static_cast<EfID>(0x104004E), 0, &zero.pos, &zero.rot, 1.0f, &zero.posRange, &zero.rotRange, false, 0);
    }
}

// Starts the trainer for a battle or after a Pokemon change. startKind 0/3: stand ready; 1/2: step in next to the Pokemon;
// 4: cheer for the Pokemon that was just picked (voice line by Pokemon kind); 5: final appearance.
void ftPokeTrainer::trainerStart(float lr, Vec3f* pos, Vec3f* wanderPos, int startKind, bool unk5) {
    soModuleAccesser* acc = m_moduleAccesser;
    ftOwner* owner = getOwner();
    acc->getPostureModule().init(pos, 0.0f);
    acc->getPostureModule().setOwnerScale(owner->getVisibilityScale());
    acc->getGenerateArticleManageModule().deactivate(true);
    acc->getWorkManageModule().setFloat(lr, 0x11000015);
    acc->getWorkManageModule().setFloat(0.0f, 0x11000018);
    acc->getWorkManageModule().setFloat(0.0f, 0x11000016);
    acc->getWorkManageModule().setFloat(0.0f, 0x11000017);
    acc->getWorkManageModule().setInt(startKind, Work_Int_ChangePose);
    acc->getWorkManageModule().offFlag(Work_Flag_PartnerDown);
    acc->getWorkManageModule().onFlag(0x12000001);
    acc->getWorkManageModule().setInt(0, Work_Int_ReactionCooldown);
    acc->getWorkManageModule().setInt(0, 0x10000044);
    acc->getWorkManageModule().onFlag(Work_Flag_ChangeRequested);
    m_wandering.start(this, pos, wanderPos, acc);
    switch (startKind) {
    case 0:
    case 3:
        acc->getStatusModule().changeStatusForce(0x117, acc);
        break;
    case 1:
    case 2:
        if (unk5 == true) {
            if (acc->getSituationModule().getKind() == Situation_Outfield) {
                acc->getStatusModule().changeStatusForce(0x11D, acc);
            } else {
                if (acc->getSituationModule().getKind() == Situation_Ground) {
                    acc->getStatusModule().changeStatusForce(0x119, acc);
                } else {
                    acc->getStatusModule().changeStatusForce(0x11A, acc);
                }
                struct {
                    Vec3f rotRange;
                    Vec3f posRange;
                    Vec3f rot;
                    Vec3f pos;
                } zero;
                zero.rotRange.m_x = 0.0f;
                zero.rotRange.m_y = 0.0f;
                zero.rotRange.m_z = 0.0f;
                zero.posRange.m_x = 0.0f;
                zero.posRange.m_y = 0.0f;
                zero.posRange.m_z = 0.0f;
                zero.rot.m_x = 0.0f;
                zero.rot.m_y = 0.0f;
                zero.rot.m_z = 0.0f;
                zero.pos.m_x = 0.0f;
                zero.pos.m_y = 0.0f;
                zero.pos.m_z = 0.0f;
                acc->getEffectModule().req(static_cast<EfID>(0x1030039), 0x12E, &zero.pos, &zero.rot, 1.0f, &zero.posRange, &zero.rotRange, false, 0);
            }
        } else if (startKind == 2) {
            if (acc->getSituationModule().getKind() == Situation_Ground) {
                acc->getStatusModule().changeStatusForce(0x119, acc);
            } else {
                acc->getStatusModule().changeStatusForce(0x11A, acc);
            }
        } else {
            acc->getStatusModule().changeStatusForce(0x117, acc);
        }
        break;
    case 4: {
        acc->getWorkManageModule().setInt(soExternalValueAccesser::getWorkInt(getPartner(), 0x20000000), 0x10000047);
        switch (getPartner()->getFtKind()) {
        case 0x1D:
            acc->getWorkManageModule().setInt(0, 0x10000048);
            acc->getSoundModule().playSE(static_cast<SndID>(0x869), false, false, 0);
            break;
        case 0x1E:
            acc->getWorkManageModule().setInt(1, 0x10000048);
            acc->getSoundModule().playSE(static_cast<SndID>(0x86D), false, false, 0);
            break;
        case 0x1F:
            acc->getWorkManageModule().setInt(2, 0x10000048);
            acc->getSoundModule().playSE(static_cast<SndID>(0x871), false, false, 0);
            break;
        }
        acc->getStatusModule().changeStatusForce(0x128, acc);
        break;
    }
    case 5:
        acc->getStatusModule().changeStatusForce(0x129, acc);
        break;
    }
}

// Brings the trainer back after the Pokemon changed (or was knocked out).
void ftPokeTrainer::trainerRestart(float lr, float* pos, bool unk3, bool unk4) {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->getWorkManageModule().setFloat(lr, 0x11000015);
    acc->getWorkManageModule().setFloat(pos[0], 0x11000013);
    acc->getWorkManageModule().setFloat(pos[1], 0x11000014);
    acc->getWorkManageModule().setInt(7, Work_Int_ChangePose);
    acc->getGenerateArticleManageModule().deactivate(true);
    if (unk3 == true) {
        if (unk4 == true) {
            soPostureModule& posture = acc->getPostureModule();
            Vec3f upper = m_wandering.getTargetUpperPos(acc);
            posture.setPos(&upper);
        }
        acc->getStatusModule().changeStatusForce(0x117, acc);
    } else {
        if (acc->getWorkManageModule().isFlag(Work_Flag_NoPartnerLeft) == 1) {
            setChange(0);
        }
        if (acc->getSituationModule().getKind() != Situation_Outfield) {
            acc->getStatusModule().changeStatusRequest(0x125, acc);
        } else {
            acc->getStatusModule().changeStatusRequest(0x126, acc);
        }
    }
    acc->getWorkManageModule().offFlag(Work_Flag_NoPartnerLeft);
}

void ftPokeTrainer::disappear(bool effect) {
    if (effect == true) {
        struct {
            Vec3f rotRange;
            Vec3f posRange;
            Vec3f rot;
            Vec3f pos;
        } zero;
        zero.rotRange.m_x = 0.0f;
        zero.rotRange.m_y = 0.0f;
        zero.rotRange.m_z = 0.0f;
        zero.posRange.m_x = 0.0f;
        zero.posRange.m_y = 0.0f;
        zero.posRange.m_z = 0.0f;
        zero.rot.m_x = 0.0f;
        zero.rot.m_y = 0.0f;
        zero.rot.m_z = 0.0f;
        zero.pos.m_x = 0.0f;
        zero.pos.m_y = 0.0f;
        zero.pos.m_z = 0.0f;
        m_moduleAccesser->getEffectModule().req(static_cast<EfID>(0x1030039), 0x12E, &zero.pos, &zero.rot, 1.0f, &zero.posRange, &zero.rotRange, false, 0);
    }
    m_moduleAccesser->getStatusModule().changeStatusRequest(0x10B, m_moduleAccesser);
}

Fighter* ftPokeTrainer::getPartner() {
    return g_ftManager->getFighter(m_entryId, -1);
}

bool ftPokeTrainer::isInclude(float* rect, Vec3f* out) {
    soModuleAccesser* acc = m_moduleAccesser;
    soGenerateArticleManageModule& articleModule = acc->getGenerateArticleManageModule();
    soArticle* article = articleModule.getArticle(0);
    if (article != NULL) {
        int taskId = article->getTaskId();
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, taskId);
        if (task != NULL) {
            StageObject& object = dynamic_cast<StageObject&>(*task);
            return soExternalValueAccesser::isIncludeRect(&object, rect, out, 4.0f, 10.0f);
        }
    }
    return false;
}

void ftPokeTrainer::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == 1) {
        acc->getWorkManageModule().countDownInt(Work_Int_ReactionCooldown, 0);
        acc->getWorkManageModule().countDownInt(0x10000045, 0);
        acc->getWorkManageModule().countDownInt(0x10000046, 0);
        m_entryEventPresenter.notifyEventPokemonTrainerUpdate();
        soModuleAccesser* acc2 = m_moduleAccesser;
        int effectHandle = acc2->getWorkManageModule().getInt(Work_Int_TrainerEffect);
        if (effectHandle != 0) {
            Vec3f pos = acc2->getPostureModule().getPos();
            Vec2f diff(pos.m_x - m_advFollowPos.m_x, (10.0f + pos.m_y) - m_advFollowPos.m_y);
            if (diff.m_y * diff.m_y + diff.m_x * diff.m_x < 25.0f) {
                soModuleAccesser* acc3 = m_moduleAccesser;
                int handle = acc3->getWorkManageModule().getInt(Work_Int_TrainerEffect);
                if (handle != 0) {
                    acc3->getEffectModule().remove(handle);
                    acc3->getWorkManageModule().setInt(0, Work_Int_TrainerEffect);
                }
                struct {
                    Vec3f rotRange;
                    Vec3f posRange;
                    Vec3f rot;
                    Vec3f pos;
                } zero;
                zero.pos.m_x = 0.0f;
                zero.pos.m_y = 0.0f;
                zero.pos.m_z = 0.0f;
                zero.rot.m_x = 0.0f;
                zero.rot.m_y = 0.0f;
                zero.rot.m_z = 0.0f;
                zero.posRange.m_x = 0.0f;
                zero.posRange.m_y = 0.0f;
                zero.posRange.m_z = 0.0f;
                zero.rotRange.m_x = 0.0f;
                zero.rotRange.m_y = 0.0f;
                zero.rotRange.m_z = 0.0f;
                acc3->getEffectModule().req(static_cast<EfID>(0x1030039), 0x12E, &zero.pos, &zero.rot, 1.0f, &zero.posRange, &zero.rotRange, false, 0);
                acc3->getVisibilityModule().setWhole(true);
                m_wandering.setDirectionTarget(acc3);
            } else {
                Vec3f follow;
                follow.m_z = pos.m_z;
                follow.m_y = m_advFollowPos.m_y + 0.1f * diff.m_y;
                follow.m_x = m_advFollowPos.m_x + 0.1f * diff.m_x;
                m_advFollowPos.m_x = follow.m_x;
                m_advFollowPos.m_y = follow.m_y;
                acc2->getEffectModule().setPos(effectHandle, &follow);
            }
        }
    }
    StageObject::processUpdate();
}

void ftPokeTrainer::processFixPosition() {
    if (soSlow::getInstance()->isEstimate() == 1) {
        m_wandering.preprocessFixPosition(this, m_moduleAccesser);
    }
    StageObject::processFixPosition();
    if (soSlow::getInstance()->isEstimate() == 1) {
        m_wandering.processFixPosition(this, static_cast<Fighter*>(this)->getPartner(), m_moduleAccesser);
    }
}

void ftPokeTrainer::processHit() {
    StageObject::processHit();
}

void ftPokeTrainer::processFixCamera() {
    StageObject::processFixCamera();
}

void ftPokeTrainer::renderDebug() {
    StageObject::renderDebug();
}

// Places the trainer model: the posture position, the posture rotation turned to the facing side, the posture scale.
void ftPokeTrainer::updateNodeSRT() {
    soModuleAccesser* acc = m_moduleAccesser;
    float scale = acc->getPostureModule().getScale();
    Vec3f sclVec;
    Vec3f rot;
    Vec3f pos;
    sclVec.m_x = sclVec.m_y = sclVec.m_z = scale;
    pos = acc->getPostureModule().getPos();
    rot = acc->getPostureModule().getRot(0);
    if (acc->getPostureModule().getLr() == 0.0f) {
        rot.m_y += 90.0f;
        rot.m_y += acc->getWorkManageModule().getFloat(0x11000018);
    } else {
        rot.m_y += acc->getPostureModule().getRotYLr();
    }
    acc->getModelModule().setNodeSRT(0, &sclVec, &rot, &pos);
}

void ftPokeTrainer::reqAdvFollowEffect(Vec2f* __restrict pos) {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getWorkManageModule().getInt(Work_Int_TrainerEffect) == 0) {
        int handle = acc->getEffectModule().req(static_cast<EfID>(0x1030038), &Vec3f(pos->m_x, pos->m_y, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
        acc->getWorkManageModule().setInt(handle, Work_Int_TrainerEffect);
        m_advFollowPos.m_y = pos->m_y;
        m_advFollowPos.m_x = pos->m_x;
    }
}

// Link events between the trainer and its Pokemon. The Pokemon ask the trainer where to appear or leave (0x455..0x459, the answer
// is written into the event) and tell it about statuses (0x45A). HYPOTHESIS: names; the kinds are from the dispatch below.
#include <ft/poke/ft_poke_trainer_pos_event.h>

// Event kinds sent to the Pokemon through the link module (nodes).
struct ftPokeTrainerLinkEvent : soLinkEventArgs {
    ftPokeTrainerLinkEvent(int kind) : soLinkEventArgs(kind) { }
};

bool ftPokeTrainer::isExistAdvFollowEffect() const {
    soModuleAccesser* acc = m_moduleAccesser;
    return acc->getWorkManageModule().getInt(Work_Int_TrainerEffect) != 0;
}

// Tells the Pokemon where they should stand: while the trainer is in the Final Smash throw (status 0x116) the positions come
// from the Final Smash article, otherwise from the work slots that hold where the trainer wants the next Pokemon to appear.
inline void ftPokeTrainer::sendPartnerPosEvents(soModuleAccesser* acc) {
    if (acc->getStatusModule().getStatusKind() == 0x116) {
        int taskId = acc->getWorkManageModule().getInt(0x10000043);
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, taskId);
        if (task != NULL) {
            wnPokeTrainerFinal& finalArticle = dynamic_cast<wnPokeTrainerFinal&>(*task);
            ftPokeTrainerPosEvent first(0x839, finalArticle.getFinalPokemonPos(0));
            acc->getLinkModule().sendEventNodes(-1, first, 0);
            ftPokeTrainerPosEvent second(0x839, finalArticle.getFinalPokemonPos(1));
            acc->getLinkModule().sendEventNodes(-1, second, 0);
        }
    } else {
        float y = acc->getWorkManageModule().getFloat(0x11000014);
        float x = acc->getWorkManageModule().getFloat(0x11000013);
        ftPokeTrainerPosEvent event(0x839, Vec3f(x, y, 0.0f));
        acc->getLinkModule().sendEventNodes(-1, event, 0);
    }
}

// Reacts to the trainer's own status changes. Statuses 0x123/0x124 are the "go and fetch the next Pokemon" statuses: when the
// owner still has more than one Pokemon the entry observers are asked where the next one should appear (and the trainer plays
// the throw motion), otherwise the trainer just stays in the wait motion. Entering 0x119 re-rolls the idle timer. The camera is
// only told to frame the trainer in the statuses where the Pokemon is being chosen.
void ftPokeTrainer::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if ((u32)(statusKind - 0x123) <= 1) {
        Vec3f requestPos;
        float requestLr;
        if (getOwner()->getPokemonChange() && getOwner()->getRemainPokemonCount() > 1 && m_entryEventPresenter.notifyEventPokemonRequestChange(&requestPos, &requestLr) == 1) {
            moduleAccesser->getWorkManageModule().setFloat(requestPos.m_x, 0x11000013);
            moduleAccesser->getWorkManageModule().setFloat(requestPos.m_y, 0x11000014);
            moduleAccesser->getWorkManageModule().setFloat(requestLr, 0x11000015);
            moduleAccesser->getWorkManageModule().setInt(6, Work_Int_ChangePose);
            soMotionChangeParam param;
            param.m_kind = 0x1ED;
            param.m_frame = 0.0f;
            param.m_rate = 1.0f;
            param._12 = 0;
            param._13 = 0;
            param._14 = 0;
            param._15 = 0;
            moduleAccesser->getMotionModule().changeMotionRequest(&param);
            moduleAccesser->getWorkManageModule().onFlag(0x22000010);
            float logDamage = getOwner()->getLog().m_logDataAccesser.getFloat(2, 0);
            float damageSince = logDamage - moduleAccesser->getWorkManageModule().getFloat(0x11000021);
            ftPokeTrainerExtendView* ext = reinterpret_cast<ftPokeTrainerExtendView*>(m_commonData);
            if (ext->tiers->high < damageSince) {
                moduleAccesser->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[3].ids[2]), false, false, 0);
            } else if (ext->tiers->low < damageSince) {
                moduleAccesser->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[3].ids[1]), false, false, 0);
            } else {
                moduleAccesser->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[3].ids[0]), false, false, 0);
            }
        } else if (moduleAccesser->getMotionModule().getKind() != 0x1EC) {
            soMotionChangeParam param;
            param.m_kind = 0x1EC;
            param.m_frame = 0.0f;
            param.m_rate = 1.0f;
            param._12 = 0;
            param._13 = 0;
            param._14 = 0;
            param._15 = 0;
            moduleAccesser->getMotionModule().changeMotionRequest(&param);
        }
    } else if (statusKind == 0x119 && statusKind != prevStatusKind) {
        int base = soValueAccesser::getConstantInt(moduleAccesser, 0x5DC0, 0);
        int range = soValueAccesser::getConstantInt(moduleAccesser, 0x5DC1, 0);
        int value = base + randi(range);
        moduleAccesser->getWorkManageModule().setInt(value, 0x10000041);
    }
    if (moduleAccesser->getSituationModule().getKind() != Situation_Outfield && !moduleAccesser->getWorkManageModule().isFlag(0x1200003F)) {
        switch (statusKind) {
        case 0x117:
        case 0x125:
            moduleAccesser->getCameraModule().setWhole(true);
            break;
        case 0x123:
            if (moduleAccesser->getMotionModule().getKind() == 0x1ED) {
                moduleAccesser->getCameraModule().setWhole(true);
            } else {
                moduleAccesser->getCameraModule().setWhole(false);
            }
            break;
        default:
            moduleAccesser->getCameraModule().setWhole(false);
            break;
        }
    } else {
        moduleAccesser->getCameraModule().setWhole(false);
    }
    updateNodeSRT();
}

void ftPokeTrainer::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) { }

void ftPokeTrainer::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftPokeTrainerPosEvent* posEvent = static_cast<ftPokeTrainerPosEvent*>(eventInfo);
    switch (eventInfo->m_eventKind) {
    case 0x455: {
        Vec3f pos = soExternalValueAccesser::getPos(stageObj);
        pos.m_z = 0.0f;
        // MATCH-ONLY: the references give the entry ID and the manager the registers of the original.
        int const& entryId = static_cast<int>(m_entryId);
        soWorkManageModule& work = moduleAccesser->getWorkManageModule();
        ftManager* const& manager = static_cast<ftManager*>(g_ftManager);
        manager->toChangeAppear(entryId, work.getFloat(0x11000015), &pos, work.getInt(Work_Int_ChangePose));
        break;
    }
    case 0x456:
        if (moduleAccesser->getWorkManageModule().isFlag(0x1200003F) == 1) {
            posEvent->m_pos = m_wandering.getTargetUpperPos(moduleAccesser);
        } else {
            posEvent->m_pos = moduleAccesser->getModelModule().getNodeGlobalPosition(0x27, false);
        }
        break;
    case 0x457:
        if (moduleAccesser->getWorkManageModule().isFlag(0x1200003F) == 1) {
            posEvent->m_pos = m_wandering.getTargetUpperPos(moduleAccesser);
        } else {
            posEvent->m_pos = moduleAccesser->getModelModule().getNodeGlobalPosition(0x17, false);
        }
        break;
    case 0x458: {
        ftPokeTrainerPosEvent forward(0x455, posEvent->m_pos);
        moduleAccesser->getLinkModule().sendEventParents(6, forward);
        break;
    }
    case 0x459:
        if (moduleAccesser->getLinkModule().isLink(6) == 1) {
            posEvent->m_pos = soExternalValueAccesser::getPos(moduleAccesser->getLinkModule().getParent(6));
            posEvent->_0x4 = true;
        }
        break;
    case 0x45A:
        moduleAccesser->getStatusModule().changeStatusRequest(0x116, moduleAccesser);
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

bool ftPokeTrainer::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        setChange(1);
        return true;
    case 0x2C:
        m_wandering.setDirectionTarget(moduleAccesser);
        return true;
    case 0x2D:
        sendPartnerPosEvents(moduleAccesser);
        return true;
    case 0x2E: {
        if (acmd->getArgNum() < 1) {
            return true;
        }
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        m_entryEventPresenter.notifyEventSetRumble(arg.getIntData(), 0);
        return true;
    }
    case 0x2F: {
        if (acmd->getArgNum() < 1) {
            return true;
        }
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        m_entryEventPresenter.notifyEventStopRumble(arg.getIntData());
        return true;
    }
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

bool ftPokeTrainer::isObserv(char kind) {
    // HYPOTHESIS: the trainer answers to the fighter and the entry event kinds.
    return kind == 12 || kind == 101;
}

void ftPokeTrainer::notifyEventPartnerResourcePrepared() {
    ftPokeTrainerLinkEvent event(0x838);
    m_moduleAccesser->getLinkModule().sendEventNodes(-1, event, 0);
    m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_ChangeRequested);
}

void ftPokeTrainer::notifyEventDeadPartner(int index) {
    soModuleAccesser* acc = m_moduleAccesser;
    ftOwner* owner = getOwner();
    acc->getWorkManageModule().offFlag(Work_Flag_PartnerDown);
    ftManager* manager = g_ftManager;
    if (manager->m_mode == 0) {
        if (manager->isStamina() == true) {
            return;
        }
        if (manager->m_gameRule == 1 && owner->getStockCount() == 0) {
            acc->getWorkManageModule().onFlag(Work_Flag_NoPartnerLeft);
            return;
        }
        // A bool bitfield folds the normalizing conversion away. An unsigned bit does not.
        struct FtPokeTrainerGameSetView {
            char pad[0x6C];
            u8 : 2;
            u8 m_isGameSet : 1;
            bool isGameSet() const { return m_isGameSet; }
        };
        if (reinterpret_cast<FtPokeTrainerGameSetView*>(g_ftManager)->isGameSet() == true) {
            return;
        }
    }
    if (owner->getNextPokemonAutoReload()) {
        if (owner->getPokemonChange() == 1 && owner->getRemainPokemonCount() > 1) {
            setChange(0);
            if (owner->getDeadPokemonLost() == 1) {
                owner->lostPokemon(index);
            }
            int entryId = m_entryId;
            ftManager* manager2 = g_ftManager;
            manager2->setControllerRumble(entryId, 6, soValueAccesser::getConstantInt(acc, 0x5A38, 0), 0, m_taskId);
        } else {
            ftPokeTrainerLinkEvent event(0x838);
            m_moduleAccesser->getLinkModule().sendEventNodes(-1, event, 0);
            m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_ChangeRequested);
        }
    }
}

// Tells the trainer that one of its Pokemon was sent out: the trainer links to it, and the voice line depends on how much damage
// the player took with the previous Pokemon.
void ftPokeTrainer::notifyEventPokemonStart(int taskId) {
    soModuleAccesser* acc = m_moduleAccesser;
    float damageTaken = getOwner()->getLog().m_logDataAccesser.getFloat(2, 0);
    int changePose = acc->getWorkManageModule().getInt(Work_Int_ChangePose);
    acc->getWorkManageModule().onFlag(Work_Flag_PartnerDown);
    if (acc->getLinkModule().isLink(6) == 1) {
        acc->getLinkModule().unlink(6);
    }
    acc->getLinkModule().link(6, taskId);
    acc->getLinkModule().setAttribute(6, static_cast<soLinkConnection::Attribute>(4), true);
    acc->getLinkModule().setAttribute(6, static_cast<soLinkConnection::Attribute>(13), true);
    int pokemonIndex = taskId;
    switch (acc->getLinkModule().getParent(6)->soGetSubKind()) {
    case 0x1D:
        pokemonIndex = 0;
        break;
    case 0x1E:
        pokemonIndex = 1;
        break;
    case 0x1F:
        pokemonIndex = 2;
        break;
    }
    acc->getWorkManageModule().setInt(pokemonIndex, 0x10000049);
    switch (changePose) {
    case 0:
    case 6:
    case 7:
    case 8: {
        float damageSince = damageTaken - acc->getWorkManageModule().getFloat(0x11000021);
        float maxDamage = g_ftManager->getDamageMax(m_entryId);
        // MATCH-ONLY: the reference keeps one load of the member per use.
        ftPokeTrainerExtendView* const& ext = reinterpret_cast<ftPokeTrainerExtendView* const&>(m_commonData);
        if (maxDamage < 30.0f || ext->tiers->low > damageSince) {
            acc->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[pokemonIndex].ids[0]), false, false, 0);
        } else if (maxDamage < 60.0f || ext->tiers->high > damageSince) {
            acc->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[pokemonIndex].ids[1]), false, false, 0);
        } else {
            acc->getSoundModule().playSE(static_cast<SndID>(ext->voice->entries[pokemonIndex].ids[2]), false, false, 0);
        }
        break;
    }
    }
    acc->getWorkManageModule().setFloat(damageTaken, 0x11000021);
    acc->getWorkManageModule().offFlag(Work_Flag_ChangeRequested);
}

void ftPokeTrainer::notifyEventPokemonCollect() {
    m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_PartnerDown);
    sendPartnerPosEvents(m_moduleAccesser);
    setChange(0);
}

void ftPokeTrainer::notifyEventPokemonChangeCancel() {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->getGenerateArticleManageModule().removeExist(0, 0);
    if (acc->getSituationModule().getKind() == Situation_Outfield) {
        acc->getStatusModule().changeStatusRequest(0x11D, acc);
    } else if (acc->getSituationModule().getKind() == Situation_Air) {
        acc->getStatusModule().changeStatusRequest(0x11A, acc);
    } else {
        acc->getStatusModule().changeStatusRequest(0x119, acc);
    }
}

// A Pokemon used one of its special moves (status 0x112..0x114): the trainer shouts a reaction whose motion depends on the Pokemon
// and on which side the player pushes the stick.
void ftPokeTrainer::notifyEventPokemonSpecial(int unk1, int special) {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getSituationModule().getKind() == Situation_Outfield || acc->getStatusModule().getStatusKind() == 0x11B) {
        return;
    }
    int specialIndex;
    switch (special) {
    case 0x112:
        specialIndex = 0;
        break;
    case 0x113:
        specialIndex = 1;
        break;
    case 0x114:
        specialIndex = 2;
        break;
    default:
        return;
    }
    int pokemonIndex = acc->getWorkManageModule().getInt(0x10000049);
    int side = 1;
    int facing = 0;
    if (reinterpret_cast<ftPokeTrainerExtendView*>(m_commonData)->specialMotions[pokemonIndex].motions[specialIndex] == 1) {
        if (special == 0x112) {
            facing = (acc->getWorkManageModule().getFloat(0x11000015) == 1.0f) ? 2 : 1;
        } else {
            facing = (acc->getControllerModule().getStickX() > 0.0f) ? 2 : 1;
        }
    }
    float stickY = acc->getWorkManageModule().getFloat(0x1100001A);
    if (stickY > soValueAccesser::getConstantFloat(acc, 0xFA6, 0)) {
        float stickX = acc->getWorkManageModule().getFloat(0x11000017);
        float sideThreshold = soValueAccesser::getConstantFloat(acc, 0xFA7, 0);
        if (stickX > sideThreshold) {
            side = 0;
        } else if (stickX < -sideThreshold) {
            side = 2;
        }
    }
    acc->getWorkManageModule().setInt(reinterpret_cast<ftPokeTrainerExtendView*>(m_commonData)->specialMotionsSide[side].motions[facing], 0x20000000);
    acc->getStatusModule().changeStatusRequest(0x122, acc);
}

// HYPOTHESIS: the trainer's own statuses (the ids are not named yet): 0x119 waits while a Pokemon fights, 0x11A/0x11D are
// the cancelled-change variants, 0x11B is the appeal pose, 0x122 plays a reaction motion that the work slot selects.
void ftPokeTrainer::notifyEventPokemonAppeal() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getSituationModule().getKind() == Situation_Outfield || acc->getStatusModule().getStatusKind() == 0x11B) {
        return;
    }
    acc->getStatusModule().changeStatusRequest(0x127, acc);
}

void ftPokeTrainer::notifyEventPokemonRebirthEnd() {
    soModuleAccesser* acc = m_moduleAccesser;
    ftPokeTrainerLinkEvent event(0x83A);
    acc->getLinkModule().sendEventNodes(-1, event, 0);
}

void ftPokeTrainer::notifyEventPokemonAttack() { }

void ftPokeTrainer::notifyEventPokemonInflict() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getSituationModule().getKind() != Situation_Outfield) {
        if (acc->getStatusModule().getStatusKind() == 0x119) {
            if (acc->getWorkManageModule().getInt(Work_Int_ReactionCooldown) == 0) {
                acc->getWorkManageModule().setInt(0x1E8, 0x20000000);
                acc->getStatusModule().changeStatusRequest(0x122, acc);
            }
        }
    }
}

void ftPokeTrainer::notifyEventPokemonDamage() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getSituationModule().getKind() != Situation_Outfield) {
        if (acc->getStatusModule().getStatusKind() == 0x119) {
            if (acc->getWorkManageModule().getInt(Work_Int_ReactionCooldown) == 0) {
                acc->getWorkManageModule().setInt(0x1EA, 0x20000000);
                acc->getStatusModule().changeStatusRequest(0x122, acc);
            }
        }
    }
}

void ftPokeTrainer::notifyEventPokeTrainerReplace(u8 index) {
    m_wandering.replace(index, this, m_moduleAccesser);
}

void ftPokeTrainer::notifyEventBeat() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getSituationModule().getKind() != Situation_Outfield) {
        switch (acc->getStatusModule().getStatusKind()) {
        case 0x122:
            if (acc->getMotionModule().getKind() == 0x1EB || acc->getMotionModule().getKind() == 0x1E9) {
                return;
            }
            return;
        case 0x119:
        case 0x11E:
        case 0x11F:
        case 0x120:
        case 0x121:
        case 0x127:
            acc->getWorkManageModule().setInt(0x1E9, 0x20000000);
            acc->getStatusModule().changeStatusRequest(0x122, acc);
            break;
        }
    }
}

// Hands the turn to the next Pokemon that is not lost yet (the owner keeps one lost flag per Pokemon).
void ftPokeTrainer::setChange(int changeKind) {
    soModuleAccesser* acc = m_moduleAccesser;
    int count = g_ftManager->getFighterCount(m_entryId);
    if ((u8)count > 2) {
        int last;
        int next = g_ftManager->getCurrentFighterNo(m_entryId);
        last = (u8)count - 1;
        u32 tries = 0;
        do {
            next++;
            if ((u8)next >= last) {
                next = 0;
            }
            if (!getOwner()->isLostPokemon(next)) {
                break;
            }
            tries++;
        } while (tries < 3);
        toChange__9ftManagerFiibb(g_ftManager, m_entryId, (u8)next, changeKind, 0);
    }
    acc->getWorkManageModule().offFlag(Work_Flag_ChangeRequested);
}

void ftPokeTrainer::notifyEventWarp() { }

void ftPokeTrainer::setLoupeDamage(bool) { }

void ftPokeTrainer::setLoupe(bool) { }

void ftPokeTrainer::setNameCursor(bool) { }

void ftPokeTrainer::setCursor(bool) { }

void ftPokeTrainer::standbyAdvFollow() { }

ftPokeTrainerWanderingModule::~ftPokeTrainerWanderingModule() { }

void ftPokeTrainerExtendParamAccesser::setup(const u8* extData) {
    const ftData* data = reinterpret_cast<const ftData*>(extData);
    for (int variation = 0; variation < NumVariations; variation++) {
        void* group;
        if (variation == 0) {
            group = data->extendParam[0];
        } else {
            group = data->extendParam[1];
        }
        const float* floats = static_cast<const float*>(group);
        const int* ints = static_cast<const int*>(group);
        m_floats[variation][0] = &floats[0];
        m_floats[variation][1] = &floats[1];
        m_floats[variation][2] = &floats[2];
        m_floats[variation][3] = &floats[3];
        m_floats[variation][4] = &floats[6];
        m_floats[variation][5] = &floats[7];
        m_floats[variation][6] = &floats[8];
        m_floats[variation][7] = &floats[9];
        m_floats[variation][8] = &floats[12];
        m_ints[variation][0] = &ints[4];
        m_ints[variation][1] = &ints[5];
        m_ints[variation][2] = &ints[10];
        m_ints[variation][3] = &ints[11];
    }
}

inline bool ftPokeTrainer::activeArticle(wnPokeTrainerFinal* weapon, soModuleAccesser* acc) {
    StageObject* parent = acc->getLinkModule().getParent(6);
    soResourceModule& resources = acc->getResourceModule();
    soWorkManageModule& work = acc->getWorkManageModule();
    int parentTaskId = parent->getTaskId();
    // MATCH-ONLY: the reference keeps the founder ID ahead of the caller's article pointer in the register order.
    int const& founderTaskId = acc->getStageObject().getTaskId();
    weapon->activate(founderTaskId, parentTaskId, work.getInt(0x10000049),
                     dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(),
                     resources.getResourceIdAccesser()->getEtcResId(), soExternalValueAccesser::getTeamNo(parent),
                     &soExternalValueAccesser::getPos(parent), soExternalValueAccesser::getLr(parent));
    int taskId = weapon->getTaskId();
    acc->getWorkManageModule().setInt(taskId, 0x10000043);
    return true;
}

bool ftPokeTrainer::activeArticle(wnPokeTrainerMBall* weapon, soModuleAccesser* acc) {
    int kind;
    int status = acc->getStatusModule().getStatusKind();
    if (status == 0x117) {
        kind = 0;
    } else if (status == 0x123 || status == 0x124) {
        kind = 1;
    } else if (status == 0x125 || status == 0x126) {
        kind = 2;
    } else if (status == 0x116) {
        kind = 3;
    }
    Vec3f pos(acc->getWorkManageModule().getFloat(0x11000013),
              acc->getWorkManageModule().getFloat(0x11000014), 0.0f);
    int parentTaskId = -1;
    if (acc->getLinkModule().isLink(6) == true) {
        parentTaskId = acc->getLinkModule().getParent(6)->getTaskId();
    }
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().getTaskId();
    weapon->activate(founderTaskId, parentTaskId, resources.getResourceIdAccesser()->getMdlResId(),
                     kind, acc->getWorkManageModule().isFlag(Work_Flag_ChangeRequested), &pos);
    return true;
}

bool ftPokeTrainer::shootArticle(wnPokeTrainerMBall* weapon, soModuleAccesser* acc) {
    if (acc->getStatusModule().getStatusKind() == 0x116) {
        if (gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, weapon->getTaskId()) != NULL) {
            int finalTaskId = acc->getWorkManageModule().getInt(0x10000043);
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, finalTaskId);
            if (task != NULL) {
                wnPokeTrainerFinal& final = dynamic_cast<wnPokeTrainerFinal&>(*task);
                Vec3f to;
                Vec3f from;
                if (acc->getWorkManageModule().isFlag(0x1200003F) == true) {
                    from = to = dynamic_cast<ftPokeTrainer&>(acc->getStageObject()).m_wandering.getTargetUpperPos(acc);
                } else {
                    to = acc->getModelModule().getNodeGlobalPosition(0x28, false);
                    from = acc->getModelModule().getNodeGlobalPosition(0x18, false);
                }
                weapon->shoot(final.getFinalPokemonPos(0), to, final.getFinalPokemonPos(1), from, true,
                              acc->getWorkManageModule().isFlag(0x1200003D), 1.0f);
            }
        }
    } else {
        Vec3f from(acc->getWorkManageModule().getFloat(0x11000013), acc->getWorkManageModule().getFloat(0x11000014), 0.0f);
        Vec3f to;
        if (acc->getWorkManageModule().isFlag(0x1200003F) == true) {
            to = dynamic_cast<ftPokeTrainer&>(acc->getStageObject()).m_wandering.getTargetUpperPos(acc);
        } else {
            to = acc->getModelModule().getNodeGlobalPosition(0x28, false);
        }
        ftOwner* owner = g_ftManager->getOwner(acc->getWorkManageModule().getInt(0x10000000));
        weapon->shoot(from, to, Vec3f(0.0f, 0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), false,
                      acc->getWorkManageModule().isFlag(0x1200003D), owner->getScale());
    }
    return true;
}

// ---- the article holders, builder and mediator ----------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
#include <ft/builder/ft_builder_article.h>

// HYPOTHESIS: the trainer's articles pass a one-byte flag record (the other fighters' record has a leading byte).
struct ftPokeTrainerArticleDataFlag {
    bool resourceGroup;
    ftPokeTrainerArticleDataFlag() : resourceGroup(false) { }
};

// BYTES: the build information points at a copy of the owner's kind record.
struct ftPokeTrainerArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPokeTrainerArticleKind() {
        kind = 0;
        subKind = Fighter_PokeTrainer;
    }
};

template <>
inline wnInstanceHolder<wnPokeTrainerMBall, ftPokeTrainerArticleKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, ftArticleBuildInfo(ftPokeTrainerArticleKind(ftPokeTrainerArticleKind()), &acc->getHeapModule()),
               static_cast<const wnPokeTrainerMBallData*>(g_ftCommonDataAccesser.getWeaponData42(
                   ftPokeTrainerArticleKind().getSubKind(), &ftPokeTrainerArticleDataFlag().resourceGroup))) { }

template <>
inline wnInstanceHolder<wnPokeTrainerFinal, ftPokeTrainerArticleKindInfo, soIntToType<1> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(1, ftArticleBuildInfo(ftPokeTrainerArticleKind(ftPokeTrainerArticleKind()), &acc->getHeapModule()),
               static_cast<const wnPokeTrainerFinalData*>(g_ftCommonDataAccesser.getWeaponData43(
                   ftPokeTrainerArticleKind().getSubKind(), &ftPokeTrainerArticleDataFlag().resourceGroup))) { }

#pragma dont_inline on
template <class Mediator>
soSelectInstanceHolder<Mediator, soArticleMediatorNull>::~soSelectInstanceHolder() { }
template <class BC>
soGenerateArticleManageModuleBuilder<BC>::~soGenerateArticleManageModuleBuilder() { }
template soSelectInstanceHolder<ftPokeTrainerArticleMediator, soArticleMediatorNull>::~soSelectInstanceHolder();
template soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<ftPokeTrainerArticleMediator> >::~soGenerateArticleManageModuleBuilder();
template <class PoolList, class Founder>
soArticleMediatorImpl<PoolList, Founder>::~soArticleMediatorImpl() { }
#pragma dont_inline off
template <class BC>
soGenerateArticleManageModuleBuilder<BC>::soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(BC::ArticleCount, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<ftPokeTrainerArticleMediator> >::soGenerateArticleManageModuleBuilder(soModuleAccesser*);

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getMediateNum() { return 2; }

template <class PoolList, class Founder>
void soArticleMediatorImpl<PoolList, Founder>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

template <class PoolList, class Founder>
void soArticleMediatorImpl<PoolList, Founder>::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnPokeTrainerMBall* weapon = static_cast<ftPokeTrainerMBallPool&>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnPokeTrainerFinal* weapon = static_cast<ftPokeTrainerFinalPool&>(m_pools).getSub().getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

template void soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::deactivate();
template s32 soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::getMediateNum();
template void soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::setAutoRecycle(bool);
template soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::~soArticleMediatorImpl();

template <class Level, class W, int N, class Mediator, int S, int L>
inline s32 ftPokeTrainerSlotActiveNum(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    wnArticleSlotCounter counter;
    counter.m_isActive = wnArticleIsActive;
    counter.m_activeNum = 0;
    counter.m_inactiveNum = 0;
    for (s32 i = 0; i < N; ++i) {
        wnArticleSlotCounter* c = &counter;
        if (c->m_isActive(&static_cast<soArticle&>(*static_cast<Level&>(mediator->getPools()).getSub().getInstanceAt(i))) == true) {
            ++c->m_activeNum;
        } else {
            ++c->m_inactiveNum;
        }
    }
    return counter.m_activeNum;
}

template <class Level, int N, class Mediator, int S, int L>
inline bool ftPokeTrainerSlotIsGeneratable(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    bool allActive;
    s32 i;
    for (i = 0; i < N; ++i) {
        if (static_cast<soArticle&>(*static_cast<Level&>(mediator->getPools()).getSub().getInstanceAt(i)).isActiveArticle() == false) {
            allActive = false;
            goto done;
        }
    }
    allActive = true;
done:
    return allActive == false;
}

#define FT_POKETRAINER_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_POKETRAINER_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return ftPokeTrainerSlotActiveNum<ftPokeTrainerMBallPool, wnPokeTrainerMBall, 1>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPokeTrainerSlotActiveNum<ftPokeTrainerFinalPool, wnPokeTrainerFinal, 1>(this, WN_ARTICLE_SLOT_TAGS);
    FT_POKETRAINER_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class PoolList, class Founder>
bool soArticleMediatorImpl<PoolList, Founder>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return ftPokeTrainerSlotIsGeneratable<ftPokeTrainerMBallPool, 1>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPokeTrainerSlotIsGeneratable<ftPokeTrainerFinalPool, 1>(this, WN_ARTICLE_SLOT_TAGS);
    FT_POKETRAINER_UNUSED_SLOTS(false)
    default: return false;
    }
}

template s32 soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::getGenerateMaxNum(s32);
template s32 soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::getActiveNum(soModuleAccesser*, s32);
template bool soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::isGeneratable(soModuleAccesser*, s32);

template <class PoolList, class Founder>
bool soArticleMediatorImpl<PoolList, Founder>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return Founder::shootArticle(&dynamic_cast<wnPokeTrainerMBall&>(*article), acc);
    case 1: return wnArticleSlotShoot<wnPokeTrainerFinal>(article, WN_ARTICLE_SLOT_TAGS);
    FT_POKETRAINER_UNUSED_SLOTS(true)
    default: return false;
    }
}

template bool soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::shoot(soModuleAccesser*, soArticle*);

template <class Founder, class W, class Level, int S, int L>
inline soArticle* ftPokeTrainerSlotGenerate(Level& pool, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    soArticleDeactivateChecker checker;
    W* weapon = pool.getSub().find(checker);
    if (weapon == NULL) {
        weapon = static_cast<W*>(checker.getCandidate());
        if (weapon == NULL) {
            return wnGetNullArticle();
        }
        weapon->deactivateArticle();
    }
    if (Founder::activeArticle(weapon, acc) == true) {
        return &static_cast<soArticle&>(*weapon);
    }
    return wnGetNullArticle();
}

template <class PoolList, class Founder>
soArticle* soArticleMediatorImpl<PoolList, Founder>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return ftPokeTrainerSlotGenerate<Founder, wnPokeTrainerMBall>(static_cast<ftPokeTrainerMBallPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPokeTrainerSlotGenerate<Founder, wnPokeTrainerFinal>(static_cast<ftPokeTrainerFinalPool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_POKETRAINER_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template soArticle* soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainer>::generate(s32, soModuleAccesser*);

// One other-animation slot, the shared null cache, and one transition group (soIntToType<4>).
template <u32 DataNum, typename T, typename TransitionConfig>
soMotionModuleBuilder<soMotionModuleBuildConfig<DataNum, T, 0, 1, TransitionConfig, soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > >::~soMotionModuleBuilder() { }

typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<soTypeList<soIntToType<1>, soTypeListNullType> >, soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > ftPokeTrainerMBallMotionConfig;
typedef soMotionModuleBuildConfig<19, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > ftPokeTrainerFinalMotionConfig;
template soMotionModuleBuilder<ftPokeTrainerMBallMotionConfig>::~soMotionModuleBuilder();
// HYPOTHESIS: the Final Smash motion list is the same shape with 19 entries. The map truncates its transition argument.
template soMotionModuleBuilder<ftPokeTrainerFinalMotionConfig>::~soMotionModuleBuilder();

soCollisionAttackModuleBuilder<soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 7, 0, soCollisionAttackModuleImpl, 1, false, true> >::~soCollisionAttackModuleBuilder() { }

#include <stddef.h>
// TODO: clean up, give variables real names
namespace jj_378F90 {
extern "C" {
void __dt__16acCmdInterpreterFv(void* p, short flag);
void __dl__FPv(void* p);

void* fn_27_378F90(void* p, int flag) {
    if (p != NULL) {
        if ((char*)p + 0x1510) {
            void* o1 = (void*)((char*)p + 0x15EC);
            if (o1 != NULL) {
                __dt__16acCmdInterpreterFv(o1, 0);
            }
        }
        {
            void* o2 = (void*)((char*)p + 0x13EC);
            if (o2 != NULL && o2 != NULL) {
                __dt__16acCmdInterpreterFv(o2, 0);
            }
        }
        if ((char*)p + 0x12C0) {
            void* o3 = (void*)((char*)p + 0x139C);
            if (o3 != NULL) {
                __dt__16acCmdInterpreterFv(o3, 0);
            }
        }
        if ((char*)p + 0x1194) {
            void* o4 = (void*)((char*)p + 0x1270);
            if (o4 != NULL) {
                __dt__16acCmdInterpreterFv(o4, 0);
            }
        }
        if ((char*)p + 0x1068) {
            void* o5 = (void*)((char*)p + 0x1144);
            if (o5 != NULL) {
                __dt__16acCmdInterpreterFv(o5, 0);
            }
        }
        if ((char*)p + 0xF3C) {
            void* o6 = (void*)((char*)p + 0x1018);
            if (o6 != NULL) {
                __dt__16acCmdInterpreterFv(o6, 0);
            }
        }
        if ((char*)p + 0xE10) {
            void* o7 = (void*)((char*)p + 0xEEC);
            if (o7 != NULL) {
                __dt__16acCmdInterpreterFv(o7, 0);
            }
        }
        if ((char*)p + 0xCE4) {
            void* o8 = (void*)((char*)p + 0xDC0);
            if (o8 != NULL) {
                __dt__16acCmdInterpreterFv(o8, 0);
            }
        }
        if ((char*)p + 0xBB8) {
            void* o9 = (void*)((char*)p + 0xC94);
            if (o9 != NULL) {
                __dt__16acCmdInterpreterFv(o9, 0);
            }
        }
        if ((char*)p + 0xA8C) {
            void* o10 = (void*)((char*)p + 0xB68);
            if (o10 != NULL) {
                __dt__16acCmdInterpreterFv(o10, 0);
            }
        }
        if (p != NULL) {
            void* o11 = (void*)((char*)p + 0xA3C);
            if (o11 != NULL) {
                __dt__16acCmdInterpreterFv(o11, 0);
            }
        }
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}
}

// TODO: clean up, give variables real names
namespace jj_379358 {
extern "C" void __dt__14soAreaInstanceFv(void* p, int n);
extern "C" void __destroy_arr(void* p, void (*dtor)(void*, int), unsigned long elemSize, unsigned long count);
extern "C" void* __dt__34soAreaEnviromentElementCheckerImplFv(void* p, short n);
extern "C" void* __dt__16soAreaModuleImplFv(void* p, short n);
extern "C" void __dl__FPv(void* p);

extern "C" void* fn_27_379358(void* self, int flag) {
    if (self) {
        if ((char*)self + 0xD8) {
            __destroy_arr((char*)self + 0xE4, __dt__14soAreaInstanceFv, 0x24, 1);
        }
        __dt__34soAreaEnviromentElementCheckerImplFv((char*)self + 0x50, -1);
        __dt__16soAreaModuleImplFv((char*)self + 4, -1);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_379484 {
extern "C" {
void* __dt__33soGenerateArticleManageModuleImplFv(void*, short);
void __dt__18wnPokeTrainerMBallFv(void*, int);
void __dt__18wnPokeTrainerFinalFv(void*, int);
void __dt__22soArticleEventObserverFv(void*, int);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dl__FPv(void*);
}

extern "C" void* fn_27_379484(char* self, int flags) {
    if (self) {
        __dt__33soGenerateArticleManageModuleImplFv(self + 0x3A2C, -1);
        if (self + 0x40 && self + 0x40) {
            if (self + 0x48 && self + 0x48) {
                if (self + 0x20C8 && self + 0x20D0) {
                    __dt__18wnPokeTrainerMBallFv(self + 0x20D4, -1);
                }
                if (self + 0x48 && self + 0x48 && self + 0x4C && self + 0x54) {
                    __dt__18wnPokeTrainerFinalFv(self + 0x58, -1);
                }
            }
        }
        if (self + 0x14) {
            __destroy_arr(self + 0x20, __dt__22soArticleEventObserverFv, 0x10, 2);
        }
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_37B128 {
extern "C" void* __dt__16soLinkModuleImplFv(void*, short);
extern "C" void __dl__FPv(void*);

extern "C" void* fn_27_37B128(void* p, int flag) {
    if (p != 0) {
        __dt__16soLinkModuleImplFv(static_cast<unsigned char*>(p) + 0x178, -1);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

