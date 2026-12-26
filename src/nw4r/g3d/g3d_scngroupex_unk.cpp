#include <nw4r/g3d.h>
#include <nw4r/math.h>

namespace nw4r {
namespace g3d {

class ScnGroupEx;

// HYPOTHESIS: this base exists, but its name is a guess. IsSameGather compares type IDs before the resource models, and the
// position of ScnGroupExGather's inline functions in the object shows that ScnGroupEx does not call them by that class.
class ScnModelGather : public ScnObjGather {
public:
    ScnModelGather(ScnObj** ppBufOpa, ScnObj** ppBufXlu, u32 capacity) : ScnObjGather(ppBufOpa, ppBufXlu, capacity) {}

    virtual void SetResMdl(ResMdl mdl) = 0;                // at 0x2C
    virtual ResMdl GetResMdl() = 0;                        // at 0x30
    virtual u32 GetTypeID() = 0;                           // at 0x34
    virtual bool IsSameGather(ScnModelGather* pOther) = 0; // at 0x38

    inline bool IsGroupOf(ScnObj* pObj);
};

class ScnGroupEx : public ScnGroup {
public:
    static ScnGroupEx* Construct(MEMAllocator* pAllocator, u32* pSize, u32 maxChildren, u32 maxScnObj, ResMdl mdl);

    ScnGroupEx(MEMAllocator* pAllocator, ScnModelGather* pGather, ScnObj** ppChildrenBuf, u32 maxChildren)
        : ScnGroup(pAllocator, ppChildrenBuf, maxChildren), mpGather(pGather) {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, false);
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, false);
    }

    virtual void G3dProc(u32 task, u32 param, void* pInfo); // at 0xC
    virtual ~ScnGroupEx();                                  // at 0x10

    void SetResMdl(ResMdl mdl);

    ScnModelGather* GetGather() {
        return mpGather;
    }

private:
    ScnModelGather* mpGather; // at 0xE8

    NW4R_G3D_RTTI_DECL_DERIVED(ScnGroupEx, ScnGroup);
};

// Whether the object is a group with an equal gatherer
bool ScnModelGather::IsGroupOf(ScnObj* pObj) {
    ScnGroupEx* pGroup = G3dObj::DynamicCast<ScnGroupEx>(pObj);
    return pGroup != NULL && IsSameGather(pGroup->GetGather());
}

// Handed to the children of a ScnGroupEx while gathering: objects that the group can draw together go to the group's own
// gatherer, the others to the scene's. HYPOTHESIS: class name.
class ScnGroupExGatherSelector : public IScnObjGather {
public:
    ScnGroupExGatherSelector(IScnObjGather* pSceneGather, ScnModelGather* pGroupGather)
        : mpSceneGather(pSceneGather), mpGroupGather(pGroupGather) {}

    virtual ~ScnGroupExGatherSelector() {} // at 0x8

    virtual CullingStatus Add(ScnObj* pObj, bool opa, bool xlu); // at 0xC
    virtual void Clear() {}                                      // at 0x10
    virtual void ZSort() {}                                      // at 0x14
    virtual void Sort() {}                                       // at 0x18
    virtual void Sort(LessThanFunc, LessThanFunc) {}             // at 0x1C
    virtual void DrawOpa(ResMdlDrawMode*) {}                     // at 0x20
    virtual void DrawXlu(ResMdlDrawMode*) {}                     // at 0x24
    virtual bool CheckScnObj(ScnObj* pObj);                      // at 0x28

private:
    IScnObjGather* mpSceneGather;    // at 0x4
    ScnModelGather* mpGroupGather; // at 0x8
};

// Collects the models of a ScnGroupEx that share one resource model, and draws them together: every material/shape pair
// of the resource is set up once and drawn for all the models before the next pair.
// HYPOTHESIS: class name; the type ID ('SGEX') and the owner's type name (ScnGroupEx) are in the binary.
class ScnGroupExGather : public ScnModelGather {
public:
    ScnGroupExGather(ResMdl mdl, ScnObj** ppBufOpa, ScnObj** ppBufXlu, u32 capacity);

    virtual ~ScnGroupExGather() {} // at 0x8

    virtual void DrawOpa(ResMdlDrawMode* pForceMode); // at 0x20
    virtual void DrawXlu(ResMdlDrawMode* pForceMode); // at 0x24

    // Whether the object has to be drawn on its own
    virtual bool CheckScnObj(ScnObj* pObj); // at 0x28

    virtual void SetResMdl(ResMdl mdl) {
        if (mdl == mResMdl) {
            return;
        }

        mpByteCodeDrawOpa = mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL;
        mpByteCodeDrawXlu = mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL;
        mResMdl = mdl;
        Clear();
    } // at 0x2C

    virtual ResMdl GetResMdl();                             // at 0x30
    virtual u32 GetTypeID();                                // at 0x34
    virtual bool IsSameGather(ScnModelGather* pOther);      // at 0x38

private:
    void DrawResMdlLoop(const u8* pByteCode, u32 numScnObj, ScnObj** ppScnObj, ResMdlDrawMode* pForceMode);

