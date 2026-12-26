#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#define SO_GROUND_MODULE_IMPL_CTOR // opt-in: this unit defines the soGroundModuleImpl constructor
#define SO_GROUND_MODULE_IMPL_DEFAULT_FLAGS
#define MT_VEC2F_IMPLICIT_ASSIGN
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#include <so/ground/so_ground_module_impl.h>
#include <gr/collision/gr_collision.h>
#include <so/so_heap_module.h>
#include <so/ground/so_ground_shape_operator.h>
#include <so/ground/so_ground_util.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/stageobject.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/so_module_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <st/stage.h>
#include <st/st_utility.h>
#include <st/st_collision_attr_param.h>
#include <math.h>

// BYTES: these calls forward word-sized indices/masks to APIs whose shared
// declarations narrow them. Keep the native symbols and the full input registers.
extern "C" grCollisionJoint* getJoint__11grCollisionFUl(grCollision*, u32);
extern "C" void setTargetLineCategory__17soGroundShapeImplFUc(soGroundShapeImpl*, u32);
extern "C" bool stRayCheck__FP5Vec3fP5Vec3fP5Vec3fP5Vec3fbP11grCollisionbUc(Vec3f*, Vec3f*, Vec3f*, Vec3f*, u8, grCollision*, bool, u8);

soGroundModuleImpl::soGroundModuleImpl(soModuleAccesser* acc, soArray<soGroundShapeImpl>* shapes, soGroundConditionChecker* checker, soEventObserverRegistrationDesc* regDesc) :
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), -1),
    soAnimCmdEventObserver(5, static_cast<soEventManager&>(acc->getEventManageModule()).getManageId()) {
    m_groundShapeArray = shapes;
    m_cliffHangData = NULL;
    m_cliffBackRangeXMul = 1.0f; // HYPOTHESIS: default
    m_groundTracer = reinterpret_cast<soGroundTracer*>(regDesc);
    m_groundConditionChecker = checker;
    m_Z = 0.0f; // HYPOTHESIS: default
    m_pause = false;
    m_applied = false;
    m_fixedPos = false;
    m_detachChangeStatus = true;
    m_ignoreFriction = false;
    m_moduleAccesser = acc;
    m_collData = NULL;
    m_collision = NULL;
    m_matrixData = NULL;
    m_56_0 = false;
    m_56_1 = false;
    m_56_2 = false;
    m_collisionOn = false;
}

soGroundModuleImpl::~soGroundModuleImpl() {
    if (m_matrixData != NULL) {
        delete[] m_matrixData;
        m_matrixData = NULL;
    }
    if (m_collision != NULL) {
        delete m_collision;
        m_collision = NULL;
        if (m_groundShapeArray->size() > 0) {
            m_groundShapeArray->at(0).m_collStatus->m_collision = NULL;
        }
    }
    if (m_collData != NULL) {
        delete m_collData;
        m_collData = NULL;
    }
}

// Picks the operator that implements a shape's correct kind (Correct_None and Correct_Keep use the do-nothing operator).
static inline soGroundShapeOperator* getShapeOperator(u32 correctKind) {
    soGroundShapeOperator* op;
    switch (correctKind) {
    case soGroundShapeImpl::Correct_Ground:
        op = &g_groundShapeOperatorGround;
        break;
    case soGroundShapeImpl::Correct_Ground_Cliff_Stop:
        op = &g_groundShapeOperatorGroundCliffStop;
        break;
    case soGroundShapeImpl::Correct_Ground_Ottotto:
        op = &g_groundShapeOperatorGroundOttotto;
        break;
    case soGroundShapeImpl::Correct_Cliff:
        op = &g_groundShapeOperatorCliff;
        break;
    case soGroundShapeImpl::Correct_Air:
        op = &g_groundShapeOperatorAir;
        break;
    case soGroundShapeImpl::Correct_Air_Passable:
        op = &g_groundShapeOperatorAirPassable;
        break;
    case soGroundShapeImpl::Correct_Ground_Cliff_Stop_Front:
        op = &g_groundShapeOperatorGroundCliffStopFront;
        break;
    default:
        op = &g_groundShapeOperatorNone;
        break;
    }
    return op;
}

// HYPOTHESIS: touch masks pick the first set bit in the order up, down, left, right.
static inline grCollStatus::TouchId touchMaskToId(u8 mask) {
    grCollStatus::TouchId id;
    if (mask & grCollStatus::TOUCH_MASK_UP) {
        id = grCollStatus::Touch_Up;
    } else if (mask & grCollStatus::TOUCH_MASK_DOWN) {
        id = grCollStatus::Touch_Down;
    } else if (mask & grCollStatus::TOUCH_MASK_LEFT) {
        id = grCollStatus::Touch_Left;
    } else {
        id = grCollStatus::Touch_Up;
        if (mask & grCollStatus::TOUCH_MASK_RIGHT) {
            id = grCollStatus::Touch_Right;
        }
    }
    return id;
}

// HYPOTHESIS: the attribute parameter set's word at +8 is the ground damage record index (0 = none); the sora_melee
// function at 0x228034 (stCollisionAttrParam::getCollisionAttackData) fills the attack data and the team number from it.
struct soGroundAttrDamageView {
    char _spacer[8];
    int m_damageIndex;
};

// HYPOTHESIS: grCollision lines are 0x12-byte entries whose u16 at +0xE holds the flags.
struct soGroundLineFlagEntry {
    char _spacer[0xE];
    u16 m_flags;
    char _spacer2[2];
};

// HYPOTHESIS: m_cliffHangData points at {entries, count}; each 0x10-byte entry holds two Vec2f (cliff range a, b).
struct soGroundCliffHangEntry {
    Vec2f m_a;
    Vec2f m_b;
};

struct soGroundCliffHangData {
    soGroundCliffHangEntry* m_entries;
    u32 m_count;
};

soGroundModule::~soGroundModule() {
}

// HYPOTHESIS: the status record's word at +0xC packs the shape settings, most significant bits first.
struct soStatusGroundBits {
    u32 : 4;
    u32 correctKind : 4;
    u32 cliffCheck : 3;
    u32 : 21;
};

// A line can accept attachment only while its joint and collision are enabled.
static inline bool isGroundLineAttachable(u32 touchLineId) {
    if (touchLineId != 0xFFFF) {
        u32 lineId = touchLineId;
        grCollisionLineWork work;
        int enabled = grCollision::getLineWork(&lineId, &work) == true;
        if (enabled) {
            bool valid = work.m_collisionLine != NULL && work.m_collisionJoint != NULL && work.m_collision != NULL;
            int active;
            if (valid && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) active = 1;
            else active = 0;
            enabled = active == true;
        }
        // BYTES: invert the single-bit flag without an additional boolean normalization.
        if (enabled) enabled = work.m_collisionLine->m_noAttach ^ true;
        if (enabled) return true;
    }
    return false;
}

static inline bool isGroundShapeAttachable(soGroundShapeImpl* shape, int mask, grCollStatus::TouchId touch) {
    bool touching = (mask & (1 << touch)) != 0;
    if (touching) touching = shape->m_collStatus->isTouch(touch);
    if (touching) touching = isGroundLineAttachable(shape->m_collStatus->getTouchLineId(touch));
    return touching;
}

void soGroundModuleImpl::setup(void* p0, int taskId, u8 p2) {
    int count = m_groundShapeArray->size();
    for (int i = 0; i < count; i++) {
        grCollStatusEventReceiver* receiver = this;
        soHeapModule* heap = &m_moduleAccesser->getHeapModule();
        soGroundShapeImpl* shape = &m_groundShapeArray->at(i);
        shape->setup(taskId, ((soGroundShapeData**)((void**)p0)[0])[i], heap->getInstanceHeap(), p2, receiver);
    }
}

void soGroundModuleImpl::clean() {
    int count = m_groundShapeArray->size();
    for (int i = 0; i < count; i++) {
        m_groundShapeArray->at(i).clean();
    }
}

void soGroundModuleImpl::constructGrCollision(int resourceId, u16 fileIndex, Heaps::HeapType heap, u8 flag0, u8 flag1, u8 flag2) {
    if (m_collision == NULL) {
        if (m_collData != NULL) return;
        {
            void* bin = m_moduleAccesser->getResourceModule().getBinFile(resourceId, fileIndex, -1);
            grCollData* file = static_cast<grCollData*>(bin);
            if (file != NULL) {
                m_collData = new (heap) grCollData;
                if (m_collData != NULL) {
                    m_collData->m_vtxLen = file->m_vtxLen;
                    m_collData->m_lineLen = file->m_lineLen;
                    m_collData->m_jointLen = file->m_jointLen;
                    m_collData->m_unk1 = file->m_unk1;
                    // The file stores the three tables as offsets from its start.
                    m_collData->m_vtxDatas = (grCollData::VtxData*)((u32)file->m_vtxDatas + (u32)file);
                    m_collData->m_lineDatas = (grCollData::LineData*)((u32)file->m_lineDatas + (u32)file);
                    m_collData->m_jointDatas = (grCollData::JointData*)((u32)file->m_jointDatas + (u32)file);
                    m_collision = new (heap) grCollision(m_collData, 0, 1);
                    if (m_collision != NULL) {
                        int count = m_groundShapeArray->size();
                        for (int i = 0; i < count; i++) {
                            m_groundShapeArray->at(i).setTestPreMap(true, 1);
                        }
                        m_56_0 = flag0 & 1;
                        m_56_1 = flag1 & 1;
                        m_56_2 = flag2 & 1;
                        m_collisionOn = true;
                        u32 jointCount = m_collision->m_jointLen;
                        if (jointCount != 0) {
                            soModelModule& model = m_moduleAccesser->getModelModule();
                            m_matrixData = new (heap) u8[jointCount * sizeof(Matrix)];
                            for (u32 i = 0; i < jointCount; i++) {
                                grCollisionJoint* joint = getJoint__11grCollisionFUl(m_collision, i);
                                if (joint != NULL) {
                                    u32 nodeIndex = model.getNodeId(m_collision->getJointNodeName(i));
                                    if (nodeIndex == -1) nodeIndex = 0;
                                    joint->m_ground = NULL;
                                    joint->_0x4E = 0;
                                    joint->m_nodeIndex = nodeIndex;
                                    Matrix* matrix = &((Matrix*)m_matrixData)[i];
                                    matrix->setIdentity();
                                    joint->m_0x56_7 = true;
                                    joint->m_matrix = matrix;
                                    joint->m_0x54_3 = true;
                                    if (m_56_0) {
                                        joint->m_0x55_5 = false;
                                        joint->m_0x49 = 3;
                                    } else {
                                        joint->m_0x49 = 1;
                                    }
                                }
                            }
                        }
                        if (m_groundShapeArray->size() > 0) {
                            m_groundShapeArray->at(0).m_collStatus->m_collision = m_collision;
                        }
                    }
                }
            }
        }
    }
}

