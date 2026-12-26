#pragma once

// Gimmick data record views and forward declarations used solely by st_adventure2.cpp.
// Type names match the sora_adv_stage symbol map (createGimmickFunc<T, ...>).

#include <ec/ec_mgr.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_gimmick_ladder.h>
#include <gr/gr_yakumono.h>
#include <sora_adv_stage/gr_adventure_door.h>
#include <sora_adv_stage/gr_adventure_door_bomb_factory.h>
#include <sora_adv_stage/gr_adventure_move_attack_ground.h>
#include <sora_adv_stage/gr_adventure_notify_gimmick_trigger_status.h>
#include <st/st_trigger.h>
#include <st/st_trigger_actor_common.h>
#include <types.h>

class grAdventureDoorBoss : public grAdventureDoor {
public:
    static grAdventureDoorBoss* create(s16 mdlIndex, u32 jumpData, const char* taskName);
};

class grAdventureDoorThreePin : public grAdventureDoorBombFactory, public grAdventureNotifyGimmickTriggerStatus {
public:
    static grAdventureDoorThreePin* create(s16 mdlIndex, u32 jumpData, const char* taskName);
};

class grAdventureNewItemBox : public grYakumono {
public:
    static grAdventureNewItemBox* create(s16 mdlIndex, const char* taskName);
};

class grAdventurKingStatue : public grAdventureMoveAttackGround {
public:
    static grAdventurKingStatue* create(s16 mdlIndex, const char* taskName);
};

struct grAdventureEnemyCreatorData {
    u8 _0[0x78];
    float m_baseCount; // 0x78
    u8 m_mdlIndex;     // 0x7C
    u8 _7D[0x13];
    s16 m_scaledCount; // 0x90
};

struct grGimmickFinalData {
    u8 m_mdlIndex; // 0x0
};

struct grGimmickNewItemBlockData {
    u8 _0[0x2C];
    u8 m_mdlIndex;           // 0x2C
    u8 m_collIndex;          // 0x2D
    u8 _2E[0x16];
    stTriggerData m_trigger; // 0x44
};

struct grGimmickKingStatueData {
    u8 _0[0x44];
    u8 m_mdlIndex;                      // 0x44
    u8 _45[0x1A7];
    grGimmick::AttackData m_attackData; // 0x1EC
};

struct grAdventureTikuwaGroundData {
    u8 _0[0x20];
    u8 m_mdlIndex;  // 0x20
    u8 m_collIndex; // 0x21
};

struct grAdventureElasticityGroundData {
    u8 _0[0x1C];
    u8 m_mdlIndex;  // 0x1C
    u8 m_collIndex; // 0x1D
};

struct grGimmickFallingRockData {
    u8 _0[0x44];
    u8 m_mdlIndex;                      // 0x44
    u8 m_collIndex;                     // 0x45
    u8 _46[0x1A6];
    grGimmick::AttackData m_attackData; // 0x1EC
};

struct grGimmickShutterData {
    u8 _0[0x44];
    u8 m_mdlIndex;  // 0x44
    u8 m_collIndex; // 0x45
};

struct grGimmickMoveGroundData {
    u8 _0[0x44];
    u8 m_mdlIndex;  // 0x44
    u8 m_collIndex; // 0x45
};

struct grGimmickSympatheticsBlockData {
    u8 _0[0x2C];
    u8 m_mdlIndex; // 0x2C
};

struct grGimmickBrokenBlockData {
    u8 _0[0x2C];
    u8 m_mdlIndex; // 0x2C
};

struct grGimmickMoveEffectAttackGroundData {
    u8 _0[0x44];
    u8 m_mdlIndex;                      // 0x44
    u8 _45[0x1A7];
    grGimmick::AttackData m_attackData; // 0x1EC
    u8 _244[4];
    EfID m_effectId;                    // 0x248
};

struct grGimmickMoveCircleAttackGroundData {
    u8 _0[0x44];
    u8 m_mdlIndex; // 0x44
};

