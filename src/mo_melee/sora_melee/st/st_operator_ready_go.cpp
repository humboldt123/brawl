#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <st/operator/st_operator_bgm.h>
#include <st/stage.h>
#include <snd/snd_id.h>
#include <sr/sr_common.h>
#include <st/operator/st_operator_ready_go.h>
#include <types.h>

static StSeUtil::UnkStruct s_seqCountDown[4] = {
    {(SndID)0x1FE5, 0.0f, 0.0f, 0.0f},
    {(SndID)0x1FE6, 0.0f, 60.0f, 0.0f},
    {(SndID)0x1FE7, 0.0f, 120.0f, 0.0f},
    {(SndID)0x1FDB, 0.0f, 180.0f, 0.0f},
};

static StSeUtil::UnkStruct s_seqReadyGo[2] = {
    {(SndID)0x1FDA, 0.0f, 0.0f, 0.0f},
    {(SndID)0x1FDB, 0.0f, 60.0f, 0.0f},
};

static SndID s_seIds[5] = {(SndID)0x1FE5, (SndID)0x1FE6, (SndID)0x1FE7, (SndID)0x1FDB, (SndID)0x1FDA};

stOperatorReadyGo::stOperatorReadyGo(bool flag) :
    stOperator("OperatorGo"), unk48(0.0f), unk54_b7(0), unk54_b6(flag), unk54_b5(0), unk54_b4(0), unk74(0) {
    m_loaders[0] = NULL;
    m_loaders[1] = NULL;
    m_loaders[2] = NULL;
    m_loaders[3] = NULL;
    m_loaders[4] = NULL;
    m_loaders[5] = NULL;
    m_loaders[6] = NULL;
    m_state = 0;
    unk4C = flag ? 182.0f : 62.0f;
    unk50 = unk4C;
    m_seSeq.registId(s_seIds, 5);
    if (flag) {
        m_seSeq.registSeq(0, s_seqCountDown, 4, Heaps::System);
    } else {
        m_seSeq.registSeq(0, s_seqReadyGo, 2, Heaps::System);
    }
}

stOperatorReadyGo::~stOperatorReadyGo() { }

#include <snd/snd_system.h>
// Waits for the BGM, shows "Ready" (or the count down), plays its sounds and lets the players go.
void stOperatorReadyGo::processBegin() {
    if (m_isPause != true && m_isExit != true) {
        float delta = g_GameGlobal->getGameFrameDelta();
        unk48 += delta;
        switch (m_state) {
        case 1:
            if (unk74 != 0) {
                if (!reinterpret_cast<stOperatorBgm*>(unk74)->isReady()) {
                    break;
                }
                if (g_IfMngr != NULL) {
                    int bgmId;
                    if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind != 0x25 /* Hanenbow */) {
                        bgmId = reinterpret_cast<stOperatorBgm*>(unk74)->unk50;
                    } else {
                        bgmId = -1;
                    }
                    if (unk54_b6) {
                        IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
                        center->unk168 = bgmId;
                        center->unk16C = 1;
                        center->m_updateRate = delta;
                        center->setCenterState(2);
                        g_Stage->setVision(4);
                    } else {
                        IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
                        center->unk168 = bgmId;
                        center->unk16C = 1;
                        center->m_updateRate = delta;
                        center->setCenterState(1);
                        g_Stage->setVision(1);
                    }
                }
                reinterpret_cast<stOperatorBgm*>(unk74)->requestPlay();
            }
            m_state = 3;
            unk48 = 0.0f;
            break;
        case 3:
            m_seSeq.playFrame(0, unk48);
            unk4C -= delta;
            if (unk54_b6) {
                if (unk48 >= 60.0f && !unk54_b5) {
                    g_Stage->setVision(5);
                    unk54_b5 = true;
                }
                if (unk48 >= 120.0f && !unk54_b4) {
                    g_Stage->setVision(6);
                    unk54_b4 = true;
                }
            }
            if (unk48 >= unk50) {
                for (int i = 0; i < 7; i++) {
                    if (m_loaders[i] != NULL) {
                        m_loaders[i]->unlockEntity();
                    }
                }
                g_ftManager->readyGo();
                g_Stage->setVision(7);
                switch (m_condition->m_meleeInitData.m_gameMode) {
                case 0x10:
                case 0xA:
                    g_sndSystem->playSE((SndID)0x16, -1, 0, 0, -1);
                    break;
                default:
                    g_sndSystem->playSE((SndID)0x1B, -1, 0, 0, -1);
                    break;
                }
                m_state = 4;
                unk48 = 0.0f;
                unk4C = 0.0f;
                unk54_b7 = true;
            }
            break;
        case 4: {
            u16 stageKind = g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind;
            if (stageKind == 5 || stageKind == 8 || stageKind == 0xE) {
                g_GameGlobal->m_stageData->m_motionRatio += 0.05f;
                if (g_GameGlobal->m_stageData->m_motionRatio >= 1.0f) {
                    g_GameGlobal->m_stageData->m_motionRatio = 1.0f;
                }
            }
            if (g_IfMngr != NULL && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
                if (g_GameGlobal->m_stageData->m_motionRatio == 1.0f) {
                    m_state = 5;
                }
            }
            break;
        }
        case 5:
            break;
        }
    }
}

bool stOperatorReadyGo::isEnd() {
    return m_state == 5;
}

void stOperatorReadyGo::startOperator() {
    m_state = 1;
}
