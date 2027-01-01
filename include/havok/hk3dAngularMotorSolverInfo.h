#pragma once

#include <havok/hkBase.h>

// 3d angular motor solver info: a byte of packed 2-bit states and the three motors (0x4C bytes).
struct hk3dAngularMotorSolverInfo {
    u8 m_states; // 0x00 HYPOTHESIS: name
    u8 unk01[3]; // 0x01
    // Each axis occupies 0x18 bytes. HYPOTHESIS: field names from the limit checks,
    // angular RHS update on the first micro step and angular velocity calculation.
    struct Motor {
        float m_unk00;
        float m_minImpulse;
        float m_maxImpulse;
        float m_rhs;
        float m_tau;
        float m_damping;
    };
    Motor m_entries[3]; // 0x04

    int getState(int index) const;
};
