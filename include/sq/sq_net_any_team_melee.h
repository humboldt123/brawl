#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetAnyTeamMelee : public gfSequence {
public:
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11[0x3];

    static sqNetAnyTeamMelee* create();
    sqNetAnyTeamMelee(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setPracticeStart();
    void setMeleeStart();
};
static_assert(sizeof(sqNetAnyTeamMelee) == 0x14, "Class is wrong size!");
