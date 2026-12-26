#define ST_ADVENTURE2_IMPL // opt-in: getGlobalVsMeleeCondition, see include/gm/gm_global.h
#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define GM_GLOBAL_CORPS_FLAG_BITS // opt-in: see include/gm/gm_global_corps.h
#define GM_RESULT_INFO_CLEAR_FLAGS // opt-in: see include/gm/gm_result_info.h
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
#include <sq/sq_single_allstar.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>
#include <ut/ut_relocate.h>

// gmAddSeal (the map name); sq_single_simple.cpp calls it by this stand-in name.
extern "C" void fn_80052AC0(int id, int num);
// HYPOTHESIS: the native menu conversion accepts one character kind.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);
void addMaxCheck(u32* total, u32 add, u32 max);

// gmAddFigure (the map name); gm_common.cpp defines it by this stand-in name.
extern "C" void fn_80052704(u16 id, int num);

// The native menu conversions take one kind; some of the mangled names have three parameters (as in sq_lib.cpp).
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);
extern "C" int exchangeGmCharacterKind2MuStockchkind__6muMenuFi(int kind);
extern "C" int getFighterColorFileNo__6muMenuFii(int kind, int color);
// sqClearMetamorphosisAllFighter (the map name); sq_lib.cpp defines it by this stand-in name.
extern "C" void fn_1_3D2D8();
// HYPOTHESIS: adds coins to the record; gm_common.cpp defines it by this stand-in name.
extern "C" u32 fn_80051440(u32 num);
u32 gmGetCoinNum();
// gmGetItemSwitchData_Allstar (the map name); gm_common.cpp defines it by this stand-in name.
extern "C" gmItSwitch* fn_80055DD4(int stage);
extern "C" u32 fn_800516F0();
extern "C" void fn_8010F960(u16 stageKind, void* subStage, void* unk, int);

// HYPOTHESIS: one fighter of an All-Star stage table (0x50 bytes); a kind of 0x3E ends the list.
struct AllstarStageFighter {
    // HYPOTHESIS: the settings of the fighter at one difficulty.
    struct Level {
        u8 m_cpuRank;       // 0x0
        u8 _1;
        u16 m_attackRatio;  // 0x2 percent
        u16 m_damageRatio;  // 0x4 percent
        u8 m_cpuType;       // 0x6
        u8 m_color;         // 0x7
        u8 m_stockCount;    // 0x8
        u8 _9[5];
    };
    s8 m_kind;
    u8 _1[3];
    float m_scale;          // 0x4
    u8 _8[2];
    Level m_levels[5];      // 0xA
};
static_assert(sizeof(AllstarStageFighter) == 0x50, "Class is wrong size!");

// HYPOTHESIS: an All-Star stage table ("allstarStage%dTbl"): the stages to pick from (-1 ends the list) and the fighters.
struct AllstarStageTbl {
    s32 m_stageKinds[5];
    AllstarStageFighter m_fighters[5];
};

// HYPOTHESIS: gmAppData flag byte 0x28 (as in gm_common.cpp); bit 7 marks Dragoon use.
struct gmAppDataFlags {
    char _0[0x28];
    bool m_oneShot28_7 : 1;
    u8 : 7;
};

// HYPOTHESIS: the coins a continue costs at each difficulty (in tens)
static s32 lbl_1_data_7808[5] = {10, 20, 30, 50, 100};

// HYPOTHESIS: All-Star stage table pointers (1P and 2P)
static AllstarStageTbl* lbl_1_bss_1998[2][19];
// HYPOTHESIS: All-Star preload buffer address
static u8* lbl_1_bss_1A30;
// HYPOTHESIS: All-Star preload buffer size
static u32 lbl_1_bss_1A34;
// HYPOTHESIS: the fighters the mode was cleared with (-1: no second player)
static int lbl_1_bss_1A38;
static int lbl_1_bss_1A3C;
// HYPOTHESIS: cached scene manager pointer
static gfSceneManager* lbl_1_bss_1A40;

// HYPOTHESIS: the music of the staff roll per fighter (sq_single_simple.cpp)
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

sqSingleAllstar* sqSingleAllstar::create() {
    sqSingleAllstar* seq = new (Heaps::GlobalMode) sqSingleAllstar("sqSingleAllstar");
    if (lbl_1_bss_1A30 == nullptr) {
        gfBootTask::PreLoadDataBuffer buf = gfBootTask::getPreLoadDataBuffer(0);
        lbl_1_bss_1A30 = buf.addr;
        lbl_1_bss_1A34 = buf.size;
        setupData(lbl_1_bss_1A30, lbl_1_bss_1A34);
    }
    return seq;
}

