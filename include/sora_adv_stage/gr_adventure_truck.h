#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <mt/mt_vector.h>
#include <so/area/so_area_module_impl.h>
#include <sora_adv_stage/gr_adventure_move_ground.h>
#include <st/st_trigger.h>
#include <types.h>
#include <yk/yakumono.h>

// HYPOTHESIS: the attack data with one word more than grGimmick::AttackData holds here (the crash copies 0x5C bytes, like
// the mine manager and the king statue).
struct grAdventureTruckAttackData {
    grGimmick::AttackData m_attackData; // 0x0
    u32 unk58;                          // 0x58
};

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<18grGimmickTruckData, ...>); the record starts
// like the one of the moving ground (the truck reads its path, speeds, sound, effect and valid-trigger fields at the same
// offsets).
struct grGimmickTruckData : public grAdventureMoveGroundData {
    grGimmick::AttackData m_attackData; // 0x1EC, the attack of the running truck
    u8 unk244[0x1C];
    Vec2f m_areaOffset;                 // 0x260
    Vec2f m_areaRange;                  // 0x268
    stTriggerData m_startTrigger;       // 0x270, set when the truck starts
    Vec2f m_cameraOffset;               // 0x274
};
static_assert(sizeof(grGimmickTruckData) == 0x27C, "Class is wrong size!");

// HYPOTHESIS: the adventure mine truck (sora_adv_stage gr_adventure_truck.o); the names of its members.
class grAdventureTruck : public grYakumono {
protected:
    grGimmickTruckData* m_data;      // 0x150
    u32 m_modelIndex;                // 0x154, the scene model shown: 0 the truck, 1 the wreck
    u8 m_state;                      // 0x158, 0 empty, 1 boarded, 2 running, 3 crashed, 4 wreck
    float m_timer;                   // 0x15C, frames in the state
    Vec3f m_lidRot;                  // 0x160
    float unk16C;                    // 0x16C
    u8 m_isLidOpening;               // 0x170
    Vec3f m_pathRot;                 // 0x174
    Vec3f m_pathPos;                 // 0x180
    soAreaData m_areaData;           // 0x18C
    soSet<soAreaData> m_areaDataSet; // 0x1AC
    ykAreaData m_ykData;             // 0x1B4
    u8 m_riderNum;                   // 0x1C0

public:
    grAdventureTruck(const char* taskName)
        : grYakumono(taskName), m_data(NULL), m_modelIndex(0), m_state(0), m_timer(0.0f), unk16C(1.0f), m_isLidOpening(1),
          m_riderNum(0) {
        m_transparencySettings = 0;
    }
    virtual ~grAdventureTruck();
    virtual void processFixPosition();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void update(float deltaFrame);
    virtual void setInitializeFlag();
    virtual void setVisibilityByClipping(u32 visible);
    virtual void setVisibilityAttachedEffect(u32 visible);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    void startupSoundEffect();
    void startTruck();
    void presentPosEvent();
    void presentStartRunEvent();
    void presentCrashEvent();
    void setCrashAttack();

    static grAdventureTruck* create(s16 mdlIndex, const char* taskName);
};
static_assert(sizeof(grAdventureTruck) == 0x1C4, "Class is wrong size!");
