// Havok translation unit hkMultiSphereAgent.o (main.dol 0x802BABC4-0x802C0590).
// Not yet decompiled. Functions in address order:
//   0x802BABC4   204  registerAgent
//   0x802BAC90   124  createListAAgent
//   0x802BAD0C   132  createListBAgent
//   0x802BAD90   152  __dt
//   0x802BAEB8  1172  __ct
//   0x802BB3A8   148  cleanup
//   0x802BB43C  1112  processCollision
//   0x802BB894  1016  getClosestPoints
//   0x802BBC8C  1056  staticGetClosestPoints
//   0x802BC0AC  1020  linearCast
//   0x802BC4A8  1064  staticLinearCast
//   0x802BC8D0  1040  getPenetrations
//   0x802BCCE0  1080  staticGetPenetrations
//   0x802BD118   352  linearCast
//   0x802BD278    72  getPenetrations
//   0x802BD2C0    72  staticGetPenetrations
//   0x802BD308    72  getClosestPoints
//   0x802BD350    72  staticGetClosestPoints
//   0x802BD398   352  staticLinearCast
//   0x802BD4F8   412  processCollision
//   0x802BD694     4  updateShapeCollectionFilter
//   0x802BD698   160  __dt
//   0x802BD738   204  registerAgent
//   0x802BD804   212  createTriangleMultiSphereAgent
//   0x802BD8D8    92  __dt
//   0x802BD934   196  createMultiSphereTriangleAgent
//   0x802BD9F8   144  cleanup
//   0x802BDA88  1692  getClosestPoints
//   0x802BE124  1696  staticGetClosestPoints
//   0x802BE7C4  1432  getPenetrations
//   0x802BED5C  1440  staticGetPenetrations
//   0x802BF2FC  1844  processCollision
//   0x802BFA30    72  getPenetrations
//   0x802BFA78    72  staticGetPenetrations
//   0x802BFAC0    72  getClosestPoints
//   0x802BFB08    72  staticGetClosestPoints
//   0x802BFB50   352  staticLinearCast
//   0x802BFCB0  2176  processCollision
//   0x802C0530     4  updateShapeCollectionFilter
//   0x802C0534    92  __dt

// MATCH-ONLY: this unit needs the other reference order in hkVector4Util::transformPoints.
#define HK_TRANSFORM_POINTS_INPUT_FIRST
#include <havok/hkMultiSphereAgent.h>
#include <havok/hkVector4Util.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkMultiSphereShape.h>
#include <havok/hkSphereShape.h>
#include <havok/hkMotionState.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkCdBody.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkTriangleShape.h>
#include <havok/hkCollideTriangleUtil.h>

// Stand-ins for the query functions of the symmetric multi-sphere agents (not written yet).
void hkMultiSphereAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs listB;
    listB.create = (hkAgentFunc)createListBAgent;
    listB.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticGetPenetrations;
    listB.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticGetClosestPoints;
    listB.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticLinearCast;
    listB.symmetricA = 1;
    listB.symmetricB = 1;
    dispatcher->registerCollisionAgent(&listB, -1, HK_SHAPE_MULTI_SPHERE);

    hkAgentFuncs listA;
    listA.create = (hkAgentFunc)createListAAgent;
    listA.staticGetPenetrations = (hkAgentFunc)hkMultiSphereAgent::staticGetPenetrations;
    listA.staticGetClosestPoints = (hkAgentFunc)hkMultiSphereAgent::staticGetClosestPoints;
    listA.staticLinearCast = (hkAgentFunc)hkMultiSphereAgent::staticLinearCast;
    listA.symmetricA = 0;
    listA.symmetricB = 1;
    dispatcher->registerCollisionAgent(&listA, HK_SHAPE_MULTI_SPHERE, -1);
}

hkMultiSphereAgent* hkMultiSphereAgent::createListAAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    hkReferencedObject* mem = (hkReferencedObject*)hkMemory::getInstance().allocateChunk(0x38, 0x1d);
    mem->m_memSizeAndFlags = 0x38;
    hkMultiSphereAgent* agent = (hkMultiSphereAgent*)mem;
    new (agent) hkMultiSphereAgent(*(const hkCdBody*)unk0, *(const hkCdBody*)unk1, *(hkCollisionInput*)unk2, contactMgr);
    return agent;
}

hkMultiSphereAgent* hkMultiSphereAgent::createListBAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgent_18hkMultiSphereAgent_(*(const hkCdBody*)unk1, *(const hkCdBody*)unk0,
                                                      *(hkCollisionInput*)unk2, contactMgr);
}

