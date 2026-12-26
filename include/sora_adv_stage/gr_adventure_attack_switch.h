#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono_switch.h>
#include <so/collision/so_collision_hit_part.h>
#include <types.h>

// HYPOTHESIS: The type name is from the sora_adv_stage map (createGimmickFunc<25grGimmickAttackSwitchData, ...>); only the
// word whose address onDamage passes on is placed.
struct grGimmickAttackSwitchData {
    u8 unk0[0xC];
    float m_onTime; // 0xC, HYPOTHESIS: seconds the switch stays on (0 keeps it on)
#ifdef ST_ADVENTURE2_IMPL
    u8 unk10;
    u8 m_mdlIndex;
    u8 m_collIndex;
    u8 unk13[0x1D];
    stTriggerData m_trigger;
    u8 unk34[0x3C];
#else
    u8 unk10[0x60];
#endif
    soCollisionHitData::Simple m_hit; // 0x70
};

class grAdventureAttackSwitch : public grYakumonoSwitch {
protected:
    float m_coolTime;                       // 0x160, HYPOTHESIS: the switch ignores damage while it is above 0
    grGimmickAttackSwitchData* m_data;      // 0x164
    u8 unk168[0x28];
    u32 unk190[5];                          // 0x190

public:
    grAdventureAttackSwitch(bool* isOn, const char* taskName);
    virtual ~grAdventureAttackSwitch();
    virtual void update(float deltaFrame);
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    virtual void setOn(int isTrigger);
    virtual void setOff(int isTrigger);

    static grAdventureAttackSwitch* create(s16 mdlIndex, bool* isOn, const char* taskName);
};
static_assert(sizeof(grAdventureAttackSwitch) == 0x1A4, "Class is wrong size!");
