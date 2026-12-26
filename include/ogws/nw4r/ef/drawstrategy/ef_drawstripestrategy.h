#ifndef NW4R_EF_DRAW_STRIPE_STRATEGY_H
#define NW4R_EF_DRAW_STRIPE_STRATEGY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>

namespace nw4r {
namespace ef {

class DrawStripeStrategy : public DrawStrategyImpl {
public:
    struct Trigonometric {
        f32 mSin; // at 0x0
        f32 mCos; // at 0x4
    };

    struct VertexTube {
        VertexTube() {}
        VertexTube(const math::VEC3& rCenter, const math::VEC3& rX, const math::VEC3& rZ, f32 texCoord)
            : mCenter(rCenter), mX(rX), mZ(rZ), mTexCoord(texCoord) {}

        math::VEC3 mCenter; // at 0x0
        math::VEC3 mX;      // at 0xC
        math::VEC3 mZ;      // at 0x18
        f32 mTexCoord;      // at 0x24
    };

    struct AheadContextStripe : public AheadContext {
        AheadContextStripe(const math::MTX34& rViewMtx, ParticleManager* pManager)
            : AheadContext(rViewMtx, pManager), mTrigonometric(NULL) {
            math::VEC3 axisX(mCommon.mEmitterMtx._00, mCommon.mEmitterMtx._10, mCommon.mEmitterMtx._20);
            math::VEC3TransformNormal(&mEmitterAxisX, &mCommon.mParticleManagerMtxInv, &axisX);
        }

        math::VEC3 mEmitterAxisX;      // at 0xBC
        math::VEC3 mScreenAxisZ;       // at 0xC8
        Trigonometric* mTrigonometric; // at 0xD4
    };

    typedef void (*CalcAheadFuncStripe)(math::VEC3*, AheadContextStripe*, Particle*);

public:
    DrawStripeStrategy();

    virtual void Draw(const DrawInfo& rInfo,
                      ParticleManager* pManager); // at 0xC

    virtual CalcAheadFunc
    GetCalcAheadFunc(ParticleManager* pManager); // at 0x18

    int GetStripeTexmapType(const EmitterDrawSetting& rSetting) const;
    math::VEC3 GetInitialPrevAxis(const EmitterDrawSetting& rSetting,
                                  const AheadContextStripe& rContext);

    void DrawStripe(AheadContextStripe* pContext, int param,
                    const math::VEC3& rAxisA, const math::VEC3& rAxisB);

    void DrawParticle(AheadContextStripe* pContext, int param,
                      Particle* pParticle, CalcAheadFuncStripe pCalcAhead,
                      const math::VEC3& rPos, const math::VEC3& rAxisA,
                      const math::VEC3& rAxisB, f32 pivot, f32 t);

    void DrawStripeTube_ConnectNone(AheadContextStripe* pContext, int param);
    void DrawStripeTube_ConnectRing(AheadContextStripe* pContext, int param);
    void DrawStripeTube_ConnectEmitter(AheadContextStripe* pContext, int param);
    void DrawStripeTube(AheadContextStripe* pContext, int param);
    void CalcVertexTube(VertexTube* pVertex, AheadContextStripe* pContext, int param, Particle* pParticle,
                        CalcAheadFuncStripe pCalcAhead, f32 pivotX, f32 pivotY, f32 t);
    void DrawTubeSegment(const VertexTube& rPrev, const VertexTube& rCur, int param, int option,
                         const Trigonometric* pTrigonometric);
    static void CalcAhead_Particle_Stripe(math::VEC3* pAxisY,
                                          AheadContextStripe* pContext,
                                          Particle* pParticle);
    static void CalcAhead_ParticleBoth_Stripe(math::VEC3* pAxisY,
                                              AheadContextStripe* pContext,
                                              Particle* pParticle);
    static void CalcAhead_ParticleBoth_Ring(math::VEC3* pAxisY,
                                            AheadContextStripe* pContext,
                                            Particle* pParticle);
    static void CalcAhead_ParticleBoth_Origin(math::VEC3* pAxisY,
                                              AheadContextStripe* pContext,
                                              Particle* pParticle);
};

} // namespace ef
} // namespace nw4r

#endif
