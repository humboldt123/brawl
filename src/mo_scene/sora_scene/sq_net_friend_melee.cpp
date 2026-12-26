#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define MU_SELCHAR_UNIT_DECLS
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <revolution/OS/OSError.h>
#include <sc/sc_memory_change.h>
#include <sq/sq_net_friend_melee.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>

sqNetFriendMelee* sqNetFriendMelee::create() {
    return new (Heaps::GlobalMode) sqNetFriendMelee("sqNetFriendMelee");
}

void sqNetFriendMelee::start() {
    unk8 = 0;
    m_isNetOnline = g_gfApplication->unk110[0] != 0;
    g_GameGlobal->initSelCharData();
    switch (gfSceneManager::getInstance()->unk31C) {
    case 1:
        g_GameGlobal->m_selCharData->unk6 = 1;
        break;
    }
}

extern "C" u8 fn_1_383C0();     // the area of the local player (its AID)

// Sets up the stage where the local player trains while the others get ready.
inline void sqNetFriendMelee::setPracticeStart() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    gmGlobalRecord::MenuData* record = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = Game_Mode_Net_Friend_Practice;
    mode->m_meleeInitData.m_stageKind = Stages::OnlineTraining;
    mode->m_meleeInitData.m_gameRule = Game_Rule_Time;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
    mode->m_meleeInitData.m_itemFrequency = 0;
    for (int i = 0; i < 7; i++) {
        if (selChar->m_playersInitData[i].m_state == 0) {
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_teamNo = i;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_stockCount = -1;
            if (mode->m_playersInitData[i].m_name[0] == 0) {
                muWifiInterfaceTask* task = g_muWifiInterfaceTask;
                u8 area = fn_1_383C0();
                if (area == 0xFF) {
                    area = 4;
                }
                task->getAIDName(area, mode->m_playersInitData[i].m_name);
            }
            if (mode->m_playersInitData[i].m_name[0] == 0) {
                mode->m_playersInitData[i].m_0x1C_5 = false;
            } else {
                mode->m_playersInitData[i].m_0x1C_5 = true;
            }
            sqSetLoaderActive(i, true);
        } else {
            mode->m_playersInitData[i].m_state = 3;
            sqSetLoaderActive(i, false);
        }
    }
    // The items are the ones of a team battle.
    bool isTeams = mode->m_meleeInitData.m_isTeams;
    mode->m_meleeInitData.m_isTeams = true;
    gmItSwitch* stageItems = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    gmItSwitch items;
    items.m_pokemon.m_mask = stageItems->m_pokemon.m_mask;
    items.m_assist.m_mask = stageItems->m_assist.m_mask;
    items.m_item.m_mask = stageItems->m_item.m_mask & record->m_itemSwitch.m_mask;
    fn_800D88E0(g_muWifiInterfaceTask, &items, (s8)record->m_itemFrequency);
    mode->m_meleeInitData.m_isTeams = isTeams;
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}

// Sets up the results of the match that ended.
inline void sqNetFriendMelee::setupResult() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    mode->m_meleeInitData.m_gameMode = Game_Mode_Result;
    mode->m_meleeInitData.m_stageKind = Stages::Result;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_itemFrequency = 0;
    if (mode->m_meleeInitData.m_gameRule == Game_Rule_Stock) {
        result->m_stockCount = reinterpret_cast<const sqNetMeleeRule*>(g_muWifiInterfaceTask->getAssignedMeleeRule())->m_stockCount;
    }
    gmMeleeDest(false, true);
    gmAddOnlineFriendTimeCount((u32)g_GameGlobal->m_resultInfo->m_framesElapsed / 60);
}

