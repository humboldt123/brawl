#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#define SQ_ADVENTURE_IMPL
#include <types.h>

#include <sq/sq_bitset.h>

#include <ad/ad_keep_manager.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mu/mu_adv_selchr_c.h>
#include <sq/sq_adv_list.h>
#include <sq/sq_adventure.h>
#include <sr/sr_common.h>
#include <sq/sq_global.h>

sqAdventure* sqAdventure::create() {
    return new (Heaps::GlobalMode) sqAdventure("sqAdventure");
}

void srReportLessRelease(const char* format, ...) {
}

void srReportLessMastar(const char* format, ...) {
}

// HYPOTHESIS: command records contain an opcode and either an integer or a pointer.
extern const struct {
    s32 unk0;
    union {
        s32 unk4;
        const s32* unk4p;
    };
} lbl_1_rodata_1378[];

s32 sqAdventure::getStartStepId(s32 index) {
    if (index < 0 || index > 33) {
        return 0;
    }
    bool found = false;
    for (s32 i = 0; ; ++i) {
        if (found) {
            if (lbl_1_rodata_1378[i].unk0 == 0 ||
                lbl_1_rodata_1378[i].unk0 == 1 ||
                lbl_1_rodata_1378[i].unk0 == 3 ||
                lbl_1_rodata_1378[i].unk0 == 4 ||
                lbl_1_rodata_1378[i].unk0 == 27) {
                return *lbl_1_rodata_1378[i].unk4p;
            }
        } else if (lbl_1_rodata_1378[i].unk0 == 22) {
            if (index == lbl_1_rodata_1378[i].unk4 - 1) {
                found = true;
            }
        }
    }
}

extern const u8 lbl_1_rodata_D70[];
extern int lbl_1_bss_1A48[];
extern u32 lbl_1_data_7F20;

void sqAdventure::start() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    int* work = lbl_1_bss_1A48;
    advData->unk60C = 0;
    for (int i = 0; i < 35; i++) {
        for (int j = 0; j < 40; j++) {
            advData->unk6F8[i][j].unk0 = 0;
        }
    }
    for (int i = 0; i < 0x20; i++) {
        advData->m_globalFlags[i] = 0;
    }
    for (int i = 0; i < 0x28; i++) {
        advData->_6D0[i] = 0;
    }
    adKeepManager::getInstance()->resetGlobalFlag();
    advData->_618 = 0;
    advData->unk4916 = 0;
    {
        gmAdvData* advData = g_GameGlobal->m_advData;
        advData->m_charList.m_num = 0;
        advData->m_charList.m_index = 0;
        for (int i = 0; i < 3; i++) {
            advData->m_charList._2[i] = -1;
        }
        for (int i = 0; i < 2; i++) {
            g_GameGlobal->m_advData->_4922[i] = -1;
        }
        for (int i = 0; i < 0x27; i++) {
            ((s8*)advData->m_charList.m_kinds)[i] = -1;
        }
        g_GameGlobal->m_advData->unk5FA = 0;
        g_GameGlobal->m_advData->_5FB = 0;
        for (int i = 0; i < 99; i++) {
            gmAdvData::Slot& slot = sqGetAdvData(g_GameGlobal)->m_slots[i];
            slot.m_id = -1;
            slot.m_value = 0xFF;
        }
        advData->unk606_6 = 0;
        advData->unk606_5 = 1;
        advData->_607[0] |= 0x30;
    }
    unk8 = 0;
    unkC = 0;
    advData->m_saveRequest = 0;
    advData->unk624 = -1;
    unk21 = 5;
    unk22 = 0xFF;
    advData->m_mapFlags = 0x20;
    advData->m_flags.m_unk2 = 0;
    advData->unk606_7 = 0;
    int pad = gmGetMenuDecisionPad();
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[0].m_padNo = pad;
    }
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
    }
    work[1] = 0;
    unk18 = -1;
    unk10 = 0;
    work[3] = -1;
    work[4] = -1;
    for (int i = 0; i < 34; i++) {
        advData->m_levels[i].m_hidden = 0;
        advData->m_levels[i].m_kind = 0;
        advData->m_levels[i].m_value = -1;
    }
    advData->m_levels[0].m_kind = 1;
    advData->_607[3] = 0;
    advData->_607[2] = 0;
    advData->_607[1] = 0;
    setTeamMember(0);
    {
        gmAdvData* advData = g_GameGlobal->m_advData;
        std::fill_n((u32*)&advData->unk48A0, 2, lbl_1_data_7F20);
        for (u32 i = 0; i < 51; i++) {
            if (advData->unk4898[i]) {
                u32 slot;
                if ((int)i < 0 || (int)i > 0x2B) {
                    slot = 0x23;
                } else {
                    slot = lbl_1_rodata_D70[i];
                }
                advData->unk48A0[slot] = true;
            }
        }
    }
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_state = 3;
    }
    g_GameGlobal->m_advData->m_globalFlags[9] |= 0x4000;
    g_GameGlobal->m_advData->m_globalFlags[9] |= 0x8000;
    g_GameGlobal->m_advData->m_globalFlags[31] &= ~0x200;
}

