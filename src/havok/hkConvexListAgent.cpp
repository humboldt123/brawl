// Havok translation unit hkConvexListAgent.o (main.dol 0x802AEE5C-0x802B1938).
// Functions in address order:
//   0x802AEE5C   260  getSupportingVertex
//   0x802AEF60   152  convertVertexIdsToVertices
//   0x802AEFF8    24  getFirstVertex
//   0x802AF010   160  getCollisionSpheresInfo
//   0x802AF0B0   152  getCollisionSpheres
//   0x802AF148   312  __ct
//   0x802AF2DC    92  __dt
//   0x802AF3F0   208  createConvexListAgent
//   0x802AF4C0   224  createListConvexAgent
//   0x802AF5A0    92  __dt
//   0x802AF5FC   156  __dt
//   0x802AF698   204  registerAgent
//   0x802AF764    24  invalidateTim
//   0x802AF77C    24  warpTime
//   0x802AF794    20  removePoint
//   0x802AF7A8    20  commitPotential
//   0x802AF7BC    20  createZombie
//   0x802AF7D0   820  staticGetClosestPoints
//   0x802AFB60    20  getClosestPoints
//   0x802AFB74   444  staticGetPenetrations
//   0x802AFD30    20  getPenetrations
//   0x802AFD44   488  staticLinearCast
//   0x802AFF2C    24  linearCast
//   0x802AFF44    80  updateShapeCollectionFilter
//   0x802AFF94   116  switchToStreamMode
//   0x802B0008    72  switchToGskMode
//   0x802B0050   116  cleanup
//   0x802B00C4  3000  processCollision
//   0x802B0D0C     8  getNumVertices
//   0x802B0D14     8  castRay
//   0x802B0D1C     4  getAabb
//   0x802B0D20   352  linearCast
//   0x802B0E80   352  linearCast
//   0x802B0FE0    72  staticGetPenetrations
//   0x802B1028    72  staticGetClosestPoints
//   0x802B1070   352  staticLinearCast
//   0x802B11D0    72  getPenetrations
//   0x802B1218    72  getClosestPoints
//   0x802B1260   412  processCollision
//   0x802B13FC    16  updateShapeCollectionFilter
//   0x802B140C    72  getPenetrations
//   0x802B1454    72  staticGetPenetrations
//   0x802B149C    72  getClosestPoints
//   0x802B14E4    72  staticGetClosestPoints
//   0x802B152C   352  staticLinearCast
//   0x802B168C   412  processCollision
//   0x802B1828    16  updateShapeCollectionFilter
//   0x802B1838    92  __dt
//   0x802B1894   164  __dt

// BYTES: the lane form of the contact flips in the symmetric processCollision wrappers (see hkVector4::setNeg3).
#define HK_SYMMETRIC_FLIP_BY_LANES
// BYTES: the time-of-impact record is copied as a whole in processCollision (see hkProcessCollisionOutput::ToiInfo).
#define HK_TOI_INFO_BLOCK_COPY
// BYTES: the accessor form of the time-of-impact information (see hkSweptTransformUtil::calcTimInfo).
#define HK_CALC_TIM_INFO_ACCESSORS
#include <havok/hkGskCache.h>
#include <havok/hkConvexListAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkBvAgent.h>
#include <havok/hkListAgent.h>
#include <havok/hkShapeCollectionAgent.h>
#include <havok/hkCdBody.h>
#include <havok/hkTransform.h>
#include <havok/hkCdPoint.h>
#include <havok/hkFlagCdBodyPairCollector.h>
#include <havok/hkClosestCdPointCollector.h>
#include <havok/hkSimpleClosestContactCollector.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkGskManifoldUtil.h>
#include <havok/hkGskAgentUtil.h>
#include <havok/hkCollidable.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkUnionFind.h>

// BYTES: nothing is inlined automatically in this unit: the forwarders, the mode switches and the shape collection
// agent's wrappers are called.
#pragma auto_inline off

// The agent track functions of hkAgent1nMachine.cpp; all act on the 0x30 sub-object.
extern "C" void fn_802FC824(void* subObject, void* input);
extern "C" void fn_802FC988(void* subObject, float oldTime, float newTime, void* input);
extern "C" void fn_802FC6AC(void* subObject, void* pairData, int unk8);
extern "C" void fn_802FEA54(void* subObject, void* args);
extern "C" void fn_802FCB14(void* subObject);

