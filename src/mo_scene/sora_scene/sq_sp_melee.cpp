#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define MU_SELCHAR_UNIT_DECLS // opt-in: gmSetRule::m_ruleByte, see include/gm/gm_set_rule.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <sc/sc_sel_stage.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_setup.h>
#include <sq/sq_sp_melee.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>

// HYPOTHESIS: the first byte of the melee data (the player that picks the stage) as the select screen left it; setNext
// gives it back when the stage selection is left without a stage.
static int s_savedSelector = -1;
static scSelStage* s_selStage; // the stage select scene, found by start

void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" int fn_8005541C();       // gmSetRuleSelStage
extern "C" void fn_80056E68();      // gmCheckVSMeleeHideElement
extern "C" void fn_80055760(u16 stageKind, u8 subStageKind); // gmSetStageExSetting

namespace {

u32 setupChallenger();

}

sqSpMelee* sqSpMelee::create() {
    return new (Heaps::GlobalMode) sqSpMelee("sqSpMelee");
}

void sqSpMelee::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        m_step = Step_Return;
    } else {
        m_step = Step_Init;
        m_isRuleSaved = false;
        s_selStage = static_cast<scSelStage*>(gfSceneManager::getInstance()->searchScene("scSelStage"));
        g_GameGlobal->initSelCharData();
        g_GameGlobal->m_modeMelee->gmInitVSMelee();
    }
}

void sqSpMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    bool isNext = true;
    while (isNext) {
        isNext = false;
        switch (m_step) {
        default:
            m_step = Step_Init;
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
        case Step_SelCharLoad: {
            gmSetRule* rule = sqGetSetRule(g_GameGlobal);
            if (rule->m_spMeleeSetting1 == 2) {
                if (!m_isRuleSaved) {
                    m_isRuleSaved = true;
                    m_savedRule = rule->m_ruleByte;
                    m_savedTimeMinutes = rule->m_timeMinutes;
                }
                rule->m_ruleByte = 0;
                rule->m_timeMinutes = 0;
            }
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 2;
            sqGetSelCharData(g_GameGlobal)->_pad5[2] = 2;
            loadMemory(Step_SelChar, 13);
            isNext = true;
            break;
        }
        case Step_SelChar:
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            m_step = Step_SelCharEnd;
            break;
        case Step_SelCharEnd:
            switch (mgr->unk1) {
            case 0:
                m_step = Step_Menu;
                break;
            case 1:
                m_step = Step_SelStage;
                break;
            }
            isNext = true;
            break;
        case Step_SelStage: {
            mgr->setNextScene("scSelStage", 0);
            s_savedSelector = sqGetModeMelee(g_GameGlobal)->unk0;
            int mode = fn_8005541C();
            int playerNo = sqGetModeMelee(g_GameGlobal)->unk0;
            int padNo;
            if (playerNo == -1) {
                padNo = 0xF0;
            } else {
                padNo = (u8)sqGetSelCharData(g_GameGlobal)->m_playersInitData[playerNo].m_controllerNo - 1;
            }
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 2;
            s_selStage->m_mode = mode;
            s_selStage->setSelector(playerNo, padNo);
            m_step = Step_SelStageEnd;
            break;
        }
        case Step_SelStageEnd:
            switch (mgr->unk1) {
            case 0:
                m_step = Step_SelCharLoad;
                sqGetModeMelee(g_GameGlobal)->unk0 = s_savedSelector;
                break;
            case 1:
            case 3: {
                u32 stageKind = 0;
                if (mgr->unk1 == 3) {
                    stageKind = 0x35;
                }
                m_step = Step_MeleeLoad;
                setupSpMelee(stageKind);
                break;
            }
            }
            isNext = true;
            break;
        case Step_MeleeLoad:
            loadMemory(Step_Melee, 0);
            isNext = true;
            break;
        case Step_Melee:
            mgr->setNextScene("scMelee", 0);
            m_step = Step_MeleeEnd;
            break;
        case Step_MeleeEnd:
            m_step = Step_ResultLoad;
            isNext = true;
            break;
        case Step_ResultLoad: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
            mode->m_meleeInitData.m_gameMode = 32;
            mode->m_meleeInitData.m_stageKind = 40;
            mode->m_meleeInitData.m_timeLimitFrames = 0;
            mode->m_meleeInitData.m_itemFrequency = 0;
            resetSpMelee();
            if (mode->m_meleeInitData.m_gameRule == 1) {
                result->m_stockCount = sqGetSetRule(g_GameGlobal)->m_stockCount;
            }
            gmMeleeDest(sqGetSetRule(g_GameGlobal)->m_spMeleeSetting1 == 2, false);
            loadMemory(Step_Result, 3);
            isNext = true;
            break;
        }
        case Step_Result:
            mgr->setNextScene("scVsResult", 0);
            m_step = Step_ResultEnd;
            break;
        case Step_ResultEnd:
            loadMemory(Step_PrizeCheck, 13);
            isNext = true;
            break;
        case Step_PrizeCheck: {
            u32 hasChallenger = setupChallenger();
            if (hasChallenger == 1) {
                fn_80056E68();
            }
            mgr->setNextSequence("sqPrizeCheck", hasChallenger == 1 ? sqPrizeCheck::Start_SpMeleeChallenger : sqPrizeCheck::Start_SpMelee);
            if (m_isRuleSaved) {
                gmSetRule* rule = sqGetSetRule(g_GameGlobal);
                rule->m_ruleByte = m_savedRule;
                rule->m_timeMinutes = m_savedTimeMinutes;
                m_isRuleSaved = false;
            }
            break;
        }
        case Step_Return:
            m_step = Step_SelCharLoad;
            isNext = true;
            break;
        case Step_Menu:
            if (m_isRuleSaved) {
                gmSetRule* rule = sqGetSetRule(g_GameGlobal);
                rule->m_ruleByte = m_savedRule;
                rule->m_timeMinutes = m_savedTimeMinutes;
                m_isRuleSaved = false;
            }
            s_selStage->unk448 = 1;
            s_selStage->m_mode = 0;
            s_selStage->setSelector(-1, 0xF0);
            mgr->setNextSequence("sqMenuMain", 3);
            m_step = Step_End;
            break;
        }
    }
}

