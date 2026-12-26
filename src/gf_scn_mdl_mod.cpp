#define GF_SCN_MDL_MOD_CTOR
#define NW4R_G3D_CHR_ANM_RESULT_FIELDS
#define NW4R_G3D_CALC_WORLD_MAKERS
#include <gf/gf_scn_mdl_mod.h>
#include <nw4r/g3d/g3d_calcworld.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/math/math_types.h>
#include <nw4r/ut/ut_LockedCache.h>
#include <types.h>
#include <revolution/MEM/mem_allocator.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSThread.h>

namespace nw4r {
namespace g3d {
void CalcSkinning(math::MTX34* pModelMtxArray, u32* pModelMtxAttribArray,
                  ResMdl mdl, const u8* pByteCode);
void CalcView_LC_DMA_ModelMtx(math::MTX34* pViewPosMtxArray, math::MTX33* pViewNrmMtxArray,
                              const math::MTX34* pWorldMtxArray, const u32* pWorldMtxAttribArray,
                              u32 numMtx, const math::MTX34* pCamera, ResMdl mdl,
                              math::MTX34* pViewTexMtxArray);

// The animation of the nodes, as far as this unit calls it (nw4r's AnmObjChr).
class AnmObjChr {
public:
    virtual bool IsDerivedFrom(const u32* type) const;
    virtual void G3dProc(u32 task, u32 param, void* pInfo);
    virtual ~AnmObjChr();
    virtual const u32* GetTypeObj() const;
    virtual const char* GetTypeName() const;
    virtual void SetFrame(f32 frame);
    virtual f32 GetFrame() const;
    virtual void UpdateFrame();
    virtual void SetUpdateRate(f32 rate);
    virtual f32 GetUpdateRate() const;
    virtual bool Bind(const ResMdl mdl);
    virtual void Release();
    virtual const ChrAnmResult* GetResult(ChrAnmResult* pResult, u32 idx); // 0x38
};
class AnmObjVis;

void ApplyVisAnmResult(ResMdl mdl, AnmObjVis* pAnmVis);
void ApplyVisAnmResult(u8* pVisArray, ResMdl mdl, AnmObjVis* pAnmVis);

namespace detail {
namespace workmem {
u32* GetMtxIDTemporary();
}
namespace dcc {
u32 CalcWorldMtx_Basic(math::MTX34* pW, math::VEC3* pS, const math::MTX34* pW1, const math::VEC3* pS1, u32 attr,
                       const ChrAnmResult* pResult);
u32 CalcWorldMtx_Maya_SSC_Apply(math::MTX34* pW, math::VEC3* pS, const math::MTX34* pW1, const math::VEC3* pS1, u32 attr,
                                const ChrAnmResult* pResult);
u32 CalcWorldMtx_Xsi(math::MTX34* pW, math::VEC3* pS, const math::MTX34* pW1, const math::VEC3* pS1, u32 attr,
                     const ChrAnmResult* pResult);
}
}
}
}

extern "C" {
void fn_8015D8B8(void* pDst, void* pSrc, u32 size);
void fn_801A482C(nw4r::math::MTX34* pViewPos, nw4r::math::MTX33* pViewNrm,
                 const nw4r::math::MTX34* pWorld, const u32* pAttrib, u32 numMtx,
                 const nw4r::math::MTX34* pCamera, const nw4r::math::MTX34* pExtraCam,
                 nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pViewTex);
void fn_801A49E8(nw4r::math::MTX34* pViewPos, nw4r::math::MTX33* pViewNrm,
                 const nw4r::math::MTX34* pWorld, const u32* pAttrib, u32 numMtx,
                 const nw4r::math::MTX34* pCamera, const nw4r::math::MTX34* pExtraCam,
                 nw4r::g3d::ResMdl mdl, nw4r::math::MTX34* pViewTex);
void ScnMdlSmpl_G3DPROC_GATHER_SCNOBJ__Q34nw4r3g3d12ScnMdlSimpleFUlPQ34nw4r3g3d13IScnObjGather(
    nw4r::g3d::ScnMdlSimple* self, u32 param, void* pInfo);
void ScnMdl_G3DPROC_CALC_WORLD__Q34nw4r3g3d6ScnMdlFUlPCQ34nw4r4math5MTX34(
    nw4r::g3d::ScnMdl* self, u32 param, const nw4r::math::MTX34* pParent);
void ScnMdl_G3DPROC_CALC_MAT__Q34nw4r3g3d6ScnMdlFUlPv(
    nw4r::g3d::ScnMdl* self, u32 param, void* pInfo);
void ScnMdl_G3DPROC_DRAW_OPA__Q34nw4r3g3d6ScnMdlFUlPv(
    nw4r::g3d::ScnMdl* self, u32 param, void* pInfo);
void ScnMdl_G3DPROC_DRAW_XLU__Q34nw4r3g3d6ScnMdlFUlPv(
    nw4r::g3d::ScnMdl* self, u32 param, void* pInfo);
void ScnMdl_G3DPROC_CALC_VTX__Q34nw4r3g3d6ScnMdlFUlPv(
    nw4r::g3d::ScnMdl* self, u32 param, void* pInfo);
void DefG3dProcScnLeaf__Q34nw4r3g3d7ScnLeafFUlUlPv(
    nw4r::g3d::ScnMdlSimple* self, u32 task, u32 param, void* pInfo);
void CalcViewMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34(
    nw4r::g3d::ScnObj* self, const nw4r::math::MTX34* pCamera);
void CalcChrAnmResult__Q34nw4r3g3d7ResNodeCFPQ34nw4r3g3d12ChrAnmResult(const nw4r::g3d::ResNode* node, nw4r::g3d::ChrAnmResult* pResult);
void PatchChrAnmResult__Q34nw4r3g3d7ResNodeCFPQ34nw4r3g3d12ChrAnmResult(const nw4r::g3d::ResNode* node, nw4r::g3d::ChrAnmResult* pResult);
void CleanVisBuffer__Q34nw4r3g3d6ScnMdlFv(nw4r::g3d::ScnMdl* self);
int GetScaleProperty__Q34nw4r3g3d7ScnLeafCFv(const nw4r::g3d::ScnMdlSimple* self);
nw4r::math::MTX34* GetViewPosMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(nw4r::g3d::ScnMdlSimple* self);
nw4r::math::MTX33* GetViewNrmMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(nw4r::g3d::ScnMdlSimple* self);
nw4r::math::MTX34* GetViewTexMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(nw4r::g3d::ScnMdlSimple* self);
}

