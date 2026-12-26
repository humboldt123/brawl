#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define ST_ADVENTURE2_IMPL // the 0x607 flag bits of the adventure data
#include <ad/ad_keep_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_boot_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mu/menu.h>
#include <sc/sc_fig_get_demo.h>
#include <gm/gm_global_corps.h>
#include <gm/gm_hide_lib.h>
#include <mt/mt_prng.h>
#include <sc/sc_gameover.h>
#include <sc/sc_intro.h>
#include <sq/sq_lib.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_setup.h>
#include <sq/sq_single_simple.h>
#include <types.h>
#include <ut/ut_relocate.h>
#include <sq/sq_global.h>

// HYPOTHESIS: the settings of an opponent for one difficulty (0xE bytes).
struct SimpleFighterLevel {
    u8 m_cpuRank;                   // 0x0
    u8 _1;
    u16 m_attackReaction;           // 0x2 in percent
    u16 m_damageReaction;           // 0x4 in percent
    u8 m_cpuType;                   // 0x6
    u8 m_colorNo;                   // 0x7
    s8 m_stockCount;                // 0x8 (the number of fighters of a corps stage)
    u8 _9;
    u16 m_hitPointMax;              // 0xA
    u16 m_startDamage;              // 0xC
};

// HYPOTHESIS: an opponent (or a partner) of a stage of the Classic mode (0x50 bytes); a kind of -1: none.
struct SimpleStageFighter {
    s8 m_kind;                      // 0x0
    u8 m_flag;                      // 0x1 1: metal, 2: invisible
    u8 _2[2];
    float m_scale;                  // 0x4
    u8 m_teamNo;                    // 0x8 0: a partner of the player
    bool m_isNoVoice;               // 0x9
    SimpleFighterLevel m_levels[5]; // 0xA
};
static_assert(sizeof(SimpleStageFighter) == 0x50, "Class is wrong size!");

// HYPOTHESIS: a stage of the Classic mode ("simpleStage%dTbl").
struct SimpleStageTbl {
    s32 m_type;                     // 0x00 0: normal, 1: a team battle, 2: against a corps
    s32 m_stageKinds[4];            // 0x04 the stages to pick from
    SimpleStageFighter m_fighters[3]; // 0x14
};

extern const double lbl_1_rodata_A28;

// gmAddSeal (the map name); gm_common.cpp defines it by this stand-in name.
extern "C" void fn_80052AC0(int id, int num);
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);

// HYPOTHESIS: the names of the variables.
static SimpleStageTbl* s_stageTables[13];   // the preloaded tables
static SimpleStageTbl* s_stages[13];        // the tables of the stages of this game
static u16 s_stageKinds[13];                // and where they are played
static int s_stageTableSizes[13];
static int s_lastKinds[3];                  // the opponents of the last stage
static u8* s_tableData;
static u32 s_tableSize;
static gfSceneManager* s_sceneManager;
// What a continue costs for each difficulty (divided by 10).
static u32 s_continueCosts[5] = {10, 20, 30, 50, 100};
static int s_numStageTables = 13;

// HYPOTHESIS: the fighters that can come as an opponent, their series, and whether they were already chosen.
struct SqHitRow {
    int m_charKind;                 // 0x0
    int m_series;                   // 0x4
    u8 m_state;                    // 0x8
};
static SqHitRow s_hitTable[35] = {
    { 0, 1, 0 },
    { 1, 2, 0 },
    { 2, 5, 0 },
    { 3, 6, 0 },
    { 5, 11, 0 },
    { 6, 14, 0 },
    { 7, 15, 0 },
    { 8, 17, 0 },
    { 9, 1, 0 },
    { 10, 12, 0 },
    { 11, 9, 0 },
    { 12, 1, 0 },
    { 13, 1, 0 },
    { 14, 5, 0 },
    { 16, 3, 0 },
    { 19, 10, 0 },
    { 20, 0, 0 },
    { 21, 15, 0 },
    { 22, 5, 0 },
    { 23, 16, 0 },
    { 24, 14, 0 },
    { 25, 7, 0 },
    { 26, 18, 0 },
    { 27, 9, 0 },
    { 28, 2, 0 },
    { 29, 17, 0 },
    { 35, 14, 0 },
    { 36, 17, 0 },
    { 37, 10, 0 },
    { 38, 4, 0 },
    { 39, 17, 0 },
    { 40, 5, 0 },
    { 41, 15, 0 },
    { 42, 8, 0 },
    { 43, 13, 0 },
};

// The song of the staff roll for each character (sq_single_allstar uses it, too).
u32 lbl_1_data_7458[46] = {
    0xFF00271A, 0xFF00272D, 0xFF002739, 0xFF002748, 0xFF002748, 0xFF002750,
    0xFF00275A, 0xFF002763, 0xFF00276F, 0xFF00271C, 0xFF00277A, 0xFF00278F,
    0xFF00281D, 0xFF00271A, 0xFF00273B, 0xFF00273B, 0xFF0027C9, 0xFF0027C9,
    0xFF0027C9, 0xFF00280F, 0xFF0027D4, 0xFF002765, 0xFF00273F, 0xFF0027A2,
    0xFF00275C, 0xFF0027C0, 0xFF00279F, 0xFF002796, 0xFF00272D, 0xFF002770,
    0xFF002770, 0xFF002770, 0xFF002770, 0xFF002770, 0xFF002770, 0xFF002758,
    0xFF002776, 0xFF00278D, 0xFF0027C4, 0xFF002770, 0xFF00273E, 0xFF002767,
    0xFF0027EC, 0xFF0027FE, 0xFF00281D, 0xFF0027A2,
};

namespace {
void setupData(u8* data, u32 size);
void decisionStage(int kind);
void setSimpleGetFigure(int kind);
void setupChallenger();
void checkHideElement(u8 characterKind, u32 playFrames, u32 difficulty, int continueCount);
}

// HYPOTHESIS: the flag of the application data that gmSetUseDragoon sets (gm_common.cpp reads it in the same way).
struct simpleAppFlags {
    u8 _0[0x28];
    bool m_isUseDragoon : 1;        // 0x28
};

void gmInitGlobalModeMelee(gmGlobalModeMelee* mode);
void gmGlobalCorpsConvertAllStarToCorps(gmGlobalCorps* corps);
extern "C" int getNumCharColor__6muMenuFiii(int selchKind);
extern "C" gmItSwitch* gmGetItemSwitchData_Simple__Fi(int stageNo);
void gmAddSingleTimeAll(u32 seconds, u32 numPlayers);
extern "C" int gmGetCoinNum__Fv();
extern "C" void fn_80051440(int num);       // gmAddCoin
extern "C" void fn_1_3D3EC();               // sqClearMetamorphosisCpuFighter
extern "C" void fn_1_2636C(void* seq);      // sqSingleSimple::setIntroSetting

sqSingleSimple* sqSingleSimple::create() {
    sqSingleSimple* seq = new (Heaps::GlobalMode) sqSingleSimple("sqSingleSimple");
    if (s_tableData == 0) {
        gfBootTask::PreLoadDataBuffer buf = gfBootTask::getPreLoadDataBuffer(1);
        u8* data = buf.addr;
        u32 size = buf.size;
        s_tableData = data;
        s_tableSize = size;
        setupData(data, size);
    }
    return seq;
}

