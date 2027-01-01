#define SQ_ADVENTURE_IMPL
#include <types.h>

#include <sq/sq_bitset.h>

#include <ad/ad_keep_manager.h>
#include <gf/gf_application.h>
#include <gm/gm_global.h>
#include <mu/mu_adv_comer.h>
#include <mu/mu_adv_difficulty.h>
#include <mu/mu_adv_name.h>
#include <mu/mu_adv_selchr_c.h>
#include <mu/mu_adv_selmap.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <sr/sr_common.h>
#include <revolution/OS/OSError.h>
#include <stdio.h>
#include <string.h>

// The menu decides an item that leaves the map (the map task goes back to its wait step).
// HYPOTHESIS: the names; the original is an inline member of the map select task.
static inline void scAdvMapResetSelMap(muAdvSelmapTask* task) {
    int decide = task->m_result;
    bool reset;
    if (decide == 2 || decide == 3 || decide == 4 || decide == 8 || decide == 9 || (u32)(decide - 5) <= 1) {
        reset = true;
    } else {
        reset = false;
    }
    if (reset) {
        task->m_result = 0;
        task->m_wait = 10;
    }
}

// The scene parameter the map scene hands its result to (the difficulty at 0x10, the memory layout at 0x11).
// HYPOTHESIS: the names.
struct scAdvMapResult {
    int m_count1;      // 0x00
    int m_count2;      // 0x04
    int m_pad1;        // 0x08
    int m_pad2;        // 0x0C
    u8 m_difficulty;   // 0x10 0xFF: not chosen yet
    bool m_has2P; // 0x11 HYPOTHESIS: a second player takes part
};

// One stage record of the adventure save data (0x14 bytes).
// HYPOTHESIS: the names.
struct scAdvMapStageRecord {
    int m_unk0;
    int m_kind;        // 0x4
    int m_difficulty;  // 0x8 the last difficulty (-1: none)
    u8 m_unkC[8];
};

// The stage select (map) scene of the adventure mode (module sora_scene).
// HYPOTHESIS: the member names; process and the select steps besides selMapProc are not written yet.
class scAdvMap : public gfScene {
public:
    muAdvSelmapTask* m_selMap;  // 0x08
    muAdvDifficultyTask* m_difficulty; // 0x0C
    muAdvNameTask* m_name;      // 0x10
    muAdvSelchrCTask* m_selChar; // 0x14
    muAdvComerTask* m_comer;    // 0x18
    int m_step;                 // 0x1C
    int m_selected;             // 0x20 the selected stage + 1
    int m_unk24;                // 0x24
    int m_cursor1;              // 0x28 the name list of the first player: the line of the cursor
    int m_cursor2;              // 0x2C
    int m_scroll1;              // 0x30 the name list of the first player: how far it is scrolled
    int m_scroll2;              // 0x34
    int m_comerKind;            // 0x38 HYPOTHESIS: the fighter that joins the team (0x3D: none)
    int m_count1;               // 0x3C
    int m_count2;               // 0x40
    bool m_has2P;               // 0x44
    int m_startNode;            // 0x48
    scAdvMapResult* m_result;   // 0x4C

    scAdvMap(const char* name)
        : gfScene(name), m_selMap(NULL), m_difficulty(NULL), m_name(NULL), m_selChar(NULL), m_comer(NULL), m_step(1),
          m_selected(0), m_unk24(0), m_result(NULL) { }
    static scAdvMap* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    int selMapProc();
    int selDiffProc();
    int selCharProc(u32 mask, int kind);
    int sel1PNameProc();
    int sel2PNameProc();
    int comerProc();
};
static_assert(sizeof(scAdvMap) == 0x50, "Class is wrong size!");

// The global flag that remembers that the window of each of the fighters was shown (941 to 976).
struct scAdvMapComerFlags {
    u16 m_flags[36];
};

// The fighters that join the team: pairs of the character kind and the kind that the newcomer window shows.
struct scAdvMapComers {
    u8 m_kinds[72];
};

// HYPOTHESIS: these are defined in another unit (their data comes before the strings of this one and is not pooled with them).
extern "C" const scAdvMapComerFlags lbl_1_data_6188;
extern "C" const scAdvMapComers lbl_1_data_61D0;

static inline u32 scAdvMapIsFlag(GameGlobal* global, u32 flag) {
    return (global->m_advData->m_globalFlags[flag / 32] >> (flag % 32)) & 1;
}

