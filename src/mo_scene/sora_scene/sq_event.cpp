#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_corps.h>
#include <sq/sq_event.h>
#include <sq/sq_lib.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gf/gf_boot_task.h>
#include <sc/sc_sel_event.h>
#include <ut/ut_relocate.h>
#include <sq/sq_global.h>

// HYPOTHESIS: the settings of a fighter for one level (0xE bytes; the Classic mode has the same ones).
struct EventFighterLevel {
    u8 m_cpuRank;                   // 0x0
    u8 _1;
    u16 m_attackReaction;           // 0x2 in percent
    u16 m_damageReaction;           // 0x4 in percent
    u8 m_cpuType;                   // 0x6
    u8 m_colorNo;                   // 0x7
    u8 m_stockCount;                // 0x8
    u8 _9;
    u16 m_hitPointMax;              // 0xA (0: no stamina)
    u16 m_startDamage;              // 0xC
};

// HYPOTHESIS: a fighter of an event (0x38 bytes), read from the table of the event.
struct EventFighterEntry {
    u8 m_kind;                      // 0x0
    u8 m_flag;                      // 0x1 1: metal, 2: invisible
    u8 _2[2];
    float m_scale;                  // 0x4
    u8 m_teamNo;                    // 0x8
    bool m_isNoVoice;               // 0x9
    s8 m_startPointIdx;             // 0xA
    u8 _B;
    EventFighterLevel m_levels[3];  // 0xC easy, normal, hard
};
static_assert(sizeof(EventFighterEntry) == 0x38, "Class is wrong size!");

// HYPOTHESIS: an event of the table; the names follow the settings of the match that setupEvent makes from them.
struct EventEntry {
    s32 m_type;                     // 0x00 0: a normal match, 1 and 2: against a corps (9 or 38 fighters)
    s32 m_unk4;
    u8 m_gameRule;                  // 0x08
    u8 _9[3];
    s32 m_timeLimit;                // 0x0C in seconds
    bool m_0x1_1 : 1;                 // 0x10 (the bits have the names of the bits of gmMeleeInitData that they set)
    bool m_0x1_0 : 1;
    bool m_0x2_7 : 1;
    u8 : 5;
    u8 _11[3];
    float m_damageRatio;            // 0x14
    bool m_0x3_1 : 1;                 // 0x18
    u8 : 7;
    bool m_isTeams;                 // 0x19
    bool m_isTeamAttack : 1;          // 0x1A
    u8 : 7;
    s8 m_itemFrequency;             // 0x1B
    u8 _1C[2];
    u16 m_stageKind;                // 0x1E
    u8 m_subStageKind;              // 0x20
    u8 m_count : 3;                 // 0x21 how many of the fighters the players choose or see in the menu
    u8 : 5;
    u8 _22[0x16];
    float m_gameSpeed;              // 0x38
    float m_cameraShakeScale;       // 0x3C
    bool m_0x7_1 : 1;                 // 0x40
    u8 : 7;
    u8 _41[3];
    u32 m_stageParam;               // 0x44 for stGetStageParameter (the music)
    s16 m_globalOffenseRatio;       // 0x48
    s16 m_globalDefenseRatio;       // 0x4A
    u8 _4C[4];
    EventFighterEntry m_fighters[4]; // 0x50 (an event against a corps has more)
};

void gmInitGlobalModeMelee(gmGlobalModeMelee* mode);
extern "C" gmItSwitch* fn_80055EF4(int eventNo, int numPlayers); // gmGetItemSwitchData of an event

extern s8 lbl_1_data_8000[0x34];
extern s8 lbl_1_data_8034[0x34];
// HYPOTHESIS: the names of the variables.
static int s_numPlayers;            // of the event
static EventEntry* lbl_1_bss_1A64[0x29];
static EventEntry* lbl_1_bss_1B08[0x15];

static u8* lbl_1_bss_1B5C;
static u32 lbl_1_bss_1B60[2];

namespace {
void setupData(u8* data, u32 size);
}

sqEvent* sqEvent::create() {
    sqEvent* sequence = new (Heaps::GlobalMode) sqEvent("sqEvent");
    if (lbl_1_bss_1B5C == 0) {
        gfBootTask::PreLoadDataBuffer buffer = gfBootTask::getPreLoadDataBuffer(2);
        u8* data = buffer.addr;
        u32 size = buffer.size;
        lbl_1_bss_1B5C = data;
        lbl_1_bss_1B60[0] = size;
        setupData(data, size);
    }
    return sequence;
}