void sqAdventure::exit() {
    if (unk24 != NULL) {
        delete unk24;
        unk24 = NULL;
    }
    if (unk28 != NULL) {
        delete unk28;
        unk28 = NULL;
    }
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_0x5a_4 = false;
}

extern int lbl_1_bss_1A4C;

// What a step of the adventure that starts a stage points to.
// HYPOTHESIS: the names follow how restartStcok uses the fields.
struct sqAdventureStage {
    u32 m_stageId;              // 0x0
    u8 m_stockCount;            // 0x4 the stocks besides the fighters of the list
    u8 m_easyStockCount;        // 0x5 more stocks on the lower difficulty levels
};

// Adds a stock without a fighter to the end of the list.
static inline void sqAddAdvStock() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if ((s8)advData->unk5FA < 98) {
        advData->m_slots[(s8)advData->unk5FA].m_id = 1;
        advData->m_slots[(s8)advData->unk5FA].m_value = 0xFF;
        advData->unk5FA++;
    }
}

// The difficulty level after the continues, which make it easier by up to five levels.
static inline u8 sqGetAdvDifficulty() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    int level = advData->m_difficultyLevel - advData->unk4916;
    if (level < advData->m_difficultyLevel - 5) {
        level = advData->m_difficultyLevel - 5;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    return level;
}

// The stage of a step.
static inline const sqAdventureStage* sqGetAdvStage(int step) {
    return reinterpret_cast<const sqAdventureStage*>(lbl_1_rodata_1378[step].unk4p);
}

// Whether the place of the map was cleared before (HYPOTHESIS: the kinds 3 and 4 of a place).
static inline bool sqIsAdvStageCleared() {
    int stage = lbl_1_bss_1A4C;
    if (stage > 33) {
        stage = 33;
    }
    return static_cast<u32>(g_GameGlobal->m_advData->m_levels[stage].m_kind - 3) <= 1;
}