static inline void scAdvMapSetFlag(GameGlobal* global, u32 flag) {
    global->m_advData->m_globalFlags[flag / 32] |= 1 << (flag % 32);
}

// Looks for a fighter that joined the team and was not shown yet: marks it shown and returns its kind (0x3D: none).
// HYPOTHESIS: the names; the original is an inline (start and comerProc share it).
inline int scAdvMapGetNextComer() {
    GameGlobal* global = g_GameGlobal;
    gmAdvData* advData = global->m_advData;
    scAdvMapComerFlags flags = lbl_1_data_6188;
    scAdvMapComers comers = lbl_1_data_61D0;
    for (int i = 0; i < 36; i++) {
        if (advData->unk4898[comers.m_kinds[i * 2]]) {
            if (!scAdvMapIsFlag(global, flags.m_flags[i])) {
                scAdvMapSetFlag(global, flags.m_flags[i]);
                return comers.m_kinds[i * 2 + 1];
            }
        }
    }
    return 0x3D;
}

// The pad of a player of the adventure (-1: not set).
// HYPOTHESIS: the original is an inline of the game record; sc_adv_seal and others have the same code.
static inline int scAdvMapGetPadNo(int player) {
    gmAdvData::PadInfo result;
    gmAdvData::PadInfo info;
    gmAdvData::PadInfo none;
    if (g_GameGlobal->m_advData != NULL) {
        info = g_GameGlobal->m_advData->m_padInfo[player];
    } else {
        none.m_flag.m_isSet = false;
        none.m_padNo = -1;
        info = none;
    }
    result = info;
    return result.m_padNo;
}

// Writes the name of a player with its label ("1P: ", "P2: " ..., by the language) in the text of the map menu, or the text
// of the message when the name was not set (muAdvSelmapTask::showPlayerName does the same with the number of a name).
// HYPOTHESIS: the original is an inline member of the map select task.
inline void scAdvMapShowName(muAdvSelmapTask* task, int player, const char* name, int slot, int textNo, bool isDefault) {
    char noName[6] = { 0x7F, 0x7E, 0x7D, 0x7C, 0x7B, 0 };
    char label1[0x1C];
    char label2[0x1C];
    if (g_GameGlobal->getLanguage() == 0) {
        sprintf(label1, "1P: ");
        sprintf(label2, "2P: ");
    } else {
        sprintf(label1, "P1: ");
        sprintf(label2, "P2: ");
    }
    if (isDefault) {
        // The name that a player has before one is picked is shown without the label.
        sprintf(label1, "");
        sprintf(label2, "");
    }
    if (strcmp(noName, name) == 0) {
        task->m_msg->printIndex(slot, textNo, NULL);
        if (player == 1) {
            task->m_has2P = true;
        }
    } else if (player == 0) {
        strcat(label1, name);
        task->m_msg->printf(slot, label1);
        strcpy(task->m_name1, label1);
    } else {
        strcat(label2, name);
        task->m_msg->printf(slot, label2);
        strcpy(task->m_name2, label2);
        task->m_has2P = true;
    }
}

scAdvMap* scAdvMap::create() {
    return new (Heaps::GlobalMode) scAdvMap("scAdvMap");
}

void scAdvMap::setModule() {
    setLoadModule("sora_adv_menu_sel_map.rel", false);
    setLoadModule("sora_adv_menu_name.rel", false);
    setLoadModule("sora_adv_menu_difficulty.rel", false);
}

int scAdvMap::selMapProc() {
    muAdvSelmapTask* task = m_selMap;
    int next = m_step;
    switch (task->m_result) {
    case 2:
        m_selected = task->m_node + 1;
        next = 2;
        break;
    case 3:
        next = 7;
        break;
    case 4:
        next = 8;
        break;
    case 5:
        m_selected = task->m_node + 1;
        next = 4;
        break;
    case 6:
        m_selected = task->m_node + 1;
        next = 6;
        break;
    case 8:
        m_selected = task->m_node + 1;
        next = 9;
        break;
    case 9:
        next = 10;
        break;
    case 7:
        m_selected = task->m_node + 1;
        next = 11;
        break;
    case 10:
        m_selected = task->m_node + 1;
        next = 12;
        break;
    }
    return next;
}

