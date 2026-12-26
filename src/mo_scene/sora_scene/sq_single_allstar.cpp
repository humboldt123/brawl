#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <cstdio>
#include <gf/gf_boot_task.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <gm/gm_sel_char_data.h>
#include <mt/mt_prng.h>
#include <revolution/OS/OSError.h>
#include <sc/sc_fig_get_demo.h>
#include <sc/sc_gameover.h>
#include <sq/sq_lib.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_setup.h>
#include <sq/sq_single_allstar.h>
#include <sr/sr_common.h>
#include <types.h>
#include <ut/ut_relocate.h>
#include <sq/sq_global.h>

// gmAddSeal (the map name); sq_single_simple.cpp calls it by this stand-in name.
extern "C" void fn_80052AC0(int id, int num);
// HYPOTHESIS: the native menu conversion accepts one character kind.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);
void addMaxCheck(u32* total, u32 add, u32 max);

// gmAddFigure (the map name); gm_common.cpp defines it by this stand-in name.
extern "C" void fn_80052704(u16 id, int num);

// HYPOTHESIS: the settings of a fighter for one difficulty (0xE bytes).
struct AllstarFighterLevel {
    u8 m_cpuRank;                   // 0x0
    u8 _1;
    u16 m_attackReaction;           // 0x2 in percent
    u16 m_damageReaction;           // 0x4 in percent
    u8 m_cpuType;                   // 0x6
    u8 m_colorNo;                   // 0x7
    s8 m_stockCount;                // 0x8
    u8 _9[0x5];
};

// HYPOTHESIS: one fighter of an All-Star stage table (0x50 bytes); a kind of 0x3E ends the list.
struct AllstarStageFighter {
    u8 m_kind;
    u8 _1[0x3];
    float m_scale;                  // 0x4
    u8 _8[0x2];
    AllstarFighterLevel m_levels[5]; // 0xA
};
static_assert(sizeof(AllstarStageFighter) == 0x50, "Class is wrong size!");

// HYPOTHESIS: an All-Star stage table ("allstarStage%dTbl"): the stages to pick from (-1 ends the list) and the fighters.
struct AllstarStageTbl {
    s32 m_stageKinds[5];
    AllstarStageFighter m_fighters[5];

    int getNumFighters() const {
        int num;
        for (num = 0; num < 5; num++) {
            int kind = m_fighters[num].m_kind;
            if (kind == 0x3E) {
                break;
            }
        }
        return num;
    }
};

// HYPOTHESIS: the names of the variables.
static AllstarStageTbl* s_stageTables[2][19];   // the stage tables for one and for two players
static u8* s_tableData;                     // the preloaded tables
static u32 s_tableSize;                     // and their size
static int s_clearKind1;                 // the fighters that cleared the last stage (-1: none)
static int s_clearKind2;
static gfSceneManager* s_sceneManager;

// What a continue costs for each difficulty (divided by 10).
static int s_continueCosts[5] = { 10, 20, 30, 50, 100 };

// The song of the staff roll for each character (sq_single_simple has it).
extern u32 lbl_1_data_7458[];

// HYPOTHESIS: character kind to All-Star trophy ID mapping entry
struct AllstarFigureEntry {
    s32 charKind;
    s32 figId;
};

// HYPOTHESIS: All-Star trophy ID table
struct AllstarFigureTable {
    AllstarFigureEntry entries[37];
};

extern const AllstarFigureTable lbl_1_rodata_C28;

namespace {

void setupData(u8* buf, u32 size);
void setAllstarGetFigure(int charKind1, int charKind2);

}

// HYPOTHESIS: the flag of the application data that gmSetUseDragoon sets (gm_common.cpp reads it in the same way).
struct allstarAppFlags {
    u8 _0[0x28];
    bool m_isUseDragoon : 1;        // 0x28
};