void sqSingleSimple::start() {
    m_startParam = gfSceneManager::getInstance()->unk31C;
    if (s_sceneManager == 0) {
        s_sceneManager = gfSceneManager::getInstance();
    }
    if (m_startParam == 0xff) {
        m_step = Step_Return;
        m_prizeCheckKind = 0;
        m_startParam = 0;
    } else {
        m_step = Step_Init;
        m_prizeCheckKind = 0;
        m_savedAppFlag = g_gfApplication->unk110Value != 0;
        g_GameGlobal->initSelCharData();
        g_GameGlobal->m_selCharData->unk2E_b7 = 1;
    }
}

// The points after a continue: half of them, and the last digit counts the continues.
static inline u32 simpleGetContinueScore(u32 score) {
    u32 count = score % 10;
    u32 points = score - count;
    if (points != 0) {
        points /= 20;
        points *= 10;
    }
    if (count < 9) {
        ++count;
    }
    return points + count;
}

void sqSingleSimple::setNext() {
    bool isNext = true;
    bool isContinued = false;
    while (isNext) {
        isNext = false;
        switch (m_step) {
        default:
            m_step = Step_Init;
        case Step_Init:
            gmInitGlobalModeMelee(sqGetModeMelee(g_GameGlobal));
            loadMemory(Step_SelChar, 13);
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
        case Step_SelChar: {
            fn_1_3D2D8();
            s_sceneManager->setNextScene("scSelctCharacter", 0);
            sqGetSelCharData(g_GameGlobal)->_pad5[3] = 1;
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 4;
            gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
            selChar->_0[0] = gmGetMenuDecisionPad() + 1;
            m_step = Step_SelCharEnd;
            break;
        }
        case Step_SelCharEnd:
            switch (s_sceneManager->unk1) {
            case 0:
                m_step = Step_Menu;
                break;
            case 1:
                setSimpleSetting();
                m_step = Step_Intro;
                setStageSetting();
                break;
            }
            isNext = true;
            break;
        case Step_Intro: {
            if (!isContinued) {
                m_stageContinueCount = 0;
            }
            fn_1_2636C(this);
            s_sceneManager->setNextScene("scIntro", 0);
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            scIntro* scene = static_cast<scIntro*>(s_sceneManager->searchScene("scIntro"));
            scene->m_rumbleController = (u8)mode->m_playersInitData[0].m_controllerNo - 1;
            scene->m_rumbleSetting = mode->m_playersInitData[0].m_nameIndex;
            m_step = Step_IntroEnd;
            break;
        }
        case Step_IntroEnd:
            loadMemory(Step_Stage, 0);
            isNext = true;
            break;
        case Step_Stage:
            g_gfApplication->unk110Value = m_savedAppFlag;
            s_sceneManager->setNextScene("scMelee", 0);
            m_step = Step_StageEnd;
            break;
        case Step_BossSetup:
            setBossStageSetting();
            m_step = Step_BossLoad;
            isNext = true;
            break;
        case Step_BossLoad:
            sqGetModeMelee(g_GameGlobal)->m_meleeInitData.m_stageKind = 0x3D;
            loadMemory(Step_Boss, 6);
            isNext = true;
            break;
        case Step_Boss:
            g_gfApplication->unk110Value = m_savedAppFlag;
            sqGetAdvData(g_GameGlobal)->m_saveRequest = 6;
            s_sceneManager->setNextScene("scMelee", 0);
            m_step = Step_BossEnd;
            break;
        case Step_StageEnd:
            switch (s_sceneManager->unk1) {
            case 1: {
                gmResultInfo* result;
                gmGlobalModeMelee* mode;
                bool isFailed = false;
                mode = sqGetModeMelee(g_GameGlobal);
                result = sqGetResultInfo(g_GameGlobal);
                result->m_playersResultInfo[0].m_controllerNo = mode->m_playersInitData[0].m_controllerNo;
                if (mode->m_meleeInitData.m_stageKind != 0x38) {
                    // HYPOTHESIS: the frames left on the clock (0x24C of the player result, not named yet).
                    m_playFrames += STAGE_FRAMES - *reinterpret_cast<int*>(&result->m_playersResultInfo[0]._248[4]);
                    m_stockCount = result->m_playersResultInfo[0].m_startStockCount;
                    if (m_stockCount == 0 || result->m_decisionKind == gmResultInfo::Decision_Timeup) {
                        isFailed = true;
                    }
                }
                if (isFailed == true) {
                    loadMemory(Step_Gameover, 13);
                } else {
                    loadMemory(Step_Result, 13);
                }
                break;
            }
            case 2:
            default:
                m_step = Step_PrizeCheck;
                m_prizeCheckKind = sqPrizeCheck::Start_Simple;
                break;
            }
            gmAddSingleTimeAll((u32)sqGetResultInfo(g_GameGlobal)->m_framesElapsed / 60, 1);
            isNext = true;
            break;
        case Step_BossEnd: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            mode->m_meleeInitData.m_stageKind = 0x41;
            gmAdvData* advData = sqGetAdvData(g_GameGlobal);
            switch (advData->unk605) {
            case 1:
            default:
                m_playFrames += STAGE_FRAMES - advData->unk61C;
                loadMemory(Step_Result, 13);
                mode->m_playersInitData[0].m_state = 3;
                mode->m_playersInitData[1].m_state = 3;
                mode->m_playersInitData[2].m_state = 3;
                sqGetResultInfo(g_GameGlobal)->m_playersResultInfo[0].m_startStockCount = advData->unk5FA + 1;
                break;
            case 0:
                if (advData->unk61C == 0) {
                    m_playFrames += STAGE_FRAMES;
                    u8 stockCount = advData->unk5FA;
                    if ((s8)stockCount > 0) {
                        m_stockCount = stockCount;
                        setBossStageSetting();
                        m_step = Step_Boss;
                    } else {
                        loadMemory(Step_Gameover, 2);
                    }
                } else {
                    loadMemory(Step_Result, 13);
                    mode->m_playersInitData[0].m_state = 3;
                    mode->m_playersInitData[1].m_state = 3;
                    mode->m_playersInitData[2].m_state = 3;
                    sqGetResultInfo(g_GameGlobal)->m_playersResultInfo[0].m_startStockCount = advData->unk5FA + 1;
                }
                break;
            case 5:
                m_step = Step_PrizeCheck;
                m_prizeCheckKind = sqPrizeCheck::Start_Simple;
                break;
            case 3:
                loadMemory(Step_Gameover, 13);
                break;
            }
            isNext = true;
            break;
        }
        case Step_Gameover: {
            gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
            int rate = result->m_playersResultInfo[0].m_unk22C;
            if (sqGetModeMelee(g_GameGlobal)->m_meleeInitData.m_gameMode == Game_Mode_Adventure) {
                rate = sqGetAdvData(g_GameGlobal)->unk4918;
                result->m_playersResultInfo[0].m_unk234 = 0;
            }
            int coin = gmCountMeleeCoin(2, rate);
            if (coin < 1) {
                coin = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coin;
            fn_80051440(result->m_playersResultInfo[0].m_unk234);
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            if (mode->m_meleeInitData.m_gameMode != Game_Mode_Adventure) {
                if (mode->m_meleeInitData.m_corpsKind == 4) {
                    mode->m_playersInitData[1].m_state = 3;
                    mode->m_playersInitData[2].m_state = 3;
                    mode->m_playersInitData[3].m_state = 3;
                } else {
                    fn_1_3D3EC();
                }
            }
            scGameover* scene = static_cast<scGameover*>(s_sceneManager->searchScene("scGameover"));
            u32 score = result->m_playersResultInfo[0].m_unk23C;
            u32 scoreAfter = simpleGetContinueScore(score);
            int coinNum = gmGetCoinNum__Fv();
            int cost = s_continueCosts[m_difficulty] * 10;
            scene->m_param.m_score = score;
            scene->m_param.m_scoreAfter = scoreAfter;
            scene->m_param.m_coins = coinNum;
            scene->m_param.m_cost = cost;
            scene->m_param.m_noContinue = 0;
            scene->m_param.m_unk14 = -1;
            s_sceneManager->setNextScene("scGameover", 0);
            m_step = Step_GameoverEnd;
            break;
        }
        case Step_GameoverEnd:
            switch (s_sceneManager->unk1) {
            case 0:
                isContinued = true;
                if (m_stageNo >= 13) {
                    m_step = Step_BossSetup;
                } else {
                    m_step = Step_Intro;
                }
                setStageContinueSetting();
                break;
            case 1:
                updateHiScore(m_characterKind, 0, sqGetResultInfo(g_GameGlobal)->m_playersResultInfo[0].m_unk23C);
                m_step = Step_PrizeCheck;
                m_prizeCheckKind = sqPrizeCheck::Start_Simple;
                break;
            }
            isNext = true;
            break;
        case Step_Result: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
            if (mode->m_meleeInitData.m_stageKind != 0x38) {
                s8 stockCount = sqGetSelCharData(g_GameGlobal)->unk2E_b4;
                if (result->m_playersResultInfo[0].m_startStockCount != stockCount || m_continueCount > 0) {
                    m_isNoMiss = 0;
                }
                if (result->m_playersResultInfo[0].m_takeDamage != 0 || m_isNoMiss == 0) {
                    m_isNoDamage = 0;
                }
                result->m_isNoContinue = m_continueCount == 0;
                result->m_unkE_4 = m_isNoMiss;
                result->m_isNoDamage = m_isNoDamage;
            }
            result->m_unk1370 = mode->m_meleeInitData.m_stageKind == 0x38 ? 0xFFFF : m_fightNo;
            result->m_unk136C = m_stageNo >= 13;
            result->m_stockCount = m_stockCount;
            if (result->m_unk136C) {
                result->m_unk1374 = m_difficulty;
            }
            m_resultCharacterKind = result->m_playersResultInfo[0].m_characterKind;
            int rate = result->m_playersResultInfo[0].m_unk22C;
            if (mode->m_meleeInitData.m_gameMode == Game_Mode_Adventure) {
                gmAdvData* advData = sqGetAdvData(g_GameGlobal);
                rate = advData->unk4918;
                result->m_playersResultInfo[0].m_unk240 = advData->unk61C / 60;
                result->m_playersResultInfo[0].m_unk244 = result->m_playersResultInfo[0].m_giveDamage;
                result->m_playersResultInfo[0].m_unk234 = 0;
            }
            int coin = gmCountMeleeCoin(0, rate);
            if (coin < 1) {
                coin = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coin;
            s_sceneManager->setNextScene("scSimpleResult", 0);
            m_step = Step_ResultEnd;
            m_stageNo++;
            if (m_stageNo < 13) {
                setStageSetting();
            }
            break;
        }
        case Step_ResultEnd:
            fn_80051440(sqGetResultInfo(g_GameGlobal)->m_playersResultInfo[0].m_unk234);
            if (m_stageNo == 13) {
                m_stageContinueCount = 0;
                m_step = Step_BossSetup;
            } else if (m_stageNo > 13) {
                loadMemory(Step_FigureGetDemo, 2);
            } else {
                m_step = Step_Intro;
            }
            isNext = true;
            break;
        case Step_FigureGetDemo:
            updateHiScore(m_characterKind, 1, sqGetResultInfo(g_GameGlobal)->m_playersResultInfo[0].m_unk23C);
            checkHideElement(m_characterKind, m_playFrames, m_difficulty, m_continueCount);
            setSimpleGetFigure(m_resultCharacterKind);
            s_sceneManager->setNextScene("scFigureGetDemo", 0);
            m_step = Step_FigureGetDemoEnd;
            break;
        case Step_FigureGetDemoEnd:
            loadMemory(Step_CharacterRoll, 12);
            isNext = true;
            break;
        case Step_CharacterRoll: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            mode->m_playersInitData[0].m_characterKind = m_characterKind;
            mode->m_meleeInitData.m_stageKind = 0x39;
            mode->m_meleeInitData.unk54 = lbl_1_data_7458[m_characterKind];
            s_sceneManager->setNextScene("scCharacterRoll", 0);
            m_step = Step_CharacterRollEnd;
            break;
        }
        case Step_CharacterRollEnd:
            loadMemory(Step_Ending, 2);
            isNext = true;
            break;
        case Step_Ending: {
            int kind = muMenu::exchangeGmCharacterKind2MuStockchkind(m_characterKind);
            switch (kind) {
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
                kind = 0x1B;
                break;
            }
            s_sceneManager->setNextScene("scEnding", kind);
            m_step = Step_EndingEnd;
            break;
        }
        case Step_EndingEnd:
            setupChallenger();
            m_step = Step_PrizeCheck;
            m_prizeCheckKind = sqPrizeCheck::Start_SimpleChallenger;
            isNext = true;
            break;
        case Step_PrizeCheck:
            s_sceneManager->setNextSequence("sqPrizeCheck", m_prizeCheckKind);
            break;
        case Step_Return:
            m_step = Step_Init;
            isNext = true;
            break;
        case Step_Menu:
            s_sceneManager->setNextSequence("sqMenuMain", 4);
            m_step = Step_End;
            break;
        }
    }
}

