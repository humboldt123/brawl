// Havok translation unit hkCapsuleCapsuleAgent.o (main.dol 0x802AA9B8-0x802AC30C).
// Functions in address order:
//   0x802AA9B8   128  createCapsuleCapsuleAgent
//   0x802AAA38   104  registerAgent
//   0x802AAAA0   144  cleanup
//   0x802AAB30    92  __dt
//   0x802AAB8C  1392  getClosestPoints
//   0x802AB0FC  1392  staticGetClosestPoints
//   0x802AB66C  1540  staticGetPenetrations
//   0x802ABC70    20  getPenetrations
//   0x802ABC84  1672  processCollision

#include <havok/hkCapsuleCapsuleAgent.h>
#include <havok/hkVector4Util.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCdPoint.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkTransform.h>

hkCapsuleCapsuleAgent* hkCapsuleCapsuleAgent::createCapsuleCapsuleAgent(void* unk0, void* unk1, void* unk2,
                                                                       hkContactMgr* contactMgr) {
    return new hkCapsuleCapsuleAgent(contactMgr);
}

void hkCapsuleCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createCapsuleCapsuleAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    capsule.symmetricA = 0;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_CAPSULE);
}

void hkCapsuleCapsuleAgent::cleanup() {
    for (int i = 0; i < 3; i++) {
        u16 key = unkC[i];
        if (key != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(key);
        }
    }
    delete this;
}

// Defined in hkCollideCapsuleUtil.o.
hkResult hkCollideCapsuleUtilClostestPointCapsVsCaps(const hkVector4* capsA, hkReal capsARadius, const hkVector4* capsB,
                                                     hkReal capsBRadius, hkReal collisionTolerance, hkContactPoint& cpoint);
void hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsA, hkReal capsARadius, const hkVector4* capsB,
                                            hkReal capsBRadius, hkContactPoint* points);

// The timer names sit outside the unit's own string pool.
extern "C" const char lbl_8040FC20[]; // "TtCapsCaps" "Et"
extern "C" char lbl_8048699C[];       // "TtCapsCaps"
extern "C" char lbl_8059EF60[3];      // "Et"

// The closest points of the two capsule axes in world space (hkResult: HK_SUCCESS when they are within the
// tolerance). TODO: clean up -- the aligned dummy stands in for Havok's aligned vector locals (copy propagation off).
static inline hkResult hkCapsuleCapsuleAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contact) {
    int dummy __attribute__((aligned(16))) = 0;
    const hkTransform& tA = bodyA.getTransform();
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();
    hkVector4 posA[2];
    hkVector4Util::transformPoints(tA, &capsA->m_vertexA, 2, posA);
    hkVector4 posB[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsB->m_vertexA, 2, posB);
    hkReal tol = input.getTolerance();
    hkReal rB = capsB->m_radius;
    hkReal rA = capsA->m_radius;
    return hkCollideCapsuleUtilClostestPointCapsVsCaps(posA, rA, posB, rB, tol, contact);
}

// The closest points of the two capsule axes, reported when the surfaces are within the tolerance.
void hkCapsuleCapsuleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20);
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkCapsuleCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) == HK_SUCCESS) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20 + 0xb);
}

void hkCapsuleCapsuleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20);
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkCapsuleCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) == HK_SUCCESS) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20 + 0xb);
}

// The capsules penetrate when their axes come closer than the sum of the radii.
void hkCapsuleCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20);
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();
    hkVector4 posA[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsA->m_vertexA, 2, posA);
    hkVector4 posB[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsB->m_vertexA, 2, posB);
    hkVector4 dA;
    dA.setSub4(posA[1], posA[0]);
    hkVector4 dB;
    dB.setSub4(posB[1], posB[0]);
    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    hkCollideTriangleUtil::closestLineSegLineSeg(posA[0], dA, posB[0], dB, result);
    hkReal rB = capsB->m_radius;
    hkReal rA = capsA->m_radius;
    hkSimdReal radiusSum = rA + rB;
    if (result.m_distanceSquared < radiusSum * radiusSum) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC20 + 0xb);
}

void hkCapsuleCapsuleAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}

// Up to three contact points of the two capsules in world space (points[i] is replaced when closer than its w).
// TODO: clean up -- the aligned dummy stands in for Havok's aligned vector locals (copy propagation off).
static inline void hkCapsuleCapsuleAgent_getManifold(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* points) {
    int dummy __attribute__((aligned(16))) = 0;
    const hkTransform& tA = bodyA.getTransform();
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();
    hkVector4 posA[2];
    hkVector4Util::transformPoints(tA, &capsA->m_vertexA, 2, posA);
    hkVector4 posB[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsB->m_vertexA, 2, posB);
    hkReal rB = capsB->m_radius;
    hkReal rA = capsA->m_radius;
    hkCollideCapsuleUtilManifoldCapsVsCaps(posA, rA, posB, rB, points);
}

// Keeps up to three contact points (the capsule manifold): each is registered with the contact manager while it is
// within the tolerance and removed again once it leaves it.
void hkCapsuleCapsuleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND(lbl_8048699C);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkContactPoint points[3];
    hkReal tol = input.getTolerance();
    points[0].m_normal.w = tol;
    points[1].m_normal.w = tol;
    points[2].m_normal.w = tol;
    hkCapsuleCapsuleAgent_getManifold(bodyA, bodyB, points);
    for (int i = 0; i < 3; i++) {
        if (points[i].m_normal.w < input.getTolerance()) {
            if (unkC[i] == 0xFFFF) {
                unkC[i] = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, points[i]);
            }
            if (unkC[i] != 0xFFFF) {
                hkProcessCdPoint& point = *output.m_firstFreeContactPoint++;
                // TODO: clean up -- 99.71: the position is copied through a reference only for the image's two source
                // pointers; the registers of the point, the slot and the two pointers are still permuted.
                const hkVector4& pos = points[i].m_position;
                point.m_contact.m_position = pos;
                point.m_contact.m_normal = points[i].m_normal;
                point.m_contactPointId = unkC[i];
            }
        } else if (unkC[i] != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(unkC[i]);
            unkC[i] = 0xFFFF;
        }
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8059EF60);
}