s32 scAdvMap::exit() {
    if (m_selMap != NULL) {
        m_selMap->exit();
        m_selMap = NULL;
    }
    if (m_difficulty != NULL) {
        m_difficulty->exit();
        m_difficulty = NULL;
    }
    if (m_name != NULL) {
        m_name->exit();
        m_name = NULL;
    }
    if (m_selChar != NULL) {
        m_selChar->exit();
        m_selChar = NULL;
    }
    if (m_comer != NULL) {
        m_comer->exit();
        m_comer = NULL;
    }
    g_gfApplication->unkD0.startKeepScreen();
    return 0;
}

void scAdvMap::start() {
    m_selected = m_startNode;
    muAdvSelmapTaskParam param = { 0, 0, 1, 0, 0, -1 };
    param.m_unk00 = m_selected;
    param.m_count1 = m_count1;
    param.m_count2 = m_count2;
    if (!m_has2P) {
        param.m_count2 = -1;
    }
    if (m_result != NULL) {
        param.m_pad1 = m_result->m_pad1;
        param.m_pad2 = m_result->m_pad2;
    }
    if (gfSceneManager::getInstance()->m_memoryLayout == 1) {
        param.m_button = 2;
    }
    if (gfSceneManager::getInstance()->m_memoryLayout == 2) {
        param.m_button = 3;
    }
    m_selMap = muAdvSelmapTask::create(&param);
    m_difficulty = NULL;
    m_comerKind = scAdvMapGetNextComer();
    if (m_comerKind == 0x3D) {
        m_step = 1;
    } else {
        m_step = 0;
        m_selMap->m_unk5E6 = true;
    }
    s32 zero = m_cursor1 = 0;
    m_scroll1 = zero;
    m_cursor2 = zero;
    m_scroll2 = zero;
    int maxScroll = g_GameGlobal->getNumName() - 4;
    int count2 = param.m_count2;
    int count1 = param.m_count1;
    if (count1 >= 0) {
        m_scroll1 = count1;
        if (maxScroll < count1) {
            m_scroll1 = maxScroll;
        }
        if (m_scroll1 < 0) {
            m_scroll1 = zero;
        }
        m_cursor1 = count1 - m_scroll1;
        if (m_cursor1 < 0) {
            m_cursor1 = zero;
        }
    }
    if (count2 >= 0) {
        m_scroll2 = count2;
        if (maxScroll < count2) {
            m_scroll2 = maxScroll;
        }
        if (m_scroll2 < 0) {
            m_scroll2 = zero;
        }
        m_cursor2 = count2 - m_scroll2;
        if (m_cursor2 < 0) {
            m_cursor2 = zero;
        }
    }
    if (m_result != NULL) {
        if (m_count1 >= 0) {
            m_result->m_count1 = m_count1;
        } else {
            m_result->m_count1 = 0;
        }
        if (!m_has2P) {
            m_result->m_count2 = 0;
            m_result->m_has2P = false;
        } else {
            m_result->m_count2 = m_count2;
            m_result->m_has2P = true;
        }
        m_result->m_difficulty = 0xFF;
    }
    adKeepManager::getInstance()->useSealInfoPrepareStart();
}

s32 scAdvMap::process() {
    bool isEnd = false;
    int layout;
    if (adKeepManager::getInstance()->isLoadFinishSeal()) {
        adKeepManager::getInstance()->getSealInfoFromGameGlobal();
    } else {
        return 0;
    }
    switch (m_step) {
    case 0:
        m_step = comerProc();
        break;
    case 1:
        m_step = selMapProc();
        break;
    case 2:
        m_step = selDiffProc();
        break;
    case 3: {
        int kind = 4;
        if (m_selected == 11) {
            kind = 2;
        }
        if (m_selected >= 31) {
            kind = 6;
        }
        m_step = selCharProc(0x3FF, kind);
        break;
    }
    case 4: {
        u32 mask = 0;
        int kind = 1;
        switch (m_selected) {
        case 5:
            mask = 2;
            kind = 2;
            break;
        case 14:
            mask = 8;
            kind = 2;
            break;
        case 18:
            mask = 4;
            kind = 2;
            break;
        case 19:
            mask = 0x40;
            kind = 2;
            break;
        case 27:
            mask = 4;
            kind = 4;
            break;
        }
        m_step = selCharProc(mask, kind);
        break;
    }
    case 5:
        m_step = selCharProc(0, 4);
        break;
    case 6:
        m_step = selCharProc(0, 4);
        break;
    case 7:
        m_step = sel1PNameProc();
        break;
    case 8:
        m_step = sel2PNameProc();
        break;
    case 9:
        break;
    }
    if (m_step == 10) {
        isEnd = true;
        layout = 0;
    }
    if ((u32)(m_step - 12) <= 1 && m_selMap->m_unk4C8) {
        isEnd = true;
        layout = 1;
        OSReport("MAP POINT ID = %d\n", m_selected);
    }
    if (m_step == 11) {
        isEnd = true;
        layout = 2;
    }
    if (m_step == 9) {
        isEnd = true;
        layout = 3;
    }
    if (isEnd) {
        if (m_result != NULL) {
            m_result->m_has2P = m_selMap->m_has2P;
        }
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = layout;
        manager->processStep = 2;
    }
    return 0;
}