float soGroundModuleImpl::getRotateYForGrCollisionMatrix() {
    return m_moduleAccesser->getPostureModule().getRotYLr();
}

void soGroundModuleImpl::updateCheckGrCollision() {
    grCollision* collision;
    if (m_collData == NULL || (collision = m_collision) == NULL) {
        return;
    }
    if (m_collisionOn) {
        if (!collision->m_isEnabled) {
            collision->setEnable();
        }
    }
    if (m_collision->m_isEnabled) {
        if (!m_collision->m_noUpdate) {
            updateGrCollisionMatrix();
            m_collision->update();
        }
    }
}

void soGroundModuleImpl::updateGrCollisionMatrix() {
    if (m_collData == NULL || m_collision == NULL) return;
    if (m_56_0) return;
    Matrix rotation(true);
    if (m_56_1) rotation.setRotateY(-(0.017453292f * getRotateYForGrCollisionMatrix()));
    soModelModule& model = m_moduleAccesser->getModelModule();
    m_moduleAccesser->getStageObject().updateNodeSRT();
    u32 count = m_collision->m_jointLen;
    for (u32 i = 0; i < count; i++) {
        grCollisionJoint* joint = getJoint__11grCollisionFUl(m_collision, i);
        if (joint != NULL) {
            Matrix* matrix = &reinterpret_cast<Matrix*>(m_matrixData)[i];
            model.getNodeGlobalMtx(joint->m_nodeIndex, matrix, false);
            if (m_56_1) {
                if (m_56_2) matrix->mul(&rotation, matrix);
                else {
                    Vec3f translation = matrix->getTranslation();
                    Vec3f zero(0.0f, 0.0f, 0.0f);
                    matrix->m[0][3] = zero.m_x;
                    matrix->m[1][3] = zero.m_y;
                    matrix->m[2][3] = zero.m_z;
                    rotation.mul(matrix, matrix);
                    matrix->m[0][3] = translation.m_x;
                    matrix->m[1][3] = translation.m_y;
                    matrix->m[2][3] = translation.m_z;
                }
            }
        }
    }
}

grCollision* soGroundModuleImpl::getGrCollision() { return m_collision; }

bool soGroundModuleImpl::isEnableGrCollision() {
    if (m_collData == NULL || m_collision == NULL) {
        return false;
    }
    return m_collision->m_isEnabled;
}

void soGroundModuleImpl::setGrCollisionMode(bool mode) {
    grCollision* collision;
    if (m_collData == NULL || (collision = m_collision) == NULL) {
        return;
    }
    m_collisionOn = mode;
    if (mode == false) {
        collision->setDisable();
    }
}

u16 soGroundModuleImpl::getGrCollisionVertexNum() {
    if (m_collData == NULL || m_collision == NULL) {
        return 0;
    }
    return m_collision->m_vtxLen;
}

void soGroundModuleImpl::initGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPo) { m_collision->initWorkVtxPos(vtxPosIndex, vertexPo); }

void soGroundModuleImpl::setGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPos) { m_collision->setWorkVtxPos(vtxPosIndex, vertexPos); }

void soGroundModuleImpl::setGrCollisionFlagAll(u16 value, int mask) {
    if (m_collision == NULL) {
        return;
    }
    u16 count = m_collision->m_lineLen;
    soGroundLineFlagEntry* entry = (soGroundLineFlagEntry*)m_collision->m_lines;
    if (count == 0 || entry == NULL) {
        return;
    }
    for (int i = count; i > 0; i--, entry++) {
        if (mask == -1 || (mask & entry->m_flags) == 0) {
            entry->m_flags = value | (entry->m_flags & ~0xF);
        }
    }
}

void soGroundModuleImpl::setGrCollisionFlagDefaultAll() {
    if (m_collData == NULL || m_collData->m_lineDatas == NULL) return;
    grCollision* collision = m_collision;
    // MATCH-ONLY: preserve the native allocation of the collision pointer and loop counters.
    const volatile grCollision* collision_v = collision;
    if (collision == NULL) return;
    u16 count = collision_v->m_lineLen;
    soGroundLineFlagEntry* entries = (soGroundLineFlagEntry*)collision_v->m_lines;
    if (count == 0 || entries == NULL) return;
    for (int i = 0; i < count; i++) {
        entries[i].m_flags = m_collData->m_lineDatas[i].m_flags | (entries[i].m_flags & ~0xF);
    }
}

void soGroundModuleImpl::activate(int taskId, Vec2f* p1) {
    int count = m_groundShapeArray->size();
    for (int i = 0; i < count; i++) {
        m_groundShapeArray->at(i).activate(taskId, p1);
    }
    m_applied = false;
    m_fixedPos = false;
    m_detachChangeStatus = true;
}

void soGroundModuleImpl::deactivate() {
    int count = m_groundShapeArray->size();
    for (int i = 0; i < count; i++) {
        m_groundShapeArray->at(i).deactivate();
    }
    if (m_matrixData != NULL) {
        delete[] m_matrixData;
        m_matrixData = NULL;
    }
    if (m_collision != NULL) {
        delete m_collision;
        m_collision = NULL;
        if (m_groundShapeArray->size() > 0) {
            m_groundShapeArray->at(0).m_collStatus->m_collision = NULL;
        }
    }
    if (m_collData != NULL) {
        delete m_collData;
        m_collData = NULL;
    }
}

void soGroundModuleImpl::relocate(Vec2f* p0, u32 index) { m_groundShapeArray->at(index).reset(p0); }

void soGroundModuleImpl::begin() {
    m_applied = false;
    m_fixedPos = false;
}

void soGroundModuleImpl::update(u32 p0) {
    int count = m_groundShapeArray->size();
    soGroundShapeImpl* shape;
    int i;
    for (i = 0; i < count; i++) {
        shape = &m_groundShapeArray->at(i);
        const Vec2f& speed = m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(8));
        shape->setSpeed(&Vec2f(speed));
        soGroundShapeOperator* op = getShapeOperator(shape->m_correctKind);
        op->setting(shape, m_moduleAccesser);
        op->update(shape, m_moduleAccesser, p0);
    }
    m_pause = false;
    if (m_56_0 == true) {
        if (m_collision != NULL) {
            m_collision->copyVtxToPrev();
        }
    }
}

void soGroundModuleImpl::processFixPosition() { m_fixedPos = true; }

void soGroundModuleImpl::receive(int, bool flag) {
    if (static_cast<int>(flag) == 1) {
        if (m_collision != NULL) {
            updateGrCollisionMatrix();
        }
    } else if (flag == false) {
        if (gfTaskScheduler::getInstance()->getProcessType() <= gfTask::Process_Begin
            || gfTaskScheduler::getInstance()->getProcessType() >= gfTask::Process_FixPosition) {
            m_moduleAccesser->m_stageObject->notifyLostGround(m_moduleAccesser);
        }
    }
}

void soGroundModuleImpl::apply() {
    m_applied = true;
    if (m_pause == true) {
        return;
    }
    soGroundShapeImpl& shape = m_groundShapeArray->at(0);
    if (shape.m_correctKind == soGroundShapeImpl::Correct_None) {
        updateTrace(false, 0);
    } else if (shape.m_shapeKind == soGroundShapeImpl::Shape_Rhombus_Follow_Node) {
        updateTrace(false, 0);
    } else {
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        shape.getCorrectPos((Vec2f*)&pos, m_moduleAccesser->getPostureModule().getScale());
        m_moduleAccesser->getPostureModule().setPos(&pos);
        shape.updateDownMaterialInfo();
        updateTrace(false, 0);
    }
}

bool soGroundModuleImpl::isReferenceModelNode() {
    int count = m_groundShapeArray->size();
    for (int i = 0; i < count; i++) {
        if (m_groundShapeArray->at(i).m_shapeKind == soGroundShapeImpl::Shape_Rhombus_Modify
            || m_groundShapeArray->at(i).m_shapeKind == soGroundShapeImpl::Shape_Rhombus_Follow_Node) {
            return true;
        }
    }
    return false;
}