class ScnObjCallbackStub {
public:
    virtual ~ScnObjCallbackStub();
    virtual void ExecCallback_CALC_WORLD(int timing, nw4r::g3d::ScnObj* pObj, u32 param, void* pInfo);
    virtual void ExecCallback_CALC_MAT(int timing, nw4r::g3d::ScnObj* pObj, u32 param, void* pInfo);
    virtual void ExecCallback_CALC_VIEW(int timing, nw4r::g3d::ScnObj* pObj, u32 param, void* pInfo);
};

class AnmObjShpStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void UpdateFrame();
};

// HYPOTHESIS: ScnMdlSimple / ScnMdl layout from nw4r g3d headers.
struct ScnMdlModLayout {
    u8 _pad00[0x3C];
    nw4r::math::MTX34 mWorldMtx;
    u8 _pad6C[0x60];
    u32 mFlagScnObj;
    u32 _padD0;
    ScnObjCallbackStub* mpCallback;
    u8 mCallbackTiming;
    u8 mCallbackDeleteOption;
    u16 mCallbackExecOpMask;
    u8 _padDC[0x0C];
    nw4r::g3d::ResMdl mResMdl;
    nw4r::math::MTX34* mpWorldMtxArray;
    u32* mpWorldMtxAttribArray;
    nw4r::math::MTX34* mpViewPosMtxArray;
    nw4r::math::MTX33* mpViewNrmMtxArray;
    nw4r::math::MTX34* mpViewTexMtxArray;
    u8 mNumView;
    u8 mCurView;
    u16 mNumViewMtx;
    u32 mFlagScnMdlSimple;
    const u8* mpByteCodeCalc;
    const u8* mpByteCodeMix;
    const u8* mpByteCodeDrawOpa;
    const u8* mpByteCodeDrawXlu;
    u32 mDrawMode;
    nw4r::g3d::ICalcWorldCallback* mpCalcWorldCallback;
    u8 mCwcbTiming;
    u8 mCwcbDeleteOption;
    u16 mCwcbNodeID;
    nw4r::g3d::AnmObjChr* mpAnmObjChr;
    nw4r::g3d::AnmObjVis* mpAnmObjVis;
    void* mpAnmObjMatClr;
    void* mpAnmObjTexPat;
    void* mpAnmObjTexSrt;
    AnmObjShpStub* mpAnmObjShp;
    u32 mFlagVisBuffer; // 0x13C: 1 the buffer was written, 2 it is kept
    u8 _pad140[8];
    u8* mpVisArray; // 0x148

    nw4r::math::MTX34* GetWldMtxArray() { return mpWorldMtxArray; }
    u32* GetWldMtxAttribArray() { return mpWorldMtxAttribArray; }
    u32 GetNumViewMtx() const { return mNumViewMtx; }
    nw4r::g3d::ResMdl GetResMdl() const { return mResMdl; }
    const u8* GetByteCodeMix() const { return mpByteCodeMix; }
    nw4r::g3d::AnmObjChr* GetAnmObjChr() const { return mpAnmObjChr; }

