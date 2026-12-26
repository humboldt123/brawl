// Havok translation unit hkSphereTriangleAgent.o (main.dol 0x802C6F98-0x802C8E9C).
// Not yet decompiled. Functions in address order:
//   0x802C6F98   204  registerAgent
//   0x802C7064   184  createTriangleSphereAgent
//   0x802C711C    92  __dt
//   0x802C7178   168  createSphereTriangleAgent
//   0x802C7220   104  cleanup
//   0x802C7288  1116  getClosestPoints
//   0x802C76E4  1136  staticGetClosestPoints
//   0x802C7B54   432  getPenetrations
//   0x802C7D04   440  staticGetPenetrations
//   0x802C7EBC  1240  processCollision
//   0x802C8394    72  getPenetrations
//   0x802C83DC    72  staticGetPenetrations
//   0x802C8424    72  getClosestPoints
//   0x802C846C    72  staticGetClosestPoints
//   0x802C84B4   352  staticLinearCast
//   0x802C8614  1572  processCollision
//   0x802C8C38     4  updateShapeCollectionFilter
//   0x802C8C3C    92  __dt
//   0x802C8C98   216  addCdPoint
//   0x802C8D70   216  addCdPoint
//   0x802C8E48    84  addCdBodyPair

#include <havok/hkSphereTriangleAgent.h>
#include <havok/hkVector4Util.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkSphereShape.h>
#include <havok/hkTriangleShape.h>
#include <havok/hkTransform.h>
#include <havok/hkCollideTriangleUtil.h>

typedef hkCollideTriangleUtil::ClosestPointTriangleResult hkClosestPointTriangleResult;
// Stand-ins for the symmetric linear cast and the linear cast of other units (staticLinearCast not written yet).
void hkSphereTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs triangle;
    triangle.create = (hkAgentFunc)createTriangleSphereAgent;
    triangle.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticGetPenetrations;
    triangle.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticGetClosestPoints;
    triangle.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticLinearCast;
    triangle.symmetricA = 1;
    triangle.symmetricB = 0;
    dispatcher->registerCollisionAgent(&triangle, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);

    hkAgentFuncs sphere;
    sphere.create = (hkAgentFunc)createSphereTriangleAgent;
    sphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    sphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    sphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    sphere.symmetricA = 0;
    sphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&sphere, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
}

// The create functions inline this; the dead `mr r30, r3` there is the object pointer kept for the exception cleanup
// of the base (the unit is built with -Cpp_exceptions on).
hkSphereTriangleAgent::hkSphereTriangleAgent(const hkCdBody& triangleBody, hkContactMgr* contactMgr)
    : hkIterativeLinearCastAgent((int)contactMgr) {
    unkC = 0xFFFF;
    const hkTriangleShape* triangle = (const hkTriangleShape*)triangleBody.m_shape;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->m_vertexA, (hkVector4*)unk10);
}

hkSphereTriangleAgent* hkSphereTriangleAgent::createTriangleSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                        hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_(bodyA, contactMgr);
}

hkSphereTriangleAgent* hkSphereTriangleAgent::createSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                        hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSphereTriangleAgent(bodyB, contactMgr);
}

#include <havok/hkCdPoint.h>

#pragma push
#pragma fp_contract on
// Closest point of the triangle (B) to the sphere (A) in world space, when the surfaces are within the tolerance:
// the point is on the triangle's surface, the normal points to the sphere and its w holds the distance between the
// surfaces. Returns 0 when there is none, 1 when the closest point is inside the triangle, 2 when it is on an edge.
static inline int hkSphereTriangleAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkVector4& cache,
                                                       const hkCollisionInput& input, hkContactPoint& contact) {
    const hkTriangleShape* triangle = (const hkTriangleShape*)bodyB.m_shape;
    const hkSphereShape* sphere = (const hkSphereShape*)bodyA.m_shape;
    const hkVector4& centre = ((const hkTransform*)bodyA.m_motion)->m_translation;
    hkVector4 vertices[3];
    const hkVector4* triVerts = &triangle->m_vertexA;
    hkVector4Util::transformPoints(*(const hkTransform*)bodyB.m_motion, triVerts, 3, vertices);
    hkClosestPointTriangleResult result;
    int where = hkCollideTriangleUtil::closestPointTriangle(centre, vertices, cache, result);
    hkReal triangleRadius = triangle->m_radius;
    hkSimdReal radiusSum = sphere->m_radius + triangleRadius;
    hkReal dist = result.m_distance;
    if (dist < radiusSum + input.getTolerance()) {
        hkReal d = triangleRadius - dist;
        hkReal sep = dist - radiusSum;
        contact.m_position.setAddMul4(centre, result.m_hitDirection, d);
        contact.m_normal = result.m_hitDirection;
        contact.m_normal.w = sep;
        if (where == 0) {
            return 1;
        }
        return 2;
    }
    return 0;
}
#pragma pop

