#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>

// HYPOTHESIS: the view range of the subjects as the AI camera passes it on.
struct cmViewRange {
    struct Range {
        float m_left;
        float m_bottom;
        float m_right;
        float m_top;
    };

    Range m_range;
    s32 m_count;
    float m_distance;
};
static_assert(sizeof(cmViewRange) == 0x18, "Class is wrong size!");

class cmCameraParam {
public:
    // HYPOTHESIS: each value is followed by the value it moves towards; resetInternalCameraParam copies one into the other.
    Vec3f m_pos;
    Vec3f m_targetPos;
    Vec3f m_eye;
    Vec3f m_targetEye;
    float m_fovy;
    float m_targetFovy;
    u8 unk38;

    void clear();
    // HYPOTHESIS: the parameter names are inferred from the blend towards the new field of view.
    void updateFovyNormal(float fovy, float rate);
    // HYPOTHESIS: the parameters of these three are read from the code (the map names only the functions).
    void getViewRangeNormal(cmViewRange* out, const Rect2D* limit);
    void getDistNormal(cmViewRange* range, float aspect);
    static void calcViewRangeTargets(cmViewRange* out, u32 count, const Vec3f* positions, const Rect2D* ranges, const Rect2D* limit,
                                     float fovy, float aspect);
};
static_assert(sizeof(cmCameraParam) == 0x3C, "Class is wrong size!");
