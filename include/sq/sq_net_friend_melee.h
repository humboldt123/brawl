#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetFriendMelee : public gfSequence {
public:
    s32 unk8;
    s32 m_nextState;        // 0x0C the state after the memory layout changed
    u8 m_memoryLayout;      // 0x10
    u8 m_isNetOnline;       // 0x11 the online flag of the application, put back at the end
    u8 _pad12[0x2];

    static sqNetFriendMelee* create();
    sqNetFriendMelee(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setPracticeStart();
    void setupResult();
    bool setupMelee();
    void writeRuleReturn();
};
static_assert(sizeof(sqNetFriendMelee) == 0x14, "Class is wrong size!");
