#pragma once

// The GSK agent utilities shared by the agent3 GSK agents (out of line in hkPredGskAgent3.o) and hkGskfAgent (which
// inlines them).

#include <havok/hkPredGskAgent3.h>
#include <havok/hkGskManifoldUtil.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkConvexShape.h>
#include <havok/hkGsk.h>
#include <havok/hkGskCache.h>
#include <havok/hkVector4Util.h>

// MATCH-ONLY: hkGskfAgent.o binds the body transform before the vertex count in its inlined copy of
// hkGskManifold_init (register order); hkPredGskAgent3.o binds the count first.
#ifdef HK_GSK_MANIFOLD_TRANSFORM_FIRST
#define HK_GSK_VERTEX_COUNT(x) (0, x)
#else
#define HK_GSK_VERTEX_COUNT(x) (x)
#endif

// Fills the work data of a manifold check: the radii, the tolerance and the largest distance a point pair may have,
// the separating normal, and the manifold's vertices of both bodies in world space.
inline void hkGskManifold_init(const hkGskManifold& manifold, const hkVector4& separatingNormal, const hkCdBody& bodyA,
                        const hkCdBody& bodyB, hkReal tolerance, hkGskManifoldWork& work) {
    work.unk110[2] = tolerance;
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
    // MATCH-ONLY: the comma expression makes the inlined copies load the tolerance before the radius.
    work.unk110[0] = (0, shapeA->m_radius);
    work.unk110[1] = shapeB->m_radius;
    hkReal maxDist = work.unk110[1] + (work.unk110[2] + work.unk110[0]);
    work.m_maxDistanceSquared = maxDist * maxDist;
    work.m_separatingNormal.x = separatingNormal.x;
    work.m_separatingNormal.y = separatingNormal.y;
    work.m_separatingNormal.z = separatingNormal.z;
    work.m_separatingNormal.w = separatingNormal.w;
    int numPoints = manifold.m_countC;
    if (numPoints) {
        const u16* vertexIds = (const u16*)((const u8*)&manifold + 4 + numPoints * 8);
        shapeA->convertVertexIdsToVertices(vertexIds, manifold.m_countA, work.m_vertices);
        // MATCH-ONLY: the named references keep the image's registers in the inlined copies.
        const int& numVerticesA = HK_GSK_VERTEX_COUNT(manifold.m_countA);
        hkVector4* const& verticesA = work.m_vertices;
        hkVector4Util::transformPoints(bodyA.getTransform(), verticesA, numVerticesA, verticesA);
        hkVector4* verticesB = &work.m_vertices[manifold.m_countA];
        shapeB->convertVertexIdsToVertices(vertexIds + manifold.m_countA, manifold.m_countB, verticesB);
        const int& numVerticesB = HK_GSK_VERTEX_COUNT(manifold.m_countB);
        hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, numVerticesB, verticesB);
    }
}

// hkGskManifold_addPoint (hkGskManifoldUtil.o, not decompiled yet). HYPOTHESIS: the parameter types and the names of
// the results (4 added, 5 failed, 6 replaced the last point, otherwise the index of the point it replaced).
extern "C" int fn_80317644(hkGskManifold& manifold, const hkCdBody& bodyA, const hkCdBody& bodyB,
                           const hkProcessCollisionInput& input, hkProcessCollisionOutput& output,
                           const hkGskCache& cache, hkProcessCdPoint* newPoint, hkProcessCdPoint* firstPoint,
                           hkContactMgr* contactMgr, int createId);