void hkMultiSphereAgent::cleanup() {
    for (int i = 0; i < m_entries.m_size; i++) {
        m_entries.begin()[i].agent->cleanup();
    }
    delete this;
}

// Runs each child agent against one sphere of the shape: a sphere shape on the stack takes the sphere's radius and a
// copy of A's motion state the sphere's center (rotated into world space), so the child sees a plain sphere body.
// HYPOTHESIS: the motion state assignment of these queries copies the transform through four vector temporaries (the
// target keeps their dead stack copies, col0 at the top and the translation lowest). Kept local to this unit: an
// hkTransform::operator= of this form costs hkSweptTransformUtil::warpTo 30%.
static inline void hkMultiSphereAgent_copyMotionState(hkMotionState& dst, const hkMotionState& src) {
    hkVector4 tr;
    hkRotation rot; // TODO: clean up: unused; MATCH-ONLY with the references below (stack layout and scheduling)
    hkVector4 c2;
    hkVector4 c1;
    hkVector4 c0;
    c0 = src.m_transform.m_rotation.m_col0;
    c1 = src.m_transform.m_rotation.m_col1;
    c2 = src.m_transform.m_rotation.m_col2;
    tr = src.m_transform.m_translation;
    const hkVector4& r0 = c0;
    const hkVector4& r1 = c1;
    const hkVector4& r2 = c2;
    const hkVector4& r3 = tr;
    dst.m_transform.m_rotation.m_col0 = r0;
    dst.m_transform.m_rotation.m_col1 = r1;
    dst.m_transform.m_rotation.m_col2 = r2;
    dst.m_transform.m_translation = r3;
    dst.m_sweptTransform = src.m_sweptTransform;
    dst.m_deltaAngle = src.m_deltaAngle;
    dst.m_objectRadius = src.m_objectRadius;
    dst.m_maxLinearVelocity = src.m_maxLinearVelocity;
    dst.m_maxAngularVelocity = src.m_maxAngularVelocity;
    dst.m_linearDamping = src.m_linearDamping;
    dst.m_angularDamping = src.m_angularDamping;
    dst.m_deactivationClass = src.m_deactivationClass;
    dst.m_deactivationCounter = src.m_deactivationCounter;
}

// The child bodies share one sphere shape and one copy of A's motion state on the stack; for each sphere the copy is moved
// by the sphere's center (rotated into world space) and the dispatcher picks the child agent.
// The parameters are const references (the Havok form; the map gives no signature): with void* parameters and casts the
// target's hkCollisionAgent vtable store is lost (it needs the motion state copy, which stores an hkSimdReal into the
// stack, to read through a const source; see TIPS).
// NONMATCHING (~97%): the dead transform temporaries of the copy are laid out the other way round (col0 lowest in ours),
// and the dispatcher pointer is loaded one slot earlier.
// BYTES: the create functions call the constructor, so it is not auto-inlined into them.
#pragma push
#pragma auto_inline off
hkMultiSphereAgent::hkMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                       hkContactMgr* contactMgr)
    : hkCollisionAgent((int)contactMgr) {
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    int numSpheres = shape->m_numSpheres;
    m_entries.reserveSmart(numSpheres);
    hkSphereShape sphere(0.0f);
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkCdBody childBody(&bodyA, childMotion);
    const hkVector4* s = shape->m_spheres;
    for (int i = 0; i < numSpheres; i++) {
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, *s);
        const hkMotionState* src = (const hkMotionState*)bodyA.m_motion;
        motion.m_transform.m_translation.x = src->m_transform.m_translation.x + center.x;
        motion.m_transform.m_translation.y = src->m_transform.m_translation.y + center.y;
        motion.m_transform.m_translation.z = src->m_transform.m_translation.z + center.z;
        motion.m_transform.m_translation.w = src->m_transform.m_translation.w + center.w;
        motion.m_sweptTransform.m_centerOfMass0.x = src->m_sweptTransform.m_centerOfMass0.x + center.x;
        motion.m_sweptTransform.m_centerOfMass0.y = src->m_sweptTransform.m_centerOfMass0.y + center.y;
        motion.m_sweptTransform.m_centerOfMass0.z = src->m_sweptTransform.m_centerOfMass0.z + center.z;
        motion.m_sweptTransform.m_centerOfMass0.w = src->m_sweptTransform.m_centerOfMass0.w + center.w;
        motion.m_sweptTransform.m_centerOfMass1.x = src->m_sweptTransform.m_centerOfMass1.x + center.x;
        motion.m_sweptTransform.m_centerOfMass1.y = src->m_sweptTransform.m_centerOfMass1.y + center.y;
        motion.m_sweptTransform.m_centerOfMass1.z = src->m_sweptTransform.m_centerOfMass1.z + center.z;
        motion.m_sweptTransform.m_centerOfMass1.w = src->m_sweptTransform.m_centerOfMass1.w + center.w;
        sphere.m_radius = s->w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        hkMultiSphereAgentEntry* entry = m_entries.expandByUnchecked(1);
        entry->agent = input.m_dispatcher->getNewCollisionAgent(childBody, bodyB, input, contactMgr);
        entry->unk0 = i;
        s++;
    }
}
#pragma pop


