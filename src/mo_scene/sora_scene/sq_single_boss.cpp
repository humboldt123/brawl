#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <ad/ad_keep_manager.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <revolution/OS/OSTime.h>
#include <sc/sc_ending.h>
#include <sc/sc_gameover.h>
#include <snd/snd_bgm.h>
#include <sq/sq_adv_list.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_setup.h>
#include <sq/sq_single_boss.h>
#include <sr/sr_common.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: muMenu::exchangeGmCharacterKindToMuCharKind is called with one argument; the mangled name has three.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);

void gmInitGlobalModeMelee(gmGlobalModeMelee* mode);
void gmAddSingleTimeAll(u32 seconds, u32 numPlayers);
extern "C" void fn_80051440(int num);       // gmAddCoin

namespace {
u32 checkHideElement(int difficulty);
}

sqSingleBoss* sqSingleBoss::create() {
    return new (Heaps::GlobalMode) sqSingleBoss("sqSingleBoss");
}

void sqSingleBoss::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xFF) {
        m_step = Step_Return;
    } else {
        g_GameGlobal->m_advData->m_saveRequest = 0;
        m_step = Step_Init;
        g_GameGlobal->initSelCharData();
        g_GameGlobal->m_selCharData->unk2E_b7 = 1;
        u32 pad = gmGetMenuDecisionPad();
        if (g_GameGlobal->m_advData != 0) {
            g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
            g_GameGlobal->m_advData->m_padInfo[0].m_padNo = pad;
        }
        if (g_GameGlobal->m_advData != 0) {
            g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
            g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
        }
        srandi(OSGetTick());
    }
}

