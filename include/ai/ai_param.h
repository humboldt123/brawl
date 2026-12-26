#pragma once

#include <ai/ai_mgr.h>
#include <ai/ai_stat.h>
#include <types.h>

class aiAct;

// One attack the AI knows about (entry of the ATKD block); HYPOTHESIS: 0x18 bytes, id first.
struct tag_AI_ATK_DATA {
    u16 m_id;
    char unk2[2];
    u16 m_firstFrame; // 0x04: HYPOTHESIS: first frame the attack can hit (aiStat::update)
    u16 m_lastFrame;  // 0x06: HYPOTHESIS: last frame the attack can hit
    // 0x08-0x17: HYPOTHESIS: the box that the attack covers, from the character's position, x along its facing.
    float m_nearX;    // 0x08
    float m_unkC;     // 0x0C: its far side: the reach of the attack
    float m_bottomY;  // 0x10
    float m_topY;     // 0x14
};

// ATKD block header followed by its entries.
struct tag_AI_ATK_DATA_HED {
    char unk0[4];
    int m_num;
    char unk8[8];
    tag_AI_ATK_DATA m_data[1];

    tag_AI_ATK_DATA* searchAtkData(int id); // HYPOTHESIS: int (the id is compared signed)
};

// Per-character AI parameter block loaded from the AIPD / ATKD data files.
// HYPOTHESIS: only the command bit masks the aiParam::chkCmd* helpers read are named.
struct aiParData {
    char unk0[0x10];
    // 0x10-0xCF: two sets of the working parameters, for rank 100 (0x10) and rank 0 (0x70), blended by
    // aiParam::par_work_update. HYPOTHESIS: names follow the aiParam fields they are blended into.
    float m_hiF10[2];   // 0x10 -> aiParam 0x14
    u8 m_hiB18[8];      // 0x18 -> aiParam 0x44
    float m_hiF20[2];   // 0x20 -> aiParam 0x1C/0x24 (rank >= 40)
    u8 m_hiB28[4];      // 0x28 -> aiParam 0x4C
    float m_hiF2C[2];   // 0x2C -> aiParam 0x28
    u16 m_hiH34[2];     // 0x34 -> aiParam 0x54
    float m_hiF38;      // 0x38 -> aiParam 0x30
    u8 m_hiB3C[4];      // 0x3C -> aiParam 0x50
    float m_hiF40[4];   // 0x40 -> aiParam 0x34/0x3C/0x40, 0x4C -> 0x20 (rank >= 40)
    char unk50[0x1B];
    u8 m_hiB6B[4];      // 0x6B -> aiParam 0x58/0x59/0x5A (rank >= 40)/0x38
    char unk6F[1];
    float m_loF70[2];   // 0x70: the rank 0 values of 0x10-0x6F
    u8 m_loB78[8];      // 0x78
    float m_loF80[2];   // 0x80
    u8 m_loB88[4];      // 0x88
    float m_loF8C[2];   // 0x8C
    u16 m_loH94[2];     // 0x94
    float m_loF98;      // 0x98
    u8 m_loB9C[4];      // 0x9C
    float m_loFA0[4];   // 0xA0
    char unkB0[0x1B];
    u8 m_loBCB[4];      // 0xCB
    char unkCF[1];
    // 0xD0-0x12F: the target_check parameters for rank 100 (0xD0) and rank 0 (0x100).
    u8 m_hiTargetB[8];  // 0xD0 -> aiParam 0x5B
    float m_hiTargetF[2]; // 0xD8 -> aiParam 0x64
    u16 m_hiTargetH[4]; // 0xE0 -> aiParam 0x6C
    u8 m_hiTargetB2[11]; // 0xE8 -> aiParam 0x74
    char unkF3[0xD];
    u8 m_loTargetB[8];  // 0x100
    float m_loTargetF[2]; // 0x108
    u16 m_loTargetH[4]; // 0x110
    u8 m_loTargetB2[11]; // 0x118
    char unk123[0xD];
    u8 m_situationRange[3][2]; // 0x130: first and last situation entry of each aiParam::select_action situation kind
    char unk136[0x2];
    // HYPOTHESIS: the names of 0x138-0x15F and 0x164 follow aiParam::calc_command_param only.
    u8 m_cmdParam[22];  // 0x138: per-command value calc_command_param passes through
    char unk14E[0xA];
    u32 m_randHoldCmds; // 0x158: commands given a random hold time (and usually mode 0)
    u32 m_holdModeCmds; // 0x15C: commands given a random hold time and mode 3
    u32 m_fallCmds;     // 0x160
    u32 m_modeCmds;     // 0x164: commands given mode 3 and a hold time of mode + 7
    u32 m_reviseCmds;   // 0x168
    u32 m_reflectCmds;  // 0x16C
    int m_actList[24];  // 0x170: offset of each action list (tag_AI_PAR_ACT_LIST entries ending with cmd 0) from the start of the block, 0 = none
    char unk1D0[0x10];
    int m_situationList[1]; // 0x1E0: offset of each situation entry from the start of the block; HYPOTHESIS: count unknown
};

