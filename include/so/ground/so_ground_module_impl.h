// Local BrawlHeaders shadow: expose fighter-builder constructors and retain
// full-word masks in the native ground-contact normal/position queries.
// getTouchFlag and isAttachable also exchange a word-sized mask: the getter
// builds bits 0..3 and Luigi forwards it without byte narrowing.
// HYPOTHESIS: int models that ABI; the original mask typedef is unknown.
// isTouch takes the same word mask (soGroundModuleImpl::isTouch tests it unnarrowed, and the enemy kinetic and damage
// callers pass it without a clrlwi), and getTouchCount answers grCollStatus's word counter (callers compare it whole).
// The const getters are the ones whose soGroundModuleImpl body loads m_groundShapeArray above the LR save
// (`lwz r3,0x28(r3)` before `stw r0`): MWCC only schedules a member load over the prologue stores for a const `this`.
// isPassableCheck and the setters keep source order, so they stay non-const. The sora_melee symbol names are
// reconstructions (no original map), so their missing `C` was not evidence.
#pragma once

#include <StaticAssert.h>
#include <gr/collision/gr_collision_status.h>
#include <memory.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_matrix.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/ground/so_ground_shape_impl.h>
#include <so/ground/so_ground_tracer_impl.h>
#include <so/so_array.h>
#include <so/event/so_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
class StageObject;

class soGroundConditionChecker {
public:
    virtual ~soGroundConditionChecker() { }
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser) = 0;
};

