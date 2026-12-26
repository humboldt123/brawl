#pragma once

#include <havok/hkIterativeLinearCastAgent.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkArray.h>
#include <havok/hkShape.h>
#include <havok/hkVector4.h>
#include <havok/hkBvAgent.h>

// Shape made of rays (HK_SHAPE_MULTI_RAY). HYPOTHESIS: only the ray array is known, from the agents (no reflection
// class for it in this build). Each ray is two points; the first point's w holds the ray length.
struct hkMultiRayShape : hkShape {
    struct Ray {
        hkVector4 m_start; // 0x00
        hkVector4 m_end;   // 0x10
    };
    hkArray<Ray> m_rays;              // 0x0C
    hkReal m_rayPenetrationDistance; // 0x18 HYPOTHESIS: added to every hit distance by the agent
};

struct hkCollisionDispatcher;
struct hkCdBody;
struct hkCollisionInput;
struct hkContactMgr;

// Agent for a convex shape against a multi-ray shape (shape type HK_SHAPE_MULTI_RAY). Object size 0x20.
// 0x08 (hkCollisionAgent::unk8) is the contact manager; 0x0C holds one contact point id per ray (0xFFFF = none),
// with inline room for four. cleanup() removes every contact point still held.
struct hkMultiRayConvexAgent : hkIterativeLinearCastAgent {
    hkInplaceArray<u16, 4> m_contactPointIds; // 0x0C

    // HYPOTHESIS: the constructor takes the two bodies of the pair, a third value and the contact manager.
    hkMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr);
    virtual ~hkMultiRayConvexAgent();

    // Registers the convex x multi-ray agent functions with the dispatcher (two pairs, see the .cpp).
    static void registerAgent(hkCollisionDispatcher* dispatcher);
    // Creates the convex x multi-ray agent (the convex shape first). Its vtable is the symmetric one.
    static hkMultiRayConvexAgent* createConvexMultiRayAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr);
    // Creates the multi-ray x convex agent in the order given.
    static hkMultiRayConvexAgent* createMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr);

    virtual void cleanup();
    virtual void processCollision(const hkCdBody& unk0, const hkCdBody& unk1, hkProcessCollisionInput& unk2, void* unk3);
    virtual void getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    static void staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    virtual void getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    static void staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
};
