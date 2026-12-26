#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_vector.h>
#include <so/collision/so_collision_hit_part.h>
#include <so/so_set.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <st/st_trigger.h>
#include <types.h>
#include <yk/yk_data.h>

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<27grAdventureEnemyCreatorData, ...>); the names
// of the members are from their use in this unit and in createGimmickEnemyCreator.
struct grAdventureEnemyCreatorData {
    Vec3f m_hitStartOffset;                    // 0x00
    Vec3f m_hitEndOffset;                      // 0x0C
    float m_hitSize;                           // 0x18
    s8 m_hitShape;                             // 0x1C
    u8 unk1D[7];
    grGimmickMotionPathData m_motionPathData;  // 0x24
    float m_motionRatios[15];                  // 0x2C, one per adventure difficulty level
    Vec2f m_pos;                               // 0x68
    Vec2f m_popOffset;                         // 0x70, where the enemies appear, from the creator
    float m_baseHp;                            // 0x78
    u8 m_mdlIndex;                             // 0x7C
    u8 unk7D[3];
    u32 m_popSE;                               // 0x80
    u32 m_breakSE;                             // 0x84
    int m_popEffect;                           // 0x88
    u8 unk8C[4];
    s16 m_hp;                                  // 0x90, m_baseHp scaled by the difficulty level
    u8 unk92[0xA];
    stTriggerData m_breakTrigger;              // 0x9C, set when the creator breaks
    stTriggerData m_enemyTrigger;              // 0xA0, valid while the creator makes enemies
    stTriggerData m_validTrigger;              // 0xA4
    stTriggerData m_motionTrigger;             // 0xA8
};
static_assert(sizeof(grAdventureEnemyCreatorData) == 0xAC, "Class is wrong size!");

class grAdventureEnemyCreator : public grYakumono {
protected:
    enum State {
        State_Wait = 0,
        State_Start = 1,
        State_Create = 2,
        State_Stop = 3,
        State_Break = 4,
        State_Invalid = 5
    };

    u8 m_state;                           // 0x150
    float m_damageFrame;                  // 0x154, frames left of the damage motion
    float m_breakFrame;                   // 0x158, frames left of the break motion
    s16 m_hp;                             // 0x15C
    grAdventureEnemyCreatorData* m_data;  // 0x160
    clAABBox2D m_area;                    // 0x164, 50 units to each side; the creator works while the camera sees it
    stActTriggerEnemyPop* m_enemyPop;     // 0x174
    soCollisionHitData m_hitData;         // 0x178
    soSet<soCollisionHitData> m_hitSet;   // 0x198
    ykDataGroup m_dataGroup;              // 0x1A0
    ykData m_ykData;                      // 0x1AC

public:
    grAdventureEnemyCreator(const char* taskName)
        : grYakumono(taskName), m_state(State_Wait), m_damageFrame(0.0f), m_breakFrame(0.0f), m_hp(0), m_data(NULL), m_enemyPop(NULL) { }
    virtual ~grAdventureEnemyCreator();
    virtual void update(float deltaFrame);
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void setValid(u32 unk1);
    virtual void setValidAttachedEffect(u32 unk1);
    virtual void setInitializeFlag();
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);

    static grAdventureEnemyCreator* create(s16 mdlIndex, const char* taskName);
};
static_assert(sizeof(grAdventureEnemyCreator) == 0x1B4, "Class is wrong size!");
