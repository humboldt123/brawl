// Havok translation unit hkHeightFieldAgent.o (main.dol 0x802B4524-0x802B7934).
// Functions in address order:
//   0x802B4524   592  __ct
//   0x802B4800   204  registerAgent
//   0x802B48CC   124  createHeightFieldBAgent
//   0x802B4948   132  createHeightFieldAAgent
//   0x802B49CC   148  __dt
//   0x802B4A60   168  cleanup
//   0x802B4B08    20  getPenetrations
//   0x802B4B1C  1904  staticGetPenetrations
//   0x802B528C    20  getClosestPoints
//   0x802B52A0  2224  staticGetClosestPoints
//   0x802B5B50  1296  staticLinearCast
//   0x802B60A0    24  linearCast
//   0x802B60B8   344  addRayHit
//   0x802B6210  2220  processCollision
//   0x802B6ABC   352  linearCast
//   0x802B6C1C    72  getPenetrations
//   0x802B6C64    72  staticGetPenetrations
//   0x802B6CAC    72  getClosestPoints
//   0x802B6CF4    72  staticGetClosestPoints
//   0x802B6D3C   352  staticLinearCast
//   0x802B6E9C  2552  processCollision
//   0x802B7894     4  updateShapeCollectionFilter
//   0x802B7898   156  __dt

#include <havok/hkHeightFieldAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkBvTreeAgent.h>

#include <havok/hkSphereRepShape.h>
#include <havok/hkVector4Util.h>

// HYPOTHESIS: the name; the only user of this writable .sdata word is the constructor below.
static u16 s_invalidContactPointId = 0xFFFF;

#pragma push
#pragma auto_inline off
hkHeightFieldAgent::hkHeightFieldAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                       hkContactMgr* contactMgr)
    : hkCollisionAgent((int)contactMgr) {
    if (contactMgr != 0) {
        hkCollisionSpheresInfo info;
        ((const hkSphereRepShape*)bodyA.m_shape)->getCollisionSpheresInfo(&info);
        m_contactPointId.setSize(info.m_numSpheres, s_invalidContactPointId);
    }
}
#pragma pop

#include <havok/hkCollisionDispatcher.h>

#include <havok/hkCdPoint.h>
#include <havok/hkShapeRayCastCollector.h>
#include <havok/hkRotation.h>

// Turns the hits of the swept convex body's ray against the height field into collision points for a cd point
// collector. HYPOTHESIS: the member names (from their use in addRayHit).
struct hkHeightFieldRayForwardingCollector : hkShapeRayCastCollector {
    hkVector4 m_currentFrom;         // 0x10
    hkReal m_currentRadius;          // 0x20
    hkVector4 m_path;                // 0x30
    const hkCdBody* m_convexBody;    // 0x40
    hkCdPointCollector* m_collector; // 0x44

    virtual void addRayHit(const hkCdBody& body, const hkShapeRayCastOutput& hit);
};

// The hit point on the ray, moved back by the convex radius along the hit normal (rotated into world space); the
// normal's w is the hit fraction. The early-out fraction follows the wrapped collector's.
void hkHeightFieldRayForwardingCollector::addRayHit(const hkCdBody& body, const hkShapeRayCastOutput& hit) {
    hkCdPoint point;
    point.m_cdBodyA = m_convexBody;
    point.m_cdBodyB = &body;
    point.m_contact.m_position.setAddMul4(m_currentFrom, m_path, hit.m_hitFraction);
    point.m_contact.m_normal._setRotatedDir(body.getTransform().getRotation(), hit.m_normal);
    point.m_contact.m_position.setAddMul4(point.m_contact.m_position, point.m_contact.m_normal, -m_currentRadius);
    point.m_contact.m_normal.w = hit.m_hitFraction;
    m_collector->addCdPoint(&point);
    m_earlyOutHitFraction = m_collector->m_earlyOutDistance < m_earlyOutHitFraction ? m_collector->m_earlyOutDistance
                                                                                     : m_earlyOutHitFraction;
}

// Height field x convex pairs in both orders (shape types 18 and 21).
void hkHeightFieldAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs af;
    af.create = (hkAgentFunc)&hkHeightFieldAgent::createHeightFieldAAgent;
    af.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticGetPenetrations;
    af.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticGetClosestPoints;
    af.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticLinearCast;
    af.symmetricA = true;
    af.symmetricB = true;
    dispatcher->registerCollisionAgent(&af, 0x12, 0x15);
    hkAgentFuncs bf;
    bf.create = (hkAgentFunc)&hkHeightFieldAgent::createHeightFieldBAgent;
    bf.staticGetPenetrations = (hkAgentFunc)hkHeightFieldAgent::staticGetPenetrations;
    bf.staticGetClosestPoints = (hkAgentFunc)hkHeightFieldAgent::staticGetClosestPoints;
    bf.staticLinearCast = (hkAgentFunc)hkHeightFieldAgent::staticLinearCast;
    bf.symmetricA = false;
    bf.symmetricB = true;
    dispatcher->registerCollisionAgent(&bf, 0x15, 0x12);
}

