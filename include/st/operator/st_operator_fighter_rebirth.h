#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator.h>
#include <types.h>

class stLoaderPlayer;

class stOperatorFighterRebirth : public stOperator {
public:
    float m_rebirthFrames;
    float m_rebirthCounter;
    stLoaderPlayer* unk50; // HYPOTHESIS: the loader of the player that comes back

    stOperatorFighterRebirth();
    virtual void processBegin();
    virtual ~stOperatorFighterRebirth();
    virtual void startOperator();
    virtual void resetRebirth();
};
static_assert(sizeof(stOperatorFighterRebirth) == 0x54, "Class is wrong size!");
