// BYTES: the play time counters of the adventure data are 64-bit values; the shared header shows them as such only under this
// switch.
#define ST_ADVENTURE2_IMPL
#include <ad/ad_keep_manager.h>
#include <ft/ft_external_value_accesser.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_camera.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gm/gm_global.h>
#include <if/if_adv_mngr.h>
#include <if/if_adv_radar.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <if/if_player.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <so/so_external_value_accesser.h>
#include <st/operator/st_operator_info_adventure.h>
#include <st/stage.h>
#include <types.h>

// TODO: clean up - placeholder names of a stOperatorInfo member and of main functions and data.
extern "C" {
void fn_27_256838(stOperatorInfo* self);
int fn_800DCA50(IfMngr* mngr); // HYPOTHESIS: the state of the pause menu: 2 closed, 3 closed to leave the stage
extern IfAdvRadar* lbl_805A0348;
void fn_800E5174(IfPlayer* player, int mode);
}

// The marker of a coroutine that has not started yet.
#pragma explicit_zero_data on
static u32 sNoTag[2] = {0, 0};
#pragma explicit_zero_data reset

stOperatorInfoAdventure::stOperatorInfoAdventure() : stOperatorInfo("StOperatorInfoAdventure") {
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_11d = false;
    m_isPauseMenuOpen = false;
    m_wasPauseMenuOpen = false;
    m_sequence.m_tag = sNoTag[0];
    m_sequence.m_line = 0;
    m_pausePadNo = 0;
}

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoAdventure::~stOperatorInfoAdventure() { }

// Frames left until the fighters may move again after the pause menu closed.
static float sResumeWait = 2.0f;

// The markers of the coroutine of processBegin.
ST_OPERATOR_TAG(0x81);
ST_OPERATOR_TAG(0x154);
ST_OPERATOR_TAG(0x16E);
ST_OPERATOR_LAST_TAG(0x176);

// HYPOTHESIS: inlines of the adventure data; the names follow adAutoSave::init, which has the same code.
static inline void resetPlayTime() {
    gmAdvData* playData = g_GameGlobal->m_advData;
    playData->m_playStamp = OSGetTime();
    gmAdvData* totalData = g_GameGlobal->m_advData;
    totalData->m_totalStamp = OSGetTime();
}

static inline void updatePlayTime() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (!advData->m_flags.m_unk1 && !advData->m_flags.m_unk0) {
        s64 totalElapsed;
        s64 playElapsed;
        s64 totalTicks;
        s64 playTicks;
        playTicks = advData->m_playTicks;
        totalTicks = advData->m_totalTicks;
        s64 now = OSGetTime();
        playElapsed = now - g_GameGlobal->m_advData->m_playStamp;
        totalElapsed = now - g_GameGlobal->m_advData->m_totalStamp;
        playElapsed -= playElapsed % (OS_TIME_SPEED / 60);
        totalElapsed -= totalElapsed % (OS_TIME_SPEED / 60);
        if (!g_GameGlobal->m_advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        if (playTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            playTicks = OS_SEC_TO_TICKS((s64)3599999);
        }
        if (totalTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            totalTicks = OS_SEC_TO_TICKS((s64)3599999);
        }
        g_GameGlobal->m_advData->m_playTicks = playTicks;
        g_GameGlobal->m_advData->m_totalTicks = totalTicks;
        g_GameGlobal->m_advData->m_playFrames += playElapsed / (OS_TIME_SPEED / 60);
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        resetPlayTime();
    }
}

// Puts the markers of the first four fighters on the radar map.
static inline void updateRadar(IfAdvRadar* radar) {
    ftManager* manager = g_ftManager ? g_ftManager : NULL;
    int num = 0;
    for (int i = 0; i < 4; i++) {
        Fighter* fighter = manager ? manager->getFighter(manager->getEntryId(i), -1) : NULL;
        if (fighter) {
            Vec3f pos = ftExternalValueAccesser::getHipPos(fighter);
            radar->setPlayerPos(num++, &pos);
        }
    }
    radar->setPlayerNum(num);
}

inline void stOperatorInfoAdventure::setPadOperation(bool isFighterEnabled) {
    m_11a = isFighterEnabled;
    m_119 = true;
}

// Runs the game again after the pause menu.
inline void stOperatorInfoAdventure::resumeGame() {
    m_isPauseMenuOpen = false;
    g_gfApplication->setPause(0, 1);
    resetPlayTime();
    g_gfPadSystem->m_gfRumble->HSD_PadRumbleActiveAll();
    g_sndSystem->resume(true);
}