// TODO: cleanup (shape from jj-link/brawl fn_802B48CC)
hkCollisionAgent* hkHeightFieldAgent::createHeightFieldBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                              hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkHeightFieldAgent(bodyA, bodyB, input, contactMgr);
}

// TODO: cleanup (shape from jj-link/brawl fn_802B4948)
hkCollisionAgent* hkHeightFieldAgent::createHeightFieldAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                              hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgent_18hkHeightFieldAgent_(bodyB, bodyA, input, contactMgr);
}

#include <havok/hkMonitorStream.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkTransform.h>
#include <havok/hkCdBodyPairCollector.h>

// The input of hkHeightFieldShape::collideSpheres: the spheres in the height field's space and the query tolerance.
struct hkHeightFieldCollideSpheresInput {
    hkVector4* m_spheres; // 0x00
    int m_numSpheres;     // 0x04
    hkReal m_tolerance;   // 0x08
};

struct hkHeightFieldSphereCastInput;

// The height field shape (only the slots used here). collideSpheres writes one hkVector4 per sphere: the surface
// normal with the signed distance in w. castSphere sweeps one sphere along a ray.
struct hkHeightFieldShape : hkShape {
    virtual void collideSpheres(const hkHeightFieldCollideSpheresInput& input, hkVector4* outputArray) const; // 0x28
    virtual void castSphere(const hkHeightFieldSphereCastInput& input, const hkCdBody& body,
                            hkShapeRayCastCollector& collector) const; // 0x2C
};

// Havok's hkVector4Util::transformSpheres: out[i] = t * in[i] with the radius (w) kept.
// TODO: clean up -- the _setTransformedPos body written out (z, x, y loads for the image's registers) and the dead
// w = 0 store of the inline kept.
static inline void hkHeightFieldAgent_transformSpheres(const hkTransform& t, const hkVector4* in, int n, hkVector4* out) {
    hkTransform unaliased;
    hkVector4Util_copyTransform(unaliased, t);
    for (int i = 0; i < n; i++) {
        const hkVector4& v = in[i];
        hkVector4 p;
        hkReal z = v.z;
        hkReal x = v.x;
        hkReal y = v.y;
        p.x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        p.y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        p.z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        p.w = 0.0f;
        p.w = v.w;
        out[i] = p;
    }
}

void hkHeightFieldAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                               void* target) {
    HK_TIMER_BEGIN_LIST_DECL("HeightField", "GetSpheres");
    const hkSphereRepShape* csA = (const hkSphereRepShape*)bodyA.getShape();
    const hkHeightFieldShape* hfB = (const hkHeightFieldShape*)bodyB.getShape();

    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());

    hkCollisionSpheresInfo info;
    csA->getCollisionSpheresInfo(&info);
    int numSpheres = info.m_numSpheres;
    hkVector4* sphereBuffer = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));

    HK_TIMER_SPLIT_LIST("getSpheres");
    const hkVector4* spheres = csA->getCollisionSpheres(sphereBuffer);

    HK_TIMER_SPLIT_LIST("transform");
    hkHeightFieldAgent_transformSpheres(bTa, spheres, numSpheres, sphereBuffer);

    HK_TIMER_SPLIT_LIST("Collide");
    hkVector4* output = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));
    hkHeightFieldCollideSpheresInput in;
    in.m_spheres = sphereBuffer;
    in.m_numSpheres = numSpheres;
    in.m_tolerance = input.getTolerance();
    hfB->collideSpheres(in, output);

    HK_TIMER_SPLIT_LIST("Examine");
    {
        hkVector4* o = output;
        for (int i = numSpheres - 1; i >= 0; i--, o++) {
            if (o->w < 0.0f) {
                ((hkCdBodyPairCollector*)target)->addCdBodyPair(bodyA, bodyB);
                break;
            }
        }
    }
    hkThreadMemory::s_instance->deallocateStack(output);
    hkThreadMemory::s_instance->deallocateStack(sphereBuffer);
    HK_TIMER_END_LIST();
}
void hkHeightFieldAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                                void* target) {
    HK_TIMER_BEGIN_LIST_DECL("HeightField", "bTA");
    const hkSphereRepShape* csA = (const hkSphereRepShape*)bodyA.getShape();
    const hkHeightFieldShape* hfB = (const hkHeightFieldShape*)bodyB.getShape();

    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());

    hkCollisionSpheresInfo info;
    csA->getCollisionSpheresInfo(&info);
    int numSpheres = info.m_numSpheres;
    hkVector4* sphereBuffer = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));

    HK_TIMER_SPLIT_LIST("getSpheres");
    const hkVector4* spheres = csA->getCollisionSpheres(sphereBuffer);

    HK_TIMER_SPLIT_LIST("transform");
    hkHeightFieldAgent_transformSpheres(bTa, spheres, numSpheres, sphereBuffer);

    HK_TIMER_SPLIT_LIST("collide");
    hkVector4* output = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));
    hkHeightFieldCollideSpheresInput in;
    in.m_spheres = sphereBuffer;
    in.m_numSpheres = numSpheres;
    in.m_tolerance = input.getTolerance();
    hfB->collideSpheres(in, output);

    HK_TIMER_SPLIT_LIST("examine");
    {
        hkReal tolerance = input.getTolerance();
        const hkVector4* sphere = sphereBuffer;
        const hkVector4* o = output;
        for (int i = numSpheres - 1; i >= 0; i--) {
            if (o->w <= tolerance) {
                hkCdPoint point;
                point.m_cdBodyA = &bodyA;
                point.m_cdBodyB = &bodyB;
                hkVector4 cpPos;
                cpPos.setAddMul4(*sphere, *o, -sphere->w - o->w);
                point.m_contact.m_position._setTransformedPos(bodyB.getTransform(), cpPos);
                point.m_contact.m_normal._setRotatedDir(bodyB.getTransform().getRotation(), *o);
                point.m_contact.m_normal.w = o->w;
                ((hkCdPointCollector*)target)->addCdPoint(&point);
            }
            sphere++;
            o++;
        }
    }
    hkThreadMemory::s_instance->deallocateStack(output);
    hkThreadMemory::s_instance->deallocateStack(sphereBuffer);
    HK_TIMER_END_LIST();
}

// The ray input of hkHeightFieldShape::castSphere: a ray with the sphere radius and the allowed extra penetration.
// HYPOTHESIS: the names.
struct hkHeightFieldSphereCastInput : hkShapeRayCastInput {
    hkReal m_radius;                // 0x28
    hkReal m_maxExtraPenetration;   // 0x2C
};


void hkHeightFieldAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, hkLinearCastCollisionInput& input,
                                          void* target, void* startTarget) {
    hkHeightFieldSphereCastInput* rayPtr;
    HK_TIMER_BEGIN_LIST("HeightField", "ClosestPoints");
    if (startTarget != 0) {
        staticGetClosestPoints(bodyA, bodyB, input, startTarget);
    }
    HK_TIMER_SPLIT_LIST("GetSpheres");
    const hkSphereRepShape* csA = (const hkSphereRepShape*)bodyA.getShape();
    const hkHeightFieldShape* hfB = (const hkHeightFieldShape*)bodyB.getShape();

    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());

    hkCollisionSpheresInfo info;
    csA->getCollisionSpheresInfo(&info);
    int numSpheres = info.m_numSpheres;
    hkVector4* sphereBuffer = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));

    hkVector4 pathLocal;
    pathLocal._setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);
    const hkVector4* spheres = csA->getCollisionSpheres(sphereBuffer);

    HK_TIMER_SPLIT_LIST("CastSpheres");
    hkHeightFieldSphereCastInput ray;
    // TODO: clean up -- the pointer keeps the input's address in a register as in the image.
    rayPtr = &ray;
    ray.unk20 = 0;
    ray.unk24 = 0;
    ray.m_maxExtraPenetration = input.unk20;

    hkHeightFieldRayForwardingCollector rayCollector;
    rayCollector.m_path = input.m_path;
    rayCollector.m_convexBody = &bodyA;
    rayCollector.m_collector = (hkCdPointCollector*)target;

    // TODO: clean up -- both transforms written out (load orders for the image's registers).
    for (int i = 0; i < numSpheres; i++) {
        {
            hkReal z = spheres->z;
            hkReal x = spheres->x;
            hkReal y = spheres->y;
            ray.m_from.x = bTa.m_translation.x + (x * bTa.m_rotation.m_col0.x + y * bTa.m_rotation.m_col1.x + z * bTa.m_rotation.m_col2.x);
            ray.m_from.y = bTa.m_translation.y + (x * bTa.m_rotation.m_col0.y + y * bTa.m_rotation.m_col1.y + z * bTa.m_rotation.m_col2.y);
            ray.m_from.z = bTa.m_translation.z + (x * bTa.m_rotation.m_col0.z + y * bTa.m_rotation.m_col1.z + z * bTa.m_rotation.m_col2.z);
            ray.m_from.w = 0.0f;
        }
        ray.m_radius = spheres->w;
        ray.m_to.setAdd4(ray.m_from, pathLocal);
        {
            hkReal z = spheres->z;
            hkReal y = spheres->y;
            hkReal x = spheres->x;
            const hkTransform& tr = bodyA.getTransform();
            rayCollector.m_currentFrom.x = tr.m_translation.x + (x * tr.m_rotation.m_col0.x + y * tr.m_rotation.m_col1.x + z * tr.m_rotation.m_col2.x);
            rayCollector.m_currentFrom.y = tr.m_translation.y + (x * tr.m_rotation.m_col0.y + y * tr.m_rotation.m_col1.y + z * tr.m_rotation.m_col2.y);
            rayCollector.m_currentFrom.z = tr.m_translation.z + (x * tr.m_rotation.m_col0.z + y * tr.m_rotation.m_col1.z + z * tr.m_rotation.m_col2.z);
            rayCollector.m_currentFrom.w = 0.0f;
        }
        rayCollector.m_currentRadius = spheres->w;
        hfB->castSphere(*rayPtr, bodyB, rayCollector);
        spheres++;
    }
    hkThreadMemory::s_instance->deallocateStack(sphereBuffer);
    HK_TIMER_END_LIST();
}