void soGroundModuleImpl::setCorrect(soGroundShapeImpl::CorrectKind correct, u32 index) {
    u32 kind = correct;
    if (kind != soGroundShapeImpl::Correct_Keep) {
        u32 prevCorrect = m_groundShapeArray->at(index).m_correctKind;
        if (prevCorrect != kind) {
            getShapeOperator(m_groundShapeArray->at(index).m_correctKind)->exit(&m_groundShapeArray->at(index), m_moduleAccesser);
            getShapeOperator(kind)->init(&m_groundShapeArray->at(index), m_moduleAccesser);
        }
        soGroundShapeImpl& target = m_groundShapeArray->at(index);
        target.m_correctKind = kind;
        if (m_applied == true && prevCorrect == soGroundShapeImpl::Correct_None && kind != soGroundShapeImpl::Correct_None) {
            m_moduleAccesser->m_stageObject->updateNodeSRT();
            soGroundShapeImpl& shape = m_groundShapeArray->at(index);
            shape.setSpeed(&Vec2f(m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(8))));
            soGroundShapeOperator* op = getShapeOperator(shape.m_correctKind);
            op->setting(&shape, m_moduleAccesser);
            op->update(&shape, m_moduleAccesser, 1);
            m_groundShapeArray->at(index).m_collStatus->test();
            Vec3f pos = getCorrectPos(0);
            m_moduleAccesser->getPostureModule().setPos(&pos);
            m_moduleAccesser->m_stageObject->updateNodeSRT();
            const Vec2f& center = getCenterPos(index);
            Vec2f safe = center;
            m_groundShapeArray->at(index).setSafePos(&safe);
        }
    }
}

soGroundShapeImpl::CorrectKind soGroundModuleImpl::getCorrect(u32 index) const { return (soGroundShapeImpl::CorrectKind)m_groundShapeArray->at(index).m_correctKind; }

void soGroundModuleImpl::setStGroundForce(u32 index) { m_groundShapeArray->at(index).m_collStatus->setStGround(); }

void soGroundModuleImpl::setTestCollStop(bool testCollStop, u32 index) { m_groundShapeArray->at(index).setTestCollStop(testCollStop, 1); }

void soGroundModuleImpl::setTestCollStopStatus(bool testCollStop, u32 index) { m_groundShapeArray->at(index).setTestCollStop(testCollStop, 0); }

void soGroundModuleImpl::setTestPreMap(bool testPreMap, u32 index) { m_groundShapeArray->at(index).setTestPreMap(testPreMap, 1); }

void soGroundModuleImpl::setTestPreMapStatus(bool testPreMap, u32 index) { m_groundShapeArray->at(index).setTestPreMap(testPreMap, 0); }

void soGroundModuleImpl::setTestDynamicCollision(bool testDynamicCollision, u32 index) { m_groundShapeArray->at(index).setTestDynamicCollision(testDynamicCollision, 1); }

void soGroundModuleImpl::setTestDynamicCollisionStatus(bool testDynamicCollision, u32 index) { m_groundShapeArray->at(index).setTestDynamicCollision(testDynamicCollision, 0); }

void soGroundModuleImpl::setEventToGround(bool eventToGround, u32 index) { m_groundShapeArray->at(index).setEventToGround(eventToGround, 1); }

void soGroundModuleImpl::setEventToGroundStatus(bool eventToGround, u32 index) { m_groundShapeArray->at(index).setEventToGround(eventToGround, 0); }

void soGroundModuleImpl::setCalcLineMove(bool calcLineMove, u32 index) { m_groundShapeArray->at(index).setCalcLineMove(calcLineMove); }

void soGroundModuleImpl::setTargetLineCategory(grCollisionLine::CategoryMask targetLineCategory, u32 index) { setTargetLineCategory__17soGroundShapeImplFUc(&m_groundShapeArray->at(index), targetLineCategory); }

void soGroundModuleImpl::setExclusiveLineAttr(u16 exclusiveLineAttr, u32 index) { m_groundShapeArray->at(index).setExclusiveLineAttr(exclusiveLineAttr); }

void soGroundModuleImpl::setPassableCheck(bool passableCheck, u32 index) { m_groundShapeArray->at(index).setPassableCheck(passableCheck); }

bool soGroundModuleImpl::isPassableCheck(u32 index) { return m_groundShapeArray->at(index).isPassableCheck(); }

void soGroundModuleImpl::setCloudThrough(bool cloudThrough, u32 index) { m_groundShapeArray->at(index).setCloudThrough(cloudThrough); }

bool soGroundModuleImpl::isCloudThrough(u32 index) const {
    int i = index;
    return m_groundShapeArray->at(i).isCloudThrough();
}

bool soGroundModuleImpl::isCloudThroughOut(Vec2f* out, u32 index) const { return m_groundShapeArray->at(index).isCloudThroughOut(out); }

void soGroundModuleImpl::setCorrectIgnoreSlope(bool correctIgnoreSlope, u32 index) { m_groundShapeArray->at(index).setCorrectIgnoreSlope(correctIgnoreSlope); }

void soGroundModuleImpl::selectCliffHangData(u32 i, u32 index) {
    soGroundCliffHangData* data = (soGroundCliffHangData*)m_cliffHangData;
    soGroundCliffHangEntry* entries;
    if (data == NULL || (entries = data->m_entries) == NULL) {
        return;
    }
    if (i >= data->m_count) {
        return;
    }
    soGroundCliffHangEntry* entry = &entries[i];
    float scale = m_moduleAccesser->getPostureModule().getScale();
    Vec2f a(entry->m_a.m_x * scale, entry->m_a.m_y * scale);
    Vec2f b(entry->m_b.m_x * scale, entry->m_b.m_y * scale);
    m_groundShapeArray->at(index).m_collStatus->setCliffRange(&a, &b, b.m_x * m_cliffBackRangeXMul);
}

void soGroundModuleImpl::setCliffCheck(soGroundShapeImpl::CliffCheckKind cliffCheck, u32 index) {
    soGroundShapeImpl& shape = m_groundShapeArray->at(index);
    shape.m_cliffCheck = cliffCheck;
}

void soGroundModuleImpl::setCliffTeam(u8 cliffTeam, u32 index) {
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    status->m_cliffTeam = cliffTeam;
}

void soGroundModuleImpl::entryCliff(u32 index) { m_groundShapeArray->at(index).m_collStatus->entryCliffHang(); }

void soGroundModuleImpl::leaveCliff(u32 index) { m_groundShapeArray->at(index).m_collStatus->leaveCliffHang(); }

bool soGroundModuleImpl::isPassableGround(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->m_isPassableGround; }

grCollStatus* soGroundModuleImpl::getCollStatus(u32 index) const {
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    return status;
}

Vec3f soGroundModuleImpl::getCorrectPos(u32 index) const {
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    soPostureModule* posture = &m_moduleAccesser->getPostureModule();
    soGroundShapeImpl& shape = m_groundShapeArray->at(index);
    shape.getCorrectPos((Vec2f*)&pos, posture->getScale());
    return pos;
}

Vec3f soGroundModuleImpl::getCliffPos(u32 index) const {
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    Vec2f cliffPos = status->m_cliffPos;
    pos.m_x = cliffPos.m_x;
    pos.m_y = cliffPos.m_y;
    return pos;
}

float soGroundModuleImpl::getCliffDir(u32 index) const {
    if (m_groundShapeArray->at(index).m_collStatus->m_cliffDir == 0) {
        return -1.0f;
    }
    return 1.0f;
}

void soGroundModuleImpl::renderDebug() {
    int n = m_groundShapeArray->size();
    for (int i = 0; i < n; i++) {
        if (m_groundShapeArray->at(i).m_collStatus->m_cliffCheckOn) {
            m_groundShapeArray->at(i).m_collStatus->drawDebugCliff();
        }
        if (m_groundShapeArray->at(i).m_collStatus->m_enabled) {
            m_groundShapeArray->at(i).m_collStatus->drawDebug();
        }
    }
}

bool soGroundModuleImpl::isStCliff(u32 index) {
    bool result = false;
    if (m_groundShapeArray->at(index).m_collStatus->m_setting == grCollStatus::Setting_Cliff) {
        if (m_groundShapeArray->at(index).m_collStatus->checkCliffEntryOverlap() == 0) {
            result = true;
        }
    }
    return result;
}

bool soGroundModuleImpl::isOttotto(float p0, u32 index) {
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    return status->isOttotto(p0, status->m_unkB);
}

bool soGroundModuleImpl::isNearCliff(float p0, float p1, u32 index) {
    // HYPOTHESIS: direction is an enum with left = 0 and right = 1.
    enum Direction { Left, Right };
    Direction dir;
    if (p0 == 1.0f) dir = Right;
    else dir = Left;
    return m_groundShapeArray->at(index).m_collStatus->isOttotto(p1, dir);
}

bool soGroundModuleImpl::isMissStepR(u32 index) const {
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    u32 steps = status->m_missStepL << 1 | status->m_missStepR;
    return steps & 1;
}

bool soGroundModuleImpl::isMissStepL(u32 index) const {
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    u32 steps = status->m_missStepL << 1 | status->m_missStepR;
    return steps >> 1 & 1;
}

bool soGroundModuleImpl::isTouch(int touchMask, u32 index) {
    for (u32 i = 0, bit = 1; bit <= 0xFF; bit <<= 1, i++) {
        if (touchMask & bit) {
            if (m_groundShapeArray->at(index).m_collStatus->isTouch((grCollStatus::TouchId)i)) {
                return true;
            }
        }
    }
    return false;
}

