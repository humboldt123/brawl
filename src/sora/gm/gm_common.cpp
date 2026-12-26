#define GM_RESULT_INFO_GAME_RULE_BYTE // MATCH-ONLY: see gm_result_info.h
#include <types.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <string.h>
#include <stdio.h>
#include <it/it_create.h>
#include <mt/mt_prng.h>
#include <gm/gm_global_corps.h>
#include <gf/gf_scene.h>
#include <gf/gf_file_io_handle.h>

// ---- gmlib 0x8004F294-0x80050BB0 ----

// HYPOTHESIS: a movie record is its hidden-movie id and its file name.
struct gmMovieData {
    u8 m_hideId;
    const char* m_name;
};

// HYPOTHESIS: one record per hidden character: hidden kind, character kind, interface kind and menu kind.
struct gmHideCharaData {
    u8 m_hideKind;
    u8 m_charaKind;
    u8 m_ifKind;
    u8 m_menuKind;
};

extern const char* lbl_8059CA80;
extern const char* lbl_8059CA88[2];

// HYPOTHESIS: the background music that is tied to a stage: its id and the stage that has to be unlocked for it.
struct gmStageBgmData {
    u32 m_bgmId;
    srStageKind m_stageKind;
};

// The fighters that have to be unlocked, in the order of their hidden kind.
const gmHideCharaData lbl_80406968[14] = {
    { 0x00, 0x0B, 0x0A, 0x00 }, { 0x01, 0x13, 0x1D, 0x01 }, { 0x02, 0x09, 0x08, 0x02 }, { 0x03, 0x15, 0x0F, 0x03 },
    { 0x04, 0x0A, 0x09, 0x04 }, { 0x05, 0x24, 0x1C, 0x05 }, { 0x06, 0x2A, 0x1A, 0x06 }, { 0x07, 0x26, 0x19, 0x07 },
    { 0x08, 0x16, 0x10, 0x08 }, { 0x09, 0x14, 0x1E, 0x09 }, { 0x0A, 0x2B, 0x22, 0x0A }, { 0x0B, 0x27, 0x1F, 0x0B },
    { 0x0C, 0x28, 0x20, 0x0C }, { 0x0D, 0x29, 0x21, 0x0D },
};

// The computer level that belongs to each menu level.
u32 lbl_8042B858[9] = { 0, 15, 21, 31, 42, 48, 60, 75, 100 };

// The file name part of every fighter.
const char* lbl_8042B990[63] = {
    "Mario", "Donkey", "Link", "Samus", "SZerosuit", "Yoshi",
    "Kirby", "Fox", "Pikachu", "Luigi", "Captain", "Ness",
    "Koopa", "Peach", "Zelda", "Sheik", "Iceclimber", "Popo",
    "Nana", "Marth", "GameWatch", "Falco", "Ganon", "Wario",
    "Metaknight", "Pit", "Pikmin", "Lucas", "Diddy", "PokeLizardon",
    "Lizardon", "PokeZenigame", "Zenigame", "PokeFushigisou", "Fushigisou", "Dedede",
    "Lucario", "Ike", "Robot", "Purin", "ToonLink", "Wolf",
    "Snake", "Sonic", "GKoopa", "WarioMan", "ZakoRed", "ZakoBlue",
    "ZakoYellow", "ZakoGreen", "MarioD", "BossPackun", "Rayquaza", "PorkyStatue",
    "Porky", "HeadRobo", "Ridley", "Duon", "MetaRidley", "Taboo",
    "MasterHand", "CrazyHand", "None",
};

// The file name part of every stage.
const char* lbl_8042BC18[68] = {
    "Battle", "BattleField", "Final", "Dolpic", "Mansion", "MarioPast",
    "Kart", "Donkey", "Jungle", "Pirates", "Zelda2", "Norfair",
    "Orpheon", "Crayon", "Halberd", "TestHalberd_00", "TestHalberd_01", "TestHalberd_02",
    "Karby2", "Starfox", "Stadium", "Tengan", "Fzero", "Ice",
    "Gw", "Emblem", "TestEmblem_00", "TestEmblem_01", "Madein", "Earth",
    "Palutena", "Famicom", "Newpork", "Village", "Metalgear", "Greenhill",
    "Pictchat", "Plankton", "ConfigTest", "Viewer", "Result", "DxShrine",
    "DxYorster", "DxGarden", "DxOnett", "DxGreens", "DxPStadium", "DxRCruise",
    "DxCorneria", "DxBigBlue", "DxZebes", "Oldin", "Homerun", "Edit",
    "Heal", "OnlineTraining", "TargetBreak", "CharaRoll", "General", "Adventure",
    "Adventure0", "Adventure2", "AdvMeleeTest", "AdvMelee", "BattleS", "BattleFieldS",
    "Max", NULL,
};

// HYPOTHESIS: not used by any function; four bytes per record.
u8 lbl_8042BD28[26][4] = {
    { 6, 2, 5, 4 }, { 5, 2, 3, 4 }, { 4, 1, 2, 3 }, { 4, 1, 2, 3 }, { 6, 3, 2, 4 },
    { 4, 1, 2, 0 }, { 5, 1, 2, 0 }, { 4, 3, 2, 0 }, { 5, 0, 3, 4 }, { 5, 1, 0, 2 }, { 4, 1, 2, 3 },
    { 4, 0, 2, 3 }, { 5, 0, 3, 4 }, { 4, 1, 2, 3 }, { 4, 3, 0, 1 }, { 5, 1, 2, 3 }, { 5, 0, 4, 3 },
    { 6, 1, 2, 0 }, { 5, 1, 2, 3 }, { 5, 1, 2, 3 }, { 4, 1, 2, 3 }, { 5, 1, 2, 0 }, { 5, 1, 2, 3 },
    { 5, 1, 2, 3 }, { 4, 1, 2, 3 }, { 5, 1, 2, 3 },
};

// The movies: five without a hidden-movie id, then the scenes of the adventure mode in story order.
const gmMovieData lbl_804069A0[121] = {
    { 0x74, "HowtoPlay" }, { 0x74, "2006_E3" }, { 0x74, "Conference" }, { 0x74, "SnakeMovie" }, { 0x74, "SonicMovie" },
    { 0x00, "01-00" }, { 0x01, "01-01M" }, { 0x02, "01-01K" }, { 0x03, "02-00" }, { 0x04, "03-00" },
    { 0x05, "03-01" }, { 0x06, "03-02P" }, { 0x07, "03-02Z" }, { 0x08, "04-00" }, { 0x09, "04-01" },
    { 0x0A, "04-02" }, { 0x0B, "04-03" }, { 0x0C, "05-00P" }, { 0x0D, "05-00Z" }, { 0x0E, "05-01P" },
    { 0x0F, "05-01Z" }, { 0x10, "06-00" }, { 0x11, "06-01" }, { 0x12, "07-00" }, { 0x13, "08-00" },
    { 0x14, "08-01" }, { 0x15, "08-02" }, { 0x16, "09-00" }, { 0x17, "09-01" }, { 0x18, "09-02" },
    { 0x19, "09-03" }, { 0x1A, "10-00" }, { 0x1B, "10-01" }, { 0x1C, "10-02" }, { 0x1D, "10-03" },
    { 0x1E, "11-00P" }, { 0x1F, "11-00Z" }, { 0x20, "12-00" }, { 0x21, "12-01" }, { 0x22, "12-02" },
    { 0x23, "13-00" }, { 0x24, "14-00" }, { 0x25, "14-01" }, { 0x26, "14-02" }, { 0x27, "15-00P" },
    { 0x28, "15-00Z" }, { 0x29, "16-00P" }, { 0x2A, "16-00Z" }, { 0x2B, "16-01P" }, { 0x2C, "16-01Z" },
    { 0x2D, "16-02M" }, { 0x2E, "16-02L" }, { 0x2F, "16-03" }, { 0x30, "16-04" }, { 0x31, "17-00" },
    { 0x32, "18-00" }, { 0x33, "18-01" }, { 0x34, "18-02" }, { 0x35, "19-00P" }, { 0x36, "19-00Z" },
    { 0x37, "20-00" }, { 0x38, "20-01P" }, { 0x39, "20-01Z" }, { 0x3A, "21-00" }, { 0x3B, "22-00" },
    { 0x3C, "23-00F" }, { 0x3D, "23-00L" }, { 0x3E, "23-01" }, { 0x3F, "24-00" }, { 0x40, "24-01" },
    { 0x41, "24-02" }, { 0x42, "25-00" }, { 0x43, "25-01" }, { 0x44, "26-00" }, { 0x45, "26-01" },
    { 0x46, "27-00" }, { 0x47, "27-01" }, { 0x48, "27-02" }, { 0x49, "28-00" }, { 0x4A, "28-01" },
    { 0x4B, "28-02" }, { 0x4C, "28-03" }, { 0x4D, "29-00" }, { 0x4E, "30-00" }, { 0x4F, "30-01" },
    { 0x50, "31-00" }, { 0x51, "31-01" }, { 0x52, "31-02M" }, { 0x53, "31-02L" }, { 0x54, "31-03" },
    { 0x55, "32-00" }, { 0x56, "33-00" }, { 0x57, "33-01" }, { 0x58, "33-02" }, { 0x59, "33-03" },
    { 0x5A, "34-00" }, { 0x5B, "34-01" }, { 0x5C, "35-00" }, { 0x5D, "35-01" }, { 0x5E, "36-00" },
    { 0x5F, "36-01" }, { 0x60, "37-00" }, { 0x61, "37-01" }, { 0x62, "37-02" }, { 0x63, "37-03" },
    { 0x64, "38-00" }, { 0x65, "39-00" }, { 0x66, "39-01" }, { 0x67, "39-02" }, { 0x68, "40-00" },
    { 0x69, "40-01" }, { 0x6A, "40-02" }, { 0x6B, "41-00" }, { 0x6C, "41-01" }, { 0x6D, "41-02S" },
    { 0x6E, "41-03S" }, { 0x6F, "42-00" }, { 0x70, "43-00" }, { 0x71, "12-00HT" }, { 0x72, "22-00HP" },
    { 0x73, "27-02HW" },
};

// The ids of the songs on the trophy CDs; the last 54 are tied to a condition.
u32 lbl_8042BDC0[102] = {
    0x2717, 0x271B, 0x2721, 0x2723, 0x2728, 0x272E, 0x2733, 0x2744, 0x2745, 0x2747, 0x274D, 0x2754,
    0x275D, 0x2762, 0x2764, 0x276A, 0x276D, 0x277B, 0x2781, 0x2784, 0x2788, 0x278D, 0x278F, 0x2796,
    0x2798, 0x279D, 0x27A5, 0x27A6, 0x27B5, 0x27C0, 0x27CE, 0x27D6, 0x27D9, 0x27DA, 0x27DB, 0x27DC,
    0x27DD, 0x27E1, 0x27EB, 0x27EC, 0x27EF, 0x2802, 0x280D, 0x2811, 0x2817, 0x281A, 0x281C, 0x281D,
    0x2719, 0x27CD, 0x273E, 0x2740, 0x27C4, 0x27D0, 0x2777, 0x2776, 0x27F8, 0x27FB, 0x27FC, 0x27C6,
    0x2804, 0x2808, 0x2818, 0x281B, 0x2716, 0x2722, 0x2735, 0x2737, 0x2739, 0x273C, 0x2748, 0x274F,
    0x2757, 0x2758, 0x275E, 0x2761, 0x276B, 0x276F, 0x2770, 0x277A, 0x277C, 0x278C, 0x278E, 0x27A0,
    0x27C7, 0x27CB, 0x27DE, 0x27E6, 0x27ED, 0x27FD, 0x27FF, 0x280B, 0x2810, 0x2815, 0x26FB, 0x270A,
    0x2707, 0x2713, 0x2825, 0x2822, 0x282C, 0x282D,
};

// The stage that has to be unlocked for the songs 0x30 to 0x3F of lbl_8042BDC0.
srStageKind lbl_8042BF58[16] = {
    Stages::LuigiMansion, Stages::LuigiMansion, Stages::PirateShip, Stages::PirateShip,
    Stages::MarioBros, Stages::MarioBros, Stages::SpearPillar, Stages::SpearPillar,
    Stages::GreenHillZone, Stages::GreenHillZone, Stages::GreenHillZone, Stages::FlatZone2,
    Stages::GreenGreens, Stages::PokemonStadium, Stages::JungleJapes, Stages::BigBlue,
};

gmStageBgmData lbl_8042BF98[31] = {
    { 0x271C, Stages::LuigiMansion }, { 0x2718, Stages::LuigiMansion }, { 0x27CC, Stages::LuigiMansion },
    { 0x272C, Stages::_75m }, { 0x272B, Stages::_75m }, { 0x2731, Stages::_75m },
    { 0x2741, Stages::PirateShip }, { 0x2742, Stages::PirateShip }, { 0x273F, Stages::PirateShip },
    { 0x273D, Stages::PirateShip }, { 0x2773, Stages::SpearPillar }, { 0x2775, Stages::SpearPillar },
    { 0x2774, Stages::SpearPillar }, { 0x2724, Stages::MarioBros }, { 0x27C3, Stages::MarioBros },
    { 0x27CF, Stages::MarioBros }, { 0x27F2, Stages::GreenHillZone }, { 0x27F5, Stages::GreenHillZone },
    { 0x27F3, Stages::GreenHillZone }, { 0x27F4, Stages::GreenHillZone }, { 0x27F7, Stages::GreenHillZone },
    { 0x27F9, Stages::GreenHillZone }, { 0x27FA, Stages::GreenHillZone }, { 0x27FE, Stages::GreenHillZone },
    { 0x27D4, Stages::FlatZone2 }, { 0x280C, Stages::FlatZone2 }, { 0x2801, Stages::JungleJapes },
    { 0x2805, Stages::GreenGreens }, { 0x2807, Stages::PokemonStadium }, { 0x280E, Stages::PokemonStadium },
    { 0x2809, Stages::BigBlue },
};

// The record sections hold bit sets; GameGlobal hands out their words (names from the sora map).
// HYPOTHESIS: the return types are word pointers because the callers index them by 32-bit word.

// The menu's fighter numbering: muMenu::exchangeGmCharacterKindToMuCharKind (mu_menu.cpp). The native callers pass the
// fighter in r3 only (the mangled name says three ints), so this stand-in is declared with one parameter.
// HYPOTHESIS: MATCH-ONLY declaration; the real header declaration is unknown.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);

// Callees that belong to other units / clusters (names from the sora map).
// HYPOTHESIS: parameter and return types come from the call sites only.

// The result of gmCharaFlag::setGlobalCharaData: a class with a copy constructor, so it comes back through a hidden pointer.
struct gmCharaFlagResult : gmCharaFlagWords {
    gmCharaFlagResult() {}
    gmCharaFlagResult(const gmCharaFlagResult& other) {
        m_word0 = other.m_word0;
        m_word1 = other.m_word1;
    }
};
extern "C" gmCharaFlagResult setGlobalCharaData__11gmCharaFlagFv();                                   // gmCharaFlag::setGlobalCharaData

// HYPOTHESIS: gmAppData flag byte 0x28; bit 7 is a one-shot request that gmInitMeleeDataDefault moves into the melee data.
struct gmAppDataFlags {
    char _0[0x28];
    bool m_oneShot28_7 : 1;
    bool m_28_6 : 1;
    bool m_28_5 : 1;
    bool m_28_4 : 1;
    bool m_28_3 : 1;
    bool m_28_2 : 1;
    bool m_28_1 : 1;
    bool m_28_0 : 1;
};

// Bit number to (word, mask) with signed arithmetic, as written in all of the callers.
static inline u32 gmCheckBit(const u32* bits, int bit) {
    return (bits[bit / 32] & (1 << (bit % 32))) != 0;
}

static inline void gmSetBit(u32* bits, int bit) {
    bits[bit / 32] |= 1 << (bit % 32);
}

static inline void gmResetBit(u32* bits, int bit) {
    bits[bit / 32] &= ~(1 << (bit % 32));
}

// Saturating counters of the record. This function sits at 0x8004F258, just in front of this unit's address
// range (it belongs to the preceding translation unit); it is inlined into the total counters below.
// HYPOTHESIS: the name is the map's gmlib::addMaxCheck, parameter roles come from its use.
static inline void addMaxCheck(u32* dst, u32 add, u32 max) {
    bool over = add > max || *dst > max - add;
    u32 result = max;
    if (!over) {
        result = *dst + add;
    }
    *dst = result;
}

// The same saturated sum, returned instead of stored.
static inline u32 addMax(u32 total, u32 add, u32 max) {
    return (add > max || total > max - add) ? max : total + add;
}

// HYPOTHESIS: the largest value of a play count in the record.
#define GM_COUNT_MAX 99999999

const char* getChKindNameString(int kind) {
    return lbl_8042B990[kind];
}

const char* getStageNameString(int kind) {
    return lbl_8042BC18[kind];
}

int gmRetHideMovieID(GmMovieID id) {
    return lbl_804069A0[id].m_hideId;
}

void gmGetMovieFileName(char* buf, GmMovieID id) {
    sprintf(buf, "%s/%s.%s", lbl_8059CA80, lbl_804069A0[id].m_name, lbl_8059CA88[0]);
}

void gmGetMovieFileNameNoPath(char* buf, GmMovieID id) {
    sprintf(buf, "%s", lbl_804069A0[id].m_name);
}

gmCharacterKind gmRetHideKindToCharacterKind(u32 hideKind) {
    for (int i = 0; i < 14; i++) {
        if (hideKind == lbl_80406968[i].m_hideKind) {
            return (gmCharacterKind)lbl_80406968[i].m_charaKind;
        }
    }
    return Character_SelectNone;
}

