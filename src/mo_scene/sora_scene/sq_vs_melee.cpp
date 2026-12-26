#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <sq/sq_prize_check.h>
#include <sq/sq_vs_melee.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>


// HYPOTHESIS: the first byte of the melee data (the mode of the melee) as the select screen left it; setNext gives it back
// when the select screen is left with its first exit.
static int s_savedMeleeMode = -1;
static gfScene* s_selStage; // the stage select scene, found by start

// HYPOTHESIS: what the stage select scene shows of the fighter that picks the stage (0x35C of the scene).
struct SelStageFighter {
    int m_player;
    int m_controller;
};

void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" int fn_8005541C();
extern "C" void fn_80056E68();
extern "C" void fn_1_3D2D8();
extern "C" void fn_1_21940(void*, int stage);
extern "C" u32 fn_1_21AF0();

sqVsMelee* sqVsMelee::create() {
    return new (Heaps::GlobalMode) sqVsMelee("sqVsMelee");
}

void sqVsMelee::start() {
    s32 kind = gfSceneManager::getInstance()->unk31C;
    s_selStage = gfSceneManager::getInstance()->searchScene("scSelStage");
    switch (kind) {
    case 0:
        unk8 = 0;
        unkC = 0;
        g_GameGlobal->initSelCharData();
        g_GameGlobal->m_modeMelee->gmInitVSMelee();
        break;
    case 0xff:
        unk8 = 0xf;
        unkC = 0xf;
        break;
    }
}


// The sequence of a plain Brawl (VS) match: the select screens, the melee, the results and the prize check.
// TODO(match): the only difference is in state 6, where the original keeps the first player in r5 and the global data in r6
// (ours: r6 and r5).
void sqVsMelee::setNext() {
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (unk8) {
        default:
        case 0:
            unk8 = 3;
            repeat = 1;
            break;
        case 1:
            unk14->setNextScene("scMemoryChange", unk10[1]);
            unk8 = 2;
            break;
        case 2:
            repeat = 1;
            unk8 = unkC;
            break;
        case 3:
            g_GameGlobal->m_selCharData->m_selCharType = 0;
            *((u8*)g_GameGlobal->m_selCharData + 8) = 2;
            unk8 = 1;
            repeat = 1;
            unkC = 4;
            unk10[1] = 13;
            break;
        case 4:
            fn_1_3D2D8();
            unk14->setNextScene("scSelctCharacter", 0);
            unk8 = 5;
            break;
        case 5:
            if (unk14->unk1 != 1) {
                unk8 = 16;
            } else {
                unk8 = 6;
            }
            repeat = 1;
            break;
        case 6: {
            unk14->setNextScene("scSelStage", 0);
            s_savedMeleeMode = g_GameGlobal->m_modeMelee->unk0;
            int stage = fn_8005541C();
            int firstPlayer = g_GameGlobal->m_modeMelee->unk0;
            int controller;
            if (firstPlayer == -1) {
                controller = 0xF0;
            } else {
                controller = (u8)(g_GameGlobal->m_selCharData->m_playersInitData[firstPlayer].m_controllerNo) - 1;
            }
            g_GameGlobal->m_selCharData->m_selCharType = 0;
            *(int*)((u8*)s_selStage + 0x444) = stage;
            SelStageFighter* fighter = (SelStageFighter*)((u8*)s_selStage + 0x35c);
            fighter->m_player = firstPlayer;
            fighter->m_controller = controller;
            unk8 = 7;
            break;
        }
        case 7:
            switch (unk14->unk1) {
            case 0:
                unk8 = 4;
                g_GameGlobal->m_modeMelee->unk0 = s_savedMeleeMode;
                g_GameGlobal->m_selCharData->m_selCharType = 0;
                *((u8*)g_GameGlobal->m_selCharData + 8) = 2;
                break;
            case 1:
            case 3: {
                int stage = 0;
                if (unk14->unk1 == 3) {
                    stage = 0x35;
                }
                fn_1_21940(this, stage);
                unk8 = 8;
                break;
            }
            }
            repeat = 1;
            break;
        case 8:
            unk8 = 1;
            repeat = 1;
            unkC = 9;
            unk10[1] = 0;
            break;
        case 9:
            unk14->setNextScene("scMelee", 0);
            unk8 = 10;
            break;
        case 10:
            unk8 = 11;
            repeat = 1;
            break;
        case 11: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            melee->m_meleeInitData.m_gameMode = 32;
            melee->m_meleeInitData.m_stageKind = 40;
            melee->m_meleeInitData.m_timeLimitFrames = 0;
            melee->m_meleeInitData.m_itemFrequency = 0;
            if (melee->m_meleeInitData.m_gameRule == 1) {
                result->m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            gmMeleeDest(false, false);
            unk8 = 1;
            repeat = 1;
            unkC = 12;
            unk10[1] = 3;
            break;
        }
        case 12:
            unk14->setNextScene("scVsResult", 0);
            unk8 = 13;
            break;
        case 13:
            unk8 = 14;
            repeat = 1;
            break;
        case 14: {
            u32 winner = fn_1_21AF0();
            if (winner == 1) {
                fn_80056E68();
            }
            unk14->setNextSequence("sqPrizeCheck", winner == 1 ? sqPrizeCheck::Start_VsMeleeChallenger : sqPrizeCheck::Start_VsMelee);
            break;
        }
        case 15:
            unk8 = 3;
            repeat = 1;
            break;
        case 16:
            unk14->setNextSequence("sqMenuMain", 1);
            *(u8*)((u8*)s_selStage + 0x448) = 1;
            *(int*)((u8*)s_selStage + 0x444) = 0;
            SelStageFighter* fighter = (SelStageFighter*)((u8*)s_selStage + 0x35c);
            fighter->m_player = -1;
            fighter->m_controller = 0xF0;
            unk8 = 17;
            break;
        }
    }
}