extern "C" u32 fn_800516F0();               // gmLotFigure
extern "C" gmItSwitch* fn_80055DD4(int stageNo); // gmGetItemSwitchData_Allstar
extern "C" void fn_80051440(int num);       // gmAddCoin
extern "C" int gmGetCoinNum__Fv();

// The unlocks for a cleared all-star mode.
// BYTES: the flags are read and set as words; the class has one enum of two bits for each of them.
static inline void allstarSetInfoFlags(int difficulty) {
    if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[4] & 0x10000000)) {
        reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[4] |= 0x10000000;
        gmSetBGMIDUseEnable(0x2707);
    }
    if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 0x1000000) && difficulty >= 4) {
        reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 0x1000000;
    }
}

// The points after a continue: half of them, and the last digit counts the continues.
static inline u32 allstarGetContinueScore(u32 score) {
    u32 points;
    u32 count = score % 10;
    points = score - count;
    if (points != 0) {
        points /= 20;
        points *= 10;
    }
    if (count < 9) {
        ++count;
    }
    return points + count;
}

sqSingleAllstar* sqSingleAllstar::create() {
    sqSingleAllstar* seq = new (Heaps::GlobalMode) sqSingleAllstar("sqSingleAllstar");
    if (s_tableData == nullptr) {
        gfBootTask::PreLoadDataBuffer buf = gfBootTask::getPreLoadDataBuffer(0);
        s_tableData = buf.addr;
        s_tableSize = buf.size;
        setupData(s_tableData, s_tableSize);
    }
    return seq;
}

void sqSingleAllstar::start() {
    m_startParam = gfSceneManager::getInstance()->unk31C;
    if (s_sceneManager == nullptr) {
        s_sceneManager = gfSceneManager::getInstance();
    }
    if (m_startParam == 0xFF) {
        m_step = Step_Return;
        m_startParam = 0;
    } else {
        m_step = Step_Init;
        g_GameGlobal->initSelCharData();
        gmInitGlobalModeMelee(g_GameGlobal->m_modeMelee);
        g_GameGlobal->m_selCharData->unk2E_b7 = 1;
    }
}

static inline void allstarSetupGameover(sqSingleAllstar* seq) {
    gmGlobalCorps* corps;
    gmResultInfo* result;
    gmGlobalModeMelee* mode;
    int i;
    int kind = 2;
    result = g_GameGlobal->m_resultInfo;
    int rate = result->m_playersResultInfo[0].m_unk22C;
    if (seq->m_numPlayers == 2) {
        rate += result->m_playersResultInfo[1].m_unk22C;
        kind = 3;
    }
    int coin = gmCountMeleeCoin(kind, rate);
    if (coin < 1) {
        coin = 1;
    }
    result->m_playersResultInfo[0].m_unk234 += coin;
    fn_80051440(result->m_playersResultInfo[0].m_unk234);
    // The screen shows up to two of the fighters that won.
    corps = g_GameGlobal->m_corps;
    mode = g_GameGlobal->m_modeMelee;
    i = 0;
    int numInStage = (u8)corps->m_numFightersInCurrentStage;
    int numFighters = numInStage > 2 ? 2 : numInStage;
    for (; i < numFighters; i++) {
        gmPlayerCorpsInitData* fighter = &corps->m_playersInitData[corps->m_figureCount + i];
        gmPlayerInitData* player = &mode->m_playersInitData[seq->m_numPlayers + i];
        player->m_characterKind = fighter->m_characterKind;
        player->m_state = 1;
        player->m_colorFileNo = sqGetColorFileNo(fighter->m_characterKind, fighter->m_costumeId);
        g_stLoaderManager->m_loaderPlayers[seq->m_numPlayers + i]->_0x54[1] = 0;
    }
    scGameover* scene = static_cast<scGameover*>(s_sceneManager->searchScene("scGameover"));
    u32 score = result->m_playersResultInfo[0].m_unk23C;
    u32 scoreAfter = allstarGetContinueScore(score);
    int coinNum = gmGetCoinNum__Fv();
    int cost = s_continueCosts[seq->m_difficulty] * 10;
    scene->m_param.m_score = score;
    scene->m_param.m_scoreAfter = scoreAfter;
    scene->m_param.m_coins = coinNum;
    scene->m_param.m_cost = cost;
    scene->m_param.m_noContinue = 0;
    scene->m_param.m_unk14 = -1;
    s_sceneManager->setNextScene("scGameover", 0);
    seq->m_step = sqSingleAllstar::Step_GameoverEnd;
}

