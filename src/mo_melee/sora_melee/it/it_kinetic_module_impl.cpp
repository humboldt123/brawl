#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_GET_ATTRIBUTE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_UNIQ_HELPERS
#define MT_VEC3F_MUL_INLINE

#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC2F_LENGTH_CONST
#define MT_VEC2F_LENGTH_SQ_CONST
#define MT_VEC3F_SUB_NATIVE_ORDER
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define IT_KINETIC_MODULE_IMPL_FULL
#define IT_KINETIC_ENERGY3F_CLEAR_CHAIN
#define SO_KINETIC_MODULE_IMPL_CTOR_2
#define SO_ANIM_CMD_ARG_LIST_FLOAT // the getter returns a float (as its definition does)

#include <gr/collision/gr_collision.h>
#include <it/item.h>
#include <it/kinetic/it_kinetic_energy.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <new>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <st/stage.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: the item status data keeps the kinetic type of the status in bits 11-18 of its word at +0xC.
struct itStatusData : public soStatusData {
    char unk0[0xC];
    int unkC : 11;
    int m_kineticType : 8;
    int unkC_19 : 13;
};

// HYPOTHESIS: an inline of the ground movement energy in the original (as in emKineticModuleImpl): its outside speed and
// rotation inputs; the zero rotation is still added.
static inline void addGroundMovementOutside(soKineticEnergyGroundMovement* energy, const Vec2f& speed, float rotation) {
    energy->m_outsideSpeed += speed;
    energy->m_rotation += rotation;
}

static inline void addGroundMovementOutside(soKineticEnergyGroundMovement* energy, const Vec3f& move) {
    energy->m_outsideSpeed += Vec2f(move);
    energy->m_rotation += move.m_z;
}

// HYPOTHESIS: inlines of the energies in the original: the horizontal and vertical speed alone.
static inline void setSpeed(itKineticEnergy3f* energy, const Vec2f& speed) {
    energy->m_speed.m_x = speed.m_x;
    energy->m_speed.m_y = speed.m_y;
}

static inline void setSpeed(itKineticEnergyGravity* energy, const Vec2f& speed) {
    energy->m_speed = speed.m_y;
}

// HYPOTHESIS: an inline of the original: speed reflected off the surface with this normal.
static inline float dotProductInline(const Vec2f& a, const Vec2f& b) {
    return a.m_x * b.m_x + a.m_y * b.m_y;
}

static inline Vec2f reflectOffNormal(const Vec2f& speed, const Vec2f& normal) {
    return speed - normal * 2.0f * dotProductInline(normal, speed);
}

static inline void reflectOffNormal(const Vec2f& normal, const Vec2f& speed, Vec2f* out) {
    *out = reflectOffNormal(speed, normal);
}

static inline float atan2Float(float y, float x) {
    return atan2(y, x);
}

static inline float lengthInline(float x, float y, float z) {
    float lengthSquared = z * z + (x * x + y * y);
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

static inline float lengthInline(const Vec3f& v) {
    float x = v.m_x;
    float y = v.m_y;
    float z = v.m_z;
    return lengthInline(x, y, z);
}

itKineticModuleImpl::itKineticModuleImpl(soModuleAccesser* moduleAccesser)
    : soKineticModuleImpl(moduleAccesser, &m_energyManager),
      soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), -1), soAnimCmdEventObserver(-1, static_cast<s8>(0)),
      m_kineticType(-1), m_kineticFlag(0), m_touchFlag(0), m_prevTouchFlag(0), m_prevSituationKind(-1), m_slopeType(static_cast<itParam::SlopeType>(0)),
      m_aiMoveMode(0), m_aiFollowSpeed(0.0f, 0.0f), m_aiFollowAccelLimit(0.0f, 0.0f), m_aiTurnRate(1.0f), m_aiDistanceSpeedRate(0.0f), m_isRotToAiDir(false),
      m_baseRot(0.0f, 0.0f, 0.0f), m_skippedFrames(0), m_maxSkippedFrames(0), m_forceAirFrames(0), m_touchLineId(0xFFFF) {
    addEnergy(&m_rotEnergy, BaseItem::Kinetic::Energy::Id_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Rot);
    addEnergy(&m_moveEnergy, BaseItem::Kinetic::Energy::Id_Outer, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Outer);
    addEnergy(&m_gravityEnergy, BaseItem::Kinetic::Energy::Id_Gravity, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Gravity);
    addEnergy(&m_groundEnergy, BaseItem::Kinetic::Energy::Id_Ground, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground);
    addEnergy(&m_aiMoveEnergy, BaseItem::Kinetic::Energy::Id_AI_Move, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Move);
    addEnergy(&m_aiRotEnergy, BaseItem::Kinetic::Energy::Id_AI_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Rot);
    addEnergy(&m_motionEnergy, BaseItem::Kinetic::Energy::Id_Motion, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Motion);
    addEnergy(&m_stopEnergy, BaseItem::Kinetic::Energy::Id_Stop, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Stop);
    addEnergy(&m_jostleEnergy, BaseItem::Kinetic::Energy::Id_Jostle, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Jostle);
    addEnergy(&m_groundMovementEnergy, BaseItem::Kinetic::Energy::Id_Ground_Movement, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_GROUND), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground_Movement);
    addEnergy(&m_windEnergy, BaseItem::Kinetic::Energy::Id_Wind, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Wind);
    m_touchDownFlags = 0;
    m_touchLineId = 0xFFFF;
}

// HYPOTHESIS: inlines of the energies in the original (the wind energy's virtual init is their out-of-line counterpart):
// every energy back to its default state.
static inline void init(itKineticEnergy3f* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = Vec3f(0.0f, 0.0f, 0.0f);
    energy->m_stableSpeed = energy->m_limit = Vec3f(-1.0f, -1.0f, -1.0f);
    energy->m_isFollowGroundNormal = false;
    energy->m_considerGroundFriction = false;
    energy->m_limitFlags = 0x3F;
}

static inline void init(itKineticEnergy* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = Vec2f(0.0f, 0.0f);
    energy->m_stableSpeed = energy->m_limit = Vec2f(-1.0f, -1.0f);
    energy->m_isFollowGroundNormal = false;
    energy->m_considerGroundFriction = false;
    energy->m_limitFlags = 0x3F;
}

static inline void init(itKineticEnergyGravity* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = 0.0f;
    energy->m_stableSpeed = energy->m_limit = -1.0f;
    energy->m_limitFlags = 0x3F;
}

static inline void init(soKineticEnergyJostle* energy) {
    energy->m_speed = Vec3f(0.0f, 0.0f, 0.0f);
}

static inline void init(soKineticEnergyGroundMovement* energy) {
    energy->m_speed = energy->m_outsideSpeed = Vec2f(0.0f, 0.0f);
    energy->m_outsideRotation = 0.0f;
    energy->m_rotation = 0.0f;
    energy->m_prevGroundAngle = 0.0f;
    energy->m_rotationEnabled = false;
}

void itKineticModuleImpl::activate() {
    soKineticModuleImpl::activate();
    m_kineticType = -1;
    m_kineticFlag.m_mask = 0;
    m_prevTouchFlag = m_touchFlag = 0;
    m_prevSituationKind = -1;
    m_slopeType = static_cast<itParam::SlopeType>(0);
    m_aiMoveMode = 0;
    m_aiFollowSpeed = Vec2f(0.0f, 0.0f);
    m_aiFollowAccelLimit = Vec2f(0.0f, 0.0f);
    m_aiTurnRate = 1.0f;
    m_aiDistanceSpeedRate = 0.0f;
    m_aiDir = Vec2f(0.0f, 0.0f);
    m_isRotToAiDir = false;
    m_baseRot = Vec3f(0.0f, 0.0f, 0.0f);
    init(&m_rotEnergy);
    init(&m_moveEnergy);
    init(&m_gravityEnergy);
    init(&m_groundEnergy);
    init(&m_aiMoveEnergy);
    init(&m_aiRotEnergy);
    init(&m_motionEnergy);
    init(&m_stopEnergy);
    init(&m_jostleEnergy);
    init(&m_groundMovementEnergy);
    m_windEnergy.init();
    m_rotEnergy.resume();
    m_gravityEnergy.resume();
    m_groundEnergy.resume();
    m_aiMoveEnergy.resume();
    m_aiRotEnergy.resume();
    m_motionEnergy.resume();
    m_stopEnergy.resume();
    m_jostleEnergy.resume();
    m_groundMovementEnergy.resume();
    m_windEnergy.resume();
    unableEnergyAll();
    m_touchDownFlags = 0;
    m_touchLineId = 0xFFFF;
    m_maxSkippedFrames = 0;
    m_skippedFrames = 0;
    m_forceAirFrames = 0;
}

void itKineticModuleImpl::setSlopeType(itParam::SlopeType slopeType) {
    m_slopeType = slopeType;
}

void itKineticModuleImpl::changeKinetic(int kineticType, soModuleAccesser* moduleAccesser) {
    int prevType = m_kineticType;
    m_kineticType = kineticType;
    if (kineticType == prevType) {
        return;
    }
    switch (kineticType) {
        case 0:
            initializeNormal(moduleAccesser);
            break;
        case 1:
            initializeHave(moduleAccesser);
            break;
        case 2:
            initializeRolling(moduleAccesser);
            break;
        case 3:
            initializeNormal(moduleAccesser);
            m_groundEnergy.disable();
            m_stopEnergy.disable();
            m_motionEnergy.disable();
            break;
        case -1:
            m_jostleEnergy.disable();
            break;
    }
}

