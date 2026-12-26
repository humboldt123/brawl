#include <types.h>
// nw4r ef_drawstripestrategy.cpp (main.dol 0x8017B400-0x8017E24C).
#define NW4R_EF_DRAWSTRIPE_USE_ACTIVE_COUNT
#include <nw4r/ef.h>
#undef NW4R_EF_DRAWSTRIPE_USE_ACTIVE_COUNT

namespace nw4r {
namespace ef {

DrawStripeStrategy::DrawStripeStrategy() {}

// BYTES: the original calls the header helpers (GetEmitterDrawSetting,
// GetNumDrawParticle, GXEnd) out of line inside DrawStripe.
#pragma dont_inline on
void DrawStripeStrategy::DrawStripe(AheadContextStripe* pContext, int param,
                                    const math::VEC3& rAxisA,
                                    const math::VEC3& rAxisB) {

    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead = reinterpret_cast<CalcAheadFuncStripe>(GetCalcAheadFunc(pManager));

    u16 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    int count = GetNumDrawParticle(pManager);

    f32 pivot = rSetting.pivotX * 0.01f;

    u8 assist = rSetting.typeOption2 & 7;
    bool isCross = (assist == EmitterDrawSetting::ASSIST_ST_CROSS);
    bool isBillboard = (assist == EmitterDrawSetting::ASSIST_ST_BILLBOARD);

    if (isCross || isBillboard) {
        count++;
    }

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, count * 2);

    // BYTES: switch, not if: the original's compare tree tests 0x40 and 0. Same spelling as the exact
    // DrawStripeTube_ConnectNone in this file and the smooth-stripe strategy.
    f32 step;
    switch (GetStripeTexmapType(rSetting)) {
    case 0:
    default:
        step = 1.0f / (f32)(count - 1);
        break;
    case 0x40:
        step = 1.0f;
        break;
    }

    int index;
    int inc;
    // BYTES: the original's compare tree tests 1 and 0 here, so case 1 shares the default arm.
    switch (rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER) {
    case 0:
        index = 0;
        inc = 1;
        break;
    case 1:
    default:
        index = count - 1;
        inc = -1;
        break;
    }

    if (isBillboard && drawOrder == 0) {
        DrawParticle(pContext, param, NULL, pCalcAhead,
                     pContext->mCommon.mEmitterCenter, rAxisA, rAxisB, pivot,
                     step * index);
        index += inc;
    }

    for (Particle* pIt = pGetFirst(pManager); pIt != NULL;
         pIt = pGetNext(pManager, pIt), index += inc) {

        DrawParticle(pContext, param, pIt, pCalcAhead,
                     pIt->mParameter.mPosition, rAxisA, rAxisB, pivot,
                     step * index);
    }

    if (isCross) {
        Particle* pFirst = pGetFirst(pManager);
        DrawParticle(pContext, param, pFirst, pCalcAhead,
                     pFirst->mParameter.mPosition, rAxisA, rAxisB, pivot,
                     step * index);
    }

    if (isBillboard && drawOrder != 0) {
        DrawParticle(pContext, param, NULL, pCalcAhead,
                     pContext->mCommon.mEmitterCenter, rAxisA, rAxisB, pivot,
                     step * index);
    }

