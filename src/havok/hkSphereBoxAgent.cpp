// Havok translation unit hkSphereBoxAgent.o (main.dol 0x802C23B8-0x802C3E88).
// Functions in address order:
//   0x802C23B8   204  registerAgent
//   0x802C2484   120  createBoxSphereAgent
//   0x802C24FC    92  __dt
//   0x802C2558   120  createSphereBoxAgent
//   0x802C25D0   104  cleanup
//   0x802C2638  1536  processCollision
//   0x802C2C38  1424  getClosestPoints
//   0x802C31C8  1424  staticGetClosestPoints
//   0x802C3758   764  staticGetPenetrations
//   0x802C3A54    20  getPenetrations
//   0x802C3A68    72  getPenetrations
//   0x802C3AB0    72  staticGetPenetrations
//   0x802C3AF8    72  getClosestPoints
//   0x802C3B40    72  staticGetClosestPoints
//   0x802C3B88   352  staticLinearCast
//   0x802C3CE8   412  processCollision
//   0x802C3E84     4  updateShapeCollectionFilter

#include <havok/hkSphereBoxAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkSphereShape.h>
#include <havok/hkBoxShape.h>
#include <havok/hkTransform.h>
#include <havok/hkSymmetricAgentProcessCollision.h>

// Stand-in for the symmetric linear cast (staticLinearCast, not written yet).
// Stand-in for hkIterativeLinearCastAgent::staticLinearCast (other unit).
void hkSphereBoxAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs box;
    box.create = (hkAgentFunc)createSphereBoxAgent;
    box.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereBoxAgent>::staticGetPenetrations;
    box.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereBoxAgent>::staticGetClosestPoints;
    box.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereBoxAgent>::staticLinearCast;
    box.symmetricA = 1;
    box.symmetricB = 0;
    dispatcher->registerCollisionAgent(&box, HK_SHAPE_BOX, HK_SHAPE_SPHERE);

    hkAgentFuncs sphere;
    sphere.create = (hkAgentFunc)createBoxSphereAgent;
    sphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    sphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    sphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    sphere.symmetricA = 0;
    sphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&sphere, HK_SHAPE_SPHERE, HK_SHAPE_BOX);
}

hkSphereBoxAgent* hkSphereBoxAgent::createBoxSphereAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSphereBoxAgent(contactMgr);
}

hkSphereBoxAgent* hkSphereBoxAgent::createSphereBoxAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast<hkSphereBoxAgent>(contactMgr);
}

void hkSphereBoxAgent::cleanup() {
    u16 slot = unkC;
    if (slot != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(slot);
    }
    delete this;
}

void hkSphereBoxAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}

#include <havok/hkCdPoint.h>
#include <havok/hkProcessCollisionOutput.h>

