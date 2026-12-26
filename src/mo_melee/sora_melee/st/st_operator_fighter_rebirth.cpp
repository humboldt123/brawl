#include <gm/gm_global.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator_fighter_rebirth.h>
#include <types.h>

stOperatorFighterRebirth::stOperatorFighterRebirth() : stOperator("StOperatorFighterRebirth") {
    m_state = 0;
    m_rebirthFrames = 60.0f;
}

stOperatorFighterRebirth::~stOperatorFighterRebirth() { }

// Counts the frames down and enters the player again once its init data is there.
void stOperatorFighterRebirth::processBegin() {
    if (g_GameGlobal->isJustGameFrame() && m_isPause != true && m_isExit != true && m_state != 0) {
        switch (m_state) {
        case 1:
            m_rebirthCounter -= 1.0f;
            if (m_rebirthCounter < 0.0f) {
                m_rebirthCounter = 0.0f;
            }
            if (m_rebirthCounter == 0.0f) {
                if (unk50->getWatchPlayerInitData() != NULL) {
                    m_state = 2;
                    return;
                }
            }
            break;
        case 2: {
            stLoaderPlayer* loader = unk50;
            m_state = 0;
            if (loader != NULL) {
                loader->entryEntityRebirth();
            }
            break;
        }
        }
    }
}

void stOperatorFighterRebirth::startOperator() {
    m_state = 1;
    m_rebirthCounter = m_rebirthFrames;
}

void stOperatorFighterRebirth::resetRebirth() {
    m_state = 0;
}
