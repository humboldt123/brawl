#pragma once

#include <so/model/so_model_module_simple.h>

extern u8 g_noLoupeNo; // so_model_module_impl.cpp

class soModelModuleNull : public soModelModule {
public:
    soModelModuleNull() : soModelModule(true) { }
#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
#else
#endif
    virtual void constructInstance(gfSceneRoot::LayerType, u32 flags, bool, u32 kind, void* resFile, const char*, const char*, u32 mdlResId, void*, u8 loupeNo, int priorityDrawXlu) { }
    virtual void destructInstance() { }
    virtual void deactivate() { }
    virtual void activate() { }
    virtual void begin(bool) { }
    virtual nw4r::g3d::ScnMdl* getScnMdl() const { return nullptr; }
    virtual nw4r::g3d::ScnMdl* getScnMdl(bool) const { return nullptr; }
#if defined(SO_MODEL_LOUPE_NO_UNSIGNED) || defined(SO_NULL_UNIT)
    virtual u8 getLoupeNo() { return g_noLoupeNo; }
#else
    virtual s8 getLoupeNo() { return g_noLoupeNo; }
#endif
    virtual void setLoupeNo(s8) { }
    virtual void setScnMdl(nw4r::g3d::ScnMdl*, void*, gfSceneRoot::LayerType) { }
    virtual void setScnMdlExtern(nw4r::g3d::ScnMdl *) { }
    virtual nw4r::g3d::ScnMdl* detachScnMdl(void*) { return nullptr; }
    virtual void resetLayerType(gfSceneRoot::LayerType lt) { }
    virtual void setUpMtxFinal() { }
    virtual void setUpMtx(u32 nodeId) { }
    virtual void setUpMtx(u32* nodeIds, s32 numNodeIds) { }
    virtual void setUpSkinningMtx() { }
    virtual void clearSetUpMtx() { }
    virtual void setLockMtx(bool) { }
    virtual void clearNodeSetUp() { }
    virtual void clearNodeSRT(u32 p1) { }
    virtual void setNodeSRT(u32 , Vec3f* scale, Vec3f* rot, Vec3f* xlate) { }
    virtual Vec3f getNodeScale(u32 nodeIndex) { return Vec3f(1.0f, 1.0f, 1.0f); }
    virtual void setNodeScale(u32 , Vec3f* ) { }
    virtual Vec3f getNodeRotate(u32 nodeIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setNodeRotateX(u32 , float x) { }
    virtual void setNodeRotateY(u32 , float y) { }
    virtual void setNodeRotateZ(u32 , float z) { }
    virtual void setNodeRotate(u32 , Vec3f* rot) { }
    virtual Vec3f getNodeTranslate(u32 p1) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setNodeTranslate(u32 , Vec3f* xlate) { }
    virtual int getNodeId(const char *nodeName) { return -1; }
    virtual int getCorrectNodeId(u32) { return -1; }
    virtual int getRealNodeId(u32) const { return -1; }
    virtual const char* getNodeName(u32 p1) { return nullptr; }
    virtual Vec3f getNodeGlobalPosition(u32 correctNodeId, bool ) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getNodeGlobalPosition(u32 correctNodeId, const Vec3f* p2, bool, bool ) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getNodeLocalPosition(u32 correctNodeId, bool ) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void getNodeLocalMtxFromNode(u32 node1, u32 node2, Matrix* outMtx, bool ) { }
    virtual void getNodeGlobalMtx(u32 idx, Matrix* outMtx, bool) const { outMtx->setIdentity(); }
    virtual void setNodeGlobalMtx(u32 index, Matrix* , bool ) { }
    virtual Vec3f getNodeGlobalRotation(u32 nodeIndex, bool ) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual bool isNode(u32 id) { return false; }
    virtual u32 getNodeNum() const { return (u32)0; }
    virtual u32 getNodeNum(bool) const { return (u32)0; }
    virtual void setTransNNodeId(int) { }
    virtual const char * getTransNNodeName() { return nullptr; }
    virtual int getTransNNodeId() { return -1; }
    virtual Vec3f getResFileNodeTranslate(u32 nodeIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getResFileNodeRotation(u32 nodeIndex) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getNodeGlobalOffsetFromTop(u32 p1) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getTopNodeGlobalPosFromNode(u32 p1, Vec3f* p2) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void renderNodeAxis(u32 nodeIndex, float ) { }
    virtual float getScale() { return 1.0f; }
    virtual void setScale(float) { }
    virtual void setScaleZ(float) { }
    virtual gfSceneRoot::LayerType getLayerType() { return static_cast<gfSceneRoot::LayerType>(2); }
    virtual bool setAnmObj(nw4r::g3d::AnmObj* obj) { return false; }
    virtual bool removeAnmObj(nw4r::g3d::ScnMdlSimple::AnmObjType type) { return false; }
    virtual bool setOption(u32 option, u32 value) { return false; }
    virtual bool getResMdl(nw4r::g3d::ResMdl* resMdl) { return false; }
    virtual void setVisibility(bool visibility) { }
    virtual void setVisibility(bool visibility, bool) { }
    virtual void setNodeVisibility(u32 nodeId, bool visibility) { }
    virtual void setNodeVisibility(u32 nodeId, bool visibility, bool) { }
    virtual void setNodeVisibility(s32 numIds, const u32* nodeIds, bool visibility) { }
    virtual void setNodeVisibility(s32 numIds, const u32* nodeIds, bool visibility, bool) { }
    virtual void changeMaterialTex(soResourceModule*, const char*resMat, const char*resPlt, nw4r::g3d::ResFileData*) { }
    virtual void initVirtualNode(int, u32, u32, void*, Matrix*) { }
    virtual void setVirtualNodeUpdate(u32 virtualNodeIndex, bool) { }
    virtual bool isAddEnvMapMat() { return false; }
    virtual bool isEnvMap() { return false; }
    virtual void switchEnvMap(bool) { }
    virtual bool isRefFB() { return false; }
    virtual void preShadowCalcView() { }
    virtual Matrix * getWorldMtxArray() { return nullptr; }
    virtual void setNodeConvertData(u32** convertData) { }
    virtual void setShadowNode(int) { }
    virtual void setDisposeInstanceImm(bool) { }
    virtual ~soModelModuleNull() { }
};
