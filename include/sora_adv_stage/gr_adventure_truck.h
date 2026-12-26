#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#ifdef GR_ADVENTURE_TRUCK_IMPL
#include <gr/gr_adventure_motion_ground.h>
#include <so/area/so_area_module_impl.h>
#endif
#include <st/st_trigger.h>
#include <types.h>

// The type name comes from createGimmickFunc<18grGimmickTruckData, ...> in the sora_adv_stage map.
// HYPOTHESIS: the motion, sound and effect records follow the other moving adventure gimmicks.
struct grGimmickTruckData {
#ifdef GR_ADVENTURE_TRUCK_IMPL
    grGimmickMotionPathData m_motionPathData;
    float m_motionRatios[15];
    u8 unk44[0x150 - 0x44];
    grAdventureMotionGroundSEData m_sound;
    grAdventureMotionGroundSEData m_effects[5];
    u8 unk198[0x24];
    grAdventureMotionGroundSEData m_crashEffect;
    u8 unk1C8[0x18];
#else
    union {
        u8 unk0[0x1E0];
        struct {
            float unk0_float;
            u8 unk4[0x1DC];
        };
#ifdef ST_ADVENTURE2_IMPL
        struct {
            u8 _pad44[0x44];
            u8 m_mdlIndex;
        };
#endif
    };
#endif
    stTriggerData m_validTrigger; // 0x1E0
    u8 unk1E4[8];
    grGimmick::AttackData unk1EC;
#ifdef GR_ADVENTURE_TRUCK_IMPL
    u8 unk244[0x1C];
    Vec2f m_areaOffset;
    Vec2f m_areaRange;
#else
    u8 unk244[0x2C];
#endif
    stTriggerData unk270;
    Vec2f unk274;
};

// Adventure mine truck (sora_adv_stage gr_adventure_truck.o).
class grAdventureTruck : public grYakumono {
protected:
    grGimmickTruckData* m_data; // 0x150
    u32 unk154;      // 0x154, HYPOTHESIS: the scene model index used for the attached effect
    u8 unk158;       // 0x158
    float unk15C;    // 0x15C
#ifdef GR_ADVENTURE_TRUCK_IMPL
    Vec3f unk160;
#else
    u8 unk160[0xC];  // 0x160
#endif
    float unk16C;    // 0x16C
    u8 unk170;       // 0x170
#ifdef GR_ADVENTURE_TRUCK_IMPL
    Vec3f m_pathRot;
    Vec3f m_pathPos;
    soAreaData m_areaData;
    soSet<soAreaData> m_areaDataSet;
    ykAreaData m_ykData;
#else
    u8 unk171[0x43]; // 0x171
    u32 unk1B4;      // 0x1B4
    u32 unk1B8;      // 0x1B8
    u32 unk1BC;      // 0x1BC
#endif
    u8 unk1C0;       // 0x1C0

public:
#ifdef GR_ADVENTURE_TRUCK_IMPL
    grAdventureTruck(const char* taskName)
        : grYakumono(taskName), m_data(NULL), unk154(0), unk158(0), unk15C(0.0f), unk16C(1.0f), unk170(1) {
#else
    grAdventureTruck(const char* taskName) : grYakumono(taskName) {
        m_data = NULL;
        unk154 = 0;
        unk158 = 0;
        unk15C = 0.0f;
        unk16C = 1.0f;
        unk170 = 1;
        unk1B4 = 0;
        unk1B8 = 0;
#endif
        unk1C0 = 0;
        m_transparencySettings = 0;
    }
    virtual ~grAdventureTruck();
#ifdef GR_ADVENTURE_TRUCK_IMPL
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    void startupSoundEffect();
    virtual void update(float deltaFrame);
    virtual void processFixPosition();
#endif
    virtual void setInitializeFlag();
    virtual void setVisibilityByClipping(u32 visible);
    virtual void setVisibilityAttachedEffect(u32 visible);
    void startTruck();
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);

    static grAdventureTruck* create(s16 mdlIndex, const char* taskName);
};
static_assert(sizeof(grAdventureTruck) == 0x1C4, "Class is wrong size!");
