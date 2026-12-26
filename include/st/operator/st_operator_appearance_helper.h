#pragma once

#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator.h>
#include <types.h>

class stLoaderPlayer;

class stOperatorAppearanceHelper : public stOperator {
public:
    // HYPOTHESIS: names of the steps of processBegin.
    enum Step {
        Step_Idle = 0,
        Step_WaitStart = 1, // watches the start button of the other pads
        Step_Setup = 2,     // a second player pressed start: picks the fighter
        Step_WaitLoad = 3,  // the fighter is being loaded
        Step_Entered = 4,
    };

    s32 m_step;               // 0x48
    stLoaderPlayer* m_loader; // 0x4C: the player that can join later
    bool m_isEnable;          // 0x50 HYPOTHESIS: a second player may join

#ifdef SC_MELEE_FULL
    stOperatorAppearanceHelper() : stOperator("stOperatorAppearanceHelper"), m_step(0), m_loader(NULL), m_isEnable(true) { }
#else
    // True once the fighter of the second player is loaded but not entered yet. HYPOTHESIS: an inline member.
    bool isReadyToEnter() {
        if (m_loader == NULL) {
            return false;
        }
        if (m_loader->isEmpty()) {
            return false;
        }
        if (!m_loader->isLoad()) {
            return false;
        }
        if (m_loader->isEntity()) {
            return false;
        }
        return true;
    }
#endif
    void startOperator();
    void endOperator();
    virtual void processBegin();
    virtual ~stOperatorAppearanceHelper();
};
