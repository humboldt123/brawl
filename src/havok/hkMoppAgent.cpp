// Havok translation unit hkMoppAgent.o (main.dol 0x802A8E1C-0x802A99B0).
// Functions in address order:
//   0x802A8E1C    60  __ct
//   0x802A8E58   248  registerAgent
//   0x802A8F50   212  createBvBvAgent
//   0x802A9024   156  __dt
//   0x802A90C0   640  staticLinearCast
//   0x802A9380   352  linearCast
//   0x802A94E0    72  getPenetrations
//   0x802A9528    72  staticGetPenetrations
//   0x802A9570    72  getClosestPoints
//   0x802A95B8    72  staticGetClosestPoints
//   0x802A9600   352  staticLinearCast
//   0x802A9760   412  processCollision
//   0x802A98FC    16  updateShapeCollectionFilter
//   0x802A990C   164  __dt

#include <havok/hkMoppAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkMoppBvTreeShape.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkMoppAabbCastVirtualMachine.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkAabb.h>
#include <havok/hkTransform.h>

hkMoppAgent::hkMoppAgent(hkContactMgr* contactMgr) : hkBvTreeAgent(contactMgr) {}

// MOPP x anything in both orders, and MOPP x MOPP (shape type 24; -1 is every type).
void hkMoppAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs af;
    af.create = (hkAgentFunc)&hkBvTreeAgent::createBvTreeShapeAgent;
    af.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticGetPenetrations;
    af.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticGetClosestPoints;
    af.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticLinearCast;
    af.symmetricA = true;
    af.symmetricB = false;
    dispatcher->registerCollisionAgent(&af, 0x18, -1);
    hkAgentFuncs bf;
    bf.create = (hkAgentFunc)&hkBvTreeAgent::createShapeBvAgent;
    bf.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    bf.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    bf.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    bf.symmetricA = false;
    bf.symmetricB = false;
    dispatcher->registerCollisionAgent(&bf, -1, 0x18);
    hkAgentFuncs cf;
    cf.create = (hkAgentFunc)&hkMoppAgent::createBvBvAgent;
    cf.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    cf.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    cf.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    cf.symmetricA = false;
    cf.symmetricB = true;
    dispatcher->registerCollisionAgent(&cf, 0x18, 0x18);
}

// The tree with the smaller MOPP code is walked as the shape side.
hkCollisionAgent* hkMoppAgent::createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                               hkContactMgr* contactMgr) {
    const hkMoppBvTreeShape* treeA = static_cast<const hkMoppBvTreeShape*>(bodyA.getShape());
    const hkMoppBvTreeShape* treeB = static_cast<const hkMoppBvTreeShape*>(bodyB.getShape());
    int sizeA = treeA->getMoppCode()->m_data.getSize();
    int sizeB = treeB->getMoppCode()->m_data.getSize();
    if (sizeA < sizeB) {
        return new hkMoppAgent(contactMgr);
    }
    return new hkSymmetricAgent<hkMoppAgent>(contactMgr);
}

// The cast body's box in the MOPP body's space, swept along the path: one AABB cast through the tree.
void hkMoppAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, hkLinearCastCollisionInput& input,
                                   void* target, void* startTarget) {
    HK_TIMER_BEGIN_DECL("Mopp");
    hkTransform bTa;
    hkMoppAabbCast::AabbCastInput ai;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    hkAabb aabb;
    bodyA.m_shape->getAabb(bTa, input.unk8, aabb);
    hkVector4 path;
    path.setRotatedInverseDir(bodyB.getTransform().m_rotation, input.m_path);
    ai.m_castBody = &bodyA;
    ai.m_moppBody = &bodyB;
    hkSimdReal half = 0.5f;
    // BYTES: setInterpolate4 spelled out with the complement as an hkSimdReal (a helper function or the
    // hkVector4 inline score 79%).
    {
        hkVector4& f = ai.m_from;
        const hkVector4& a = aabb.m_min;
        const hkVector4& b = aabb.m_max;
        hkSimdReal s = 1.0f - half;
        f.x = s * a.x + half * b.x; f.y = s * a.y + half * b.y; f.z = s * a.z + half * b.z; f.w = s * a.w + half * b.w;
    }
    ai.m_to.setAdd4(ai.m_from, path);
    ai.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
    ai.m_halfExtents.mul4(half);
    hkVector4 tol4;
    tol4.setAll(input.unk8);
    ai.m_halfExtents.add4(tol4);
    ai.m_collisionInput = &input;
    hkMoppAabbCast::AabbCastVirtualMachine machine;
    hkMoppAabbCast::fn_80322590(&machine, ai, target, startTarget);
    HK_TIMER_END();
}
