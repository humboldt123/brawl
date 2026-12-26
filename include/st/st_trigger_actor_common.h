#pragma once

#include <StaticAssert.h>
#include <gf/gf_area.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_adventure_motion_ground.h>
#include <gr/ground.h>
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: unk8 comes from the stActTriggerFrameCBZero base: grGimmick stores it before the vtable of these callbacks.
class stActTriggerMotionPathMoveStart : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    grGimmickMotionPath* unkC;
    float unk10;

    stActTriggerMotionPathMoveStart(grGimmickMotionPath* motionPath, float motionRatio) : unkC(motionPath), unk10(motionRatio) { }
    virtual void userProc();
};

class stActTriggerMotionPathMoveStop : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    grGimmickMotionPath* unkC;

    stActTriggerMotionPathMoveStop(grGimmickMotionPath* motionPath) : unkC(motionPath) { }
    virtual void userProc();
};

class stActTriggerGroundValid : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    bool unkC;
    char _spacerD[3];
    Ground* unk10;

    stActTriggerGroundValid(bool isValid, Ground* ground) : unkC(isValid), unk10(ground) { }
    virtual void userProc();
};

// HYPOTHESIS: unk8 comes from the stActTriggerFrameCBZero base (stObsTriggerTriBeltConveyorCB's constructor
// stores it before the vtable).
class stActTriggerGfAreaValid : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    bool unkC;
    char _spacerD[3];
    gfArea* unk10;

    stActTriggerGfAreaValid(bool isValid, gfArea* area) : unkC(isValid), unk10(area) { }
    virtual void userProc();
};
static_assert(sizeof(stActTriggerGfAreaValid) == 0x14, "Class is wrong size!");

// HYPOTHESIS: the second trigger is read back as two halfwords.
struct stActTriggerFrameHalves {
    u16 id;
    u8 mid;
    u8 keep;
};

// HYPOTHESIS: the record stActTriggerFrameCB is constructed with: a frame, then two triggers.
struct stActTriggerFrameCBData {
    float unk0;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    union {
        stTriggerData unk8;
        stActTriggerFrameHalves parts;
    };
};

class stActTriggerFrameCB : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    float unkC;
    stActTriggerFrameCBData* unk10;

    stActTriggerFrameCB(stActTriggerFrameCBData* data);
    virtual ~stActTriggerFrameCB();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerFrameCB) == 0x14, "Class is wrong size!");
