#pragma once

#include <nw4r/math/math_constant.h>

#include <so/ground/so_ground_module_impl.h>

class soGroundConditionCheckerNull : public soGroundConditionChecker {
public:
    soGroundConditionCheckerNull() { }
    virtual ~soGroundConditionCheckerNull() { }
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser) { return false; }
};
extern soGroundConditionCheckerNull g_soGroundConditionCheckerNull;

inline soGroundModule::~soGroundModule() { }

class soGroundModuleNull : public soGroundModule {
public:
    soGroundModuleNull() : soGroundModule(true) { }
    virtual ~soGroundModuleNull() { }
    virtual void setup(void*, int taskId, u8) { }
    virtual void clean() { }
    virtual void activate(int taskId, Vec2f*) { }
    virtual void deactivate() { }
    virtual void relocate(Vec2f*, u32 index) { }
    virtual void begin() { }
    virtual void update(u32) { }
    virtual void processFixPosition() { }
    virtual void constructGrCollision(int, int, Heaps::HeapType, u8, u8, u8) { }
    virtual float getRotateYForGrCollisionMatrix() { return 0.0f; }
    virtual void updateCheckGrCollision() { }
    virtual void updateGrCollisionMatrix() { }
    virtual void pause(bool) { }
    virtual void apply() { }
    virtual bool isReferenceModelNode() { return false; }
    virtual void setCorrect(soGroundShapeImpl::CorrectKind correct, u32 index) { }
    virtual soGroundShapeImpl::CorrectKind getCorrect(u32 index) const { return soGroundShapeImpl::Correct_None; }
    virtual void setCalcLineMove(bool calcLineMove, u32 index) { }
    virtual void setTargetLineCategory(grCollisionLine::CategoryMask targetLineCategory, u32 index) { }
    virtual void setExclusiveLineAttr(short exclusiveLineAttr, u32 index) { }
    virtual void setPassableCheck(bool passableCheck, u32 index) { }
    virtual bool isPassableCheck(u32 index) { return true; }
    virtual void setCloudThrough(bool cloudThrough, u32 index) { }
    virtual bool isCloudThrough(u32 index) const { return false; }
    virtual bool isCloudThroughOut(Vec2f* out, u32 index) const { return false; }
    virtual void setCorrectIgnoreSlope(bool correctIgnoreSlope, u32 index) { }
    virtual void setCliffCheck(soGroundShapeImpl::CliffCheckKind, u32 index) { }
    virtual void setCliffHangData(void*) { }
    virtual void selectCliffHangData(u32 i, u32 index) { }
    virtual void setCliffBackRangeXMul(float cliffBackRangeXMul) { }
    virtual bool isStCliff(u32 index) { return false; }
    virtual Vec3f getCorrectPos(u32 index) const { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setCliffTeam(u8 cliffTeam, u32 index) { }
    virtual void entryCliff(u32 index) { }
    virtual void leaveCliff(u32 index) { }
    virtual Vec3f getCliffPos(u32 index) const { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual float getCliffDir(u32 index) const { return 0.0f; }
    virtual void setStGroundForce(u32 index) { }
    virtual void setTestCollStop(bool testCollStop, u32 index) { }
    virtual void setTestCollStopStatus(bool testCollStop, u32 index) { }
    virtual void setTestPreMap(bool testPreMap, u32 index) { }
    virtual void setTestPreMapStatus(bool testPreMap, u32 index) { }
    virtual void setTestDynamicCollisionStatus(bool testDynamicCollision, u32 index) { }
    virtual void setTestDynamicCollision(bool testDynamicCollision, u32 index) { }
    virtual void setEventToGround(bool eventToGround, u32 index) { }
    virtual void setEventToGroundStatus(bool eventToGround, u32 index) { }
    virtual grCollStatus* getCollStatus(u32 index) const { return NULL; }
    virtual bool isOttotto(float, u32 index) { return false; }
    virtual bool isNearCliff(float, float, u32 index) { return false; }
    virtual bool isMissStepR(u32 index) const { return false; }
    virtual bool isMissStepL(u32 index) const { return false; }
    virtual bool isTouch(int touchMask, u32 index) { return false; }
    virtual Vec2f getTouchNormal(int touchMask, u32 index) { return Vec2f(0.0f, 1.0f); }
    virtual Vec2f getTouchSpeed(grCollStatus::TouchMask, u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getAttachMovementSpeed(u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getAttachNormal(u32 index) { return Vec2f(0.0f, 1.0f); }
    virtual int getTouchFlag(u32 index) const { return 0; }
    virtual grCollisionLine::MaterialType getTouchMaterialType(grCollStatus::TouchMask, u32 index) { return grCollisionLine::Material_None; }
    virtual Vec2f getTouchPos(int touchMask, u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual bool getTouchAttackData(soCollisionAttackData* outAttackData, int* out2, int* out3, u32 index) { return false; }
    virtual u32 getTouchCount(u32 index) const { return 0; }
    virtual float getTouchLength(grCollStatus::TouchMask, u32 index) { return 0.0f; }
    virtual float getTouchLineRate(grCollStatus::TouchMask, u32 index) { return 0.0f; }
    virtual bool getTouchNextNormal(bool getNext, Vec2f* outNormal, grCollStatus::TouchMask, u32 index) { return false; }
    virtual void ignoreTouchLine(grCollStatus::TouchMask, u32 index) { }
    virtual bool isDiveDown(u32 index) { return true; }
    virtual bool isCrush(float, u32 index) { return false; }
    virtual bool isOnDynamicCollision(u32 index) const { return false; }
    virtual u32 getDownLineId(u32 index) const { return 0; }
    virtual u32 getRightLineId(u32 index) const { return 0; }
    virtual u32 getLeftLineId(u32 index) const { return 0; }
    virtual u32 getUpLineId(u32 index) const { return 0; }
    virtual u32 getDownLeftLineId(u32 index) const { return 0; }
    virtual u32 getDownRightLineId(u32 index) const { return 0; }
    virtual u32 getUpLeftLineId(u32 index) const { return 0; }
    virtual u32 getUpRightLineId(u32 index) const { return 0; }
    virtual u32 getCliffId(u32 index) const { return 0; }
    virtual bool isSameJoint(int*, int*) { return false; }
    virtual Vec2f getUpPos(u32 index) const { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getDownPos(u32 index) const { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getLeftPos(u32 index) const { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getRightPos(u32 index) const { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getCenterPos(u32 index) const { return Vec2f(0.0f, 0.0f); }
    virtual float getWidth(u32 index) const { return 0.0f; }
    virtual Vec2f getDownMovementSpeed(u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual bool getDownCorrectPos(Vec3f*, Vec3f*, u32 index) const { return false; }
    virtual float getDownFriction(u32 index) { return 1.0f; }
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, u8) { return -1.0f; }
    virtual bool isCliffOver(u8, u32 index) { return false; }
    virtual bool isCliffOverPos(Vec2f* pos, u8, u32 index) { return false; }
    virtual void initRhombus(u32 index) { }
    virtual void modifyRhombus(float newRhombusUp, float newRhombusDown, float newRhombusWidth, u32 index) { }
    virtual void modifyRhombusUp(float newRhombusUp, u32 index) { }
    virtual void modifyRhombusDown(float newRhombusDown, u32 index) { }
    virtual void modifyRhombusWidth(float newRhombusWidth, u32 index) { }
    virtual void modifyRhombusFollowNode(float newRhombusUp, float newRhombusDown, float newRhombusWidth, int newRhombusFollowNode, u32 index) { }
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, u32 index) { }
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, int* outRhombusFollowNode, u32 index) { }
    virtual void getRhombus(clRhombus2D* outPrevCollShape, clRhombus2D* outCurrentCollShape, u32 index) { }
    virtual void calcRhombusModify(float* out1, float* out2, float* out3, float* out4, u32 index) { }
    virtual void setOffsetX(float offsetX, u32 index) { }
    virtual void setOffsetY(float offsetY, u32 index) { }
    virtual void setShapeFlag(soGroundShapeImpl::ShapeFlagId flag, bool setFlag, u32 index) { }
    virtual bool checkShapeFlag(soGroundShapeImpl::ShapeFlagId flag, u32 index) const { return false; }
    virtual void setShapeSafePos(Vec2f* safePos, u32 index) { }
    virtual void setShapeKind(soGroundShapeImpl::ShapeKind shapeKind, u32 index) { }
    virtual bool isPassableGround(u32 index) const { return false; }
    virtual void setZ(float Z) { }
    virtual float getZ() { return 0.0f; }
    virtual bool attachGround(u32 index) { return false; }
    virtual bool isAttachable(int touchMask, u32 index) const { return false; }
    virtual void attach(u8, u32 index) { }
    virtual bool isAttach(u32 index) const { return false; }
    virtual void detach(u32 index) { }
    virtual void setAttackPoint(bool, bool, bool, bool, bool, u32 index) { }
    virtual void getAttackPointBreak(bool*, bool*, bool*, bool*, u32 index) const { }
    virtual void test(u32 index) { }
    virtual bool rayCheckTarget(StageObject* stageobject, bool) { return false; }
    virtual bool rayCheck(Vec3f*, Vec3f*, bool) { return false; }
    virtual bool rayCheck(Vec3f*, Vec3f*, Vec3f* out1, Vec3f* out2, bool) { return false; }
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, bool) { return false; }
    virtual grCollision* getGrCollision() { return NULL; }
    virtual bool isEnableGrCollision() { return false; }
    virtual void setGrCollisionMode(bool) { }
    virtual u16 getGrCollisionVertexNum() { return 0; }
    virtual void initGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPo) { }
    virtual void setGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPos) { }
    virtual void setGrCollisionFlagAll(u16, int) { }
    virtual void setGrCollisionFlagDefaultAll() { }
    virtual void renderDebug() { }
    virtual bool isTraced() { return false; }
    virtual bool canTraceStart(u8, u32, u32 index, float) { return false; }
    virtual bool startTrace(u8, u32, u32 index, u8, float, float, float) { return false; }
    virtual Vec2f getTraceTargetVec(u32 index, float) { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getTraceTargetPosturePos(u32 index, float) { return Vec2f(0.0f, 0.0f); }
    virtual bool isTraceArrived(u32 index, float) { return false; }
    virtual bool canTraceIntercept(u8, u32, u32 index, float) { return false; }
    virtual bool renewTrace(u8, u32, u32 index, float, float) { return false; }
    virtual void endTrace(u32 index) { }
    virtual Vec2f getTraceGroundMovementSpeed() { return Vec2f(0.0f, 0.0f); }
    virtual float getTraceDistanceFromLine(u32 index) { return NW4R_MATH_FLT_MAX; }
    virtual Vec2f getTraceVecFromLine(u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual bool isSameNormalTraceLineCurrentAndNext(u32) { return false; }
    virtual bool isOpenTraceLineCurrentAndNext(u32) { return true; }
    virtual bool isTouchTraceLine(u32 index) { return true; }
    virtual void updateTrace(bool, u32 index) { }
    virtual void testGround(u32 index) { }
    virtual soGroundConditionChecker* getConditionChecker() { return &g_soGroundConditionCheckerNull; }
    virtual void setIgnoreFriction(bool) { }
    virtual void setDetachChangeStatus(bool) { }
};
