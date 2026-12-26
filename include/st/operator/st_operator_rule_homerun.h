#pragma once

#include <st/loader/st_loader_sand_bag.h>
#include <st/operator/st_operator_rule_time.h>
#include <types.h>

class stOperatorRuleTimeHomerun : public stOperatorRuleTime {
public:
    // HYPOTHESIS: word fields and halfword arrays inferred from constructor stores and fills.
    stLoaderPlayer* unkD0;   // HYPOTHESIS: the loader of the first player
    stLoaderPlayer* unkD4;   // HYPOTHESIS: the loader of the second player
    stLoaderSandBag* unkD8;
    bool unkDC;              // the players are locked: the time is over or the sandbag flies
    u8 unkDD;
    u16 unkDE[8];
    u16 unkEE[8];
    u16 unkFE[8];
    u16 unk10E[8];
    u32 unk120;              // the frames left at which the next second is counted down
    bool unk124;             // the play time runs
    float unk128;            // the play time in frames of a sixtieth second

    stOperatorRuleTimeHomerun();
    virtual void processBegin();
    virtual ~stOperatorRuleTimeHomerun();
    virtual void startOperator();
    virtual bool isSuddenDeath();
};
