// Local shadow for native methods absent from BrawlHeaders.
#pragma once

#include <cm/cm_controller_ai_param.h>
#include <gf/gf_camera_controller.h>
#include <mt/mt_vector.h>

struct cmStageParam;

class cmAIController : public gfCameraController {
public:
    // HYPOTHESIS: layouts of the two blocks the constructor copies from the unit's default tables.
    struct DefaultParam {
        float unk[25];
    };
    struct DefaultParam2 {
        float unk[6];
    };
    // HYPOTHESIS: a 2D box as minimum and maximum corners (getViewRangeRect builds one; the angle getters read one).
    struct Range {
        Vec2f m_min;
        Vec2f m_max;
    };

    // HYPOTHESIS: the view range of the subjects as the shift getters receive it (void* in their signatures): the
    // range, then a flag telling whether the range holds anything.
    struct RangeInfo {
        Range m_range;
        s32 m_valid;
    };

    // HYPOTHESIS: the state of the eye shift as getEyeShiftNormal keeps it (void* in its signature): 0 follows the
    // target, 1 and 2 ease the depth in over a counted number of frames.
    struct EyeShiftState {
        s32 m_mode;
        u16 m_count;
    };

    // HYPOTHESIS: a signed camera mode in the top byte (resetInternalCameraParam tests it for 1); stages set it.
    s32 unk8 : 8;
    u32 unk8_rest : 24;
    cmCameraParam m_param;
    cmCameraParam m_internalParam;
    u32 unk84;
    u16 unk88;
    u32 unk8C;
    u16 unk90;
    char unk92[2];
    u8 unk94_80 : 1;
    u8 unk94_40 : 1;
    u8 unk94_20 : 1;
    u8 unk94_10 : 1;
    u8 unk94_08 : 1;
    u8 unk94_04 : 1;
    u8 unk94_02 : 1;
    u8 unk94_01 : 1;
    u8 unk95_80 : 1;
    u8 unk95_rest : 7;
    // HYPOTHESIS: the aspect ratio copied from gfCameraManager by the constructor.
    float m_aspect;
    Vec3f m_userRot;
    Vec2f m_userPos;
    Vec2f m_devilOffset;
    float m_userDistMin;
    DefaultParam unkBC;
    DefaultParam2 unk120;
    cmStageParam* unk138;
    void* unk13C;
    void* unk140;
    cmViewRange m_viewRange; // 0x144 HYPOTHESIS: the view range that update used last
    Rect2D unk15C;
    Rect2D unk16C;
    float unk17C;
    float unk180;
    float unk184;
    Rect2D unk188;

    static cmAIController* create();
    cmAIController();
    virtual void update(float p1);
    virtual void draw();
    virtual ~cmAIController();
    virtual void updateCameraPosTarget();

    void reset();
    void setQuakeAtOffset(float distance, float fov, int atFlag);
    void resetInternalCameraParam();
    // HYPOTHESIS: tuning values are floats; range and shift-state layouts remain unresolved.
    void setCameraParam(const float* param);
    void normalUpdate(void* range, cmCameraParam* param, void* state, float aspect, float rate);
    void getAtShiftNormal(cmCameraParam* param, const void* range, float rate);
    void getEyeShiftNormal(cmCameraParam* param, void* state, float rate);
    void correctRangeEyeAt(Vec3f* eye, Vec3f* at, Rect2D* range, float fovy, float aspect, float xScale, float yScale);
    float getXZAngle(const Range* range);
    inline float getMinDistance() const;
    void getEyeAtTargetNormal(float aspect, float xScale, float yScale, cmCameraParam* param, const Range* range, const Rect2D* bounds);
    float getYAngle(const Range* range, int disabled);
    void setUserDistMin(float distance);
    // HYPOTHESIS: parameter types; the map names only the function. Writes the world rectangle the camera sees on
    // the z = 0 plane; false when no corner ray reaches it.
    static bool getViewRangeRect(Rect2D* rect, gfCamera* camera);
    void updateInternal(float deltaFrame);
    // HYPOTHESIS: parameter types; the map names only the function. Finds the camera that shows the given targets when a
    // stage starts.
    void calcStageStartCamPosTarget(Vec3f* eye, Vec3f* pos, float* fov, u32 count, const Vec3f* positions, const Rect2D* ranges);
    inline float getStageFovy();
    inline void getFixedCamera(Vec3f* eye, Vec3f* pos, float* fov, float scale);
    inline void getCenterCamera(Vec3f* eye, Vec3f* pos, float* fov, float distance, float angle, float scale);
    inline Vec3f getUserRot();
    inline void blendUserOffset(Vec3f* shift, Vec3f* rot, float deltaFrame);
    inline void getStageBounds(Rect2D* bounds);
    inline void updateTarget(cmViewRange* range, cmCameraParam* param, float aspect, float xScale, float yScale);
    void updateMeleeFix(float p1);
    void resetDevilOffset();
    // HYPOTHESIS: the parameter is a number of frames (update adds the frame time divided by it to the blend).
    void setOffsetCompFrame(float frame);
    void accDevilOffset(Vec2f*);
    // HYPOTHESIS: sets the camera offset of the scripted camera (a rotation offset and a position offset); only the Pikmin
    // final smash article calls it.
    void setUserOffset(const Vec3f& rot, const Vec2f& pos);

};
static_assert(sizeof(cmAIController) == 0x198, "Class is wrong size!");

extern cmAIController* g_cmAIController;
