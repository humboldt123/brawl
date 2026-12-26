#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <types.h>

class MuObject;

// The animation that a menu object plays between two frames (MuObject::m_unk18). It wins over setAnimIdx and setAnimName.
// HYPOTHESIS: the names of the struct and its fields.
struct MuAnimRefData {
    u32 unk0;
    float m_frame;              // 0x04 the frame the animation starts at
    float m_endFrame;           // 0x08 the frame at which it stops or starts again
    u8 m_loop;                  // 0x0C 1: starts again from m_frame
    u32 m_index;                // 0x10
    int unk14;                  // 0x14 HYPOTHESIS: which animations: 0 node, 2 color, 6 all of them
};

// Stops or restarts the animations of menu objects when they reach their last frame.
class muObjProcessTask : public gfTask {
public:
    MuObject** m_objs;      // 0x40 the objects that the task updates
    int m_count;            // 0x44

    static muObjProcessTask* create(HeapType type);
    virtual void processAnim();
    virtual ~muObjProcessTask();
};
static_assert(sizeof(muObjProcessTask) == 0x48, "Class is wrong size!");