// One entry of an action list; HYPOTHESIS: the two weights are blended by CPU level (high at rank 100, low at rank 0).
struct tag_AI_PAR_ACT_LIST {
    u8 m_cmd;        // command number + 1, 0 ends the list
    u8 m_ratioHigh;
    u8 m_ratioLow;
};

// The weight of one action of a situation entry, blended by CPU level: m_ratioHigh at m_rankHigh and above,
// m_ratioLow at m_rankLow and below, linear in between. HYPOTHESIS: names follow getRatio only.
struct tag_AI_PAR_ACT {
    u8 m_ratioHigh; // 0x0
    u8 m_ratioLow;  // 0x1
    u8 m_rankHigh;  // 0x2
    u8 m_rankLow;   // 0x3

    // The weight at CPU level `rank`, pushed towards 100 (or 255) by a positive `adjust` and towards 0 by a
    // negative one, clamped to 0..255.
    u8 getRatio(s8 rank, float adjust);
};

// Jump parameters of one character (HYPOTHESIS: possibly a larger view of aiReferPar).
struct aiJumpPar {
    char unk0[0x1C];
    float m_jumpHigh;    // 0x1C
    float m_jumpHighSp;  // 0x20
    float m_jumpLength;  // 0x24
};

class aiParam {
public:
    enum {
        NumActLists = 24,
    };

    aiParData* m_par;    // 0x00
    char* m_atkData;     // 0x04: ATKD block, NULL if absent
    s8 m_rank;           // 0x08: CPU level, clamped to 0..100
    u32 m_disableCmds;   // 0x0C: commands the AI may not use (bit per command)
    float m_rankRate;    // 0x10: (rank - 20) / 2 clamped to 0..30
    // 0x14-0x7F: the working parameters, each blended between the high-rank and low-rank values of m_par by the rank
    // (par_work_update). HYPOTHESIS: only the reaction delay fields are understood; their names follow damageStart.
    float m_workF14[12]; // 0x14
    u8 m_workB44[4];     // 0x44
    u8 m_reactBase;      // 0x48: frames the CPU waits before reacting to a hit
    u8 m_reactRand;      // 0x49: plus 0..m_reactRand random frames
    u8 m_reactExtra;     // 0x4A: plus this many frames,
    u8 m_reactExtraRate; // 0x4B: with this chance (percent)
    u8 m_workB4C[8];     // 0x4C
    u16 m_workH54[2];    // 0x54
    u8 m_workB58[3];     // 0x58
    // 0x5B-0x7E: how aiInput::target_check scores each candidate target. Each *Rate is the most points one criterion
    // adds, scaled by where the candidate's value falls between the matching low and high bounds.
    // HYPOTHESIS: names follow target_check's use only.
    u8 m_targetNearRate;       // 0x5B: full points at m_targetNearDist or closer, none at m_targetFarDist or further
    u8 m_targetDamageRate;     // 0x5C: a target with more damage (aiStat::m_unkC4) scores higher
    u8 m_targetLowDamageRate;  // 0x5D: a target with less damage scores higher
    u8 m_targetStockRate;      // 0x5E: stock rule: a target with more stocks (aiStat::m_unkD0) scores higher
    u8 m_targetFewStockRate;   // 0x5F: stock rule: a target with fewer stocks scores higher
    u8 m_targetAttackerRate;   // 0x60: added for a target on the team that last hit the CPU
    u8 m_targetOffstageRate;   // 0x61: added for a target with no ground below it
    u8 m_targetRandomRate;     // 0x62: the start score is random in 0..(this + 0.1)
    float m_targetFarDist;     // 0x64
    float m_targetNearDist;    // 0x68
    u16 m_targetDamageLo;      // 0x6C
    u16 m_targetDamageHi;      // 0x6E
    u16 m_targetLowDamageLo;   // 0x70
    u16 m_targetLowDamageHi;   // 0x72
    u8 m_targetStockLo;        // 0x74
    u8 m_targetStockHi;        // 0x75
    u8 m_targetFewStockLo;     // 0x76
    u8 m_targetFewStockHi;     // 0x77
    u8 m_targetHumanRate;      // 0x78: added for a target that is not a CPU (aiMgr::m_chrState 0)
    u8 m_targetTimeLeadRate;   // 0x79: time rule: a target further ahead of the last place (aiStat::m_unkD4) scores higher
    u8 m_targetCoinLeadRate;   // 0x7A: coin rule: the same
    u8 m_targetTimeLeadLo;     // 0x7B
    u8 m_targetTimeLeadHi;     // 0x7C
    u8 m_targetCoinLeadLo;     // 0x7D
    u8 m_targetCoinLeadHi;     // 0x7E

