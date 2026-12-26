// Local BrawlHeaders shadow: soTargetSearchUnit interval operations recovered from so_target_search_unit.o (sora_melee)
#pragma once

#include <StaticAssert.h>
#include <gf/gf_gameframe_counter.h>
#include <mt/mt_vector.h>
#include <so/so_module_accesser.h>
#include <types.h>

// TODO ID this class
struct UnkTargetSearchUnit {
    s32 m_areas[4]; // 0x0: the search areas to test, -1 for none
    s32 m_interval; // HYPOTHESIS: initInterval copies it into the unit's search interval
    float unk14;
    s32 m_rayCheckKind; // 0x18: 0 no ground check, 1 and 2 with one (2 clears the ray check's last argument)
    float m_angle;      // 0x1C: the steepest ground the sight goes over, in degrees; -100 to -103 are camera conditions
};

// Note: inferred base class
class AbstractTargetSearchUnit {
public:
    virtual bool checkTargetExist(soModuleAccesser* acc, u32 p2) = 0;
    virtual bool checkTargetInArea(soModuleAccesser* acc, u32 p2, u32 p3) = 0;
    virtual Vec3f getTargetPos(soModuleAccesser* acc, u32 p2) = 0;
    virtual Vec3f getSelfPos(soModuleAccesser* acc) = 0;
    virtual void initInterval(soModuleAccesser* acc) = 0;
};
static_assert(sizeof(AbstractTargetSearchUnit) == 0x4, "Class is the wrong size!");

class soTargetSearchUnit : private AbstractTargetSearchUnit {
protected:
    UnkTargetSearchUnit* unk4;
    gfGameFrameCounter m_frameCounter;
    s32 unk14;
public:
    soTargetSearchUnit();
    ~soTargetSearchUnit();
    virtual bool checkTargetExist(soModuleAccesser* acc, u32 p2) = 0;
    virtual bool checkTargetInArea(soModuleAccesser* acc, u32 p2, u32 p3) = 0;
    virtual Vec3f getTargetPos(soModuleAccesser* acc, u32 p2) = 0;
    virtual Vec3f getSelfPos(soModuleAccesser* acc) = 0;
    virtual void initInterval(soModuleAccesser* acc);

    // HYPOTHESIS: parameter types from the callee's register use.
    void createTargetSearchUnit(soModuleAccesser* acc, UnkTargetSearchUnit* data);
    void resetIntervalCount();
    void update();
    bool isFoundTarget(soModuleAccesser* acc, u32 target);
    bool isLostTarget(soModuleAccesser* acc, u32 target);
    bool isSearchTargetSub(soModuleAccesser* acc, u32 target);
};
static_assert(sizeof(soTargetSearchUnit) == 0x18, "Class is the wrong size!");
