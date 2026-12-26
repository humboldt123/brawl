#pragma once

#include <nw4r/g3d/g3d_scnmdl.h>
#ifndef GF_SCN_MDL_MOD_NW4R
#include <types.h>

namespace nw4r {
namespace g3d {
class ResMdl;
struct DrawResMdlReplacement;
}
namespace math {
struct MTX34;
struct MTX33;
struct VEC3;
}
}
#endif

#ifdef GF_SCN_MDL_MOD_NW4R
class ScnMdlMod;
extern "C" {
void fn_800471A4(ScnMdlMod* self, u32 param, const nw4r::math::MTX34* pParent, s8* flags, nw4r::math::VEC3* scales, int useCache,
                 int calcSkinning, u32 isFinal);
void fn_8004765C(ScnMdlMod* self, ScnMdlMod* src, u32* nodeIds, int numNodes);
void fn_800479A8(ScnMdlMod* self, s8* flags);
}


// The class on nw4r's own headers (include/ogws), for its own unit. The other users see the short version below.
class ScnMdlMod : public nw4r::g3d::ScnMdl {
public:
    ScnMdlMod(MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray, u32* pWorldMtxAttribArray,
              nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray, nw4r::math::MTX34* pViewTexMtxArray,
              int numView, int numViewMtx, nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk)
        : ScnMdl(pAllocator, mdl, pWorldMtxArray, pWorldMtxAttribArray, pViewPosMtxArray, pViewNrmMtxArray, pViewTexMtxArray,
                 numView, numViewMtx, pReplacement, pMatBufferDirtyFlag, unk) {}

    virtual void G3dProc(u32 task, u32 param, void* pInfo);
    virtual ~ScnMdlMod();

    static ScnMdlMod* NewScnMdlMod(u8* pBuffer, MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray,
                                   u32* pWorldMtxAttribArray, nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray,
                                   nw4r::math::MTX34* pViewTexMtxArray, int numView, int numViewMtx,
                                   nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk);

    void CalcSkinning_LC();
    void EnableNodeFlag(s8* flags, u32 nodeId);
    void EnableNodeFlag(s8* flags, u32* nodeIds, int numNodeIds);
    void EnableAllNodeFlags(s8* flags);

private:
    // Added to nw4r's ScnMdlSmplFlag.
    enum {
        FLAG_NO_EXTRA_CAMERA = 1 << 1,
        FLAG_NODES_SCALED = 1 << 2,
    };

    void ScnMdlMod_G3DPROC_CALC_VIEW(u32 param, const nw4r::math::MTX34* pCamera);

    friend void ::fn_800471A4(ScnMdlMod* self, u32 param, const nw4r::math::MTX34* pParent, s8* flags, nw4r::math::VEC3* scales,
                              int useCache, int calcSkinning, u32 isFinal);
    friend void ::fn_8004765C(ScnMdlMod* self, ScnMdlMod* src, u32* nodeIds, int numNodes);
    friend void ::fn_800479A8(ScnMdlMod* self, s8* flags);
};
#else
class ScnMdlMod : public nw4r::g3d::ScnMdl {
public:
    // HYPOTHESIS: retain G3dObj's allocator-owned storage policy in this shadow hierarchy.
    static void operator delete(void*) {}
    virtual ~ScnMdlMod();
    void EnableAllNodeFlags(s8* flags);
    // HYPOTHESIS: a ScnMdl::NewFunc, so its callers see the base class (soModelModuleImpl passes it to ScnMdl::Construct).
    static nw4r::g3d::ScnMdl* NewScnMdlMod(u8* pBuffer, MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray,
                                           u32* pWorldMtxAttribArray, nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray,
                                           nw4r::math::MTX34* pViewTexMtxArray, int numView, int numViewMtx,
                                           nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk);
    void CalcSkinning_LC();
    void EnableNodeFlag(s8* flags, u32 nodeId);
    void EnableNodeFlag(s8* flags, u32* nodeIds, int numNodeIds);
};
#endif

void CalcWorldPartialScale(nw4r::math::MTX34* matrices, const u8* byteCode,
                          nw4r::g3d::ResMdl model, const nw4r::math::VEC3* scales);