inline void stOperatorInfoAdventure::closePauseMenu() {
    g_gfHomeMenu->setBan(0, 1);
    g_gfHomeMenu->loadResource();
    if (g_IfAdvMngr) {
        g_IfAdvMngr->exitPauseMenu();
    }
    if (g_IfMngr) {
        g_IfMngr->exitPauseMenu();
    }
    resumeGame();
}

// Runs the pause menu of the Subspace Emissary: opens it with the pause button of a player in the adventure when nothing
// else is going on, keeps the radar map up to date and counts the play time. The function is a coroutine: each resume point
// is a "case" in the middle of it.
void stOperatorInfoAdventure::processBegin() {
    if (!m_isStopRequest && m_isPause == true) {
        return;
    }
    if (!m_isEnableOperation) {
        return;
    }
    if (m_wasPauseMenuOpen != m_isPauseMenuOpen) {
        if (sResumeWait > 0.0f && !m_isPauseMenuOpen) {
            sResumeWait -= 1.0f;
        } else {
            if (g_GameGlobal->m_advData->m_saveRequest != 7) {
                g_ftManager->setFighterOperationStatusAll(!m_isPauseMenuOpen);
            }
            m_wasPauseMenuOpen = m_isPauseMenuOpen;
            sResumeWait = 2.0f;
        }
    }
    fn_27_256838(this);
    switch (m_sequence.m_line) {
    case 0:
        ST_OPERATOR_SAVE(m_sequence, 0x81);
        // FALL-THROUGH
    case 0x81:
        unk2C_b1 = false;
        setLocalPlayerPadMask();
        while (true) {
    case 0x16E:
            Stage* stage = g_Stage;
            if (stage) {
                if (g_gfApplication->m_pauseState == 0 && stage->unkE9 == true) {
                    updatePlayerLoupe(true);
                } else {
                    updatePlayerLoupe(false);
                }
            }
            if (m_isStopRequest) {
                break;
            }
            if (stage && stage->unkEA == true) {
                if (g_gfApplication->m_pauseState != 0) {
                    if (m_pausePadNo == getPauseTriggerAndPadNo()) {
                        setPadOperation(true);
                    } else {
                        setPadOperation(false);
                    }
                } else if (m_pausePadNo == getPauseTriggerAndPadNo() && m_condition->m_meleeInitData.m_allowPause) {
                    setPadOperation(false);
                } else {
                    setPadOperation(true);
                }
            }
            // The second player leaves the adventure: hide its HUD.
            if (g_GameGlobal->m_advData->unk606_5 && !g_GameGlobal->m_advData->unk606_7 &&
                g_GameGlobal->m_modeMelee->m_playersInitData[1].m_state != 3 && g_IfAdvMngr && g_IfAdvMngr->m_players[1] &&
                g_IfAdvMngr->m_players[1]->m_damageState == 4) {
                g_IfAdvMngr->m_players[1]->disappear();
                g_GameGlobal->m_modeMelee->m_playersInitData[1].m_state = 3;
            }
            if (m_bb) {
                gmAdvData* advData = g_GameGlobal->m_advData;
                if (g_gfApplication->m_pauseState != 0) {
                    g_gfPadSystem->stopMotorAllForce();
                    IfAdvMngr* advMngr = g_IfAdvMngr;
                    if (g_IfMngr) {
                        switch (fn_800DCA50(g_IfMngr)) {
                        case 2:
                            if (m_pausePadNo == getPauseTriggerAndPadNo()) {
                                closePauseMenu();
                            }
                            break;
                        case 3:
                            if (m_pausePadNo == getPauseTriggerAndPadNo()) {
                                g_gfHomeMenu->setBan(0, 1);
                                g_gfHomeMenu->loadResource();
                                resumeGame();
                                g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
                                m_isEnableOperation = false;
                                unk2C_b1 = true;
                            }
                            break;
                        }
                    } else if (advMngr) {
                        if (advMngr->isEndPauseMenu()) {
                            closePauseMenu();
                        }
                    }
                } else if (advData->m_saveRequest == 7) {
                    if (lbl_805A0348) {
                        updateRadar(lbl_805A0348);
                    }
                } else {
                    int playerNo = -1;
                    int padNo = getPauseTriggerAndPadNo();
                    if (padNo != -1) {
                        gmAdvData* padData = g_GameGlobal->m_advData;
                        gmAdvData::PadInfo noPad;
                        gmAdvData::PadInfo info;
                        gmAdvData::PadInfo pad;
                        if (padData) {
                            info = padData->m_padInfo[0];
                        } else {
                            noPad.m_flag.m_isSet = false;
                            noPad.m_padNo = -1;
                            info = noPad;
                        }
                        pad = info;
                        if (padNo == pad.m_padNo) {
                            playerNo = 0;
                        }
                        if (padData->m_flags.m_unk0) {
                            gmAdvData::PadInfo noPad;
                            gmAdvData::PadInfo info;
                            gmAdvData::PadInfo pad;
                            if (padData) {
                                info = padData->m_padInfo[1];
                            } else {
                                noPad.m_flag.m_isSet = false;
                                noPad.m_padNo = -1;
                                info = noPad;
                            }
                            pad = info;
                            if (padNo == pad.m_padNo) {
                                playerNo = 1;
                            }
                        }
                    }
                    if (playerNo != -1 && m_condition->m_meleeInitData.m_allowPause && !advData->m_flags.m_unk5) {
                        bool isAllowed = false;
                        gmAdvData* flagData = g_GameGlobal->m_advData;
                        if (flagData->m_flags.m_unk0 && g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
                            isAllowed = true;
                        }
                        if (flagData->m_flags.m_unk1 && g_IfMngr && g_Stage && g_Stage->unk19E) {
                            isAllowed = true;
                        }
                        if (!flagData->m_flags.m_unk0 && !flagData->m_flags.m_unk1 && g_IfAdvMngr &&
                            g_IfAdvMngr->m_center->m_state == 0) {
                            isAllowed = true;
                        }
                        if (!g_gfHomeMenu || !reinterpret_cast<const gfFileIOHandle*>(&g_gfHomeMenu->unkAC)->isReady()) {
                            isAllowed = false;
                        }
                        if (isAllowed) {
                            m_pausePlayerNo = playerNo;
                            m_pausePadNo = padNo;
                            while (g_gfHomeMenu && !g_gfHomeMenu->setBan(1, 1)) {
                                if (m_isStopRequest) {
                                    goto stop;
                                }
                                ST_OPERATOR_SAVE(m_sequence, 0x154);
                                return;
    case 0x154:;
                            }
                            g_gfHomeMenu->releaseResource();
                            gmAdvData* menuData = g_GameGlobal->m_advData;
                            if (!menuData->m_flags.m_unk5) {
                                IfAdvRadar* radar = lbl_805A0348;
                                if (radar) {
                                    updateRadar(radar);
                                }
                                if (menuData->m_saveRequest != 7) {
                                    IfAdvMngr* mngr = g_IfAdvMngr;
                                    if (mngr) {
                                        bool isFlagClear = menuData->m_flags.m_unk7 ? false : true;
                                        mngr->startPauseMenu(adKeepManager::getInstance()->getGlobalFlag(0x3E9), isFlagClear);
                                    }
                                    if (g_IfMngr) {
                                        g_IfMngr->startPauseMenu(m_pausePadNo, m_pausePlayerNo, m_pausePlayerNo, false);
                                    }
                                    m_isPauseMenuOpen = true;
                                    g_gfApplication->setPause(1, 1);
                                    updatePlayTime();
                                    g_gfPadSystem->m_gfRumble->HSD_PadRumblePauseAll();
                                    g_sndSystem->pause(true);
                                    g_sndSystem->playSE(static_cast<SndID>(0x22), -1, 0, 0, -1);
                                }
                            }
                        }
                    }
                }
            }
            ST_OPERATOR_SAVE(m_sequence, 0x16E);
            return;
        }
    stop:
        m_isEnableOperation = false;
        unk2C_b1 = true;
        ST_OPERATOR_SAVE(m_sequence, 0x176);
    }
}

