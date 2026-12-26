#define ST_OPERATOR_INFO_BC_BOOL
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gm/gm_global.h>
#include <if/if_mngr.h>
#include <ip/ip_switch.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/OS/OSError.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_info_melee.h>
#include <st/operator/st_operator_rule_melee.h>
#include <types.h>

// The static callback object registered with the key recorder (class name from the RTTI string).
struct stOperatorInfoMelee_IKeyRecord_SyncCommandCallback : ipKeyRecorder::CallBack {
    virtual int process(u8 command, u16 value);
};

extern stOperatorRuleMelee* lbl_27_bss_59A8;

extern "C" {
int fn_80110310(int* trigger, int* padNo);
bool fn_801100F4(int padMask);
int fn_800DCA50(IfMngr* mngr);
void fn_800790FC(void* system, int a);
void fn_27_256838(stOperatorInfo* info);
}

// The callback object is a static of this unit: its static initializer stores the vtable.
stOperatorInfoMelee_IKeyRecord_SyncCommandCallback lbl_27_bss_59E0;

stOperatorInfoMelee::stOperatorInfoMelee()
    : stOperatorInfo("StOperatorInfoMelee"), m_isEnableOperation(false), m_isStopRequest(false), m_11b_5(false), m_11b_4(false),
      m_11b_3(false), m_11b_2(false), m_11b_1(true), m_11b_0(false), m_11c_7(false), m_138(-1), m_seq(), m_seqPaused(),
      m_seqMelee() {
    if (ipSwitch::getInstance() && ipSwitch::getInstance()->m_keyRecorder) {
        ipSwitch::getInstance()->m_keyRecorder->addCallBack(&lbl_27_bss_59E0);
    }
}

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoMelee::~stOperatorInfoMelee() {
    if (ipSwitch::getInstance() && ipSwitch::getInstance()->m_keyRecorder) {
        ipSwitch::getInstance()->m_keyRecorder->removeCallBack(&lbl_27_bss_59E0);
    }
}

