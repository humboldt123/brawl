// Havok translation unit hkSphereCapsuleAgent.o (main.dol 0x802C3E88-0x802C6490).
// Not yet decompiled. Functions in address order:
//   0x802C3E88    92  __dt
//   0x802C3EE4   204  registerAgent
//   0x802C3FB0   120  createCapsuleSphereAgent
//   0x802C4028    92  __dt
//   0x802C4084   120  createSphereCapsuleAgent
//   0x802C40FC   104  cleanup
//   0x802C4164  1640  getClosestPoints
//   0x802C47CC  1640  staticGetClosestPoints
//   0x802C4E34  1100  staticGetPenetrations
//   0x802C5280    20  getPenetrations
//   0x802C5294  1768  processCollision
//   0x802C597C    72  getPenetrations
//   0x802C59C4    72  staticGetPenetrations
//   0x802C5A0C    72  getClosestPoints
//   0x802C5A54    72  staticGetClosestPoints
//   0x802C5A9C   352  staticLinearCast
//   0x802C5BFC  2100  processCollision
//   0x802C6430     4  updateShapeCollectionFilter
//   0x802C6434    92  __dt

#include <havok/hkSphereBoxAgent.h>
#include <havok/hkVector4Util.h>
#include <havok/hkSphereCapsuleAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkSphereShape.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkTransform.h>
#include <havok/hkMath.h>

// Stand-ins for the symmetric linear cast (staticLinearCast, not written yet) and the linear cast of other units.
void hkSphereCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createCapsuleSphereAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticLinearCast;
    capsule.symmetricA = 1;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);

    hkAgentFuncs sphere;
    sphere.create = (hkAgentFunc)createSphereCapsuleAgent;
    sphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    sphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    sphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    sphere.symmetricA = 0;
    sphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&sphere, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createCapsuleSphereAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSphereCapsuleAgent(contactMgr);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createSphereCapsuleAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_(contactMgr);
}

void hkSphereCapsuleAgent::cleanup() {
    u16 slot = unkC;
    if (slot != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(slot);
    }
    delete this;
}

#include <havok/hkCdPoint.h>
#include <havok/hkProcessCollisionOutput.h>

// Havok's hkMath::fabs (map name hkMath__fabs), inlined here: its parameter copy gives the target's register for |z|.
inline float(hkMath::fabs)(float x) { return (float)__fabs(x); }

// TODO: clean up -- hkVector4_sqrtInverse with the estimate kept in its own double register.
static inline hkReal hkSphereCapsuleAgent_sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// A unit vector perpendicular to in (not normalised here): the smallest lane is cleared and the other two are swapped,
// one of them negated (Havok's hkVector4Util::calculatePerpendicularVector). The w lane is left as it is.
static inline void hkSphereCapsuleAgent_calculatePerpendicularVector(const hkVector4& in, hkVector4& out) {
    int min = 0;
    int ok1 = 1;
    int ok2 = 2;
    hkReal* o = &out.x;
    hkReal a0 = (hkMath::fabs)(in.x);
    hkReal a1 = (hkMath::fabs)(in.y);
    hkReal a2 = (hkMath::fabs)(in.z);
    if (a1 < a0) {
        a0 = a1;
        ok1 = 0;
        min = 1;
    }
    if (a2 < a0) {
        ok2 = min;
        min = 2;
    }
    o[min] = 0.0f;
    o[3] = 0.0f;
    o[ok1] = in(ok2);
    o[ok2] = -in(ok1);
}