Vec2f soGroundModuleImpl::getTouchNormal(int touchMask, u32 index) {
    Vec2f sum(0.0f, 0.0f);
    if ((u32)touchMask == grCollStatus::TOUCH_MASK_DOWN) {
        m_groundShapeArray->at(index).m_collStatus->getTouchLineNormal(grCollStatus::Touch_Down, &sum);
    } else {
        for (u32 i = 0, bit = 1; bit <= 0xFF; bit <<= 1, i++) {
            if (touchMask & bit) {
                if (m_groundShapeArray->at(index).m_collStatus->isTouch((grCollStatus::TouchId)i) == true) {
                    Vec2f normal;
                    m_groundShapeArray->at(index).m_collStatus->getTouchLineNormal((grCollStatus::TouchId)i, &normal);
                    Vec2f added;
                    Vec2f next;
                    next.m_x = sum.m_x + normal.m_x;
                    next.m_y = sum.m_y + normal.m_y;
                    Vec2f::copy(added, next);
                    if (added.lengthSq() > 1.0e-5f) {
                        sum.m_x = next.m_x;
                        sum.m_y = next.m_y;
                    }
                }
            }
        }
        if (sum.m_x != 0.0f || sum.m_y != 0.0f) {
            sum.normalize();
        }
    }
    if (sum.m_x == 0.0f && sum.m_y == 0.0f) {
        sum.m_y = 1.0f;
    }
    return sum;
}

Vec2f soGroundModuleImpl::getTouchSpeed(grCollStatus::TouchMask p0, u32 index) {
    Vec2f total(0.0f, 0.0f);
    for (u32 i = 0, bit = 1; bit <= 0xFF; bit <<= 1, i++) {
        if (p0 & bit) {
            if (m_groundShapeArray->at(index).m_collStatus->isTouch((grCollStatus::TouchId)i)) {
                int lineId = m_groundShapeArray->at(index).m_collStatus->getTouchLineId((grCollStatus::TouchId)i);
                Vec2f speed;
                Vec2f pos = getTouchPos(bit, 0);
                grCollision::calcLineVector(lineId, pos, &speed);
                total.m_x = total.m_x + speed.m_x;
                total.m_y = total.m_y + speed.m_y;
            }
        }
    }
    return total;
}

Vec2f soGroundModuleImpl::getAttachMovementSpeed(u32 index) {
    soArray<soGroundShapeImpl>* shapes = m_groundShapeArray;
    Vec2f result(0.0f, 0.0f);
    u8 attachKind = shapes->at(index).m_collStatus->m_unk6D;
    if (attachKind & grCollStatus::TOUCH_MASK_DOWN) {
        grCollision::calcLineVector(m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Down), getDownPos(index), &result);
    } else if (attachKind & grCollStatus::TOUCH_MASK_UP) {
        grCollision::calcLineVector(m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Up), getUpPos(index), &result);
    } else if (attachKind & grCollStatus::TOUCH_MASK_LEFT) {
        grCollision::calcLineVector(m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Left), getLeftPos(index), &result);
    } else if (attachKind & grCollStatus::TOUCH_MASK_RIGHT) {
        grCollision::calcLineVector(m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Right), getRightPos(index), &result);
    }
    return result;
}

Vec2f soGroundModuleImpl::getAttachNormal(u32 index) {
    Vec2f normal(0.0f, 1.0f);
    if (isAttach(0) == true) {
        u8 attachKind = m_groundShapeArray->at(index).m_collStatus->m_unk6D;
        if (attachKind & grCollStatus::TOUCH_MASK_DOWN) {
            normal = getTouchNormal(grCollStatus::TOUCH_MASK_DOWN, 0);
        } else if (attachKind & grCollStatus::TOUCH_MASK_UP) {
            normal = getTouchNormal(grCollStatus::TOUCH_MASK_UP, 0);
        } else if (attachKind & grCollStatus::TOUCH_MASK_LEFT) {
            normal = getTouchNormal(grCollStatus::TOUCH_MASK_LEFT, 0);
        } else {
            normal = getTouchNormal(grCollStatus::TOUCH_MASK_RIGHT, 0);
        }
    }
    return normal;
}

int soGroundModuleImpl::getTouchFlag(u32 index) const {
    int flags = 0;
    soGroundShapeImpl& shape = m_groundShapeArray->at(index);
    if (shape.m_collStatus->isTouch(grCollStatus::Touch_Up)) {
        flags |= 1;
    }
    if (shape.m_collStatus->isTouch(grCollStatus::Touch_Down)) {
        flags |= 8;
    }
    if (shape.m_collStatus->isTouch(grCollStatus::Touch_Right)) {
        flags |= 4;
    }
    if (shape.m_collStatus->isTouch(grCollStatus::Touch_Left)) {
        flags |= 2;
    }
    return flags;
}

grCollisionLine::MaterialType soGroundModuleImpl::getTouchMaterialType(grCollStatus::TouchMask p0, u32 index) {
    if (p0 == 8) {
        return (grCollisionLine::MaterialType)m_groundShapeArray->at(index).m_collMaterialType;
    }
    grCollStatus::TouchId id = touchMaskToId(p0);
    return (grCollisionLine::MaterialType)m_groundShapeArray->at(index).m_collStatus->getTouchLineMaterialType(id);
}

Vec2f soGroundModuleImpl::getTouchPos(int touchMask, u32 index) {
    switch (touchMask) {
    case 1:
        return getUpPos(index);
    case 8:
        return getDownPos(index);
    case 2:
        return getLeftPos(index);
    case 4:
        return getRightPos(index);
    }
    Vec2f zero;
    zero.m_x = 0.0f;
    zero.m_y = 0.0f;
    return zero;
}

bool soGroundModuleImpl::getTouchAttackData(soCollisionAttackData* outAttackData, int* outTouchKind, int* outTeamNo, u32 index) {
    // HYPOTHESIS: the original table order of the four touch ids (down, up, left, right).
    static const grCollStatus::TouchId touchIds[4] = { grCollStatus::Touch_Down, grCollStatus::Touch_Up, grCollStatus::Touch_Left, grCollStatus::Touch_Right };
    for (u32 i = 0; i < 4; i++) {
        if (m_groundShapeArray->at(index).m_collStatus->isTouch(touchIds[i])) {
            int material = m_groundShapeArray->at(index).m_collStatus->getTouchLineMaterialType(touchIds[i]);
            soGroundAttrDamageView* param = (soGroundAttrDamageView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
            if (param->m_damageIndex != 0) {
                int kind;
                switch (touchIds[i]) {
                case grCollStatus::Touch_Up:
                    kind = 1;
                    break;
                case grCollStatus::Touch_Down:
                    kind = 8;
                    break;
                case grCollStatus::Touch_Left:
                    kind = 2;
                    break;
                case grCollStatus::Touch_Right:
                    kind = 4;
                    break;
                default:
                    kind = 0;
                    break;
                }
                *outTouchKind = kind;
                g_Stage->m_collisionAttrParam.getCollisionAttackData(param->m_damageIndex, outAttackData, outTeamNo);
                return true;
            }
        }
    }
    return false;
}

u32 soGroundModuleImpl::getTouchCount(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchCount(); }

float soGroundModuleImpl::getTouchLength(grCollStatus::TouchMask p0, u32 index) {
    grCollStatus::TouchId id = touchMaskToId(p0);
    u32 lineId = m_groundShapeArray->at(index).m_collStatus->getTouchLineId(id);
    grCollisionLineWork work;
    if (!grCollision::getLineWork(&lineId, &work)) {
        return 1.0f;
    }
    clSegment2D segment;
    work.m_collision->getSegment(&segment, work.m_collisionLine);
    Vec2f diff;
    diff.m_x = segment.m_p0Pos.m_x - segment.m_p1Pos.m_x;
    diff.m_y = segment.m_p0Pos.m_y - segment.m_p1Pos.m_y;
    float lengthSquared = diff.m_x * diff.m_x + diff.m_y * diff.m_y;
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) return 0.0f;
    return lengthSquared * rsqrtf(lengthSquared);
}

float soGroundModuleImpl::getTouchLineRate(grCollStatus::TouchMask p0, u32 index) {
    grCollStatus::TouchId id = touchMaskToId(p0);
    u32 lineId = m_groundShapeArray->at(index).m_collStatus->getTouchLineId(id);
    grCollisionLineWork work;
    if (!grCollision::getLineWork(&lineId, &work)) {
        return 0.0f;
    }
    clSegment2D segment;
    work.m_collision->getSegment(&segment, work.m_collisionLine);
    float touchLength = segment.m_p0Pos.distance(&getTouchPos(p0, index));
    float lineLength = segment.m_p0Pos.distance(&segment.m_p1Pos);
    if (lineLength == 0.0f) {
        return 0.0f;
    }
    return touchLength / lineLength - 0.5f;
}

bool soGroundModuleImpl::getTouchNextNormal(bool getNext, Vec2f* outNormal, grCollStatus::TouchMask p2, u32 index) {
    grCollStatus::TouchId id = touchMaskToId(p2);
    u32 lineId = m_groundShapeArray->at(index).m_collStatus->getTouchLineId(id);
    grCollisionLineWork work;
    if (!grCollision::getLineWork(&lineId, &work)) {
        outNormal->m_x = 0.0f;
        outNormal->m_y = 1.0f;
        return false;
    }
    grCollisionLineWork next;
    bool found;
    if (getNext == true) {
        found = work.getNextSameAttr(&next);
    } else {
        found = work.getPrevSameAttr(&next);
    }
    if (found == true) {
        *outNormal = next.getNormalVec();
        outNormal->normalize();
        return true;
    }
    return false;
}

void soGroundModuleImpl::ignoreTouchLine(int touchMask, u32 index) {
    if (isTouch(touchMask, 0)) {
        u32 i = 0;
        for (u32 bit = 1; bit <= 0xFF; bit <<= 1, i++) {
            if (touchMask & bit) {
                if (m_groundShapeArray->at(index).m_collStatus->isTouch((grCollStatus::TouchId)i)) {
                    u32 lineId = m_groundShapeArray->at(index).m_collStatus->getTouchLineId((grCollStatus::TouchId)i);
                    m_groundShapeArray->at(index).m_collStatus->setIgnoreLine(&lineId);
                }
            }
        }
    }
}

