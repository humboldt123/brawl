#define ST_ADVENTURE2_IMPL // the 0x607 flag bits of the adventure data
#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define GM_GLOBAL_CORPS_FLAG_BITS // opt-in: see include/gm/gm_global_corps.h
#define GM_RESULT_INFO_CLEAR_FLAGS // opt-in: see include/gm/gm_result_info.h
#define GM_PLAYER_INIT_DATA_DAMAGE_U16 // opt-in: see include/gm/gm_global_mode_melee.h
#include <ad/ad_keep_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_boot_task.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <gm/gm_sel_char_data.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <mu/menu.h>
#include <sc/sc_fig_get_demo.h>
#include <sc/sc_gameover.h>
#include <sc/sc_intro.h>
#include <sq/sq_lib.h>
#include <sq/sq_single_simple.h>
#include <types.h>
#include <ut/ut_relocate.h>

// HYPOTHESIS: a stage table of the Classic mode ("simpleStage%dTbl"): the kind of the battle, the stages to pick from
// (0xFF ends the list) and the opponents and allies (a kind of -1: none).
struct SqStageRow {
    struct Fighter {
        // HYPOTHESIS: the settings of the fighter at one difficulty.
        struct Level {
            u8 m_cpuRank;       // 0x0
            u8 _1;
            u16 m_attackRatio;  // 0x2 percent
            u16 m_damageRatio;  // 0x4 percent
            u8 m_cpuType;       // 0x6
            u8 m_color;         // 0x7
            s8 m_stockCount;    // 0x8
            u8 _9;
            u16 m_hitPointMax;  // 0xA
            u16 m_startDamage;  // 0xC
        };
        s8 m_kind;
        u8 m_flag;              // 0x1: 1 a metal fighter, 2 a cloaked one
        u8 _2[2];
        float m_scale;          // 0x4
        u8 m_teamNo;            // 0x8
        bool m_isNoVoice;       // 0x9
        Level m_levels[5];      // 0xA
    };
    s32 m_type;                 // 0x0: 0 a normal battle, 1 a team battle, 2 against a list of fighters
    s32 m_stageKinds[4];        // 0x4
    Fighter m_fighters[3];      // 0x14
};
static_assert(sizeof(SqStageRow) == 0x104, "Class is wrong size!");

// HYPOTHESIS: gmAppData flag byte 0x28 (as in gm_common.cpp); bit 7 marks Dragoon use.
struct gmAppDataFlags {
    char _0[0x28];
    bool m_oneShot28_7 : 1;
    u8 : 7;
};

// gmAddSeal (the map name); gm_common.cpp defines it by this stand-in name.
extern "C" void fn_80052AC0(int id, int num);
// gmAddFigure (the map name); sq_single_allstar.cpp calls it by this stand-in name.
extern "C" void fn_80052704(u16 id, int num);
// useSimpleBattleStart (adKeepManager); ad_keep_manager.cpp defines it by this stand-in name.
extern "C" void fn_8015A138(adKeepManager* keep, int bonus, int level);
// The native menu conversions take one kind; some of the mangled names have three parameters (as in sq_lib.cpp).
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);
extern "C" int getNumCharColor__6muMenuFiii(int kind);
extern "C" int exchangeGmCharacterKind2MuStockchkind__6muMenuFi(int kind);
// sqClearMetamorphosisAllFighter (the map name); sq_lib.cpp defines it by this stand-in name.
extern "C" void fn_1_3D2D8();
extern "C" void fn_1_3D3EC();
// HYPOTHESIS: adds coins to the record; gm_common.cpp defines it by this stand-in name.
extern "C" u32 fn_80051440(u32 num);
u32 gmGetCoinNum();
gmItSwitch* gmGetItemSwitchData_Simple(int stage);
void gmGlobalCorpsConvertAllStarToCorps(gmGlobalCorps* corps);
extern "C" void fn_8010F960(u16 stageKind, void* subStage, void* unk, int);
extern "C" u32* getCharaAppFlag__10GameGlobalFv(void*);
extern "C" u8* getGlobalRecordCharaNumDatap__10GameGlobalFi(void*, int);
extern "C" u32* getInfoAppFlag__10GameGlobalFv(void*);
extern "C" u32 gmCheckTargetBreakHideElement__Fv();

extern "C" void fn_1_2636C(void* arg0);
void checkHideElement(u8 a, u32 b, u32 c, int d);

// HYPOTHESIS: the coins a continue costs at each difficulty (in tens)
static u32 lbl_1_data_7298[5] = {10, 20, 30, 50, 100};
// HYPOTHESIS: the number of stage tables
static int lbl_1_data_72AC = 13;

// HYPOTHESIS: a fighter of the mode, the group (series) it belongs to and a flag: 1 it is one of the opponents, 2 it is
// still locked, 3 and 4 it is out of the draw of the challengers.
static struct {
    int unk0;
    int unk4;
    u8 unk8;
    u8 unk9[3];
} lbl_1_data_72B0[35] = {
    {0x00, 1, 0}, {0x01, 2, 0}, {0x02, 5, 0}, {0x03, 6, 0}, {0x05, 11, 0}, {0x06, 14, 0}, {0x07, 15, 0},
    {0x08, 17, 0}, {0x09, 1, 0}, {0x0A, 12, 0}, {0x0B, 9, 0}, {0x0C, 1, 0}, {0x0D, 1, 0}, {0x0E, 5, 0},
    {0x10, 3, 0}, {0x13, 10, 0}, {0x14, 0, 0}, {0x15, 15, 0}, {0x16, 5, 0}, {0x17, 16, 0}, {0x18, 14, 0},
    {0x19, 7, 0}, {0x1A, 18, 0}, {0x1B, 9, 0}, {0x1C, 2, 0}, {0x1D, 17, 0}, {0x23, 14, 0}, {0x24, 17, 0},
    {0x25, 10, 0}, {0x26, 4, 0}, {0x27, 17, 0}, {0x28, 5, 0}, {0x29, 15, 0}, {0x2A, 8, 0}, {0x2B, 13, 0},
};

