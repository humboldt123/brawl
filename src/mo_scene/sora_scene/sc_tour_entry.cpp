#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/mu_tour_entry.h>
#include <mu/mu_tour_table.h>
#include <sc/sc_memory_change.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <types.h>
#include <sq/sq_setup.h>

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

// The scene of the match screen of the tournament (module sora_scene): runs the match screen of sora_menu_tour.rel and keeps
// the table of the tournament.
class scTourEntry : public gfScene {
public:
    muTourEntryTask* m_task;            // 0x008
    muTourTable* m_table;               // 0x00C
    u32 m_round;                        // 0x010 the match that is played
    u32 m_match;                        // 0x014
    u32 m_entrants[5][16][4];           // 0x018 the fighters of each match of each round (-1: none)
    bool m_isTableReady;                // 0x518
    int m_layout;                       // 0x51C the memory layout: 0 a new tournament, 1 the next match, 2 the end
    u32 m_winners[31];                  // 0x520 who won each match that was played
    u32 m_playedCount;                  // 0x59C how many matches were played

    scTourEntry();
    static scTourEntry* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    u32 setEntryData(muTourFighter* fighters, u32 round, u32 match);
    u32 setNextRound(u32* round, u32* match);
    void initTableData(bool isEnd);

    void setSkippedEntrants();
};
static_assert(sizeof(scTourEntry) == 0x5A0, "Class is wrong size!");

// Where the winner of a match goes: the round, the match and the place in it.
// HYPOTHESIS: the names follow how the scene uses the bytes.
struct scTourEntryNext {
    u8 m_round;
    u8 m_match;
    u8 m_place;
};

// [players of a match - 2][size of the tournament][round][match]
static scTourEntryNext s_nextMatches[3][9][4][16] = {
    { // 2 players in a match
        {
            { { 1, 0, 0 }, { 1, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 2, 0, 1 } },
            { { 2, 0, 0 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 2, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 2, 1, 1 } },
            { { 2, 0, 0 }, { 2, 1, 0 } },
            { { 3, 0, 0 }, { 3, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 2, 0 }, { 1, 2, 1 }, { 1, 3, 0 }, { 1, 3, 1 } },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 1, 0 }, { 2, 1, 1 } },
            { { 3, 0, 0 }, { 3, 0, 1 } },
        },
        {
            {
                { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 2, 0 }, { 1, 2, 1 }, { 1, 3, 0 }, { 1, 3, 1 },
                { 1, 4, 0 }, { 1, 4, 1 }, { 1, 5, 0 }, { 1, 5, 1 },
            },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 1, 0 }, { 2, 1, 1 }, { 2, 2, 0 }, { 2, 2, 1 } },
            { { 3, 0, 0 }, { 3, 0, 1 }, { 4, 0, 1 } },
            { { 4, 0, 0 } },
        },
        {
            {
                { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 2, 0 }, { 1, 2, 1 }, { 1, 3, 0 }, { 1, 3, 1 },
                { 1, 4, 0 }, { 1, 4, 1 }, { 1, 5, 0 }, { 1, 5, 1 }, { 1, 6, 0 }, { 1, 6, 1 }, { 1, 7, 0 }, { 1, 7, 1 },
            },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 1, 0 }, { 2, 1, 1 }, { 2, 2, 0 }, { 2, 2, 1 }, { 2, 3, 0 }, { 2, 3, 1 } },
            { { 3, 0, 0 }, { 3, 0, 1 }, { 3, 1, 0 }, { 3, 1, 1 } },
            { { 4, 0, 0 }, { 4, 0, 1 } },
        },
        { 0 },
        { 0 },
    },
    { // 3 players in a match
        {
            { { 1, 0, 0 }, { 1, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 }, { 2, 0, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            {
                { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 }, { 1, 2, 0 }, { 1, 2, 1 },
                { 1, 2, 2 },
            },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 0, 2 } },
        },
        {
            {
                { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 2, 0 }, { 1, 2, 1 }, { 1, 2, 2 },
                { 1, 3, 0 }, { 1, 3, 1 },
            },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 1, 0 }, { 2, 1, 1 } },
            { { 3, 0, 0 }, { 3, 0, 1 } },
        },
        { 0 },
    },
    { // 4 players in a match
        {
            { { 1, 0, 0 }, { 1, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 0, 3 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 0, 3 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 2, 0 }, { 1, 2, 1 }, { 1, 3, 0 }, { 1, 3, 1 } },
            { { 2, 0, 0 }, { 2, 0, 1 }, { 2, 0, 2 }, { 2, 0, 3 } },
        },
        {
            { { 1, 0, 0 }, { 1, 0, 1 }, { 1, 0, 2 }, { 1, 0, 3 }, { 1, 1, 0 }, { 1, 1, 1 }, { 1, 1, 2 }, { 1, 1, 3 } },
            { { 2, 0, 0 }, { 2, 0, 1 } },
        },
    },
};

