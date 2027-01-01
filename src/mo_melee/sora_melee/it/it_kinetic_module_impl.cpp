#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_GET_ATTRIBUTE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_UNIQ_HELPERS
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define IT_KINETIC_MODULE_IMPL_FULL
#define IT_KINETIC_MODULE_IMPL_VTABLE
#define WN_ARTICLE_ANIMCMD_INT // the item kinetic module overrides notifyEventAnimCmd with an int index
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#define IT_KINETIC_ENERGY3F_CLEAR_CHAIN
#define SO_KINETIC_MODULE_IMPL_CTOR_2
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define SO_NULLABLE_INTERFACE_BASE // BYTES: the constructor shows the soNullableInterface level under soNullable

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

#ifndef IT_KINETIC_MODULE_THUNKS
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

itKineticModuleImpl::itKineticModuleImpl(soModuleAccesser* moduleAccesser)
    : soKineticModuleImpl(moduleAccesser, &m_energyManager),
      soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), -1), soAnimCmdEventObserver(-1, static_cast<s8>(0)),
      m_kineticType(-1), m_kineticFlag(0), m_unk2C0(0), m_unk2C4(0), m_unk2C8(-1), m_slopeType(static_cast<itParam::SlopeType>(0)),
      m_unk2D0(0), m_unk2D4(0.0f, 0.0f), m_unk2DC(0.0f, 0.0f), m_unk2E4(1.0f), m_unk2E8(0.0f), m_unk2F4(false),
      m_unk2F8(0.0f, 0.0f, 0.0f), m_unk304(0), m_unk305(0), m_unk306(0), m_unk30C(0xFFFF) {
    addEnergy(&m_rotEnergy, BaseItem::Kinetic::Energy::Id_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Rot);
    addEnergy(&m_moveEnergy, BaseItem::Kinetic::Energy::Id_Outer, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Outer);
    addEnergy(&m_gravityEnergy, BaseItem::Kinetic::Energy::Id_Gravity, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Gravity);
    addEnergy(&m_energy3, BaseItem::Kinetic::Energy::Id_Ground, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground);
    addEnergy(&m_aiMoveEnergy, BaseItem::Kinetic::Energy::Id_AI_Move, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Move);
    addEnergy(&m_aiRotEnergy, BaseItem::Kinetic::Energy::Id_AI_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Rot);
    addEnergy(&m_energy6, BaseItem::Kinetic::Energy::Id_Motion, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Motion);
    addEnergy(&m_energy7, BaseItem::Kinetic::Energy::Id_Stop, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Stop);
    addEnergy(&m_jostleEnergy, BaseItem::Kinetic::Energy::Id_Jostle, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Jostle);
    addEnergy(&m_groundMovementEnergy, BaseItem::Kinetic::Energy::Id_Ground_Movement, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_GROUND), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground_Movement);
    addEnergy(&m_windEnergy, BaseItem::Kinetic::Energy::Id_Wind, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Wind);
    m_unk308 = 0;
    m_unk30C = 0xFFFF;
}

#endif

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

#ifdef IT_KINETIC_MODULE_THUNKS
// BYTES: only the adjustor thunks belong to this range. The key virtual emits them with the vtable.
__declspec(weak)
#endif
void itKineticModuleImpl::activate() {
    soKineticModuleImpl::activate();
    m_kineticType = -1;
    m_kineticFlag.m_mask = 0;
    m_unk2C4 = m_unk2C0 = 0;
    m_unk2C8 = -1;
    m_slopeType = static_cast<itParam::SlopeType>(0);
    m_unk2D0 = 0;
    m_unk2D4 = Vec2f(0.0f, 0.0f);
    m_unk2DC = Vec2f(0.0f, 0.0f);
    m_unk2E4 = 1.0f;
    m_unk2E8 = 0.0f;
    m_unk2EC = Vec2f(0.0f, 0.0f);
    m_unk2F4 = false;
    m_unk2F8 = Vec3f(0.0f, 0.0f, 0.0f);
    init(&m_rotEnergy);
    init(&m_moveEnergy);
    init(&m_gravityEnergy);
    init(&m_energy3);
    init(&m_aiMoveEnergy);
    init(&m_aiRotEnergy);
    init(&m_energy6);
    init(&m_energy7);
    init(&m_jostleEnergy);
    init(&m_groundMovementEnergy);
    m_windEnergy.init();
    m_rotEnergy.resume();
    m_gravityEnergy.resume();
    m_energy3.resume();
    m_aiMoveEnergy.resume();
    m_aiRotEnergy.resume();
    m_energy6.resume();
    m_energy7.resume();
    m_jostleEnergy.resume();
    m_groundMovementEnergy.resume();
    m_windEnergy.resume();
    unableEnergyAll();
    m_unk308 = 0;
    m_unk30C = 0xFFFF;
    m_unk305 = 0;
    m_unk304 = 0;
    m_unk306 = 0;
}

#ifndef IT_KINETIC_MODULE_THUNKS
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
            m_energy3.disable();
            m_energy7.disable();
            m_energy6.disable();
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

void itKineticModuleImpl::addSpeedOutside(soKineticEnergy::OutsideType type, const Vec3f* speed) {
    switch (type) {
        case soKineticEnergy::Outside_Movement_Ground: {
            Vec2f outside(0.0f, 0.0f);
            switch (m_moduleAccesser->getSituationModule().getKind()) {
                case Situation_Ground: {
                    Vec2f normal(m_moduleAccesser->getGroundModule().getTouchNormal(8, 0));
                    outside = soKineticUtility::projectionNormalFollow(Vec2f(speed->m_x, 0.0f), normal);
                    break;
                }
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
        m_energy7.resetEnergy(-1, m_energy7.getSpeed() + Vec2f(damage), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        m_energy7.m_stableSpeed = Vec2f(0.0f, 0.0f);
        m_energy7.m_brake = brake;
        m_energy7.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_X),
                                  item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_Y));
        m_energy7.enable();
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
            m_unk306 = 3;
        }
    }
}