void itKineticModuleImpl::addRotation(const Vec3f* rot, soModuleAccesser* moduleAccesser) {
    Vec3f sum = m_rotEnergy.getRotation() + *rot;
    Vec3f brake(0.02f, 0.02f, 0.02f);
    m_rotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), sum, moduleAccesser);
    m_rotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_rotEnergy.m_brake = brake;
    m_rotEnergy.enable();
}

void itKineticModuleImpl::clearRotation() {
    m_rotEnergy.clearRotSpeed();
}

void itKineticModuleImpl::clearSpeed(bool clearGravity, soModuleAccesser* moduleAccesser) {
    m_moveEnergy.clearSpeed();
    if (clearGravity && m_gravityEnergy.isEnable()) {
        m_gravityEnergy.clearSpeed();
    }
}

void itKineticModuleImpl::addSpeed(const Vec3f* speed, bool addGravity, soModuleAccesser* moduleAccesser) {
    Vec3f sum = m_moveEnergy.getSpeed3f();
    sum.m_x += speed->m_x;
    sum.m_z += speed->m_z;
    if (addGravity && m_gravityEnergy.isEnable()) {
        Vec2f gravity = m_gravityEnergy.getSpeed();
        gravity.m_y += speed->m_y;
        m_gravityEnergy.m_speed = gravity.m_y;
    } else {
        sum.m_y += speed->m_y;
    }
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_speed = sum;
    m_moveEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_brake = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
    m_moveEnergy.m_limit = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_Y), -1.0f);
    m_moveEnergy.enable();
}

void itKineticModuleImpl::addSpeedOutside(soKineticEnergy::OutsideType type, Vec3f* speed) {
    switch (type) {
        case soKineticEnergy::Outside_Movement_Ground: {
            Vec2f outside(0.0f, 0.0f);
            switch (m_moduleAccesser->getSituationModule().getKind()) {
                case Situation_Ground:
                    {
                        Vec2f normal = m_moduleAccesser->getGroundModule().getTouchNormal(8, 0);
                        outside = soKineticUtility::projectionNormalFollow(Vec2f(speed->m_x, 0.0f), normal);
}
                    break;
            }
            if (0.0f != outside.m_x || 0.0f != outside.m_y) {
                addGroundMovementOutside(&m_groundMovementEnergy, outside, 0.0f);
            }
            break;
        }
        case soKineticEnergy::Outside_Wind: {
            BaseItem* item = static_cast<BaseItem*>(&m_moduleAccesser->getStageObject());
            if (!(m_kineticFlag.m_mask & itParam::KINETIC_MASK_NO_WIND) && !(item->getTrait() & itParam::TRAIT_MASK_WEAPON)) {
                Vec2f wind(0.0f, 0.0f);
                Vec2f brake(0.0f, 0.0f);
                switch (m_moduleAccesser->getSituationModule().getKind()) {
                    case 0:
                        wind.m_x = speed->m_x;
                        brake.m_x = item->getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
                        if (brake.m_x < 0.081f) {
                            brake.m_x = 0.081f;
                        }
                        break;
                    case 1:
                        break;
                    case 2:
                    case 3:
                        wind.m_x = speed->m_x;
                        wind.m_y += speed->m_y;
                        brake.m_x = 0.081f;
                        break;
                }
                if (0.0f != wind.m_x || 0.0f != wind.m_y) {
                    m_windEnergy.m_windSpeed += wind;
                    m_windEnergy.m_responseRetention = 0.8f;
                    m_windEnergy.m_brake = brake;
                    m_windEnergy.enable();
                }
            }
            break;
        }
        case soKineticEnergy::Outside_Attack: {
            soModuleAccesser* moduleAccesser = m_moduleAccesser;
            if (!(m_kineticFlag.m_mask & itParam::KINETIC_MASK_NO_OUTSIDE_ATTACK)) {
                addSpeedDamage(speed, moduleAccesser);
            }
            break;
        }
    }
}

void itKineticModuleImpl::addSpeedDamage(const Vec3f* speed, soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f damage(*speed);
    bool isStop;
    bool addGravity = false;
    Vec2f brake(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X), 0.0f);
    Vec2f limit(-1.0f, -1.0f);
    Vec2f stableSpeed(0.0f, 0.0f);
    if (m_kineticFlag.m_mask & itParam::KINETIC_MASK_SANDBAG) {
        isStop = true;
        brake.m_x = 0.0f;
        brake.m_y = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    } else {
        isStop = true;
        addGravity = true;
        brake.m_x = 0.0f;
        brake.m_y = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    }
    if (isStop) {
        if (addGravity && m_gravityEnergy.isEnable()) {
            Vec2f gravity = m_gravityEnergy.getSpeed();
            gravity.m_y += damage.m_y;
            m_gravityEnergy.m_speed = gravity.m_y;
            damage.m_y = 0.0f;
        }
        m_stopEnergy.resetEnergy(-1, m_stopEnergy.getSpeed() + Vec2f(damage), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        m_stopEnergy.m_stableSpeed = Vec2f(0.0f, 0.0f);
        m_stopEnergy.m_brake = brake;
        m_stopEnergy.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_X),
                                  item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_Y));
        m_stopEnergy.enable();
    } else {
        addSpeed(&damage, addGravity, moduleAccesser);
    }
}

void itKineticModuleImpl::setThrowParam(Vec3f* speed, Vec3f* rot, soModuleAccesser* moduleAccesser, bool unk) {
    m_gravityEnergy.enable();
    clearSpeed(unk, moduleAccesser);
    addSpeed(speed, unk, moduleAccesser);
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    if (m_kineticFlag.m_mask & 0x200) {
        u32 createOwner = item->m_createOwnerTaskId;
        if (createOwner == static_cast<u32>(item->getTeamOwnerTaskId())) {
            Vec3f halfRot = *rot * 0.5f;
            addRotation(&halfRot, moduleAccesser);
            goto afterRot;
        }
    }
    addRotation(rot, moduleAccesser);
afterRot:
    if (speed->m_y >= -0.0f) {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        if (m_kineticFlag.m_mask & 0x100) {
            m_forceAirFrames = 3;
        }
    }
}

static inline float fabsInline(float x) {
    return fabs(x);
}
static inline float fabsFloat(double x) {
    double absolute = __fabs(x);
    float magnitude = absolute;
    return magnitude;
}
static inline double fabsDouble(double x) {
    return __fabs(x);
}

void itKineticModuleImpl::characterBound(soModuleAccesser* moduleAccesser, bool isScatter) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec2f speed = getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    clearSpeedAll();
    if (isScatter && fabsInline(speed.m_x) < 0.001f) {
        float a = 0.5f * randf();
        float b = fabsDouble(speed.m_y);
        float c = randaf();
        speed.m_x += c * ((0.2f + b) * (0.5f + a));
    }
    speed.m_x *= -item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Mul);
    speed.m_y = speed.m_y * item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Mul) +
                item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Add_Y);
    item->onPreBound(&speed, itParam::BOUND_MASK_THROW);
    Vec3f bound(speed.m_x, speed.m_y, 0.0f);
    addSpeed(&bound, moduleAccesser);
    moduleAccesser->getWorkManageModule().setInt(0x10, BaseItem::Instance::Work::Int_Bound_Flag);
    item->requestAnimEvent(BaseItem::AnimCmd::Event_Bound);
}

void itKineticModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                  soModuleAccesser* moduleAccesser) {
    changeKinetic(static_cast<const itStatusData*>(statusData)->m_kineticType, moduleAccesser);
}

// The touched surfaces in the ground module's touch flag.
static const u32 Touch_Mask_Wall1 = 0x52;
static const u32 Touch_Mask_Wall2 = 0xA4;
static const u32 Touch_Mask_Ceiling = 0x31;
static const u32 Touch_Mask_Floor = 0xC8;
static const u32 Touch_Mask_Not_Floor = 0xF6;

