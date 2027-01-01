#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <sc/sc_prize_info.h>
#include <sq/sq_prize_check.h>
#include <sr/sr_common.h>
#include <types.h>

void gmCheckChallengerToVsMelee();
void gmCheckHideCondition();
void gmInitGlobalModeMelee(gmGlobalModeMelee* mode);
extern "C" void fn_800569F8(int info); // gmActionOpenInfo

// HYPOTHESIS: the names of the variables.
static int s_challenger;                // the challenger that waits for a fight
static gfSceneManager* s_sceneManager;
static scPrizeInfo* s_prizeInfo;        // the scene that shows the prizes
static bool s_isListFull;               // more prizes are left than the scene can show
static int s_numPrizes;                 // how many prizes were added
static bool s_isModeMeleeClear;         // the match data was already reset

// The sequence that comes next, by the mode the prize check was started from.
struct sqPrizeCheckNext {
    const char* m_name;
    int m_param;
};

static sqPrizeCheckNext s_nextSequences[24] = {
    { "sqVsMelee", 0xFF },
    { "sqVsMelee", 0xFF },
    { "sqSpMelee", 0xFF },
    { "sqSpMelee", 0xFF },
    { "sqMenuMain", 2 },
    { "sqMenuMain", 0x20 },
    { "sqSingleSimple", 0xFF },
    { "sqSingleSimple", 0xFF },
    { "sqMenuMain", 5 },
    { "sqSingleAllstar", 0xFF },
    { "sqEvent", 0xFF },
    { "sqKumite", 0xFF },
    { "sqKumite", 0xFF },
    { "sqHomerun", 0xFF },
    { "sqSingleBoss", 0xFF },
    { "sqSingleBoss", 0xFF },
    { "sqTargetBreak", 0xFF },
    { "sqMenuMain", 0x13 },
    { "sqMenuMain", 0x14 },
    { "sqMenuMain", 0x23 },
    { "sqTitle", 0 },
    { "sqTraining", 0xFF },
    { "sqMenuMain", 0xD },
};

// Bit number to (word, mask) with signed arithmetic, as in gm_common.cpp.
// HYPOTHESIS: a one-line getter for the word index; its result is kept in a local before the word is read (with the
// index written out in the two functions below, the registers of checkPrizeInfo differ).
static inline int sqBitWord(int bit) {
    return bit / 32;
}

static inline u32 sqCheckBit(const u32* bits, int bit) {
    int word = sqBitWord(bit);
    return (bits[word] & (1 << (bit % 32))) != 0;
}

static inline void sqSetBit(u32* bits, int bit) {
    int const& word = bit / 32; // MATCH-ONLY: the reference decides the registers of the word and the mask
    bits[word] |= 1 << (bit % 32);
}

namespace {

bool setPrizeInfoData(int info);

}

sqPrizeCheck* sqPrizeCheck::create() {
    return new (Heaps::GlobalMode) sqPrizeCheck("sqPrizeCheck");
}

void sqPrizeCheck::start() {
    m_startParam = gfSceneManager::getInstance()->unk31C;
    s_isModeMeleeClear = false;
    if (s_sceneManager == nullptr) {
        s_sceneManager = gfSceneManager::getInstance();
    }
    switch (m_startParam) {
    case 23:
        m_step = Step_CheckClearGetter;
        gmCheckHideCondition();
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 7:
    case 9:
    case 12:
    case 15:
    case 17:
    case 19:
    case 21:
    case 22:
        m_mode = m_startParam;
        gmCheckHideCondition();
        m_step = Step_CheckClearGetter;
        break;
    case 18:
    case 20:
        m_mode = m_startParam;
        gmCheckHideCondition();
        m_step = Step_CheckPrize;
        break;
    case 0:
    case 2:
        m_mode = m_startParam;
        gmCheckHideCondition();
        gmCheckChallengerToVsMelee();
        m_step = Step_Init;
        break;
    default:
        m_mode = m_startParam;
        gmCheckHideCondition();
        m_step = Step_Init;
        break;
    }
}