// Sets the parts of the adventure that only some stages have: the rival that joins as an opponent, the character
// to rescue and the fighters that wait on a stage.
// HYPOTHESIS: the roles of _2B6 and _4922 follow the characters that are written to them.
void sqAdventure::setAdventureConditionSpecial() {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmAdvData* advData = sqGetAdvData(g_GameGlobal);
    advData->_2B6[0] = -1;
    u32 stageId = sqGetAdvStage(unk10)->m_stageId;
    if ((stageId == 0x10010100 || stageId == 0x10010200) && !advData->m_flags.m_unk2) {
        u8 kind = advData->unk2B9[1];
        if (!sqIsAdvStageCleared()) {
            if (stageId == 0x10010100) {
                if (mode->m_playersInitData[0].m_characterKind == 2) {
                    kind = 5;
                } else {
                    kind = 2;
                }
            } else if (stageId == 0x10010200) {
                kind = mode->m_playersInitData[0].m_characterKind == 0 ? 0x19 : 0;
            }
            sqAddAdvStock();
        } else if (advData->unk2B4 <= 1) {
            kind = advData->unk2B9[0];
        }
        advData->_2B6[0] = kind;
        const u8 cpuRanks[15] = { 90, 90, 90, 80, 80, 80, 70, 70, 70, 60, 60, 60, 50, 50, 50 };
        const u16 glowAttacks[15] = { 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12 };
        const u16 glowDefenses[15] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
        const float attackReactionMuls[15] = { 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f };
        const float damageReactionMuls[15] = { 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f };
        u8 difficulty = sqGetAdvDifficulty();
        mode->m_playersInitData[1].m_cpuType = 0;
        mode->m_playersInitData[1].m_cpuRank = cpuRanks[difficulty];
        mode->m_playersInitData[1].m_glowAttack = glowAttacks[difficulty];
        mode->m_playersInitData[1].m_glowDefense = glowDefenses[difficulty];
        mode->m_playersInitData[1].m_attackReactionMul = attackReactionMuls[difficulty];
        mode->m_playersInitData[1].m_damageReactionMul = damageReactionMuls[difficulty];
    }
    advData->_2B6[1] = -1;
    if (sqGetAdvStage(unk10)->m_stageId == 0x01000100) {
        if (!sqIsAdvStageCleared()) {
            if (mode->m_playersInitData[0].m_characterKind == 0) {
                advData->_2B6[1] = 6;
            } else {
                advData->_2B6[1] = 0;
            }
        } else if ((advData->_607[0] >> 2) & 1) {
            advData->_2B6[1] = 6;
        } else {
            advData->_2B6[1] = 0;
        }
    }
    if (sqGetAdvStage(unk10)->m_stageId == 0x1F010100) {
        if (!sqIsAdvStageCleared()) {
            if (mode->m_playersInitData[0].m_characterKind == 0x24) {
                advData->_2B6[1] = 0x18;
            } else {
                advData->_2B6[1] = 0x24;
            }
        } else if (advData->_607[0] & 1) {
            advData->_2B6[1] = 0x24;
        } else {
            advData->_2B6[1] = 0x18;
        }
    }
    if (sqGetAdvStage(unk10)->m_stageId == 0x16000300 || sqGetAdvStage(unk10)->m_stageId == 0x16010100) {
        if (!sqIsAdvStageCleared()) {
            advData->unk4898.set(33);
        }
    }
    advData->_4922[0] = -1;
    advData->_4922[1] = -1;
    if (sqGetAdvStage(unk10)->m_stageId == 0x16010100 && sqIsAdvStageCleared()) {
        for (int i = 0; i < advData->m_charList.m_num; i++) {
            int kind = advData->m_charList.m_kinds[i];
            if (kind == 0x1F || kind == 0x21 || kind == 0x1D) {
                advData->_4922[0] = 2;
            }
        }
    }
    if (sqGetAdvStage(unk10)->m_stageId == 0x1C010100) {
        advData->_4922[0] = 3;
        advData->_4922[1] = 3;
    }
}

extern int lbl_1_bss_1A50[4];

// The character number of the character selection for a fighter, and the colour file of one of its costumes.
class muMenu {
public:
    // BYTES: the symbol takes three integers, the callers give one.
    static int exchangeGmCharacterKind2MuSelchkind(int kind);
    static int exchangeMuSelchkind2GmCharacterKind(int selchKind);
    static int getFighterColorFileNo(int selchKind, int costume);
};

void gmInitMeleeDataDefault(gmMeleeInitData* melee);
extern "C" void fn_800515E8();
extern "C" void fn_80051680();
extern "C" gmItSwitch* fn_80056064(u32 challenger);
extern "C" void fn_8010F960(u16 stageKind, u8* subStageKind, u32* stageData, u32 stageParam);

