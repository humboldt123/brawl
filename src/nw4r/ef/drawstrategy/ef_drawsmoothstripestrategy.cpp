#include <revolution/GX/GXGeometry.h>
#include <nw4r/math/math_types.h>
#include <types.h>
// nw4r ef_drawsmoothstripestrategy.cpp (main.dol 0x8017E24C-0x80182760).
#include <nw4r/ef.h>


namespace nw4r {
namespace ef {

DrawSmoothStripeStrategy::DrawSmoothStripeStrategy() {}

u16 DrawSmoothStripeStrategy::GetDrawOrder(
    const EmitterDrawSetting& rSetting) const {
    return rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
}

u8 DrawSmoothStripeStrategy::GetStripeTexmapType(
    const EmitterDrawSetting& rSetting) const {
    return rSetting.typeOption2 & 0xC0;
}

math::VEC3 DrawSmoothStripeStrategy::GetInitialPrevAxis(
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

void DrawSmoothStripeStrategy::CalcAhead_Particle_Stripe(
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

DrawStrategyImpl::CalcAheadFunc
DrawSmoothStripeStrategy::GetCalcAheadFunc(ParticleManager* pManager) {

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

    case EmitterDrawSetting::AHEAD_BB_PARTICLE_BOTH:
    default: {
        return CalcAhead_Speed;
    }
    }
}

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Stripe(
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

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Ring(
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

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Origin(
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

static inline bool NormalizeBySqMag(math::VEC3* pVec, f32 sqMag) {
    if (sqMag < std::numeric_limits<f32>::epsilon()) {
        return false;
    }
    f32 mag = math::FSqrt(sqMag);
    *pVec *= 1.0f / mag;
    return true;
}

void DrawSmoothStripeStrategy::CalcVertex(
    Vertex* pVertex, AheadContextStripe* pContext, int param,
    Particle* pParticle, CalcAheadFuncStripe pCalcAhead,
    const math::VEC3& rPos, const math::VEC3& rAxisA, const math::VEC3& rAxisB,
    f32 pivot, f32 t) {
    math::VEC3 axisY;
    math::VEC3 axisZ;
    math::VEC3 axisX;
    math::VEC3 rot;
    f32 work;

    pCalcAhead(&axisY, pContext, pParticle);
    math::VEC3* pAxisY = &axisY;

    if (!(param & 2)) {
        math::VEC3Cross(&axisX, pAxisY, &pParticle->mPrevAxis);
    } else {
        math::VEC3Cross(&axisX, pAxisY, &pContext->mScreenAxisZ);
    }

    work = math::VEC3Dot(&axisX, &axisX);
    if (!NormalizeBySqMag(&axisX, work)) {
        axisX = pContext->mEmitterAxisX;
    }

    math::VEC3Cross(&axisZ, &axisX, pAxisY);
    work = math::VEC3Dot(&axisZ, &axisZ);
    NormalizeBySqMag(&axisZ, work);

    pParticle->mPrevAxis = axisZ;

    math::MTX34 mtx;
    f32 b23 = rPos.z, b22 = axisZ.z, b21 = axisY.z, b20 = axisX.z;
    f32 b13 = rPos.y, b12 = axisZ.y, b11 = axisY.y, b10 = axisX.y;
    f32 b03 = rPos.x, b02 = axisZ.x, b01 = axisY.x, b00 = axisX.x;
    math::MTX34 base(b00, b01, b02, b03,
                     b10, b11, b12, b13,
                     b20, b21, b22, b23);

    pParticle->Draw_GetRotate(&rot);

    // HYPOTHESIS: one f32 temporary is reused for the squared lengths and the
    // scaled cosine, and the size is computed in two steps in its own block
    // instead of through Draw_GetSizeX; the register allocation only matches
    // this way.
    {
        f32 size = pParticle->mParameter.mSize.x * pParticle->mParameter.mScale.x;
        f32 sx = size * pParticle->mParticleManager->mModifier.mScale.x;

        work = sx * math::CosRad(rot.y);
        f32 s = sx * math::SinRad(rot.y);

        math::MTX34 local(work, 0.0f, -s, pivot - work * pivot,
                          0.0f, 1.0f, 0.0f, 0.0f,
                          s, 0.0f, work, -s * pivot);

        math::MTX34Mult(&mtx, &base, &local);
    }

    math::VEC3Transform(&pVertex->mVertex0, &mtx, &rAxisA);
    math::VEC3Transform(&pVertex->mVertex1, &mtx, &rAxisB);

    pVertex->mTexCoord = t;
}

void DrawSmoothStripeStrategy::CalcVertexTube(VertexTube* pVertex,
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

// HYPOTHESIS: one inline body shared by DrawSection_BSpline and DrawSectionEnd_BSpline.
static inline void CalcBSplineVertex(DrawSmoothStripeStrategy::Vertex* pOut, const f32* w,
                                     const DrawSmoothStripeStrategy::Vertex& rV0,
                                     const DrawSmoothStripeStrategy::Vertex& rV1,
                                     const DrawSmoothStripeStrategy::Vertex& rV2) {
    pOut->mVertex0 = rV0.mVertex0 * w[0] + rV1.mVertex0 * w[1] + rV2.mVertex0 * w[2];
    pOut->mVertex1 = rV0.mVertex1 * w[0] + rV1.mVertex1 * w[1] + rV2.mVertex1 * w[2];
    pOut->mTexCoord = rV0.mTexCoord * w[0] + rV1.mTexCoord * w[1] + rV2.mTexCoord * w[2];
}

void DrawSmoothStripeStrategy::DrawSection_BSpline(int numDiv,
                                                   const Vertex& rV0,
                                                   const Vertex& rV1,
                                                   const Vertex& rV2,
                                                   int param) {
    f32 step = 1.0f / numDiv;

    for (int i = 0; i < numDiv; i++) {
        f32 t = i * step;
        f32 t2 = t * t;

        f32 w[3];
        w[0] = 0.5f + (0.5f * t2 - t);
        w[1] = 0.5f + (-1.0f * t2 + t);
        w[2] = 0.5f * t2;

        Vertex v;
        CalcBSplineVertex(&v, w, rV0, rV1, rV2);

        f32 tex = v.mTexCoord;
        GXPosition3f32(v.mVertex0.x, v.mVertex0.y, v.mVertex0.z);
        if (param & 1) {
            GXTexCoord2f32(1.0f, tex);
        }

        GXPosition3f32(v.mVertex1.x, v.mVertex1.y, v.mVertex1.z);
        if (param & 1) {
            GXTexCoord2f32(0.0f, tex);
        }
    }
}

void DrawSmoothStripeStrategy::DrawSectionEnd_BSpline(const Vertex& rV0,
                                                      const Vertex& rV1,
                                                      const Vertex& rV2,
                                                      int param) {
    f32 t = 1.0f;
    f32 t2 = 1.0f;

    f32 w[3];
    w[0] = 0.5f + (0.5f * t2 - t);
    w[1] = 0.5f + (-1.0f * t2 + t);
    w[2] = 0.5f * t2;

    Vertex v;
    CalcBSplineVertex(&v, w, rV0, rV1, rV2);

    f32 tex = v.mTexCoord;
    GXPosition3f32(v.mVertex0.x, v.mVertex0.y, v.mVertex0.z);
    if (param & 1) {
        GXTexCoord2f32(1.0f, tex);
    }

    GXPosition3f32(v.mVertex1.x, v.mVertex1.y, v.mVertex1.z);
    if (param & 1) {
        GXTexCoord2f32(0.0f, tex);
    }
}

// The three weights of a uniform quadratic B-spline
static inline math::VEC3 CalcBSplineWeight(f32 t) {
    f32 t2 = t * t;
    return math::VEC3(0.5f + (0.5f * t2 - t), 0.5f + (-1.0f * t2 + t), 0.5f * t2);
}

static inline DrawSmoothStripeStrategy::VertexTube
CalcBSplineVertexTube(const math::VEC3& rWeight, const DrawSmoothStripeStrategy::VertexTube& rV0,
                      const DrawSmoothStripeStrategy::VertexTube& rV1,
                      const DrawSmoothStripeStrategy::VertexTube& rV2) {
    DrawSmoothStripeStrategy::VertexTube vertex;
    vertex.mCenter = rV0.mCenter * rWeight.x + rV1.mCenter * rWeight.y + rV2.mCenter * rWeight.z;
    vertex.mX = rV0.mX * rWeight.x + rV1.mX * rWeight.y + rV2.mX * rWeight.z;
    vertex.mZ = rV0.mZ * rWeight.x + rV1.mZ * rWeight.y + rV2.mZ * rWeight.z;
    vertex.mTexCoord = rV0.mTexCoord * rWeight.x + rV1.mTexCoord * rWeight.y + rV2.mTexCoord * rWeight.z;
    return vertex;
}

static inline void SendTubePosition(const DrawSmoothStripeStrategy::VertexTube& rVertex, f32 sin, f32 cos) {
    GXPosition(rVertex.mX * cos + rVertex.mZ * sin + rVertex.mCenter);
}

// Sends one tube vertex: a point of the cross section's ellipse, and its texture coordinate if there is one.
static inline void SendTubeVertex(const DrawSmoothStripeStrategy::VertexTube& rVertex, f32 sin, f32 cos, int param,
                                  f32 step, int i) {
    SendTubePosition(rVertex, sin, cos);
    if (param & 1) {
        GXTexCoord2f32(step * i, rVertex.mTexCoord);
    }
}

void DrawSmoothStripeStrategy::DrawSectionTube_BSpline(int numDiv, int option, const VertexTube& rV0,
                                                       const VertexTube& rV1, const VertexTube& rV2, int param,
                                                       const Trigonometric* pTrig) {
    f32 step = 1.0f / (f32)numDiv;
    f32 texStep = 1.0f / (f32)option;

    math::VEC3 weight = CalcBSplineWeight(0.0f);
    VertexTube prev;
    VertexTube cur = CalcBSplineVertexTube(weight, rV0, rV1, rV2);

    for (int div = 1; div <= numDiv; div++) {
        prev = cur;
        f32 t = div * step;
        weight = CalcBSplineWeight(t);
        cur = CalcBSplineVertexTube(weight, rV0, rV1, rV2);

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, option * 2 + 2);

        if (param & 4) {
            for (int i = 0; i <= option; i++) {
                f32 sin = pTrig[i].mSin;
                f32 cos = pTrig[i].mCos;
                SendTubeVertex(prev, sin, cos, param, texStep, i);
                SendTubeVertex(cur, sin, cos, param, texStep, i);
            }
        } else {
            for (int i = 0; i <= option; i++) {
                f32 sin = pTrig[i].mSin;
                f32 cos = pTrig[i].mCos;
                SendTubeVertex(cur, sin, cos, param, texStep, i);
                SendTubeVertex(prev, sin, cos, param, texStep, i);
            }
        }
    }
}

void DrawSmoothStripeStrategy::DrawSmoothStripeTube_BSpline_ConnectNone(
    AheadContextStripe* pContext, int numDiv, int param) {

    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead =
        reinterpret_cast<CalcAheadFuncStripe>(GetCalcAheadFunc(pManager));

    u16 drawOrder = GetDrawOrder(rSetting);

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

    VertexTube vertex[3];
    int iPrev;
    int i0 = 0;
    int i1 = 0;

    Particle* pParticle = pGetFirst(pManager);
    CalcVertexTube(&vertex[0], pContext, param, pParticle, pCalcAhead, pivotX,
                   pivotY, step * index);
    index += inc;
    pParticle = pGetNext(pManager, pParticle);

    while (pParticle != NULL) {
        iPrev = i0;
        i0 = i1;
        i1 = (i1 + 1) % 3;

        CalcVertexTube(&vertex[i1], pContext, param, pParticle, pCalcAhead,
                       pivotX, pivotY, step * index);
        DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[iPrev],
                                vertex[i0], vertex[i1], param,
                                pContext->mTrigonometric);

        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }

    DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[i0],
                            vertex[i1], vertex[i1], param,
                            pContext->mTrigonometric);
}

void DrawSmoothStripeStrategy::DrawSmoothStripeTube_BSpline_ConnectRing(
    AheadContextStripe* pContext, int numDiv, int param) {

    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead =
        reinterpret_cast<CalcAheadFuncStripe>(GetCalcAheadFunc(pManager));

    u16 drawOrder = GetDrawOrder(rSetting);

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    f32 pivotX = rSetting.pivotX * 0.01f;
    f32 pivotY = rSetting.pivotY * 0.01f;

    int count = pManager->mActivityList.mNumActive;

    f32 step;
    switch (GetStripeTexmapType(rSetting)) {
    case 0:
    default:
        step = 0.5f / (f32)count;
        break;
    case 0x40:
        step = 0.5f;
        break;
    }

    int index = -1;
    int inc = 2;
    if (drawOrder != 0) {
        inc = -2;
        index = count * 2 + 1;
    }

    VertexTube vertex[5];

    Particle* pParticle = pGetFirst(pManager);
    CalcVertexTube(&vertex[3], pContext, param, pParticle, pCalcAhead, pivotX,
                   pivotY, step * index);
    pParticle = pGetNext(pManager, pParticle);
    index += inc;

    CalcVertexTube(&vertex[4], pContext, param, pParticle, pCalcAhead, pivotX,
                   pivotY, step * index);
    pParticle = pGetNext(pManager, pParticle);
    index += inc;

    int iPrev;
    int i0 = 3;
    int i1 = 4;

    while (pParticle != NULL) {
        iPrev = i0;
        i0 = i1;
        i1 = (i1 + 1) % 3;

        CalcVertexTube(&vertex[i1], pContext, param, pParticle, pCalcAhead,
                       pivotX, pivotY, step * index);
        DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[iPrev],
                                vertex[i0], vertex[i1], param,
                                pContext->mTrigonometric);

        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }

    vertex[3].mTexCoord = step * index;
    DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[i0],
                            vertex[i1], vertex[3], param,
                            pContext->mTrigonometric);

    index += inc;
    vertex[4].mTexCoord = step * index;
    DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[i1],
                            vertex[3], vertex[4], param,
                            pContext->mTrigonometric);
}

void DrawSmoothStripeStrategy::DrawSmoothStripeTube_BSpline_ConnectEmitter(
    AheadContextStripe* pContext, int numDiv, int param) {

    ParticleManager* pManager = pContext->mCommon.mParticleManager;

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFuncStripe pCalcAhead =
        reinterpret_cast<CalcAheadFuncStripe>(GetCalcAheadFunc(pManager));

    u16 drawOrder = GetDrawOrder(rSetting);

    GetFirstDrawParticleFunc pGetFirst = GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNext = GetGetNextDrawParticleFunc(drawOrder);

    f32 pivotX = rSetting.pivotX * 0.01f;
    f32 pivotY = rSetting.pivotY * 0.01f;

    math::VEC3 offset =
        pContext->mCommon.mEmitterCenter -
        GetYoungestDrawParticle(pContext->mCommon.mParticleManager)
            ->mParameter.mPosition;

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

    VertexTube vertex[3];
    int iPrev;
    int i0 = 0;
    int i1 = 0;

    Particle* pParticle = pGetFirst(pManager);
    CalcVertexTube(&vertex[0], pContext, param, pParticle, pCalcAhead, pivotX,
                   pivotY, step * index);
    index += inc;

    if (drawOrder == 0) {
        vertex[1] = VertexTube(vertex[0].mCenter, vertex[0].mX, vertex[0].mZ,
                               step * index);
        vertex[0].mCenter += offset;
        i1 = 1;
        index += inc;

        DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[0],
                                vertex[0], vertex[1], param,
                                pContext->mTrigonometric);
    }