// HYPOTHESIS: the music of the staff roll per fighter (also for All-Star)
u32 lbl_1_data_7458[46] = {
    0xFF00271A, 0xFF00272D, 0xFF002739, 0xFF002748, 0xFF002748, 0xFF002750, 0xFF00275A, 0xFF002763,
    0xFF00276F, 0xFF00271C, 0xFF00277A, 0xFF00278F, 0xFF00281D, 0xFF00271A, 0xFF00273B, 0xFF00273B,
    0xFF0027C9, 0xFF0027C9, 0xFF0027C9, 0xFF00280F, 0xFF0027D4, 0xFF002765, 0xFF00273F, 0xFF0027A2,
    0xFF00275C, 0xFF0027C0, 0xFF00279F, 0xFF002796, 0xFF00272D, 0xFF002770, 0xFF002770, 0xFF002770,
    0xFF002770, 0xFF002770, 0xFF002770, 0xFF002758, 0xFF002776, 0xFF00278D, 0xFF0027C4, 0xFF002770,
    0xFF00273E, 0xFF002767, 0xFF0027EC, 0xFF0027FE, 0xFF00281D, 0xFF0027A2,
};

// HYPOTHESIS: the stage tables of the archive
static SqStageRow* lbl_1_bss_18C8[13];
// HYPOTHESIS: the tables that were drawn for this run, the stages, the sizes of the tables and the new challengers
static SqStageRow* lbl_1_bss_18FC[13];
static u16 lbl_1_bss_1930[13];
static int lbl_1_bss_194C[13];
static int lbl_1_bss_1980[3];
static u8* lbl_1_bss_198C;
static u32 lbl_1_bss_1990;
static gfSceneManager* lbl_1_bss_1994;

extern const struct {
    struct {
        int unk0;
        int unk4;
    } unk0[39];
} lbl_1_rodata_AC8;

namespace {

void setupData(u8* data, u32 size);
void decisionStage(int kind);
void setSimpleGetFigure(int kind);
void setupChallenger();

}

sqSingleSimple* sqSingleSimple::create() {
    sqSingleSimple* seq = new (Heaps::GlobalMode) sqSingleSimple("sqSingleSimple");
    if (lbl_1_bss_198C == 0) {
        gfBootTask::PreLoadDataBuffer buf = gfBootTask::getPreLoadDataBuffer(1);
        u8* data = buf.addr;
        u32 size = buf.size;
        lbl_1_bss_198C = data;
        lbl_1_bss_1990 = size;
        setupData(data, size);
    }
    return seq;
}

void sqSingleSimple::start() {
    unk20 = gfSceneManager::getInstance()->unk31C;
    if (lbl_1_bss_1994 == 0) {
        lbl_1_bss_1994 = gfSceneManager::getInstance();
    }
    if (unk20 == 0xff) {
        unk8 = 0x18;
        unk10 = 0;
        unk20 = 0;
    } else {
        unk8 = 0;
        unk10 = 0;
        unk2F = g_gfApplication->unk110Value != 0;
        g_GameGlobal->initSelCharData();
        g_GameGlobal->m_selCharData->unk2E_b7 = 1;
    }
}