// Sets up the fight against one of the three hidden challengers, which take turns: the first player against the
// challenger as a CPU on its stage.
void sqAdventure::setAdventureMeleeCondition() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = g_GameGlobal->m_advData;
    gmPlayerInitData* player;
    gmGlobalModeMelee* cur;
    int chara = mode->m_playersInitData[0].m_characterKind;
    gmInitMeleeDataDefault(&mode->m_meleeInitData);
    mode->m_meleeInitData.m_gameMode = 0;
    mode->m_meleeInitData.m_gameRule = 1;
    mode->m_meleeInitData.m_0x1_1 = false;
    mode->m_meleeInitData.m_0x1_0 = false;
    mode->m_meleeInitData.m_0x2_7 = false;
    mode->m_meleeInitData.m_0x2_1 = false;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_0x5a_4 = true;
    mode->m_meleeInitData.m_0x3_2 = false;
    mode->m_meleeInitData.m_scoreDisplay = true;
    mode->m_meleeInitData.m_0x10 = 0x78;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    mode->m_meleeInitData.m_suicideScoreMultiplier = -1;
    mode->m_meleeInitData.m_gameSpeed = 1.0f;
    mode->m_meleeInitData.m_numPlayers = 2;
    player = mode->m_playersInitData;
    cur = mode;
    for (int i = 0; i < 7; i++, player++, cur = (gmGlobalModeMelee*)((u8*)cur + sizeof(gmPlayerInitData))) {
        gmInitPlayerDataDefault(player, i);
        cur->m_playersInitData[0].m_characterKind = 0;
        cur->m_playersInitData[0].m_state = 3;
        cur->m_playersInitData[0].m_teamNo = 0;
        cur->m_playersInitData[0].m_colorFileNo = 0;
        cur->m_playersInitData[0].m_colorNo = 0;
        cur->m_playersInitData[0].m_0x9 = 0;
        cur->m_playersInitData[0].m_startPointIdx = i;
        cur->m_playersInitData[0].m_playerId = i;
        cur->m_playersInitData[0].m_stockCount = 1;
    }
    mode->m_playersInitData[0].m_characterKind = chara;
    mode->m_playersInitData[0].m_state = 0;
    u8 costume0 = mode->m_playersInitData[0].m_colorFileNo;
    int selchKind0 = muMenu::exchangeGmCharacterKind2MuSelchkind(mode->m_playersInitData[0].m_characterKind);
    int color0 = selchKind0 == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind0, costume0);
    mode->m_playersInitData[0].m_colorFileNo = color0;
    mode->m_playersInitData[0].m_colorNo = color0;
    mode->m_playersInitData[0].m_nameIndex = advData->m_nameIndex;
    if (mode->m_playersInitData[0].m_nameIndex != 0x78) {
        g_GameGlobal->getNameUTF16(mode->m_playersInitData[0].m_nameIndex, mode->m_playersInitData[0].m_name);
    }
    gmAdvData::PadInfo noPad;
    gmAdvData::PadInfo info;
    gmAdvData::PadInfo pad;
    if (g_GameGlobal->m_advData) {
        info = g_GameGlobal->m_advData->m_padInfo[0];
    } else {
        noPad.m_flag.m_isSet = false;
        noPad.m_padNo = -1;
        info = noPad;
    }
    pad = info;
    mode->m_playersInitData[0].m_controllerNo = pad.m_padNo + 1;
    u32 stageParam = 0;
    gmItSwitch* itSwitch = NULL;
    switch (lbl_1_bss_1A50[0]) {
    case 0:
        mode->m_meleeInitData.m_stageKind = 0x9;
        stageParam = 0x2741;
        mode->m_playersInitData[1].m_characterKind = 0x28;
        itSwitch = fn_80056064(0xC);
        break;
    case 1:
        mode->m_meleeInitData.m_stageKind = 0x14;
        stageParam = 0x276F;
        mode->m_playersInitData[1].m_characterKind = 0x27;
        itSwitch = fn_80056064(0xB);
        break;
    case 2:
        mode->m_meleeInitData.m_stageKind = 0x13;
        stageParam = 0x2767;
        mode->m_playersInitData[1].m_characterKind = 0x29;
        itSwitch = fn_80056064(0xD);
        break;
    }
    mode->m_playersInitData[1].m_state = 1;
    u8 costume1 = mode->m_playersInitData[1].m_colorFileNo;
    int selchKind1 = muMenu::exchangeGmCharacterKind2MuSelchkind(mode->m_playersInitData[1].m_characterKind);
    int color1 = selchKind1 == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind1, costume1);
    mode->m_playersInitData[1].m_colorFileNo = color1;
    mode->m_playersInitData[1].m_colorNo = color1;
    mode->m_playersInitData[1].m_nameIndex = 0x78;
    mode->m_playersInitData[1].m_controllerNo = 0;
    u8 cpuRanks[] = { 0x5A, 0x55, 0x4E, 0x46, 0x41 };
    u8 lost = (u8)(&advData->_607[1])[lbl_1_bss_1A50[0] % 3] % 5;
    mode->m_playersInitData[1].m_cpuType = 0;
    mode->m_playersInitData[1].m_cpuRank = cpuRanks[lost];
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = itSwitch->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = itSwitch->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = itSwitch->m_assist.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 2;
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, stageParam);
    fn_800515E8();
    fn_80051680();
}