static inline void allstarSetupResult(sqSingleAllstar* seq) {
    int kind = 0;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int rate = result->m_playersResultInfo[0].m_unk22C;
    if (result->m_playersResultInfo[0].m_takeDamage != 0) {
        seq->m_isNoDamage = false;
    }
    if (seq->m_numPlayers == 2 && result->m_playersResultInfo[1].m_takeDamage != 0) {
        seq->m_isNoDamage = false;
    }
    result->m_isNoContinue = seq->m_continueCount == 0;
    result->m_unkE_4 = seq->m_continueCount == 0;
    result->m_isNoDamage = seq->m_isNoDamage;
    s_clearKind1 = result->m_playersResultInfo[0].m_characterKind;
    s_clearKind2 = -1;
    if (seq->m_numPlayers == 2) {
        rate += result->m_playersResultInfo[1].m_unk22C;
        s_clearKind2 = result->m_playersResultInfo[1].m_characterKind;
        kind = 1;
    }
    int coin = gmCountMeleeCoin(kind, rate);
    if (coin < 1) {
        coin = 1;
    }
    result->m_playersResultInfo[0].m_unk234 += coin;
    s_sceneManager->setNextScene("scSimpleResult", 0);
    seq->m_step = sqSingleAllstar::Step_ResultEnd;
}

static inline void allstarSetupSelChar(sqSingleAllstar* seq) {
    fn_1_3D2D8();
    s_sceneManager->setNextScene("scSelctCharacter", 0);
    g_GameGlobal->m_selCharData->_pad5[3] = 1; // HYPOTHESIS: an all-star game
    g_GameGlobal->m_selCharData->m_selCharType = 5;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    selChar->_0[0] = gmGetMenuDecisionPad() + 1; // the pad that opened the menu
    seq->m_step = sqSingleAllstar::Step_SelCharEnd;
}