    void CheckCallbackCalcWorld(int timing, nw4r::g3d::ScnObj* obj, u32 param, const nw4r::math::MTX34* pParent) {
        if (mpCallback != NULL && (mCallbackExecOpMask & 1) && (mCallbackTiming & timing)) {
            mpCallback->ExecCallback_CALC_WORLD(timing, obj, param, const_cast<nw4r::math::MTX34*>(pParent));
        }
    }
};
static_assert(sizeof(ScnMdlModLayout) == 0x14C, "Class is the wrong size!");

// The head of the model info (nw4r's ResMdlInfoData).
struct ResMdlInfoHead {
    u32 mSize;
    s32 mToResMdlData;
    u32 mScalingRule; // 0x8: 1 Softimage
};

// The virtual functions of nw4r's ScnObj that the headers leave as placeholders.
class ScnObjVirtuals {
public:
    virtual void IsDerivedFrom();
    virtual void G3dProc();
    virtual void Destroy();
    virtual void GetTypeObj();
    virtual void GetTypeName();
    virtual void ForEach();
    virtual void SetScnObjOption();
    virtual void GetScnObjOption();
    virtual void GetValueForSortOpa();
    virtual void GetValueForSortXlu();
    virtual void CalcWorldMtx(const nw4r::math::MTX34* pParent, u32* pParam); // 0x30
};

static inline u32 GetResMdlNumPosNrmMtx(nw4r::g3d::ResMdl mdl) {
    u8* info = reinterpret_cast<u8*>(mdl.ptr()) + 0x40;
    s32 ofs = *reinterpret_cast<s32*>(info + 0x24);
    return *reinterpret_cast<u32*>(info + ofs);
}

ScnMdlMod::~ScnMdlMod() {}

// The attributes of a world matrix (nw4r's detail::WorldMtxAttr).
struct WorldMtxAttr {
    enum {
        ATTR_BILLBOARD_MASK = (1 << 8) - 1,
        ATTR_T_IGNORE = 1 << 27,
        ATTR_S_UNIFORM = 1 << 28,
        ATTR_ALL_S_UNIFORM = 1 << 29,
        ATTR_S_ONE = 1 << 30,
        ATTR_ALL_S_ONE = 1 << 31
    };
    static u32 SetBillboard(u32 attr, u32 billboard) { return (attr & ~ATTR_BILLBOARD_MASK) | billboard; }
    static u32 AnmIgnoreTrans(u32 attr) { return attr | ATTR_T_IGNORE; }
    static u32 AnmNotScaleUniform(u32 attr) {
        return attr & ~(ATTR_S_UNIFORM | ATTR_ALL_S_UNIFORM | ATTR_S_ONE | ATTR_ALL_S_ONE);
    }
    static u32 AnmNotScaleOne(u32 attr) { return attr & ~(ATTR_S_ONE | ATTR_ALL_S_ONE); }
    static u32 GetRootMtxAttr() { return ATTR_S_UNIFORM | ATTR_ALL_S_UNIFORM | ATTR_S_ONE | ATTR_ALL_S_ONE; }
};