    ResMdl mResMdl;              // at 0x18
    const u8* mpByteCodeDrawOpa; // at 0x1C
    const u8* mpByteCodeDrawXlu; // at 0x20
};

// HYPOTHESIS: names; the argument of G3DPROC_ZSORT when its parameter asks for the caller's own order.
struct ScnObjSortFuncs {
    IScnObjGather::LessThanFunc opa; // at 0x0
    IScnObjGather::LessThanFunc xlu; // at 0x4
};
struct ScnObjSortInfo {
    u32 unk0;                      // at 0x0
    const ScnObjSortFuncs* pFuncs; // at 0x4
};

NW4R_G3D_RTTI_DEF(ScnGroupEx);

bool ScnGroupExGatherSelector::CheckScnObj(ScnObj*) {
    return false;
}

IScnObjGather::CullingStatus ScnGroupExGatherSelector::Add(ScnObj* pObj, bool opa, bool xlu) {
    if (!mpGroupGather->CheckScnObj(pObj)) {
        return mpGroupGather->Add(pObj, opa, xlu);
    }

    // A nested group with an equal gatherer adds nothing itself.
    if (mpGroupGather->IsGroupOf(pObj)) {
        return CULLINGSTATUS_INTERSECT;
    }

    return mpSceneGather->Add(pObj, opa, xlu);
}

ScnGroupExGather::ScnGroupExGather(ResMdl mdl, ScnObj** ppBufOpa, ScnObj** ppBufXlu, u32 capacity)
    : ScnModelGather(ppBufOpa, ppBufXlu, capacity), mResMdl(mdl) {
    mpByteCodeDrawOpa = mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL;
    mpByteCodeDrawXlu = mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL;
}

void ScnGroupExGather::DrawOpa(ResMdlDrawMode* pForceMode) {
    if (mpByteCodeDrawOpa != NULL) {
        DrawResMdlLoop(mpByteCodeDrawOpa, mNumScnObjOpa, mpArrayOpa, pForceMode);
    }
}

void ScnGroupExGather::DrawXlu(ResMdlDrawMode* pForceMode) {
    if (mpByteCodeDrawXlu != NULL) {
        DrawResMdlLoop(mpByteCodeDrawXlu, mNumScnObjXlu, mpArrayXlu, pForceMode);
    }
}

bool ScnGroupExGather::CheckScnObj(ScnObj* pObj) {
    ScnMdlSimple* pMdl = G3dObj::DynamicCast<ScnMdlSimple>(pObj);

    return !(pMdl != NULL && pMdl->GetResMdl() == GetResMdl() &&
             pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_MATCLR) == NULL &&
             pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXPAT) == NULL &&
             pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXSRT) == NULL &&
             pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_SHP) == NULL);
}

ResMdl ScnGroupExGather::GetResMdl() {
    return mResMdl;
}

