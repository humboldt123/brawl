#pragma once

#include <havok/hkCollisionAgent.h>

// Base of the convex pair agents (box-box, capsule, sphere, triangle, GSK, multi-ray convex, multi-sphere triangle):
// their vtables share one linear cast slot, hkIterativeLinearCastAgent::linearCast (0x802B7A14, in hkCollisionAgent.o;
// staticLinearCast at 0x802B7FD0), and their constructors' exception actions destroy this base through its own weak
// destructor copy (0x802A0E20), not hkCollisionAgent's (0x802A0DC4, the one in hkCollisionAgent's vtable).
// No vtable of this class is in the image: its vptr store is always dead.
// BYTES: the extra level keeps hkCollisionAgent's vptr store in the constructors that run in the no-dead-store mode
// (hkGskBaseAgent).
struct hkIterativeLinearCastAgent : hkCollisionAgent {
    // The convex pair agents free themselves through this copy (0x802A0DA4), the others through hkCollisionAgent's.
    HK_DECLARE_REF_ALLOCATOR(0x1d)
    static void* operator new(unsigned long, void* where) { return where; } // placement new for the factories

    hkIterativeLinearCastAgent() {}
    explicit hkIterativeLinearCastAgent(int unk8Value) : hkCollisionAgent(unk8Value) {}
    virtual ~hkIterativeLinearCastAgent() {}

    // Linear cast by conservative advancement: closest points at the start, then the body is moved along the path by
    // the distance over the approach speed and queried again until it is close enough (both in hkCollisionAgent.o).
    virtual void linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d);
    static void staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target,
                                 void* d);
};