void stOperatorInfoAdventure::startOperator() {
    m_isEnableOperation = true;
    m_sequence.m_tag = sNoTag[0];
    m_sequence.m_line = 0;
    gmAdvData::PadInfo defaultPadInfo;
    gmAdvData::PadInfo padInfo;
    gmAdvData::PadInfo currentPadInfo;
    if (g_GameGlobal->m_advData) {
        padInfo = g_GameGlobal->m_advData->m_padInfo[0];
    } else {
        defaultPadInfo.m_flag.m_isSet = false;
        defaultPadInfo.m_padNo = -1;
        padInfo = defaultPadInfo;
    }
    currentPadInfo = padInfo;
    m_pausePadNo = currentPadInfo.m_padNo;
}

// HYPOTHESIS: two (value, flag) pairs filled by the static initializer (same shape as other sora_melee units).
struct stOperatorInfoAdventurePair {
    u32 m_0;
    u32 m_4;
    stOperatorInfoAdventurePair(u32 first, u32 second) : m_0(first), m_4(second) { }
};
static stOperatorInfoAdventurePair g_stOperatorInfoAdventurePairA(0xff, 0);
static stOperatorInfoAdventurePair g_stOperatorInfoAdventurePairB(0xff, 1);

bool stOperatorInfoAdventure::isEnableOperation() {
    return m_isEnableOperation;
}