// The closest point of the pair from the GSK cache becomes the manifold's first point: the other manifold points are
// verified first, then the new point is added (or a point that exists already is reused) and reported, as a
// potential contact when the output collects them.
inline void hkGskAgentUtil_processCollisionNoTim(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData,
                                          hkGskCache& gskCache, hkGskManifold& gskManifold,
                                          hkVector4& separatingNormal, hkProcessCollisionOutput& output) {
    hkGskClosestPointInput gskInput;
    gskInput.m_shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
    gskInput.m_shapeB = static_cast<const hkConvexShape*>(input.m_bodyB->getShape());
    gskInput.m_aTb = &input.m_aTb;
    gskInput.m_transformA = &input.m_bodyA->getTransform();
    gskInput.m_tolerance = input.m_input->getTolerance();
    hkVector4 pointOnB;
    if (hkGsk::getClosestPoint(gskInput, gskCache, separatingNormal, pointOnB) == HK_FAILURE) {
        if (gskManifold.m_countC) {
            hkGskManifoldUtil::hkGskManifold_cleanup(&gskManifold, input.m_contactMgr);
        }
        return;
    }
    int pointExists = hkGskManifoldUtil::hkGskManifold_doesPointExistAndResort(&gskManifold, gskCache);
    hkProcessCdPoint* resultPointArray = output.m_firstFreeContactPoint;
    if (gskManifold.m_countC > pointExists) {
        hkGskManifoldWork work;
        hkGskManifold_init(gskManifold, separatingNormal, *input.m_bodyA, *input.m_bodyB, input.m_input->getTolerance(),
                           work);
        hkGskManifold_verifyAndGetPoints(gskManifold, work, pointExists, output, input.m_contactMgr);
    }
    hkProcessCdPoint* newPoint = output.m_firstFreeContactPoint;
    newPoint->m_contact.m_position = pointOnB;
    newPoint->m_contact.m_normal = separatingNormal;
    if (pointExists) {
        newPoint->m_contactPointId = gskManifold.m_points[0].key;
        output.m_firstFreeContactPoint++;
    } else {
        const hkCollisionQualityInfo& qi = *input.m_input->m_collisionQualityInfo;
        int dim = gskCache.m_dimA + gskCache.m_dimB;
        hkReal createContactRange = (dim == 4) ? qi.unk0[1] : qi.unk0[2];
        if (separatingNormal.w < createContactRange) {
            int status = fn_80317644(gskManifold, *input.m_bodyA, *input.m_bodyB, *input.m_input, output, gskCache,
                                     newPoint, resultPointArray, input.m_contactMgr, 1);
            if (status == 4) {
                if (newPoint->m_contactPointId != 0xFFFF) {
                    output.m_firstFreeContactPoint++;
                } else {
                    if (output.m_potentialContacts && entry) {
                        if (input.m_contactMgr->reserveContactPoints(1) != HK_SUCCESS) {
                            goto REMOVE_POINT;
                        }
                        hkProcessCollisionData::ContactRef& ref =
                            *(output.m_potentialContacts->m_firstFreePotentialContact++);
                        ref.m_contactPoint = newPoint;
                        ref.m_agentEntry = entry;
                        ref.m_agentData = agentData;
                    } else {
                        u16 id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input,
                                                                     output, &gskCache, newPoint->m_contact);
                        newPoint->m_contactPointId = id;
                        if (id == 0xFFFF) {
                        REMOVE_POINT:
                            hkGskManifoldUtil::hkGskManifold_removePoint(&gskManifold, 0);
                            goto ADD_FAILED;
                        }
                        gskManifold.m_points[0].key = newPoint->m_contactPointId;
                    }
                    output.m_firstFreeContactPoint++;
                }
            } else if (status == 5) {
            ADD_FAILED:
                newPoint = resultPointArray;
            } else if (status == 6) {
                newPoint = resultPointArray;
                output.m_firstFreeContactPoint--;
            } else {
                newPoint = resultPointArray + status;
            }
        }
    }
    if (output.m_potentialContacts && newPoint < output.m_firstFreeContactPoint) {
        *output.m_potentialContacts->m_firstFreeRepresentativeContact = newPoint;
        output.m_potentialContacts->m_firstFreeRepresentativeContact++;
    }
}