static inline double fabsDouble(double x) {
    return __fabs(x);
}
static inline float fabsInline(float x) {
    return fabsDouble(x);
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

void itKineticModuleImpl::updateGroundFlag(soModuleAccesser* moduleAccesser, bool unk) {
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (unk) {
        work.offFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
        if (m_unk306 != 0) {
            m_unk306--;
            moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
            moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        }
    }
    m_unk2C0 = 0;
    if (m_kineticType != -1) {
        m_unk2C0 = ground.getTouchFlag(0);
        if (m_kineticType != 3) {
            if (m_slopeType == itParam::Slope_Keep_Angle && static_cast<u32>(m_unk2C0) != static_cast<u32>(m_unk2C4) && m_unk2C0 != 0 && !ground.isAttach(0)) {
                if (!(m_unk2C0 & 8)) {
                    if (m_unk2C0 & 1) {
                        ground.attach(1, 0);
                    } else if (m_unk2C0 & 2) {
                        ground.attach(2, 0);
                    } else if (m_unk2C0 & 4) {
                        ground.attach(4, 0);
                    }
                }
            }
            if (unk) {
                int boundKind = static_cast<BaseItem*>(&moduleAccesser->getStageObject())->getParam(static_cast<itValueAccesser::ParamInt>(0x5B6C));
                if (m_unk2C0 != 0 && static_cast<u32>(m_unk2C0) != static_cast<u32>(m_unk2C4) && m_slopeType != itParam::Slope_Keep_Angle && (boundKind & 0xD)) {
                    Vec2f speed = m_moveEnergy.getSpeed();
                    if (!(m_unk2C4 & 8)) {
                        speed += m_gravityEnergy.getSpeed();
                    }
                    if (m_energy7.isEnable()) {
                        speed += m_energy7.getSpeed();
                    }
                    if (m_energy3.isEnable()) {
                        speed += m_energy3.getSpeed();
                    }
                    Vec2f reflected = speed;
                    int bound = reflectSpeedBound(moduleAccesser, &reflected, boundKind, m_kineticType == 2);
                    if (bound != 0) {
                        bool isSameTouch = false;
                        bool isLeaveWall = false;
                        u32 prevFlag = m_unk2C4;
                        if ((prevFlag & 6) && !(m_unk2C0 & 6)) {
                            isLeaveWall = true;
                        }
                        if (isLeaveWall && (prevFlag & ~6) == (static_cast<u32>(m_unk2C0) & ~6)) {
                            isSameTouch = true;
                        }
                        if (!isSameTouch) {
                            if (speed.length() > 0.01f) {
                                int seId = work.getInt(BaseItem::Instance::Work::Int_SE_Bound_Id);
                                if (seId != 0) {
                                    moduleAccesser->getSoundModule().playSE(static_cast<SndID>(seId), false, false, 0);
                                }
                            }
                            if (reflected.length() > 0.01f && (!(bound & 1) || reflected.m_y > 0.0f) && m_slopeType != itParam::Slope_Keep_Angle) {
                                work.onFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
                                moduleAccesser->getSituationModule().setKind(Situation_Air, false);
                            }
                        }
                    }
                }
            }
        }
    }
}

void itKineticModuleImpl::updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag attr) {
    int situation = moduleAccesser->getSituationModule().getKind();
    if (m_kineticType == -1) {
        if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
            m_unk2C8 = situation;
            m_unk2C4 = m_unk2C0;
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
        if (situation == Situation_Air && work.isFlag(BaseItem::Instance::Work::Flag_Apply_World_Move)) {
            if (g_Stage != NULL && g_Stage->isBamperVector() && !moduleAccesser->getGroundModule().isAttach(0)) {
                Vec3f move(0.0f, 0.0f, 0.0f);
                g_Stage->getBamperVector(&move);
                addGroundMovementOutside(&m_groundMovementEnergy, Vec2f(Vec3f(move.m_x, move.m_y, 0.0f)), 0.0f);
            }
        }
        if (m_kineticType == 3 && (m_unk308 & 1) && static_cast<u32>(m_unk30C) != 0xFFFF) {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            Vec2f line(0.0f, 0.0f);
            grCollision::calcLineVector(static_cast<u32>(m_unk30C), Vec2f(pos), &line);
            addGroundMovementOutside(&m_groundMovementEnergy, Vec2f(Vec3f(line.m_x, line.m_y, 0.0f)), 0.0f);
        }
        if (m_jostleEnergy.isEnable() && !m_jostleEnergy.isSuspend()) {
            m_jostleEnergy.updateEnergy(moduleAccesser);
        }
        if (m_windEnergy.isEnable() && !m_windEnergy.isSuspend()) {
            m_windEnergy.updateEnergy(moduleAccesser);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable() && !m_groundMovementEnergy.isSuspend()) {
            m_groundMovementEnergy.updateEnergy(moduleAccesser);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        float rate = 1.0f;
        if (static_cast<u32>(m_unk2C0) == static_cast<u32>(m_unk2C4) && m_unk304 < m_unk305) {
            m_unk304++;
            if (m_unk304 < m_unk305) {
                return;
            }
        }
        if (m_unk304 != 0) {
            rate = m_unk304;
            m_unk304 = 0;
        }
        updateGroundFlag(moduleAccesser, false);
        // MATCH-ONLY: the reference first, then the pointer: it decides the register of the item.
        BaseItem& itemRef = static_cast<BaseItem&>(moduleAccesser->getStageObject());
        BaseItem* item = &itemRef;
        float brake;
        if (situation == Situation_Ground) {
            brake = item->getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
            if (item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel) > 1e-05f) {
                brake += item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
            }
        } else {
            brake = item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X);
        }
        m_moveEnergy.m_brake = Vec3f(brake, item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
        switch (m_kineticType) {
            case 3:
                break;
            case 0:
                updateNormal(moduleAccesser);
                break;
            case 1: {
                soLinkModule& link = moduleAccesser->getLinkModule();
                soPostureModule& posture = moduleAccesser->getPostureModule();
                if (link.isModelConstraint()) {
                    posture.setPos(&moduleAccesser->getLinkModule().getModelConstraintTargetNodePosition());
                }
                break;
            }
            case 2:
                updateRolling(moduleAccesser);
                break;
        }
        item->onUpdateKinetic();
        updateEnergyMotion(moduleAccesser);
        updateAi(moduleAccesser);
        if (item->getTrait() & 0x4000000) {
            Vec2f speed = getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
            if (speed.length() > 0.01f) {
                soPostureModule& posture = moduleAccesser->getPostureModule();
                speed.normalize();
                Vec3f rot(0.0f, -90.0f, 0.0f);
                rot += m_unk2F8;
                float x = speed.m_x; // MATCH-ONLY: loaded ahead of y
                rot.m_z += 57.29578f * static_cast<float>(atan2(speed.m_y, x));
                if (posture.getLr() < 0.0f) {
                    rot.m_z += 180.0f;
                }
                posture.setRot(&rot, 0);
            }
        }
        if (m_rotEnergy.isEnable() && !m_rotEnergy.isSuspend()) {
            m_rotEnergy.updateEnergy(moduleAccesser, rate);
        }
        if (m_moveEnergy.isEnable() && !m_moveEnergy.isSuspend()) {
            m_moveEnergy.updateEnergy(moduleAccesser, rate);
        }
        if (m_gravityEnergy.isEnable() && !m_gravityEnergy.isSuspend()) {
            m_gravityEnergy.updateEnergy(moduleAccesser, rate);
        }
        if (m_energy3.isEnable() && !m_energy3.isSuspend()) {
            m_energy3.updateEnergy(moduleAccesser, rate);
        }
        if (m_aiMoveEnergy.isEnable() && !m_aiMoveEnergy.isSuspend()) {
            m_aiMoveEnergy.updateEnergy(moduleAccesser, rate);
        }
        if (m_aiRotEnergy.isEnable() && !m_aiRotEnergy.isSuspend()) {
            m_aiRotEnergy.updateEnergy(moduleAccesser, rate);
        }
        if (m_energy6.isEnable() && !m_energy6.isSuspend()) {
            m_energy6.updateEnergy(moduleAccesser, rate);
        }
        if (m_energy7.isEnable() && !m_energy7.isSuspend()) {
            m_energy7.updateEnergy(moduleAccesser, rate);
        }
        if ((m_unk2C0 & 8) || (m_unk308 & 1)) {
            if (!work.isFlag(BaseItem::Instance::Work::Flag_Reflect_Ground)) {
                Vec2f gravity = m_gravityEnergy.getSpeed();
                if (gravity.m_y < 0.0f) {
                    gravity.m_y = 0.0f;
                    m_gravityEnergy.m_speed = gravity.m_y;
                }
            }
        }
        m_unk2C8 = situation;
        m_unk2C4 = m_unk2C0;
    }
}

