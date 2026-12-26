#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The sequence of a Special Brawl.
class sqSpMelee : public gfSequence {
public:
    // What setNext does next.
    // HYPOTHESIS: the names follow the scene that each step starts.
    enum Step {
        Step_Init = 0,
        Step_LoadMemory = 1,        // changes the memory layout, then goes on with m_nextStep
        Step_LoadMemoryEnd = 2,
        Step_SelCharLoad = 3,
        Step_SelChar = 4,
        Step_SelCharEnd = 5,
        Step_SelStage = 6,
        Step_SelStageEnd = 7,
        Step_MeleeLoad = 8,
        Step_Melee = 9,
        Step_MeleeEnd = 10,
        Step_ResultLoad = 11,
        Step_Result = 12,
        Step_ResultEnd = 13,
        Step_PrizeCheck = 14,
        Step_Return = 15,           // comes back from the prize check
        Step_Menu = 16,
        Step_End = 17,
    };

    // HYPOTHESIS: the names of the members.
    s32 m_step;                 // 0x08
    s32 m_nextStep;             // 0x0C the step after the memory layout changed
    u8 m_nextLayout;            // 0x10 the memory layout of that step
    u8 m_isRuleSaved;           // 0x11 the two members below hold the rule of the player
    u8 m_savedRule;             // 0x12 a stamina match clears both on the select screens
    u8 m_savedTimeMinutes;      // 0x13

    static sqSpMelee* create();
    sqSpMelee(const char* name) : gfSequence(name), m_step(Step_Init) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();

    void setupSpMelee(u32 stageKind);
    void resetSpMelee();

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqSpMelee) == 0x14, "Class is wrong size!");