    pParticle = pGetNext(pManager, pParticle);

    while (pParticle != NULL) {
        iPrev = i0;
        i0 = i1;
        i1 = (i1 + 1) % 3;

        CalcVertexTube(&vertex[i1], pContext, param, pParticle, pCalcAhead,
                       pivotX, pivotY, step * index);
        DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[iPrev],
                                vertex[i0], vertex[i1], param,
                                pContext->mTrigonometric);

        pParticle = pGetNext(pManager, pParticle);
        index += inc;
    }

    if (drawOrder != 0) {
        iPrev = i0;
        i0 = i1;
        i1 = (i1 + 1) % 3;

        vertex[i1] = VertexTube(vertex[i0].mCenter + offset, vertex[i0].mX,
                                vertex[i0].mZ, step * index);

        DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[iPrev],
                                vertex[i0], vertex[i1], param,
                                pContext->mTrigonometric);
    }

    DrawSectionTube_BSpline(numDiv, rSetting.typeOption0, vertex[i0],
                            vertex[i1], vertex[i1], param,
                            pContext->mTrigonometric);
}

// Builds the matrix that takes a stripe's cross section to a particle, and keeps the section's axis for the next one.
static inline void CalcParticleMtx(math::MTX34* pMtx, DrawSmoothStripeStrategy::AheadContextStripe* pContext, int param,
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
static inline void UpdateParticleAxis(DrawSmoothStripeStrategy::AheadContextStripe* pContext, int param,
                                      Particle* pParticle, math::VEC3* pAxisY) {
    math::MTX34 mtx;
    CalcParticleMtx(&mtx, pContext, param, pParticle, pAxisY);
}

// Draws one flat ribbon, joined at its ends as the emitter asks.
static inline void DrawSmoothStripe(DrawSmoothStripeStrategy* pStrategy,
                                    DrawSmoothStripeStrategy::AheadContextStripe* pContext, int numDiv, int param,
                                    const math::VEC3& rVertex0, const math::VEC3& rVertex1) {
    switch (pContext->mCommon.mParticleManager->mResource->GetEmitterDrawSetting()->typeOption2 & 7) {
    case EmitterDrawSetting::ASSIST_ST_NORMAL:
    default:
        pStrategy->DrawSmoothStripe_BSpline_ConnectNone(pContext, numDiv, param, rVertex0, rVertex1);
        break;
    case EmitterDrawSetting::ASSIST_ST_CROSS:
        pStrategy->DrawSmoothStripe_BSpline_ConnectRing(pContext, numDiv, param, rVertex0, rVertex1);
        break;
    case EmitterDrawSetting::ASSIST_ST_BILLBOARD:
        pStrategy->DrawSmoothStripe_BSpline_ConnectEmitter(pContext, numDiv, param, rVertex0, rVertex1);
        break;
    }
}

void DrawSmoothStripeStrategy::Draw(const DrawInfo& rInfo, ParticleManager* pManager) {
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

    int numDiv = rSetting.typeOption1;
    if (numDiv == 0) {
        numDiv = 1;
    }

    static const math::VEC3 xAxis(1.0f, 0.0f, 0.0f);
    static const math::VEC3 xAxisNeg(-1.0f, 0.0f, 0.0f);
    static const math::VEC3 zAxis(0.0f, 0.0f, 1.0f);
    static const math::VEC3 zAxisNeg(0.0f, 0.0f, -1.0f);

    switch (rSetting.typeOption) {
    default:
        DrawSmoothStripe(this, &context, numDiv, param, xAxis, xAxisNeg);
        if (rSetting.typeOption == EmitterDrawSetting::ASSIST_ST_CROSS) {
            DrawSmoothStripe(this, &context, numDiv, param, zAxis, zAxisNeg);
        }
        break;
    case EmitterDrawSetting::ASSIST_ST_TUBE:
        DrawSmoothStripeTube(&context, numDiv, param);
        break;
    }
}

} // namespace ef
} // namespace nw4r

