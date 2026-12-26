#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

// The sequence of the Multi-Man Brawl modes.
class sqKumite : public gfSequence {
public:
    // The modes (gmSelCharData::m_kumiteType).
    enum KumiteType {
        Kumite_10Man = 0,
        Kumite_100Man = 1,
        Kumite_3Minute = 2,
        Kumite_15Minute = 3,
        Kumite_Endless = 4,
        Kumite_Cruel = 5,
    };

    // What setNext does next.
    // HYPOTHESIS: the names follow the scene that each step starts.
    enum Step {
        Step_Init = 0,
        Step_LoadMemory = 1,        // changes the memory layout, then goes on with m_nextStep
        Step_LoadMemoryEnd = 2,
        Step_SelCharLoad = 3,
        Step_SelChar = 4,
        Step_SelCharEnd = 5,
        Step_MeleeLoad = 6,
        Step_Melee = 7,
        Step_MeleeEnd = 8,
        Step_PrizeCheck = 9,
        Step_Return = 10,           // comes back from the prize check
        Step_Menu = 11,
        Step_End = 12,
    };

    // HYPOTHESIS: the names of the members.
    s32 m_step;                 // 0x08
    s32 m_nextStep;             // 0x0C the step after the memory layout changed
    u8 m_nextLayout;            // 0x10 the memory layout of that step
    bool m_savedAppFlag;        // 0x11 gfApplication::unk110Value when the sequence started
    u8 _12[0x2];
    s32 m_startParam;           // 0x14
    bool m_isRetry;             // 0x18 the match is played again with the same fighters
    u8 _19[0x3];
    s32 m_padNo;                // 0x1C the pad that opened the select screen

    static sqKumite* create();
    sqKumite(const char* name) : gfSequence(name), m_step(Step_Init), m_padNo(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();

    void setupKumite();

    // Changes the memory layout and goes on with the step.
    void loadMemory(int nextStep, u8 layout) {
        m_step = Step_LoadMemory;
        m_nextStep = nextStep;
        m_nextLayout = layout;
    }
};
static_assert(sizeof(sqKumite) == 0x20, "Class is wrong size!");
