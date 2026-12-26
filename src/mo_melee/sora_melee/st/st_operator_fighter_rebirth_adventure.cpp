#define ST_ADVENTURE2_IMPL // opt-in: the adventure forms of Stage's virtuals and the 64-bit counters of gmAdvData
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adventure.h>
#include <ft/ft_manager.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <revolution/OS/OSTime.h>
#include <sq/sq_setup.h>
#include <st/loader/st_loader_player.h>
#include <st/stage.h>
#include <st/operator/st_operator_fighter_rebirth_adventure.h>
#include <types.h>

// The slot of the fighters in the character list of the adventure (0x23: none), as in stAdventure2.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

stOperatorFighterRebirthAdventure::stOperatorFighterRebirthAdventure() :
    unk54(0), unk5C(0), unk60(0), unk64(0) {
    m_state = 0;
    m_rebirthFrames = 0.0f;
    unk58 = 60;
}

stOperatorFighterRebirthAdventure::~stOperatorFighterRebirthAdventure() { }

void stOperatorFighterRebirthAdventure::startOperator() {
    m_state = 1;
    m_rebirthCounter = m_rebirthFrames;
}

void stOperatorFighterRebirthAdventure::resetRebirth() {
    u8 stateIndex = m_state + 0xFF;
    if (stateIndex <= 1) {
        gmPlayerInitData* initData = unk50->getWatchPlayerInitData();
        initData->m_characterKind = unk64;
    }
    m_state = 0;
}

// The adventure modes in which the helper (2P) does not star-warp in (the same inline as stAdventure2's).
static inline bool isSpecialRestartMode() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (adv != NULL) {
        if (!(adv->m_mode != 1 && adv->m_mode != 2 && adv->m_mode != 3)) {
            return true;
        }
    }
    return false;
}

// 2P presses Start to star-warp in as the helper; the button is armed again 60 frames after a warp.
void stOperatorFighterRebirthAdventure::fighterRebirth2POnStartButton() {
    gmAdvData::PadInfo defaultPadInfo;
    gmAdvData::PadInfo padInfo;
    gmAdvData::PadInfo currentPadInfo;
    if (g_GameGlobal->m_advData) {
        padInfo = g_GameGlobal->m_advData->m_padInfo[1];
    } else {
        defaultPadInfo.m_flag.m_isSet = false;
        defaultPadInfo.m_padNo = -1;
        padInfo = defaultPadInfo;
    }
    currentPadInfo = padInfo;
    if (currentPadInfo.m_padNo != -1 && g_GameGlobal->m_advData->unk606_7 == 1) {
        gfPadStatus status;
        g_gfPadSystem->getGamePadStatus(currentPadInfo.m_padNo, &status);
        if (unk54) {
            if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
                if (!isSpecialRestartMode() && !g_GameGlobal->m_advData->m_flags.m_unk0 &&
                    unk50->m_playerId == 1 && g_Stage != NULL &&
                    g_Stage->helperStarWarp(true) == true) {
                    unk54 = false;
                }
            }
        } else {
            unk5C++;
            if (unk5C >= 60) {
                unk5C = 0;
                unk54 = true;
            }
        }
    }
}

// HYPOTHESIS: cmAdventureController's setter of the target position, and warpTarget (see st_adventure2).
extern "C" void fn_800A4200(cmAdventureController* controller, const Vec3f* pos);
extern "C" void fn_800A58C0(cmAdventureController* controller, Vec2f* pos, int useOffset, float lr);

static inline int getCharKindSlot(int kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

static inline int isEventRestart() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (adv != NULL && adv->m_flags.m_unk1) {
        return 1;
    }
    return 0;
}

static inline void advanceCharList(gmAdvData::CharList* list) {
    u8 next = list->m_index + 1;
    list->m_index = next >= list->m_num ? 0 : next;
}

// Takes the next fighter of the list; not the one of the other player in a game of two.
static inline u8 takeNextCharKind(int player) {
    int otherKind = g_GameGlobal->m_modeMelee->m_playersInitData[player ^ 1].m_characterKind;
    gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
    list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
    if (g_GameGlobal->m_advData->unk606_7) {
        if (getCharKindSlot(otherKind) == getCharKindSlot(list->m_kinds[list->m_index])) {
            advanceCharList(list);
        }
    }
    return list->m_kinds[list->m_index++];
}

// Gives a player the costume of its fighter.
static inline void setCostume(gmGlobalModeMelee* melee, int player, int costume) {
    melee->m_playersInitData[player].m_colorFileNo = sqGetColorFileNo(melee->m_playersInitData[player].m_characterKind, costume);
    melee->m_playersInitData[player].m_colorNo = costume;
}

// Takes the first of the waiting slots.
static inline bool popSlot() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (static_cast<s8>(adv->unk5FA) > 0) {
        for (int i = 0; i < static_cast<s8>(adv->unk5FA) - 1; i++) {
            adv->m_slots[i].m_id = adv->m_slots[i + 1].m_id;
            adv->m_slots[i].m_value = adv->m_slots[i + 1].m_value;
        }
        gmAdvData::Slot* last = &adv->m_slots[static_cast<s8>(adv->unk5FA) - 1];
        last->m_id = -1;
        last->m_value = 0xFF;
        adv->unk5FA--;
        return true;
    }
    return false;
}

// HYPOTHESIS: inlines of the adventure data, as in scAdvVisual and adAutoSave::init.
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