void sqSingleAllstar::setNext() {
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
            s_sceneManager->setNextScene("scMemoryChange", m_nextLayout);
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
            allstarSetupSelChar(this);
            break;
        case Step_SelCharEnd:
            switch (s_sceneManager->unk1) {
            case 0:
                m_step = Step_Menu;
                break;
            case 1:
                m_step = Step_StageSetup;
                setupAllstarSetting();
                break;
            }
            isNext = true;
            break;
        case Step_StageSetup:
            setupAllstarStage();
            loadMemory(Step_Stage, 0);
            isNext = true;
            break;
        case Step_Stage:
            s_sceneManager->setNextScene("scMelee", 0);
            m_step = Step_StageEnd;
            break;
        case Step_StageEnd:
            switch (s_sceneManager->unk1) {
            case 1: {
                gmResultInfo* result = g_GameGlobal->m_resultInfo;
                if (result->m_decisionKind == gmResultInfo::Decision_Complete) {
                    loadMemory(Step_Result, 13);
                    result->m_unk1370 = m_stageNo + 1;
                    result->m_unk136C = m_stageNo + 1 >= 19;
                    result->m_stockCount = result->m_playersResultInfo[0].m_startStockCount;
                } else {
                    loadMemory(Step_Gameover, 13);
                }
                break;
            }
            default:
                m_step = Step_PrizeCheck;
                break;
            }
            gmAddSingleTimeAll((u32)g_GameGlobal->m_resultInfo->m_framesElapsed / 60, m_numPlayers);
            isNext = true;
            break;
        case Step_Gameover:
            allstarSetupGameover(this);
            break;
        case Step_GameoverEnd:
            switch (s_sceneManager->unk1) {
            case 0:
                setupContinue();
                loadMemory(Step_Stage, 0);
                break;
            case 1:
                m_step = Step_PrizeCheck;
                updateHiScore(false);
                break;
            }
            isNext = true;
            break;
        case Step_Result:
            allstarSetupResult(this);
            break;
        case Step_ResultEnd:
            fn_80051440(g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk234);
            m_stageNo++;
            if (m_stageNo >= 19) {
                loadMemory(Step_FigureGetDemo, 2);
            } else {
                m_step = Step_RestingPlaceSetup;
            }
            isNext = true;
            break;
        case Step_RestingPlaceSetup:
            for (int i = m_numPlayers; i < 4; i++) {
                if (g_stLoaderManager->m_loaderPlayers[i]) {
                    g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] |= 8;
                }
            }
            setupRestingPlace();
            loadMemory(Step_RestingPlace, 0);
            isNext = true;
            break;
        case Step_RestingPlace:
            s_sceneManager->setNextScene("scMelee", 0);
            m_step = Step_RestingPlaceEnd;
            break;
        case Step_RestingPlaceEnd:
            for (int i = m_numPlayers; i < 4; i++) {
                if (g_stLoaderManager->m_loaderPlayers[i]) {
                    g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] &= ~8;
                }
            }
            switch (s_sceneManager->unk1) {
            case 1:
                m_step = Step_StageSetup;
                break;
            default:
                m_step = Step_PrizeCheck;
                break;
            }
            isNext = true;
            break;
        case Step_FigureGetDemo:
            updateHiScore(true);
            allstarSetInfoFlags(m_difficulty);
            setAllstarGetFigure(s_clearKind1, s_clearKind2);
            s_sceneManager->setNextScene("scFigureGetDemo", 0);
            m_step = Step_FigureGetDemoEnd;
            break;
        case Step_FigureGetDemoEnd:
            loadMemory(Step_CharacterRoll, 12);
            isNext = true;
            break;
        case Step_CharacterRoll: {
            gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
            mode->m_meleeInitData.m_stageKind = 0x39;
            mode->m_meleeInitData.unk54 = lbl_1_data_7458[mode->m_playersInitData[0].m_characterKind];
            s_sceneManager->setNextScene("scCharacterRoll", 0);
            m_step = Step_CharacterRollEnd;
            break;
        }
        case Step_CharacterRollEnd:
            loadMemory(Step_Ending, 2);
            isNext = true;
            break;
        case Step_Ending: {
            int kind = muMenu::exchangeGmCharacterKind2MuStockchkind(g_GameGlobal->m_modeMelee->m_playersInitData[0].m_characterKind);
            switch (kind) {
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
                kind = 0x1B;
                break;
            }
            s_sceneManager->setNextScene("scEnding", kind + 0x32);
            m_step = Step_EndingEnd;
            break;
        }
        case Step_EndingEnd:
            m_step = Step_PrizeCheck;
            isNext = true;
            break;
        case Step_PrizeCheck:
            s_sceneManager->setNextSequence("sqPrizeCheck", sqPrizeCheck::Start_Allstar);
            break;
        case Step_Return:
            m_step = Step_Init;
            isNext = true;
            break;
        case Step_Menu:
            s_sceneManager->setNextSequence("sqMenuMain", 6);
            m_step = Step_End;
            break;
        }
    }
}

void sqSingleAllstar::exit() { }

