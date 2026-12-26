#pragma once

#include <st/operator/st_operator.h>
#include <types.h>

class stLoaderPlayer;

class stOperatorFighterChange : public stOperator {
public:
#ifdef SC_MELEE_FULL
    stLoaderPlayer* m_loaderPlayers[7]; // 0x48
#endif
    stOperatorFighterChange();
    virtual ~stOperatorFighterChange();
    virtual void processBegin();
};