void sqSingleAllstar::start() {
    m_startParam = gfSceneManager::getInstance()->unk31C;
    if (lbl_1_bss_1A40 == nullptr) {
        lbl_1_bss_1A40 = gfSceneManager::getInstance();
    }
    if (m_startParam == 0xFF) {
        m_step = 0x17;
        m_startParam = 0;
    } else {
        m_step = 0;
        g_GameGlobal->initSelCharData();
        gmInitGlobalModeMelee(g_GameGlobal->m_modeMelee);
        g_GameGlobal->m_selCharData->unk2E_b7 = 1;
    }
}

// The All-Star mode: character select, a stage of the ladder, the rest area, and so on until the last stage; then the
// trophy, the staff roll and the ending. A lost stage leads to the game over screen, which can start the stage again.
void sqSingleAllstar::setNext() {
    u32 tens;
    u32 mod;
    u32 score;
    scGameover* scene;
    int color;
    int i;
    gmGlobalModeMelee* melee;
    gmResultInfo* result;
    gmGlobalCorps* corps;
    int repeat;
    repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_step) {
        default:
            m_step = 0;
            repeat = 1;
            break;
        case 0:
            m_step = 3;
            repeat = 1;
            break;
        case 1:
            lbl_1_bss_1A40->setNextScene("scMemoryChange", m_nextLayout);
            m_step = 2;
            break;
        case 2:
            m_step = m_nextStep;
            repeat = 1;
            break;
        case 3:
            m_step = 1;
            m_nextStep = 4;
            m_nextLayout = 13;
            repeat = 1;
            break;
        case 4: {
            fn_1_3D2D8();
            lbl_1_bss_1A40->setNextScene("scSelctCharacter", 0);
            g_GameGlobal->m_selCharData->_pad5[3] = 1;
            g_GameGlobal->m_selCharData->m_selCharType = 5;
            gmSelCharData* sel = g_GameGlobal->m_selCharData;
            sel->_0[0] = gmGetMenuDecisionPad() + 1;
            m_step = 5;
            break;
        }
        case 5:
            switch (lbl_1_bss_1A40->unk1) {
            case 0:
                m_step = 0x18;
                break;
            case 1:
                m_step = 6;
                setupAllstarSetting();
                break;
            }
            repeat = 1;
            break;
        case 6:
            setupAllstarStage();
            m_step = 1;
            m_nextStep = 7;
            m_nextLayout = 0;
            repeat = 1;
            break;
        case 7:
            lbl_1_bss_1A40->setNextScene("scMelee", 0);
            m_step = 8;
            break;
        case 8:
            switch (lbl_1_bss_1A40->unk1) {
            case 1: {
                gmResultInfo* result = g_GameGlobal->m_resultInfo;
                if (result->m_decisionKind == gmResultInfo::Decision_Complete) {
                    m_step = 1;
                    m_nextStep = 9;
                    m_nextLayout = 13;
                    result->m_unk1370 = m_stageNo + 1;
                    result->m_unk136C = m_stageNo + 1 >= 19;
                    result->m_stockCount = result->m_playersResultInfo[0].m_startStockCount;
                } else {
                    m_step = 1;
                    m_nextStep = 11;
                    m_nextLayout = 13;
                }
                break;
            }
            default:
                m_step = 0x16;
                break;
            }
            gmAddSingleTimeAll(static_cast<u32>(g_GameGlobal->m_resultInfo->m_framesElapsed) / 60, m_numPlayers);
            repeat = 1;
            break;
        case 11: {
            result = g_GameGlobal->m_resultInfo;
            int kind = 2;
            int count = result->m_playersResultInfo[0].m_unk22C;
            if (m_numPlayers == 2) {
                kind = 3;
                count += result->m_playersResultInfo[1].m_unk22C;
            }
            int coins = gmCountMeleeCoin(kind, count);
            if (coins < 1) {
                coins = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coins;
            fn_80051440(result->m_playersResultInfo[0].m_unk234);
            corps = g_GameGlobal->m_corps;
            melee = g_GameGlobal->m_modeMelee;
            int fighters = (u8)corps->m_numFightersInCurrentStage;
            i = 0;
            int num = fighters > 2 ? 2 : fighters;
            for (; i < num; i++) {
                gmPlayerCorpsInitData* entry = &corps->m_playersInitData[corps->m_figureCount + i];
                gmPlayerInitData* player = &melee->m_playersInitData[m_numPlayers + i];
                player->m_characterKind = entry->m_characterKind;
                player->m_state = 1;
                color = entry->m_costumeId;
                int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(entry->m_characterKind);
                player->m_colorFileNo = selchk == Selch_SelectNone ? 0 : getFighterColorFileNo__6muMenuFii(selchk, color);
                g_stLoaderManager->m_loaderPlayers[m_numPlayers + i]->_0x54[1] = 0;
            }
            scene = static_cast<scGameover*>(lbl_1_bss_1A40->searchScene("scGameover"));
            score = result->m_playersResultInfo[0].m_unk23C;
            mod = score % 10;
            tens = score - mod;
            if (tens != 0) {
                tens /= 20;
                tens *= 10;
            }
            if (mod < 9) {
                mod++;
            }
            int coinNum = gmGetCoinNum();
            int cost = lbl_1_data_7808[m_difficulty] * 10;
            scene->m_param.m_score = score;
            scene->m_param.m_scoreAfter = tens + mod;
            scene->m_param.m_coins = coinNum;
            scene->m_param.m_cost = cost;
            scene->m_param.m_noContinue = 0;
            scene->m_param.m_unk14 = -1;
            lbl_1_bss_1A40->setNextScene("scGameover", 0);
            m_step = 12;
            break;
        }
        case 12:
            switch (lbl_1_bss_1A40->unk1) {
            case 0:
                setupContinue();
                m_step = 1;
                m_nextStep = 7;
                m_nextLayout = 0;
                break;
            case 1:
                m_step = 0x16;
                updateHiScore(false);
                break;
            }
            repeat = 1;
            break;
        case 9: {
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            int kind = 0;
            int count = result->m_playersResultInfo[0].m_unk22C;
            if (result->m_playersResultInfo[0].m_takeDamage != 0) {
                m_isNoDamage = 0;
            }
            if (m_numPlayers == 2 && result->m_playersResultInfo[1].m_takeDamage != 0) {
                m_isNoDamage = 0;
            }
            result->m_isNoContinue = m_continueCount == 0;
            result->m_unkE_4 = m_continueCount == 0;
            result->m_isNoDamage = m_isNoDamage;
            lbl_1_bss_1A38 = result->m_playersResultInfo[0].m_characterKind;
            lbl_1_bss_1A3C = -1;
            if (m_numPlayers == 2) {
                kind = 1;
                count += result->m_playersResultInfo[1].m_unk22C;
                lbl_1_bss_1A3C = result->m_playersResultInfo[1].m_characterKind;
            }
            int coins = gmCountMeleeCoin(kind, count);
            if (coins < 1) {
                coins = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coins;
            lbl_1_bss_1A40->setNextScene("scSimpleResult", 0);
            m_step = 10;
            break;
        }
        case 10:
            fn_80051440(g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk234);
            m_stageNo++;
            if (m_stageNo >= 19) {
                m_step = 1;
                m_nextStep = 0x10;
                m_nextLayout = 2;
            } else {
                m_step = 13;
            }
            repeat = 1;
            break;
        case 13:
            for (int i = m_numPlayers; i < 4; i++) {
                stLoaderPlayer* player = g_stLoaderManager->m_loaderPlayers[i];
                if (player != NULL) {
                    player->_0x5b[2] |= 8;
                }
            }
            setupRestingPlace();
            m_step = 1;
            m_nextStep = 14;
            m_nextLayout = 0;
            repeat = 1;
            break;
        case 14:
            lbl_1_bss_1A40->setNextScene("scMelee", 0);
            m_step = 15;
            break;
        case 15:
            for (int i = m_numPlayers; i < 4; i++) {
                stLoaderPlayer* player = g_stLoaderManager->m_loaderPlayers[i];
                if (player != NULL) {
                    player->_0x5b[2] &= ~8;
                }
            }
            switch (lbl_1_bss_1A40->unk1) {
            case 1:
                m_step = 6;
                break;
            default:
                m_step = 0x16;
                break;
            }
            repeat = 1;
            break;
        case 16: {
            updateHiScore(true);
            int level = m_difficulty;
            if ((((u32*)g_GameGlobal->getInfoAppFlag())[4] & 0x10000000) == 0) {
                ((u32*)g_GameGlobal->getInfoAppFlag())[4] |= 0x10000000;
                gmSetBGMIDUseEnable(0x2707);
            }
            if ((((u32*)g_GameGlobal->getInfoAppFlag())[5] & 0x01000000) == 0 && level >= 4) {
                ((u32*)g_GameGlobal->getInfoAppFlag())[5] |= 0x01000000;
            }
            setAllstarGetFigure(lbl_1_bss_1A38, lbl_1_bss_1A3C);
            lbl_1_bss_1A40->setNextScene("scFigureGetDemo", 0);
            m_step = 0x11;
            break;
        }
        case 17:
            m_step = 1;
            m_nextStep = 0x12;
            m_nextLayout = 12;
            repeat = 1;
            break;
        case 18: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            melee->m_meleeInitData.m_stageKind = 0x39;
            melee->m_meleeInitData.unk54 = lbl_1_data_7458[melee->m_playersInitData[0].m_characterKind];
            lbl_1_bss_1A40->setNextScene("scCharacterRoll", 0);
            m_step = 0x13;
            break;
        }
        case 19:
            m_step = 1;
            m_nextStep = 0x14;
            m_nextLayout = 2;
            repeat = 1;
            break;
        case 20: {
            int kind = exchangeGmCharacterKind2MuStockchkind__6muMenuFi(g_GameGlobal->m_modeMelee->m_playersInitData[0].m_characterKind);
            switch (kind) {
            case Stockch_PokeTrainer:
            case Stockch_PokeLizardon:
            case Stockch_PokeZenigame:
            case Stockch_PokeFushigisou:
                kind = Stockch_PokeTrainer;
                break;
            }
            lbl_1_bss_1A40->setNextScene("scEnding", kind + 0x32);
            m_step = 0x15;
            break;
        }
        case 21:
            m_step = 0x16;
            repeat = 1;
            break;
        case 22:
            lbl_1_bss_1A40->setNextSequence("sqPrizeCheck", 9);
            break;
        case 23:
            m_step = 0;
            repeat = 1;
            break;
        case 24:
            lbl_1_bss_1A40->setNextSequence("sqMenuMain", 6);
            m_step = 0x19;
            break;
        }
    }
}

