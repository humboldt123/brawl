#pragma once

#include <havok/hkGskBaseAgent.h>
#include <havok/hkGskManifold.h>

struct hkContactMgr;
struct hkCollisionInput;

// GSK agent with a point list (object size 0x80). The point list is the GSK manifold at 0x30.
// The virtual signatures with a key parameter differ from hkCollisionAgent's no-argument declarations
// (HYPOTHESIS: hkCollisionAgent::removePoint, commitPotential and createZombie take the key as u16).
struct hkGskfAgent : hkGskBaseAgent {
    hkGskManifold m_manifold; // 0x30 left empty by the constructor
    // 0x34 the storage of the manifold's points. The object is 0x80 bytes through the base's 16-byte alignment; derived
    // agents (hkConvexListAgent) put their members in the tail padding at 0x74.
    hkGskManifoldEntry m_pointStorage[8];

    // Not inlined into createGskfAgent (called there).
    hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr) __attribute__((never_inline));

    // Allocates a hkGskfAgent (0x80 bytes) when contactMgr is set, otherwise a hkGskBaseAgent (0x30 bytes).
    // HYPOTHESIS: the third parameter is unused.
    static hkGskBaseAgent* createGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                           hkContactMgr* contactMgr);

    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                  void* output);
    // processCollision without the time of impact shortcut (map name). BYTES: not inlined into processCollision.
    void processCollisionNoTim(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                               void* output) __attribute__((never_inline));
    virtual void cleanup();
    virtual void removePoint(u16 key);
    virtual void commitPotential(u16 key);
    virtual void createZombie(u16 key);
};
