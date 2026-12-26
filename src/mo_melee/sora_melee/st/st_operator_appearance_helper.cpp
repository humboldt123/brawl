// BYTES: the time stamp of the adventure data is a 64-bit store, and the attack ratio call passes the player and the ratio;
// the shared headers show both only under this switch.
#define ST_ADVENTURE2_IMPL
#include <ft/ft_manager.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <if/if_adv_gauge.h>
#include <if/if_adv_mngr.h>
#include <if/if_player.h>
#include <ip/ip_padconfig.h>
#include <mu/menu.h>
#include <revolution/OS.h>
#include <st/operator/st_operator_appearance_helper.h>
#include <st/stage.h>
#include <types.h>

// TODO: clean up - the symbol takes three integers, the callers pass one (see sq_lib.cpp).
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int kind);

// HYPOTHESIS: a character kind to slot table (44 kinds; 0x23 for kinds outside it), the same as in st_adventure2.cpp. The
// values group the transforming fighters (Zelda/Sheik, Samus/Zero Suit Samus, the Pokemon Trainer's Pokemon) under one slot.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

static inline s8 getNextKind(const gmAdvData::CharList& list) {
    return list.m_kinds[list.m_index];
}

static inline int getCharKindSlot(int kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

// Shows or hides the "press start" of the second player on the adventure gauge. HYPOTHESIS: an inline member of IfAdvMngr.
static inline void setPressStart(IfAdvMngr* mngr, bool isShown) {
    if (mngr) {
        mngr->unk48_40 = isShown;
        if (mngr->m_gauge) {
            if (mngr->unk48_40 == 1) {
                mngr->m_gauge->addPressStart(IfPlayer::getPlayerLocator());
            } else {
                mngr->m_gauge->removePressStart(IfPlayer::getPlayerLocator());
            }
        }
    }
}

extern "C" void fn_27_245178(stOperatorAppearanceHelper* self, u8 state);

// Lets a second player join the adventure: waits for the start button on another pad, takes over the pad and its button
// settings, picks the fighter and brings it in when it is loaded.
void stOperatorAppearanceHelper::processBegin() {
    if (isPause() || isExit()) {
        return;
    }
    gmAdvData* advData = g_GameGlobal->m_advData;
    switch (m_step) {
    case Step_Idle:
        break;
    case Step_WaitStart:
        if (!(advData->m_flags.m_unk0 | advData->m_flags.m_unk1) && !advData->unk606_7 && (s8)advData->unk5FA >= 1) {
            for (int padNo = 0; padNo < 8; padNo++) {
                if (padNo == g_GameGlobal->m_advData->m_padInfo[0].m_padNo) {
                    continue;
                }
                gfPadStatus status;
                g_gfPadSystem->getSysPadStatus(padNo, &status);
                if (!((status.m_buttonsCurrentFrame2.bits & gfPadButtons::Start))) {
                    continue;
                }
                if (!m_isEnable || advData->m_flags.m_unk5 || g_GameGlobal->m_advData->m_saveRequest == 7) {
                    continue;
                }
                u8 type = status.m_controllerType;
                if (g_GameGlobal->m_advData) {
                    g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_controllerType = type;
                    g_GameGlobal->m_advData->m_padInfo[1].m_padNo = padNo;
                }
                g_GameGlobal->m_advData->m_flags.m_unk2 = true;
                g_GameGlobal->m_advData->unk606_7 = true;
                u8 nameIndex = g_GameGlobal->m_advData->unk601;
                ipButtonConfig defaultConfig;
                buttonConfigInit(&defaultConfig);
                const ipButtonConfig* config;
                bool isRumble;
                if (nameIndex != 0x78) {
                    config = g_GameGlobal->getButtonConfig(nameIndex);
                    isRumble = g_GameGlobal->getNameRumbleSwitch(nameIndex);
                } else {
                    config = &defaultConfig;
                    isRumble = g_GameGlobal->getGlobalRecordMenuDatap()->m_unk10[padNo] != 0; // the rumble setting of the pad
                }
                gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
                melee->m_playersInitData[1].m_0x1B_6 = isRumble;
                int motorMask = 0;
                if (melee->m_playersInitData[0].m_0x1B_6) {
                    motorMask |= 1;
                }
                if (melee->m_playersInitData[1].m_0x1B_6) {
                    motorMask |= 2;
                }
                g_gfPadSystem->maskMotor(static_cast<u8>(motorMask) ^ 0xFF);
                ipPadConfig::getInstance()->setButtonConfig(1, padNo, config);
                ipPadConfig::getInstance()->createPadNo2PlayerNoTable();
                m_step = Step_Setup;
            }
        }
        if (m_step != Step_Setup) {
            break;
        }
        // FALL-THROUGH
    case Step_Setup: {
        if (advData->m_flags.m_unk6 == true) {
            break;
        }
        advData = g_GameGlobal->m_advData;
        if (!advData->m_flags.m_unk3) {
            advData->m_totalStamp = OSGetTime();
            g_GameGlobal->m_advData->m_flags.m_unk3 = true;
        }
        fn_27_245178(this, 0);
        m_step = Step_WaitLoad;
        break;
    }
    case Step_WaitLoad: {
        if (advData->m_flags.m_unk6 == true) {
            break;
        }
        if (!isReadyToEnter()) {
            break;
        }
        m_loader->getWatchPlayerInitData()->m_startDamage = 0;
        bool isHudReady = true;
        if (g_IfAdvMngr != NULL && g_IfAdvMngr->m_players[0] == NULL) {
            isHudReady = false;
        }
        if (isHudReady) {
            m_loader->entryEntityRebirthAdventure(2);
        }
        setPressStart(g_IfAdvMngr, false);
        g_ftManager->getEntryId(1);
        if (g_GameGlobal->m_advData->m_saveRequest == 7) {
            // The second player starts with the operation status of the first one.
            int entryId = g_ftManager->getEntryId(0);
            int helperEntryId = g_ftManager->getEntryId(1);
            int status = 1;
            if (entryId != -1) {
                status = g_ftManager->getFighterOperationStatus(entryId);
            }
            if (helperEntryId != -1) {
                g_ftManager->setFighterOperationStatus(helperEntryId, status);
            }
        }
        float ratio = 0.6f;
        g_Stage->initializeFighterAttackRatio(0, ratio);
        g_Stage->initializeFighterAttackRatio(1, ratio);
        g_GameGlobal->m_advData->unk606_5 = false;
        m_step = Step_Entered;
        break;
    }
    case Step_Entered:
        m_step = Step_WaitStart;
        break;
    }
}

void stOperatorAppearanceHelper::startOperator() {
    m_step = Step_WaitStart;
    gmAdvData* advData = g_GameGlobal->m_advData;
    if ((s8)advData->unk5FA >= 1 && !advData->unk606_7) {
        setPressStart(g_IfAdvMngr, true);
    }
}

void stOperatorAppearanceHelper::endOperator() {
    setPressStart(g_IfAdvMngr, false);
    m_isEnable = false;
}

// Takes the first entry of the waiting list of the adventure data; false when the list is empty.
static inline bool popWaitingSlot(gmAdvData* advData) {
    if ((s8)advData->unk5FA > 0) {
        for (int i = 0; i < (s8)advData->unk5FA - 1; i++) {
            advData->m_slots[i].m_id = advData->m_slots[i + 1].m_id;
            advData->m_slots[i].m_value = advData->m_slots[i + 1].m_value;
        }
        gmAdvData::Slot& last = advData->m_slots[(s8)advData->unk5FA - 1];
        last.m_id = -1;
        last.m_value = 0xFF;
        advData->unk5FA--;
        return true;
    }
    return false;
}

// Another player of the first four already uses this fighter in its first color.
static inline bool isFirstColorUsed(const gmGlobalModeMelee* melee, int playerNo) {
    int i;
    const gmPlayerInitData* player = melee->m_playersInitData;
    bool isUsed = false;
    for (i = 0; i < 4; player++, i++) {
        const gmPlayerInitData& other = *player;
        if (i != playerNo && other.m_state != 3 && melee->m_playersInitData[1].m_characterKind == other.m_characterKind &&
            !other.m_0x1D_4 && !other.m_0x1D_3 && static_cast<u8>(other.m_colorNo) == 0) {
            isUsed = true;
            break;
        }
    }
    return isUsed;
}

static inline int getColorFileNo(u8 characterKind, int color) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(characterKind);
    if (selchKind == 0x28) {
        return 0;
    }
    return muMenu::getFighterColorFileNo(selchKind, color);
}