// TODO: clean up, give variables real names
extern "C" void fn_8017F894(void) {}

// TODO: clean up, give variables real names
namespace jj_8017EDB8 {

extern "C" void fn_8017EDB8(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Add(pOut, pA, pB);
}
}

namespace jj_8018058C {
// TODO: clean up, give variables real names
extern "C" void fn_8018058C(unsigned int* dst, const unsigned int* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    *reinterpret_cast<float*>(dst + 6) = *reinterpret_cast<const float*>(src + 6);
}
}

// TODO: clean up, give variables real names
namespace jj_801811DC {

extern "C" {
void SinCosFIdx__Q24nw4r4mathFPfPff(float*, float*, float);
void DrawSmoothStripeTube_BSpline_ConnectNone__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(void*, void*, int, int);
void DrawSmoothStripeTube_BSpline_ConnectRing__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(void*, void*, int, int);
void DrawSmoothStripeTube_BSpline_ConnectEmitter__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(void*, void*, int, int);

extern const float lbl_805A3074;
extern const float lbl_805A3078;
extern const float lbl_805A30A4;
extern const float lbl_805A30A8;
extern const double lbl_805A3098;
}

struct Pair {
    float x;
    float y;
};

// TODO: clean up, give variables real names
inline void setCirclePoint(Pair* p, int i, float step, float k) {
    float fi = (float)i;
    SinCosFIdx__Q24nw4r4mathFPfPff(&p->y, &p->x, k * (step * fi));
}

struct Inner {
    unsigned char pad[0x140];
    unsigned char count;
    unsigned char pad2;
    unsigned char mode;
};

struct Obj {
    unsigned char pad[0x24];
    Inner* inner;
};

struct Node {
    Obj* obj;
    unsigned char pad[0xd0];
    Pair* arr;
};

// TODO: clean up, give variables real names
extern "C" void DrawSmoothStripeTube__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(void* a0, Node* a1, int a2, int a3) {
    Inner* in = a1->obj->inner;
    int n = in->count;

    if (n >= 3) {
        Pair* p;
        Pair* arr = (Pair*)__alloca((n + 1) * 8);

        if (arr) {
            float fn_ = (float)n;
            float f29 = lbl_805A30A4 / fn_;
            arr[0].x = lbl_805A3078;
            arr[0].y = lbl_805A3074;
            p = arr + 1;
            int i;

            for (i = 1; i < n; p++, i++) {
                setCirclePoint(p, i, f29, lbl_805A30A8);
            }

            arr[n].x = lbl_805A3078;
            arr[n].y = lbl_805A3074;
            a1->arr = arr;

            switch (in->mode & 7) {
            case 0:
            default:
                GXSetCullMode(GX_CULL_FRONT);
                DrawSmoothStripeTube_BSpline_ConnectNone__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                GXSetCullMode(GX_CULL_BACK);
                DrawSmoothStripeTube_BSpline_ConnectNone__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                break;

            case 1:
                GXSetCullMode(GX_CULL_FRONT);
                DrawSmoothStripeTube_BSpline_ConnectRing__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                GXSetCullMode(GX_CULL_BACK);
                DrawSmoothStripeTube_BSpline_ConnectRing__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                break;

            case 2:
                GXSetCullMode(GX_CULL_FRONT);
                DrawSmoothStripeTube_BSpline_ConnectEmitter__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                GXSetCullMode(GX_CULL_BACK);
                DrawSmoothStripeTube_BSpline_ConnectEmitter__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeii(a0, a1, a2, a3);
                break;
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_8017FBFC {
extern "C" void __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(void) {}
}

// TODO: clean up, give variables real names
namespace jj_8017FC00 {
#pragma fp_contract off

extern "C" {
extern const double lbl_805A3098;
extern const float lbl_805A3090;
extern const float lbl_805A3078;
extern const float lbl_805A30A0;
void* GetEmitterDrawSetting__Q34nw4r2ef15EmitterResourceFv(void*);
s32 GetNumDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(void*, void*);
s32 GetDrawOrder__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(void*, void*);
s32 GetStripeTexmapType__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(void*, void*);
void __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(void*);
void __ct__Q34nw4r4math4VEC3Fv(void*);
void CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(void*, void*, void*, s32, void*, s32, void*, s32, f32, f32, s32);
void DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(void*, s32, void*, void*, void*, s32);
void DrawSectionEnd_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(void*, void*, void*, void*, s32);
void fn_8017F894(void);
void GXBegin(u8, u8, u16);
void* GetYoungestDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(char*);
void __mi__Q34nw4r4math4VEC3CFRCQ34nw4r4math4VEC3(nw4r::math::VEC3*, const nw4r::math::VEC3*, const nw4r::math::VEC3*);
void __apl__Q34nw4r4math4VEC3FRCQ34nw4r4math4VEC3(nw4r::math::VEC3*, const nw4r::math::VEC3*);
void fn_8017EDB8(nw4r::math::VEC3*, const nw4r::math::VEC3*, const nw4r::math::VEC3*);
void fn_8018058C(unsigned int*, const unsigned int*);
unsigned int* __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3f(unsigned int*, const unsigned int*, const unsigned int*, float);
}

typedef void* (*Fn1)(void*);
typedef void* (*Fn2)(void*, void*);

struct VT {
    virtual void v0();
    virtual void v1();
    virtual Fn1 v2(s32);
    virtual Fn2 v3(s32);
    virtual s32 v4(void*);
};

struct Obj {
    VT* vt;
    char p0[0x20];
    void* p24;
};

struct Q {
    char p0[0x9D];
    s8 b9D;
};

extern "C" void DrawSmoothStripe_BSpline_ConnectRing__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiiRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3(VT* self, void** arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char blk[5][0x1C];
    char c1C[0xC];
    char c10[0xC];
    s32 r25;
    s32 r24;
    Q* r23;
    Obj* r22;
    s32 r21;
    Fn1 r20;
    Fn2 r19;
    s32 prev;
    void* cur;
    char* p24;
    s32 r18;
    s32 r17;
    s32 i16;
    s32 i15;
    f32 f30;
    f32 f29;

    r22 = (Obj*)*arg1;
    r23 = (Q*)GetEmitterDrawSetting__Q34nw4r2ef15EmitterResourceFv(r22->p24);
    r21 = self->v4(r22);
    r24 = GetDrawOrder__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r23);
    r20 = self->v2(r24);
    r19 = self->v3(r24);
    r25 = GetNumDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(self, r22);

    f32 f1 = (f32)r23->b9D;
    f30 = lbl_805A30A0 * f1;
    GXBegin(0x98, 0, (u16)((r25 * arg2 + 1) * 2));

    switch (GetStripeTexmapType__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r23)) {
    case 0:
    default:
        f29 = lbl_805A3090 / (f32)r25;
        break;
    case 0x40:
        f29 = lbl_805A3090;
        break;
    }

    r18 = -1;
    r17 = 2;
    if (r24 != 0) {
        r17 = -2;
        r18 = (r25 * 2) + 1;
    }

    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[0]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[1]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[2]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[3]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[4]);
    __ct__Q34nw4r4math4VEC3Fv(c1C);
    __ct__Q34nw4r4math4VEC3Fv(c10);

    void* obj = r20(r22);
    CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, blk[3], arg1, arg3, obj, r21, (char*)obj + 0xAC, arg4, f30, f29 * (f32)r18, arg5);

    obj = r19(r22, obj);
    r18 += r17;
    CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, blk[4], arg1, arg3, obj, r21, (char*)obj + 0xAC, arg4, f30, f29 * (f32)r18, arg5);

    cur = r19(r22, obj);
    r18 += r17;
    i16 = 3;
    i15 = 4;

    while (cur != 0) {
        prev = i16;
        i16 = i15;
        i15 = (i15 + 1) % 3;
        p24 = (char*)blk + i15 * 0x1C;

        CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, p24, arg1, arg3, cur, r21, (char*)cur + 0xAC, arg4, f30, f29 * (f32)r18, arg5);
        DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, (char*)blk + prev * 0x1C, (char*)blk + i16 * 0x1C, p24, arg3);