void sqSingleSimple::setSimpleSetting() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmSelCharData* sel = g_GameGlobal->m_selCharData;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    m_difficulty = sel->unk2E_b7;
    u8 mid = sel->unk2E_b4;
    m_stageNo = 0;
    m_stockCount = mid;
    m_fightNo = 0;
    m_playFrames = 0;
    m_stageContinueCount = 0;
    m_continueCount = 0;
    m_isNoDamage = 1;
    m_isNoMiss = 1;
    gmInitGlobalModeMelee(melee);
    melee->m_meleeInitData.m_gameRule = 1;
    melee->m_meleeInitData.m_isTeams = 0;
    melee->m_meleeInitData.m_timeLimitFrames = 0x4650;
    melee->m_meleeInitData.m_level = m_difficulty;
    melee->m_meleeInitData.m_scoreDisplay = true;
    melee->m_meleeInitData.m_0x3_2 = false;
    melee->m_meleeInitData.m_globalOffenseRatio = 0x2D;
    melee->m_meleeInitData.m_globalDefenseRatio = 0x5A;
    melee->m_playersInitData[0].m_state = 0;
    u8 kind = sel->m_playersInitData[0].m_characterKind;
    melee->m_playersInitData[0].m_characterKind = kind;
    melee->m_playersInitData[0].m_teamNo = 0;
    u8 color = sel->m_playersInitData[0].m_colorFileNo;
    melee->m_playersInitData[0].m_colorNo = color;
    int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
    melee->m_playersInitData[0].m_colorFileNo = selchk == Selch_SelectNone
        ? 0
        : muMenu::getFighterColorFileNo(selchk, color);
    melee->m_playersInitData[0].m_nameIndex = sel->m_playersInitData[0].m_nameIndex;
    melee->m_playersInitData[0].m_controllerNo = sel->m_playersInitData[0].m_controllerNo;
    melee->m_playersInitData[0].m_playerId = 0;
    result->m_playersResultInfo[0].m_unk234 = 0;
    result->m_playersResultInfo[0].m_unk23C = 0;
    result->m_playersResultInfo[0].m_unk238 = 0;
    result->m_unk1368 = 0;
    result->m_unk136C = 0;
    result->m_unk1370 = 0;
    u8 kind2 = melee->m_playersInitData[0].m_characterKind;
    m_characterKind = kind2;
    decisionStage(kind2);
    g_GameGlobal->m_advData->m_flags.m_unk1 = 0;
}

