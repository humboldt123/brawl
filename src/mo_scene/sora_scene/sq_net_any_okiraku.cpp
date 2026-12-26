#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define MU_SELCHAR_UNIT_DECLS
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_set_rule.h>
#include <st/loader/st_loader_manager.h>
#include <mu/menu.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_etc_upload_eval.h>
#include <sq/sq_net_any_okiraku.h>
#include <sc/sc_memory_change.h>
#include <sr/sr_common.h>
#include <revolution/OS/OSError.h>
#include <types.h>
#include <sq/sq_global.h>


sqNetAnyOkiraku* sqNetAnyOkiraku::create() {
    return new (Heaps::GlobalMode) sqNetAnyOkiraku("sqNetAnyOkiraku");
}

void sqNetAnyOkiraku::start() {
    unk8 = 0;
    m_afterState = 0;
    unk10 = g_gfApplication->unk110[0] != 0;
    g_GameGlobal->initSelCharData();
}

// The melee data that setNext builds for the network free battle ("Anybody"): local views of the layout (see the friend
// Kumite sequence, which sets up the same data). TODO: replace the raw player offsets with gmGlobalModeMelee members.
namespace jj_36DCC {
// A copy of the item switch of a stage (gmGetItemSwitchData_NormalStage): the item mask and the other two words.
struct ItemFlags { u64 lo; int a, b; };
extern "C" {
void fn_1_3D2D8();
void fn_1_3D450();
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int, int);
ItemFlags* gmGetItemSwitchData_NormalStage__Fi(int);
void fn_800D88E0(muWifiInterfaceTask*, const void*, s8);
void fn_8010F960(u16, void*, void*, int);
void gmMeleeDest__Fbb(bool isStamina, bool isOnline);
void fn_800CCEC4(muWifiInterfaceTask*, int);
u8 getAssignedPlayerKind__19muWifiInterfaceTaskFi(muWifiInterfaceTask*, int);
int fn_800CB8F0(muWifiInterfaceTask*, int);
u8 fn_800CB4AC(muWifiInterfaceTask*, int);
int fn_800CB568(muWifiInterfaceTask*, int);
u16 getAssignedPlayerHandicap__19muWifiInterfaceTaskFi(muWifiInterfaceTask*, int);
u8 getAssignedPlayerContNum__19muWifiInterfaceTaskFi(muWifiInterfaceTask*, int);
u8 getAssignedCpuLevel__19muWifiInterfaceTaskFi(muWifiInterfaceTask*, int);
void getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(muWifiInterfaceTask*, int, wchar_t*, u8*);
u8 getAssignedStageKind__19muWifiInterfaceTaskFPUcPUl(muWifiInterfaceTask*, u8*, u32*);
u8* takeItemSwitch__19muWifiInterfaceTaskFPSc(muWifiInterfaceTask*, s8*);
u8 getAssignedDragoon__19muWifiInterfaceTaskFv(muWifiInterfaceTask*);
u8* getAssignedMeleeRule__19muWifiInterfaceTaskFv(muWifiInterfaceTask*);
}
}