// The step machine of the matches with friends: practice, the match, its results, and again.
void sqNetFriendMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int again = 1;
    while (again) {
        again = 0;
        switch ((u32)unk8) {
        case 0:
        default:
            g_gfApplication->unk110[0] = 0;
            gmRuleBackupForNet();
            unk8 = 1;
            again = 1;
            m_nextState = 3;
            m_memoryLayout = 13;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            unk8 = 2;
            break;
        case 2:
            again = 1;
            unk8 = m_nextState;
            break;
        case 3: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            g_GameGlobal->m_selCharData->_0[8] = 0;
            g_GameGlobal->m_selCharData->m_selCharType = 12;
            gmSelCharData* selChar = g_GameGlobal->m_selCharData;
            selChar->_0[0] = gmGetMenuDecisionPad() + 1;
            unk8 = 4;
            break;
        }
        case 4:
            switch (mgr->unk1) {
            case 0:
            default:
                unk8 = 16;
                break;
            case 2:
                unk8 = 17;
                break;
            case 1:
                unk8 = 5;
                break;
            }
            again = 1;
            break;
        case 5:
            mgr->setNextScene("scSelStage", 1);
            g_GameGlobal->m_selCharData->m_selCharType = 12;
            unk8 = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 0:
            default:
                unk8 = 16;
                break;
            case 2:
                unk8 = 17;
                break;
            case 1:
            case 3:
                unk8 = 7;
                break;
            }
            again = 1;
            break;
        case 7:
            setPracticeStart();
            unk8 = 1;
            again = 1;
            m_nextState = 8;
            m_memoryLayout = 8;
            break;
        case 8:
            mgr->setNextScene("scMelee", 0);
            unk8 = 9;
            break;
        case 9:
            switch (mgr->unk1) {
            case 2:
            default:
                unk8 = 10;
                break;
            case 3:
                m_nextState = 16;
                break;
            case 4:
                m_nextState = 17;
                break;
            case 5:
                m_nextState = 16;
                break;
            case 6:
                m_nextState = 17;
                break;
            }
            if (unk8 != 10) {
                unk8 = 1;
                m_memoryLayout = 2;
            }
            again = 1;
            break;
        case 10:
            if (!setupMelee()) {
                again = 1;
                unk8 = 17;
            } else {
                writeRuleReturn();
                unk8 = 1;
                again = 1;
                m_nextState = 11;
                m_memoryLayout = 0;
                g_GameGlobal->m_selCharData->unk6 = 0;
            }
            break;
        case 11:
            mgr->setNextScene("scMelee", 0);
            unk8 = 12;
            break;
        case 12:
            switch (mgr->unk1) {
            case 2:
            default:
                unk8 = 13;
                break;
            case 3:
                m_nextState = 16;
                break;
            case 4:
                m_nextState = 17;
                break;
            case 5:
                m_nextState = 16;
                break;
            case 6:
                m_nextState = 17;
                break;
            }
            if (unk8 != 13) {
                unk8 = 1;
                m_memoryLayout = 2;
            }
            again = 1;
            break;
        case 13:
            setupResult();
            unk8 = 1;
            again = 1;
            m_nextState = 14;
            m_memoryLayout = 3;
            break;
        case 14:
            mgr->setNextScene("scVsResult", 0);
            unk8 = 15;
            break;
        case 15:
            switch (mgr->unk1) {
            case 2:
            default:
                unk8 = 1;
                m_nextState = 16;
                m_memoryLayout = 2;
                break;
            case 1:
                m_nextState = 3;
                unk8 = 1;
                m_memoryLayout = 13;
                break;
            }
            again = 1;
            break;
        case 16:
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
            mgr->setNextSequence("sqMenuMain", 0x18);
            g_gfApplication->unk110[0] = m_isNetOnline;
            unk8 = 18;
            gmRuleResetForNet();
            break;
        case 17:
            fn_1_3D450();
            mgr->setNextSequence("sqMenuMain", 0x23);
            g_gfApplication->unk110[0] = m_isNetOnline;
            unk8 = 18;
            gmRuleResetForNet();
            break;
        }
    }
}

void sqNetFriendMelee::exit() { }

// TODO: clean up, give variables real names
namespace jj_383C0 {
extern "C" unsigned char lbl_8059E742;

extern "C" unsigned char fn_1_383C0() {
    return lbl_8059E742;
}
}

// The colour of the fighters of each team.
static const u8 s_teamColors[] = { 0, 1, 3 };

