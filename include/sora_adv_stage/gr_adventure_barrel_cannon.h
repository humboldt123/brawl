#pragma once

#include <StaticAssert.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_yakumono.h>
#include <so/area/so_area_data.h>
#include <yk/yk_data.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: one rider slot of the barrel cannon (four of them from 0x174, indexed by onGimmickEvent).
struct grAdventureBarrelCannonRider {
    u8 m_isActive; // 0x0
    u8 m_state;    // 0x1
    s8 m_player;   // 0x2
    int m_sendID;  // 0x4
    float m_frame; // 0x8
};

// HYPOTHESIS: the gimmick record shared by both kinds of cannon; the offsets are the bytes this unit reads.
struct grAdventureBarrelCannonData {
    grGimmickMotionPathData m_motionPathData; // 0x00, startup stores the ratio of the difficulty level
    u8 unk10[0x20 - sizeof(grGimmickMotionPathData)];
    Vec2f m_areaOffset;               // 0x20
    Vec2f m_areaRange;                // 0x28
    Vec2f m_pos;                      // 0x30
    float m_startRot;                 // 0x38
    float m_endRot;                   // 0x3C
    float m_rotSpeeds[15];            // 0x40, one per difficulty level
    float m_motionRatios[15];         // 0x7C, one per difficulty level
    u32 m_shootWaitFrame;             // 0xB8
    float m_autoShootRot;             // 0xBC, the angle at which an automatic cannon shoots
    Vec2f m_cameraOffset;             // 0xC0
    u8 m_isAutoShoot;                 // 0xC8
    u8 unkC9;
    u8 m_isFullTurn;                  // 0xCA, 0: the cannon swings between the two angles
    u8 m_isAlwaysRotating;            // 0xCB, 0: it only turns while a fighter is inside
    u8 unkCC[2];
    u16 m_breakHitstopFrame;          // 0xCE
    u8 unkD0[8];
    stTriggerData m_inTrigger;        // 0xD8, set when the main fighter gets in
    stTriggerData m_motionTrigger;    // 0xDC
    stTriggerData m_isValidTrigger;   // 0xE0
    grGimmick::AttackData m_attackData; // 0xE4
    u32 unk13C;
};

// HYPOTHESIS: the record of a cannon that shoots along the flight parameters.
struct grAdventureBarrelCannonShootParam {
    grAdventureBarrelCannonData m_data;
    float m_shootSpeed;       // 0x140
    float m_shootTimerSpeed;  // 0x144
    float m_shootAngleOffset; // 0x148
    float m_shootFallSpeed;   // 0x14C
};

// HYPOTHESIS: the record of a cannon that shoots along a motion path.
struct grAdventureBarrelCannonPathParam {
    grAdventureBarrelCannonData m_data;
    grGimmickMotionPathData m_shootPathData; // 0x140, the ratio is the speed along the path
};

// HYPOTHESIS: the adventure barrel cannon (sora_adv_stage gr_adventure_barrel_cannon.o); the names of its members.
class grAdventureBarrelCannon : public grYakumono {
protected:
    enum Kind {
        Kind_Shoot = 0,
        Kind_Path = 1,
        Kind_AutoShoot = 2,
        Kind_AutoPath = 3
    };

    grAdventureBarrelCannonData* m_data;             // 0x150
    grAdventureBarrelCannonShootParam* m_shootParam; // 0x154
    grAdventureBarrelCannonPathParam* m_pathParam;   // 0x158
    grGimmickMotionPath* m_shootMotionPath;          // 0x15C
    u32 m_shootNodeIndex;                            // 0x160
    u8 m_kind;                                       // 0x164
    float m_rotSpeed;                                // 0x168
    u8 m_isRotating;                                 // 0x16C
    u8 m_isMainFighterIn;                            // 0x16D
    u8 m_isAreaDisabled;                             // 0x16E
    float m_areaTimer;                               // 0x170, frames until the area is enabled again
    grAdventureBarrelCannonRider m_riders[4];        // 0x174
    u8 m_animState;                                  // 0x1A4, 0: a fighter gets in, 1: the cannon shoots, 2: none
    float m_animFrame;                               // 0x1A8
    int m_inFrameNum;                                // 0x1AC
    int m_shootFrameNum;                             // 0x1B0
    float m_rotMargin;                               // 0x1B4
    soAreaData m_areaData;                           // 0x1B8
    soSet<soAreaData> m_areaDataSet;                 // 0x1D8
    ykAreaData m_ykData;                             // 0x1E0

public:
    grAdventureBarrelCannon(const char* taskName);
    virtual ~grAdventureBarrelCannon();
    virtual void processFixPosition();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    virtual void updateMove(float deltaFrame);
    virtual void createMotionPath();
    void eraseSendID(int sendID, int player);
    void presentShootEvent(int riderIndex) __attribute__((never_inline)); // BYTES: processFixPosition calls it
    void presentPosEvent(int riderIndex);
    void presentSetSpeedEvent(int riderIndex);
    void presentPathEvent(int riderIndex);
    static grAdventureBarrelCannon* create(s16 mdlIndex, u8 kind, const char* taskName);
};
static_assert(sizeof(grAdventureBarrelCannon) == 0x1EC, "Class is wrong size!");
