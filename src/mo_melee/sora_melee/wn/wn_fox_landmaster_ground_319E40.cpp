#define SO_STATUS_KINETIC_SLOT
#define WN_FOX_LAND_MASTER_SHELL_FULL
#define FT_MODULE_BUILDER
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the article destructor expands the empty soParamAccesser base destructor
#define WN_FOX_LAND_MASTER_UNIT
#define WN_FOX_LAND_MASTER_GROUND_UNIT
#define WN_FOX_LAND_MASTER_TRANSACTOR_OUTLINE
#define WN_ANIMCMD_UNIT5_SELECT
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_INSIDE_EVENT_NULL_TAIL
#define SO_SHAKE_TERM_CTOR
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define WN_ATTACK_ABSOLUTE_DTOR_INLINE
#define SO_NULLABLE_INLINE_CTOR
#define WN_ANIMCMD_UNIT_CTOR_OUTLINE
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_STACK_PTR
#define WN_ACCESSER_CTOR_INLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/fox/wn_fox_blaster.h>
#include <wn/fox/wn_fox_land_master.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_module_hyp.h>
#include <types.h>

// The kinetic transactor and the ground module are two original objects (each has its own 1.0f). BYTES: the transactor
// comes first here because its functions address its constants from the start of the pool.
// HYPOTHESIS: the transactor reaches an energy of the pools through the pool level selected by an empty
// soIntToType<pool level> tag; the normal energy is the first level (the base of the top one), the gravity the top level.
typedef soLineInvertHierarchy<soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> >,
                                         soTypeListNullType>,
                              soInstancePool, soInstancePoolRoot, soTypeListNullType, 0>
    wnFoxLandMasterNormalPools;
static inline soKineticEnergyNormal* getEnergy(wnFoxLandMasterKineticPools* pools, const soIntToType<0>& tag) {
    wnFoxLandMasterNormalPools& normalPools = *pools;
    return normalPools.getEnergy(tag);
}
static inline wnKineticEnergyGravity* getEnergy(wnFoxLandMasterKineticPools* pools, const soIntToType<1>& tag) {
    return pools->getEnergy(tag);
}

void wnFoxLandMasterKineticTransactor::changeKinetic(int kineticType, wnFoxLandMasterKineticPools* pools,
                                                     soModuleAccesser* acc) {
    if (kineticType <= 0x1F) {
        wnKineticTransactor::changeKinetic(kineticType, pools, acc);
        return;
    }
    // HYPOTHESIS: the modes 0x24 to 0x27 set nothing up, but each keeps its own case (the jump table covers 0x20 to 0x27).
    switch (kineticType) {
    case 0x20: {
        wnFoxLandMasterKineticTransactor empty = {};
        empty.changeKineticSub(pools, acc);
        break;
    }
    case 0x21: {
        const wnFoxLandMasterKineticTransactor empty = {};
        empty.changeKineticSub(pools, acc);
        break;
    }
    case 0x22: {
        wnFoxLandMasterKineticTransactor empty = {};
        empty.fn_27_31A5BC(pools, acc);
        break;
    }
    case 0x23: {
        const wnFoxLandMasterKineticTransactor empty = {};
        empty.fn_27_31A79C(pools, acc);
        break;
    }
    case 0x24: {
        wnFoxLandMasterKineticTransactor empty = {};
        break;
    }
    case 0x25: {
        const wnFoxLandMasterKineticTransactor empty = {};
        break;
    }
    case 0x26: {
        wnFoxLandMasterKineticTransactor empty = {};
        break;
    }
    case 0x27: {
        const wnFoxLandMasterKineticTransactor empty = {};
        break;
    }
    }
}

void wnFoxLandMasterKineticTransactor::changeKineticSub(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) {
    soKineticModule& kinetic = acc->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    kinetic.unableEnergyAll();
    soParamAccesser* params = static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser());
    params->getParamFloat(acc, 0xFA2, 0);
    float value = params->getParamFloat(acc, 0xFA1, 0);
    float length = speed.length();
    soKineticEnergyNormal* energy = getEnergy(pools, soIntToType<0>());
    int dir = speed.m_x < 0.0f ? -1 : 1;
    energy->m_speed = Vec2f(length * dir, 0.0f);
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(0.0f, 0.0f);
    energy->m_speedLimit = Vec2f(value, value);
    energy->m_speedTarget = Vec2f(value, value);
    energy->enable();
}