u32 gmRetIfKindMenukind(int ifKind) {
    for (int i = 0; i < 14; i++) {
        if (ifKind == lbl_80406968[i].m_ifKind) {
            return lbl_80406968[i].m_menuKind;
        }
    }
    return 0x80;
}

bool gmCheckAssistKindUseEnable(int kind) {
    return gmCheckBit(g_GameGlobal->getAssistAppFlag(), kind);
}

void gmInitAssistKindUseEnable() {
    u32* flags = g_GameGlobal->getAssistAppFlag();
    *flags = 0;
}

// The event counters that start out opened: 10 solo events, 8 co-op events.
// HYPOTHESIS: index 0 is the solo list and 1 the co-op list (roles from the event menu).
void gmInitEventOpened() {
    *g_GameGlobal->getGlobalRecordGetOpenedEventDatap(0) = 10;
    *g_GameGlobal->getGlobalRecordGetOpenedEventDatap(1) = 8;
}

// The hidden-fighter table is searched by the menu's fighter number; a fighter that is not in it is always usable (14).
// Every hidden fighter owns three bits in the fighter bit set: 3 * hide + 1 is "usable", + 2 is "has been looked at".
static inline u8 gmGetHideKindFromChKind(gmCharacterKind kind) {
    int muChar = (u8)exchangeGmCharacterKindToMuCharKind__6muMenuFiii((u8)kind);
    for (int i = 0; i < 14; i++) {
        if (muChar == lbl_80406968[i].m_ifKind) {
            return lbl_80406968[i].m_hideKind;
        }
    }
    return 14;
}

bool gmCheckChKindUseEnable(gmCharacterKind kind) {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    u8 hide = gmGetHideKindFromChKind(kind);
    if (hide == 14 || gmCheckBit(bits, hide * 3 + 1)) {
        return true;
    }
    return false;
}

void gmSetChKindUseEnable(gmCharacterKind kind) {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    u8 hide = gmGetHideKindFromChKind(kind);
    if (hide != 14) {
        gmSetBit(bits, hide * 3 + 1);
    }
}

bool gmCheckChKindUseEnableAll() {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    for (int i = 0; i < 14; i++) {
        if (!gmCheckBit(bits, i * 3 + 1)) {
            return false;
        }
    }
    return true;
}

void gmInitChKindUseEnableAll() {
    u32* bits = g_GameGlobal->getCharaAppFlag();
    bits[0] = 0;
    bits[1] = 0;
}

// The stages that have to be unlocked, in the order of their hidden kind.
srStageKind lbl_8042C0A0[12] = {
    Stages::LuigiMansion, Stages::_75m, Stages::PirateShip, Stages::SpearPillar,
    Stages::MarioBros, Stages::Hanenbow, Stages::GreenHillZone, Stages::FlatZone2,
    Stages::JungleJapes, Stages::GreenGreens, Stages::PokemonStadium, Stages::BigBlue,
};

// A stage in the table of lockable stages owns the bit of its table index in the stage bit set.
// A stage that is not in the table is always available.
bool gmCheckSrStageKind(srStageKind stage) {
    bool usable = true;
    for (int i = 0; i < 12; i++) {
        if (stage == lbl_8042C0A0[i]) {
            usable = gmCheckBit(g_GameGlobal->getStageAppFlag(), i);
            break;
        }
    }
    return usable;
}

void gmSetStageUseEnable(srStageKind stage) {
    for (int i = 0; i < 12; i++) {
        if (stage == lbl_8042C0A0[i]) {
            gmSetBit(g_GameGlobal->getStageAppFlag(), i);
        }
    }
}

void gmInitStageUseEnableAll() {
    u32* flags = g_GameGlobal->getStageAppFlag();
    *flags = 0;
}

// HYPOTHESIS: name and signature; the search over the 102 hideable songs (index = GmHideBGMKind) is the inverse of
// gmGetBgmIDToHideBGMKind. 102 means that the song is not hideable.
int gmGetHideBGMKindFromBgmID(u32 bgmId) {
    for (int i = 0; i < 102; i++) {
        if (bgmId == lbl_8042BDC0[i]) {
            return i;
        }
    }
    return 102;
}

u32 gmGetBgmIDToHideBGMKind(GmHideBGMKind kind) {
    return lbl_8042BDC0[kind];
}

// Every hideable song owns two bits in the song bit set; the lower one means "opened".
// A song that is tied to a stage is available once the stage is.
bool gmCheckBGMIDUseEnable(u32 bgmId) {
    int hide = gmGetHideBGMKindFromBgmID(bgmId);
    if (hide != 102) {
        return gmCheckBit((u32*)g_GameGlobal->getBGMAppFlag(), hide * 2);
    }
    for (int i = 0; i < 31; i++) {
        if (bgmId == lbl_8042BF98[i].m_bgmId) {
            srStageKind stage = lbl_8042BF98[i].m_stageKind;
            if (!gmCheckSrStageKind(stage)) {
                return false;
            }
        }
    }
    return true;
}

void gmSetBGMIDUseEnable(u32 bgmId) {
    int hide = gmGetHideBGMKindFromBgmID(bgmId);
    if (hide != 102) {
        gmSetBit((u32*)g_GameGlobal->getBGMAppFlag(), hide * 2);
    }
}

void gmResetBGMIDUseEnable(u32 bgmId) {
    int hide = gmGetHideBGMKindFromBgmID(bgmId);
    if (hide != 102) {
        gmResetBit((u32*)g_GameGlobal->getBGMAppFlag(), hide * 2);
    }
}

u32 gmCountHideBGMOpend() {
    int count = 0;
    for (int i = 0; i < 102; i++) {
        if (gmCheckBit((u32*)g_GameGlobal->getBGMAppFlag(), i * 2) == 1) {
            count++;
        }
    }
    return count;
}

// HYPOTHESIS: 125 songs are always available (the count of the songs that are not hideable and not tied to a stage).
u32 gmCountBGMOpend() {
    int count = 125;
    for (int i = 0; i < 102; i++) {
        if (gmCheckBit((u32*)g_GameGlobal->getBGMAppFlag(), i * 2) == 1) {
            count++;
        }
    }
    for (int i = 0; i < 31; i++) {
        srStageKind stage = lbl_8042BF98[i].m_stageKind;
        if (gmCheckSrStageKind(stage) == 1) {
            count++;
        }
    }
    return count;
}

void gmInitPlayerDataDefault(gmPlayerInitData* player, int playerNo) {
    memset(player, 0, sizeof(gmPlayerInitData));
    // MATCH-ONLY: the statement order, and the name index that is set a second time at the end.
    player->m_characterKind = Character_SelectNone;
    player->m_state = 3;
    player->m_nameIndex = 0x78;
    player->m_name[0] = 0;
    player->m_teamNo = 0;
    player->m_colorFileNo = 0;
    player->m_colorNo = 0;
    player->m_0xA = 0;
    player->m_0x1B_3 = false;
    player->m_0x20 = 0;
    player->m_0x9 = 0;
    player->m_isSpycloak = false;
    player->m_isStamina = false;
    player->m_isRabbitCap = false;
    player->m_0x50 = 0.0f;
    player->m_0x54 = 1.0f;
    player->m_0x58 = 0.0f;
    player->m_scale = 1.0f;
    player->m_visibilityScale = 1.0f;
    player->m_startDamage = 0;
    player->m_hitPointMax = 0;
    player->m_0x3C = 0;
    player->m_gravity = 1.0f;
    player->m_isMetal = false;
    player->m_isFlower = false;
    player->m_isCurry = false;
    player->m_isReflector = false;
    player->m_isRebirthXlu = true;
    player->m_0x1B_6 = false;
    player->m_0x3F = playerNo;
    player->m_cpuType = 0;
    player->m_cpuRank = 100;
    player->m_playerId = 0;
    player->m_startPointIdx = 0;
    player->m_controllerNo = 0;
    player->m_nameIndex = 0x78;
}

// HYPOTHESIS: the defaults of one match: 2 minute time limit, four players, all items on, medium item frequency.
void gmInitMeleeDataDefault(gmMeleeInitData* melee) {
    memset(melee, 0, sizeof(gmMeleeInitData));
    melee->m_0x2_7 = true;
    melee->m_0x2_1 = false;
    melee->m_gameRule = Game_Rule_Time;
    melee->m_numPlayers = 4;
    melee->m_0x1_1 = true;
    melee->m_0x1_0 = false;
    melee->m_timeLimitFrames = 7200;
    melee->m_isTeams = false;
    melee->m_stageKind = 0;
    melee->m_subStageKind = 0;
    melee->m_damageRatio = 1.0f;
    melee->m_suicideScoreMultiplier = -1;
    melee->m_gameSpeed = 1.0f;
    melee->m_0x5_5 = false;
    melee->m_0x5_4 = false;
    melee->m_0x5_3 = false;
    melee->m_corpsKind = Corps_None;
    melee->m_allowPause = true;
    melee->m_0x3_2 = true;
    melee->m_hideDamageGauge = false;
    melee->m_0x3_0 = false;
    melee->m_scoreDisplay = false;
    melee->m_itSwitch.m_item.m_mask = 0xFFFFFFFFFFFFFFFFULL;
    melee->m_itSwitch.m_pokemon.m_mask = 0xFFFFFFFF;
    melee->m_itSwitch.m_assist.m_mask = 0xFFFFFFFF;
    melee->m_charaFlags = setGlobalCharaData__11gmCharaFlagFv();
    melee->m_itemFrequency = gmItSwitch::Frequency_Medium;
    melee->m_0x10 = 0x78;
    melee->m_cameraShakeScale = 1.0f;
    melee->m_isUseRisetsan = g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7;
    gmAppDataFlags* app = reinterpret_cast<gmAppDataFlags*>(g_GameGlobal->m_appData);
    melee->m_isUseDragoon = app->m_oneShot28_7;
    app = reinterpret_cast<gmAppDataFlags*>(g_GameGlobal->m_appData);
    app->m_oneShot28_7 = false;
    melee->m_0x50 = 1;
}

// Initialises the seven player slots of the global melee setup from the character selection.
static inline void gmInitPlayersFromSelect(gmGlobalModeMelee* global) {
    gmInitMeleeDataDefault(&global->m_meleeInitData);
    gmSelCharData* select = g_GameGlobal->m_selCharData;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        gmPlayerInitData* player = &global->m_playersInitData[i];
        gmInitPlayerDataDefault(player, i);
        global->m_playersInitData[i].m_cpuType = 0;
        global->m_playersInitData[i].m_cpuRank = lbl_8042B858[select->m_playersInitData[i].m_cpuRank];
        global->m_playersInitData[i].m_playerId = i;
        global->m_playersInitData[i].m_startPointIdx = i;
        global->m_playersInitData[i].m_controllerNo = select->m_playersInitData[i].m_controllerNo;
        u8 nameIndex = select->m_playersInitData[i].m_nameIndex;
        global->m_playersInitData[i].m_nameIndex = nameIndex;
        if (nameIndex != 0x78) {
            g_GameGlobal->getNameUTF16(nameIndex, player->m_name);
        }
    }
    gmGlobalRecord* record = g_GameGlobal->getGlobalRecordGameDatap();
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_figureRareBit = record->m_figureRareBit;
    record = g_GameGlobal->getGlobalRecordGameDatap();
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_sealRareBit = record->m_sealRareBit;
}

void gmGlobalModeMelee::gmInitVSMelee() {
    gmGlobalModeMelee* global = this;
    gmInitPlayersFromSelect(global);
    g_GameGlobal->m_handicapCounts[0] = 0;
    g_GameGlobal->m_handicapCounts[1] = 0;
    g_GameGlobal->m_handicapCounts[2] = 0;
    g_GameGlobal->m_handicapCounts[3] = 0;
    global->unk0 = -1;
    global->unk1 = 1;
    global->unk2 = -1;
}

// Clears the handicap that was carried over from the previous match for the four human players.
void gmResetHandiSetting() {
    for (int i = 0; i < 4; i++) {
        g_GameGlobal->m_handicapCounts[i] = 0;
        gmPlayerInitData* select = &g_GameGlobal->m_selCharData->m_playersInitData[i];
        int nameIndex = select->m_nameIndex;
        if (nameIndex != 0x78) {
            u16* handicap = g_GameGlobal->getVsModeAutoHandiPlayerVal(i, nameIndex);
            if (handicap != nullptr) {
                *handicap = 0;
            }
        }
        g_GameGlobal->m_selCharData->m_playersInitData[i].m_handicap = 0;
    }
}

void gmInitGlobalModeMelee(gmGlobalModeMelee* global) {
    gmInitPlayersFromSelect(global);
}

// Copies the rule screen's settings (gmSetRule) into the global melee setup.
// HYPOTHESIS: rule 1 is stock, 2 is coin and everything else is time; stock matches have their own time limit.
void gmGlobalModeMelee::gmSetRuleToGlobalModeMelee() {
    gmGlobalModeMelee* global = this;
    // The native code calls this accessor and drops the result (a leftover of a removed use of the menu data).
    g_GameGlobal->getGlobalRecordMenuDatap();
    gmSetRule* rule = g_GameGlobal->m_setRule;
    gmSelCharData* select = g_GameGlobal->m_selCharData;
    gmMeleeInitData* melee = &global->m_meleeInitData;
    melee->m_gameRule = rule->m_rule;
    switch (melee->m_gameRule) {
    case Game_Rule_Time:
    default:
        melee->m_0x1_1 = true;
        melee->m_timeLimitFrames = rule->m_timeMinutes * 3600;
        break;
    case Game_Rule_Stock:
        melee->m_0x1_1 = true;
        melee->m_timeLimitFrames = rule->m_stockTimeMinutes * 3600;
        break;
    case Game_Rule_Coin:
        melee->m_0x1_1 = true;
        melee->m_timeLimitFrames = rule->m_timeMinutes * 3600;
        break;
    }
    melee->m_0x2_7 = melee->m_timeLimitFrames != 0;
    for (int i = 0; i < 4; i++) {
        switch (rule->m_handicap) {
        case 0:
        default:
            global->m_playersInitData[i].m_handicap = 0;
            break;
        case 1: {
            u16* handicap = g_GameGlobal->getVsModeAutoHandiPlayerVal(i, select->m_playersInitData[i].m_nameIndex);
            global->m_playersInitData[i].m_handicap = handicap != nullptr ? *handicap : 0;
            break;
        }
        case 2:
            global->m_playersInitData[i].m_handicap = select->m_playersInitData[i].m_handicap;
            break;
        }
        u32 handicap = global->m_playersInitData[i].m_handicap;
        global->m_playersInitData[i].m_startDamage = handicap;
    }
    float ratio = rule->m_damageRatio / 10.0f;
    melee->m_damageRatio = ratio;
    global->m_playersInitData[0].m_damageReactionMul = ratio;
    global->m_playersInitData[1].m_damageReactionMul = ratio;
    global->m_playersInitData[2].m_damageReactionMul = ratio;
    global->m_playersInitData[3].m_damageReactionMul = ratio;
    melee->m_isTeamAttack = rule->m_isTeamAttack;
    melee->m_allowPause = rule->m_allowPause;
    switch (melee->m_gameRule) {
    case Game_Rule_Time:
    default: {
        bool showScore = rule->m_showScoreDisplay;
        melee->m_scoreDisplay = showScore;
        melee->m_0x3_2 = true;
        break;
    }
    case Game_Rule_Stock:
        melee->m_scoreDisplay = true;
        melee->m_0x3_2 = false;
        break;
    case Game_Rule_Coin:
        melee->m_scoreDisplay = true;
        melee->m_0x3_2 = true;
        break;
    }
    melee->m_hideDamageGauge = !rule->m_showDamageGauge;
}

u32 gmGetDateCount() {
    u64 count = OS_TICKS_TO_SEC(OSGetTime());
    if (count > 0xFFFFFFFF) {
        count = 0xFFFFFFFF;
    }
    return count;
}

void gmGetCalendarTime(OSCalendarTime* time, u32 count) {
    OSTicksToCalendarTime(OS_SEC_TO_TICKS((u64)count), time);
}

u32 gmGetOfflineVsMeleeTotalCount();
u32 gmGetOnlineVsMeleeTotalCount();

// The total of the vs and single-player match time counters, 0xFFFFFFFF when it would overflow.
u32 gmGetAllMeleeTimeTotal() {
    GameGlobal* global = g_GameGlobal;
    u32 vsTime = *global->getGlobalRecordVsMeleeTimeCountDatap();
    u32 singleTime = *global->getGlobalRecordSingleMeleeTimeCountDatap();
    u32 total = 0xFFFFFFFF;
    if (vsTime <= 0xFFFFFFFF - singleTime) {
        total = vsTime + singleTime;
    }
    return total;
}

// HYPOTHESIS: the total of the offline and online vs match counters is saturated at GM_COUNT_MAX.
u32 gmGetVsMeleeTotalCount() {
    u32 total = 0;
    addMaxCheck(&total, gmGetOfflineVsMeleeTotalCount(), GM_COUNT_MAX);
    addMaxCheck(&total, gmGetOnlineVsMeleeTotalCount(), GM_COUNT_MAX);
    return total;
}

u32 gmGetOfflineVsMeleeTotalCount() {
    u32 total = 0;
    total = addMax(total, *g_GameGlobal->getGlobalRecordVsTimeMeleeCountDatap(), GM_COUNT_MAX);
    total = addMax(total, *g_GameGlobal->getGlobalRecordVsStockMeleeCountDatap(), GM_COUNT_MAX);
    total = addMax(total, *g_GameGlobal->getGlobalRecordVsCoinMeleeCountDatap(), GM_COUNT_MAX);
    total = addMax(total, *g_GameGlobal->getGlobalRecordVsHpMeleeCountDatap(), GM_COUNT_MAX);
    return total;
}

