#pragma once

#include <StaticAssert.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_adventure_motion_ground.h>
#include <gr/gr_yakumono.h>
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: the gimmick record of the moving ground (field names follow grGimmickMotionGroundData): the motion path data, an
// animation speed per difficulty level, and the sound/effect slots of the default (0-2), moving (3-7) and end (8-10) phases.
struct grAdventureMoveGroundData {
    grGimmickMotionPathData m_motionPathData;       // 0x0
    float m_motionRatios[15];                       // 0x8
    u8 m_mdlIndex;                                  // 0x44, read by stAdventure2's create functions
    u8 unk45;
    u8 m_productionFlags;                           // 0x46
    u8 m_matAnimIndex;                              // 0x47
    grAdventureMotionGroundSEData m_defaultSE[3];  // 0x48
    grAdventureMotionGroundSEData m_defaultEffect[3]; // 0x6C
    grGimmick::SimpleEffectData m_seProduction0[3]; // 0x90
    grGimmick::SimpleEffectData m_effectProduction0[3]; // 0xB4
    grGimmick::SimpleEffectData m_seProduction1[3]; // 0xD8
    grGimmick::SimpleEffectData m_effectProduction1[3]; // 0xFC
    grAdventureMotionGroundSEData m_moveSE[5];      // 0x120
    grAdventureMotionGroundSEData m_moveEffect[5];  // 0x15C
    grAdventureMotionGroundSEData m_endSE[3];       // 0x198
    grAdventureMotionGroundSEData m_endEffect[3];   // 0x1BC
    stTriggerData m_isValidTrigger;                 // 0x1E0
    stTriggerData m_motionTrigger;                  // 0x1E4
    stTriggerData m_landingTrigger;                 // 0x1E8
};
static_assert(sizeof(grAdventureMoveGroundData) == 0x1EC, "Class is wrong size!");

// HYPOTHESIS: The moving-ground base of the ring lift (sora_melee gr_adventure_move_ground.o, not decompiled yet). Only the
// layout and the virtual the derived gimmicks override are declared here.
class grAdventureMoveGround : public grYakumono {
protected:
    grAdventureMoveGroundData* unk150; // 0x150, HYPOTHESIS: the gimmick record; the derived gimmicks set its motion speed per difficulty level

public:
    static grAdventureMoveGround* create(s16 mdlIndex, const char* taskName);
    grAdventureMoveGround(const char* taskName);
    virtual ~grAdventureMoveGround();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void update(float deltaFrame);
    // The original overrides these two slots with empty bodies (sora_melee 0x272C78 and 0x272CEC); the derived gimmicks'
    // vtables point at them.
    virtual void setVisibility(u32 unk1);
    virtual void dbDispInvalidatedByCameraClippingSphere();
    virtual void createMoveGroundMotionPath(gfArchive* data); // HYPOTHESIS: the archive parameter, passed by startup
    virtual void setInitializeFlag();
    virtual void receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact);

    void changeMotionPathRandomSE(u32 range);
};
static_assert(sizeof(grAdventureMoveGround) == 0x154, "Class is wrong size!");
