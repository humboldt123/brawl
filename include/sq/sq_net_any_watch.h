#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetAnyWatch : public gfSequence {
public:
    s32 m_state;            // 0x08
    s32 m_nextState;        // 0x0C the state after the memory layout changed
    u8 m_isNetOnline;       // 0x10 the online flag of the application, put back at the end
    u8 m_memoryLayout;      // 0x11
    u8 unk12[2];
    int m_isBetSettled;     // 0x14 the last bet was settled (the bet menu shows what was won)

    static sqNetAnyWatch* create();
    sqNetAnyWatch(const char* name) : gfSequence(name), m_state(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setupNetWatchBet();
};
static_assert(sizeof(sqNetAnyWatch) == 0x18, "Class is wrong size!");
