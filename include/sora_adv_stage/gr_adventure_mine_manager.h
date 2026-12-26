#pragma once

#include <gr/gr_yakumono.h>
#include <so/collision/so_collision_hit_part.h>
#include <so/so_array.h>
#include <sora_adv_stage/gr_adventure_block_mng.h>
#include <st/st_trigger.h>
#include <yk/yakumono.h>

class grAdventureMine;

// HYPOTHESIS: the full hit sphere record (soCollisionHitData) with its flag word, which the YK_STAGE_FULL shadow of the hit
// header does not describe.
struct grMineHitData {
    Vec3f m_startOffsetPos;
    Vec3f m_endOffsetPos;
    float m_size;
    unsigned int m_nodeIndex : 9;
    unsigned int m_part : 2;
    unsigned int m_height : 2;
    unsigned int m_0x1c_3 : 2;
    unsigned int m_shapeType : 1;
    unsigned int m_0x1c_1 : 16;
};
static_assert(sizeof(grMineHitData) == 32, "Class is wrong size!");

// HYPOTHESIS: the gimmick record of the mine group. The first 0x5C bytes are the attack data of every mine, the rest are
// the hit sphere that follows the mine and the trigger of the group (offsets are the bytes startup reads).
// HYPOTHESIS: the member types of grGimmick::AttackData as startup copies them: the word at 0x24 and the last words are
// moved as words, the three hit stop values as one record and the four bytes at 0x4C one by one; one word follows the data.
struct grMineAttackData {
    float m_damage;           // 0x00
    Vec3f m_offsetPos;        // 0x04
    float m_size;             // 0x10
    int m_vector;             // 0x14
    int m_reactionEffect;     // 0x18
    int m_reactionFix;        // 0x1C
    int m_reactionAdd;        // 0x20
    u32 unk24;                // 0x24
    u32 m_attribute;          // 0x28
    bool m_isSetOffOn;        // 0x2C
    bool m_noSetOffThru;      // 0x2D
    bool m_targetSituationAir;    // 0x2E
    bool m_targetSituationGround; // 0x2F
    struct {
        u32 m_slipChance;     // 0x30
        float m_hitStopFrame; // 0x34
        float m_hitStopDelay; // 0x38
    } m_hitStop;
    u32 m_serialHitFrame;     // 0x3C
    u32 m_soundLevel;         // 0x40
    u32 m_soundAttribute;     // 0x44
    bool m_noScale;           // 0x48
    u8 m_shapeType;           // 0x49
    u16 unk4A;                // 0x4A
    u8 unk4C;                 // 0x4C
    u8 unk4D;                 // 0x4D
    u8 unk4E;                 // 0x4E
    u8 unk4F;                 // 0x4F
    u32 m_nodeIndex;          // 0x50
    int m_power;              // 0x54, m_damage scaled by the adventure level
    u32 unk58;                // 0x58
};
static_assert(sizeof(grMineAttackData) == 0x5C, "Class is wrong size!");

struct grGimmickMineData {
    grMineAttackData m_attackData;      // 0x00
    Vec3f m_hitStartOffset;             // 0x5C
    Vec3f m_hitEndOffset;               // 0x68
    float m_hitSize;                    // 0x74
    s8 m_hitShape;                      // 0x78
    u8 unk79[3];
    int m_teamId;                       // 0x7C, startup stores 0x12
    stTriggerData m_trigger;            // 0x80
    u8 m_mineMdlIndex;                  // 0x84
    u8 m_mdlIndex;                      // 0x85 HYPOTHESIS: read by stAdventure2's createGimmickMine
    u16 m_mineParam;                    // 0x86
    float unk88;
};

// The mine group of the Subspace stages: a block group (the vtable keeps the block manager's build and break functions)
// whose blocks are mines.
class grAdventureMineManager : public grAdventureBlockMng {
public:
    grAdventureMine* unk174[13];
    u8 unk1A8;
    grGimmickMineData* unk1AC;
    grMineHitData m_hits[13];             // 0x1B0
    soSet<grMineHitData> m_hitSets[13]; // 0x350
    ykDataGroup m_dataGroups[13];        // 0x3B8
    ykData m_ykData;                     // 0x454

    grAdventureMineManager(const char* taskName) : grAdventureBlockMng(0, taskName), unk1A8(0), unk1AC(NULL) { }

    static grAdventureMineManager* create(s16 mdlIndex, const char* taskName);

    virtual void update(float deltaFrame);
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void invalidatedByCameraClipping();
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    virtual void onInflict(const soCollisionLog* collisionLog, u32 unk2, float power);
    virtual void dbDispInvalidatedByCameraClippingSphere();
    virtual bool isEnableAttackPersonAttacked(u32 unk1, u32 unk2, u32 unk3);
    virtual void createInvalidCameraClippingSphere();
    void chSympatheticDetonation();
    void chWarning();
    void frowExplosion(const int& index, float deltaFrame);
    void frowExploding(const int& index, float deltaFrame);
    void frowStandby(const int& index, float deltaFrame);
    void frowEnding(const int& index, float deltaFrame);
};

static_assert(sizeof(grAdventureMineManager) == 0x45C, "Class is wrong size!");