// The Classic mode: character select, then the intro and the match of every stage, the Target Smash stages between them
// and the final battle; then the trophy, the staff roll, the ending and the new challengers. A lost stage leads to the
// game over screen, which can start the stage again.
void sqSingleSimple::setNext() {
    u32 tens;
    u32 mod;
    int repeat;
    int isContinue;
    u32 score;
    scGameover* scene;
    repeat = 1;
    isContinue = 0;
    while (repeat) {
        repeat = 0;
        switch (unk8) {
        default:
            unk8 = 0;
        case 0:
            gmInitGlobalModeMelee(g_GameGlobal->m_modeMelee);
            unk8 = 1;
            repeat = 1;
            unkC = 3;
            unk30 = 13;
            break;
        case 1:
            lbl_1_bss_1994->setNextScene("scMemoryChange", unk30);
            unk8 = 2;
            break;
        case 2:
            unk8 = unkC;
            repeat = 1;
            break;
        case 3: {
            fn_1_3D2D8();
            lbl_1_bss_1994->setNextScene("scSelctCharacter", 0);
            g_GameGlobal->m_selCharData->_pad5[3] = 1;
            g_GameGlobal->m_selCharData->m_selCharType = 4;
            gmSelCharData* sel = g_GameGlobal->m_selCharData;
            sel->_0[0] = gmGetMenuDecisionPad() + 1;
            unk8 = 4;
            break;
        }
        case 4:
            switch (lbl_1_bss_1994->unk1) {
            case 0:
                unk8 = 0x19;
                break;
            case 1:
                setSimpleSetting();
                unk8 = 5;
                setStageSetting();
                break;
            }
            repeat = 1;
            break;
        case 5: {
            if (!isContinue) {
                unk24 = 0;
            }
            fn_1_2636C(this);
            lbl_1_bss_1994->setNextScene("scIntro", 0);
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            scIntro* scene = static_cast<scIntro*>(lbl_1_bss_1994->searchScene("scIntro"));
            scene->m_rumbleController = static_cast<u8>(melee->m_playersInitData[0].m_controllerNo) - 1;
            scene->m_rumbleSetting = melee->m_playersInitData[0].m_nameIndex;
            unk8 = 6;
            break;
        }
        case 6:
            unk8 = 1;
            repeat = 1;
            unkC = 7;
            unk30 = 0;
            break;
        case 7:
            g_gfApplication->unk110Value = unk2F;
            lbl_1_bss_1994->setNextScene("scMelee", 0);
            unk8 = 8;
            break;
        case 9:
            setBossStageSetting();
            unk8 = 10;
            repeat = 1;
            break;
        case 10:
            g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind = 0x3D;
            unk8 = 1;
            repeat = 1;
            unkC = 11;
            unk30 = 6;
            break;
        case 11:
            g_gfApplication->unk110Value = unk2F;
            g_GameGlobal->m_advData->m_saveRequest = 6;
            lbl_1_bss_1994->setNextScene("scMelee", 0);
            unk8 = 12;
            break;
        case 8:
            switch (lbl_1_bss_1994->unk1) {
            case 2:
                for (int i = 0; i < 1; i++) { switch (i) { case 0: goto quit; } }
            case 1: {
                gmResultInfo* result = g_GameGlobal->m_resultInfo;
                bool isLost = false;
                gmGlobalModeMelee* melee = g_GameGlobal->getGlobalVsMeleeCondition();
                result->m_playersResultInfo[0].m_controllerNo = melee->m_playersInitData[0].m_controllerNo;
                if (melee->m_meleeInitData.m_stageKind != 0x38) {
                    unk1CValue += 0x4650 - result->m_playersResultInfo[0].m_unk24C;
                    unk31 = result->m_playersResultInfo[0].m_startStockCount;
                    if (static_cast<s8>(unk31) == 0 || result->m_decisionKind == gmResultInfo::Decision_Timeup) {
                        isLost = true;
                    }
                }
                if (isLost == true) {
                    unk8 = 1;
                    unkC = 15;
                    unk30 = 13;
                } else {
                    unk8 = 1;
                    unkC = 13;
                    unk30 = 13;
                }
                break;
            }
            default:
            quit:
                unk8 = 0x17;
                unk10 = 7;
                break;
            }
            gmAddSingleTimeAll(static_cast<u32>(g_GameGlobal->m_resultInfo->m_framesElapsed) / 60, 1);
            repeat = 1;
            break;
        case 12: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            melee->m_meleeInitData.m_stageKind = 0x41;
            gmAdvData* adv = g_GameGlobal->m_advData;
            switch (adv->unk605) {
            case 1:
            default:
                unk1CValue += 0x4650 - adv->unk61C;
                unk8 = 1;
                unkC = 13;
                unk30 = 13;
                melee->m_playersInitData[0].m_state = 3;
                melee->m_playersInitData[1].m_state = 3;
                melee->m_playersInitData[2].m_state = 3;
                g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_startStockCount = adv->unk5FA + 1;
                break;
            case 0:
                if (adv->unk61C == 0) {
                    unk1CValue += 0x4650;
                    if (static_cast<s8>(adv->unk5FA) > 0) {
                        unk31 = adv->unk5FA;
                        setBossStageSetting();
                        unk8 = 11;
                    } else {
                        unk8 = 1;
                        unkC = 15;
                        unk30 = 2;
                    }
                } else {
                    unk8 = 1;
                    unkC = 13;
                    unk30 = 13;
                    melee->m_playersInitData[0].m_state = 3;
                    melee->m_playersInitData[1].m_state = 3;
                    melee->m_playersInitData[2].m_state = 3;
                    g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_startStockCount = adv->unk5FA + 1;
                }
                break;
            case 5:
                unk8 = 0x17;
                unk10 = 7;
                break;
            case 3:
                unk8 = 1;
                unkC = 15;
                unk30 = 13;
                break;
            }
            repeat = 1;
            break;
        }
        case 15: {
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            int count = result->m_playersResultInfo[0].m_unk22C;
            if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_gameMode == Game_Mode_Adventure) {
                count = g_GameGlobal->m_advData->unk4918;
                result->m_playersResultInfo[0].m_unk234 = 0;
            }
            int coins = gmCountMeleeCoin(2, count);
            if (coins < 1) {
                coins = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coins;
            fn_80051440(result->m_playersResultInfo[0].m_unk234);
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            if (melee->m_meleeInitData.m_gameMode != Game_Mode_Adventure) {
                if (melee->m_meleeInitData.m_corpsKind == 4) {
                    melee->m_playersInitData[1].m_state = 3;
                    melee->m_playersInitData[2].m_state = 3;
                    melee->m_playersInitData[3].m_state = 3;
                } else {
                    fn_1_3D3EC();
                }
            }
            scene = static_cast<scGameover*>(lbl_1_bss_1994->searchScene("scGameover"));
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
            int cost = lbl_1_data_7298[unk32] * 10;
            scene->m_param.m_score = score;
            scene->m_param.m_scoreAfter = tens + mod;
            scene->m_param.m_coins = coinNum;
            scene->m_param.m_cost = cost;
            scene->m_param.m_noContinue = 0;
            scene->m_param.m_unk14 = -1;
            lbl_1_bss_1994->setNextScene("scGameover", 0);
            unk8 = 16;
            break;
        }
        case 16:
            switch (lbl_1_bss_1994->unk1) {
            case 0:
                isContinue = 1;
                if (unk14 >= 13) {
                    unk8 = 9;
                } else {
                    unk8 = 5;
                }
                setStageContinueSetting();
                break;
            case 1:
                updateHiScore(unk33, 0, g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk23C);
                unk8 = 0x17;
                unk10 = 7;
                break;
            }
            repeat = 1;
            break;
        case 13: {
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            if (melee->m_meleeInitData.m_stageKind != 0x38) {
                gmSelCharData* sel = g_GameGlobal->m_selCharData;
                if (result->m_playersResultInfo[0].m_startStockCount != static_cast<s8>(sel->unk2E_b4) || unk28 > 0) {
                    unk2D = 0;
                }
                if (result->m_playersResultInfo[0].m_takeDamage != 0 || unk2D == 0) {
                    unk2C = 0;
                }
                result->m_isNoContinue = unk28 == 0;
                result->m_unkE_4 = unk2D;
                result->m_isNoDamage = unk2C;
            }
            result->m_unk1370 = melee->m_meleeInitData.m_stageKind == 0x38 ? 0xFFFF : unk18;
            result->m_unk136C = unk14 >= 13;
            result->m_stockCount = static_cast<s8>(unk31);
            if (result->m_unk136C != 0) {
                result->m_unk1374 = unk32;
            }
            unk34 = result->m_playersResultInfo[0].m_characterKind;
            int count = result->m_playersResultInfo[0].m_unk22C;
            if (melee->m_meleeInitData.m_gameMode == Game_Mode_Adventure) {
                gmAdvData* adv = g_GameGlobal->m_advData;
                count = adv->unk4918;
                result->m_playersResultInfo[0].m_unk240 = adv->unk61C / 60;
                result->m_playersResultInfo[0].m_unk244 = result->m_playersResultInfo[0].m_giveDamage;
                result->m_playersResultInfo[0].m_unk234 = 0;
            }
            int coins = gmCountMeleeCoin(0, count);
            if (coins < 1) {
                coins = 1;
            }
            result->m_playersResultInfo[0].m_unk234 += coins;
            lbl_1_bss_1994->setNextScene("scSimpleResult", 0);
            unk8 = 14;
            unk14++;
            if (unk14 < 13) {
                setStageSetting();
            }
            break;
        }
        case 14:
            fn_80051440(g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk234);
            if (unk14 == 13) {
                unk24 = 0;
                unk8 = 9;
            } else if (unk14 > 13) {
                unk8 = 1;
                unkC = 17;
                unk30 = 2;
            } else {
                unk8 = 5;
            }
            repeat = 1;
            break;
        case 17:
            updateHiScore(unk33, 1, g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk23C);
            checkHideElement(unk33, unk1CValue, unk32, unk28);
            setSimpleGetFigure(unk34);
            lbl_1_bss_1994->setNextScene("scFigureGetDemo", 0);
            unk8 = 18;
            break;
        case 18:
            unk8 = 1;
            repeat = 1;
            unkC = 19;
            unk30 = 12;
            break;
        case 19: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            melee->m_playersInitData[0].m_characterKind = unk33;
            melee->m_meleeInitData.m_stageKind = 0x39;
            melee->m_meleeInitData.unk54 = lbl_1_data_7458[unk33];
            lbl_1_bss_1994->setNextScene("scCharacterRoll", 0);
            unk8 = 20;
            break;
        }
        case 20:
            unk8 = 1;
            repeat = 1;
            unkC = 21;
            unk30 = 2;
            break;
        case 21: {
            int kind = exchangeGmCharacterKind2MuStockchkind__6muMenuFi(unk33);
            switch (kind) {
            case Stockch_PokeTrainer:
            case Stockch_PokeLizardon:
            case Stockch_PokeZenigame:
            case Stockch_PokeFushigisou:
                kind = Stockch_PokeTrainer;
                break;
            }
            lbl_1_bss_1994->setNextScene("scEnding", kind);
            unk8 = 22;
            break;
        }
        case 22:
            setupChallenger();
            unk8 = 0x17;
            repeat = 1;
            unk10 = 6;
            break;
        case 23:
            lbl_1_bss_1994->setNextSequence("sqPrizeCheck", unk10);
            break;
        case 24:
            unk8 = 0;
            repeat = 1;
            break;
        case 25:
            lbl_1_bss_1994->setNextSequence("sqMenuMain", 4);
            unk8 = 0x1A;
            break;
        }
    }
}