        cur = r19(r22, cur);
        r18 += r17;
    }

    char* p15 = (char*)blk + i15 * 0x1C;
    *(f32*)(blk[3] + 0x18) = f29 * (f32)r18;
    DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, (char*)blk + i16 * 0x1C, p15, blk[3], arg3);

    r18 += r17;
    *(f32*)(blk[4] + 0x18) = f29 * (f32)r18;
    DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, p15, blk[3], blk[4], arg3);
    DrawSectionEnd_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, p15, blk[3], blk[4], arg3);
    fn_8017F894();
}

extern "C" void DrawSmoothStripe_BSpline_ConnectNone__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiiRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3(VT* self, void** arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char blk[3][0x1C];
    s32 r25;
    s32 r24;
    Q* r23;
    Obj* r22;
    s32 r21;
    Fn1 r20;
    Fn2 r19;
    s32 prev;
    void* cur;
    char* p24;
    s32 r18;
    s32 r17;
    s32 i16;
    s32 i15;
    f32 f30;
    f32 f29;

    r22 = (Obj*)*arg1;
    r23 = (Q*)GetEmitterDrawSetting__Q34nw4r2ef15EmitterResourceFv(r22->p24);
    r21 = self->v4(r22);
    r24 = GetDrawOrder__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r23);
    r20 = self->v2(r24);
    r19 = self->v3(r24);
    r25 = GetNumDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(self, r22);

    f32 f1 = (f32)r23->b9D;
    f30 = lbl_805A30A0 * f1;
    GXBegin(0x98, 0, (u16)((r25 * arg2 + 1) * 2));

    switch (GetStripeTexmapType__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r23)) {
    case 0:
    default:
        f29 = lbl_805A3078 / (f32)(r25 - 1);
        break;
    case 0x40:
        f29 = lbl_805A3078;
        break;
    }

    r18 = 0;
    r17 = 1;
    if (r24 != 0) {
        r18 = r25 - 1;
        r17 = -1;
    }

    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[0]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[1]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[2]);

    i16 = 0;
    i15 = 0;
    void* obj = r20(r22);
    CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, blk[0], arg1, arg3, obj, r21, (char*)obj + 0xAC, arg4, f30, f29 * (f32)r18, arg5);

    r18 += r17;
    cur = r19(r22, obj);

    while (cur != 0) {
        prev = i16;
        i16 = i15;
        i15 = (i15 + 1) % 3;
        p24 = (char*)blk + i15 * 0x1C;

        CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, p24, arg1, arg3, cur, r21, (char*)cur + 0xAC, arg4, f30, f29 * (f32)r18, arg5);
        DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, (char*)blk + prev * 0x1C, (char*)blk + i16 * 0x1C, p24, arg3);

        cur = r19(r22, cur);
        r18 += r17;
    }

    char* p15 = (char*)blk + i15 * 0x1C;
    char* p16 = (char*)blk + i16 * 0x1C;
    DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, p16, p15, p15, arg3);
    DrawSectionEnd_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, p16, p15, p15, arg3);
    fn_8017F894();
}