void itKineticModuleImpl::updateGroundFlag(soModuleAccesser* moduleAccesser, bool isFixPosition) {
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (isFixPosition) {
        work.offFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
        if (m_forceAirFrames != 0) {
            m_forceAirFrames--;
            moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
            moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        }
    }
    m_touchFlag = 0;
    if (m_kineticType == -1) {
        return;
    }
    m_touchFlag = ground.getTouchFlag(0);
    if (m_kineticType == 3) {
        return;
    }
    if (m_slopeType == itParam::Slope_Keep_Angle && m_touchFlag != m_prevTouchFlag && m_touchFlag != 0 && !ground.isAttach(0) &&
        !(m_touchFlag & 8)) {
        if (m_touchFlag & 1) {
            ground.attach(1, 0);
        } else if (m_touchFlag & 2) {
            ground.attach(2, 0);
        } else if (m_touchFlag & 4) {
            ground.attach(4, 0);
        }
    }
    if (!isFixPosition) {
        return;
    }
    u32 boundFlag = static_cast<BaseItem*>(&moduleAccesser->getStageObject())->getParam(itValueAccesser::Specialized_Param_Int_Bound_Flag);
    if (m_touchFlag != 0 && m_touchFlag != m_prevTouchFlag && m_slopeType != itParam::Slope_Keep_Angle &&
        (boundFlag & (itParam::BOUND_MASK_FLOOR | itParam::BOUND_MASK_WALL | itParam::BOUND_MASK_CEILING))) {
        Vec2f speed = m_moveEnergy.getSpeed();
        if (!(m_prevTouchFlag & 8)) {
            speed += m_gravityEnergy.getSpeed();
        }
        if (m_stopEnergy.isEnable()) {
            speed += m_stopEnergy.getSpeed();
        }
        if (m_groundEnergy.isEnable()) {
            speed += m_groundEnergy.getSpeed();
        }
        Vec2f boundSpeed = speed;
        u32 boundMask = reflectSpeedBound(moduleAccesser, &boundSpeed, boundFlag, m_kineticType == 2);
        if (boundMask != 0) {
            // Leaving a wall without touching anything else new is no bound.
            bool isWallLeft = (m_prevTouchFlag & 6) && !(m_touchFlag & 6);
            bool isOnlyWallLeft = isWallLeft && (m_prevTouchFlag & ~6) == (m_touchFlag & ~6);
            if (!isOnlyWallLeft) {
                if (speed.length() > 0.01f) {
                    int seId = work.getInt(BaseItem::Instance::Work::Int_SE_Bound_Id);
                    if (seId != 0) {
                        moduleAccesser->getSoundModule().playSE(static_cast<SndID>(seId), false, false, 0);
                    }
                }
                if (boundSpeed.length() > 0.01f && (!(boundMask & itParam::BOUND_MASK_FLOOR) || boundSpeed.m_y > 0.0f) &&
                    m_slopeType != itParam::Slope_Keep_Angle) {
                    work.onFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
                    moduleAccesser->getSituationModule().setKind(Situation_Air, false);
                }
            }
        }
    }
}

#define IT_KINETIC_UPDATE_ENERGY(energy)                \
    if (energy.isEnable() && !energy.isSuspend()) {     \
        energy.updateEnergy(moduleAccesser);            \
    }
#define IT_KINETIC_UPDATE_ENERGY_RATE(energy)           \
    if (energy.isEnable() && !energy.isSuspend()) {     \
        energy.updateEnergy(moduleAccesser, rate);      \
    }

void itKineticModuleImpl::updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag attr) {
    int situationKind = moduleAccesser->getSituationModule().getKind();
    if (m_kineticType == -1) {
        if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
            m_prevSituationKind = situationKind;
            m_prevTouchFlag = m_touchFlag;
        }
        return;
    }
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        bool isJostle = false;
        if (work.isFlag(BaseItem::Instance::Work::Flag_Disable_Jostle) && m_kineticType != 1) {
            isJostle = true;
        }
        if (isJostle != m_jostleEnergy.isEnable()) {
            if (isJostle) {
                m_jostleEnergy.enable();
            } else {
                m_jostleEnergy.disable();
            }
        }
        if (situationKind == Situation_Air && work.isFlag(BaseItem::Instance::Work::Flag_Apply_World_Move) && g_Stage != NULL &&
            g_Stage->isBamperVector() && !moduleAccesser->getGroundModule().isAttach(0)) {
            Vec3f move(0.0f, 0.0f, 0.0f);
            g_Stage->getBamperVector(&move);
            addGroundMovementOutside(&m_groundMovementEnergy, Vec3f(move.m_x, move.m_y, 0.0f));
        }
        if (m_kineticType == 3 && (m_touchDownFlags & 1) && static_cast<u32>(m_touchLineId) != 0xFFFF) {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            Vec2f lineMove(0.0f, 0.0f);
            grCollision::calcLineVector(m_touchLineId, Vec2f(pos), &lineMove);
            addGroundMovementOutside(&m_groundMovementEnergy, Vec3f(lineMove.m_x, lineMove.m_y, 0.0f));
        }
        IT_KINETIC_UPDATE_ENERGY(m_jostleEnergy)
        IT_KINETIC_UPDATE_ENERGY(m_windEnergy)
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        IT_KINETIC_UPDATE_ENERGY(m_groundMovementEnergy)
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        float rate = 1.0f;
        if (m_touchFlag == m_prevTouchFlag && m_skippedFrames < m_maxSkippedFrames) {
            m_skippedFrames++;
            if (m_skippedFrames < m_maxSkippedFrames) {
                return;
            }
        }
        if (m_skippedFrames != 0) {
            rate = m_skippedFrames;
            m_skippedFrames = 0;
        }
        updateGroundFlag(moduleAccesser, false);
        BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
        float brakeX;
        if (situationKind == Situation_Ground) {
            brakeX = item.getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
            if (item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel) > 0.00001f) {
                brakeX += item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
            }
        } else {
            brakeX = item.getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X);
        }
        m_moveEnergy.m_brake = Vec3f(brakeX, item.getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
        switch (m_kineticType) {
            case 0:
                updateNormal(moduleAccesser);
                break;
            case 1: {
                soPostureModule& posture = moduleAccesser->getPostureModule();
                if (moduleAccesser->getLinkModule().isModelConstraint()) {
                    posture.setPos(&moduleAccesser->getLinkModule().getModelConstraintTargetNodePosition());
                }
                break;
            }
            case 2:
                updateRolling(moduleAccesser);
                break;
            case 3:
                break;
        }
        item.onUpdateKinetic();
        updateEnergyMotion(moduleAccesser);
        updateAi(moduleAccesser);
        if (item.getTrait() & 0x4000000) {
            Vec2f speed = getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
            if (speed.length() > 0.01f) {
                soPostureModule& posture = moduleAccesser->getPostureModule();
                speed.normalize();
                Vec3f rot(0.0f, -90.0f, 0.0f);
                Vec3fAdd(&rot, &rot, &m_baseRot);
                rot.m_z += 57.29578f * atan2Float(speed.m_y, speed.m_x);
                if (posture.getLr() < 0.0f) {
                    rot.m_z += 180.0f;
                }
                posture.setRot(&rot, 0);
            }
        }
        IT_KINETIC_UPDATE_ENERGY_RATE(m_rotEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_moveEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_gravityEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_groundEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_aiMoveEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_aiRotEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_motionEnergy)
        IT_KINETIC_UPDATE_ENERGY_RATE(m_stopEnergy)
        if (((m_touchFlag & 8) || (m_touchDownFlags & 1)) && !work.isFlag(BaseItem::Instance::Work::Flag_Reflect_Ground)) {
            Vec2f gravity = m_gravityEnergy.getSpeed();
            if (gravity.m_y < 0.0f) {
                gravity.m_y = 0.0f;
                m_gravityEnergy.m_speed = gravity.m_y;
            }
        }
        m_prevTouchFlag = m_touchFlag;
        m_prevSituationKind = situationKind;
    }
}

void itKineticModuleImpl::updateAi(soModuleAccesser* moduleAccesser) {
    if (m_aiMoveMode == 0) {
        return;
    }
    if (m_kineticType == 1) {
        return;
    }
    BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    if (m_aiMoveMode == 0) {
        return;
    }
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    Vec2f pos;
    pos.m_x = posture.getPos().m_x;
    pos.m_y = posture.getPos().m_y;
    Vec2f target;
    target.m_x = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_X);
    target.m_y = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_Y);
    Vec2f prevDir = m_aiDir;
    float prevDirLength = prevDir.length();
    if (prevDirLength > 0.0f) {
        prevDir.normalize();
    }
    float speed = m_aiMoveEnergy.getSpeed().length();
    float accel = m_aiMoveEnergy.m_accel.length();
    Vec2f dir = target - pos;
    float distance = dir.length();
    if (distance > 0.0f) {
        dir.normalize();
    }
    bool isNear = distance < 2.0f * (speed + accel);
    if (m_aiDistanceSpeedRate > 0.0f) {
        float limit = m_aiMoveEnergy.m_limit.length();
        speed = distance * m_aiDistanceSpeedRate;
        if (speed > limit) {
            speed = limit;
        }
    }
    item.onUpdateAiDir(&dir, &prevDir, &pos, &target);
    float dirLength = dir.length();
    float turnRate = m_aiTurnRate;
    if (turnRate < 1.0f && dirLength > 0.0f && prevDirLength > 0.0f) {
        if (m_aiDistanceSpeedRate > 0.0f && dirLength < 10.0f * speed) {
            turnRate = 1.0f;
        }
        float prevAngle = atan2Float(prevDir.m_y, prevDir.m_x);
        float turn = atan2Float(dir.m_y, dir.m_x) - prevAngle;
        if (turn > 3.1415927f) {
            turn += -6.2831855f;
        } else if (turn < -3.1415927f) {
            turn += 6.2831855f;
        }
        mtSinCosf(prevAngle + turn * turnRate, &dir.m_y, &dir.m_x);
    }
    m_aiDir = dir;
    work.setFlag(isNear, BaseItem::Status::Work::Flag_Near_Target);
    item.onUpdateAiMove(&dir, &pos, &target);
    if (m_aiMoveMode != 6) {
        if (m_aiMoveMode == 4) {
            float followAccel = m_aiFollowAccelLimit.m_x;
            float followLimit = m_aiFollowAccelLimit.m_y;
            if (pos.m_x - target.m_x < 0.0f) {
                m_aiFollowSpeed.m_x += followAccel;
            }
            if (pos.m_x - target.m_x > 0.0f) {
                m_aiFollowSpeed.m_x -= followAccel;
            }
            if (pos.m_y - target.m_y < 0.0f) {
                m_aiFollowSpeed.m_y += followAccel;
            }
            if (pos.m_y - target.m_y > 0.0f) {
                m_aiFollowSpeed.m_y -= followAccel;
            }
            if (m_aiFollowSpeed.m_x < -followLimit) {
                m_aiFollowSpeed.m_x = -followLimit;
            }
            if (m_aiFollowSpeed.m_x > followLimit) {
                m_aiFollowSpeed.m_x = followLimit;
            }
            if (m_aiFollowSpeed.m_y < -followLimit) {
                m_aiFollowSpeed.m_y = -followLimit;
            }
            if (m_aiFollowSpeed.m_y > followLimit) {
                m_aiFollowSpeed.m_y = followLimit;
            }
            m_aiMoveEnergy.enable();
            m_aiMoveEnergy.m_speed = m_aiFollowSpeed;
        } else if (m_aiMoveMode == 3 && isNear) {
            posture.setPos(&Vec3f(target.m_x, target.m_y, posture.getPos().m_z));
            m_aiMoveEnergy.disable();
        } else if (m_aiMoveMode == 2 && isNear) {
            m_aiMoveMode = 0;
        } else if (dirLength > 0.0f) {
            m_aiMoveEnergy.enable();
            m_aiMoveEnergy.m_accel = dir * accel;
            if (!(m_kineticFlag.m_mask & 0x80)) {
                m_aiMoveEnergy.m_speed = dir * speed;
            }
        }
    }
    if (m_isRotToAiDir && dirLength > 0.0f) {
        Vec3f rot(0.0f, -90.0f, 0.0f);
        Vec3fAdd(&rot, &rot, &m_baseRot);
        rot.m_z += 57.29578f * atan2Float(dir.m_y, dir.m_x) - 90.0f;
        posture.setRot(&rot, 0);
    }
}