// Sets up the match for the players and the list of all fighters of the mode in a random order.
void sqSingleAllstar::setupAllstarSetting() {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    gmInitGlobalModeMelee(mode);
    m_stageNo = 0;
    m_difficulty = selChar->unk2E_b7;
    m_easeCount = 0;
    m_continueCount = 0;
    m_isNoDamage = true;
    mode->m_meleeInitData.m_gameRule = 1;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_level = m_difficulty;
    mode->m_meleeInitData.m_scoreDisplay = false;
    mode->m_meleeInitData.m_0x3_2 = false;
    m_numPlayers = 0;
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_characterKind = 0x3E;
        mode->m_playersInitData[i].m_state = 3;
        mode->m_playersInitData[i].m_playerId = i;
        if (i < 2 && selChar->m_playersInitData[i].m_state == 0) {
            mode->m_playersInitData[i].m_state = 0;
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_teamNo = 0;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_playerId = i;
            mode->m_playersInitData[i].m_stockCount = 1;
            m_numPlayers++;
        }
    }
    mode->m_meleeInitData.m_numPlayers = m_numPlayers;
    gmGlobalCorps* corps = sqGetCorps(g_GameGlobal);
    corps->_0 = mode->m_meleeInitData.m_numPlayers;
    corps->_1 = 2;
    corps->m_isAllStarList = 1;
    corps->m_flag5_7 = false;
    corps->m_flag5_6 = false;
    corps->_6[0] = 0;
    // BYTES: the original clears the two unknown bytes at 0x08 with one halfword store.
    *(u16*)&corps->_6[2] = 0;
    corps->m_figureCount = 0;
    corps->m_heartMask = m_numPlayers == 1 ? 7 : 0x1F;
    int count = 0;
    gmPlayerCorpsInitData* fighter = corps->m_playersInitData;
    for (int stage = 0; stage < 19; stage++) {
        int order[5];
        for (int i = 1; i < 5; i++) {
            order[i] = -1;
        }
        AllstarStageTbl* table = s_stageTables[m_numPlayers - 1][stage];
        int left;
        for (left = 0; left < 5; left++) {
            order[left] = left;
            int kind = table->m_fighters[left].m_kind;
            if (kind == 0x3E) {
                break;
            }
        }
        while (left > 0) {
            int pick = randi(left);
            int index = order[pick];
            for (; pick < left; pick++) {
                if (pick < left - 1) {
                    order[pick] = order[pick + 1];
                }
            }
            int difficulty = m_difficulty;
            gmCharacterKind kind = sqGetPatchCHKind(static_cast<gmCharacterKind>((s8)table->m_fighters[index].m_kind));
            int color = sqGetPatchInfoColor(kind, table->m_fighters[index].m_levels[difficulty].m_colorNo, -1);
            fighter->m_characterKind = kind;
            fighter->m_costumeId = color;
            fighter->m_stockCount = table->m_fighters[index].m_levels[difficulty].m_stockCount;
            fighter->m_cpuType = table->m_fighters[index].m_levels[difficulty].m_cpuType;
            fighter->m_cpuRank = table->m_fighters[index].m_levels[difficulty].m_cpuRank;
            fighter->_1[0] = 0;
            fighter->m_attackReactionMul = (float)table->m_fighters[index].m_levels[difficulty].m_attackReaction / 100.0f;
            fighter->m_damageReactionMul = (float)table->m_fighters[index].m_levels[difficulty].m_damageReaction / 100.0f;
            fighter->m_scale = table->m_fighters[index].m_scale;
            OSReport("_entryAllStarList[%d]._cKind = %2d s:%d o:%f d:%f %s\n", count, fighter->m_stockCount, fighter->m_characterKind,
                fighter->m_attackReactionMul, fighter->m_damageReactionMul, getChKindNameString(fighter->m_characterKind));
            fighter++;
            count++;
            left--;
        }
    }
    corps->m_numFightersToBeat = count;
    gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
    result->m_playersResultInfo[0].m_unk234 = 0;
    result->m_playersResultInfo[0].m_unk23C = 0;
    result->m_playersResultInfo[0].m_unk238 = 0;
    result->m_unk1368 = 0;
    result->m_unk136C = 0;
    result->m_unk1370 = 0;
    mode->m_meleeInitData.m_numPlayers = 4;
}

