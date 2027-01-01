#pragma once

#include <havok/hkBase.h>

// Stiff spring chain schema. The chain count sits at 0x04.
struct hkJacobianStiffSpringChainSchema {
    u32 m_tag;       // 0x00
    int m_numChains; // 0x04 HYPOTHESIS: name
    hkReal m_tau;     // 0x08 HYPOTHESIS
    hkReal m_damping; // 0x0C HYPOTHESIS

    u8* getEnd(u8* base) const;
};
