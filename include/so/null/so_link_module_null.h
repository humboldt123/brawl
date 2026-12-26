#pragma once

#include <so/null/so_article_null.h>
#include <so/link/so_link_module_impl.h>

inline soLinkModule::~soLinkModule() { }

static u8 g_noLoupeNo = 0xFF; // this unit has its own copy, so_model_module_impl.cpp another
extern soControllerNull g_soControllerNull;

class soLinkModuleNull : public soLinkModule {
public:
    soLinkModuleNull() : soLinkModule(true) { }
#ifdef SO_LINK_LOUPE_NO_INT
    // MATCH-ONLY: the null module returns a u8 loaded with lbz; Weapon::attachInstance keeps the result unextended (int).
#else
#endif
    virtual ~soLinkModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual bool link(u32 index, int taskId) { return false; }
    virtual void unlinkAll() { }
    virtual void unlinkNode(u32 index) { }
    virtual void unlinkNodeAll() { }
    virtual void unlink(u32 index) { }
    virtual bool isLink(int index) { return false; }
    virtual bool isLinked(int index) { return false; }
    virtual bool chkLinkStop() { return false; }
    virtual void toLinkStop() { }
    virtual void leaveLinkStop() { }
    virtual bool isValidLinkStop() { return false; }
    virtual bool chkLinkShake(Vec2f*) { return false; }
    virtual soColorBlend* getLinkColorBlend() { return NULL; }
    virtual s8 getLinkLightSet() { return 0; }
    virtual bool chkLinkVisibility() { return true; }
    virtual soController* getLinkController() { return &g_soControllerNull; }
    virtual float getLinkScale() { return 1.0f; }
    virtual float getParentScale(u32 index) const { return 1.0f; }
    virtual bool isParentEnableSubColor(u32 index) const { return false; }
    virtual GXColor getParentSubColor(u32 index) const {
        GXColor c = { 0, 0, 0, 0 };
        return c;
    }
    virtual void adjustLinkGroundCollision(int, float*) { }
    virtual void setConstraint2ndWind(u8) { }
    virtual Vec3f getParentModelNodeGlobalPosition(u32 index, u32 correctNodeId, bool) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getParentModelNodeGlobalPosition(u32 index, const char* nodeName, bool) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual float getParentMotionFrame(u32 index) { return 0.0f; }
    virtual SituationKind getParentSituationKind(u32 index) { return Situation_Ground; }
    virtual float getParentLr(u32 index) { return 1.0f; }
    virtual Vec2f getParentSumSpeed(u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual int getParentTaskId(u32 index) { return -1; }
    virtual Vec3f getParentRot(u32 index) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual float getParentDamage(u32 index) { return 0.0f; }
    virtual float getParentDamageReaction(u32 index) { return 0.0f; }
    virtual float getParentDamagePowerMax(u32 index) { return 0.0f; }
    virtual void setNodeScalePowerMul(float) { }
    virtual bool isParentDamageReaction(u32 index) { return false; }
    virtual bool isParentDamageCatchCut(u32 index) { return false; }
#ifdef SO_NULL_UNIT
    virtual u8 getParentModelLoupeNo(u32 index) const { return g_noLoupeNo; }
#else
    virtual s8 getParentModelLoupeNo(u32 index) const { return g_noLoupeNo; }
#endif
    virtual int getParentTotalHitStatus(u32 index) { return 0; }
    virtual nw4r::g3d::ResFile getParentAnmFile(u32 index, u16 fileIndex) { return nw4r::g3d::ResFile((void*)NULL); }
    virtual bool isValidParentShape(u32 index) { return false; }
    virtual Vec2f getParentShapeCenterPos(u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual bool getParentShapeCenterPosTaskId(int taskId, Vec2f* outCenterPos) { return false; }
    virtual float getOwnerAttackPowerMulArticle(u32 index) const { return 1.0f; }
    virtual bool isParentEnableEnvMap(u32 index) const { return false; }
    virtual bool isParentRefFB(u32 index) const { return false; }
    virtual int getParentTexResourceId(u32 index) const { return 0xFFFF; }
    virtual bool isParentEffectSyncScale(u32 index) const { return false; }
    virtual void sendEnvMapNodes(bool) { }
    virtual bool isParentGlow(u32 index) const { return false; }
    virtual int getParentGlowAttack(u32 index, soCollisionAttackData*) const { return 0; }
    virtual int getParentWeaponGlowAttack(u32 index) const { return 0; }
    virtual int getParentWeaponGlowDefense(u32 index) const { return 0; }
    virtual int getParentGlowAttackAdd(soCollisionAttackData*) { return 0; }
    virtual float getParentWeaponGlowEff(u32 index) const { return 0.0f; }
    virtual float getParentWeaponGlowDamageMin(u32 index) const { return 0.0f; }
    virtual float getParentWeaponGlowDamageMax(u32 index) const { return 0.0f; }
    virtual u8 getParentAttachItemVisibility(u32 index) const { return 0; }
    virtual bool correctParent2ndBoth(u32 index, Vec3f*, float) const { return false; }
    virtual void setParentHitStopFrame(u32, u32, bool) { }
    virtual void setParentAttackerInfo(u32 index, StageObject*) { }
    virtual StageObject* getParent(u32 index) const { return NULL; }
    virtual StageObject* searchParent(int taskId) { return NULL; }
    virtual StageObject* searchParentAttr(soLinkConnection::Attribute) { return NULL; }
    virtual StageObject* searchNode(int taskId) { return NULL; }
    virtual void sendEventParents(s32 p1, soLinkEventArgs& p2) { }
    virtual void sendEventNodes(s32, const soLinkEventArgs& args, u32 attributeMask) { }
    virtual void sendEventNodes(s32, int taskId, soLinkEventArgs&) { }
    virtual StageObject* getNode(u8) { return NULL; }
    virtual int getNodeTaskId(u8) { return -1; }
    virtual bool isNodeDamageReaction(u8) { return false; }
    virtual bool isNodeDamageCaptureCut(u8) { return false; }
    virtual void setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, int modelConstraintTargetNode, u16 modelConstraintFlag, bool modelConstraintAttribute) { }
    virtual void setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, const char* modelConstraintTargetNode, u16 modelConstraintFlag, bool modelConstraintAttribute) { }
    virtual void setModelConstraintAttribute(u32 index, bool) { }
    virtual u16 getModelConstraintFlag() { return 0; }
    virtual void setModelConstraintFlag(u16) { }
    virtual void offModelConstraintFlag(u16) { }
    virtual int getModelConstraintNode() { return -1; }
    virtual void setModelConstraintNode(int) { }
    virtual void setModelConstraintTargetNode(int) { }
    virtual u32 getModelConstraintNo() { return -1; }
    virtual void adjustModelConstraintPosture(Vec3f* rot, Vec3f* pos) { }
    virtual void adjustModelConstraintPosture(u16, Vec3f* rot, const Vec3f* pos) { }
    virtual void removeModelConstraint(bool) { }
    virtual bool isModelConstraint() { return false; }
    virtual bool isModelConstraintMutual() { return false; }
    virtual void getModelConstraintTargetNodeWorldMtx(Matrix*, bool) { }
    virtual Vec3f getModelConstraintTargetNodePosition() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getModelConstraintNodeGlobalPosition(u32 nodeIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getModelConstraintNodeGlobalPositionRecursive(u32 nodeIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getModelConstraintTargetNodeRotation() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual bool getNodeRotation(u32, u32, Vec3f* rot) const {
        rot->m_x = rot->m_y = rot->m_z = 0.0f;
        return false;
    }
    virtual float getConstraintModelScale() { return 1.0f; }
    virtual bool setUpModelConstraintTargetMtx() { return false; }
    virtual void calcModelConstraintNodeMtx(Matrix*, bool) { }
    virtual void setAttribute(u32 index, soLinkConnection::Attribute, bool) { }
    virtual bool chkAttribute(int index, soLinkConnection::Attribute) { return false; }
    virtual bool chkLinkedAttribute(soLinkConnection::Attribute) { return false; }
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex) { return nw4r::g3d::ResFile((void*)NULL); }
    virtual void setAnmFileTransactorLinkNo(int) { }
    virtual soSlopeStatusParam::Status getLinkSlopeStatus(int index) { return soSlopeStatusParam::Status(soSlopeStatusParam::STATUS_MASK_NONE); }
    virtual bool getLinkSlopeRotation(int, Vec3f* rot) {
        rot->m_x = rot->m_y = rot->m_z = 0.0f;
        return false;
    }
    virtual soArticle* generateArticleLinkParents(u32 connectionIndex, int id, soModuleAccesser*) { return &g_soArticleNull; }
    virtual void getCmdAddressPackParents(u32 linkConnectionIndex, soArray<soAnimCmdAddressPack>*, int motionKind, short*) { }
    virtual bool isLinkParentSlow(int index) { return false; }
    virtual bool getLinkParentSlowInfo(float* rate, bool* isSkip, int index) {
        *rate = 1.0f;
        *isSkip = false;
        return false;
    }
    virtual void getLinkParentCameraInfo(u32 index, u8* playerNo, u8* pri, u8* advPri) const { }
    virtual bool isNodeGroundCrush(float) { return false; }
};