void sqSingleAllstar::exit() { }

// Takes the players and the difficulty from the select screen and draws the order of the opponents of every stage.

void sqSingleAllstar::setupAllstarSetting() {
    gmGlobalModeMelee* melee = g_GameGlobal->getGlobalVsMeleeCondition();
    gmSelCharData* sel = (0, g_GameGlobal->m_selCharData);
    gmInitGlobalModeMelee(melee);
    int i;
    AllstarStageTbl* table;
    int count;
    int stage;
    int num;
    m_stageNo = 0;
    m_difficulty = sel->unk2E_b7;
    m_easeCount = 0;
    m_continueCount = 0;
    m_isNoDamage = 1;
    melee->m_meleeInitData.m_gameRule = 1;
    melee->m_meleeInitData.m_timeLimitFrames = 0;
    melee->m_meleeInitData.m_level = m_difficulty;
    melee->m_meleeInitData.m_scoreDisplay = false;
    melee->m_meleeInitData.m_0x3_2 = false;
    m_numPlayers = 0;
    for (i = 0; i < 4; i++) {
        melee->m_playersInitData[i].m_characterKind = 0x3E;
        melee->m_playersInitData[i].m_state = 3;
        melee->m_playersInitData[i].m_playerId = i;
        if (i < 2 && sel->m_playersInitData[i].m_state == 0) {
            melee->m_playersInitData[i].m_state = 0;
            u8 kind = sel->m_playersInitData[i].m_characterKind;
            melee->m_playersInitData[i].m_characterKind = kind;
            melee->m_playersInitData[i].m_teamNo = 0;
            int color = static_cast<u8>(sel->m_playersInitData[i].m_colorFileNo);
            int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
            melee->m_playersInitData[i].m_colorFileNo = selchk == Selch_SelectNone ? 0 : getFighterColorFileNo__6muMenuFii(selchk, color);
            melee->m_playersInitData[i].m_colorNo = sel->m_playersInitData[i].m_colorFileNo;
            melee->m_playersInitData[i].m_nameIndex = sel->m_playersInitData[i].m_nameIndex;
            melee->m_playersInitData[i].m_controllerNo = sel->m_playersInitData[i].m_controllerNo;
            melee->m_playersInitData[i].m_playerId = i;
            melee->m_playersInitData[i].m_stockCount = 1;
            m_numPlayers++;
        }
    }
    melee->m_meleeInitData.m_numPlayers = m_numPlayers;
    gmGlobalCorps* corps = (0, g_GameGlobal->m_corps);
    corps->_0 = melee->m_meleeInitData.m_numPlayers;
    corps->_1 = 2;
    corps->m_isAllStarList = 1;
    corps->m_flag5_7 = 0;
    corps->m_flag5_6 = 0;
    corps->unk6 = 0;
    corps->unk8 = 0;
    corps->m_figureCount = 0;
    corps->m_heartMask = m_numPlayers == 1 ? 7 : 0x1F;
    count = 0;
    for (stage = 0; stage < 19; stage++) {
        table = lbl_1_bss_1998[m_numPlayers - 1][stage];
        int order[5];
        for (i = 0; i < 5; i++) {
            order[i] = -1;
        }
        for (num = 0; num < 5; num++) {
            order[num] = num;
            int kind = (u8)table->m_fighters[num].m_kind;
            if (kind == 0x3E) {
                break;
            }
        }
        for (; num > 0; num--) {
            int pick = randi(num);
            int index = order[pick];
            for (i = pick; i < num; i++) {
                if (i < num - 1) {
                    order[i] = order[i + 1];
                }
            }
            int level = m_difficulty;
            gmCharacterKind kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(table->m_fighters[index].m_kind));
            int color = sqGetPatchInfoColor(kind, table->m_fighters[index].m_levels[level].m_color, -1);
            gmPlayerCorpsInitData* entry = &corps->m_playersInitData[count];
            entry->m_characterKind = kind;
            entry->m_costumeId = color;
            entry->m_stockCount = table->m_fighters[index].m_levels[level].m_stockCount;
            entry->m_cpuType = table->m_fighters[index].m_levels[level].m_cpuType;
            entry->m_cpuRank = table->m_fighters[index].m_levels[level].m_cpuRank;
            entry->_1[0] = 0;
            entry->m_attackReactionMul = table->m_fighters[index].m_levels[level].m_attackRatio / 100.0f;
            entry->m_damageReactionMul = table->m_fighters[index].m_levels[level].m_damageRatio / 100.0f;
            entry->m_scale = table->m_fighters[index].m_scale;
            OSReport("_entryAllStarList[%d]._cKind = %2d s:%d o:%f d:%f %s\n", count, entry->m_stockCount, entry->m_characterKind,
                     entry->m_attackReactionMul, entry->m_damageReactionMul, getChKindNameString(entry->m_characterKind));
            count++;
        }
    }
    corps->m_numFightersToBeat = count;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    result->m_playersResultInfo[0].m_unk234 = 0;
    result->m_playersResultInfo[0].m_unk23C = 0;
    result->m_playersResultInfo[0].m_unk238 = 0;
    result->m_unk1368 = 0;
    result->m_unk136C = 0;
    result->m_unk1370 = 0;
    melee->m_meleeInitData.m_numPlayers = 4;
}