bool soGroundModuleImpl::isDiveDown(u32 index) {
    u32 id = getDownLineId(index);
    if (id == 0xFFFF) {
        return true;
    }
    bool valid = false;
    u32 lineId = id;
    grCollisionLineWork work;
    if (grCollision::getLineWork(&lineId, &work) == false) {
        return true;
    }
    if (work.m_collisionLine != NULL && work.m_collisionJoint != NULL && work.m_collision != NULL) {
        valid = true;
    }
    bool ok;
    if (valid && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
        ok = true;
    } else {
        ok = false;
    }
    if (!ok) {
        return true;
    }
    // MATCH-ONLY: the original reloads the line pointer from the work after the null checks.
    return (*(grCollisionLine* volatile*)&work.m_collisionLine)->m_isDive;
}

namespace jj_28A54 {
typedef unsigned int u32;
typedef unsigned char u8;
typedef int s32;

struct Vec2f {
    float x;
    float y;
};

struct Object {
    u32 unused;
    void* data;
};

struct FlagsA { u8 pad[0xe]; u8 flags; };
struct FlagsB { u8 pad[0x54]; u8 flags; };
struct FlagsC { u8 pad[0x2c]; u8 flags; };

struct QBits { u8 hi : 1; u8 rest : 7; };

struct Line {
    FlagsA* a;
    FlagsB* b;
    FlagsC* c;
    u8 byte;
    QBits q;
};

class Getter {
public:
    virtual void slot0();
    virtual Object* slot1();
};

class Big {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual s32 slot111(float f);
};

struct LevelB {
    u8 pad[0x54];
    Big* m_54;
};

struct LevelA {
    u8 pad[0xd8];
    LevelB* m_d8;
};

struct Self {
    u8 pad[0x28];
    Getter* m_28;
    u8 pad2[0x28];
    LevelA* m_54;
};

extern "C" {
u32 isTouch__12grCollStatusFQ212grCollStatus7TouchId(void* p, u32 idx);
u32 getTouchLineId__12grCollStatusFQ212grCollStatus7TouchId(void* p, u32 idx);
u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(void* q, void* line);
void fn_80135FA0(void* p, u32 idx, Vec2f* out, float f);
float getCrushRateUD__17soGroundShapeImplFv(void* obj);
float getCrushRateLR__17soGroundShapeImplFv(void* obj);
}

static inline s32 check(Object* obj, u32 mode) {
    u32 q = getTouchLineId__12grCollStatusFQ212grCollStatus7TouchId(obj->data, mode);
    if (q != 0xFFFFu) {
        u32 id;
        Line l;
        s32 valid = 0;
        id = q;
        l.a = 0;
        l.b = 0;
        l.c = 0;
        l.byte = 0;
        l.q.hi = 0;
        s32 ok = (getLineWork__11grCollisionFPUlP19grCollisionLineWork(&id, &l.a) == 1);
        if (ok) {
            if (l.a != 0 && l.b != 0 && l.c != 0)
                valid = 1;
            s32 en;
            if (valid != 0 && ((((FlagsB*)l.b)->flags >> 4) & 1) &&
                ((((FlagsC*)l.c)->flags >> 7) & 1))
                en = 1;
            else
                en = 0;
            ok = (en == 1);
        }
        if (ok)
            ok = ((FlagsA*)l.a)->flags & 1;
        if (ok)
            return 1;
    }
    return 0;
}

extern "C" s32 isCrush__18soGroundModuleImplFfUl(Self self, float farg0) {
    Object* obj = self.m_28->slot1();

    if (isTouch__12grCollStatusFQ212grCollStatus7TouchId(obj->data, 0) == 1 && isTouch__12grCollStatusFQ212grCollStatus7TouchId(obj->data, 3) == 1 &&
        farg0 >= getCrushRateUD__17soGroundShapeImplFv(obj)) {
        s32 ok = (check(obj, 0) == 1);
        if (ok == 0)
            ok = (check(obj, 3) == 1);
        if (ok != 0) {
            Vec2f v0;
            v0.x = 0.0f;
            v0.y = -1.0f;
            fn_80135FA0(obj->data, 0, &v0, 0.0f);
            Vec2f v3;
            v3.x = 0.0f;
            v3.y = 1.0f;
            fn_80135FA0(obj->data, 3, &v3, 0.0f);
            if (1.0f == farg0 || 0.0f != v0.y || 0.0f != v3.y) {
                if (0.0f == v0.y)
                    v0.y = -1.0f;
                if (0.0f == v3.y)
                    v3.y = 1.0f;
                return (v0.y * v3.y) < 0.0f;
            }
        }
    }

    if (isTouch__12grCollStatusFQ212grCollStatus7TouchId(obj->data, 2) == 1 && isTouch__12grCollStatusFQ212grCollStatus7TouchId(obj->data, 1) == 1 &&
        farg0 >= getCrushRateLR__17soGroundShapeImplFv(obj)) {
        s32 ok = (check(obj, 2) == 1);
        if (ok == 0)
            ok = (check(obj, 1) == 1);
        if (ok != 0) {
            Vec2f v2;
            v2.x = -1.0f;
            v2.y = 0.0f;
            fn_80135FA0(obj->data, 2, &v2, -1.0f);
            Vec2f v1;
            v1.x = 1.0f;
            v1.y = 0.0f;
            fn_80135FA0(obj->data, 1, &v1, 1.0f);
            if (1.0f == farg0 || 0.0f != v2.x || 0.0f != v1.x) {
                if (0.0f == v2.x)
                    v2.x = -1.0f;
                if (0.0f == v1.x)
                    v1.x = 1.0f;
                return (v2.x * v1.x) < 0.0f;
            }
        }
    }

    return self.m_54->m_d8->m_54->slot111(farg0);
}
}

bool soGroundModuleImpl::isOnDynamicCollision(u32 index) const {
    soGroundShapeImpl& shape = m_groundShapeArray->at(index);
    if (shape.m_collStatus->isTouch(grCollStatus::Touch_Down) == true) {
        u32 touchLineId = shape.m_collStatus->getTouchLineId(grCollStatus::Touch_Down);
        if (touchLineId != 0xFFFF) {
            u32 lineId = touchLineId;
            grCollisionLineWork work;
            if (grCollision::getLineWork(&lineId, &work) == true) {
                if (work.m_collision->m_isDynamic == true) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool soGroundModuleImpl::isSameJoint(int* __restrict first, int* second) {
    grCollisionLineWork firstWork;
    grCollisionLineWork secondWork;
    u32 firstId = *first;
    bool found = false;
    if (grCollision::getLineWork(&firstId, &firstWork) == true) {
        u32 secondId = *second;
        if (grCollision::getLineWork(&secondId, &secondWork) == true) {
            found = true;
        }
    }
    if (found) {
        bool firstValid = false;
        if (firstWork.m_collisionLine && firstWork.m_collisionJoint && firstWork.m_collision) firstValid = true;
        if (firstValid) {
            bool secondValid = false;
            if (secondWork.m_collisionLine && secondWork.m_collisionJoint && secondWork.m_collision) secondValid = true;
            if (secondValid) return firstWork.m_collisionJoint == secondWork.m_collisionJoint;
        }
    }
    return false;
}

u32 soGroundModuleImpl::getDownLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Down); }

u32 soGroundModuleImpl::getRightLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Right); }

u32 soGroundModuleImpl::getLeftLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Left); }

u32 soGroundModuleImpl::getUpLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Up); }

u32 soGroundModuleImpl::getDownLeftLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Down_Left); }

u32 soGroundModuleImpl::getDownRightLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Down_Right); }

u32 soGroundModuleImpl::getUpLeftLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Up_Left); }

u32 soGroundModuleImpl::getUpRightLineId(u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Up_Right); }

u32 soGroundModuleImpl::getCliffId(u32 index) const {
    grCollisionLineWork work;
    work = m_groundShapeArray->at(index).m_collStatus->m_collLineWorkArray[8];
    return work.getLineId();
}

Vec2f soGroundModuleImpl::getUpPos(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    return shape.m_upPos;
}

Vec2f soGroundModuleImpl::getDownPos(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    return shape.m_downPos;
}

Vec2f soGroundModuleImpl::getLeftPos(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    return shape.m_leftPos;
}

Vec2f soGroundModuleImpl::getRightPos(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    return shape.m_rightPos;
}

float soGroundModuleImpl::getWidth(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    float diff = shape.m_rightPos.m_x - shape.m_leftPos.m_x;
    double wide = fabs(diff);
    float width = wide;
    return width;
}

Vec2f soGroundModuleImpl::getDownMovementSpeed(u32 index) {
    soArray<soGroundShapeImpl>* shapes = m_groundShapeArray;
    Vec2f result(0.0f, 0.0f);
    if (shapes->at(index).m_collStatus->isTouch(grCollStatus::Touch_Down)) {
        grCollision::calcLineVector(m_groundShapeArray->at(index).m_collStatus->getTouchLineId(grCollStatus::Touch_Down), getDownPos(index), &result);
    }
    return result;
}

Vec2f soGroundModuleImpl::getCenterPos(u32 index) const {
    clRhombus2D shape;
    m_groundShapeArray->at(index).m_collStatus->getShape(&shape);
    return shape.m_centerPos;
}

bool soGroundModuleImpl::getDownCorrectPos(Vec3f* p0, Vec3f* p1, u32 index) const { return m_groundShapeArray->at(index).m_collStatus->getDownCorrectPos(p0, p1); }

float soGroundModuleImpl::getDownFriction(u32 index) {
    float friction;
    if (m_ignoreFriction == false) {
        friction = m_groundShapeArray->at(index).m_downFriction;
    } else {
        friction = 1.0f;
    }
    return friction;
}