// Takes the fighters over from the character selection into the list the adventure takes turns with.
void sqAdventure::setSelChar() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (unk24->m_count == 0) {
        return;
    }
    advData->m_charList.m_num = 0;
    advData->m_charList.m_index = 0;
    for (int i = 0; i < 3; i++) {
        advData->m_charList._2[i] = -1;
    }
    for (int i = 0; i < 2; i++) {
        sqGetAdvData(g_GameGlobal)->_4922[i] = -1;
    }
    for (int i = 0; i < 0x27; i++) {
        ((s8*)advData->m_charList.m_kinds)[i] = -1;
    }
    sqGetAdvData(g_GameGlobal)->unk5FA = 0;
    sqGetAdvData(g_GameGlobal)->_5FB = 0;
    for (int i = 0; i < 99; i++) {
        gmAdvData::Slot& slot = sqGetAdvData(g_GameGlobal)->m_slots[i];
        slot.m_id = -1;
        slot.m_value = 0xFF;
    }
    advData->unk606_6 = 0;
    advData->unk606_5 = 1;
    advData->_607[0] |= 0x30;
    int kind;
    if (unk24->m_kind[0] == 0x1B) {
        gmAdvData* advData = sqGetAdvData(g_GameGlobal);
        if (advData->unk4898[0x1D]) {
            kind = 0x1D;
        } else if (advData->unk4898[0x21]) {
            kind = 0x21;
        } else {
            kind = 0x1F;
        }
    } else {
        kind = muMenu::exchangeMuSelchkind2GmCharacterKind(unk24->m_kind[0]);
    }
    {
        gmAdvData* advData = sqGetAdvData(g_GameGlobal);
        gmAdvData::CharList* list = &advData->m_charList;
        u8 num = list->m_num;
        list->m_kinds[num] = kind;
        list->m_num = num + 1;
        advData->m_slots[(s8)advData->unk5FA].m_id = 0;
        advData->m_slots[(s8)advData->unk5FA].m_value = kind;
        advData->unk5FA++;
        advData->_5FB++;
    }
    if (unk24->m_kind2 != 0x28) {
        if (unk24->m_kind2 == 0x1B) {
            gmAdvData* advData = sqGetAdvData(g_GameGlobal);
            if (advData->unk4898[0x1D]) {
                kind = 0x1D;
            } else if (advData->unk4898[0x21]) {
                kind = 0x21;
            } else {
                kind = 0x1F;
            }
        } else {
            kind = muMenu::exchangeMuSelchkind2GmCharacterKind(unk24->m_kind2);
        }
        if (unk24->m_kind[0] != unk24->m_kind2) {
            gmAdvData* advData = sqGetAdvData(g_GameGlobal);
            gmAdvData::CharList* list = &advData->m_charList;
            u8 num = list->m_num;
            list->m_kinds[num] = kind;
            list->m_num = num + 1;
            advData->m_slots[(s8)advData->unk5FA].m_id = 0;
            advData->m_slots[(s8)advData->unk5FA].m_value = kind;
            advData->unk5FA++;
            advData->_5FB++;
        }
        advData->unk606_7 = 1;
    } else {
        advData->unk606_7 = 0;
    }
    for (int i = 1; i < unk24->m_count; i++) {
        if (unk24->m_kind[i] == 0x1B) {
            gmAdvData* advData = sqGetAdvData(g_GameGlobal);
            if (advData->unk4898[0x1D]) {
                kind = 0x1D;
            } else if (advData->unk4898[0x21]) {
                kind = 0x21;
            } else {
                kind = 0x1F;
            }
        } else {
            kind = muMenu::exchangeMuSelchkind2GmCharacterKind(unk24->m_kind[i]);
        }
        gmAdvData* advData = sqGetAdvData(g_GameGlobal);
        gmAdvData::CharList* list = &advData->m_charList;
        u8 num = list->m_num;
        list->m_kinds[num] = kind;
        list->m_num = num + 1;
        advData->m_slots[(s8)advData->unk5FA].m_id = 0;
        advData->m_slots[(s8)advData->unk5FA].m_value = kind;
        advData->unk5FA++;
        advData->_5FB++;
    }
}