// Sets up the melee of the current stage of the ladder: the items, one of the unlocked stages of its table, the number of
// opponents.
void sqSingleAllstar::setupAllstarStage() {
    m_easeCount = 0;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    gmMeleeInitData* init = &melee->m_meleeInitData;
    init->m_isUseRisetsan = g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7;
    init->m_isUseDragoon = static_cast<gmAppDataFlags*>(static_cast<void*>(g_GameGlobal->m_appData))->m_oneShot28_7;
    gmResetUseDragoon();
    init->m_gameMode = Game_Mode_AllStar;
    init->m_0x1_1 = false;
    init->m_0x2_7 = true;
    init->m_0x1_0 = true;
    init->m_0x2_1 = true;
    init->m_0x2_5 = false;
    init->m_0x2_4 = false;
    init->m_allowPause = true;
    init->m_0x4_0 = false;
    init->m_0x7_3 = false;
    init->m_0x7_2 = false;
    init->m_corpsKind = 4;
    init->m_0x10 = 0x78;
    init->m_globalOffenseRatio = 0x2D;
    init->m_globalDefenseRatio = 0x5A;
    gmItSwitch* items = fn_80055DD4(m_stageNo);
    init->m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    init->m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    init->m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    init->m_itemFrequency = 2;
    for (int i = 0; i < m_numPlayers; i++) {
        melee->m_playersInitData[i].m_0x9 = 0;
    }
    u16 stages[5];
    u16* next;
    int pick;
    int player = m_numPlayers - 1;
    AllstarStageTbl* table = lbl_1_bss_1998[player][m_stageNo];
    next = stages;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (table->m_stageKinds[i] == -1) {
            break;
        }
        if (gmCheckSrStageKind(static_cast<srStageKind>(table->m_stageKinds[i])) == true) {
            *next++ = table->m_stageKinds[i];
            count++;
        }
    }
    if (count == 0) {
        stages[count++] = table->m_stageKinds[0];
    }
    pick = randi(count);
    OSReport("***********************\n");
    OSReport("%d / %d\n", pick, count);
    init->m_stageKind = stages[pick];
    OSReport("%d : %s\n", init->m_stageKind, getStageNameString(init->m_stageKind));
    int num;
    for (num = 0; num < 5; num++) {
        int kind = table->m_fighters[num].m_kind;
        if (kind == 0x3E) {
            break;
        }
    }
    corps->m_numFightersInCurrentStage = num;
    corps->m_remainingFightersToBeat = num;
    init->m_numPlayers = 4;
    corps->m_flags |= 0x80;
    setupPosition();
    fn_8010F960(init->m_stageKind, &init->m_subStageKind, &init->unk54, 0);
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
    AllstarStageTbl* table = lbl_1_bss_1998[player][m_stageNo];
    int num;
    for (num = 0; num < 5; num++) {
        int kind = table->m_fighters[num].m_kind;
        if (kind == 0x3E) {
            break;
        }
    }
    corps->m_numFightersInCurrentStage = num;
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    fn_8010F960(init->m_stageKind, &init->m_subStageKind, &init->unk54, 0);
}

