#include <types.h>
#include <revolution/GX/GXGeometry.h>
#include <revolution/GX/GXVert.h>
#include <nw4r/ef.h>
#include <nw4r/math.h>

#include <revolution/GX.h>

namespace nw4r {
namespace ef {

DrawDirectionalStrategy::DrawDirectionalStrategy() {}

static void DrawQuad(const math::MTX34& rMtx, const math::_VEC3* pPosArray,
                     bool texCoord) {

    math::VEC3 p0, p1, p2, p3;

    math::VEC3Transform(&p0, &rMtx,
                        static_cast<const math::VEC3*>(&pPosArray[0]));
    math::VEC3Transform(&p1, &rMtx,
                        static_cast<const math::VEC3*>(&pPosArray[1]));
    math::VEC3Transform(&p2, &rMtx,
                        static_cast<const math::VEC3*>(&pPosArray[2]));
    math::VEC3Transform(&p3, &rMtx,
                        static_cast<const math::VEC3*>(&pPosArray[3]));

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition(p0);
        if (texCoord) {
            GXTexCoord1x8(0);
        }

        GXPosition(p1);
        if (texCoord) {
            GXTexCoord1x8(1);
        }

        GXPosition(p2);
        if (texCoord) {
            GXTexCoord1x8(2);
        }

        GXPosition(p3);
        if (texCoord) {
            GXTexCoord1x8(3);
        }
    }
    GXEnd();
}

static void DrawQuad(const math::VEC3& rP, const math::VEC3& rD1,
                     const math::VEC3& rD2, int flags) {

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition(rP - rD1);
        if (flags != 0) {
            GXTexCoord1x8(0);
        }

        GXPosition(rP - rD2);
        if (flags != 0) {
            GXTexCoord1x8(1);
        }

        GXPosition(rP + rD1);
        if (flags != 0) {
            GXTexCoord1x8(2);
        }

        GXPosition(rP + rD2);
        if (flags != 0) {
            GXTexCoord1x8(3);
        }
    }
    GXEnd();
}

void DrawDirectionalStrategy::Draw(const DrawInfo& rInfo,
                                   ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    InitTexture(rSetting);
    InitTev(rSetting, rInfo);
    InitColor(pManager, rSetting, rInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, TRUE, TRUE);

    // BYTES: function-local table; a file-scope name would show up as a named reloc.
    static u8 texcoord[] = {0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x01};
    GXSetArray(GX_VA_TEX0, texcoord, 2);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);

    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);

    GXSetCurrentMtx(GX_PNMTX0);

    if ((pManager->mResource->GetEmitterDrawSetting()->typeOption2 & 3) != 1) {
        DrawDirectional(rInfo, pManager);
    } else {
        DrawDirectionalBillboard(rInfo, pManager);
    }
}

void DrawDirectionalStrategy::InitGraphics(const DrawInfo& rInfo,
                                           ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    InitTexture(rSetting);
    InitTev(rSetting, rInfo);
    InitColor(pManager, rSetting, rInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, TRUE, TRUE);

    // BYTES: function-local table; a file-scope name would show up as a named reloc.
    static u8 texcoord[] = {0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x01};
    GXSetArray(GX_VA_TEX0, texcoord, 2);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);

    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);

    GXSetCurrentMtx(GX_PNMTX0);
}

// BYTES: explicitly inline. The original inlines this into DrawDirectional and keeps an out-of-line copy for
// DrawDirectionalBillboard; the auto-inliner refuses a function this size, which also changes what else is inlined.
// HYPOTHESIS: axis 0/1/2 rotate about X/Y/Z only, 3 (and anything else) uses all three angles.
static inline math::MTX34 CalcRotate(Particle* pParticle, u8 axis) {
    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);

    f32 sx = 0.0f, cx = 1.0f;
    f32 sy = 0.0f, cy = 1.0f;
    f32 sz = 0.0f, cz = 1.0f;

    switch (axis) {
    case 0: {
        if (rot.x != 0.0f) {
            math::SinCosRad(&sx, &cx, -rot.x);
        }

        // clang-format off
        return math::MTX34(
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f,   cx,  -sx, 0.0f,
            0.0f,   sx,   cx, 0.0f);
        // clang-format on
    }
    case 1: {
        if (rot.y != 0.0f) {
            math::SinCosRad(&sy, &cy, -rot.y);
        }

        // clang-format off
        return math::MTX34(
              cy, 0.0f,   sy, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
             -sy, 0.0f,   cy, 0.0f);
        // clang-format on
    }
    case 2: {
        if (rot.z != 0.0f) {
            math::SinCosRad(&sz, &cz, -rot.z);
        }

        // clang-format off
        return math::MTX34(
              cz,  -sz, 0.0f, 0.0f,
              sz,   cz, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f);
        // clang-format on
    }
    case 3:
    default: {
        if (rot.x) {
            math::SinCosRad(&sx, &cx, -rot.x);
        }
        if (rot.y) {
            math::SinCosRad(&sy, &cy, -rot.y);
        }
        if (rot.z) {
            math::SinCosRad(&sz, &cz, -rot.z);
        }

        f32 sx_sy = sx * sy;
        f32 cx_sy = cx * sy;

        // clang-format off
        return math::MTX34(
            cy * cz,  sx_sy * cz - cx * sz,  cx_sy * cz + sx * sz,  0.0f,
            cy * sz,  sx_sy * sz + cx * cz,  cx_sy * sz - sx * cz,  0.0f,
                -sy,               cy * sx,               cx * cy,  0.0f);
        // clang-format on
    }
    }
}