void itKineticModuleImpl::updateAi(soModuleAccesser* moduleAccesser) {
    if (m_unk2D0 != 0 && m_kineticType != 1) {
        // MATCH-ONLY: the reference first, then the pointer: it decides the register of the item.
        BaseItem& itemRef = static_cast<BaseItem&>(moduleAccesser->getStageObject());
        BaseItem* item = &itemRef;
        if (m_unk2D0 != 0) {
            soPostureModule& posture = moduleAccesser->getPostureModule();
            soWorkManageModule& work = moduleAccesser->getWorkManageModule();
            Vec2f pos;
            pos.m_x = posture.getPos().m_x;
            pos.m_y = posture.getPos().m_y;
            Vec2f target;
            target.m_x = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_X);
            target.m_y = work.getFloat(BaseItem::Instance::Work::Float_Target_Pos_Y);
            Vec2f dir = m_unk2EC;
            float dirLength = dir.length();
            if (dirLength > 0.0f) {
                dir.normalize();
            }
            float speed = m_aiMoveEnergy.getSpeed().length();
            float accel = m_aiMoveEnergy.m_accel.length();
            Vec2f diff = target - pos;
            float distance = diff.length();
            if (distance > 0.0f) {
                diff.normalize();
            }
            bool isNear = distance < 2.0f * (speed + accel);
            if (m_unk2E8 > 0.0f) {
                float limit = m_aiMoveEnergy.m_limit.length();
                speed = distance * m_unk2E8;
                if (speed > limit) {
                    speed = limit;
                }
            }
            item->onUpdateAiDir(&diff, &dir, &pos, &target);
            distance = diff.length();
            float rate = m_unk2E4;
            if (rate < 1.0f && distance > 0.0f && dirLength > 0.0f) {
                if (m_unk2E8 > 0.0f && distance < 10.0f * speed) {
                    rate = 1.0f;
                }
                // MATCH-ONLY: x is loaded ahead of y.
                float dirX = dir.m_x;
                float dirAngle = atan2(dir.m_y, dirX);
                float diffX = diff.m_x;
                float angle = static_cast<float>(atan2(diff.m_y, diffX)) - dirAngle;
                if (angle > 3.1415927f) {
                    angle += -6.2831855f;
                } else if (angle < -3.1415927f) {
                    angle += 6.2831855f;
                }
                mtSinCosf(dirAngle + angle * rate, &diff.m_y, &diff.m_x);
            }
            m_unk2EC.m_x = diff.m_x;
            m_unk2EC.m_y = diff.m_y;
            work.setFlag(isNear, BaseItem::Status::Work::Flag_Near_Target);
            item->onUpdateAiMove(&diff, &pos, &target);
            if (m_unk2D0 != 6) {
                if (m_unk2D0 == 4) {
                    float add = m_unk2DC.m_x;
                    float limit = m_unk2DC.m_y;
                    if (pos.m_x - target.m_x < 0.0f) {
                        m_unk2D4.m_x += add;
                    }
                    if (pos.m_x - target.m_x > 0.0f) {
                        m_unk2D4.m_x -= add;
                    }
                    if (pos.m_y - target.m_y < 0.0f) {
                        m_unk2D4.m_y += add;
                    }
                    if (pos.m_y - target.m_y > 0.0f) {
                        m_unk2D4.m_y -= add;
                    }
                    if (m_unk2D4.m_x < -limit) {
                        m_unk2D4.m_x = -limit;
                    }
                    if (m_unk2D4.m_x > limit) {
                        m_unk2D4.m_x = limit;
                    }
                    if (m_unk2D4.m_y < -limit) {
                        m_unk2D4.m_y = -limit;
                    }
                    if (m_unk2D4.m_y > limit) {
                        m_unk2D4.m_y = limit;
                    }
                    m_aiMoveEnergy.enable();
                    m_aiMoveEnergy.m_speed = m_unk2D4;
                } else if (m_unk2D0 == 3 && isNear) {
                    posture.setPos(&Vec3f(target.m_x, target.m_y, posture.getPos().m_z));
                    m_aiMoveEnergy.disable();
                } else if (m_unk2D0 == 2 && isNear) {
                    m_unk2D0 = 0;
                } else if (distance > 0.0f) {
                    m_aiMoveEnergy.enable();
                    m_aiMoveEnergy.m_accel = diff * accel;
                    if (!(m_kineticFlag.m_mask & 0x80)) {
                        m_aiMoveEnergy.m_speed = diff * speed;
                    }
                }
            }
            if (m_unk2F4 && distance > 0.0f) {
                Vec3f rot(0.0f, -90.0f, 0.0f);
                rot += m_unk2F8;
                float x = diff.m_x; // MATCH-ONLY: loaded ahead of y
                rot.m_z += 57.29578f * static_cast<float>(atan2(diff.m_y, x)) - 90.0f;
                posture.setRot(&rot, 0);
            }
        }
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
        m_energy6.m_accel = trans - m_energy6.getSpeed3f();
        m_energy6.enable();
    } else {
        m_energy6.disable();
    }
}