struct grGimmickAdventureLadderData : public grGimmickLadderData {
    float m_difficultyRatios[15]; // 0x5C
};

// HYPOTHESIS: the adventure wind record extends the common wind record with a speed per difficulty level.
struct grGimmickAdventureWindData : public grGimmickWindData {
    float m_difficultySpeeds[15]; // 0x40
};

// HYPOTHESIS: the forced scroll path (its motion ratio replaced by the per-difficulty ratio) and, when m_7 is set,
// a second path model for the rebirth position; the trigger starts the scroll.
struct grGimmickCameraScroll {
    grGimmickMotionPathData m_motionPathData; // 0x0
    stTriggerData m_endTrigger;               // 0x8 HYPOTHESIS: set when the forced scroll ends
    stTriggerData m_trigger;                  // 0xC
    float m_delay;                            // 0x10 HYPOTHESIS: frames before the forced scroll starts
    float m_difficultyRatios[15];             // 0x14
};

struct grAdventureItemReactorData : public stGimmickAreaData {
    Vec2f m_pos;             // 0x28
    u8 _30[4];
    stTriggerData m_trigger; // 0x34
};

// HYPOTHESIS: the member names; the offsets come from stActTriggerEffect::updateEnd.
struct grGimmickEffectData {
    Vec3f m_pos;             // 0x0
    Vec3f m_rot;             // 0xC in degrees
    u8 m_kind;               // 0x18 0: screen effect, 1: once, 2: only while in view of the camera
    u8 _19[3];
    stTriggerData m_trigger; // 0x1C
    EfID m_effectId;         // 0x20
    float m_delay;           // 0x24
};

// HYPOTHESIS: the member names; the offsets come from stActTriggerQuake::userProc.
struct grGimmickQuakeData {
    Vec3f m_offset;          // 0x0
    u8 m_kind;               // 0xC 0: small, 1: large, 2: more large
    u8 _D[3];
    stTriggerData m_trigger; // 0x10
    SndID m_sndId;           // 0x14
};

// HYPOTHESIS: the member names; the offsets come from stActTriggerStepJump::updateBegin.
struct grAdventureSimpleStepJump {
    u32 m_jumpData;          // 0x0
    u16 m_delay;             // 0x4
    u8 _6[2];
    stTriggerData m_trigger; // 0x8
};

struct stVersusDropItemParamCommon {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
    u16 unk6;

    stVersusDropItemParamCommon() {
        unk0 = 0;
        unk2 = 0;
        unk4 = 0;
        unk1 = 1;
    }
};
static_assert(sizeof(stVersusDropItemParamCommon) == 8, "Class is wrong size!");

struct grGimmickFrameTriggerData2 : public stActTriggerFrameCBData {
};

struct grAdventureDoorBossData : public grGimmickDoorData {
};

struct grAdventureDoorThreePinData : public grGimmickDoorData {
};

struct grAdventureDoorBombFactoryData : public grGimmickDoorData {
};

struct grGimmickBarrelCannnonStaticData {
    u8 _0[0xCC];
    u8 m_mdlIndex; // 0xCC
};

struct grGimmickBarrelCannnonPathData {
    u8 _0[0xCC];
    u8 m_mdlIndex; // 0xCC
};

// HYPOTHESIS: an area rectangle followed by the trigger; stTrigger::setAreaTrigger and setCameraTrigger read the area
// part, the creators pass the trigger at 0x14 to stTriggerMng::createTrigger.
struct grDefaultTrigger : public stSimpleAreaData {
    stTriggerData m_trigger; // 0x14
};

// grGimmickItem, grGimmickFixedItem, grGimmickChangeSceneData, grGimmickCameraDemo and grGimmickLockZone are in
// sora_adv_stage/st_trigger_actor.h.

// HYPOTHESIS: a trigger turned valid when the listed triggers are (stTrigger::setPluralTrigger reads the rest).
struct grAdventurePluralTriggerData {
    stTriggerData m_trigger; // 0x0
};