// Calculates the world matrices of the marked nodes only (nw4r's CalcWorld with a mark for every node).
// Marks: 0 skip, 1 done, 2 the last node that is needed, 3 needed.
void CalcWorldPartial(nw4r::math::MTX34* pModelMtxArray, u32* pModelMtxAttribArray, const u8* pByteCode,
                            const nw4r::math::MTX34* pBaseMtx, nw4r::g3d::ResMdl mdl, nw4r::g3d::AnmObjChr* pAnmChr,
                            nw4r::g3d::FuncObjCalcWorld* pFuncObj, u32 rootAttrib, s8* flags, nw4r::math::VEC3* scales,
                            u32* pFlag) {
    using namespace nw4r;
    using namespace nw4r::g3d;

    enum { BYTECODE_END = 1, BYTECODE_CALC = 2 };
    enum { RESULT_PATCH_TRANS = 1 << 9, RESULT_SSC_APPLY = 1 << 10 };

    u8 c;
    ChrAnmResult result;
    const ChrAnmResult* pResult = NULL;

    if (pByteCode == NULL) {
        pByteCode = mdl.GetResByteCode("NodeTree");
        if (pByteCode == NULL) {
            return;
        }
    }

    bool xsi = reinterpret_cast<ResMdlInfoHead*>(reinterpret_cast<u8*>(mdl.ptr()) + 0x40)->mScalingRule == 1;
    bool ignoreTrans = (rootAttrib & WorldMtxAttr::ATTR_T_IGNORE) ? true : false;

    if (flags[0] >= 2) {
        scales[0].x = scales[0].y = scales[0].z = 1.0f;
        math::MTX34Copy(pModelMtxArray, pBaseMtx);
    }

    u32* pMtxIDArray = detail::workmem::GetMtxIDTemporary();
    u32 numMtxID = 0;

    if (flags[0] >= 2) {
        pModelMtxAttribArray[0] = rootAttrib;
    }

    while ((c = *pByteCode) != BYTECODE_END) {
        if (c == BYTECODE_CALC) {
            u32 nodeID = (pByteCode[1] << 8) + pByteCode[2];
            s8 flag = flags[nodeID];
            if (flag < 2) {
                if (pFuncObj != NULL) {
                    // HYPOTHESIS: the 1s tell the callback that the node was not calculated
                    pFuncObj->CheckCallbackB(nodeID, reinterpret_cast<math::MTX34*>(1), reinterpret_cast<math::VEC3*>(1),
                                             reinterpret_cast<u32*>(1), mdl);
                }
                pByteCode += 5;
                continue;
            }

            u32 parentMtxID = (pByteCode[3] << 8) + pByteCode[4];
            ResNode node = mdl.GetResNode(nodeID);
            u32 mtxID = node.IsValid() ? node->m_id : 0;
            u32 parentID = 0;
            ResNode parent = node.GetParentNode();
            if (parent.IsValid()) {
                parentID = parent.GetID();
            }
            pMtxIDArray[numMtxID++] = mtxID;

            math::MTX34* pModelMtx = &pModelMtxArray[mtxID];
            math::VEC3* pScale = &scales[nodeID];
            math::MTX34* pParentModelMtx = &pModelMtxArray[parentMtxID];
            math::VEC3* pParentScale = &scales[parentID];
            u32 parentAttr = pModelMtxAttribArray[parentMtxID];

            if (pAnmChr != NULL) {
                pResult = pAnmChr->GetResult(&result, node.GetID());
            }
            if (pAnmChr == NULL || pResult->flags == 0) {
                CalcChrAnmResult__Q34nw4r3g3d7ResNodeCFPQ34nw4r3g3d12ChrAnmResult(&node, &result);
                pResult = &result;
            }

            if (nodeID != 0 && ignoreTrans) {
                if (pResult != &result) {
                    result = *pResult;
                    pResult = &result;
                }
                result.flags |= RESULT_PATCH_TRANS;
                PatchChrAnmResult__Q34nw4r3g3d7ResNodeCFPQ34nw4r3g3d12ChrAnmResult(&node, &result);
            }

            if (pFuncObj != NULL) {
                if (pResult != &result) {
                    result = *pResult;
                    pResult = &result;
                }
                pFuncObj->CheckCallbackA(nodeID, &result, mdl);
            }

            if (xsi) {
                pModelMtxAttribArray[mtxID] =
                    detail::dcc::CalcWorldMtx_Xsi(pModelMtx, pScale, pParentModelMtx, pParentScale, parentAttr, pResult);
            } else if (pResult->flags & RESULT_SSC_APPLY) {
                pModelMtxAttribArray[mtxID] = detail::dcc::CalcWorldMtx_Maya_SSC_Apply(pModelMtx, pScale, pParentModelMtx,
                                                                                       pParentScale, parentAttr, pResult);
            } else {
                pModelMtxAttribArray[mtxID] =
                    detail::dcc::CalcWorldMtx_Basic(pModelMtx, pScale, pParentModelMtx, pParentScale, parentAttr, pResult);
            }

            u32 billboard = node.IsValid() ? node->m_billboardMode : 0;
            pModelMtxAttribArray[mtxID] = WorldMtxAttr::SetBillboard(pModelMtxAttribArray[mtxID], billboard);
            if (billboard != 0) {
                *pFlag |= 2;
            }

            if (pFuncObj != NULL) {
                pFuncObj->CheckCallbackB(nodeID, pModelMtx, pScale, &pModelMtxAttribArray[mtxID], mdl);
            }

            flags[nodeID] = 1;
            pByteCode += 5;
            if (flag == 2) {
                break;
            }
        } else {
            u32 toMtxID = (pByteCode[1] << 8) + pByteCode[2];
            u32 fromMtxID = (pByteCode[3] << 8) + pByteCode[4];
            pMtxIDArray[numMtxID++] = toMtxID;
            pModelMtxAttribArray[toMtxID] = pModelMtxAttribArray[fromMtxID];
            math::MTX34Copy(&pModelMtxArray[toMtxID], &pModelMtxArray[fromMtxID]);
            scales[toMtxID] = scales[fromMtxID];
            pByteCode += 5;
        }
    }

    if (pFuncObj != NULL) {
        pFuncObj->CheckCallbackC(pModelMtxArray, mdl);
    }
}

void CalcWorldPartialScale(nw4r::math::MTX34* matrices, const u8* byteCode,
                          nw4r::g3d::ResMdl model, const nw4r::math::VEC3* scales) {
    if (byteCode == NULL) {
        byteCode = model.GetResByteCode("NodeTree");
        if (byteCode == NULL) {
            goto end; // BYTES: a return here gives another branch
        }
    }
    while (*byteCode != 1) {
        if (*byteCode == 2) {
            u32 nodeIndex = (byteCode[1] << 8) + byteCode[2];
            if (1.0f != scales[nodeIndex].x ||
                1.0f != scales[nodeIndex].y ||
                1.0f != scales[nodeIndex].z) {
                nw4r::g3d::ResNode node = model.GetResNode(nodeIndex);
                u32 matrixIndex = node.IsValid() ? node->m_id : 0;
                nw4r::math::MTX34Scale(&matrices[matrixIndex],
                                     &matrices[matrixIndex], &scales[nodeIndex]);
            }
        }
        byteCode += 5;
    }
end:;
}