void itKineticModuleImpl::initializeNormal(soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f speed(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    float speedSq = speed.m_z * speed.m_z + (speed.m_x * speed.m_x + speed.m_y * speed.m_y);
    float speedLength;
    if (static_cast<float>(__fabs(speedSq)) <= 1.17549435e-38f) {
        speedLength = 0.0f;
    } else {
        speedLength = speedSq * rsqrtf(speedSq);
    }
    if (speedLength >= 0.5f) {
        Vec3f rotSpeed(m_rotEnergy.getSpeed(), 0.0f);
        Vec3f brake(0.02f, 0.02f, 0.02f);
        m_rotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), rotSpeed, moduleAccesser);
        m_rotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
        m_rotEnergy.m_brake = brake;
        m_rotEnergy.enable();
    }
    Vec3f move(speed.m_x, 0.0f, 0.0f);
    move += m_moveEnergy.getSpeed3f();
    Vec3fScale(&move, &move, item->getParam(itValueAccesser::Specialized_Param_Float_Throw_Speed_Mul));
    m_moveEnergy.resetEnergy(move, Vec3f(0.0f, 0.0f, 0.0f));
    m_moveEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_brake = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X), item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
    m_moveEnergy.m_limit = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X), item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_Y), -1.0f);
    m_moveEnergy.enable();
    Vec2f gravity = m_gravityEnergy.getSpeed();
    gravity.m_y += speed.m_y;
    m_gravityEnergy.resetEnergy(-1, gravity, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_gravityEnergy.m_accel = -item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    m_gravityEnergy.m_limit = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel_Max);
    m_gravityEnergy.m_limitFlags = itKineticEnergy::Limit_PlusX | itKineticEnergy::Limit_MinusX | itKineticEnergy::Limit_MinusY;
    m_gravityEnergy.enable();
    m_energy6.resetEnergy(Vec3f(0.0f, 0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f));
    m_energy6.enable();
    if (m_kineticFlag.m_mask & 2) {
        m_energy7.resetEnergy(-1, Vec2f(Vec3f(0.0f, 0.0f, 0.0f)), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        m_energy7.enable();
    }
    m_energy3.resetEnergy(-1, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_energy3.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X), 1.0f);
    m_energy3.disable();
    m_groundMovementEnergy.enable();
}