void sqSingleSimple::setSimpleSetting() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmSelCharData* sel = g_GameGlobal->m_selCharData;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    unk32 = sel->unk2E_b7;
    u8 mid = sel->unk2E_b4;
    unk14 = 0;
    unk31 = mid;
    unk18 = 0;
    unk1CValue = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 1;
    unk2D = 1;
    gmInitGlobalModeMelee(melee);
    melee->m_meleeInitData.m_gameRule = 1;
    melee->m_meleeInitData.m_isTeams = 0;
    melee->m_meleeInitData.m_timeLimitFrames = 0x4650;
    melee->m_meleeInitData.m_level = unk32;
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
    int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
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
    unk33 = kind2;
    decisionStage(kind2);
    g_GameGlobal->m_advData->m_flags.m_unk1 = 0;
}

// Sets up the match of the current stage: the rule, the opponents and the allies from the stage table that was drawn for
// it, or the list of the team battle.
void sqSingleSimple::setStageSetting() {
    gmGlobalModeMelee* melee = g_GameGlobal->getGlobalVsMeleeCondition();
    SqStageRow* table = lbl_1_bss_18FC[unk14];
    melee->m_meleeInitData.m_stageKind = lbl_1_bss_1930[unk14];
    melee->m_meleeInitData.m_isTeams = false;
    melee->m_meleeInitData.m_isUseRisetsan = g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7;
    melee->m_meleeInitData.m_isUseDragoon = static_cast<gmAppDataFlags*>(static_cast<void*>(g_GameGlobal->m_appData))->m_oneShot28_7;
    gmResetUseDragoon();
    for (int i = 1; i < 4; i++) {
        gmInitPlayerDataDefault(&melee->m_playersInitData[i], i);
    }
    melee->m_playersInitData[0].m_playerId = 0;
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_playerId = 1;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_playerId = 2;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_playerId = 3;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    if (melee->m_meleeInitData.m_stageKind == 0x38) {
        melee->m_meleeInitData.m_gameMode = 3;
        melee->m_meleeInitData.m_timeLimitFrames = 0x1C20;
        melee->m_playersInitData[0].m_stockCount = 1;
        melee->m_meleeInitData.m_scoreDisplay = false;
        melee->m_meleeInitData.m_0x3_2 = false;
        u8 level = unk32;
        if (unk14 >= 5) {
            level++;
        }
        if (level >= 5) {
            level = 4;
        }
        melee->m_meleeInitData.m_subStageKind = level;
        melee->m_meleeInitData.m_level = level;
        if (level != 0) {
            u32* flags = static_cast<u32*>(static_cast<void*>(g_GameGlobal->getHideEtcAppFlag()));
            int bit = (level + 7) * 2;
            flags[bit / 32] |= 1 << (bit % 32);
        }
        melee->m_meleeInitData.m_corpsKind = 3;
    } else {
        melee->m_meleeInitData.m_gameMode = 2;
        melee->m_meleeInitData.m_timeLimitFrames = 0x4650;
        melee->m_playersInitData[0].m_stockCount = unk31;
        melee->m_meleeInitData.m_scoreDisplay = true;
        melee->m_meleeInitData.m_0x3_2 = false;
        melee->m_meleeInitData.m_subStageKind = 0;
        melee->m_meleeInitData.m_level = unk32;
        melee->m_meleeInitData.m_corpsKind = 0;
        if (table->m_type == 2) {
            melee->m_meleeInitData.m_corpsKind = 4;
        }
        unk18++;
    }
    if (table->m_type == 2) {
        gmGlobalCorps* corps = (0, g_GameGlobal->m_corps);
        SqStageRow::Fighter* fighter = &table->m_fighters[0];
        for (int i = 1; i < 4; i++) {
            melee->m_playersInitData[i].m_characterKind = 0x3E;
            melee->m_playersInitData[i].m_state = 3;
            melee->m_playersInitData[i].m_playerId = i;
        }
        SqStageRow::Fighter::Level* level = &fighter->m_levels[unk32];
        gmCharacterKind kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(table->m_fighters[0].m_kind));
        corps->_0 = 1;
        corps->_1 = 3;
        corps->m_isAllStarList = 1;
        corps->m_flag5_6 = 1;
        corps->unk6 = fighter->m_isNoVoice;
        corps->unk8 = 0;
        corps->m_figureCount = 0;
        corps->m_heartMask = 0;
        corps->m_numFightersToBeat = 0;
        int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
        int colorNum = selchk == Selch_SelectNone ? 1 : getNumCharColor__6muMenuFiii(selchk);
        u8 colors[16];
        for (int i = 0; i < colorNum; i++) {
            colors[i] = 0xFF;
        }
        for (int i = 0; i < colorNum; i++) {
            int pick = randi(colorNum);
            for (int j = 0; j < colorNum; j++) {
                int index = pick + j;
                if (index >= colorNum) {
                    index -= colorNum;
                }
                if (colors[index] == 0xFF) {
                    colors[index] = i;
                    break;
                }
            }
        }
        int color = 0;
        for (int i = 0; i < level->m_stockCount; i++) {
            gmPlayerCorpsInitData* entry = &corps->m_playersInitData[i];
            entry->m_characterKind = kind;
            if (kind == melee->m_playersInitData[0].m_characterKind
                && colors[color] == static_cast<u8>(melee->m_playersInitData[0].m_colorNo)) {
                color++;
                if (color >= colorNum) {
                    color = 0;
                }
            }
            entry->m_costumeId = colors[color];
            color++;
            if (color >= colorNum) {
                color = 0;
            }
            entry->m_stockCount = level->m_stockCount;
            entry->m_cpuType = level->m_cpuType;
            entry->m_cpuRank = level->m_cpuRank;
            entry->_1[0] = 0;
            entry->m_attackReactionMul = level->m_attackRatio / 100.0f;
            entry->m_damageReactionMul = level->m_damageRatio / 100.0f;
            entry->m_scale = fighter->m_scale;
            corps->m_numFightersToBeat++;
        }
        corps->m_numFightersInCurrentStage = corps->m_numFightersToBeat;
        gmGlobalCorpsConvertAllStarToCorps(corps);
    } else {
        int teamNums[2] = {1, 0};
        if (table->m_type == 0) {
            melee->m_meleeInitData.m_isTeams = false;
        } else {
            melee->m_meleeInitData.m_isTeams = true;
        }
        melee->m_meleeInitData.m_numPlayers = 1;
        melee->m_playersInitData[1].m_state = 3;
        melee->m_playersInitData[2].m_state = 3;
        melee->m_playersInitData[3].m_state = 3;
        for (int i = 1; i < 4; i++) {
            SqStageRow::Fighter* fighter = &table->m_fighters[i - 1];
            SqStageRow::Fighter::Level* level = &fighter->m_levels[unk32];
            int kind = fighter->m_kind;
            if (unk14 == 12) {
                kind = lbl_1_bss_1980[i - 1];
            }
            if (kind != -1) {
                kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(kind));
                int color = sqGetPatchInfoColor(static_cast<gmCharacterKind>(kind), level->m_color, -1);
                melee->m_playersInitData[i].m_characterKind = kind;
                melee->m_playersInitData[i].m_state = 1;
                melee->m_playersInitData[i].m_isMetal = fighter->m_flag == 1;
                melee->m_playersInitData[i].m_isSpycloak = fighter->m_flag == 2;
                melee->m_playersInitData[i].m_teamNo = fighter->m_teamNo;
                melee->m_playersInitData[i].m_scale = fighter->m_scale;
                melee->m_playersInitData[i].m_isNoVoice = fighter->m_isNoVoice;
                melee->m_playersInitData[i].m_colorNo = color;
                int selchk = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
                melee->m_playersInitData[i].m_colorFileNo = selchk == Selch_SelectNone ? 0 : muMenu::getFighterColorFileNo(selchk, color);
                melee->m_playersInitData[i].m_cpuType = level->m_cpuType;
                melee->m_playersInitData[i].m_cpuRank = level->m_cpuRank;
                melee->m_playersInitData[i].m_attackReactionMul = level->m_attackRatio / 100.0f;
                melee->m_playersInitData[i].m_damageReactionMul = level->m_damageRatio / 100.0f;
                melee->m_playersInitData[i].m_stockCount = level->m_stockCount;
                melee->m_playersInitData[i].m_hitPointMax = level->m_hitPointMax;
                melee->m_playersInitData[i].m_startDamage = level->m_startDamage;
                melee->m_playersInitData[i].m_nameIndex = 0;
                melee->m_playersInitData[i].m_controllerNo = 0;
                melee->m_playersInitData[i].m_playerId = i;
                melee->m_playersInitData[i].m_0x1C_5 = false;
                if (melee->m_meleeInitData.m_isTeams == true) {
                    if (static_cast<u8>(melee->m_playersInitData[i].m_teamNo) == 0) {
                        teamNums[0]++;
                        melee->m_playersInitData[i].m_0x1C_5 = true;
                    } else {
                        teamNums[1]++;
                    }
                } else {
                    teamNums[1]++;
                }
                melee->m_meleeInitData.m_numPlayers++;
            } else {
                melee->m_playersInitData[i].m_state = 3;
            }
        }
        if (teamNums[0] == 3) {
            melee->m_playersInitData[0].m_startPointIdx = 0;
            melee->m_playersInitData[1].m_startPointIdx = 2;
            melee->m_playersInitData[2].m_startPointIdx = 3;
            melee->m_playersInitData[3].m_startPointIdx = 1;
        } else if (teamNums[0] == 2) {
            if (teamNums[1] == 1) {
                melee->m_playersInitData[0].m_startPointIdx = 0;
                melee->m_playersInitData[1].m_startPointIdx = 2;
                melee->m_playersInitData[2].m_startPointIdx = 1;
                melee->m_playersInitData[3].m_startPointIdx = 3;
            } else {
                melee->m_playersInitData[0].m_startPointIdx = 0;
                melee->m_playersInitData[1].m_startPointIdx = 2;
                melee->m_playersInitData[2].m_startPointIdx = 3;
                melee->m_playersInitData[3].m_startPointIdx = 1;
            }
        }
    }
    if (melee->m_meleeInitData.m_stageKind == 0x38) {
        melee->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
        melee->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
        melee->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
        melee->m_meleeInitData.m_itemFrequency = 0;
    } else {
        gmItSwitch* items = gmGetItemSwitchData_Simple(unk14);
        melee->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
        melee->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
        melee->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
        melee->m_meleeInitData.m_itemFrequency = 2;
    }
    int music = 0;
    if (unk14 == 12) {
        music = 0x27EF;
    }
    fn_8010F960(melee->m_meleeInitData.m_stageKind, &melee->m_meleeInitData.m_subStageKind, &melee->m_meleeInitData.unk54,
                music);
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
    gmSubCoin(lbl_1_data_7298[unk32] * 10);
    u8 stocks = sel->unk2E_b4;
    unk31 = stocks;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    melee->m_playersInitData[0].m_stockCount = stocks;
    melee->m_playersInitData[0].m_startDamage = 0;
    melee->m_playersInitData[0].m_startPointIdx = 0;
    melee->m_playersInitData[1].m_startPointIdx = 1;
    melee->m_playersInitData[2].m_startPointIdx = 2;
    melee->m_playersInitData[3].m_startPointIdx = 3;
    if (unk28 < 9) {
        unk28++;
    }
    if (unk24 >= 3) {
        return;
    }
    unk24++;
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
    adv->unk5FA = unk31 - 1;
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
    int level = levels[unk32] - 1;
    level -= unk24;
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    adv->m_difficultyLevel = level;
    melee->m_playersInitData[0].m_stockCount = unk31;
    melee->m_playersInitData[0].m_startDamage = 0;
    unk2E = 0;
    if (unk32 >= 2 && unk28 == 0 && (u32)unk1CValue <= 0x7E90) {
        unk2E = 1;
    }
    melee->m_playersInitData[1].m_characterKind = 0x3C;
    melee->m_playersInitData[1].m_state = 3;
    melee->m_playersInitData[1].m_stockCount = 1;
    melee->m_meleeInitData.m_numPlayers++;
    if (unk2E != 0) {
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
    fn_8015A138(adKeepManager::getInstance(), unk2E, unk32);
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
        f30 = 1.2;
        f31 = 0.8;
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
    u8* sc = (u8*)gfSceneManager::getInstance()->searchScene("scIntro");
    *(Data*)(sc + 0x35C) = d;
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
    if (data->unk9C_b10 < unk32 + 1) {
        data->unk9C_b10 = unk32 + 1;
    }
    if (isClearGetterOpen(0x29) == 1) {
        if (unk32 == 0) {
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
            if (unk32 == 0) {
                open = 1;
            }
            break;
        case 0x2D:
            if (unk32 == 1u) {
                open = 1;
            }
            break;
        case 0x25:
            if (unk32 == 2u) {
                open = 1;
            }
            break;
        case 0x3E:
            if (unk32 == 3u) {
                open = 1;
            }
            break;
        case 7:
            if (unk32 == 4u) {
                open = 1;
            }
            break;
        }
        if (open != 0) {
            setClearGetterOpen(id);
        }
    }
}

