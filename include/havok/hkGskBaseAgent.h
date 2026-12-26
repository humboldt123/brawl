#pragma once

#include <havok/hkIterativeLinearCastAgent.h>
#include <havok/hkCdBody.h>
#include <havok/hkGskCache.h>
#include <havok/hkVector4.h>

struct hkContactMgr;
struct hkGsk;

// Base of the GSK collision agents (GJK/separating-axis pair agents). Object size 0x30; hkGskfAgent is 0x80. The constructor takes the two collision bodies
// and the contact manager, which is stored in the 0x08 word inherited from hkCollisionAgent.
struct hkGskBaseAgent : hkIterativeLinearCastAgent {
    hkGskCache m_cache;   // 0x0C the simplex of the pair, initialised by the constructor
    float unk18;          // 0x18 HYPOTHESIS: cached time; the invalidated value is the constant stored by invalidateTim
    float unk1C;          // 0x1C set by the constructor to the smaller of the two root body values at 0x20
    // 0x20 the separating normal of the pair, w the distance along it; reset by invalidateTim. HYPOTHESIS: it gives the
    // class its 16-byte alignment (see the struct attribute).
    hkVector4 m_separatingNormal;

    hkGskBaseAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr);
    // The separating plane of the solver's simplex at the transforms of the two bodies (map name).
    static void calcSeparatingNormal(const hkCdBody& bodyA, const hkCdBody& bodyB, hkGsk& gsk, hkReal tolerance,
                                     hkVector4& separatingNormalOut);
    // hkGskBaseAgent.o, not written yet; the collector is an hkCdBodyPairCollector (hkCdPointCollector below).
    static void staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                      void* collector);
    static void staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                       void* collector); // hkGskBaseAgent.o, not written yet
    // Inline: the derived agents' destructors (hkGskfAgent, hkPredGskfAgent, hkConvexListAgent) call no base
    // destructor; the out-of-line copy in hkGskBaseAgent.o comes from the vtable there.
    virtual ~hkGskBaseAgent() {}

    virtual void cleanup();
    virtual void processCollision(const hkCdBody& unk0, const hkCdBody& unk1, hkProcessCollisionInput& unk2, void* unk3);
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector);
    // The closest points of the pair from the agent's cached simplex (unkC).
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector);
    virtual void invalidateTim(void* arg);
    virtual void warpTime(float oldTime, float newTime, void* arg);
} __attribute__((aligned(16)));
