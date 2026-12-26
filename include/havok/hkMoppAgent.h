#pragma once

#include <havok/hkBvTreeAgent.h>

struct hkContactMgr;

// Collision agent for a MOPP shape (object layout of hkBvTreeAgent). The queries are inherited from hkBvTreeAgent; only
// the static linear cast is its own.
struct hkMoppAgent : hkBvTreeAgent {
    hkMoppAgent(hkContactMgr* contactMgr) __attribute__((never_inline));
    virtual ~hkMoppAgent() {}
    static void registerAgent(hkCollisionDispatcher* dispatcher);
    static void staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d);
    // Factory for MOPP x MOPP pairs: the tree with the smaller code is the shape side.
    static hkCollisionAgent* createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                             hkContactMgr* contactMgr);
};
