// Havok translation unit hkGskBaseAgent.o (main.dol 0x802B1938-0x802B2870).
// Functions in address order:
//   0x802B1938     4  processCollision
//   0x802B193C   304  __ct
//   0x802B1A6C    32  invalidateTim
//   0x802B1A8C    32  cleanup
//   0x802B1AAC    92  __dt
//   0x802B1B08    52  warpTime
//   0x802B1B3C   256  calcSeparatingNormal
//   0x802B1C3C  1284  staticGetClosestPoints
//   0x802B2140   848  getPenetrations
//   0x802B2490   568  staticGetPenetrations
//   0x802B26C8   424  getClosestPoints

#include <havok/hkGskBaseAgent.h>
#include <havok/hkCollidable.h>
#include <havok/hkShape.h>
#include <havok/hkShapeType.h>
#include <havok/hkTransform.h>
#include <havok/hkGskCache.h>


hkGskBaseAgent::hkGskBaseAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr) : hkIterativeLinearCastAgent((int)contactMgr) {
    hkTransform relative;
    hkShape* shapeA = bodyA.m_shape;
    hkShape* shapeB = bodyB.m_shape;
    // a motion state starts with its hkTransform, so the pointers can be used as transforms directly
    const hkTransform& tb = *(const hkTransform*)bodyB.m_motion;
    const hkTransform& ta = *(const hkTransform*)bodyA.m_motion;
    relative.setMulInverseMul(ta, tb);
    if (shapeB->getType() == HK_SHAPE_TRIANGLE) {
        m_cache.initTriangle((const hkConvexShape*)shapeA, (const hkConvexShape*)shapeB, relative);
    } else {
        m_cache.init((const hkConvexShape*)shapeA, (const hkConvexShape*)shapeB, relative);
    }
    m_separatingNormal.z = 0.0f;
    m_separatingNormal.y = 0.0f;
    m_separatingNormal.x = 0.0f;
    m_separatingNormal.w = -1.0f;
    unk18 = -1.0f;
    // BYTES: the depths are read into hkSimdReal locals (propagation off, as in the target), each right after its walk.
    hkSimdReal valueA = ((const hkCollidable*)bodyA.getRootCollidable())->m_allowedPenetrationDepth;
    hkSimdReal valueB = ((const hkCollidable*)bodyB.getRootCollidable())->m_allowedPenetrationDepth;
    unk1C = valueA < valueB ? valueA : valueB;
}

void hkGskBaseAgent::processCollision(const hkCdBody& unk0, const hkCdBody& unk1, hkProcessCollisionInput& unk2, void* unk3) {}

void hkGskBaseAgent::invalidateTim(void* arg) {
    m_separatingNormal.w = 0.0f;
    m_separatingNormal.z = 0.0f;
    m_separatingNormal.y = 0.0f;
    m_separatingNormal.x = 0.0f;
    unk18 = -1.0f;
}

void hkGskBaseAgent::cleanup() {
    delete this;
}

void hkGskBaseAgent::warpTime(float oldTime, float newTime, void* arg) {
    if (unk18 == oldTime) {
        unk18 = newTime;
    } else {
        unk18 = -1.0f;
        m_separatingNormal.w = 0.0f;
        m_separatingNormal.z = 0.0f;
        m_separatingNormal.y = 0.0f;
        m_separatingNormal.x = 0.0f;
    }
}

#include <havok/hkConvexShape.h>
#include <havok/hkGsk.h>
#include <havok/hkTransform.h>

// The separating plane of the solver's simplex at the transforms of the two bodies: the normal in world space, w the
// distance between the surfaces. HYPOTHESIS: tolerance (it is not used).
void hkGskBaseAgent::calcSeparatingNormal(const hkCdBody& bodyA, const hkCdBody& bodyB, hkGsk& gsk, hkReal tolerance,
                                          hkVector4& separatingNormalOut) {
    hkTransform aTb;
    hkVector4 separation;
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    gsk.getClosestFeature(shapeA, shapeB, aTb, separation);
    separatingNormalOut._setRotatedDir(bodyA.getTransform().getRotation(), separation);
    hkReal radiusA = shapeA->m_radius;
    hkReal radiusB = shapeB->m_radius;
    separatingNormalOut.w = separation.w - radiusA - radiusB;
}

