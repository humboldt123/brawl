#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>

class aiInput;
class aiStat;
class aiWeapon;
struct aiChrIdx;
struct ipPadButton;
struct AiClBlock;

// One command of an AI script: a type byte and the size of the command in bytes (the next command follows it).
// HYPOTHESIS: layout from tag_AI_SCRIPT_CMD::if_skip and aiAct::update; types 6/7 open a conditional block (0x16..0x19 add
// further conditions to it), 8 is its else, 9 its end.
struct tag_AI_SCRIPT_CMD {
    u8 m_type;     // 0x0
    u8 m_numArgs;  // 0x1
    u16 m_size;    // 0x2
    u32 m_args[1]; // 0x4: m_numArgs operands: variable indices, or ids for aiAct::get_script_value

    tag_AI_SCRIPT_CMD* if_skip();
};

// One AI script: a header, then its commands and its float variables (both found through offsets from the script).
struct tag_AI_SCRIPT {
    u32 m_id;         // 0x0
    u32 m_cmdOffset;  // 0x4: the first command
    u32 m_varsOffset; // 0x8: the script's own float variables
    u16 m_numVars;    // 0xC: how many of aiAct::m_unk0 the script uses (cleared before it starts)
};

// A pack of AI scripts (a fighter's own pack or the common one): the scripts are found through offsets from the pack.
// HYPOTHESIS: layout from tag_AI_SCRIPT_PACK::get_script only.
struct tag_AI_SCRIPT_PACK {
    u32 unk0;
    u32 m_numScripts;  // 0x4
    char unk8[8];
    u32 m_offsets[1];  // 0x10: m_numScripts offsets of the scripts from the start of the pack

    // HYPOTHESIS: looks in this pack first, then in common; an id with none of the bits 0xFFFF800F set (or one that
    // is not found) is looked up again by its 0x7FF0 bits.
    tag_AI_SCRIPT* get_script(tag_AI_SCRIPT_PACK* common, u32 id);
};

// The CPU's action selector: picks an action id from the loaded AI script and tracks per-action cooldowns.
// HYPOTHESIS: layout recovered from the small accessors only; size from aiInput's allocation.
class aiAct {
public:
    // HYPOTHESIS: action ids; 0x6031.. and 0x6034.. are the command ranges ai_act_id2cmd maps.
    enum actId {};

    // The code run for an action each frame, next to (or instead of) its script.
    typedef void (aiAct::*ActFunc)(Vec2f* stick, ipPadButton* button);

    float m_unk0[24];      // 0x00: the variables of the running script
    tag_AI_SCRIPT_PACK* m_script; // 0x60: loaded AI script data
    tag_AI_SCRIPT* m_unk64;       // 0x64: the script of the running action, NULL = none
    tag_AI_SCRIPT_CMD* m_unk68;   // 0x68: the command to continue from
    tag_AI_SCRIPT_CMD* m_unk6C;   // 0x6C: the first command of the current step
    aiInput* m_input;      // 0x70
    aiStat* m_stat;        // 0x74: the aiStat of the controlled character
    u16 m_id;              // 0x78: action id being run
    u16 m_unk7A;
    u16 m_prevId;          // 0x7C: previous non-zero action id
    u16 m_nextId;          // 0x7E: HYPOTHESIS: the action to run after this one (the act_* handlers store it before ending)
    u8 m_unk80;
    u8 m_unk81;
    u16 m_reflectUse;      // 0x82: chkUseReflector's result: 1 = decided this time, 0x20/0x40 = HYPOTHESIS: the two ways to use it
    float m_unk84;
    Vec2f m_unk88;         // 0x88: HYPOTHESIS: the stick of the last frame
    u8 m_unk90;
    u8 m_unk91;
    u8 m_unk92;
    u8 m_unk93;
    int m_unk94;           // 0x94: HYPOTHESIS: a frame count (act_r_dfjump sets 40)
    float m_unk98;         // 0x98: -1 when reset
    u16 m_reflectDone;     // 0x9C: frames the reflect-done penalty lasts
    float m_reflectRate;   // 0xA0
    float m_defendAirRate; // 0xA4
    int m_step;            // 0xA8: step within the running action (the act_* handlers)
    int m_stepFrame;       // 0xAC: HYPOTHESIS: frames in the current step (act_r_dfjump waits for more than 4)
    ActFunc m_unkB0;       // 0xB0: run before the action's script
    ActFunc m_unkBC;       // 0xBC: run instead of a script when the action has none
    ActFunc m_unkC8;       // 0xC8: run after the action's script
    s16 m_unkD4[4];
    float m_lr;            // 0xDC: 1 when reset; HYPOTHESIS: the way (+1 / -1) to walk to the goal (aiInput::md_hammer)
    // The goal that set_goal_inf records: a position and the floor blocks of the goal and of the way there.
    Vec2f m_goalPos;       // 0xE0
    Vec2f m_goalEdgeL;     // 0xE8: the goal block's walkable ends
    Vec2f m_goalEdgeR;     // 0xF0
    u32 m_goalJointId;     // 0xF8: the goal block's joint (tag_AiClJointList::m_id), 0 = static floor or none
    u32 m_goalUnk48;       // 0xFC: the goal block's AiClBlock::m_unk48
    u32 m_viaJointId;      // 0x100: the same for the block on the way
    u32 m_viaUnk48;        // 0x104
    int m_unk108;
    int m_unk10C;
    float m_unk110;        // 0x110: HYPOTHESIS: 0..1; get_return_goal aims at the point (0.3 + 0.4 * it) of the way from the right end to the left one