void itKineticModuleImpl::updateEnergyMotion(soModuleAccesser* moduleAccesser) {
    soMotionModule& motion = moduleAccesser->getMotionModule();
    if (motion.isTransMove()) {
        motion.updateTransMoveSpeed();
        Vec3f trans = motion.getTransMoveSpeed();
        if (0.0f != moduleAccesser->getPostureModule().getLr() && !(m_kineticFlag.m_mask & 0x20)) {
            if (m_kineticFlag.m_mask & 0x40) {
                trans.m_z *= moduleAccesser->getPostureModule().getLr();
            } else {
                float x = trans.m_x;
                trans.m_x = trans.m_z * moduleAccesser->getPostureModule().getLr();
                trans.m_z = x * -moduleAccesser->getPostureModule().getLr();
            }
        }
        m_motionEnergy.m_accel = trans - m_motionEnergy.getSpeed3f();
        m_motionEnergy.enable();
    } else {
        m_motionEnergy.disable();
    }
}

void itKineticModuleImpl::initializeNormal(soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f speed(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    if (lengthInline(rot.m_x, rot.m_y, rot.m_z) >= 0.5f) {
        Vec3f sum(m_rotEnergy.getSpeed(), 0.0f);
        Vec3f brake(0.02f, 0.02f, 0.02f);
        m_rotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), sum, moduleAccesser);
        m_rotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
        m_rotEnergy.m_brake = brake;
        m_rotEnergy.enable();
    }
    Vec3f move(speed.m_x, 0.0f, 0.0f);
    Vec3f moveSpeed = m_moveEnergy.getSpeed3f();
    Vec3fAdd(&move, &move, &moveSpeed);
    Vec3fScale(&move, &move, item->getParam(itValueAccesser::Specialized_Param_Float_Throw_Speed_Mul));
    { // MATCH-ONLY: the original stores an unused zero vector here (probably an inline's rotation argument)
        Vec3f rot(0.0f, 0.0f, 0.0f);
        m_moveEnergy.m_speed = move;
    }
    m_moveEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_brake = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
    m_moveEnergy.m_limit = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_Y), -1.0f);
    m_moveEnergy.enable();
    Vec2f gravity = m_gravityEnergy.getSpeed();
    gravity.m_y += speed.m_y;
    m_gravityEnergy.resetEnergy(-1, gravity, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_gravityEnergy.m_accel = -item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    m_gravityEnergy.m_limit = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel_Max);
    m_gravityEnergy.m_limitFlags = itKineticEnergy::Limit_PlusX | itKineticEnergy::Limit_MinusX | itKineticEnergy::Limit_MinusY;
    m_gravityEnergy.enable();
    { // MATCH-ONLY: as above
        Vec3f rot(0.0f, 0.0f, 0.0f);
        m_motionEnergy.m_speed = Vec3f(0.0f, 0.0f, 0.0f);
    }
    m_motionEnergy.enable();
    if (m_kineticFlag.m_mask & itParam::KINETIC_MASK_SANDBAG) {
        m_stopEnergy.resetEnergy(-1, Vec2f(Vec3f(0.0f, 0.0f, 0.0f)), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        m_stopEnergy.enable();
    }
    m_groundEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_groundEnergy.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X), 1.0f);
    m_groundEnergy.disable();
    m_groundMovementEnergy.enable();
}

float itKineticModuleImpl::getSlopeAngle(soModuleAccesser* moduleAccesser, int attribute) {
    if (m_touchFlag != 0) {
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(attribute, 0);
        float angle = 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f)) + -90.0f;
        if (normal.m_y < 0.0f) {
            angle = 180.0f - angle;
        }
        return angle;
    }
    return 0.0f;
}