// Sets up the fighters of the stage.
void sqSingleSimple::setStageSetting() {
    SimpleStageTbl* table;
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    table = s_stages[m_stageNo];
    mode->m_meleeInitData.m_stageKind = s_stageKinds[m_stageNo];
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_isUseRisetsan = g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7;
    mode->m_meleeInitData.m_isUseDragoon = reinterpret_cast<simpleAppFlags*>(g_GameGlobal->m_appData)->m_isUseDragoon;
    gmResetUseDragoon();
    for (int i = 1; i < 4; i++) {
        gmInitPlayerDataDefault(&mode->m_playersInitData[i], i);
    }
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_playerId = i;
        mode->m_playersInitData[i].m_startPointIdx = i;
    }
    if (mode->m_meleeInitData.m_stageKind == 0x38) {
        // A bonus stage.
        mode->m_meleeInitData.m_gameMode = 3;
        mode->m_meleeInitData.m_timeLimitFrames = 2 * 60 * 60;
        mode->m_playersInitData[0].m_stockCount = 1;
        mode->m_meleeInitData.m_scoreDisplay = false;
        mode->m_meleeInitData.m_0x3_2 = false;
        u8 level = m_difficulty;
        if (m_stageNo >= 5) {
            level++;
        }
        if (level >= 5) {
            level = 4;
        }
        mode->m_meleeInitData.m_subStageKind = level;
        mode->m_meleeInitData.m_level = level;
        if (level != 0) {
            u32* flags = reinterpret_cast<u32*>(g_GameGlobal->getHideEtcAppFlag());
            int index = level + 7;
            flags[index * 2 / 32] |= 1 << (index * 2 % 32);
        }
        mode->m_meleeInitData.m_corpsKind = 3;
    } else {
        mode->m_meleeInitData.m_gameMode = 2;
        mode->m_meleeInitData.m_timeLimitFrames = STAGE_FRAMES;
        mode->m_playersInitData[0].m_stockCount = m_stockCount;
        mode->m_meleeInitData.m_scoreDisplay = true;
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_subStageKind = 0;
        mode->m_meleeInitData.m_level = m_difficulty;
        mode->m_meleeInitData.m_corpsKind = 0;
        if (table->m_type == 2) {
            mode->m_meleeInitData.m_corpsKind = 4;
        }
        m_fightNo++;
    }
    if (table->m_type == 2) {
        gmGlobalCorps* corps = sqGetCorps(g_GameGlobal);
        for (int i = 1; i < 4; i++) {
            mode->m_playersInitData[i].m_characterKind = 0x3E;
            mode->m_playersInitData[i].m_state = 3;
            mode->m_playersInitData[i].m_playerId = i;
        }
        SimpleStageFighter* fighter = &table->m_fighters[0];
        SimpleFighterLevel* level = &fighter->m_levels[m_difficulty];
        gmCharacterKind kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(table->m_fighters[0].m_kind));
        corps->_0 = 1;
        corps->_1 = 3;
        corps->m_isAllStarList = 1;
        corps->m_flag5_6 = true;
        corps->_6[0] = fighter->m_isNoVoice;
        // BYTES: the original clears the two unknown bytes at 0x08 with one halfword store.
        *reinterpret_cast<u16*>(&corps->_6[2]) = 0;
        corps->m_figureCount = 0;
        corps->m_heartMask = 0;
        corps->m_numFightersToBeat = 0;
        // The costumes of the fighter in a random order.
        int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
        int numColors = selchKind == 0x28 ? 1 : getNumCharColor__6muMenuFiii(selchKind);
        u8 colors[16];
        for (int i = 0; i < numColors; i++) {
            colors[i] = 0xFF;
        }
        for (int i = 0; i < numColors; i++) {
            int start = randi(numColors);
            for (int j = 0; j < numColors; j++) {
                int index = start + j;
                if (index >= numColors) {
                    index -= numColors;
                }
                if (colors[index] == 0xFF) {
                    colors[index] = i;
                    break;
                }
            }
        }
        gmPlayerCorpsInitData* member = corps->m_playersInitData;
        int color = 0;
        for (int i = 0; i < level->m_stockCount; i++) {
            member->m_characterKind = kind;
            if (kind == mode->m_playersInitData[0].m_characterKind && colors[color] == (u8)mode->m_playersInitData[0].m_colorNo) {
                color++;
                if (color >= numColors) {
                    color = 0;
                }
            }
            member->m_costumeId = colors[color++];
            if (color >= numColors) {
                color = 0;
            }
            member->m_stockCount = level->m_stockCount;
            member->m_cpuType = level->m_cpuType;
            member->m_cpuRank = level->m_cpuRank;
            member->_1[0] = 0;
            member->m_attackReactionMul = level->m_attackReaction / 100.0f;
            member->m_damageReactionMul = level->m_damageReaction / 100.0f;
            member->m_scale = fighter->m_scale;
            member++;
            corps->m_numFightersToBeat++;
        }
        corps->m_numFightersInCurrentStage = corps->m_numFightersToBeat;
        gmGlobalCorpsConvertAllStarToCorps(corps);
    } else {
        int counts[2] = { 1, 0 };   // the players on the side of the player and on the other one
        if (table->m_type == 0) {
            mode->m_meleeInitData.m_isTeams = false;
        } else {
            mode->m_meleeInitData.m_isTeams = true;
        }
        mode->m_meleeInitData.m_numPlayers = 1;
        mode->m_playersInitData[1].m_state = 3;
        mode->m_playersInitData[2].m_state = 3;
        mode->m_playersInitData[3].m_state = 3;
        for (int i = 1; i < 4; i++) {
            SimpleStageFighter* fighter = &table->m_fighters[i - 1];
            SimpleFighterLevel* level = &fighter->m_levels[m_difficulty];
            int kind = fighter->m_kind;
            if (m_stageNo == 12) {
                kind = s_lastKinds[i - 1];
            }
            if (kind != -1) {
                kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(kind));
                int color = sqGetPatchInfoColor(static_cast<gmCharacterKind>(kind), level->m_colorNo, -1);
                mode->m_playersInitData[i].m_characterKind = kind;
                mode->m_playersInitData[i].m_state = 1;
                mode->m_playersInitData[i].m_isMetal = fighter->m_flag == 1;
                mode->m_playersInitData[i].m_isSpycloak = fighter->m_flag == 2;
                mode->m_playersInitData[i].m_teamNo = fighter->m_teamNo;
                mode->m_playersInitData[i].m_scale = fighter->m_scale;
                mode->m_playersInitData[i].m_isNoVoice = fighter->m_isNoVoice;
                mode->m_playersInitData[i].m_colorNo = color;
                mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(kind, color);
                mode->m_playersInitData[i].m_cpuType = level->m_cpuType;
                mode->m_playersInitData[i].m_cpuRank = level->m_cpuRank;
                mode->m_playersInitData[i].m_attackReactionMul = level->m_attackReaction / 100.0f;
                mode->m_playersInitData[i].m_damageReactionMul = level->m_damageReaction / 100.0f;
                mode->m_playersInitData[i].m_stockCount = level->m_stockCount;
                mode->m_playersInitData[i].m_hitPointMax = level->m_hitPointMax;
                mode->m_playersInitData[i].m_startDamage = level->m_startDamage;
                mode->m_playersInitData[i].m_nameIndex = 0;
                mode->m_playersInitData[i].m_controllerNo = 0;
                mode->m_playersInitData[i].m_playerId = i;
                mode->m_playersInitData[i].m_0x1C_5 = false;
                if (mode->m_meleeInitData.m_isTeams == true) {
                    if ((u8)mode->m_playersInitData[i].m_teamNo == 0) {
                        counts[0]++;
                        mode->m_playersInitData[i].m_0x1C_5 = true;
                    } else {
                        counts[1]++;
                    }
                } else {
                    counts[1]++;
                }
                mode->m_meleeInitData.m_numPlayers++;
            } else {
                mode->m_playersInitData[i].m_state = 3;
            }
        }
        // The partners start on the side of the player.
        if (counts[0] == 3) {
            mode->m_playersInitData[0].m_startPointIdx = 0;
            mode->m_playersInitData[1].m_startPointIdx = 2;
            mode->m_playersInitData[2].m_startPointIdx = 3;
            mode->m_playersInitData[3].m_startPointIdx = 1;
        } else if (counts[0] == 2) {
            if (counts[1] == 1) {
                mode->m_playersInitData[0].m_startPointIdx = 0;
                mode->m_playersInitData[1].m_startPointIdx = 2;
                mode->m_playersInitData[2].m_startPointIdx = 1;
                mode->m_playersInitData[3].m_startPointIdx = 3;
            } else {
                mode->m_playersInitData[0].m_startPointIdx = 0;
                mode->m_playersInitData[1].m_startPointIdx = 2;
                mode->m_playersInitData[2].m_startPointIdx = 3;
                mode->m_playersInitData[3].m_startPointIdx = 1;
            }
        }
    }
    if (mode->m_meleeInitData.m_stageKind == 0x38) {
        mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
        mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
        mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
        mode->m_meleeInitData.m_itemFrequency = 0;
    } else {
        gmItSwitch* items = gmGetItemSwitchData_Simple__Fi(m_stageNo);
        mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
        mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
        mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
        mode->m_meleeInitData.m_itemFrequency = 2;
    }
    u32 bgmId = 0;
    if (m_stageNo == 12) {
        bgmId = 0x27EF;
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, bgmId);
}

