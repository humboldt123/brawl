#pragma once

#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_sequence.h>
#include <types.h>

class stOperatorInfoAdventure : public stOperatorInfo {
public:
    bool m_isEnableOperation;
    bool m_isStopRequest;
    bool m_11d;
    bool m_isPauseMenuOpen;   // 0x11E
    bool m_wasPauseMenuOpen;  // 0x11F the value the operation status of the fighters follows
    int m_pausePlayerNo;      // 0x120 the player (0 or 1) that opened the pause menu
    int m_pausePadNo;         // 0x124 its pad; only this pad closes the menu
    stOperatorSequence m_sequence; // 0x128 the steps of processBegin

    stOperatorInfoAdventure();
    virtual void processBegin();
    virtual ~stOperatorInfoAdventure();
    virtual void startOperator();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual void setPlayerCursorStatus(u8 index, u8 status);
    virtual void setPlayerNameCursorStatus(u8 index, u8 status);
    virtual void setPlayerLoupeStatus(u8 index, u8 status);
    virtual void updatePlayerCursor(bool);
    virtual void renderDebug();
    virtual void stopOperatorRequest();

    // HYPOTHESIS: the name; updates the loupes of the Subspace HUD and the shared HUD.
    void updatePlayerLoupe(bool active);

    // HYPOTHESIS: names; processBegin has all of them inline.
    void setPadOperation(bool isFighterEnabled);
    void resumeGame();
    void closePauseMenu();
};
