#pragma once

#include <ai/ai_mgr.h>
#include <ai/ai_param.h>
#include <ip/ip_human.h>
#include <sr/sr_common.h>
#include <types.h>

class aiAct;

// The stick range in pad units and the dead zone of a normalized stick (main DOL constants). HYPOTHESIS: names.
extern const float g_ipStickRange;
extern const float g_ipStickDeadZone;

void aiNormalizeStick(Vec2f* stick);

// One row of the AI system parameter table, indexed by CPU type (HYPOTHESIS layout).
struct aiCpuTypePar {
    u16 m_unk0;
    u8 m_unk2;
    u8 pad3;
};

struct aiSystemPar {
    float m_unk0;          // 0x00: HYPOTHESIS: how near (times the character scale) the sub-character waits by its parent
    float m_followDist;    // 0x04: HYPOTHESIS: how far (times the character scale) a partner may get before md_defend follows it
    float m_unk8;          // 0x08: HYPOTHESIS: the gap the sub-character keeps behind its parent
    char unkC[0x11];
    // BYTES: read as lbz then extsb into the argument register (an unsigned byte converted to s8 at the use); an s8
    // member loads straight into the argument register.
    u8 m_childRank;        // 0x1D: the rank a sub-character (Nana) controller starts with (HYPOTHESIS)
    s8 m_unk1E;            // 0x1E: HYPOTHESIS: half the frames before a waiting sub-character starts to follow
    s8 m_unk1F;            // 0x1F: HYPOTHESIS: how many frames the sub-character's copy of the input lags behind
    aiCpuTypePar m_cpuType[25];
};

// The CPU controller of one fighter slot: it fills in an IpHuman-style input each frame from the AI's chosen mode.
// HYPOTHESIS: layout recovered from the constructor, reset and a few small accessors only.
class aiInput : public IpHuman {
public:
    int m_unk2C;           // 0x2C
    int m_ftKind;          // 0x30: fighter kind whose AI script is loaded
    aiInput* m_child;      // 0x34: the sub-character (Nana) controller of this controller
    void* m_pacData;       // 0x38: loaded AI pac, freed when owned (flag 0x40)
    u16 m_flags;           // 0x3C: 0x8000 = enabled, 0x40 = m_pacData is owned
    u8 m_unk3E;
    u8 m_unk3F;
    u8 m_swingState;       // 0x40
    aiChrIdx m_swingChr;   // 0x41
    aiChrIdx m_chrIdx;     // 0x42
    aiChrIdx m_unk43;      // 0x43
    aiAct* m_act;          // 0x44
    int m_md;              // 0x48: current mode (md_* index)
    int m_mdPrev;          // 0x4C: the mode before the current one (change_md)
    int m_step;            // 0x50: step within the current mode (md_swim)
    int m_stepFrame;       // 0x54: HYPOTHESIS: frames spent in the current step (md_swim gives up after a while)
    s16 m_unk58;           // 0x58: HYPOTHESIS: a signed frame count (act_m_stroll stores -90)
    s16 m_reactWait;       // 0x5A: frames left before the CPU reacts after being hit (damageStart)
    s16 m_unk5C;
    s16 m_unk5E;
    s8 m_unk60;
    s8 m_unk61;
    u8 m_unk62;
    s8 m_unk63;
    s8 m_finalWait;        // 0x64: frames before final_check looks again (HYPOTHESIS: name)
    s8 m_unk65;
    s8 m_unk66;
    s8 m_unk67;
    u16 m_unk68;
    s16 m_unk6A;          // 0x6A: HYPOTHESIS: frames for which change_md keeps the mode it chose last (m_unk6C)
    int m_unk6C;
    int m_unk70;
    s8 m_unk74;
    u8 m_unk75;
    u8 m_unk76;
    u8 m_unk77;
    float m_unk78;
    float m_unk7C;
    float m_unk80;
    int m_unk84;
    s16 m_unk88;
    s16 m_unk8A;
    float m_stickBiasX;    // 0x8C: added to the stick x by keepOnFloor (HYPOTHESIS)
    aiParam m_par;         // 0x90
    aiChrIdx m_target;     // 0x110: the character slot (aiChrIdx) the CPU is after; its own slot = none (HYPOTHESIS)
    u8 m_unk111;
    u8 m_unk112;
    u8 m_cpuType;          // 0x113
    s8 m_unk114;
    u8 unk115;
    u16 m_unk116;
    float m_unk118;        // 0x118