// Pays for a continue and sets the stage up again: the score drops, everybody gets a stock back and the opponents get
// weaker.
void sqSingleAllstar::setupContinue() {
    u32 rem;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    gmPlayerInitData* players;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    rem = result->m_playersResultInfo[0].m_unk23C % 10;
    u32 val = result->m_playersResultInfo[0].m_unk23C - rem;
    if (val != 0) val = val / 20 * 10;
    if (rem < 9) ++rem;
    result->m_playersResultInfo[0].m_unk23C = val + rem;
    if (m_numPlayers == 2) {
        u32 rem2 = result->m_playersResultInfo[1].m_unk23C % 10;
        u32 val2 = result->m_playersResultInfo[1].m_unk23C - rem2;
        if (val2 != 0) val2 = val2 / 20 * 10;
        if (rem2 < 9) ++rem2;
        result->m_playersResultInfo[1].m_unk23C = val2 + rem2;
    }
    gmSubCoin(lbl_1_data_7808[m_difficulty] * 10);
    for (int i = 0; i < m_numPlayers; ++i) {
        melee->m_playersInitData[i].m_stockCount = 1;
        melee->m_playersInitData[i].m_startDamage = 0;
    }
    gmPlayerCorpsInitData* entry;
    gmGlobalCorps* corps = g_GameGlobal->m_corps;
    for (int i = 0; i < (u8)corps->m_numFightersInCurrentStage; ++i) {
        entry = &corps->m_playersInitData[corps->m_figureCount + i];
        if (entry->m_characterKind >= 0x1D && entry->m_characterKind <= 0x22)
            entry->m_stockCount = 3;
        else
            entry->m_stockCount = 1;
        if (m_easeCount < 3) {
            int rank = (u8)entry->m_cpuRank - 10;
            entry->m_cpuRank = rank < 0 ? 0 : rank;
        }
    }
    if (m_continueCount < 9) ++m_continueCount;
    if (m_easeCount < 3) ++m_easeCount;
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
        lbl_1_bss_1998[0][i] = static_cast<AllstarStageTbl*>(relocate.getPublicAddress(name));
    }
    for (int i = 0; i < 19; i++) {
        char name[64];
        std::sprintf(name, "allstarStage%dTbl2p", i + 1);
        lbl_1_bss_1998[1][i] = static_cast<AllstarStageTbl*>(relocate.getPublicAddress(name));
    }
}

__declspec(force_export) void setAllstarGetFigure(int charKind1, int charKind2) {
    scFigureGetDemo* scene = static_cast<scFigureGetDemo*>(lbl_1_bss_1A40->searchScene("scFigureGetDemo"));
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