#include <havok/hkProcessCollisionOutput.h>

// The timer names of processCollision are not in the unit's string pool. TODO: clean up -- string literals once the
// unit's .data is split.
extern "C" const char lbl_80486C98[]; // "LtHeightField"
extern "C" const char lbl_8059EF80[6]; // "StbTA"
extern "C" const char lbl_80486C88[]; // "StgetSpheres"
extern "C" const char lbl_80486C7C[]; // "Stcollide"
extern "C" const char lbl_80486C70[]; // "Stexamine"
extern "C" const char lbl_8059EF7C[3]; // "lt"

#pragma push
#pragma inline_max_auto_size(2000)
// One contact point per collision sphere of the convex body: a sphere within the tolerance of the height field keeps
// (or gets) a contact point, a sphere outside it loses its point.
void hkHeightFieldAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                          void* out) {
    // TODO: clean up -- the list begin written out with the extern names (end read before limit) and the
    // declared-first timer forms below give the image's registers in both copies of this body.
    {
        char* end;
        char* limit;
        hkMonitorStream* mStream;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerBeginListCommand* h = (hkMonitorStream::TimerBeginListCommand*)end;
            h->m_name = lbl_80486C98;
            h->m_firstSplitName = lbl_8059EF80;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    const hkSphereRepShape* csA = (const hkSphereRepShape*)bodyA.getShape();
    const hkHeightFieldShape* hfB = (const hkHeightFieldShape*)bodyB.getShape();

    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());

    int numSpheres = m_contactPointId.getSize();
    hkVector4* sphereBuffer = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));

    u16* cpId = m_contactPointId.begin();
    HK_MONITOR_TIMER_COMMAND_DECL(lbl_80486C88);
    const hkVector4* spheres = csA->getCollisionSpheres(sphereBuffer);
    hkHeightFieldAgent_transformSpheres(bTa, spheres, numSpheres, sphereBuffer);

    hkVector4* collideOut = (hkVector4*)hkThreadMemory::s_instance->allocateStack(numSpheres * sizeof(hkVector4));
    HK_MONITOR_TIMER_COMMAND_DECL(lbl_80486C7C);
    hkHeightFieldCollideSpheresInput in;
    in.m_spheres = sphereBuffer;
    in.m_numSpheres = numSpheres;
    in.m_tolerance = input.getTolerance();
    hfB->collideSpheres(in, collideOut);

    HK_MONITOR_TIMER_COMMAND_DECL(lbl_80486C70);
    {
        hkReal tolerance = input.getTolerance();
        const hkVector4* o = collideOut;
        const hkVector4* sphere = sphereBuffer;
        for (int i = numSpheres - 1; i >= 0; i--) {
            if ((*o)(3) > tolerance) {
                if (*cpId != 0xFFFF) {
                    ((hkContactMgr*)unk8)->removeContactPoint(*cpId);
                    *cpId = 0xFFFF;
                }
            } else {
                hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
                hkVector4 cpPos;
                cpPos.setAddMul4(*sphere, *o, -(*sphere)(3));
                point.m_contact.m_position._setTransformedPos(bodyB.getTransform(), cpPos);
                point.m_contact.m_normal._setRotatedDir(bodyB.getTransform().getRotation(), *o);
                point.m_contact.m_normal.w = o->w;
                // TODO: clean up -- the new id is tested as returned (the image does not reload it).
                if (*cpId == 0xFFFF) {
                    u16 id = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, point.m_contact);
                    *cpId = id;
                    if (id != 0xFFFF) {
                        output.m_firstFreeContactPoint++;
                    }
                } else {
                    output.m_firstFreeContactPoint++;
                }
                point.m_contactPointId = *cpId;
            }
            sphere++;
            o++;
            cpId++;
        }
    }
    hkThreadMemory::s_instance->deallocateStack(collideOut);
    hkThreadMemory::s_instance->deallocateStack(sphereBuffer);
    HK_MONITOR_TIMER_COMMAND_DECL(lbl_8059EF7C);
}
#pragma pop

