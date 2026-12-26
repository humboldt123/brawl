#pragma once

// The data records of the adventure sound, sound area and enemy pop triggers and the trigger callbacks that read them.
// stAdventure2::entryGimmick creates the callbacks from these records; st_trigger_actor_sound.cpp,
// st_trigger_actor_area_sound.cpp and st_trigger_actor_enemy.cpp define them.

#include <mt/mt_vector.h>
#include <snd/snd_3d_generator.h>
#include <st/st_trigger.h>
#include <types.h>

class Ground;
class gfArchive;
class grGimmickMotionPath;
struct stDataContainerData;

// HYPOTHESIS: one sound record of a sound trigger (0x50 bytes): the sound id, whether it follows the camera, its offset,
// the name of the node the sound is attached to and the trigger that starts it (entryGimmick reads it at 0x3C).
struct stTriggerSoundData {
    SndID m_sndId;
    u8 m_unk4;
    u8 m_unk5;
    u8 m_followCamera;
    char _7[9];
    Vec3f m_offset;
    char m_nodeName[0x20];    // 0x1C, HYPOTHESIS: the length ends where the trigger starts
    stTriggerData m_trigger;  // 0x3C
    char _40[0x10];
};
static_assert(sizeof(stTriggerSoundData) == 0x50, "Class is wrong size!");

// HYPOTHESIS: the data record of a sound area trigger (the sound id, the rectangle the sound is heard in and the timings in
// frames); the fields are named by how the trigger callback uses them.
struct stTriggerSoundAreaData {
    SndID m_sndId;
    float m_posX;
    float m_posY;
    float m_halfWidth;
    float m_halfHeight;
    u16 m_beginDelay;
    u16 m_playDuration;
    u16 m_startOption;
    u16 m_stopOption;
    stTriggerData m_trigger;  // 0x1C
    u16 m_repeatDelay;
    u8 m_unk22;
};

// HYPOTHESIS: the data record of the enemy pop trigger (BrawlCrate enemy pop node), only the fields the functions use.
struct stActTriggerEnemyPopData {
    union {
        u32 unk0[2];
        u8 _0[8];
    };
    u16 m_bossParamIndex;     // 0x8: 0xFFFF none
    u16 m_spawnParamIndex;    // 0xA: 0xFFFF none
    u16 unkC;
    u16 unkE;
    u32 unk10[2];
    u32 unk18;
    u16 m_emKindId;
    u16 unk1E;
    u32 unk20;
    u32 unk24;
    float unk28[3];
    float unk34;
    Rect2D unk38;
    float m_probability;      // 0x48
    float unk4C;
    float unk50;
    u32 unk54;
    float unk58;
    float unk5C;
    float unk60;
    u8 unk64;
    u8 m_unk65;               // 0x65
    u8 m_slotNum;             // 0x66
    u8 unk67;
    u8 unk68;
    u8 m_unk69;               // 0x69
    u8 unk6A;
    u8 unk6B;
    u32 unk6C;
    u32 unk70;
    u8 unk74;
    bool m_isEdge;            // 0x75: the trigger fires once on its edge
    u8 unk76;
    u8 unk77;
    u32 unk78;
    stTriggerData m_trigger;  // 0x7C
    stTriggerData unk80;
};
static_assert(sizeof(stActTriggerEnemyPopData) == 0x84, "Class is wrong size!");

// The play state of one sound of the trigger.
struct stSoundInfo {
    u8 m_isPlaying;
    char _1[3];
    SndID m_sndId;
    int m_handle;
    int m_state;
    float m_timer;
    Vec3f m_pos;

    stSoundInfo() { }
};
static_assert(sizeof(stSoundInfo) == 0x20, "Class is wrong size!");

// HYPOTHESIS: unk8 is initialized by a non-virtual base, before the derived vtable store.
// BYTES: the class below is a private base of stActTriggerSound and stActTriggerAreaSound: MWCC leaves private bases out
// of the RTTI base list, and the original's lists hold only stTriggerCB and gfCallBack.
class stActTriggerSoundKind {
public:
    u32 unk8;