u32 stOperatorInfoAdventure::getEndType() {
    if (m_11d) {
        return 3;
    }
    return 1;
}

u32 stOperatorInfoAdventure::getErrorLevel() {
    return 0;
}

void stOperatorInfoAdventure::setPlayerCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersCursorStatus[index] && m_playersNameCursorStatus[index] == 0) {
        if (g_IfAdvMngr) {
            IfPlayer* player = g_IfAdvMngr->m_players[index];
            if (player->m_headCursorMode) {
                fn_800E5174(player, 0);
            }
        }
        m_98[index] = 0.0f;
    }
    m_playersCursorStatus[index] = status;
}

void stOperatorInfoAdventure::setPlayerNameCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersNameCursorStatus[index] && m_playersCursorStatus[index] == 0) {
        if (g_IfAdvMngr) {
            IfPlayer* player = g_IfAdvMngr->m_players[index];
            if (player->m_headCursorMode) {
                fn_800E5174(player, 0);
            }
        }
        m_98[index] = 0.0f;
    }
    m_playersNameCursorStatus[index] = status;
}

void stOperatorInfoAdventure::setPlayerLoupeStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the table lookups.
    int index = idx;
    if (status == 0 && m_playersLoupeStatus[index] == 1 && g_IfAdvMngr) {
        g_IfAdvMngr->m_players[index]->setLoupeVisible(false);
        g_IfAdvMngr->m_players[index]->unk2B0 = 0;
    }
    m_playersLoupeStatus[index] = status;
}

// HYPOTHESIS: an inline of the original (the name is not known): the position of an active fighter.
static inline bool getActiveFighterPos(int entryId, Vec3f* pos) {
    Fighter* fighter = g_ftManager->getFighter(entryId, -1);
    if (fighter == NULL) {
        return false;
    }
    if (!g_ftManager->isFighterActivate(entryId, -1)) {
        return false;
    }
    *pos = soExternalValueAccesser::getPos(fighter);
    return true;
}

// HYPOTHESIS: the loupe (off-screen bubble) update of the Subspace HUD and the shared HUD; the name is not known.
void stOperatorInfoAdventure::updatePlayerLoupe(bool active) {
    float zero = 0.0f;
    int numArrows = 0;
    for (int i = 0; i < 7; i++) {
        int player = m_condition->m_playersInitData[i].m_playerId;
        int entryId = g_ftManager->getEntryId(i);
        if (entryId == -1) {
            continue;
        }
        IfAdvMngr* advMngr = g_IfAdvMngr;
        if (advMngr) {
            if (active && m_playersLoupeStatus[player]) {
                if (!advMngr->m_players[player]->m_isLoupeVisible) {
                    advMngr->m_players[player]->setLoupeVisible(true);
                }
                advMngr->m_players[player]->setLoupePos((const nw4r::math::VEC3*)&g_ftManager->getFighterCenterPos(entryId, -1));
                if (g_ftManager->isDispLoupeArrow(entryId, -1)) {
                    Vec3f cameraPos(zero, zero, zero);
                    cameraPos = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
                    Vec3f fighterPos;
                    if (getActiveFighterPos(entryId, &fighterPos)) {
                        int mode = cameraPos.m_x < fighterPos.m_x ? 2 : 1;
                        if (mode != advMngr->m_players[player]->unk2B0) {
                            advMngr->m_players[player]->unk2B0 = mode;
                        }
                    }
                } else if (advMngr->m_players[player]->unk2B0 != 0) {
                    advMngr->m_players[player]->unk2B0 = 0;
                }
            } else {
                if (advMngr->m_players[player]->m_isLoupeVisible == true) {
                    advMngr->m_players[player]->setLoupeVisible(false);
                }
                if (advMngr->m_players[player]->unk2B0 != 0) {
                    advMngr->m_players[player]->unk2B0 = 0;
                }
            }
        }
        IfMngr* mngr = g_IfMngr;
        if (mngr) {
            if (active && m_playersLoupeStatus[player]) {
                mngr->m_ifPlayers[mngr->unk68[player]]->setLoupeVisible(true);
                mngr->m_ifPlayers[mngr->unk68[player]]->setLoupePos((const nw4r::math::VEC3*)&g_ftManager->getFighterCenterPos(entryId, -1));
                if (g_ftManager->isDispLoupeArrow(entryId, -1)) {
                    Vec3f cameraPos(zero, zero, zero);
                    cameraPos = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
                    Vec3f fighterPos;
                    if (getActiveFighterPos(entryId, &fighterPos)) {
                        int mode = cameraPos.m_x < fighterPos.m_x ? 2 : 1;
                        IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                        if (mode != ifPlayer->unk2B0) {
                            ifPlayer->unk2B0 = mode;
                        }
                    }
                    if (m_condition->m_playersInitData[i].m_state == 0) {
                        numArrows++;
                    }
                } else {
                    IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                    if (ifPlayer->unk2B0 != 0) {
                        ifPlayer->unk2B0 = 0;
                    }
                }
            } else {
                if (mngr->m_ifPlayers[mngr->unk68[player]]->m_isLoupeVisible == true) {
                    mngr->m_ifPlayers[mngr->unk68[player]]->setLoupeVisible(false);
                }
                IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                if (ifPlayer->unk2B0 != 0) {
                    ifPlayer->unk2B0 = 0;
                }
            }
        }
    }
    if (g_GameGlobal->m_advData->m_flags.m_unk0 == 1) {
        if (numArrows != 0) {
            if (m_114 < 0) {
                m_114 = g_sndSystem->playSE((SndID)0x11, -1, 0, 0, -1);
            }
        } else if (m_114 >= 0) {
            g_sndSystem->stopSE(m_114, 0);
            m_114 = -1;
        }
    }
}

