#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <ip/ip_switch.h>
#include <memory.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <sc/sc_net_watch_bet.h>
#include <sq/sq_net_any_watch.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>

// What a won bet pays out.
// HYPOTHESIS: the names follow how setupNetWatchBet fills it.
struct sqNetWatchReward {
    int m_kind;             // 0x00 scNetWatchPrize::Kind
    u16 m_seals[50];        // 0x04
    int m_sealCount;        // 0x68
    u16 m_figure;           // 0x6C
    u32 m_cd;               // 0x70
};

// The settings of the match and the ones of the players, as the blocks they are copied as.
struct sqNetWatchMeleeBlock {
    u64 m_data[0x12];
};
struct sqNetWatchPlayersBlock {
    u32 m_data[0xA1];
};

extern "C" {
int lbl_1_bss_1B88;                     // the kind of the prize of the next bet
int lbl_1_bss_1B8C;                     // how many stickers there are for the bet that was won
scNetWatchBet* lbl_1_bss_1B90;
sqNetWatchReward lbl_1_bss_1B94;
// How likely each kind of prize is (scNetWatchPrize::Kind).
int lbl_1_data_9960[8] = { 0, 20, 20, 10, 5, 20, 10, 5 };
// How many stickers the three kinds of sticker prizes have.
int lbl_1_data_9980[4] = { 10, 20, 50, 0 };
// How likely it is that a bet that was won gives stickers, by their number.
int lbl_1_data_9990[4] = { 0, 60, 34, 6 };
// How many stickers there are for a bet that was won.
int lbl_1_data_99A0[3] = { 1, 3, 10 };

u16 fn_800516F0();                      // gmLotFigure
u16 fn_80051844(int unk);               // gmLotSeal
void fn_80052AC0(u16 id, u32 num);      // gmAddSeal
void fn_1_3C8E8();                      // chooses how many stickers are given (lbl_1_bss_1B8C)
void fn_1_3CA24();                      // chooses the kind of the next prize (lbl_1_bss_1B88)
void fn_1_3CC3C();                      // gives the reward
}
int gmGetCoinNum();
void gmSetCoinNum(u32 num);
int gmLotCD();
void gmIncAnybodyWatchCount();

sqNetAnyWatch* sqNetAnyWatch::create() {
    return new (Heaps::GlobalMode) sqNetAnyWatch("sqNetAnyWatch");
}

void sqNetAnyWatch::exit() { }

void sqNetAnyWatch::start() {
    m_state = 0;
    m_nextState = 0;
    m_isNetOnline = g_gfApplication->unk110Value != 0;
    g_GameGlobal->initSelCharData();
    lbl_1_bss_1B90 = static_cast<scNetWatchBet*>(gfSceneManager::getInstance()->searchScene("scNetWatchBet"));
    lbl_1_bss_1B94.m_kind = 0;
}

// Plays the matches of other players: the bet menu, then the match, and again.
void sqNetAnyWatch::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int again = 1;
    while (again) {
        again = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            m_state = 1;
            m_isBetSettled = 0;
            fn_800CC440(g_muWifiInterfaceTask);
            lbl_1_bss_1B88 = 0;
            again = 1;
            lbl_1_bss_1B8C = 0;
            break;
        case 1:
            setupNetWatchBet();
            m_state = 9;
            again = 1;
            m_nextState = 2;
            m_memoryLayout = 17;
            break;
        case 2:
            mgr->setNextScene("scNetWatchBet", m_isBetSettled);
            m_state = 3;
            break;
        case 3:
            gmSetCoinNum(lbl_1_bss_1B90->m_coin);
            gmSysSaveTask::create(0x2E);
            switch (mgr->unk1) {
            case 0:
            default:
                m_state = 4;
                break;
            case 1:
            case 2:
            case 3:
                switch (mgr->unk1) {
                case 1:
                    m_nextState = 7;
                    break;
                case 2:
                    m_nextState = 8;
                    break;
                case 3:
                    m_nextState = 8;
                    break;
                }
                m_state = 9;
                m_memoryLayout = 2;
                break;
            }
            again = 1;
            break;
        case 4: {
            ipSwitch* input = ipSwitch::getInstance();
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            const gmGlobalModeMelee* info = input->m_keyRecorder->getBaseInfo();
            mode->unk0 = info->unk0;
            mode->unk1 = info->unk1;
            mode->unk2 = info->unk2;
            // BYTES: both are copied as blocks of words; the constructor of the character flags makes the compiler copy the
            // class member by member.
            reinterpret_cast<sqNetWatchMeleeBlock&>(mode->m_meleeInitData) =
                reinterpret_cast<const sqNetWatchMeleeBlock&>(info->m_meleeInitData);
            reinterpret_cast<sqNetWatchPlayersBlock&>(mode->m_playersInitData) =
                reinterpret_cast<const sqNetWatchPlayersBlock&>(info->m_playersInitData);
            mode->m_meleeInitData.m_gameMode = Game_Mode_Net_Watch;
            mode->m_meleeInitData.m_scoreDisplay = true;
            input->m_boolFlags.unk7 = true;
            fn_1_3D2D8();
            m_state = 9;
            again = 1;
            m_nextState = 5;
            m_memoryLayout = 0;
            break;
        }
        case 5:
            mgr->setNextScene("scMelee", 0);
            m_state = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 2:
            default: {
                bool isWin = false;
                gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
                gmIncAnybodyWatchCount();
                bool isTeams = lbl_1_bss_1B90->m_unk628 != 0;
                if (lbl_1_bss_1B90->m_betCoin != 0) {
                    if (isTeams == true) {
                        if (result->m_teamResultInfo[lbl_1_bss_1B90->m_betTeam].m_rank == 0) {
                            isWin = true;
                        }
                    } else {
                        if (result->m_playersResultInfo[lbl_1_bss_1B90->m_betPlayer].m_rank == 0) {
                            isWin = true;
                        }
                    }
                    lbl_1_bss_1B90->m_isWin = isWin;
                    if (isWin == true) {
                        fn_1_3CC3C();
                    }
                    fn_1_3C8E8();
                    m_isBetSettled = 1;
                } else {
                    m_isBetSettled = 0;
                }
                fn_1_3CA24();
                m_nextState = 1;
                break;
            }
            case 3:
                m_nextState = 7;
                break;
            case 4:
                m_nextState = 8;
                break;
            case 5:
                m_nextState = 8;
                break;
            case 6:
                m_nextState = 8;
                break;
            }
            again = 1;
            m_state = 9;
            if (m_nextState == 8) {
                m_memoryLayout = 2;
            } else {
                m_memoryLayout = 17;
            }
            break;
        case 7:
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
            mgr->setNextSequence("sqMenuMain", 0x1B);
            g_gfApplication->unk110[0] = m_isNetOnline;
            m_state = 11;
            break;
        case 8:
            fn_1_3D450();
            mgr->setNextSequence("sqMenuMain", 0x23);
            g_gfApplication->unk110[0] = m_isNetOnline;
            m_state = 11;
            break;
        case 9:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 10;
            break;
        case 10:
            again = 1;
            m_state = m_nextState;
            break;
        }
    }
}