u32 gmGetOnlineVsMeleeTotalCount() {
    u32 total = 0;
    total = addMax(total, *g_GameGlobal->getGlobalRecordOnlineVsTimeMeleeCountDatap(), GM_COUNT_MAX);
    total = addMax(total, *g_GameGlobal->getGlobalRecordOnlineVsStockMeleeCountDatap(), GM_COUNT_MAX);
    total = addMax(total, *g_GameGlobal->getGlobalRecordOnlineVsCoinMeleeCountDatap(), GM_COUNT_MAX);
    return total;
}

// ---- gmlib 0x80050BB0-0x80051F28 ----

// gm_common_b: gmlib melee item switch lookup, trophy coin counters, collection rarity bits and the trophy, sticker and
// CD lotteries (0x80050BB0-0x80051F28 of main.dol). The tables that are read here are at the start of this file.


// Stand-ins for main.dol functions of the neighbouring gm_common clusters.
// gmdatacollection::gmLotFigureToCollection(rare bit set): picks a figure id (HYPOTHESIS: parameter and return type).
extern "C" u16 fn_8005630C(u8 rareBits);
// gmdatacollection::gmLotSealToCollection(rare bit set, rarity): picks a sticker id (HYPOTHESIS: parameter and return type).
extern "C" u16 fn_80056518(u8 rareBits, u8 rarity);
// GameGlobal::getStageAppFlag(): the bit set of the unlocked stages (the map names it getStageAppFlag).

// HYPOTHESIS: the item switch of a match is three bit tables. 0 is the item bit set (64 bits, the high word comes
// first in memory), 1 the Pokemon word and 2 the assist trophy word. A switch bit of -1 means that the item has no switch.
enum ItemSwitchTable {
    ItemSwitchTable_Item = 0,
    ItemSwitchTable_Pokemon = 1,
    ItemSwitchTable_Assist = 2,
};

// gmCheckGlobalItemSwitch: whether the item may appear in the match that is being set up (the item switch of the melee
// settings).
extern "C" bool fn_8005136C(itKind kind) {
    const gmItSwitch& global = g_GameGlobal->m_modeMelee->m_meleeInitData.m_itSwitch;
    gmItSwitch itSwitch;
    itSwitch.m_item.m_mask = global.m_item.m_mask;
    itSwitch.m_pokemon.m_mask = global.m_pokemon.m_mask;
    itSwitch.m_assist.m_mask = global.m_assist.m_mask;
    return itSwitch.gmCheckItemSwitch(kind);
}

// The figure coin balance of the record (HYPOTHESIS: the coins of the coin shooter).
u32 gmGetCoinNum() {
    return *g_GameGlobal->getGlobalRecordFigCoinDatap();
}

// Sets the coin balance. HYPOTHESIS: the second counter is the highest balance reached, so it is raised when the new
// balance is above it.
u32 gmSetCoinNum(u32 num) {
    u32* coin = g_GameGlobal->getGlobalRecordFigCoinDatap();
    u32* gotCoin = g_GameGlobal->getGlobalRecordGetFigCoinDatap();
    if (num > *gotCoin) {
        *gotCoin = num;
    }
    *coin = num;
    return num;
}

// gmAddCoin: adds coins to the balance (it stops at 99999) and to the second counter (it stops at the u32 maximum).
// HYPOTHESIS: the second counter is the total of all coins gained. Callers declare this as fn_80051440.
extern "C" u32 fn_80051440(u32 num) {
    u32* coin = g_GameGlobal->getGlobalRecordFigCoinDatap();
    u32* gotCoin = g_GameGlobal->getGlobalRecordGetFigCoinDatap();
    *coin = 99999 - *coin > num ? *coin + num : 99999;
    *gotCoin = 0xFFFFFFFF - *gotCoin > num ? *gotCoin + num : 0xFFFFFFFF;
    return *coin;
}

// Takes coins off the balance; it does not go below zero.
u32 gmSubCoin(u32 num) {
    u32* coin = g_GameGlobal->getGlobalRecordFigCoinDatap();
    u32 balance = *coin;
    u32 result = balance >= num ? balance - num : 0;
    *coin = result;
    return result;
}

// How many coins a match gives (the coin shooter pays them out): a rate per match kind times the player count.
u32 gmCountMeleeCoin(int kind, int playerCount) {
    // HYPOTHESIS: one coin rate per match kind.
    float rate[8] = { 1.0f, 0.8f, 0.8f, 0.6f, 1.0f, 0.9f, 0.8f, 0.7f };
    if (playerCount < 1) {
        playerCount = 1;
    }
    float r = rate[kind];
    return 10.0f * (r * (0.11f * playerCount));
}

u8 gmGetRecFigureRareBit() {
    return g_GameGlobal->getGlobalRecordGameDatap()->m_figureRareBit;
}

// gmSetupMeleeFigureRareBit: copies the trophy rarity bits of the record to the melee settings.
extern "C" void fn_800515E8() {
    u8 bits = g_GameGlobal->getGlobalRecordGameDatap()->m_figureRareBit;
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_figureRareBit = bits;
}

void gmSetRecFigureRareBit(u8 bit) {
    g_GameGlobal->getGlobalRecordGameDatap()->m_figureRareBit |= bit;
}

u8 gmGetRecSealRareBit() {
    return g_GameGlobal->getGlobalRecordGameDatap()->m_sealRareBit;
}

// gmSetupMeleeSealRareBit: the same for the sticker rarity bits.
extern "C" void fn_80051680() {
    u8 bits = g_GameGlobal->getGlobalRecordGameDatap()->m_sealRareBit;
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_sealRareBit = bits;
}

void gmSetRecSealRareBit(u8 bit) {
    g_GameGlobal->getGlobalRecordGameDatap()->m_sealRareBit |= bit;
}

// gmLotFigure: lotteries a trophy with the rarity bits of the match.
extern "C" u16 fn_800516F0() {
    return fn_8005630C(g_GameGlobal->m_modeMelee->m_meleeInitData.m_figureRareBit);
}

u16 gmLotFigureForCoinshooter() {
    return fn_8005630C(g_GameGlobal->m_modeMelee->m_meleeInitData.m_figureRareBit | 1);
}

u16 gmCheckFigureRarity(u32 id) {
    return gmCheckFigureRarityToCollection(id);
}

// HYPOTHESIS: rows are the sticker rarities 1-5, columns the lottery kind (the callers pass 0-2, the sticker album
// reset passes 2); the entries are chances per hundred.
u16 gmLotSealToBitset(u8 rareBits, u8 kind) {
    int chance[5][5] = {
        { 70, 43, 30, 23, 10 },
        { 30, 35, 30, 25, 15 },
        { 0, 15, 20, 25, 30 },
        { 0, 5, 15, 20, 30 },
        { 0, 2, 5, 7, 10 },
    };
    int total = 0;
    for (int i = 0; i < 5; i++) {
        total += chance[i][kind];
    }
    int roll = randi(total);
    int rarity = 0;
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += chance[i][kind];
        if (roll < sum) {
            rarity = i;
            break;
        }
    }
    return fn_80056518(rareBits, rarity + 1);
}

// gmLotSeal: lotteries a sticker with the rarity bits of the match.
extern "C" u16 fn_80051844(u8 kind) {
    return gmLotSealToBitset(g_GameGlobal->m_modeMelee->m_meleeInitData.m_sealRareBit, kind);
}

// A bit of the CD (song) acquired flags or stage flags: 32 bits per word.
static inline bool gmTestFlagBit(const u32* flags, int bit) {
    return (flags[bit / 32] & (1 << (bit % 32))) != 0;
}

// HYPOTHESIS: the song table has 0x40 entries, two flag bits each in the BGM app flags (acquired: the even bit); the
// last 16 are hidden songs that belong to stages. Entry stageKeys[i - 0x30] names the stage that unlocks hidden song i
// and the stage list gives the bit of that stage in the stage app flags.
// Picks a random CD for the CD item: one that the player does not have yet; when all are there, any one.
u32 gmLotCD() {
    int allIds[102];
    int freeIds[102];
    int allCount = 0;
    int freeCount = 0;
    int* freeNext = freeIds;
    int* allNext = allIds;
    int j;
    for (int i = 0; i <= 0x2F; i++) {
        if (!gmTestFlagBit(reinterpret_cast<u32*>(g_GameGlobal->getBGMAppFlag()), i * 2)) {
            *freeNext++ = lbl_8042BDC0[i];
            freeCount++;
        }
        *allNext++ = lbl_8042BDC0[i];
        allCount++;
    }
    for (int i = 0x30; i <= 0x3F; i++) {
        srStageKind key = lbl_8042BF58[i - 0x30];
        u32 available = 1;
        const srStageKind* stage = lbl_8042C0A0;
        for (j = 0; j < 12; stage++, j++) {
            if (key == *stage) {
                available = gmTestFlagBit(g_GameGlobal->getStageAppFlag(), j);
                break;
            }
        }
        if (available == 1) {
            if (!gmTestFlagBit(reinterpret_cast<u32*>(g_GameGlobal->getBGMAppFlag()), i * 2)) {
                freeIds[freeCount] = lbl_8042BDC0[i];
                freeCount++;
            }
            allIds[allCount] = lbl_8042BDC0[i];
            allCount++;
        }
    }
    if (freeCount != 0) {
        return freeIds[randi(freeCount)];
    }
    return allIds[randi(allCount)];
}

// Whether every CD that can be found has been acquired (hidden songs of locked stages do not count).
// gmCheckRandomCDAllAcquired
extern "C" bool fn_80051A6C() {
    int i;
    int j;
    int bit;
    for (i = 0, bit = 0; i <= 0x2F; i++, bit += 2) {
        if (!gmTestFlagBit(reinterpret_cast<u32*>(g_GameGlobal->getBGMAppFlag()), bit)) {
            return false;
        }
    }
    for (i = 0x30; i <= 0x3F; i++) {
        srStageKind key = lbl_8042BF58[i - 0x30];
        u32 available = 1;
        const srStageKind* stage = lbl_8042C0A0;
        for (j = 0; j < 12; stage++, j++) {
            if (key == *stage) {
                available = gmTestFlagBit(g_GameGlobal->getStageAppFlag(), j);
                break;
            }
        }
        if (available == 1) {
            if (!gmTestFlagBit(reinterpret_cast<u32*>(g_GameGlobal->getBGMAppFlag()), i * 2)) {
                return false;
            }
        }
    }
    return true;
}

static inline void gmSetRecordFigureRareBit(u8 bits) {
    g_GameGlobal->getGlobalRecordGameDatap()->m_figureRareBit = bits;
}

static inline void gmSetRecordSealRareBit(u8 bits) {
    g_GameGlobal->getGlobalRecordGameDatap()->m_sealRareBit = bits;
}

// HYPOTHESIS: inline getters of the record and of its trophy and sticker tables (the shape of GameGlobal's
// getGlobalRecord*Datap getters, which are out of line). The writers below fetch the table through them at every use,
// which is what keeps the table base (record + offset) in its own register.
static inline gmGlobalRecord* gmGetRecord(GameGlobal* global) {
    return global->m_record;
}

static inline gmGlobalRecord::FigureData* gmGetRecordFigureData(GameGlobal* global) {
    return &global->m_record->m_figureData;
}

static inline gmGlobalRecord::SealData* gmGetRecordSealData(GameGlobal* global) {
    return &global->m_record->m_sealData;
}

// Resets the trophy collection and gives the player one random trophy.
void gmRecFigureAllInit() {
    int count = gmGetFigMaxCount();
    for (int i = 0; i < count; i++) {
        gmGetRecord(g_GameGlobal)->m_figureData.m_flags[i] = 0;
    }
    g_GameGlobal->getGlobalRecordGameDatap()->m_figureRareBit = 2;
    int index = gmFig_Id2Index(fn_8005630C(2));
    u16 entry = gmGetRecordFigureData(g_GameGlobal)->m_flags[index];
    int number = (entry & 0x3FF) + 1;
    if (number >= 1000) {
        number = 999;
    }
    entry = (entry & 0xF000) | 0x8000;
    entry |= number;
    gmGetRecordFigureData(g_GameGlobal)->m_flags[index] = entry;
}

// Resets the sticker collection and gives the player one random sticker.
void gmRecSealAllInit() {
    int count = gmGetSealMaxCount();
    for (int i = 0; i < count; i++) {
        gmGetRecord(g_GameGlobal)->m_sealData.m_flags[i] = 0;
    }
    g_GameGlobal->getGlobalRecordGameDatap()->m_sealRareBit = 4;
    int index = gmSeal_Id2Index(gmLotSealToBitset(4, 2));
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    int number = (entry & 0x3FF) + 1;
    if (number >= 1000) {
        number = 999;
    }
    entry = (entry & 0xF000) | 0x8000;
    entry |= number;
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = entry;
}

u8 gmGetMeleeCPULevel(u8 level) {
    return lbl_8042B858[level];
}

// ---- gmlib 0x80051F28-0x80053078 ----

// HYPOTHESIS: stand-in for GameGlobal::getCharaAppFlag (sora.map 8004e580): the character unlock bitset, 3 bits per hidden fighter.

// Copy of the exact definition in gm_common.cpp (cluster A's file): used inline below.
static inline gmCharacterKind hideKindToCharacterKind(u32 hideKind) {
    for (int i = 0; i < 14; i++) {
        if (hideKind == lbl_80406968[i].m_hideKind) {
            return (gmCharacterKind)lbl_80406968[i].m_charaKind;
        }
    }
    return Character_SelectNone;
}

// HYPOTHESIS: a 64-bit set of selectable characters, bit n = gmCharacterKind n.
struct gmCharaFlag {
    u32 m_bits[2];

    void set(int kind) {
        m_bits[kind / 32] |= 1 << (kind % 32);
    }
    void clear(int kind) {
        m_bits[kind / 32] &= ~(1 << (kind % 32));
    }
    void setGlobalCharaData();
};

// Builds the set of fighters that may be picked: every base fighter, minus the hidden fighters that are still locked.
void gmCharaFlag::setGlobalCharaData() {
    m_bits[0] = 0;
    m_bits[1] = 0;
    for (int i = 0; i < 50; i++) {
        set(i);
    }
    u32* unlocked = g_GameGlobal->getCharaAppFlag();
    for (int i = 0; i < 14; i++) {
        int bit = 1 + i * 3;
        if (!(unlocked[bit / 32] & (1 << (bit % 32)))) {
            clear(hideKindToCharacterKind((u8)i));
        }
    }
}

// Not renamed: muWifiInterfaceTask::getComposedCharaAcceptFlag calls it as fn_80052250.
extern "C" gmCharaFlag fn_80052250() {
    gmCharaFlag flag;
    flag.setGlobalCharaData();
    return flag;
}

// HYPOTHESIS: the set is passed as one 64-bit value (r3/r4 pair), as muWifiInterfaceTask's composed accept flag is.
bool gmCheckCharaAccept(u64 flag, int kind) {
    union {
        u64 whole;
        u32 words[2];
    } set;
    set.whole = flag;
    return (set.words[kind / 32] & (1 << (kind % 32))) != 0;
}

// HYPOTHESIS: turns an all-star list into a corps list. m_isAllStarList == 1 marks an all-star setup whose first
// player record carries the fighter count in its stock field; the first player's fighter/cpu/reaction data moves to the
// corps header, the per-player costume ids are packed into the byte array at 0x24 and repeated up to the count.
void gmGlobalCorpsConvertAllStarToCorps(gmGlobalCorps* corps) {
    if (corps->m_isAllStarList == 1) {
        int count = 100;
        if (corps->m_playersInitData[0].m_stockCount < 100) {
            count = corps->m_playersInitData[0].m_stockCount;
        }
        if (count > 1) {
            int period = corps->m_numFightersToBeat;
            int kind = corps->m_playersInitData[0].m_characterKind;
            u8 cpuType = corps->m_playersInitData[0].m_cpuType;
            s8 cpuRank = corps->m_playersInitData[0].m_cpuRank;
            float attackMul = corps->m_playersInitData[0].m_attackReactionMul;
            float damageMul = corps->m_playersInitData[0].m_damageReactionMul;
            float scale = corps->m_playersInitData[0].m_scale;
            corps->m_isAllStarList = 0;
            corps->m_characterKind = kind;
            corps->m_cpuType = cpuType;
            corps->m_cpuRank = cpuRank;
            corps->m_attackReactionMul = attackMul;
            corps->m_damageReactionMul = damageMul;
            corps->m_scale = scale;
            int packed = count;
            if (period < count) {
                packed = period;
            }
            int n = 0;
            gmPlayerCorpsInitData* src = corps->m_playersInitData;
            while (n < packed) {
                corps->m_costumeIds[n] = src->m_costumeId;
                n++;
                src++;
            }
            for (int i = period; i < count; i++) {
                corps->m_costumeIds[i] = corps->m_costumeIds[i % period];
            }
            corps->m_flags |= 0x40;
            corps->m_numFightersToBeat = count;
            corps->m_numFightersInCurrentStage = count;
        }
    }
}

// HYPOTHESIS: byte 0x808 of the global record bit 7 and byte 0x62 of the melee init data bit 7 mark Risetsan use,
// byte 0x62 bit 6 marks Dragoon use, byte 0x28 of gmAppData bit 7 is the Dragoon use flag.

void gmSetUseRisetsan() {
    bool on = true;
    g_GameGlobal->getGlobalRecordGameDatap()->m_unk808_7 = on;
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_isUseRisetsan = 1;
}