// Default convex radius of the convex shapes (Havok's hkConvexShapeDefaultRadius, 0.05).
extern hkReal hkConvexShapeDefaultRadius;

// HYPOTHESIS: the list shape's child array (hkListShape::m_childInfo at 0x14 data / 0x18 size, 8 bytes per child; the
// second word of an entry is not read here).
struct hkConvexListChildInfo {
    const hkConvexShape* m_shape; // 0x00
    u32 unk4;                     // 0x04
};
struct hkConvexListShapeView : hkShape {
    u8 unkC[0x14 - 0x0C];
    const hkConvexListChildInfo* m_childInfo; // 0x14
    int m_numChildren;                        // 0x18
    u8 unk1C[0x20 - 0x1C];
    // HYPOTHESIS: Havok's m_minDistanceToUseConvexHullForGetClosestPoints: a hull point farther away than this is
    // reported as is; nearer, the children are queried.
    hkReal m_minDistanceToUseConvexHullForGetClosestPoints; // 0x20

    const hkConvexShape* getChild(int i) const { return m_childInfo[i].m_shape; }
};

// The children of a list shape seen as one convex shape (map name hkConvexListConvexShape, vtable 0x80486AA8): the
// supporting vertex is the best child's, with the child index in the high 24 bits of its id word. Only built on the
// stack by this unit (0x18 bytes).
struct hkConvexListConvexShape : hkConvexShape {
    const hkConvexListChildInfo* m_childInfo; // 0x10
    int m_numChildren;                        // 0x14

    hkConvexListConvexShape() : hkConvexShape(hkConvexShapeDefaultRadius) {}
    hkConvexListConvexShape(const hkConvexListChildInfo* childInfo, int numChildren, hkReal radius)
        : hkConvexShape(radius), m_childInfo(childInfo), m_numChildren(numChildren) {}

    virtual void getAabb(const hkTransform& xf, hkReal expansion, hkAabb& out) const {}
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
        return false;
    }
    virtual void getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const;
    virtual hkVector4* getCollisionSpheres(hkVector4* out) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& out) const;
    virtual void convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const;
    virtual void getFirstVertex(hkVector4& out) const;
};

// BYTES: the reads below go through accessors (the registers of the hull body's fields follow from it).
// HYPOTHESIS: Havok's hkConvexShape::getRadius and hkCdBody::getShapeKey, kept local to this unit.
static inline hkReal getRadius(const hkConvexShape* shape) {
    return shape->m_radius;
}
static inline u32 getShapeKey(const hkCdBody& body) {
    return body.m_shapeKey;
}

// The second body of the GSK base: the list body with the convex list shape in place of the list (0x28 bytes, a
// stack temporary of the constructor; deleted as class 0x1d with its static size).
struct hkConvexListBody : hkCdBody {
    hkConvexListConvexShape m_convexShape; // 0x10

    // HYPOTHESIS: Havok's hkCdBody::setShape. BYTES: a call, not two stores in the constructor.
    void setShape(const hkShape* shape, u32 key) {
        m_shape = (hkShape*)shape;
        m_shapeKey = key;
    }

    hkConvexListBody(const hkCdBody& listBody)
        : hkCdBody(&listBody) {
        const hkConvexListShapeView* list = (const hkConvexListShapeView*)listBody.getShape();
        hkReal radius = getRadius(list->m_childInfo[0].m_shape);
        m_convexShape.m_childInfo = list->m_childInfo;
        m_convexShape.m_numChildren = list->m_numChildren;
        m_convexShape.m_radius = radius;
        setShape(&m_convexShape, getShapeKey(listBody));
    }
    static void operator delete(void* p, unsigned long nbytes) {
        hkMemory::getInstance().deallocateChunk(p, nbytes, 0x1d);
    }
};

// The w word of a supporting vertex holds its vertex id as an integer.
static inline int& vertexIdWord(hkVector4& v) {
    return *(int*)&v.w;
}

void hkConvexListConvexShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    hkReal maxDot = -HK_REAL_MAX;
    int best = 0;
    for (int i = 0; i < m_numChildren; i++) {
        hkVector4 support;
        m_childInfo[i].m_shape->getSupportingVertex(direction, support);
        hkSimdReal dot = support.dot3(direction);
        if (dot > maxDot) {
            out = support;
            maxDot = dot;
            best = i;
        }
    }
    vertexIdWord(out) += best << 8;
}

void hkConvexListConvexShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    for (int i = 0; i < numIds; i++) {
        u16 childId = *ids & 0xFF;
        int child = *ids >> 8;
        m_childInfo[child].m_shape->convertVertexIdsToVertices(&childId, 1, out);
        int id = vertexIdWord(*out);
        id += child << 8;
        vertexIdWord(*out) = id;
        ids++;
        out++;
    }
}

void hkConvexListConvexShape::getFirstVertex(hkVector4& out) const {
    m_childInfo[0].m_shape->getFirstVertex(out);
}

void hkConvexListConvexShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = 0;
    out->m_flag = 1;
    for (int i = 0; i < m_numChildren; i++) {
        hkCollisionSpheresInfo childInfo;
        m_childInfo[i].m_shape->getCollisionSpheresInfo(&childInfo);
        out->m_numSpheres += childInfo.m_numSpheres;
    }
}

hkVector4* hkConvexListConvexShape::getCollisionSpheres(hkVector4* out) const {
    hkVector4* spheres = out;
    for (int i = 0; i < m_numChildren; i++) {
        const hkConvexShape* child = m_childInfo[i].m_shape;
        child->getCollisionSpheres(spheres);
        hkCollisionSpheresInfo childInfo;
        child->getCollisionSpheresInfo(&childInfo);
        spheres += childInfo.m_numSpheres;
    }
    return out;
}

// The GSK base is built against the whole list as one convex shape; the cache is then filled again from a second
// convex list shape. HYPOTHESIS: the separating-normal w and the 0x18 time are reset to -1 as in hkGskBaseAgent.
hkConvexListAgent::hkConvexListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                     hkContactMgr* contactMgr)
    : hkPredGskfAgent(bodyA, hkConvexListBody(bodyB), contactMgr) {
    const hkShape* shapeA = bodyA.m_shape;
    m_pairData = input.m_dispatcher;
    m_streamMode = 1;
    unk79 = 0;
    {
        const hkConvexListShapeView* list = (const hkConvexListShapeView*)bodyB.m_shape;
        hkConvexListConvexShape shape(list->m_childInfo, list->m_numChildren, list->m_childInfo[0].m_shape->m_radius);
        hkTransform aTb;
        aTb.setMulInverseMul(*(const hkTransform*)bodyA.m_motion, *(const hkTransform*)bodyB.m_motion);
        m_cache.init((const hkConvexShape*)shapeA, (const hkConvexShape*)&shape, aTb);
    }
    unk2C = -1.0f;
    unk18 = -1.0f;
}

// Head of the 0x30 sub-object: an empty list whose head points at the inline buffer after it.
struct SubObjectHead {
    void* head;   // 0x00
    int count;    // 0x04
    u32 flags;    // 0x08
};

// Argument block handed to fn_802FEA54 by updateShapeCollectionFilter (lives on the stack there).
struct FilterArgs {
    const hkCdBody* a;         // 0x00
    const hkCdBody* b;         // 0x04
    u32 bValue;                // 0x08 first word of b
    hkCollisionInput* d; // 0x0C
    int unk8;     // 0x10
};

hkCollisionAgent* hkConvexListAgent::createConvexListAgent(void* a, void* b, void* c, int flag) {
    if (flag != 0) {
        return new hkConvexListAgent(*(const hkCdBody*)a, *(const hkCdBody*)b, *(hkCollisionInput*)c,
                                     (hkContactMgr*)flag);
    }
    return new hkListAgent(a, b, c, flag);
}

// The mirror of createConvexListAgent for the list in A: the symmetric agent (or the symmetric list agent when there
// is no contact manager) with the bodies swapped.
hkCollisionAgent* hkConvexListAgent::createListConvexAgent(void* a, void* b, void* c, int flag) {
    if (flag != 0) {
        return new hkSymmetricAgent_17hkConvexListAgent_(*(const hkCdBody*)b, *(const hkCdBody*)a,
                                                         *(hkCollisionInput*)c, (hkContactMgr*)flag);
    }
    return new hkSymmetricAgent_11hkListAgent_(b, a, c, flag);
}

