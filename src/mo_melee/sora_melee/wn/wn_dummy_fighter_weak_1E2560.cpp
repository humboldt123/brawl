#define FT_POKETRAINER_NULL_SHAKE // the shared null shake module (g_soShakeModuleNull)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define FT_MODULE_BUILDER
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ATTACK_ABSOLUTE_DTOR_INLINE
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define SO_NULLABLE_INLINE_CTOR
#define SO_EFFECT_NATIVE_PARAMS // BYTES: the activation reads the position it passes to the effect module ahead of its own stores: a pointer to const
#define SO_EFFECT_CONTINUAL_CTOR // BYTES: the effect builder makes its element array with soEffectContinual's own constructor and destructor
#define WN_MODULE_ACCESSER_BUILDER_DTOR_OUT_OF_LINE // BYTES: the weapon builder destructor calls the module builder destructor
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder makes its record arrays with the records' own constructor and destructor
#define SO_EVENT_OBSERVER_DTOR_INLINE // BYTES: the kinetic builder destructor expands the observer base destructors
#define SO_SITUATION_OBSERVER_CTOR_INLINE // BYTES: the article constructor expands the situation observer constructor
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN // BYTES: the inside event builder's simple manager owns the fixed view of its array
#define FT_ROT_ENERGY_DTOR_OUT_OF_LINE // BYTES: the weapon builder destructor calls the rotation energy's destructor
#define FT_POKETRAINER_ARRAY_NULL_INLINE // BYTES: the constructors expand the empty constructors of the null arrays
#define WN_BUILD_CONFIG_DECIDE_MODULES // BYTES: the article constructor passes two null decide modules that no other article uses
#define WN_DUMMY_FIGHTER_FULL_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/dummy/wn_dummy_fighter.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <wn/wn_activate_desc.h>
#include <memory.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
inline soTransitionInfo::~soTransitionInfo() { }
inline soKineticEnergy::~soKineticEnergy() { }

// BYTES: the ground, effect and kinetic builders expand these members of the shared array and instance manager classes.
inline soArrayVector<soGroundShapeImpl, 1>::soArrayVector(s32 size, s32) :
    m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayVector<soGroundShapeImpl, 1>::~soArrayVector() { }
inline soArrayVector<soEffectContinual, 1>::soArrayVector(s32 size, s32) :
    m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, 1);
}
inline soArrayVector<u32, 1>::soArrayVector(s32 size, const u32& element, s32) :
    m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(*this, size, this->isEmpty(), this->isFull(), this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
inline soInstanceManagerFullPropertyVector<soKineticEnergy*, 2>::soInstanceManagerFullPropertyVector(bool p1) : m_unk1(p1) { }

typedef wnDummyFighterModuleAccesserBuildConfig wnDummyFighterBC;

// BYTES: the inside event builder constructs only the event units its configuration switches on; the generic constructor also
// passes ids to the empty ones.
template <>
soInsideEventManageModuleBuilder<wnDummyFighterBC::InsideEventManageModuleBuildConfig,
                                 wnDummyFighterBC::InsideEventManageModuleTypes>::soInsideEventManageModuleBuilder() :
    m_entity(),
    m_module(this),
    m_status(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::StatusEvtId),
    m_animCmd(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::AnimCmdEvtId),
    m_link(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::LinkEvtId),
    m_situation(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::SituationEvtId),
    m_collisionAttack(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::CollisionAttackEvtId),
    m_model(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::ModelEvtId),
    m_collisionShield(m_module.getManageId(), wnDummyFighterBC::InsideEventManageModuleBuildConfig::CollisionShieldEvtId) { }

// The article constructor calls these builders out of line. Explicit instantiation keeps a copy for the linker.
#pragma dont_inline on
template soGroundModuleBuilder<wnDummyFighterBC::GroundModuleBuildConfig>::soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*);
template soKineticModuleBuilder<wnDummyFighterBC::KineticModuleBuildConfig>::soKineticModuleBuilder(soModuleAccesser*);
template soEffectModuleBuilder<wnDummyFighterBC::EffectModuleBuildConfig>::soEffectModuleBuilder(soModuleAccesser*, void*, void*, void*, void*, soEventObserverRegistrationDesc*);
template soPostureModuleBuilder<wnDummyFighterBC::PostureModuleBuildConfig>::soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soGeneralWorkBuilder<wnDummyFighterBC::GeneralWorkBuildConfig>::soGeneralWorkBuilder();
#pragma dont_inline off

wnDummyFighter::wnDummyFighter(s32 articleId, const wnArticleBuildInfo& info, const wnDummyFighterData* data)
    : wnWeaponBuilder<wnDummyFighterModuleAccesserBuildConfig>(
          "wnDummyFighter", articleId, info,
          wnModuleAccesserBuildData(152, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              0, -1, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)),
      soSituationEventObserver(ftGetManageId(m_moduleAccesser), -1) {
    m_unk9E8 = 0;
    Weapon::deactivate(false);
}

