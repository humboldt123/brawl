// Havok translation unit hkPredGskfAgent.o (main.dol 0x802B3694-0x802B4524).
// Functions in address order:
//   0x802B3694   108  registerAgent
//   0x802B3700   228  createPredGskfAgent
//   0x802B37E4  3392  processCollision

#include <havok/hkPredGskfAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkGskAgentUtil.h>
#include <havok/hkMath.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkGsk.h>

void hkPredGskfAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs funcs;
    funcs.create = (hkAgentFunc)createPredGskfAgent;
    funcs.staticGetPenetrations = (hkAgentFunc)hkGskBaseAgent::staticGetPenetrations;
    funcs.staticGetClosestPoints = (hkAgentFunc)hkGskBaseAgent::staticGetClosestPoints;
    funcs.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    funcs.symmetricA = 0;
    funcs.symmetricB = 1;
    dispatcher->registerCollisionAgent(&funcs, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
}

hkGskBaseAgent* hkPredGskfAgent::createPredGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                     hkCollisionInput& input, hkContactMgr* contactMgr) {
    if (contactMgr != 0) {
        return new hkPredGskfAgent(bodyA, bodyB, contactMgr);
    }
    return new hkGskBaseAgent(bodyA, bodyB, contactMgr);
}

// Inline here (out of line in hkVehicleFrictionSolver.o).
inline float hkMath::min2(float a, float b) {
    return a < b ? a : b;
}

// NONMATCHING: registers only, 24 instructions: the first timer block (r8/r9/r10 for r7/r8/r9) and the motion state of
// B against the quality info after calcTimInfo (r5/r3 for r3/r5).
// Predictive collision: the separating normal is brought to the start of the step (recomputed from the GSK cache at
// t0 when it is from another step), then advanced by the motion of the step. A pair still apart drops its points; a
// fast pair runs the time of impact search; a pair that keeps its distance only verifies its manifold; the rest runs
// the full collision.
// TODO: clean up (the separating normal is read through the member each time, as the image does)
#define separatingNormal (*(hkVector4*)&unk20)
void hkPredGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                       void* outputIn) {
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)outputIn;
    HK_TIMER_BEGIN_LIST("PredGskf", "init");
    if (unk18 != input.m_stepInfo.m_startTime) {
        if (input.m_collisionQualityInfo->unk10 == false) {
            unk18 = input.m_stepInfo.m_endTime;
            goto PROCESS_AT_T1;
        }
        HK_TIMER_BEGIN("recalcT0");
        {
            hkTransform tA;
            hkTransform tB;
            hkCdBody bodyAt0(&bodyA, &tA);
            bodyAt0.setShape(bodyA.getShape(), bodyA.getShapeKey());
            hkCdBody bodyBt0(&bodyB, &tB);
            bodyBt0.setShape(bodyB.getShape(), bodyB.getShapeKey());
            hkSweptTransformUtil::lerp2(bodyA.getMotionState()->m_sweptTransform, input.m_stepInfo.m_startTime, tA);
            hkSweptTransformUtil::lerp2(bodyB.getMotionState()->m_sweptTransform, input.m_stepInfo.m_startTime, tB);
            const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
            const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
            hkGsk gsk;
            gsk.m_dimA = m_cache.m_dimA;
            gsk.m_dimB = m_cache.m_dimB;
            gsk.unk8 = m_cache.unkA;
            gsk.unkC = m_cache.unkB;
            gsk.unk14 = 0;
            shapeA->convertVertexIdsToVertices(&m_cache.m_vertices[0], gsk.m_dimA, gsk.m_verticesA);
            shapeB->convertVertexIdsToVertices(&m_cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.m_verticesB);
            calcSeparatingNormal(bodyAt0, bodyBt0, gsk, input.m_collisionQualityInfo->unk0[0], separatingNormal);
            if (gsk.unk14) {
                gsk.exitAndExportCacheImpl(&m_cache);
            }
        }
        HK_TIMER_END();
    }
    {
        unk18 = input.m_stepInfo.m_endTime;
        hkVector4 timInfo;
        hkSweptTransformUtil::calcTimInfo(*bodyA.getMotionState(), *bodyB.getMotionState(), input.m_stepInfo.m_deltaTime,
                                          timInfo);
        hkReal distAtT1 = separatingNormal.w - timInfo.dot3(separatingNormal) - timInfo.w;
        const hkCollisionQualityInfo& qi = *input.m_collisionQualityInfo;
        if (distAtT1 > qi.unk0[0] && distAtT1 > 0.5f * unk1C) {
            HK_TIMER_SPLIT_LIST("tim");
            separatingNormal.w = distAtT1;
            if (((hkGskManifold*)&unk30)->m_countC) {
                hkGskManifoldUtil::hkGskManifold_cleanup((hkGskManifold*)&unk30, (void*)unk8);
            }
            goto END;
        }
        if (input.m_collisionQualityInfo->unk10) {
            HK_TIMER_SPLIT_LIST("toi");
            hkAgent3ProcessInput in3;
            in3.m_bodyA = &bodyA;
            in3.m_bodyB = &bodyB;
            in3.m_input = &input;
            in3.m_contactMgr = (hkContactMgr*)unk8;
            in3.m_distAtT1 = distAtT1;
            in3.m_linearTimInfo = timInfo;
            const hkCollisionQualityInfo& qi2 = *input.m_collisionQualityInfo;
            hkReal distAtT0 = separatingNormal.w;
            hkReal minSeparation = hkMath::min2(qi2.unk14[0] * unk1C, distAtT0 + qi2.unk14[1] * unk1C);
            if (!(distAtT1 >= minSeparation)) {
                hkReal toiSeparation = hkMath::min2(qi2.unk14[4] * unk1C, distAtT0 + qi2.unk14[5] * unk1C);
                hk4dGskCollideCalcToi(in3, unk1C, minSeparation, toiSeparation, m_cache, separatingNormal, output);
                goto PROCESS_AT_T1;
            }
        }
        if (distAtT1 > input.m_collisionQualityInfo->unk0[3]) {
            HK_TIMER_SPLIT_LIST("getPoints");
            separatingNormal.w = distAtT1;
            hkGskManifoldWork work;
            hkGskManifold_init(*(hkGskManifold*)&unk30, separatingNormal, bodyA, bodyB, input.getTolerance(),
                                     work);
            hkGskManifold_verifyAndGetPoints(*(hkGskManifold*)&unk30, work, 0, output, (hkContactMgr*)unk8);
            goto END;
        }
    }
PROCESS_AT_T1:
    HK_TIMER_SPLIT_LIST("process");
    processCollisionNoTim(bodyA, bodyB, input, outputIn);
END:
    HK_TIMER_END_LIST();
}
#undef separatingNormal