// Not renamed: it_manager.cpp calls it as fn_80052694.
extern "C" void fn_80052694() {
    reinterpret_cast<gmAppDataFlags*>(g_GameGlobal->m_appData)->m_oneShot28_7 = 1;
}

void gmResetUseDragoon() {
    reinterpret_cast<gmAppDataFlags*>(g_GameGlobal->m_appData)->m_oneShot28_7 = 0;
}

bool gmCheckRisetsan() {
    return g_GameGlobal->m_modeMelee->m_meleeInitData.m_isUseRisetsan == 1;
}

// Not renamed: it_manager.cpp calls it as fn_800526E4.
extern "C" bool fn_800526E4() {
    return g_GameGlobal->m_modeMelee->m_meleeInitData.m_isUseDragoon == 1;
}

// The bits of the gmGlobalRecord trophy and sticker tables (one entry per collection index): bit 15 owned, bit 14
// referred to, bit 13 info seen, bit 12 info-ref seen, low 10 bits the count owned (capped at 999).
#define GM_COLLECT_OWNED 0x8000
#define GM_COLLECT_REFER 0x4000
#define GM_COLLECT_INFO 0x2000
#define GM_COLLECT_INFOREF 0x1000
#define GM_COLLECT_FLAGS 0xF000
#define GM_COLLECT_COUNT 0x03FF

// Not renamed: ad_keep_manager.cpp calls it as fn_80052704.
extern "C" void fn_80052704(int id, int num) {
    int index = gmFig_Id2Index(id);
    u16 entry = gmGetRecordFigureData(g_GameGlobal)->m_flags[index];
    num += entry & GM_COLLECT_COUNT;
    if (num >= 1000) {
        num = 999;
    }
    u16 flags = entry & GM_COLLECT_FLAGS;
    flags |= GM_COLLECT_OWNED;
    gmGetRecordFigureData(g_GameGlobal)->m_flags[index] = flags | num;
}

int gmCheckCountFigure(int id) {
    int index = gmFig_Id2Index(id);
    return g_GameGlobal->m_record->m_figureData.m_flags[index] & GM_COLLECT_COUNT;
}

// Copy of the exact definition in gm_common.cpp (cluster A's file); the owned flag is bit 15.
bool gmCheckExistFigure(u16 id) {
    s32 index = gmFig_Id2Index(id);
    u16 flags = g_GameGlobal->m_record->m_figureData.m_flags[index];
    return (flags >> 15) & 1;
}

bool gmCheckReferFigure(int id) {
    int index = gmFig_Id2Index(id);
    return (g_GameGlobal->m_record->m_figureData.m_flags[index] >> 14) & 1;
}

bool gmCheckInfoFigure(int id) {
    int index = gmFig_Id2Index(id);
    return (g_GameGlobal->m_record->m_figureData.m_flags[index] >> 13) & 1;
}

bool gmCheckInfoRefFigure(int id) {
    int index = gmFig_Id2Index(id);
    return (g_GameGlobal->m_record->m_figureData.m_flags[index] >> 12) & 1;
}

void gmSetFlagReferFigure(int id, u32 flag) {
    int index = gmFig_Id2Index(id);
    u16 entry = gmGetRecordFigureData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_REFER;
    } else {
        entry &= ~GM_COLLECT_REFER;
    }
    gmGetRecordFigureData(g_GameGlobal)->m_flags[index] = entry;
}

void gmSetFlagInfoFigure(int id, u32 flag) {
    int index = gmFig_Id2Index(id);
    u16 entry = gmGetRecordFigureData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_INFO;
    } else {
        entry &= ~GM_COLLECT_INFO;
    }
    gmGetRecordFigureData(g_GameGlobal)->m_flags[index] = entry;
}

void gmSetFlagInfoRefFigure(int id, u32 flag) {
    int index = gmFig_Id2Index(id);
    u16 entry = gmGetRecordFigureData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_INFOREF;
    } else {
        entry &= ~GM_COLLECT_INFOREF;
    }
    gmGetRecordFigureData(g_GameGlobal)->m_flags[index] = entry;
}


// The counting loops test the owned bit inline instead of calling gmCheckExistFigure/Seal.
static inline bool figureOwned(u16 id) {
    int index = gmFig_Id2Index(id);
    return (g_GameGlobal->m_record->m_figureData.m_flags[index] & GM_COLLECT_OWNED) != 0;
}

static inline bool sealOwned(u16 id) {
    int index = gmSeal_Id2Index(id);
    return (g_GameGlobal->m_record->m_sealData.m_flags[index] & GM_COLLECT_OWNED) != 0;
}

// Number of figures the player owns.
int gmGetKindCountFigureExist() {
    int total = 0;
    int max = gmGetFigMaxCount();
    for (int i = 0; i < max; i++) {
        int id = gmFig_Index2Id(i);
        if (id >= 0 && figureOwned((u16)id)) {
            total++;
        }
    }
    return total;
}

// True when every figure of the given rarity class is owned.
bool gmCheckAllFigureExistRare(u32 rarity) {
    int max = gmGetFigMaxCount();
    for (int i = 0; i < max; i++) {
        int id = gmFig_Index2Id(i);
        if (id >= 0 && rarity == gmCheckFigureRarityToCollection((u16)id) && !figureOwned((u16)id)) {
            return false;
        }
    }
    return true;
}


// Not renamed: ad_keep_manager.cpp calls it as fn_80052AC0.
extern "C" void fn_80052AC0(int id, int num) {
    int index = gmSeal_Id2Index(id);
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    num += entry & GM_COLLECT_COUNT;
    if (num >= 1000) {
        num = 999;
    }
    u16 flags = entry & GM_COLLECT_FLAGS;
    flags |= GM_COLLECT_OWNED;
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = flags | num;
}

bool gmCheckExistSeal(int id) {
    int index = gmSeal_Id2Index(id);
    return (g_GameGlobal->m_record->m_sealData.m_flags[index] >> 15) & 1;
}

bool gmCheckInfoSeal(int id) {
    int index = gmSeal_Id2Index(id);
    return (g_GameGlobal->m_record->m_sealData.m_flags[index] >> 13) & 1;
}

bool gmCheckInfoRefSeal(int id) {
    int index = gmSeal_Id2Index(id);
    return (g_GameGlobal->m_record->m_sealData.m_flags[index] >> 12) & 1;
}

void gmSetFlagCountSeal(int id, u32 count) {
    int index = gmSeal_Id2Index(id);
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    if (count > 1000) {
        count = 999;
    }
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = count | (entry & GM_COLLECT_FLAGS);
}

void gmSetFlagReferSeal(int id, u32 flag) {
    int index = gmSeal_Id2Index(id);
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_REFER;
    } else {
        entry &= ~GM_COLLECT_REFER;
    }
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = entry;
}

void gmSetFlagInfoSeal(int id, u32 flag) {
    int index = gmSeal_Id2Index(id);
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_INFO;
    } else {
        entry &= ~GM_COLLECT_INFO;
    }
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = entry;
}

void gmSetFlagInfoRefSeal(int id, u32 flag) {
    int index = gmSeal_Id2Index(id);
    u16 entry = gmGetRecordSealData(g_GameGlobal)->m_flags[index];
    if (flag == 1) {
        entry |= GM_COLLECT_INFOREF;
    } else {
        entry &= ~GM_COLLECT_INFOREF;
    }
    gmGetRecordSealData(g_GameGlobal)->m_flags[index] = entry;
}



// Number of stickers the player owns.
int gmGetKindCountSealExist() {
    int total = 0;
    int max = gmGetSealMaxCount();
    for (int i = 0; i < max; i++) {
        int id = gmSeal_Index2Id(i);
        if (id >= 0 && sealOwned((u16)id)) {
            total++;
        }
    }
    return total;
}

// HYPOTHESIS: the name comes from the map; the value is the set rule's controls-name player number (0x24).
u32 gmGetMenuDecisionPad() {
    return g_GameGlobal->m_setRule->m_ctrlNamePlayerNo;
}

// Copy of the exact definition in gm_common.cpp (cluster A's file).
int gmGetFigureIDfromChKind(int kind) {
    switch (kind) {
    default:
        return 1;
    case 0x1:
        return 0x3;
    case 0x2:
        return 0x5;
    case 0x3:
    case 0x4:
        return 0x7;
    case 0x5:
        return 0x9;
    case 0x6:
        return 0xB;
    case 0x7:
        return 0xD;
    case 0x8:
        return 0xF;
    case 0x9:
        return 0x11;
    case 0xA:
        return 0x13;
    case 0xB:
        return 0x15;
    case 0xC:
        return 0x17;
    case 0xD:
        return 0x19;
    case 0xE:
        return 0x1B;
    case 0xF:
        return 0x1D;
    case 0x10:
    case 0x11:
    case 0x12:
        return 0x1F;
    case 0x13:
        return 0x21;
    case 0x14:
        return 0x23;
    case 0x15:
        return 0x25;
    case 0x16:
        return 0x27;
    case 0x17:
        return 0x29;
    case 0x18:
        return 0x2B;
    case 0x19:
        return 0x2D;
    case 0x1A:
        return 0x31;
    case 0x1B:
        return 0x3D;
    case 0x1C:
        return 0x3F;
    case 0x1D:
    case 0x1E:
        return 0x43;
    case 0x1F:
    case 0x20:
        return 0x45;
    case 0x21:
    case 0x22:
        return 0x47;
    case 0x23:
        return 0x49;
    case 0x24:
        return 0x4B;
    case 0x25:
        return 0x4D;
    case 0x26:
        return 0x4F;
    case 0x27:
        return 0x53;
    case 0x28:
        return 0x55;
    case 0x29:
        return 0x57;
    case 0x2A:
        return 0x59;
    case 0x2B:
        return 0x5B;
    case 0x2C:
        return 0x68;
    case 0x2D:
        return 0x6F;
    case 0x2E:
        return 0x25A;
    case 0x2F:
        return 0x25B;
    case 0x30:
        return 0x25C;
    case 0x31:
        return 0x25D;
    case 0x33:
        return 0x17F;
    case 0x34:
        return 0x180;
    case 0x35:
        return 0x259;
    case 0x36:
        return 0x181;
    case 0x38:
        return 0x184;
    case 0x39:
        return 0x185;
    case 0x3A:
        return 0x186;
    case 0x3B:
        return 0x188;
    case 0x3C:
        return 0x189;
    case 0x3D:
        return 0x18A;
    case 0x37:
        // HYPOTHESIS: kind 0x37 has no figure of its own; the original returns the kind unchanged.
        return kind;
    }
}

// HYPOTHESIS: the net rule backup keeps the first rule bytes of the set-rule record (rule kind, time, stock,
// handicap, damage ratio, stage choice, then stock time, team attack, pause, score display, damage gauge) in two
// buffers owned by GameGlobal (pointers at 0x48 and 0x4C); the Reset function restores them.
static inline void saveRuleBytes(u8* rule, u8* backup, int first, int count) {
    for (int i = 0; i < count; i++) {
        backup[i] = rule[first + i];
    }
}

void gmRuleBackupForNet() {
    saveRuleBytes(reinterpret_cast<u8*>(g_GameGlobal->m_setRule), g_GameGlobal->unk48, 2, 6);
    saveRuleBytes(reinterpret_cast<u8*>(g_GameGlobal->m_setRule), g_GameGlobal->unk4C, 8, 5);
}

void gmRuleResetForNet() {
    u8* backup = g_GameGlobal->unk48;
    u8* rule = reinterpret_cast<u8*>(g_GameGlobal->m_setRule);
    rule[2] = backup[0];
    rule[3] = backup[1];
    rule[4] = backup[2];
    rule[5] = backup[3];
    rule[6] = backup[4];
    rule[7] = backup[5];
    backup = g_GameGlobal->unk4C;
    rule = reinterpret_cast<u8*>(g_GameGlobal->m_setRule);
    rule[8] = backup[0];
    rule[9] = backup[1];
    rule[10] = backup[2];
    rule[11] = backup[3];
    rule[12] = backup[4];
}

// ---- gmlib 0x80053078-0x80053F4C ----

// Callees owned by other clusters of this temporarily split unit.
// HYPOTHESIS: signatures come from the register use at the call sites; the names are from the sora map.
void gmAddDiagramResultChara(gmResultInfo* result);
// gmResultInfo::gmAddDiagramResultName()
extern "C" void fn_800551C8(gmResultInfo* result);
// GameGlobal::getVsModeAutoHandiPlayerVal(int player, u8 ?): pointer to the player's auto handicap value
// muMenu::exchangeGmCharacterKindToMuCharKind: the mangled name says (int, int, int) but every caller passes one argument.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int gmCharacterKind);

// Record counters saturate: 99999999 for counts, 100000 hours in seconds for play times.
static const u32 kCountMax = 99999999;
static const u32 kTimeMax = 359999999;

void gmIncMeleeCount(u32 rule, u8 decisionKind, bool isStamina, bool isOnline) {
    u32* count = NULL;
    switch (decisionKind) {
    case 10:
    case 9:
        if (!isOnline) {
            count = g_GameGlobal->getGlobalRecordVsResetMeleeCountDatap();
        }
        break;
    default:
        if (isStamina) {
            count = g_GameGlobal->getGlobalRecordVsHpMeleeCountDatap();
        } else if (isOnline) {
            switch (rule) {
            case Game_Rule_Time:
            default:
                count = g_GameGlobal->getGlobalRecordOnlineVsTimeMeleeCountDatap();
                break;
            case Game_Rule_Stock:
                count = g_GameGlobal->getGlobalRecordOnlineVsStockMeleeCountDatap();
                break;
            case Game_Rule_Coin:
                count = g_GameGlobal->getGlobalRecordOnlineVsCoinMeleeCountDatap();
                break;
            }
        } else {
            switch (rule) {
            case Game_Rule_Time:
            default:
                count = g_GameGlobal->getGlobalRecordVsTimeMeleeCountDatap();
                break;
            case Game_Rule_Stock:
                count = g_GameGlobal->getGlobalRecordVsStockMeleeCountDatap();
                break;
            case Game_Rule_Coin:
                count = g_GameGlobal->getGlobalRecordVsCoinMeleeCountDatap();
                break;
            }
        }
        break;
    }
    if (count != NULL) {
        u32 value = *count;
        *count = value <= kCountMax - 1 ? value + 1 : kCountMax;
    }
}

void gmIncAnybodyWatchCount() {
    u32* count = g_GameGlobal->getGlobalRecordOnlineAnybodyWatchCountDatap();
    u32 value = *count;
    *count = value <= kCountMax - 1 ? value + 1 : kCountMax;
}

void gmSetFriendCount(int count) {
    if (count < 0) {
        count = 0;
    }
    if (count > 0x40) {
        count = 0x40;
    }
    g_GameGlobal->m_record->m_friendCount = count;
}

u32 gmGetFriendCount() {
    return g_GameGlobal->m_record->m_friendCount;
}

// Adds to a record counter, saturating at max.
static inline void gmAddSat(u32* total, u32 add, u32 max) {
    bool overflow = false;
    if (add > max || *total > max - add) {
        overflow = true;
    }
    *total = overflow ? max : *total + add;
}
static inline void gmAddTime(u32* total, u32 time) {
    gmAddSat(total, time, kTimeMax);
}
// Same saturation with the opposite default (the all-players total is added from a product).
static inline void gmAddTimeProduct(u32* total, u32 time, u32 playerCount) {
    u32 add = time * playerCount;
    bool overflow = true;
    if (add <= kTimeMax && *total <= kTimeMax - add) {
        overflow = false;
    }
    *total = overflow ? kTimeMax : *total + add;
}
static inline void gmAddTotal(u32* total, u32 add) {
    gmAddSat(total, add, kCountMax);
}

// HYPOTHESIS: adds `time` seconds to the versus play time and `time * playerCount` to the per-player total.
void gmAddVsMeleeTimeAll(u32 time, u32 playerCount) {
    gmAddTime(g_GameGlobal->getGlobalRecordVsMeleeTimeCountDatap(), time);
    gmAddTimeProduct(g_GameGlobal->getGlobalRecordVsMeleeTimeTotalDatap(), time, playerCount);
}

void gmAddSingleTimeAll(u32 time, u32 playerCount) {
    gmAddTime(g_GameGlobal->getGlobalRecordSingleMeleeTimeCountDatap(), time);
    gmAddTimeProduct(g_GameGlobal->getGlobalRecordSingleMeleeTimeTotalDatap(), time, playerCount);
}

void gmAddOnlineFriendTimeCount(u32 time) {
    gmAddTime(g_GameGlobal->getGlobalRecordOnlineFriendTimeCountDatap(), time);
}

void gmAddOnlineAnybodyTimeCount(u32 time) {
    gmAddTime(g_GameGlobal->getGlobalRecordOnlineAnybodyTimeCountDatap(), time);
}

// Pays out the coins of the finished match: every human player (result state 0) with m_hasController set earns
// gmCountMeleeCoin coins, the rate depending on how many such players there are. The sum goes to the record's
// figure coin counter (capped at 99999) and to the total of collected coins (capped at u32 max).
void gmAddMeleeCoin() {
    GameGlobal* global = g_GameGlobal;
    gmResultInfo* result = global->m_resultInfo;
    u32 coins = 0;
    int humans = 0;
    for (int i = 0; i < 4; i++) {
        if (result->m_playersResultInfo[i].m_state == 0 && result->m_playersResultInfo[i].m_hasController) {
            humans++;
        }
    }
    if (humans >= 1 && humans <= 4) {
        for (int i = 0; i < 4; i++) {
            if (result->m_playersResultInfo[i].m_state == 0 && result->m_playersResultInfo[i].m_hasController) {
                coins += gmCountMeleeCoin(humans + 3, result->m_playersResultInfo[i].m_unk22C);
            }
        }
        u32* figCoin = g_GameGlobal->getGlobalRecordFigCoinDatap();
        u32* getFigCoin = g_GameGlobal->getGlobalRecordGetFigCoinDatap();
        u32 cur = *figCoin;
        *figCoin = (99999 - cur > coins) ? cur + coins : 99999;
        cur = *getFigCoin;
        *getFigCoin = (0xFFFFFFFF - cur > coins) ? cur + coins : 0xFFFFFFFF;
    }
}

