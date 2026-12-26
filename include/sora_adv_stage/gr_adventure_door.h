#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <mt/mt_vector.h>
#include <so/area/so_area_module_impl.h>
#include <st/st_trigger.h>
#include <types.h>
#include <yk/yakumono.h>

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<17grGimmickDoorData, ...>); the fields are
// named by how grAdventureDoor uses them.
struct grGimmickDoorData {
    grGimmickMotionPathData m_motionPathData; // 0x0
    u8 unk8[0x18];
    Vec2f m_areaOffset;                       // 0x20
    Vec2f m_areaRange;                        // 0x28
    u32 m_jumpData;                           // 0x30
    u8 m_variant;                             // 0x34, HYPOTHESIS: 1 raises the entry position, 3 jumps straight to the step
    u8 unk35;
    u8 m_mdlIndex;                            // 0x36
    u8 unk37;
    Vec2f m_pos;                              // 0x38
    stTriggerData m_openTrigger;              // 0x40, set when a player enters the door
    u8 m_doorType;                            // 0x44, selects the opening sound and effect
    u8 unk45[3];
    int m_openSeId;                           // 0x48, used instead of the door type's sound when it is above 0
    stTriggerData m_motionTrigger;            // 0x4C
    stTriggerData m_validTrigger;             // 0x50
    float m_motionRatios[15];                 // 0x54, per difficulty level
};
static_assert(sizeof(grGimmickDoorData) == 0x90, "Class is wrong size!");

// HYPOTHESIS: the adventure door (sora_adv_stage gr_adventure_door.o); the names of its members.
class grAdventureDoor : public grYakumono {
protected:
    u8 unk150State;                  // 0x150
    float unk154;                    // 0x154
    float unk158;                    // 0x158
    float unk15C;                    // 0x15C, the frames of the fade (and the wait before the step jump)
    grGimmickDoorData* m_data;       // 0x160
    u32 unk164Data;                  // 0x164
    Gimmick::AreaKind m_areaKind;    // 0x168
    soAreaData m_areaData;           // 0x16C
    soSet<soAreaData> m_areaDataSet; // 0x18C
    ykAreaData m_ykData;             // 0x194

public:
    grAdventureDoor(const char* taskName);
    static grAdventureDoor* create(s16 mdlIndex, u32 jumpData, const char* taskName);
    virtual ~grAdventureDoor();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    // HYPOTHESIS: jump data is the unsigned key searched by stAdventure2.
    virtual void setJumpData(u32 jumpData);
    virtual void openTheDoor();
    virtual void EachDoorTypeEffect();
};
static_assert(sizeof(grAdventureDoor) == 0x1A0, "Class is wrong size!");
