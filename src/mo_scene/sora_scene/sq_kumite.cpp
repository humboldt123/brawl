#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define MU_SELCHAR_UNIT_DECLS // opt-in: gmSelCharData::m_kumiteType, see include/gm/gm_sel_char_data.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_global_corps.h>
#include <gm/gm_result_info.h>
#include <sq/sq_kumite.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>

void gmInitGlobalModeMelee(gmGlobalModeMelee* mode);
void gmAddSingleTimeAll(u32 seconds, u32 numPlayers);
void sqWriteMetamorphosisHumanFighter();
extern "C" gmItSwitch* fn_80056184();       // gmGetItemSwitchData_Kumite
extern "C" void fn_80051440(int num);       // gmAddCoin

namespace {
void kumiteGetCoin();
}

// HYPOTHESIS: Kirby or another hidden fighter waits for a fight after the 100-Man Brawl.
static bool s_isChallenger;

sqKumite* sqKumite::create() {
    return new (Heaps::GlobalMode) sqKumite("sqKumite");
}

void sqKumite::start() {
    m_startParam = gfSceneManager::getInstance()->unk31C;
    s_isChallenger = false;
    if (m_startParam == 0xff) {
        m_step = Step_Return;
    } else {
        m_step = Step_Init;
        m_savedAppFlag = g_gfApplication->unk110Value != 0;
        g_GameGlobal->initSelCharData();
        gmSelCharData* selChar = g_GameGlobal->m_selCharData;
        switch (m_startParam) {
        default:
            selChar->m_kumiteType = Kumite_10Man;
            break;
        case 1:
            selChar->m_kumiteType = Kumite_100Man;
            break;
        case 2:
            selChar->m_kumiteType = Kumite_3Minute;
            break;
        case 3:
            selChar->m_kumiteType = Kumite_15Minute;
            break;
        case 4:
            selChar->m_kumiteType = Kumite_Endless;
            break;
        case 5:
            selChar->m_kumiteType = Kumite_Cruel;
            break;
        }
    }
    m_isRetry = false;
}

// Whether the mode was cleared: all fighters are beaten, or the time is over.
static inline bool sqIsKumiteClear() {
    bool isClear = false;
    switch (g_GameGlobal->m_selCharData->m_kumiteType) {
    case sqKumite::Kumite_Endless:
    case sqKumite::Kumite_Cruel:
        break;
    case sqKumite::Kumite_10Man:
    case sqKumite::Kumite_100Man:
        if (g_GameGlobal->m_resultInfo->m_decisionKind == gmResultInfo::Decision_Complete) {
            isClear = true;
        }
        break;
    case sqKumite::Kumite_3Minute:
    case sqKumite::Kumite_15Minute:
        if (g_GameGlobal->m_resultInfo->m_decisionKind == gmResultInfo::Decision_Timeup) {
            isClear = true;
        }
        break;
    }
    return isClear;
}

// Marks the notices of a cleared mode.
// BYTES: the flags are read and set as words; the class has one enum of two bits for each of them.
static inline void sqSetKumiteInfoFlags() {
    if (g_GameGlobal->m_selCharData->m_kumiteType == sqKumite::Kumite_100Man) {
        if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 0x10)) {
            reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 0x10;
        }
    }
    if (g_GameGlobal->m_selCharData->m_kumiteType == sqKumite::Kumite_15Minute) {
        if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 0x40)) {
            reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 0x40;
        }
    }
}

// Whether the 100-Man Brawl brings a challenger that is not unlocked yet.
static inline bool sqSetKumiteChallenger() {
    if (g_GameGlobal->m_selCharData->m_kumiteType == sqKumite::Kumite_100Man && !(g_GameGlobal->getCharaAppFlag()[0] & 0x400)) {
        g_GameGlobal->getCharaAppFlag()[0] |= 0x200;
        return true;
    }
    return false;
}

// Starts the select screen.
static inline void sqSetupKumiteSelChar(sqKumite* seq, gfSceneManager* mgr) {
    fn_1_3D2D8();
    g_gfApplication->unk110Value = 0;
    mgr->setNextScene("scSelctCharacter", 0);
    g_GameGlobal->m_selCharData->_pad5[2] = 1;
    g_GameGlobal->m_selCharData->m_selCharType = 9;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    selChar->_0[0] = gmGetMenuDecisionPad() + 1;
    seq->m_padNo = gmGetMenuDecisionPad();
    seq->m_step = sqKumite::Step_SelCharEnd;
}