// The kinds of prizes that are stickers.
static const u8 s_sealPrizeKinds[] = { scNetWatchPrize::Kind_Seal1, scNetWatchPrize::Kind_Seal2, scNetWatchPrize::Kind_Seal3 };

// Puts what the next bet can win in the scene of the bets, and gives the stickers of the last one.
void sqNetAnyWatch::setupNetWatchBet() {
    fn_800515E8();
    fn_80051680();
    lbl_1_bss_1B90->m_coin = gmGetCoinNum();
    scNetWatchBet* scene = lbl_1_bss_1B90;
    memset(&scene->m_prize, 0, sizeof(scene->m_prize));
    scene->m_prize.m_kind = scNetWatchPrize::Kind_None;
    memset(&lbl_1_bss_1B90->m_seals, 0, sizeof(lbl_1_bss_1B90->m_seals));
    lbl_1_bss_1B94.m_kind = lbl_1_bss_1B88;
    switch (lbl_1_bss_1B88) {
    case scNetWatchPrize::Kind_Figure: {
        u16 figure = fn_800516F0();
        scene = lbl_1_bss_1B90;
        scene->m_prize.m_kind = scNetWatchPrize::Kind_Figure;
        scene->m_prize.m_figure = figure;
        lbl_1_bss_1B94.m_figure = figure;
        break;
    }
    case scNetWatchPrize::Kind_Seal1:
    case scNetWatchPrize::Kind_Seal2:
    case scNetWatchPrize::Kind_Seal3: {
        int index;
        int count = 0;
        switch (lbl_1_bss_1B88) {
        case scNetWatchPrize::Kind_Seal1:
            index = 0;
            count = lbl_1_data_9980[0];
            break;
        case scNetWatchPrize::Kind_Seal2:
            index = 1;
            count = lbl_1_data_9980[1];
            break;
        case scNetWatchPrize::Kind_Seal3:
            index = 2;
            count = lbl_1_data_9980[2];
            break;
        }
        lbl_1_bss_1B90->m_prize.m_kind = s_sealPrizeKinds[index];
        lbl_1_bss_1B94.m_sealCount = count;
        for (int i = 0; i < count; i++) {
            u16 seal = fn_80051844(2);
            lbl_1_bss_1B90->addPrizeSeal(seal);
            lbl_1_bss_1B94.m_seals[i] = seal;
        }
        break;
    }
    case scNetWatchPrize::Kind_Unk5:
        lbl_1_bss_1B90->m_prize.m_kind = scNetWatchPrize::Kind_Unk5;
        break;
    case scNetWatchPrize::Kind_Unk6:
        lbl_1_bss_1B90->m_prize.m_kind = scNetWatchPrize::Kind_Unk6;
        break;
    case scNetWatchPrize::Kind_Cd: {
        int cd = gmLotCD();
        scene = lbl_1_bss_1B90;
        scene->m_prize.m_kind = scNetWatchPrize::Kind_Cd;
        scene->m_prize.m_cd = cd;
        lbl_1_bss_1B94.m_cd = cd;
        break;
    }
    }
    if (lbl_1_bss_1B8C != 0) {
        int count = 0;
        switch (lbl_1_bss_1B8C) {
        case 1:
            count = lbl_1_data_99A0[0];
            break;
        case 2:
            count = lbl_1_data_99A0[1];
            break;
        case 3:
            count = lbl_1_data_99A0[2];
            break;
        }
        for (int i = 0; i < count; i++) {
            u16 seal = fn_80051844(2);
            lbl_1_bss_1B90->addSeal(seal);
            fn_80052AC0(seal, 1);
        }
    }
}