float itKineticModuleImpl::getSlopeAngle(soModuleAccesser* moduleAccesser, int attribute) const {
    if (m_unk2C0 != 0) {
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
    degree = fmod(degree, 360.0);
    if (degree < 0.0f) {
        degree += 360.0f;
    }
    return degree;
}

// Map: Vec3f::interporateRot (HYPOTHESIS: signature): the rotation (in degrees) turned toward another one the short
// way round.
Vec3f vec3fInterporateRot(Vec3f* __restrict from, Vec3f* __restrict to, float rate) {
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
    return *from + diff * rate;
}

void itKineticModuleImpl::initializeHave(soModuleAccesser* moduleAccesser) {
    m_moveEnergy.disable();
    m_gravityEnergy.disable();
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    m_energy3.clearSpeed();
    m_energy3.disable();
    m_aiMoveEnergy.clearSpeed();
    m_aiMoveEnergy.disable();
    m_aiRotEnergy.clearRotSpeed();
    m_aiRotEnergy.disable();
    m_energy6.clearSpeed();
    m_energy7.clearSpeed();
    m_energy7.disable();
    m_groundMovementEnergy.clearSpeed();
    m_groundMovementEnergy.disable();
    m_windEnergy.clearSpeed();
    m_windEnergy.disable();
}

void itKineticModuleImpl::updateNormal(soModuleAccesser* moduleAccesser) {
    // MATCH-ONLY: the reference first, then the pointer: it decides the register of the item.
    BaseItem& itemRef = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    BaseItem* item = &itemRef;
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    int situation = moduleAccesser->getSituationModule().getKind();
    if (static_cast<u32>(m_unk2C0) != static_cast<u32>(m_unk2C4)) {
        if (m_unk2C0 != 0) {
            bool isBound;
            int boundKind = item->getParam(static_cast<itValueAccesser::ParamInt>(0x5B6C));
            if (m_slopeType != itParam::Slope_Keep_Angle && (boundKind & 0xD)) {
                Vec2f speed(0.0f, 0.0f);
                if (m_kineticFlag.m_mask & 1) {
                    speed = m_aiMoveEnergy.getSpeed();
                } else {
                    speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
                    if (m_energy7.isEnable()) {
                        speed += m_energy7.getSpeed();
                    }
                    if (m_energy3.isEnable()) {
                        speed += m_energy3.getSpeed();
                    }
                }
                int bound = reflectSpeedBound(moduleAccesser, &speed, boundKind, false);
                if (bound != 0) {
                    isBound = false;
                    if (speed.length() > 0.01f) {
                        bool isUp = false;
                        if (!(bound & 1) || speed.m_y > 0.0f) {
                            isUp = true;
                        }
                        if (isUp) {
                            isBound = true;
                        }
                    }
                    item->onPreBound(&speed, bound);
                    if (m_kineticFlag.m_mask & 1) {
                        Vec2f aiSpeed = m_aiMoveEnergy.getSpeed();
                        Vec2f aiAccel = m_aiMoveEnergy.m_accel;
                        reflectSpeedBound(moduleAccesser, &aiSpeed, boundKind, false);
                        reflectSpeedBound(moduleAccesser, &aiAccel, boundKind, false);
                        m_aiMoveEnergy.m_speed.m_x = aiSpeed.m_x;
                        m_aiMoveEnergy.m_speed.m_y = aiSpeed.m_y;
                        m_aiMoveEnergy.m_accel.m_x = aiAccel.m_x;
                        m_aiMoveEnergy.m_accel.m_y = aiAccel.m_y;
                    } else {
                        if (m_energy3.isEnable()) {
                            m_energy3.clearSpeed();
                        }
                        if (m_energy7.isEnable()) {
                            m_energy7.m_speed = Vec2f(speed.m_x, 0.0f);
                            if (m_kineticFlag.m_mask & 2) {
                                m_energy7.m_speed = Vec2f(speed.m_x, speed.m_y);
                                speed.m_y = 0.0f;
                            } else {
                                m_energy7.m_speed = Vec2f(speed.m_x, 0.0f);
                            }
                            m_moveEnergy.resetEnergy(Vec2f(0.0f, 0.0f));
                        } else {
                            m_moveEnergy.resetEnergy(Vec2f(speed.m_x, 0.0f));
                        }
                        m_gravityEnergy.resetEnergy(Vec2f(0.0f, speed.m_y));
                    }
                    if (!(bound & 0xC)) {
                    float absX = __fabs(speed.m_x);
                    if (speed.m_y > 0.2f * absX) {
                        m_rotEnergy.m_speed = m_rotEnergy.getRotation() * -1.0f;
                    }
                    }
                    if (isBound) {
                        work.setInt(bound, BaseItem::Instance::Work::Int_Bound_Flag);
                        item->requestAnimEvent(3);
                    }
                }
            }
        } else if (m_energy3.isEnable()) {
            m_energy3.disable();
            if (m_moveEnergy.isEnable()) {
                m_moveEnergy.resetEnergy(m_moveEnergy.getSpeed() + Vec2f(m_energy3.getSpeed().m_x, 0.0f));
                m_energy3.clearSpeed();
            }
        }
    }
    if (m_unk2C8 != situation && situation == Situation_Ground) {
        bool isClear = true;
        if (m_kineticFlag.m_mask & 4) {
            isClear = false;
            m_rotEnergy.m_brake = Vec3f(0.0f, 0.0f, 0.0f);
        }
        if (isClear) {
            m_rotEnergy.clearRotSpeed();
        }
    }
    if (m_slopeType == itParam::Slope_Keep_Angle) {
        if (m_unk2C0 != 0) {
            Vec2f normal;
            if (ground.isAttach(0)) {
                normal = ground.getAttachNormal(0);
            } else {
                normal = ground.getTouchNormal(m_unk2C0, 0);
            }
            float angle = -90.0f + 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f));
            if (normal.m_y < 0.0f) {
                angle = 180.0f - angle;
            }
            Vec3f rot(0.0f, 0.0f, angle);
            rot += m_unk2F8;
            posture.setRot(&rot, 0);
            for (s32 i = 0; i < static_cast<s32>(m_kineticEnergyInstanceManager->size()); i++) {
                if (i != 9) {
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
    } else if (m_unk2C0 & 8) {
        Vec2f normal;
        normal = ground.getTouchNormal(8, 0);
        if (normal.lengthSq() < 1e-05f) {
            normal.m_x = 0.0f;
            normal.m_y = 1.0f;
        }
        float angle = -90.0f + 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f));
        if (item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel) > 1e-05f) {
            if (situation == Situation_Ground) {
                if (!m_energy3.isEnable()) {
                    m_energy3.enable();
                }
                if (m_energy7.isEnable()) {
                    m_energy3.m_speed = m_energy3.getSpeed() + Vec2f(m_energy7.getSpeed().m_x, 0.0f);
                    m_energy7.clearSpeed();
                    m_energy7.disable();
                }
                if (m_moveEnergy.isEnable()) {
                    m_energy3.m_speed = m_energy3.getSpeed() + Vec2f(m_moveEnergy.getSpeed().m_x, 0.0f);
                    m_moveEnergy.resetEnergy(Vec2f(0.0f, 0.0f));
                }
            }
            if (situation == Situation_Ground && static_cast<float>(__fabs(angle)) > 8.0f && m_slopeType != itParam::Slope_Keep_Angle) {
                Vec2f accel(normal.m_x, -normal.m_y);
                accel *= 0.05f * item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel);
                float brake = item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
                if (!m_energy3.isEnable()) {
                    m_energy3.enable();
                }
                m_energy3.m_accel = Vec2f(accel.m_x, 0.0f);
                m_energy3.m_brake = Vec2f(brake, brake);
            } else {
                float brake = item->getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
                m_energy3.m_accel = m_energy3.m_accel * 0.7f;
                m_energy3.m_brake = Vec2f(brake, brake);
            }
        }
        if (!work.isFlag(BaseItem::Instance::Work::Flag_Reflect_Ground)) {
            switch (m_slopeType) {
                case itParam::Slope_Slant:
                case itParam::Slope_Slant_Smooth: {
                    Vec3f now;
                    now = posture.getRot(0);
                    Vec3f rot;
                    rot.m_x = m_unk2F8.m_x;
                    rot.m_y = m_unk2F8.m_y;
                    rot.m_z = m_unk2F8.m_z;
                    if (static_cast<float>(__fabs(m_unk2F8.m_y)) < 0.01f) {
                        rot.m_y = now.m_y;
                    }
                    rot.m_z += angle;
                    if (m_slopeType == itParam::Slope_Slant_Smooth) {
                        Vec3f next = vec3fInterporateRot(&now, &rot, 0.3f);
                        posture.setRot(&next, 0);
                    } else {
                        posture.setRot(&rot, 0);
                        posture.fixRot();
                    }
                    break;
                }
                case itParam::Slope_Up:
                    posture.setRot(&m_unk2F8, 0);
                    posture.fixRot();
                    break;
                case itParam::Slope_Slant_Keep_Y_Rot: {
                    Vec3f diff = posture.getRot(0) - m_unk2F8;
                    float z = diff.m_z;
                    float rad = 0.0174532924f * z;
                    Vec2f dir(0.0f, 0.0f);
                    mtSinCosf(rad, &dir.m_y, &dir.m_x);
                    float now = 57.29578f * dir.angle(&Vec2f(1.0f, 0.0f)) - 0.01f;
                    float next = 0.0f;
                    bool isTurn = false;
                    if (now > 90.0f && now < 180.0f) {
                        isTurn = true;
                        next = now - 0.2f * now - 10.0f;
                        if (next < 0.0f) {
                            next = 0.0f;
                        }
                    } else if (now < -90.0f && now > -180.0f) {
                        isTurn = true;
                        next = 10.0f + (now - 0.2f * now);
                        if (next > 0.0f) {
                            next = 0.0f;
                        }
                    }
                    if (isTurn) {
                        next += 0.01f;
                        diff.m_z = next;
                        posture.setRot(&(diff + m_unk2F8), 0);
                        posture.fixRot();
                    }
                    break;
                }
                case itParam::Slope_None:
                case itParam::Slope_Keep_Angle:
                    break;
            }
        }
    }
}

// Map (sora_enemy): Vec2f::reflection, written as in em_kinetic_module_impl.cpp: vec reflected on the line of normal.
static inline void vec2fReflection(const Vec2f* normal, const Vec2f* vec, Vec2f* out) {
    *out = *vec - *normal * 2.0f * (normal->m_x * vec->m_x + normal->m_y * vec->m_y);
}
// MATCH-ONLY: the original expands the reflection one inline level deeper here, which orders the stack slots of its temporaries.
static inline void vec2fReflectionOf(const Vec2f* normal, const Vec2f* vec, Vec2f* out) {
    vec2fReflection(normal, vec, out);
}