scTourEntry* scTourEntry::create() {
    return new (Heaps::GlobalMode) scTourEntry();
}

// Starts a new tournament (HYPOTHESIS: of 4 players in 2 rounds) with the 32 guests that are not named yet.
scTourEntry::scTourEntry() : gfScene("scTourEntry") {
    m_table = NULL;
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    data->m_count = 4;
    data->m_playersPerMatch = 2;
    data->m_unk02 = 0;
    data->m_unk03 = 3;
    data->m_sizeIndex = 0;
    data->m_stageMode = 0;
    data->m_cpuLevel = 0;
    for (int i = 0; i < 32; i++) {
        muTourEntrant* seat = &data->m_entrants[i];
        seat->m_kind = 0;
        sprintf(seat->m_name, s_guestNames[i]);
        seat->m_nameTag = 0x78;
        seat->m_character = 0;
        seat->m_color = 0;
        seat->m_handicap = 0;
        seat->m_slot = i;
    }
}

s32 scTourEntry::exit() {
    m_task->exit();
    m_task = NULL;
    delete m_table;
    m_table = NULL;
    return 0;
}

void scTourEntry::setModule() {
    setLoadModule("sora_menu_name.rel", false);
    setLoadModule("sora_menu_rule.rel", false);
    setLoadModule("sora_menu_sel_char_access.rel", false);
    setLoadModule("sora_menu_tour.rel", false);
}

// Creates the task of the match screen and starts it. HYPOTHESIS: the original is a static member of the task.
static inline muTourEntryTask* scTourEntryCreateTask(int kind, int round, int match, int roundKind, int count, int nextCount,
                                                     muTourTable* table, const muTourFighter* fighters,
                                                     const muTourFighter* nextFighters) {
    muTourEntryTask* task = new (Heaps::MenuInstance) muTourEntryTask(kind, round, match, roundKind, count, nextCount, table, fighters, nextFighters);
    task->init();
    return task;
}

void scTourEntry::start() {
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    u32 count = data->m_count;
    u32 playersPerMatch = data->m_playersPerMatch;
    muTourFighter fighters[4];
    int fighterCount;
    for (u32 i = 0; i < 4; i++) {
        fighters[i].m_kind = 0;
        sprintf(fighters[i].m_name, s_guestNames[i]);
        fighters[i].m_character = 0;
        fighters[i].m_color = 0;
        fighters[i].m_slot = i;
    }
    m_table = new (Heaps::MenuResource) muTourTable(NULL, 0x13);
    m_isTableReady = false;
    m_layout = gfSceneManager::getInstance()->m_memoryLayout;
    if (data->m_unk508 != 0) {
        m_layout = 2;
    }
    switch (m_layout) {
    case 0: {
        for (u32 round = 0; round < 5; round++) {
            for (u32 i = 0; i < 64; i++) {
                m_entrants[round][0][i] = -1;
            }
        }
        u32 order[32];
        for (u32 i = 0; i < count; i++) {
            order[data->m_entrants[i].m_slot] = i;
        }
        for (u32 match = 0; match < count / playersPerMatch; match++) {
            for (u32 i = 0; i < playersPerMatch; i++) {
                m_entrants[0][match][i] = order[match * playersPerMatch + i];
            }
        }
        m_round = 0;
        m_match = 0;
        m_playedCount = 0;
        for (u32 i = 0; i < 31; i++) {
            m_winners[i] = -1;
        }
        int firstCount = setEntryData(fighters, m_round, m_match);
        m_task = scTourEntryCreateTask(0, 0, 0, 0, firstCount, 0, m_table, fighters, NULL);
        muTourData* current = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
        for (u32 i = 0; i < 32; i++) {
            current->m_entrants[i].m_unk01 = current->m_entrants[i].m_kind;
        }
        break;
    }
    case 1: {
        u32 winner = (u8)g_GameGlobal->m_resultInfo->_1B[2];
        if (winner >= 4) {
            winner = 0;
        }
        muTourData* current = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
        int mode = current->m_playersPerMatch - 2;
        int size = current->m_sizeIndex;
        u8 nextRound = s_nextMatches[mode][size][m_round][m_match].m_round;
        u8 nextMatch = s_nextMatches[mode][size][m_round][m_match].m_match;
        u8 nextPlace = s_nextMatches[mode][size][m_round][m_match].m_place;
        m_entrants[nextRound][nextMatch][nextPlace] = m_entrants[m_round][m_match][winner];
        m_winners[m_playedCount] = m_entrants[m_round][m_match][winner];
        m_playedCount++;
        fighterCount = setEntryData(fighters, m_round, m_match);
        muTourFighter nextFighters[4];
        u32 round = m_round;
        u32 match = m_match;
        int nextCount;
        u32 roundKind;
        roundKind = setNextRound(&round, &match);
        nextCount = setEntryData(nextFighters, round, match);
        m_task = scTourEntryCreateTask(1, round, match, roundKind, fighterCount, nextCount, m_table, fighters, nextFighters);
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
        m_winners[m_playedCount] = m_entrants[m_round][m_match][winner];
        m_playedCount++;
        fighterCount = setEntryData(fighters, m_round, m_match);
        m_task = scTourEntryCreateTask(2, m_round, m_match, 11, fighterCount, 0, m_table, fighters, NULL);
        data->m_unk508 = 0;
        break;
    }
    }
}

