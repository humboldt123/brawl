#define MU_MENU_EXCHANGE_GM_CHARACTER_KIND
#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/menu.h>
#include <mu/mu_tour_entry.h>
#include <mu/mu_tour_table.h>
#include <sc/sc_memory_change.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <types.h>

// The names that the guests of a new tournament are given (Japanese "Guest 01" ... "Guest 32", UTF-8).
static char* s_guestNames[32] = {
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x91",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x92",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x93",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x94",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x95",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x96",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x97",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x98",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x90" "\xEF\xBC\x99",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x90",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x91",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x92",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x93",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x94",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x95",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x96",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x97",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x98",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x91" "\xEF\xBC\x99",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x90",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x91",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x92",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x93",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x94",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x95",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x96",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x97",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x98",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x92" "\xEF\xBC\x99",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x93" "\xEF\xBC\x90",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x93" "\xEF\xBC\x91",
    "\xE3\x82\xB2\xE3\x82\xB9\xE3\x83\x88" "\xEF\xBC\x93" "\xEF\xBC\x92",
};

// The tournament of the game data.
static inline muTourData* getTourData() {
    return (muTourData*)g_GameGlobal->m_tournamentData;
}

// The seat that the winner of a match takes (its round, match and seat): [fighters in a match - 2][size of the tournament]
// [round][match].
static u8 s_next[3][9][4][16][3] = {
    {
        {
            {{1, 0, 0}, {1, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {2, 0, 1}},
            {{2, 0, 0}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {2, 0, 1}, {1, 1, 0}, {1, 1, 1}, {2, 1, 1}},
            {{2, 0, 0}, {2, 1, 0}},
            {{3, 0, 0}, {3, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 2, 0}, {1, 2, 1}, {1, 3, 0}, {1, 3, 1}},
            {{2, 0, 0}, {2, 0, 1}, {2, 1, 0}, {2, 1, 1}},
            {{3, 0, 0}, {3, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 2, 0}, {1, 2, 1}, {1, 3, 0}, {1, 3, 1},
             {1, 4, 0}, {1, 4, 1}, {1, 5, 0}, {1, 5, 1}},
            {{2, 0, 0}, {2, 0, 1}, {2, 1, 0}, {2, 1, 1}, {2, 2, 0}, {2, 2, 1}},
            {{3, 0, 0}, {3, 0, 1}, {4, 0, 1}},
            {{4, 0, 0}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 2, 0}, {1, 2, 1}, {1, 3, 0}, {1, 3, 1},
             {1, 4, 0}, {1, 4, 1}, {1, 5, 0}, {1, 5, 1}, {1, 6, 0}, {1, 6, 1}, {1, 7, 0}, {1, 7, 1}},
            {{2, 0, 0}, {2, 0, 1}, {2, 1, 0}, {2, 1, 1}, {2, 2, 0}, {2, 2, 1}, {2, 3, 0}, {2, 3, 1}},
            {{3, 0, 0}, {3, 0, 1}, {3, 1, 0}, {3, 1, 1}},
            {{4, 0, 0}, {4, 0, 1}},
        },
        {
            {{0, 0, 0}},
        },
        {
            {{0, 0, 0}},
        },
    },
    {
        {
            {{1, 0, 0}, {1, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}, {2, 0, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}, {1, 2, 0}, {1, 2, 1},
             {1, 2, 2}},
            {{2, 0, 0}, {2, 0, 1}, {2, 0, 2}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 1, 0}, {1, 1, 1}, {1, 2, 0}, {1, 2, 1}, {1, 2, 2},
             {1, 3, 0}, {1, 3, 1}},
            {{2, 0, 0}, {2, 0, 1}, {2, 1, 0}, {2, 1, 1}},
            {{3, 0, 0}, {3, 0, 1}},
        },
        {
            {{0, 0, 0}},
        },
    },
    {
        {
            {{1, 0, 0}, {1, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 0, 3}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 0, 3}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}},
            {{2, 0, 0}, {2, 0, 1}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}, {1, 2, 0}, {1, 2, 1}, {1, 3, 0}, {1, 3, 1}},
            {{2, 0, 0}, {2, 0, 1}, {2, 0, 2}, {2, 0, 3}},
        },
        {
            {{1, 0, 0}, {1, 0, 1}, {1, 0, 2}, {1, 0, 3}, {1, 1, 0}, {1, 1, 1}, {1, 1, 2}, {1, 1, 3}},
            {{2, 0, 0}, {2, 0, 1}},
        },
    },
};