bool soGroundModuleImpl::rayCheckTarget(StageObject* stageObject, bool p1) {
    Vec3f from(getCenterPos(0), 0.0f);
    Vec3f to(soExternalValueAccesser::getGroundModule(stageObject)->getCenterPos(0), 0.0f);
    Vec3f dir = to - from;
    return soGroundUtil::rayCheck(m_moduleAccesser, &from, &dir, p1);
}

bool soGroundModuleImpl::rayCheck(Vec3f* p0, Vec3f* p1, bool p2) { return soGroundUtil::rayCheck(m_moduleAccesser, p0, p1, p2); }

bool soGroundModuleImpl::rayCheck(Vec3f* p0, Vec3f* p1, Vec3f* out1, Vec3f* out2, bool p4) { return soGroundUtil::rayCheck(m_moduleAccesser, p0, p1, out1, out2, p4); }

bool soGroundModuleImpl::rayCheck(Vec3f* p0, Vec3f* p1, int* out0, Vec3f* out1, Vec3f* out2, bool p5) { return soGroundUtil::rayCheck(m_moduleAccesser, p0, p1, out0, out1, out2, p5); }

void soGroundModuleImpl::setShapeFlag(soGroundShapeImpl::ShapeFlagId flag, bool setFlag, u32 index) { m_groundShapeArray->at(index).setFlag(flag, setFlag); }

bool soGroundModuleImpl::checkShapeFlag(soGroundShapeImpl::ShapeFlagId flag, u32 index) const { u16 f = *(u16*)&m_groundShapeArray->at(index).m_flag; return (f & (1 << flag)) != 0; }

void soGroundModuleImpl::setOffsetX(float offsetX, u32 index) { m_groundShapeArray->at(index).m_offset.m_x = offsetX; }

void soGroundModuleImpl::setShapeKind(soGroundShapeImpl::ShapeKind shapeKind, u32 index) { m_groundShapeArray->at(index).m_shapeKind = shapeKind; }

void soGroundModuleImpl::setOffsetY(float offsetY, u32 index) { m_groundShapeArray->at(index).m_offset.m_y = offsetY; }

void soGroundModuleImpl::setShapeSafePos(Vec2f* safePos, u32 index) { m_groundShapeArray->at(index).setSafePos(safePos); }

bool soGroundModuleImpl::attachGround(u32 index) {
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    getCenterPos(index);
    m_moduleAccesser->m_stageObject->updateNodeSRT();
    m_groundShapeArray->at(index).reset((Vec2f*)&pos);
    m_groundShapeArray->at(index).setEventToGround(false, 0);
    m_groundShapeArray->at(index).update(m_moduleAccesser, 1);
    grCollStatus* status = m_groundShapeArray->at(index).m_collStatus;
    status->m_setting = (grCollStatus::Setting)0;
    status->m_touchDown = false;
    m_groundShapeArray->at(index).m_collStatus->test();
    Vec3f correct = getCorrectPos(0);
    m_moduleAccesser->getPostureModule().setPos(&correct);
    m_groundShapeArray->at(index).update(m_moduleAccesser, 1);
    Vec2f center = getCenterPos(index);
    Vec2f safe = center;
    m_groundShapeArray->at(index).setSafePos(&safe);
    if (m_groundShapeArray->at(index).m_collStatus->isTouch(grCollStatus::Touch_Down) == true) {
        soGroundShapeImpl& shapeGround = m_groundShapeArray->at(index);
        shapeGround.m_correctKind = 1; // HYPOTHESIS: Correct_Ground
        m_groundShapeArray->at(index).updateDownMaterialInfo();
        return true;
    }
    soGroundShapeImpl& shapeAir = m_groundShapeArray->at(index);
    shapeAir.m_correctKind = 5; // HYPOTHESIS: Correct_Air
    return false;
}

// TODO: clean up, give variables real names
namespace jj_29D68 {
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Handle {
    u8 pad[4];
    void* id;
};

class Owner {
public:
    virtual void s0();
    virtual Handle* get(s32);
};

struct Self {
    u8 pad[0x28];
    Owner* owner;
};

struct A {
    u8 pad[0x10];
    u8 flags;
};

struct B {
    u8 pad[0x54];
    u8 flags;
};

struct C {
    u8 pad[0x2C];
    u8 flags;
};

struct QBits {
    u8 hi : 1;
    u8 rest : 7;
};

struct Local {
    u32 id;
    u8 pad1[4];
    A* a;
    B* b;
    C* c;
    u8 byte;
    QBits q;
};

extern "C" u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(void*, void*);
extern "C" u32 getTouchLineId__12grCollStatusFQ212grCollStatus7TouchId(void*, u32);

extern "C" s32 isAttachable__18soGroundModuleImplCFiUl(Self self, s32 arg1, s32 arg2) {
    Handle* h = self.owner->get(arg2);

    u32 mode;
    if ((arg1 & 1) != 0)
        mode = 0;
    else if ((arg1 & 8) != 0)
        mode = 3;
    else if ((arg1 & 2) != 0)
        mode = 1;
    else {
        mode = 0;
        if ((arg1 & 4) != 0)
            mode = 2;
    }

    u32 r = getTouchLineId__12grCollStatusFQ212grCollStatus7TouchId(h->id, mode);
    if (r != 0xFFFF) {
        Local l;
        s32 valid = 0;
        l.id = r;
        l.a = 0;
        l.b = 0;
        l.c = 0;
        l.byte = 0;
        l.q.hi = 0;

        s32 ok = getLineWork__11grCollisionFPUlP19grCollisionLineWork(&l.id, &l.a) == 1;
        if (ok) {
            if (l.a != 0 && l.b != 0 && l.c != 0)
                valid = 1;

            s32 enabled;
            if (valid != 0 && ((l.b->flags >> 4) & 1) &&
                ((l.c->flags >> 7) & 1))
                enabled = 1;
            else
                enabled = 0;

            ok = enabled == 1;
        }

        if (ok)
            ok = ((l.a->flags >> 7) & 1) ^ 1;
        if (ok)
            return 1;
    }
    return 0;
}
}

void soGroundModuleImpl::attach(int touchMask, u32 index) {
    soGroundShapeImpl& shape = m_groundShapeArray->at(index);
    u8 attachMask = 0;
    if (isGroundShapeAttachable(&shape, touchMask, grCollStatus::Touch_Up)) {
        attachMask = grCollStatus::TOUCH_MASK_UP;
    } else if (isGroundShapeAttachable(&shape, touchMask, grCollStatus::Touch_Down)) {
        attachMask = grCollStatus::TOUCH_MASK_DOWN;
    } else if (isGroundShapeAttachable(&shape, touchMask, grCollStatus::Touch_Left)) {
        attachMask = grCollStatus::TOUCH_MASK_LEFT;
    } else if (isGroundShapeAttachable(&shape, touchMask, grCollStatus::Touch_Right)) {
        attachMask = grCollStatus::TOUCH_MASK_RIGHT;
    }
    if (attachMask != 0) shape.attach(attachMask);
}

void soGroundModuleImpl::detach(u32 index) { m_groundShapeArray->at(index).detach(); }

bool soGroundModuleImpl::isAttach(u32 index) const { return m_groundShapeArray->at(index).isAttach(); }

void soGroundModuleImpl::setAttackPoint(bool p0, bool p1, bool p2, bool p3, bool p4, u32 index) { m_groundShapeArray->at(index).setAttackPoint(p0, p1, p2, p3, p4); }

void soGroundModuleImpl::getAttackPointBreak(bool* p0, bool* p1, bool* p2, bool* p3, u32 index) const { m_groundShapeArray->at(index).getAttackPointBreak(p0, p1, p2, p3); }

void soGroundModuleImpl::test(u32 index) {
    m_groundShapeArray->at(index).m_collStatus->test();
    if (m_groundShapeArray->at(index).m_collStatus->isTouch(grCollStatus::Touch_Down) == true) {
        m_groundShapeArray->at(index).updateDownMaterialInfo();
    }
}

float soGroundModuleImpl::getDistanceFromUnderGrCol(float distance, Vec3f* pos, u8 through) {
    if (distance <= 0.0f) return -1.0f;
    double absolute = __fabs(distance);
    float magnitudeY = absolute;
    Vec3f direction(0.0f, -magnitudeY, 0.0f);
    Vec3f hit, normal;
    if (!stRayCheck__FP5Vec3fP5Vec3fP5Vec3fP5Vec3fbP11grCollisionbUc(pos, &direction, &hit, &normal, through, NULL, false, 1)) return -1.0f;
    Vec3f delta = *pos - hit;
    float squared = delta.m_z * delta.m_z + (delta.m_x * delta.m_x + delta.m_y * delta.m_y);
    float magnitude = __fabs(squared);
    if (magnitude <= 1.17549435e-38f) return 0.0f;
    return squared * rsqrtf(squared);
}

bool soGroundModuleImpl::isCliffOver(u8 side, u32 index) {
    int dir = side;
    if (dir == 0) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOver(1);
    }
    if (dir == 1) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOver(0);
    }
    if (dir == 2) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOver(3);
    }
    return false;
}

bool soGroundModuleImpl::isCliffOverPos(const Vec3f* pos, u8 side, u32 index) const {
    int dir = side;
    if (dir == 0) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOverPos(*pos, 1);
    }
    if (dir == 1) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOverPos(*pos, 0);
    }
    if (dir == 2) {
        return m_groundShapeArray->at(index).m_collStatus->isCliffOverPos(*pos, 3);
    }
    return false;
}

void soGroundModuleImpl::initRhombus(u32 index) { m_groundShapeArray->at(index).initShape(); }