class soGroundModule : SO_NULL_BASE_ACCESS soNull, public soNullable {

public:
#ifdef SO_NULL_UNIT
    soGroundModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soGroundModule();
    virtual void setup(void*, int taskId, u8);
    virtual void clean();
#ifdef IT_ITEM_OBSERVER_CTORS
    // BYTES: BaseItem::reset passes a compare result for the last two flags without narrowing it, so they were declared bool.
    virtual void constructGrCollision(int, int, Heaps::HeapType, bool, bool, bool);
#elif defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void constructGrCollision(int, u16, Heaps::HeapType, u8, u8, u8);
#else
    virtual void constructGrCollision(int, int, Heaps::HeapType, u8, u8, u8);
#endif
    virtual void activate(int taskId, Vec2f*);
    virtual void deactivate();
    virtual void relocate(Vec2f*, u32 index);
    virtual void begin();
    virtual void update(u32);
    virtual void processFixPosition();
    virtual float getRotateYForGrCollisionMatrix();
    virtual void updateCheckGrCollision();
    virtual void updateGrCollisionMatrix();
    virtual void pause(bool);
    virtual void apply();
    virtual bool isReferenceModelNode();
    virtual void setCorrect(soGroundShapeImpl::CorrectKind correct, u32 index);
    virtual soGroundShapeImpl::CorrectKind getCorrect(u32 index) const;
    virtual void setCalcLineMove(bool calcLineMove, u32 index);
    virtual void setTargetLineCategory(grCollisionLine::CategoryMask targetLineCategory, u32 index);
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: soGroundModuleImpl::notifyEventAnimCmd passes the converted flags through these slots without a clrlwi, so
    // the parameters are bool (the exclusive line attribute gets a clrlwi 16: u16; the attach mask is a word).
    virtual void setExclusiveLineAttr(u16 exclusiveLineAttr, u32 index);
#else
    virtual void setExclusiveLineAttr(short exclusiveLineAttr, u32 index);
#endif
    virtual void setPassableCheck(bool passableCheck, u32 index);
    virtual bool isPassableCheck(u32 index);
    virtual void setCloudThrough(bool cloudThrough, u32 index);
    virtual bool isCloudThrough(u32 index) const;
    virtual bool isCloudThroughOut(Vec2f* out, u32 index) const;
    virtual void setCorrectIgnoreSlope(bool correctIgnoreSlope, u32 index);
    virtual void setCliffCheck(soGroundShapeImpl::CliffCheckKind, u32 index);
    virtual void setCliffHangData(void*);
    virtual void selectCliffHangData(u32 i, u32 index);
    virtual void setCliffBackRangeXMul(float cliffBackRangeXMul);
    virtual bool isStCliff(u32 index);
    virtual Vec3f getCorrectPos(u32 index) const;
    virtual void setCliffTeam(u8 cliffTeam, u32 index);
    virtual void entryCliff(u32 index);
    virtual void leaveCliff(u32 index);
    virtual Vec3f getCliffPos(u32 index) const;
    virtual float getCliffDir(u32 index) const;
    virtual void setStGroundForce(u32 index);
    virtual void setTestCollStop(bool testCollStop, u32 index);
    virtual void setTestCollStopStatus(bool testCollStop, u32 index);
    virtual void setTestPreMap(bool testPreMap, u32 index);
    virtual void setTestPreMapStatus(bool testPreMap, u32 index);
    virtual void setTestDynamicCollisionStatus(bool testDynamicCollision, u32 index);
    virtual void setTestDynamicCollision(bool testDynamicCollision, u32 index);
    virtual void setEventToGround(bool eventToGround, u32 index);
    virtual void setEventToGroundStatus(bool eventToGround, u32 index);
    virtual grCollStatus* getCollStatus(u32 index) const;
    virtual bool isOttotto(float, u32 index);
    virtual bool isNearCliff(float, float, u32 index);
    virtual bool isMissStepR(u32 index) const;
    virtual bool isMissStepL(u32 index) const;
    virtual bool isTouch(int touchMask, u32 index);
    virtual u32 getTouchCount(u32 index) const;
    virtual Vec2f getTouchNormal(int touchMask, u32 index);
    virtual Vec2f getTouchSpeed(grCollStatus::TouchMask, u32 index);
    virtual Vec2f getAttachMovementSpeed(u32 index);
    virtual Vec2f getAttachNormal(u32 index);
    virtual int getTouchFlag(u32 index) const;
    virtual grCollisionLine::MaterialType getTouchMaterialType(grCollStatus::TouchMask, u32 index);
    virtual Vec2f getTouchPos(int touchMask, u32 index);
    virtual bool getTouchAttackData(soCollisionAttackData* outAttackData, int* out2, int* out3, u32 index);
    virtual float getTouchLength(grCollStatus::TouchMask, u32 index);
    virtual float getTouchLineRate(grCollStatus::TouchMask, u32 index);
    virtual bool getTouchNextNormal(bool getNext, Vec2f* outNormal, grCollStatus::TouchMask, u32 index);
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void ignoreTouchLine(int touchMask, u32 index);
#else
    virtual void ignoreTouchLine(grCollStatus::TouchMask, u32 index);
#endif
    virtual bool isDiveDown(u32 index);
    virtual bool isCrush(float, u32 index);
    virtual bool isOnDynamicCollision(u32 index) const;
    virtual u32 getDownLineId(u32 index) const;
    virtual u32 getRightLineId(u32 index) const;
    virtual u32 getLeftLineId(u32 index) const;
    virtual u32 getUpLineId(u32 index) const;
    virtual u32 getDownLeftLineId(u32 index) const;
    virtual u32 getDownRightLineId(u32 index) const;
    virtual u32 getUpLeftLineId(u32 index) const;
    virtual u32 getUpRightLineId(u32 index) const;
    virtual u32 getCliffId(u32 index) const;
    virtual bool isSameJoint(int*, int*);
    virtual Vec2f getUpPos(u32 index) const;
    virtual Vec2f getDownPos(u32 index) const;
    virtual Vec2f getLeftPos(u32 index) const;
    virtual Vec2f getRightPos(u32 index) const;
    virtual Vec2f getCenterPos(u32 index) const;
    virtual float getWidth(u32 index) const;
    virtual Vec2f getDownMovementSpeed(u32 index);
    virtual bool getDownCorrectPos(Vec3f*, Vec3f*, u32 index) const;
    virtual float getDownFriction(u32 index);
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool isCliffOver(int, u32 index);
#else
    virtual bool isCliffOver(u8, u32 index);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: float copy into the by-value Vec2f, both loads and the member load ahead of the stores.
    virtual bool isCliffOverPos(const Vec3f* pos, u8, u32 index) const;
#else
    virtual bool isCliffOverPos(Vec2f* pos, u8, u32 index);
#endif
    virtual void initRhombus(u32 index);
    virtual void modifyRhombus(float newRhombusUp, float newRhombusDown, float newRhombusWidth, u32 index);
    virtual void modifyRhombusUp(float newRhombusUp, u32 index);
    virtual void modifyRhombusDown(float newRhombusDown, u32 index);
    virtual void modifyRhombusWidth(float newRhombusWidth, u32 index);
    virtual void modifyRhombusFollowNode(float newRhombusUp, float newRhombusDown, float newRhombusWidth, int newRhombusFollowNode, u32 index);
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, u32 index);
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, int* outRhombusFollowNode, u32 index);
    virtual void getRhombus(clRhombus2D* outPrevCollShape, clRhombus2D* outCurrentCollShape, u32 index);
    virtual void calcRhombusModify(float* out1, float* out2, float* out3, float* out4, u32 index);
    virtual void setOffsetX(float offsetX, u32 index);
    virtual void setOffsetY(float offsetY, u32 index);
    virtual void setShapeFlag(soGroundShapeImpl::ShapeFlagId flag, bool setFlag, u32 index);
    virtual bool checkShapeFlag(soGroundShapeImpl::ShapeFlagId flag, u32 index) const;
    virtual void setShapeSafePos(Vec2f* safePos, u32 index);
    virtual void setShapeKind(soGroundShapeImpl::ShapeKind shapeKind, u32 index);
    virtual bool isPassableGround(u32 index) const;
    virtual void setZ(float Z);
    virtual float getZ();
    virtual bool attachGround(u32 index);
    virtual bool isAttachable(int touchMask, u32 index) const;
