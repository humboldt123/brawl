#include <so/so_module_accesser.h>
#include <so/ground/so_ground_shape_impl.h>
#include <st/stage.h>

// Raw view of the grCollStatus words soGroundShapeImpl pokes at (HYPOTHESIS names; offsets from the decompilation).
struct GrStatusView {
    char _0[0x6C];
    s32 m_attach : 8;          // 0x6C: 1 while attached to a moving line
    u8 m_attachKind : 8;       // 0x6D
    char _6E[5];
    struct Flags {
        u8 : 5;
        u8 m_ledgeSomething : 1;
        u8 : 2;
    } m_flags;                 // 0x73
    char _74[8];
    u32 m_noPreMap : 8;        // 0x7C: 0 = the pre-map test is on, 1 = off
    u32 : 24;
};

// HYPOTHESIS: the data of a Shape_Rhombus_Modify shape: the model nodes the rhombus is built around and the smallest
// size it may get (soGroundShapeData has the words of the other two kinds).
struct RhombusModifyDataView {
    u8 m_kind;
    u32* m_nodeIds;
    u32 m_nodeNum;
    float m_minHeight;
    float m_minWidth;
    float m_centerY;
};

// HYPOTHESIS: the four sides soLinkModule::adjustLinkGroundCollision works on; it writes them as a float array.
struct RhombusSides {
    union {
        struct {
            float m_top;
            float m_bottom;
            float m_left;
            float m_right;
        };
        float m_values[4];
    };
};

// HYPOTHESIS: which walls are touched: bit 0 the left one or the ceiling, bit 1 the right one or the floor.
struct TouchBits {
    u8 m_bits;
};

// HYPOTHESIS: the word at +0x38 of soGroundShapeImpl with the two counters that its header leaves unnamed.
// TODO: name them in so_ground_shape_impl.h instead. In some checkouts (it depends on the folder) that change makes two Trainer
// units hit the internal compiler error: ft_poke_trainer_thunks_386514 and ft_poke_trainer_vector_thunks_38649C.
struct ShapeStateView {
    u32 : 20;
    u32 m_unk3A_4 : 4; // updates left with the touched left/right walls limiting the shape (Min_LR)
    u32 m_unk3B_0 : 4; // the same for the touched ceiling/floor (Min_U)
    u32 : 4;
};

static inline float fabsInline(float x) {
    return (float)__fabs(x);
}

soGroundShapeImpl::soGroundShapeImpl() {
    m_correctKind = 0;
    m_cliffCheck = 0;
    m_data = NULL;
    m_collStatus = NULL;
    m_offset.m_x = 0.0f;
    m_offset.m_y = 0.0f;
    m_downFriction = 1.0f;
    m_collMaterialType = 0;
    *(u16*)&m_flag = 0;
    m_shapeKind = (ShapeKind)4;
    m_posReset = false;
    m_testPreMap = false;
    m_testDynamicCollision = true;
    m_testCollStop = false;
    m_eventToGround = true;
}

soGroundShapeImpl::~soGroundShapeImpl() {
    delete m_collStatus;
    m_collStatus = NULL;
}

void soGroundShapeImpl::setCalcLineMove(bool calcLineMove) {
    m_collStatus->m_isCalcLineMove = calcLineMove;
}

void soGroundShapeImpl::setTargetLineCategory(u8 category) {
    m_collStatus->m_targetLineCategory = category;
}

void soGroundShapeImpl::setExclusiveLineAttr(short attr) {
    m_collStatus->m_exclusiveLineAttr = attr;
}

void soGroundShapeImpl::setPassableCheck(bool passableCheck) {
    m_collStatus->setPassableCheck(passableCheck);
}

bool soGroundShapeImpl::isPassableCheck() {
    return m_collStatus->m_noPassableCheck == false;
}

void soGroundShapeImpl::setCloudThrough(bool cloudThrough) {
    m_collStatus->m_isCloudThrough = cloudThrough;
}

bool soGroundShapeImpl::isCloudThrough() {
    return m_collStatus->m_isCloudThrough;
}

bool soGroundShapeImpl::isCloudThroughOut(Vec2f* out) {
    grCollStatus* status = m_collStatus;
    *out = status->m_unk;
    return status->m_isCloudThroughOut;
}

void soGroundShapeImpl::setCorrectIgnoreSlope(bool ignore) {
    m_collStatus->m_isCorrectIgnoreSlope = ignore;
}