void sqSpMelee::exit() { }

// Sets up the match from the select screens and the settings of the Special Brawl.
void sqSpMelee::setupSpMelee(u32 stageKind) {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    gmSelStageData* selStage = g_GameGlobal->m_selStageData;
    gmGlobalRecord::MenuData* menu = g_GameGlobal->getGlobalRecordMenuDatap();
    gmSetRule* rule = g_GameGlobal->m_setRule;
    gmInitGlobalModeMelee(mode);
    mode->gmSetRuleToGlobalModeMelee();
    if (stageKind == 0) {
        // BYTES: gmSelStageData declares the stage as a bit field of an enum, the original reads a halfword.
        stageKind = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(selStage) + 0x22);
    }
    mode->m_meleeInitData.m_stageKind = stageKind;
    mode->m_meleeInitData.m_gameMode = 0;
    mode->m_meleeInitData.m_isTeams = reinterpret_cast<bool&>(selChar->unk33);
    fn_80055760(stageKind, selStage->m_subStageKind);
    gmItSwitch* items = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= menu->m_itemSwitch.m_mask;
    mode->m_meleeInitData.m_itemFrequency = menu->m_itemFrequency;
    mode->m_meleeInitData.m_numPlayers = 0;
    for (int i = 0; i < 4; i++) {
        if (selChar->m_playersInitData[i].m_state != 3) {
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_teamNo = selChar->m_playersInitData[i].m_teamNo;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_playerId = i;
            mode->m_playersInitData[i].m_startPointIdx = mode->m_meleeInitData.m_numPlayers;
            mode->m_playersInitData[i].m_stockCount = -1;
            if (mode->m_meleeInitData.m_gameRule == 1) {
                mode->m_playersInitData[i].m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            mode->m_meleeInitData.m_numPlayers++;
        }
    }
    for (int i = 0; i < 4; i++) {
        // The stamina: 300 percent from the start, or hit points.
        switch (rule->m_spMeleeSetting1) {
        case 0:
            mode->m_playersInitData[i].m_isStamina = false;
            mode->m_playersInitData[i].m_hitPointMax = 0;
            mode->m_meleeInitData.m_isStamina = false;
            break;
        case 1:
            mode->m_playersInitData[i].m_startDamage = 300;
            mode->m_playersInitData[i].m_isStamina = false;
            mode->m_playersInitData[i].m_hitPointMax = 0;
            mode->m_meleeInitData.m_isStamina = false;
            break;
        case 2:
            mode->m_playersInitData[i].m_startDamage = 0;
            mode->m_playersInitData[i].m_isStamina = true;
            mode->m_playersInitData[i].m_hitPointMax = selChar->m_playersInitData[i].m_hitPointMax;
            mode->m_playersInitData[i].m_stockCount = 1;
            mode->m_meleeInitData.m_isStamina = true;
            mode->m_meleeInitData.m_gameRule = 1;
            mode->m_meleeInitData.m_scoreDisplay = false;
            mode->m_meleeInitData.m_0x3_2 = false;
            mode->m_meleeInitData.m_0x1_1 = false;
            mode->m_meleeInitData.m_timeLimitFrames = 0;
            mode->m_meleeInitData.m_0x2_7 = false;
            break;
        }
        // The size.
        switch (rule->m_spMeleeSetting2) {
        case 0:
            mode->m_playersInitData[i].m_scale = 1.0f;
            break;
        case 1:
            mode->m_playersInitData[i].m_scale = 1.8f;
            break;
        case 2:
            mode->m_playersInitData[i].m_scale = 0.35f;
            break;
        }
        mode->m_playersInitData[i].m_0x3C = rule->m_spMeleeSetting2;
        // The head.
        switch (rule->m_spMeleeSetting3) {
        case 0:
            mode->m_playersInitData[i].m_isRabbitCap = false;
            mode->m_playersInitData[i].m_isFlower = false;
            break;
        case 1:
            mode->m_playersInitData[i].m_isRabbitCap = false;
            mode->m_playersInitData[i].m_isFlower = true;
            break;
        case 2:
            mode->m_playersInitData[i].m_isRabbitCap = true;
            mode->m_playersInitData[i].m_isFlower = false;
            break;
        }
        // The body.
        switch (rule->m_spMeleeSetting4) {
        case 0:
            mode->m_playersInitData[i].m_isMetal = false;
            mode->m_playersInitData[i].m_isSpycloak = false;
            break;
        case 1:
            mode->m_playersInitData[i].m_isMetal = true;
            mode->m_playersInitData[i].m_isSpycloak = false;
            break;
        case 2:
            mode->m_playersInitData[i].m_isMetal = false;
            mode->m_playersInitData[i].m_isSpycloak = true;
            break;
        }
        // The status.
        switch (rule->m_spMeleeSetting5) {
        case 0:
            mode->m_playersInitData[i].m_isCurry = false;
            mode->m_playersInitData[i].m_isReflector = false;
            break;
        case 1:
            mode->m_playersInitData[i].m_isCurry = true;
            mode->m_playersInitData[i].m_isReflector = false;
            break;
        case 2:
            mode->m_playersInitData[i].m_isCurry = false;
            mode->m_playersInitData[i].m_isReflector = true;
            break;
        }
        // The gravity.
        switch (rule->m_spMeleeSetting6) {
        case 0:
            mode->m_playersInitData[i].m_gravity = 1.0f;
            break;
        case 1:
            mode->m_playersInitData[i].m_gravity = 0.66f;
            break;
        case 2:
            mode->m_playersInitData[i].m_gravity = 1.33f;
            break;
        }
    }
    // The speed.
    switch (rule->m_spMeleeSetting7) {
    case 0:
        mode->m_meleeInitData.m_gameSpeed = 1.0f;
        break;
    case 1:
        mode->m_meleeInitData.m_gameSpeed = 0.5f;
        break;
    case 2:
        mode->m_meleeInitData.m_gameSpeed = 1.2f;
        break;
    }
    mode->m_meleeInitData.m_cameraType = rule->m_spMeleeSetting8;
    mode->m_meleeInitData.m_0x5a_5 = true;
    // The items whose effect all fighters have already do not appear.
    // BYTES: the bits are cleared in one word of the mask, not in the whole mask.
    u32* itemMask = reinterpret_cast<u32*>(&items->m_item);
    items->m_item.m_mask = ~0ULL;
    switch (rule->m_spMeleeSetting3) {
    case 1:
        itemMask[1] &= ~0x400000;   // the flower
        break;
    case 2:
        itemMask[1] &= ~0x8000;     // the Bunny Hood
        break;
    }
    switch (rule->m_spMeleeSetting4) {
    case 1:
        itemMask[1] &= ~0x4000;     // the Metal Box
        break;
    }
    switch (rule->m_spMeleeSetting5) {
    case 1:
        itemMask[1] &= ~0x10000;    // the Superspicy Curry
        break;
    case 2:
        itemMask[0] &= ~0x8000;     // the Franklin Badge
        break;
    }
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= items->m_item.m_mask;
    if (!mode->m_meleeInitData.m_isTeams) {
        mode->m_playersInitData[0].m_teamNo = 0;
        mode->m_playersInitData[1].m_teamNo = 1;
        mode->m_playersInitData[2].m_teamNo = 2;
        mode->m_playersInitData[3].m_teamNo = 3;
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}

// Takes the settings of the Special Brawl back.
void sqSpMelee::resetSpMelee() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_startDamage = 0;
        mode->m_playersInitData[i].m_isStamina = false;
        mode->m_playersInitData[i].m_hitPointMax = 0;
        mode->m_playersInitData[i].m_scale = 1.0f;
        mode->m_playersInitData[i].m_0x3C = 0;
        mode->m_playersInitData[i].m_isRabbitCap = false;
        mode->m_playersInitData[i].m_isFlower = false;
        mode->m_playersInitData[i].m_isCurry = false;
        mode->m_playersInitData[i].m_isReflector = false;
        mode->m_playersInitData[i].m_gravity = 1.0f;
    }
    mode->m_meleeInitData.m_gameSpeed = 1.0f;
    mode->m_meleeInitData.m_cameraType = 0;
}

