#ifndef NW4R_EF_DRAW_STRATEGY_DRAW_SMOOTH_STRIPE_STRATEGY_H
#define NW4R_EF_DRAW_STRATEGY_DRAW_SMOOTH_STRIPE_STRATEGY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>

#include <nw4r/math.h>

namespace nw4r {
namespace ef {

// Forward declarations
class Particle;

class DrawSmoothStripeStrategy : public DrawStrategyImpl {
public:
    struct Trigonometric {
        f32 mCos; // at 0x0
        f32 mSin; // at 0x4
    };

    struct Vertex {
        math::VEC3 mVertex0; // at 0x0
        math::VEC3 mVertex1; // at 0xC
        f32 mTexCoord;       // at 0x18
    };

    struct VertexTube {
        VertexTube() {}
        VertexTube(const math::VEC3& rCenter, const math::VEC3& rX,
                   const math::VEC3& rZ, f32 texCoord)
            : mCenter(rCenter), mX(rX), mZ(rZ), mTexCoord(texCoord) {}

        math::VEC3 mCenter; // at 0x0
        math::VEC3 mX;      // at 0xC
        math::VEC3 mZ;      // at 0x18
        f32 mTexCoord;      // at 0x24
    };

    struct AheadContextStripe : public AheadContext {
        AheadContextStripe(const math::MTX34& rViewMtx, ParticleManager* pManager)
            : AheadContext(rViewMtx, pManager) {
            math::VEC3 axisX(mCommon.mEmitterMtx._00, mCommon.mEmitterMtx._10, mCommon.mEmitterMtx._20);
            math::VEC3TransformNormal(&mEmitterAxisX, &mCommon.mParticleManagerMtxInv, &axisX);
        }

        math::VEC3 mEmitterAxisX;      // at 0xBC
        math::VEC3 mScreenAxisZ;       // at 0xC8
        Trigonometric* mTrigonometric; // at 0xD4
    };

public:
    DrawSmoothStripeStrategy();

    virtual void Draw(const DrawInfo& rInfo,
                      ParticleManager* pManager); // at 0xC

    virtual GetFirstDrawParticleFunc
    GetGetFirstDrawParticleFunc(int drawOrder); // at 0x10

    virtual GetNextDrawParticleFunc
    GetGetNextDrawParticleFunc(int drawOrder); // at 0x14

    virtual CalcAheadFunc
    GetCalcAheadFunc(ParticleManager* pManager); // at 0x18

    u16 GetDrawOrder(const EmitterDrawSetting& rSetting) const;
    u8 GetStripeTexmapType(const EmitterDrawSetting& rSetting) const;
    math::VEC3 GetInitialPrevAxis(const EmitterDrawSetting& rSetting,
                                  const AheadContextStripe& rContext);

    void DrawSection_BSpline(int numDiv, const Vertex& rV0,
                             const Vertex& rV1, const Vertex& rV2,
                             int param);
    void DrawSectionEnd_BSpline(const Vertex& rV0, const Vertex& rV1,
                                const Vertex& rV2, int param);

    typedef void (*CalcAheadFuncStripe)(math::VEC3* pAxisY,
                                        AheadContextStripe* pContext,
                                        Particle* pParticle);
    void CalcVertex(Vertex* pVertex, AheadContextStripe* pContext, int param,
                    Particle* pParticle, CalcAheadFuncStripe pCalcAhead,
                    const math::VEC3& rPos, const math::VEC3& rVertex0,
                    const math::VEC3& rVertex1, f32 pivot, f32 texCoord);
    void CalcVertexTube(VertexTube* pVertex, AheadContextStripe* pContext,
                        int param, Particle* pParticle,
                        CalcAheadFuncStripe pCalcAhead, f32 pivotX,
                        f32 pivotY, f32 texCoord);
    void DrawSectionTube_BSpline(int numDiv, int option,
                                 const VertexTube& rV0,
                                 const VertexTube& rV1,
                                 const VertexTube& rV2, int param,
                                 const Trigonometric* pTrig);
    void DrawSmoothStripe_BSpline_ConnectNone(AheadContextStripe* pContext, int numDiv, int param,
                                              const math::VEC3& rVertex0, const math::VEC3& rVertex1);
    void DrawSmoothStripe_BSpline_ConnectRing(AheadContextStripe* pContext, int numDiv, int param,
                                              const math::VEC3& rVertex0, const math::VEC3& rVertex1);
    void DrawSmoothStripe_BSpline_ConnectEmitter(AheadContextStripe* pContext, int numDiv, int param,
                                                 const math::VEC3& rVertex0, const math::VEC3& rVertex1);
    void DrawSmoothStripeTube(AheadContextStripe* pContext, int numDiv, int param);
    void DrawSmoothStripeTube_BSpline_ConnectNone(AheadContextStripe* pContext,
                                                  int numDiv, int param);
    void DrawSmoothStripeTube_BSpline_ConnectRing(AheadContextStripe* pContext,
                                                  int numDiv, int param);
    void DrawSmoothStripeTube_BSpline_ConnectEmitter(
        AheadContextStripe* pContext, int numDiv, int param);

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