// Whether a challenger was found that was not fought yet. The flags have three bits for each of the 14 challengers.
static inline bool sqCheckChallenger() {
    u32* flags = g_GameGlobal->getCharaAppFlag();
    for (int i = 0; i < 14; i++) {
        if (!sqCheckBit(flags, i * 3 + 1) && sqCheckBit(flags, i * 3) == 1) {
            s_challenger = i;
            return true;
        }
    }
    return false;
}

// Whether a challenge was cleared that was not shown yet.
static inline bool sqCheckClearGetter() {
    u32* flags = reinterpret_cast<u32*>(g_GameGlobal->getClearGetAppFlag());
    for (int i = 0; i < 128; i++) {
        if (!isClearGetterOpen(i) && sqCheckBit(flags, i) == 1) {
            return true;
        }
    }
    return false;
}

// Resets the match data once, if the mode used it.
inline void sqPrizeCheck::clearModeMelee() {
    if (!s_isModeMeleeClear && checkModeMeleeClear()) {
        s_isModeMeleeClear = true;
        gmInitGlobalModeMelee(g_GameGlobal->m_modeMelee);
    }
}

void sqPrizeCheck::setNext() {
    bool isNext = true;
    while (isNext) {
        isNext = false;
        switch (m_step) {
        default:
            m_step = Step_Init;
        case Step_Init:
            m_step = Step_CheckChallenger;
            isNext = true;
            break;
        case Step_LoadMemory:
            s_sceneManager->setNextScene("scMemoryChange", m_nextLayout);
            m_step = Step_LoadMemoryEnd;
            break;
        case Step_LoadMemoryEnd:
            m_step = m_nextStep;
            isNext = true;
            break;
        case Step_CheckChallenger:
            if (sqCheckChallenger() == true) {
                m_step = Step_Challenger;
            } else {
                m_step = Step_CheckClearGetter;
            }
            isNext = true;
            break;
        case Step_Challenger:
            s_sceneManager->setNextSequence("sqChallenger", s_challenger);
            m_step = Step_End;
            break;
        case Step_CheckClearGetter:
            if (sqCheckClearGetter() == true) {
                m_step = Step_ClearGetterLoad;
            } else {
                m_step = Step_CheckPrize;
            }
            isNext = true;
            break;
        case Step_ClearGetterLoad:
            clearModeMelee();
            loadMemory(Step_ClearGetter, 2);
            isNext = true;
            break;
        case Step_ClearGetter:
            s_sceneManager->setNextScene("scClearGetter", 1);
            m_step = Step_ClearGetterEnd;
            break;
        case Step_ClearGetterEnd:
            m_step = Step_CheckPrize;
            isNext = true;
            break;
        case Step_CheckPrize:
            if (checkPrizeInfo() == true) {
                m_step = Step_PrizeLoad;
            } else {
                m_step = Step_NextSequence;
            }
            isNext = true;
            break;
        case Step_PrizeLoad:
            clearModeMelee();
            loadMemory(Step_Prize, 2);
            isNext = true;
            break;
        case Step_Prize:
            s_sceneManager->setNextScene("scPrizeInfo", 0);
            m_step = Step_PrizeEnd;
            break;
        case Step_PrizeEnd:
            if (s_isListFull == true) {
                m_step = Step_CheckPrize;
            } else {
                m_step = Step_NextSequence;
            }
            isNext = true;
            break;
        case Step_NextSequence:
            s_sceneManager->setNextSequence(s_nextSequences[m_mode].m_name, s_nextSequences[m_mode].m_param);
            m_step = Step_End;
            break;
        }
    }
}

void sqPrizeCheck::exit() { }

