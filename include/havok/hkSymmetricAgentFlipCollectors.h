#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector4.h>
#include <havok/hkCdPoint.h>
#include <havok/hkMemory.h>

// Collector wrappers used by the symmetric (shape-swapping) agent wrappers. A wrapper builds one of these on
// its stack and passes its address as the collector argument, so the results reach the original collector
// with the sides flipped. Layout: 0x00 vtable, 0x04 early-out flag / distance, 0x08 wrapped collector.
// Which wrapper uses which class: from the vtables the wrappers store (their 0x0C slot is the map's
// hkSymmetricAgentFlip*Collector::addCd* function).

// HYPOTHESIS: base of the body pair collectors; the constructor clears the early-out flag.
struct hkSymmetricAgentFlipBodyCollectorBase {
    HK_DECLARE_SIZED_DELETE(0x1d)
    hkSymmetricAgentFlipBodyCollectorBase() { unk4 = 0; }
    virtual ~hkSymmetricAgentFlipBodyCollectorBase() {}
    virtual void addCdBodyPair(void* bodyA, void* bodyB) = 0; // 0x0C HYPOTHESIS (the dtor is slot 0x08)
    u8 unk4; // 0x04 HYPOTHESIS: early-out flag
};

// Penetration queries (body pairs). Vtable lbl_80487178.
struct hkSymmetricAgentFlipBodyCollector : hkSymmetricAgentFlipBodyCollectorBase {
    void* unk8; // 0x08 wrapped collector
    hkSymmetricAgentFlipBodyCollector(void* collector) : unk8(collector) {}
    virtual void addCdBodyPair(void* bodyA, void* bodyB);
};

// HYPOTHESIS: base of the point collectors; the constructor sets the early-out distance to HK_REAL_MAX (the value
// the wrappers store; the bytes do not show it, the literal does).
struct hkSymmetricAgentFlipPointCollectorBase {
    HK_DECLARE_SIZED_DELETE(0x1d)
    hkSymmetricAgentFlipPointCollectorBase() : unk4(HK_REAL_MAX) {}
    virtual ~hkSymmetricAgentFlipPointCollectorBase() {}
    virtual void addCdPoint(const hkCdPoint* point) = 0; // 0x0C HYPOTHESIS (the dtor is slot 0x08)
    float unk4; // 0x04 HYPOTHESIS: early-out distance
};

// Closest-point queries. Vtable lbl_80487198.
struct hkSymmetricAgentFlipCollector : hkSymmetricAgentFlipPointCollectorBase {
    hkCdPointCollector* unk8; // 0x08 wrapped collector
    hkSymmetricAgentFlipCollector(void* collector) : unk8((hkCdPointCollector*)collector) {}
    // HYPOTHESIS: the deleting destructor (0x802A38DC) frees 8 bytes although the object is 0xC: the original's
    // allocator names the base's size (a non-virtual class allocator macro given the wrong class).
    static void operator delete(void* p) {
        hkMemory::getInstance().deallocateChunk(p, sizeof(hkSymmetricAgentFlipPointCollectorBase), 0x1d);
    }
    // Hands the point on as seen from the other body: moved along the normal by the distance, normal reversed,
    // bodies swapped; then takes over the wrapped collector's early-out distance.
    virtual void addCdPoint(const hkCdPoint* point);
};

// Linear casts (0x30 bytes). Layout from the symmetric linearCast wrappers: the early-out distance starts at
// HK_REAL_MAX, then the cast path of the unswapped query and the wrapped collector.
struct hkSymmetricAgentFlipCastCollector : hkCdPointCollector {
    hkSymmetricAgentFlipCastCollector(const hkVector4& path, void* collector)
        : m_path(path), m_collector((hkCdPointCollector*)collector) {}
    // As the closest-point flip, the point moved along the cast path by the distance.
    virtual void addCdPoint(const hkCdPoint* point);

    hkVector4 m_path;                // 0x10
    hkCdPointCollector* m_collector; // 0x20
};