    GXEnd();
}

#pragma dont_inline reset

int DrawStripeStrategy::GetStripeTexmapType(
    const EmitterDrawSetting& rSetting) const {
    return rSetting.typeOption2 & 0xC0;
}

static inline bool NormalizeBySqMag(math::VEC3* pVec, f32 sqMag) {
    if (sqMag < std::numeric_limits<f32>::epsilon()) {
        return false;
    }
    f32 mag = math::FSqrt(sqMag);
    *pVec *= 1.0f / mag;
    return true;
}

void DrawStripeStrategy::CalcVertexTube(VertexTube* pVertex,
                                        AheadContextStripe* pContext,
                                        int param, Particle* pParticle,
                                        CalcAheadFuncStripe pCalcAhead,
                                        f32 pivotX, f32 pivotY, f32 t) {
    f32 sx, sy;
    f32 sqMag;
    math::VEC3 axisY;
    math::VEC3 rot;
    math::VEC3 center;
    math::VEC3 axisZ;
    math::VEC3 axisX;

    pCalcAhead(&axisY, pContext, pParticle);
    math::VEC3* pAxisY = &axisY;

    if (!(param & 2)) {
        math::VEC3Cross(&axisX, pAxisY, &pParticle->mPrevAxis);
    } else {
        math::VEC3Cross(&axisX, pAxisY, &pContext->mScreenAxisZ);
    }

    // HYPOTHESIS: DrawStrategyImpl::Normalize split in two; the register
    // allocation only matches with a function-scope sqMag.
    sqMag = math::VEC3Dot(&axisX, &axisX);
    if (!NormalizeBySqMag(&axisX, sqMag)) {
        axisX = pContext->mEmitterAxisX;
    }

    math::VEC3Cross(&axisZ, &axisX, pAxisY);
    sqMag = math::VEC3Dot(&axisZ, &axisZ);
    NormalizeBySqMag(&axisZ, sqMag);

    pParticle->mPrevAxis = axisZ;

    const math::VEC3& rPos = pParticle->mParameter.mPosition;
    f32 b23 = rPos.z, b22 = axisZ.z, b21 = axisY.z, b20 = axisX.z;
    f32 b13 = rPos.y, b12 = axisZ.y, b11 = axisY.y, b10 = axisX.y;
    f32 b03 = rPos.x, b02 = axisZ.x, b01 = axisY.x, b00 = axisX.x;
    math::MTX34 base(b00, b01, b02, b03,
                     b10, b11, b12, b13,
                     b20, b21, b22, b23);

    pParticle->Draw_GetRotate(&rot);

    sx = pParticle->Draw_GetSizeX();
    sy = pParticle->Draw_GetSizeY();

    f32 s, c;
    math::SinCosRad(&s, &c, rot.y);

    math::MTX34 local(c * sx, 0.0f, -s * sy,
                      pivotX - pivotX * (c * sx) + pivotY * (s * sy),
                      0.0f, 1.0f, 0.0f, 0.0f,
                      s * sx, 0.0f, c * sy,
                      pivotY - pivotX * (s * sx) - pivotY * (c * sy));

    math::MTX34 mtx;
    math::MTX34Mult(&mtx, &base, &local);

    f32 cx, cy, cz;
    cz = mtx._23;
    cy = mtx._13;
    cx = mtx._03;
    center.y = cy;
    center.x = cx;
    center.z = cz;
    pVertex->mCenter = center;

    math::VEC3TransformNormal(&pVertex->mX, &mtx, &DrawStrategyImpl::GetXUnitVec());
    math::VEC3TransformNormal(&pVertex->mZ, &mtx, &DrawStrategyImpl::GetZUnitVec());

    pVertex->mTexCoord = t;
}

static inline void SendTubePosition(const DrawStripeStrategy::VertexTube& rVertex, f32 sin, f32 cos) {
    GXPosition(rVertex.mX * cos + rVertex.mZ * sin + rVertex.mCenter);
}

// Sends one tube vertex: a point of the cross section's ellipse, and its texture coordinate if there is one.
static inline void SendTubeVertex(const DrawStripeStrategy::VertexTube& rVertex, f32 sin, f32 cos, int param,
                                  f32 step, int i) {
    SendTubePosition(rVertex, sin, cos);
    if (param & 1) {
        GXTexCoord2f32(step * i, rVertex.mTexCoord);
    }
}

void DrawStripeStrategy::DrawTubeSegment(const VertexTube& rPrev, const VertexTube& rCur, int param, int option,
                                         const Trigonometric* pTrigonometric) {
    f32 step = 1.0f / (f32)option;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, option * 2 + 2);

    if (param & 4) {
        for (int i = 0; i <= option; pTrigonometric++, i++) {
            f32 sin = pTrigonometric->mSin;
            f32 cos = pTrigonometric->mCos;
            SendTubeVertex(rPrev, sin, cos, param, step, i);
            SendTubeVertex(rCur, sin, cos, param, step, i);
        }
    } else {
        for (int i = 0; i <= option; pTrigonometric++, i++) {
            f32 sin = pTrigonometric->mSin;
            f32 cos = pTrigonometric->mCos;
            SendTubeVertex(rCur, sin, cos, param, step, i);
            SendTubeVertex(rPrev, sin, cos, param, step, i);
        }
    }
}