void sqEvent::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        unk8 = 0xa;
    } else {
        unk8 = 0;
        g_GameGlobal->initSelCharData();
        unk18 = g_gfApplication->unk110[0] != 0;
    }
}

void sqEvent::exit() { }

void sqEvent::checkEventSetting(int eventNo, int level, int playerCount, scEventFighters* fighters) {
    EventEntry* entry;
    if (playerCount == 1) {
        entry = lbl_1_bss_1A64[lbl_1_data_8000[eventNo]];
    } else {
        entry = lbl_1_bss_1B08[lbl_1_data_8034[eventNo]];
    }
    fighters->m_unk00 = entry->m_type;
    fighters->m_unk04 = entry->m_stageKind;
    fighters->m_unk06 = entry->m_subStageKind;
    fighters->m_count = entry->m_count;
    for (int i = 0; i < 4; i++) {
        if (i < entry->m_count) {
            fighters->m_fighters[i].m_kind = entry->m_fighters[i].m_kind;
            fighters->m_fighters[i].m_costume = entry->m_fighters[i].m_levels[level].m_colorNo;
        } else {
            fighters->m_fighters[i].m_kind = 0x3E;
            fighters->m_fighters[i].m_costume = 0;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_32C3C {
class gfSceneManager;


extern "C" {
void* getInstance__14gfSceneManagerFv();
void* searchScene__14gfSceneManagerFPCc(gfSceneManager*, const char*);
void setNextScene__14gfSceneManagerFv(gfSceneManager*, const char*, int);
void setNextSequence__14gfSceneManagerFv(gfSceneManager*, const char*, int);
void* __dynamic_cast(void*, long, const void*, const void*, long);

void fn_1_33B24(void*);
void fn_1_33C08(void*);
void fn_1_33EDC();
void fn_1_3422C();
void fn_1_3D2D8();
int gmGetMenuDecisionPad__Fv();
void gmAddSingleTimeAll__FUlUl(unsigned int, int);
char* getCharaAppFlag__10GameGlobalFv(void*);
char* getInfoAppFlag__10GameGlobalFv(void*);
int fn_80055888(int, int);

extern char lbl_1_data_8000[];
extern char __RTTI__10scSelEvent[];
extern char __RTTI__7gfScene[];
extern char* g_GameGlobal;
extern char* g_gfApplication;
}

extern "C" void fn_1_32C3C(char* self) {
    const char* str = lbl_1_data_8000;
    gfSceneManager* mgr = (gfSceneManager*)getInstance__14gfSceneManagerFv();
    char* p;
    int count;
    unsigned char a;
    unsigned char b;
    int cont = 1;

    while (cont) {
        cont = 0;
        switch (*(unsigned int*)(self + 8)) {
        default:
            *(int*)(self + 8) = 0;
        case 0:
            g_gfApplication[0x110] = 0;
            *(int*)(self + 0x14) = 0;
            *(int*)(self + 8) = 1;
            *(int*)(self + 0xc) = 3;
            self[0x10] = 13;
            cont = 1;
            break;

        case 1:
            setNextScene__14gfSceneManagerFv(
                mgr, str + 0x70, *(unsigned char*)(self + 0x10));
            *(int*)(self + 8) = 2;
            break;

        case 2:
            cont = 1;
            *(int*)(self + 8) = *(int*)(self + 0xc);
            break;

        case 3: {
            setNextScene__14gfSceneManagerFv(
                mgr, str + 0x80, *(int*)(self + 0x14));
            char* p = *(char**)(g_GameGlobal + 0x10);
            int n = gmGetMenuDecisionPad__Fv();
            p[4] = 11;
            p[0] = n + 1;
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            *(int*)(scene + 0x394) = n;
            *(int*)(self + 8) = 4;
            break;
        }

        case 4:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 1:
                if (reinterpret_cast<sqEvent*>(self)->setupEvent() == true) {
                    *(int*)(self + 8) = 1;
                    *(int*)(self + 0xc) = 5;
                    self[0x10] = 13;
                } else {
                    fn_1_33C08(self);
                    *(int*)(self + 8) = 1;
                    *(int*)(self + 0xc) = 7;
                    self[0x10] = 0;
                }
                break;
            case 0:
                *(int*)(self + 8) = 11;
                break;
            }
            cont = 1;
            *(int*)(self + 0x24) = gmGetMenuDecisionPad__Fv();
            break;

        case 5: {
            fn_1_3D2D8();
            p = *(char**)(g_GameGlobal + 0x10);
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            count = *(int*)(scene + 0x368);
            a = *(int*)(scene + 0x36c);
            if (count == 2)
                b = *(int*)(scene + 0x370);
            setNextScene__14gfSceneManagerFv(mgr, str + 0x8c, 0);
            p[4] = 11;
            p[0] = a + 1;
            p[8] = 1;
            p[0xbf] = a + 1;
            if (count == 2)
                p[0x11b] = b + 1;
            else
                p[0x11b] = 0;
            *(int*)(self + 8) = 6;
            break;
        }

        case 6: {
            char* p;
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            p = *(char**)(g_GameGlobal + 0x10);
            switch (*(int*)((char*)mgr + 0x284)) {
            case 0:
                *(int*)(self + 0x14) = 1;
                *(int*)(self + 8) = 3;
                break;
            case 1:
                fn_1_33B24(self);
                fn_1_33C08(self);
                *(int*)(self + 8) = 1;
                *(int*)(self + 0xc) = 7;
                self[0x10] = 0;
                {
                    char* dst = scene;
                    for (int i = 0; i < *(int*)(scene + 0x368); i++) {
                        int n = *(unsigned char*)(p + 0xd0);
                        if (n == 0x78)
                            n = -1;
                        *(int*)(dst + 0x374) = n;
                        p += 0x5c;
                        dst += 4;
                    }
                }
                break;
            }
            cont = 1;
            break;
        }

        case 7:
            g_gfApplication[0x110] = self[0x18];
            setNextScene__14gfSceneManagerFv(mgr, str + 0xa0, 0);
            *(int*)(self + 8) = 8;
            break;

        case 8: {
            g_gfApplication[0x110] = 0;
            fn_1_3422C();
            gmAddSingleTimeAll__FUlUl(
                *(unsigned int*)(*(char**)(g_GameGlobal + 0x18) + 0x1384) / 60,
                s_numPlayers);
            unsigned int flag;
            if (!(*(int*)(getCharaAppFlag__10GameGlobalFv(g_GameGlobal) + 4) & 4) &&
                fn_80055888(1, 0) >= 20 &&
                ((*(unsigned int*)(getInfoAppFlag__10GameGlobalFv(g_GameGlobal) + 0x10) >> 26) & 1) == 1) {
                *(int*)(getCharaAppFlag__10GameGlobalFv(g_GameGlobal) + 4) |= 2;
                flag = 1;
            } else {
                flag = 0;
            }
            if (flag == 1)
                fn_1_33EDC();
            cont = 1;
            *(int*)(self + 8) = 9;
            break;
        }

        case 9:
            setNextSequence__14gfSceneManagerFv(mgr, str + 0xa8, 10);
            break;

        case 10: {
            *(int*)(*(char**)(g_GameGlobal + 0x1c) + 0x24) =
                *(int*)(self + 0x24);
            *(int*)(self + 0x14) = 1;
            *(int*)(self + 8) = 1;
            *(int*)(self + 0xc) = 3;
            self[0x10] = 13;
            unsigned char f = g_gfApplication[0xcc];
            unsigned int high = (f >> 7) & 1;
            unsigned int low = (f >> 6) & 1;
            if (!high && !low)
                g_gfApplication[0xcc] = f | 0xc0;
            cont = 1;
            break;
        }

        case 11:
            g_gfApplication[0x110] = self[0x18];
            setNextSequence__14gfSceneManagerFv(mgr, str + 0xb8, 8);
            *(int*)(self + 8) = 12;
            break;
        }
    }
}
}

// Sets up the match of the chosen event. Returns true when the player has to choose the fighter.
bool sqEvent::setupEvent() {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmGlobalCorps* corps;
    bool isSelChar = false;
    u32 stageParam = 0;
    scSelEvent* scene;
    EventEntry* entry;
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = 7;
    for (int i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_startPointIdx = -1;
    }
    scene = static_cast<scSelEvent*>(gfSceneManager::getInstance()->m_prevScene);
    m_eventNo = scene->m_setting.m_eventNo;
    m_level = scene->m_setting.m_level;
    s_numPlayers = scene->m_setting.m_playerCount;
    scEventFighters fighters = scene->m_fighters;
    // The events of two players have the upper bit set.
    mode->m_meleeInitData.m_event = s_numPlayers == 1 ? static_cast<u8>(m_eventNo) : static_cast<u8>(m_eventNo + 0x80);
    if (s_numPlayers == 1) {
        entry = lbl_1_bss_1A64[lbl_1_data_8000[m_eventNo]];
    } else {
        entry = lbl_1_bss_1B08[lbl_1_data_8034[m_eventNo]];
    }
    switch (entry->m_type) {
    case 0:
    case 1:
    case 2: {
        mode->m_meleeInitData.m_gameRule = entry->m_gameRule;
        mode->m_meleeInitData.m_timeLimitFrames = entry->m_timeLimit * 60;
        mode->m_meleeInitData.m_0x1_1 = entry->m_0x1_1;
        mode->m_meleeInitData.m_0x1_0 = entry->m_0x1_0;
        mode->m_meleeInitData.m_0x2_7 = entry->m_0x2_7;
        mode->m_meleeInitData.m_damageRatio = entry->m_damageRatio;
        mode->m_meleeInitData.m_hideDamageGauge = entry->m_0x3_1;
        mode->m_meleeInitData.m_isTeams = entry->m_isTeams;
        mode->m_meleeInitData.m_isTeamAttack = entry->m_isTeamAttack;
        mode->m_meleeInitData.m_suicideScoreMultiplier = -1;
        mode->m_meleeInitData.m_stageKind = entry->m_stageKind;
        mode->m_meleeInitData.m_subStageKind = entry->m_subStageKind;
        mode->m_meleeInitData.m_numPlayers = entry->m_count;
        mode->m_meleeInitData.m_gameSpeed = entry->m_gameSpeed;
        mode->m_meleeInitData.m_cameraShakeScale = entry->m_cameraShakeScale;
        mode->m_meleeInitData.m_0x7_1 = entry->m_0x7_1;
        mode->m_meleeInitData.m_level = m_level;
        stageParam = entry->m_stageParam;
        mode->m_meleeInitData.m_globalOffenseRatio = entry->m_globalOffenseRatio;
        mode->m_meleeInitData.m_globalDefenseRatio = entry->m_globalDefenseRatio;
        switch (mode->m_meleeInitData.m_gameRule) {
        case 0:
        default:
            mode->m_meleeInitData.m_scoreDisplay = false;
            break;
        case 1:
            mode->m_meleeInitData.m_scoreDisplay = true;
            break;
        case 2:
            mode->m_meleeInitData.m_scoreDisplay = true;
            break;
        }
        mode->m_meleeInitData.m_0x3_2 = false;
        mode->m_meleeInitData.m_itemFrequency = entry->m_itemFrequency;
        gmItSwitch* items = fn_80055EF4(m_eventNo, s_numPlayers);
        mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
        mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
        mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
        switch (entry->m_type) {
        case 0:
            mode->m_meleeInitData.m_corpsKind = 0;
            mode->m_meleeInitData.m_numPlayers = 0;
            for (int i = 0; i < 4; i++) {
                int kind = fighters.m_fighters[i].m_kind;
                int color = entry->m_fighters[i].m_levels[m_level].m_colorNo;
                int colorFileNo = sqGetColorFileNo(kind, color);
                mode->m_playersInitData[i].m_characterKind = kind;
                mode->m_playersInitData[i].m_isMetal = entry->m_fighters[i].m_flag == 1;
                mode->m_playersInitData[i].m_isSpycloak = entry->m_fighters[i].m_flag == 2;
                mode->m_playersInitData[i].m_scale = entry->m_fighters[i].m_scale;
                mode->m_playersInitData[i].m_teamNo = entry->m_fighters[i].m_teamNo;
                mode->m_playersInitData[i].m_isNoVoice = entry->m_fighters[i].m_isNoVoice;
                mode->m_playersInitData[i].m_startPointIdx = entry->m_fighters[i].m_startPointIdx;
                mode->m_playersInitData[i].m_cpuRank = entry->m_fighters[i].m_levels[m_level].m_cpuRank;
                mode->m_playersInitData[i].m_attackReactionMul = entry->m_fighters[i].m_levels[m_level].m_attackReaction / 100.0f;
                mode->m_playersInitData[i].m_damageReactionMul = entry->m_fighters[i].m_levels[m_level].m_damageReaction / 100.0f;
                mode->m_playersInitData[i].m_cpuType = entry->m_fighters[i].m_levels[m_level].m_cpuType;
                mode->m_playersInitData[i].m_colorFileNo = colorFileNo;
                mode->m_playersInitData[i].m_colorNo = color;
                mode->m_playersInitData[i].m_stockCount = entry->m_fighters[i].m_levels[m_level].m_stockCount;
                mode->m_playersInitData[i].m_hitPointMax = entry->m_fighters[i].m_levels[m_level].m_hitPointMax;
                mode->m_playersInitData[i].m_startDamage = entry->m_fighters[i].m_levels[m_level].m_startDamage;
                if (mode->m_playersInitData[i].m_hitPointMax != 0) {
                    mode->m_playersInitData[i].m_isStamina = true;
                    mode->m_meleeInitData.m_isStamina = true;
                }
                if (i < s_numPlayers) {
                    mode->m_playersInitData[i].m_state = 0;
                    isSelChar = mode->m_playersInitData[i].m_characterKind == 0x3E;
                    mode->m_meleeInitData.m_numPlayers++;
                } else if (mode->m_playersInitData[i].m_characterKind == 0x3E) {
                    mode->m_playersInitData[i].m_state = 3;
                } else {
                    mode->m_playersInitData[i].m_state = 1;
                    mode->m_meleeInitData.m_numPlayers++;
                }
            }
            break;
        case 1:
        case 2: {
            mode->m_meleeInitData.m_corpsKind = 4;
            corps = sqGetCorps(g_GameGlobal);
            corps->_0 = s_numPlayers;
            corps->_1 = 2;
            corps->m_isAllStarList = 1;
            corps->m_flag5_7 = false;
            corps->m_flag5_6 = false;
            corps->_6[0] = 0;
            // BYTES: the original clears the two unknown bytes at 0x08 with one halfword store.
            *reinterpret_cast<u16*>(&corps->_6[2]) = 0;
            corps->m_figureCount = 0;
            corps->m_heartMask = 0;
            int num;
            int numCorps = 0;
            switch (entry->m_type) {
            case 1:
                num = 9;
                break;
            case 2:
                num = 38;
                break;
            }
            gmPlayerCorpsInitData* member = corps->m_playersInitData;
            for (int i = 0; i < num; i++) {
                int kind;
                if (i < entry->m_count) {
                    kind = fighters.m_fighters[i].m_kind;
                } else {
                    kind = sqGetPatchCHKind(static_cast<gmCharacterKind>(entry->m_fighters[i].m_kind));
                }
                if (i < s_numPlayers) {
                    int color = entry->m_fighters[i].m_levels[m_level].m_colorNo;
                    int colorFileNo = sqGetColorFileNo(kind, color);
                    mode->m_playersInitData[i].m_characterKind = kind;
                    mode->m_playersInitData[i].m_state = 0;
                    mode->m_playersInitData[i].m_scale = entry->m_fighters[i].m_scale;
                    mode->m_playersInitData[i].m_teamNo = entry->m_fighters[i].m_teamNo;
                    mode->m_playersInitData[i].m_isNoVoice = entry->m_fighters[i].m_isNoVoice;
                    mode->m_playersInitData[i].m_startPointIdx = entry->m_fighters[i].m_startPointIdx;
                    mode->m_playersInitData[i].m_cpuRank = entry->m_fighters[i].m_levels[m_level].m_cpuRank;
                    mode->m_playersInitData[i].m_attackReactionMul = entry->m_fighters[i].m_levels[m_level].m_attackReaction / 100.0f;
                    mode->m_playersInitData[i].m_damageReactionMul = entry->m_fighters[i].m_levels[m_level].m_damageReaction / 100.0f;
                    mode->m_playersInitData[i].m_cpuType = entry->m_fighters[i].m_levels[m_level].m_cpuType;
                    mode->m_playersInitData[i].m_colorFileNo = colorFileNo;
                    mode->m_playersInitData[i].m_colorNo = color;
                    mode->m_playersInitData[i].m_stockCount = entry->m_fighters[i].m_levels[m_level].m_stockCount;
                    mode->m_playersInitData[i].m_hitPointMax = entry->m_fighters[i].m_levels[m_level].m_hitPointMax;
                    mode->m_playersInitData[i].m_startDamage = entry->m_fighters[i].m_levels[m_level].m_startDamage;
                    if (mode->m_playersInitData[i].m_hitPointMax != 0) {
                        mode->m_playersInitData[i].m_isStamina = true;
                        mode->m_meleeInitData.m_isStamina = true;
                    }
                    isSelChar = mode->m_playersInitData[i].m_characterKind == 0x3E;
                } else if (kind != 0x3E) {
                    member->m_characterKind = kind;
                    numCorps++;
                    member->m_scale = entry->m_fighters[i].m_scale;
                    member->m_costumeId = entry->m_fighters[i].m_levels[m_level].m_colorNo;
                    member->m_stockCount = entry->m_fighters[i].m_levels[m_level].m_stockCount;
                    member->m_cpuType = entry->m_fighters[i].m_levels[m_level].m_cpuType;
                    member->m_cpuRank = entry->m_fighters[i].m_levels[m_level].m_cpuRank;
                    member->m_attackReactionMul = entry->m_fighters[i].m_levels[m_level].m_attackReaction / 100.0f;
                    member->m_damageReactionMul = entry->m_fighters[i].m_levels[m_level].m_damageReaction / 100.0f;
                    member->_1[0] = 0;
                    member++;
                }
            }
            corps->m_numFightersToBeat = numCorps;
            corps->m_numFightersInCurrentStage = numCorps;
            corps->m_remainingFightersToBeat = numCorps;
            break;
        }
        }
        break;
    }
    }
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    for (int i = 0; i < s_numPlayers; i++) {
        int controllerNo = scene->m_setting.m_pad[i] + 1;
        mode->m_playersInitData[i].m_controllerNo = controllerNo;
        selChar->m_playersInitData[i].m_controllerNo = controllerNo;
        int name = 0x78;
        if (scene->m_setting.m_name[i] != -1) {
            name = scene->m_setting.m_name[i];
        }
        mode->m_playersInitData[i].m_nameIndex = name;
        selChar->m_playersInitData[i].m_nameIndex = name;
        if (mode->m_playersInitData[i].m_nameIndex != 0x78) {
            g_GameGlobal->getNameUTF16(mode->m_playersInitData[i].m_nameIndex, mode->m_playersInitData[i].m_name);
        }
    }
    fn_1_3D2D8();
    // The computer fighters on the side of the players get a name tag.
    for (int i = 0; i < 4; i++) {
        if (mode->m_meleeInitData.m_isTeams == true && mode->m_playersInitData[i].m_state == 1
            && (u8)mode->m_playersInitData[i].m_teamNo == 0) {
            mode->m_playersInitData[i].m_0x1C_5 = true;
        } else {
            mode->m_playersInitData[i].m_0x1C_5 = false;
        }
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, stageParam);
    return isSelChar;
}

// TODO: clean up, give variables real names
namespace jj_33B24 {
extern "C" {
struct Global { char pad[8]; char* dest; char pad2[4]; char* src; };
extern Global* g_GameGlobal;
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void getNameUTF16__10GameGlobalFiPw(Global*, int, void*);
void fn_1_33B24() {
    char* s;
    char* d;
    char* data;
    int i = 0;
    d = g_GameGlobal->dest;
    s = g_GameGlobal->src;
    data = d + 0xa4;
    for (; i < s_numPlayers; s += 0x5c, d += 0x5c, data += 0x5c, ++i) {
        if (*(u8*)(s + 0xb9) == 0) {
            u8 kind = *(u8*)(s + 0xb8);
            u8 costume = *(u8*)(s + 0xbd);
            int character = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
            int color = character == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(character, costume);
            *(u8*)(d + 0x99) = 0;
            *(u8*)(d + 0x98) = kind;
            *(u8*)(d + 0xa3) = 0;
            *(u8*)(d + 0x9d) = color;
            *(u8*)(d + 0x9e) = costume;
            u8 stage = *(u8*)(s + 0xd0);
            *(u8*)(d + 0xb0) = stage;
            if (stage != 0x78)
                getNameUTF16__10GameGlobalFiPw(g_GameGlobal, stage, data);
            else
                *(u16*)(d + 0xa4) = 0;
            *(u8*)(d + 0x9f) = *(u8*)(s + 0xbf);
            *(u8*)(d + 0x9a) = i;
        }
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_3422C {
struct SceneData {
    unsigned char pad0[0x250];
    int value;
    int pad254;
    int total;
    unsigned char pad25C[0x4FC - 0x25C];
    int extra;
    unsigned char pad500[0x1378 - 0x500];
    unsigned char mode;
};

struct GameGlobal {
    unsigned char pad0[0x18];
    SceneData* data;
};

extern "C" {
extern GameGlobal* g_GameGlobal;

int gmCountMeleeCoin__Fii(int, int);
void fn_80051440(int);

void fn_1_3422C() {
    SceneData* data = g_GameGlobal->data;
    int type = 2;
    int value = data->value;

    if (s_numPlayers == 2) {
        type = 3;
        value += data->extra;
    }

    if (data->mode == 7) {
        type = 0;
        if (s_numPlayers == 2) {
            type = 1;
        }
    }

    int amount = gmCountMeleeCoin__Fii(type, value);
    if (amount < 1) {
        amount = 1;
    }

    data->total += amount;
    fn_80051440(data->total);
}
}
}

namespace {
// Looks up the event tables (one per stage, and the two player ones) in the loaded event data file.
void setupData(u8* data, u32 size) {
    utRelocate relocate(data, size);
    const char* names[41] = {
        "eventStage1Tbl",
        "eventStage2Tbl",
        "eventStage4Tbl",
        "eventStage5Tbl",
        "eventStage7Tbl",
        "eventStage9Tbl",
        "eventStage10Tbl",
        "eventStage12Tbl",
        "eventStage13Tbl",
        "eventStage14Tbl",
        "eventStage15Tbl",
        "eventStage17Tbl",
        "eventStage19Tbl",
        "eventStage20Tbl",
        "eventStage21Tbl",
        "eventStage22Tbl",
        "eventStage23Tbl",
        "eventStage25Tbl",
        "eventStage26Tbl",
        "eventStage27Tbl",
        "eventStage28Tbl",
        "eventStage29Tbl",
        "eventStage32Tbl",
        "eventStage33Tbl",
        "eventStage34Tbl",
        "eventStage35Tbl",
        "eventStage36Tbl",
        "eventStage37Tbl",
        "eventStage38Tbl",
        "eventStage39Tbl",
        "eventStage40Tbl",
        "eventStage42Tbl",
        "eventStage43Tbl",
        "eventStage44Tbl",
        "eventStage45Tbl",
        "eventStage46Tbl",
        "eventStage47Tbl",
        "eventStage48Tbl",
        "eventStage49Tbl",
        "eventStage50Tbl",
        "eventStage51Tbl"
    };
    const char* names2p[21] = {
        "eventStage1Tbl_2p",
        "eventStage5Tbl_2p",
        "eventStage8Tbl_2p",
        "eventStage12Tbl_2p",
        "eventStage13Tbl_2p",
        "eventStage22Tbl_2p",
        "eventStage25Tbl_2p",
        "eventStage27Tbl_2p",
        "eventStage28Tbl_2p",
        "eventStage30Tbl_2p",
        "eventStage31Tbl_2p",
        "eventStage32Tbl_2p",
        "eventStage36Tbl_2p",
        "eventStage39Tbl_2p",
        "eventStage40Tbl_2p",
        "eventStage41Tbl_2p",
        "eventStage45Tbl_2p",
        "eventStage46Tbl_2p",
        "eventStage48Tbl_2p",
        "eventStage50Tbl_2p",
        "eventStage51Tbl_2p"
    };
    for (int i = 0; i < 41; i++) {
        lbl_1_bss_1A64[i] = static_cast<EventEntry*>(relocate.getPublicAddress(names[i]));
    }
    for (int i = 0; i < 21; i++) {
        lbl_1_bss_1B08[i] = static_cast<EventEntry*>(relocate.getPublicAddress(names2p[i]));
    }
}
}

#include <gm/gm_global_corps.h>
#include <sq/sq_lib.h>
#include <mu/menu.h>

extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int kind);

// sqEvent::setupFighterColor (sora_scene.map): moves the players' colors off the ones the event fighters use, recolors
// the corps fighters the same way, and gives every player without a start point the first free one.
extern "C" void fn_1_33C08(void* self) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    // BYTES: the whole byte at 0x08 of the melee init data (play mode bit and event id) is compared with 20.
    if (reinterpret_cast<u8*>(&melee->m_meleeInitData)[8] != 20) {
        for (int i = s_numPlayers; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 1) {
                // BYTES: the color numbers are read as unsigned bytes here (lbz without extsb).
                int color = sqGetPatchInfoColor(static_cast<gmCharacterKind>(melee->m_playersInitData[i].m_characterKind),
                                                static_cast<u8>(melee->m_playersInitData[i].m_colorNo), i);
                if (color != static_cast<u8>(melee->m_playersInitData[i].m_colorNo)) {
                    melee->m_playersInitData[i].m_colorNo = color;
                    int selKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(melee->m_playersInitData[i].m_characterKind);
                    melee->m_playersInitData[i].m_colorFileNo =
                        selKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selKind, color);
                }
            }
        }
    }
    if (melee->m_meleeInitData.m_corpsKind == 4) {
        gmGlobalCorps* corps = g_GameGlobal->m_corps;
        gmPlayerCorpsInitData* fighter = corps->m_playersInitData;
        for (int i = 0; i < corps->m_numFightersToBeat; fighter++, i++) {
            fighter->m_costumeId = sqGetPatchInfoColor(static_cast<gmCharacterKind>(fighter->m_characterKind), fighter->m_costumeId, -1);
        }
    }
    int i;
    u32 usedPoints = 0;
    for (i = s_numPlayers; i < 4; i++) {
        s8 point = melee->m_playersInitData[i].m_startPointIdx;
        if (point >= 0) {
            usedPoints |= 1 << point;
        }
    }
    for (i = s_numPlayers; i < 4; i++) {
        if (melee->m_playersInitData[i].m_startPointIdx < 0) {
            for (int point = 0; point < 4; point++) {
                u32 bit = 1 << point;
                if (!(usedPoints & bit)) {
                    melee->m_playersInitData[i].m_startPointIdx = point;
                    usedPoints |= bit;
                    break;
                }
            }
        }
    }
}

#include <gm/gm_result_info.h>
#include <gm/gm_set_rule.h>

// sq_event.cpp's setupChallenger (sora_scene.map): in a two-player event the challenger is the player with the best
// rank; on a tie the second rank byte decides. The chosen player's init data becomes the challenger's.
extern "C" void fn_1_33EDC() {
    gmGlobalModeMelee* melee = sqGetModeMelee(g_GameGlobal);
    gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
    int challenger = 0;
    if (s_numPlayers == 2) {
        int bestRank = -1;
        int bestSecond = -1;
        challenger = -1;
        for (int i = 0; i < 2; i++) {
            if (melee->m_playersInitData[i].m_state == 0) {
                if (bestRank == -1 || bestRank > result->m_playersResultInfo[i].m_rank) {
                    bestRank = result->m_playersResultInfo[i].m_rank;
                }
                // HYPOTHESIS: the second value is compared against the rank, not against itself (the compare reuses
                // the rank byte).
                if (bestSecond == -1 || bestSecond > result->m_playersResultInfo[i].m_rank) {
                    bestSecond = result->m_playersResultInfo[i].m_unkF;
                }
            }
        }
        int tied = 0;
        for (int i = 0; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 0 && bestRank == result->m_playersResultInfo[i].m_rank) {
                challenger = i;
                tied++;
            }
        }
        if (tied >= 2) {
            for (int i = 0; i < 4; i++) {
                if (melee->m_playersInitData[i].m_state == 0 && bestSecond == result->m_playersResultInfo[i].m_unkF) {
                    challenger = i;
                    break;
                }
            }
        }
    }
    *g_GameGlobal->unkC = melee->m_playersInitData[challenger];
    sqGetSetRule(g_GameGlobal)->m_ctrlNamePlayerNo = (u8)melee->m_playersInitData[challenger].m_controllerNo - 1;
}
