#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The sequence of the Classic mode.
class sqSingleSimple : public gfSequence {
public:
    // What setNext does next.
    // HYPOTHESIS: the names follow the scene that each step starts.
    enum Step {
        Step_Init = 0,
        Step_LoadMemory = 1,        // changes the memory layout, then goes on with m_nextStep
        Step_LoadMemoryEnd = 2,
        Step_SelChar = 3,
        Step_SelCharEnd = 4,
        Step_Intro = 5,
        Step_IntroEnd = 6,
        Step_Stage = 7,
        Step_StageEnd = 8,
        Step_BossSetup = 9,
        Step_BossLoad = 10,
        Step_Boss = 11,
        Step_BossEnd = 12,
        Step_Result = 13,
        Step_ResultEnd = 14,
        Step_Gameover = 15,
        Step_GameoverEnd = 16,
        Step_FigureGetDemo = 17,
        Step_FigureGetDemoEnd = 18,
        Step_CharacterRoll = 19,
        Step_CharacterRollEnd = 20,
        Step_Ending = 21,
        Step_EndingEnd = 22,
        Step_PrizeCheck = 23,
        Step_Return = 24,           // comes back from the prize check
        Step_Menu = 25,
        Step_End = 26,
    };

    enum { STAGE_FRAMES = 5 * 60 * 60 };  // the time limit of a stage

    // HYPOTHESIS: the names of the members.
    s32 m_step;                 // 0x08
    s32 m_nextStep;             // 0x0C the step after the memory layout changed
    s32 m_prizeCheckKind;       // 0x10 what sqPrizeCheck is started with
    s32 m_stageNo;              // 0x14
    s32 m_fightNo;              // 0x18 the stages so far without the bonus stages
    s32 m_playFrames;           // 0x1C the time that all stages took
    s32 m_startParam;           // 0x20
    s32 m_stageContinueCount;   // 0x24 the continues on this stage (each one makes the opponents weaker)
    s32 m_continueCount;        // 0x28
    u8 m_isNoDamage;            // 0x2C
    u8 m_isNoMiss;              // 0x2D no stock was lost so far
    u8 m_isCrazyHand;           // 0x2E the last boss comes with a second one
    u8 m_savedAppFlag;          // 0x2F gfApplication::unk110Value when the sequence started
    u8 m_nextLayout;            // 0x30 the memory layout of m_nextStep
    s8 m_stockCount;            // 0x31
    u8 m_difficulty;            // 0x32
    u8 m_characterKind;         // 0x33
    u8 m_resultCharacterKind;   // 0x34 the fighter at the end of the stage
    u8 _35[3];

    static sqSingleSimple* create();
    sqSingleSimple(const char* name) : gfSequence(name), m_step(Step_Init), m_stageNo(0), m_fightNo(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setSimpleSetting();
    void setStageSetting();
    void setStageContinueSetting();
    void setBossStageSetting();
    void updateHiScore(int charKind, int flag, u32 score);

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqSingleSimple) == 0x38, "Class is wrong size!");
