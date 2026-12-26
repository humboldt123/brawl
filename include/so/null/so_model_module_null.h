#pragma once

#include <so/model/so_model_module_simple.h>

class soModelModuleNull : public soModelModule {
public:
    virtual void setUpMtx(u32 nodeId);
    virtual void setUpMtx(u32* nodeIds, s32 numNodeIds);
    virtual void setUpMtxFinal();
    virtual void setUpSkinningMtx();
    virtual void clearSetUpMtx();
    virtual void constructInstance(gfSceneRoot::LayerType, u32 flags, bool, u32 kind, void* resFile, const char*, const char*, u32 mdlResId, void*, u8 loupeNo, int priorityDrawXlu);
    virtual void destructInstance();
    virtual void activate();
    virtual void deactivate();
    virtual void begin(bool);
    virtual nw4r::g3d::ScnMdl* getScnMdl() const;
    virtual nw4r::g3d::ScnMdl* getScnMdl(bool) const;
    virtual void setScnMdl(nw4r::g3d::ScnMdl*, void*, gfSceneRoot::LayerType);
    virtual void setScnMdlExtern(nw4r::g3d::ScnMdl *);
    virtual nw4r::g3d::ScnMdl* detachScnMdl(void*);
    virtual void resetLayerType(gfSceneRoot::LayerType lt);
    virtual void setLockMtx(bool);
    virtual void clearNodeSetUp();
    virtual void clearNodeSRT(u32 p1);
    virtual void setNodeSRT(u32 , Vec3f* scale, Vec3f* rot, Vec3f* xlate);
    virtual Vec3f getNodeScale(u32 nodeIndex);
    virtual void setNodeScale(u32 , Vec3f* );
    virtual Vec3f getNodeRotate(u32 nodeIndex);
    virtual void setNodeRotateX(u32 , float x);
    virtual void setNodeRotateY(u32 , float y);
    virtual void setNodeRotateZ(u32 , float z);
    virtual void setNodeRotate(u32 , Vec3f* rot);
    virtual Vec3f getNodeTranslate(u32 p1);
    virtual void setNodeTranslate(u32 , Vec3f* xlate);
    virtual int getNodeId(const char *nodeName);
    virtual int getCorrectNodeId(u32);
    virtual int getRealNodeId(u32) const;
    virtual const char* getNodeName(u32 p1);
    virtual Vec3f getNodeGlobalPosition(u32 correctNodeId, bool );
    virtual Vec3f getNodeGlobalPosition(u32 correctNodeId, const Vec3f* p2, bool, bool );
    virtual Vec3f getNodeLocalPosition(u32 correctNodeId, bool );
    virtual void getNodeLocalMtxFromNode(u32 node1, u32 node2, Matrix* outMtx, bool );
    virtual void getNodeGlobalMtx(u32 idx, Matrix* outMtx, bool) const;
    virtual void setNodeGlobalMtx(u32 index, Matrix* , bool );
    virtual Vec3f getNodeGlobalRotation(u32 nodeIndex, bool );
    virtual bool isNode(u32 id);
    virtual u32 getNodeNum() const;
    virtual u32 getNodeNum(bool) const;
    virtual void setTransNNodeId(int);
    virtual const char *getTransNNodeName();
    virtual int getTransNNodeId();
    virtual Vec3f getResFileNodeTranslate(u32 nodeIndex);
    virtual Vec3f getResFileNodeRotation(u32 nodeIndex);
    virtual Vec3f getNodeGlobalOffsetFromTop(u32 p1);
    virtual Vec3f getTopNodeGlobalPosFromNode(u32 p1, Vec3f* p2);
    virtual void renderNodeAxis(u32 nodeIndex, float );
    virtual float getScale();
    virtual void setScale(float);
    virtual void setScaleZ(float);
    virtual gfSceneRoot::LayerType getLayerType();
    virtual bool setAnmObj(nw4r::g3d::AnmObj* obj);
    virtual bool removeAnmObj(nw4r::g3d::ScnMdlSimple::AnmObjType type);
    virtual bool setOption(u32 option, u32 value);
    virtual bool getResMdl(nw4r::g3d::ResMdl* resMdl);
#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
    virtual u8 getLoupeNo(); // opt-in: the original returns the loupe number unsigned
#else
    virtual s8 getLoupeNo();
#endif
    virtual void setLoupeNo(s8);
    virtual void setVisibility(bool visibility);
    virtual void setVisibility(bool visibility, bool);
    virtual void setNodeVisibility(u32 nodeId, bool visibility);
    virtual void setNodeVisibility(u32 nodeId, bool visibility, bool);
    virtual void setNodeVisibility(s32 numIds, const u32* nodeIds, bool visibility);
    virtual void setNodeVisibility(s32 numIds, const u32* nodeIds, bool visibility, bool);
    virtual void changeMaterialTex(soResourceModule*, const char*resMat, const char*resPlt, nw4r::g3d::ResFileData*);
    virtual void initVirtualNode(int, u32, u32, void*, Matrix*);
    virtual void setVirtualNodeUpdate(u32 virtualNodeIndex, bool);
    virtual bool isAddEnvMapMat();
    virtual bool isEnvMap();
    virtual void switchEnvMap(bool);
    virtual bool isRefFB();
    virtual void preShadowCalcView();
    virtual Matrix *getWorldMtxArray();
    virtual void setNodeConvertData(u32** convertData);
    virtual void setShadowNode(int);
    virtual void setDisposeInstanceImm(bool);
    virtual ~soModelModuleNull();
};