void wnFoxLandMasterKineticTransactor::changeKineticSub(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) const {
    soKineticModule& kinetic = acc->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    kinetic.unableEnergyAll();
    soParamAccesser* params = static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser());
    float brake = params->getParamFloat(acc, 0xFA5, 0);
    float limit = params->getParamFloat(acc, 0xFA4, 0);
    float gravity = params->getParamFloat(acc, 0xFA6, 0);
    float gravityLimit = params->getParamFloat(acc, 0xFA7, 0);
    soKineticEnergyNormal* energy = getEnergy(pools, soIntToType<0>());
    float speedY = speed.m_y;
    energy->m_speed = Vec2f(speed.m_x, 0.0f);
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(brake, 0.0f);
    energy->m_speedLimit = Vec2f(limit, 0.0f);
    energy->m_speedTarget = Vec2f(limit, 0.0f);
    energy->enable();
    wnKineticEnergyGravity* fall = getEnergy(pools, soIntToType<1>());
    fall->m_speedY = speedY;
    fall->m_gravity = -gravity;
    fall->m_speedLimit = gravityLimit;
    fall->enable();
}

// HYPOTHESIS: 0.017453292f is the factor from degrees to radians.
void wnFoxLandMasterKineticTransactor::fn_27_31A5BC(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) {
    soKineticModule& kinetic = acc->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    kinetic.unableEnergyAll();
    soParamAccesser* params = static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser());
    float slope = acc->getWorkManageModule().getFloat(0x11000006);
    float limit = params->getParamFloat(acc, 0xFA1, 0);
    float angle = slope * acc->getPostureModule().getLr();
    Vec2f dir(1.0f, 0.0f);
    dir.rot(0.017453292f * angle, &dir);
    speed.m_x = speed.m_x * dir.m_x;
    speed.m_y = speed.m_y * dir.m_y;
    soKineticEnergyNormal* energy = getEnergy(pools, soIntToType<0>());
    energy->m_speed = Vec2f(speed.m_x, speed.m_y);
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(0.0f, 0.0f);
    energy->m_speedLimit = Vec2f(limit, limit);
    energy->m_speedTarget = Vec2f(0.0f, 0.0f);
    energy->enable();
}

void wnFoxLandMasterKineticTransactor::fn_27_31A79C(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) const {
    soKineticModule& kinetic = acc->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    kinetic.unableEnergyAll();
    const wnFoxLandMasterParam* param = dynamic_cast<wnFoxLandMaster&>(acc->getStageObject()).getParam();
    float absX = __fabsf(speed.m_x);
    if (absX > param->unk64) {
        int dir = speed.m_x < 0.0f ? -1 : 1;
        speed.m_x = param->unk64 * dir;
    }
    float absY = __fabsf(speed.m_y);
    if (absY > param->unk68) {
        int dir = speed.m_y < 0.0f ? -1 : 1;
        speed.m_y = param->unk64 * dir;
    }
    if (acc->getWorkManageModule().isFlag(0x12000003)) {
        speed.m_y += param->unk5C;
    } else if (speed.m_y < 0.0f) {
        speed.m_y += param->unk60;
    }
    float speedY;
    float limit = param->unk80;
    float speedX = __fabsf(speed.m_x);
    if (limit < speedX) {
        limit = speedX;
    }
    soKineticEnergyNormal* energy = getEnergy(pools, soIntToType<0>());
    speedY = speed.m_y;
    energy->m_speed = Vec2f(speed.m_x, 0.0f);
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(param->unk14, 0.0f);
    energy->m_speedLimit = Vec2f(limit, 0.0f);
    energy->m_speedTarget = Vec2f(param->unk80, 0.0f);
    energy->enable();
    wnKineticEnergyGravity* fall = getEnergy(pools, soIntToType<1>());
    fall->m_speedY = speedY;
    fall->m_gravity = -param->unk84;
    fall->m_speedLimit = param->unk88;
    fall->enable();
}

void wnFoxLandMasterKineticTransactor::updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    if (!energy->isEnable() || energy->isSuspend() == true) {
        return;
    }
    int kineticType = acc->getKineticModule().getKineticType();
    const wnFoxLandMasterParam* param = dynamic_cast<wnFoxLandMaster&>(acc->getStageObject()).getParam();
    float stick = acc->getControllerModule().getStickX();
    float lr = acc->getPostureModule().getLr();
    if (acc->getSituationModule().getKind() == 0) {
        float slope = acc->getWorkManageModule().getFloat(0x11000006);
        Vec2f speed = energy->getSpeed();
        float length = speed.length();
        Vec2f accel(0.0f, 0.0f);
        if (kineticType == 0x22) {
            stick = 0.0f;
        }
        if (0.0f != stick) {
            accel.m_x = param->unk0 * stick;
        } else if (0.0f != speed.m_x) {
            if (length >= param->unk8) {
                int dir = speed.m_x < 0.0f ? -1 : 1;
                accel.m_x = -(param->unk8 * dir);
            } else {
                int dir = speed.m_x < 0.0f ? -1 : 1;
                accel.m_x = -(length * dir);
            }
        }
        if (0.0f != speed.m_x) {
            int dir = speed.m_x < 0.0f ? -1 : 1;
            speed.m_x = length * dir;
        }
        speed.m_y = 0.0f;
        speed.rot(0.017453292f * (slope * lr), &speed);
        accel.rot(0.017453292f * (slope * lr), &accel);
        energy->m_speed = speed;
        energy->m_accel = accel;
    } else {
        float accelX;
        if (0.0f != stick) {
            accelX = param->unkC;
            accelX *= stick;
        } else {
            float speedX = lr * energy->getSpeed().m_x;
            float brake = param->unk14;
            if (__fabs(speedX) >= brake) {
                int dir = speedX < 0.0f ? -1 : 1;
                accelX = brake * -(float)dir;
            } else {
                accelX = -speedX;
            }
        }
        energy->m_accel = Vec2f(accelX, 0.0f);
    }
    energy->updateEnergy(acc);
}

