// Havok translation unit hkCapsuleTriangleAgent.o (main.dol 0x802AC30C-0x802AEE5C).
// Functions in address order:
//   0x802AC30C   204  registerAgent
//   0x802AC3D8   192  createTriangleCapsuleAgent
//   0x802AC498    92  __dt
//   0x802AC4F4   176  createCapsuleTriangleAgent
//   0x802AC5A4   144  cleanup
//   0x802AC634  1552  getClosestPoints
//   0x802ACC44  1588  staticGetClosestPoints
//   0x802AD278  1400  getPenetrations
//   0x802AD7F0  1424  staticGetPenetrations
//   0x802ADD80  1624  processCollision
//   0x802AE3D8    72  getPenetrations
//   0x802AE420    72  staticGetPenetrations
//   0x802AE468    72  getClosestPoints
//   0x802AE4B0    72  staticGetClosestPoints
//   0x802AE4F8   352  staticLinearCast
//   0x802AE658  1956  processCollision
//   0x802AEDFC     4  updateShapeCollectionFilter
//   0x802AEE00    92  __dt

#include <havok/hkCapsuleTriangleAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkTriangleShape.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkCdPoint.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkTransform.h>
#include <havok/hkVector4Util.h>

hkCapsuleTriangleAgent::hkCapsuleTriangleAgent(const hkCdBody& triangleBody, hkContactMgr* contactMgr)
    : hkIterativeLinearCastAgent((int)contactMgr) {
    unkC[0] = 0xFFFF;
    unkC[1] = 0xFFFF;
    unkC[2] = 0xFFFF;
    const hkTriangleShape* triangle = (const hkTriangleShape*)triangleBody.m_shape;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&triangle->m_vertexA,
                                                           *(hkCollideTriangleUtil::PointTriangleDistanceCache*)unk14);
}

hkCapsuleTriangleAgent* hkCapsuleTriangleAgent::createTriangleCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                          hkCollisionInput& input,
                                                                          hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_(bodyA, contactMgr);
}

hkCapsuleTriangleAgent* hkCapsuleTriangleAgent::createCapsuleTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                          hkCollisionInput& input,
                                                                          hkContactMgr* contactMgr) {
    return new hkCapsuleTriangleAgent(bodyB, contactMgr);
}

void hkCapsuleTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs triangle;
    triangle.create = (hkAgentFunc)createTriangleCapsuleAgent;
    triangle.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticGetPenetrations;
    triangle.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticGetClosestPoints;
    triangle.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticLinearCast;
    triangle.symmetricA = 1;
    triangle.symmetricB = 0;
    dispatcher->registerCollisionAgent(&triangle, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);

    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createCapsuleTriangleAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    capsule.symmetricA = 0;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}

void hkCapsuleTriangleAgent::cleanup() {
    for (int i = 0; i < 3; i++) {
        u16 key = unkC[i];
        if (key != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(key);
        }
    }
    delete this;
}

// Defined in hkCollideCapsuleUtil.o.
void hkCollideCapsuleUtilCapsVsTri(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* triVertices,
                                   hkReal triBRadius, const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                   hkReal collisionTolerance, int searchManifold, hkContactPoint* points);

// The timer names sit outside the unit's own string pool.
extern "C" const char lbl_8040FC30[]; // "TtCapsTriangle" "Et"
extern "C" char lbl_80486A20[];       // "TtCapsTriangle"
extern "C" char lbl_8059EF68[3];      // "Et"

// The capsule (A) and triangle (B) in world space, and the contacts between them (points[0] for the capsule's axis,
// points[1] / points[2] for its ends when searchManifold is set). TODO: clean up -- the aligned dummy stands in for
// Havok's aligned vector locals (copy propagation off).
static inline void hkCapsuleTriangleAgent_calcContacts(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                      const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                                      const hkCollisionInput& input, int searchManifold, hkContactPoint* points) {
    int dummy __attribute__((aligned(16))) = 0;
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    hkVector4 triPoints[3];
    hkVector4 capsPoints[2];
    const hkTriangleShape* triB = (const hkTriangleShape*)bodyB.getShape();
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsA->m_vertexA, 2, capsPoints);
    hkVector4Util::transformPoints(bodyB.getTransform(), triB->getVertices(), 3, triPoints);
    hkReal tol = input.getTolerance();
    hkReal rA = capsA->m_radius;
    hkReal rB = triB->m_radius;
    hkCollideCapsuleUtilCapsVsTri(capsPoints, rA, triPoints, rB, cache, tol, searchManifold, points);
}

// The closer of the two contacts, when it is within the tolerance. points has three slots (the image's stack
// frame), of which this query fills two.
static inline int hkCapsuleTriangleAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                        const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                                        const hkCollisionInput& input, hkContactPoint* points,
                                                        hkContactPoint& contact) {
    hkCapsuleTriangleAgent_calcContacts(bodyA, bodyB, cache, input, 0, points);
    // MATCH-ONLY: declared d1 first for the image's register order.
    hkReal d1, d0;
    d0 = points[0].m_normal.w;
    d1 = points[1].m_normal.w;
    if (d0 < d1) {
        if (d0 < input.getTolerance()) {
            contact = points[0];
            // MATCH-ONLY: the distance is written again from the local, as the image does.
            contact.m_normal.w = d0;
            return 1;
        }
    } else if (d1 < input.getTolerance()) {
        contact = points[1];
        contact.m_normal.w = d1;
        return 1;
    }
    return 0;
}

void hkCapsuleTriangleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30);
    hkContactPoint points[3];
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkCapsuleTriangleAgent_getClosestPoint(bodyA, bodyB, *(const hkCollideTriangleUtil::PointTriangleDistanceCache*)unk14,
                                               input, points, event.m_contact)) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30 + 0xf);
}

void hkCapsuleTriangleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30);
    hkCollideTriangleUtil::PointTriangleDistanceCache cache;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&((const hkTriangleShape*)bodyB.getShape())->m_vertexA, cache);
    hkContactPoint points[3];
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkCapsuleTriangleAgent_getClosestPoint(bodyA, bodyB, cache, input, points, event.m_contact)) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30 + 0xf);
}

// The pair penetrates when either contact has a negative distance.
void hkCapsuleTriangleAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30);
    hkContactPoint points[3];
    hkCapsuleTriangleAgent_calcContacts(bodyA, bodyB, *(const hkCollideTriangleUtil::PointTriangleDistanceCache*)unk14, input, 0, points);
    hkReal d0 = points[0].m_normal.w;
    hkReal d1 = points[1].m_normal.w;
    if (d0 < 0.0f || d1 < 0.0f) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30 + 0xf);
}

void hkCapsuleTriangleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30);
    hkCollideTriangleUtil::PointTriangleDistanceCache cache;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&((const hkTriangleShape*)bodyB.getShape())->m_vertexA, cache);
    hkContactPoint points[3];
    hkCapsuleTriangleAgent_calcContacts(bodyA, bodyB, cache, input, 0, points);
    hkReal d0 = points[0].m_normal.w;
    hkReal d1 = points[1].m_normal.w;
    if (d0 < 0.0f || d1 < 0.0f) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FC30 + 0xf);
}

#pragma push
#pragma inline_max_auto_size(2000)
// Keeps up to three contact points (the capsule's axis and its two ends against the triangle): each is registered
// with the contact manager while it is within the tolerance and removed again once it leaves it.
void hkCapsuleTriangleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND(lbl_80486A20);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkContactPoint points[3];
    hkCapsuleTriangleAgent_calcContacts(bodyA, bodyB, *(const hkCollideTriangleUtil::PointTriangleDistanceCache*)unk14, input, 1, points);
    for (int i = 0; i < 3; i++) {
        if (points[i].m_normal.w < input.getTolerance()) {
            if (unkC[i] == 0xFFFF) {
                unkC[i] = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, points[i]);
            }
            if (unkC[i] != 0xFFFF) {
                hkProcessCdPoint& point = *output.m_firstFreeContactPoint++;
                // TODO: clean up -- the position is copied through a reference only for the image's two source
                // pointers (see hkCapsuleCapsuleAgent.cpp).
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
    HK_MONITOR_TIMER_COMMAND(lbl_8059EF68);
}
#pragma pop

// Symmetric wrappers: the shapes are swapped and the collector is replaced by a flipping collector on the stack.
void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2,
                                                                          void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkCapsuleTriangleAgent::getPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2,
                                                                                void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkCapsuleTriangleAgent::staticGetPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2,
                                                                           void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkCapsuleTriangleAgent::getClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2,
                                                                                 void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkCapsuleTriangleAgent::staticGetClosestPoints(unk1, unk0, unk2, &flip);
}

hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::~hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_() {}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkIterativeLinearCastAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkIterativeLinearCastAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

#include <havok/hkSymmetricAgentProcessCollision.h>

// The contact seen from the other body: the point moves along the normal by the distance and the normal flips.
static inline void hkCapsuleTriangleAgent_flipContact(hkContactPoint& contact) {
    hkVector4 dist;
    dist.setAll(contact.m_normal.w);
    contact.m_position.x += contact.m_normal.x * dist.x;
    contact.m_position.y += contact.m_normal.y * dist.y;
    contact.m_position.z += contact.m_normal.z * dist.z;
    contact.m_position.w += contact.m_normal.w * dist.w;
    contact.m_normal.x = -contact.m_normal.x;
    contact.m_normal.y = -contact.m_normal.y;
    contact.m_normal.z = -contact.m_normal.z;
}

// BYTES: hkCapsuleTriangleAgent::processCollision is inlined here (the unit's auto-inline limit is raised for it).
// TODO: clean up -- hkSymmetricAgent_processCollision written out in place: one inline level less gives the image's
// stack slot order.
void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkProcessCollisionOutput* output = (hkProcessCollisionOutput*)d;
    hkProcessCdPoint* cp = output->m_firstFreeContactPoint;
    hkReal toiTime = output->m_toi.m_time;
    hkCapsuleTriangleAgent::processCollision(b, a, c, d);
    for (; cp < output->m_firstFreeContactPoint; cp++) {
        hkCapsuleTriangleAgent_flipContact(cp->m_contact);
    }
    if (toiTime != output->m_toi.m_time) {
        output->m_toi.m_contact.m_normal.x = -output->m_toi.m_contact.m_normal.x;
        output->m_toi.m_contact.m_normal.y = -output->m_toi.m_contact.m_normal.y;
        output->m_toi.m_contact.m_normal.z = -output->m_toi.m_contact.m_normal.z;
        output->m_toi.m_gskCache.flip();
    }
}

void hkSymmetricAgentLinearCast_22hkCapsuleTriangleAgent_::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b,
                                                                                      hkCollisionInput& c) {}