void DrawStripeStrategy::DrawStripeTube_ConnectNone(AheadContextStripe* pContext, int param) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting = *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead = (CalcAheadFuncStripe)GetCalcAheadFunc(pManager);

    u16 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    f32 pivotX = rSetting.pivotX * 0.01f;
    f32 pivotY = rSetting.pivotY * 0.01f;

    int count = pManager->mActivityList.mNumActive;

    f32 step;
    switch (GetStripeTexmapType(rSetting)) {
    case 0:
    default:
        step = 1.0f / (f32)(count - 1);
        break;
    case 0x40:
        step = 1.0f;
        break;
    }

    int index = 0;
    int inc = 1;
    if (drawOrder != 0) {
        index = count - 1;
        inc = -1;
    }

    Particle* pParticle = pGetFirst(pManager);
    VertexTube cur;
    CalcVertexTube(&cur, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
    index += inc;
    pParticle = pGetNext(pManager, pParticle);

    while (pParticle != NULL) {
        VertexTube prev = cur;
        CalcVertexTube(&cur, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
        DrawTubeSegment(prev, cur, param, rSetting.typeOption0, pContext->mTrigonometric);
        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }
}

void DrawStripeStrategy::DrawStripeTube_ConnectRing(AheadContextStripe* pContext, int param) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting = *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead = (CalcAheadFuncStripe)GetCalcAheadFunc(pManager);

    u16 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    f32 pivotX = rSetting.pivotX * 0.01f;
    f32 pivotY = rSetting.pivotY * 0.01f;

    int count = pManager->mActivityList.mNumActive;

    f32 step;
    switch (GetStripeTexmapType(rSetting)) {
    case 0:
    default:
        step = 1.0f / (f32)count;
        break;
    case 0x40:
        step = 1.0f;
        break;
    }

    int index = 0;
    int inc = 1;
    if (drawOrder != 0) {
        index = count;
        inc = -1;
    }

    Particle* pParticle = pGetFirst(pManager);
    VertexTube cur;
    VertexTube prev;
    VertexTube first;
    CalcVertexTube(&first, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
    index += inc;
    cur = first;
    pParticle = pGetNext(pManager, pParticle);

    while (pParticle != NULL) {
        prev = cur;
        CalcVertexTube(&cur, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
        DrawTubeSegment(prev, cur, param, rSetting.typeOption0, pContext->mTrigonometric);
        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }

    first.mTexCoord = step * index;
    DrawTubeSegment(cur, first, param, rSetting.typeOption0, pContext->mTrigonometric);
}

void DrawStripeStrategy::DrawStripeTube_ConnectEmitter(AheadContextStripe* pContext, int param) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting = *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead = (CalcAheadFuncStripe)GetCalcAheadFunc(pManager);

    u16 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    f32 pivotX = rSetting.pivotX * 0.01f;
    f32 pivotY = rSetting.pivotY * 0.01f;

    int count = pManager->mActivityList.mNumActive;

    f32 step;
    switch (GetStripeTexmapType(rSetting)) {
    case 0:
    default:
        step = 1.0f / (f32)count;
        break;
    case 0x40:
        step = 1.0f;
        break;
    }

    int index = 0;
    int inc = 1;
    if (drawOrder != 0) {
        index = count;
        inc = -1;
    }

    Particle* pParticle = pGetFirst(pManager);
    VertexTube cur;
    VertexTube prev;
    CalcVertexTube(&prev, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
    index += inc;

    cur = prev;
    cur.mTexCoord = step * index;
    prev.mCenter += pContext->mCommon.mEmitterCenter - GetYoungestDrawParticle(pManager)->mParameter.mPosition;
    index += inc;
    DrawTubeSegment(prev, cur, param, rSetting.typeOption0, pContext->mTrigonometric);
    pParticle = pGetNext(pManager, pParticle);

    while (pParticle != NULL) {
        prev = cur;
        CalcVertexTube(&cur, pContext, param, pParticle, pCalcAhead, pivotX, pivotY, step * index);
        DrawTubeSegment(prev, cur, param, rSetting.typeOption0, pContext->mTrigonometric);
        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }
}

void DrawStripeStrategy::DrawStripeTube(AheadContextStripe* pContext, int param) {
    const EmitterDrawSetting& rSetting =
        *pContext->mCommon.mParticleManager->mResource->GetEmitterDrawSetting();
    int numDiv = rSetting.typeOption0;

    if (numDiv < 3) {
        return;
    }

    Trigonometric* pIt;
    Trigonometric* pTable = static_cast<Trigonometric*>(__alloca((numDiv + 1) * sizeof(Trigonometric)));
    if (pTable == NULL) {
        return;
    }

    f32 step = 360.0f / (f32)numDiv;
    pTable[0].mCos = 1.0f;
    pTable[0].mSin = 0.0f;
    pIt = pTable + 1;
    for (int i = 1; i < numDiv; pIt++, i++) {
        math::SinCosDeg(&pIt->mSin, &pIt->mCos, step * i);
    }
    pTable[numDiv].mCos = 1.0f;
    pTable[numDiv].mSin = 0.0f;
    pContext->mTrigonometric = pTable;

    switch (rSetting.typeOption2 & 7) {
    case EmitterDrawSetting::ASSIST_ST_NORMAL:
    default:
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectNone(pContext, param);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectNone(pContext, param);
        break;
    case EmitterDrawSetting::ASSIST_ST_CROSS:
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectRing(pContext, param);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectRing(pContext, param);
        break;
    case EmitterDrawSetting::ASSIST_ST_BILLBOARD:
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectEmitter(pContext, param);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectEmitter(pContext, param);
        break;
    }
}

// Builds the matrix that takes a stripe's cross section to a particle, and keeps the section's axis for the next one.
static inline void CalcParticleMtx(math::MTX34* pMtx, DrawStripeStrategy::AheadContextStripe* pContext, int param,
                                   Particle* pParticle, math::VEC3* pAxisY) {
    f32 sqMag;
    math::VEC3 axisZ;
    math::VEC3 axisX;

    if (!(param & 2)) {
        math::VEC3Cross(&axisX, pAxisY, &pParticle->mPrevAxis);
    } else {
        math::VEC3Cross(&axisX, pAxisY, &pContext->mScreenAxisZ);
    }

    sqMag = math::VEC3Dot(&axisX, &axisX);
    if (!NormalizeBySqMag(&axisX, sqMag)) {
        axisX = pContext->mEmitterAxisX;
    }

    math::VEC3Cross(&axisZ, &axisX, pAxisY);
    sqMag = math::VEC3Dot(&axisZ, &axisZ);
    NormalizeBySqMag(&axisZ, sqMag);

    pParticle->mPrevAxis = axisZ;

    const math::VEC3& rPos = pParticle->mParameter.mPosition;
    f32 b23 = rPos.z, b22 = axisZ.z, b21 = pAxisY->z, b20 = axisX.z;
    f32 b13 = rPos.y, b12 = axisZ.y, b11 = pAxisY->y, b10 = axisX.y;
    f32 b03 = rPos.x, b02 = axisZ.x, b01 = pAxisY->x, b00 = axisX.x;
    pMtx->_01 = b01;
    pMtx->_00 = b00;
    pMtx->_02 = b02;
    pMtx->_03 = b03;
    pMtx->_10 = b10;
    pMtx->_11 = b11;
    pMtx->_12 = b12;
    pMtx->_13 = b13;
    pMtx->_20 = b20;
    pMtx->_21 = b21;
    pMtx->_22 = b22;
    pMtx->_23 = b23;
}

// Keeps a particle's cross-section axis up to date without drawing it.
static inline void UpdateParticleAxis(DrawStripeStrategy::AheadContextStripe* pContext, int param,
                                      Particle* pParticle, math::VEC3* pAxisY) {
    math::MTX34 mtx;
    CalcParticleMtx(&mtx, pContext, param, pParticle, pAxisY);
}

void DrawStripeStrategy::Draw(const DrawInfo& rInfo, ParticleManager* pManager) {
    int count = pManager->mActivityList.mNumActive;
    const EmitterDrawSetting& rSetting = *pManager->mResource->GetEmitterDrawSetting();

    if (count == 0) {
        return;
    }

    AheadContextStripe context(*rInfo.GetViewMtx(), pManager);

    // Particles that have not been drawn yet carry an axis component above 1.
    math::VEC3 initialAxis = GetInitialPrevAxis(rSetting, context);
    for (Particle* pIt = GetYoungestParticle(pManager); pIt != NULL; pIt = GetElderParticle(pManager, pIt)) {
        if (pIt->mPrevAxis.x <= 1.0f) {
            break;
        }
        pIt->mPrevAxis = initialAxis;
    }

    int param = (rSetting.typeOption == EmitterDrawSetting::ASSIST_ST_BILLBOARD ? 2 : 0) | ((rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER) != 0 ? 4 : 0);
    int assist = rSetting.typeOption2 & 7;
    u16 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;

    if ((assist == EmitterDrawSetting::ASSIST_ST_CROSS && count < 3) ||
        (assist == EmitterDrawSetting::ASSIST_ST_NORMAL && count < 2)) {
        // Too few particles for a stripe: only keep their axes up to date.
        CalcAheadFuncStripe pCalcAhead = reinterpret_cast<CalcAheadFuncStripe>(GetCalcAheadFunc(pManager));
        GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
        GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

        for (Particle* pIt = pGetFirst(pManager); pIt != NULL; pIt = pGetNext(pManager, pIt)) {
            math::VEC3 axisY;
            pCalcAhead(&axisY, &context, pIt);
            UpdateParticleAxis(&context, param, pIt, &axisY);
        }
        return;
    }

    const EmitterDrawSetting& rManagerSetting = *pManager->mResource->GetEmitterDrawSetting();
    InitTexture(rManagerSetting);
    InitTev(rManagerSetting, rInfo);
    InitColor(pManager, rManagerSetting, rInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, TRUE, TRUE);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCurrentMtx(GX_PNMTX0);

    param |= mNumTexmap != 0;

    math::MTX34 posMtx;
    math::MTX34Mult(&posMtx, rInfo.GetViewMtx(), &context.mCommon.mParticleManagerMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);

    if (param & 2) {
        math::MTX34 inverse;
        if (math::MTX34Inv(&inverse, &posMtx)) {
            context.mScreenAxisZ = math::VEC3(inverse._02, inverse._12, inverse._22);
        } else {
            context.mScreenAxisZ = math::VEC3(0.0f, 0.0f, 1.0f);
        }
    }

    Particle* pFirst = GetGetFirstDrawParticleFunc(rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER)(pManager);
    SetupGP(pFirst, rSetting, rInfo, true, false);

    switch (rSetting.typeOption) {
    default:
        DrawStripe(&context, param, math::VEC3(1.0f, 0.0f, 0.0f), math::VEC3(-1.0f, 0.0f, 0.0f));
        if (rSetting.typeOption == EmitterDrawSetting::ASSIST_ST_CROSS) {
            DrawStripe(&context, param, math::VEC3(0.0f, 0.0f, -1.0f), math::VEC3(0.0f, 0.0f, 1.0f));
        }
        break;
    case EmitterDrawSetting::ASSIST_ST_TUBE:
        DrawStripeTube(&context, param);
        break;
    }
}

math::VEC3 DrawStripeStrategy::GetInitialPrevAxis(
    const EmitterDrawSetting& rSetting, const AheadContextStripe& rContext) {

    math::VEC3 axis;

    switch (rSetting.typeOption2 & 0x38) {
    case 0x08: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &DrawStrategyImpl::GetXUnitVec());
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }

    case 0x00:
    default: {
        axis = rContext.mCommon.mEmitterAxisY;
        return axis;
    }

    case 0x10: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &DrawStrategyImpl::GetZUnitVec());
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }

    case 0x18: {
        math::VEC3 unit(1.0f, 1.0f, 1.0f);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx, &unit);
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }
    }

    if (!Normalize(&axis)) {
        axis = rContext.mCommon.mEmitterAxisY;
    }

    return axis;
}

