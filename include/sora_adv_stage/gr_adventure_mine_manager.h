#pragma once

#include <gr/gr_yakumono.h>
#include <sora_adv_stage/gr_adventure_block_mng.h>
#include <so/collision/so_collision_hit_part.h>
#include <so/so_array.h>
#include <st/st_trigger.h>
#ifdef GR_UNIT_CLASS_FIRST // BYTES: the unit includes the yakumono classes itself, in the original's order (opt-in)
#include <yk/yk_data.h>
#else
#include <yk/yakumono.h>
#endif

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
// The attack record with the names of grGimmick::AttackData and the member types that the copy in startup shows (words and
// bytes where grGimmick::AttackData has bit-fields), plus one word more (HYPOTHESIS).
struct grMineAttackData {
    float m_damage;
    Vec3f m_offsetPos;
    float m_size;
    int m_vector;
    int m_reactionEffect;
    int m_reactionFix;
    int m_reactionAdd;
    int unk24;
    int m_attribute;
    u8 m_isSetOffOn;
    u8 m_noSetOffThru;
    u8 m_targetSituationAir;
    u8 m_targetSituationGround;
    Vec3f unk30; // slip chance, hit stop frame and hit stop delay of grGimmick::AttackData, copied as one vector
    int m_serialHitFrame;
    int m_soundLevel;
    int m_soundAttribute;
    u8 m_noScale;
    u8 m_shapeType;
    u16 unk4A;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u32 m_nodeIndex;
    int m_power;
    int unk58;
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

// The mine group is a block group (RTTI base list): it keeps the block manager's vtable slots and creates a grAdventureMine per
// model node instead of the blocks.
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
    virtual void dbDispInvalidatedByCameraClippingSphere();
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    virtual void onInflict(const soCollisionLog* collisionLog, u32 unk2, float power);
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