void hkSphereTriangleAgent::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    HK_TIMER_BEGIN("SphereTri");
    hkCdPoint event;
    event.m_cdBodyA = &unk0;
    event.m_cdBodyB = &unk1;
    if (hkSphereTriangleAgent_getClosestPoint(unk0, unk1, *(const hkVector4*)unk10, unk2, event.m_contact) != 0) {
        ((hkCdPointCollector*)unk3)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

void hkSphereTriangleAgent::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    HK_TIMER_BEGIN("SphereTri");
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&((const hkTriangleShape*)unk1.m_shape)->m_vertexA, (hkVector4*)cache);
    hkCdPoint event;
    event.m_cdBodyA = &unk0;
    event.m_cdBodyB = &unk1;
    if (hkSphereTriangleAgent_getClosestPoint(unk0, unk1, *(const hkVector4*)cache, unk2, event.m_contact) != 0) {
        ((hkCdPointCollector*)unk3)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

#include <havok/hkProcessCollisionOutput.h>

// The timer names of processCollision sit in .data/.sdata, outside the unit's string pool (see hkMultiRayConvexAgent.cpp).
extern "C" char lbl_80487168[]; // "TtSphereTri"
extern "C" char lbl_8059EFA0[3]; // "Et"

// Keeps one contact point while the sphere is within the tolerance of the triangle: written straight into the output's
// next free point, registered with the contact manager the first time, and removed again once they separate.
// BYTES: the symmetric processCollision inlines this whole body (the unit's auto-inline limit is raised for it).
#pragma push
#pragma inline_max_auto_size(2000)
void hkSphereTriangleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND(lbl_80487168);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
    if (hkSphereTriangleAgent_getClosestPoint(bodyA, bodyB, *(const hkVector4*)unk10, input, point.m_contact) != 0) {
        if (unkC == 0xFFFF) {
            unkC = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, point.m_contact);
        }
        if (unkC != 0xFFFF) {
            point.m_contactPointId = unkC;
            output.m_firstFreeContactPoint++;
        }
    } else if (unkC != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(unkC);
        unkC = 0xFFFF;
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8059EFA0);
}
#pragma pop

// Reports the pair when the closest point of the triangle to the sphere centre (in the triangle's frame) is closer
// than the sum of the radii. The agent keeps the triangle cache at 0x10; the static form builds it on the stack.
void hkSphereTriangleAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    HK_TIMER_BEGIN("SphereTri");
    const hkSphereShape* sphere = (const hkSphereShape*)(&unk0)->m_shape;
    const hkTriangleShape* triangle = (const hkTriangleShape*)(&unk1)->m_shape;

    hkVector4 centre;
    centre._setTransformedInversePos(*(const hkTransform*)(&unk1)->m_motion,
                                     ((const hkTransform*)(&unk0)->m_motion)->m_translation);
    hkClosestPointTriangleResult result;
    hkCollideTriangleUtil::closestPointTriangle(centre, &triangle->m_vertexA, *(const hkVector4*)unk10, result);
    hkReal triangleRadius = triangle->m_radius;
    hkReal sphereRadius = sphere->m_radius;
    hkReal radius = sphereRadius + triangleRadius;
    if (result.m_distance < radius) {
        ((hkCdBodyPairCollector*)unk3)->addCdBodyPair(unk0, unk1);
    }
    HK_TIMER_END();
}

