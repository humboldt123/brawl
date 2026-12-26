#pragma once

#include <sora_adv_stage/gr_adventure_move_ground.h>

// HYPOTHESIS: the shutter's record is the moving-ground record with the speed of the way back behind it.
struct grAdventureShutterData : public grAdventureMoveGroundData {
    float m_returnRatio; // 0x1EC, handed negated to the move-start callback
};
static_assert(sizeof(grAdventureShutterData) == 0x1F0, "Class is wrong size!");

// A moving ground that travels back when its trigger is released and plays its own sounds for both directions.
class grAdventureShutter : public grAdventureMoveGround {
protected:
    grAdventureShutterData* m_shutterData; // 0x154
    float m_prevFrameSpeed;                // 0x158, the path's m_frameSpeed of the previous frame
    u8 m_prevPathState;                    // 0x15C, the path's m_state of the previous frame

public:
    grAdventureShutter(const char* taskName) : grAdventureMoveGround(taskName), m_shutterData(NULL) { }
    virtual ~grAdventureShutter();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void update(float deltaFrame);
    virtual void createMoveGroundMotionPath(gfArchive* data);
    static grAdventureShutter* create(s16 mdlIndex, const char* taskName);
};
static_assert(sizeof(grAdventureShutter) == 0x160, "Class is wrong size!");