// The scene of the match screen of the tournament (module sora_scene): runs the match screen of sora_menu_tour.rel and keeps
// the table of the tournament.
// HYPOTHESIS: the names of the members follow how the scene uses them.
class scTourEntry : public gfScene {
public:
    muTourEntryTask* m_task;            // 0x08
    muTourTable* m_table;               // 0x0C
    u32 m_round;                        // 0x10 the match that is played now
    u32 m_match;                        // 0x14
    u32 m_seats[5][16][4];              // 0x18 which entrant takes part (-1: nobody yet): [round][match][seat]
    bool m_tableReady;                  // 0x518 the table has loaded its files
    int m_mode;                         // 0x51C 0: a new tournament, 1: after a match, 2: after the final
    int m_winners[31];                  // 0x520 the winners of the matches in the order they were played
    int m_winnerCount;                  // 0x59C

    scTourEntry();
    static scTourEntry* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();

    // The fighters that have a bye are not used any more.
    void setBye() {
        u32 skipped = m_task->m_skipped;
        muTourData* data = (muTourData*)g_GameGlobal->m_tournamentData;
        int round = m_round;
        int match = m_match;
        for (int i = 0; i < 4; i++) {
            if (skipped & (1 << i)) {
                data->m_entrants[m_seats[round][match][i]].m_kind = 2;
            }
        }
        m_table->setName();
    }

    void clearSeats(u32& round) {
        for (round = 0; round < 5; round++) {
            for (u32 i = 0; i < 64; i++) {
                m_seats[round][0][i] = -1;
            }
        }
    }

    // Puts the entrants on the seats of the first round in their order.
    void fillSeats(int* order, u32 count, u32 players, u32& match, u32& seat) {
        for (match = 0; match < count / players; match++) {
            for (seat = 0; seat < players; seat++) {
                m_seats[0][match][seat] = order[match * players + seat];
            }
        }
    }

    void startTask(int mode, int round, int match, int roundKind, int count, int nextCount, muTourTable* table, muTourFighter* fighters,
                   muTourFighter* nextFighters) {
        muTourEntryTask* task = new (Heaps::MenuInstance) muTourEntryTask(mode, round, match, roundKind, count, nextCount, table, fighters, nextFighters);
        task->init();
        m_task = task;
    }
};
static_assert(sizeof(scTourEntry) == 0x5A0, "Class is wrong size!");

extern "C" u32 setEntryData__11scTourEntryFP13muTourFighterUlUl(scTourEntry* self, muTourFighter* fighters, u32 round, u32 match);
extern "C" u32 setNextRound__11scTourEntryFPUlPUl(scTourEntry* self, u32* round, u32* match);
extern "C" void initTableData__11scTourEntryFb(scTourEntry* self, int mode);

scTourEntry* scTourEntry::create() {
    return new (Heaps::GlobalMode) scTourEntry();
}

// Starts a new tournament (HYPOTHESIS: of 4 players in 2 rounds) with the 32 guests that are not named yet.
scTourEntry::scTourEntry() : gfScene("scTourEntry") {
    m_table = NULL;
    muTourData* data = (muTourData*)g_GameGlobal->m_tournamentData;
    data->m_count = 4;
    data->m_playersPerMatch = 2;
    data->m_unk02 = 0;
    data->m_unk03 = 3;
    data->m_sizeIndex = 0;
    data->m_stageMode = 0;
    data->m_cpuLevel = 0;
    for (int i = 0; i < 32; i++) {
        muTourEntrant* entrant = &data->m_entrants[i];
        entrant->m_kind = 0;
        sprintf(entrant->m_name, s_guestNames[i]);
        entrant->m_nameTag = 0x78;
        entrant->m_character = 0;
        entrant->m_color = 0;
        entrant->m_handicap = 0;
        entrant->m_slot = i;
    }
}