#include <havok/hkSymmetricAgentProcessCollision.h>

// Moves a flipped contact point to the other body's surface and turns its normal around.
static inline void hkHeightFieldAgent_flipContact(hkContactPoint& c) {
    hkVector4 dist;
    dist.setAll(c.m_normal.w);
    c.m_position.x += c.m_normal.x * dist.x;
    c.m_position.y += c.m_normal.y * dist.y;
    c.m_position.z += c.m_normal.z * dist.z;
    c.m_position.w += c.m_normal.w * dist.w;
    c.m_normal.x = -c.m_normal.x;
    c.m_normal.y = -c.m_normal.y;
    c.m_normal.z = -c.m_normal.z;
}

// NONMATCHING: only through the inlined hkHeightFieldAgent::processCollision, which does not match yet.
void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::processCollision(const hkCdBody& a, const hkCdBody& b,
                                                                       hkProcessCollisionInput& c, void* d) {
    hkProcessCollisionOutput* output = (hkProcessCollisionOutput*)d;
    hkProcessCdPoint* cp = output->m_firstFreeContactPoint;
    hkReal toiTime = output->m_toi.m_time;
    hkHeightFieldAgent::processCollision(b, a, c, d);
    for (; cp < output->m_firstFreeContactPoint; cp++) {
        hkHeightFieldAgent_flipContact(cp->m_contact);
    }
    if (toiTime != output->m_toi.m_time) {
        output->m_toi.m_contact.m_normal.x = -output->m_toi.m_contact.m_normal.x;
        output->m_toi.m_contact.m_normal.y = -output->m_toi.m_contact.m_normal.y;
        output->m_toi.m_contact.m_normal.z = -output->m_toi.m_contact.m_normal.z;
        output->m_toi.m_gskCache.flip();
    }
}

#pragma dont_inline on
void hkHeightFieldAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    staticGetPenetrations(a, b, c, target);
}

void hkHeightFieldAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    staticGetClosestPoints(a, b, c, target);
}

void hkHeightFieldAgent::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    staticLinearCast(a, b, c, target, d);
}
#pragma dont_inline reset

void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrap(target);
    hkHeightFieldAgent::getPenetrations(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrap(target);
    hkHeightFieldAgent::staticGetPenetrations(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrap(target);
    hkHeightFieldAgent::getClosestPoints(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrap(target);
    hkHeightFieldAgent::staticGetClosestPoints(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c) {}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_18hkHeightFieldAgent_::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkHeightFieldAgent::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkHeightFieldAgent::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_18hkHeightFieldAgent::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkHeightFieldAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkHeightFieldAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

// fn_802B4A60: body from https://github.com/jj-link/brawl src/havok/fn_802B4A60.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802B4A60 {
class Inner {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned int);
    virtual void v5();
    virtual void v6();
};

class Outer {
public:
    virtual void v0(int);
    virtual void v1();
    virtual void v2();
    char pad[4];
    Inner* m_inner;
    unsigned short* m_table;
    int m_count;
};

// TODO: cleanup (shape from jj-link/brawl fn_802B4A60)
extern "C" void fn_802B4A60(Outer* self) {
    if (self->m_inner != 0) {
        int off;
        int i;
        i = 0;
        off = 0;
        while (i < self->m_count) {
            unsigned int id = *(unsigned short*)((char*)self->m_table + off);
            if (id != 0xFFFF) {
                self->m_inner->v4(id);
            }
            off += 2;
            i++;
        }
    }
    if (self != 0) {
        self->v0(1);
    }
}
} // namespace jj_fn_802B4A60