void soGroundShapeImpl::setEventToGround(bool eventToGround, u32 store) {
    m_collStatus->m_isEventToGround = eventToGround;
    if (store == 1) {
        m_eventToGround = eventToGround;
    }
}

void soGroundShapeImpl::setTracerType(bool type) {
    if (m_collStatus != NULL) {
        m_collStatus->m_tracerType = type;
    }
}

void soGroundShapeImpl::setSpeed(Vec2f* speed) {
    m_collStatus->setTouchLineSpeed(speed);
}

void soGroundShapeImpl::setSafePos(const Vec2f* pos) {
    float y;
    float x;
    x = pos->m_x;
    y = pos->m_y;
    m_savePos.m_x = x;
    m_savePos.m_y = y;
    m_posReset = false;
}

void soGroundShapeImpl::setFlag(int flag, bool set) {
    if (set == true) {
        *(u16*)&m_flag |= 1 << flag;
    } else {
        *(u16*)&m_flag &= ~(1 << flag);
    }
}

void soGroundShapeImpl::modify(float up, float down, float width) {
    m_rhombusUp = up;
    m_rhombusDown = down;
    m_rhombusWidth = width;
}

void soGroundShapeImpl::modify(float up, float down, float width, int followNode) {
    m_rhombusUp = up;
    m_rhombusDown = down;
    m_rhombusWidth = width;
    m_rhombusFollowNode = followNode;
}

void soGroundShapeImpl::getRhombus(soModuleAccesser* moduleAccesser, float* up, float* down, float* width) {
    // MATCH-ONLY: load/store interleaving
    float v0 = m_rhombusUp;
    float v1 = m_rhombusDown;
    *up = v0;
    float v2 = m_rhombusWidth;
    *down = v1;
    *width = v2;
}

void soGroundShapeImpl::getRhombus(soModuleAccesser* moduleAccesser, float* up, float* down, float* width, int* followNode) {
    // MATCH-ONLY: load/store interleaving
    float v0 = m_rhombusUp;
    float v1 = m_rhombusDown;
    *up = v0;
    float v2 = m_rhombusWidth;
    *down = v1;
    int v3 = m_rhombusFollowNode;
    *width = v2;
    *followNode = v3;
}

void soGroundShapeImpl::clean() {
    if (m_collStatus != NULL) {
        delete m_collStatus;
        m_collStatus = NULL;
    }
    m_posReset = false;
    m_correctKind = 0;
    m_cliffCheck = 0;
    m_data = NULL;
    *(u16*)&m_flag = 0;
    m_offset.m_x = 0.0f;
    m_offset.m_y = 0.0f;
    m_24 = 0.0f;
    m_28 = 0.0f;
    m_shapeKind = (ShapeKind)4;
    m_testPreMap = false;
    m_testDynamicCollision = true;
    m_testCollStop = false;
    m_eventToGround = true;
}

// TODO: exact with a `const soGroundShapeData* data` parameter (MWCC moves loads through a pointer-to-const parameter ahead of
// stores), which changes the symbol name that so_ground_module_impl calls too.
void soGroundShapeImpl::setup(int taskId, soGroundShapeData* data, int heap, u8 flag, grCollStatusEventReceiver* receiver) {
    switch (data->m_kind) {
    case 0:
    case 1:
    case 2:
        m_collStatus = grCollStatus::create(heap, grCollStatus::Setting_Air, 0);
        break;
    }
    m_collStatus->m_enabled = false;
    m_collStatus->m_isCalcLineMove = flag & 1;
    m_collStatus->m_receiver = receiver;
    m_collStatus->m_isEventToGround = false;
    m_collStatus->m_taskId = taskId;
    m_collStatus->m_tracerType = false;
    m_data = data;
    m_shapeKind = (ShapeKind)(data->m_kind & 0xF);
}

void soGroundShapeImpl::activate(int taskId, Vec2f* pos) {
    if (m_collStatus != NULL) {
        m_collStatus->regist();
        m_collStatus->m_taskId = taskId;
        m_collStatus->m_tracerType = false;
    }
    reset(pos);
}

void soGroundShapeImpl::deactivate() {
    grCollStatus* status = m_collStatus;
    if (status != NULL) {
        status->m_enabled = false;
        m_collStatus->unRegist();
    }
    m_correctKind = 5;
    m_cliffCheck = 0;
}