void sqSingleSimple::setStageContinueSetting() {
    u32 n;
    u32 tens;
    u32 mod;
    gmResultInfo* result;
    gmSelCharData* sel;
    result = g_GameGlobal->m_resultInfo;
    sel = g_GameGlobal->m_selCharData;
    n = result->m_playersResultInfo[0].m_unk23C;
    mod = n % 10;
    tens = n - mod;
    if (tens != 0) {
        tens = tens / 20 * 10;
    }
    if (mod < 9) {
        mod++;
    }
    result->m_playersResultInfo[0].m_unk23C = tens + mod;
    gmSubCoin(s_continueCosts[m_difficulty] * 10);
    u8 stocks = sel->unk2E_b4;
    m_stockCount = stocks;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    melee->m_playersInitData[0].m_stockCount = stocks;
    melee->m_playersInitData[0].m_startDamage = 0;
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    if (m_continueCount < 9) {
        m_continueCount++;
    }
    if (m_stageContinueCount >= 3) {
        return;
    }
    m_stageContinueCount++;
    if (melee->m_meleeInitData.m_gameMode == Game_Mode_Adventure) {
        return;
    }
    if (melee->m_meleeInitData.m_corpsKind == 0) {
        for (int i = 1; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 1
                && (melee->m_meleeInitData.m_isTeams != 1
                    || (u8)melee->m_playersInitData[0].m_teamNo != (u8)melee->m_playersInitData[i].m_teamNo)) {
                int rank = (int)melee->m_playersInitData[i].m_cpuRank - 10;
                melee->m_playersInitData[i].m_cpuRank = rank < 0 ? 0 : rank;
            }
        }
    } else {
        gmGlobalCorps* corps = g_GameGlobal->m_corps;
        int left = (int)(u8)corps->m_cpuRank - 10;
        corps->m_cpuRank = left < 0 ? 0 : left;
    }
}

void sqSingleSimple::exit() {
    g_GameGlobal->m_advData->m_flags.m_unk1 = 0;
}

void sqSingleSimple::updateHiScore(int charKind, int flag, u32 score) {
    gmGlobalRecord::CharaNumData* data =
        g_GameGlobal->getGlobalRecordCharaNumDatap((u8)exchangeGmCharacterKindToMuCharKind__6muMenuFiii(charKind));
    if (data->unkA0 < score) {
        data->unkA0 = score;
    }
    if (flag == 0) {
        return;
    }
    if (data->unk9C_b10 < m_difficulty + 1) {
        data->unk9C_b10 = m_difficulty + 1;
    }
    if (isClearGetterOpen(0x29) == 1) {
        if (m_difficulty == 0) {
            fn_80052AC0(0x78, 1);
        }
    }
    int ids[5] = {0x29, 0x2D, 0x25, 0x3E, 7};
    for (int i = 0; i < 5; i++) {
        int id = ids[i];
        if (isClearGetterOpen(id) != 0) {
            continue;
        }
        int open = 0;
        switch (id) {
        case 0x29:
            if (m_difficulty == 0) {
                open = 1;
            }
            break;
        case 0x2D:
            if (m_difficulty == 1u) {
                open = 1;
            }
            break;
        case 0x25:
            if (m_difficulty == 2u) {
                open = 1;
            }
            break;
        case 0x3E:
            if (m_difficulty == 3u) {
                open = 1;
            }
            break;
        case 7:
            if (m_difficulty == 4u) {
                open = 1;
            }
            break;
        }
        if (open != 0) {
            setClearGetterOpen(id);
        }
    }
}

