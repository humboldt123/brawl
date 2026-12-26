// Local BrawlHeaders shadow: declares cmPhotoController's virtual destructor (emitted in cm_camera_controller.o), its control storage, pause state and clearControl.
#pragma once

#include <StaticAssert.h>
#include <gf/gf_camera_controller.h>
#include <mt/mt_vector.h>
#include <ut/ut_list.h>

struct gfPadStatus;

class cmPhotoController : public gfCameraController {
public:
    // HYPOTHESIS: unnamed snapshot type recovered from store and restore.
    typedef struct {
        Vec3f unk0;
        Vec2f unkC;
        float unk14;
        int unk18;
        Vec3f unk1C;
    } unk28_t;
#ifndef CM_PHOTO_CONTROLLER_IMPL
    union {
        u8 unk8[0xC];
        struct {
            int unk8_0, unkC;
            float unk10;
        };
    };
#endif
    // HYPOTHESIS: unnamed control result contains button flags and two vectors.
    typedef struct {
        u8 unk0;
        Vec2f unk4, unkC;
    } unk14_t;
#ifdef CM_PHOTO_CONTROLLER_IMPL
    // The members with their own types, for the unit that implements the class.
    int unk8;       // HYPOTHESIS: what the camera can lock on: 0 a player, 1 a figure, 2 nothing (a fixed plane)
    int unkC;       // 0 updateShot, 1 updateMoveFig
    float unk10;    // HYPOTHESIS: the frames that one update stands for
    unk14_t unk14;  // the buttons, the tracking tilt and the orbit tilt
    Vec3f unk28;    // the offset of the target from the locked position
    Vec2f unk34;    // the rotation
    float unk3C;    // the distance from the target
    int unk40;      // the number of the locked player or figure (-1 none)
    Vec3f unk44;    // the locked position
    bool unk50;     // HYPOTHESIS: the camera carries on from where the match left it
    Vec3f unk54;    // the target of that case
    s32 unk60;      // setFreezeMode count
    float unk64;    // the figure target of updateMoveFig
    float unk68;
    struct {
        Vec3f unk0;
        u8 unkC_0 : 1; // the slot is in use
        u8 unkC_1 : 7;
        u8 unkD[3];
    } unk6C[4];
    utList unkAC;   // the callbacks
    bool unkB8;     // the camera was moved since the pause started
    // HYPOTHESIS: the camera of the match, kept by storeCameraParam and put back when the pause ends.
    float unkBC;    // field of view
    Vec3f unkC0;    // target
    float unkCC;    // rotation x
    float unkD0;    // rotation y
    float unkD4;    // distance
    float unkD8;    // rotation z
    Vec3f unkDC;    // center
    Vec3f unkE8;    // the target moved by half the height of the view
    Vec3f unkF4;    // the target moved by half the width of the view
    float unk100;   // distance

    // HYPOTHESIS: unnamed result of getModeParam: the settings of the current mode.
    typedef struct {
        float unk0;  // field of view
        float unk4;  // distance without a lock
        float unk8;  // distance with a lock
        float unkC;  // smallest distance
        float unk10; // largest distance
        float unk14; // largest rotation x
        float unk18; // smallest rotation x (negated)
        float unk1C; // largest rotation y
        float unk20; // smallest rotation y (negated)
        Vec3f unk24; // center
        float unk30; // the limits of the target: up, down, right, left (-1 none)
        float unk34;
        float unk38;
        float unk3C;
        Vec3f unk40; // smallest offset
        Vec3f unk4C; // largest offset
    } unkModeParam_t;
#else
    union {
        u8 unk14[0x14];
        struct {
            u8 unk14_0;
            Vec2fPlainBase unk18, unk20;
        };
    };
    union {
        u8 unk28[0x38];
        struct {
            struct {
                float unk0, unk4, unk8, unkC, unk10, unk14;
                int unk18;
                float unk1C, unk20, unk24;
            } unk28_0;
            u8 unk50;
            u8 unk51[0xF];
        };
    };
    s32 unk60;
    union {
        u8 unk64[0x50];
        struct {
            float unk64_0, unk68;
            struct {
                float unk0, unk4, unk8;
                union {
                    u8 unkC;
                    struct {
                        u8 unkC_0 : 1;
                        u8 unkC_1 : 7;
                    };
                };
                u8 unkD[3];
            } unk6C[4];
        };
    };
    int unkB4;
#endif

    void clearControl();
    virtual void update(float deltaFrame);
    void updateShot();
    void updateMoveFig();
    void getMoveRange(Rect2D* range);
    void updateLockPlayerNo(bool* seamless, int* playerNo, const unk14_t* control);
    void updateLockFigNo(bool* seamless, int* figNo, const unk14_t* control);
    void setFigPosList(int figNo, const Vec3f* position);
    void removeFigPosList(int figNo);
    void updateControl(const gfPadStatus* pad, bool menu);
    unk14_t getControl(const gfPadStatus* pad, bool menu);
    void getTrackingControl(const gfPadStatus* pad, Vec2f* control);
    void getOrbitControl(const gfPadStatus* pad, Vec2f* control);
    void getOrbitControlWithMenu(const gfPadStatus* pad, Vec2f* control);
    void setSeamless(bool seamless);
#ifdef CM_PHOTO_CONTROLLER_IMPL
    void storeCameraParam();
    unkModeParam_t getModeParam();
    void initCameraParam(int lockNo);
    bool clampCoord(const Vec3f* target, int lockNo, bool seamless);
#endif
    unk28_t store();
    void restore(const unk28_t& state);

    virtual ~cmPhotoController();
    void addCallBack(utListNode* cb);
    void removeCallBack(utListNode* cb);
    void setFreezeMode(void* p1);
};

class soPhotoController : public cmPhotoController {
public:
    bool setFreezeMode();
};