void soGroundShapeImpl::resetStatus() {
    if (m_collStatus != NULL) {
        m_collStatus->resetStatus();
    }
    *(u16*)&m_flag = 0;
    m_posReset = false;
}

void soGroundShapeImpl::setTestCollStop(bool testCollStop, u32 store) {
    m_collStatus->m_testCollStop = testCollStop;
    if (store == 1) {
        m_testCollStop = testCollStop;
    }
}

void soGroundShapeImpl::setTestPreMap(bool testPreMap, u32 store) {
    if (testPreMap == true) {
        ((GrStatusView*)m_collStatus)->m_noPreMap = 0;
    } else {
        ((GrStatusView*)m_collStatus)->m_noPreMap = 1;
    }
    if (store == 1) {
        m_testPreMap = testPreMap;
    }
}

void soGroundShapeImpl::setTestDynamicCollision(bool testDynamicCollision, u32 store) {
    m_collStatus->m_testDynamicCollision = testDynamicCollision;
    if (store == 1) {
        m_testDynamicCollision = testDynamicCollision;
    }
}

void soGroundShapeImpl::enable() {
    grCollStatus* status = m_collStatus;
    if (status == NULL) {
        return;
    }
    status->m_enabled = true;
}

void soGroundShapeImpl::unable() {
    grCollStatus* status = m_collStatus;
    if (status == NULL) {
        return;
    }
    status->m_enabled = false;
}

void soGroundShapeImpl::attach(u8 kind) {
    ((GrStatusView*)m_collStatus)->m_attachKind = kind;
    ((GrStatusView*)m_collStatus)->m_attach = 1;
}

bool soGroundShapeImpl::isAttach() {
    return ((GrStatusView*)m_collStatus)->m_attach == 1;
}

void soGroundShapeImpl::detach() {
    ((GrStatusView*)m_collStatus)->m_attachKind = 0;
    ((GrStatusView*)m_collStatus)->m_attach = 0;
}

void soGroundShapeImpl::getAttackPointBreak(bool* a, bool* b, bool* c, bool* d) {
    grCollStatus* status = m_collStatus;
    *a = status->m_attackPointBreak0;
    *b = status->m_attackPointBreak1;
    *c = status->m_attackPointBreak2;
    *d = status->m_attackPointBreak3;
}

// TODO: getCrushRateUD and getCrushRateLR are exact as const members, which changes the symbol names that
// so_ground_module_impl calls too.
float soGroundShapeImpl::getCrushRateUD() {
    float rate;
    if (m_28 != 0.0f) {
        clRhombus2D shape;
        m_collStatus->getShape(&shape);
        rate = (shape.m_upPos.m_y - shape.m_downPos.m_y) / m_28;
    } else {
        rate = 1.0f;
    }
    return rate;
}

float soGroundShapeImpl::getCrushRateLR() {
    float rate;
    if (m_24 != 0.0f) {
        clRhombus2D shape;
        m_collStatus->getShape(&shape);
        rate = (shape.m_rightPos.m_x - shape.m_leftPos.m_x) / m_24;
    } else {
        rate = 1.0f;
    }
    return rate;
}

void soGroundShapeImpl::initShape() {
    if (m_data == NULL) {
        return;
    }
    m_shapeKind = (ShapeKind)m_data->m_kind;
    // MATCH-ONLY: the reference keeps the second read of m_data.
    soGroundShapeData* const& data = m_data;
    switch (data->m_kind) {
    case 0:
        break;
    case 1:
        modify(data->m_f4, data->m_f8, data->m_fC);
        break;
    case 2:
        modify(data->m_f8, data->m_fC, data->m_f10, data->m_followNode);
        break;
    }
}

void soGroundShapeImpl::reset(Vec2f* pos) {
    if (m_data != NULL) {
        m_shapeKind = (ShapeKind)m_data->m_kind;
        soGroundShapeData* const& data = m_data;
        switch (data->m_kind) {
        case 0:
            m_rhombusUp = 0.0f;
            m_rhombusDown = 0.0f;
            m_rhombusWidth = 0.0f;
            break;
        case 1:
            modify(data->m_f4, data->m_f8, data->m_fC);
            break;
        case 2:
            modify(data->m_f8, data->m_fC, data->m_f10, data->m_followNode);
            break;
        }
    }
    if (m_collStatus != NULL) {
        m_collStatus->resetStatus();
    }
    // MATCH-ONLY: both coordinates are read (y first) before the flags are cleared.
    float x;
    float y;
    y = pos->m_y;
    x = pos->m_x;
    *(u16*)&m_flag = 0;
    m_posReset = false;
    m_savePos.m_x = x;
    m_savePos.m_y = y;
}