extern "C" void DrawSmoothStripe_BSpline_ConnectEmitter__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiiRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3(VT* self, void** arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char blk[3][0x1C];
    char vtmp[0x1C];
    nw4r::math::VEC3 d;
    char c34[0xC];
    char c28[0xC];
    nw4r::math::VEC3 t1c;
    nw4r::math::VEC3 t10;
    char* p30;
    void* cur;
    Q* r21;
    s32 r22;
    s32 r14;
    Obj* r28;
    s32 r27;
    Fn2 r26;
    s32 r25;
    s32 r24;
    Fn1 r23;
    s32 prev;
    s32 i22;
    s32 i21;
    f32 f30;
    f32 f29;

    r28 = (Obj*)*arg1;
    r21 = (Q*)GetEmitterDrawSetting__Q34nw4r2ef15EmitterResourceFv(r28->p24);
    r27 = self->v4(r28);
    r14 = GetDrawOrder__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r21);
    r23 = self->v2(r14);
    r26 = self->v3(r14);

    f32 f1 = (f32)r21->b9D;
    f30 = lbl_805A30A0 * f1;
    __mi__Q34nw4r4math4VEC3CFRCQ34nw4r4math4VEC3(&d, (nw4r::math::VEC3*)((char*)arg1 + 0xA4),
        (nw4r::math::VEC3*)((char*)GetYoungestDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager((char*)*arg1) + 0xAC));
    r22 = GetNumDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(self, r28);

    GXBegin(0x98, 0, (u16)(((r22 + 1) * arg2 + 1) * 2));

    switch (GetStripeTexmapType__Q34nw4r2ef24DrawSmoothStripeStrategyCFRCQ34nw4r2ef18EmitterDrawSetting(self, r21)) {
    case 0:
    default:
        f29 = lbl_805A3078 / (f32)r22;
        break;
    case 0x40:
        f29 = lbl_805A3078;
        break;
    }

    r25 = 0;
    r24 = 1;
    if (r14 != 0) {
        r25 = r22;
        r24 = -1;
    }

    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[0]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[1]);
    __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFv(blk[2]);

    i22 = 0;
    i21 = 0;
    __ct__Q34nw4r4math4VEC3Fv(c34);
    __ct__Q34nw4r4math4VEC3Fv(c28);

    void* obj = r23(r28);
    CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, blk[0], arg1, arg3, obj, r27, (char*)obj + 0xAC, arg4, f30, f29 * (f32)r25, arg5);
    r25 += r24;

    if (r14 == 0) {
        i21 = 1;
        fn_8018058C((unsigned int*)blk[1], (unsigned int*)blk[0]);
        *(f32*)(blk[1] + 0x18) = f29 * (f32)r25;
        __apl__Q34nw4r4math4VEC3FRCQ34nw4r4math4VEC3((nw4r::math::VEC3*)blk[0], &d);
        __apl__Q34nw4r4math4VEC3FRCQ34nw4r4math4VEC3((nw4r::math::VEC3*)(blk[0] + 0xC), &d);
        r25 += r24;
        DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, blk[0], blk[0], blk[1], arg3);
    }

    cur = r26(r28, obj);

    while (cur != 0) {
        prev = i22;
        i22 = i21;
        i21 = (i21 + 1) % 3;
        p30 = (char*)blk + i21 * 0x1C;

        CalcVertex__Q34nw4r2ef24DrawSmoothStripeStrategyFPQ44nw4r2ef24DrawSmoothStripeStrategy6VertexPQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripeiPQ34nw4r2ef8ParticlePFPQ34nw4r4math4VEC3PQ44nw4r2ef24DrawSmoothStripeStrategy18AheadContextStripePQ34nw4r2ef8Particle_vRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3ff(self, p30, arg1, arg3, cur, r27, (char*)cur + 0xAC, arg4, f30, f29 * (f32)r25, arg5);
        DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, (char*)blk + prev * 0x1C, (char*)blk + i22 * 0x1C, p30, arg3);

        cur = r26(r28, cur);
        r25 += r24;
    }

    if (r14 != 0) {
        char* p14;
        char* p16;
        s32 prev2;
        prev2 = i22;
        i22 = i21;
        i21 = (i21 + 1) % 3;
        p14 = (char*)blk + i22 * 0x1C;
        p16 = (char*)blk + i21 * 0x1C;
        fn_8017EDB8(&t10, (nw4r::math::VEC3*)(p14 + 0xC), &d);
        fn_8017EDB8(&t1c, (nw4r::math::VEC3*)p14, &d);
        fn_8018058C((unsigned int*)p16, __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3f((unsigned int*)vtmp, (unsigned int*)&t1c, (unsigned int*)&t10, f29 * (f32)r25));
        DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, (char*)blk + prev2 * 0x1C, p14, p16, arg3);
    }

    char* p14 = (char*)blk + i21 * 0x1C;
    char* p16 = (char*)blk + i22 * 0x1C;
    DrawSection_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFiRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, arg2, p16, p14, p14, arg3);
    DrawSectionEnd_BSpline__Q34nw4r2ef24DrawSmoothStripeStrategyFRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6VertexRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertexi(self, p16, p14, p14, arg3);
    fn_8017F894();
}
}