    aiParam();
    // The rank as a 0..1 ratio. HYPOTHESIS: name (aiInput::swingHit).
    float getRankRatio() const { return 0.01f * m_rank; }
    void setRank(int rank, u32 force, int update);
    void par_work_update();
    void init_par(aiParData* par, int kind, char* atkData);
    bool chkCmdRevise(int cmd);
    bool chkCmdFall(int cmd);
    bool chkCmdReflect(int cmd);
    // The input parameters of command `cmd` (see aiParData::m_randHoldCmds); `param` may be NULL.
    // HYPOTHESIS: argument names.
    void calc_command_param(u8* hold, u8* mode, u8* param, int cmd);
    void set_disable_cmd(int cmd);
    // A random action of action list `list` (weighted by the CPU level, disabled commands skipped), 0 = none;
    // fills hold/mode/param like calc_command_param and re-enables all commands.
    // HYPOTHESIS: the last argument is unused.
    u16 get_act_list_id(int list, u8* hold, u8* mode, u8* param, bool unk);
    u16 enum_act_list_id(int list, int n); // HYPOTHESIS: the n-th enabled action of an action list (0 = none)
    // Whether condition `kind` holds for the character and its target. HYPOTHESIS: the parameter types and names (the
    // name comes from the class::method census).
    int chk_situation(u8 kind, aiChrIdx* chr, aiChrIdx* targetIdx);
    int select_situation(int start, int end, aiChrIdx* chr, aiChrIdx* target); // HYPOTHESIS: parameter types from chk_situation's use

    // Picks the next action for the situation. HYPOTHESIS: parameter names and types (aiInput::md_return passes the CPU
    // type's flags m_unk116 and whether the CPU type is 0x1A).
    u32 select_action(int situation, aiChrIdx* chr, aiChrIdx* target, u16 flags, aiAct* act, int unk);

    static bool check_revision(char* data);
    static float get_down_atk_r(aiChrIdx* chr);
    static u8 get_down_atk_f(aiChrIdx* chr);
    static float get_cliff_atk_r(aiChrIdx* chr);
    static u8 get_cliff_atk_f(aiChrIdx* chr);
    static float get_width(aiChrIdx* chr);
    static float get_height(aiChrIdx* chr);
    static float get_air_high(aiChrIdx* chr);
    static float get_air_length(aiChrIdx* chr);
    static float get_jump_high(aiJumpPar* par, aiStat* stat);
    static float get_jump_high_sp(aiJumpPar* par, aiStat* stat);
    static float get_jump_length(aiJumpPar* par, aiStat* stat);
};
static_assert(sizeof(aiParam) == 0x80, "Class is wrong size!");

int get_motnum_chr(ftKind kind); // HYPOTHESIS: int return
