#pragma once

#include <st/operator/st_operator_fighter_rebirth.h>
#include <types.h>

class stOperatorFighterRebirthAdventure : public stOperatorFighterRebirth {
public:
    u8 unk54;
    int unk58;
    int unk5C; // the frames since the last star warp (signed: compared with cmpwi)
    int unk60; // frames waited after the request
    u8 unk64;

    stOperatorFighterRebirthAdventure();
    virtual void processBegin();
    virtual ~stOperatorFighterRebirthAdventure();
    virtual void startOperator();
    virtual void resetRebirth();
    void fighterRebirth2POnStartButton();
};