void sqSingleBoss::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    bool isNext = true;
    gmAdvData* advData = g_GameGlobal->m_advData;
    while (isNext) {
        isNext = false;
        switch (m_step) {
        default:
            m_step = Step_Init;
        case Step_Init:
            loadMemory(Step_SelChar, 13);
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
        case Step_SelChar: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            g_GameGlobal->m_selCharData->_pad5[3] = 1;
            g_GameGlobal->m_selCharData->m_selCharType = 6;
            gmAdvData::PadInfo noPad;
            gmAdvData::PadInfo info;
            gmAdvData::PadInfo pad;
            if (g_GameGlobal->m_advData) {
                info = g_GameGlobal->m_advData->m_padInfo[0];
            } else {
                noPad.m_flag.m_isSet = false;
                noPad.m_padNo = -1;
                info = noPad;
            }
            pad = info;
            g_GameGlobal->m_selCharData->_0[0] = pad.m_padNo + 1;
            m_padNo = gmGetMenuDecisionPad();
            m_step = Step_SelCharEnd;
            break;
        }
        case Step_SelCharEnd:
            switch (mgr->unk1) {
            case 0:
                m_step = Step_Menu;
                break;
            case 1: {
                loadMemory(Step_Stage, 6);
                gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
                mode->m_playersInitData[0].m_state = 3;
                mode->m_playersInitData[1].m_state = 3;
                mode->m_playersInitData[2].m_state = 3;
                mode->m_playersInitData[3].m_state = 3;
                setAdventureCondition();
                makeStageTable();
                break;
            }
            }
            isNext = true;
            break;
        case Step_Stage:
            setStageStart();
            mgr->setNextScene("scMelee", 0);
            m_step = Step_StageEnd;
            break;
        case Step_StageEnd: {
            // Counts the coins of the stage and chooses what follows it.
            int rate = advData->unk4918;
            u32 coin = 0;
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            if (advData->unk606_7) {
                rate += advData->unk491C;
            }
            gmAddSingleTimeAll((u32)result->m_framesElapsed / 60, (advData->unk606_7 != 0) + 1);
            switch (advData->unk605) {
            case 1:
            default:
                if (advData->unk606_7) {
                    coin = gmCountMeleeCoin(1, rate);
                } else {
                    coin = gmCountMeleeCoin(0, rate);
                }
                m_clearTime = advData->unk61C;
                m_stageNo++;
                if (m_stageNo >= 10) {
                    loadMemory(Step_Ending, 2);
                } else {
                    m_step = Step_RestingPlace;
                }
                break;
            case 5:
                m_step = Step_PrizeCheck;
                m_prizeCheckKind = sqPrizeCheck::Start_Boss;
                break;
            case 3:
                if (advData->unk606_7) {
                    coin = gmCountMeleeCoin(3, rate);
                } else {
                    coin = gmCountMeleeCoin(2, rate);
                }
                loadMemory(Step_Gameover, 2);
                break;
            }
            if (coin < 1) {
                coin = 1;
            }
            fn_80051440(coin);
            adKeepManager::getInstance()->useStageClearOutTiming();
            isNext = true;
            break;
        }
        case Step_RestingPlace:
            setRestingPlace();
            mgr->setNextScene("scMelee", 0);
            m_step = Step_RestingPlaceEnd;
            break;
        case Step_RestingPlaceEnd:
            switch (advData->unk605) {
            case 1:
            default:
                m_step = Step_Stage;
                break;
            case 5:
                m_step = Step_PrizeCheck;
                m_prizeCheckKind = sqPrizeCheck::Start_Boss;
                break;
            }
            adKeepManager::getInstance()->useStageClearOutTiming();
            isNext = true;
            break;
        case Step_Gameover: {
            gmAdvData* advData = g_GameGlobal->m_advData;
            gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
            gmSelCharData* selChar = g_GameGlobal->m_selCharData;
            if (advData->unk606_7) {
                setScore2Play(mode->m_playersInitData[0].m_characterKind, (u8)selChar->m_playersInitData[0].m_colorFileNo,
                    mode->m_playersInitData[1].m_characterKind, (u8)selChar->m_playersInitData[1].m_colorFileNo, 0, m_stageNo);
            } else {
                setScore(mode->m_playersInitData[0].m_characterKind, 0, m_stageNo);
            }
            scGameover* scene = static_cast<scGameover*>(mgr->searchScene("scGameover"));
            int numClear = m_stageNo;
            scene->m_param.m_score = 0;
            scene->m_param.m_scoreAfter = 0;
            scene->m_param.m_coins = 0;
            scene->m_param.m_cost = 0;
            scene->m_param.m_noContinue = 1;
            scene->m_param.m_unk14 = numClear;
            mgr->setNextScene("scGameover", 0);
            m_step = Step_GameoverEnd;
            break;
        }
        case Step_GameoverEnd:
            m_step = Step_PrizeCheck;
            m_prizeCheckKind = sqPrizeCheck::Start_Boss;
            lbl_805A01D8->m_category = 45;
            isNext = true;
            break;
        case Step_Ending: {
            gmAdvData* advData = g_GameGlobal->m_advData;
            gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
            gmSelCharData* selChar = g_GameGlobal->m_selCharData;
            if (advData->unk606_7) {
                setScore2Play(mode->m_playersInitData[0].m_characterKind, (u8)selChar->m_playersInitData[0].m_colorFileNo,
                    mode->m_playersInitData[1].m_characterKind, (u8)selChar->m_playersInitData[1].m_colorFileNo, 1, m_clearTime);
            } else {
                setScore(mode->m_playersInitData[0].m_characterKind, 1, m_clearTime);
            }
            scEnding* scene = dynamic_cast<scEnding*>(mgr->searchScene("scEnding"));
            scene->m_clearTime = m_clearTime;
            mgr->setNextScene("scEnding", m_difficulty + 100);
            m_step = Step_EndingEnd;
            break;
        }
        case Step_EndingEnd:
            if (checkHideElement(m_difficulty) == 1) {
                gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
                gmAdvData* advData = g_GameGlobal->m_advData;
                gmPlayerInitData* player = g_GameGlobal->unkC;
                *player = mode->m_playersInitData[0];
                if (advData->unk606_7 && mode->m_playersInitData[0].m_characterKind != 7
                    && mode->m_playersInitData[0].m_characterKind != 0x15) {
                    *g_GameGlobal->unkC = mode->m_playersInitData[1];
                }
            }
            m_step = Step_PrizeCheck;
            m_prizeCheckKind = sqPrizeCheck::Start_BossChallenger;
            isNext = true;
            break;
        case Step_PrizeCheck:
            mgr->setNextSequence("sqPrizeCheck", m_prizeCheckKind);
            break;
        case Step_Return:
            g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = m_padNo;
            m_step = Step_Init;
            isNext = true;
            break;
        case Step_Menu:
            mgr->setNextSequence("sqMenuMain", 7);
            m_step = Step_End;
            break;
        }
    }
}

void sqSingleBoss::setScore(int chara, int flag, u32 score) {
    u8 kind = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(chara);
    if (kind >= 0x23) {
        return;
    }
    gmGlobalRecord::CharaNumData* data = g_GameGlobal->getGlobalRecordCharaNumDatap(kind);
    if (data->unk9C_15 == 0) {
        if (flag != 0) {
            data->unk9C_15 = 1;
            data->unkA8 = score;
        } else if (data->unkA8 < score) {
            data->unkA8 = score;
        }
    } else if (flag != 0 && data->unkA8 > score) {
        data->unkA8 = score;
    }
    if (flag != 0) {
        int level = m_difficulty + 1;
        if (data->unk9C_4 < level) {
            data->unk9C_4 = level;
        }
        checkClearGet();
    }
}