void sqVsMelee::exit() { }

#include <mu/menu.h>
// TODO: clean up, give variables real names
namespace jj_21940 {

extern "C" {
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(void*);
void fn_80055760(u32, s32);
gmItSwitch* gmGetItemSwitchData_NormalStage__Fi(u32);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void fn_8010F960(u16, void*, void*, int);
}

struct SwitchData {
    u64 item;
    u32 pokemon;
    u32 assist;
};
struct ModeData {
    u8 pad0[8];
    u8 gameMode : 6;
    u8 modeRest : 2;
    u8 rule : 3;
    u8 count : 3;
    u8 rest : 2;
    u8 padA[9];
    u8 teams;
    u8 pad14[2];
    u8 frequency;
    u8 pad17[3];
    u16 stage;
    u8 pad1C[0x14];
    SwitchData switches;
    u8 pad40[0x58];
    struct Player {
        u8 kind, state, id, no;
        s8 stocks;
        u8 file, color, controller, start;
        u8 pad9[2];
        u8 team;
        u8 padC[0x50];
    } players[4];
};
struct SelectData {
    u8 pad0[0x33];
    u8 teams;
    u8 pad34[0x84];
    ModeData::Player players[4];
};
struct StageData {
    u8 pad[0x22];
    u16 stage;
    u8 substage;
};

extern "C" void fn_1_21940(void*, int stage) {
    ModeData* mode = (ModeData*)g_GameGlobal->m_modeMelee;
    SelectData* select = (SelectData*)g_GameGlobal->m_selCharData;
    StageData* stageSelect = (StageData*)g_GameGlobal->m_selStageData;
    gmGlobalRecord::MenuData* record = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
    gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(mode);
    if (stage == 0) {
        stage = stageSelect->stage;
    }
    mode->stage = stage;
    mode->gameMode = 0;
    mode->teams = select->teams;
    fn_80055760((u16)stage, stageSelect->substage);
    mode->switches = *(SwitchData*)gmGetItemSwitchData_NormalStage__Fi(mode->stage);
    mode->switches.item &= *(u64*)&record->m_itemSwitch;
    mode->frequency = record->m_itemFrequency;
    mode->count = 0;
    ModeData* output = mode;
    for (int i = 0; i < 4; ++i, select = (SelectData*)((u8*)select + 0x5c), output = (ModeData*)((u8*)output + 0x5c)) {
        if (select->players[0].state != 3) {
            int character = select->players[0].kind;
            output->players[0].kind = character;
            output->players[0].state = select->players[0].state;
            output->players[0].team = select->players[0].team;
            int costume = select->players[0].file;
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(character);
            output->players[0].file = kind == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(kind, costume);
            output->players[0].color = select->players[0].file;
            output->players[0].id = i;
            output->players[0].start = mode->count;
            output->players[0].stocks = -1;
            if (mode->rule == 1) {
                output->players[0].stocks = g_GameGlobal->m_setRule->m_stockCount;
            }
            mode->count++;
        }
    }
    fn_8010F960(mode->stage, (u8*)mode + 0x1c, (u8*)mode + 0x5c, 0);
}

// The human player that ranked best in the match that just ended (all the others of the table are computer fighters or
// absent): the lowest rank wins, then the lowest second rank breaks the tie. Copies the init data of that player to the
// spare record of the global data and stores its controller number - 1 in the rule data (offset 0x24).
// Returns 0 when no human player took part.
extern "C" u32 fn_1_21AF0() {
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
    sqGetSetRule(g_GameGlobal)->m_ctrlNamePlayerNo = ((u8)melee->m_playersInitData[winner].m_controllerNo - 1);
    return 1;
}
}
