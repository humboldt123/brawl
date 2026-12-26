#include <ft/ft_manager.h>
#include <gm/gm_global_mode_melee.h>
#include <if/if_mngr.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_info.h>
#include <types.h>

extern "C" {
int fn_80110310(int* trigger, int* padNo);
void fn_800E5174(IfPlayer* player, int mode);
extern u8 lbl_27_bss_59D8;
}

// HYPOTHESIS: IfMngr maps a player index to its IfPlayer slot through the bytes at 0x68 (unk68 in the local IfMngr
// header).

// HYPOTHESIS: two (value, flag) pairs filled by the static initializer (same shape as other sora_melee units).
struct stOperatorInfoPair {
    u32 m_0;
    u32 m_4;
    stOperatorInfoPair(u32 first, u32 second) : m_0(first), m_4(second) { }
};

static stOperatorInfoPair g_stOperatorInfoPairA(0xff, 0);
static stOperatorInfoPair g_stOperatorInfoPairB(0xff, 1);

#include <cm/cm_camera_controller.h>
#include <gf/gf_camera.h>
#include <gf/gf_scene.h>
#include <it/it_manager.h>

stOperatorInfo::stOperatorInfo(const char* name) : stOperator(name) {
    m_bb = 0;
    m_bc = 1;
    m_c0 = 0;
    m_c4 = 0;
    m_c8 = 0xFF;
    m_cc = 0xFF;
    m_10c = 0;
    m_110 = 170.0f;
    m_114 = -1;
    m_119 = false;
    lbl_27_bss_59D8 = 1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_loaderPlayers[i] = NULL;
        m_playersCursorStatus[i] = 0;
        m_playersNameCursorStatus[i] = 0;
        m_72[i] = 0;
        m_7c[i] = 0;
        m_98[i] = 0.0f;
        m_playersLoupeStatus[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        m_ec[i] = -1;
    }
    if (g_ftManager) {
        m_110 = g_ftManager->getFighterCursorForceDispDistance();
    }
    m_118 = m_condition->m_meleeInitData.m_gameMode != 9 && m_condition->m_meleeInitData.m_gameMode != 0x12;
}

int stOperatorInfo::getPauseTriggerAndPadNo() {
    int trigger;
    int padNo;
    fn_80110310(&trigger, &padNo);
    return trigger;
}

void stOperatorInfo::setLocalPlayerPadMask() {
    if (m_c0 & 0x80) {
        m_cc = 0xff;
        return;
    }
    m_cc = 0;
    u8 mode = m_condition->m_meleeInitData.m_gameMode;
    if (mode != Game_Mode_Melee && mode != Game_Mode_Tournament) {
        for (int i = 0; i < 4; i++) {
            gmPlayerInitData* data = &m_condition->m_playersInitData[i];
            if (static_cast<u8>(data->_0x3C[1]) != 0) {
                m_cc |= 1 << (static_cast<u8>(data->_0x3C[1]) - 1);
                m_ec[static_cast<u8>(data->_0x3C[1])] = i;
            }
        }
    }
    if (m_cc == 0) {
        m_cc = 0xff;
    }
}

void stOperatorInfo::setLocalPlayerPadMaskWifi() {
    if (m_c0 & 0x80) {
        m_c8 = 0xff;
        m_cc = 0xff;
        return;
    }
    m_c8 = 0;
    m_cc = 0;
    for (int i = 0; i < 4; i++) {
        gmPlayerInitData* data = &m_condition->m_playersInitData[i];
        if (static_cast<u8>(data->_0x3C[1]) != 0) {
            m_c8 |= 1 << i;
            m_cc |= 1 << (static_cast<u8>(data->_0x3C[1]) - 1);
            m_ec[static_cast<u8>(data->_0x3C[1])] = i;
        }
    }
    if (m_cc == 0) {
        m_cc = 0xff;
    }
    if (m_c8 == 0) {
        m_c8 = 0xff;
    }
}

void stOperatorInfo::lockPlayer() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (m_loaderPlayers[i] && m_loaderPlayers[i]->isEntity()) {
            m_loaderPlayers[i]->lockEntity();
        }
    }
}

void stOperatorInfo::unlockPlayer() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (m_loaderPlayers[i] && m_loaderPlayers[i]->isEntity()) {
            m_loaderPlayers[i]->unlockEntity();
        }
    }
}

void stOperatorInfo::setPlayerCursorClear(u8 index) {
    IfPlayer* player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[index])];
    if (player->m_headCursorMode) {
        fn_800E5174(player, 0);
    }
    m_playersCursorStatus[index] = 0;
    m_playersNameCursorStatus[index] = 0;
}

void stOperatorInfo::setPlayerCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersCursorStatus[index] && m_playersNameCursorStatus[index] == 0) {
        IfPlayer* player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[index])];
        if (player->m_headCursorMode) {
            fn_800E5174(player, 0);
        }
        m_98[index] = 0.0f;
    }
    m_playersCursorStatus[index] = status;
}