// Sets up the match of a stage.
void sqSingleAllstar::setupAllstarStage() {
    m_easeCount = 0;
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    mode->m_meleeInitData.m_isUseRisetsan = g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7;
    mode->m_meleeInitData.m_isUseDragoon = reinterpret_cast<allstarAppFlags*>(g_GameGlobal->m_appData)->m_isUseDragoon;
    gmResetUseDragoon();
    mode->m_meleeInitData.m_gameMode = 4;
    mode->m_meleeInitData.m_0x1_1 = false;
    mode->m_meleeInitData.m_0x2_7 = true;
    mode->m_meleeInitData.m_0x1_0 = true;
    mode->m_meleeInitData.m_0x2_1 = true;
    mode->m_meleeInitData.m_0x2_5 = false;
    mode->m_meleeInitData.m_0x2_4 = false;
    mode->m_meleeInitData.m_allowPause = true;
    mode->m_meleeInitData.m_0x4_0 = false;
    mode->m_meleeInitData.m_0x7_3 = false;
    mode->m_meleeInitData.m_0x7_2 = false;
    mode->m_meleeInitData.m_corpsKind = 4;
    mode->m_meleeInitData.m_0x10 = 0x78;
    mode->m_meleeInitData.m_globalOffenseRatio = 0x2D;
    mode->m_meleeInitData.m_globalDefenseRatio = 0x5A;
    gmItSwitch* items = fn_80055DD4(m_stageNo);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 2;
    for (int i = 0; i < m_numPlayers; i++) {
        mode->m_playersInitData[i].m_0x9 = 0;
    }
    // One of the stages of the table that can be used.
    int player = m_numPlayers - 1;
    u16 stages[5];
    u16* stage = stages;
    int pick;
    AllstarStageTbl* table = s_stageTables[player][m_stageNo];
    int numStages = 0;
    for (int i = 0; i < 5; i++) {
        if (table->m_stageKinds[i] == -1) {
            break;
        }
        if (gmCheckSrStageKind(static_cast<srStageKind>(table->m_stageKinds[i])) == true) {
            numStages++;
            *stage++ = table->m_stageKinds[i];
        }
    }
    if (numStages == 0) {
        stages[numStages++] = table->m_stageKinds[0];
    }
    pick = randi(numStages);
    OSReport("***********************\n");
    OSReport("%d / %d\n", pick, numStages);
    mode->m_meleeInitData.m_stageKind = stages[pick];
    OSReport("%d : %s\n", mode->m_meleeInitData.m_stageKind, getStageNameString(mode->m_meleeInitData.m_stageKind));
    int numFighters = table->getNumFighters();
    corps->m_numFightersInCurrentStage = numFighters;
    corps->m_remainingFightersToBeat = numFighters;
    mode->m_meleeInitData.m_numPlayers = 4;
    corps->m_flags |= 0x80;
    setupPosition();
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}

void sqSingleAllstar::setupRestingPlace() {
    gmGlobalModeMelee* melee;
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    melee = g_GameGlobal->m_modeMelee;
    corps->m_figureCount += corps->m_numFightersInCurrentStage;
    corps->m_remainingFightersToBeat = corps->m_numFightersToBeat - corps->m_figureCount;
    corps->m_flags |= 0x80;
    corps->m_stageNo = m_stageNo;
    corps->m_extraFigureId = (m_stageNo % 3 == 0) ? fn_800516F0() : 0;
    gmMeleeInitData* init = &melee->m_meleeInitData;
    init->m_gameMode = 5;
    init->m_0x1_1 = false;
    init->m_0x2_7 = true;
    init->m_0x1_0 = true;
    init->m_0x2_5 = true;
    init->m_0x2_4 = true;
    init->m_0x2_1 = true;
    init->m_allowPause = true;
    init->m_0x4_0 = false;
    init->m_0x7_2 = false;
    init->m_0x7_3 = true;
    init->m_corpsKind = 4;
    init->m_itemFrequency = 0;
    init->m_itSwitch.m_item.m_mask = 0;
    init->m_itSwitch.m_pokemon.m_mask = 0;
    init->m_itSwitch.m_assist.m_mask = 0;
    init->m_stageKind = 0x36;
    init->m_numPlayers = m_numPlayers;
    init->m_0x10 = 0x20;
    for (int i = 0; i < m_numPlayers; i++) {
        melee->m_playersInitData[i].m_0x9 = 1;
    }
    for (int i = m_numPlayers; i < 4; i++) {
        melee->m_playersInitData[i].m_state = 3;
    }
    int player = m_numPlayers - 1;
    corps->m_numFightersInCurrentStage = s_stageTables[player][m_stageNo]->getNumFighters();
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    fn_8010F960(init->m_stageKind, &init->m_subStageKind, &init->unk54, 0);
}

