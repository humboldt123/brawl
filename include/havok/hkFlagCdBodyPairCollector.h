#pragma once

#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkMemory.h>

// Collector that only records that a body pair was reported (in m_earlyOut: one pair is enough).
struct hkFlagCdBodyPairCollector : hkCdBodyPairCollector {
    HK_DECLARE_SIZED_DELETE(0x1d)
    hkFlagCdBodyPairCollector() {
        m_earlyOut = false;
    }
    virtual ~hkFlagCdBodyPairCollector() {}
    virtual void addCdBodyPair(const hkCdBody& bodyA, const hkCdBody& bodyB); // 0x0C

    hkBool hasHit() const {
        return m_earlyOut;
    }
};