void stOperatorInfo::setPlayerNameCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersNameCursorStatus[index] && m_playersCursorStatus[index] == 0) {
        IfPlayer* player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[index])];
        if (player->m_headCursorMode) {
            fn_800E5174(player, 0);
        }
        m_98[index] = 0.0f;
    }
    m_playersNameCursorStatus[index] = status;
}

void stOperatorInfo::setPlayerLoupeStatus(u8 index, u8 status) {
    if (status == 0 && status != m_playersLoupeStatus[index]) {
        IfPlayer* player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[index])];
        if (player->m_isLoupeVisible) {
            player->setLoupeVisible(false);
        }
        player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[index])];
        if (player->unk2B0) {
            player->unk2B0 = 0;
        }
    }
    m_playersLoupeStatus[index] = status;
}

void stOperatorInfo::clearPlayerCursor() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_playersCursorStatus[i] = 0;
        m_playersNameCursorStatus[i] = 0;
        m_72[i] = 0;
        m_7c[i] = 0;
        m_98[i] = 0.0f;
        m_playersLoupeStatus[i] = 0;
    }
    if (g_IfMngr && g_ftManager) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (g_ftManager->getEntryId(i) != -1) {
                u8 playerId = m_condition->m_playersInitData[i].m_playerId;
                IfPlayer* player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[playerId])];
                if (player->m_isLoupeVisible) {
                    player->setLoupeVisible(false);
                }
                player = g_IfMngr->m_ifPlayers[static_cast<u8>(g_IfMngr->unk68[playerId])];
                if (player->unk2B0) {
                    player->unk2B0 = 0;
                }
            }
        }
    }
    if (m_114 >= 0) {
        g_sndSystem->stopSE(m_114, 0);
        m_114 = -1;
    }
}

// HYPOTHESIS: the angle of the 3D projection that muG3dProjection sets.
extern "C" float lbl_805A02C8;
// HYPOTHESIS: whether the camera shows the fighters from a normal view (the HUD cursors may be drawn).
extern "C" int fn_8009C8C0(CameraController* controller);

static inline IfPlayer* getIfPlayer(int player) {
    return g_IfMngr->m_ifPlayers[g_IfMngr->unk68[player]];
}

static inline void setHeadCursorPos(int player, int entryId) {
    Vec3f pos = g_ftManager->getFighterCursorPos(entryId, -1);
    getIfPlayer(player)->setHeadCursorPos(reinterpret_cast<nw4r::math::VEC3*>(&pos));
}

static inline void setLoupePos(int player, int entryId) {
    Vec3f pos = g_ftManager->getFighterCenterPos(entryId, -1);
    getIfPlayer(player)->setLoupePos(reinterpret_cast<nw4r::math::VEC3*>(&pos));
}

static inline void clearLoupeArrow(int player) {
    IfPlayer* ifPlayer = getIfPlayer(player);
    if (ifPlayer->unk2B0 != 0) {
        ifPlayer->unk2B0 = 0;
    }
}

