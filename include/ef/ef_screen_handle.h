// Local BrawlHeaders shadow: adds soEffectScreen and efScreen friendship.
#pragma once

#include <StaticAssert.h>
#include <types.h>

class efScreenHandle {
#ifdef SC_MELEE_FULL
public: // the melee scene keeps a handle and marks it as empty by hand
#endif
    s8 unk0;
    friend class soEffectScreen;
    friend class efScreen;
public:
#if defined(WN_MARIO_FIREBALL_UNIT) || defined(WN_FOX_LAND_MASTER_EFSCREEN) || defined(SO_NULL_UNIT) || defined(SC_MELEE_FULL)
    efScreenHandle() : unk0(-1) { }
#endif
    bool isValid() const;
};
static_assert(sizeof(efScreenHandle) == 1, "Class is the wrong size!");