void soGroundShapeImpl::clearSetting() {
    if (m_collStatus != NULL) {
        m_collStatus->clearIgnoreLine();
        m_collStatus->m_exclusiveLineAttr = 0;
        m_collStatus->setPassableCheck(true);
        m_collStatus->m_isCloudThrough = false;
        m_collStatus->setAttackPoint(false, false, false, false);
        m_collStatus->m_attackPointFlag = false;
        m_collStatus->m_isEventToGround = m_eventToGround;
        ((GrStatusView*)m_collStatus)->m_noPreMap = m_testPreMap ^ 1;
        m_collStatus->m_testDynamicCollision = m_testDynamicCollision;
        m_collStatus->m_ledgeSomething = false;
        m_collStatus->m_testCollStop = m_testCollStop;
    }
    *(u16*)&m_flag = 0;
    m_shapeKind = (ShapeKind)m_data->m_kind;
}

void soGroundShapeImpl::updateDownMaterialInfo() {
    int materialType = m_collStatus->getTouchLineMaterialType(grCollStatus::Touch_Down);
    m_collMaterialType = materialType;
    m_downFriction = g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(materialType)->m_downFriction;
}

void soGroundShapeImpl::calcRhombusModify(soModuleAccesser* moduleAccesser, float* left, float* bottom, float* right, float* top) {
    RhombusModifyDataView* data = (RhombusModifyDataView*)m_data;
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    // FLT_MAX and, for the upper limits, FLT_MIN (the smallest positive float).
    *left = 3.4028235e+38f;
    *bottom = 0.0f;
    *right = 1.17549435e-38f;
    *top = 1.17549435e-38f;
    for (u32 i = 0; i < data->m_nodeNum; i++) {
        Vec3f nodePos = moduleAccesser->getModelModule().getNodeGlobalPosition(data->m_nodeIds[i], false);
        float x = nodePos.m_x - pos.m_x;
        float y = nodePos.m_y - pos.m_y;
        if (*left > x) {
            *left = x;
        }
        if (*right < x) {
            *right = x;
        }
        if (*bottom > y) {
            *bottom = y;
        }
        if (*top < y) {
            *top = y;
        }
    }
}