static math::MTX34 CalcLocalTransform(u8 flag, f32 px, f32 py, f32 sx, f32 sy,
                                      f32 stretch, const math::MTX34& rRot) {
    switch (flag) {
    case 0: {
        f32 sx_px = sx * px;
        f32 sy_st = sy * stretch;
        f32 sy_py = sy * (py + stretch - 1.0f);

        // clang-format off
        return math::MTX34(
            rRot._00 * sx,  rRot._01 * sy_st,  rRot._02 * sx,  px + (-rRot._00 * sx_px - rRot._01 * sy_py),
            rRot._10 * sx,  rRot._11 * sy_st,  rRot._12 * sx,  py + (-rRot._10 * sx_px - rRot._11 * sy_py),
            rRot._20 * sx,  rRot._21 * sy_st,  rRot._22 * sx,  -rRot._20 * sx_px - rRot._21 * sy_py);
        // clang-format on
    }
    case 1:
    default: {
        f32 sx_px = sx * px;
        f32 sy_py = sy * py;

        // clang-format off
        return math::MTX34(
            rRot._00 * sx,  rRot._02 * sy,  rRot._01 * sx,  px + (-rRot._00 * sx_px - rRot._02 * sy_py),
            rRot._10 * sx,  rRot._12 * sy,  rRot._11 * sx,  -rRot._10 * sx_px - rRot._12 * sy_py,
            rRot._20 * sx,  rRot._22 * sy,  rRot._21 * sx,  -rRot._20 * sx_px - rRot._22 * sy_py - py);
        // clang-format on
    }
    }
}

void DrawDirectionalStrategy::DrawDirectional(const DrawInfo& rInfo,
                                              ParticleManager* pManager) {

    // clang-format off
    // MATCH-ONLY: the explicit alignment switches the front-end optimizer off for
    // this function, as in the original; which object really carries it is unknown.
    static const math::_VEC3 quadP[4] ALIGN(4) = {
        -1.0f, -1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f, 0.0f,
         1.0f, -1.0f, 0.0f
    };
    static const math::_VEC3 quadPX[4] = {
        0.0f, -1.0f,  1.0f,
        0.0f,  1.0f,  1.0f,
        0.0f,  1.0f, -1.0f,
        0.0f, -1.0f, -1.0f
    };
    // clang-format on

    InitGraphics(rInfo, pManager);

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    AheadContext ctx(*rInfo.GetViewMtx(), pManager);
    CalcAheadFunc pCalcAhead = GetCalcAheadFunc(pManager);

    math::MTX34 glbMtx;
    math::MTX34 posMtx;
    math::MTX34 emMtx;
    math::MTX34 invMtx;

    pManager->CalcGlobalMtx(&glbMtx);
    math::MTX34Mult(&posMtx, rInfo.GetViewMtx(), &glbMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);

    pManager->mManagerEM->CalcGlobalMtx(&emMtx);
    math::MTX34Inv(&invMtx, &glbMtx);
    math::MTX34Mult(&emMtx, &invMtx, &emMtx);

    // The emitter's Y column resets particles whose stored axis is flagged
    // (x > 1); the normalized Z column replaces a degenerate cross product.
    math::VEC3 dfltY;
    math::VEC3 dfltZ;
    dfltY = math::VEC3(emMtx._01, emMtx._11, emMtx._21);
    dfltZ = math::VEC3(emMtx._02, emMtx._12, emMtx._22);
    Normalize(&dfltZ);

    Particle* pYoung = GetYoungestParticle(pManager);
    while (pYoung != NULL && pYoung->mPrevAxis.x > 1.0f) {
        pYoung->mPrevAxis = dfltY;
        pYoung = GetElderParticle(pManager, pYoung);
    }

    f32 px = rSetting.pivotX / 100.0f;
    f32 py = rSetting.pivotY / 100.0f;

    GetFirstDrawParticleFunc pGetFirstFunc = GetGetFirstDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc pGetNextFunc = GetGetNextDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = true;

    for (Particle* pIt = pGetFirstFunc(pManager); pIt != NULL;
         pIt = pGetNextFunc(pManager, pIt)) {

        f32 sx = pIt->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pIt->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 stretch = 1.0f;
        if (rSetting.typeOption0 != 0) {
            math::VEC3 move;
            pIt->GetMoveDir(&move);
            stretch += 0.5f * math::FSqrt(math::VEC3Dot(&move, &move)) / sy;
        }

        SetupGP(pIt, rSetting, rInfo, first, false);
        first = false;

        math::MTX34 rotMtx = CalcRotate(pIt, rSetting.typeAxis);
        math::MTX34 locMtx = CalcLocalTransform(rSetting.typeOption1, px, py,
                                                sx, sy, stretch, rotMtx);

        math::VEC3 axisX;
        math::VEC3 axisY;
        math::VEC3 axisZ;

        pCalcAhead(&axisY, &ctx, pIt);

        math::VEC3Cross(&axisZ, &pIt->mPrevAxis, &axisY);
        if (!Normalize(&axisZ)) {
            axisZ = dfltZ;
        }

        math::VEC3Cross(&axisX, &axisY, &axisZ);
        pIt->mPrevAxis = axisX;

        math::VEC3 pos = pIt->mParameter.mPosition;

        math::MTX34 frameMtx(
            axisX.x, axisY.x, axisZ.x, pos.x,
            axisX.y, axisY.y, axisZ.y, pos.y,
            axisX.z, axisY.z, axisZ.z, pos.z);

        math::MTX34 outMtx;
        math::MTX34Mult(&outMtx, &frameMtx, &locMtx);

        DrawQuad(outMtx, quadP, mNumTexmap > 0);

        if (rSetting.typeOption == EmitterDrawSetting::TYPE_CMN_CROSS) {
            DrawQuad(outMtx, quadPX, mNumTexmap > 0);
        }
    }
}