void sqKumite::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    bool isNext = true;
    while (isNext) {
        isNext = false;
        switch (m_step) {
        default:
            m_step = Step_Init;
            isNext = true;
            break;
        case Step_Init:
            m_step = Step_SelCharLoad;
            isNext = true;
            break;
        case Step_LoadMemory:
            mgr->setNextScene("scMemoryChange", m_nextLayout);
            m_step = Step_LoadMemoryEnd;
            break;
        case Step_LoadMemoryEnd:
            m_step = m_nextStep;
            isNext = true;
            break;
        case Step_SelCharLoad:
            loadMemory(Step_SelChar, 13);
            isNext = true;
            break;
        case Step_SelChar:
            sqSetupKumiteSelChar(this, mgr);
            break;
        case Step_SelCharEnd:
            switch (mgr->unk1) {
            case 0:
                m_step = Step_Menu;
                break;
            case 1:
                m_step = Step_MeleeLoad;
                break;
            }
            isNext = true;
            break;
        case Step_MeleeLoad:
            setupKumite();
            loadMemory(Step_Melee, 9);
            isNext = true;
            break;
        case Step_Melee:
            g_gfApplication->unk110Value = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_step = Step_MeleeEnd;
            break;
        case Step_MeleeEnd: {
            kumiteGetCoin();
            // The enemies leave their slots.
            gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
            for (int i = 0; i < 7; i++) {
                if (mode->m_playersInitData[i].m_state == 1) {
                    mode->m_playersInitData[i].m_state = 3;
                    mode->m_playersInitData[i].m_characterKind = 0x3E;
                }
            }
            gmAddSingleTimeAll((u32)g_GameGlobal->m_resultInfo->m_framesElapsed / 60, g_GameGlobal->m_modeMelee->m_meleeInitData.m_numPlayers);
            if (sqIsKumiteClear() == true) {
                sqSetKumiteInfoFlags();
                if (sqSetKumiteChallenger() == true) {
                    s_isChallenger = true;
                }
            }
            g_gfApplication->unk110Value = 0;
            switch (mgr->unk1) {
            case 2:
                m_isRetry = true;
                m_step = Step_MeleeLoad;
                break;
            case 3:
            default:
                m_step = Step_PrizeCheck;
                break;
            }
            isNext = true;
            break;
        }
        case Step_PrizeCheck:
            if (s_isChallenger == true) {
                int winner = g_GameGlobal->m_resultInfo->m_winningPlayer;
                gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
                *g_GameGlobal->unkC = mode->m_playersInitData[winner];
                g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = (u8)mode->m_playersInitData[winner].m_controllerNo - 1;
            }
            mgr->setNextSequence("sqPrizeCheck", s_isChallenger == true ? sqPrizeCheck::Start_KumiteChallenger : sqPrizeCheck::Start_Kumite);
            break;
        case Step_Return:
            g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = m_padNo;
            m_step = Step_SelCharLoad;
            isNext = true;
            break;
        case Step_Menu: {
            g_gfApplication->unk110Value = m_savedAppFlag;
            int param = 0;
            switch (g_GameGlobal->m_selCharData->m_kumiteType) {
            case Kumite_10Man:
                param = 0x24;
                break;
            case Kumite_100Man:
                param = 0x25;
                break;
            case Kumite_3Minute:
                param = 0x26;
                break;
            case Kumite_15Minute:
                param = 0x27;
                break;
            case Kumite_Endless:
                param = 0x28;
                break;
            case Kumite_Cruel:
                param = 0x29;
                break;
            }
            mgr->setNextSequence("sqMenuMain", param);
            m_step = Step_End;
            break;
        }
        }
    }
}

void sqKumite::exit() { }

