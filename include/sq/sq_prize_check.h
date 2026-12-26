#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The sequence between the modes of the game: starts the fight against a new challenger, shows the challenges that were
// cleared and the prizes that were won, then goes on with the sequence of the mode.
class sqPrizeCheck : public gfSequence {
public:
    // What setNext does next.
    // HYPOTHESIS: the names follow the scene that each step starts.
    enum Step {
        Step_Init = 0,
        Step_LoadMemory = 1,        // changes the memory layout, then goes on with m_nextStep
        Step_LoadMemoryEnd = 2,
        Step_CheckChallenger = 3,
        Step_Challenger = 4,
        Step_CheckClearGetter = 6,
        Step_ClearGetterLoad = 7,
        Step_ClearGetter = 8,
        Step_ClearGetterEnd = 9,
        Step_CheckPrize = 10,
        Step_PrizeLoad = 11,
        Step_Prize = 12,
        Step_PrizeEnd = 13,
        Step_NextSequence = 14,
        Step_End = 15,
    };

    // What the sequence is started with: the mode it comes from. A mode that found a new challenger has its own value.
    enum StartKind {
        Start_VsMeleeChallenger = 0,
        Start_VsMelee = 1,
        Start_SpMeleeChallenger = 2,
        Start_SpMelee = 3,
        Start_SimpleChallenger = 6,
        Start_Simple = 7,
        Start_Allstar = 9,
        Start_KumiteChallenger = 11,
        Start_Kumite = 12,
        Start_BossChallenger = 14,
        Start_Boss = 15,
    };

    // HYPOTHESIS: the names of the members.
    s32 m_step;             // 0x08
    s32 m_nextStep;         // 0x0C the step after the memory layout changed
    u8 m_nextLayout;        // 0x10 the memory layout of that step
    u8 _11[0x3];
    u32 m_mode;             // 0x14 the mode the sequence comes from
    u32 m_startParam;       // 0x18 StartKind
    u8 _1C[0x4];

    static sqPrizeCheck* create();
    sqPrizeCheck(const char* name) : gfSequence(name), m_step(Step_Init) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();

    bool checkPrizeInfo();
    bool checkModeMeleeClear();
    void clearModeMelee();

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqPrizeCheck) == 0x20, "Class is wrong size!");