// HYPOTHESIS: the teams of the mode: a member is the fighter (low byte) and its team (high byte); 0x8000 takes the
// fighter out, 0x4000 clears every team and 0xFFFF ends a step.
// Fills the stocks again: the fighters of the list, then the stocks of the stage.
void sqAdventure::restartStcok() {
    gmAdvData::CharList* list = &sqGetAdvData(g_GameGlobal)->m_charList;
    list->m_index = 0;
    sqGetAdvData(g_GameGlobal)->unk5FA = 0;
    sqGetAdvData(g_GameGlobal)->_5FB = 0;
    for (int i = 0; i < 99; i++) {
        gmAdvData::Slot& slot = sqGetAdvData(g_GameGlobal)->m_slots[i];
        slot.m_id = -1;
        slot.m_value = 0xFF;
    }
    int num = list->m_num;
    list->m_num = 0;
    for (int i = 0; i < num; i++) {
        sqAddAdvFighter(list->m_kinds[i]);
    }
    if (!sqIsAdvStageCleared()) {
        int stockCount = sqGetAdvStage(unk10)->m_stockCount;
        for (int i = 0; i < stockCount; i++) {
            sqAddAdvStock();
        }
        if (sqGetAdvDifficulty() <= 8) {
            stockCount = sqGetAdvStage(unk10)->m_easyStockCount;
            for (int i = 0; i < stockCount; i++) {
                sqAddAdvStock();
            }
        }
    } else {
        // The stage was cleared before.
        int stockCount = 4;
        if (lbl_1_bss_1A4C + 1 == 11) {
            stockCount = 2;
        }
        if (sqGetAdvStage(unk10)->m_stageId == 0x10020100) {
            stockCount = 4;
        }
        stockCount -= list->m_num;
        for (int i = 0; i < stockCount; i++) {
            sqAddAdvStock();
        }
    }
}

extern const u16 lbl_1_rodata_2098[];

void sqAdventure::setTeamMember(int step) {
    if (step >= 31) {
        step = 30;
    }
    gmAdvData* advData = sqGetAdvData(g_GameGlobal);
    advData->unk4898.reset();
    advData->unk48F8.reset();
    for (int team = 0; team < 10; team++) {
        advData->unk48A8[team].reset();
    }
    if (step != 0) {
        const u16* member = lbl_1_rodata_2098;
        int count = 0;
        while (count < step) {
            u16 id = *member;
            if (id == 0xFFFF) {
                count++;
                if (count == 1) {
                    for (int i = 0; i < 2; i++) {
                        int out = i == 0 ? 0x800E : 0x800F;
                        if ((advData->_607[0] >> 1) & 1) {
                            out = 0x800D;
                        }
                        u8 chara = out;
                        for (u32 team = 0; team < 10; team++) {
                            advData->unk48A8[team].reset(chara);
                            if (!advData->unk48A8[team].any()) {
                                advData->unk48F8.reset(team);
                            }
                        }
                        advData->unk4898.reset(chara);
                    }
                }
            } else if (id == 0x4000) {
                for (int team = 0; team < 10; team++) {
                    advData->unk48A8[team].reset();
                }
                advData->unk48F8.reset();
                advData->unk4898.reset();
            } else if (id & 0x8000) {
                u8 chara = id;
                for (u32 team = 0; team < 10; team++) {
                    advData->unk48A8[team].reset(chara);
                    if (!advData->unk48A8[team].any()) {
                        advData->unk48F8.reset(team);
                    }
                }
                advData->unk4898.reset(chara);
            } else {
                u8 chara = id;
                for (int i = 0; i < 10; i++) {
                    advData->unk48A8[i].reset(chara);
                }
                advData->unk48A8[(u8)(id >> 8)].set(chara);
                advData->unk4898.set(chara);
                advData->unk48F8.set((u8)(id >> 8));
            }
            member++;
        }
    }
    setFigureTeamMember();
    setHideTeamMember();
}

