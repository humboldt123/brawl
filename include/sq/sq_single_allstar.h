#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqSingleAllstar : public gfSequence {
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
        Step_StageSetup = 6,
        Step_Stage = 7,
        Step_StageEnd = 8,
        Step_Result = 9,
        Step_ResultEnd = 10,
        Step_Gameover = 11,
        Step_GameoverEnd = 12,
        Step_RestingPlaceSetup = 13,
        Step_RestingPlace = 14,
        Step_RestingPlaceEnd = 15,
        Step_FigureGetDemo = 16,
        Step_FigureGetDemoEnd = 17,
        Step_CharacterRoll = 18,
        Step_CharacterRollEnd = 19,
        Step_Ending = 20,
        Step_EndingEnd = 21,
        Step_PrizeCheck = 22,
        Step_Return = 23,           // comes back from the prize check
        Step_Menu = 24,
        Step_End = 25,
    };

    // HYPOTHESIS: the names of the members.
    s32 m_step;                     // 0x08
    s32 m_nextStep;                 // 0x0C the step after the memory layout changed
    u8 m_nextLayout;                // 0x10 the memory layout of that step
    u8 _11[0x3];
    s32 m_stageNo;                  // 0x14
    s32 m_numPlayers;               // 0x18
    s32 m_difficulty;               // 0x1C
    s32 m_easeCount;                // 0x20 how often the rank of the enemies was lowered for this stage
    s32 m_continueCount;            // 0x24
    u8 m_isNoDamage;                // 0x28 no player took damage so far
    u8 _29[0x3];
    s32 m_startParam;               // 0x2C

    static sqSingleAllstar* create();
    sqSingleAllstar(const char* name) : gfSequence(name), m_step(Step_Init) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();

    void setupAllstarSetting();
    void setupAllstarStage();
    void setupRestingPlace();
    void setupContinue();
    void updateHiScore(bool);
    void setupPosition();

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqSingleAllstar) == 0x30, "Class is wrong size!");