void hkConvexListAgent::registerAgent(void* dispatcher) {
    hkAgentFuncs convexList;
    convexList.create = (hkAgentFunc)createListConvexAgent;
    convexList.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetPenetrations;
    convexList.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetClosestPoints;
    convexList.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_17hkConvexListAgent_::staticLinearCast;
    convexList.symmetricA = 1;
    convexList.symmetricB = 1;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&convexList, HK_SHAPE_CONVEX_LIST, HK_SHAPE_CONVEX);

    hkAgentFuncs listConvex;
    listConvex.create = (hkAgentFunc)createConvexListAgent;
    listConvex.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    listConvex.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    listConvex.staticLinearCast = (hkAgentFunc)staticLinearCast;
    listConvex.symmetricA = 0;
    listConvex.symmetricB = 1;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&listConvex, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX_LIST);
}

void hkConvexListAgent::invalidateTim(void* arg) {
    if (m_streamMode) {
        hkGskBaseAgent::invalidateTim(arg);
    } else {
        fn_802FC824(subObject(), arg);
    }
}

void hkConvexListAgent::warpTime(float t0, float t1, void* arg) {
    if (m_streamMode) {
        hkGskBaseAgent::warpTime(t0, t1, arg);
    } else {
        fn_802FC988(subObject(), t0, t1, arg);
    }
}

void hkConvexListAgent::removePoint(u16 key) {
    if (m_streamMode) {
        hkGskfAgent::removePoint(key);
    }
}

void hkConvexListAgent::commitPotential(u16 key) {
    if (m_streamMode) {
        hkGskfAgent::commitPotential(key);
    }
}

void hkConvexListAgent::createZombie(u16 key) {
    if (m_streamMode) {
        hkGskfAgent::createZombie(key);
    }
}

// The closest point is first taken from the list as one convex hull: when the hull penetrates, or its point is
// nearer than the shape's threshold, the children are queried instead.
void hkConvexListAgent::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    HK_TIMER_BEGIN_LIST("CvxList", "checkHull");
    {
        hkConvexListBody hull(b);
        hkFlagCdBodyPairCollector collector;
        // MATCH-ONLY: the call and the test go through a reference (register of the hull shape's vtable).
        hkFlagCdBodyPairCollector& checker = collector;
        hkGskBaseAgent::staticGetPenetrations(a, hull, c, &checker);
        if (checker.m_hit) {
            HK_TIMER_SPLIT_LIST("children");
            hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticGetClosestPoints(a, b, c, (hkPenetrationTarget*)d);
        } else {
            hkClosestCdPointCollector closest;
            hkGskBaseAgent::staticGetClosestPoints(a, hull, c, &closest);
            if (closest.hasHit()) {
                const hkConvexListShapeView* list = (const hkConvexListShapeView*)b.m_shape;
                hkReal dist = closest.m_point.m_normal.w;
                if (dist > list->m_minDistanceToUseConvexHullForGetClosestPoints) {
                    hkCdPoint point;
                    point.m_cdBodyA = &a;
                    point.m_cdBodyB = &b;
                    point.m_contact.m_position = closest.m_point.m_position;
                    point.m_contact.m_normal = closest.m_point.m_normal;
                    point.m_contact.m_normal.w = dist;
                    ((hkCdPointCollector*)d)->addCdPoint(&point);
                } else {
                    HK_TIMER_SPLIT_LIST("children");
                    hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticGetClosestPoints(a, b, c,
                                                                                              (hkPenetrationTarget*)d);
                }
            }
        }
    }
    HK_TIMER_END_LIST();
}

void hkConvexListAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    staticGetClosestPoints(a, b, c, d);
}

// The whole list is first tested as one convex hull; only when the hull penetrates are the children queried (through
// the shape collection path).
void hkConvexListAgent::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    HK_TIMER_BEGIN_LIST("CvxList", "checkHull");
    {
        hkConvexListBody hull(b);
        hkFlagCdBodyPairCollector checker;
        hkGskBaseAgent::staticGetPenetrations(a, hull, c, &checker);
        if (checker.m_hit) {
            HK_TIMER_SPLIT_LIST("children");
            hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticGetPenetrations(a, b, c, (hkPenetrationTarget*)d);
        }
    }
    HK_TIMER_END_LIST();
}

void hkConvexListAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    staticGetPenetrations(a, b, c, d);
}

// The cast is first made against the list as one convex hull; only when the hull is hit are the children cast
// against.
void hkConvexListAgent::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* d,
                                         void* e) {
    HK_TIMER_BEGIN_LIST("CvsListAgent", "checkHull");
    {
        hkConvexListBody hull(b);
        hkSimpleClosestContactCollector checker;
        hkIterativeLinearCastAgent::staticLinearCast(a, hull, c, &checker, &checker);
        if (checker.m_hit) {
            HK_TIMER_SPLIT_LIST("child");
            hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticLinearCast(a, b, c, d, e);
        }
    }
    HK_TIMER_END_LIST();
}

void hkConvexListAgent::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* d, void* e) {
    staticLinearCast(a, b, c, d, e);
}

void hkConvexListAgent::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& d) {
    if (!(bool)m_streamMode) {
        FilterArgs args;
        args.a = &a;
        args.b = &b;
        args.d = &d;
        args.unk8 = unk8;
        args.bValue = (u32)b.m_shape;
        fn_802FEA54(&unk30, &args);
    }
}

void hkConvexListAgent::switchToStreamMode() {
    hkGskManifoldUtil::hkGskManifold_cleanup((hkGskManifold*)subObject(), (hkContactMgr*)unk8);
    m_streamMode = 0;
    SubObjectHead* sub = (SubObjectHead*)subObject();
    if (sub != 0) {
        sub->head = (u8*)sub + 0xC;
        sub->count = 0;
        sub->flags = 0x80000001;
    }
    fn_802FCB14(subObject());
    m_unk7A = 0x19;
    streamUnk40() = 0.0f;
}

void hkConvexListAgent::switchToGskMode() {
    fn_802FC6AC(subObject(), m_pairData, unk8);
    ((SubObjectHead*)subObject())->head = 0;
    m_streamMode = 1;
}

void hkConvexListAgent::cleanup() {
    if (m_streamMode) {
        hkGskManifoldUtil::hkGskManifold_cleanup((hkGskManifold*)subObject(), (hkContactMgr*)unk8);
    } else {
        fn_802FC6AC(subObject(), m_pairData, unk8);
    }
    delete this;
}

// The output's state before the hull agent runs: put back when processCollision has to run the other mode instead.
// HYPOTHESIS: the name.
struct hkProcessCollisionOutputBackup {
    hkProcessCdPoint* m_firstFreeContactPoint;                   // 0x0000
    hkProcessCollisionOutput::PotentialInfo m_potentialContacts; // 0x0004 only filled when the output has one
    hkProcessCollisionOutput::ToiInfo m_toi;                     // 0x1010

    hkProcessCollisionOutputBackup(const hkProcessCollisionOutput& output) {
        m_toi.m_time = HK_REAL_MAX;
        m_firstFreeContactPoint = output.m_firstFreeContactPoint;
        m_toi = output.m_toi;
        if (output.m_potentialContacts) {
            m_potentialContacts = *output.m_potentialContacts;
        }
    }
    // A time of impact the hull agent found is withdrawn from the contact manager first.
    void restore(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr,
                 hkProcessCollisionOutput& output) const {
        if (output.m_toi.m_time != m_toi.m_time) {
            contactMgr->removeToi(*(const hkCollidable*)bodyA.getRootCollidable(),
                                  *(const hkCollidable*)bodyB.getRootCollidable(), output.m_toi.m_properties);
            output.m_toi = m_toi;
        }
        output.m_firstFreeContactPoint = m_firstFreeContactPoint;
        if (output.m_potentialContacts) {
            *output.m_potentialContacts = m_potentialContacts;
        }
    }
};

// The vertex id at a point's byte offset (offset >> 3) of the id list behind the manifold's points (the helper of
// hkGskManifoldUtil.cpp; this unit adds the point count through the point list). The high byte is the list child.
static inline u16 hkGskManifold_vertexId(const hkGskManifold& manifold, int offset) {
    const u8* ids = (const u8*)&manifold.m_points[manifold.m_countC];
    return *(const u16*)(ids + (offset >> 3));
}