// Puts the dummy fighter in the place of a transforming fighter: it takes over the position, facing, scale, slow motion and
// speed, and picks the block of kinetic settings for the ground or for the air.
// HYPOTHESIS: the first of the two magnitudes is the fighter's own slow motion, the second one the slow motion of everything.
// BYTES: the position, the speed and the two blocks are read ahead of the stores that come before them, which MWCC does only
// through pointers to const.
void wnDummyFighter::fn_27_1E3C78(const Vec3f* pos, const Vec2f* speed, const wnDummyFighterKineticSettingData* settingsGround,
                                  const wnDummyFighterKineticSettingData* settingsAir, int effectId, int slowMag,
                                  int wholeSlowMag, float scale, float lr) {
    wnActivateDesc desc(-1, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *pos, lr, -1, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getPostureModule().setScale(scale);
    m_moduleAccesser->getSlowModule().set(slowMag, 0);
    m_moduleAccesser->getSlowModule().setWhole(wholeSlowMag, 0);
    m_settingsGround = *settingsGround;
    m_settingsAir = *settingsAir;
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    energy.m_speed = *speed;
    if (m_moduleAccesser->getGroundModule().attachGround(0)) {
        m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground, 0);
        m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
        energy.m_accel.m_x = m_settingsGround.point[0][0];
        energy.m_accel.m_y = m_settingsGround.point[0][1];
        energy.m_brake.m_x = m_settingsGround.point[1][0];
        energy.m_brake.m_y = m_settingsGround.point[1][1];
        energy.m_speedTarget.m_x = m_settingsGround.point[2][0];
        energy.m_speedTarget.m_y = m_settingsGround.point[2][1];
        energy.m_speedLimit.m_x = m_settingsGround.point[3][0];
        energy.m_speedLimit.m_y = m_settingsGround.point[3][1];
    } else {
        m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        m_moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        energy.m_accel.m_x = m_settingsAir.point[0][0];
        energy.m_accel.m_y = m_settingsAir.point[0][1];
        energy.m_brake.m_x = m_settingsAir.point[1][0];
        energy.m_brake.m_y = m_settingsAir.point[1][1];
        energy.m_speedTarget.m_x = m_settingsAir.point[2][0];
        energy.m_speedTarget.m_y = m_settingsAir.point[2][1];
        energy.m_speedLimit.m_x = m_settingsAir.point[3][0];
        energy.m_speedLimit.m_y = m_settingsAir.point[3][1];
    }
    if (effectId != 0) {
        m_unk9E8 = m_moduleAccesser->getEffectModule().req(static_cast<EfID>(effectId), pos, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0x20, -1);
    }
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
}

// HYPOTHESIS: m_unk9E8 is the handle of the effect the article keeps attached to itself.
void wnDummyFighter::deactivate(bool unk) {
    if (m_unk9E8 != 0) {
        m_moduleAccesser->getEffectModule().remove(m_unk9E8);
        m_unk9E8 = 0;
    }
    Weapon::deactivate(unk);
}

// HYPOTHESIS: the first block of settings is used on the ground, the second one in the air.
void wnDummyFighter::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    soKineticModule& kinetic = moduleAccesser->getKineticModule();
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    energy.m_speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(-1));
    if (kind == 0) {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground, 0);
        energy.m_accel.m_x = m_settingsGround.point[0][0];
        energy.m_accel.m_y = m_settingsGround.point[0][1];
        energy.m_brake.m_x = m_settingsGround.point[1][0];
        energy.m_brake.m_y = m_settingsGround.point[1][1];
        energy.m_speedTarget.m_x = m_settingsGround.point[2][0];
        energy.m_speedTarget.m_y = m_settingsGround.point[2][1];
        energy.m_speedLimit.m_x = m_settingsGround.point[3][0];
        energy.m_speedLimit.m_y = m_settingsGround.point[3][1];
    } else {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        energy.m_accel.m_x = m_settingsAir.point[0][0];
        energy.m_accel.m_y = m_settingsAir.point[0][1];
        energy.m_brake.m_x = m_settingsAir.point[1][0];
        energy.m_brake.m_y = m_settingsAir.point[1][1];
        energy.m_speedTarget.m_x = m_settingsAir.point[2][0];
        energy.m_speedTarget.m_y = m_settingsAir.point[2][1];
        energy.m_speedLimit.m_x = m_settingsAir.point[3][0];
        energy.m_speedLimit.m_y = m_settingsAir.point[3][1];
    }
}

void wnDummyFighter::processFixPosition() {
    Weapon::processFixPosition();
    m_moduleAccesser->getWorkManageModule().getInt(0x10000005);
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    float scale = m_moduleAccesser->getPostureModule().getScale();
    m_moduleAccesser->getEffectModule().setPos(m_unk9E8, &pos);
    Vec3f scaleVec(scale, scale, scale);
    m_moduleAccesser->getEffectModule().setScale(m_unk9E8, &scaleVec);
}
