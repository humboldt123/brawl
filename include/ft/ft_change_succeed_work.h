#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/situation/so_situation_event_presenter.h>
#include <sr/sr_common.h>
#include <types.h>

class soHeapModuleImpl;
class wnDummyFighter;

// HYPOTHESIS: layout from the constructor, init and exit; the meaning of most fields is unknown.
// One block of kinetic settings for the dummy fighter that carries a transforming fighter's motion over
// (class name from the module maps: wnDummyFighterKineticSettingData::wnDummyFighterKineticSettingData).
// HYPOTHESIS: four pairs of floats; the fighters fill speed limits and brakes from the common parameters.
// BYTES: the empty constructor is a weak out-of-line function in the fighter modules, emitted right after the first
// setupChangeSucceedWork that uses it and called there (never_inline keeps the call; the fighter units define it inline
// after that function).
struct wnDummyFighterKineticSettingData {
    float point[4][2];
#ifndef WN_DUMMY_FIGHTER_FULL_BUILDER // BYTES: the dummy fighter's constructor makes no call for its two blocks
    wnDummyFighterKineticSettingData() __attribute__((never_inline));
#endif
};

class ftChangeSucceedWork {
public:
    Vec3f m_pos;        // 0x0: the fighter's position when it changed
    float unkC;
    u8 unk10;
    Vec2f m_speed;      // 0x14: the summed speed of the energies with attribute 1
    Vec2f m_otherSpeed; // 0x1C: the summed speed of the energies with attribute 2
    soDamageAttackerInfo m_attackerInfo;
    int unk4C;
    int unk50;
    int unk54;
    float unk58;
    float unk5C;
    int unk60;
    float unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    u8 unk78;
    int unk7C;
    s32 unk80;
    u8 unk84;
    int unk88;
    float unk8C;
    u8 unk90;
    int unk94;
    s32 unk98;
    u8 unk9C;
    float unkA0;
    float unkA4;
    u8 unkA8;
    int unkAC;
    int unkB0;
    u8 unkB4;
    int unkB8;
    int unkBC;
    bool unkC0;
    int unkC4;
    int unkC8;
    int unkCC[4];
    Rect2D unkDC; // HYPOTHESIS: the range ftEntry::startChange gives its temporary camera
    Vec3f unkEC; // HYPOTHESIS: the position ftEntry::startChange gives its temporary camera
    u8 unkF8;
    u32 unkFC;
    // HYPOTHESIS: Wario stores his waft charge and level in the first two slots (ftWarioCommon); the other two are unused so far.
    union {
        int unk100[4];
        struct {
            int m_waftCharge;
            int m_waftLevel;
            int unk108;
            int unk10C;
        };
    };
    soHeapModuleImpl* m_heapModule;
    wnDummyFighter* m_dummyFighter;

    ftChangeSucceedWork();
    ~ftChangeSucceedWork();
    void init();
    void exit();
    // HYPOTHESIS: the three heaps are passed on to the soHeapModuleImpl constructor.
    void createDummyFighter(Heaps::HeapType instHeap, Heaps::HeapType modelInstHeap, Heaps::HeapType motionInstHeap);
    // HYPOTHESIS: unk1 and unk2 are the value tables of two wnDummyFighterKineticSettingData blocks (hit, then hurt).
    void activateDummyFighter(Vec3f* pos, float scale, float lr, Vec2f* speed, float* unk1, float* unk2, int flags);
    void deactivateDummyFighter();
    bool isActiveDummyFighter();
    Vec3f getDummyFighterPos();
    Vec2f getDummyFighterSpeed();
    SituationKind getDummyFighterSituationKind();
    float getDummyFighterLr();
    // HYPOTHESIS: parameters are passed on to soExternalValueAccesser::isIncludeRect.
    bool isIncludeDummyFighter(float* rect, Vec3f* out);
};
static_assert(sizeof(ftChangeSucceedWork) == 0x118, "Class is wrong size!");