DrawStrategyImpl::CalcAheadFunc
DrawStripeStrategy::GetCalcAheadFunc(ParticleManager* pManager) {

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
        return reinterpret_cast<CalcAheadFunc>(CalcAhead_Particle_Stripe);
    }

    case EmitterDrawSetting::AHEAD_CMN_NODESIGN: {
        return CalcAhead_NoDesign;
    }

    case 6: {
        switch (rSetting.typeOption2 & 7) {
        case 1: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Ring);
        }

        case 2: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Origin);
        }

        default: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Stripe);
        }
        }
    }

    default: {
        return CalcAhead_Speed;
    }
    }
}

void DrawStripeStrategy::CalcAhead_Particle_Stripe(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    if (pYounger != NULL) {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pYounger->mParameter.mPosition);
    } else {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pContext->mCommon.mEmitterCenter);
    }

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Stripe(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder =
        GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);

    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);

        if (!Normalize(&elderPos)) {
            elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3 youngerPos(0.0f, 0.0f, 0.0f);

    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);

        if (!Normalize(&youngerPos)) {
            youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Ring(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder = GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    if (pElder == NULL) {
        pElder = GetYoungestDrawParticle(pContext->mCommon.mParticleManager);
    }

    Particle* pYounger = GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    if (pYounger == NULL) {
        pYounger = GetOldestDrawParticle(pContext->mCommon.mParticleManager);
    }

    math::VEC3 elderPos;
    math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);

    if (!Normalize(&elderPos)) {
        elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3 youngerPos;
    math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);

    if (!Normalize(&youngerPos)) {
        youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Origin(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder = GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    Particle* pYounger = GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);

    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
        Normalize(&elderPos);
    }

    math::VEC3 youngerPos;

    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
    } else {
        math::VEC3Sub(&youngerPos, &pContext->mCommon.mEmitterCenter,
                      &pParticle->mParameter.mPosition);
    }
    Normalize(&youngerPos);

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

} // namespace ef
} // namespace nw4r