    stActTriggerSoundKind() : unk8(0xb) { }
    explicit stActTriggerSoundKind(u32 kind) : unk8(kind) { }
};

// A trigger that starts its sounds one after another and keeps their positions up to date.
class stActTriggerSound : public stTriggerCB, private stActTriggerSoundKind {
public:
    u32 m_count;
    stSoundInfo* m_infos;
    stTriggerSoundData* m_data;
    int m_param;
    int m_playCount;
    Ground* m_ground;
    bool m_active;
    snd3DGenerator* m_snd;

    stActTriggerSound(stTriggerSoundData* data, int param);
    virtual ~stActTriggerSound();
    virtual void userProc();
    virtual void updateBegin();
    virtual void updateEnd();
    void updatePos(int index);
    int findFreeInfo() {
        for (u32 i = 0; i < m_count; i++) {
            if (m_infos[i].m_isPlaying == 0) {
                return i;
            }
        }
        return -1;
    }
};

// A sound that plays while the listener (the camera) is inside the rectangle of the trigger area.
class stActTriggerAreaSound : public stTriggerCB, private stActTriggerSoundKind {
public:
    stTriggerSoundAreaData* m_data;
    snd3DGenerator m_snd;
    u8 m_state;
    float m_timer;
    int m_handle;
    bool m_inArea;

    stActTriggerAreaSound(stTriggerSoundAreaData* data);
    virtual ~stActTriggerAreaSound();
    virtual void userProc();
    virtual void updateEnd();
    void getSoundActorPosition(Vec3f* out);
    void playSound();
    void stopSound();
};

// One enemy slot of the pop trigger.
// HYPOTHESIS: names; the offsets are from the pop trigger's functions.
struct stActTriggerEnemyPopSlot {
    bool m_isUsed; // 0x0
    u8 unk1;
    u8 unk2;
    u8 unk3;
    class Enemy* unk4;
    s32 m_enemyId; // 0x8
    u32 m_state;   // 0xC, 5: the enemy has been removed
    float unk10;
    float unk14;
    float unk18;
};
static_assert(sizeof(stActTriggerEnemyPopSlot) == 0x1C, "Class is wrong size!");

// HYPOTHESIS: the same non-virtual kind base as the sound triggers (9 for enemies).
class stActTriggerEnemyPop : public stTriggerCB, private stActTriggerSoundKind {
public:
    stActTriggerEnemyPopData unkC;
    stActTriggerEnemyPopData* m_data;   // 0x90
    stActTriggerEnemyPopSlot* m_slots;  // 0x94
    grGimmickMotionPath* m_motionPath;  // 0x98
    stTrigger* unk9C;
    stDataContainerData* unkA0[2];
    float unkA8;
    s32 m_createdNum;                   // 0xAC
    u8 unkB0;
    u8 unkB1;
    u8 unkB2;
    s32 m_effectSlot;                   // 0xB4

    // HYPOTHESIS: the last argument holds the boss and spawn parameter records (EPBM, EPSP).
    stActTriggerEnemyPop(stActTriggerEnemyPopData* data, stTrigger* trigger, gfArchive* archive, stDataContainerData** params);
    virtual ~stActTriggerEnemyPop();
    virtual void userProc();
    virtual void updateEnd();
    virtual void updateBegin();
    void deleteEnemyClipping(stActTriggerEnemyPopSlot* slot);
    int createEnemy(int slot, int param);
    void updateCallBack(u32 createId, u32 message);
    bool isEnemyCreateBlank(u16 id);
    int enemyCreateMessage(u16 id, int param);
    bool isEnemyCreate();
    void setCreateEnemyEffect(stActTriggerEnemyPopSlot* slot);

    inline int searchBlankSlot(stActTriggerEnemyPopData* data);
    inline int searchSlot(u32 createId);
};