void ScnGroupExGather::DrawResMdlLoop(const u8* pByteCode, u32 numScnObj, ScnObj** ppScnObj,
                                      ResMdlDrawMode* pForceMode) {
#define pDrawCmd reinterpret_cast<const ResByteCodeData::DrawParams*>(pByteCode)

    ResMat prevMat;
    bool ignoreMat = pForceMode != NULL && (*pForceMode & RESMDL_DRAWMODE_IGNORE_MATERIAL);

    for (; *pByteCode != ResByteCodeData::END; pByteCode += sizeof(ResByteCodeData::DrawParams)) {
        ResMat mat = GetResMdl().GetResMat(pDrawCmd->matIdHi << 8 | pDrawCmd->matIdLo);
        ResShp shp = GetResMdl().GetResShp(pDrawCmd->shpIdHi << 8 | pDrawCmd->shpIdLo);
        ResNode node = GetResMdl().GetResNode(pDrawCmd->nodeIdHi << 8 | pDrawCmd->nodeIdLo);

        for (u32 i = 0; i < numScnObj; i++) {
            u32 ctrl = DRAW1MAT1SHP_CTRL_NOPPCSYNC;
            if (pForceMode != NULL && (*pForceMode & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
            }

            ScnMdl* pMdl = G3dObj::DynamicCast<ScnMdl>(ppScnObj[i]);
            if (pMdl != NULL) {
                if (ScnMdl::CopiedVisAccess(pMdl, node.GetID()).IsVisible()) {
                    G3DState::SetViewPosNrmMtxArray(pMdl->GetViewPosMtxArray(), pMdl->GetViewNrmMtxArray(),
                                                    pMdl->GetViewTexMtxArray());
                    if (pForceMode == NULL && (pMdl->GetDrawMode() & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                        ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                    }

                    Draw1Mat1ShpDirectly(ignoreMat || i != 0 || mat == prevMat ? ResMat(NULL) : mat, shp, NULL, NULL,
                                         ctrl, NULL, detail::GetIndMtxOp(mat, node, shp));
                }
            } else if (node.IsVisible()) {
                ScnMdlSimple* pMdlSimple = G3dObj::DynamicCast<ScnMdlSimple>(ppScnObj[i]);
                G3DState::SetViewPosNrmMtxArray(pMdlSimple->GetViewPosMtxArray(), pMdlSimple->GetViewNrmMtxArray(),
                                                pMdlSimple->GetViewTexMtxArray());
                if (pForceMode == NULL && (pMdlSimple->GetDrawMode() & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                    ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                }

                Draw1Mat1ShpDirectly(ignoreMat || i != 0 || mat == prevMat ? ResMat(NULL) : mat, shp, NULL, NULL, ctrl,
                                     NULL, detail::GetIndMtxOp(mat, node, shp));
            }
        }

        prevMat = mat;
    }

#undef pDrawCmd
}

bool ScnGroupExGather::IsSameGather(ScnModelGather* pOther) {
    if (GetTypeID() == pOther->GetTypeID() && static_cast<ScnGroupExGather*>(pOther)->mResMdl == mResMdl) {
        return true;
    }

    return false;
}

u32 ScnGroupExGather::GetTypeID() {
    return 'SGEX';
}

ScnGroupEx* ScnGroupEx::Construct(MEMAllocator* pAllocator, u32* pSize, u32 maxChildren, u32 maxScnObj, ResMdl mdl) {
    ScnGroupEx* pGroup = NULL;

    u32 childrenSize = maxChildren * sizeof(ScnObj*);
    u32 scnObjBufSize = maxScnObj * sizeof(ScnObj*) + maxScnObj * sizeof(ScnObj*);

    u32 scnObjBufOfs = align4(sizeof(ScnGroupEx) + childrenSize);
    u32 gatherOfs = align4(scnObjBufOfs + scnObjBufSize);
    u32 size = align4(gatherOfs + sizeof(ScnGroupExGather));

    if (pSize != NULL) {
        *pSize = size;
    }

    if (pAllocator != NULL) {
        u8* pBuffer = static_cast<u8*>(Alloc(pAllocator, size));
        if (pBuffer == NULL) {
            return NULL;
        }

        ScnObj** ppScnObjBuf = reinterpret_cast<ScnObj**>(pBuffer + scnObjBufOfs);
        ScnGroupExGather* pGather =
            new (pBuffer + gatherOfs) ScnGroupExGather(mdl, ppScnObjBuf, ppScnObjBuf + maxScnObj, maxScnObj);

        pGroup = new (pBuffer) ScnGroupEx(pAllocator, pGather, reinterpret_cast<ScnObj**>(pBuffer + sizeof(ScnGroupEx)),
                                          maxChildren);
    }

    return pGroup;
}

void ScnGroupEx::SetResMdl(ResMdl mdl) {
    mpGather->SetResMdl(mdl);
}

void ScnGroupEx::G3dProc(u32 task, u32 param, void* pInfo) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
    case G3DPROC_GATHER_SCNOBJ: {
        IScnObjGather* pCollection = static_cast<IScnObjGather*>(pInfo);
        pCollection->Add(this, !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA),
                         !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU));
        mpGather->Clear();

        ScnGroupExGatherSelector selector(pCollection, mpGather);
        for (u32 i = 0; i < Size(); i++) {
            (*this)[i]->G3dProc(task, param, &selector);
        }
        break;
    }

    case G3DPROC_ZSORT: {
        switch (param) {
        case 0: {
            mpGather->ZSort();
            break;
        }
        case 1: {
            mpGather->Sort();
            break;
        }
        case 2: {
            const ScnObjSortFuncs* pFuncs = static_cast<ScnObjSortInfo*>(pInfo)->pFuncs;
            mpGather->Sort(pFuncs->opa, pFuncs->xlu);
            break;
        }
        }

        DefG3dProcScnGroup(task, param, pInfo);
        break;
    }

    case G3DPROC_DRAW_OPA: {
        CheckCallback_DRAW_OPA(CALLBACK_TIMING_A, param, pInfo);
        mpGather->DrawOpa(static_cast<ResMdlDrawMode*>(pInfo));
        CheckCallback_DRAW_OPA(CALLBACK_TIMING_C, param, pInfo);
        break;
    }

    case G3DPROC_DRAW_XLU: {
        CheckCallback_DRAW_XLU(CALLBACK_TIMING_A, param, pInfo);
        mpGather->DrawXlu(static_cast<ResMdlDrawMode*>(pInfo));
        CheckCallback_DRAW_XLU(CALLBACK_TIMING_C, param, pInfo);
        break;
    }

    default: {
        DefG3dProcScnGroup(task, param, pInfo);
        break;
    }
    }
}

ScnGroupEx::~ScnGroupEx() {}

} // namespace g3d
} // namespace nw4r