int scAdvMap::selDiffProc() {
    int next = m_step;
    bool isEnd = false;
    int index; // MATCH-ONLY: declared before adv.
    gmAdvData* adv = g_GameGlobal->m_advData;
    index = m_selMap->m_node;
    if (m_difficulty == NULL) {
        scAdvMapStageRecord* record = reinterpret_cast<scAdvMapStageRecord*>(adv);
        record += index;
        u8 chosen = m_result->m_difficulty;
        int difficulty = record->m_difficulty;
        if (chosen == 0xFF) {
            if (difficulty < 0) {
                difficulty = adv->unk5FC;
            } else {
                difficulty++;
            }
        } else {
            difficulty = chosen;
        }
        if (difficulty < 0) {
            difficulty = 0;
        }
        if (difficulty > 4) {
            difficulty = 4;
        }
        muAdvDifficultyTaskParam param = { 0, 0, -1 };
        param.m_difficulty = difficulty;
        param.m_pad0 = m_selMap->m_pad1;
        m_difficulty = muAdvDifficultyTask::create(&param);
    }
    muAdvDifficultyTask* task = m_difficulty;
    switch (task->m_result) {
    case 1: {
        isEnd = true;
        scAdvMapResult* result = m_result;
        if (result != NULL) {
            result->m_difficulty = task->m_difficulty;
        }
        scAdvMapStageRecord* record = reinterpret_cast<scAdvMapStageRecord*>(adv);
        record += index;
        switch (record->m_kind) {
        case 3:
        case 4:
            next = 3;
            break;
        case 2:
            if (index == 4 || index == 13 || index == 17 || index == 18 || index == 26) {
                next = 4;
            } else if (!(index != 30 && index != 31 && index != 32 && index != 33)) {
                // BYTES: with four == tests MWCC makes one range test; the original compares four times.
                next = 6;
            } else {
                scAdvMapResetSelMap(m_selMap);
                m_selMap->m_step = 3;
                next = 13;
            }
            break;
        default:
            scAdvMapResetSelMap(m_selMap);
            m_selMap->m_step = 3;
            next = 13;
            break;
        }
        break;
    }
    case 2: {
        m_result->m_difficulty = 0xFF;
        scAdvMapResetSelMap(m_selMap);
        MuObject* map = m_selMap->m_objects[1];
        map->changeAnimN("MenAdvMap0001_TopN__0");
        map->setFrameNode(9.0f);
        map->setFrameMatCol(9.0f);
        next = 1;
        isEnd = true;
        break;
    }
    }
    if (isEnd) {
        m_difficulty->exit();
        m_difficulty = NULL;
    }
    return next;
}

int scAdvMap::selCharProc(u32 mask, int kind) {
    int next = m_step;
    bool isEnd = false;
    if (m_selChar == NULL) {
        u32 param[7] = { 0, 0, 0x01000000, 0, 0, 0, 0 };
        param[0] = mask;
        param[1] = kind;
        param[3] = m_selMap->m_pad1;
        param[4] = m_selMap->m_pad2;
        param[6] = m_unk24;
        if (!m_selMap->m_has2P) {
            param[4] = -1;
        }
        m_selChar = muAdvSelchrCTask::create(param, Heaps::MenuInstance, 43);
    }
    switch (m_selChar->m_state) {
    case 0:
    case 1:
        break;
    case 2:
        scAdvMapResetSelMap(m_selMap);
        m_selMap->m_step = 3;
        next = 13;
        isEnd = true;
        break;
    case 3:
        if (next == 4 || next == 6) {
            scAdvMapResetSelMap(m_selMap);
            MuObject* map = m_selMap->m_objects[1];
            map->changeAnimN("MenAdvMap0001_TopN__0");
            map->setFrameNode(9.0f);
            map->setFrameMatCol(9.0f);
            next = 1;
        } else {
            next = 2;
        }
        isEnd = true;
        break;
    }
    if (isEnd) {
        m_selChar->exit();
        m_selChar = NULL;
    }
    return next;
}