// TODO: clean up, give variables real names
namespace jj_801804C4 {
extern "C" void* GetYoungestDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(char* self) {
    unsigned short off;
    char* r5 = *(char**)(self + 0x3C);
    while (r5 != 0 && *(int*)(r5 + 0xC) != 1) {
        off = *(unsigned short*)(self + 0x42);
        r5 = *(char**)(r5 + off);
        while (r5 != 0 && *(int*)(r5 + 0xC) != 1) {
            r5 = *(char**)(r5 + off);
        }
    }
    return r5;
}
}

// TODO: clean up, give variables real names
namespace jj_8018050C {

extern "C" void __mi__Q34nw4r4math4VEC3CFRCQ34nw4r4math4VEC3(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA, const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Sub(pOut, pA, pB);
}
}

// TODO: clean up, give variables real names
namespace jj_80180530 {

extern "C" void __apl__Q34nw4r4math4VEC3FRCQ34nw4r4math4VEC3(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Add(pOut, pOut, pB);
}
}

// TODO: clean up, give variables real names
namespace jj_80180554 {
typedef unsigned int u32;

extern "C" u32* __ct__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFRCQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3f(u32* dst, const u32* a, const u32* b, float f) {
    dst[0] = a[0];
    dst[1] = a[1];
    dst[2] = a[2];
    dst[3] = b[0];
    dst[4] = b[1];
    dst[5] = b[2];
    *reinterpret_cast<float*>(dst + 6) = f;
    return dst;
}
}