// ScnMdlMod::CalcPartial: calculates the marked nodes now, before the scene does it. With `isFinal` it also ends the
// calculation of the frame: node scales, visibility and the last callback.
extern "C" void fn_800471A4(ScnMdlMod* self, u32 param, const nw4r::math::MTX34* pParent, s8* flags, nw4r::math::VEC3* scales,
                            int useCache, int calcSkinning, u32 isFinal) {
    using namespace nw4r;
    using namespace nw4r::g3d;

    ScnMdlModLayout* layout = reinterpret_cast<ScnMdlModLayout*>(self);
    layout->CheckCallbackCalcWorld(1, self, param, pParent);
    reinterpret_cast<ScnObjVirtuals*>(self)->CalcWorldMtx(pParent, &param);
    layout->CheckCallbackCalcWorld(2, self, param, pParent);

    u32 mtxNum = GetResMdlNumPosNrmMtx(layout->mResMdl);
    math::MTX34* pWorldMtxArray;
    u32* pFlag = &layout->mFlagScnMdlSimple;
    bool locked = false;

    if (useCache && mtxNum > 8 && mtxNum < 0x156 && (locked = ut::LC::Lock()) == true) {
        DCFlushRange(layout->mpWorldMtxArray, mtxNum * sizeof(math::MTX34));
        fn_8015D8B8(ut::LC::GetBase(), layout->mpWorldMtxArray, mtxNum * sizeof(math::MTX34));
        ut::LC::QueueWaitEx(0);
        pWorldMtxArray = static_cast<math::MTX34*>(ut::LC::GetBase());
    } else {
        *pFlag &= ~1;
        pWorldMtxArray = layout->mpWorldMtxArray;
    }
    *pFlag &= ~2;

    int property = GetScaleProperty__Q34nw4r3g3d7ScnLeafCFv(self);
    u32 rootAttr = WorldMtxAttr::GetRootMtxAttr();
    u32 ignoreTrans;
    self->GetScnObjOption(0x20001, &ignoreTrans);
    if (property == 1) {
        rootAttr = WorldMtxAttr::AnmNotScaleOne(rootAttr);
    } else if (property == 2) {
        rootAttr = WorldMtxAttr::AnmNotScaleUniform(rootAttr);
    }
    if (ignoreTrans) {
        rootAttr = WorldMtxAttr::AnmIgnoreTrans(rootAttr);
    }

    if (layout->mpCalcWorldCallback != NULL) {
        FuncObjCalcWorld funcObj(layout->mpCalcWorldCallback, layout->mCwcbTiming, layout->mCwcbNodeID);
        CalcWorldPartial(pWorldMtxArray, layout->mpWorldMtxAttribArray, layout->mpByteCodeCalc, &layout->mWorldMtx, layout->mResMdl,
                    layout->GetAnmObjChr(), &funcObj, rootAttr, flags, scales, pFlag);
    } else {
        CalcWorldPartial(pWorldMtxArray, layout->mpWorldMtxAttribArray, layout->mpByteCodeCalc, &layout->mWorldMtx, layout->mResMdl,
                    layout->GetAnmObjChr(), NULL, rootAttr, flags, scales, pFlag);
    }

    if (isFinal == 1 && !(*pFlag & 4)) {
        CalcWorldPartialScale(pWorldMtxArray, layout->mpByteCodeCalc, layout->mResMdl, scales);
        *pFlag |= 4;
    }

    if (calcSkinning && layout->GetByteCodeMix() != NULL) {
        CalcSkinning(pWorldMtxArray, layout->mpWorldMtxAttribArray, layout->mResMdl, layout->GetByteCodeMix());
    }

    if (locked) {
        ut::LC::StoreData(layout->mpWorldMtxArray, ut::LC::GetBase(), mtxNum * sizeof(math::MTX34));
        ut::LC::Unlock();
    }

    if (isFinal == 1) {
        if (!(layout->mFlagVisBuffer & 2) && (layout->mFlagVisBuffer & 1)) {
            CleanVisBuffer__Q34nw4r3g3d6ScnMdlFv(self);
        }
        AnmObjVis* pAnmVis = layout->mpAnmObjVis;
        if (pAnmVis != NULL) {
            if (layout->mpVisArray != NULL) {
                ApplyVisAnmResult(layout->mpVisArray, layout->mResMdl, pAnmVis);
                layout->mFlagVisBuffer |= 1;
            } else {
                ApplyVisAnmResult(layout->mResMdl, pAnmVis);
            }
        }
        layout->CheckCallbackCalcWorld(4, self, param, pParent);
    }
}

