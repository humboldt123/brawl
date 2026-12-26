#pragma once

#include <StaticAssert.h>
#include <gf/gf_camera_controller.h>
#include <mt/mt_vector.h>
#include <types.h>

class cmSubject;

class cmTechController : public gfCameraController {
public:
    cmSubject* m_target;
    u16 m_frame;      // 0xC
    u16 m_frameCount; // 0xE the frames the zoom takes
    u8 unk10;
    bool m_isFinished : 1;
    bool m_isTargetVisible : 1; // the target is in the stage camera range or in the view
    float m_viewDistance; // 0x14 the distance at which the range of the target fills the view
    Vec3f m_startEye;     // 0x18
    Vec3f m_endEye;       // 0x24
    Vec3f m_startAt;      // 0x30
    Vec3f m_endAt;        // 0x3C
    Vec3f m_eyeDirection; // 0x48 from the target to the eye, scaled by the zoom
    float m_time;         // 0x54

    cmTechController();
    ~cmTechController();
    void resetTarget();
    void start(cmSubject* subject, u16 frame, const Vec2f& rotation, float zoom);
    // HYPOTHESIS: reference qualifiers and float parameter names follow the native register use.
    void start(cmSubject* subject, u16 frame, const Vec2f& rotation, const Vec2f& startRotation, float zoom, float distance);
    virtual void update(float);
};
static_assert(sizeof(cmTechController) == 0x58, "Class is wrong size!");