// Sets up the second player with the next fighter of the adventure's list, its pad and a color that is not in use.
extern "C" void fn_27_245178(stOperatorAppearanceHelper* self, u8 state) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (!popWaitingSlot(g_GameGlobal->m_advData)) {
        return;
    }
    int firstKind = melee->m_playersInitData[0].m_characterKind;
    gmAdvData::CharList& list = g_GameGlobal->m_advData->m_charList;
    list.m_index = list.m_index >= list.m_num ? 0 : list.m_index;
    if (g_GameGlobal->m_advData->unk606_7) {
        if (getCharKindSlot(firstKind) == getCharKindSlot(getNextKind(list))) {
            u8 next = list.m_index + 1;
            list.m_index = next >= list.m_num ? 0 : next;
        }
    }
    u8 kind = list.m_kinds[list.m_index++];
    melee->m_playersInitData[1].m_state = state;
    melee->m_playersInitData[1].m_characterKind = kind;

    gmAdvData::PadInfo noPad;
    gmAdvData::PadInfo info;
    gmAdvData::PadInfo pad;
    if (g_GameGlobal->m_advData) {
        info = g_GameGlobal->m_advData->m_padInfo[1];
    } else {
        noPad.m_flag.m_isSet = false;
        noPad.m_padNo = -1;
        info = noPad;
    }
    pad = info;
    int padNo = pad.m_padNo;
    melee->m_playersInitData[1].m_controllerNo = padNo + 1;
    melee->m_playersInitData[1].m_padNo = padNo + 1;

    if (isFirstColorUsed(melee, 1)) {
        melee->m_playersInitData[1].m_colorFileNo = getColorFileNo(melee->m_playersInitData[1].m_characterKind, 1);
        melee->m_playersInitData[1].m_colorNo = 1;
    } else {
        melee->m_playersInitData[1].m_colorFileNo = getColorFileNo(melee->m_playersInitData[1].m_characterKind, 0);
        melee->m_playersInitData[1].m_colorNo = 0;
    }
}

stOperatorAppearanceHelper::~stOperatorAppearanceHelper() { }
