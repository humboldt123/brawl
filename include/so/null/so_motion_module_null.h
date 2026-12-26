#pragma once

#include <so/motion/so_motion_module_impl.h>

inline soMotionModule::~soMotionModule() { }

class soMotionModuleNull : public soMotionModule {
public:
    soMotionModuleNull() { }
    virtual ~soMotionModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void setData(void*) { }
    virtual void updateFrame(float) { }
    virtual void updateNode() { }
    virtual float getRate() { return 0.0f; }
    virtual void setRate(float rate) { }
    virtual void setLoopFlag(bool loopFlag) { }
    virtual bool isLoopFlag() { return false; }
    virtual void setFrame(float frame) { }
    virtual void setFrameSyncAnimCmd(float frame) { }
    virtual float getFrame() { return 0.0f; }
    virtual bool isAnimResFile(int kind) { return false; }
    virtual float getEndFrame(int kind) { return 0.0f; }
    virtual float getEndFrame() { return 0.0f; }
    virtual bool isEnd() { return false; }
    virtual bool isLooped() { return false; }
    virtual bool isAnimCmd(int) { return false; }
    virtual char* getName(int kind, bool) { return NULL; }
    virtual char* getName() { return NULL; }
    virtual int getKind() { return -1; }
    virtual float getWeight() { return 0.0f; }
    virtual float getPrevWeight() { return 0.0f; }
    virtual void setWeight(float weight) { }
    virtual void setWeightRate(float weightRate) { }
    virtual bool isBlend() { return false; }
    virtual void disableNode(int) { }
    virtual Vec3f calcNode(int, int) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void calcNode(int, void*, void*) { }
    virtual bool changeMotionRequest(soMotionChangeParam* changeParam) { return false; }
    virtual void processFixPosition() { }
    virtual void processFixCamera() { }
    virtual void add2ndAnimChr(int kind, bool, float frame, float rate) { }
    virtual void remove2ndAnimChr() { }
    virtual void set2ndRate(float rate) { }
    virtual float get2ndFrame() { return 0.0f; }
    virtual int get2ndKind() { return -1; }
    virtual bool is2ndEnd() { return false; }
    virtual void addPartialAnimChr(int partKind, int kind, int nodeSet, bool loop, float frame, float rate, bool sync) { }
    virtual void removePartialAnimChr(int) { }
    virtual void compRemovePartialAnimChr(int) { }
    virtual void detachPartialAnimChr(u32, bool) { }
    virtual void attachPartialAnimChr(u32) { }
    virtual int getPartialSize() { return 0; }
    virtual int getPartialKind(int) { return -1; }
    virtual void setPartialRate(float rate, int) { }
    virtual float getPartialRate(int) { return 0.0f; }
    virtual void setPartialFrame(float frame, int) { }
    virtual void setPartialFrameSyncAnimCmd(float frame, int) { }
    virtual float getPartialFrame(int) { return 0.0f; }
    virtual float getPartialEndFrame(int) { return 0.0f; }
    virtual bool isEndPartial(int) { return false; }
    virtual bool isLoopedPartial(int) { return false; }
    virtual int getOtherAnimSize() { return 0; }
    virtual int getOtherAnimKind(int) { return -1; }
    virtual void addOtherAnim(int, u32, bool, float, float) { }
    virtual void addOtherAnim(float, float, int, int, int, bool) { }
    virtual void removeOtherAnim(int) { }
    virtual void setOtherAnimRate(int, float rate) { }
    virtual float getOtherAnimRate(int) { return 0.0f; }
    virtual void setOtherAnimFrame(float frame, int) { }
    virtual float getOtherAnimFrame(int) { return 0.0f; }
    virtual float getOtherAnimEndFrame(int) { return 0.0f; }
    virtual bool isEndOtherAnim(int) { return false; }
    virtual bool isLoopedOtherAnim(int) { return false; }
    virtual Vec3f getTransNTranslateEndFrame(int kind) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getTransNTranslate() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void updateTransMoveSpeed() { }
    virtual bool isTransMove() { return false; }
    virtual Vec3f getTransMoveSpeed() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f get2ndTransNTranslate() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void update2ndTransMoveSpeed() { }
    virtual bool is2ndTransMove() { return false; }
    virtual Vec3f get2ndTransMoveSpeed() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getBlendTransMoveSpeed() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual int getNum() { return 0; }
    virtual void setShareAdjustNode(float, void*) { }
    virtual void setPartialCancelNodeData(void*) { }
    virtual void enablePartialCancelNode(bool) { }
    virtual Vec3f getNodeRotate(int nodeId) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getNodeTranslate(int nodeId, bool) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getNodeTranslate(float, int kind, int nodeId, bool) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void begin() { }
    virtual void rewind() { }
    virtual void turnBack() { }
    virtual bool checkTransition(int) { return false; }
    virtual void addDefaultTransitionTerm(void*, int numTerms) { }
    virtual void addTransitionTerm(void*, int numTerms, int) { }
    virtual void setShareCancelNode(int, int) { }
    virtual void setOnlyChr(bool) { }
    virtual void* getLastMotionTransitionInfo() {
        soTransitionInfo info;
        info.m_groupId = -1;
        info.m_unitId = -1;
        info._unk08 = 0;
        return &info;
    }
    virtual void cacheAnimChrForce(int kind) { }
    virtual void* setAnimObjCacheModule(void*) { return NULL; }
    virtual void setCheckTexBind() { }
    virtual void* detachAnmObjChrBlend() { return NULL; }
    virtual void setAnmObjChrBlend(void*) { }
    virtual void setResourceId(int, int) { }
    virtual void clearResourceId() { }
    virtual void setKindOffset(int kindOffset) { }
    virtual void setShareAnimObjKind(int shareAnimObjKind) { }
    virtual void setShareAnimObjPartialInfo(int, int) { }
    virtual void setNoComp(bool) { }
    virtual void setTransMoveSpeedNoScale(bool) { }
    virtual bool isProcessFixPositionDone() { return false; }
    virtual bool isForceImmediatelyStatusInterpret() { return false; }
    virtual void changeMotion(soMotionChangeParam* changeParam) { }
};
