#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

struct scEventFighters;

class sqEvent : public gfSequence {
public:
    s32 unk8;
    u8 unkC[0xC];
    u8 unk18;
    u8 unk19[3];
    s32 m_eventNo;              // 0x1C the event
    s32 m_level;                // 0x20 (0 ... 2)
    s32 unk24;

    static sqEvent* create();
    sqEvent(const char* name) : gfSequence(name), unk8(0), unk24(0) { }
    bool setupEvent();
    void setupSelCharSetting();
    void checkEventSetting(int eventNo, int level, int playerCount, scEventFighters* fighters);
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqEvent) == 0x28, "Class is wrong size!");