#if defined(SO_GROUND_ATTACH_WORD_MASK) || defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: callers through the interface pass the word-sized touch mask from getTouchFlag unnarrowed (the C4 wall
    // stick). HYPOTHESIS: the interface declared this slot with the mask type; the implementation is attach(u8, u32).
    virtual void attach(int touchMask, u32 index);
#else
    virtual void attach(u8, u32 index);
#endif
    virtual bool isAttach(u32 index) const;
    virtual void detach(u32 index);
    virtual void setAttackPoint(bool, bool, bool, bool, bool, u32 index);
    virtual void getAttackPointBreak(bool*, bool*, bool*, bool*, u32 index) const;
    virtual void test(u32 index);
    virtual bool rayCheckTarget(StageObject* stageobject, bool);
    virtual bool rayCheck(Vec3f*, Vec3f*, bool);
    virtual bool rayCheck(Vec3f*, Vec3f*, Vec3f* out1, Vec3f* out2, bool);
#ifdef SO_GROUND_ATTACH_WORD_MASK
    // BYTES: soGroundTracerImpl::getStartLineWorkId passes its u8 argument on without converting it to bool.
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, u8);
#else
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, bool);
#endif
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, bool);
#else
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, u8);
#endif
    virtual grCollision* getGrCollision();
    virtual bool isEnableGrCollision();
    virtual void setGrCollisionMode(bool);
    virtual u16 getGrCollisionVertexNum();
    virtual void initGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPo);
    virtual void setGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPos);
    virtual void setGrCollisionFlagAll(u16, int);
    virtual void setGrCollisionFlagDefaultAll();
    virtual void renderDebug();
    virtual bool isTraced();
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canTraceStart(bool, u32, u32 index, float);
#else
    virtual bool canTraceStart(u8, u32, u32 index, float);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: startTrace saves a float parameter before the index, so the floats do not all come last. HYPOTHESIS: the
    // order is the argument order of the anim cmd that starts the trace.
    virtual bool startTrace(float, float, bool, float, u32, u32 index, bool);
#else
    virtual bool startTrace(u8, u32, u32 index, u8, float, float, float);
#endif
    virtual Vec2f getTraceTargetVec(u32 index, float);
    virtual Vec2f getTraceTargetPosturePos(u32 index, float);
    virtual bool isTraceArrived(u32 index, float);
#ifdef SO_NULL_UNIT
    virtual bool canTraceIntercept(u8, u32, u32 index, float); // module map (the null module's)
#elif defined(SO_TEMPLATE_WEAK_775AC)
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canIntercept(bool, u32, u32 index, float);
#else
    virtual bool canIntercept(u8, u32, u32 index, float);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual bool renewTrace(bool, u32, u32 index, float, float);
#else
    virtual bool renewTrace(u8, u32, u32 index, float, float);
