#pragma once

#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/math/math_types.h>
#include <types.h>

namespace nw4r {
namespace g3d {

// Declarations soModelModuleImpl's calc-world callbacks need (the anim result and the world matrix manipulator).
class ChrAnmResult {
public:
    void SetScale(const math::VEC3* pScale);
    void SetRotateDeg(const math::VEC3* pRotate);
    void GetRotateDeg(math::VEC3* pRotate) const;
    void SetTranslate(const math::VEC3* pTranslate);
    void GetTranslate(math::VEC3* pTranslate) const;
    void SetRotTrans(const math::MTX34* pRotTrans);
    void GetRotTrans(math::MTX34* pRotTrans) const;
#ifdef NW4R_G3D_CHR_ANM_RESULT_FIELDS
    // The result record itself (nw4r layout), for units that keep one on the stack (the motion module).
    u32 flags;       // 0x0
    math::VEC3 s;    // 0x4
    math::VEC3 rawR; // 0x10
    math::MTX34 rt;  // 0x1C
#endif
};

class WorldMtxManip {
public:
    void SetScale(f32 x, f32 y, f32 z);

    math::MTX34* m_mtx; // 0x0
#ifdef NW4R_G3D_CALC_WORLD_MAKERS
    // The rest of the record (nw4r layout), for the unit that makes one on the stack.
    math::VEC3* m_scale; // 0x4
    u32* m_attrib;       // 0x8

    WorldMtxManip(math::MTX34* mtx, math::VEC3* scale, u32* attrib) : m_mtx(mtx), m_scale(scale), m_attrib(attrib) {}
#endif
};
class ICalcWorldCallback;

class FuncObjCalcWorld {
public:
#ifdef NW4R_G3D_CALC_WORLD_MAKERS
    enum { TIMING_A = 1, TIMING_B = 2, TIMING_C = 4 };
    FuncObjCalcWorld(ICalcWorldCallback* callback, u32 timing, u32 nodeId)
        : mpCallback(callback), mTiming(timing), mNodeID(nodeId) {}
    inline void CheckCallbackA(u32 nodeId, ChrAnmResult* pResult, ResMdl mdl);
    inline void CheckCallbackB(u32 nodeId, math::MTX34* mtx, math::VEC3* scale, u32* attrib, ResMdl mdl);
    inline void CheckCallbackC(math::MTX34* pMtxArray, ResMdl mdl);
#endif
    u16 GetCallbackNodeID() const { return mNodeID; }
    void SetCallbackNodeID(u16 id) { mNodeID = id; }

    ICalcWorldCallback* mpCallback; // 0x0
    u8 mTiming;                     // 0x4
    u8 mDeleteOption;               // 0x5
    u16 mNodeID;                    // 0x6
};

class ICalcWorldCallback {
public:
    virtual ~ICalcWorldCallback() { }
    virtual void ExecCallbackA(ChrAnmResult* pResult, ResMdl mdl, FuncObjCalcWorld* pFuncObj) = 0;
    virtual void ExecCallbackB(WorldMtxManip* pManip, ResMdl mdl, FuncObjCalcWorld* pFuncObj) { }
    virtual void ExecCallbackC(math::MTX34* pMtxArray, ResMdl mdl, FuncObjCalcWorld* pFuncObj) { }
};

#ifdef NW4R_G3D_CALC_WORLD_MAKERS
inline void FuncObjCalcWorld::CheckCallbackA(u32 nodeId, ChrAnmResult* pResult, ResMdl mdl) {
    if (nodeId == mNodeID && (mTiming & TIMING_A)) {
        mpCallback->ExecCallbackA(pResult, mdl, this);
    }
}

inline void FuncObjCalcWorld::CheckCallbackB(u32 nodeId, math::MTX34* mtx, math::VEC3* scale, u32* attrib, ResMdl mdl) {
    if (nodeId == mNodeID && (mTiming & TIMING_B)) {
        WorldMtxManip manip(mtx, scale, attrib);
        mpCallback->ExecCallbackB(&manip, mdl, this);
    }
}

inline void FuncObjCalcWorld::CheckCallbackC(math::MTX34* pMtxArray, ResMdl mdl) {
    if (mTiming & TIMING_C) {
        mpCallback->ExecCallbackC(pMtxArray, mdl, this);
    }
}
#endif

} // namespace g3d
} // namespace nw4r
