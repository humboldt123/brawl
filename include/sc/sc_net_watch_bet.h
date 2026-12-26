#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <sc/sc_net_file_handle.h>
#include <types.h>

// One slot of the bet table the task keeps (copied to the scene when the menu is over).
struct scNetBetEntry {
    u8 m_flag;                          // 0x00
    int m_words[20];                    // 0x04
};

// The betting menu of the online watch mode of sora_menu_watch.rel. Only what the scene reads is declared.
class muWifiWatchBetTask : public gfTask {
public:
    u8 m_unk40[8];
    int m_result;                       // 0x48 how the menu was left (read when m_state is 0xC)
    u8 m_unk4C[0x434 - 0x4C];
    int m_unk434;                       // 0x434
    int m_unk438;                       // 0x438
    scNetBetEntry m_entry;              // 0x43C
    u8 m_unk490[0x504 - 0x490];
    int m_state;                        // 0x504 (0xC: the menu is over)
};

// A list of stickers (0xCA bytes).
struct scNetWatchSeals {
    u16 m_ids[100];                     // 0x00
    u16 m_count;                        // 0xC8
};
static_assert(sizeof(scNetWatchSeals) == 0xCA, "Class is wrong size!");

// The prize of a bet (0xD0 bytes).
// HYPOTHESIS: the names follow how sqNetAnyWatch::setupNetWatchBet fills it.
struct scNetWatchPrize {
    // What can be won.
    enum Kind {
        Kind_None = 0,
        Kind_Figure = 1,                // a trophy
        Kind_Seal1 = 2,                 // stickers, in three amounts
        Kind_Seal2 = 3,
        Kind_Seal3 = 4,
        Kind_Unk5 = 5,
        Kind_Unk6 = 6,
        Kind_Cd = 7,
    };

    int m_kind;                         // 0x00
    union {
        scNetWatchSeals m_seals;        // 0x04
        u16 m_figure;                   // 0x04
        u32 m_cd;                       // 0x04
    };
};
static_assert(sizeof(scNetWatchPrize) == 0xD0, "Class is wrong size!");

// The scene of the betting of the online watch mode (module sora_scene): reads the files of the menu, makes the scene root and
// leaves the menu itself to the task of sora_menu_watch.rel.
class scNetWatchBet : public muMenu {
public:
    u8 m_unk350[0x35C - 0x350];
    MenuRoot* m_root;                   // 0x35C
    void* m_buf360;                     // 0x360 the buffers of the menu
    void* m_buf364;
    void* m_buf368;
    void* m_buf36C;
    void* m_buf370;
    void* m_buf374;
    void* m_buf378;
    void* m_buf37C;
    void* m_buf380;
    void* m_buf384;
    int m_unk388;
    muWifiWatchBetTask* m_task;         // 0x38C
    scNetFileHandle m_files[10];        // 0x390 the files of the menu
    scNetWatchPrize m_prize;            // 0x3B8 what the next bet can win
    scNetWatchPrize m_betPrize;         // 0x488 HYPOTHESIS: the prize of the bet that was made
    int m_coin;                         // 0x558 how many coins the player has
    scNetWatchSeals m_seals;            // 0x55C what was given for the last bet
    bool m_isWin;                       // 0x626 the bet was won
    u8 m_unk627;
    int m_unk628;                       // 0x628 what the task kept at 0x434
    int m_unk62C;                       // 0x62C what the task kept at 0x438
    scNetBetEntry m_entry;              // 0x630 the slot the task kept at 0x43C
    u8 m_betPlayer;                     // 0x684 the player (or in a team battle the team) that is bet on
    u8 m_unk685[3];
    int m_betTeam;                      // 0x688
    int m_betCoin;                      // 0x68C how many coins are bet

    scNetWatchBet();
    static scNetWatchBet* create();
    muWifiWatchBetTask* createTask();
    bool isLoaded();
    // Tells whether all the files are read.
    bool isAllReady() {
        for (int i = 0; i < 10; i++) {
            if (!m_files[i].isReady()) {
                return false;
            }
        }
        return true;
    }
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();

    void addPrizeSeal(u16 id) {
        u32 count = m_prize.m_seals.m_count;
        if (count < 100) {
            m_prize.m_seals.m_ids[count] = id;
            m_prize.m_seals.m_count = count + 1;
        }
    }
    void addSeal(u16 id) {
        u32 count = m_seals.m_count;
        if (count < 100) {
            m_seals.m_ids[count] = id;
            m_seals.m_count = count + 1;
        }
    }
};
static_assert(sizeof(scNetWatchBet) == 0x690, "Class is wrong size!");