#endif
    virtual void endTrace(u32 index);
    virtual Vec2f getTraceGroundMovementSpeed();
    virtual float getTraceDistanceFromLine(u32 index);
    virtual Vec2f getTraceVecFromLine(u32 index);
    virtual bool isSameNormalTraceLineCurrentAndNext(u32);
    virtual bool isOpenTraceLineCurrentAndNext(u32);
    virtual bool isTouchTraceLine(u32 index);
    virtual void updateTrace(bool, u32 index);
    virtual void testGround(u32 index);
    virtual soGroundConditionChecker* getConditionChecker();
    virtual void setIgnoreFriction(bool);
    virtual void setDetachChangeStatus(bool);
};
static_assert(sizeof(soGroundModule) == 12, "Class is wrong size!");

class soGroundModuleImpl : public soGroundModule, public soStatusEventObserver, public soAnimCmdEventObserver, public grCollStatusEventReceiver {
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(IT_ITEM_OBSERVER_CTORS)
public:
    soGroundModuleImpl(soModuleAccesser* acc, soArray<soGroundShapeImpl>* shapes, soGroundConditionChecker* checker, soEventObserverRegistrationDesc* regDesc);
#ifdef FT_MODULE_BUILDER
private:
#endif
#endif
public:
    soArray<soGroundShapeImpl>* m_groundShapeArray;
    grCollData* m_collData;
    grCollision* m_collision;
    u8* m_matrixData; // HYPOTHESIS: Matrix[], allocated as raw bytes (no array cookie)
    bool m_56_0 : 1;
#ifdef SO_GROUND_MODULE_IMPL_CTOR
    bool m_56_1 : 1; // HYPOTHESIS: named so the constructor clears the four leading flags in one store
    bool m_56_2 : 1;
#else
    bool : 1;
    bool : 1;
#endif
    bool m_collisionOn : 1;
    bool : 4;
    char _57[3];
    void* m_cliffHangData;
    float m_cliffBackRangeXMul;
    soGroundTracer* m_groundTracer;
    soGroundConditionChecker* m_groundConditionChecker;
    float m_Z;
    bool m_pause : 1;
    bool m_applied : 1;
    bool m_fixedPos : 1;
    bool m_detachChangeStatus : 1;
    bool m_ignoreFriction : 1;
    bool : 3;
    char _81[3];
    soModuleAccesser* m_moduleAccesser;