// The step machine of the sequence: the scene it runs next is chosen by the state in unk8 (the sub state and the
// scene flag follow it).
void sqNetAnyOkiraku::setNext() {
    using namespace jj_36DCC;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int again = 1;

    while (again) {
        again = 0;
        switch (unk8) {
        default: {
            g_gfApplication->unk110[0] = 0;
            gmRuleBackupForNet();
            gmSetRule* rule = sqGetSetRule(g_GameGlobal);
            again = 1;
            rule->m_ruleByte = 0;
            rule->m_timeMinutes = 2;
            rule->m_handicap = 0;
            rule->m_damageRatio = 10;
            rule->m_stockTimeMinutes = 0;
            rule->m_isTeamAttack = false;
            rule->m_allowPause = false;
            rule->m_showScoreDisplay = false;
            rule->m_showDamageGauge = 1;
            m_afterState = 1;
            unk8 = 0xE;
            m_memoryLayout = 0xD;
            break;
        }
        case 1: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            sqGetSelCharData(g_GameGlobal)->_5[3] = 0; // HYPOTHESIS: byte 8 of the select data, no member yet
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 0x10;
            gmSelCharData* head = sqGetSelCharData(g_GameGlobal);
            head->_0[0] = gmGetMenuDecisionPad() + 1;
            unk8 = 2;
            break;
        }
        case 2:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 1:
                m_afterState = 3;
                break;
            case 2:
                m_afterState = 0x11;
                break;
            default:
                m_afterState = 0x10;
                break;
            }
            again = 1;
            unk8 = 0xE;
            if (m_afterState == 3) {
                m_memoryLayout = 0xD;
            } else {
                m_memoryLayout = 2;
            }
            break;
        case 3:
            mgr->setNextScene("scSelStage", 1);
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 0x10;
            unk8 = 4;
            break;
        case 4:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 2:
                unk8 = 0x11;
                break;
            case 1:
            case 3:
                unk8 = 5;
                break;
            case 0:
            default:
                unk8 = 0x10;
                break;
            }
            again = 1;
            break;
        case 5: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            gmSelCharData* sel = sqGetSelCharData(g_GameGlobal);
            gmGlobalRecord::MenuData* record = g_GameGlobal->getGlobalRecordMenuDatap();
            gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
            gmMeleeInitData& init = mode->m_meleeInitData;
            init.m_gameMode = 0x19;
            init.m_stageKind = 0x37;
            init.m_gameRule = 0;
            init.m_timeLimitFrames = 0;
            init.m_isTeams = false;
            init.m_damageRatio = 1.0f;
            init.m_itSwitch.m_pokemon.m_mask = 0;
            init.m_itSwitch.m_item.m_mask = 0;
            init.m_itSwitch.m_assist.m_mask = 0;
            init.m_itemFrequency = 0;
            gmPlayerInitData* player = mode->m_playersInitData;
            gmPlayerInitData* source = sel->m_playersInitData;
            for (int i = 0; i < 7; i++, player++, source++) {
                player->m_characterKind = source->m_characterKind;
                player->m_state = i == 0 ? source->m_state : 3;
                player->m_teamNo = source->m_teamNo;
                int color = source->m_colorFileNo;
                int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(player->m_characterKind);
                int file;
                if (kind == 0x28) file = 0;
                else file = muMenu::getFighterColorFileNo(kind, color);
                player->m_colorFileNo = file;
                player->m_colorNo = source->m_colorFileNo;
                player->m_nameIndex = source->m_nameIndex;
                player->m_controllerNo = source->m_controllerNo;
                player->m_playerId = i;
                player->m_stockCount = -1;
                if (player->m_state == 3) {
                    if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] &= ~4;
                    if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] |= 8;
                } else {
                    if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] |= 4;
                    if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] &= ~8;
                }
            }
            init.m_numPlayers = 4;
            ItemFlags* src = gmGetItemSwitchData_NormalStage__Fi(init.m_stageKind);
            ItemFlags items;
            items.a = src->a;
            items.b = src->b;
            items.lo = src->lo & *(u64*)&record->m_itemSwitch;
            fn_800D88E0(g_muWifiInterfaceTask, &items, (s8)record->m_itemFrequency);
            fn_8010F960(init.m_stageKind, &init.m_subStageKind, &init.unk54, 0);
            unk8 = 0xE;
            again = 1;
            m_memoryLayout = 8;
            m_afterState = 6;
            break;
        }
        case 6:
            mgr->setNextScene("scMelee", 0);
            unk8 = 7;
            break;
        case 7:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 4:
                m_afterState = 0x11;
                break;
            case 3:
                m_afterState = 0x10;
                break;
            case 5:
                m_afterState = 0x10;
                break;
            case 6:
                m_afterState = 0x11;
                break;
            case 2:
            default:
                unk8 = 8;
                break;
            }
            again = 1;
            if (unk8 != 8) {
                unk8 = 0xE;
                m_memoryLayout = 2;
            }
            break;
        case 8: {
            muWifiInterfaceTask* task = g_muWifiInterfaceTask;
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            if (task == 0) {
                unk8 = 0x11;
                again = 1;
                break;
            }
            gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
            gmMeleeInitData& init = mode->m_meleeInitData;
            init.m_gameMode = 0x18;
            init.m_stageKind = getAssignedStageKind__19muWifiInterfaceTaskFPUcPUl(task, &init.m_subStageKind, &init.unk54);
            init.m_gameRule = 0;
            init.m_timeLimitFrames = 7200;
            init.m_isTeams = false;
            init.m_damageRatio = 1.0f;
            s8 appearance;
            ItemFlags* info = (ItemFlags*)takeItemSwitch__19muWifiInterfaceTaskFPSc(g_muWifiInterfaceTask, &appearance);
            init.m_itSwitch.m_pokemon.m_mask = info->a;
            init.m_itSwitch.m_assist.m_mask = info->b;
            init.m_itSwitch.m_item.m_mask = info->lo;
            init.m_itemFrequency = appearance;
            init.m_isUseDragoon = getAssignedDragoon__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
            init.m_isUseRisetsan = 1;
            ItemFlags* stageItems = gmGetItemSwitchData_NormalStage__Fi(init.m_stageKind);
            init.m_itSwitch.m_pokemon.m_mask &= stageItems->a;
            init.m_itSwitch.m_assist.m_mask &= stageItems->b;
            init.m_itSwitch.m_item.m_mask &= stageItems->lo;
            u8* rule = getAssignedMeleeRule__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
            init.m_figureRareBit = rule[0x20];
            init.m_sealRareBit = rule[0x21];
            gmPlayerInitData* player = mode->m_playersInitData;
            int humans = 0;
            for (int i = 0; i < 7; i++, player++) {
                if (i < 4) {
                    u8 kind = getAssignedPlayerKind__19muWifiInterfaceTaskFi(task, i);
                    player->m_state = kind;
                    if (kind == 5) {
                        OSReport("_player[%d].pKind %d invalid.\n", i, kind);
                        player->m_state = 3;
                    } else if (kind == 3) {
                        OSReport("_player[%d].pKind %d invalid.\n", i, kind);
                    } else {
                        OSReport("_player[%d].pKind %d   infoArea[%d] valid.\n", i, player->m_state, fn_800CB8F0(task, i));
                        player->m_characterKind = fn_800CB4AC(task, i);
                        u8 color = fn_800CB568(task, i);
                        int fighter = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(player->m_characterKind);
                        int file;
                        if (fighter == 0x28) file = 0;
                        else file = muMenu::getFighterColorFileNo(fighter, color);
                        player->m_colorFileNo = file;
                        player->m_colorNo = fn_800CB568(task, i);
                        player->m_handicap = getAssignedPlayerHandicap__19muWifiInterfaceTaskFi(task, i);
                        player->m_playerId = fn_800CB8F0(task, i);
                        player->m_startPointIdx = i;
                        player->m_controllerNo = getAssignedPlayerContNum__19muWifiInterfaceTaskFi(task, i);
                        player->m_stockCount = -1;
                        getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(task, fn_800CB8F0(task, i), player->m_name, &player->m_nameIndex);
                        player->m_name[0] = 0;
                        if (player->m_state == 1) {
                            player->m_cpuType = 0;
                            player->m_cpuRank = gmGetMeleeCPULevel(getAssignedCpuLevel__19muWifiInterfaceTaskFi(task, i));
                        }
                        humans++;
                    }
                } else {
                    player->m_state = 3;
                    player->m_startPointIdx = 0;
                }
            }
            init.m_numPlayers = humans;
            nteUpdateEvaluator::createInstance();
            scMemoryChange::resolveNetworkCharacter();
            fn_1_3D2D8();
            unk8 = 0xE;
            again = 1;
            m_memoryLayout = 0;
            m_afterState = 9;
            break;
        }
        case 9:
            mgr->setNextScene("scMelee", 0);
            unk8 = 10;
            break;
        case 10:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 4:
                m_afterState = 0x11;
                break;
            case 3:
                m_afterState = 0x10;
                break;
            case 5:
                m_afterState = 0x10;
                break;
            case 6:
                m_afterState = 0x11;
                break;
            case 2:
            default:
                unk8 = 0xB;
                break;
            }
            again = 1;
            if (unk8 != 0xB) {
                unk8 = 0xE;
                m_memoryLayout = 2;
            }
            break;
        case 11: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
            again = 1;
            mode->m_meleeInitData.m_gameMode = 0x20;
            mode->m_meleeInitData.m_stageKind = 0x28;
            mode->m_meleeInitData.m_timeLimitFrames = 0;
            mode->m_meleeInitData.m_itemFrequency = 0;
            unk8 = 0xE;
            m_afterState = 0xC;
            m_memoryLayout = 3;
            if (mode->m_meleeInitData.m_gameRule == 1) {
                result->m_stockCount = sqGetSetRule(g_GameGlobal)->m_stockCount;
            }
            gmMeleeDest(false, true);
            gmAddOnlineAnybodyTimeCount(result->m_framesElapsed / 60);
            break;
        }
        case 12:
            mgr->setNextScene("scVsResult", 0);
            unk8 = 0xD;
            break;
        case 13:
            nteUpdateEvaluator::dropInstance();
            switch (*(int*)((char*)mgr + 0x284)) {
            case 1:
                unk8 = 0xE;
                m_afterState = 1;
                m_memoryLayout = 0xD;
                break;
            case 2:
            default:
                m_afterState = 0x10;
                unk8 = 0xE;
                m_memoryLayout = 2;
                break;
            }
            again = 1;
            break;
        case 14:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            unk8 = 0xF;
            break;
        case 15:
            again = 1;
            unk8 = m_afterState;
            break;
        case 16:
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
            nteUpdateEvaluator::dropInstance();
            mgr->setNextSequence("sqMenuMain", 0x1C);
            g_gfApplication->unk110[0] = unk10;
            unk8 = 0x12;
            gmRuleResetForNet();
            break;
        case 17:
            fn_1_3D450();
            nteUpdateEvaluator::dropInstance();
            mgr->setNextSequence("sqMenuMain", 0x23);
            g_gfApplication->unk110[0] = unk10;
            unk8 = 0x12;
            gmRuleResetForNet();
            break;
        }
    }
}

void sqNetAnyOkiraku::exit() {
    g_gfApplication->unk110[0] = unk10;
}
