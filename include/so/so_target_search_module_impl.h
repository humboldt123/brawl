#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#define SO_TARGET_SEARCH_MODULE_IMPL // the parameter lists and the inline base destructor
#include <so/null/so_target_search_module_null.h>
#include <so/so_array.h>
#include <so/status/so_status_event_presenter.h>
#include <so/templates/so_array_value_soTargetSearchRayCheckCache.h>
#include <types.h>

class soModuleAccesser;
class emTargetSearchUnit;

// The target search module of the enemies (soModuleAccesser slot targetSearchModule): its target search units, their
// parameters and the ray-check cache. The layout is the one the constructor and the members use.
// HYPOTHESIS: member names and the parameter lists of the ray-check cache members (from the callees' register use).
class soTargetSearchModuleImpl : public soTargetSearchModule, public soStatusEventObserver, public soAnimCmdEventObserver {
public:
    soTargetSearchModuleImpl(soModuleAccesser* moduleAccesser, emTargetSearchUnit* units, void* params, int unitNum,
                             soArray<soTargetSearchRayCheckCache>* rayCheckCacheArray);
    virtual ~soTargetSearchModuleImpl();
    virtual void createTargetSearchUnitAll();
    virtual void initInterval(int index);
    virtual void resetIntervalCount(int index);
    virtual void activate();
    virtual bool isFoundTarget(int index, u32 target);
    virtual bool isLostTarget(int index, u32 target);
    virtual void update();
    virtual void rayCheckCacheInit();
    virtual bool rayCheckCacheCheck(const Vec3f* start, const Vec3f* end, Vec3f* hitPos, Vec3f* hitNormal, u8 kind,
                                    bool isHit);
    virtual void rayCheckCacheSet(const Vec3f* start, const Vec3f* end, const Vec3f* hitPos, const Vec3f* hitNormal,
                                  u8 kind, bool isHit);

    u8 m_resetIntervalRequest;                               // 0x1E
    soModuleAccesser* m_moduleAccesser;                      // 0x20
    emTargetSearchUnit* m_units;                             // 0x24
    void* m_params;                                          // 0x28
    int m_unitNum;                                           // 0x2C
    soArray<soTargetSearchRayCheckCache>* m_rayCheckCacheArray; // 0x30
};
static_assert(sizeof(soTargetSearchModuleImpl) == 0x34, "Class is wrong size!");