// The pause handling of a match, written as three coroutines: each is a switch over the number of the source line it goes
// on at (the original line numbers).
void stOperatorInfoMelee::processBegin() {
    if (!m_isStopRequest && m_isPause == true) {
        g_gfApplication->setPause(0, 2);
        m_11b_2 = false;
        return;
    }
    if (!m_isEnableOperation) {
        return;
    }
    switch (m_seq.m_line) {
    case 0:
        m_seq = stOperatorInfoMeleeSeq(1, 110);
    case 110:
        unk2C_b1 = false;
        fn_27_256838(this);
        setLocalPlayerPadMask();
        if (m_c0 & 0x80) {
            m_11b_1 = true;
        } else {
            int numPlayers = 0;
            for (int i = 0; i < 4; i++) {
                if (m_condition->m_playersInitData[i].m_state == 0) {
                    numPlayers++;
                }
            }
            if (numPlayers == 0) {
                m_11b_0 = true;
            }
            m_11b_1 = static_cast<u8>(m_condition->m_meleeInitData.m_allowPause);
        }
        if (m_condition->m_meleeInitData.m_gameMode != Game_Mode_Demo) {
            while (true) {
                if (m_isStopRequest) {
                    break;
                }
                if (g_gfApplication->m_pauseState & (1 << 2)) {
                    m_11a = m_11b_2 ? false : m_bc;
                    m_119 = true;
                    switch (m_seqPaused.m_line) {
                    case 0:
                        m_seqPaused = stOperatorInfoMeleeSeq(1, 175);
                    case 175:
                        while (true) {
                            while (!m_11b_2) {
                                m_seqPaused = stOperatorInfoMeleeSeq(1, 182);
                                goto wait;
                    case 182:;
                            }
                            while (g_gfHomeMenu && !g_gfHomeMenu->setBan(1, 1)) {
                                if (m_isStopRequest) {
                                    goto finish;
                                }
                                m_seqPaused = stOperatorInfoMeleeSeq(1, 194);
                                goto wait;
                    case 194:;
                            }
                            while (!g_gfHomeMenu->releaseResource()) {
                                if (m_isStopRequest) {
                                    goto finish;
                                }
                                m_seqPaused = stOperatorInfoMeleeSeq(1, 202);
                                goto wait;
                    case 202:;
                            }
                            g_gfPadSystem->m_gfRumble->lbStopRumbleAll();
                            g_gfPadSystem->m_gfRumble->HSD_PadRumblePauseAll();
                            g_sndSystem->pause(true);
                            g_sndSystem->playSE(snd_se_system_Pause, 0x10000, 0, 0, -1);
                            g_IfMngr->startPauseMenu(m_120, m_128, m_124,
                                                     m_condition->m_meleeInitData.m_gameMode == Game_Mode_Homerun);
                            while (m_11b_2) {
                                m_seqPaused = stOperatorInfoMeleeSeq(1, 219);
                                goto wait;
                    case 219:
                                g_gfPadSystem->stopMotorAllForce();
                                switch (m_bb ? fn_800DCA50(g_IfMngr) : 2) {
                                case 2:
                                    g_gfHomeMenu->setBan(0, 1);
                                    g_gfHomeMenu->loadResource();
                                    g_IfMngr->exitPauseMenu();
                                    g_gfApplication->setPause(0, 2);
                                    m_11b_2 = false;
                                    break;
                                case 3:
                                    g_sndSystem->playSE(snd_se_menu_mach_out, 0x10000, 0, 0, -1);
                                    m_11b_5 = true;
                                    m_11b_4 = true;
                                    goto finish;
                                case 4:
                                    g_sndSystem->playSE(SND_SE_SYSTEM_FIXED_L, 0x10000, 0, 0, -1);
                                    m_11b_5 = true;
                                    goto finish;
                                }
                            }
                        }
                    }
                } else {
                    m_11a = m_bc;
                    m_119 = true;
                    switch (m_seqMelee.m_line) {
                    case 0:
                        m_seqMelee = stOperatorInfoMeleeSeq(1, 261);
                    case 261:
                        while (true) {
                            while (true) {
                                if (m_bb && m_11b_1) {
                                    if (m_c0 & 0x80) {
                                        if (!m_11c_7) {
                                            if (fn_80110310(&m_120, &m_124)) {
                                                m_124 = -1;
                                                m_128 = -1;
                                                m_11c_7 = true;
                                                OSReport("stOperatorInfoMelee::PauseDelayRequest [%d]\n",
                                                         static_cast<int>(g_GameGlobal->getGameFrame()));
                                            }
                                        } else if (m_11c_7 && ipSwitch::getInstance()->m_groupFrames == 1) {
                                            m_11c_7 = false;
                                            OSReport("stOperatorInfoMelee::PauseDelayExecute [%d]\n",
                                                     static_cast<int>(g_GameGlobal->getGameFrame()));
                                            g_gfApplication->setPause(1, 2);
                                            m_11b_2 = true;
                                            break;
                                        }
                                    } else if (fn_80110310(&m_120, &m_124)) {
                                        m_128 = -1;
                                        if (m_11b_0) {
                                            m_124 = -1;
                                        } else {
                                            bool isStock = false;
                                            if (m_condition->m_meleeInitData.m_gameRule == 1 && lbl_27_bss_59A8 != NULL) {
                                                isStock = true;
                                            }
                                            if (isStock && lbl_27_bss_59A8->getLocalHumanTotalStock() == 0) {
                                                m_124 = -1;
                                            } else if (m_124 >= 0 && g_ftManager->getEntryId(m_124) != -1) {
                                                if (isStock && lbl_27_bss_59A8->getPlayerStock(m_124) == 0) {
                                                    m_124 = -2;
                                                } else if (m_condition->m_meleeInitData.m_gameMode == Game_Mode_Simple_Target ||
                                                           m_condition->m_meleeInitData.m_gameMode == Game_Mode_Target) {
                                                    m_124 = -1;
                                                } else {
                                                    m_128 = m_condition->m_playersInitData[m_124].m_playerId;
                                                }
                                            } else {
                                                m_124 = -2;
                                            }
                                        }
                                        if (m_124 != -2) {
                                            g_gfApplication->setPause(1, 2);
                                            m_11b_2 = true;
                                            break;
                                        }
                                    }
                                }
                                m_seqMelee = stOperatorInfoMeleeSeq(1, 346);
                                goto wait;
                    case 346:;
                            }
                            while (m_11b_2) {
                                m_seqMelee = stOperatorInfoMeleeSeq(1, 352);
                                goto wait;
                    case 352:;
                            }
                            g_gfPadSystem->m_gfRumble->HSD_PadRumbleActiveAll();
                            g_sndSystem->resume(true);
                            m_seqMelee = stOperatorInfoMeleeSeq(1, 359);
                            goto wait;
                    case 359:;
                        }
                    }
                }
            wait:
                m_seq = stOperatorInfoMeleeSeq(1, 365);
                return;
    case 365:;
            }
        } else {
            m_12c = 1080;
            m_cc = 0xff;
            m_11b_3 = true;
            while (m_12c >= 0) {
                if (m_bb) {
                    if (fn_80110310(&m_120, &m_124)) {
                        m_11b_5 = true;
                        m_11b_4 = true;
                        m_11b_3 = false;
                        g_sndSystem->playSE(snd_se_system_fixed, 0x10000, 0, 0, -1);
                        break;
                    }
                    if (fn_801100F4(0xff)) {
                        m_11b_3 = false;
                        break;
                    }
                    m_12c--;
                }
                m_seq = stOperatorInfoMeleeSeq(1, 406);
                return;
    case 406:;
            }
            GXColor white;
            white.r = white.g = white.b = 0xFF;
            white.a = 0xFF;
            m_138 = static_cast<u32>(g_efScreen->requestFill(30.0f, 8, 0x80, &nw4r::ut::Color(white))) >> 24;
            m_12c = 30;
            fn_800790FC(lbl_805A01D8, 60);
            while (m_12c > 0) {
                m_12c--;
                if (!m_11b_5) {
                    if (fn_80110310(&m_120, &m_124)) {
                        m_11b_5 = true;
                        m_11b_4 = true;
                        m_11b_3 = false;
                        g_sndSystem->playSE(snd_se_system_fixed, 0x10000, 0, 0, -1);
                    }
                }
                m_seq = stOperatorInfoMeleeSeq(1, 429);
                return;
    case 429:;
            }
            g_gfApplication->setPause(1, 2);
        }
    finish:
        m_11b_2 = false;
        g_gfHomeMenu->setBan(0, 1);
        g_gfHomeMenu->loadResource();
        m_isEnableOperation = false;
        unk2C_b1 = true;
        m_seq = stOperatorInfoMeleeSeq(2, 450);
    }
}

void stOperatorInfoMelee::startOperator() {
    m_isEnableOperation = true;
    m_11c_7 = false;
    m_seq = stOperatorInfoMeleeSeq();
}

bool stOperatorInfoMelee::isEnableOperation() {
    return m_isEnableOperation;
}

u32 stOperatorInfoMelee::getEndType() {
    if (m_11b_3) {
        return 0;
    }
    if (m_11b_5) {
        u32 type = 2;
        if (m_11b_4) {
            type = 3;
        }
        return type;
    }
    return 1;
}

u32 stOperatorInfoMelee::getErrorLevel() {
    return 0;
}

void stOperatorInfoMelee::stopOperatorRequest() {
    m_isStopRequest = true;
}
