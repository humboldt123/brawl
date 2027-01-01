#pragma once

#include <havok/hkBase.h>

struct hk3dAngularMotorSolverInfo;

// Chain solver info: the first word is set by the constructor, the rest through hkPadSpu setters.
// HYPOTHESIS: the field names after 0x00 (from how solvePoweredChain fills them).
struct hkChainSolverInfo {
    u32 m_word00; // 0x00 HYPOTHESIS: name
    int m_numChains;           // 0x04
    hkReal m_tau;              // 0x08
    hkReal m_damping;          // 0x0C
    void* m_jacobians;         // 0x10
    void* m_angularJacobians;  // 0x14
    void* m_accumulatorOffsets; // 0x18
    void* m_accumulators;      // 0x1C
    void* m_matrices;          // 0x20
    hk3dAngularMotorSolverInfo* m_childStatus; // 0x24
    void* m_tempBuffer;        // 0x28
    void* m_velocityBuffer;    // 0x2C

    hkChainSolverInfo(u32 v);
};