    virtual ~soGroundModuleImpl();
    virtual void setup(void*, int taskId, u8);
    virtual void clean();
#ifdef IT_ITEM_OBSERVER_CTORS
    // BYTES: BaseItem::reset passes a compare result for the last two flags without narrowing it, so they were declared bool.
    virtual void constructGrCollision(int, int, Heaps::HeapType, bool, bool, bool);
#elif defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void constructGrCollision(int, u16, Heaps::HeapType, u8, u8, u8);
#else
    virtual void constructGrCollision(int, int, Heaps::HeapType, u8, u8, u8);
#endif
    virtual void activate(int taskId, Vec2f*);
    virtual void deactivate();
    virtual void relocate(Vec2f*, u32 index);
    virtual void begin();
    virtual void update(u32);
    virtual void processFixPosition();
    virtual float getRotateYForGrCollisionMatrix();
    virtual void updateCheckGrCollision();
    virtual void updateGrCollisionMatrix();
    virtual void pause(bool);
    virtual void apply();
    virtual bool isReferenceModelNode();
    virtual void setCorrect(soGroundShapeImpl::CorrectKind correct, u32 index);
    virtual soGroundShapeImpl::CorrectKind getCorrect(u32 index) const;
    virtual void setCalcLineMove(bool calcLineMove, u32 index);
    virtual void setTargetLineCategory(grCollisionLine::CategoryMask targetLineCategory, u32 index);
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void setExclusiveLineAttr(u16 exclusiveLineAttr, u32 index);
#else
    virtual void setExclusiveLineAttr(short exclusiveLineAttr, u32 index);
#endif
    virtual void setPassableCheck(bool passableCheck, u32 index);
    virtual bool isPassableCheck(u32 index);
    virtual void setCloudThrough(bool cloudThrough, u32 index);
    virtual bool isCloudThrough(u32 index) const;
    virtual bool isCloudThroughOut(Vec2f* out, u32 index) const;
    virtual void setCorrectIgnoreSlope(bool correctIgnoreSlope, u32 index);
    virtual void setCliffCheck(soGroundShapeImpl::CliffCheckKind cliffCheck, u32 index);
    virtual void setCliffHangData(void*);
    virtual void selectCliffHangData(u32 i, u32 index);
    virtual void setCliffBackRangeXMul(float cliffBackRangeXMul);
    virtual bool isStCliff(u32 index);
    virtual Vec3f getCorrectPos(u32 index) const;
    virtual void setCliffTeam(u8 cliffTeam, u32 index);
    virtual void entryCliff(u32 index);
    virtual void leaveCliff(u32 index);
    virtual Vec3f getCliffPos(u32 index) const;
    virtual float getCliffDir(u32 index) const;
    virtual void setStGroundForce(u32 index);
    virtual void setTestCollStop(bool testCollStop, u32 index);
    virtual void setTestCollStopStatus(bool testCollStop, u32 index);
    virtual void setTestPreMap(bool testPreMap, u32 index);
    virtual void setTestPreMapStatus(bool testPreMap, u32 index);
    virtual void setTestDynamicCollisionStatus(bool testDynamicCollision, u32 index);
    virtual void setTestDynamicCollision(bool testDynamicCollision, u32 index);
    virtual void setEventToGround(bool eventToGround, u32 index);
    virtual void setEventToGroundStatus(bool eventToGround, u32 index);
    virtual grCollStatus* getCollStatus(u32 index) const;
    virtual bool isOttotto(float, u32 index);
    virtual bool isNearCliff(float, float, u32 index);
    virtual bool isMissStepR(u32 index) const;
    virtual bool isMissStepL(u32 index) const;
    virtual bool isTouch(int touchMask, u32 index);
    virtual u32 getTouchCount(u32 index) const;
    virtual Vec2f getTouchNormal(int touchMask, u32 index);
    virtual Vec2f getTouchSpeed(grCollStatus::TouchMask, u32 index);
    virtual Vec2f getAttachMovementSpeed(u32 index);
    virtual Vec2f getAttachNormal(u32 index);
    virtual int getTouchFlag(u32 index) const;
    virtual grCollisionLine::MaterialType getTouchMaterialType(grCollStatus::TouchMask, u32 index);
    virtual Vec2f getTouchPos(int touchMask, u32 index);
    virtual bool getTouchAttackData(soCollisionAttackData* outAttackData, int* out2, int* out3, u32 index);
    virtual float getTouchLength(grCollStatus::TouchMask, u32 index);
    virtual float getTouchLineRate(grCollStatus::TouchMask, u32 index);
    virtual bool getTouchNextNormal(bool getNext, Vec2f* outNormal, grCollStatus::TouchMask, u32 index);
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void ignoreTouchLine(int touchMask, u32 index);
#else
    virtual void ignoreTouchLine(grCollStatus::TouchMask, u32 index);
#endif
    virtual bool isDiveDown(u32 index);
    virtual bool isCrush(float, u32 index);
    virtual bool isOnDynamicCollision(u32 index) const;
    virtual u32 getDownLineId(u32 index) const;
    virtual u32 getRightLineId(u32 index) const;
    virtual u32 getLeftLineId(u32 index) const;
    virtual u32 getUpLineId(u32 index) const;
    virtual u32 getDownLeftLineId(u32 index) const;
    virtual u32 getDownRightLineId(u32 index) const;
    virtual u32 getUpLeftLineId(u32 index) const;
    virtual u32 getUpRightLineId(u32 index) const;
    virtual u32 getCliffId(u32 index) const;
    virtual bool isSameJoint(int*, int*);
    virtual Vec2f getUpPos(u32 index) const;
    virtual Vec2f getDownPos(u32 index) const;
    virtual Vec2f getLeftPos(u32 index) const;
    virtual Vec2f getRightPos(u32 index) const;
    virtual Vec2f getCenterPos(u32 index) const;
    virtual float getWidth(u32 index) const;
    virtual Vec2f getDownMovementSpeed(u32 index);
    virtual bool getDownCorrectPos(Vec3f*, Vec3f*, u32 index) const;
    virtual float getDownFriction(u32 index);
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool isCliffOver(int, u32 index);
#else
    virtual bool isCliffOver(u8, u32 index);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: float copy into the by-value Vec2f, both loads and the member load ahead of the stores.
    virtual bool isCliffOverPos(const Vec3f* pos, u8, u32 index) const;
#else
    virtual bool isCliffOverPos(Vec2f* pos, u8, u32 index);
#endif
    virtual void initRhombus(u32 index);
    virtual void modifyRhombus(float newRhombusUp, float newRhombusDown, float newRhombusWidth, u32 index);
    virtual void modifyRhombusUp(float newRhombusUp, u32 index);
    virtual void modifyRhombusDown(float newRhombusDown, u32 index);
    virtual void modifyRhombusWidth(float newRhombusWidth, u32 index);
    virtual void modifyRhombusFollowNode(float newRhombusUp, float newRhombusDown, float newRhombusWidth, int newRhombusFollowNode, u32 index);
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, u32 index);
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, int* outRhombusFollowNode, u32 index);
    virtual void getRhombus(clRhombus2D* outPrevCollShape, clRhombus2D* outCurrentCollShape, u32 index);
    virtual void calcRhombusModify(float* out1, float* out2, float* out3, float* out4, u32 index);
    virtual void setOffsetX(float offsetX, u32 index);
    virtual void setOffsetY(float offsetY, u32 index);
    virtual void setShapeFlag(soGroundShapeImpl::ShapeFlagId flag, bool setFlag, u32 index);
    virtual bool checkShapeFlag(soGroundShapeImpl::ShapeFlagId flag, u32 index) const;
    virtual void setShapeSafePos(Vec2f* safePos, u32 index);
    virtual void setShapeKind(soGroundShapeImpl::ShapeKind shapeKind, u32 index);
    virtual bool isPassableGround(u32 index) const;
    virtual void setZ(float Z);
    virtual float getZ();
    virtual bool attachGround(u32 index);
    virtual bool isAttachable(int touchMask, u32 index) const;
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void attach(int touchMask, u32 index);
#else
    virtual void attach(u8, u32 index);