// The fighters that are a bye do not play the next matches.
inline void scTourEntry::setSkippedEntrants() {
    u32 skipped = m_task->m_skipped;
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    u32 round = m_round;
    u32 match = m_match;
    for (int i = 0; i < 4; i++) {
        if (skipped & (1 << i)) {
            data->m_entrants[m_entrants[round][match][i]].m_kind = 2;
        }
    }
    m_table->setName();
}

// How the screen of the match ended. HYPOTHESIS: the original is an inline member of the task.
static inline int scTourEntryGetResult(muTourEntryTask* task) {
    int result = task->m_result;
    if (result == muTourEntryTask::Result_Auto) {
        task->m_result = 0;
        result = muTourEntryTask::Result_Auto;
    } else if (result == muTourEntryTask::Result_AutoFinal) {
        task->m_result = 0;
        result = muTourEntryTask::Result_AutoFinal;
    }
    return result;
}

s32 scTourEntry::process() {
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    int winner;
    if (!m_isTableReady) {
        if (m_table->isLoadEnd()) {
            m_isTableReady = true;
            m_table->setTableData(data->m_playersPerMatch, data->m_sizeIndex);
            m_table->clearTable(0);
            m_table->setName();
            switch (m_layout) {
            case 1:
                initTableData(false);
                setNextRound(&m_round, &m_match);
                break;
            case 2:
                initTableData(true);
                break;
            }
        }
        return 0;
    }
    switch (scTourEntryGetResult(m_task)) {
    case muTourEntryTask::Result_Start: {
        setSkippedEntrants();
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 0;
        manager->processStep = 2;
        break;
    }
    case muTourEntryTask::Result_Next: {
        muTourData* current = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
        for (int i = 0; i < 32; i++) {
            current->m_entrants[i].m_kind = current->m_entrants[i].m_unk01;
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
        setSkippedEntrants();
        winner = m_task->m_winner;
        m_table->resetTablePos(true);
        muTourData* current = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
        int mode = current->m_playersPerMatch - 2;
        int size = current->m_sizeIndex;
        u8 nextRound = s_nextMatches[mode][size][m_round][m_match].m_round;
        u8 nextMatch = s_nextMatches[mode][size][m_round][m_match].m_match;
        u8 nextPlace = s_nextMatches[mode][size][m_round][m_match].m_place;
        m_entrants[nextRound][nextMatch][nextPlace] = m_entrants[m_round][m_match][winner];
        m_table->winnerSetIcon(m_entrants[m_round][m_match][winner], 30);
        m_winners[m_playedCount] = m_entrants[m_round][m_match][winner];
        m_playedCount++;
        u32 roundKind = setNextRound(&m_round, &m_match);
        muTourFighter nextFighters[4];
        u32 nextCount = setEntryData(nextFighters, m_round, m_match);
        m_task->setNextGame(m_round, m_match, roundKind, nextCount, nextFighters);
        if (roundKind == 11) {
            data->m_unk508 = 1;
        } else {
            data->m_unk508 = 0;
        }
        break;
    }
    case muTourEntryTask::Result_AutoFinal: {
        setSkippedEntrants();
        winner = m_task->m_winner;
        m_table->resetTablePos(true);
        m_table->winnerSetIcon(m_entrants[m_round][m_match][winner], 30);
        m_winners[m_playedCount] = m_entrants[m_round][m_match][winner];
        m_playedCount++;
        data->m_unk508 = 0;
        break;
    }
    }
    return 0;
}

// Fills in the fighters of a match and starts to load them. Returns how many there are.
u32 scTourEntry::setEntryData(muTourFighter* fighters, u32 round, u32 match) {
    // [players of a match - 3][size of the tournament][round - 1][match]
    const u32 counts[2][9][4][4] = {
        {
            { { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 2, 2, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 2, 3, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 3, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 3, 0, 0 }, { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 3, 3, 0 }, { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 2, 3, 2 }, { 2, 2, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
        },
        {
            { { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 4, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 2, 2, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 2, 3, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 3, 3, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 4, 3, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 2, 2, 2, 2 }, { 4, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
            { { 4, 4, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
        },
    };
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    u32 count;
    if (round == 0) {
        count = data->m_playersPerMatch;
    } else if (data->m_playersPerMatch == 2) {
        count = 2;
    } else {
        count = counts[data->m_playersPerMatch - 3][data->m_sizeIndex][round - 1][match];
    }
    muTourFighter* fighter = fighters;
    for (u32 i = 0; i < count; i++, fighter++) {
        muTourEntrant* entrant = &data->m_entrants[m_entrants[round][match][i]];
        fighter->m_kind = entrant->m_kind;
        sprintf(fighter->m_name, entrant->m_name);
        fighter->m_nameTag = entrant->m_nameTag;
        fighter->m_character = entrant->m_character;
        fighter->m_color = entrant->m_color;
        fighter->m_slot = entrant->m_slot < 0 ? 0 : entrant->m_slot;
        fighter->m_cpuLevel = entrant->m_cpuLevel;
        fighter->m_handicap = entrant->m_handicap;
        u8 kind = exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(entrant->m_character);
        u8 costume = entrant->m_color;
        int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
        u8 color = selchKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind, costume);
        scMemoryChange::requestPreloadCharacter(i, kind, color);
    }
    return count;
}

// Goes on to the match after the given one. Returns 11 for the match after the final (there is none), 10 for the final
// and 0 for the others.
u32 scTourEntry::setNextRound(u32* round, u32* match) {
    // How many matches each round has: [players of a match - 2][size of the tournament][round]
    const u32 matchCounts[3][9][5] = {
        {
            { 2, 0, 0, 0, 0 },
            { 3, 1, 0, 0, 0 },
            { 4, 2, 0, 0, 0 },
            { 6, 2, 2, 0, 0 },
            { 8, 4, 2, 0, 0 },
            { 12, 6, 3, 1, 0 },
            { 16, 8, 4, 2, 0 },
            { 0, 0, 0, 0, 0 },
            { 0, 0, 0, 0, 0 },
        },
        {
            { 2, 0, 0, 0, 0 },
            { 3, 0, 0, 0, 0 },
            { 4, 2, 0, 0, 0 },
            { 5, 2, 0, 0, 0 },
            { 6, 2, 0, 0, 0 },
            { 7, 2, 0, 0, 0 },
            { 9, 3, 0, 0, 0 },
            { 10, 4, 2, 0, 0 },
            { 0, 0, 0, 0, 0 },
        },
        {
            { 2, 0, 0, 0, 0 },
            { 3, 0, 0, 0, 0 },
            { 4, 0, 0, 0, 0 },
            { 4, 2, 0, 0, 0 },
            { 5, 2, 0, 0, 0 },
            { 6, 2, 0, 0, 0 },
            { 7, 2, 0, 0, 0 },
            { 8, 4, 0, 0, 0 },
            { 8, 2, 0, 0, 0 },
        },
    };
    muTourData* data = reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData);
    int mode = data->m_playersPerMatch - 2;
    int size = data->m_sizeIndex;
    u32 nextRound = *round;
    int nextMatch = *match;
    nextMatch++;
    u32 result = 0;
    u32 matchCount = matchCounts[mode][size][m_round];
    if (matchCount == nextMatch) {
        nextRound++;
        nextMatch = 0;
        if (matchCounts[mode][size][nextRound] == 0) {
            result = 11;
        } else if (matchCounts[mode][size][nextRound + 1] == 0) {
            result = 10;
        }
    } else if (matchCounts[mode][size][nextRound + 1] == 0 && nextRound != 0) {
        result = 10;
    }
    *round = nextRound;
    *match = nextMatch;
    return result;
}

// Brings the table to the match that is played: all matches before it are shown as played.
void scTourEntry::initTableData(bool isEnd) {
    u32 round;
    u32 match;
    u32 played = 0;
    u32 lastPlayed = m_playedCount - 1;
    u32 playedCount = m_playedCount;
    for (round = 0; round <= m_round; round++) {
        u32 last;
        if (round == m_round) {
            last = m_match;
        } else {
            last = 15;
        }
        for (match = 0; match <= last; match++) {
            int slots[4];
            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (m_entrants[round][match][i] == 0xFFFFFFFF) {
                    break;
                }
                slots[count++] =
                    reinterpret_cast<muTourData*>(g_GameGlobal->m_tournamentData)->m_entrants[m_entrants[round][match][i]].m_slot;
            }
            if (count != 0) {
                m_table->entrySet(slots, count, 30);
                if (played < playedCount) {
                    m_table->entryEnd();
                }
                if (played < playedCount) {
                    m_table->winnerSetIcon(m_winners[played], 30);
                    if (played < lastPlayed) {
                        m_table->winnerEnd();
                    }
                }
                played++;
            }
        }
    }
}