    aiAct(aiInput* input, aiStat* stat);
    ~aiAct();
    // Starts action `id` (0 = none) on target (kept when invalid). HYPOTHESIS: next = the action to run after it.
    void act_change(u16 id, aiChrIdx* target, u16 next, u8 unk);
    // HYPOTHESIS: the parameter types; the value of the script operand `id` (see the definition).
    float get_script_value(u32 id, int arg);
    void script_reload(void* script);
    void set_id(u16 id);
    // HYPOTHESIS: a weight bias for action `id` (aiParam::select_action scales the rank ratio by it).
    float getSelActRatioRate(u16 id);
    // The attack action for a request: 0x601x = a ground attack and 0x602x = an air attack of a kind, drawn from the
    // action lists of aiParam (after disabling the commands that make no sense now); other ids are returned as they are.
    // hold/mode/param are filled like aiParam::calc_command_param does and may be NULL.
    u16 get_c_req_id(u16 id, u8* hold, u8* mode, u8* param);
    // Disables the air attacks of request `id` that would miss the target. (The names of the next three functions come from
    // the class::method census.)
    void preChkAirAttackHit(u16 id);
    // Whether the condition of the script command (types 6/7 and 0x16..0x19) holds.
    int if_chk(tag_AI_SCRIPT_CMD* cmd);
    // BYTES: the position comes first (the original loads it before the blocks at every call).
    void set_goal_inf(float x, float y, AiClBlock* goal, AiClBlock* via);
    void setReflectDone();
    void addDefendAirRate(float amount);
    // The point to head back to the stage from (x, y). HYPOTHESIS: the flag's meaning (act passes id == 0x27).
    void get_return_goal(float* x, float* y, int unk);
    // A point to drop to: past the end of the hazardous floor the CPU stands on, or a random point on a safe floor
    // block (on the side away from where the target is heading).
    void get_safe_fall(float* x, float* y);
    // Decides once (until m_reflectUse is cleared) whether to use a reflector against weapon, by character kind and a
    // rank-scaled chance; returns the 0x20/0x40 bits. HYPOTHESIS: the meaning of the bits and of the kinds tested.
    u32 chkUseReflector(aiWeapon* weapon);
    // HYPOTHESIS: unnamed in the map; runs the current action for one frame and writes the stick and buttons.
    void update(Vec2f* stick, ipPadButton* button);
    // HYPOTHESIS: the act_* handlers take the stick and buttons to write, like aiInput's md_* handlers.
    // The fall-through jump down (the name from the map): drop through the floor, then steer to the get_safe_fall point.
    void act_r_dfjump(Vec2f* stick, ipPadButton* button);
    // After a meteor smash (the name from the map): ends action 0x10A0 once the target is in situation 4 or 6;
    // otherwise, when another opponent is within 30 of the CPU, switches aiInput to mode 1 on that one.
    void act_a_meteo_aft(Vec2f* stick, ipPadButton* button);
    // Falling back to the stage (helpless or with jumps left): steer to the get_safe_fall point, use up the jumps and the
    // special below the hazardous floor, or air-dodge a target nearby. HYPOTHESIS: the meaning of the steps.
    void act_r_fall(Vec2f* stick, ipPadButton* button);
    // A jump after a shot (the name from the map): from rank 55, for an airborne CPU that has fired (aiInput
    // m_unk116 bits 1-2), presses special towards the nearest floor edge. HYPOTHESIS: the meaning of the tests.
    void act_r_jump_aft_shot(Vec2f* stick, ipPadButton* button);
    // Breaking a wall (the name from the map): face the target, or away from it when a wall blocks that side, walk
    // into the wall, then attack and pick the next action. HYPOTHESIS: the meaning of the tests.
    void act_a_brk_wall(Vec2f* stick, ipPadButton* button);
    // Sheik's forward throw on the ground (the name from the map): holds special while grounded (ranks below 50 may
    // give up), then either wiggles the stick at and around the target or circles it (step 10). HYPOTHESIS: the
    // meaning of the steps.
    void act_c_g_blow_f_sheik(Vec2f* stick, ipPadButton* button);
    // Strolling (the name from the map): walk towards a random point of the floor (m_unk0[0], a fraction of its
    // width) for a while (m_unk0[1] frames, rank-scaled), slower in some WarioWare microgames; ends early when an
    // opponent comes near. On Corneria it may instead jump off to the left (step 10). HYPOTHESIS: the meaning of the
    // tests and of m_unk0[0]/[1].
    void act_m_stroll(Vec2f* stick, ipPadButton* button);
    // Swaying in the air (the name from the map): against the marked weapon (aiStat::getMarkWeapon) about to hit,
    // reflect it (special) when chkUseReflector agrees, else air-dodge (guard); near an opponent, maybe air-dodge.
    // HYPOTHESIS: the meaning of the steps and of the character kinds tested.
    void act_d_air_sway(Vec2f* stick, ipPadButton* button);
    // Waiting in ambush (the name from the map) for a target that is down (status 0x53) or on a ledge (0x74/0x75):
    // keep a rank-scaled distance (m_unk0[0], aiParam's down/cliff attack range), back off when too close, then
    // attack as it gets up or acts (aiParam's down/cliff attack frames) or give up after m_unk0[2] frames.
    // HYPOTHESIS: the meaning of the steps, of m_unk0[0..2] and of the statuses tested.
    void act_a_ambush(Vec2f* stick, ipPadButton* button);
    // Rolling (the name from the map) while m_stat->m_flags bit 0x20 is set: head for the target (or for the
    // get_safe_fall point), turning back before floor ends, and press the button of the character kind when the
    // roll's time is up (m_unk0[0] = distance kept from floor ends, m_unk0[1] = frames before turning back,
    // m_unk0[2] = frames between specials, m_unk0[3] = going for the safe point). HYPOTHESIS: the meaning of the
    // steps, of m_unk0[0..3] and of the character kinds tested.
    void act_a_goro(Vec2f* stick, ipPadButton* button);
    // Waiting (the names from the map): a random frame count (m_unkD4[0]) before the action ends; the d_ variant adds a rank-like
    // bonus by the action id. HYPOTHESIS: the meaning of the counts.
    void act_m_wait_init();
    void act_m_wait(Vec2f* stick, ipPadButton* button);
    void act_d_wait_init();
    void act_d_wait(Vec2f* stick, ipPadButton* button);
};
static_assert(sizeof(aiAct) == 0x114, "Class is wrong size!");

int ai_act_id2cmd(aiAct::actId id);