// Closest point of the sphere (A) to the box (B). The sphere centre is brought into box space; when it lies outside
// the box on some axis, the normal is the direction from the clamped point back to the centre (rotated to world space)
// and the pair is rejected beyond the tolerance; inside, the face with the least penetration gives the normal. The
// point is on the sphere's surface, the normal's w holds the distance between the surfaces.
static inline void hkSphereBoxAgent_copyAxis(hkVector4& dst, const hkVector4& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static inline hkBool hkSphereBoxAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                     const hkCollisionInput& input, hkContactPoint& contact) {
    hkVector4 local;
    hkVector4 absLocal;
    hkVector4 clamped;
    hkVector4 diff;
    const hkVector4& centre = ((const hkTransform*)bodyA.m_motion)->m_translation;
    local.setTransformedInversePos(*(const hkTransform*)bodyB.m_motion, centre);
    // MATCH-ONLY: declare the input and magnitude lanes separately for the inlined absolute values.
    hkReal localZ, localY;
    hkReal absX, absW, absZ, absY;
    absX = (hkReal)__fabs(local.x);
    localY = local.y;
    absY = (hkReal)__fabs(localY);
    localZ = local.z;
    absZ = (hkReal)__fabs(localZ);
    absW = (hkReal)__fabs(local.w);
    absLocal.set(absX, absY, absZ, absW);
    const hkBoxShape* box = (const hkBoxShape*)bodyB.m_shape;
    const hkSphereShape* sphere = (const hkSphereShape*)bodyA.m_shape;
    clamped.setMin4(absLocal, box->m_halfExtents);
    diff.setSub4(clamped, absLocal);
    hkReal dist;
    if (diff.compareLessThanZero4() & 0xE) {
        hkReal sphereRadius, boxRadius, invLen, len;
        // One Newton step refines the hardware estimate. The reciprocal of +inf gives zero length.
        hkReal lengthSq = diff.lengthSquared3();
        float inv;
        double estimate;
        float r;
        if (lengthSq <= 0.0f) {
            union { u32 bits; float f; } inf;
            inf.bits = 0x7f800000;
            inv = inf.f;
        } else {
            estimate = __frsqrte(lengthSq);
            r = (float)estimate;
            inv = (0.5f * r) * -(r * (lengthSq * r) - 3.0f);
        }
        len = 1.0f / inv;
        invLen = 1.0f / len;
        boxRadius = box->m_radius;
        sphereRadius = sphere->m_radius;
        diff.mul4(invLen);
        dist = len - (sphereRadius + boxRadius);
        if (dist > input.getTolerance()) {
            return false;
        }
        diff.setFlipSign4(diff, local);
        diff.setNeg4(diff);
        contact.m_normal._setRotatedDir(((const hkTransform*)bodyB.m_motion)->m_rotation, diff);
    } else {
        dist = absLocal.x - box->m_halfExtents.x;
        hkReal dy = absLocal.y - box->m_halfExtents.y;
        hkReal dz = absLocal.z - box->m_halfExtents.z;
        int axis;
        if (dist > dy) {
            if (dist > dz) {
                axis = 0;
                hkSphereBoxAgent_copyAxis(contact.m_normal, ((const hkTransform*)bodyB.m_motion)->m_rotation.m_col0);
            } else {
                dist = dz;
                axis = 2;
                hkSphereBoxAgent_copyAxis(contact.m_normal, ((const hkTransform*)bodyB.m_motion)->m_rotation.m_col2);
            }
        } else if (dy > dz) {
            dist = dy;
            axis = 1;
            hkSphereBoxAgent_copyAxis(contact.m_normal, ((const hkTransform*)bodyB.m_motion)->m_rotation.m_col1);
        } else {
            dist = dz;
            axis = 2;
            hkSphereBoxAgent_copyAxis(contact.m_normal, ((const hkTransform*)bodyB.m_motion)->m_rotation.m_col2);
        }
        if (local(axis) < 0.0f) {
            contact.m_normal.setNeg4(contact.m_normal);
        }
        hkReal sphereRadius, boxRadius;
        boxRadius = box->m_radius;
        sphereRadius = sphere->m_radius;
        dist = dist - boxRadius - sphereRadius;
    }
    hkReal sphereR = sphere->m_radius;
    contact.m_position.setAddMul4(centre, contact.m_normal, -dist - sphereR);
    contact.m_normal.w = dist;
    return true;
}

static inline void hkSphereBoxAgent_getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                                    void* collector) {
    HK_TIMER_BEGIN("SphereBox");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereBoxAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact)) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

// Keeps one contact point while the sphere is within the tolerance of the box: written straight into the output's next
// free point, registered with the contact manager the first time, and removed again once they separate.
void hkSphereBoxAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_TIMER_BEGIN("SphereBox");
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
    if (hkSphereBoxAgent_getClosestPoint(bodyA, bodyB, input, point.m_contact)) {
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
    HK_TIMER_END();
}

void hkSphereBoxAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_TIMER_BEGIN("SphereBox");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereBoxAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact)) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

void hkSphereBoxAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    // MATCH-ONLY: the static query assigns the stream and its bounds to different registers.
    HK_TIMER_BEGIN_DECL("SphereBox");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereBoxAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact)) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

// Reports the pair when the sphere centre is closer to the box than the sum of the two convex radii.
// The centre is brought into box space, clamped to the half extents (keeping its signs) and moved back.
void hkSphereBoxAgent::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    HK_TIMER_BEGIN("SphereBox");

    const hkSphereShape* sphere = (const hkSphereShape*)(&unk0)->m_shape;
    const hkBoxShape* box = (const hkBoxShape*)(&unk1)->m_shape;
    const hkVector4& centre = ((const hkTransform*)(&unk0)->m_motion)->m_translation;

    hkVector4 local;
    local.setTransformedInversePos(*(const hkTransform*)(&unk1)->m_motion, centre);
    hkVector4 clamped;
    clamped.setAbs4(local);
    clamped.setMin4(clamped, box->m_halfExtents);
    clamped.setFlipSign4(clamped, local);

    hkVector4 nearest;
    nearest._setTransformedPos(*(const hkTransform*)(&unk1)->m_motion, clamped);
    hkVector4 offset;
    offset.setSub4(nearest, centre);
    hkReal distSq = offset.lengthSquared3();
    hkReal radius = sphere->m_radius + box->m_radius;
    if (distSq < radius * radius) {
        ((hkCdBodyPairCollector*)unk3)->addCdBodyPair(unk0, unk1);
    }
    HK_TIMER_END();
}
