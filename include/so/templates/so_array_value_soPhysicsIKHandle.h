#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local copy layout used only by abstract array instantiations; SDK unchanged.
// HYPOTHESIS: field grouping follows copies; field meanings remain unknown.
class soPhysicsIKHandle {
public:
#ifdef SO_NULL_UNIT
    // BYTES: the null array guards its default element, so the class has a constructor; it writes nothing.
    soPhysicsIKHandle() { }
#endif
    u32 unk0;
    struct { u32 unk0, unk4; } unk4;
    u32 unkc;
    union {
        struct {
            struct { u32 unk0, unk4; } unk10;
            u32 unk18;
        };
        struct {
            // HYPOTHESIS: three floats that soPhysicsModuleImpl::constructController clears (setIKNormal writes them).
            float m_normalX; // 0x10
            float m_normalY; // 0x14
            float m_normalZ; // 0x18
        };
    };
    struct { u32 unk0, unk4; } unk1c;
    u32 unk24;
    struct { u32 unk0, unk4; } unk28;
    u32 unk30;
    float unk34;
};
static_assert(sizeof(soPhysicsIKHandle) == 56, "Class is wrong size!");
