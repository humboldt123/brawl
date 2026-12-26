// Havok translation unit hkCapsuleTriangleAgent3.o (main.dol 0x802FB894-0x802FC6AC): the capsule x triangle agent of the
// agent3 (stream) machine. Its agent data holds three contact point ids and the triangle's distance cache (0x20
// bytes). Functions in address order: registerAgent3, create, sepNormal (0x802FB9A4, not written yet), cleanup,
// removePoint, commitPotential, createZombie, destroy, process (0x802FBF78, not written yet).

// MATCH-ONLY: this unit needs the other reference order in hkVector4Util::transformPoints.
#define HK_TRANSFORM_POINTS_INPUT_FIRST
#include <havok/hkCapsuleTriangleAgent3.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkShapeType.h>
#include <havok/hkTriangleShape.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkContactPoint.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkVector4Util.h>
#include <havok/hkCdPoint.h>

// Agent data of one capsule x triangle pair (0x20 bytes).
struct hkCapsuleTriangleAgent3Data {
    u16 m_contactPointId[3];                                       // 0x00
    u8 unk06[2];                                                   // 0x06
    hkCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache; // 0x08
    u8 unk1C[4];                                                   // 0x1C
};

enum {
    HK_INVALID_CONTACT_POINT = 0xFFFF,
};

// Defined in hkCollideCapsuleUtil.o.
void hkCollideCapsuleUtilCapsVsTri(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* triVertices,
                                   hkReal triBRadius, const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                   hkReal collisionTolerance, int searchManifold, hkContactPoint* points);

// The timer names sit outside the unit's own string pool.
extern "C" const char lbl_80414140[]; // "TtCapsTri3" "Et"

// The capsule (A) and triangle (B) in world space and the contacts between them (points[0] for the capsule's axis,
// points[1] / points[2] for its ends when searchManifold is set), without a distance limit.
// TODO: clean up -- the aligned dummy stands in for Havok's aligned vector locals (copy propagation off).
static inline void hkCapsuleTriangleAgent3_calcContacts(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                       const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                                       int searchManifold, hkContactPoint* points) {
    int dummy __attribute__((aligned(16))) = 0;
    const hkTransform& tA = bodyA.getTransform();
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkTriangleShape* triB = (const hkTriangleShape*)bodyB.getShape();
    hkVector4 capsPoints[2];
    hkVector4Util::transformPoints(tA, &capsA->m_vertexA, 2, capsPoints);
    hkVector4 triPoints[3];
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4Util::transformPoints(bodyB.getTransform(), triVerts, 3, triPoints);
    hkReal rB = triB->m_radius;
    hkReal rA = capsA->m_radius;
    hkCollideCapsuleUtilCapsVsTri(capsPoints, rA, triPoints, rB, cache, HK_REAL_MAX, searchManifold, points);
}

// Capsule x triangle, not predictive, no filter, time-of-impact or warp functions.
void hkCapsuleTriangleAgent3::registerAgent3(hkCollisionDispatcher* dispatcher) {
    hkAgent3Funcs f;
    f.m_createFunc = (hkAgentFunc)create;
    f.m_processFunc = (hkAgentFunc)process;
    f.m_sepNormalFunc = (hkAgentFunc)sepNormal;
    f.m_cleanupFunc = (hkAgentFunc)cleanup;
    f.m_removePointFunc = (hkAgentFunc)removePoint;
    f.m_commitPotentialFunc = (hkAgentFunc)commitPotential;
    f.m_createZombieFunc = (hkAgentFunc)createZombie;
    f.m_updateFilterFunc = 0;
    f.m_destroyFunc = (hkAgentFunc)destroy;
    f.m_isPredictive = false;
    dispatcher->registerAgent3(f, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}

void* hkCapsuleTriangleAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, void* agentData) {
    const hkTriangleShape* triangle = (const hkTriangleShape*)input.m_bodyB->m_shape;
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    entry->m_numContactPoints = 0;
    data->m_contactPointId[0] = HK_INVALID_CONTACT_POINT;
    data->m_contactPointId[1] = HK_INVALID_CONTACT_POINT;
    data->m_contactPointId[2] = HK_INVALID_CONTACT_POINT;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&triangle->m_vertexA, data->m_triangleCache);
    return hkAddByteOffset(agentData, sizeof(hkCapsuleTriangleAgent3Data));
}

void* hkCapsuleTriangleAgent3::cleanup(hkAgentEntry* entry, void* agentData, hkContactMgr* contactMgr) {
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    for (int i = 0; i < 3; i++) {
        if (data->m_contactPointId[i] != HK_INVALID_CONTACT_POINT) {
            contactMgr->removeContactPoint(data->m_contactPointId[i]);
            data->m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
        }
    }
    return hkAddByteOffset(agentData, sizeof(hkCapsuleTriangleAgent3Data));
}

void hkCapsuleTriangleAgent3::removePoint(hkAgentEntry* entry, void* agentData, u16 idToRemove) {
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    for (int i = 0; i < 3; i++) {
        if (idToRemove == data->m_contactPointId[i]) {
            data->m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
            return;
        }
    }
}

void hkCapsuleTriangleAgent3::commitPotential(hkAgentEntry* entry, void* agentData, u16 newId) {
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    for (int i = 0; i < 3; i++) {
        if (data->m_contactPointId[i] == HK_INVALID_CONTACT_POINT) {
            data->m_contactPointId[i] = newId;
            return;
        }
    }
}

