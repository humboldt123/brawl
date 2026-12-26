#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <st/st_trigger.h>
#include <types.h>
#ifdef GR_ADVENTURE_ENEMY_CREATOR_IMPL
#include <mt/mt_vector.h>
#include <so/so_set.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <yk/yk_data.h>
#endif

// HYPOTHESIS: The type name is from the sora_adv_stage map (createGimmickFunc<27grAdventureEnemyCreatorData, ...>).
#ifdef GR_ADVENTURE_ENEMY_CREATOR_IMPL
// Opt-in (gr_adventure_enemy_creator.cpp): the fields that the creator reads. st_adventure2 has its own view of the
// record (st_adventure2_gimmick_data.h).
struct grAdventureEnemyCreatorData {
    Vec3f m_hitStartOffset;                   // 0x0
    Vec3f m_hitEndOffset;                     // 0xC
    float m_hitSize;                          // 0x18
    s8 m_hitShape;                            // 0x1C
    u8 unk1D[0x7];
    grGimmickMotionPathData m_motionPathData; // 0x24
    float m_motionRatios[15];                 // 0x2C, one per difficulty level
    Vec2f m_pos;                              // 0x68
    Vec2f m_enemyOffset;                      // 0x70, where the enemies appear relative to the creator
    float m_baseCount;                        // 0x78
    u8 m_mdlIndex;                            // 0x7C
    u8 unk7D[0x3];
    int m_soundId0;                           // 0x80
    int m_soundId1;                           // 0x84
    int m_effectId0;                          // 0x88
    u8 unk8C[0x4];
    s16 m_scaledCount;                        // 0x90, the durability
    u8 unk92[0xA];
    stTriggerData unk9C;                      // 0x9C, set when the creator breaks
    union {
        stTriggerData unkA0;                  // 0xA0, the enemy generator
        struct {
            u16 _A0;
            u8 unkA2;                         // 0xA2, bit 0 is unkA0.m_isValid
        };
    };
    stTriggerData m_validTrigger;             // 0xA4
    stTriggerData m_motionTrigger;            // 0xA8
};
#else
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
#endif

class grAdventureEnemyCreator : public grYakumono {
protected:
    u8 m_state;                           // 0x150, HYPOTHESIS, 5 while invalid
    float unk154;                         // 0x154
    float unk158;                         // 0x158
#ifdef GR_ADVENTURE_ENEMY_CREATOR_IMPL
    s16 unk15C;                           // 0x15C, the durability that onDamage lowers
#else
    u16 unk15C;                           // 0x15C
#endif
    grAdventureEnemyCreatorData* m_data;  // 0x160
#ifdef GR_ADVENTURE_ENEMY_CREATOR_IMPL
    Rect2D unk164;                        // 0x164, the enemies are only created while the camera sees it
    stActTriggerEnemyPop* unk174;         // 0x174
    soCollisionHitData m_hitData;         // 0x178
    soSet<soCollisionHitData> m_hitSet;   // 0x198
    ykDataGroup m_dataGroup;              // 0x1A0
    ykData m_ykData;                      // 0x1AC
#else
    u8 unk164[0x10];
    stTrigger* unk174;                    // 0x174
    u8 unk178[0x28];
    u32 unk1A0[5];                        // 0x1A0
#endif

public:
#ifdef GR_ADVENTURE_ENEMY_CREATOR_IMPL
    grAdventureEnemyCreator(const char* taskName)
        : grYakumono(taskName), m_state(0), unk154(0.0f), unk158(0.0f), unk15C(0), m_data(NULL), unk174(NULL) { }
#else
    grAdventureEnemyCreator(const char* taskName) : grYakumono(taskName) {
        m_state = 0;
        unk154 = 0.0f;
        unk158 = 0.0f;
        unk15C = 0;
        m_data = NULL;
        unk174 = NULL;
        unk1A0[0] = 0;
        unk1A0[1] = 0;
        unk1A0[2] = 0;
        unk1A0[3] = 0;
        unk1A0[4] = 0;
    }
#endif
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