void DrawDirectionalStrategy::DrawDirectionalBillboard(const DrawInfo& rInfo,
                                                       ParticleManager* pManager) {

    InitGraphics(rInfo, pManager);

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    AheadContext ctx(*rInfo.GetViewMtx(), pManager);
    CalcAheadFunc pCalcAhead = GetCalcAheadFunc(pManager);

    math::MTX34 posMtx;
    math::MTX34 glbMtx;

    pManager->CalcGlobalMtx(&glbMtx);
    math::MTX34Mult(&posMtx, rInfo.GetViewMtx(), &glbMtx);
    GXLoadPosMtxImm(mIdentityMtx, GX_PNMTX0);

    f32 vx = math::FSqrt(posMtx._00 * posMtx._00 + posMtx._10 * posMtx._10 +
                         posMtx._20 * posMtx._20);
    f32 vy = math::FSqrt(posMtx._01 * posMtx._01 + posMtx._11 * posMtx._11 +
                         posMtx._21 * posMtx._21);
    f32 vz = math::FSqrt(posMtx._02 * posMtx._02 + posMtx._12 * posMtx._12 +
                         posMtx._22 * posMtx._22);

    // Particles whose stored axis is flagged (x > 1) are reset, youngest first.
    Particle* pYoung = GetYoungestParticle(pManager);
    while (pYoung != NULL && pYoung->mPrevAxis.x > 1.0f) {
        pYoung->mPrevAxis = mZeroVec;
        pYoung = GetElderParticle(pManager, pYoung);
    }

    f32 px = rSetting.pivotX / 100.0f;
    f32 py = rSetting.pivotY / 100.0f;

    GetFirstDrawParticleFunc pGetFirstFunc = GetGetFirstDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc pGetNextFunc = GetGetNextDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = true;

    for (Particle* pIt = pGetFirstFunc(pManager); pIt != NULL;
         pIt = pGetNextFunc(pManager, pIt)) {

        f32 sx = pIt->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pIt->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 stretch = 1.0f;
        if (rSetting.typeOption0 != 0) {
            math::VEC3 move;
            pIt->GetMoveDir(&move);
            stretch += 0.5f * math::FSqrt(math::VEC3Dot(&move, &move)) / sy;
        }

        SetupGP(pIt, rSetting, rInfo, first, false);
        first = false;

        math::MTX34 rotMtx = CalcRotate(pIt, rSetting.typeAxis);
        math::MTX34 locMtx = CalcLocalTransform(rSetting.typeOption1, px, py,
                                                sx, sy, stretch, rotMtx);

        math::VEC3 perp;
        math::VEC3 axisY;
        math::VEC3 dir2;
        math::VEC3 axis;

        pCalcAhead(&axis, &ctx, pIt);
        math::VEC3TransformNormal(&axis, &posMtx, &axis);

        axisY = axis;
        Normalize(&axisY);

        perp = math::VEC3(axis.y, -axis.x, 0.0f);
        if (Normalize(&perp)) {
            // HYPOTHESIS: the cross product with a normalized perp is inlined here.
            dir2 = math::VEC3(-axis.x * axis.z, -axis.y * axis.z,
                              axis.x * axis.x + axis.y * axis.y);
        } else {
            math::VEC3Cross(&perp, &axis, &pIt->mPrevAxis);
            if (!Normalize(&perp)) {
                perp = mXUnitVec;
            }
            math::VEC3Cross(&dir2, &perp, &axis);
        }

        Normalize(&dir2);
        pIt->mPrevAxis = dir2;

        math::VEC3 pos;
        math::VEC3Transform(&pos, &posMtx, &pIt->mParameter.mPosition);

        math::MTX34 billboardMtx(
            vx * perp.x, vy * axisY.x, vz * dir2.x, pos.x,
            vx * perp.y, vy * axisY.y, vz * dir2.y, pos.y,
            vx * perp.z, vy * axisY.z, vz * dir2.z, pos.z);

        math::MTX34 mtx;
        math::MTX34Mult(&mtx, &billboardMtx, &locMtx);

        math::VEC3 center(mtx._03, mtx._13, mtx._23);

        math::VEC3 dA(mtx._00 + mtx._01, mtx._10 + mtx._11, mtx._20 + mtx._21);
        math::VEC3 dB(mtx._00 - mtx._01, mtx._10 - mtx._11, mtx._20 - mtx._21);
        DrawQuad(center, dA, dB, mNumTexmap != 0);

        if (rSetting.typeOption == EmitterDrawSetting::TYPE_CMN_CROSS) {
            math::VEC3 dC(mtx._01 + mtx._02, mtx._11 + mtx._12,
                          mtx._21 + mtx._22);
            math::VEC3 dD(mtx._01 - mtx._02, mtx._11 - mtx._12,
                          mtx._21 - mtx._22);
            DrawQuad(center, dC, dD, mNumTexmap != 0);
        }
    }
}