// Sets up the match for the mode that was chosen.
void sqKumite::setupKumite() {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmGlobalCorps* corps = sqGetCorps(g_GameGlobal);
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    gmInitGlobalModeMelee(mode);
    int numPlayers = 0;
    int kumiteType = selChar->m_kumiteType;
    int numEnemies = 0;
    u32 bgmId;
    for (int i = 0; i < 7; i++) {
        if (selChar->m_playersInitData[i].m_state == 0) {
            numPlayers++;
        }
    }
    switch (kumiteType) {
    case Kumite_10Man:
        numEnemies = 10;
        bgmId = 0x27ED;
        mode->m_meleeInitData.m_corpsKind = 5;
        mode->m_meleeInitData.m_timeLimitFrames = 0;
        mode->m_meleeInitData.m_0x2_7 = true;
        mode->m_meleeInitData.m_0x2_1 = true;
        mode->m_meleeInitData.m_0x1_0 = true;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    case Kumite_100Man:
        numEnemies = 100;
        bgmId = 0x27EE;
        mode->m_meleeInitData.m_corpsKind = 6;
        mode->m_meleeInitData.m_timeLimitFrames = 0;
        mode->m_meleeInitData.m_0x2_7 = true;
        mode->m_meleeInitData.m_0x2_1 = true;
        mode->m_meleeInitData.m_0x1_0 = true;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    case Kumite_3Minute:
        bgmId = 0x26FC;
        mode->m_meleeInitData.m_corpsKind = 7;
        mode->m_meleeInitData.m_timeLimitFrames = 3 * 60 * 60;
        mode->m_meleeInitData.m_0x2_7 = true;
        mode->m_meleeInitData.m_0x2_1 = false;
        mode->m_meleeInitData.m_0x1_0 = false;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    case Kumite_15Minute:
        bgmId = 0x27EE;
        mode->m_meleeInitData.m_corpsKind = 8;
        mode->m_meleeInitData.m_timeLimitFrames = 15 * 60 * 60;
        mode->m_meleeInitData.m_0x2_7 = true;
        mode->m_meleeInitData.m_0x2_1 = false;
        mode->m_meleeInitData.m_0x1_0 = false;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    case Kumite_Endless:
        bgmId = 0x26FC;
        mode->m_meleeInitData.m_corpsKind = 9;
        mode->m_meleeInitData.m_timeLimitFrames = 0;
        mode->m_meleeInitData.m_0x2_7 = false;
        mode->m_meleeInitData.m_0x2_1 = false;
        mode->m_meleeInitData.m_0x1_0 = false;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    case Kumite_Cruel:
        bgmId = 0x2709;
        mode->m_meleeInitData.m_corpsKind = 10;
        mode->m_meleeInitData.m_timeLimitFrames = 0;
        mode->m_meleeInitData.m_0x2_7 = false;
        mode->m_meleeInitData.m_0x2_1 = false;
        mode->m_meleeInitData.m_0x1_0 = false;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x4_0 = false;
        break;
    }
    mode->m_meleeInitData.m_gameMode = 10;
    mode->m_meleeInitData.m_gameRule = 1;
    mode->m_meleeInitData.m_isTeams = numPlayers != 1;
    mode->m_meleeInitData.m_numPlayers = numPlayers;
    mode->m_meleeInitData.m_stageKind = 1;
    corps->_0 = numPlayers;
    corps->m_numFightersToBeat = 0;
    corps->_1 = 5;
    corps->m_numFightersInCurrentStage = numEnemies;
    corps->m_isAllStarList = 2;
    corps->m_flag5_7 = false;
    corps->m_flag5_6 = true;
    gmItSwitch* items = fn_80056184();
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 2;
    if (kumiteType == Kumite_Cruel) {
        mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
        mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
        mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
        mode->m_meleeInitData.m_itemFrequency = 0;
    }
    for (int i = 0; i < 7; i++) {
        mode->m_playersInitData[i].m_playerId = i;
        if (i < numPlayers && selChar->m_playersInitData[i].m_state == 0) {
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_playerId = i;
            mode->m_playersInitData[i].m_stockCount = 1;
            mode->m_playersInitData[i].m_teamNo = 0;
            mode->m_playersInitData[i].m_0x1B_7 = false;
            mode->m_playersInitData[i].m_0x1C_5 = true;
        } else {
            mode->m_playersInitData[i].m_state = 3;
            mode->m_playersInitData[i].m_stockCount = 0;
            mode->m_playersInitData[i].m_0x1B_7 = true;
        }
    }
    if (m_isRetry) {
        m_isRetry = false;
        sqWriteMetamorphosisHumanFighter();
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, bgmId);
}

namespace {
// Counts the coins of the match.
void kumiteGetCoin() {
    int kind = 2;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int rate = result->m_playersResultInfo[0].m_unk22C;
    u32 numPlayers = g_GameGlobal->m_modeMelee->m_meleeInitData.m_numPlayers;
    if (numPlayers == 2) {
        kind = 3;
        rate += result->m_playersResultInfo[1].m_unk22C;
    }
    if (sqIsKumiteClear() == true) {
        kind = 0;
        if (numPlayers == 2) {
            kind = 1;
        }
    }
    int coin = gmCountMeleeCoin(kind, rate);
    if (coin < 1) {
        coin = 1;
    }
    result->m_playersResultInfo[0].m_unk234 += coin;
    fn_80051440(result->m_playersResultInfo[0].m_unk234);
}
} // namespace