int checkStageType(SqStageRow* rows) {
    int result = 0;
    switch (rows->m_type) {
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
        SqStageRow::Fighter* fighter = &rows->m_fighters[i];
        if (fighter->m_scale >= 1.2) {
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

u32 checkStageHideChar(SqStageRow* rows) {
    int result = 1;
    for (int i = 1; i < 4; i++) {
        int kind = rows->m_fighters[i - 1].m_kind;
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
                result = 0;
            }
        }
    }
    return result;
}

namespace {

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
        if (kind == lbl_1_data_72B0[i].unk0) {
            lbl_1_data_72B0[i].unk8 = 1;
            return;
        }
    }
}

// Draws the run of the mode for the fighter: a kind of battle for every stage (no kind twice in a row), a table of that
// kind and one of its stages, and at the end the three fighters of the last battle.
void decisionStage(int kind) {
    SqStageRow* row;
    int i;
    __typeof__(lbl_1_data_72B0[0])* entry = lbl_1_data_72B0;
    for (i = 0; i < 35; i++, entry++) {
        entry->unk8 = 0;
        if (gmCheckChKindUseEnable(static_cast<gmCharacterKind>(entry->unk0)) == 0) {
            entry->unk8 = 2;
        }
    }
    setHitTbl(kind);
    int counts[12][6];
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < 12; i++) {
        SqStageRow* table = lbl_1_bss_18C8[i];
        int num = lbl_1_bss_194C[i] / static_cast<int>(sizeof(SqStageRow));
        for (int j = 0; j < num; j++) {
            row = &table[j];
            int type = checkStageType(row);
            if (checkStageHideChar(row) == 1) {
                counts[i][type]++;
            }
        }
    }
    int types[7] = {2, 2, 5, 4, 3, 4, 3};
    int result[12];
    int slots[10] = {0, 1, 2, 3, 5, 6, 7, 8, 9, 10};
    int type;
    for (int attempt = 0; attempt < 100; attempt++) {
        for (int i = 0; i < 12; i++) {
            result[i] = 1;
        }
        int isFailed = 0;
        for (int i = 0; i < 7; i++) {
            type = types[i];
            int pick = randi(10);
            int index = 0;
            int count = 0;
            int tries = 0;
            while (true) {
                int slot = slots[index];
                if (result[slot] == 1 && counts[slot][type] != 0) {
                    if ((index <= 0 || type != result[slots[index - 1]]) && (index >= 9 || type != result[slots[index + 1]])) {
                        count++;
                        if (count >= pick) {
                            break;
                        }
                    }
                }
                index++;
                if (index >= 10) {
                    index = 0;
                }
                tries++;
                if (tries >= 100) {
                    isFailed = 1;
                    break;
                }
            }
            result[slots[index]] = type;
        }
        if (isFailed == 0) {
            for (int i = 0; i < 9; i++) {
                if (result[slots[i]] == 1 && result[slots[i + 1]] == 1) {
                    isFailed = 1;
                    break;
                }
            }
        }
        if (isFailed == 0) {
            break;
        }
        if (attempt >= 99) {
            break;
        }
    }
    for (int i = 0; i < 12; i++) {
        int pick = randi(counts[i][result[i]]);
        SqStageRow* table = lbl_1_bss_18C8[i];
        int count = 0;
        int num = lbl_1_bss_194C[i] / static_cast<int>(sizeof(SqStageRow));
        for (int j = 0; j < num; j++) {
            row = &table[j];
            int type = checkStageType(row);
            if (checkStageHideChar(row) == 1 && type == result[i]) {
                if (count == pick) {
                    break;
                }
                count++;
            }
        }
        lbl_1_bss_18FC[i] = row;
        for (int j = 1; j < 4; j++) {
            int charKind = row->m_fighters[j - 1].m_kind;
            if (charKind != -1) {
                setHitTbl(charKind);
            }
        }
        u16 stages[4];
        u16* next = stages;
        int stageNum = 0;
        for (int j = 0; j < 4; j++) {
            if (row->m_stageKinds[j] == 0xFF) {
                break;
            }
            if (gmCheckSrStageKind(static_cast<srStageKind>(row->m_stageKinds[j])) == true) {
                *next++ = row->m_stageKinds[j];
                stageNum++;
            }
        }
        lbl_1_bss_1930[i] = stages[randi(stageNum)];
    }
    SqStageRow* last = lbl_1_bss_18C8[12];
    lbl_1_bss_18FC[12] = last;
    int stageNum;
    for (stageNum = 0; stageNum < 4; stageNum++) {
        if (last->m_stageKinds[stageNum] == 0xFF) {
            break;
        }
    }
    lbl_1_bss_1930[12] = last->m_stageKinds[randi(stageNum)];
    int left = 0;
    int num = 3;
    for (int i = 0; i < 35; i++) {
        if (lbl_1_data_72B0[i].unk8 == 0) {
            left++;
        }
    }
    if (left < 3) {
        num = left;
    }
    for (int i = 0; i < 3; i++) {
        lbl_1_bss_1980[i] = -1;
    }
    // BYTES: the original never sets the flag before it is read.
    int isReset;
    for (int i = 0; i < num; i++) {
        int pick = randi(left);
        int count = 0;
        int charKind = 0x3E;
        int group = 0x13;
        for (int j = 0; j < 35; j++) {
            if (lbl_1_data_72B0[j].unk8 == 0) {
                if (count == pick) {
                    charKind = lbl_1_data_72B0[j].unk0;
                    lbl_1_data_72B0[j].unk8 = 3;
                    group = lbl_1_data_72B0[j].unk4;
                    left--;
                    break;
                }
                count++;
            }
        }
        lbl_1_bss_1980[i] = charKind;
        if (isReset == 0) {
            for (int j = 0; j < 35; j++) {
                if (lbl_1_data_72B0[j].unk8 == 0 && group == lbl_1_data_72B0[j].unk4) {
                    lbl_1_data_72B0[j].unk8 = 4;
                    left--;
                    if (left <= 0) {
                        isReset = 1;
                        for (int k = 0; k < 35; k++) {
                            if (lbl_1_data_72B0[k].unk8 == 4) {
                                lbl_1_data_72B0[k].unk8 = 0;
                                left++;
                            }
                        }
                    }
                }
            }
        }
    }
}