void soGroundModuleImpl::modifyRhombus(float newRhombusUp, float newRhombusDown, float newRhombusWidth, u32 index) { m_groundShapeArray->at(index).modify(newRhombusUp, newRhombusDown, newRhombusWidth); }

void soGroundModuleImpl::modifyRhombusUp(float newRhombusUp, u32 index) {
    float up, down, width;
    m_groundShapeArray->at(index).getRhombus(m_moduleAccesser, &up, &down, &width);
    m_groundShapeArray->at(index).modify(newRhombusUp, down, width);
}

void soGroundModuleImpl::modifyRhombusDown(float newRhombusDown, u32 index) {
    float up, down, width;
    m_groundShapeArray->at(index).getRhombus(m_moduleAccesser, &up, &down, &width);
    m_groundShapeArray->at(index).modify(up, newRhombusDown, width);
}

void soGroundModuleImpl::modifyRhombusWidth(float newRhombusWidth, u32 index) {
    float up, down, width;
    m_groundShapeArray->at(index).getRhombus(m_moduleAccesser, &up, &down, &width);
    m_groundShapeArray->at(index).modify(up, down, newRhombusWidth);
}

void soGroundModuleImpl::modifyRhombusFollowNode(float newRhombusUp, float newRhombusDown, float newRhombusWidth, int newRhombusFollowNode, u32 index) { m_groundShapeArray->at(index).modify(newRhombusUp, newRhombusDown, newRhombusWidth, newRhombusFollowNode); }

void soGroundModuleImpl::getRhombus(clRhombus2D* outPrevCollShape, clRhombus2D* outCurrentCollShape, u32 index) {
    m_groundShapeArray->at(index).m_collStatus->getShapePrev(outPrevCollShape);
    m_groundShapeArray->at(index).m_collStatus->getShape(outCurrentCollShape);
}

void soGroundModuleImpl::getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, u32 index) { m_groundShapeArray->at(index).getRhombus(m_moduleAccesser, outRhombusUp, outRhombusDown, outRhombusWidth); }

void soGroundModuleImpl::getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, int* outRhombusFollowNode, u32 index) { m_groundShapeArray->at(index).getRhombus(m_moduleAccesser, outRhombusUp, outRhombusDown, outRhombusWidth, outRhombusFollowNode); }

void soGroundModuleImpl::calcRhombusModify(float* out1, float* out2, float* out3, float* out4, u32 index) { m_groundShapeArray->at(index).calcRhombusModify(m_moduleAccesser, out3, out2, out4, out1); }

void soGroundModuleImpl::notifyEventChangeStatus(int, int, const soStatusData* statusData, soModuleAccesser*) {
    for (int i = 0; i < m_groundShapeArray->size(); i++) {
        m_groundShapeArray->at(i).clearSetting();
        if (m_detachChangeStatus) {
            m_groundShapeArray->at(i).detach();
        }
        if (i != 0) {
            m_groundShapeArray->at(i).unable();
        } else {
            const soStatusGroundBits* bits = (const soStatusGroundBits*)((const u8*)statusData + 0xC);
            setCorrect((soGroundShapeImpl::CorrectKind)bits->correctKind, i);
            setCliffCheck((soGroundShapeImpl::CliffCheckKind)bits->cliffCheck, i);
            selectCliffHangData(0, i);
            setCorrectIgnoreSlope(false, i);
        }
    }
}

// TODO: clean up, give variables real names
bool soGroundModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x1c) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        u8 correct;
        if (arg.getArgType() == 0) {
            correct = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            correct = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(correct), index);
        return true;
    }
    case 3: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        setExclusiveLineAttr(static_cast<u16>(arg.getIntData()), index);
        return true;
    }
    case 1: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        setCliffCheck(static_cast<soGroundShapeImpl::CliffCheckKind>(static_cast<u8>(arg.getIntData())), index);
        return true;
    }
    case 2: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int dataIndex;
        if (acGetCmdArg(args, 0).getArgType() == 0) {
            dataIndex = acGetCmdArg(args, 0).getIntData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            dataIndex = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        selectCliffHangData(dataIndex, index);
        return true;
    }
    case 4: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 3) {
            return true;
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        setPassableCheck(arg.getBoolData(), index);
        return true;
    }
    case 22: {
        int index = 0;
        if (acmd->getArgNum() > 0) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 0)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        initRhombus(index);
        return true;
    }
    case 5:
    case 23:
    case 24:
    case 25: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        if (acmd->getType() == 5) {
            int index = 0;
            if (acmd->getArgNum() > 3) {
                acCmdArg indexArg;
                if (!acmd->getArg(&indexArg, 3)) {
                    return true;
                }
                index = indexArg.getIntData();
            }
            modifyRhombus(args.getFloat(0), args.getFloat(1), args.getFloat(2), index);
        } else if (acmd->getType() == 23) {
            int index = 0;
            if (acmd->getArgNum() > 1) {
                acCmdArg indexArg;
                if (!acmd->getArg(&indexArg, 1)) {
                    return true;
                }
                index = indexArg.getIntData();
            }
            modifyRhombusUp(args.getFloat(0), index);
        } else if (acmd->getType() == 24) {
            int index = 0;
            if (acmd->getArgNum() > 1) {
                acCmdArg indexArg;
                if (!acmd->getArg(&indexArg, 1)) {
                    return true;
                }
                index = indexArg.getIntData();
            }
            modifyRhombusDown(args.getFloat(0), index);
        } else if (acmd->getType() == 25) {
            int index = 0;
            if (acmd->getArgNum() > 1) {
                acCmdArg indexArg;
                if (!acmd->getArg(&indexArg, 1)) {
                    return true;
                }
                index = indexArg.getIntData();
            }
            modifyRhombusWidth(args.getFloat(0), index);
        }
        return true;
    }
    case 7: {
        int index = 0;
        if (acmd->getArgNum() > 0) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 0)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        ignoreTouchLine(8, index);
        return true;
    }
    case 8: {
        int index = 0;
        if (acmd->getArgNum() > 0) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 0)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        bool isAttached = attachGround(index);
        if (acmd->getArgNum() > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            moduleAccesser->getWorkManageModule().setFlag(isAttached, arg.getIntData());
        }
        return true;
    }
    case 18: {
        int index = 0;
        if (acmd->getArgNum() > 0) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 0)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        testGround(index);
        return true;
    }
    case 21: {
        update(1);
        return true;
    }
    case 9: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        bool isSet = true;
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg setArg;
            if (!acmd->getArg(&setArg, 1)) {
                return true;
            }
            isSet = setArg.getBoolData();
            if (acmd->getArgNum() > 2) {
                acCmdArg indexArg;
                if (!acmd->getArg(&indexArg, 2)) {
                    return true;
                }
                index = indexArg.getIntData();
            }
        }
        setShapeFlag(static_cast<soGroundShapeImpl::ShapeFlagId>(static_cast<u16>(arg.getIntData())), isSet, index);
        return true;
    }
    case 10: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 3) {
            return true;
        }
        setGrCollisionMode(arg.getBoolData());
        return true;
    }
    case 11: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int index = 0;
        if (acmd->getArgNum() > 1) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 1)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        attach(arg.getIntData(), index);
        return true;
    }
    case 12: {
        int index = 0;
        if (acmd->getArgNum() > 0) {
            acCmdArg indexArg;
            if (!acmd->getArg(&indexArg, 0)) {
                return true;
            }
            index = indexArg.getIntData();
        }
        detach(index);
        return true;
    }
    case 13: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        // BYTES: the unread initial value is a third literal in the function, so MWCC reads them through one pool base.
        float x = 1.0f;
        if (acGetCmdArg(args, 0).getArgType() == 1) {
            x = acGetCmdArg(args, 0).getFloatData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            x = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        float y;
        if (acGetCmdArg(args, 1).getArgType() == 1) {
            y = acGetCmdArg(args, 1).getFloatData();
        } else if (acGetCmdArg(args, 1).getArgType() == 5) {
            y = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else {
            return true;
        }
        bool isRight;
        if (acGetCmdArg(args, 2).getArgType() == 5) {
            isRight = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 2).getValueIndexData(), 0) != 0;
        } else {
            isRight = acGetCmdArg(args, 2).getBoolData();
        }
        float speed;
        if (acGetCmdArg(args, 3).getArgType() == 1) {
            speed = acGetCmdArg(args, 3).getFloatData();
        } else if (acGetCmdArg(args, 3).getArgType() == 5) {
            speed = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 3).getValueIndexData(), 0);
        } else {
            return true;
        }
        if (acGetCmdArg(args, 4).getArgType() != 5) {
            return true;
        }
        int workFlag = acGetCmdArg(args, 4).getValueIndexData();
        int lineIndex = 0;
        if (acmd->getArgNum() >= 6) {
            if (acGetCmdArg(args, 5).getArgType() == 0) {
                lineIndex = acGetCmdArg(args, 5).getIntData();
            } else if (acGetCmdArg(args, 5).getArgType() == 5) {
                lineIndex = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 5).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        int index = 0;
        if (acmd->getArgNum() >= 7) {
            if (acGetCmdArg(args, 6).getArgType() == 0) {
                index = acGetCmdArg(args, 6).getIntData();
            } else if (acGetCmdArg(args, 6).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 6).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        bool isForce = false;
        if (acmd->getArgNum() >= 8) {
            if (acGetCmdArg(args, 7).getArgType() == 5) {
                isForce = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 7).getValueIndexData(), 0) != 0;
            } else {
                isForce = acGetCmdArg(args, 7).getBoolData();
            }
        }
        bool isStarted = startTrace(x, y, isRight, speed, lineIndex, index, isForce);
        m_moduleAccesser->getWorkManageModule().setFlag(isStarted, workFlag);
        return true;
    }
    case 14: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float distance;
        if (acGetCmdArg(args, 0).getArgType() == 1) {
            distance = acGetCmdArg(args, 0).getFloatData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            distance = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        if (acGetCmdArg(args, 1).getArgType() != 5) {
            return true;
        }
        int workX = acGetCmdArg(args, 1).getValueIndexData();
        if (acGetCmdArg(args, 2).getArgType() != 5) {
            return true;
        }
        int workY = acGetCmdArg(args, 2).getValueIndexData();
        int index = 0;
        if (acmd->getArgNum() >= 4) {
            if (acGetCmdArg(args, 3).getArgType() == 0) {
                index = acGetCmdArg(args, 3).getIntData();
            } else if (acGetCmdArg(args, 3).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 3).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        Vec2f vec = getTraceTargetVec(index, distance);
        soWorkManageModule& workManageModule = m_moduleAccesser->getWorkManageModule();
        workManageModule.setFloat(vec.m_x, workX);
        workManageModule.setFloat(vec.m_y, workY);
        return true;
    }
    case 15: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float distance;
        if (acGetCmdArg(args, 0).getArgType() == 1) {
            distance = acGetCmdArg(args, 0).getFloatData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            distance = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        if (acGetCmdArg(args, 1).getArgType() != 5) {
            return true;
        }
        int workX = acGetCmdArg(args, 1).getValueIndexData();
        if (acGetCmdArg(args, 2).getArgType() != 5) {
            return true;
        }
        int workY = acGetCmdArg(args, 2).getValueIndexData();
        int index = 0;
        if (acmd->getArgNum() >= 4) {
            if (acGetCmdArg(args, 3).getArgType() == 0) {
                index = acGetCmdArg(args, 3).getIntData();
            } else if (acGetCmdArg(args, 3).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 3).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        Vec2f vec = getTraceTargetPosturePos(index, distance);
        soWorkManageModule& workManageModule = m_moduleAccesser->getWorkManageModule();
        workManageModule.setFloat(vec.m_x, workX);
        workManageModule.setFloat(vec.m_y, workY);
        return true;
    }
    case 16: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float x;
        if (acGetCmdArg(args, 0).getArgType() == 1) {
            x = acGetCmdArg(args, 0).getFloatData();
        } else if (acGetCmdArg(args, 0).getArgType() == 5) {
            x = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        float y;
        if (acGetCmdArg(args, 1).getArgType() == 1) {
            y = acGetCmdArg(args, 1).getFloatData();
        } else if (acGetCmdArg(args, 1).getArgType() == 5) {
            y = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else {
            return true;
        }
        bool isRight;
        if (acGetCmdArg(args, 2).getArgType() == 5) {
            isRight = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 2).getValueIndexData(), 0) != 0;
        } else {
            isRight = acGetCmdArg(args, 2).getBoolData();
        }
        if (acGetCmdArg(args, 3).getArgType() != 5) {
            return true;
        }
        int workFlag = acGetCmdArg(args, 3).getValueIndexData();
        int lineIndex = 0;
        if (acmd->getArgNum() >= 5) {
            if (acGetCmdArg(args, 4).getArgType() == 0) {
                lineIndex = acGetCmdArg(args, 4).getIntData();
            } else if (acGetCmdArg(args, 4).getArgType() == 5) {
                lineIndex = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 4).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        int index = 0;
        if (acmd->getArgNum() >= 6) {
            if (acGetCmdArg(args, 5).getArgType() == 0) {
                index = acGetCmdArg(args, 5).getIntData();
            } else if (acGetCmdArg(args, 5).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 5).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        bool isRenewed = renewTrace(isRight, lineIndex, index, x, y);
        m_moduleAccesser->getWorkManageModule().setFlag(isRenewed, workFlag);
        return true;
    }
    case 17: {
        endTrace(0);
        return true;
    }
    case 20: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        if (acGetCmdArg(args, 0).getArgType() != 5) {
            return true;
        }
        int workX = acGetCmdArg(args, 0).getValueIndexData();
        if (acGetCmdArg(args, 1).getArgType() != 5) {
            return true;
        }
        int workY = acGetCmdArg(args, 1).getValueIndexData();
        int index = 0;
        if (acmd->getArgNum() >= 3) {
            if (acGetCmdArg(args, 2).getArgType() == 0) {
                index = acGetCmdArg(args, 2).getIntData();
            } else if (acGetCmdArg(args, 2).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 2).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        Vec2f vec = getTraceVecFromLine(index);
        soWorkManageModule& workManageModule = m_moduleAccesser->getWorkManageModule();
        workManageModule.setFloat(vec.m_x, workX);
        workManageModule.setFloat(vec.m_y, workY);
        return true;
    }
    case 19: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        if (acGetCmdArg(args, 0).getArgType() != 5) {
            return true;
        }
        int work = acGetCmdArg(args, 0).getValueIndexData();
        int index = 0;
        if (acmd->getArgNum() >= 2) {
            if (acGetCmdArg(args, 1).getArgType() == 0) {
                index = acGetCmdArg(args, 1).getIntData();
            } else if (acGetCmdArg(args, 1).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        float distance = getTraceDistanceFromLine(index);
        m_moduleAccesser->getWorkManageModule().setFloat(distance, work);
        return true;
    }
    case 26: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 3) {
            return true;
        }
        m_detachChangeStatus = arg.getBoolData();
        return true;
    }
    case 27: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 3) {
            return true;
        }
        setEventToGroundStatus(arg.getBoolData(), 0);
        return true;
    }
    }
    return false;
}