namespace {

int checkStageType(SimpleStageTbl* table) {
    int result = 0;
    switch (table->m_type) {
    case 0:
        result = 1;
        break;
    case 1:
        result = 2;
        break;
    case 2:
        result = 4;
        break;
    default:
        break;
    }
    for (u8 i = 0; i < 3; i++) {
        SimpleStageFighter* fighter = &table->m_fighters[i];
        if (fighter->m_scale >= lbl_1_rodata_A28) {
            result = 3;
            break;
        }
        if (fighter->m_flag == 1) {
            result = 5;
            break;
        }
    }
    return result;
}

bool checkStageHideChar(SimpleStageTbl* table) {
    bool result = true;
    for (int i = 1; i < 4; i++) {
        int kind = table->m_fighters[i - 1].m_kind;
        switch (kind) {
        case Character_PokemonTrainer:
            kind = Character_PokeLizardon_Trainer;
            break;
        case Character_SamusSZeroSuit:
            kind = Character_Samus;
            break;
        case Character_ZeldaShiek:
            kind = Character_Zelda;
            break;
        }
        if (kind != -1) {
            if (gmCheckChKindUseEnable(static_cast<gmCharacterKind>(kind)) == 0) {
                result = false;
            }
        }
    }
    return result;
}

// gmAddFigure (the map name); sq_single_allstar.cpp calls it by this stand-in name.
extern "C" void fn_80052704(u16 id, int num);

extern const struct {
    struct {
        int unk0;
        int unk4;
    } unk0[39];
} lbl_1_rodata_AC8;

__declspec(force_export) void setHitTbl(int kind) {
    switch (kind) {
    case 0x10:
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
    case 0x48:
        kind = 0x1D;
        break;
    case 3:
    case 4:
    case 0x49:
        kind = 3;
        break;
    case 0xE:
    case 0xF:
    case 0x4A:
        kind = 0xE;
        break;
    }
    for (int i = 0; i < 35; i++) {
        if (kind == s_hitTable[i].m_charKind) {
            s_hitTable[i].m_state = 1;
            return;
        }
    }
}

// Picks the stages of this game and the opponents of the last one.
void decisionStage(int charKind) {
    int i;
    SqHitRow* row = s_hitTable;
    // m_state: 1: chosen or the fighter of the player, 2: not unlocked, 3: on the last stage,
    // 4: a fighter of the same series is on the last stage.
    for (i = 0; i < 35; i++, row++) {
        row->m_state = 0;
        if (gmCheckChKindUseEnable(static_cast<gmCharacterKind>(row->m_charKind)) == 0) {
            row->m_state = 2;
        }
    }
    setHitTbl(charKind);

    // The number of tables of each type that can be used for each stage.
    SimpleStageTbl* table;
    int numTables[12][6];
    memset(numTables, 0, sizeof(numTables));
    for (int stage = 0; stage < 12; stage++) {
        SimpleStageTbl* tables = s_stageTables[stage];
        int num = s_stageTableSizes[stage] / (int)sizeof(SimpleStageTbl);
        for (int i = 0; i < num; i++) {
            table = &tables[i];
            int type = checkStageType(table);
            if (checkStageHideChar(table) == true) {
                numTables[stage][type]++;
            }
        }
    }

    // Puts the special types on the stages; two stages in a row do not have the same type.
    const int specialTypes[7] = { 2, 2, 5, 4, 3, 4, 3 };
    int stageTypes[12];
    int type;
    const int stageOrder[10] = { 0, 1, 2, 3, 5, 6, 7, 8, 9, 10 };
    for (int retry = 0; retry < 100; retry++) {
        for (int i = 0; i < 12; i++) {
            stageTypes[i] = 1;
        }
        bool isFailed = false;
        for (int i = 0; i < 7; i++) {
            type = specialTypes[i];
            int pick = randi(10);
            int index = 0;
            int count = 0;
            int tries = 0;
            while (true) {
                if (stageTypes[stageOrder[index]] == 1 && numTables[stageOrder[index]][type] != 0
                    && (index <= 0 || type != stageTypes[stageOrder[index - 1]])
                    && (index >= 9 || type != stageTypes[stageOrder[index + 1]])) {
                    count++;
                    if (count >= pick) {
                        break;
                    }
                }
                index++;
                if (index >= 10) {
                    index = 0;
                }
                tries++;
                if (tries >= 100) {
                    isFailed = true;
                    break;
                }
            }
            stageTypes[stageOrder[index]] = type;
        }
        if (!isFailed) {
            for (int i = 0; i < 9; i++) {
                if (stageTypes[stageOrder[i]] == 1 && stageTypes[stageOrder[i + 1]] == 1) {
                    isFailed = true;
                    break;
                }
            }
        }
        if (!isFailed || retry >= 99) {
            break;
        }
    }

    for (int stage = 0; stage < 12; stage++) {
        int pick = randi(numTables[stage][stageTypes[stage]]);
        int count = 0;
        SimpleStageTbl* tables = s_stageTables[stage];
        int num = s_stageTableSizes[stage] / (int)sizeof(SimpleStageTbl);
        for (int i = 0; i < num; i++) {
            table = &tables[i];
            int type = checkStageType(table);
            if (checkStageHideChar(table) == true && type == stageTypes[stage]) {
                if (count == pick) {
                    break;
                }
                count++;
            }
        }
        s_stages[stage] = table;
        for (int i = 1; i < 4; i++) {
            int kind = table->m_fighters[i - 1].m_kind;
            if (kind != -1) {
                setHitTbl(kind);
            }
        }
        // One of the places of the table that can be used.
        u16 stageKinds[4];
        u16* stageKind = stageKinds;
        int numKinds = 0;
        for (int i = 0; i < 4; i++) {
            if (table->m_stageKinds[i] == 0xFF) {
                break;
            }
            if (gmCheckSrStageKind(static_cast<srStageKind>(table->m_stageKinds[i])) == true) {
                numKinds++;
                *stageKind++ = table->m_stageKinds[i];
            }
        }
        s_stageKinds[stage] = stageKinds[randi(numKinds)];
    }

    // The last stage: up to three fighters that were not chosen yet.
    SimpleStageTbl* lastTable = s_stageTables[12];
    s_stages[12] = lastTable;
    int numKinds = 0;
    for (int i = 0; i < 4; i++) {
        if (lastTable->m_stageKinds[i] == 0xFF) {
            break;
        }
        numKinds++;
    }
    s_stageKinds[12] = lastTable->m_stageKinds[randi(numKinds)];
    int numLeft = 0;
    int numFighters = 3;
    for (int i = 0; i < 35; i++) {
        if (s_hitTable[i].m_state == 0) {
            numLeft++;
        }
    }
    if (numLeft < 3) {
        numFighters = numLeft;
    }
    for (int i = 0; i < 3; i++) {
        s_lastKinds[i] = -1;
    }
    // BUG: this is not initialized before it is read below. On the console it holds a leftover value that is not zero,
    // so fighters of the same series are never kept off the last stage. (With "= false" the code does not match.)
    bool isSeriesReset;
    for (int i = 0; i < numFighters; i++) {
        int pick = randi(numLeft);
        int count = 0;
        int kind = 0x3E;
        int series = 0x13;
        for (int j = 0; j < 35; j++) {
            if (s_hitTable[j].m_state == 0) {
                if (count == pick) {
                    kind = s_hitTable[j].m_charKind;
                    s_hitTable[j].m_state = 3;
                    series = s_hitTable[j].m_series;
                    numLeft--;
                    break;
                }
                count++;
            }
        }
        s_lastKinds[i] = kind;
        if (!isSeriesReset) {
            for (int j = 0; j < 35; j++) {
                if (s_hitTable[j].m_state == 0 && series == s_hitTable[j].m_series) {
                    s_hitTable[j].m_state = 4;
                    numLeft--;
                    if (numLeft <= 0) {
                        // Nobody is left: allows the same series again.
                        isSeriesReset = true;
                        for (int k = 0; k < 35; k++) {
                            if (s_hitTable[k].m_state == 4) {
                                s_hitTable[k].m_state = 0;
                                numLeft++;
                            }
                        }
                    }
                }
            }
        }
    }
}

__declspec(force_export) void setSimpleGetFigure(int kind) {
    scFigureGetDemo* scene = static_cast<scFigureGetDemo*>(s_sceneManager->searchScene("scFigureGetDemo"));
    switch (kind) {
    case 0x11:
    case 0x12:
        kind = 0x10;
        break;
    case 0x1E:
        kind = 0x1D;
        break;
    case 0x20:
        kind = 0x1F;
        break;
    case 0x22:
        kind = 0x21;
        break;
    }
    __typeof__(lbl_1_rodata_AC8) table = lbl_1_rodata_AC8;
    int figure = 0;
    for (int i = 0; i < 39; i++) {
        if (kind == table.unk0[i].unk0) {
            figure = table.unk0[i].unk4;
            break;
        }
    }
    fn_80052704(figure, 1);
    switch (figure) {
    case 0x43:
    case 0x45:
    case 0x47:
        figure = 0x41;
        fn_80052704(0x41, 1);
        break;
    }
    scene->unkC = figure;
    for (int i = 0; i < 39; i++) {
        if (gmCheckExistFigure(table.unk0[i].unk4) == true) {
            int id = table.unk0[i].unk4;
            if (id != 0x43 && id != 0x45 && id != 0x47 && id != figure) {
                scene->unk10.pushBack(id);
            }
        }
    }
    if (gmCheckExistFigure(0x41) == true && figure != 0x41) {
        scene->unk10.pushBack(0x41);
    }
}

__declspec(force_export) void setupChallenger() {
    int colorFile;
    int color;
    gmSelCharData* sel;
    gmPlayerInitData* player;
    player = g_GameGlobal->unkC;
    sel = g_GameGlobal->m_selCharData;
    gmInitPlayerDataDefault(player, 0);
    player->m_state = 0;
    u8 kind = sel->m_playersInitData[0].m_characterKind;
    player->m_characterKind = kind;
    player->m_teamNo = 0;
    color = (u8)sel->m_playersInitData[0].m_colorFileNo;
    player->m_colorNo = color;
    int selection = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
    if (selection == Selch_SelectNone) {
        colorFile = 0;
    } else {
        colorFile = muMenu::getFighterColorFileNo(selection, color);
    }
    player->m_colorFileNo = colorFile;
    player->m_controllerNo = sel->m_playersInitData[0].m_controllerNo;
    u8 name = sel->m_playersInitData[0].m_nameIndex;
    player->m_nameIndex = name;
    if (name != 120) {
        g_GameGlobal->getNameUTF16(name, player->m_name);
    }
    g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = (u8)player->m_controllerNo - 1;
    g_GameGlobal->m_advData->m_flags.m_unk1 = 0;
}

}

