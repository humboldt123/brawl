#pragma once

#include <havok/hkCdPoint.h>

// HYPOTHESIS: base of the collector below, name ours; the same class as hkCdPointCollector except that the best
// distance is a plain hkReal. BYTES: the iterative linear casts (hkCollisionAgent.cpp) keep the address of their
// first collector in a register, which needs a base class constructor; hkCdPointCollector's own hkSimdReal member
// would turn copy propagation off in hkBvAgent's and hkConvexListAgent's linear casts, which the target does not.
struct hkSimpleClosestContactCollectorBase {
    HK_DECLARE_SIZED_DELETE(0x1d)
    hkSimpleClosestContactCollectorBase() : m_dist(HK_REAL_MAX) {}
    virtual ~hkSimpleClosestContactCollectorBase() {}
    virtual void addCdPoint(const hkCdPoint* point) = 0;

    hkReal m_dist; // 0x04
};

// Collector that keeps the closest contact reported so far, without the chain bookkeeping of
// hkClosestCdPointCollector. 0x08 flags that a point has been stored.
struct hkSimpleClosestContactCollector : hkSimpleClosestContactCollectorBase {
    HK_DECLARE_SIZED_DELETE(0x1d)
    hkSimpleClosestContactCollector() { reset(); }
    virtual ~hkSimpleClosestContactCollector() {}
    // The iterative linear cast reuses one collector per query.
    void reset() {
        m_hit = false;
        m_point.m_normal.w = HK_REAL_MAX;
        m_dist = HK_REAL_MAX;
    }
    virtual void addCdPoint(const hkCdPoint* point); // HYPOTHESIS: name from the map

    hkBool m_hit;           // 0x08
    int unk0C;              // 0x0C
    hkContactPoint m_point; // 0x10..0x2F (distance in m_normal.w)
};