void sqSingleBoss::setScore2Play(int chara1, int p2, int chara2, int p4, int flag, u32 score) {
    gmGlobalRecord* rec = g_GameGlobal->m_record;
    u8 kind1 = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(chara1);
    u8 kind2 = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(chara2);
    int updated = 0;
    if (rec->unk34D4_15 == 0) {
        if (flag != 0) {
            rec->unk34D4_15 = 1;
            updated = 1;
        } else if (rec->unk34DC < score) {
            updated = 1;
        }
    } else if (flag != 0 && rec->unk34DC > score) {
        updated = 1;
    }
    if (flag != 0) {
        int level = m_difficulty + 1;
        if (rec->unk34D4_7 < level) {
            rec->unk34D4_7 = level;
        }
        checkClearGet();
    }
    if (updated != 0) {
        rec->unk34DC = score;
        rec->unk3528 = kind1;
        rec->unk352A = kind2;
        rec->unk3529 = p2;
        rec->unk352B = p4;
        rec->unk34D4_0 = 1;
    }
}

void sqSingleBoss::checkClearGet() {
    int ids[5] = {36, 90, 23, 103, 0};
    for (int i = 0; i < 5; ++i) {
        int id = ids[i];
        if (!isClearGetterOpen(id)) {
            bool open = false;
            switch (id) {
            case 36:
                if (m_difficulty == 0) open = true;
                break;
            case 90:
                if (m_difficulty == 1) open = true;
                break;
            case 23:
                if (m_difficulty == 2) open = true;
                break;
            case 103:
                if (m_difficulty == 3) open = true;
                break;
            case 0:
                if (m_difficulty == 4) open = true;
                break;
            }
            if (open) setClearGetterOpen(id);
        }
    }
}

void sqSingleBoss::exit() {
    g_GameGlobal->m_advData->m_flags.m_unk0 = false;
    adKeepManager::getInstance()->useBossBattleEnd();
}

// Prepares the next boss.
void sqSingleBoss::setStageStart() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = g_GameGlobal->m_advData;
    mode->m_meleeInitData.m_gameMode = 6;
    mode->m_meleeInitData.m_stageKind = 0x3D;
    advData->unk5F8 = 0x3D;
    advData->m_mode = 2;
    advData->unk62C = 0;
    advData->unk628 = 0;
    advData->m_saveRequest = 6;
    advData->unk606_6 = 0;
    if (advData->unk606_7) {
        advData->unk606_5 = 0;
    } else {
        advData->unk606_5 = 1;
    }
    advData->_607[0] |= 0x30;
    mode->m_meleeInitData.m_timeLimitFrames = m_clearTime;
    advData->unk61C = m_clearTime;
    advData->m_flags.m_unk5 = 1;
    gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
    advData->unk491C = 0;
    advData->unk4918 = 0;
    memset(advData->m_nextStartPosNodeName, 0, sizeof(advData->m_nextStartPosNodeName));
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    mode->m_playersInitData[0].m_state = selChar->m_playersInitData[0].m_state;
    mode->m_playersInitData[1].m_state = selChar->m_playersInitData[1].m_state;
    mode->m_playersInitData[2].m_state = selChar->m_playersInitData[2].m_state;
    mode->m_playersInitData[3].m_state = selChar->m_playersInitData[3].m_state;
    int id;
    int stageNo = m_stageNo;
    u32 boss = m_bosses[stageNo];
    id = boss * 2 + 0x100;
    if (boss > 3) {
        id = (u8)boss * 2 + 0xFE;
    }
    adKeepManager::getInstance()->useBossBattleStart(stageNo, id);
    if (advData->unk606_7) {
        adKeepManager::getInstance()->setGlobalFlag(0x11D, true);
    }
    // The jump that leads to the stage of the boss.
    if (m_stageNo < 10) {
        switch (m_bosses[m_stageNo]) {
        default:
            advData->m_itemGenKind = 0x5C000100;
            break;
        case 1:
            advData->m_itemGenKind = 0x5C010100;
            break;
        case 2:
            advData->m_itemGenKind = 0x5C020100;
            break;
        case 3:
            advData->m_itemGenKind = 0x5C030100;
            break;
        case 4:
            advData->m_itemGenKind = 0x5C040100;
            break;
        case 5:
            advData->m_itemGenKind = 0x5C050100;
            break;
        case 6:
            advData->m_itemGenKind = 0x5C060100;
            break;
        case 7:
            advData->m_itemGenKind = 0x5C070100;
            break;
        case 8:
            advData->m_itemGenKind = 0x5A010100;
            break;
        case 9:
            advData->m_itemGenKind = 0x5A020100;
            break;
        case 10:
            advData->m_itemGenKind = 0x5C080100;
            break;
        }
    }
    u32 kind = m_bosses[m_stageNo];
    if (kind == 7 || kind == 9) {
        mode->m_playersInitData[0]._0x9[0] = -1;
        mode->m_playersInitData[1]._0x9[0] = -1;
    } else {
        mode->m_playersInitData[0]._0x9[0] = 1;
        mode->m_playersInitData[1]._0x9[0] = 1;
    }
    advData->unk624 = advData->m_itemGenKind;
}

