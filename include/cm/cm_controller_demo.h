#pragma once

#include <StaticAssert.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera_controller.h>
#include <mt/mt_vector.h>
#include <types.h>

class cmDemoController : public gfCameraController {
public:
    s32 m_targetType; // HYPOTHESIS: the value setTargetType stores
    float m_frame; // frames since setTargetType
    u8 m_isFrontView; // HYPOTHESIS: nonzero looks at the fighter straight from the front, zero from a random side
    Vec2f m_rotation;
    float m_distance;
    Rect2D m_screenRange;
    Rect2D m_framedRange;
    Vec2f m_framedPosition;
    float m_fov;
    s32 m_resultPlayerNo;
    s32 m_resultTargetPlayerNo; // used when the first player has no fighter
    float m_resultFrames;
    float m_resultZoom;

    cmDemoController();
    ~cmDemoController();
    void setTargetType(int type);
    // HYPOTHESIS: the parameter is the player number (negative numbers find nothing).
    static cmSubject* getFighterSubject(int playerNo);
    bool isForceCamControl3D();
    // HYPOTHESIS: parameters (fov, width scale, distance, strength); the quake offset in the camera plane.
    Vec3f calcQuakeOffset(float fov, float widthScale, float distance, float strength);
    virtual void update(float);
    // Computes the eye and the target that keep the range (moved by the offset) on the screen; the parameter names are hypotheses.
    void calcCameraPos(Vec3f* eye, Vec3f* at, const Rect2D* screen, const Vec2f* offset, const Rect2D* range,
                       const Vec2f* rotation, float fov, float aspect);
    void setSingleResultParam(int playerNo, int targetPlayerNo, float frames, float rotX, float rotY, float zoom);
    void updateResult(float frame, float frames, float deltaFrame);
};
static_assert(sizeof(cmDemoController) == 0x5C, "Class is wrong size!");