int scAdvMap::sel1PNameProc() {
    int next = m_step;
    bool isEnd = false;
    if (m_name == NULL) {
        muAdvNameTaskParam param = { 0, 0, 0, 0 };
        param.m_pad1 = scAdvMapGetPadNo(0);
        param.m_pad2 = scAdvMapGetPadNo(1);
        m_name = muAdvNameTask::create(&param);
        m_name->m_cursor[0] = m_cursor1;
        m_name->m_scroll[0] = m_scroll1;
    }
    switch (m_name->m_result[0]) {
    case 2:
        m_cursor1 = m_name->m_cursor[0];
        m_scroll1 = m_name->m_scroll[0];
        m_selMap->m_unk5CC = m_cursor1;
        m_selMap->m_count1 = m_name->m_scroll[0];
        if (m_cursor1 == 0 && m_scroll1 == 0) {
            scAdvMapShowName(m_selMap, 0, "PLAYER 1", 4, 0x22, true);
        } else {
            muAdvSelmapTask* task = m_selMap;
            scAdvMapShowName(task, 0, m_name->m_name1, 4, 0x22, false);
        }
        scAdvMapResetSelMap(m_selMap);
        next = 1;
        isEnd = true;
        if (m_result != NULL) {
            m_result->m_count1 = m_cursor1 + m_scroll1;
        }
        break;
    case 3:
        scAdvMapResetSelMap(m_selMap);
        next = 1;
        isEnd = true;
        break;
    }
    if (isEnd) {
        m_name->exit();
        m_name = NULL;
    }
    return next;
}

int scAdvMap::sel2PNameProc() {
    int next = m_step;
    bool isEnd = false;
    if (m_name == NULL) {
        muAdvNameTaskParam param = { 0, 0, 0, 1 };
        param.m_pad2 = m_selMap->m_pad2;
        m_name = muAdvNameTask::create(&param);
        m_name->m_scroll[1] = m_scroll2;
        m_name->m_cursor[1] = m_cursor2;
    }
    switch (m_name->m_result[1]) {
    case 2:
        m_cursor2 = m_name->m_cursor[1];
        m_scroll2 = m_name->m_scroll[1];
        m_result->m_count2 = m_cursor2;
        m_selMap->m_unk5D0 = m_cursor2;
        m_selMap->m_count2 = m_name->m_scroll[1];
        if (m_cursor2 == 0 && m_scroll2 == 0) {
            scAdvMapShowName(m_selMap, 1, "PLAYER 2", 5, 0x23, true);
        } else {
            muAdvSelmapTask* task = m_selMap;
            scAdvMapShowName(task, 1, m_name->m_name2, 5, 0x23, false);
        }
        scAdvMapResetSelMap(m_selMap);
        next = 1;
        isEnd = true;
        if (m_result != NULL) {
            m_result->m_count2 = m_cursor2 + m_scroll2;
            m_result->m_pad2 = m_selMap->m_pad2;
            m_result->m_has2P = true;
        }
        break;
    case 3: {
        // The second player left.
        muAdvSelmapTask* task = m_selMap;
        task->m_result = 0;
        task->m_has2P = false;
        task->resetJoinFrame();
        scAdvMapResetSelMap(m_selMap);
        next = 1;
        isEnd = true;
        break;
    }
    }
    if (isEnd) {
        m_name->exit();
        m_name = NULL;
    }
    return next;
}

// Shows the window of the fighter that joined the team, then looks for the next one.
int scAdvMap::comerProc() {
    int next = m_step;
    bool isEnd = false;
    if (m_comer == NULL) {
        m_comer = muAdvComerTask::create();
        m_comer->setFighter(m_comerKind);
    }
    if (m_comer->m_status == 5) {
        isEnd = true;
    }
    if (isEnd) {
        m_comer = NULL;
        m_comerKind = scAdvMapGetNextComer();
        if (m_comerKind == 0x3D) {
            muAdvSelmapTask* task = m_selMap;
            if (task->m_unk5E6) {
                task->m_wait = 2;
            }
            next = 1;
            task->m_unk5E6 = false;
        } else {
            next = 0;
        }
    }
    return next;
}