// Auto handicap bookkeeping at the end of a match: results are only used when the set rule's handicap byte is 1
// (HYPOTHESIS: auto handicap). Players whose flag byte at +0xF is zero get 20 more handicap (max 300), the others
// lose 20 (2 players) or 10 (3 or 4 players, except the lowest).
void gmSetAutoHandiModeResult() {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    if (g_GameGlobal->m_setRule->m_handicap != 1) {
        return;
    }
    int players = 0;
    u16* handi[4] = { NULL, NULL, NULL, NULL };
    int order[4];
    int* orderEnd = order;
    for (int i = 0; i < 4; i++) {
        if (result->m_playersResultInfo[i].m_state != 3) {
            players++;
            handi[i] = g_GameGlobal->getVsModeAutoHandiPlayerVal(i, result->m_playersResultInfo[i].m_unk5);
            if (result->m_playersResultInfo[i].m_unkF != 0) {
                *orderEnd++ = i;
            }
        }
    }
    int last = -1;
    if (players == 4) {
        if (*handi[order[0]] < *handi[order[1]]) {
            int t = order[0];
            order[0] = order[1];
            order[1] = t;
        }
        if (*handi[order[0]] < *handi[order[2]]) {
            int t = order[0];
            order[0] = order[2];
            order[2] = t;
        }
        if (*handi[order[1]] < *handi[order[2]]) {
            int t = order[1];
            order[1] = order[2];
            order[2] = t;
        }
        if (*handi[order[0]] == *handi[order[1]] && result->m_playersResultInfo[order[0]].m_unkF < result->m_playersResultInfo[order[1]].m_unkF) {
            int t = order[0];
            order[0] = order[1];
            order[1] = t;
        }
        if (*handi[order[0]] == *handi[order[2]] && result->m_playersResultInfo[order[0]].m_unkF < result->m_playersResultInfo[order[2]].m_unkF) {
            int t = order[0];
            order[0] = order[2];
            order[2] = t;
        }
        if (*handi[order[1]] == *handi[order[2]] && result->m_playersResultInfo[order[1]].m_unkF < result->m_playersResultInfo[order[2]].m_unkF) {
            int t = order[1];
            order[1] = order[2];
            order[2] = t;
        }
        last = order[2];
    }
    for (int i = 0; i < 4; i++) {
        u16* value;
        if (result->m_playersResultInfo[i].m_state != 3 && (value = handi[i]) != NULL) {
            u16 v = *value;
            if (result->m_playersResultInfo[i].m_unkF == 0) {
                v += 20;
                if (v > 300) {
                    v = 300;
                }
            } else {
                switch (players) {
                case 2:
                    if (v >= 20) {
                        v -= 20;
                    } else {
                        v = 0;
                    }
                    break;
                case 3:
                case 4:
                    if (i != last) {
                        v = v >= 10 ? (u16)(v - 10) : 0;
                    }
                    break;
                }
            }
            *value = v;
        }
    }
}

// gmGlobalModeMelee seen from its start: the rule is stored in the top three bits of the byte at +0x9 (unsigned).
struct gmMeleeRuleView {
    char _0[9];
    u8 m_gameRule : 3;
};

// strcmp of a name against the name of the scene manager's current sequence.
static inline int gmCmpCurrentSequence(const char* name) {
    return strcmp(name, gfSceneManager::getInstance()->m_currentSequence->m_sequenceName);
}

// HYPOTHESIS: u16 totals with a halfword of padding each, starting at +0xC of the character selection data.
struct gmSelCharTotalView {
    char _0[0xC];
    struct {
        u16 m_total;
        u16 _2;
    } m_totals[4];
};

// HYPOTHESIS: the first parameter selects the stamina (HP) counter in gmIncMeleeCount, the second marks online matches.
// Books the finished match into the global record: coins, match counters per rule, character and stage play counts,
// play time and the kill/suicide/damage totals.
void gmMeleeDest(bool isStamina, bool isOnline) {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    u8 decisionKind = result->m_decisionKind;

    if (decisionKind != 9 && decisionKind != 10) {
        gmSetAutoHandiModeResult();
        if (!isOnline) {
            result->gmSetSelStagePlayerModeResult(melee);
        }
    }

    bool anyHuman = false;
    for (int i = 0; i < 4; i++) {
        if (melee->m_playersInitData[i].m_state == 0) {
            anyHuman = true;
        }
    }

    if (anyHuman) {
        gmAddMeleeCoin();
        if (!isOnline) {
            if (decisionKind != 9 && decisionKind != 10) {
                for (int i = 0; i < 4; i++) {
                    if (melee->m_playersInitData[i].m_state == 0 && decisionKind != 9 && decisionKind != 10) {
                        int muKind = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(melee->m_playersInitData[i].m_characterKind);
                        gmGlobalRecord::CharaNumData* chara = g_GameGlobal->getGlobalRecordCharaNumDatap(muKind);
                        if (chara->unk98 < 0xFFFF) {
                            chara->unk98++;
                        }
                    }
                }
                u8* stagePlayCount = g_GameGlobal->getGlobalRecordGetStagePlayCountDatap(result->m_stageKind);
                *stagePlayCount = *stagePlayCount <= 0xFE ? *stagePlayCount + 1 : 0xFF;
                if (gmCmpCurrentSequence("sqVsMelee") == 0) {
                    gmAddDiagramResultChara(result);
                    fn_800551C8(result);
                }
            }

            u32* partyPlayerCount = g_GameGlobal->getGlobalRecordVsPartyPlayerCountDatap();
            u32 humans = 0;
            for (int i = 0; i < 4; i++) {
                if (result->m_playersResultInfo[i].m_state == 0) {
                    humans++;
                }
            }
            gmAddTotal(partyPlayerCount, humans);
            u32 seconds = (u32)result->m_framesElapsed / 60;
            gmAddVsMeleeTimeAll(seconds, humans);
        }
        gmIncMeleeCount(reinterpret_cast<gmMeleeRuleView*>(melee)->m_gameRule, decisionKind, isStamina, isOnline);
    }

    if (gmCmpCurrentSequence("sqToMelee") != 0 &&
        gmCmpCurrentSequence("sqQuMelee") != 0) {
        // HYPOTHESIS: per-player accumulated KO counts (u16, stride 4 from +0xC) of the character selection data.
        GameGlobal* global = g_GameGlobal;
        gmResultInfo* res = global->m_resultInfo;
        gmSelCharTotalView* sel = reinterpret_cast<gmSelCharTotalView*>(global->m_selCharData);
        for (int i = 0; i < 4; i++) {
            if (res->m_playersResultInfo[i].m_state == 0) {
                u16* total = &sel->m_totals[i].m_total;
                int add = (u16)res->m_playersResultInfo[i].m_koCount;
                bool overflow = true;
                if (*total <= 0xFFFF - add) {
                    overflow = false;
                }
                *total = overflow ? 0xFFFF : (u16)(*total + add);
            }
        }
    }

    if (decisionKind != 9 && decisionKind != 10 && gmCmpCurrentSequence("sqVsMelee") == 0) {
        gmResultInfo* res = g_GameGlobal->m_resultInfo;
        for (int i = 0; i < 4; i++) {
            if (res->m_playersResultInfo[i].m_state == 0) {
                u32* kills = g_GameGlobal->getGlobalRecordKillTotalCountDatap();
                u32* suicides = g_GameGlobal->getGlobalRecordSuicideTotalCountDatap();
                u32* damage = g_GameGlobal->getGlobalRecordDamageTotalCountDatap();
                gmAddTotal(kills, res->m_playersResultInfo[i].m_koCount);
                gmAddTotal(suicides, res->m_playersResultInfo[i].m_suicideCount);
                gmAddTotal(damage, res->m_playersResultInfo[i].m_takeDamage);
            }
        }
    }
}

// ---- gmlib 0x80053F4C-0x800568C8 ----

// Cluster E of the temporary gm_common split (0x80053F4C-0x800568C8): last-place and diagram bookkeeping of the
// melee result, the stage choice rule, event clear queries, the item switch tables and the figure and sticker lotteries.

// Saturating add as the game inlines it (the out-of-line copy is addMaxCheck__FPUlUlUl in the previous unit): the sum is
// clamped to max, and an addend above max clamps too.
static inline void addMaxCheck(u16* value, u16 add, u16 max) {
    bool overflow = add > max || *value > max - add;
    *value = overflow ? max : (u16)(*value + add);
}

static inline void addMaxCheck(u8* value, u32 add, u32 max) {
    u8 current = *value;
    bool overflow = add > max || current > max - add;
    *value = overflow ? max : current + add;
}


static inline u8 teamRank(gmResultInfo* result, int team) {
    return result->m_teamResultInfo[team].m_rank;
}

// HYPOTHESIS: "ketsu" (slang for the bottom) is last place; this is the worst rank number among the players or
// teams that took part (the diagram pages call the matches finished last "ketsu num").
int gmRetKetsuRankFromResult(gmResultInfo* result) {
    int rank = 0;
    if (result->m_isTeams == 1) {
        gmTeamResultInfo* teams = result->m_teamResultInfo;
        for (int i = 0; i < 3; i++) {
            if (teams[i].m_isPlaying != 0 && teams[i].m_rank > rank) {
                rank = teams[i].m_rank;
            }
        }
    } else {
        for (int i = 0; i < 4; i++) {
            gmPlayerResultInfo* player = &result->m_playersResultInfo[i];
            if (player->m_state != 3 && player->m_rank > rank) {
                rank = player->m_rank;
            }
        }
    }
    return rank;
}

// The last-place player (4 if there is none). Players tied in last place are told apart by fewest KOs, most
// falls, then two more tallies of the result record; if they are still tied the lowest port wins.
int gmRetKetsuPlayerFromResult(gmResultInfo* result) {
    int rank = gmRetKetsuRankFromResult(result);
    gmPlayerResultInfo* players = result->m_playersResultInfo;
    int first = 4;
    bool tied = false;
    bool candidate[4];
    if (result->m_isTeams == 1) {
        for (int i = 0; i < 4; i++) {
            gmPlayerResultInfo* player = &players[i];
            if (player->m_state != 3 && teamRank(result, player->m_teamNo) == rank) {
                tied = true;
                first = i;
                candidate[i] = true;
            } else {
                candidate[i] = false;
            }
        }
    } else {
        for (int i = 0; i < 4; i++) {
            gmPlayerResultInfo* player = &players[i];
            if (player->m_state != 3 && player->m_rank == rank) {
                if (first != 4) {
                    tied = true;
                }
                if (first == 4) {
                    first = i;
                }
                candidate[i] = true;
            } else {
                candidate[i] = false;
            }
        }
    }
    if (!tied) {
        return first;
    }

    // fewest KOs
    int best = 4;
    gmPlayerResultInfo* bestPlayer;
    for (int i = 0; i < 4; i++) {
        if (candidate[i]) {
            if (best == 4) {
                best = i;
            } else if (result->m_playersResultInfo[best].m_koCount > players[i].m_koCount) {
                best = i;
            }
            bestPlayer = &result->m_playersResultInfo[best];
        }
    }
    int same = 0;
    for (int i = 0; i < 4; i++) {
        if (candidate[i] && best != i) {
            if (players[i].m_koCount == bestPlayer->m_koCount) {
                same++;
            } else {
                candidate[i] = false;
            }
        }
    }
    if (same == 0) {
        return best;
    }

    // most falls
    best = 4;
    for (int i = 0; i < 4; i++) {
        if (candidate[i]) {
            if (best == 4) {
                best = i;
            } else if (result->m_playersResultInfo[best].m_deadCount < players[i].m_deadCount) {
                best = i;
            }
            bestPlayer = &result->m_playersResultInfo[best];
        }
    }
    same = 0;
    for (int i = 0; i < 4; i++) {
        if (candidate[i] && best != i) {
            if (players[i].m_deadCount == bestPlayer->m_deadCount) {
                same++;
            } else {
                candidate[i] = false;
            }
        }
    }
    if (same == 0) {
        return best;
    }

    // least damage taken
    best = 4;
    for (int i = 0; i < 4; i++) {
        if (candidate[i]) {
            if (best == 4) {
                best = i;
            } else if (result->m_playersResultInfo[best].m_takeDamage > players[i].m_takeDamage) {
                best = i;
            }
            bestPlayer = &result->m_playersResultInfo[best];
        }
    }
    same = 0;
    for (int i = 0; i < 4; i++) {
        if (candidate[i] && best != i) {
            u32 takeDamage = players[i].m_takeDamage;
            if (takeDamage == bestPlayer->m_takeDamage) {
                same++;
            } else {
                candidate[i] = false;
            }
        }
    }
    if (same == 0) {
        return best;
    }

    // longest walk distance
    best = 4;
    for (int i = 0; i < 4; i++) {
        if (candidate[i]) {
            if (best == 4) {
                best = i;
            } else if (result->m_playersResultInfo[best].m_walkDistance < players[i].m_walkDistance) {
                best = i;
            }
            bestPlayer = &result->m_playersResultInfo[best];
        }
    }
    same = 0;
    for (int i = 0; i < 4; i++) {
        if (candidate[i] && best != i) {
            u32 walkDistance = players[i].m_walkDistance;
            if (walkDistance == bestPlayer->m_walkDistance) {
                same++;
            } else {
                candidate[i] = false;
            }
        }
    }
    if (same == 0) {
        return best;
    }

    if (candidate[0]) {
        return 0;
    }
    if (candidate[1]) {
        return 1;
    }
    if (candidate[2]) {
        return 2;
    }
    if (candidate[3]) {
        return 3;
    }
    return 0;
}

// HYPOTHESIS: the 0x50-byte block of lifetime battle statistics that the result adds into, one per character
// (gmGlobalRecord::CharaNumData at 0x48) and one per name tag (NameData at 0x4). The field order follows the
// diagram page getters of the menu (muDiagGet...); gmPlayerResultInfo names its source tallies after them.
static_assert(sizeof(gmDiagramResult) == 0x50, "Class is wrong size!");

// BYTES: the 16-bit saturating add as the name statistics code inlines it: the sum goes through an int and the
// clamp is chosen after the overflow test, so the stored value is narrowed once.
static inline void addSaturated16(u16* dst, u16 add) {
    s32 current = *dst;
    bool overflow = true;
    if (current <= 0xFFFF - add) {
        overflow = false;
    }
    *dst = overflow ? 0xFFFF : (u16)(current + add);
}

// BYTES: the 32-bit saturating adds of the diagram code: one tests the sum against the full range of the type, the other
// against a limit; both pick the clamp after the overflow test.
static inline void addSaturated32Full(u32* dst, u32 add) {
    bool overflow = true;
    if (*dst <= 0xFFFFFFFF - add) {
        overflow = false;
    }
    *dst = overflow ? 0xFFFFFFFF : *dst + add;
}

static inline void addSaturated32(u32* dst, u32 add, u32 max) {
    bool overflow = add > max || *dst > max - add;
    *dst = overflow ? max : *dst + add;
}

// gmResultInfo::gmRetKetsuPlayerFromResult (the sora map), defined further down under its address name: the player of the final blow.
extern "C" int fn_80054034(void* p);