void ScnMdlMod::EnableAllNodeFlags(s8* flags) {
    nw4r::g3d::ResMdl model = m_resMdl;
    u32 count = model.GetResNodeNumEntries();
    for (u32 index = 0; index < count; ++index, ++flags) {
        if (*flags == 0) {
            *flags = 3;
        }
    }
}

void ScnMdlMod::EnableNodeFlag(s8* flags, u32 nodeId) {
    nw4r::g3d::ResMdl model = m_resMdl;
    nw4r::g3d::ResNode node = model.GetResNode(nodeId);
    s8 flag = 2;
    while (node.IsValid()) {
        u32 index = node.GetID();
        if (flags[index] >= 1) {
            break;
        }
        flags[index] = flag;
        flag = 3;
        node = node.GetParentNode();
    }
}

void ScnMdlMod::EnableNodeFlag(s8* flags, u32* nodeIds, int numNodeIds) {
    nw4r::g3d::ResMdl model = m_resMdl;
    u32* currentNodeId = nodeIds;
    u32 maxIndex = 0;
    for (int index = 0; index < numNodeIds; ++index) {
        nw4r::g3d::ResNode node = model.GetResNode(*currentNodeId);
        while (node.IsValid()) {
            u32 nodeIndex = node.GetID();
            if (flags[nodeIndex] >= 1) {
                break;
            }
            if (nodeIndex > maxIndex) {
                maxIndex = nodeIndex;
            }
            flags[nodeIndex] = 3;
            node = node.GetParentNode();
        }
        ++currentNodeId;
    }
    flags[maxIndex] = 2;
}

extern "C" void fn_800479A8(ScnMdlMod* self, s8* flags) {
    nw4r::g3d::ResMdl model = self->m_resMdl;
    u32 count = model.GetResNodeNumEntries();
    for (int i = 0; i < count; ++i, ++flags) {
        *flags = 0;
    }
    reinterpret_cast<ScnMdlModLayout*>(self)->mFlagScnMdlSimple &= ~4;
}

void ScnMdlMod::CalcSkinning_LC() {
    ScnMdlModLayout* layout = reinterpret_cast<ScnMdlModLayout*>(this);
    u32 mtxNum = GetResMdlNumPosNrmMtx(m_resMdl);
    nw4r::math::MTX34* pWorldMtxArray;
    bool locked = false;

    if (mtxNum > 8 && mtxNum < 0x156 && (locked = nw4r::ut::LC::Lock()) == true) {
        DCFlushRange(layout->mpWorldMtxArray, mtxNum * sizeof(nw4r::math::MTX34));
        fn_8015D8B8(nw4r::ut::LC::GetBase(), layout->mpWorldMtxArray, mtxNum * sizeof(nw4r::math::MTX34));
        nw4r::ut::LC::QueueWaitEx(0);
        pWorldMtxArray = static_cast<nw4r::math::MTX34*>(nw4r::ut::LC::GetBase());
    } else {
        layout->mFlagScnMdlSimple &= ~1;
        pWorldMtxArray = layout->mpWorldMtxArray;
    }

    const u8* pByteCodeMix = layout->GetByteCodeMix();
    if (pByteCodeMix != NULL) {
        nw4r::g3d::CalcSkinning(pWorldMtxArray, layout->mpWorldMtxAttribArray, m_resMdl, pByteCodeMix);
    }

    if (locked) {
        nw4r::ut::LC::StoreData(layout->mpWorldMtxArray, nw4r::ut::LC::GetBase(), mtxNum * sizeof(nw4r::math::MTX34));
        nw4r::ut::LC::Unlock();
    }
}

