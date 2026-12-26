#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local copy layout used only by abstract array instantiations; SDK unchanged.
// HYPOTHESIS: field grouping follows copies; field meanings remain unknown.
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
namespace nw4r { namespace g3d { class G3dObj; } }
#endif

class soDisposeInstanceTerm {
public:
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    nw4r::g3d::G3dObj* unk0; // the model the manager destroys once drawing is done
#else
    u32 unk0;
#endif
    u32 unk4;
    u8 unk8;
    u8 unk9;
};
static_assert(sizeof(soDisposeInstanceTerm) == 12, "Class is wrong size!");
