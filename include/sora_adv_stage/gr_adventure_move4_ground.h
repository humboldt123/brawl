#pragma once

#include <StaticAssert.h>
#include <gr/gr_adventure_motion_ground.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_yakumono.h>
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<24grGimmickMove4GroundData, ...>); only the fields its recovered methods read are named.
// The field names after m_motionRatios follow grGimmickMotionGroundData, whose records the startup reads the same way.
struct grGimmickMove4GroundData {
    float m_motionSpeed;        // 0x0, HYPOTHESIS: the frame speed of a resumed path
    u32 unk4;
    float m_motionRatios[15];   // 0x8, per difficulty level (startup copies the current one to m_motionSpeed)
    u8 m_mdlIndex;              // 0x44
    u8 m_collIndex;             // 0x45
    u8 m_productionFlags;       // 0x46
    u8 m_matAnimIndex;          // 0x47
    grAdventureMotionGroundSEData m_defaultSE[3];     // 0x48
    grAdventureMotionGroundSEData m_defaultEffect[3]; // 0x6C
    grGimmick::SimpleEffectData m_seProduction0[3];  // 0x90
    grGimmick::SimpleEffectData m_effectProduction0[3]; // 0xB4
    grGimmick::SimpleEffectData m_seProduction1[3];  // 0xD8
    grGimmick::SimpleEffectData m_effectProduction1[3]; // 0xFC
    grAdventureMotionGroundSEData m_moveSE[8];        // 0x120, two per path
    grAdventureMotionGroundSEData m_moveEffect[4];    // 0x180, one per path
    grAdventureMotionGroundSEData m_endSE[4];         // 0x1B0
    grAdventureMotionGroundSEData m_endEffect[4];     // 0x1E0
    stTriggerData m_validTrigger;    // 0x210
    stTriggerData m_pathTriggers[4]; // 0x214, HYPOTHESIS: a set trigger puts its path at its end at startup
    stTriggerData m_landTrigger;     // 0x224, HYPOTHESIS: set when a fighter lands on the ground
    u8 m_pathMdlIndices[4];          // 0x228, the model of each motion path (0xFF: no path)
};
static_assert(sizeof(grGimmickMove4GroundData) == 0x22C, "Class is wrong size!");

// HYPOTHESIS: the adventure ground that moves along one of four motion paths (sora_adv_stage gr_adventure_move4_ground.o).
class grAdventureMove4Ground : public grYakumono {
protected:
    grGimmickMotionPath* m_motionPaths[4]; // 0x150
    grGimmickMove4GroundData* m_data;      // 0x160

public:
    grAdventureMove4Ground(const char* taskName) : grYakumono(taskName) {
        m_data = NULL;
        unkF8 = 100.0f;
        for (int i = 0; i < 4; i++) {
            m_motionPaths[i] = NULL;
        }
    }
    virtual ~grAdventureMove4Ground();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void update(float deltaFrame);
    virtual void setVisibility(u32 unk1);
    virtual void setInitializeFlag();
    virtual void receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact);

    static grAdventureMove4Ground* create(s16 mdlIndex, const char* taskName);

    void changePath(u8 index);
    void stopPath(u8 index);
};
static_assert(sizeof(grAdventureMove4Ground) == 0x164, "Class is wrong size!");