// Shows the match screen for a match: a new one, the one after a match that was played, or the end of the tournament.
void scTourEntry::start() {
    muTourData* data = (muTourData*)g_GameGlobal->m_tournamentData;
    u32 n = data->m_count;
    u32 d = data->m_playersPerMatch;
    muTourFighter fighters[4];
    int order[32];
    muTourFighter nextFighters[4];
    u32 round;
    u32 match;
    muTourFighter* fighter = fighters;
    char** name = s_guestNames;
    int count2;
    u32 idx = 0;
    int nextCount;
    u32 k;
    u32 i;
    u32 m;

    do {
        fighter->m_kind = 0;
        sprintf(fighter->m_name, *name);
        fighter->m_character = 0;
        name++;
        fighter->m_color = 0;
        fighter->m_slot = idx;
        idx++;
        fighter++;
    } while (idx < 4);

    m_table = new (Heaps::MenuResource) muTourTable(NULL, 0x13);
    m_tableReady = false;
    m_mode = gfSceneManager::getInstance()->m_memoryLayout;
    if (data->m_unk508 != 0) {
        m_mode = 2;
    }

    switch (m_mode) {
    case 0: {
        clearSeats(m);

        for (i = 0; i < n; i++) {
            order[data->m_entrants[i].m_slot] = i;
        }

        fillSeats(order, n, d, i, k);

        int zero = 0;
        m_round = zero;
        m_match = zero;
        m_winnerCount = zero;
        for (k = 0; k < 31; k++) {
            m_winners[k] = -1;
        }

        int count = setEntryData__11scTourEntryFP13muTourFighterUlUl(this, fighters, m_round, m_match);
        startTask(zero, zero, zero, zero, count, zero, m_table, fighters, NULL);

        muTourData* entry = (muTourData*)g_GameGlobal->m_tournamentData;
        for (k = 0; k < 32; k++) {
            entry->m_entrants[k].m_unk01 = entry->m_entrants[k].m_kind;
        }
        break;
    }

    case 1: {
        u32 winner = (u8)g_GameGlobal->m_resultInfo->_1B[2];
        if (winner >= 4) {
            winner = 0;
        }

        muTourData* now = (muTourData*)g_GameGlobal->m_tournamentData;
        int players = now->m_playersPerMatch - 2;
        int size = now->m_sizeIndex;
        int nowRound = m_round;
        int nowMatch = m_match;
        int roundOffset = nowRound * sizeof(s_next[0][0][0]);
        int playersOffset = players * sizeof(s_next[0]);
        int sizeOffset = size * sizeof(s_next[0][0]);
        int matchOffset = nowMatch * sizeof(s_next[0][0][0][0]);
        m_seats[(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[0]]
               [(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[1]]
               [(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[2]] =
            m_seats[nowRound][nowMatch][winner];
        m_winners[m_winnerCount] = m_seats[m_round][m_match][winner];
        m_winnerCount++;

        int count = setEntryData__11scTourEntryFP13muTourFighterUlUl(this, fighters, m_round, m_match);
        round = m_round;
        match = m_match;
        u32 roundKind = setNextRound__11scTourEntryFPUlPUl(this, &round, &match);
        nextCount = setEntryData__11scTourEntryFP13muTourFighterUlUl(this, nextFighters, round, match);
        startTask(1, round, match, roundKind, count, nextCount, m_table, fighters, nextFighters);

        if (roundKind == 11) {
            data->m_unk508 = 1;
        } else {
            data->m_unk508 = 0;
        }
        break;
    }

    case 2: {
        u32 winner = (u8)g_GameGlobal->m_resultInfo->_1B[2];
        if (winner >= 4) {
            winner = 0;
        }

        m_winners[m_winnerCount] = m_seats[m_round][m_match][winner];
        m_winnerCount++;

        count2 = setEntryData__11scTourEntryFP13muTourFighterUlUl(this, fighters, m_round, m_match);
        startTask(2, m_round, m_match, 11, count2, 0, m_table, fighters, NULL);
        data->m_unk508 = 0;
        break;
    }
    }
}


s32 scTourEntry::process() {
    muTourData* data = getTourData();
    if (!m_tableReady) {
        if (m_table->isLoadEnd()) {
            m_tableReady = true;
            m_table->setTableData(data->m_playersPerMatch, data->m_sizeIndex);
            m_table->clearTable(0);
            m_table->setName();
            switch (m_mode) {
            case 1:
                initTableData__11scTourEntryFb(this, 0);
                setNextRound__11scTourEntryFPUlPUl(this, &m_round, &m_match);
                break;
            case 2:
                initTableData__11scTourEntryFb(this, 1);
                break;
            }
        }
        return 0;
    }

    int result = m_task->m_result;
    if (result == muTourEntryTask::Result_Auto) {
        m_task->m_result = 0;
        result = muTourEntryTask::Result_Auto;
    } else if (result == muTourEntryTask::Result_AutoFinal) {
        m_task->m_result = 0;
        result = muTourEntryTask::Result_AutoFinal;
    }

    switch (result) {
    case muTourEntryTask::Result_Start: {
        setBye();
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 0;
        manager->processStep = 2;
        break;
    }
    case muTourEntryTask::Result_Next: {
        muTourData* entry = (muTourData*)g_GameGlobal->m_tournamentData;
        for (int i = 0; i < 32; i++) {
            entry->m_entrants[i].m_kind = entry->m_entrants[i].m_unk01;
        }
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 2;
        manager->processStep = 2;
        break;
    }
    case muTourEntryTask::Result_End: {
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 3;
        manager->processStep = 2;
        break;
    }
    case muTourEntryTask::Result_Auto: {
        setBye();
        int winner = m_task->m_winner;
        m_table->resetTablePos(true);
        muTourData* now = (muTourData*)g_GameGlobal->m_tournamentData;
        int players = now->m_playersPerMatch - 2;
        int size = now->m_sizeIndex;
        int nowRound = m_round;
        int nowMatch = m_match;
        int roundOffset = nowRound * sizeof(s_next[0][0][0]);
        int playersOffset = players * sizeof(s_next[0]);
        int sizeOffset = size * sizeof(s_next[0][0]);
        int matchOffset = nowMatch * sizeof(s_next[0][0][0][0]);
        m_seats[(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[0]]
               [(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[1]]
               [(s_next[0][0][0][0] + playersOffset + sizeOffset + roundOffset + matchOffset)[2]] =
            m_seats[nowRound][nowMatch][winner];
        m_table->winnerSetIcon(m_seats[m_round][m_match][winner], 30);
        m_winners[m_winnerCount] = m_seats[m_round][m_match][winner];
        m_winnerCount++;
        u32 roundKind = setNextRound__11scTourEntryFPUlPUl(this, &m_round, &m_match);
        muTourFighter fighters[4];
        u32 count = setEntryData__11scTourEntryFP13muTourFighterUlUl(this, fighters, m_round, m_match);
        m_task->setNextGame(m_round, m_match, roundKind, count, fighters);
        if (roundKind == 11) {
            data->m_unk508 = 1;
        } else {
            data->m_unk508 = 0;
        }
        break;
    }
    case muTourEntryTask::Result_AutoFinal: {
        setBye();
        int winner = m_task->m_winner;
        m_table->resetTablePos(true);
        m_table->winnerSetIcon(m_seats[m_round][m_match][winner], 30);
        m_winners[m_winnerCount] = m_seats[m_round][m_match][winner];
        m_winnerCount++;
        data->m_unk508 = 0;
        break;
    }
    }
    return 0;
}

s32 scTourEntry::exit() {
    m_task->exit();
    m_task = NULL;
    delete m_table;
    m_table = NULL;
    return 0;
}

// Copies the fighters of a match for the match screen and has their files loaded. Returns how many there are.
extern "C" u32 setEntryData__11scTourEntryFP13muTourFighterUlUl(scTourEntry* self, muTourFighter* fighters, u32 round, u32 match) {
    // How many fighters a match after the first round has: [fighters in a match - 3][size of the tournament][round - 1][match].
    u32 counts[2][9][4][4] = {
        {
            {{2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{2, 2, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{2, 3, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 3, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 3, 0, 0}, {3, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 3, 3, 0}, {3, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 2, 3, 2}, {2, 2, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}},
            {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
        },
        {
            {{2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{4, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{2, 2, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{2, 3, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{3, 3, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{4, 3, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{2, 2, 2, 2}, {4, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
            {{4, 4, 0, 0}, {2, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
        },
    };
    // MATCH-ONLY: the loop walks the seats of the match by moving the scene pointer itself (the seats are read at their offset).
    scTourEntry* row;
    muTourFighter* fighter;
    muTourData* data = getTourData();
    u32 count;
    if (round == 0) {
        count = data->m_playersPerMatch;
    } else if (data->m_playersPerMatch == 2) {
        count = 2;
    } else {
        count = counts[data->m_playersPerMatch - 3][data->m_sizeIndex][round - 1][match];
    }
    fighter = fighters;
    row = (scTourEntry*)((u8*)self + round * sizeof(self->m_seats[0]) + match * sizeof(self->m_seats[0][0]));
    for (u32 i = 0; i < count; i++) {
        muTourEntrant* entrant = &data->m_entrants[row->m_seats[0][0][0]];
        fighter->m_kind = entrant->m_kind;
        sprintf(fighter->m_name, entrant->m_name);
        fighter->m_nameTag = entrant->m_nameTag;
        fighter->m_character = entrant->m_character;
        fighter->m_color = entrant->m_color;
        fighter->m_slot = entrant->m_slot < 0 ? 0 : entrant->m_slot;
        fighter->m_cpuLevel = entrant->m_cpuLevel;
        fighter->m_handicap = entrant->m_handicap;
        u8 kind = muMenu::exchangeMuSelchkind2GmCharacterKind(entrant->m_character);
        u8 color = entrant->m_color;
        int menuKind = muMenu::exchangeGmCharacterKind2MuSelchkind(kind);
        color = menuKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(menuKind, color);
        scMemoryChange::requestPreloadCharacter(i, kind, color);
        row = (scTourEntry*)((u32*)row + 1);
        fighter++;
    }
    return count;
}

// Moves on to the next match. Returns 11 before the final, 10 before the last match of a round, else 0.
extern "C" u32 setNextRound__11scTourEntryFPUlPUl(scTourEntry* self, u32* round, u32* match) {
    // How many matches a round has: [fighters in a match - 2][size of the tournament][round].
    u32 matches[3][9][5] = {
        {
            {2, 0, 0, 0, 0},
            {3, 1, 0, 0, 0},
            {4, 2, 0, 0, 0},
            {6, 2, 2, 0, 0},
            {8, 4, 2, 0, 0},
            {12, 6, 3, 1, 0},
            {16, 8, 4, 2, 0},
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
        },
        {
            {2, 0, 0, 0, 0},
            {3, 0, 0, 0, 0},
            {4, 2, 0, 0, 0},
            {5, 2, 0, 0, 0},
            {6, 2, 0, 0, 0},
            {7, 2, 0, 0, 0},
            {9, 3, 0, 0, 0},
            {10, 4, 2, 0, 0},
            {0, 0, 0, 0, 0},
        },
        {
            {2, 0, 0, 0, 0},
            {3, 0, 0, 0, 0},
            {4, 0, 0, 0, 0},
            {4, 2, 0, 0, 0},
            {5, 2, 0, 0, 0},
            {6, 2, 0, 0, 0},
            {7, 2, 0, 0, 0},
            {8, 4, 0, 0, 0},
            {8, 2, 0, 0, 0},
        },
    };
    int players = ((muTourData*)g_GameGlobal->m_tournamentData)->m_playersPerMatch - 2;
    int size = ((muTourData*)g_GameGlobal->m_tournamentData)->m_sizeIndex;
    u32 nextRound = *round;
    u32 nextMatch = *match;
    ++nextMatch;
    int result = 0;
    u32 matchCount = matches[players][size][self->m_round];
    if (matchCount == nextMatch) {
        ++nextRound;
        nextMatch = 0;
        if (matches[players][size][nextRound] == 0) {
            result = 11;
        } else if (matches[players][size][nextRound + 1] == 0) {
            result = 10;
        }
    } else if (matches[players][size][nextRound + 1] == 0 && nextRound != 0) {
        result = 10;
    }
    *round = nextRound;
    *match = nextMatch;
    return result;
}

void scTourEntry::setModule() {
    setLoadModule("sora_menu_name.rel", false);
    setLoadModule("sora_menu_rule.rel", false);
    setLoadModule("sora_menu_sel_char_access.rel", false);
    setLoadModule("sora_menu_tour.rel", false);
}

// Plays the matches so far again in the table.
// HYPOTHESIS: the second argument (0 after a match, 1 after the final) is not used.
extern "C" void initTableData__11scTourEntryFb(scTourEntry* self, int mode) {
    u32 round;
    u32 match;
    u32 played = 0;
    u32 lastPlayed = self->m_winnerCount - 1;
    u32 last;
    u32 count = self->m_winnerCount;
    for (round = 0; round <= self->m_round; round++) {
        last = round == self->m_round ? self->m_match : 15;
        for (match = 0; match <= last; match++) {
            int slots[4];
            int seats = 0;
            for (int i = 0; i < 4; i++) {
                if (self->m_seats[round][match][i] == -1) {
                    break;
                }
                slots[i] = ((muTourData*)g_GameGlobal->m_tournamentData)->m_entrants[self->m_seats[round][match][i]].m_slot;
                seats++;
            }
            if (seats != 0) {
                self->m_table->entrySet(slots, seats, 30);
                if (played < count) {
                    self->m_table->entryEnd();
                }
                if (played < count) {
                    self->m_table->winnerSetIcon(self->m_winners[played], 30);
                    if (played < lastPlayed) {
                        self->m_table->winnerEnd();
                    }
                }
                played++;
            }
        }
    }
}