// HYPOTHESIS: an inline of the original: the angle in degrees brought into 0..360.
static inline float clampDegValue(float degree) {
    float result = fmod(degree, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

// HYPOTHESIS: the map calls it Vec3f::interporateRot (static or not is unknown, so it is not a member yet): the rotation (in degrees) turned toward another one the short way round.
extern "C" Vec3f fn_27_2B71EC(Vec3f* from, Vec3f* to, float rate) {
    float x = clampDegValue(from->m_x);
    float y = clampDegValue(from->m_y);
    float z = clampDegValue(from->m_z);
    Vec3f fromDegree(x, y, z);
    x = clampDegValue(to->m_x);
    y = clampDegValue(to->m_y);
    z = clampDegValue(to->m_z);
    Vec3f toDegree(x, y, z);
    Vec3f diff = toDegree - fromDegree;
    if (diff.m_x > 180.0f) {
        diff.m_x -= 360.0f;
    } else if (diff.m_x < -180.0f) {
        diff.m_x += 360.0f;
    }
    if (diff.m_y > 180.0f) {
        diff.m_y -= 360.0f;
    } else if (diff.m_y < -180.0f) {
        diff.m_y += 360.0f;
    }
    if (diff.m_z > 180.0f) {
        diff.m_z -= 360.0f;
    } else if (diff.m_z < -180.0f) {
        diff.m_z += 360.0f;
    }
    return diff * rate + *from;
}

void itKineticModuleImpl::updateNormal(soModuleAccesser* moduleAccesser) {
    BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    int situationKind = moduleAccesser->getSituationModule().getKind();
    if (m_touchFlag != m_prevTouchFlag) {
        if (m_touchFlag != 0) {
            u32 boundFlag = item.getParam(itValueAccesser::Specialized_Param_Int_Bound_Flag);
            if (m_slopeType != itParam::Slope_Keep_Angle &&
                (boundFlag & (itParam::BOUND_MASK_FLOOR | itParam::BOUND_MASK_WALL | itParam::BOUND_MASK_CEILING))) {
                Vec2f speed(0.0f, 0.0f);
                if (m_kineticFlag.m_mask & 1) {
                    speed = m_aiMoveEnergy.getSpeed();
                } else {
                    speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
                    if (m_stopEnergy.isEnable()) {
                        speed += m_stopEnergy.getSpeed();
                    }
                    if (m_groundEnergy.isEnable()) {
                        speed += m_groundEnergy.getSpeed();
                    }
                }
                u32 boundMask = reflectSpeedBound(moduleAccesser, &speed, boundFlag, false);
                if (boundMask != 0) {
                    bool isBound = speed.length() > 0.01f && (!(boundMask & itParam::BOUND_MASK_FLOOR) || speed.m_y > 0.0f);
                    item.onPreBound(&speed, boundMask);
                    if (m_kineticFlag.m_mask & 1) {
                        Vec2f aiSpeed = m_aiMoveEnergy.getSpeed();
                        Vec2f aiAccel = m_aiMoveEnergy.m_accel;
                        reflectSpeedBound(moduleAccesser, &aiSpeed, boundFlag, false);
                        reflectSpeedBound(moduleAccesser, &aiAccel, boundFlag, false);
                        m_aiMoveEnergy.m_speed = aiSpeed;
                        m_aiMoveEnergy.m_accel = aiAccel;
                    } else {
                        if (m_groundEnergy.isEnable()) {
                            m_groundEnergy.clearSpeed();
                        }
                        if (m_stopEnergy.isEnable()) {
                            m_stopEnergy.m_speed = Vec2f(speed.m_x, 0.0f);
                            if (m_kineticFlag.m_mask & itParam::KINETIC_MASK_SANDBAG) {
                                m_stopEnergy.m_speed = Vec2f(speed.m_x, speed.m_y);
                                speed.m_y = 0.0f;
                            } else {
                                m_stopEnergy.m_speed = Vec2f(speed.m_x, 0.0f);
                            }
                            setSpeed(&m_moveEnergy, Vec2f(0.0f, 0.0f));
                        } else {
                            setSpeed(&m_moveEnergy, Vec2f(speed.m_x, 0.0f));
                        }
                        setSpeed(&m_gravityEnergy, Vec2f(0.0f, speed.m_y));
                    }
                    if (!(boundMask & (itParam::BOUND_MASK_WALL | itParam::BOUND_MASK_CEILING)) &&
                        speed.m_y > 0.2f * fabsInline(speed.m_x)) {
                        m_rotEnergy.m_speed = m_rotEnergy.getRotation() * -1.0f;
                    }
                    if (isBound) {
                        work.setInt(boundMask, BaseItem::Instance::Work::Int_Bound_Flag);
                        item.requestAnimEvent(BaseItem::AnimCmd::Event_Bound);
                    }
                }
            }
        } else if (m_groundEnergy.isEnable()) {
            m_groundEnergy.disable();
            if (m_moveEnergy.isEnable()) {
                setSpeed(&m_moveEnergy, m_moveEnergy.getSpeed() + Vec2f(m_groundEnergy.getSpeed().m_x, 0.0f));
                m_groundEnergy.clearSpeed();
            }
        }
    }
    if (m_prevSituationKind != situationKind && situationKind == Situation_Ground) {
        bool isClearRot = true;
        if (m_kineticFlag.m_mask & 4) {
            m_rotEnergy.m_brake = Vec3f(0.0f, 0.0f, 0.0f);
            isClearRot = false;
        }
        if (isClearRot) {
            m_rotEnergy.clearRotSpeed();
        }
    }
    if (m_slopeType == itParam::Slope_Keep_Angle) {
        if (m_touchFlag != 0) {
            Vec2f normal;
            if (ground.isAttach(0)) {
                normal = ground.getAttachNormal(0);
            } else {
                normal = ground.getTouchNormal(m_touchFlag, 0);
            }
            float angle = 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f)) + -90.0f;
            if (normal.m_y < 0.0f) {
                angle = 180.0f - angle;
            }
            Vec3f rot(0.0f, 0.0f, angle);
            Vec3fAdd(&rot, &rot, &m_baseRot);
            posture.setRot(&rot, 0);
            for (int i = 0; i < static_cast<int>(m_kineticEnergyInstanceManager->size()); i++) {
                if (i != BaseItem::Kinetic::Energy::Id_Ground_Movement) {
                    soKineticEnergy* energy = m_kineticEnergyInstanceManager->atIndex(i);
                    if (energy != NULL) {
                        energy->disable();
                        energy->clearSpeed();
                    }
                }
            }
        } else {
            m_gravityEnergy.enable();
        }
    } else if (m_touchFlag & 8) {
        Vec2f normal;
        normal = ground.getTouchNormal(8, 0);
        if (normal.lengthSq() < 0.00001f) {
            normal.m_x = 0.0f;
            normal.m_y = 1.0f;
        }
        float angle = 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f)) + -90.0f;
        if (item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel) > 0.00001f) {
            if (situationKind == Situation_Ground) {
                if (!m_groundEnergy.isEnable()) {
                    m_groundEnergy.enable();
                }
                if (m_stopEnergy.isEnable()) {
                    m_groundEnergy.m_speed = m_groundEnergy.getSpeed() + Vec2f(m_stopEnergy.getSpeed().m_x, 0.0f);
                    m_stopEnergy.clearSpeed();
                    m_stopEnergy.disable();
                }
                if (m_moveEnergy.isEnable()) {
                    m_groundEnergy.m_speed = m_groundEnergy.getSpeed() + Vec2f(m_moveEnergy.getSpeed().m_x, 0.0f);
                    setSpeed(&m_moveEnergy, Vec2f(0.0f, 0.0f));
                }
            }
            if (situationKind == Situation_Ground && fabsInline(angle) > 8.0f && m_slopeType != itParam::Slope_Keep_Angle) {
                Vec2f accel(normal.m_x, -normal.m_y);
                accel *= 0.05f * item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel);
                float brake = item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
                if (!m_groundEnergy.isEnable()) {
                    m_groundEnergy.enable();
                }
                m_groundEnergy.m_accel = Vec2f(accel.m_x, 0.0f);
                m_groundEnergy.m_brake = Vec2f(brake, brake);
            } else {
                float brake = item.getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
                m_groundEnergy.m_accel = m_groundEnergy.m_accel * 0.7f;
                m_groundEnergy.m_brake = Vec2f(brake, brake);
            }
        }
        if (!work.isFlag(BaseItem::Instance::Work::Flag_Reflect_Ground)) {
            switch (m_slopeType) {
                case itParam::Slope_Slant:
                case itParam::Slope_Slant_Smooth: {
                    Vec3f prevRot;
                    prevRot = posture.getRot(0);
                    Vec3f rot;
                    rot = m_baseRot;
                    if (fabsInline(m_baseRot.m_y) < 0.01f) {
                        rot.m_y = prevRot.m_y;
                    }
                    rot.m_z += angle;
                    if (m_slopeType == itParam::Slope_Slant_Smooth) {
                        Vec3f smoothRot = fn_27_2B71EC(&prevRot, &rot, 0.3f);
                        posture.setRot(&smoothRot, 0);
                    } else {
                        posture.setRot(&rot, 0);
                        posture.fixRot();
                    }
                    break;
                }
                case itParam::Slope_Up:
                    posture.setRot(&m_baseRot, 0);
                    posture.fixRot();
                    break;
                case itParam::Slope_Slant_Keep_Y_Rot: {
                    // Lying on its side the item tips over a fifth and ten degrees per frame.
                    Vec3f diff = posture.getRot(0) - m_baseRot;
                    float radian = 0.017453292f * diff.m_z;
                    Vec2f dir(0.0f, 0.0f);
                    mtSinCosf(radian, &dir.m_y, &dir.m_x);
                    float rotZ = 57.29578f * dir.angle(&Vec2f(1.0f, 0.0f)) - 0.01f;
                    float newRotZ = 0.0f;
                    bool isTip = false;
                    if (rotZ > 90.0f && rotZ < 180.0f) {
                        isTip = true;
                        newRotZ = rotZ - 0.2f * rotZ - 10.0f;
                        if (newRotZ < 0.0f) {
                            newRotZ = 0.0f;
                        }
                    } else if (rotZ < -90.0f && rotZ > -180.0f) {
                        isTip = true;
                        newRotZ = 10.0f + (rotZ - 0.2f * rotZ);
                        if (newRotZ > 0.0f) {
                            newRotZ = 0.0f;
                        }
                    }
                    if (isTip) {
                        diff.m_z = newRotZ + 0.01f;
                        posture.setRot(&(diff + m_baseRot), 0);
                        posture.fixRot();
                    }
                    break;
                }
            }
        }
    }
}

u32 itKineticModuleImpl::reflectSpeedBound(soModuleAccesser* moduleAccesser, Vec2f* speed, itParam::BoundMask boundFlag, bool isRolling) {
    BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    u32 result = 0;
    if (m_touchFlag != 0) {
        u32 touch = 0;
        if (speed->m_y <= 0.0f && (m_touchFlag & Touch_Mask_Floor)) {
            touch = m_touchFlag & Touch_Mask_Floor;
        } else if (speed->m_y > 0.0f && (m_touchFlag & Touch_Mask_Ceiling)) {
            touch = m_touchFlag & Touch_Mask_Ceiling;
        }
        if (speed->m_x < 0.0f && (m_touchFlag & Touch_Mask_Wall1)) {
            touch |= m_touchFlag & Touch_Mask_Wall1;
        } else if (speed->m_x > 0.0f && (m_touchFlag & Touch_Mask_Wall2)) {
            touch |= m_touchFlag & Touch_Mask_Wall2;
        }
        u32 normalMask = touch;
        if ((touch & 8) && item.getEmbeddedModuleAccesser().getSituationModule().getKind() == Situation_Ground &&
            (touch & Touch_Mask_Not_Floor)) {
            normalMask = touch & ~8;
        }
        if (normalMask == 0) {
            return 0;
        }
        Vec2f normal(moduleAccesser->getGroundModule().getTouchNormal(normalMask, 0));
        Vec2f reflect;
        reflect = *speed - normal * 2.0f * dotProductInline(normal, *speed);
        if ((touch & Touch_Mask_Floor) && (boundFlag & itParam::BOUND_MASK_FLOOR)) {
            result |= itParam::BOUND_MASK_FLOOR;
            reflect.m_x *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_X);
            reflect.m_y *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_Y);
            if (isRolling && (m_touchFlag & 6) &&
                fabsFloat(reflect.m_x) < 0.4f * item.getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                reflect.m_x = 0.0f;
            }
            if ((m_kineticFlag.m_mask & 0x100) || isRolling) {
                if (fabsFloat(reflect.m_y) < item.getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                    reflect.m_y = 0.0f;
                }
            } else if (reflect.m_y > 0.0f &&
                       reflect.length() < item.getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                reflect.m_y = 0.0f;
            }
            if (reflect.m_y < 0.0f) {
                reflect.m_y = -reflect.m_y;
            }
            *speed = reflect;
        } else if ((touch & Touch_Mask_Not_Floor) && (boundFlag & itParam::BOUND_MASK_WALL)) {
            result |= itParam::BOUND_MASK_WALL;
            reflect.m_x *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Wall_Mul_X);
            reflect.m_y *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Wall_Mul_Y);
            float speedX = fabsFloat(reflect.m_x);
            if (m_touchFlag & Touch_Mask_Wall2) {
                reflect.m_x = -speedX;
            } else if (m_touchFlag & Touch_Mask_Wall1) {
                reflect.m_x = speedX;
            }
            *speed = reflect;
        } else if ((touch & Touch_Mask_Ceiling) && (boundFlag & itParam::BOUND_MASK_CEILING)) {
            result |= itParam::BOUND_MASK_CEILING;
            reflect.m_x *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Ceiling_Mul_X);
            reflect.m_y *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Ceiling_Mul_Y);
            *speed = reflect;
        }
    }
    return result;
}