void sqAdventure::setFigureTeamMember() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    u8 charas[] = { 0x2B, 0x03, 0x04, 0x1B, 0x19, 0x15, 0x25, 0x01, 0x13, 0x1F, 0x21, 0x1D, 0x08, 0x1A, 0x07, 0x14, 0x1C, 0x0A, 0x00, 0x0D, 0x0E, 0x0F, 0x18, 0x02, 0x05, 0x24, 0x26, 0x10, 0x2A, 0x17, 0x16 };
    u16 flags[] = { 0x3E0, 0x1, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x8, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x3D1, 0x3AC };
    int num = 1;
    if (advData->m_levels[28].m_kind >= 3) {
        num = 19;
    }
    if (advData->m_levels[29].m_kind >= 3) {
        num = 31;
    }
    for (int i = 0; i < num; i++) {
        if ((g_GameGlobal->m_advData->m_globalFlags[flags[i] / 32u] >> (flags[i] % 32u)) & 1) {
            const u16& member = charas[i];
            u8 chara = member;
            for (int j = 0; j < 10; j++) {
                advData->unk48A8[j].reset(chara);
            }
            u16 id = member;
            advData->unk48A8[(u8)(id >> 8)].set(chara);
            advData->unk4898.set(chara);
            advData->unk48F8.set((u8)(id >> 8));
        }
    }
}

void sqAdventure::setHideTeamMember() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    u8 charas[] = { 0x28, 0x27, 0x29 };
    u16 flags[] = { 0x3E2, 0x3E4, 0x3E6 };
    for (int i = 0; i < 3; i++) {
        if ((g_GameGlobal->m_advData->m_globalFlags[flags[i] / 32u] >> (flags[i] % 32u)) & 1) {
            const u16& member = charas[i];
            u8 chara = member;
            for (int j = 0; j < 10; j++) {
                advData->unk48A8[j].reset(chara);
            }
            u16 id = member;
            advData->unk48A8[(u8)(id >> 8)].set(chara);
            advData->unk4898.set(chara);
            advData->unk48F8.set((u8)(id >> 8));
        }
    }
}

void sqAdventure::calculateClearPercent() {
    float percent = 0.0f;
    s32 clearNum;
    s32 totalNum;
    s32 stepId;
    u32 i = 0;
    for (; i < 34; ++i) {
        stepId = getStartStepId(i);
        percent += adKeepManager::getInstance()->setMapPointClearPercent(i, stepId, &clearNum, &totalNum);
    }
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (g_GameGlobal->m_advData->m_globalFlags[31] & 1) {
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 2) & 1)) {
            if (advData->m_levels[8].m_kind == 4) {
                advData->m_levels[8].m_kind = 3;
            }
        }
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 6) & 1)) {
            if (advData->m_levels[13].m_kind == 4) {
                advData->m_levels[13].m_kind = 3;
            }
        }
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 4) & 1)) {
            if (advData->m_levels[17].m_kind == 4) {
                advData->m_levels[17].m_kind = 3;
            }
        }
    }
    advData = g_GameGlobal->m_advData;
    if ((advData->m_globalFlags[29] >> 12) & 1) {
        percent += 1.0f;
    }
    u32 flags = advData->m_globalFlags[31];
    if ((flags >> 2) & 1) {
        percent += 1.0f;
    }
    if ((flags >> 4) & 1) {
        percent += 1.0f;
    }
    if ((flags >> 6) & 1) {
        percent += 1.0f;
    }
    advData->m_unk2A8 = percent;
}

// TODO: clean up, give variables real names
namespace jj_305DC {
// The result scene as this function fills it (scAdvResult; its members are private).
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void call(s32);
};
struct Self {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c[4];
    Obj o20;
    u8 pad24[0x10];
    Obj o34;
    u8 pad38[0x10];
    Obj o48;
};
// resultInit of the map: hands the items, the coins and the scores of the stage to the result scene.
extern "C" void fn_1_305DC(void* unused, Self* self) {
    gmAdvData* advData = g_GameGlobal->m_advData;
    adKeepManager::getInstance()->useStageClearInTiming();
    for (u32 idx = 0; idx < adKeepManager::getInstance()->getAdGotRareItemNum(); idx++) {
        u32 j;
        u8 n;
        s32 d;
        adKeepRareItem* e = adKeepManager::getInstance()->getAdGotRareItem(idx);
        if (e->unk0 == 0x17) {
            j = 0;
            n = e->unk8;
            d = e->unk4;
            for (; j < n; j++) {
                self->o20.call(d);
            }
        }
        if (e->unk0 == 0x33) {
            j = 0;
            n = e->unk8;
            d = e->unk4;
            for (; j < n; j++) {
                self->o34.call(d);
            }
        }
        if (e->unk0 == 0xB) {
            j = 0;
            n = e->unk8;
            s32 d2 = e->unk4;
            for (; j < n; j++) {
                self->o48.call(d2);
            }
        }
    }
    self->f10 = advData->m_stageCoin;
    self->f14 = advData->unk4910;
    self->f18 = advData->unk60C;
}
}