// Continues the stage: takes the coins, halves the points and lowers the rank of the enemies.
void sqSingleAllstar::setupContinue() {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    result->m_playersResultInfo[0].m_unk23C = allstarGetContinueScore(result->m_playersResultInfo[0].m_unk23C);
    if (m_numPlayers == 2) {
        result->m_playersResultInfo[1].m_unk23C = allstarGetContinueScore(result->m_playersResultInfo[1].m_unk23C);
    }
    gmSubCoin(s_continueCosts[m_difficulty] * 10);
    for (int i = 0; i < m_numPlayers; ++i) {
        mode->m_playersInitData[i].m_stockCount = 1;
        mode->m_playersInitData[i].m_startDamage = 0;
    }
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    for (int i = 0; i < (u8)corps->m_numFightersInCurrentStage; ++i) {
        gmPlayerCorpsInitData* fighter = &corps->m_playersInitData[corps->m_figureCount + i];
        if (fighter->m_characterKind >= 0x1D && fighter->m_characterKind <= 0x22) {
            fighter->m_stockCount = 3;
        } else {
            fighter->m_stockCount = 1;
        }
        if (m_easeCount < 3) {
            int rank = (u8)fighter->m_cpuRank - 10;
            fighter->m_cpuRank = rank < 0 ? 0 : rank;
        }
    }
    if (m_continueCount < 9) {
        ++m_continueCount;
    }
    if (m_easeCount < 3) {
        ++m_easeCount;
    }
    setupPosition();
}

void sqSingleAllstar::updateHiScore(bool clear) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int* challenge;
    if (m_numPlayers == 1) {
        u32 score = result->m_playersResultInfo[0].m_unk23C;
        gmGlobalRecord::CharaNumData* record = g_GameGlobal->getGlobalRecordCharaNumDatap(
            (u8)exchangeGmCharacterKindToMuCharKind__6muMenuFiii(melee->m_playersInitData[0].m_characterKind));
        if (record->unkA4 < score) record->unkA4 = score;
        if (clear) {
            int level = m_difficulty + 1;
            if (record->unk9C_7 < level) record->unk9C_7 = level;
        }
    } else {
        u8 kind1 = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(melee->m_playersInitData[0].m_characterKind);
        u8 kind2 = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(melee->m_playersInitData[1].m_characterKind);
        u32 score = 0;
        addMaxCheck(&score, result->m_playersResultInfo[0].m_unk23C, 0xFFFFFFFF);
        addMaxCheck(&score, result->m_playersResultInfo[1].m_unk23C, 0xFFFFFFFF);
        gmGlobalRecord* record = g_GameGlobal->m_record;
        if (record->unk34D8 < score) {
            record->unk34D4_1 = 1;
            record->unk34D8 = score;
            record->unk3524 = kind1;
            record->unk3525 = melee->m_playersInitData[0].m_colorNo;
            record->unk3526 = kind2;
            record->unk3527 = melee->m_playersInitData[1].m_colorNo;
        }
        if (clear) {
            int level = m_difficulty + 1;
            if (record->unk34D4_10 < level) record->unk34D4_10 = level;
        }
    }
    if (clear) {
        if (isClearGetterOpen(0x41) == 1) {
            if (m_difficulty == 1) fn_80052AC0(0x28E, 1);
        }
        int ids[6] = {0x2C, 0x22, 0x41, 0x5F, 0x3C, 0x62};
        challenge = ids;
        for (int i = 0; i < 6; i++, challenge++) {
            int id = *challenge;
            if (isClearGetterOpen(id) != 0) continue;
            int open = 0;
            switch (id) {
            case 0x2C: if (m_continueCount == 0) open = 1; break;
            case 0x22: if (m_difficulty == 0) open = 1; break;
            case 0x41: if (m_difficulty == 1) open = 1; break;
            case 0x5F: if (m_difficulty == 2) open = 1; break;
            case 0x3C: if (m_difficulty == 3) open = 1; break;
            case 0x62: if (m_difficulty == 4) open = 1; break;
            }
            if (open != 0) setClearGetterOpen(id);
        }
    }
}