void soGroundShapeImpl::updateRhombusModify(soModuleAccesser* moduleAccesser) {
    ShapeStateView& state = *static_cast<ShapeStateView*>(static_cast<void*>(&m_correctKind));
    RhombusModifyDataView* data = (RhombusModifyDataView*)m_data;
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    Vec2f offset;
    float offsetY = m_offset.m_y;
    offset.m_y = scale * offsetY;
    float offsetX = m_offset.m_x;
    offset.m_x = scale * offsetX;
    grCollStatus* status = m_collStatus;
    clRhombus2D prev;
    status->getShape(&prev);
    float top;
    float bottom;
    float right;
    float left;
    left = prev.m_leftPos.m_x - prev.m_downPos.m_x;
    right = prev.m_rightPos.m_x - prev.m_downPos.m_x;
    bottom = 0.0f;
    top = prev.m_upPos.m_y - prev.m_downPos.m_y;
    moduleAccesser->getModelModule().setUpMtx(data->m_nodeIds, data->m_nodeNum);
    // HYPOTHESIS: the map types the first parameter int, but the callers pass the address of the four sides.
    if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Fix)) {
        if (moduleAccesser->getLinkModule().chkLinkedAttribute(soLinkConnection::Attribute_Reference_Parent_Ground_Collision) == true) {
            RhombusSides adjusted;
            RhombusSides sides = {top, bottom, left, right};
            adjusted = sides;
            moduleAccesser->getLinkModule().adjustLinkGroundCollision((int)&sides, adjusted.m_values);
            left = adjusted.m_left;
            bottom = adjusted.m_bottom;
            top = adjusted.m_top;
            right = adjusted.m_right;
        }
    } else {
        calcRhombusModify(moduleAccesser, &left, &bottom, &right, &top);
        if (moduleAccesser->getLinkModule().chkLinkedAttribute(soLinkConnection::Attribute_Reference_Parent_Ground_Collision) == true) {
            RhombusSides adjusted;
            RhombusSides sides = {top, bottom, left, right};
            adjusted = sides;
            moduleAccesser->getLinkModule().adjustLinkGroundCollision((int)&sides, adjusted.m_values);
            left = adjusted.m_left;
            bottom = adjusted.m_bottom;
            top = adjusted.m_top;
            right = adjusted.m_right;
        }
        float minWidth = data->m_minWidth;
        float minHeight = data->m_minHeight;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            minWidth *= scale;
            minHeight *= scale;
        }
        minWidth = 1.0f > minWidth ? 1.0f : minWidth;
        minHeight = 1.0f > minHeight ? 1.0f : minHeight;
        if (fabsInline(right - left) < minWidth) {
            float half = 0.5f * minWidth;
            left = -half;
            right = half;
        }
        right = right < 0.5f ? 0.5f : right;
        left = left > -0.5f ? -0.5f : left;
        if (fabsInline(top - bottom) < minHeight) {
            float center = 0.5f * (top + bottom);
            float half = 0.5f * minHeight;
            top = center + half;
            bottom = center - half;
        }
        top = top < 1.0f ? 1.0f : top;
        if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Free_Y)) {
            m_rhombusDown = bottom;
        } else if (bottom < 0.0f) {
            bottom = 0.0f;
        } else if (m_flag.m_bits & (1 << Shape_Flag_Ground)) {
            bottom = 0.0f;
        }
        if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Min_LR)) {
            left = -1.0f;
            right = 1.0f;
            // BYTES: the bits start as a copy of a zeroed temporary; a plain 0 folds into the first OR.
            TouchBits touch = TouchBits();
            if (status->isTouch(grCollStatus::Touch_Left)) {
                touch.m_bits |= 1;
            }
            if (status->isTouch(grCollStatus::Touch_Right)) {
                touch.m_bits |= 2;
            }
            if (touch.m_bits) {
                if (state.m_unk3A_4) {
                    state.m_unk3A_4--;
                } else {
                    state.m_unk3A_4 = 2;
                }
            }
            if (state.m_unk3A_4) {
                if (touch.m_bits & 1) {
                    left = (prev.m_leftPos.m_x - pos.m_x) - 0.01f;
                }
                if (touch.m_bits & 2) {
                    right = 0.01f + (prev.m_rightPos.m_x - pos.m_x);
                }
            }
        } else {
            state.m_unk3A_4 = 0;
        }
        if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Min_U)) {
            bottom = 0.0f;
            top = 2.0f;
            TouchBits touch = TouchBits();
            if (status->isTouch(grCollStatus::Touch_Up)) {
                touch.m_bits |= 1;
            }
            if (status->isTouch(grCollStatus::Touch_Down)) {
                touch.m_bits |= 2;
            }
            if (touch.m_bits) {
                if (state.m_unk3B_0) {
                    state.m_unk3B_0--;
                } else {
                    state.m_unk3B_0 = 2;
                }
            }
            if (state.m_unk3B_0) {
                if (touch.m_bits & 1) {
                    top = 0.01f + (prev.m_upPos.m_y - pos.m_y);
                }
                if (touch.m_bits & 2) {
                    // BUG: the touched floor moves the top, not the bottom (writing bottom does not match).
                    top = 0.01f + (prev.m_downPos.m_y - pos.m_y);
                }
            }
        } else {
            state.m_unk3B_0 = 0;
        }
    }
    float centerY = data->m_centerY + 0.5f * (top + bottom);
    if (fabsInline(top - bottom) < 1.0f) {
        top += 1.0f;
        centerY = 0.5f * (top + bottom);
    }
    if (top < 1.0f) {
        top = 1.0f;
    }
    if (left > -1.0f) {
        left = -1.0f;
    }
    if (right < 1.0f) {
        right = 1.0f;
    }
    if (top < bottom) {
        top = 1.0f + bottom;
    }
    if (centerY > top || centerY < bottom) {
        centerY = 0.5f * (top + bottom);
    }
    if (top - centerY < 0.001f || centerY - bottom < 0.001f) {
        centerY = 0.5f * (top + bottom);
    }
    if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Front_Fix)) {
        if (-1.0f == lr) {
            left = -0.1f;
        } else if (1.0f == lr) {
            right = 0.1f;
        }
    }
    if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Up_Fix)) {
        top = 0.1f + centerY;
    }
    clRhombus2D shape(offset.m_y + (top + pos.m_y), offset.m_y + (bottom + pos.m_y), offset.m_x + (left + pos.m_x),
                      offset.m_x + (right + pos.m_x), pos.m_x + offset.m_x, offset.m_y + (centerY + pos.m_y));
    if (!m_posReset) {
        m_posReset = true;
        clRhombus2D start(0.1f + m_savePos.m_y, m_savePos.m_y - 0.1f, m_savePos.m_x - 0.1f, 0.1f + m_savePos.m_x,
                          m_savePos.m_x, m_savePos.m_y);
        m_collStatus->setShapeKeepPrev(&start);
        m_collStatus->setShapeKeepPrev(&shape);
    } else {
        m_collStatus->setShapeKeepPrev(&shape);
    }
    m_savePos.m_x = shape.m_centerPos.m_x;
    m_savePos.m_y = shape.m_centerPos.m_y;
    float height = shape.m_upPos.m_y - shape.m_downPos.m_y;
    float width = shape.m_rightPos.m_x - shape.m_leftPos.m_x;
    m_28 = height;
    m_24 = width;
    if (lr > 0.0f) {
        status->m_unkB = 1;
    } else if (lr < 0.0f) {
        status->m_unkB = 0;
    } else {
        status->m_unkB = 3;
    }
}