// Queries of the multi-sphere agent: each child agent (or, for the statics, the dispatcher's function for the sphere
// against B) runs against one sphere of the shape. A sphere shape on the stack takes the sphere's radius and a copy of
// A's motion state the sphere's center rotated into world space, so the child sees a plain sphere body.
// NONMATCHING: the dead stack copies of the transform vectors are scheduled differently (96-97%); the statics also
// differ in register coloring (86-97%). The linear cast always uses the first entry's agent (as in the target).
// Runs every child agent's processCollision against its sphere. The child motion state copy is moved by the
// sphere's center in the transform and both swept centers of mass.
// TODO: clean up: draft (scheduling of the motion state copy as in the queries below).
void hkMultiSphereAgent::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkMotionState* src; // TODO: clean up (declared first for the register order)
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        src = (const hkMotionState*)bodyA->m_motion;
        motion.m_transform.m_translation.x = src->m_transform.m_translation.x + center.x;
        motion.m_transform.m_translation.y = src->m_transform.m_translation.y + center.y;
        motion.m_transform.m_translation.z = src->m_transform.m_translation.z + center.z;
        motion.m_transform.m_translation.w = src->m_transform.m_translation.w + center.w;
        motion.m_sweptTransform.m_centerOfMass0.x = src->m_sweptTransform.m_centerOfMass0.x + center.x;
        motion.m_sweptTransform.m_centerOfMass0.y = src->m_sweptTransform.m_centerOfMass0.y + center.y;
        motion.m_sweptTransform.m_centerOfMass0.z = src->m_sweptTransform.m_centerOfMass0.z + center.z;
        motion.m_sweptTransform.m_centerOfMass0.w = src->m_sweptTransform.m_centerOfMass0.w + center.w;
        motion.m_sweptTransform.m_centerOfMass1.x = src->m_sweptTransform.m_centerOfMass1.x + center.x;
        motion.m_sweptTransform.m_centerOfMass1.y = src->m_sweptTransform.m_centerOfMass1.y + center.y;
        motion.m_sweptTransform.m_centerOfMass1.z = src->m_sweptTransform.m_centerOfMass1.z + center.z;
        motion.m_sweptTransform.m_centerOfMass1.w = src->m_sweptTransform.m_centerOfMass1.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->processCollision(childBody, b, c, d);
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->getClosestPoints(childBody, b, c, target);
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    int typeB = bodyB.m_shape->getType();
    const hkVector4* spheres = shape->m_spheres;
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA.m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getGetClosestPointsFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->linearCast(childBody, b, c, target, d);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    int typeB = bodyB.m_shape->getType();
    const hkVector4* spheres = shape->m_spheres;
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA.m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getLinearCastFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target, d);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->getPenetrations(childBody, b, c, target);
        if (((hkCdBodyPairCollector*)target)->m_earlyOut) {
            break;
        }
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    int typeB = bodyB.m_shape->getType();
    const hkVector4* spheres = shape->m_spheres;
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA.m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getGetPenetrationsFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target);
        if (((hkCdBodyPairCollector*)target)->m_earlyOut) {
            break;
        }
    }
    HK_TIMER_END();
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_18hkMultiSphereAgent_::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkMultiSphereAgent::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkMultiSphereAgent::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkMultiSphereAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkMultiSphereAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<hkMultiSphereAgent>(this, a, b, c, d);
}

// The multi-sphere agent keeps no filtered children, so the swapped forward is empty.
void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b,
                                                                                   hkCollisionInput& c) {}

void hkMultiSphereTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs triangle;
    triangle.create = (hkAgentFunc)createTriangleMultiSphereAgent;
    triangle.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticGetPenetrations;
    triangle.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticGetClosestPoints;
    triangle.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticLinearCast;
    triangle.symmetricA = 1;
    triangle.symmetricB = 0;
    dispatcher->registerCollisionAgent(&triangle, HK_SHAPE_TRIANGLE, HK_SHAPE_MULTI_SPHERE);

    hkAgentFuncs multiSphere;
    multiSphere.create = (hkAgentFunc)createMultiSphereTriangleAgent;
    multiSphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    multiSphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    multiSphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    multiSphere.symmetricA = 0;
    multiSphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&multiSphere, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_TRIANGLE);
}

hkMultiSphereTriangleAgent::hkMultiSphereTriangleAgent(const hkCdBody& triangleBody, hkContactMgr* contactMgr)
    : hkIterativeLinearCastAgent((int)contactMgr) {
    for (int i = 0; i < 8; i++) {
        m_contactPointId[i] = 0xFFFF;
    }
    const hkTriangleShape* triangle = (const hkTriangleShape*)triangleBody.m_shape;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->m_vertexA, (hkVector4*)m_closestPointTriangleCache);
}

hkMultiSphereTriangleAgent* hkMultiSphereTriangleAgent::createTriangleMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                                    hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_(bodyA, contactMgr);
}

hkMultiSphereTriangleAgent* hkMultiSphereTriangleAgent::createMultiSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                                    hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkMultiSphereTriangleAgent(bodyB, contactMgr);
}

void hkMultiSphereTriangleAgent::cleanup() {
    for (int i = 0; i < 8; i++) {
        if (m_contactPointId[i] != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(m_contactPointId[i]);
        }
    }
    delete this;
}

#include <havok/hkCdPoint.h>

#pragma push
#pragma fp_contract on
#pragma pop

// The timer names of the triangle agent are a separate string object (lbl_8040FF18: "TtMultiSphereTriangle", "Et" at
// 0x16), not part of the unit's string pool. HYPOTHESIS: the original's pooling; the stand-in below matches the code.
extern "C" const char lbl_8040FF18[];

// Every sphere of A against the triangle B, in world space: a sphere within the tolerance reports the closest point
// of the triangle (on its surface, the normal pointing to the sphere, w the distance between the surfaces). The agent
// keeps the triangle cache; the static form builds it on the stack.
#pragma push
#pragma fp_contract on
void hkMultiSphereTriangleAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FF18);
    const hkTriangleShape* triB = (const hkTriangleShape*)b.m_shape;
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.m_shape;
    hkVector4Util::transformPoints(*(const hkTransform*)b.m_motion, triVerts, 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(*(const hkTransform*)a.m_motion, localSpheres, numSpheres, worldSpheres);
    hkCdPoint event;
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum + c.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = -result.m_distance + triR;
            hkReal sep = result.m_distance - radiusSum;
            event.m_contact.m_position.setAddMul4(spherePos, result.m_hitDirection, d);
            event.m_contact.m_normal = result.m_hitDirection;
            event.m_contact.m_normal.w = sep;
            ((hkCdPointCollector*)target)->addCdPoint(&event);
        }
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FF18 + 0x16);
}

void hkMultiSphereTriangleAgent::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_MONITOR_TIMER_COMMAND(lbl_8040FF18);
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.m_shape;
    const hkTriangleShape* triB = (const hkTriangleShape*)b.m_shape;
    hkVector4 triVertices[3];
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4Util::transformPoints(*(const hkTransform*)b.m_motion, triVerts, 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(*(const hkTransform*)a.m_motion, localSpheres, numSpheres, worldSpheres);
    hkCdPoint event;
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triB->m_vertexA, (hkVector4*)cache);
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)cache, result);
        if (result.m_distance < radiusSum + c.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = triR - result.m_distance;
            hkReal sep = result.m_distance - radiusSum;
            event.m_contact.m_position.setAddMul4(spherePos, result.m_hitDirection, d);
            event.m_contact.m_normal = result.m_hitDirection;
            event.m_contact.m_normal.w = sep;
            ((hkCdPointCollector*)target)->addCdPoint(&event);
        }
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8040FF18 + 0x16);
}
// The pair penetrates when some sphere of A is closer to the triangle B (in world space) than the sum of the radii;
// the first such sphere reports it. No timer bracket.
void hkMultiSphereTriangleAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    const hkTriangleShape* triB = (const hkTriangleShape*)b.m_shape;
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.m_shape;
    hkVector4Util::transformPoints(*(const hkTransform*)b.m_motion, triVerts, 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(*(const hkTransform*)a.m_motion, localSpheres, numSpheres, worldSpheres);
    hkCdPoint event; // TODO: clean up -- unused; the target keeps its body stores (the query was copied from getClosestPoints)
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum) {
            ((hkCdBodyPairCollector*)target)->addCdBodyPair(a, b);
            return;
        }
    }
}