// The second player leaves the game.
static inline void endHelper() {
    if (!g_GameGlobal->m_advData->m_flags.m_unk0) {
        if (g_GameGlobal->m_advData->m_flags.m_unk3) {
            updatePlayTime();
            g_GameGlobal->m_advData->m_flags.m_unk3 = false;
        }
        g_GameGlobal->m_advData->unk606_7 = false;
    }
}

// Is the fighter of a player, in its first costume, in the game already?
static inline bool isCostumeUsed(gmGlobalModeMelee* melee, int player) {
    bool isUsed = false;
    int i = 0;
    if (player == 0) {
        i = 2;
    }
    for (; i < 4; i++) {
        gmPlayerInitData* other = &melee->m_playersInitData[i];
        if (i != player && other->m_state != 3 && other->m_characterKind == melee->m_playersInitData[player].m_characterKind &&
            !other->m_0x1D_4 && !other->m_0x1D_3 && static_cast<u8>(other->m_colorNo) == 0) {
            isUsed = true;
            break;
        }
    }
    return isUsed;
}

// Brings a fighter that lost back into the adventure: picks the next fighter of the list, waits, moves the camera and
// enters it.
void stOperatorFighterRebirthAdventure::processBegin() {
    if (m_isPause == true) {
        return;
    }
    if (m_isExit == true) {
        return;
    }
    if (!unk50) {
        return;
    }
    gmPlayerInitData* initData = unk50->getWatchPlayerInitData();
    if (!initData) {
        return;
    }
    fighterRebirth2POnStartButton();
    if (!m_state) {
        return;
    }
    gmAdvData* adv = g_GameGlobal->m_advData;
    switch (m_state) {
        case 1:
            if (adv->m_charList.m_index >= adv->m_charList.m_num) {
                adv->m_charList.m_index = 0;
            }
            unk64 = takeNextCharKind(initData->m_playerId);
            if (!g_GameGlobal->m_advData->m_flags.m_unk0 && !g_GameGlobal->m_advData->m_flags.m_unk1) {
                setCostume(g_GameGlobal->m_modeMelee, unk50->m_playerId, 0);
            }
            if (!popSlot() && static_cast<int>(unk50->m_playerId) == 1) {
                m_state = 0;
                m_rebirthFrames = 0.0f;
                g_GameGlobal->m_advData->unk606_5 = true;
                g_Stage->initializeFighterAttackRatio(0, 1.0f);
                endHelper();
            }
            if (adv->m_charList.m_index >= adv->m_charList.m_num) {
                adv->m_charList.m_index = 0;
            }
            // The fighters that a Pokemon Trainer brings (Charizard, Squirtle, Ivysaur).
            if (initData->m_characterKind == 0x1D || initData->m_characterKind == 0x1F || initData->m_characterKind == 0x21) {
                if (unk64 != 0x1D && unk64 != 0x1F && unk64 != 0x21) {
                    g_ftManager->disappearTrainer(g_ftManager->getEntryId(unk50->m_playerId));
                } else if (unk64 == 0x1D || unk64 == 0x1F || unk64 == 0x21) {
                    unk64 = initData->m_characterKind;
                }
            }
            initData->m_startDamage = initData->m_0x20;
            unk60 = 0;
            adv->m_flags.m_unk6 = true;
            m_state = 2;
            break;
        case 2:
            unk60 += g_GameGlobal->getGameFrameDelta();
            if (unk60 >= 90) {
                unk60 = 0;
                m_state = 3;
            }
            break;
        case 3: {
            if (!adv->m_flags.m_unk0 && !adv->m_flags.m_unk1) {
                initData->m_characterKind = unk64;
                gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
                int player = unk50->m_playerId;
                if (isCostumeUsed(melee, player)) {
                    setCostume(melee, player, 1);
                } else {
                    setCostume(melee, player, 0);
                }
            }
            m_state = 4;
            cmAdventureController* controller =
                static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
            gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
            Vec3f pos;
            pos.m_x = camera->m_targetPos.m_x;
            pos.m_y = camera->m_targetPos.m_y;
            pos.m_z = camera->m_targetPos.m_z;
            fn_800A4200(controller, &pos);
            break;
        }
        case 4:
            m_rebirthCounter -= g_GameGlobal->getGameFrameDelta();
            if (m_rebirthCounter < 0.0f) {
                m_rebirthCounter = 0.0f;
            }
            if (0.0f == m_rebirthCounter) {
                m_state = 5;
            }
            break;
        case 5: {
            if (unk50->isEmpty() == true || !unk50->isLoad()) {
                break;
            }
            if (unk50->m_playerId == 0) {
                gmPlayerInitData* player = unk50->getWatchPlayerInitData();
                if (player) {
                    Vec3f pos(0.0f, 0.0f, 0.0f);
                    if (g_Stage) {
                        g_Stage->getFighterReStartPos(&pos, player->m_startPointIdx);
                    }
                    cmAdventureController* controller =
                        static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
                    if (controller && controller->unk9_mode == 0) {
                        fn_800A4200(controller, &pos);
                        if (CameraController::getInstance()->m_currentControllerKind == CameraController::Adventure) {
                            Vec2f target;
                            target.m_x = pos.m_x;
                            target.m_y = pos.m_y;
                            fn_800A58C0(controller, &target, 1, static_cast<s8>(player->m_0x9));
                        }
                    }
                }
            }
            u8 kind = 2;
            if (isEventRestart()) {
                kind = 3;
            }
            unk50->entryEntityRebirthAdventure(kind);
            adv->m_flags.m_unk6 = false;
            m_state = 0;
            break;
        }
    }
}