// TODO: clean up, give variables real names
namespace jj_2636C {
extern "C" {
extern void* g_GameGlobal;
extern u8 lbl_1_data_7548[];
extern f64 lbl_1_rodata_A28;
extern f64 lbl_1_rodata_A30;
void* getInstance__14gfSceneManagerFv(void);
void* searchScene__14gfSceneManagerFPCc(void*, const char*);
int exchangeGmCharacterKind2MuStockchkind__6muMenuFi(int);
void* memset(void*, int, unsigned long);
}

struct Entry {
    s32 kind;
    s32 val;
};

struct Data {
    s32 a;
    s32 b;
    s32 count1;
    Entry e1[3];
    s32 count2;
    Entry e2[2];
};

extern "C" void fn_1_2636C(void* arg0) {
    Data d;
    u8* r31;
    u8* r30;
    s32* p29;
    s32* p28;
    u8* r27;
    s32 cnt26;
    s32 cnt25;
    s32 r24;
    s32 res;
    f64 f31;
    f64 f30;

    r30 = *(u8**)((u8*)g_GameGlobal + 8);
    d.a = 0;
    d.b = 0;
    d.count1 = 1;
    d.count2 = 0;
    memset(d.e1, 0, 0x18);
    memset(d.e2, 0, 0x10);
    d.a = *(s32*)((u8*)arg0 + 0x14);
    d.b = 0;
    if (*(u16*)(r30 + 0x1A) == 0x38) {
        d.b = 2;
    }
    if (*(u8*)(r30 + 0x14) == 4) {
        u8* t = *(u8**)((u8*)g_GameGlobal + 0x3C);
        d.b = 1;
        d.count1 = 10;
        res = exchangeGmCharacterKind2MuStockchkind__6muMenuFi(t[0xA]);
        d.e1[0].kind = res;
        d.e1[0].val = 0;
    } else {
        f30 = lbl_1_rodata_A28;
        f31 = lbl_1_rodata_A30;
        p29 = &d.a;
        p28 = &d.a;
        r31 = r30 + 0x5C;
        r27 = r30 + 0x10F;
        cnt26 = 0;
        cnt25 = 0;
        r24 = 1;
        do {
            if (*(u8*)(r31 + 0x99) == 1) {
                s32 r3 = exchangeGmCharacterKind2MuStockchkind__6muMenuFi(*(u8*)(r31 + 0x98));
                if (*(u8*)(r30 + 0x13) == 1 && *(u8*)(r30 + 0xA3) == *(u8*)(r31 + 0xA3)) {
                    p29[10] = r3;
                    p29 += 2;
                    cnt25 += 1;
                } else {
                    p28[3] = r3;
                    r3 = 0;
                    if (*(f32*)(r31 + 0xD8) >= f30) {
                        r3 = 2;
                    }
                    if (*(f32*)(r31 + 0xD8) <= f31) {
                        r3 = 1;
                    }
                    if ((((u32)*r27 >> 4) & 1U) == 1U) {
                        r3 = 3;
                    }
                    p28[4] = r3;
                    p28 += 2;
                    cnt26 += 1;
                }
            }
            r24 += 1;
            r31 += 0x5C;
            r27 += 0x5C;
        } while (r24 < 4);
        d.count1 = cnt26;
        d.count2 = cnt25;
    }
    u8* sc = (u8*)searchScene__14gfSceneManagerFPCc(getInstance__14gfSceneManagerFv(), (const char*)lbl_1_data_7548);
    *(Data*)(sc + 0x35C) = d;
}
}