void hkMultiSphereTriangleAgent::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    const hkTriangleShape* triB = (const hkTriangleShape*)b.m_shape;
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.m_shape;
    hkVector4 triVertices[3];
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4Util::transformPoints(*(const hkTransform*)b.m_motion, triVerts, 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(*(const hkTransform*)a.m_motion, localSpheres, numSpheres, worldSpheres);
    hkCdPoint event; // TODO: clean up -- unused; the target keeps its body stores (the query was copied from getClosestPoints)
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triB->m_vertexA, (hkVector4*)cache);
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)cache, result);
        if (result.m_distance < radiusSum) {
            ((hkCdBodyPairCollector*)target)->addCdBodyPair(a, b);
            return;
        }
    }
}

#include <havok/hkProcessCollisionOutput.h>

// The timer names of processCollision sit in .data/.sdata, outside the unit's string pool (see hkMultiRayConvexAgent.cpp).
extern "C" char lbl_80486EA0[]; // HYPOTHESIS: "TtMultiSphereTri"
extern "C" char lbl_8059EF90[3]; // "Et"

// Keeps one contact point per sphere of A while it is within the tolerance of the triangle B: written straight into the
// output's next free point, registered with the contact manager the first time, and removed once they separate. The
// spheres are walked forwards while the id index counts down from the last sphere.
// BYTES: the symmetric processCollision inlines this whole body (the unit's auto-inline limit is raised for it).
#pragma push
#pragma inline_max_auto_size(2000)
void hkMultiSphereTriangleAgent::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND(lbl_80486EA0);
    const hkTriangleShape* triB = (const hkTriangleShape*)b.m_shape;
    const hkVector4* triVerts = &triB->m_vertexA;
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.m_shape;
    hkVector4Util::transformPoints(*(const hkTransform*)b.m_motion, triVerts, 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(*(const hkTransform*)a.m_motion, localSpheres, numSpheres, worldSpheres);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    const hkVector4* spherePos = worldSpheres;
    for (int i = numSpheres - 1; i >= 0; localSpheres++, spherePos++, i--) {
        hkSimdReal radiusSum = localSpheres->w + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(*spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum + input.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = triR - result.m_distance;
            hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
            point.m_contact.m_position.setAddMul4(*spherePos, result.m_hitDirection, d);
            point.m_contact.m_normal = result.m_hitDirection;
            point.m_contact.m_normal.w = result.m_distance - radiusSum;
            if (m_contactPointId[i] == 0xFFFF) {
                m_contactPointId[i] = ((hkContactMgr*)unk8)->addContactPoint(a, b, input, output, 0, point.m_contact);
            }
            if (m_contactPointId[i] != 0xFFFF) {
                output.m_firstFreeContactPoint++;
                point.m_contactPointId = m_contactPointId[i];
            }
        } else if (m_contactPointId[i] != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(m_contactPointId[i]);
            m_contactPointId[i] = 0xFFFF;
        }
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8059EF90);
}
#pragma pop

void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<hkMultiSphereTriangleAgent>(this, a, b, c, d);
}

#pragma pop

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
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

// Queries with the bodies swapped: the collector is wrapped in one that turns the results back.
void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    hkMultiSphereAgent::getPenetrations(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    hkMultiSphereAgent::staticGetPenetrations(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    hkMultiSphereAgent::getClosestPoints(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_18hkMultiSphereAgent_::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    hkMultiSphereAgent::staticGetClosestPoints(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    hkMultiSphereTriangleAgent::getPenetrations(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    hkMultiSphereTriangleAgent::staticGetPenetrations(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    hkMultiSphereTriangleAgent::getClosestPoints(b, a, c, &wrapped);
}

void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    hkMultiSphereTriangleAgent::staticGetClosestPoints(b, a, c, &wrapped);
}

// The triangle agent keeps no filtered children either (empty swapped forward).
void hkSymmetricAgentLinearCast_26hkMultiSphereTriangleAgent_::updateShapeCollectionFilter(const hkCdBody& a,
                                                                                           const hkCdBody& b,
                                                                                           hkCollisionInput& c) {}