#include <havok/hkCdPoint.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkMonitorStream.h>

#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkConvexShape.h>
#include <havok/hkGsk.h>

// Result of hkGskBaseAgent_getClosestPoint (one stack object in staticGetClosestPoints: the normal is written at
// 0x40 through the same base register). HYPOTHESIS: the names.
struct hkGskClosestPointOutput {
    hkGskClosestDistance m_closest; // 0x00
    hkVector4 m_pointInB;           // 0x30
    hkVector4 m_normal;             // 0x40
};

// The closest points of the two convex shapes from the cache's simplex: the closest feature of the GSK, turned into
// a closest distance between the surfaces (minus both convex radii). Within the tolerance it returns the point on
// A's surface (in A's space), the point on B's surface in B's space and the normal in world space.
// BYTES: an inline function with external linkage: its "StGsk" split is the weak .sdata literal named after it.
// HYPOTHESIS: the function name.
inline hkBool hkGskBaseAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                             const hkTransform& aTb, hkGskCache& cache, hkGskClosestPointOutput& out) {
    HK_MONITOR_TIMER_COMMAND_DECL("StGsk");
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
    hkGsk gsk;
    gsk.m_dimA = cache.m_dimA;
    gsk.m_dimB = cache.m_dimB;
    gsk.unk8 = cache.unkA;
    gsk.unkC = cache.unkB;
    gsk.unk14 = 0;
    shapeA->convertVertexIdsToVertices(&cache.m_vertices[0], gsk.m_dimA, gsk.verticesA());
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.verticesB());
    hkVector4 separation;
    if (gsk.getClosestFeature(shapeA, shapeB, aTb, separation) == 0) {
        gsk.convertFeatureToClosestDistance(separation, out.m_closest);
        out.m_normal.setRotatedDir(bodyA.getTransform().getRotation(), out.m_closest.m_normal);
        hkReal radiusA = shapeA->m_radius;
        hkReal radiusB = shapeB->m_radius;
        hkSimdReal dist = out.m_closest.m_distance - radiusA - radiusB;
        out.m_closest.m_distance = dist;
        if (dist < input.getTolerance()) {
            out.m_closest.m_position.addMul4(-shapeA->m_radius, out.m_closest.m_normal);
            hkVector4 pointB;
            pointB.setAddMul4(out.m_closest.m_position, out.m_closest.m_normal, -dist);
            out.m_pointInB._setTransformedInversePos(aTb, pointB);
            return true;
        }
    }
    return false;
}