void setupData(u8* data, u32 size) {
    utRelocate relocate(data, size);
    const char* names[13] = {
        "simpleStage1Tbl", "simpleStage2Tbl", "simpleStage3Tbl", "simpleStage4Tbl", "simpleStageB1Tbl",
        "simpleStage5Tbl", "simpleStage6Tbl", "simpleStage7Tbl", "simpleStage8Tbl", "simpleStage9Tbl",
        "simpleStage10Tbl", "simpleStageB2Tbl", "simpleStage11Tbl",
    };
    for (int i = 0; i < lbl_1_data_72AC; i++) {
        lbl_1_bss_18C8[i] = static_cast<SqStageRow*>(relocate.getPublicAddress(names[i]));
    }
    u32* sizes = static_cast<u32*>(relocate.getPublicAddress("tblSizeTbl"));
    for (int i = 0; i < lbl_1_data_72AC; i++) {
        lbl_1_bss_194C[i] = sizes[i];
    }
}

__declspec(force_export) void setSimpleGetFigure(int kind) {
    scFigureGetDemo* scene = static_cast<scFigureGetDemo*>(lbl_1_bss_1994->searchScene("scFigureGetDemo"));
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

}

void checkHideElement(u8 a, u32 b, u32 c, int d) {
    if (!(getInfoAppFlag__10GameGlobalFv(g_GameGlobal)[5] & 0x100000) &&
        ((u32)((*((u8*)g_GameGlobal->m_selCharData + 0x2e) >> 2) & 7) == 1) && c >= 4) {
        getInfoAppFlag__10GameGlobalFv(g_GameGlobal)[5] |= 0x100000;
    }
    if (gmCheckTargetBreakHideElement__Fv() != 1) {
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] & 0x80000000)) {
            int count = 0;
            for (int i = 0; i < 0x23; i++) {
                if ((*(u16*)(getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i) + 0x9c) >> 8) & 7)
                    count++;
            }
            if (count >= 10) {
                getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] |= 0x40000000;
                return;
            }
        }
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] & 0x02000000) &&
            (a == 2 || (u8)(a + 0xf2) <= 1) && c >= 2) {
            getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] |= 0x01000000;
            return;
        }
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] & 0x2000) && c >= 1 && b <= 0xa8c0) {
            getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] |= 0x1000;
            return;
        }
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] & 0x80) && d == 0) {
            getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] |= 0x40;
            return;
        }
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[1] & 0x20) &&
            ((getInfoAppFlag__10GameGlobalFv(g_GameGlobal)[4] >> 26) & 1) == 1) {
            getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[1] |= 0x10;
            return;
        }
        if (!(getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] & 0x10))
            getCharaAppFlag__10GameGlobalFv(g_GameGlobal)[0] |= 8;
    }
}

namespace {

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
    int selection = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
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
