#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <st/operator/st_operator_bgm.h>
#include <st/stage.h>
#include <snd/snd_system.h>
#include <revolution/OS/OSError.h>
#include <st/operator/st_operator_sudden_death.h>
#include <types.h>

stOperatorSuddenDeath::stOperatorSuddenDeath() : stOperatorReadyGo(true) {
    m_state = 0;
    unk4C = 62.0f;
}

stOperatorSuddenDeath::~stOperatorSuddenDeath() { }

// Waits for the BGM, shows the sudden death message and lets the players go when it is over.
void stOperatorSuddenDeath::processBegin() {
    if (m_isPause != true && m_isExit != true) {
        float delta = g_GameGlobal->getGameFrameDelta();
        unk48 += delta;
        switch (m_state) {
        case 1:
            if (unk74 != 0 && !reinterpret_cast<stOperatorBgm*>(unk74)->isReady()) {
                OSReport(" stOperatorSuddenDeath::processBegin() _pOperatorBgm->isReady()==false\n");
                return;
            }
            if (unk74 != 0) {
                reinterpret_cast<stOperatorBgm*>(unk74)->requestPlay();
            }
            {
                int handle = g_sndSystem->prepareSE((SndID)0x16, -1, -1);
                if (handle != -1) {
                    g_sndSystem->setPan(handle, 0.0f);
                    g_sndSystem->startSE(handle, 0, 0);
                }
            }
            {
                int handle = g_sndSystem->prepareSE((SndID)0x1FDD, -1, -1);
                if (handle != -1) {
                    g_sndSystem->setPan(handle, 0.0f);
                    g_sndSystem->startSE(handle, 0, 0);
                }
            }
            {
                IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
                center->m_updateRate = delta;
                center->setCenterState(6);
            }
            g_Stage->setVision(8);
            m_state = 3;
            unk48 = 0.0f;
            return;
        case 3:
            unk4C -= delta;
            if (unk48 >= 62.0f) {
                int handle = g_sndSystem->prepareSE((SndID)0x1FDB, -1, -1);
                g_Stage->setVision(7);
                if (handle != -1) {
                    g_sndSystem->setPan(handle, 0.0f);
                    g_sndSystem->startSE(handle, 0, 0);
                }
                for (int i = 0; i < 7; i++) {
                    if (m_loaders[i] != NULL) {
                        m_loaders[i]->unlockEntity();
                    }
                }
                m_state = 4;
                unk48 = 0.0f;
                unk4C = 0.0f;
                unk54_b7 = true;
            }
            break;
        case 4:
            if (static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
                m_state = 5;
            }
            break;
        case 5:
            break;
        }
    }
}

bool stOperatorSuddenDeath::isEnd() {
    return m_state == 5;
}

void stOperatorSuddenDeath::startOperator() {
    m_state = 1;
}