int itKineticModuleImpl::reflectSpeedBound(soModuleAccesser* moduleAccesser, Vec2f* __restrict speed, int boundKind, bool isRolling) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    int result = 0;
    if (m_unk2C0 != 0) {
        int touch = 0;
        if (speed->m_y <= 0.0f && (m_unk2C0 & 0xC8)) {
            touch = m_unk2C0 & 0xC8;
        } else if (speed->m_y > 0.0f && (m_unk2C0 & 0x31)) {
            touch = m_unk2C0 & 0x31;
        }
        if (speed->m_x < 0.0f && (m_unk2C0 & 0x52)) {
            touch |= m_unk2C0 & 0x52;
        } else if (speed->m_x > 0.0f && (m_unk2C0 & 0xA4)) {
            touch |= m_unk2C0 & 0xA4;
        }
        int normalFlag = touch;
        if ((touch & 8) && (item->getEmbeddedModuleAccesser().getSituationModule().getKind() == Situation_Ground && (touch & 0xF6))) {
            normalFlag = touch & ~8;
        }
        if (normalFlag == 0) {
            return 0;
        }
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(normalFlag, 0);
        Vec2f bound(0.0f, 0.0f);
        vec2fReflectionOf(&normal, speed, &bound);
        if ((touch & 0xC8) && (boundKind & 1)) {
            result |= 1;
            bound.m_x *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_X);
            bound.m_y *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_Y);
            if (isRolling && (m_unk2C0 & 6)) {
                if (fabsInline(bound.m_x) < 0.4f * item->getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                    bound.m_x = 0.0f;
                }
            }
            if ((m_kineticFlag.m_mask & 0x100) || isRolling) {
                if (fabsInline(bound.m_y) < item->getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                    bound.m_y = 0.0f;
                }
            } else if (static_cast<const float&>(bound.m_y) > 0.0f) { // MATCH-ONLY: length() reads the speed again
                if (bound.length() < item->getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                    bound.m_y = 0.0f;
                }
            }
            if (bound.m_y < 0.0f) {
                bound.m_y = -bound.m_y;
            }
            speed->m_x = bound.m_x;
            speed->m_y = bound.m_y;
        } else if ((touch & 0xF6) && (boundKind & 4)) {
            result |= 4;
            bound.m_x *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Wall_Mul_X);
            bound.m_y *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Wall_Mul_Y);
            float speedX = fabsDouble(bound.m_x);
            if (m_unk2C0 & 0xA4) {
                bound.m_x = -speedX;
            } else if (m_unk2C0 & 0x52) {
                bound.m_x = speedX;
            }
            speed->m_x = bound.m_x;
            speed->m_y = bound.m_y;
        } else if ((touch & 0x31) && (boundKind & 8)) {
            result |= 8;
            bound.m_x *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Ceiling_Mul_X);
            bound.m_y *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Ceiling_Mul_Y);
            speed->m_x = bound.m_x;
            speed->m_y = bound.m_y;
        }
    }
    return result;
}

void itKineticModuleImpl::initializeRolling(soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    moduleAccesser->getSituationModule().getKind();
    Vec3f speed(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    speed.m_x += m_energy3.getSpeed().m_x;
    m_energy3.resetEnergy(-1, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_energy3.m_limit = Vec2f(5.0f, 1.0f);
    m_energy3.m_speed = Vec2f(speed.m_x, 0.0f);
    m_energy3.enable();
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
    BaseItem& itemRef = static_cast<BaseItem&>(moduleAccesser->getStageObject());
    BaseItem* item = &itemRef;
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    bool isFixRot = false;
    bool isReaction = work.isFlag(BaseItem::Instance::Work::Flag_Reaction);
    bool isGround = (m_unk2C0 & 8) != 0;
    float angle = 0.0f;
    Vec2f normal(0.0f, 1.0f);
    if (isGround) {
        normal = moduleAccesser->getGroundModule().getTouchNormal(8, 0);
        angle = 57.29578f * Vec2f(0.0f, 1.0f).angle(&normal);
    }
    if (static_cast<u32>(m_unk2C0) != static_cast<u32>(m_unk2C4)) {
        int boundKind = item->getParam(static_cast<itValueAccesser::ParamInt>(0x5B6C));
        if (m_unk2C0 != 0) {
            if (m_slopeType != itParam::Slope_Keep_Angle && (boundKind & 0xD)) {
                Vec2f speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
                if (m_energy7.isEnable()) {
                    speed += m_energy7.getSpeed();
                }
                if (m_energy3.isEnable()) {
                    speed += m_energy3.getSpeed();
                }
                int bound = reflectSpeedBound(moduleAccesser, &speed, boundKind, true);
                if (bound != 0) {
                    if (moduleAccesser->getSituationModule().getKind() == Situation_Ground) {
                        m_energy3.m_speed = Vec2f(speed.m_x, 0.0f);
                        speed.m_x = 0.0f;
                    } else if (m_energy3.isEnable()) {
                        m_energy3.clearSpeed();
                    }
                    if (m_energy7.isEnable()) {
                        m_energy7.m_speed = Vec2f(speed.m_x, 0.0f);
                        m_moveEnergy.resetEnergy(Vec2f(0.0f, 0.0f));
                    } else {
                        m_moveEnergy.resetEnergy(Vec2f(speed.m_x, 0.0f));
                    }
                    if (m_gravityEnergy.isEnable()) {
                        m_gravityEnergy.resetEnergy(Vec2f(0.0f, speed.m_y));
                    } else {
                        m_moveEnergy.resetEnergy(Vec2f(0.0f, speed.m_y));
                    }
                    if (speed.length() > 0.01f && (!(bound & 1) || speed.m_y > 0.0f)) {
                        if (bound & 4) {
                            m_rotEnergy.m_speed = m_rotEnergy.getRotation() * -1.0f;
                        }
                        work.setInt(bound, BaseItem::Instance::Work::Int_Bound_Flag);
                        item->requestAnimEvent(BaseItem::AnimCmd::Event_Bound);
                    }
                }
                if (isReaction) {
                    isFixRot = true;
                }
            }
            float lengthSq = m_rotEnergy.getRotation().lengthSq();
            float length;
            if (static_cast<float>(__fabs(lengthSq)) <= 1.17549435e-38f) {
                length = 0.0f;
            } else {
                length = lengthSq * rsqrtf(lengthSq);
            }
            float value = 2.5f + 0.05f * length;
            Vec3f brake(value, value, value);
            m_rotEnergy.m_brake = brake;
        } else {
            Vec3f brake(0.0f, 0.0f, 0.02f);
            m_rotEnergy.m_brake = brake;
        }
    }
    Vec2f speed = m_energy3.getSpeed();
    float speedX = speed.m_x;
    if (m_moveEnergy.isEnable()) {
        speedX += m_moveEnergy.getSpeed().m_x;
    }
    if (m_energy7.isEnable()) {
        speedX += m_energy7.getSpeed().m_x;
    }
    if (m_energy3.isEnable()) {
        speedX += m_energy3.getSpeed().m_x;
    }
    if (isGround) {
        if (angle > 5.0f) {
            isFixRot = true;
        } else if (isReaction && static_cast<float>(__fabs(speedX)) > 0.1f) {
            isFixRot = true;
        }
    }
    if (isReaction) {
        isFixRot = true;
    }
    if (isGround) {
        Vec2f accel(normal.m_x * item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Accel), 0.0f);
        if (m_unk2C0 & 2) {
            if (speed.m_x < 0.0f) {
                speed.m_x = 0.0f;
            }
            if (speedX < 0.0f) {
                speedX = 0.0f;
            }
        } else if (m_unk2C0 & 4) {
            if (speed.m_x > 0.0f) {
                speed.m_x = 0.0f;
            }
            if (speedX > 0.0f) {
                speedX = 0.0f;
            }
        }
        float brakeX = item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Brake);
        Vec2f brake(brakeX, brakeX);
        m_energy3.enable();
        m_energy3.m_accel = accel;
        m_energy3.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Rot_Limit_Speed_X), 1.0f);
        m_energy3.m_stableSpeed = Vec2f(0.0f, 0.0f);
        m_energy3.m_brake = brake;
        m_energy3.m_speed = speed;
    } else if (m_energy3.isEnable()) {
        m_moveEnergy.resetEnergy(m_moveEnergy.getSpeed() + m_energy3.getSpeed());
        m_energy3.clearSpeed();
        m_energy3.m_accel = Vec2f(0.0f, 0.0f);
        m_energy3.disable();
    }
    if (isFixRot) {
        moduleAccesser->getWorkManageModule().onFlag(BaseItem::Instance::Work::Flag_Reaction);
        Vec3f rot = posture.getRot(0);
        Vec3f target = m_unk2F8;
        target.m_z += rot.m_z;
        Vec3f next(0.0f, 0.0f, 0.0f);
        rot.slerp(&target, &next, 0.1f);
        next.m_z -= 10.0f * speedX;
        posture.setRot(&next, 0);
    } else {
        Vec3f rot = posture.getRot(0);
        Vec3f target(0.0f, 0.0f, rot.m_z);
        if (m_slopeType == itParam::Slope_Slant || m_slopeType == itParam::Slope_Slant_Smooth) {
            target.m_z = angle;
        } else {
            target.m_z = 0.0f;
        }
        Vec3f next(0.0f, 0.0f, 0.0f);
        rot.slerp(&target, &next, 0.15f);
        posture.setRot(&next, 0);
    }
}