namespace {

// The human player that ranked best in the match that just ended (all the others of the table are computer fighters or
// absent): the lowest rank wins, then the lowest second rank breaks the tie. Copies the init data of that player to the
// spare record of the global data and stores its controller number - 1 in the rule data.
// Returns 0 when no human player took part.
u32 setupChallenger() {
    gmGlobalModeMelee* melee = sqGetModeMelee(g_GameGlobal);
    gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
    int humans = 0;
    int bestRank = -1;
    int bestRankB = -1;
    int winner = -1;
    for (int i = 0; i < 4; i++) {
        if (melee->m_playersInitData[i].m_state == 0) {
            humans |= 1 << i;
            if (bestRank == -1 || bestRank > result->m_playersResultInfo[i].m_rank) {
                bestRank = result->m_playersResultInfo[i].m_rank;
            }
            if (bestRankB == -1 || bestRankB > result->m_playersResultInfo[i].m_rank) {
                bestRankB = result->m_playersResultInfo[i].m_unkF;
            }
        }
    }
    if (humans == 0) {
        return 0;
    }
    int tied = 0;
    for (int i = 0; i < 4; i++) {
        if (melee->m_playersInitData[i].m_state == 0 && bestRank == result->m_playersResultInfo[i].m_rank) {
            winner = i;
            tied++;
        }
    }
    if (tied >= 2) {
        for (int i = 0; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 0 && bestRankB == result->m_playersResultInfo[i].m_unkF) {
                winner = i;
                break;
            }
        }
    }
    *g_GameGlobal->unkC = melee->m_playersInitData[winner];
    sqGetSetRule(g_GameGlobal)->m_ctrlNamePlayerNo = (u8)melee->m_playersInitData[winner].m_controllerNo - 1;
    return 1;
}

}