// Updates the head cursors of the Subspace HUD and the shared HUD: hidden, normal, or blinking for a fighter with much
// damage.
void stOperatorInfoAdventure::updatePlayerCursor(bool active) {
    if (g_Stage && !g_Stage->unkEA) {
        return;
    }
    float delta = g_GameGlobal->getGameFrameDelta();
    for (int i = 0; i < 7; i++) {
        int entryId = g_ftManager->getEntryId(i);
        if (entryId == -1) {
            continue;
        }
        int player = m_condition->m_playersInitData[i].m_playerId;
        if (active && (m_playersCursorStatus[player] || m_72[player]) && m_playersNameCursorStatus[player]) {
            if (m_72[player]) {
                if (g_IfAdvMngr) {
                    fn_800E5174(g_IfAdvMngr->m_players[player], 1);
                    Vec3f pos = g_ftManager->getFighterCursorPos(entryId, -1);
                    g_IfAdvMngr->m_players[player]->setHeadCursorPos((const nw4r::math::VEC3*)&pos);
                }
                if (g_IfMngr) {
                    fn_800E5174(g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]], 1);
                    Vec3f pos = g_ftManager->getFighterCursorPos(entryId, -1);
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]]->setHeadCursorPos((const nw4r::math::VEC3*)&pos);
                }
            } else {
                if (g_IfAdvMngr) {
                    if (m_playerDamage[i] >= 50) {
                        fn_800E5174(g_IfAdvMngr->m_players[player], m_98[player] < 120.0f ? 1 : 2);
                    } else {
                        fn_800E5174(g_IfAdvMngr->m_players[player], 1);
                    }
                    Vec3f pos = g_ftManager->getFighterCursorPos(entryId, -1);
                    g_IfAdvMngr->m_players[player]->setHeadCursorPos((const nw4r::math::VEC3*)&pos);
                }
                if (g_IfMngr) {
                    if (m_playerDamage[i] >= 50) {
                        fn_800E5174(g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]], m_98[player] < 120.0f ? 1 : 2);
                    } else {
                        fn_800E5174(g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]], 1);
                    }
                    Vec3f pos = g_ftManager->getFighterCursorPos(entryId, -1);
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]]->setHeadCursorPos((const nw4r::math::VEC3*)&pos);
                }
                m_98[player] += delta;
                if (240.0f <= m_98[player]) {
                    m_98[player] -= 240.0f;
                }
            }
        } else {
            if (g_IfAdvMngr) {
                fn_800E5174(g_IfAdvMngr->m_players[player], 0);
            }
            if (g_IfMngr) {
                fn_800E5174(g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]], 0);
            }
            m_98[player] = 0.0f;
        }
    }
}

void stOperatorInfoAdventure::renderDebug() {
    gfTask::renderDebug();
}

void stOperatorInfoAdventure::stopOperatorRequest() {
    m_isStopRequest = true;
}