void soGroundShapeImpl::updateRhombus(soModuleAccesser* moduleAccesser) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    Vec2f offset;
    float offsetY = m_offset.m_y;
    offset.m_y = scale * offsetY;
    float offsetX = m_offset.m_x;
    offset.m_x = scale * offsetX;
    grCollStatus* status = m_collStatus;
    float top;
    float bottom;
    float right;
    float left;
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_U))) {
        top = m_rhombusUp;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            top *= scale;
        }
    } else {
        top = 1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_D))) {
        bottom = m_rhombusDown;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            bottom *= scale;
        }
    } else {
        bottom = -1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_L))) {
        left = -m_rhombusWidth;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            left *= scale;
        }
    } else {
        left = -1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_R))) {
        right = m_rhombusWidth;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            right *= scale;
        }
    } else {
        right = 1.0f;
    }
    clRhombus2D shape(offset.m_y + (top + pos.m_y), offset.m_y + (bottom + pos.m_y), offset.m_x + (left + pos.m_x),
                      offset.m_x + (right + pos.m_x), pos.m_x + offset.m_x,
                      offset.m_y + (pos.m_y + 0.5f * (top + bottom)));
    if (!m_posReset) {
        m_posReset = true;
        clRhombus2D start(0.1f + m_savePos.m_y, m_savePos.m_y - 0.1f, m_savePos.m_x - 0.1f, 0.1f + m_savePos.m_x,
                          m_savePos.m_x, m_savePos.m_y);
        m_collStatus->setShapeKeepPrev(&start);
        m_collStatus->setShapeKeepPrev(&shape);
    } else {
        m_collStatus->setShapeKeepPrev(&shape);
    }
    m_savePos.m_x = shape.m_centerPos.m_x;
    m_savePos.m_y = shape.m_centerPos.m_y;
    float height = shape.m_upPos.m_y - shape.m_downPos.m_y;
    float width = shape.m_rightPos.m_x - shape.m_leftPos.m_x;
    m_28 = height;
    m_24 = width;
    if (lr > 0.0f) {
        status->m_unkB = 1;
    } else if (lr < 0.0f) {
        status->m_unkB = 0;
    } else {
        status->m_unkB = 3;
    }
}