void itKineticModuleImpl::onProcessMapCorrection(soModuleAccesser* moduleAccesser) {
    if (m_kineticType == 3) {
        BaseItem& itemRef = static_cast<BaseItem&>(moduleAccesser->getStageObject());
        BaseItem* item = &itemRef;
        soGroundModule& ground = moduleAccesser->getGroundModule();
        soPostureModule& posture = moduleAccesser->getPostureModule();
        soWorkManageModule& work = moduleAccesser->getWorkManageModule();
        Vec3f prevPos = posture.getPrevPos();
        Vec3f pos = posture.getPos();
        Vec3f dir = pos - prevPos;
        float lengthSq = dir.lengthSq();
        float length;
        if (static_cast<float>(__fabs(lengthSq)) <= 1.17549435e-38f) {
            length = 0.0f;
        } else {
            length = lengthSq * rsqrtf(lengthSq);
        }
        if (length < 0.15f) {
            if (dir.m_y < 0.01f && length < 0.075f) {
                dir.m_y = -0.15f;
            }
            dir.normalize();
            Vec3fScale(&dir, &dir, 0.15f);
        }
        if ((m_unk308 & 1) && dir.m_y < 0.01f && dir.m_y > -0.15f) {
            dir.m_y = -0.15f;
        }
        Vec3f hitPos;
        Vec3f hitNormal;
        if (ground.rayCheck(&prevPos, &dir, &m_unk30C, &hitPos, &hitNormal, true)) {
            pos = hitPos + hitNormal * 0.11f;
            pos.m_z = 0.0f;
            posture.setPos(&pos);
            if (!(m_unk308 & 1)) {
                int seId = work.getInt(BaseItem::Instance::Work::Int_SE_Bound_Id);
                if (seId != 0) {
                    moduleAccesser->getSoundModule().playSE(static_cast<SndID>(seId), false, false, 0);
                }
                Vec2f speed = m_moveEnergy.getSpeed() + m_gravityEnergy.getSpeed();
                if (m_energy7.isEnable()) {
                    speed += m_energy7.getSpeed();
                }
                if (m_energy3.isEnable()) {
                    speed += m_energy3.getSpeed();
                }
                Vec2f bound;
                vec2fReflectionOf(&Vec2f(hitNormal), &speed, &bound);
                bound.m_x *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_X);
                bound.m_y *= item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Mul_Y);
                if (bound.m_y > 0.0f) {
                    if (bound.length() < item->getParam(itValueAccesser::Specialized_Param_Float_Bound_MinSpeed)) {
                        bound.m_y = 0.0f;
                    }
                }
                if (m_energy7.isEnable()) {
                    m_energy7.m_speed = Vec2f(bound.m_x, 0.0f);
                    m_moveEnergy.resetEnergy(Vec2f(0.0f, 0.0f));
                } else {
                    m_moveEnergy.resetEnergy(Vec2f(bound.m_x, 0.0f));
                }
                const Vec2f& reflected = bound; // MATCH-ONLY: a reference, so that y is read again for the length below
                m_gravityEnergy.resetEnergy(Vec2f(0.0f, reflected.m_y));
                if (bound.length() > 0.01f) {
                    work.onFlag(BaseItem::Instance::Work::Flag_Reflect_Ground);
                }
            }
            m_unk308 |= 1;
        } else {
            m_unk30C = 0xFFFF;
            m_unk308 &= ~1;
        }
    }
}