// Adds the result of one player (index) to its diagram block. HYPOTHESIS: this is gmResultInfo::gmAddDiagramResultCommon
// (the sora map); it is called under its address name until the symbol is renamed.
extern "C" void fn_800548D0(gmResultInfo* result, s32 index, gmDiagramResult* diagram) {
    gmPlayerResultInfo* player = &result->m_playersResultInfo[index];

    addSaturated16(&diagram->m_suicide, player->m_suicideCount);
    addSaturated32Full(&diagram->m_totalBeat, player->m_totalBeat);
    addSaturated32Full(&diagram->m_totalFall, player->m_totalFall);
    addSaturated32(&diagram->m_giveDamage, player->m_giveDamage, 99999999);
    addSaturated32(&diagram->m_takeDamage, player->m_takeDamage, 99999999);
    addSaturated32(&diagram->m_recoverDamage, player->m_recoverDamage, 99999999);

    u32 maxDamage = player->m_maxDamage;
    if (diagram->m_maxDamage < maxDamage) {
        diagram->m_maxDamage = maxDamage;
        if (diagram->m_maxDamage > 999) {
            diagram->m_maxDamage = 999;
        }
    }

    if (diagram->m_roundNum < 0xFFFF) {
        addMaxCheck(&diagram->m_roundNum, 1, 0xFFFF);
        int count = 0;
        if (result->m_playersResultInfo[0].m_state == 0) {
            count += 1;
        }
        if (result->m_playersResultInfo[1].m_state == 0) {
            count += 1;
        }
        if (result->m_playersResultInfo[2].m_state == 0) {
            count += 1;
        }
        if (result->m_playersResultInfo[3].m_state == 0) {
            count += 1;
        }
        u16 joined = count; // MATCH-ONLY: counted as an int and narrowed once
        addSaturated32(&diagram->m_joinTotal, joined, 0xFFFF);
    }

    // The winner of the match: the last team (or player) that is flagged as not defeated.
    if (result->m_isTeams == 1) {
        gmTeamResultInfo* teams = result->m_teamResultInfo;
        int winner = 0;
        if (teams[0].m_isPlaying != 0 && teams[0].m_unk2D == 0) {
            winner = 0;
        }
        if (teams[1].m_isPlaying != 0 && teams[1].m_unk2D == 0) {
            winner = 1;
        }
        if (teams[2].m_isPlaying != 0 && teams[2].m_unk2D == 0) {
            winner = 2;
        }
        u8 team = result->m_playersResultInfo[index].m_teamNo; // MATCH-ONLY: the original indexes again and compares team first
        if (team == winner) {
            addMaxCheck(&diagram->m_champNum, 1, 0xFFFF);
        }
    } else {
        int winner = 0;
        if (result->m_playersResultInfo[0].m_state != 3 && result->m_playersResultInfo[0].m_unkF == 0) {
            winner = 0;
        }
        if (result->m_playersResultInfo[1].m_state != 3 && result->m_playersResultInfo[1].m_unkF == 0) {
            winner = 1;
        }
        if (result->m_playersResultInfo[2].m_state != 3 && result->m_playersResultInfo[2].m_unkF == 0) {
            winner = 2;
        }
        if (result->m_playersResultInfo[3].m_state != 3 && result->m_playersResultInfo[3].m_unkF == 0) {
            winner = 3;
        }
        if (index == winner) {
            addMaxCheck(&diagram->m_champNum, 1, 0xFFFF);
        }
    }

    s32 ketsu = fn_80054034(result); // MATCH-ONLY: the local fixes the operand order of the compare
    if (ketsu == index) {
        addMaxCheck(&diagram->m_ketsuNum, 1, 0xFFFF);
    }

    addSaturated32(&diagram->m_playTime, (u32)result->m_framesElapsed / 60, 359999999);
    addSaturated32(&diagram->m_walkDistance, player->m_walkDistance, 99999999);
    addSaturated32(&diagram->m_jumpDistance, player->m_jumpDistance, 99999999);
    addSaturated32(&diagram->m_fallDistance, player->m_fallDistance, 99999999);
    addSaturated32(&diagram->m_blowDistance, player->m_blowDistance, 99999999);
    addSaturated32(&diagram->m_swimDistance, player->m_swimDistance, 99999999);
    addSaturated32(&diagram->m_swimFall, player->m_swimFall, 99999999);
    addSaturated32(&diagram->m_fallButtocks, player->m_fallButtocks, 99999999);

    if (result->m_gameRule == Game_Rule_Coin) {
        addSaturated32(&diagram->m_getCoin, player->m_pickupCoins, 99999999);
        addSaturated32(&diagram->m_makeDropCoin, player->m_makeDropCoin, 99999999);
        addSaturated32(&diagram->m_dropCoin, player->m_lostCoins, 99999999);
    }
}

// HYPOTHESIS: stand-in with the real symbol; the game passes the character kind alone (the other two arguments
// of the declaration in mu_menu.cpp are not set by this caller).
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);

// Adds the match to the per-character statistics: who beat whom (by character), how often each character was
// beaten, and the diagram block of the character.
void gmAddDiagramResultChara(gmResultInfo* result) {
    for (int i = 0; i < 4; i++) {
        gmPlayerResultInfo* player = &result->m_playersResultInfo[i];
        if (player->m_state != 0) {
            continue;
        }
        gmGlobalRecord::CharaNumData* chara = g_GameGlobal->getGlobalRecordCharaNumDatap(
            (u8)exchangeGmCharacterKindToMuCharKind__6muMenuFiii(player->m_characterKind));
        for (int j = 0; j < 4; j++) {
            gmPlayerResultInfo* other = &result->m_playersResultInfo[j];
            if (i == j || other->m_state == 3) {
                continue;
            }
            if (player->m_state == 1 && other->m_state == 1) {
                continue;
            }
            if (result->m_isTeams != 1 || player->m_teamNo != other->m_teamNo) {
                u16* beaten = chara->m_beatCount;
                addMaxCheck(&beaten[(u8)exchangeGmCharacterKindToMuCharKind__6muMenuFiii(other->m_characterKind)],
                            player->m_playerBeatCounts[j], 0xFFFF);
            }
            addMaxCheck(&chara->m_fallCount, other->m_playerBeatCounts[i], 0xFFFF);
        }
        fn_800548D0(result, i, &chara->m_diagram);
    }
}

// Same for the name tags: the NameData u16 pair at 0x0 and 0x2 are the beat counts, the block at 0x4 is the
// diagram, and the table at 0x54 holds the seconds played per character.
extern "C" void fn_800551C8(gmResultInfo* result) {
    for (int i = 0; i < 4; i++) {
        gmPlayerResultInfo* player = &result->m_playersResultInfo[i];
        if (player->m_state != 0) {
            continue;
        }
        // HYPOTHESIS: byte 5 of the player record is the name tag, 0x78 means none.
        u8 nameTag = player->m_unk5;
        if (nameTag == 0x78) {
            continue;
        }
        gmGlobalRecord::NameData* name = g_GameGlobal->getGlobalRecordNameDatap(nameTag);
        for (int j = 0; j < 4; j++) {
            gmPlayerResultInfo* other = &result->m_playersResultInfo[j];
            if (i == j || other->m_state == 3) {
                continue;
            }
            if (player->m_state == 1 && other->m_state == 1) {
                continue;
            }
            if (result->m_isTeams != 1 || player->m_teamNo != other->m_teamNo) {
                addSaturated16(&name->m_beatTotal, player->m_playerBeatCounts[j]);
            }
            addSaturated16(&name->m_fallTotal, other->m_playerBeatCounts[i]);
        }
        // MATCH-ONLY: the comma gives the seconds the register of the original.
        u32 seconds = (0, (u32)result->m_framesElapsed / 60);
        u8 charaIndex = exchangeGmCharacterKindToMuCharKind__6muMenuFiii(player->m_characterKind);
        u32* playTime = &name->m_charPlayTime[charaIndex];
        addSaturated32(playTime, seconds, 359999999);
        fn_800548D0(result, i, &name->m_diagram);
    }
}


// Whether the clear getter of this index is open (state 2). HYPOTHESIS: the record keeps one state byte per getter at 0x1528.
bool isClearGetterOpen(int index) {
    return g_GameGlobal->m_record->unk1528[index] == 2;
}

// Marks the clear getter as open in the clear-get app flags.
void setClearGetterOpen(int index) {
    u32* flags = reinterpret_cast<u32*>(g_GameGlobal->getClearGetAppFlag());
    flags[index / 32] |= 1 << (index % 32);
}

// HYPOTHESIS: the first bytes of gmGlobalModeMelee track the stage choice: the player who picks the next stage
// (-1 for none), and the loser of the last match.
struct gmStageChooseWork {
    s8 m_chooser; // 0x0
    s8 m_unk1;    // 0x1
    s8 m_loser;   // 0x2
};

// Applies the stage selection rule: sets who chooses the next stage and returns how the stage is picked.
// HYPOTHESIS: 0 = the chosen player picks, 1 and 2 = random modes without a chooser.
int gmSetRuleSelStage() {
    GameGlobal* global = g_GameGlobal;
    gmSetRule* rule = global->m_setRule;
    gmStageChooseWork* work = reinterpret_cast<gmStageChooseWork*>(global->m_modeMelee);
    gmSelCharData* sel = global->m_selCharData;

    switch (rule->m_stageChoice) {
    case 0:
    default:
        work->m_chooser = -1;
        return 0;
    case 1:
        work->m_chooser = -1;
        return 1;
    case 2: {
        // turns: the next player in port order that is a human
        s8 current = work->m_chooser;
        int start = (current == -1) ? 0 : current + 1;
        int next = start;
        bool found = false;
        for (int i = 0; i < 4; i++) {
            int index = (start + i) % 4;
            if (sel->m_playersInitData[index].m_state == 0) {
                next = index;
                found = true;
                break;
            }
        }
        if (!found) {
            next = -1;
        }
        work->m_chooser = next;
        return 0;
    }
    case 3:
        work->m_chooser = -1;
        return 2;
    case 4: {
        // loser: the loser of the last match, if that is still a human
        s8 loser = work->m_loser;
        int next = -1;
        if (loser != -1 && sel->m_playersInitData[loser].m_state == 0) {
            next = loser;
        }
        work->m_chooser = next;
        return 0;
    }
    }
}

// Picks the loser of the match: one of the players tied for the worst rank, at random, or -1.
void gmResultInfo::gmSetSelStagePlayerModeResult(gmGlobalModeMelee* melee) {
    gmResultInfo* result = this;
    int worst = -1;
    char candidates[4];
    memset(candidates, 0, sizeof(candidates));
    for (int i = 0; i < 4; i++) {
        gmPlayerResultInfo* player = &result->m_playersResultInfo[i];
        if (player->m_state == 0 && player->m_rank > worst) {
            worst = player->m_rank;
        }
    }
    int count = 0;
    char* out = candidates;
    for (int i = 0; i < 4; i++) {
        gmPlayerResultInfo* player = &result->m_playersResultInfo[i];
        if (player->m_state == 0 && worst == player->m_rank) {
            *out = i;
            count++;
            out++;
        }
    }
    if (count != 0) {
        melee->unk2 = candidates[randi(count)];
    } else {
        melee->unk2 = -1;
    }
}

// TODO: clean up, give variables real names
extern "C" void fn_80055760(u32 arg0, s32 arg1) {
    if (arg0 == 5) {
        s32 v = 0;
        switch (arg1) {
        case 1:
            v = 3;
            break;
        case 2:
            v = 2;
            break;
        }
        if (v != 0) {
            g_GameGlobal->m_stageData->m_exSetting = (short)v;
        }
    }
}

// HYPOTHESIS: byte 0x28 of the app data holds flags; bit 0x10 marks the autosave as needed.
struct gmAppFlags {
    char _0[0x28];
    u8 m_unk28_7 : 1;
    u8 m_unk28_6 : 1;
    u8 m_unk28_5 : 1;
    u8 m_autosaveDirty : 1;
    u8 m_unk28_3 : 1;
    u8 m_unk28_2 : 1;
    u8 m_unk28_1 : 1;
    u8 m_unk28_0 : 1;
};

void gmSetAutosaveDirtyFlag() {
    reinterpret_cast<gmAppFlags*>(g_GameGlobal->m_appData)->m_autosaveDirty = 1;
}

void gmResetAutosaveDirtyFlag() {
    reinterpret_cast<gmAppFlags*>(g_GameGlobal->m_appData)->m_autosaveDirty = 0;
}

bool gmIsAutosaveDirtyFlag() {
    return reinterpret_cast<gmAppFlags*>(g_GameGlobal->m_appData)->m_autosaveDirty;
}

// HYPOTHESIS: the event high scores of one mode as a row of 51 events for each of the three difficulties; the top
// two bits of a score word are the clear state of the event.
struct gmEventScoreRow {
    u32 m_events[51];
};

struct gmEventScoreTable {
    gmEventScoreRow m_rows[3];
};

// Whether an event was cleared on the given difficulty or a harder one (type 1 = solo, 2 = co-op).
bool gmCheckEventClearFlag(int type, int index, int difficulty) {
    for (int d = difficulty; d < 3; d++) {
        gmGlobalRecord* record = g_GameGlobal->getGlobalRecordGameDatap();
        gmEventScoreTable* tables = reinterpret_cast<gmEventScoreTable*>(record->m_eventHiScoreData);
        gmEventScoreTable* table = &tables[type - 1];
        gmEventScoreRow* row = &table->m_rows[d];
        if ((row->m_events[index] >> 30) != 0) {
            return true;
        }
    }
    return false;
}

// How many of the 51 events are cleared on the given difficulty or a harder one.
int gmCheckEventClearCount(int type, int difficulty) {
    int count = 0;
    for (int i = 0; i < 51; i++) {
        if (gmCheckEventClearFlag(type, i, difficulty) == true) {
            count++;
        }
    }
    return count;
}

// Adds to the stage editor play count of the record, capped at 255.
void gmAddStageEditCount(u32 count) {
    gmGlobalRecord* record = g_GameGlobal->getGlobalRecordGameDatap();
    addMaxCheck(&record->m_stagePlayCount[0x42], count, 0xFF);
}

// HYPOTHESIS: the item switch record (gmItSwitch) as the four words the game copies it by: items, items,
// Pokemon, assist trophies. The first bit of a gmItSwitch field list is the most significant bit of its word.
struct gmItSwitchData {
    u32 m_item[2];
    u32 m_pokemon;
    u32 m_assist;
};

// Bits of gmItSwitch in the words above: m_item.m_teamHealer, then the assist trophies m_assist.m_rayMKII,
// m_isaac, m_infantryTank, m_barbara, m_grayFox and m_shadow.
enum {
    ITEM_TEAM_HEALER = 0x00004000,
    ASSIST_RAY_MKII = 0x00000008,
    ASSIST_ISAAC = 0x00080000,
    ASSIST_INFANTRY_TANK = 0x00800000,
    ASSIST_BARBARA = 0x00000002,
    ASSIST_GRAY_FOX = 0x00000004,
    ASSIST_SHADOW = 0x00200000,
};

// The item switch settings handed out below live in one shared buffer (lbl_804977E0 of the data unit).
extern gmItSwitchData lbl_804977E0;

// HYPOTHESIS: each table holds one default item switch (16 bytes) per stage / event / challenge.
extern const gmItSwitchData lbl_8042C4B8[43];
extern const gmItSwitchData lbl_8042C768[12];
extern const gmItSwitchData lbl_8042C828[19];
extern const gmItSwitchData lbl_8042C958[51];
extern const gmItSwitchData lbl_8042CC88[51];
extern const gmItSwitchData lbl_8042CFB8[14];
extern const gmItSwitchData lbl_8042D098[1];

// Takes the unlocked state into account: the team healer needs a team battle, and each assist trophy needs its unlock.
static inline void gmRestrictItemSwitch(gmItSwitchData* data) {
    if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_isTeams != 1) {
        data->m_item[0] &= ~ITEM_TEAM_HEALER;
    }
    if (!gmCheckAssistKindUseEnable(0)) {
        data->m_assist &= ~ASSIST_RAY_MKII;
    }
    if (!gmCheckAssistKindUseEnable(1)) {
        data->m_assist &= ~ASSIST_ISAAC;
    }
    if (!gmCheckAssistKindUseEnable(2)) {
        data->m_assist &= ~ASSIST_INFANTRY_TANK;
    }
    if (!gmCheckAssistKindUseEnable(3)) {
        data->m_assist &= ~ASSIST_BARBARA;
    }
    if (!gmCheckAssistKindUseEnable(4)) {
        data->m_assist &= ~ASSIST_GRAY_FOX;
    }
    if (!gmCheckAssistKindUseEnable(5)) {
        data->m_assist &= ~ASSIST_SHADOW;
    }
}

