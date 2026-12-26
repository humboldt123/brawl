#pragma once

#include <havok/hkIterativeLinearCastAgent.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkBvAgent.h>

struct hkCollisionDispatcher;

// Collision agent for box x sphere (box first in the pair). Object size 0x10, same layout as
// hkSphereSphereAgent: 0x08 contact manager, 0x0C 16-bit slot released by cleanup when it is not 0xFFFF.
struct hkSphereBoxAgent : hkIterativeLinearCastAgent {
    u16 unkC; // 0x0C, set to 0xFFFF by the constructor

    hkSphereBoxAgent(hkContactMgr* contactMgr) : hkIterativeLinearCastAgent((int)contactMgr) {
        unkC = 0xFFFF;
    }
    virtual ~hkSphereBoxAgent() {} // inline: the symmetric destructors call it without a bl

    // Registers the sphere/box agent functions with the dispatcher (two pairs, see the .cpp).
    static void registerAgent(hkCollisionDispatcher* dispatcher);
    // HYPOTHESIS: the first three parameters are the two bodies and the collision input; only the
    // contact manager (last parameter) is stored.
    static hkSphereBoxAgent* createBoxSphereAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr);
    // Creates the symmetric (flipped) variant, see hkSymmetricAgentLinearCast below.
    static hkSphereBoxAgent* createSphereBoxAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr);

    virtual void cleanup();
    virtual void processCollision(const hkCdBody& unk0, const hkCdBody& unk1, hkProcessCollisionInput& unk2, void* unk3);
    virtual void getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));
    virtual void getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));

    static void staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) __attribute__((never_inline));
    static void staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3);
};