extern "C" void fn_8004765C(ScnMdlMod* self, nw4r::g3d::ScnMdl* src, u32* nodeIds, int numNodes) {
    ScnMdlModLayout* dstLayout = reinterpret_cast<ScnMdlModLayout*>(self);
    ScnMdlModLayout* srcLayout = reinterpret_cast<ScnMdlModLayout*>(src);
    nw4r::g3d::ResMdl dstMdl = dstLayout->mResMdl;
    u32 mtxNum = GetResMdlNumPosNrmMtx(dstMdl);
    u32* dstAttrib;
    nw4r::math::MTX34* pWorldMtxArray;
    bool locked = false;

    if (mtxNum > 8 && mtxNum < 0x156 && (locked = nw4r::ut::LC::Lock()) == true) {
        DCInvalidateRange(dstLayout->mpWorldMtxArray, mtxNum * sizeof(nw4r::math::MTX34));
        pWorldMtxArray = static_cast<nw4r::math::MTX34*>(nw4r::ut::LC::GetBase());
    } else {
        dstLayout->mFlagScnMdlSimple &= ~1;
        pWorldMtxArray = dstLayout->mpWorldMtxArray;
    }

    dstAttrib = dstLayout->mpWorldMtxAttribArray;
    nw4r::g3d::ResMdl srcMdl = srcLayout->mResMdl;
    nw4r::math::MTX34* srcMtx = srcLayout->mpWorldMtxArray;
    u32* srcAttrib = srcLayout->mpWorldMtxAttribArray;

    for (int i = 0; i < numNodes; ++nodeIds, ++i) {
        nw4r::g3d::ResNode dstNode = dstMdl.GetResNode(i);
        u32 dstMtxId = dstNode.IsValid() ? dstNode->m_id : 0;
        nw4r::g3d::ResNode srcNode = srcMdl.GetResNode(*nodeIds);
        u32 srcMtxId = srcNode.IsValid() ? srcNode->m_id : 0;
        pWorldMtxArray[dstMtxId] = srcMtx[srcMtxId];
        dstAttrib[dstMtxId] = srcAttrib[srcMtxId];
    }

    const u8* pByteCodeMix = dstLayout->GetByteCodeMix();
    if (pByteCodeMix != NULL) {
        nw4r::g3d::CalcSkinning(pWorldMtxArray, dstAttrib, dstMdl, pByteCodeMix);
    }

    if (locked) {
        nw4r::ut::LC::StoreData(dstLayout->mpWorldMtxArray, nw4r::ut::LC::GetBase(), mtxNum * sizeof(nw4r::math::MTX34));
        nw4r::ut::LC::Unlock();
    }
}

static inline bool IsG3dProcDisabledMod(ScnMdlModLayout* layout, u32 task) {
    if (task < 9) {
        if ((1 << (task - 1)) & layout->mFlagScnObj) {
            return true;
        }
    }
    return false;
}

void ScnMdlMod::G3dProc(u32 task, u32 param, void* pInfo) {
    ScnMdlModLayout* layout = reinterpret_cast<ScnMdlModLayout*>(this);
    if (IsG3dProcDisabledMod(layout, task)) {
        return;
    }

    switch (task) {
    case 5:
        ScnMdlSmpl_G3DPROC_GATHER_SCNOBJ__Q34nw4r3g3d12ScnMdlSimpleFUlPQ34nw4r3g3d13IScnObjGather(this, param, pInfo);
        break;
    case 1:
        ScnMdl_G3DPROC_CALC_WORLD__Q34nw4r3g3d6ScnMdlFUlPCQ34nw4r4math5MTX34(this, param, static_cast<const nw4r::math::MTX34*>(pInfo));
        break;
    case 2:
        ScnMdl_G3DPROC_CALC_MAT__Q34nw4r3g3d6ScnMdlFUlPv(this, param, pInfo);
        break;
    case 4:
        ScnMdlMod_G3DPROC_CALC_VIEW(param, static_cast<const nw4r::math::MTX34*>(pInfo));
        break;
    case 6:
        ScnMdl_G3DPROC_DRAW_OPA__Q34nw4r3g3d6ScnMdlFUlPv(this, param, pInfo);
        break;
    case 7:
        ScnMdl_G3DPROC_DRAW_XLU__Q34nw4r3g3d6ScnMdlFUlPv(this, param, pInfo);
        break;
    case 8:
        UpdateFrame();
        if (layout->mpAnmObjShp != NULL) {
            layout->mpAnmObjShp->UpdateFrame();
        }
        break;
    case 0x10001:
        RemoveAnmObj(static_cast<nw4r::g3d::AnmObj*>(pInfo));
        break;
    case 3:
        ScnMdl_G3DPROC_CALC_VTX__Q34nw4r3g3d6ScnMdlFUlPv(this, param, pInfo);
        break;
    default:
        DefG3dProcScnLeaf__Q34nw4r3g3d7ScnLeafFUlUlPv(this, task, param, pInfo);
        break;
    }
}