void itKineticModuleImpl::initializeHave(soModuleAccesser* moduleAccesser) {
    m_moveEnergy.disable();
    m_gravityEnergy.disable();
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    m_groundEnergy.clearSpeed();
    m_groundEnergy.disable();
    m_aiMoveEnergy.clearSpeed();
    m_aiMoveEnergy.disable();
    m_aiRotEnergy.clearRotSpeed();
    m_aiRotEnergy.disable();
    m_motionEnergy.clearSpeed();
    m_stopEnergy.clearSpeed();
    m_stopEnergy.disable();
    m_groundMovementEnergy.clearSpeed();
    m_groundMovementEnergy.disable();
    m_windEnergy.clearSpeed();
    m_windEnergy.disable();
}

void itKineticModuleImpl::initializeRolling(soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    moduleAccesser->getSituationModule().getKind();
    Vec3f speed(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    speed.m_x += m_groundEnergy.getSpeed().m_x;
    m_groundEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_groundEnergy.m_limit = Vec2f(5.0f, 1.0f);
    m_groundEnergy.m_speed = Vec2f(speed.m_x, 0.0f);
    m_groundEnergy.enable();
    Vec2f gravity = m_gravityEnergy.getSpeed();
    gravity.m_y += speed.m_y;
    m_gravityEnergy.resetEnergy(-1, gravity, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_gravityEnergy.m_accel = -item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    m_gravityEnergy.m_limit = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel_Max);
    m_gravityEnergy.m_limitFlags = itKineticEnergy::Limit_PlusX | itKineticEnergy::Limit_MinusX | itKineticEnergy::Limit_MinusY;
    m_gravityEnergy.enable();
    m_groundMovementEnergy.enable();
}

void itKineticModuleImpl::updateRolling(soModuleAccesser* moduleAccesser) {
    BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    bool isRoll = false;
    bool isReaction = work.isFlag(BaseItem::Instance::Work::Flag_Reaction);
    bool isOnGround = (m_touchFlag & 8) != 0;
    Vec2f normal(0.0f, 1.0f);
    float angle = 0.0f;
    if (isOnGround) {
        normal = moduleAccesser->getGroundModule().getTouchNormal(8, 0);
        angle = 57.29578f * Vec2f(0.0f, 1.0f).angle(&normal);
    }
    if (m_touchFlag != m_prevTouchFlag) {
        u32 boundFlag = item.getParam(itValueAccesser::Specialized_Param_Int_Bound_Flag);
        if (m_touchFlag != 0) {
            if (m_slopeType != itParam::Slope_Keep_Angle &&
                (boundFlag & (itParam::BOUND_MASK_FLOOR | itParam::BOUND_MASK_WALL | itParam::BOUND_MASK_CEILING))) {
                Vec2f speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
                if (m_stopEnergy.isEnable()) {
                    speed += m_stopEnergy.getSpeed();
                }
                if (m_groundEnergy.isEnable()) {
                    speed += m_groundEnergy.getSpeed();
                }
                u32 boundMask = reflectSpeedBound(moduleAccesser, &speed, boundFlag, true);
                if (boundMask != 0) {
                    if (moduleAccesser->getSituationModule().getKind() == Situation_Ground) {
                        m_groundEnergy.m_speed = Vec2f(speed.m_x, 0.0f);
                        speed.m_x = 0.0f;
                    } else if (m_groundEnergy.isEnable()) {
                        m_groundEnergy.clearSpeed();
                    }
                    if (m_stopEnergy.isEnable()) {
                        m_stopEnergy.m_speed = Vec2f(speed.m_x, 0.0f);
                        setSpeed(&m_moveEnergy, Vec2f(0.0f, 0.0f));
                    } else {
                        setSpeed(&m_moveEnergy, Vec2f(speed.m_x, 0.0f));
                    }
                    if (m_gravityEnergy.isEnable()) {
                        setSpeed(&m_gravityEnergy, Vec2f(0.0f, speed.m_y));
                    } else {
                        setSpeed(&m_moveEnergy, Vec2f(0.0f, speed.m_y));
                    }
                    if (speed.length() > 0.01f && (!(boundMask & itParam::BOUND_MASK_FLOOR) || speed.m_y > 0.0f)) {
                        if (boundMask & itParam::BOUND_MASK_WALL) {
                            m_rotEnergy.m_speed = m_rotEnergy.getRotation() * -1.0f;
                        }
                        work.setInt(boundMask, BaseItem::Instance::Work::Int_Bound_Flag);
                        item.requestAnimEvent(BaseItem::AnimCmd::Event_Bound);
                    }
                }
                if (isReaction) {
                    isRoll = true;
                }
            }
            float rotBrake = 2.5f + 0.05f * lengthInline(m_rotEnergy.getRotation());
            Vec3f brake(rotBrake, rotBrake, rotBrake);
            m_rotEnergy.m_brake = brake;
        } else {
            Vec3f brake(0.0f, 0.0f, 0.02f);
            m_rotEnergy.m_brake = brake;
        }
    }
    Vec2f groundSpeed = m_groundEnergy.getSpeed();
    float speedX = groundSpeed.m_x;
    if (m_moveEnergy.isEnable()) {
        speedX += m_moveEnergy.getSpeed().m_x;
    }
    if (m_stopEnergy.isEnable()) {
        speedX += m_stopEnergy.getSpeed().m_x;
    }
    if (m_groundEnergy.isEnable()) {
        speedX += m_groundEnergy.getSpeed().m_x;
    }
    if (isOnGround) {
        if (angle > 5.0f) {
            isRoll = true;
        } else if (isReaction && fabsInline(speedX) > 0.1f) {
            isRoll = true;
        }
    }
    if (isReaction) {
        isRoll = true;
    }
    if (isOnGround) {
        Vec2f accel(normal.m_x * item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel), 0.0f);
        if (m_touchFlag & 2) {
            if (groundSpeed.m_x < 0.0f) {
                groundSpeed.m_x = 0.0f;
            }
            if (speedX < 0.0f) {
                speedX = 0.0f;
            }
        } else if (m_touchFlag & 4) {
            if (groundSpeed.m_x > 0.0f) {
                groundSpeed.m_x = 0.0f;
            }
            if (speedX > 0.0f) {
                speedX = 0.0f;
            }
        }
        float rotBrake = item.getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
        Vec2f brake(rotBrake, rotBrake);
        m_groundEnergy.enable();
        m_groundEnergy.m_accel = accel;
        m_groundEnergy.m_limit = Vec2f(item.getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X), 1.0f);
        m_groundEnergy.m_stableSpeed = Vec2f(0.0f, 0.0f);
        m_groundEnergy.m_brake = brake;
        m_groundEnergy.m_speed = groundSpeed;
    } else if (m_groundEnergy.isEnable()) {
        setSpeed(&m_moveEnergy, m_moveEnergy.getSpeed() + m_groundEnergy.getSpeed());
        m_groundEnergy.clearSpeed();
        m_groundEnergy.m_accel = Vec2f(0.0f, 0.0f);
        m_groundEnergy.disable();
    }
    if (isRoll) {
        moduleAccesser->getWorkManageModule().onFlag(BaseItem::Instance::Work::Flag_Reaction);
        Vec3f prevRot = posture.getRot(0);
        Vec3f target(m_baseRot);
        target.m_z += prevRot.m_z;
        Vec3f rot(0.0f, 0.0f, 0.0f);
        prevRot.slerp(&target, &rot, 0.1f);
        rot.m_z -= 10.0f * speedX;
        posture.setRot(&rot, 0);
    } else {
        Vec3f prevRot = posture.getRot(0);
        Vec3f target(0.0f, 0.0f, prevRot.m_z);
        if (m_slopeType == itParam::Slope_Slant || m_slopeType == itParam::Slope_Slant_Smooth) {
            target.m_z = angle;
        } else {
            target.m_z = 0.0f;
        }
        Vec3f rot(0.0f, 0.0f, 0.0f);
        prevRot.slerp(&target, &rot, 0.15f);
        posture.setRot(&rot, 0);
    }
}