void soGroundShapeImpl::updateRhombusFollowNode(soModuleAccesser* moduleAccesser) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    Vec2f offset;
    // MATCH-ONLY: the scaled y (and the width below) are named locals; as unnamed temporaries they swap the registers
    // of lr and scale.
    float offsetY = m_offset.m_y;
    float scaledY = scale * offsetY;
    offset.m_y = scaledY;
    float offsetX = m_offset.m_x;
    offset.m_x = scale * offsetX;
    Vec3f nodePos = moduleAccesser->getModelModule().getNodeGlobalPosition(m_rhombusFollowNode, false);
    grCollStatus* status = m_collStatus;
    float top;
    float bottom;
    float right;
    float left;
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_U))) {
        top = m_rhombusUp;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            top *= scale;
        }
    } else {
        top = 1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_D))) {
        bottom = m_rhombusDown;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            bottom *= scale;
        }
    } else {
        bottom = -1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_L))) {
        float width = m_rhombusWidth;
        left = -width;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            left *= scale;
        }
    } else {
        left = -1.0f;
    }
    if (!(m_flag.m_bits & (1 << Shape_Rhombus_Flag_Min_R))) {
        right = m_rhombusWidth;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            right *= scale;
        }
    } else {
        right = 1.0f;
    }
    clRhombus2D shape(offset.m_y + (top + nodePos.m_y), offset.m_y + (bottom + nodePos.m_y),
                      offset.m_x + (left + nodePos.m_x), offset.m_x + (right + nodePos.m_x), nodePos.m_x + offset.m_x,
                      offset.m_y + (nodePos.m_y + 0.5f * (top + bottom)));
    if (!m_posReset) {
        m_posReset = true;
        clRhombus2D start(0.1f + m_savePos.m_y, m_savePos.m_y - 0.1f, m_savePos.m_x - 0.1f, 0.1f + m_savePos.m_x,
                          m_savePos.m_x, m_savePos.m_y);
        m_collStatus->setShapeKeepPrev(&start);
        m_collStatus->setShapeKeepPrev(&shape);
    } else {
        m_collStatus->setShapeKeepPrev(&shape);
    }
    m_savePos.m_x = shape.m_centerPos.m_x;
    m_savePos.m_y = shape.m_centerPos.m_y;
    float height = shape.m_upPos.m_y - shape.m_downPos.m_y;
    float width = shape.m_rightPos.m_x - shape.m_leftPos.m_x;
    m_28 = height;
    m_24 = width;
    if (lr > 0.0f) {
        status->m_unkB = 1;
    } else if (lr < 0.0f) {
        status->m_unkB = 0;
    } else {
        status->m_unkB = 3;
    }
}

void soGroundShapeImpl::update(soModuleAccesser* moduleAccesser, int state) {
    switch (m_shapeKind) {
    case Shape_Rhombus_Modify:
        updateRhombusModify(moduleAccesser);
        break;
    case Shape_Rhombus:
        updateRhombus(moduleAccesser);
        break;
    case Shape_Rhombus_Follow_Node:
        updateRhombusFollowNode(moduleAccesser);
        break;
    }
    // MATCH-ONLY: the flag byte is copied, changed and written back; a direct bit store swaps r3 and r4.
    GrStatusView::Flags flags = ((GrStatusView*)m_collStatus)->m_flags;
    flags.m_ledgeSomething = state != 1;
    ((GrStatusView*)m_collStatus)->m_flags = flags;
}

void soGroundShapeImpl::getCorrectPos(Vec2f* out, float scale) {
    Vec2f offset;
    float y = m_offset.m_y;
    offset.m_y = scale * y;
    float x = m_offset.m_x;
    offset.m_x = scale * x;
    switch (m_shapeKind) {
    case Shape_Rhombus: {
        clRhombus2D shape;
        m_collStatus->getShape(&shape);
        out->m_x = shape.m_downPos.m_x - offset.m_x;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            out->m_y = (shape.m_downPos.m_y - m_rhombusDown * scale) - offset.m_y;
        } else {
            out->m_y = (shape.m_downPos.m_y - m_rhombusDown) - offset.m_y;
        }
        break;
    }
    case Shape_Rhombus_Modify: {
        clRhombus2D shape;
        m_collStatus->getShape(&shape);
        out->m_x = shape.m_downPos.m_x - offset.m_x;
        if (m_flag.m_bits & (1 << Shape_Rhombus_Modify_Flag_Free_Y)) {
            out->m_y = (shape.m_downPos.m_y - m_rhombusDown) - offset.m_y;
        } else {
            out->m_y = shape.m_downPos.m_y - offset.m_y;
        }
        break;
    }
    case Shape_Rhombus_Follow_Node: {
        clRhombus2D shape;
        m_collStatus->getShape(&shape);
        out->m_x = shape.m_downPos.m_x - offset.m_x;
        if (!(m_flag.m_bits & (1 << Shape_Flag_Ignore_Scale))) {
            out->m_y = (shape.m_downPos.m_y - m_rhombusDown * scale) - offset.m_y;
        } else {
            out->m_y = (shape.m_downPos.m_y - m_rhombusDown) - offset.m_y;
        }
        break;
    }
    }
}

void soGroundShapeImpl::setAttackPoint(bool a, bool b, bool c, bool d, bool flag) {
    m_collStatus->setAttackPoint(a, b, c, d);
    m_collStatus->m_attackPointFlag = flag;
}