// The places where the fighters start.
void sqSingleAllstar::setupPosition() {
    gmPlayerInitData* players = g_GameGlobal->m_modeMelee->m_playersInitData;
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    players[0].m_startPointIdx = 0;
    players[1].m_startPointIdx = 1;
    players[2].m_startPointIdx = 2;
    players[3].m_startPointIdx = 3;
    if (m_numPlayers == 1) {
        if ((u8)corps->m_numFightersInCurrentStage != 1) {
            players[0].m_startPointIdx = 0;
            players[1].m_startPointIdx = 1;
            players[2].m_startPointIdx = 3;
            players[3].m_startPointIdx = 2;
        }
    } else if ((u8)corps->m_numFightersInCurrentStage == 1) {
        players[0].m_startPointIdx = 0;
        players[1].m_startPointIdx = 2;
        players[2].m_startPointIdx = 1;
        players[3].m_startPointIdx = 3;
    } else {
        players[0].m_startPointIdx = 0;
        players[1].m_startPointIdx = 2;
        players[2].m_startPointIdx = 3;
        players[3].m_startPointIdx = 1;
    }
}

namespace {

void setupData(u8* buf, u32 size) {
    utRelocate relocate(buf, size);
    for (int i = 0; i < 19; i++) {
        char name[64];
        std::sprintf(name, "allstarStage%dTbl", i + 1);
        s_stageTables[0][i] = static_cast<AllstarStageTbl*>(relocate.getPublicAddress(name));
    }
    for (int i = 0; i < 19; i++) {
        char name[64];
        std::sprintf(name, "allstarStage%dTbl2p", i + 1);
        s_stageTables[1][i] = static_cast<AllstarStageTbl*>(relocate.getPublicAddress(name));
    }
}

__declspec(force_export) void setAllstarGetFigure(int charKind1, int charKind2) {
    scFigureGetDemo* scene = static_cast<scFigureGetDemo*>(s_sceneManager->searchScene("scFigureGetDemo"));
    AllstarFigureTable table = lbl_1_rodata_C28;
    s32 figId = 0;
    for (int i = 0; i < 2; i++) {
        int kind = (i == 0) ? charKind2 : charKind1;
        if (kind != -1) {
            switch (kind) {
            case 0x11:
            case 0x12:
                kind = 0x10;
                break;
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x21:
            case 0x22:
                kind = 0x1D;
                break;
            }
            for (int j = 0; j < 37; j++) {
                if (kind == table.entries[j].charKind) {
                    figId = table.entries[j].figId;
                    break;
                }
            }
            fn_80052704(figId, 1);
        }
    }
    scene->unkC = figId;
    for (int i = 0; i < 37; i++) {
        if (gmCheckExistFigure(table.entries[i].figId) == true) {
            s32 id = table.entries[i].figId;
            if (id != figId) {
                scene->unk10.pushBack(id);
            }
        }
    }
}

}