void itKineticModuleImpl::onProcessMapCorrection(soModuleAccesser* moduleAccesser) {
    if (m_kineticType != 3) {
        return;
    }
    BaseItem& item = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    Vec3f prevPos = posture.getPrevPos();
    Vec3f pos = posture.getPos();
    Vec3f move = pos - prevPos;
    float moveLength = lengthInline(move);
    if (moveLength < 0.15f) {
        if (move.m_y < 0.01f && moveLength < 0.075f) {
            move.m_y = -0.15f;
        }
        move.normalize();
        Vec3fScale(&move, &move, 0.15f);
    }
    if ((m_touchDownFlags & 1) && move.m_y < 0.01f && move.m_y > -0.15f) {
        move.m_y = -0.15f;
    }
    Vec3f hitPos;
    Vec3f hitNormal;
    if (ground.rayCheck(&prevPos, &move, &m_touchLineId, &hitPos, &hitNormal, true)) {
        Vec3f newPos = hitPos + hitNormal * 0.11f;
        pos.m_x = newPos.m_x;
        pos.m_y = newPos.m_y;
        pos.m_z = 0.0f;
        posture.setPos(&pos);
        if (!(m_touchDownFlags & 1)) {
            int seId = work.getInt(BaseItem::Instance::Work::Int_SE_Bound_Id);
            if (seId != 0) {
                moduleAccesser->getSoundModule().playSE(static_cast<SndID>(seId), false, false, 0);
            }
            Vec2f speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
            if (m_stopEnergy.isEnable()) {
                speed += m_stopEnergy.getSpeed();
            }
            if (m_groundEnergy.isEnable()) {
                speed += m_groundEnergy.getSpeed();
            }
            Vec2f reflect;
            reflectOffNormal(Vec2f(hitNormal), speed, &reflect);
            reflect.m_x *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_X);
            reflect.m_y *= item.getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_Y);
            if (reflect.m_y > 0.0f) {
                if (reflect.length() < item.getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                    reflect.m_y = 0.0f;
                }
            }
            if (m_stopEnergy.isEnable()) {
                m_stopEnergy.m_speed = Vec2f(reflect.m_x, 0.0f);
                setSpeed(&m_moveEnergy, Vec2f(0.0f, 0.0f));
            } else {
                setSpeed(&m_moveEnergy, Vec2f(reflect.m_x, 0.0f));
            }
            setSpeed(&m_gravityEnergy, Vec2f(0.0f, reflect.m_y));
            if (reflect.length() > 0.01f) {
                work.onFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
            }
        }
        m_touchDownFlags |= 1;
    } else {
        m_touchLineId = 0xFFFF;
        m_touchDownFlags &= ~1;
    }
}

void itKineticModuleImpl::setAIMoveEnergy(Vec3f* speed, Vec3f* limit, Vec3f* stableSpeed, Vec3f* accel, Vec3f* brake,
                                       soModuleAccesser* moduleAccesser) {
    m_aiMoveEnergy.resetEnergy(-1, Vec2f(speed->m_x, speed->m_y), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    Vec2f accel2(accel->m_x, accel->m_y);
    Vec2f brake2(brake->m_x, brake->m_y);
    Vec2f stableSpeed2(stableSpeed->m_x, stableSpeed->m_y);
    Vec2f limit2(limit->m_x, limit->m_y);
    m_aiMoveEnergy.m_accel = accel2;
    m_aiMoveEnergy.m_brake = brake2;
    m_aiMoveEnergy.m_stableSpeed = stableSpeed2;
    m_aiMoveEnergy.m_limit = limit2;
    m_aiMoveEnergy.enable();
}

bool itKineticModuleImpl::isObserv(char group) {
    bool result = false;
    if (soKineticModuleImpl::isObserv(group) || group == 'f') {
        result = true;
    }
    return result;
}

Vec2f itKineticModuleImpl::getSumSpeed(soKineticEnergy::AttributeFlag attr) {
    Vec2f sum(0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            sum += m_jostleEnergy.getSpeed();
        }
        if (m_windEnergy.isEnable()) {
            sum += m_windEnergy.getSpeed();
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            sum += m_groundMovementEnergy.getSpeed();
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            sum += m_moveEnergy.getSpeed();
        }
        if (m_gravityEnergy.isEnable()) {
            sum += m_gravityEnergy.getSpeed();
        }
        if (m_groundEnergy.isEnable()) {
            sum += m_groundEnergy.getSpeed();
        }
        if (m_aiMoveEnergy.isEnable()) {
            sum += m_aiMoveEnergy.getSpeed();
        }
        if (m_motionEnergy.isEnable()) {
            sum += m_motionEnergy.getSpeed();
        }
        if (m_stopEnergy.isEnable()) {
            sum += m_stopEnergy.getSpeed();
        }
    }
    return sum;
}

Vec3f itKineticModuleImpl::getSumSpeed3f(soKineticEnergy::AttributeFlag attr) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            Vec3f s = m_jostleEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_windEnergy.isEnable()) {
            Vec3f s = m_windEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            Vec3f s = m_groundMovementEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            Vec3f s = m_moveEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_gravityEnergy.isEnable()) {
            Vec3f s = m_gravityEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_groundEnergy.isEnable()) {
            Vec3f s = m_groundEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_aiMoveEnergy.isEnable()) {
            Vec3f s = m_aiMoveEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_motionEnergy.isEnable()) {
            Vec3f s = m_motionEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_stopEnergy.isEnable()) {
            Vec3f s = m_stopEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    return sum;
}

void itKineticModuleImpl::mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag attr) {
    if (m_kineticType == -1) {
        return;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            m_jostleEnergy.mulSpeed(speed);
        }
        if (m_windEnergy.isEnable()) {
            m_windEnergy.mulSpeed(speed);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            m_groundMovementEnergy.mulSpeed(speed);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            m_moveEnergy.mulSpeed(speed);
        }
        if (m_gravityEnergy.isEnable()) {
            m_gravityEnergy.mulSpeed(speed);
        }
        if (m_groundEnergy.isEnable()) {
            m_groundEnergy.mulSpeed(speed);
        }
        if (m_aiMoveEnergy.isEnable()) {
            m_aiMoveEnergy.mulSpeed(speed);
        }
        if (m_motionEnergy.isEnable()) {
            m_motionEnergy.mulSpeed(speed);
        }
        if (m_stopEnergy.isEnable()) {
            m_stopEnergy.mulSpeed(speed);
        }
    }
}

Vec3f itKineticModuleImpl::getSumRotation(soKineticEnergy::AttributeFlag attr) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_rotEnergy.isEnable()) {
            Vec3f rot = m_rotEnergy.getRotation();
            Vec3fAdd(&sum, &sum, &rot);
        }
        if (m_aiRotEnergy.isEnable()) {
            Vec3f rot = m_aiRotEnergy.getRotation();
            Vec3fAdd(&sum, &sum, &rot);
        }
    }
    return sum;
}

bool itKineticModuleImpl::isTouchDown(int moduleAccesser) {
    // HYPOTHESIS: the int argument is the item's module accesser.
    soModuleAccesser* acc = reinterpret_cast<soModuleAccesser*>(moduleAccesser);
    if (acc->getSituationModule().getKind() == Situation_Ground || (m_touchDownFlags & 1)) {
        return true;
    }
    return false;
}

// TODO: clean up - MATCH-ONLY: this unit's soAnimCmdArgList holds a non-const soArrayContractibleTable<acCmdArgConv>
// (its vtable is the one referenced), so a local copy of the list is built and handed to the getters (as it_customizer.cpp).
struct itAnimCmdArgList {
    soArrayContractibleTable<acCmdArgConv> m_argList;
    soModuleAccesser* m_moduleAccesser;
    u8 m_errorOnValueFetch;

    itAnimCmdArgList(soModuleAccesser* moduleAccesser, const soArrayContractibleTable<const acCmdArgConv>& argList)
        : m_argList(reinterpret_cast<const soArrayContractibleTable<acCmdArgConv>&>(argList)), m_moduleAccesser(moduleAccesser),
          m_errorOnValueFetch(0) { }
    soAnimCmdArgList* list() { return reinterpret_cast<soAnimCmdArgList*>(this); }
    int getInt(u32 index) { return list()->getInt(index); }
    float getFloat(u32 index) { return list()->getFloat(index); }
    bool getBool(u32 index) { return list()->getBool(index); }
};