// Inline form of hkMath::min2.
static inline hkReal hkConvexListAgent_min2(hkReal a, hkReal b) {
    return a < b ? a : b;
}

// BYTES: hkVector4::length3 with the square root estimate held in a double (as in hkWorld.cpp and hkRigidBody.cpp).
static inline hkReal hkConvexListAgent_sqrtInv(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}
static inline hkSimdReal hkConvexListAgent_length3(const hkVector4& v) {
    return 1.0f / hkConvexListAgent_sqrtInv(v.lengthSquared3());
}

// In GSK mode the list is one convex hull. When the hull's result cannot stand for the children (its time of impact or
// its first manifold point rests on more than one child, or the hull is too deep), the output is put back and the agent
// changes to stream mode, which runs one child agent per list child; every 25 steps stream mode tries the hull again.
void hkConvexListAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                         void* out) {
    HK_TIMER_BEGIN_LIST("CvxLst", "Tim");
    const hkConvexListShapeView* list = (const hkConvexListShapeView*)bodyB.getShape();
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkVector4 timInfo;
    {
        const hkMotionState* msA = bodyA.getMotionState();
        const hkMotionState* msB = bodyB.getMotionState();
        hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, timInfo);
    }
    hkProcessCollisionOutputBackup backup(output);
    if (m_streamMode) {
    gskMode:
        if (unk2C > input.getTolerance()) {
            unk2C -= timInfo.w + timInfo.dot3(*(hkVector4*)&unk20);
            if (unk2C > input.getTolerance()) {
                if (((hkGskManifold*)&unk30)->m_countC != 0) {
                    hkGskManifoldUtil::hkGskManifold_cleanup((hkGskManifold*)&unk30, (hkContactMgr*)unk8);
                }
                goto end;
            }
        }
        HK_TIMER_SPLIT_LIST("Gsk");
        hkConvexListBody hull(bodyB);
        hkPredGskfAgent::processCollision(bodyA, hull, input, &output);
        if (output.m_toi.m_time != backup.m_toi.m_time) {
            const hkGskCache& cache = output.m_toi.m_gskCache;
            int child = cache.m_vertices[cache.m_dimA] & 0xFF00;
            for (int i = cache.m_dimA + 1; i < cache.m_dimA + cache.m_dimB; i++) {
                if (child != (cache.m_vertices[i] & 0xFF00)) {
                switchToStream:
                    backup.restore(bodyA, bodyB, (hkContactMgr*)unk8, output);
                    switchToStreamMode();
                    goto streamMode;
                }
            }
        }
        if (((hkGskManifold*)&unk30)->m_countC != 0) {
            const hkGskManifoldEntry& point = ((hkGskManifold*)&unk30)->m_points[0];
            int child = hkGskManifold_vertexId(*(hkGskManifold*)&unk30, point.m_vertexOffsets[point.unk0]) & 0xFF00;
            for (int i = point.unk0 + 1; i < point.unk0 + point.unk1; i++) {
                int other = hkGskManifold_vertexId(*(hkGskManifold*)&unk30, point.m_vertexOffsets[i]) & 0xFF00;
                if (child != other) {
                    goto switchToStream;
                }
            }
            if (!(bool)unk79) {
                const hkCollidable* rootA = (const hkCollidable*)bodyA.getRootCollidable();
                const hkCollidable* rootB = (const hkCollidable*)bodyB.getRootCollidable();
                if (unk2C < -(2.0f * hkConvexListAgent_min2(rootA->m_allowedPenetrationDepth,
                                                            rootB->m_allowedPenetrationDepth))) {
                    goto switchToStream;
                }
            }
        }
    } else {
    streamMode:
        HK_TIMER_SPLIT_LIST("Stream");
        if (m_unk7A-- < 0) {
            m_unk7A = 0x19;
            hkConvexListConvexShape shape(list->m_childInfo, list->m_numChildren, list->getChild(0)->m_radius);
            hkTransform aTb;
            aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
            hkGskClosestPointInput gskInput;
            gskInput.m_shapeA = bodyA.getShape();
            gskInput.m_shapeB = &shape;
            gskInput.m_aTb = &aTb;
            gskInput.m_transformA = &bodyA.getTransform();
            gskInput.m_tolerance = input.getTolerance();
            hkVector4 position;
            if (fn_8031AD90(gskInput, m_cache, *(hkVector4*)&unk20, position) != HK_SUCCESS) {
                switchToGskMode();
                backup.restore(bodyA, bodyB, (hkContactMgr*)unk8, output);
                goto gskMode;
            }
            streamUnk40() = -unk2C;
        }
        streamUnk40() -= hkConvexListAgent_length3(timInfo);
        hkAgent3ProcessInput in3;
        in3.m_bodyA = &bodyA;
        in3.m_bodyB = &bodyB;
        in3.m_contactMgr = (hkContactMgr*)unk8;
        in3.m_input = &input;
        in3.m_linearTimInfo = timInfo;
        const hkMotionState* msA = bodyA.getMotionState();
        const hkMotionState* msB = bodyB.getMotionState();
        in3.m_aTb.setMulInverseMul(msA->getTransform(), msB->getTransform());
        int size = list->m_numChildren;
        hkLocalBuffer<unsigned int> hitList(size + 1); // hkLocalBuffer<Ui> in the map (its destructor is in this unit)
        for (int i = 0; i < size; i++) {
            hitList[i] = i;
        }
        hitList[size] = 0xFFFFFFFF;
        fn_802FCCF0((hkAgent1nTrack*)subObject(), &in3, (const hkShapeCollection*)list,
                    (const u32*)hitList.m_data, size, &output);
    }
