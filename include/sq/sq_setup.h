#pragma once

// What the sequences of sora_scene share when they set up a match: calls into the main module that no header declares
// yet, and the colour of a fighter.

#include <gm/gm_common.h>
#include <gm/gm_global_mode_melee.h>
#include <mu/menu.h>
#include <st/loader/st_loader_manager.h>
#include <st/loader/st_loader_player.h>
#include <types.h>

class muWifiInterfaceTask;

extern "C" {
// BYTES: the symbols take three integers, the callers give one or two.
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int kind);
int exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(int selchKind);
int getCharColorNo__6muMenuFiii(int selchKind, int teamColor);

gmItSwitch* gmGetItemSwitchData_NormalStage__Fi(int stageKind);

void fn_800515E8();                         // gmSetupMeleeFigureRareBit
void fn_80051680();                         // gmSetupMeleeSealRareBit
// stGetStageParameter: the sub stage and the music of a stage (0: by chance).
void fn_8010F960(u16 stageKind, u8* subStageKind, u32* bgmId, u32 stageParam);

// HYPOTHESIS: the stage is a halfword: the callers store the result without narrowing it, the class declares a byte.
u16 getAssignedStageKind__19muWifiInterfaceTaskFPUcPUl(muWifiInterfaceTask* task, u8* subStageKind, u32* bgmId);
int fn_800CB8F0(muWifiInterfaceTask* task, int index);  // muWifiInterfaceTask::getAssignedPlayerAreaNo
u8 fn_800CB4AC(muWifiInterfaceTask* task, int index);   // HYPOTHESIS: the character of a player
int fn_800CB568(muWifiInterfaceTask* task, int index);  // HYPOTHESIS: the colour of a player
void fn_800CC440(muWifiInterfaceTask* task);
void fn_800CCEC4(muWifiInterfaceTask* task, int unk);
void fn_800D88E0(muWifiInterfaceTask* task, const gmItSwitch* items, s8 frequency); // giveItemSwitch

void fn_1_32F8();                           // scMemoryChange::resolveNetworkCharacter
void fn_1_3D2D8();                          // sqClearMetamorphosisAllFighter
void fn_1_3D450();
}

// The rule of an online match (muWifiInterfaceTask::getAssignedMeleeRule).
// HYPOTHESIS: the names follow the match data that sqNetFriendMelee::setupMelee fills with it.
struct sqNetMeleeRule {
    bool m_isTeams;             // 0x00
    u8 m_gameRule;              // 0x01
    u8 m_timeLimit;             // 0x02 in minutes
    s8 m_stockCount;            // 0x03
    u8 m_handicap;              // 0x04
    u8 m_damageRatio;           // 0x05 in tenths
    u8 m_stockTimeLimit;        // 0x06 in minutes
    bool m_isTeamAttack;        // 0x07
    bool m_scoreDisplay;        // 0x08
    u8 m_damageGauge;           // 0x09
    u8 _pad0A[0x16];
    u8 m_figureRareBit;         // 0x20
    u8 m_sealRareBit;           // 0x21
};

// The colour file of a costume of a fighter.
static inline int sqGetColorFileNo(int kind, int costume) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
    if (selchKind == 0x28) {
        return 0;
    }
    return muMenu::getFighterColorFileNo(selchKind, costume);
}

// The costume of a fighter that has the colour of its team.
static inline int sqGetTeamCostume(int kind, int teamColor) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
    if (selchKind == 0x28) {
        return 0;
    }
    int costume = getCharColorNo__6muMenuFiii(selchKind, teamColor);
    return costume < 0 ? 0 : costume;
}

// Tells the loader of a player whether it has a fighter to load.
static inline void sqSetLoaderActive(int index, bool isActive) {
    if (isActive) {
        if (g_stLoaderManager->m_loaderPlayers[index]) {
            g_stLoaderManager->m_loaderPlayers[index]->_0x5b[2] |= 4;
        }
        if (g_stLoaderManager->m_loaderPlayers[index]) {
            g_stLoaderManager->m_loaderPlayers[index]->_0x5b[2] &= ~8;
        }
    } else {
        if (g_stLoaderManager->m_loaderPlayers[index]) {
            g_stLoaderManager->m_loaderPlayers[index]->_0x5b[2] &= ~4;
        }
        if (g_stLoaderManager->m_loaderPlayers[index]) {
            g_stLoaderManager->m_loaderPlayers[index]->_0x5b[2] |= 8;
        }
    }
}