// TODO: clean up: draft (98%); the two timer brackets and the contact point colour their registers differently,
// and the position transform is spelled out (the vy/vx/vz load order) instead of _setTransformedPos.
void hkGskBaseAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                            void* collector) {
    HK_TIMER_BEGIN_DECL("Gsk");
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkGskCache cache;
    if (shapeB->getType() == HK_SHAPE_TRIANGLE) {
        cache.initTriangle(shapeA, shapeB, aTb);
    } else {
        cache.init(shapeA, shapeB, aTb);
    }
    hkGskClosestPointOutput out;
    if (hkGskBaseAgent_getClosestPoint(bodyA, bodyB, input, aTb, cache, out)) {
        hkCdPoint event;
        event.m_cdBodyA = &bodyA;
        event.m_cdBodyB = &bodyB;
        {
            const hkTransform& t = bodyB.getTransform();
            const hkRotation& r = t.m_rotation;
            const hkVector4& v = out.m_pointInB;
            hkVector4& o = event.m_contact.m_position;
            hkReal vy = v.y;
            hkReal vx = v.x;
            hkReal vz = v.z;
            o.x = t.m_translation.x + (vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x);
            o.y = t.m_translation.y + (vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y);
            o.z = t.m_translation.z + (vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z);
            o.w = 0.0f;
        }
        event.m_contact.m_normal = out.m_normal;
        event.m_contact.m_normal.w = out.m_closest.m_distance;
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

// Penetration test of two convex shapes: the GSK closest feature, then the distance between the surfaces
// (minus both convex radii). A failed feature search counts as a penetration.
void hkGskBaseAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                           void* collector) {
    HK_TIMER_BEGIN("Gsk");
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkGskCache cache;
    if (shapeB->getType() == HK_SHAPE_TRIANGLE) {
        cache.initTriangle(shapeA, shapeB, aTb);
    } else {
        cache.init(shapeA, shapeB, aTb);
    }
    hkGsk gsk;
    gsk.unk10 = 1;
    gsk.m_dimA = cache.m_dimA;
    gsk.m_dimB = cache.m_dimB;
    gsk.unk8 = cache.unkA;
    gsk.unkC = cache.unkB;
    gsk.unk14 = 0;
    shapeA->convertVertexIdsToVertices(&cache.m_vertices[0], gsk.m_dimA, gsk.verticesA());
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.verticesB());
    hkVector4 separation;
    int result = gsk.getClosestFeature(shapeA, shapeB, aTb, separation);
    HK_TIMER_END();
    if (result == 0) {
        hkReal radiusA = shapeA->m_radius;
        hkReal radiusB = shapeB->m_radius;
        if (separation.w - radiusA - radiusB < 0.0f) {
            ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
        }
    } else {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
}


// The penetration test with the agent's cached simplex; the separating normal (rotated into world space, w the
// distance between the surfaces) is kept for the agent. A failed feature search clears it and counts as a
// penetration.
void hkGskBaseAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                     void* collector) {
    HK_TIMER_BEGIN_LIST("Gsk", "tim");
    HK_TIMER_SPLIT_LIST("SepNormal");
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkGsk gsk;
    gsk.unk10 = 1;
    gsk.m_dimA = m_cache.m_dimA;
    gsk.m_dimB = m_cache.m_dimB;
    gsk.unk8 = m_cache.unkA;
    gsk.unkC = m_cache.unkB;
    gsk.unk14 = 0;
    shapeA->convertVertexIdsToVertices(&m_cache.m_vertices[0], gsk.m_dimA, gsk.verticesA());
    shapeB->convertVertexIdsToVertices(&m_cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.verticesB());
    hkVector4 separation;
    int result = gsk.getClosestFeature(shapeA, shapeB, aTb, separation);
    if (gsk.unk14) {
        gsk.exitAndExportCacheImpl(&m_cache);
    }
    hkVector4& normal = m_separatingNormal;
    if (result == 0) {
        const hkRotation& r = bodyA.getTransform().getRotation();
        hkReal vx = separation.x;
        hkReal vy = separation.y;
        hkReal vz = separation.z;
        hkReal radiusA = shapeA->m_radius;
        hkReal radiusB = shapeB->m_radius;
        // BYTES: hkSimdReal (the aligned scalar type) turns copy propagation off, as the timer form and the array
        // constructor loops of the gsk show.
        hkSimdReal dist = separation.w - radiusA - radiusB;
        normal.x = vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x;
        normal.y = vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y;
        normal.z = vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z;
        normal.w = dist;
        if (dist < 0.0f) {
            ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
        }
    } else {
        normal.setZero4();
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END_LIST();
}

void hkGskBaseAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                      void* collector) {
    HK_TIMER_BEGIN("Gsk");
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkCdPoint event;
    hkGskClosestPointInput in;
    hkContactPoint contact;
    in.m_shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    in.m_shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    in.m_aTb = &aTb;
    in.m_transformA = &bodyA.getTransform();
    in.m_tolerance = input.getTolerance();
    if (hkGsk::getClosestPoint(in, m_cache, contact.m_normal, contact.m_position) == 0) {
        event.m_cdBodyA = &bodyA;
        event.m_cdBodyB = &bodyB;
        event.m_contact.m_position = contact.m_position;
        event.m_contact.m_normal = contact.m_normal;
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}