#include <nw4r/math/math_types.h>
#include <revolution/GX/GXVert.h>
#include <revolution/GX/GXGeometry.h>
// TODO: clean up, give variables real names
namespace jj_8017B7A0 {

using namespace nw4r::math;

extern "C" {
void PSVECCrossProduct(const VEC3*, const VEC3*, VEC3*);
void PSMTXMultVec(const MTX34*, s32, VEC3*);
void PSMTXConcat(const MTX34*, const MTX34*, MTX34*, f32, f32, f32, f32, f32);
f32 FrSqrt__Q24nw4r4mathFf(f32);
f32 SinFIdx__Q24nw4r4mathFf(f32);
f32 CosFIdx__Q24nw4r4mathFf(f32);
extern const f32 lbl_805A303C;
extern const f32 lbl_805A3048;
extern const f32 lbl_805A304C;
extern const f32 lbl_805A3050;
extern const f32 lbl_805A3054;
}

static inline VEC3& divBy(VEC3& v, f32 x) {
    return v *= (lbl_805A303C / x);
}

extern "C" void DrawParticle__Q34nw4r2ef18DrawStripeStrategyFPQ44nw4r2ef18DrawStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef18DrawStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(void* unused, void* a1, u32 flags, void* obj,
                            void (*fn)(VEC3*, void*, void*), const VEC3* vecA,
                            s32 idx1, s32 idx2, f32 farg0, f32 farg1) {
    MTX34 m3, m1, m2;
    VEC3 sp44, pA, pB, sp20, sp14, pos;
    f32 f29;

    if (obj == NULL) {
        void* p = *(void**)a1;
        void* node = *(void**)((u8*)p + 0x3C);
        while (node != NULL && *(s32*)((u8*)node + 0xC) != 1) {
            u16 off = *(u16*)((u8*)p + 0x42);
            node = *(void**)((u8*)node + off);
            while (node != NULL && *(s32*)((u8*)node + 0xC) != 1) {
                node = *(void**)((u8*)node + off);
            }
        }
        obj = node;
    }

    fn(&sp44, a1, obj);
    VEC3* pa = &sp44;
    if (!(flags & 2)) {
        PSVECCrossProduct(pa, (const VEC3*)((u8*)obj + 0xCC), &sp14);
    } else {
        PSVECCrossProduct(pa, (const VEC3*)((u8*)a1 + 0xC8), &sp14);
    }

    s32 ok;
    f29 = VEC3Dot(&sp14, &sp14);
    if (f29 < lbl_805A3048) {
        ok = 0;
    } else {
        f32 t;
        if (f29 <= lbl_805A304C) {
            t = lbl_805A304C;
        } else {
            t = f29 * FrSqrt__Q24nw4r4mathFf(f29);
        }
        divBy(sp14, t);
        ok = 1;
    }
    if (ok == 0) {
        sp14 = *(VEC3*)((u8*)a1 + 0xBC);
    }

    PSVECCrossProduct(&sp14, pa, &sp20);
    f29 = VEC3Dot(&sp20, &sp20);
    if (!(f29 < lbl_805A3048)) {
        f32 t;
        if (f29 <= lbl_805A304C) {
            t = lbl_805A304C;
        } else {
            t = f29 * FrSqrt__Q24nw4r4mathFf(f29);
        }
        divBy(sp20, t);
    }

    *(VEC3*)((u8*)obj + 0xCC) = sp20;

    f32 a23 = vecA->z, a22 = sp20.z, a21 = sp44.z, a20 = sp14.z;
    f32 a13 = vecA->y, a12 = sp20.y, a11 = sp44.y, a10 = sp14.y;
    f32 a03 = vecA->x, a02 = sp20.x, a01 = sp44.x, a00 = sp14.x;
    m1.m[0][1] = a01; m1.m[0][0] = a00; m1.m[0][2] = a02; m1.m[0][3] = a03;
    m1.m[1][0] = a10; m1.m[1][1] = a11; m1.m[1][2] = a12; m1.m[1][3] = a13;
    m1.m[2][0] = a20; m1.m[2][1] = a21; m1.m[2][2] = a22; m1.m[2][3] = a23;

    pos.x = *(f32*)((u8*)obj + 0x40);
    pos.y = *(f32*)((u8*)obj + 0x44);
    pos.z = *(f32*)((u8*)obj + 0x48);
    {
        u8 b;
        b = *(u8*)((u8*)obj + 0x9A);
        if (b != 0) {
            pos.x = pos.x + lbl_805A3050 * (f32)b;
        }
        b = *(u8*)((u8*)obj + 0x9B);
        if (b != 0) {
            pos.y = pos.y + lbl_805A3050 * (f32)b;
        }
        b = *(u8*)((u8*)obj + 0x9C);
        if (b != 0) {
            pos.z = pos.z + lbl_805A3050 * (f32)b;
        }
    }

    {
        u8* S = *(u8**)((u8*)obj + 0xC8);
        f32 y = pos.y + *(f32*)(S + 0x64);
        f32 x = pos.x + *(f32*)(S + 0x60);
        f32 z = pos.z + *(f32*)(S + 0x68);
        pos.y = y;
        pos.x = x;
        pos.z = z;
        f32 f6 = *(f32*)((u8*)obj + 0x30) * *(f32*)((u8*)obj + 0x38);
        f32 f28 = f6 * *(f32*)(S + 0x58);
        f29 = f28 * CosFIdx__Q24nw4r4mathFf(lbl_805A3054 * pos.y);
        f32 s = f28 * SinFIdx__Q24nw4r4mathFf(lbl_805A3054 * (f32)(double)pos.y);
        f32 omc = farg0 - f29 * farg0;

        m2.m[0][0] = f29;
        m2.m[0][1] = lbl_805A304C;
        m2.m[0][2] = -s;
        m2.m[0][3] = omc;
        m2.m[1][0] = lbl_805A304C;
        m2.m[1][1] = lbl_805A303C;
        m2.m[1][2] = lbl_805A304C;
        m2.m[1][3] = lbl_805A304C;
        m2.m[2][0] = s;
        m2.m[2][1] = lbl_805A304C;
        m2.m[2][2] = f29;
        m2.m[2][3] = -s * farg0;

        PSMTXConcat(&m1, &m2, &m3, lbl_805A303C, omc, -s, lbl_805A304C, s);
    }

    PSMTXMultVec(&m3, idx1, &pA);
    PSMTXMultVec(&m3, idx2, &pB);

    GXPosition3f32(pA.x, pA.y, pA.z);
    if (flags & 1) {
        GXTexCoord2f32(lbl_805A303C, farg1);
    }
    GXPosition3f32(pB.x, pB.y, pB.z);
    if (flags & 1) {
        GXTexCoord2f32(lbl_805A304C, farg1);
    }
}
}