    // HYPOTHESIS: the parameter names follow how the constructor uses them; parent is the main character's controller
    // when this one controls the sub-character (Nana).
    aiInput(u32 contNo, int unk2C, int player, int ftKind, int state, aiInput* parent, Heaps::HeapType heap);
    virtual ~aiInput();
    virtual void update();
    virtual Vec2f getStickMain() const;
    virtual Vec2f getStickSub() const;
    virtual ipPadButton getButton() const;
    virtual ipPadTrigger getTrigger() const;
    virtual s32 getContNo() const;

    // Loads a fighter's AI pac: the parameter part goes to m_par and the script part to m_act. owned = the controller frees
    // the data when it is replaced; check = verify the parameter revision first.
    // HYPOTHESIS: parameter names follow how the function uses them (callers pass the archive from the fighter data provider).
    void pacRegist(void* data, int size, int owned, int check);
    void reset();
    void change_md(int mode, void* target, u16 act, int unk2);
    void changeFtKind(int ftKind);
    void setCpuType(int cpuType);
    void setEnable(u32 enable);
    void swingChkReset(int force);
    void swingChkSet(int hit);
    s8 get_fix_target(float* distance);
    // HYPOTHESIS: returns the slot of the nearest target (its own slot when there is none) and its distance; the meaning
    // of the int is not known yet.
    s8 get_near_target(float* distance, int unk);
    // HYPOTHESIS: picks a new target (m_target) when the current one is not valid; the return type is not known.
    void target_check();
    // HYPOTHESIS: parameter names; frames <= 0 = pick the reaction delay at random from the AI parameters.
    void damageStart(soDamage* damage, s16 frames, int unk);
    // HYPOTHESIS: target = the character that was hit by this CPU's attack.
    void swingHit(aiChrIdx* target, soDamage* damage);
    void keepOnFloor(Vec2f* stick, int* unk, float frames, float margin, float maxBias);
    void auto_passfall(Vec2f* stick, ipPadButton* button);
    int attention_check(Vec2f* stick, ipPadButton* button);
    int snake_c4_check(Vec2f* stick, ipPadButton* button);
    int danger_check(Vec2f* stick, ipPadButton* button);
    int final_check(Vec2f* stick, ipPadButton* button);
    int md_attack(Vec2f* stick, ipPadButton* button);
    int md_defend(Vec2f* stick, ipPadButton* button);
    // The dizzy mode: the stick is spun around (faster at a higher rank). HYPOTHESIS: the md_* handlers all take the stick
    // and the button word they fill in and return 1 when they ran; button is not used here.
    // Recovering to the stage: after a few frames over the edge, jump back (action 0x2050) when there is no ground below
    // or the character is too low; with no action running, pick one. HYPOTHESIS: action meanings from the map names.
    int md_return(Vec2f* stick, ipPadButton* button);
    int md_catch(Vec2f* stick, ipPadButton* button);
    int md_swim(Vec2f* stick, ipPadButton* button);
    int md_ladder(Vec2f* stick, ipPadButton* button);
    // BYTES: update calls it; with -ipa file MWCC inlines it otherwise.
    int md_piyo(Vec2f* stick, ipPadButton* button) __attribute__((never_inline));
    int md_glide(Vec2f* stick, ipPadButton* button);
    int md_relax(Vec2f* stick, ipPadButton* button);
    int md_slide(Vec2f* stick, ipPadButton* button);
    int md_dragoon(Vec2f* stick, ipPadButton* button);
    int md_final(Vec2f* stick, ipPadButton* button);
    int md_hammer(Vec2f* stick, ipPadButton* button);
    // The chase mode: walk (or jump) towards the target's floor (mode 11: the floor of the item m_unk84 is after).
    int md_chase(Vec2f* stick, ipPadButton* button);
    // HYPOTHESIS: the parameter types; via = the next floor block on the way, the int is not known yet.
    void md_chase_sub_init(AiClBlock* via, int unk);
    int md_chase_sub(Vec2f* stick, ipPadButton* button);
    // HYPOTHESIS: unnamed in the map; update runs these for mode 4 (following), modes 5, 7 and 0x16 (moving to a floor block)
    // and modes 0xC and 0xD, like the md_* handlers above.
    int md_down(Vec2f* stick, ipPadButton* button);
    int md_away(Vec2f* stick, ipPadButton* button);
    int md_drop_get(Vec2f* stick, ipPadButton* button);
    int md_item_shoot(Vec2f* stick, ipPadButton* button);
    // HYPOTHESIS: unnamed in the map; the frame of a sub-character (Nana): update hands it the parent's delayed stick and
    // buttons, the parent's slot and the parent's flick-jump bit.
    void child_update(Vec2f stick, u32 button, const aiChrIdx* parentIdx, int flickJump);
};