void stOperatorInfo::updatePlayerCursor(bool active) {
    int forceMode;
    int soundCount, i, entry, player;
    if (g_IfMngr == NULL || g_ftManager == NULL)
        return;
    if (active != 0) {
        active = 0;
        if (fn_8009C8C0(CameraController::getInstance()) != 0 &&
            itManager::getInstance()->getItemNum((itKind)0xA0) == 0)
            active = 1;
    }
    // MATCH-ONLY: nothing reads this 30.0f, but the literal pool of the original has it between the constructor's and the 1.0f.
    float unused = 30.0f;
    gfCameraManager* camera = gfCameraManager::getManager();
    if (camera != 0) {
        float h = camera->m_cameras[0].unkD0;
        float w = camera->m_cameras[0].unkCC;
        float edge = w * h;
        float value;
        if (m_10c)
            value = m_110;
        else
            value = 1.0f + m_110;
        m_10c = value < edge;
    } else {
        m_10c = 0;
    }
    soundCount = 0;
    forceMode = (u32)__cntlzw(m_condition->m_meleeInitData.m_isStamina) >> 5;
    for (i = 0; i < 7; ++i) {
        entry = g_ftManager->getEntryId(i);
        if (entry != -1) {
            player = m_condition->m_playersInitData[i].m_playerId;
            int condition = 0;
            int enabled = !m_condition->m_playersInitData[i].m_isSpycloak;
            int first = 0;
            if (enabled && m_playersNameCursorStatus[player] != 0)
                first = 1;
            if (first) {
                int second = 0;
                if (m_72[player] != 0 ||
                    m_7c[player] > 0 ||
                    m_10c != 0)
                    second = 1;
                if (second)
                    condition = 1;
            }
            int alternate = enabled && m_playersCursorStatus[player] != 0;
            if (active && (alternate || condition)) {
                if (condition) {
                    if (getIfPlayer(player)->m_headCursorMode != 1)
                        fn_800E5174(getIfPlayer(player), 1);
                    setHeadCursorPos(player, entry);
                    s32* timer = &m_7c[player];
                    if (*timer > 0)
                        --*timer;
                } else {
                    if (forceMode && m_playerDamage[i] >= 0x32) {
                        int mode = m_98[player] < 120.0f ? 1 : 2;
                        if (mode != getIfPlayer(player)->m_headCursorMode)
                            fn_800E5174(getIfPlayer(player), mode);
                        m_98[player] += 1.0f;
                        if (240.0f <= m_98[player])
                            m_98[player] -= 240.0f;
                    } else if (getIfPlayer(player)->m_headCursorMode != 1) {
                        fn_800E5174(getIfPlayer(player), 1);
                    }
                    setHeadCursorPos(player, entry);
                }
            } else {
                if (getIfPlayer(player)->m_headCursorMode != 0)
                    fn_800E5174(getIfPlayer(player), 0);
                m_98[player] = 0.0f;
            }
            if (active && m_118 && m_playersLoupeStatus[player]) {
                if (getIfPlayer(player)->m_isLoupeVisible == 0)
                    getIfPlayer(player)->setLoupeVisible(true);
                setLoupePos(player, entry);
                if (g_ftManager->isDispLoupeArrow(entry, -1)) {
                    int mode;
                    // MATCH-ONLY: puts the positive angle into the literal pool before the negative one.
                    float maxAngle = 1.5707964f;
                    int side = lbl_805A02C8 < -1.5707964f;
                    if (!side)
                        side = 1.5707964f < lbl_805A02C8;
                    if (!side)
                        side = (*(int*)((unsigned char*)g_gfSceneRoot + 0x64) >> 24) != 0;
                    if (side) {
                        if (0.0f > g_ftManager->getFighterScreenX(entry, -1))
                            mode = 2;
                        else
                            mode = 1;
                    } else {
                        if (0.0f > g_ftManager->getFighterScreenX(entry, -1))
                            mode = 1;
                        else
                            mode = 2;
                    }
                    // MATCH-ONLY: the byte view of g_IfMngr->m_ifPlayers[unk68[player]] gives mode the original register.
                    unsigned char* hud = (unsigned char*)g_IfMngr;
                    IfPlayer* pane = *(IfPlayer**)(hud + hud[player + 0x68] * 4 + 0x4C);
                    if (mode != pane->unk2B0)
                        pane->unk2B0 = mode;
                    if (m_condition->m_playersInitData[i].m_state == 0)
                        ++soundCount;
                } else {
                    clearLoupeArrow(player);
                }
            } else {
                if (getIfPlayer(player)->m_isLoupeVisible != 0)
                    getIfPlayer(player)->setLoupeVisible(false);
                clearLoupeArrow(player);
            }
            if (active && m_c4 && getIfPlayer(player)->unk554 > 0) {
                Vec3f markerPos = g_ftManager->getFighterCursorPos(entry, -1);
                getIfPlayer(player)->setApealCommentBalloonPos(reinterpret_cast<nw4r::math::VEC3*>(&markerPos));
            }
        }
    }
    if (soundCount != 0) {
        if (m_114 < 0)
            m_114 =
                g_sndSystem->playSE((SndID)0x11, -1, 0, 0, -1);
    } else if (m_114 >= 0) {
        g_sndSystem->stopSE(m_114, 0);
        m_114 = -1;
    }
}

void stOperatorInfo::checkOnamaeForcePut() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        gmPlayerInitData* data = &m_condition->m_playersInitData[i];
        if (data->m_state != 3) {
            u8 playerId = data->m_playerId;
            m_72[playerId] = data->m_0x1C_5 && !data->m_isSpycloak;
        }
    }
}

void stOperatorInfo::startEventCursor() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (!m_condition->m_playersInitData[i].m_isSpycloak) {
            if (m_condition->m_playersInitData[i].m_state == 0) {
                m_7c[m_condition->m_playersInitData[i].m_playerId] = 180;
            }
            if (m_condition->m_playersInitData[i].m_state == 1) {
                m_7c[m_condition->m_playersInitData[i].m_playerId] = 300;
            }
        }
    }
}

void stOperatorInfo::processEnd() {
    if (m_119) {
        updatePlayerCursor(m_11a);
        m_119 = false;
    }
}

bool stOperatorInfo::isError() {
    return false;
}

u32 stOperatorInfo::getErrorLevel() {
    return 0;
}

u32 stOperatorInfo::getEndType() {
    return 1;
}

bool stOperatorInfo::isEnableOperation() {
    return true;
}

void stOperatorInfo::stopOperatorRequest() { }

void stOperatorInfo::startOperator() { }

void stOperatorInfo::processBegin() { }

stOperatorInfo::~stOperatorInfo() { }