// Gives the scene of the prizes everything that was won and not shown yet: trophies, stickers, songs and notices.
// Returns whether there is something to show.
bool sqPrizeCheck::checkPrizeInfo() {
    bool hasPrize = false;
    s_prizeInfo = static_cast<scPrizeInfo*>(s_sceneManager->searchScene("scPrizeInfo"));
    s_prizeInfo->m_numPrizes = 0;
    s_isListFull = false;
    s_numPrizes = 0;

    int numFigures = gmGetFigMaxCount();
    for (int i = 0; i < numFigures; i++) {
        int id = gmFig_Index2Id(i);
        if (id >= 0 && gmCheckInfoFigure((u16)id) == true && !gmCheckInfoRefFigure((u16)id)) {
            hasPrize = true;
            scPrizeListEntry prize;
            prize.m_kind = 0;
            prize.m_shortId = id;
            if (s_prizeInfo->appendPrize(prize) == true) {
                gmSetFlagInfoRefFigure((u16)id, 1);
                s_numPrizes++;
            } else {
                s_isListFull = true;
                return true;
            }
        }
    }

    int numSeals = gmGetSealMaxCount();
    for (int i = 0; i < numSeals; i++) {
        int id = gmSeal_Index2Id(i);
        if (id >= 0 && gmCheckInfoSeal((u16)id) == true && !gmCheckInfoRefSeal((u16)id)) {
            hasPrize = true;
            scPrizeListEntry prize;
            prize.m_kind = 1;
            prize.m_shortId = id;
            if (s_prizeInfo->appendPrize(prize) == true) {
                gmSetFlagInfoRefSeal((u16)id, 1);
                s_numPrizes++;
            } else {
                s_isListFull = true;
                return true;
            }
        }
    }

    u32* songFlags = reinterpret_cast<u32*>(g_GameGlobal->getBGMAppFlag());
    for (int i = 0; i < 102; i++) {
        if (sqCheckBit(songFlags, i * 2) == 1) {
            // MATCH-ONLY: the bit after it is tested in place (registers).
            int const& word = (i * 2 + 1) / 32;
            u32 mask = 1 << ((i * 2 + 1) % 32);
            if (!(songFlags[word] & mask)) {
                hasPrize = true;
                u32 songId = gmGetBgmIDToHideBGMKind(static_cast<GmHideBGMKind>(i));
                scPrizeListEntry prize;
                prize.m_kind = 2;
                prize.m_id = songId;
                prize.m_flag = true;
                if (s_prizeInfo->appendPrize(prize) == true) {
                    sqSetBit(songFlags, i * 2 + 1);
                    s_numPrizes++;
                } else {
                    s_isListFull = true;
                    return true;
                }
            }
        }
    }

    gmGlobalRecord::InfoAppFlagData* infoFlags = g_GameGlobal->getInfoAppFlag();
    u32* infoBits = reinterpret_cast<u32*>(infoFlags);
    for (int i = 0; i < 128; i++) {
        int const& word = (i * 2 + 1) / 32;
        u32 mask = 1 << ((i * 2 + 1) % 32);
        if (!(infoBits[word] & mask) && sqCheckBit(infoBits, i * 2) == 1) {
            hasPrize = true;
            if (setPrizeInfoData(i) == true) {
                u32 date = gmGetDateCount();
                sqSetBit(infoBits, i * 2 + 1);
                infoFlags->m_recvTime[i] = date;
                fn_800569F8(i);
                s_numPrizes++;
            } else {
                s_isListFull = true;
                return true;
            }
        }
    }
    return hasPrize;
}

// Whether the mode uses the match data.
bool sqPrizeCheck::checkModeMeleeClear() {
    bool result = false;
    switch (m_mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 21:
        result = true;
        break;
    }
    return result;
}

namespace {

// Adds a notice to the prizes: a new fighter (3), or something else that was unlocked (4).
bool setPrizeInfoData(int info) {
    bool isAdded;
    if (info >= 0 && info <= 13) {
        int kinds[14] = { 0xB, 0x11, 9, 0x13, 0xA, 0x20, 0x26, 0x22, 0x14, 0x12, 0x27, 0x23, 0x24, 0x25 };
        scPrizeListEntry prize;
        prize.m_kind = 3;
        prize.m_id = kinds[info];
        isAdded = s_prizeInfo->appendPrize(prize);
    } else if (info >= 0x75 && info <= 0x7f) {
        int kinds[11] = { 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A };
        scPrizeListEntry prize;
        prize.m_kind = 4;
        prize.m_id = kinds[info - 0x75];
        isAdded = s_prizeInfo->appendPrize(prize);
    } else {
        scPrizeListEntry prize;
        prize.m_kind = 4;
        prize.m_id = info;
        isAdded = s_prizeInfo->appendPrize(prize);
    }
    return isAdded;
}

}
