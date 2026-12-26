#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local copy layout used only by abstract array instantiations; SDK unchanged.
// HYPOTHESIS: field grouping follows copies; field meanings remain unknown.
#ifdef SO_TARGET_SEARCH_RAY_CHECK_CACHE_REAL // MATCH-ONLY: the Null array unit needs the member-wise inline constructor
#include <mt/mt_vector.h>
class soTargetSearchRayCheckCache {
public:
    Vec3f unk0;
    Vec3f unkc;
    Vec3f unk18;
    Vec3f unk24;
    u8 unk30;
    bool unk31;
    void clear() {
        unk0 = Vec3f(0.0f, 0.0f, 0.0f);
        unkc = Vec3f(0.0f, 0.0f, 0.0f);
        unk18 = Vec3f(0.0f, 0.0f, 0.0f);
        unk24 = Vec3f(0.0f, 0.0f, 0.0f);
        unk30 = 0;
        unk31 = false;
    }
    soTargetSearchRayCheckCache() { clear(); }
    ~soTargetSearchRayCheckCache() { }
};
#else
class soTargetSearchRayCheckCache {
public:
    struct { u32 unk0, unk4; } unk0;
    u32 unk8;
    struct { u32 unk0, unk4; } unkc;
    u32 unk14;
    struct { u32 unk0, unk4; } unk18;
    u32 unk20;
    struct { u32 unk0, unk4; } unk24;
    u32 unk2c;
    u8 unk30;
    u8 unk31;
};
#endif
static_assert(sizeof(soTargetSearchRayCheckCache) == 52, "Class is wrong size!");