// The items of the rest area.
// BYTES: the switch is set as two words; the bits of gmItSwitch::ItemSwitch are bytes.
struct BossItemSwitch {
    u32 : 13;
    u32 m_trophy : 1;
    u32 : 18;
    u32 : 23;
    u32 m_heartContainer : 1;
    u32 : 8;
};

// Prepares the rest area between two bosses.
void sqSingleBoss::setRestingPlace() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = g_GameGlobal->m_advData;
    mode->m_meleeInitData.m_gameMode = 6;
    mode->m_meleeInitData.m_stageKind = 0x3D;
    advData->unk5F8 = 0x3D;
    advData->m_mode = 0;
    advData->unk62C = 0;
    advData->unk628 = 0;
    advData->m_saveRequest = 6;
    memset(advData->m_nextStartPosNodeName, 0, sizeof(advData->m_nextStartPosNodeName));
    int id;
    int stageNo = m_stageNo;
    u32 boss = m_bosses[stageNo];
    id = boss * 2 + 0x100;
    if (boss > 3) {
        id = (u8)boss * 2 + 0xFE;
    }
    adKeepManager::getInstance()->useBossBattleStart(stageNo, id);
    for (id = 0; id < m_stageNo; id++) {
        u8 beaten = m_bosses[id];
        if (beaten > 3) {
            adKeepManager::getInstance()->setGlobalFlag((u8)beaten * 2 + 0xFF, true);
        } else {
            adKeepManager::getInstance()->setGlobalFlag((u8)beaten * 2 + 0x101, true);
        }
    }
    if (advData->unk606_7) {
        adKeepManager::getInstance()->setGlobalFlag(0x11D, true);
    }
    advData->m_itemGenKind = 0x5B010100;
    advData->unk624 = 0x5B010100;
    mode->m_meleeInitData.m_timeLimitFrames = m_clearTime;
    advData->unk61C = m_clearTime;
    advData->m_flags.m_unk5 = 1;
    mode->m_playersInitData[0]._0x9[0] = 1;
    mode->m_playersInitData[1]._0x9[0] = 1;
    u64 items = 0;
    reinterpret_cast<BossItemSwitch*>(&items)->m_heartContainer = 1;
    reinterpret_cast<BossItemSwitch*>(&items)->m_trophy = 1;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items;
}

