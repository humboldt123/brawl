#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The sequence of the Boss Battles mode.
class sqSingleBoss : public gfSequence {
public:
    // What setNext does next.
    // HYPOTHESIS: the names follow the scene that each step starts.
    enum Step {
        Step_Init = 0,
        Step_LoadMemory = 1,        // changes the memory layout, then goes on with m_nextStep
        Step_LoadMemoryEnd = 2,
        Step_SelChar = 3,
        Step_SelCharEnd = 4,
        Step_Stage = 5,
        Step_StageEnd = 6,
        Step_RestingPlace = 7,
        Step_RestingPlaceEnd = 8,
        Step_Gameover = 9,
        Step_GameoverEnd = 10,
        Step_Ending = 13,
        Step_EndingEnd = 14,
        Step_PrizeCheck = 15,
        Step_Return = 16,           // comes back from the prize check
        Step_Menu = 17,
        Step_End = 18,
    };

    // HYPOTHESIS: the names of the members.
    s32 m_step;                 // 0x08
    s32 m_nextStep;             // 0x0C the step after the memory layout changed
    u8 m_nextLayout;            // 0x10 the memory layout of that step
    u8 m_difficulty;            // 0x11
    u8 m_bosses[10];            // 0x12 the bosses in the order they come
    s32 m_stageNo;              // 0x1C the number of beaten bosses
    u32 m_clearTime;            // 0x20 in frames
    s32 m_prizeCheckKind;       // 0x24 what sqPrizeCheck is started with
    s32 m_padNo;                // 0x28 the pad that opened the select screen

    static sqSingleBoss* create();
    sqSingleBoss(const char* name) : gfSequence(name), m_step(Step_Init), m_padNo(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setScore(int chara, int flag, u32 score);
    void setScore2Play(int chara1, int p2, int chara2, int p4, int flag, u32 score);
    void checkClearGet();
    void setStageStart();
    void setRestingPlace();
    void setAdventureCondition();
    void makeStageTable();

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqSingleBoss) == 0x2C, "Class is wrong size!");
