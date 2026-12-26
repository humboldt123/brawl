#pragma once

#include <havok/hkBase.h>

// 3d angular motor solver info: a byte of packed 2-bit states and the three motors (0x4C bytes).
struct hk3dAngularMotorSolverInfo {
    u8 m_states; // 0x00 HYPOTHESIS: name
    u8 unk01[3]; // 0x01
    // One 0x18-byte block per motor axis; its fourth float moves the axis' angular rhs on the first micro step.
    float unk04[3][6]; // 0x04

    int getState(int index) const;
};