DrawStrategyImpl::CalcAheadFunc
DrawDirectionalStrategy::GetCalcAheadFunc(ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    switch (rSetting.typeDir) {
    case EmitterDrawSetting::AHEAD_BB_SPEED: {
        return CalcAhead_Speed;
    }

    case EmitterDrawSetting::AHEAD_BB_EMITTER_CENTER: {
        return CalcAhead_EmitterCenter;
    }

    case EmitterDrawSetting::AHEAD_BB_EMITTER_DESIGN: {
        return CalcAhead_EmitterDesign;
    }

    case EmitterDrawSetting::AHEAD_BB_PARTICLE: {
        return CalcAhead_Particle;
    }

    case EmitterDrawSetting::DIR_NO_DESIGN: {
        return CalcAhead_NoDesign;
    }

    case EmitterDrawSetting::AHEAD_BB_PARTICLE_BOTH: {
        return CalcAhead_ParticleBoth;
    }

    case 6:
    default: {
        return CalcAhead_Speed;
    }
    }
}

} // namespace ef
} // namespace nw4r

// TODO: clean up, give variables real names
namespace jj_8017842C {

extern "C" {
void PSMTXMultVec(void*, void*, void*);

// TODO: clean up, give variables real names
void fn_8017842C(void* arg0, void* arg1, s32 arg2) {
    f32 v0[3], v1[3], v2[3], v3[3];

    PSMTXMultVec(arg0, arg1, v0);
    PSMTXMultVec(arg0, (u8*)arg1 + 0xC, v1);
    PSMTXMultVec(arg0, (u8*)arg1 + 0x18, v2);
    PSMTXMultVec(arg0, (u8*)arg1 + 0x24, v3);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        f32 z0 = v0[2];
        f32 y0 = v0[1];
        f32 x0 = v0[0];
        GXPosition3f32(x0, y0, z0);
    }
    if (arg2 != 0) {
        GXPosition1x8(0);
    }
    {
        f32 z1 = v1[2];
        f32 y1 = v1[1];
        f32 x1 = v1[0];
        GXPosition3f32(x1, y1, z1);
    }
    if (arg2 != 0) {
        GXPosition1x8(1);
    }
    {
        f32 z2 = v2[2];
        f32 y2 = v2[1];
        f32 x2 = v2[0];
        GXPosition3f32(x2, y2, z2);
    }
    if (arg2 != 0) {
        GXPosition1x8(2);
    }
    {
        f32 z3 = v3[2];
        f32 y3 = v3[1];
        f32 x3 = v3[0];
        GXPosition3f32(x3, y3, z3);
    }
    if (arg2 != 0) {
        GXPosition1x8(3);
    }
}
}
}