void ScnMdlMod::ScnMdlMod_G3DPROC_CALC_VIEW(u32 param, const nw4r::math::MTX34* pCamera) {
    ScnMdlModLayout* layout = reinterpret_cast<ScnMdlModLayout*>(this);
    layout->mCurView = (layout->mCurView + 1) % layout->mNumView;

    nw4r::math::MTX34 prevCamera = *pCamera;

    if (layout->mpCallback != NULL && (layout->mCallbackExecOpMask & 4) && (layout->mCallbackTiming & 1)) {
        layout->mpCallback->ExecCallback_CALC_VIEW(1, this, param, const_cast<nw4r::math::MTX34*>(pCamera));
    }

    bool same = true;
    const f32* a = reinterpret_cast<const f32*>(pCamera);
    const f32* b = reinterpret_cast<const f32*>(&prevCamera);
    for (int i = 0; i < 12; ++i) {
        if (a[i] != b[i]) {
            same = false;
            break;
        }
    }

    const nw4r::math::MTX34* pExtraCam = NULL;
    if (!same && !(layout->mFlagScnMdlSimple & 2)) {
        pExtraCam = &prevCamera;
    }

    CalcViewMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34(this, pCamera);

    if (layout->mpCallback != NULL && (layout->mCallbackExecOpMask & 4) && (layout->mCallbackTiming & 2)) {
        layout->mpCallback->ExecCallback_CALC_VIEW(2, this, param, const_cast<nw4r::math::MTX34*>(pCamera));
    }

    if (nw4r::ut::LC::Lock()) {
        if (layout->mFlagScnMdlSimple & 1) {
            DCStoreRange(layout->GetWldMtxArray(), layout->GetNumViewMtx() * sizeof(nw4r::math::MTX34));
            nw4r::g3d::CalcView_LC_DMA_ModelMtx(
                GetViewPosMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
                GetViewNrmMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
                layout->GetWldMtxArray(), layout->GetWldMtxAttribArray(),
                layout->GetNumViewMtx(), pCamera, layout->GetResMdl(),
                GetViewTexMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this));
        } else {
            fn_801A49E8(
                GetViewPosMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
                GetViewNrmMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
                layout->GetWldMtxArray(), layout->GetWldMtxAttribArray(),
                layout->GetNumViewMtx(), pCamera, pExtraCam, layout->GetResMdl(),
                GetViewTexMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this));
        }
        nw4r::ut::LC::Unlock();
    } else {
        fn_801A482C(
            GetViewPosMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
            GetViewNrmMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this),
            layout->GetWldMtxArray(), layout->GetWldMtxAttribArray(),
            layout->GetNumViewMtx(), pCamera, pExtraCam, layout->GetResMdl(),
            GetViewTexMtxArray__Q34nw4r3g3d12ScnMdlSimpleFv(this));
    }

    if (layout->mpCallback != NULL && (layout->mCallbackExecOpMask & 4) && (layout->mCallbackTiming & 4)) {
        layout->mpCallback->ExecCallback_CALC_VIEW(4, this, param, const_cast<nw4r::math::MTX34*>(pCamera));
    }
}

ScnMdlMod* ScnMdlMod::NewScnMdlMod(u8* pBuffer, MEMAllocator* pAllocator, nw4r::g3d::ResMdl mdl,
                                   nw4r::math::MTX34* pWorldMtxArray, u32* pWorldMtxAttribArray,
                                   nw4r::math::MTX34* pViewPosMtxArray, nw4r::math::MTX33* pViewNrmMtxArray,
                                   nw4r::math::MTX34* pViewTexMtxArray, int numView, int numViewMtx,
                                   nw4r::g3d::DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag, int unk) {
    return new (pBuffer) ScnMdlMod(pAllocator, mdl, pWorldMtxArray, pWorldMtxAttribArray, pViewPosMtxArray,
                                   pViewNrmMtxArray, pViewTexMtxArray, numView, numViewMtx, pReplacement,
                                   pMatBufferDirtyFlag, unk);
}

// TODO: clean up, give variables real names
extern "C" void fn_8004755C(void) {}

extern "C" void fn_80047FC8(void) {}

// TODO: clean up, give variables real names
namespace jj_8004810C {
extern "C" {

extern unsigned char TYPE_NAME__Q34nw4r3g3d6ScnMdl[];

unsigned char* fn_8004810C(void) {
    return TYPE_NAME__Q34nw4r3g3d6ScnMdl;
}

}
}

namespace jj_80047C0C {
// TODO: clean up, give variables real names
extern "C" int fn_80047C0C(void* self, int off)
{
    return (signed char)((unsigned char*)self)[off] >= 2;
}
}

namespace jj_800480DC {
class Inner {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual char* f3();
};

// TODO: clean up, give variables real names
extern "C" char* fn_800480DC(Inner* self) {
    return self->f3() + 4;
}
}

namespace jj_8004805C {
#pragma optimization_level 1

extern "C" {
extern unsigned char TYPE_NAME__Q34nw4r3g3d6ScnMdl[0x10];
extern unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];
extern unsigned char TYPE_NAME__Q34nw4r3g3d7ScnLeaf[0x10];
extern unsigned char TYPE_NAME__Q34nw4r3g3d6ScnObj[0x10];
extern unsigned char TYPE_NAME__Q34nw4r3g3d6G3dObj[0x10];

// TODO: clean up, give variables real names
int fn_8004805C(void* unused, unsigned int* p) {
    if (*p == (unsigned int)TYPE_NAME__Q34nw4r3g3d6ScnMdl) return 1;
    unsigned int v = *p;
    if (v == (unsigned int)TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple) return 1;
    if (v == (unsigned int)TYPE_NAME__Q34nw4r3g3d7ScnLeaf) return 1;
    if (v == (unsigned int)TYPE_NAME__Q34nw4r3g3d6ScnObj) return 1;
    return (unsigned int)__cntlzw((unsigned int)TYPE_NAME__Q34nw4r3g3d6G3dObj - v) >> 5;
}
}
}


#define GF_SCN_MDL_MOD_CTOR_SRC
