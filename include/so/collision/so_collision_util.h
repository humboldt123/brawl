#pragma once

#include <types.h>

class soModelModule;
class newCollision;
class Vec3f;
class soModuleAccesser;
struct soCollisionShieldPartUnit;

class soCollisionUtil {
public:
    // HYPOTHESIS: all parameter names. Places the shape at a model node (moved by the offsets) and updates it; the first
    // update of a sphere has no previous position. The map calls both updateCollision and initCollisionPos.
    static void updateCollision(soModelModule* model, newCollision* collision, int shape, u32 isFirst, u32 nodeId,
                                const Vec3f* offset0, const Vec3f* offset1, u32 isTranslateOnly, bool isScaled,
                                float radius, float scale);
    static void initCollisionPos(soModelModule* model, newCollision* collision, u32 isFirst, int shape, u32 nodeId,
                                 const Vec3f* offset, float radius, float scale);
    // HYPOTHESIS: shape and node parameters follow the dispatch and model calls.
    static void renewCollision(soModelModule* model, newCollision* collision, int shape,
                               u32 nodeId, const Vec3f* offset0, const Vec3f* offset1);
};