gmItSwitch* gmGetItemSwitchData_NormalStage(int stage) {
    int index;
    switch (stage) {
    default:
        index = 0;
        break;
    case 0x1: // Stages::BattleField
        index = 1;
        break;
    case 0x2: // Stages::FinalDestination
        index = 2;
        break;
    case 0x3: // Stages::DelfinoPlaza
        index = 3;
        break;
    case 0x4: // Stages::LuigiMansion
        index = 4;
        break;
    case 0x5: // Stages::MushroomyKingdom
        index = 5;
        break;
    case 0x6: // Stages::MarioCircuit
        index = 6;
        break;
    case 0x7: // Stages::_75m
        index = 7;
        break;
    case 0x8: // Stages::RumbleFalls
        index = 8;
        break;
    case 0x9: // Stages::PirateShip
        index = 9;
        break;
    case 0xB: // Stages::Norfair
        index = 10;
        break;
    case 0xC: // Stages::FrigateOrpheon
        index = 11;
        break;
    case 0xD: // Stages::YoshiIsland
        index = 12;
        break;
    case 0xE: // Stages::Halberd
        index = 13;
        break;
    case 0x13: // Stages::LylatCruise
        index = 14;
        break;
    case 0x14: // Stages::PokemonStadium2
        index = 15;
        break;
    case 0x15: // Stages::SpearPillar
        index = 16;
        break;
    case 0x16: // Stages::PortTown
        index = 17;
        break;
    case 0x17: // Stages::Summit
        index = 18;
        break;
    case 0x18: // Stages::FlatZone2
        index = 19;
        break;
    case 0x19: // Stages::CastleSiege
        index = 20;
        break;
    case 0x1C: // Stages::WarioWare
        index = 21;
        break;
    case 0x1D: // Stages::DistantPlanet
        index = 22;
        break;
    case 0x1E: // Stages::Skyworld
        index = 23;
        break;
    case 0x1F: // Stages::MarioBros
        index = 24;
        break;
    case 0x20: // Stages::NewPorkCity
        index = 25;
        break;
    case 0x21: // Stages::Smashville
        index = 26;
        break;
    case 0x22: // Stages::ShadowMoses
        index = 27;
        break;
    case 0x23: // Stages::GreenHillZone
        index = 28;
        break;
    case 0x24: // Stages::PictoChat
        index = 29;
        break;
    case 0x25: // Stages::Hanenbow
        index = 30;
        break;
    case 0x29: // Stages::Temple
        index = 31;
        break;
    case 0x2A: // Stages::YoshiIslandMelee
        index = 32;
        break;
    case 0x2B: // Stages::JungleJapes
        index = 33;
        break;
    case 0x2C: // Stages::Onett
        index = 34;
        break;
    case 0x2D: // Stages::GreenGreens
        index = 35;
        break;
    case 0x2E: // Stages::PokemonStadium
        index = 36;
        break;
    case 0x2F: // Stages::RainbowCruise
        index = 37;
        break;
    case 0x30: // Stages::Corneria
        index = 38;
        break;
    case 0x31: // Stages::BigBlue
        index = 39;
        break;
    case 0x32: // Stages::Brinstar
        index = 40;
        break;
    case 0x33: // Stages::BridgeOfEldin
        index = 41;
        break;
    case 0x35: // Stages::Builder
        index = 42;
        break;
    }
    gmItSwitchData* data = &lbl_804977E0;
    *data = lbl_8042C4B8[index];
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

gmItSwitch* gmGetItemSwitchData_Simple(int kind) {
    // HYPOTHESIS: maps the simple mode kind to its row of the table
    int rows[14] = { 0, 1, 2, 3, 4, 4, 5, 6, 7, 8, 9, 10, 10, 11 };
    gmItSwitchData* data = &lbl_804977E0;
    *data = lbl_8042C768[rows[kind]];
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

gmItSwitch* gmGetItemSwitchData_Allstar(int stage) {
    gmItSwitchData* data = &lbl_804977E0;
    *data = lbl_8042C828[stage];
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

// kind 1 = solo events, 2 = co-op events
gmItSwitch* gmGetItemSwitchData_Event(int event, int kind) {
    gmItSwitchData* data = &lbl_804977E0;
    if (kind == 1) {
        *data = lbl_8042C958[event];
    }
    if (kind == 2) {
        *data = lbl_8042CC88[event];
    }
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

gmItSwitch* gmGetItemSwitchData_Challenger(int challenger) {
    gmItSwitchData* data = &lbl_804977E0;
    *data = lbl_8042CFB8[challenger];
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

gmItSwitch* gmGetItemSwitchData_Kumite() {
    gmItSwitchData* data = &lbl_804977E0;
    *data = lbl_8042D098[0];
    gmRestrictItemSwitch(data);
    return reinterpret_cast<gmItSwitch*>(data);
}

// HYPOTHESIS: a collection record packs the figure or sticker id and its rarity into one halfword.
struct gmCollectionData {
    u16 m_id : 10;
    u16 m_rarity : 4;
    u16 m_unk : 2;
};

extern const gmCollectionData lbl_8042D180[];
extern const gmCollectionData lbl_8042D5C0[];
extern const u16 lbl_8042DBC0[];
extern int lbl_8059CE40;
extern int lbl_8059CE44;
extern unsigned char lbl_805A00E8[1];

// HYPOTHESIS: the figure table is sorted by rarity class: the first counts[0] + counts[1] entries are not drawn by
// the lottery, then come the classes of the draw order in turn, each with counts[class] figures. The sticker table
// is grouped by sticker set; within a set class 4 (empty) comes first, then the classes in draw order (-1 skips a
// slot). The original reaches these tables as fixed offsets of the figure table (+0x9B8, +0xA58 for
// figures; +0x440 sticker table, +0x9DC, +0xA80 for stickers), i.e. through one base register; the two lotteries
// therefore read them through the gmCollectionTables view below, while the other users keep the separate declarations.
extern const int lbl_8042DB38[9];
extern const int lbl_8042DBD8[6];
extern const int lbl_8042DB5C[5][5];
extern const int lbl_8042DC00[6];

// The tables of the two lotteries as one block that starts at the figure table (the original addresses all of them
// as offsets of one base register, which separate declarations do not give).
struct gmCollectionTables {
    gmCollectionData figures[0x220];  // 0x000
    gmCollectionData stickers[0x2BC]; // 0x440
    int figureCounts[9];              // 0x9B8
    int stickerCounts[5][5];          // 0x9DC
    u16 figureRarity[12];             // 0xA40
    int figureOrder[6];               // 0xA58
    int unkA70[4];                    // 0xA70
    int stickerOrder[6];              // 0xA80
};
static_assert(sizeof(gmCollectionTables) == 0xA98, "Class is wrong size!");

// BYTES: gm_data_collection.o was its own translation unit in the original, so gm_lib.o calls these out of line.
#pragma push
#pragma auto_inline off

void gmMakeCollectionRareTable() {
    lbl_805A00E8[0] = 1;
}

u16 gmCheckFigureRarityToCollection(u32 id) {
    u16 rarity = 9;
    for (int i = 0; i < lbl_8059CE40; i++) {
        if (id == lbl_8042D180[i].m_id) {
            rarity = lbl_8042D180[i].m_rarity;
            break;
        }
    }
    return lbl_8042DBC0[rarity];
}

// gmdatacollection::gmLotFigureToCollection (the sora map). Draws a figure at random among the rarity classes selected
// in the bit mask (bit i = i-th class in draw order).
extern "C" u16 fn_8005630C(u8 rarityMask) {
    const gmCollectionTables* tables = reinterpret_cast<const gmCollectionTables*>(lbl_8042D180);
    if (lbl_805A00E8[0] == 0) {
        return 0;
    }
    const int* counts = tables->figureCounts;
    const int* order = tables->figureOrder;
    int total = 0;
    for (int i = 0; i < 6; i++) {
        if (rarityMask & (1 << i)) {
            total += counts[order[i]];
        }
    }
    int pick = randi(total);
    int index = counts[0] + counts[1];
    int sum = 0;
    for (int i = 0; i < 6; i++) {
        int count = counts[order[i]];
        if (rarityMask & (1 << i)) {
            if (sum + count > pick) {
                break;
            }
            sum += count;
        }
        index += count;
    }
    return tables->figures[index + (pick - sum)].m_id;
}

// gmdatacollection::gmLotSealToCollection (the sora map). Same for stickers. HYPOTHESIS: the second argument is the
// 1-based column of the count table (the caller in gmLotSealToBitset passes rarity + 1).
extern "C" u16 fn_80056518(u8 rarityMask, u8 column1) {
    const gmCollectionTables* tables = reinterpret_cast<const gmCollectionTables*>(lbl_8042D180);
    if (lbl_805A00E8[0] == 0) {
        return 0;
    }
    const int (*counts)[5] = tables->stickerCounts;
    const int* order = tables->stickerOrder;
    int column = column1 - 1;
    int total = 0;
    for (int i = 0; i < 6; i++) {
        int rarity = order[i];
        if (rarity != -1 && (rarityMask & (1 << i))) {
            total += counts[rarity][column];
        }
    }
    int pick = randi(total);
    int index = 0;
    for (int s = 0; s < 5; s++) {
        if (s == column) {
            break;
        }
        for (int r = 0; r < 5; r++) {
            index += counts[r][s];
        }
    }
    index += counts[4][column];
    int sum = 0;
    for (int i = 0; i < 6; i++) {
        int rarity = order[i];
        if (rarity == -1) {
            continue;
        }
        int count = counts[rarity][column];
        if (rarityMask & (1 << i)) {
            if (sum + count > pick) {
                break;
            }
            sum += count;
        }
        index += count;
    }
    return tables->stickers[index + (pick - sum)].m_id;
}

int gmFig_Id2Index(int id) {
    if (id < 0) {
        return -1;
    }
    for (u16 i = 0; i < lbl_8059CE40; i++) {
        if (id == lbl_8042D180[i].m_id) {
            return i;
        }
    }
    return -1;
}

int gmFig_Index2Id(int index) {
    int id = -1;
    if (index >= 0 && index < lbl_8059CE40) {
        id = lbl_8042D180[index].m_id;
    }
    return id;
}

int gmSeal_Id2Index(int id) {
    if (id < 0) {
        return -1;
    }
    for (u16 i = 0; i < lbl_8059CE44; i++) {
        if (id == lbl_8042D5C0[i].m_id) {
            return i;
        }
    }
    return -1;
}

int gmSeal_Index2Id(int index) {
    int id = -1;
    if (index >= 0 && index < lbl_8059CE44) {
        id = lbl_8042D5C0[index].m_id;
    }
    return id;
}

int gmGetFigMaxCount() {
    return lbl_8059CE40;
}

int gmGetSealMaxCount() {
    return lbl_8059CE44;
}

#pragma pop

// The collection lists keep a file handle for loading; nothing else about it is known.
// HYPOTHESIS: the static object of gm_data_collection.cpp, constructed by this unit's __sinit_.
gfFileIOHandle g_gmDataCollectionFileHandle;


// Whether the item may appear in a match with this item switch. Items that have no switch bit are always allowed.
bool gmItSwitch::gmCheckItemSwitch(itKind kind) {
    int bit = -1;
    int table;
    switch (kind) {
    case Item_AssistTrophy: bit = 1; table = ItemSwitchTable_Item; break;
    case Item_FranklinBadge: bit = 47; table = ItemSwitchTable_Item; break;
    case Item_BananaPeel: bit = 41; table = ItemSwitchTable_Item; break;
    case Item_Barrel: bit = 3; table = ItemSwitchTable_Item; break;
    case Item_BeamSword: bit = 19; table = ItemSwitchTable_Item; break;
    case Item_Bill: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_BobOmb: bit = 30; table = ItemSwitchTable_Item; break;
    case Item_Crate: bit = 3; table = ItemSwitchTable_Item; break;
    case Item_Bumper: bit = 42; table = ItemSwitchTable_Item; break;
    case Item_Capsule: bit = 3; table = ItemSwitchTable_Item; break;
    case Item_RollingCrate: bit = 3; table = ItemSwitchTable_Item; break;
    case Item_CD: bit = 51; table = ItemSwitchTable_Item; break;
    case Item_GooeyBomb: bit = 32; table = ItemSwitchTable_Item; break;
    case Item_CrackerLauncher: bit = 29; table = ItemSwitchTable_Item; break;
    case Item_CrackerLauncher_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Coin: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_SuperspicyCurry: bit = 16; table = ItemSwitchTable_Item; break;
    case Item_SuperspicyCurry_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_DekuNut: bit = 34; table = ItemSwitchTable_Item; break;
    case Item_MrSaturn: bit = 39; table = ItemSwitchTable_Item; break;
    case Item_Dragoon_Part: bit = 9; table = ItemSwitchTable_Item; break;
    case Item_Dragoon_Set: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Dragoon_Sight: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Trophy: bit = 50; table = ItemSwitchTable_Item; break;
    case Item_FireFlower: bit = 28; table = ItemSwitchTable_Item; break;
    case Item_FireFlower_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Freezie: bit = 35; table = ItemSwitchTable_Item; break;
    case Item_GoldenHammer: bit = 25; table = ItemSwitchTable_Item; break;
    case Item_GreenShell: bit = 40; table = ItemSwitchTable_Item; break;
    case Item_Hammer: bit = 24; table = ItemSwitchTable_Item; break;
    case Item_Hammer_Head: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Fan: bit = 21; table = ItemSwitchTable_Item; break;
    case Item_HeartContainer: bit = 8; table = ItemSwitchTable_Item; break;
    case Item_HomeRunBat: bit = 20; table = ItemSwitchTable_Item; break;
    case Item_PartyBall: bit = 3; table = ItemSwitchTable_Item; break;
    case Item_Manaphy_Heart: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_MaximTomato: bit = 7; table = ItemSwitchTable_Item; break;
    case Item_PoisonMushroom: bit = 11; table = ItemSwitchTable_Item; break;
    case Item_SuperMushroom: bit = 10; table = ItemSwitchTable_Item; break;
    case Item_MetalBox: bit = 14; table = ItemSwitchTable_Item; break;
    case Item_Hothead: bit = 38; table = ItemSwitchTable_Item; break;
    case Item_Pitfall: bit = 37; table = ItemSwitchTable_Item; break;
    case Item_PokeBall: bit = 2; table = ItemSwitchTable_Item; break;
    case Item_BlastBox: bit = 4; table = ItemSwitchTable_Item; break;
    case Item_RayGun: bit = 27; table = ItemSwitchTable_Item; break;
    case Item_RayGun_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_LipStick: bit = 22; table = ItemSwitchTable_Item; break;
    case Item_LipStick_Flower: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_LipStick_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Sandbag: bit = 5; table = ItemSwitchTable_Item; break;
    case Item_ScrewAttack: bit = 48; table = ItemSwitchTable_Item; break;
    case Item_Sticker: bit = 49; table = ItemSwitchTable_Item; break;
    case Item_MotionSensorBomb: bit = 31; table = ItemSwitchTable_Item; break;
    case Item_Timer: bit = 17; table = ItemSwitchTable_Item; break;
    case Item_SmartBomb: bit = 33; table = ItemSwitchTable_Item; break;
    case Item_SmashBall: bit = 0; table = ItemSwitchTable_Item; break;
    case Item_SmokeBall: bit = 36; table = ItemSwitchTable_Item; break;
    case Item_Spring: bit = 43; table = ItemSwitchTable_Item; break;
    case Item_StarRod: bit = 23; table = ItemSwitchTable_Item; break;
    case Item_StarRod_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_SoccerBall: bit = 45; table = ItemSwitchTable_Item; break;
    case Item_SuperScope: bit = 26; table = ItemSwitchTable_Item; break;
    case Item_SuperScope_Shot: bit = -1; table = ItemSwitchTable_Item; break;
    case Item_Star: bit = 13; table = ItemSwitchTable_Item; break;
    case Item_Food: bit = 6; table = ItemSwitchTable_Item; break;
    case Item_TeamHealer: bit = 46; table = ItemSwitchTable_Item; break;
    case Item_Lightning: bit = 18; table = ItemSwitchTable_Item; break;
    case Item_Unira: bit = 44; table = ItemSwitchTable_Item; break;
    case Item_BunnyHood: bit = 15; table = ItemSwitchTable_Item; break;
    case Item_WarpStar: bit = 12; table = ItemSwitchTable_Item; break;
    case Item_Stage_Vegetable: bit = 6; table = ItemSwitchTable_Item; break;
    case Item_DiddyKong_Peanut_Seed: bit = 6; table = ItemSwitchTable_Item; break;
    case Item_Pokemon_Torchic: bit = 0; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Celebi: bit = 1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Chikorita: bit = 2; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Chikorita_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Entei: bit = 3; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Moltres: bit = 4; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Munchlax: bit = 5; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Deoxys: bit = 6; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Groudon: bit = 7; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Gulpin: bit = 8; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Staryu: bit = 9; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Staryu_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_HoOh: bit = 10; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_HoOh_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Jirachi: bit = 11; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Snorlax: bit = 12; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Bellossom: bit = 13; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Kyogre: bit = 14; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Kyogre_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_LatiasLatios: bit = 15; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Lugia: bit = 16; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Lugia_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Manaphy: bit = 17; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Weavile: bit = 18; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Electrode: bit = 19; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Metagross: bit = 20; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Mew: bit = 21; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Meowth: bit = 22; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Meowth_Shot: bit = -1; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Piplup: bit = 23; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Togepi: bit = 24; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Goldeen: bit = 25; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Gardevoir: bit = 26; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Wobbuffet: bit = 27; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Suicune: bit = 28; table = ItemSwitchTable_Pokemon; break;
    case Item_Pokemon_Bonsly: bit = 29; table = ItemSwitchTable_Pokemon; break;
    case Item_Assist_Andross: bit = 0; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Andross_Shot: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Barbara: bit = 1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_GrayFox: bit = 2; table = ItemSwitchTable_Assist; break;
    case Item_Assist_RayMKII: bit = 3; table = ItemSwitchTable_Assist; break;
    case Item_Assist_RayMKII_Bomb: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_RayMKII_Gun: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_SamuraiGoroh: bit = 4; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Devil: bit = 5; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Excitebike: bit = 6; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Jeff: bit = 7; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Jeff_PencilBullet: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Jeff_PencilRocket: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Lakitu: bit = 8; table = ItemSwitchTable_Assist; break;
    case Item_Assist_KnuckleJoe: bit = 9; table = ItemSwitchTable_Assist; break;
    case Item_Assist_KnuckleJoe_Shot: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_HammerBro: bit = 10; table = ItemSwitchTable_Assist; break;
    case Item_Assist_HammerBro_Hammer: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Helirin: bit = 11; table = ItemSwitchTable_Assist; break;
    case Item_Assist_KatAna: bit = 12; table = ItemSwitchTable_Assist; break;
    case Item_Assist_KatAna_Ana: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_JillDozer: bit = 13; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Lyn: bit = 14; table = ItemSwitchTable_Assist; break;
    case Item_Assist_LittleMac: bit = 15; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Metroid: bit = 16; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Nintendog: bit = 17; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Nintendog_Full: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_MrResetti: bit = 18; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Isaac: bit = 19; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Isaac_Shot: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Saki: bit = 20; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Saki_Shot1: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Saki_Shot2: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Shadow: bit = 21; table = ItemSwitchTable_Assist; break;
    case Item_Assist_War_Infantry: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_War_Infantry_Shot: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Starfy: bit = 22; table = ItemSwitchTable_Assist; break;
    case Item_Assist_War_Tank: bit = 23; table = ItemSwitchTable_Assist; break;
    case Item_Assist_War_Tank_Shot: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Tingle: bit = 24; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Lakitu_Spiny: bit = -1; table = ItemSwitchTable_Assist; break;
    case Item_Assist_Waluigi: bit = 25; table = ItemSwitchTable_Assist; break;
    case Item_Assist_DrWright: bit = 26; table = ItemSwitchTable_Assist; break;
    case Item_Assist_DrWright_Building: bit = -1; table = ItemSwitchTable_Assist; break;
    }
    bool enabled = true;
    if (bit != -1) {
        u32 value = 0;
        switch (table) {
        case ItemSwitchTable_Item:
            if (bit < 32) {
                value = static_cast<u32>(m_item.m_mask);
            } else {
                value = static_cast<u32>(m_item.m_mask >> 32);
                bit -= 32;
            }
            break;
        case ItemSwitchTable_Pokemon:
            value = m_pokemon.m_mask;
            break;
        case ItemSwitchTable_Assist:
            value = m_assist.m_mask;
            break;
        }
        enabled = (value & (1 << bit)) != 0;
    }
    return enabled;
}

// TODO: clean up, give variables real names
namespace jj_800557F8 {
extern "C" void* getGlobalRecordGameDatap__10GameGlobalFv(void*);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_800557F8(s32 arg0, s32 arg1, s32 arg2) {
    s32 off = arg2 * 0xCC;
    s32 base = (arg0 - 1) * 0x264;
    s32 sh = arg1 * 4;
    s32 i;
    for (i = arg2; i < 3; i++) {
        u32 t = (u32)getGlobalRecordGameDatap__10GameGlobalFv(g_GameGlobal);
        t = t + base;
        t = t + off;
        u32 v = *(u32*)(t + sh + 0x32C);
        if ((v >> 30) != 0) {
            return 1;
        }
        off += 0xCC;
    }
    return 0;
}
}

namespace jj_80055888 {
extern "C" void* getGlobalRecordGameDatap__10GameGlobalFv(void*);
extern "C" void* g_GameGlobal;

// TODO: clean up, give variables real names
inline u32 findEntry(s32 a, s32 b, s32 i) {
    for (s32 j = b; j < 3; j++) {
        u32* p = (u32*)((u8*)getGlobalRecordGameDatap__10GameGlobalFv(g_GameGlobal) + 0x32c + (a - 1) * 0x264 + j * 0xcc + i * 4);
        if (*p >> 30) return 1;
    }
    return 0;
}

// TODO: clean up, give variables real names
extern "C" s32 fn_80055888(s32 a, s32 b) {
    s32 count = 0;
    for (s32 i = 0; i < 0x33; i++) {
        if (findEntry(a, b, i) == 1) count++;
    }
    return count;
}
}

// TODO: clean up, give variables real names
namespace jj_80056184 {
struct ItemFlags { int unk0, unk4, unk8, unkC; };
extern "C" {
extern ItemFlags lbl_8042D098;
extern ItemFlags lbl_804977E0;
extern u32 gmCheckAssistKindUseEnable__Fi(u8);
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
ItemFlags* fn_80056184(void) {
    int* src = (int*)&lbl_8042D098;
    int* dst = (int*)&lbl_804977E0;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    ItemFlags* p = &lbl_804977E0;
    if (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0x13) != 1) p->unk0 &= 0xFFFFBFFF;
    if (gmCheckAssistKindUseEnable__Fi(0) == 0) p->unkC &= 0xFFFFFFF7;
    if (gmCheckAssistKindUseEnable__Fi(1) == 0) p->unkC &= 0xFFF7FFFF;
    if (gmCheckAssistKindUseEnable__Fi(2) == 0) p->unkC &= 0xFF7FFFFF;
    if (gmCheckAssistKindUseEnable__Fi(3) == 0) p->unkC &= 0xFFFFFFFD;
    if (gmCheckAssistKindUseEnable__Fi(4) == 0) p->unkC &= 0xFFFFFFFB;
    if (gmCheckAssistKindUseEnable__Fi(5) == 0) p->unkC &= 0xFFDFFFFF;
    return p;
}
}
}

namespace jj_80055DD4 {

struct ItemFlags { int unk0, unk4, unk8, unkC; };

extern "C" {
extern ItemFlags lbl_8042C828[];
extern ItemFlags lbl_804977E0;
extern u32 gmCheckAssistKindUseEnable__Fi(u8);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
ItemFlags* fn_80055DD4(int arg0) {
    int* src = (int*)&lbl_8042C828[arg0];
    int* dst = (int*)&lbl_804977E0;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    ItemFlags* p = &lbl_804977E0;
    if (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0x13) != 1)
        p->unk0 &= 0xFFFFBFFF;
    if (gmCheckAssistKindUseEnable__Fi(0) == 0) p->unkC &= 0xFFFFFFF7;
    if (gmCheckAssistKindUseEnable__Fi(1) == 0) p->unkC &= 0xFFF7FFFF;
    if (gmCheckAssistKindUseEnable__Fi(2) == 0) p->unkC &= 0xFF7FFFFF;
    if (gmCheckAssistKindUseEnable__Fi(3) == 0) p->unkC &= 0xFFFFFFFD;
    if (gmCheckAssistKindUseEnable__Fi(4) == 0) p->unkC &= 0xFFFFFFFB;
    if (gmCheckAssistKindUseEnable__Fi(5) == 0) p->unkC &= 0xFFDFFFFF;
    return p;
}
}
}

namespace jj_80056064 {

struct ItemFlags { int unk0, unk4, unk8, unkC; };

extern "C" {
extern ItemFlags lbl_8042CFB8[];
extern ItemFlags lbl_804977E0;
extern u32 gmCheckAssistKindUseEnable__Fi(u8);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
ItemFlags* fn_80056064(int arg0) {
    int* src = (int*)&lbl_8042CFB8[arg0];
    int* dst = (int*)&lbl_804977E0;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    ItemFlags* p = &lbl_804977E0;
    if (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0x13) != 1)
        p->unk0 &= 0xFFFFBFFF;
    if (gmCheckAssistKindUseEnable__Fi(0) == 0) p->unkC &= 0xFFFFFFF7;
    if (gmCheckAssistKindUseEnable__Fi(1) == 0) p->unkC &= 0xFFF7FFFF;
    if (gmCheckAssistKindUseEnable__Fi(2) == 0) p->unkC &= 0xFF7FFFFF;
    if (gmCheckAssistKindUseEnable__Fi(3) == 0) p->unkC &= 0xFFFFFFFD;
    if (gmCheckAssistKindUseEnable__Fi(4) == 0) p->unkC &= 0xFFFFFFFB;
    if (gmCheckAssistKindUseEnable__Fi(5) == 0) p->unkC &= 0xFFDFFFFF;
    return p;
}
}
}

namespace jj_80053078 {
extern "C" {
extern void* g_GameGlobal;
unsigned int* getGlobalRecordVsTimeMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordVsStockMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordVsCoinMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordVsHpMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordOnlineVsTimeMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordOnlineVsStockMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordOnlineVsCoinMeleeCountDatap__10GameGlobalFv(void*);
unsigned int* getGlobalRecordVsResetMeleeCountDatap__10GameGlobalFv(void*);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_80053078(int a, int b, int c, int d, unsigned int* p) {
    p = 0;
    if ((unsigned char)(b + 0xF7) <= 1U) {
        if (d == 0) p = getGlobalRecordVsResetMeleeCountDatap__10GameGlobalFv(g_GameGlobal);
    } else if (c != 0) {
        p = getGlobalRecordVsHpMeleeCountDatap__10GameGlobalFv(g_GameGlobal);
    } else if (d != 0) {
        switch (a) {
        case 0:
        default: p = getGlobalRecordOnlineVsTimeMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        case 1: p = getGlobalRecordOnlineVsStockMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        case 2: p = getGlobalRecordOnlineVsCoinMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        }
    } else {
        switch (a) {
        case 0:
        default: p = getGlobalRecordVsTimeMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        case 1: p = getGlobalRecordVsStockMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        case 2: p = getGlobalRecordVsCoinMeleeCountDatap__10GameGlobalFv(g_GameGlobal); break;
        }
    }
    if (p != 0) {
        unsigned int v = *p;
        unsigned int n = 0x05F5E0FFU;
        if (v <= 0x05F5E0FEU) n = v + 1;
        *p = n;
    }
}
}

namespace jj_80055EF4 {

struct ItemFlags { int unk0, unk4, unk8, unkC; };

extern "C" {
extern ItemFlags lbl_8042C958[];
extern ItemFlags lbl_8042CC88[];
extern ItemFlags lbl_804977E0;
extern u32 gmCheckAssistKindUseEnable__Fi(u8);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
ItemFlags* fn_80055EF4(int arg0, int arg1) {
    if (arg1 == 1) {
        int* src = (int*)&lbl_8042C958[arg0];
        int* dst = (int*)&lbl_804977E0;
        *dst++ = *src++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    if (arg1 == 2) {
        int* src = (int*)&lbl_8042CC88[arg0];
        int* dst = (int*)&lbl_804977E0;
        *dst++ = *src++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    ItemFlags* p = &lbl_804977E0;
    if (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0x13) != 1)
        p->unk0 &= 0xFFFFBFFF;
    if (gmCheckAssistKindUseEnable__Fi(0) == 0) p->unkC &= 0xFFFFFFF7;
    if (gmCheckAssistKindUseEnable__Fi(1) == 0) p->unkC &= 0xFFF7FFFF;
    if (gmCheckAssistKindUseEnable__Fi(2) == 0) p->unkC &= 0xFF7FFFFF;
    if (gmCheckAssistKindUseEnable__Fi(3) == 0) p->unkC &= 0xFFFFFFFD;
    if (gmCheckAssistKindUseEnable__Fi(4) == 0) p->unkC &= 0xFFFFFFFB;
    if (gmCheckAssistKindUseEnable__Fi(5) == 0) p->unkC &= 0xFFDFFFFF;
    return p;
}
}
}

// TODO: clean up, give variables real names
namespace jj_8005541C {


extern "C" int fn_8005541C() {
    GameGlobal* g = g_GameGlobal;
    unsigned char* rule = (unsigned char*)g->m_setRule;
    signed char* mode = (signed char*)g->m_modeMelee;
    unsigned char* chars = (unsigned char*)g->m_selCharData;

    switch (rule[7]) {
    default:
    case 0:
        mode[0] = -1;
        return 0;

    case 1:
        mode[0] = -1;
        return 1;

    case 2: {
        int index = mode[0];
        int found = 0;
        if (index == -1) {
            index = 0;
        } else {
            index = index + 1;
        }

        for (int i = 0; i != 4; i++) {
            int n = (index + i) % 4;
            if (chars[n * 0x5c + 0xb9] == 0) {
                index = n;
                found = 1;
                break;
            }
        }

        if (!found) {
            index = -1;
        }
        mode[0] = index;
        return 0;
    }

    case 3:
        mode[0] = -1;
        return 2;

    case 4: {
        signed char n = mode[2];
        int index = -1;
        if (n != -1) {
            unsigned char* row = chars + n * 0x5c;
            if (row[0xb9] == 0) {
                index = n;
            }
        }
        mode[0] = index;
        return 0;
    }
    }
}
}

namespace jj_80053C34 {
struct Player { char pad[0x25]; u8 type; char pad26[3]; u8 value; char pad2a[9]; u8 rank; char rest[0x278]; };
struct Mode { char pad[5]; u8 mode; };
struct Global { char pad[0x18]; Player* players; Mode* mode; };
extern "C" Global* g_GameGlobal;
extern "C" u16* getVsModeAutoHandiPlayerVal__10GameGlobalFii(void*, int, int);
// TODO: clean up, give variables real names
extern "C" void fn_80053C34() {
    Player* players = g_GameGlobal->players;
    if (g_GameGlobal->mode->mode == 1) {
        int count = 0;
        Player* p = players;
        u16* scores[4] = {0, 0, 0, 0};
        u16** score = scores;
        int order[4];
        int* out = order;
        for (int i = 0; i < 4; i++, p++, score++) {
            if (p->type != 3) {
                count++;
                *score = getVsModeAutoHandiPlayerVal__10GameGlobalFii(g_GameGlobal, i, p->value);
                if (p->rank != 0) *out++ = i;
            }
        }
        int exempt = -1;
        if (count == 4) {
            if (*scores[order[0]] < *scores[order[1]]) { int temp = order[0]; order[0] = order[1]; order[1] = temp; }
            if (*scores[order[0]] < *scores[order[2]]) { int temp = order[0]; order[0] = order[2]; order[2] = temp; }
            if (*scores[order[1]] < *scores[order[2]]) { int temp = order[1]; order[1] = order[2]; order[2] = temp; }
            if (*scores[order[0]] == *scores[order[1]] && players[order[0]].rank < players[order[1]].rank) { int temp = order[0]; order[0] = order[1]; order[1] = temp; }
            if (*scores[order[0]] == *scores[order[2]] && players[order[0]].rank < players[order[2]].rank) { int temp = order[0]; order[0] = order[2]; order[2] = temp; }
            if (*scores[order[1]] == *scores[order[2]] && players[order[1]].rank < players[order[2]].rank) { int temp = order[1]; order[1] = order[2]; order[2] = temp; }
            exempt = order[2];
        }
        score = scores;
        for (int i = 0; i < 4; players++, score++, i++) {
            u16* entry;
            if (players->type != 3 && (entry = *score) != 0) {
                u16 value = *entry;
                if (players->rank == 0) {
                    value += 20;
                    if (value > 300) value = 300;
                } else {
                    switch (count) {
                    case 2:
                        if (value >= 20) value -= 20;
                        else value = 0;
                        break;
                    case 3:
                    case 4:
                        if (i != exempt) value = value >= 10 ? (u16)(value - 10) : 0;
                        break;
                    }
                }
                *entry = value;
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_80054034 {
extern "C" int gmRetKetsuRankFromResult__FP12gmResultInfo(void*);
extern "C" int fn_80054034(void* p) {
    unsigned char* base = (unsigned char*)p;
    int val = gmRetKetsuRankFromResult__FP12gmResultInfo(p);
    unsigned char* e;
    bool matched[4];
    unsigned char* bp;
    bool* m;
    unsigned char* entry;
    int b;
    int i;
    int cnt;
    unsigned char* scanEntry;
    int scanIndex;
    int best = 4;
    int found = 0;
    if (base[2] == 1) {
        e = base + 0x24;
        entry = e;
        m = matched;
        for (i = 0; i < 4; entry += 0x2AC, m++, i++) {
            if (entry[1] != 3 && val == (int)*(base + entry[6] * 0x30 + 0x1304)) {
                found = 1;
                best = i;
                *m = 1;
            } else {
                *m = 0;
            }
        }
    } else {
        e = base + 0x24;
        entry = e;
        m = matched;
        for (i = 0; i < 4; entry += 0x2AC, m++, i++) {
            if (entry[1] != 3 && (int)entry[0xE] == val) {
                if (best != 4) found = 1;
                if (best == 4) best = i;
                *m = 1;
            } else {
                *m = 0;
            }
        }
    }
    if (!found) return best;
    {
    scanEntry = e;
    m = matched;
    b = 4;
    for (scanIndex = 0; scanIndex < 4; m++, scanEntry += 0x2AC, scanIndex++) {
        if (*m) {
            if (b == 4)
                b = scanIndex;
            else if (*(unsigned int*)(base + b * 0x2AC + 0x24 + 16) > *(unsigned int*)(scanEntry + 16))
                b = scanIndex;
            bp = base + b * 0x2AC + 0x24;
        }
    }
    cnt = 0;
    scanEntry = e;
    for (i = 0; i < 4; i++, scanEntry += 0x2AC) {
        if (matched[i] && b != i) {
            if (*(unsigned int*)(scanEntry + 16) == *(unsigned int*)(bp + 16))
                cnt++;
            else
                matched[i] = false;
        }
    }
    if (!cnt) return b;
    }
    {
    scanEntry = e;
    m = matched;
    b = 4;
    for (scanIndex = 0; scanIndex < 4; m++, scanEntry += 0x2AC, scanIndex++) {
        if (*m) {
            if (b == 4)
                b = scanIndex;
            else if (*(unsigned int*)(base + b * 0x2AC + 0x24 + 20) < *(unsigned int*)(scanEntry + 20))
                b = scanIndex;
            bp = base + b * 0x2AC + 0x24;
        }
    }
    cnt = 0;
    scanEntry = e;
    for (i = 0; i < 4; i++, scanEntry += 0x2AC) {
        if (matched[i] && b != i) {
            if (*(unsigned int*)(scanEntry + 20) == *(unsigned int*)(bp + 20))
                cnt++;
            else
                matched[i] = false;
        }
    }
    if (!cnt) return b;
    }
    {
    scanEntry = e;
    m = matched;
    b = 4;
    for (scanIndex = 0; scanIndex < 4; m++, scanEntry += 0x2AC, scanIndex++) {
        if (*m) {
            if (b == 4)
                b = scanIndex;
            else if (*(unsigned int*)(base + b * 0x2AC + 0x24 + 464) > *(unsigned int*)(scanEntry + 464))
                b = scanIndex;
            bp = base + b * 0x2AC + 0x24;
        }
    }
    cnt = 0;
    scanEntry = e;
    for (i = 0; i < 4; i++, scanEntry += 0x2AC) {
        if (matched[i] && b != i) {
            if (*(unsigned int*)(scanEntry + 464) == *(unsigned int*)(bp + 464))
                cnt++;
            else
                matched[i] = false;
        }
    }
    if (!cnt) return b;
    }
    {
    scanEntry = e;
    m = matched;
    b = 4;
    for (scanIndex = 0; scanIndex < 4; m++, scanEntry += 0x2AC, scanIndex++) {
        if (*m) {
            if (b == 4)
                b = scanIndex;
            else if (*(unsigned int*)(base + b * 0x2AC + 0x24 + 652) < *(unsigned int*)(scanEntry + 652))
                b = scanIndex;
            bp = base + b * 0x2AC + 0x24;
        }
    }
    cnt = 0;
    scanEntry = e;
    for (i = 0; i < 4; i++, scanEntry += 0x2AC) {
        if (matched[i] && b != i) {
            if (*(unsigned int*)(scanEntry + 652) == *(unsigned int*)(bp + 652))
                cnt++;
            else
                matched[i] = false;
        }
    }
    if (!cnt) return b;
    }
    for (i = 0; i < 4; i++) {
        if (matched[i]) return i;
    }
    return 0;
}
}