// Sets up the match with the rule, the stage and the players that the friends agreed on.
bool sqNetFriendMelee::setupMelee() {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    if (task == NULL) {
        return false;
    }
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmInitGlobalModeMelee(mode);
    const sqNetMeleeRule* rule = reinterpret_cast<const sqNetMeleeRule*>(task->getAssignedMeleeRule());
    mode->m_meleeInitData.m_gameRule = rule->m_gameRule;
    switch (mode->m_meleeInitData.m_gameRule) {
    case Game_Rule_Time:
    default:
        mode->m_meleeInitData.m_0x1_1 = true;
        mode->m_meleeInitData.m_timeLimitFrames = rule->m_timeLimit * 3600;
        break;
    case Game_Rule_Stock:
        mode->m_meleeInitData.m_0x1_1 = true;
        mode->m_meleeInitData.m_timeLimitFrames = rule->m_stockTimeLimit * 3600;
        break;
    case Game_Rule_Coin:
        mode->m_meleeInitData.m_0x1_1 = true;
        mode->m_meleeInitData.m_timeLimitFrames = rule->m_timeLimit * 3600;
        break;
    }
    mode->m_meleeInitData.m_0x2_7 = mode->m_meleeInitData.m_timeLimitFrames != 0;
    mode->m_meleeInitData.m_damageRatio = rule->m_damageRatio / 10.0f;
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_damageRatio = mode->m_meleeInitData.m_damageRatio;
        mode->m_playersInitData[i].m_damageReactionMul = mode->m_meleeInitData.m_damageRatio;
    }
    mode->m_meleeInitData.m_isTeamAttack = rule->m_isTeamAttack;
    mode->m_meleeInitData.m_allowPause = true;
    switch (mode->m_meleeInitData.m_gameRule) {
    case Game_Rule_Time:
    default:
        mode->m_meleeInitData.m_scoreDisplay = rule->m_scoreDisplay;
        mode->m_meleeInitData.m_0x3_2 = true;
        break;
    case Game_Rule_Stock:
        mode->m_meleeInitData.m_scoreDisplay = true;
        mode->m_meleeInitData.m_0x3_2 = false;
        break;
    case Game_Rule_Coin:
        mode->m_meleeInitData.m_scoreDisplay = true;
        mode->m_meleeInitData.m_0x3_2 = true;
        break;
    }
    mode->m_meleeInitData.m_hideDamageGauge = rule->m_damageGauge == 0;
    mode->m_meleeInitData.m_gameMode = Game_Mode_Net_Friend;
    mode->m_meleeInitData.m_stageKind = getAssignedStageKind__19muWifiInterfaceTaskFPUcPUl(task, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54);
    mode->m_meleeInitData.m_isTeams = rule->m_isTeams;
    s8 frequency;
    gmItSwitch* items = reinterpret_cast<gmItSwitch*>(g_muWifiInterfaceTask->takeItemSwitch(&frequency));
    if (mode->m_meleeInitData.m_isTeams != true) {
        reinterpret_cast<u32*>(items)[0] &= ~0x4000; // no team healers (BYTES: the word, not the bit field)
    }
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itemFrequency = frequency;
    mode->m_meleeInitData.m_isUseDragoon = g_muWifiInterfaceTask->getAssignedDragoon();
    mode->m_meleeInitData.m_isUseRisetsan = 1;
    gmItSwitch* stageItems = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask &= stageItems->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask &= stageItems->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= stageItems->m_item.m_mask;
    mode->m_meleeInitData.m_figureRareBit = rule->m_figureRareBit;
    mode->m_meleeInitData.m_sealRareBit = rule->m_sealRareBit;
    int numPlayers = 0;
    for (int i = 0; i < 7; i++) {
        if (i < 4) {
            u8 state = task->getAssignedPlayerKind(i);
            mode->m_playersInitData[i].m_state = state;
            if (state == 5) {
                OSReport("_player[%d].pKind %d invalid.\n", i, state);
                mode->m_playersInitData[i].m_state = 3;
            } else if (state == 3) {
                OSReport("_player[%d].pKind %d invalid.\n", i, state);
            } else {
                OSReport("_player[%d].pKind %d   infoArea[%d] valid.\n", i, mode->m_playersInitData[i].m_state, fn_800CB8F0(task, i));
                mode->m_playersInitData[i].m_characterKind = fn_800CB4AC(task, i);
                OSReport("muMenu::getFighterColorFileNo( %d, %d )\n", mode->m_playersInitData[i].m_characterKind, (u8)fn_800CB568(task, i));
                if (mode->m_meleeInitData.m_isTeams == true) {
                    int team = task->getAssignedTeamColor(i);
                    int costume = sqGetTeamCostume(mode->m_playersInitData[i].m_characterKind, s_teamColors[team]);
                    mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, costume);
                    mode->m_playersInitData[i].m_colorNo = costume;
                    mode->m_playersInitData[i].m_teamNo = team;
                } else {
                    mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)fn_800CB568(task, i));
                    mode->m_playersInitData[i].m_colorNo = fn_800CB568(task, i);
                }
                mode->m_playersInitData[i].m_startDamage = mode->m_playersInitData[i].m_handicap = task->getAssignedPlayerHandicap(i);
                mode->m_playersInitData[i].m_playerId = fn_800CB8F0(task, i);
                mode->m_playersInitData[i].m_startPointIdx = i;
                mode->m_playersInitData[i].m_controllerNo = task->getAssignedPlayerContNum(i);
                mode->m_playersInitData[i].m_stockCount = -1;
                if (mode->m_meleeInitData.m_gameRule == Game_Rule_Stock) {
                    mode->m_playersInitData[i].m_stockCount = rule->m_stockCount;
                }
                if (mode->m_playersInitData[i].m_state == 1) {
                    mode->m_playersInitData[i].m_cpuType = 0;
                    mode->m_playersInitData[i].m_cpuRank = gmGetMeleeCPULevel(task->getAssignedCpuLevel(i));
                }
                if (mode->m_playersInitData[i].m_state == 0) {
                    task->getLocalPlayersOnamae(fn_800CB8F0(task, i), mode->m_playersInitData[i].m_name, &mode->m_playersInitData[i].m_nameIndex);
                    if (mode->m_playersInitData[i].m_name[0] == 0) {
                        u8 localPlayer;
                        u8 area = task->getPlayerArea(fn_800CB8F0(task, i), &localPlayer);
                        task->getAIDName(area, mode->m_playersInitData[i].m_name);
                    }
                }
                if (mode->m_playersInitData[i].m_name[0] == 0) {
                    mode->m_playersInitData[i].m_0x1C_5 = false;
                } else {
                    mode->m_playersInitData[i].m_0x1C_5 = true;
                }
                numPlayers++;
            }
        } else {
            mode->m_playersInitData[i].m_state = 3;
            mode->m_playersInitData[i].m_startPointIdx = 0;
        }
    }
    mode->m_meleeInitData.m_numPlayers = numPlayers;
    scMemoryChange::resolveNetworkCharacter();
    fn_1_3D2D8();
    return true;
}

// Keeps the rule of the match: the select screens and the rule screen start with it.
void sqNetFriendMelee::writeRuleReturn() {
    const sqNetMeleeRule* rule = reinterpret_cast<const sqNetMeleeRule*>(g_muWifiInterfaceTask->getAssignedMeleeRule());
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    selChar->unk33 = rule->m_isTeams;
    selChar->unk29_b5 = rule->m_gameRule;
    selChar->unk40 = rule->m_timeLimit;
    selChar->unk44 = (u8)rule->m_stockCount;
    setRule->m_ruleByte = rule->m_gameRule;
    setRule->m_timeMinutes = rule->m_timeLimit;
    setRule->m_stockCount = rule->m_stockCount;
    setRule->m_handicap = rule->m_handicap;
    setRule->m_damageRatio = rule->m_damageRatio;
    setRule->m_stockTimeMinutes = rule->m_stockTimeLimit;
    setRule->m_isTeamAttack = rule->m_isTeamAttack;
    setRule->m_showScoreDisplay = rule->m_scoreDisplay;
    setRule->m_showDamageGauge = rule->m_damageGauge;
}