#endif
    virtual bool isAttach(u32 index) const;
    virtual void detach(u32 index);
    virtual void setAttackPoint(bool, bool, bool, bool, bool, u32 index);
    virtual void getAttackPointBreak(bool*, bool*, bool*, bool*, u32 index) const;
    virtual void test(u32 index);
    virtual bool rayCheckTarget(StageObject* stageobject, bool);
    virtual bool rayCheck(Vec3f*, Vec3f*, bool);
    virtual bool rayCheck(Vec3f*, Vec3f*, Vec3f* out1, Vec3f* out2, bool);
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, bool);
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, bool);
#else
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, u8);
#endif
    virtual grCollision* getGrCollision();
    virtual bool isEnableGrCollision();
    virtual void setGrCollisionMode(bool);
    virtual u16 getGrCollisionVertexNum();
    virtual void initGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPo);
    virtual void setGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPos);
    virtual void setGrCollisionFlagAll(u16, int);
    virtual void setGrCollisionFlagDefaultAll();
    virtual void renderDebug();
    virtual bool isTraced();
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canTraceStart(bool, u32, u32 index, float);
#else
    virtual bool canTraceStart(u8, u32, u32 index, float);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual bool startTrace(float, float, bool, float, u32, u32 index, bool);
#else
    virtual bool startTrace(u8, u32, u32 index, u8, float, float, float);
#endif
    virtual Vec2f getTraceTargetVec(u32 index, float);
    virtual Vec2f getTraceTargetPosturePos(u32 index, float);
    virtual bool isTraceArrived(u32 index, float);
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canIntercept(bool, u32, u32 index, float);
#else
    virtual bool canIntercept(u8, u32, u32 index, float);
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual bool renewTrace(bool, u32, u32 index, float, float);
#else
    virtual bool renewTrace(u8, u32, u32 index, float, float);
#endif
    virtual void endTrace(u32 index);
    virtual Vec2f getTraceGroundMovementSpeed();
    virtual float getTraceDistanceFromLine(u32 index);
    virtual Vec2f getTraceVecFromLine(u32 index);
    virtual bool isSameNormalTraceLineCurrentAndNext(u32);
    virtual bool isOpenTraceLineCurrentAndNext(u32);
    virtual bool isTouchTraceLine(u32 index);
    virtual void updateTrace(bool, u32 index);
    virtual void testGround(u32 index);
    virtual soGroundConditionChecker* getConditionChecker();
    virtual void setIgnoreFriction(bool);
    virtual void setDetachChangeStatus(bool);

    virtual void receive(int, bool);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
};
static_assert(sizeof(soGroundModuleImpl) == 88, "Class is wrong size!");