void hkCapsuleTriangleAgent3::createZombie(hkAgentEntry* entry, void* agentData, u16 idToConvert) {}

void hkCapsuleTriangleAgent3::destroy(hkAgentEntry* entry, void* agentData, hkContactMgr* contactMgr) {
    cleanup(entry, agentData, contactMgr);
}

// The separating normal is the normal of the closer of the two contacts.
void hkCapsuleTriangleAgent3::sepNormal(const hkAgent3Input& input, void* agentData, hkVector4& separatingNormalOut) {
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    hkContactPoint points[3];
    const hkCdBody& bodyA = *input.m_bodyA; const hkCdBody& bodyB = *input.m_bodyB;
    int dummy __attribute__((aligned(16))) = 0;
    const hkTransform& tA = bodyA.getTransform();
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkTriangleShape* triB = (const hkTriangleShape*)bodyB.getShape();
    hkVector4 capsPoints[2];
    hkVector4Util::transformPoints(tA, &capsA->m_vertexA, 2, capsPoints);
    hkVector4 triPoints[3];
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4Util::transformPoints(bodyB.getTransform(), triVerts, 3, triPoints);
    hkReal rB = triB->m_radius;
    hkReal rA = capsA->m_radius;
    hkCollideCapsuleUtilCapsVsTri(capsPoints, rA, triPoints, rB, data->m_triangleCache, HK_REAL_MAX, 0, points);

    hkReal d0 = points[0].m_normal.w;
    hkReal d1 = points[1].m_normal.w;
    if (d0 < d1) {
        separatingNormalOut = points[0].m_normal;
    } else {
        separatingNormalOut = points[1].m_normal;
    }
}

// Keeps up to three contact points (the capsule's axis and its two ends against the triangle). A new point is added
// as a potential contact when the output collects them (its id is committed later), otherwise it is registered with
// the contact manager; points that leave the tolerance are removed. The closer of the first two contacts gives the
// separating normal and is the pair's representative potential contact.
void* hkCapsuleTriangleAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData,
                                       hkVector4* separatingNormal, hkProcessCollisionOutput& output) {
    HK_MONITOR_TIMER_COMMAND(lbl_80414140);
    hkCapsuleTriangleAgent3Data* data = (hkCapsuleTriangleAgent3Data*)agentData;
    int numPoints = 0;
    hkContactPoint points[3];
    const hkCdBody& bodyA = *input.m_bodyA; const hkCdBody& bodyB = *input.m_bodyB;
    int dummy __attribute__((aligned(16))) = 0;
    const hkTransform& tA = bodyA.getTransform();
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkTriangleShape* triB = (const hkTriangleShape*)bodyB.getShape();
    hkVector4 capsPoints[2];
    hkVector4Util::transformPoints(tA, &capsA->m_vertexA, 2, capsPoints);
    hkVector4 triPoints[3];
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4Util::transformPoints(bodyB.getTransform(), triVerts, 3, triPoints);
    hkReal rA = capsA->m_radius;
    hkReal rB = triB->m_radius;
    hkCollideCapsuleUtilCapsVsTri(capsPoints, rA, triPoints, rB, data->m_triangleCache, HK_REAL_MAX, 1, points);
    int closest;
    hkReal d0 = points[0].m_normal.w;
    hkReal d1 = points[1].m_normal.w;
    if (d0 < d1) {
        *separatingNormal = points[0].m_normal;
        closest = 0;
    } else {
        *separatingNormal = points[1].m_normal;
        closest = 1;
    }
    for (int i = 0; i < 3; i++) {
        u16 id = data->m_contactPointId[i];
        if (points[i].m_normal.w < input.m_input->getTolerance()) {
            if (id == HK_INVALID_CONTACT_POINT) {
                if (output.m_potentialContacts) {
                    if (input.m_contactMgr->reserveContactPoints(1) == HK_SUCCESS) {
                        hkProcessCollisionOutput::ContactRef& ref = *output.m_potentialContacts->m_firstFreePotentialContact++;
                        ref.m_contactPoint = output.m_firstFreeContactPoint;
                        ref.m_agentData = agentData;
                        ref.m_agentEntry = entry;
                        goto ADD_POINT;
                    }
                } else {
                    id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input, output, 0,
                                                             points[i]);
                }
            }
            if (id != HK_INVALID_CONTACT_POINT) {
            ADD_POINT:
                hkProcessCdPoint& point = *output.m_firstFreeContactPoint++;
                numPoints++;
                const hkVector4& pos = points[i].m_position;
                const hkVector4& nrm = points[i].m_normal;
                point.m_contact.m_position = pos;
                point.m_contact.m_normal = nrm;
                point.m_contactPointId = id;
                if (i == closest && output.m_potentialContacts) {
                    *output.m_potentialContacts->m_firstFreeRepresentativeContact++ = &point;
                }
            }
        } else if (id != HK_INVALID_CONTACT_POINT) {
            input.m_contactMgr->removeContactPoint(id);
            id = HK_INVALID_CONTACT_POINT;
        }
        data->m_contactPointId[i] = id;
    }
    entry->m_numContactPoints = numPoints;
    HK_MONITOR_TIMER_COMMAND(lbl_80414140 + 0xb);
    return hkAddByteOffset(agentData, sizeof(hkCapsuleTriangleAgent3Data));
}