#include <mt/mt_prng.h>
// TODO: clean up, give variables real names
namespace jj_3C8E8 {

extern "C" {
extern mtRand lbl_805A0420;
u32 fn_80051A6C(void*);
const double lbl_1_rodata_2490 = 4503599629467648.0;
const float lbl_1_rodata_2498 = 100.0f;
}

extern "C" void fn_1_3C8E8() {
    if (lbl_1_bss_1B88) {
        lbl_1_bss_1B8C = 0;
        return;
    }
    int weights[4] = {lbl_1_data_9990[0], lbl_1_data_9990[1], lbl_1_data_9990[2], lbl_1_data_9990[3]};
    int total = 0;
    for (int i = 0; i < 4; i++) {
        total += weights[i];
    }
    int value = (int)((float)total * lbl_805A0420.randf());
    int sum = 0;
    for (int i = 0; i < 4; i++) {
        if (weights[i] != 0) {
            sum += weights[i];
            if (value < sum) {
                lbl_1_bss_1B8C = i;
                return;
            }
        }
    }
}

extern "C" void fn_1_3CA24() {
    s32 temp_r0;
    s32 var_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 temp_r28;
    s32 temp_r27;
    s32 temp_r26;
    s32 temp_r25;
    s32 temp_r24;
    s32 var_r23;
    s32 var_r3;
    s32 var_r4;
    if ((s32)(lbl_1_rodata_2498 * lbl_805A0420.randf()) > 0x14) {
        lbl_1_bss_1B88 = 0;
        return;
    }
    temp_r24 = lbl_1_data_9960[0];
    var_r31 = lbl_1_data_9960[7];
    temp_r25 = lbl_1_data_9960[1];
    temp_r26 = lbl_1_data_9960[2];
    temp_r27 = lbl_1_data_9960[3];
    temp_r28 = lbl_1_data_9960[4];
    temp_r29 = lbl_1_data_9960[5];
    temp_r30 = lbl_1_data_9960[6];
    if (fn_80051A6C(lbl_1_data_9960) == 1U) var_r31 = 0;
    var_r23 = temp_r24;
    var_r23 += temp_r25;
    var_r23 += temp_r26;
    var_r23 += temp_r27;
    var_r23 += temp_r28;
    var_r23 += temp_r29;
    var_r23 += temp_r30;
    var_r23 += var_r31;
    temp_r0 = (s32)(lbl_805A0420.randf() * (f32)var_r23);
    s32 weights[8] = {temp_r24, temp_r25, temp_r26, temp_r27, temp_r28, temp_r29, temp_r30, var_r31};
    var_r3 = 0;
#pragma unroll
    for (var_r4 = 0; var_r4 < 8; ++var_r4) {
        if (weights[var_r4] != 0) {
            var_r3 += weights[var_r4];
            if (temp_r0 < var_r3) {
                lbl_1_bss_1B88 = var_r4;
                return;
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_3CC3C {
struct SceneState {
    s32 unk0;
    u16 unk4[50];
    s32 unk68;
    u16 unk6C;
    u32 unk70;
};

extern "C" {
extern void* g_GameGlobal;
extern SceneState lbl_1_bss_1B94;

void gmSetBGMIDUseEnable__FUl(u32 value);
s32 gmGetHideBGMKindFromBgmID__FUl(u32 value);
u32* getBGMAppFlag__10GameGlobalFv(void* ptr);
void fn_80052704(u16 idx, u32 arg);
void fn_80052AC0(u16 idx, u32 arg);

void fn_1_3CC3C(void) {
    s32 i;
    u32* bits;
    s32 idx;
    s32 n;

    switch (lbl_1_bss_1B94.unk0) {
    case 1:
        fn_80052704(lbl_1_bss_1B94.unk6C, 1);
        break;
    case 2:
    case 3:
    case 4:
        for (i = 0; i < lbl_1_bss_1B94.unk68; i++) {
            fn_80052AC0(lbl_1_bss_1B94.unk4[i], 1);
        }
        break;
    case 7:
        gmSetBGMIDUseEnable__FUl(lbl_1_bss_1B94.unk70);
        idx = gmGetHideBGMKindFromBgmID__FUl(lbl_1_bss_1B94.unk70);
        bits = getBGMAppFlag__10GameGlobalFv(g_GameGlobal);
        n = idx * 2 + 1;
        bits[n / 32] |= 1 << (n % 32);
        break;
    }
    lbl_1_bss_1B94.unk0 = 0;
}
}
}