namespace {

// Unlocks what clearing the mode gives: a challenger appears next (its bit is set in the record), at most one per game.
// HYPOTHESIS: each pair of bits is "unlocked" and "appears next".
void checkHideElement(u8 characterKind, u32 playFrames, u32 difficulty, int continueCount) {
    if (!(reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] & 0x100000)
        && g_GameGlobal->m_selCharData->unk2E_b4 == 1 && difficulty >= 4) {
        reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[5] |= 0x100000;
    }
    if (gmCheckTargetBreakHideElement() != true) {
        if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x80000000)) {
            // Cleared with ten fighters.
            int count = 0;
            for (int i = 0; i < 35; i++) {
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(i)->unk9C_b10 != 0) {
                    count++;
                }
            }
            if (count >= 10) {
                g_GameGlobal->getCharaAppFlag()[0] |= 0x40000000;
                return;
            }
        }
        if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x02000000)
            && (characterKind == 2 || characterKind == 0xE || characterKind == 0xF) && difficulty >= 2) {
            g_GameGlobal->getCharaAppFlag()[0] |= 0x01000000;
            return;
        }
        if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x2000) && difficulty >= 1 && playFrames <= 12 * 60 * 60) {
            g_GameGlobal->getCharaAppFlag()[0] |= 0x1000;
            return;
        }
        if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x80) && continueCount == 0) {
            g_GameGlobal->getCharaAppFlag()[0] |= 0x40;
            return;
        }
        if (!(g_GameGlobal->getCharaAppFlag()[1] & 0x20)
            && ((reinterpret_cast<u32*>(g_GameGlobal->getInfoAppFlag())[4] >> 26) & 1) == 1) {
            g_GameGlobal->getCharaAppFlag()[1] |= 0x10;
            return;
        }
        if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x10)) {
            g_GameGlobal->getCharaAppFlag()[0] |= 8;
        }
    }
}

} // namespace

// useSimpleBattleStart (adKeepManager); ad_keep_manager.cpp defines it by this stand-in name.
extern "C" void fn_8015A138(adKeepManager* keep, int bonus, int level);

// The final battle of the simple mode (HYPOTHESIS: Master Hand, joined by Crazy Hand on the bonus condition).
void sqSingleSimple::setBossStageSetting() {
    gmGlobalModeMelee* melee;
    gmAdvData* adv;
    adv = g_GameGlobal->m_advData;
    melee = g_GameGlobal->m_modeMelee;
    memset(&adv->unk4910, 0, 0x48);
    u32 pad = gmGetMenuDecisionPad();
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[0].m_padNo = pad;
    }
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
    }
    melee->m_meleeInitData.m_gameMode = 6;
    melee->m_meleeInitData.m_numPlayers = 1;
    melee->m_meleeInitData.m_corpsKind = 0;
    melee->m_meleeInitData.m_timeLimitFrames = 0x4650;
    melee->m_playersInitData[0].m_characterKind = g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_characterKind;
    adv->unk5F8 = 0x3D;
    adv->unk61C = 0x4650;
    adv->m_mode = 2;
    adv->m_saveRequest = 0;
    adv->m_itemGenKind = 0x5A000100;
    adv->unk624 = 0x5A000100;
    adv->unk62C = 0;
    adv->unk628 = 0;
    adv->unk2B9[0] = melee->m_playersInitData[0].m_characterKind;
    adv->unk2B5 = 1;
    adv->unk2B4 = 1;
    adv->unk5FA = m_stockCount - 1;
    adv->_2B6[0] = -1;
    adv->_2B6[1] = -1;
    adv->_2B6[2] = -1;
    adv->unk606_6 = false;
    adv->unk606_5 = true;
    adv->unk607_20 = true;
    adv->unk607_10 = true;
    adv->unk606_7 = false;
    adv->m_flags.m_unk0 = false;
    adv->m_flags.m_unk1 = true;
    adv->m_flags.m_unk5 = false;
    adv->unk4916 = 0;
    u8 levels[5] = {2, 4, 8, 12, 15};
    int level = levels[m_difficulty] - 1;
    level -= m_stageContinueCount;
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    adv->m_difficultyLevel = level;
    melee->m_playersInitData[0].m_stockCount = m_stockCount;
    melee->m_playersInitData[0].m_startDamage = 0;
    m_isCrazyHand = 0;
    if (m_difficulty >= 2 && m_continueCount == 0 && (u32)m_playFrames <= 0x7E90) {
        m_isCrazyHand = 1;
    }
    melee->m_playersInitData[1].m_characterKind = 0x3C;
    melee->m_playersInitData[1].m_state = 3;
    melee->m_playersInitData[1].m_stockCount = 1;
    melee->m_meleeInitData.m_numPlayers++;
    if (m_isCrazyHand != 0) {
        melee->m_playersInitData[2].m_characterKind = 0x3D;
        melee->m_meleeInitData.m_numPlayers++;
    } else {
        melee->m_playersInitData[2].m_characterKind = 0x3E;
    }
    melee->m_playersInitData[2].m_state = 3;
    melee->m_playersInitData[2].m_stockCount = 1;
    melee->m_playersInitData[3].m_characterKind = 0x3E;
    melee->m_playersInitData[3].m_state = 3;
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    fn_8015A138(adKeepManager::getInstance(), m_isCrazyHand, m_difficulty);
}

// The stage tables of the simple mode and their sizes, read from the preloaded table archive.
// HYPOTHESIS: the table count (13) and the pointer / size arrays are the unit's .data and .bss.

namespace {

void setupData(u8* data, u32 size) {
    utRelocate relocate(data, size);
    const char* names[13] = {
        "simpleStage1Tbl", "simpleStage2Tbl", "simpleStage3Tbl", "simpleStage4Tbl", "simpleStageB1Tbl",
        "simpleStage5Tbl", "simpleStage6Tbl", "simpleStage7Tbl", "simpleStage8Tbl", "simpleStage9Tbl",
        "simpleStage10Tbl", "simpleStageB2Tbl", "simpleStage11Tbl",
    };
    for (int i = 0; i < s_numStageTables; i++) {
        s_stageTables[i] = (SimpleStageTbl*)relocate.getPublicAddress(names[i]);
    }
    u32* sizes = static_cast<u32*>(relocate.getPublicAddress("tblSizeTbl"));
    for (int i = 0; i < s_numStageTables; i++) {
        s_stageTableSizes[i] = sizes[i];
    }
}

}