void wnFoxLandMasterKineticTransactor::updateEnergy(wnKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (!energy->isEnable() || energy->isSuspend() == true) {
        return;
    }
    const wnFoxLandMasterParam* param = dynamic_cast<wnFoxLandMaster&>(acc->getStageObject()).getParam();
    if (acc->getKineticModule().getKineticType() == 0x23) {
        float gravity = -param->unk84;
        if (acc->getWorkManageModule().isFlag(0x22000005)) {
            Vec2f speed = energy->getSpeed();
            if (speed.m_y > param->unk74) {
                gravity += param->unk78;
            } else {
                gravity += param->unk6C;
            }
            if (speed.m_y > param->unk94) {
                speed.m_y = param->unk94;
            }
        }
        energy->m_gravity = gravity;
    }
    energy->updateEnergy(acc);
}

wnFoxLandMasterGroundModuleImpl::wnFoxLandMasterGroundModuleImpl(soModuleAccesser* acc, soArray<soGroundShapeImpl>* shapes,
                                                                 soGroundConditionChecker* checker,
                                                                 soEventObserverRegistrationDesc* regDesc) :
    soGroundModuleImpl(acc, shapes, checker, regDesc) { }

wnFoxLandMasterGroundModuleImpl::~wnFoxLandMasterGroundModuleImpl() { }

// BYTES: updateVtxFromNode expands this loop; update spells it out with the mode folded to zero.
static inline void moveVtxFromNodes(wnFoxLandMasterGroundModuleImpl* self, u32 mode) {
    u32 i;
    u32 num;
    const wnFoxLandMasterGroundModuleImpl::VtxNodeData* data;
    const wnFoxLandMasterGroundModuleImpl::VtxNode* node;
    if (self->m_moduleAccesser->getPostureModule().getLr() == 1.0f) {
        data = self->m_vtxNodeData;
        node = data->m_entries[0];
    } else {
        data = self->m_vtxNodeData;
        node = data->m_entries[1];
    }
    num = data->m_num;
    for (i = 0; i < num; node++, i++) {
        u32 vtx = node->m_vtxIndex;
        Vec3f nodePos = self->m_moduleAccesser->getModelModule().getNodeGlobalPosition(node->m_nodeId, false);
        Vec2f pos(nodePos.m_x, nodePos.m_y);
        if (mode == 1) {
            self->initGrCollisionVertexPos(vtx, &pos);
        } else {
            self->setGrCollisionVertexPos(vtx, &pos);
        }
    }
}

void wnFoxLandMasterGroundModuleImpl::update(u32 index) {
    m_moduleAccesser->getStageObject().updateNodeSRT();
    soGroundModuleImpl::update(index);
    if (m_vtxNodeData != NULL) {
        u32 vtx;
        u32 i;
        u32 num;
        const VtxNodeData* data;
        const VtxNode* node;
        if (m_moduleAccesser->getPostureModule().getLr() == 1.0f) {
            data = m_vtxNodeData;
            node = data->m_entries[0];
        } else {
            data = m_vtxNodeData;
            node = data->m_entries[1];
        }
        num = data->m_num;
        for (i = 0; i < num; node++, i++) {
            vtx = node->m_vtxIndex;
            Vec3f nodePos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(node->m_nodeId, false);
            Vec2f pos(nodePos.m_x, nodePos.m_y);
            setGrCollisionVertexPos(vtx, &pos);
        }
    }
}

void wnFoxLandMasterGroundModuleImpl::setGrColIndexData(const VtxNodeData* data) {
    m_vtxNodeData = data;
}

void wnFoxLandMasterGroundModuleImpl::updateVtxFromNode(u32 mode) {
    if (m_vtxNodeData != NULL) {
        moveVtxFromNodes(this, mode);
    }
}

float wnFoxLandMasterGroundModuleImpl::getRotateYForGrCollisionMatrix() {
    return 90.0f;
}