// Closest point of the capsule (B) to the sphere (A), when the surfaces are within the tolerance: the point is on the
// capsule's surface, the normal points to the sphere and its w holds the distance between the surfaces. A sphere centre
// on the capsule's segment takes any direction perpendicular to the segment.
static inline int hkSphereCapsuleAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input,
                                                      hkContactPoint& contact) {
    const hkSphereShape* sphereA = (const hkSphereShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();
    const hkTransform& tB = bodyB.getTransform();
    const hkVector4& posA = bodyA.getTransform().m_translation;
    hkVector4 posB[2];
    hkVector4Util::transformPoints(tB, &capsB->m_vertexA, 2, posB);

    hkVector4 closestPoint;
    hkCollideTriangleUtil::closestPointLineSeg(posA, posB[0], posB[1], closestPoint);
    hkVector4 aMinusB;
    aMinusB.setSub4(posA, closestPoint);
    // Declared first: the declaration order picks the two registers.
    hkReal sphereRadius;
    hkReal capsRadius;
    capsRadius = capsB->m_radius;
    sphereRadius = sphereA->m_radius;
    hkReal radiusSum = sphereRadius + capsRadius;
    hkReal checkRadius = radiusSum + input.getTolerance();
    hkReal lenSq = aMinusB.lengthSquared3();
    if (lenSq >= checkRadius * checkRadius) {
        return 0;
    }
    hkReal len;
    if (lenSq > 0.0f) {
        len = 1.0f / hkSphereCapsuleAgent_sqrtInverse(lenSq);
        contact.m_normal = aMinusB;
    } else {
        len = 0.0f;
        hkVector4 dir;
        dir.setSub4(posB[1], posB[0]);
        hkSphereCapsuleAgent_calculatePerpendicularVector(dir, contact.m_normal);
    }
    hkVector4& n = contact.m_normal;
    hkVector4& m = n;
    {
        hkReal nLenSq = m.lengthSquared3();
        hkReal inv = 0.0f;
        if (nLenSq != inv) {
            inv = hkSphereCapsuleAgent_sqrtInverse(nLenSq);
        }
        m.mul4(inv);
    }
    hkReal s = capsB->m_radius;
    s = s - len;
    contact.m_position.setAddMul4(posA, n, s);
    contact.m_normal.w = len - radiusSum;
    return 1;
}

void hkSphereCapsuleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) != 0) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

void hkSphereCapsuleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) != 0) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

// The pair penetrates when the sphere centre is closer to the capsule's segment (in world space) than the sum of
// the radii.
void hkSphereCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                                 void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    const hkSphereShape* sphereA = (const hkSphereShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();

    const hkTransform& tB = bodyB.getTransform();
    const hkVector4& posA = bodyA.getTransform().m_translation;
    hkVector4 posB[2];
    hkVector4Util::transformPoints(tB, &capsB->m_vertexA, 2, posB);

    hkVector4 closestPoint;
    hkCollideTriangleUtil::closestPointLineSeg(posA, posB[0], posB[1], closestPoint);
    hkVector4 aMinusB;
    aMinusB.setSub4(closestPoint, posA);
    hkReal capsRadius = capsB->m_radius;
    hkReal sphereRadius = sphereA->m_radius;
    const hkReal radiusSum = sphereRadius + capsRadius;
    if (aMinusB.lengthSquared3() < radiusSum * radiusSum) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

void hkSphereCapsuleAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}

// The timer names of processCollision sit in .data/.sdata, outside the unit's string pool (see hkMultiRayConvexAgent.cpp).
extern "C" char lbl_804870A0[]; // "TtSphereCapsule"
extern "C" char lbl_8059EF98[3]; // "Et"

// Keeps one contact point while the sphere is within the tolerance of the capsule: written straight into the output's
// next free point, registered with the contact manager the first time, and removed again once they separate.
// BYTES: the symmetric processCollision inlines this whole body (the unit's auto-inline limit is raised for it).
#pragma push
#pragma inline_max_auto_size(2000)
void hkSphereCapsuleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND(lbl_804870A0);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, point.m_contact) != 0) {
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
    HK_MONITOR_TIMER_COMMAND(lbl_8059EF98);
}
#pragma pop

// Symmetric wrappers: the shapes are swapped and the collector is replaced by a flipping collector on the stack.
void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereCapsuleAgent::getPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereCapsuleAgent::staticGetPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereCapsuleAgent::getClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereCapsuleAgent::staticGetClosestPoints(unk1, unk0, unk2, &flip);
}

hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::~hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_() {}

// Destructor of the symmetric box agent (map places it in this unit).
hkSymmetricAgentLinearCast_16hkSphereBoxAgent_::~hkSymmetricAgentLinearCast_16hkSphereBoxAgent_() {}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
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

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<hkSphereCapsuleAgent>(this, a, b, c, d);
}