// TODO: clean up, give variables real names
namespace jj_326E0 {

extern "C" {
unsigned int* getInfoAppFlag__10GameGlobalFv(void*);
unsigned int* getStageAppFlag__10GameGlobalFv(void*);
unsigned int* getMovieAppFlag__10GameGlobalFv(void*);
void gmSetChKindUseEnable__F15gmCharacterKind(int);
void gmSetBGMIDUseEnable__FUl(int);
void gmSetRecSealRareBit__FUc(int);
void setClearGetterOpen__Fi(int);
}

struct IdList {
    unsigned char bytes[14];
};
extern IdList lbl_1_rodata_22C8;

extern "C" void fn_1_326E0()
{
    char* adventure = (char*)g_GameGlobal->m_advData;
    unsigned int* menu = getInfoAppFlag__10GameGlobalFv(g_GameGlobal);
    char* record = (char*)g_GameGlobal->m_record;
    unsigned int* flags = (unsigned int*)(record + 0x7F4);
    unsigned int* other = getStageAppFlag__10GameGlobalFv(g_GameGlobal);

    for (unsigned int i = 0; i < 0x33; ++i) {
        if ((*(std::bitset<0x33>*)(adventure + 0x4898))[i]) {
            flags[2 + i / 32] |= 1U << (i % 32);
        }
    }

    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1)
        flags[4] |= 0x80000000;

    bool complete = true;
    for (int i = 0; i < 34; ++i) {
        if (*(int*)(adventure + 8) != 4) {
            complete = false;
            break;
        }
        adventure += 0x14;
    }
    if (complete)
        flags[4] |= 0x40000000;

    IdList ids = lbl_1_rodata_22C8;

    for (int i = 0; i < 14; ++i) {
        int id = ids.bytes[i];
        unsigned int* bits = (unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC);
        if (bits[(unsigned int)id / 32] & (1 << (id % 32)))
            gmSetChKindUseEnable__F15gmCharacterKind(id);
    }

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 31)
        setClearGetterOpen__Fi(0x42);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC) & 0x400)
        setClearGetterOpen__Fi(0x75);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC) & 0x800)
        setClearGetterOpen__Fi(0x35);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x20)
        setClearGetterOpen__Fi(0x39);

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 31)
        menu[4] |= 0x04000000;
    if ((*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 30) & 1)
        menu[5] |= 0x00400000;

    bool all = true;
    for (int i = 0; i <= 0x73; ++i) {
        unsigned int* bits = getMovieAppFlag__10GameGlobalFv(g_GameGlobal);
        if (!(bits[i / 32] & (1 << (i % 32)))) {
            all = false;
            break;
        }
    }
    if (all)
        menu[6] |= 0x100;

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x100)
        *other |= 4;
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x800)
        *other |= 0x40;

    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1) {
        gmSetBGMIDUseEnable__FUl(0x2713);
        gmSetBGMIDUseEnable__FUl(0x2822);
        gmSetBGMIDUseEnable__FUl(0x2825);
        gmSetBGMIDUseEnable__FUl(0x282C);
        gmSetBGMIDUseEnable__FUl(0x282D);
    }

    if ((unsigned int)(*(int*)((char*)g_GameGlobal->m_advData + 0xF4) - 3) <= 1)
        gmSetRecSealRareBit__FUc(8);
    if ((unsigned int)(*(int*)((char*)g_GameGlobal->m_advData + 0x248) - 3) <= 1)
        gmSetRecSealRareBit__FUc(0x10);
    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1)
        gmSetRecSealRareBit__FUc(0x20);
}
}

