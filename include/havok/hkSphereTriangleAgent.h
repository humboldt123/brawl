#pragma once

#include <havok/hkIterativeLinearCastAgent.h>
#include <havok/hkCdBody.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>

struct hkCollisionDispatcher;
struct hkCollisionInput;

// Collision agent for sphere x triangle (sphere first; the triangle-first pairs use the symmetric variant). Object size
// 0x20: the 0x08 word is the contact manager, 0x0C a 16-bit slot released by cleanup when it is not 0xFFFF, and 0x10 the
// triangle's closest-point cache (hkCollideTriangleUtil::setupClosestPointTriangleCache).
struct hkSphereTriangleAgent : hkIterativeLinearCastAgent {
    u16 unkC;     // 0x0C, set to 0xFFFF by the constructor
    u16 unkE;     // 0x0E padding
    u8 unk10[16]; // 0x10 HYPOTHESIS: sub-object, see the constructor

    // triangleBody: the body holding the triangle; the triangle closest-point cache at 0x10 is built from its vertices.
    hkSphereTriangleAgent(const hkCdBody& triangleBody, hkContactMgr* contactMgr);
    virtual ~hkSphereTriangleAgent() {} // inline: the symmetric destructor calls it without a bl

    // Registers the triangle/sphere agent functions with the dispatcher (two pairs, see the .cpp).
    static void registerAgent(hkCollisionDispatcher* dispatcher);
    // Triangle first: the triangle is bodyA; builds the symmetric variant.
    static hkSphereTriangleAgent* createTriangleSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                            hkCollisionInput& input, hkContactMgr* contactMgr);
    // Sphere first: the triangle is bodyB; builds the plain agent.
    static hkSphereTriangleAgent* createSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                            hkCollisionInput& input, hkContactMgr* contactMgr);

    virtual void cleanup();
    virtual void processCollision(const hkCdBody& unk0, const hkCdBody& unk1, hkProcessCollisionInput& unk2, void* unk3);
    virtual void getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));
    // The first out-of-line virtual getPenetrations is the key function (vtable in this unit).
    virtual void getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));
    // Destructor of the symmetric triangle agent; defined in hkSphereTriangleAgent.cpp.
    static void staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));
    static void staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
};

// Flipped (symmetric) variant; the class name follows the symbol names (see hkSphereBoxAgent.h).
struct hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_ : hkSphereTriangleAgent {
    hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_(const hkCdBody& triangleBody, hkContactMgr* contactMgr)
        : hkSphereTriangleAgent(triangleBody, contactMgr) {}

    virtual void getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    virtual void getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    virtual void updateShapeCollectionFilter() {}
    static void staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d);
    virtual ~hkSymmetricAgentLinearCast_21hkSphereTriangleAgent_();

    static void staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    static void staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
    virtual void processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d);
};