void itKineticModuleImpl::setAIMoveEnergy(Vec3f* __restrict speed, Vec3f* __restrict limit, Vec3f* __restrict stableSpeed, Vec3f* __restrict accel, Vec3f* __restrict brake,
                                       soModuleAccesser* moduleAccesser) {
    m_aiMoveEnergy.resetEnergy(-1, Vec2f(speed->m_x, speed->m_y), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_aiMoveEnergy.m_accel = Vec2f(accel->m_x, accel->m_y);
    m_aiMoveEnergy.m_brake = Vec2f(brake->m_x, brake->m_y);
    m_aiMoveEnergy.m_stableSpeed = Vec2f(stableSpeed->m_x, stableSpeed->m_y);
    m_aiMoveEnergy.m_limit = Vec2f(limit->m_x, limit->m_y);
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
        if (m_energy3.isEnable()) {
            sum += m_energy3.getSpeed();
        }
        if (m_aiMoveEnergy.isEnable()) {
            sum += m_aiMoveEnergy.getSpeed();
        }
        if (m_energy6.isEnable()) {
            sum += m_energy6.getSpeed();
        }
        if (m_energy7.isEnable()) {
            sum += m_energy7.getSpeed();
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
            sum += s;
        }
        if (m_windEnergy.isEnable()) {
            Vec3f s = m_windEnergy.getSpeed3f();
            sum += s;
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            Vec3f s = m_groundMovementEnergy.getSpeed3f();
            sum += s;
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            Vec3f s = m_moveEnergy.getSpeed3f();
            sum += s;
        }
        if (m_gravityEnergy.isEnable()) {
            Vec3f s = m_gravityEnergy.getSpeed3f();
            sum += s;
        }
        if (m_energy3.isEnable()) {
            Vec3f s = m_energy3.getSpeed3f();
            sum += s;
        }
        if (m_aiMoveEnergy.isEnable()) {
            Vec3f s = m_aiMoveEnergy.getSpeed3f();
            sum += s;
        }
        if (m_energy6.isEnable()) {
            Vec3f s = m_energy6.getSpeed3f();
            sum += s;
        }
        if (m_energy7.isEnable()) {
            Vec3f s = m_energy7.getSpeed3f();
            sum += s;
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
        if (m_energy3.isEnable()) {
            m_energy3.mulSpeed(speed);
        }
        if (m_aiMoveEnergy.isEnable()) {
            m_aiMoveEnergy.mulSpeed(speed);
        }
        if (m_energy6.isEnable()) {
            m_energy6.mulSpeed(speed);
        }
        if (m_energy7.isEnable()) {
            m_energy7.mulSpeed(speed);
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
            sum += rot;
        }
        if (m_aiRotEnergy.isEnable()) {
            Vec3f rot = m_aiRotEnergy.getRotation();
            sum += rot;
        }
    }
    return sum;
}

bool itKineticModuleImpl::isTouchDown(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getSituationModule().getKind() == Situation_Ground || (m_unk308 & 1)) {
        return true;
    }
    return false;
}

void itKineticModuleImpl::setAIRotEnergy(Vec3f* __restrict rot, Vec3f* __restrict brake, soModuleAccesser* moduleAccesser) {
    m_aiRotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), *rot, moduleAccesser);
    m_aiRotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_aiRotEnergy.m_brake = *brake;
    m_aiRotEnergy.enable();
}

bool itKineticModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return soKineticModuleImpl::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    if (acmd->getGroup() != 'f' || acmd->getType() <= -1 || acmd->getType() >= 12) {
        return soKineticModuleImpl::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    int argNum = acmd->getArgNum();
    soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
    switch (acmd->getType()) {
        case 0: {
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
            bool isAddGravity = argNum > 12 ? args.getBool(12) : true;
            if (isAddGravity && m_gravityEnergy.isEnable()) {
                Vec2f gravity = m_gravityEnergy.getSpeed();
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
            setAIRotEnergy(&rot, &brake, moduleAccesser);
            return true;
        }
        case 2: {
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
            m_unk2D0 = 2;
            return true;
        }
        case 5: {
            if (argNum < 1 && argNum > 5) {
                return true;
            }
            int moveType = args.getInt(0);
            Vec2f param(0.0f, 0.0f);
            if (argNum > 1) {
                param.m_x = args.getFloat(1);
            }
            if (argNum > 2) {
                param.m_y = args.getFloat(2);
            }
            Vec2f speed(0.0f, 0.0f);
            if (argNum > 3) {
                speed.m_x = args.getFloat(3);
            }
            if (argNum > 4) {
                speed.m_y = args.getFloat(4);
            }
            if (moveType >= 0 && moveType < 7) {
                m_unk2D0 = moveType;
                m_unk2DC = param;
                m_unk2D4 = speed;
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
            float rate = args.getFloat(0);
            if (rate >= 0.0f && rate <= 1.0f) {
                m_unk2E4 = rate;
            }
            return true;
        }
        case 10: {
            if (argNum != 1) {
                return true;
            }
            float rate = args.getFloat(0);
            if (rate >= 0.0f && rate <= 1.0f) {
                m_unk2E8 = rate;
            }
            return true;
        }
        case 9:
            if (argNum != 1) {
                return true;
            }
            m_unk2F4 = args.getBool(0);
            return true;
        case 7:
            for (s32 i = 0; i < static_cast<s32>(m_kineticEnergyInstanceManager->size()); i++) {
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
            m_unk2F8.m_x = args.getFloat(0);
            m_unk2F8.m_y = args.getFloat(1);
            m_unk2F8.m_z = args.getFloat(2);
            return true;
    }
    return false;
}

// The debug text itself is not drawn in the release build; only the layout of its lines is left.
void itKineticModuleImpl::onDebugRender(Vec2f* pos, Vec2f* charSize) {
    float startX = pos->m_x;
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Rot     sp") + 17);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Outer   sp") + 17);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Gravity sp") + 7);
    pos->m_x += charSize->m_x * (strlen(" ac") + 7);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Ground  sp") + 12);
    pos->m_x += charSize->m_x * (strlen(" ac") + 12);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("AI Move sp") + 12);
    pos->m_x += charSize->m_x * (strlen(" ac") + 12);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("AI Rot  sp") + 17);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Motion  sp") + 17);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Stop    sp") + 12);
    pos->m_x += charSize->m_x * (strlen(" ac") + 12);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Jostle  sp") + 12);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Gr Move sp") + 12);
    pos->m_x += charSize->m_x;
    pos->m_x += 4.0f * charSize->m_x;
    pos->m_x += charSize->m_x * (strlen("Wind sp") + 12);
    pos->m_y += charSize->m_y;
    pos->m_x = startX;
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

// TODO: clean up: these calls only stand in for the module's use of its energy members (the constructor and the
// energy users are not decompiled yet); they make the unit put out the energies' inline functions.
#pragma dont_inline on
void itKineticModuleImpl_useEnergies(void* p, itKineticEnergy3f* e3f, itKineticEnergyGravity* eg, itKineticEnergy* e,
                                     const Vec2f& v2, const Vec3f& v3) {
    new (p) itKineticRotEnergy3f();
    e3f->itKineticEnergy3f::getSpeed3f();
    e3f->itKineticEnergy3f::clearSpeed();
    e3f->itKineticEnergy3f::getSpeed();
    e3f->itKineticEnergy3f::onConsiderGroundFriction();
    e3f->itKineticEnergy3f::offConsiderGroundFriction();
    eg->itKineticEnergyGravity::clearSpeed();
    eg->itKineticEnergyGravity::getSpeed();
    eg->itKineticEnergyGravity::resetEnergy(0, v2, v3, NULL);
    e->itKineticEnergy::getSpeed();
    e->itKineticEnergy::resetEnergy(0, v2, v3, NULL);
    e->itKineticEnergy::clearSpeed();
    delete e3f;
    delete eg;
    delete e;
    delete (itKineticEnergyInterface*)p;
    delete (itKineticEnergyStop*)p;
    delete (soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>*)p;
}
#pragma dont_inline reset
#endif
