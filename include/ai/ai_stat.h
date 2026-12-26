#pragma once

#include <ai/ai_cl_block.h>
#include <ai/ai_ip_buf.h>
#include <ai/ai_mgr.h>
#include <ai/ai_weapon.h>
#include <it/it_create.h>
#include <mt/mt_vector.h>
#include <types.h>

// One CPU character's view of the match (position, speed, floor, transition flags); 0x1C4 bytes, one per aiChrIdx.
// HYPOTHESIS: only the offsets used so far are named, the rest is still unknown.
class aiEnemy;
class aiParam;
class aiAct;
struct aiJumpPar;

namespace aistat {
    enum {
        NumUniqStatus = 0x117, // the common fighter statuses (Fighter::Status::Kind) the table covers
    };
    extern u8 s_uniqStatusTableReady; // set once initUniqStatusTable has run (aiStat's constructor checks it)
    extern u8 s_uniqStatusTable[NumUniqStatus];
    void initUniqStatusTable();
}

class aiStat {
public:
    aiStat();

    aiChrIdx m_chrIdx;       // 0x00: -1 = unused
    u8 m_unk1;               // 0x01
    u8 m_markChecked;        // 0x02: getMarkWeapon has picked m_markWeapon (HYPOTHESIS: cleared every frame)
    s8 m_enableAway;         // 0x03: chkEnableAway cache, -1 = not computed yet
    u8 m_unk4;               // 0x04
    char unk5[3];
    aiWeaponMark* m_markWeapon; // 0x08: getMarkWeapon's pick, the marked weapon that hits soonest (NULL = none)
    aiWeaponMark m_marks[4]; // 0x0C: the weapons this character keeps an eye on (aiWeaponMgr::mark_wpn_update)
    aiInput* m_input;        // 0x4C: the aiInput driving this character (0 for humans)
    u32 m_flags;             // 0x50
    u32 m_transition;        // 0x54: transition bits (chk_transition)
    u32 m_chrStat;           // 0x58: character state bits (chk_chr_stat)
    Vec3f m_pos;             // 0x5C
    Vec3f m_scale;           // 0x68: m_scale.m_x is multiplied by the character width in aiParam::get_width
    Vec3f m_center;          // 0x74: HYPOTHESIS: body centre used for distances
    Vec2f m_speed;           // 0x80
    Vec2f m_accel;           // 0x88
    Vec2f m_sightPos;        // 0x90: HYPOTHESIS: the Dragoon sight's position (aiInput::md_dragoon steers it to the target)
    Vec2f m_sightSpeed;      // 0x98: HYPOTHESIS: the Dragoon sight's speed (md_dragoon's stick output)
    float m_lr;              // 0xA0: facing, +1 right / -1 left
    float m_unkA4;
    s16 m_unkA8;             // 0xA8: HYPOTHESIS: signed (attention_check tests > 0)
    s16 m_hitCount;          // 0xAA: hits taken (aiInput::damageStart counts them; HYPOTHESIS: name)
    int m_chrKind;           // 0xAC
    int m_unkB0;
    int m_status;            // 0xB4: the fighter's status kind (Fighter::Status::Kind)
    int m_unkB8;
    AiClBlock* m_floor;      // 0xBC
    u8 m_unkC0;              // 0xC0
    char unkC1[3];
    float m_unkC4;
    int m_team;              // 0xC8: HYPOTHESIS: team id passed to chk_fl_danger / aiMgr::chkDangerZone
    int m_unkCC;
    int m_unkD0;
    int m_unkD4;
    int m_damageTeam;        // 0xD8: the team number of the last attack that hit this character (soCollisionLog::m_teamNo)
    float m_unkDC;
    u32 m_taskId;            // 0xE0: compared with soCollisionLog::m_taskId to find the attacker
    aiIpBuf m_ipBuf;         // 0xE4: HYPOTHESIS: this character's recent stick/button frames
    int m_unk1A8;            // 0x1A8
    itKind m_haveItemKind;   // 0x1AC: the kind of the item held (soItemManageModule::getHaveItemKind), -1 = none
    int m_unk1B0;            // 0x1B0
    int m_unk1B4;            // 0x1B4
    u8 m_unk1B8;             // 0x1B8
    u8 m_unk1B9;
    u8 m_situation;          // 0x1BA: 1 = ground, 2 = air, 6/7 = special
    u8 m_unk1BB;
    u8 m_unk1BC;
    u8 m_unk1BD;
    char unk1BE[2];
    float m_unk1C0;          // 0x1C0: HYPOTHESIS: the reach of the current attack (its ATKD entry plus 3; 30 when unknown)

    int chk_over_ground(); // HYPOTHESIS: int (the xori result is returned as-is)
    bool chk_stat_gr_free();
    // HYPOTHESIS: on the ground (m_unkC0 == 0) of a floor block with flag 0x4000.
    bool chk_floor_4000() {
        bool on = false;
        if (m_unkC0 == 0 && (m_floor->m_flags & 0x4000)) {
            on = true;
        }
        return on;
    }
    bool chk_stat_air_free();
    bool chk_transition(u32 mask);
    bool chk_chr_stat(u32 mask, int chrKind);
    int chk_over_ground1(aiChrIdx* target);
    u32 chk_over_ground(Vec3f* pos); // HYPOTHESIS: the position is passed straight to aiMgr::get_under_floor
    // Whether action `id` makes no sense now (own state, target, the CPU type's flags). act may be NULL.
    // HYPOTHESIS: the parameter types and names (the name comes from the class::method census); defined in ai_param.cpp.
    int ai_chk_useless_action(aiParam* param, aiChrIdx* targetIdx, int id, u32 flags, aiAct* act);
    bool chk_near_deadarea();
    Vec2f getNearFloorEdge();
    // The marked weapon to react to (one of the records at 0x0C, whose last word holds the predicted frames until
    // contact), or NULL. HYPOTHESIS: the selection rule (only the act_d_air_sway caller is written).
    aiWeaponMark* getMarkWeapon();
    bool chk_stat_fpass();
    bool chk_stat_ffall();
    float get_lr_tgt(aiChrIdx* target);
    void init(int chrIdx, int chrKind, aiInput* input, int unk);
    void change(int chrIdx, int chrKind, aiInput* input, int unk);
    void update_enemy(aiEnemy* enemy, const aiChrIdx* chrIdx);
    // HYPOTHESIS: finds m_floor / m_unkC0 below the object (NULL = from m_pos only).
    void set_floor_info(StageObject* stageObject);
    // HYPOTHESIS: refreshes the character's state for this frame; aiMgr::processBegin passes 1 while the floor blocks
    // are still being prepared and 0 once they are ready.
    void update(int preparing);
    void get_tgt_vector(float scale, Vec3f* out, aiChrIdx* target);
    float get_range(float scale, aiChrIdx* target);
    float get_distance(float scale, aiChrIdx* target);
    float get_range_floor(float scale, Vec3f* pos);
    bool chkEnableAway(aiJumpPar* par); // HYPOTHESIS: the jump parameters handed to aiParam::get_jump_high/length
    bool chkDangerZoneAway();

    float calcArraiveFrameX(float dist);
    float calcArraiveFrameY(float dist);
    float calcArraivePosX(float frame);
    float calcArraivePosY(float frame);
};
static_assert(sizeof(aiStat) == 0x1C4, "Class is wrong size!");

float calc_arraive_f(float dist, float vel, float acc);
