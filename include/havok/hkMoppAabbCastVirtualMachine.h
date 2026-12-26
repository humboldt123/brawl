#pragma once

#include <havok/hkVector4.h>

struct hkCdBody;
struct hkMoppCode;
struct hkLinearCastCollisionInput;

namespace hkMoppAabbCast {
// The cast of fn_80322590 (map name aabbCast). HYPOTHESIS: the names (hkMoppAgent::staticLinearCast fills it).
struct AabbCastInput {
    hkVector4 m_from;             // 0x00
    hkVector4 m_to;               // 0x10
    hkVector4 m_halfExtents;      // 0x20
    const hkLinearCastCollisionInput* m_collisionInput; // 0x30 (not read by the cast itself)
    const hkCdBody* m_castBody;   // 0x34
    const hkCdBody* m_moppBody;   // 0x38
};
// The machine state (0x30 bytes, a stack object of the caller).
struct AabbCastVirtualMachine {
    u8 unk0[0x10];
    const hkMoppCode* m_code;       // 0x10
    hkReal m_ItoFScale;             // 0x14
    int m_castObjectType;           // 0x18
    hkReal m_earlyOutHitFraction;   // 0x1C
    hkReal m_hitFraction;           // 0x20
    void* m_castCollector;          // 0x24
    void* m_startCollector;         // 0x28
    const AabbCastInput* m_input;   // 0x2C

    // Empty but user-declared: hkMoppAgent::staticLinearCast registers its local for destruction (weak copy there).
    ~AabbCastVirtualMachine() {}
};

// fn_80322590 (map name aabbCast). Defined in hkMoppAabbCastVirtualMachine.cpp.
extern "C" void fn_80322590(AabbCastVirtualMachine* vm, const AabbCastInput& input, void* castCollector,
                            void* startCollector);
} // namespace hkMoppAabbCast