end:
    unk79 = true;
    HK_TIMER_END_LIST();
}

template <class T>
void hkSymmetricAgentLinearCast<T>::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    T::getPenetrations(b, a, c, &wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, hkPenetrationTarget* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    T::staticGetPenetrations(b, a, c, (hkPenetrationTarget*)&wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    T::getClosestPoints(b, a, c, &wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, hkPenetrationTarget* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    T::staticGetClosestPoints(b, a, c, (hkPenetrationTarget*)&wrapped);
}

// Symmetric wrapper of hkListAgent and of this agent (map names hkSymmetricAgentLinearCast_11hkListAgent___
// and hkSymmetricAgentLinearCast_17hkConvexListAgent___updateShapeCollectionFilter): swap the bodies, forward.
template <class T>
void hkSymmetricAgentLinearCast<T>::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c) {
    T::updateShapeCollectionFilter(b, a, c);
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_11hkListAgent_::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkListAgent::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkListAgent::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_17hkConvexListAgent_::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkConvexListAgent::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkConvexListAgent::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

// The shape collection agent's static queries take the bodies by reference.
template <>
void hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c,
                                                                              hkPenetrationTarget* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    hkShapeCollectionAgent::staticGetPenetrations(b, a, c,
                                                  &wrapped);
}

template <>
void hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c,
                                                                               hkPenetrationTarget* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    hkShapeCollectionAgent::staticGetClosestPoints(b, a, c,
                                                   &wrapped);
}

// Same for the shape collection agent (instantiated in this unit); its static cast takes the bodies by reference.
template <>
void hkSymmetricAgentLinearCast<hkShapeCollectionAgent>::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkShapeCollectionAgent::staticLinearCast(b, a, flippedInput, &flipped,
                                                 &flippedStart);
    } else {
        hkShapeCollectionAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

template void hkSymmetricAgentLinearCast<hkListAgent>::getPenetrations(const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkListAgent>::getClosestPoints(const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkListAgent>::processCollision(const hkCdBody&, const hkCdBody&, hkProcessCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkListAgent>::updateShapeCollectionFilter(const hkCdBody&, const hkCdBody&, hkCollisionInput&);

template void hkSymmetricAgentLinearCast<hkConvexListAgent>::getPenetrations(const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetPenetrations(const hkCdBody&, const hkCdBody&, hkCollisionInput&, hkPenetrationTarget*);
template void hkSymmetricAgentLinearCast<hkConvexListAgent>::getClosestPoints(const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetClosestPoints(const hkCdBody&, const hkCdBody&, hkCollisionInput&, hkPenetrationTarget*);

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_17hkConvexListAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkConvexListAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkConvexListAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

template void hkSymmetricAgentLinearCast<hkConvexListAgent>::processCollision(const hkCdBody&, const hkCdBody&, hkProcessCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkConvexListAgent>::updateShapeCollectionFilter(const hkCdBody&, const hkCdBody&, hkCollisionInput&);