bool itKineticModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return soKineticModuleImpl::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    if (acmd->getGroup() != 'f' || acmd->getType() <= -1 || acmd->getType() >= 12) {
        return soKineticModuleImpl::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    int argNum = acmd->getArgNum();
    itAnimCmdArgList args(moduleAccesser, acmd->getArgList());
    switch (acmd->getType()) {
        case 0: {
            // AI move energy: speed, limit, stable speed, accel, brake (x, y each)[, follow lr[, keep gravity[, to gravity]]].
            if (argNum <= 9 || argNum >= 14) {
                return true;
            }
            Vec3f speed(args.getFloat(0), args.getFloat(1), 0.0f);
            Vec3f limit(args.getFloat(2), args.getFloat(3), 0.0f);
            Vec3f stableSpeed(args.getFloat(4), args.getFloat(5), 0.0f);
            Vec3f accel(args.getFloat(6), args.getFloat(7), 0.0f);
            Vec3f brake(args.getFloat(8), args.getFloat(9), 0.0f);
            bool isMulLr = argNum > 10 ? args.getBool(10) : false;
            if (isMulLr) {
                soPostureModule& posture = moduleAccesser->getPostureModule();
                speed.m_x *= posture.getLr();
                accel.m_x *= posture.getLr();
            }
            bool isKeepGravity = argNum > 11 ? args.getBool(11) : false;
            bool isToGravity = argNum > 12 ? args.getBool(12) : true;
            if (isToGravity && m_gravityEnergy.isEnable()) {
                Vec2f gravity(m_gravityEnergy.getSpeed());
                if (!isKeepGravity) {
                    gravity.m_y = 0.0f;
                }
                gravity.m_y += speed.m_y;
                speed.m_y = 0.0f;
                m_gravityEnergy.m_speed = gravity.m_y;
            }
            if (args.m_errorOnValueFetch) {
                return true;
            }
            setAIMoveEnergy(&speed, &limit, &stableSpeed, &accel, &brake, moduleAccesser);
            return true;
        }
        case 1: {
            // AI rotation energy: rotation (x, y, z)[, brake (x, y, z)].
            if (argNum < 3 || argNum > 6) {
                return true;
            }
            Vec3f rot(args.getFloat(0), args.getFloat(1), args.getFloat(2));
            Vec3f brake(0.0f, 0.0f, 0.0f);
            if (argNum > 3) {
                brake.m_x = args.getFloat(3);
            }
            if (argNum > 4) {
                brake.m_y = args.getFloat(4);
            }
            if (argNum > 5) {
                brake.m_z = args.getFloat(5);
            }
            if (args.m_errorOnValueFetch) {
                return true;
            }
            m_aiRotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), rot, moduleAccesser);
            m_aiRotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
            m_aiRotEnergy.m_brake = brake;
            m_aiRotEnergy.enable();
            return true;
        }
        case 2: {
            // AI move brake (x, y)[, stop accelerating].
            if (argNum < 2 || argNum > 3) {
                return true;
            }
            Vec2f brake(args.getFloat(0), args.getFloat(1));
            bool isClearAccel = false;
            if (argNum > 2) {
                isClearAccel = args.getBool(2);
            }
            if (args.m_errorOnValueFetch) {
                return true;
            }
            m_aiMoveEnergy.m_brake = brake;
            if (isClearAccel) {
                m_aiMoveEnergy.m_accel = Vec2f(0.0f, 0.0f);
            }
            return true;
        }
        case 3:
            if (argNum > 0) {
                return true;
            }
            m_aiMoveEnergy.suspend();
            m_aiRotEnergy.suspend();
            return true;
        case 4: {
            // Head for the target position.
            if (argNum > 0) {
                return true;
            }
            soPostureModule& posture = moduleAccesser->getPostureModule();
            soWorkManageModule& work = moduleAccesser->getWorkManageModule();
            Vec2f pos;
            pos.m_x = posture.getPos().m_x;
            pos.m_y = posture.getPos().m_y;
            Vec2f target;
            target.m_x = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_X);
            target.m_y = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_Y);
            Vec2f dir = target - pos;
            if (dir.lengthSq() > 0.0f) {
                dir.normalize();
            }
            m_aiMoveEnergy.m_speed = dir * m_aiMoveEnergy.getSpeed().length();
            m_aiMoveEnergy.m_accel = dir * m_aiMoveEnergy.m_accel.length();
            m_aiMoveMode = 2;
            return true;
        }
        case 5: {
            // AI move mode[, accel, limit[, start speed (x, y)]].
            // BUG: this can never be true (|| was meant); the || form was compiled and does not match.
            if (argNum < 1 && argNum > 5) {
                return true;
            }
            int mode = args.getInt(0);
            Vec2f accelLimit(0.0f, 0.0f);
            if (argNum > 1) {
                accelLimit.m_x = args.getFloat(1);
            }
            if (argNum > 2) {
                accelLimit.m_y = args.getFloat(2);
            }
            Vec2f speed(0.0f, 0.0f);
            if (argNum > 3) {
                speed.m_x = args.getFloat(3);
            }
            if (argNum > 4) {
                speed.m_y = args.getFloat(4);
            }
            if (mode >= 0 && mode < 7) {
                m_aiMoveMode = mode;
                m_aiFollowAccelLimit = accelLimit;
                m_aiFollowSpeed = speed;
            }
            return true;
        }
        case 6: {
            if (argNum != 1) {
                return true;
            }
            int slopeType = args.getInt(0);
            if (slopeType >= 0 && slopeType < 6) {
                if (m_slopeType == itParam::Slope_Keep_Angle && slopeType != itParam::Slope_Keep_Angle) {
                    m_gravityEnergy.enable();
                }
                m_slopeType = static_cast<itParam::SlopeType>(slopeType);
            }
            return true;
        }
        case 8: {
            if (argNum != 1) {
                return true;
            }
            float turnRate = args.getFloat(0);
            if (turnRate >= 0.0f && turnRate <= 1.0f) {
                m_aiTurnRate = turnRate;
            }
            return true;
        }
        case 10: {
            if (argNum != 1) {
                return true;
            }
            float speedRate = args.getFloat(0);
            if (speedRate >= 0.0f && speedRate <= 1.0f) {
                m_aiDistanceSpeedRate = speedRate;
            }
            return true;
        }
        case 9:
            if (argNum != 1) {
                return true;
            }
            m_isRotToAiDir = args.getBool(0);
            return true;
        case 7:
            for (int i = 0; i < static_cast<int>(m_kineticEnergyInstanceManager->size()); i++) {
                soKineticEnergy* energy = m_kineticEnergyInstanceManager->atIndex(i);
                if (energy != NULL) {
                    energy->disable();
                }
            }
            return true;
        case 11:
            if (argNum != 3) {
                return true;
            }
            m_baseRot.m_x = args.getFloat(0);
            m_baseRot.m_y = args.getFloat(1);
            m_baseRot.m_z = args.getFloat(2);
            return true;
    }
    return false;
}

// HYPOTHESIS: what is left of the debug text of the energies: the cursor moves past each label and its value, but the
// text itself is not drawn.
static inline void debugTextIndent(Vec2f* pos, const Vec2f* charSize) {
    pos->m_x += 4.0f * charSize->m_x;
}

static inline void debugTextSkip(Vec2f* pos, const Vec2f* charSize, const char* label, u32 valueLength) {
    pos->m_x += charSize->m_x * (strlen(label) + valueLength);
}

static inline void debugTextNewLine(Vec2f* pos, const Vec2f* charSize, float left) {
    pos->m_y += charSize->m_y;
    pos->m_x = left;
}

void itKineticModuleImpl::onDebugRender(Vec2f* pos, Vec2f* charSize) {
    float left = pos->m_x;
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Rot     sp", 17);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Outer   sp", 17);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Gravity sp", 7);
    debugTextSkip(pos, charSize, " ac", 7);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Ground  sp", 12);
    debugTextSkip(pos, charSize, " ac", 12);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "AI Move sp", 12);
    debugTextSkip(pos, charSize, " ac", 12);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "AI Rot  sp", 17);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Motion  sp", 17);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Stop    sp", 12);
    debugTextSkip(pos, charSize, " ac", 12);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Jostle  sp", 12);
    debugTextNewLine(pos, charSize, left);
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Gr Move sp", 12);
    pos->m_x += charSize->m_x;
    debugTextIndent(pos, charSize);
    debugTextSkip(pos, charSize, "Wind sp", 12);
    debugTextNewLine(pos, charSize, left);
}

void itKineticModuleImpl::setAIRotEnergy(Vec3f* rot, Vec3f brake, soModuleAccesser* moduleAccesser) {
    m_aiRotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), *rot, moduleAccesser);
    m_aiRotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_aiRotEnergy.m_brake = brake;
    m_aiRotEnergy.enable();
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::add(soKineticEnergy*& elm, s32 id, soAttributeFlag attr, s16 prio) {
    s32 prevPos = size() - 1;
    if (prio >= 0) {
        prevPos = findInsertPos(prio);
    }
    s32 idx = m_arrayList.insertSubPublic(prevPos, id);
    if (idx >= 0) {
        m_arrayList.atArrayIndex(idx) = soInstanceUnitFullProperty<soKineticEnergy*>(elm, id, attr, prio);
    }
    return idx;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::erase(s32 id) {
    m_arrayList.eraseSubPublic(id);
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::clear() {
    m_arrayList.clear();
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::at(s32 id) {
    isContain(id);
    return m_arrayList.atArrayIndex(id).m_element;
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atIndex(s32 idx) {
    return m_arrayList.at(idx).m_element;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::size() const {
    return m_arrayList.size();
}

bool soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::isContain(s32 id) const {
    return m_arrayList.isInUse(id);
}

soAttributeFlag soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttribute(s32 id) const {
    if (!isContain(id)) {
        return soAttributeFlag(0);
    }
    return m_arrayList.atArrayIndex(id).getAttribute();
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getPriorityArray(soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        arr.push(&m_arrayList.getUnits()[idx].m_element.m_element);
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = m_arrayList.getUnits()[idx].m_next;
    }
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getId(s32 idx) {
    return m_arrayList.at(idx).m_id;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::capacity() {
    return m_arrayList.capacity();
}

soInstanceUnitFullProperty<soKineticEnergy*>& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atUnitIndexFast(s32 idx) {
    return m_arrayList.at(idx);
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getIndex(s32 id) const {
    return id;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::set(soKineticEnergy* const& elm, s32 id) {
    soKineticEnergy*& dst = at(id);
    dst = elm;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttributeArray(soAttributeFlag mask, soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8>* unit = &m_arrayList.getUnits()[idx];
        soAttributeFlag attr = unit->m_element.getAttribute();
        if (attr.m_mask & mask.m_mask) {
            if (idx >= 0)
                static_cast<void>(m_arrayList.capacity());
            arr.push(&unit->m_element.m_element);
        }
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = unit->m_next;
    }
}
