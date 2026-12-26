#pragma once

#include <nw4r/g3d/g3d_scnmdl.h>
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

class ScnMdlMod : public nw4r::g3d::ScnMdl {
public:
    // HYPOTHESIS: retain G3dObj's allocator-owned storage policy in this shadow hierarchy.
    static void operator delete(void*) {}
    virtual ~ScnMdlMod();
    void EnableAllNodeFlags(s8* flags);
#ifdef GF_SCN_MDL_MOD_CTOR
    ScnMdlMod(MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray, u32* pWorldMtxAttribArray,
              nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray, nw4r::math::MTX34* pViewTexMtxArray,
              int numView, int numViewMtx, nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk)
        : ScnMdl(pAllocator, mdl, pWorldMtxArray, pWorldMtxAttribArray, pViewPosMtxArray, pViewNrmMtxArray, pViewTexMtxArray,
                 numView, numViewMtx, pReplacement, pMatBufferDirtyFlag, unk) {}
    static ScnMdlMod* NewScnMdlMod(u8* pBuffer, MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray,
                                   u32* pWorldMtxAttribArray, nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray,
                                   nw4r::math::MTX34* pViewTexMtxArray, int numView, int numViewMtx,
                                   nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk);
    void CalcSkinning_LC();
    virtual void G3dProc(u32 task, u32 param, void* pInfo);
    void ScnMdlMod_G3DPROC_CALC_VIEW(u32 param, const nw4r::math::MTX34* pCamera);
#else
    // HYPOTHESIS: a ScnMdl::NewFunc, so its callers see the base class (soModelModuleImpl passes it to ScnMdl::Construct).
    static nw4r::g3d::ScnMdl* NewScnMdlMod(u8* pBuffer, MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pWorldMtxArray,
                                           u32* pWorldMtxAttribArray, nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray,
                                           nw4r::math::MTX34* pViewTexMtxArray, int numView, int numViewMtx,
                                           nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk);
    void CalcSkinning_LC();
#endif
    void EnableNodeFlag(s8* flags, u32 nodeId);
    void EnableNodeFlag(s8* flags, u32* nodeIds, int numNodeIds);
};

void CalcWorldPartialScale(nw4r::math::MTX34* matrices, const u8* byteCode,
                          nw4r::g3d::ResMdl model, const nw4r::math::VEC3* scales);
