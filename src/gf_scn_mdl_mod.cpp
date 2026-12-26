#define GF_SCN_MDL_MOD_NW4R
#include <nw4r/g3d.h>
#include <nw4r/ut.h>
#include <gf/gf_scn_mdl_mod.h>

using namespace nw4r;

extern "C" {
// HYPOTHESIS: loads main memory into the locked cache (ut::LC's LoadData).
void fn_8015D8B8(void* pDst, void* pSrc, u32 size);
// CalcView and CalcView_LC with a second camera for the matrices that were not calculated this frame.
void fn_801A482C(math::MTX34* pViewPos, math::MTX33* pViewNrm, const math::MTX34* pWorld, const u32* pAttrib, u32 numMtx,
                 const math::MTX34* pCamera, const math::MTX34* pExtraCam, g3d::ResMdl mdl, math::MTX34* pViewTex);
void fn_801A49E8(math::MTX34* pViewPos, math::MTX33* pViewNrm, const math::MTX34* pWorld, const u32* pAttrib, u32 numMtx,
                 const math::MTX34* pCamera, const math::MTX34* pExtraCam, g3d::ResMdl mdl, math::MTX34* pViewTex);
}

ScnMdlMod::~ScnMdlMod() {}

// Calculates the world matrices of the marked nodes only (nw4r's CalcWorld with a mark for every node).
// Marks: 0 skip, 1 done, 2 the last node that is needed, 3 needed.
void CalcWorldPartial(nw4r::math::MTX34* pModelMtxArray, u32* pModelMtxAttribArray, const u8* pByteCode,
                            const nw4r::math::MTX34* pBaseMtx, nw4r::g3d::ResMdl mdl, nw4r::g3d::AnmObjChr* pAnmChr,
                            nw4r::g3d::FuncObjCalcWorld* pFuncObj, u32 rootAttrib, s8* flags, nw4r::math::VEC3* scales,
                            u32* pFlag) {
    using namespace nw4r;
    using namespace nw4r::g3d;

    u8 c;
    ChrAnmResult result;
    const ChrAnmResult* pResult = NULL;

    if (pByteCode == NULL) {
        pByteCode = mdl.GetResByteCode("NodeTree");
        if (pByteCode == NULL) {
            return;
        }
    }

    bool xsi = mdl.GetResMdlInfo().GetScalingRule() == SCALINGRULE_SOFTIMAGE;
    bool ignoreTrans = detail::WorldMtxAttr::IsIgnoreTrans(rootAttrib);

    if (flags[0] >= 2) {
        scales[0].x = scales[0].y = scales[0].z = 1.0f;
        math::MTX34Copy(pModelMtxArray, pBaseMtx);
    }

    u32* pMtxIDArray = detail::workmem::GetMtxIDTemporary();
    u32 numMtxID = 0;

    if (flags[0] >= 2) {
        pModelMtxAttribArray[0] = rootAttrib;
    }

    while ((c = *pByteCode) != ResByteCodeData::END) {
        if (c == ResByteCodeData::CALC) {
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
            u32 mtxID = node.GetMtxID();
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
                node.CalcChrAnmResult(&result);
                pResult = &result;
            }

            if (nodeID != 0 && ignoreTrans) {
                if (pResult != &result) {
                    result = *pResult;
                    pResult = &result;
                }
                result.flags |= ChrAnmResult::FLAG_PATCH_TRANS;
                node.PatchChrAnmResult(&result);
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
            } else if (pResult->flags & ChrAnmResult::FLAG_SSC_APPLY) {
                pModelMtxAttribArray[mtxID] = detail::dcc::CalcWorldMtx_Maya_SSC_Apply(pModelMtx, pScale, pParentModelMtx,
                                                                                       pParentScale, parentAttr, pResult);
            } else {
                pModelMtxAttribArray[mtxID] =
                    detail::dcc::CalcWorldMtx_Basic(pModelMtx, pScale, pParentModelMtx, pParentScale, parentAttr, pResult);
            }

            nw4r::g3d::ResNodeData::Billboard billboard = node.GetBillboardMode();
            pModelMtxAttribArray[mtxID] = detail::WorldMtxAttr::SetBillboard(pModelMtxAttribArray[mtxID], billboard);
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
                u32 matrixIndex = node.GetMtxID();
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
extern "C" void fn_800471A4(ScnMdlMod* self, u32 param, const math::MTX34* pParent, s8* flags, math::VEC3* scales, int useCache,
                            int calcSkinning, u32 isFinal) {
    self->CheckCallback_CALC_WORLD(g3d::ScnObj::CALLBACK_TIMING_A, param, const_cast<math::MTX34*>(pParent));
    self->CalcWorldMtx(pParent, &param);
    self->CheckCallback_CALC_WORLD(g3d::ScnObj::CALLBACK_TIMING_B, param, const_cast<math::MTX34*>(pParent));

    u32 mtxNum = self->GetResMdl().GetResMdlInfo().GetNumPosNrmMtx();
    math::MTX34* pWorldMtxArray;
    u32* pFlag = &self->mFlagScnMdlSimple;
    bool locked = false;

    if (useCache && mtxNum > ScnMdlMod::MTX_CACHE_MIN && mtxNum < ScnMdlMod::MTX_CACHE_MAX && (locked = ut::LC::Lock()) == true) {
        DCFlushRange(self->GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        fn_8015D8B8(ut::LC::GetBase(), self->GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        ut::LC::QueueWaitEx(0);
        pWorldMtxArray = static_cast<math::MTX34*>(ut::LC::GetBase());
    } else {
        *pFlag &= ~ScnMdlMod::SCNMDLSMPLFLAG_LC_DMA;
        pWorldMtxArray = self->GetWldMtxArray();
    }
    *pFlag &= ~ScnMdlMod::FLAG_NO_EXTRA_CAMERA;

    g3d::ScnLeaf::ScaleProperty property = self->GetScaleProperty();
    u32 rootAttr = g3d::detail::WorldMtxAttr::GetRootMtxAttr();
    u32 ignoreTrans;
    self->GetScnObjOption(g3d::ScnMdlSimple::OPTID_IGNORE_ANMCHR_TRANS, &ignoreTrans);
    if (property == g3d::ScnLeaf::UNIFORM_SCALED) {
        rootAttr = g3d::detail::WorldMtxAttr::AnmNotScaleOne(rootAttr);
    } else if (property == g3d::ScnLeaf::NONUNIFORM_SCALED) {
        rootAttr = g3d::detail::WorldMtxAttr::AnmNotScaleUniform(rootAttr);
    }
    if (ignoreTrans) {
        rootAttr = g3d::detail::WorldMtxAttr::AnmIgnoreTrans(rootAttr);
    }

    if (self->GetScnMdlCallback() != NULL) {
        g3d::FuncObjCalcWorld funcObj(self->GetScnMdlCallback(), self->GetScnMdlCallbackTiming(), self->GetScnMdlCallbackNodeID());
        CalcWorldPartial(pWorldMtxArray, self->GetWldMtxAttribArray(), self->GetByteCodeCalc(), self->GetMtxPtr(g3d::ScnObj::MTX_WORLD),
                         self->GetResMdl(), self->GetAnmObjChr(), &funcObj, rootAttr, flags, scales, pFlag);
    } else {
        CalcWorldPartial(pWorldMtxArray, self->GetWldMtxAttribArray(), self->GetByteCodeCalc(), self->GetMtxPtr(g3d::ScnObj::MTX_WORLD),
                         self->GetResMdl(), self->GetAnmObjChr(), NULL, rootAttr, flags, scales, pFlag);
    }

    if (isFinal == 1 && !(*pFlag & ScnMdlMod::FLAG_NODES_SCALED)) {
        CalcWorldPartialScale(pWorldMtxArray, self->GetByteCodeCalc(), self->GetResMdl(), scales);
        *pFlag |= ScnMdlMod::FLAG_NODES_SCALED;
    }

    if (calcSkinning && self->GetByteCodeMix() != NULL) {
        g3d::CalcSkinning(pWorldMtxArray, self->GetWldMtxAttribArray(), self->GetResMdl(), self->GetByteCodeMix());
    }

    if (locked) {
        ut::LC::StoreData(self->GetWldMtxArray(), ut::LC::GetBase(), mtxNum * sizeof(math::MTX34));
        ut::LC::Unlock();
    }

    if (isFinal == 1) {
        if (self->IsVisBufferRefreshNeeded() && self->IsVisBufferDirty()) {
            self->CleanVisBuffer();
        }
        if (self->GetAnmObjVis() != NULL) {
            if (self->mReplacement.visArray != NULL) {
                g3d::ApplyVisAnmResult(self->mReplacement.visArray, self->GetResMdl(), self->GetAnmObjVis());
                self->VisBufferDirty();
            } else {
                g3d::ApplyVisAnmResult(self->GetResMdl(), self->GetAnmObjVis());
            }
        }
        self->CheckCallback_CALC_WORLD(g3d::ScnObj::CALLBACK_TIMING_C, param, const_cast<math::MTX34*>(pParent));
    }
}

void ScnMdlMod::CalcSkinning_LC() {
    u32 mtxNum = GetResMdl().GetResMdlInfo().GetNumPosNrmMtx();
    math::MTX34* pWorldMtxArray;
    bool locked = false;

    if (mtxNum > MTX_CACHE_MIN && mtxNum < MTX_CACHE_MAX && (locked = ut::LC::Lock()) == true) {
        DCFlushRange(GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        fn_8015D8B8(ut::LC::GetBase(), GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        ut::LC::QueueWaitEx(0);
        pWorldMtxArray = static_cast<math::MTX34*>(ut::LC::GetBase());
    } else {
        mFlagScnMdlSimple &= ~SCNMDLSMPLFLAG_LC_DMA;
        pWorldMtxArray = GetWldMtxArray();
    }

    if (GetByteCodeMix() != NULL) {
        g3d::CalcSkinning(pWorldMtxArray, GetWldMtxAttribArray(), GetResMdl(), GetByteCodeMix());
    }

    if (locked) {
        ut::LC::StoreData(GetWldMtxArray(), ut::LC::GetBase(), mtxNum * sizeof(math::MTX34));
        ut::LC::Unlock();
    }
}

// Copies the world matrices of the nodes `nodeIds` of another model to the nodes 0, 1, 2... of this one.
extern "C" void fn_8004765C(ScnMdlMod* self, ScnMdlMod* src, u32* nodeIds, int numNodes) {
    g3d::ResMdl dstMdl = self->GetResMdl();
    u32 mtxNum = dstMdl.GetResMdlInfo().GetNumPosNrmMtx();
    u32* dstAttrib;
    math::MTX34* pWorldMtxArray;
    bool locked = false;

    if (mtxNum > ScnMdlMod::MTX_CACHE_MIN && mtxNum < ScnMdlMod::MTX_CACHE_MAX && (locked = ut::LC::Lock()) == true) {
        DCInvalidateRange(self->GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        pWorldMtxArray = static_cast<math::MTX34*>(ut::LC::GetBase());
    } else {
        self->mFlagScnMdlSimple &= ~ScnMdlMod::SCNMDLSMPLFLAG_LC_DMA;
        pWorldMtxArray = self->GetWldMtxArray();
    }

    dstAttrib = self->GetWldMtxAttribArray();
    g3d::ResMdl srcMdl = src->GetResMdl();
    math::MTX34* srcMtx = src->GetWldMtxArray();
    u32* srcAttrib = src->GetWldMtxAttribArray();

    for (int i = 0; i < numNodes; ++nodeIds, ++i) {
        g3d::ResNode dstNode = dstMdl.GetResNode(i);
        u32 dstMtxId = dstNode.GetMtxID();
        g3d::ResNode srcNode = srcMdl.GetResNode(*nodeIds);
        u32 srcMtxId = srcNode.GetMtxID();
        pWorldMtxArray[dstMtxId] = srcMtx[srcMtxId];
        dstAttrib[dstMtxId] = srcAttrib[srcMtxId];
    }

    if (self->GetByteCodeMix() != NULL) {
        g3d::CalcSkinning(pWorldMtxArray, dstAttrib, dstMdl, self->GetByteCodeMix());
    }

    if (locked) {
        ut::LC::StoreData(self->GetWldMtxArray(), ut::LC::GetBase(), mtxNum * sizeof(math::MTX34));
        ut::LC::Unlock();
    }
}

void ScnMdlMod::G3dProc(u32 task, u32 param, void* pInfo) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
    case G3DPROC_GATHER_SCNOBJ:
        ScnMdlSmpl_G3DPROC_GATHER_SCNOBJ(param, static_cast<g3d::IScnObjGather*>(pInfo));
        break;
    case G3DPROC_CALC_WORLD:
        ScnMdl_G3DPROC_CALC_WORLD(param, static_cast<math::MTX34*>(pInfo));
        break;
    case G3DPROC_CALC_MAT:
        ScnMdl_G3DPROC_CALC_MAT(param, pInfo);
        break;
    case G3DPROC_CALC_VIEW:
        ScnMdlMod_G3DPROC_CALC_VIEW(param, static_cast<math::MTX34*>(pInfo));
        break;
    case G3DPROC_DRAW_OPA:
        ScnMdl_G3DPROC_DRAW_OPA(param, pInfo);
        break;
    case G3DPROC_DRAW_XLU:
        ScnMdl_G3DPROC_DRAW_XLU(param, pInfo);
        break;
    case G3DPROC_UPDATEFRAME:
        ScnMdlSmpl_G3DPROC_UPDATEFRAME(param, pInfo);
        if (GetAnmObjShp() != NULL) {
            GetAnmObjShp()->UpdateFrame();
        }
        break;
    case G3DPROC_CHILD_DETACHED:
        RemoveAnmObj(static_cast<g3d::AnmObj*>(pInfo));
        break;
    case G3DPROC_CALC_VTX:
        ScnMdl_G3DPROC_CALC_VTX(param, pInfo);
        break;
    default:
        DefG3dProcScnLeaf(task, param, pInfo);
        break;
    }
}

// Clears the marks of all nodes.
extern "C" void fn_800479A8(ScnMdlMod* self, s8* flags) {
    g3d::ResMdl model = self->GetResMdl();
    u32 count = model.GetResNodeNumEntries();
    for (int i = 0; i < count; ++i, ++flags) {
        *flags = 0;
    }
    self->mFlagScnMdlSimple &= ~ScnMdlMod::FLAG_NODES_SCALED;
}

void ScnMdlMod::EnableNodeFlag(s8* flags, u32 nodeId) {
    nw4r::g3d::ResMdl model = GetResMdl();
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
    nw4r::g3d::ResMdl model = GetResMdl();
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

void ScnMdlMod::EnableAllNodeFlags(s8* flags) {
    nw4r::g3d::ResMdl model = GetResMdl();
    u32 count = model.GetResNodeNumEntries();
    for (u32 index = 0; index < count; ++index, ++flags) {
        if (*flags == 0) {
            *flags = 3;
        }
    }
}

// Whether the node is marked for calculation.
extern "C" bool fn_80047C0C(s8* flags, u32 nodeId) {
    return flags[nodeId] >= 2;
}

void ScnMdlMod::ScnMdlMod_G3DPROC_CALC_VIEW(u32 param, const math::MTX34* pCamera) {
    mCurView = (mCurView + 1) % mNumView;

    math::MTX34 prevCamera = *pCamera;

    CheckCallback_CALC_VIEW(CALLBACK_TIMING_A, param, const_cast<math::MTX34*>(pCamera));

    bool same = true;
    const f32* a = reinterpret_cast<const f32*>(pCamera);
    const f32* b = reinterpret_cast<const f32*>(&prevCamera);
    for (int i = 0; i < 12; ++i) {
        if (a[i] != b[i]) {
            same = false;
            break;
        }
    }

    const math::MTX34* pExtraCam = NULL;
    if (!same && !(mFlagScnMdlSimple & FLAG_NO_EXTRA_CAMERA)) {
        pExtraCam = &prevCamera;
    }

    CalcViewMtx(pCamera);

    CheckCallback_CALC_VIEW(CALLBACK_TIMING_B, param, const_cast<math::MTX34*>(pCamera));

    if (ut::LC::Lock()) {
        if (mFlagScnMdlSimple & SCNMDLSMPLFLAG_LC_DMA) {
            DCStoreRange(GetWldMtxArray(), GetNumViewMtx() * sizeof(math::MTX34));
            g3d::CalcView_LC_DMA_ModelMtx(GetViewPosMtxArray(), GetViewNrmMtxArray(), GetWldMtxArray(), GetWldMtxAttribArray(),
                                          GetNumViewMtx(), pCamera, GetResMdl(), GetViewTexMtxArray());
        } else {
            fn_801A49E8(GetViewPosMtxArray(), GetViewNrmMtxArray(), GetWldMtxArray(), GetWldMtxAttribArray(), GetNumViewMtx(),
                        pCamera, pExtraCam, GetResMdl(), GetViewTexMtxArray());
        }
        ut::LC::Unlock();
    } else {
        fn_801A482C(GetViewPosMtxArray(), GetViewNrmMtxArray(), GetWldMtxArray(), GetWldMtxAttribArray(), GetNumViewMtx(), pCamera,
                    pExtraCam, GetResMdl(), GetViewTexMtxArray());
    }

    CheckCallback_CALC_VIEW(CALLBACK_TIMING_C, param, const_cast<math::MTX34*>(pCamera));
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