bool soGroundModuleImpl::isObserv(char unk1) { return unk1 == 8; }

bool soGroundModuleImpl::isTraced() { return m_groundTracer->isTraced(); }

bool soGroundModuleImpl::canTraceStart(u8 p0, u32 p1, u32 index, float p3) { return m_groundTracer->canStart(p1, p0, this, index, p3); }

bool soGroundModuleImpl::startTrace(float p0, float p1, bool p2, float p3, u32 p4, u32 index, bool p6) {
    m_groundShapeArray->at(index).setTracerType(true);
    bool result = m_groundTracer->start(p4, p2, &m_moduleAccesser->getPostureModule(), this, index, p6, p0, p1, p3);
    Vec2f center = getCenterPos(index);
    Vec3f pos(center.m_x, center.m_y, 0.0f);
    relocate((Vec2f*)&pos, index);
    return result;
}

Vec2f soGroundModuleImpl::getTraceTargetVec(u32 index, float p1) { return m_groundTracer->getTraceTargetVec(this, index, p1); }

Vec2f soGroundModuleImpl::getTraceTargetPosturePos(u32 index, float p1) { return m_groundTracer->getTraceTargetPosturePos(this, index, p1); }

bool soGroundModuleImpl::isTraceArrived(u32 index, float p1) { return m_groundTracer->isArrived(&m_moduleAccesser->getPostureModule(), this, index, p1); }

bool soGroundModuleImpl::canIntercept(u8 p0, u32 p1, u32 index, float p3) { return m_groundTracer->canIntercept(p1, p0, this, index, p3); }

bool soGroundModuleImpl::renewTrace(bool p0, u32 p1, u32 index, float p3, float p4) {
    bool result = m_groundTracer->renew(p1, p0, &m_moduleAccesser->getPostureModule(), this, index, p3, p4);
    Vec2f center = getCenterPos(index);
    Vec3f pos(center.m_x, center.m_y, 0.0f);
    relocate((Vec2f*)&pos, index);
    return result;
}

void soGroundModuleImpl::endTrace(u32 index) {
    m_groundShapeArray->at(index).setTracerType(false);
    m_groundTracer->end();
}

Vec2f soGroundModuleImpl::getTraceGroundMovementSpeed() { return m_groundTracer->getGroundMovementSpeed(); }

float soGroundModuleImpl::getTraceDistanceFromLine(u32 index) { return m_groundTracer->getDistanceFromCurrentLine(this, index, true); }

Vec2f soGroundModuleImpl::getTraceVecFromLine(u32 index) { return m_groundTracer->getVecFromCurrentLine(this, index); }

bool soGroundModuleImpl::isSameNormalTraceLineCurrentAndNext(u32 index) { return m_groundTracer->isSameNormalTraceLineCurrentAndNext(this, index); }

bool soGroundModuleImpl::isOpenTraceLineCurrentAndNext(u32 index) { return m_groundTracer->isOpenTraceLineCurrentAndNext(this, index); }

bool soGroundModuleImpl::isTouchTraceLine(u32 index) { return m_groundTracer->isTouchCurrentLine(this, index); }

void soGroundModuleImpl::updateTrace(bool p0, u32 index) { m_groundTracer->update(p0, this, index); }

void soGroundModuleImpl::testGround(u32 index) {
    m_groundShapeArray->at(index).m_collStatus->test();
    Vec3f pos = getCorrectPos(0);
    m_moduleAccesser->getPostureModule().setPos(&pos);
}

void soGroundModuleImpl::setDetachChangeStatus(bool p0) { m_detachChangeStatus = p0; }

void soGroundModuleImpl::setIgnoreFriction(bool p0) { m_ignoreFriction = p0; }

soGroundConditionChecker* soGroundModuleImpl::getConditionChecker() { return m_groundConditionChecker; }

float soGroundModuleImpl::getZ() { return m_Z; }

void soGroundModuleImpl::setZ(float Z) { m_Z = Z; }

void soGroundModuleImpl::setCliffBackRangeXMul(float cliffBackRangeXMul) { m_cliffBackRangeXMul = cliffBackRangeXMul; }

void soGroundModuleImpl::setCliffHangData(void* p0) { m_cliffHangData = p0; }

void soGroundModuleImpl::pause(bool p0) { m_pause = p0; }