void hkSphereTriangleAgent::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    HK_TIMER_BEGIN("SphereTri");
    const hkSphereShape* sphere = (const hkSphereShape*)(&unk0)->m_shape;
    const hkTriangleShape* triangle = (const hkTriangleShape*)(&unk1)->m_shape;
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->m_vertexA, (hkVector4*)cache);

    hkVector4 centre;
    centre._setTransformedInversePos(*(const hkTransform*)(&unk1)->m_motion,
                                     ((const hkTransform*)(&unk0)->m_motion)->m_translation);
    hkClosestPointTriangleResult result;
    hkCollideTriangleUtil::closestPointTriangle(centre, &triangle->m_vertexA, *(const hkVector4*)cache, result);
    hkReal triangleRadius = triangle->m_radius;
    hkReal sphereRadius = sphere->m_radius;
    hkReal radius = sphereRadius + triangleRadius;
    if (result.m_distance < radius) {
        ((hkCdBodyPairCollector*)unk3)->addCdBodyPair(unk0, unk1);
    }
    HK_TIMER_END();
}

void hkSphereTriangleAgent::cleanup() {
    u16 slot = unkC;
    if (slot != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(slot);
    }
    delete this;
}

// Symmetric wrappers: the shapes are swapped and the collector is replaced by a flipping collector on the stack.
void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereTriangleAgent::getPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereTriangleAgent::staticGetPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereTriangleAgent::getClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereTriangleAgent::staticGetClosestPoints(unk1, unk0, unk2, &flip);
}

hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::~hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_() {}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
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

void hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<hkSphereTriangleAgent>(this, a, b, c, d);
}

// Shape from https://github.com/jj-link/brawl src/havok/fn_802C8E48.cpp.
// TODO: cleanup (shape from jj-link/brawl fn_802C8E48)
void hkSymmetricAgentFlipBodyCollector::addCdBodyPair(void* bodyA, void* bodyB) {
    hkCdBodyPairCollector* collector = (hkCdBodyPairCollector*)unk8;
    collector->addCdBodyPair(*(const hkCdBody*)bodyB, *(const hkCdBody*)bodyA);
    unk4 = ((hkCdBodyPairCollector*)unk8)->m_earlyOut.m_bool;
}

// The point on the other body: moved along the normal by the distance, the normal reversed.
void hkSymmetricAgentFlipCollector::addCdPoint(const hkCdPoint* point) {
    hkCdPoint flipped;
    const hkCdBody* bodyA = point->m_cdBodyA;
    flipped.m_cdBodyA = point->m_cdBodyB;
    flipped.m_cdBodyB = bodyA;
    hkVector4 distance;
    distance.setAll(point->m_contact.m_normal.w);
    flipped.m_contact.m_position.x = point->m_contact.m_normal.x * distance.x + point->m_contact.m_position.x;
    flipped.m_contact.m_position.y = point->m_contact.m_normal.y * distance.y + point->m_contact.m_position.y;
    flipped.m_contact.m_position.z = point->m_contact.m_normal.z * distance.z + point->m_contact.m_position.z;
    flipped.m_contact.m_position.w = point->m_contact.m_normal.w * distance.w + point->m_contact.m_position.w;
    flipped.m_contact.m_normal.setNeg3(point->m_contact.m_normal);
    unk8->addCdPoint(&flipped);
    unk4 = unk8->m_earlyOutDistance;
}

void hkSymmetricAgentFlipCastCollector::addCdPoint(const hkCdPoint* point) {
    hkCdPoint flipped;
    flipped.m_cdBodyB = point->m_cdBodyA;
    flipped.m_cdBodyA = point->m_cdBodyB;
    flipped.m_contact.m_position.setAddMul4(point->m_contact.m_position, m_path, point->m_contact.m_normal.w);
    flipped.m_contact.m_normal.setNeg4(point->m_contact.m_normal);
    flipped.m_contact.m_normal.w = point->m_contact.m_normal.w;
    m_collector->addCdPoint(&flipped);
    m_earlyOutDistance = m_collector->m_earlyOutDistance;
}