// Sets up the players and the adventure data that the mode runs on.
void sqSingleBoss::setAdventureCondition() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = g_GameGlobal->m_advData;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = 6;
    mode->m_meleeInitData.m_gameRule = 0;
    mode->m_meleeInitData.m_numPlayers = 1;
    mode->m_meleeInitData.m_0x1_1 = false;
    mode->m_meleeInitData.m_0x1_0 = true;
    mode->m_meleeInitData.m_0x2_7 = true;
    mode->m_meleeInitData.m_0x2_1 = true;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = true;
    mode->m_meleeInitData.m_0x7C_5 = 0;
    mode->m_meleeInitData.m_0x7E = 0;
    mode->m_meleeInitData.m_0x80 = 0;
    mode->m_meleeInitData.m_0x81 = 0;
    mode->m_meleeInitData.m_itemFrequency = 0;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
    fn_800515E8();
    fn_80051680();
    for (int i = 0; i < 7; i++) {
        mode->m_playersInitData[i].m_characterKind = 0;
        mode->m_playersInitData[i].m_state = 3;
        mode->m_playersInitData[i].m_teamNo = 0;
        mode->m_playersInitData[i].m_colorFileNo = 0;
        mode->m_playersInitData[i].m_colorNo = 0;
        mode->m_playersInitData[i].m_0x1B_3 = false;
        mode->m_playersInitData[i].m_isStamina = false;
        mode->m_playersInitData[i].m_0x20 = 0;
        mode->m_playersInitData[i].m_0x9 = 0;
        mode->m_playersInitData[i].m_startPointIdx = i;
        mode->m_playersInitData[i].m_glowAttack = 12;
        mode->m_playersInitData[i].m_glowDefense = 8;
        mode->m_playersInitData[i].m_scale = 1.0f;
        mode->m_playersInitData[i].m_visibilityScale = 1.0f;
    }
    sqClearAdvFighters();
    // HYPOTHESIS: an oddity of the original. The list gets the fighters of the mode data, which the loop above has just
    // cleared, and not those of the select screen; the select screen is copied only below.
    sqAddAdvFighter(mode->m_playersInitData[0].m_characterKind);
    if (selChar->m_playersInitData[0].m_state == 0 && selChar->m_playersInitData[1].m_state == 0) {
        sqAddAdvFighter(mode->m_playersInitData[1].m_characterKind);
        sqSetAdvPad(1, (u8)selChar->m_playersInitData[1].m_controllerNo - 1);
        advData->unk606_7 = 1;
    } else {
        sqSetAdvPad(1, -1);
        advData->unk606_7 = 0;
    }
    advData->m_charList.m_index = 0;
    advData->unk606_6 = 0;
    if (advData->unk606_7) {
        advData->unk606_5 = 0;
    } else {
        advData->unk606_5 = 1;
    }
    advData->_607[0] |= 0x30;
    advData->unk61C = 0;
    advData->unk62C = 0;
    advData->unk628 = 0;
    advData->unk5FA = 0;
    advData->m_flags.m_unk0 = 1;
    advData->m_flags.m_unk1 = 0;
    advData->unk4916 = 0;
    m_difficulty = selChar->unk2E_b7;
    u8 levels[5] = { 2, 6, 9, 12, 15 };
    advData->m_difficultyLevel = levels[m_difficulty] - 1;
    memset(advData->m_nextStartPosNodeName, 0, sizeof(advData->m_nextStartPosNodeName));
    m_clearTime = 0;
    m_stageNo = 0;
    u8 numPlayers = 0;
    for (int i = 0; i < 2; i++) {
        if (selChar->m_playersInitData[i].m_state == 0) {
            mode->m_playersInitData[i].m_state = 0;
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_teamNo = 0;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_playerId = numPlayers;
            numPlayers++;
        } else {
            mode->m_playersInitData[i].m_state = 3;
        }
    }
    mode->m_meleeInitData.m_numPlayers = numPlayers;
    mode->m_playersInitData[2].m_state = 3;
    mode->m_playersInitData[3].m_state = 3;
    advData->m_saveRequest = 0;
}

void sqSingleBoss::makeStageTable() {
    u8 candidates[9];
    for (int i = 0; i < 9; ++i) {
        u8* next = candidates;
        int count = 0;
        for (int candidate = 0; candidate < 9; ++candidate) {
            bool used = false;
            for (int j = 0; j < i; ++j) {
                if (candidate == m_bosses[j]) {
                    used = true;
                    break;
                }
            }
            if (!used) {
                *next++ = candidate;
                ++count;
            }
        }
        m_bosses[i] = candidates[randi(count * 1000) % count];
    }
    for (int i = 0; i < 9; ++i) {
        if (m_bosses[i] > 3) ++m_bosses[i];
        if (m_bosses[i] == 3 && randi(99) % 2 != 0) ++m_bosses[i];
    }
    m_bosses[9] = 10;
}

namespace {

// Marks the notices of the cleared mode. Returns whether a challenger that is not unlocked yet follows.
// BYTES: the flags are read and set as words; the class has one enum of two bits for each of them.
u32 checkHideElement(int difficulty) {
    u32 isChallenger = false;
    if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 1)) {
        reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 1;
    }
    if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 0x4000000) && difficulty >= 4) {
        reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 0x4000000;
    }
    if (!(g_GameGlobal->getCharaAppFlag()[1] & 0x100)) {
        gmAdvData* advData = g_GameGlobal->m_advData;
        gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
        if (advData->unk606_7 && (mode->m_playersInitData[1].m_characterKind == 7 || mode->m_playersInitData[1].m_characterKind == 0x15)) {
            isChallenger = true;
        }
        if (mode->m_playersInitData[0].m_characterKind == 7 || mode->m_playersInitData[0].m_characterKind == 0x15) {
            isChallenger = true;
        }
        if (isChallenger) {
            g_GameGlobal->getCharaAppFlag()[1] |= 0x80;
        }
    }
    return isChallenger;
}

} // namespace
