#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_homerun.h>
#include <sr/sr_common.h>
#include <types.h>

sqHomerun* sqHomerun::create() {
    return new (Heaps::GlobalMode) sqHomerun("sqHomerun");
}

void sqHomerun::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        m_state = 7;
    } else {
        m_state = 0;
        g_GameGlobal->initSelCharData();
        m_savedAppFlag = g_gfApplication->unk110[0] != 0;
    }
    m_restartFlag = 0;
}

extern "C" void fn_1_3D2D8();
extern "C" s32 gmGetMenuDecisionPad__Fv();
extern "C" void gmAddSingleTimeAll__FUlUl(u32 a, s32 b);
extern "C" void fn_1_34FA0(sqHomerun* self);
extern "C" void fn_1_350F8(sqHomerun* self);

// The sequence of the Home-Run Contest: character select, the contest melee for each player (or team) in turn and the
// result; m_nextState is where the memory change goes on.
void sqHomerun::setNext() {
    char* p;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        case 0:
            g_gfApplication->unk110[0] = 0;
            m_state = 8;
            m_nextState = 1;
            m_memoryLayout = 13;
            repeat = 1;
            break;
        case 1:
            fn_1_3D2D8();
            g_gfApplication->unk110[0] = 0;
            mgr->setNextScene("scSelctCharacter", 0);
            *(u8*)(((char*)g_GameGlobal->m_selCharData) + 8) = 1;
            *(u8*)(((char*)g_GameGlobal->m_selCharData) + 4) = 8;
            p = ((char*)g_GameGlobal->m_selCharData);
            *(u8*)p = gmGetMenuDecisionPad__Fv() + 1;
            m_state = 2;
            break;
        case 2:
            switch (mgr->unk1) {
            case 0:
                g_gfApplication->unk110[0] = m_savedAppFlag;
                mgr->setNextSequence("sqMenuMain", 0xa);
                m_state = 0xa;
                break;
            case 1:
                m_state = 3;
                repeat = 1;
                break;
            }
            break;
        case 3:
            setupRound();
            m_state = 8;
            repeat = 1;
            m_nextState = 4;
            m_memoryLayout = 10;
            break;
        case 4:
            g_gfApplication->unk110[0] = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 5;
            break;
        case 5: {
            g_gfApplication->unk110[0] = 0;
            s32 n = (m_isCombi != 0) + 1;
            gmAddSingleTimeAll__FUlUl(*(u32*)(((char*)g_GameGlobal->m_resultInfo) + 0x1384) / 60, n);
            switch (mgr->unk1) {
            case 2:
            default:
                m_restartFlag = 1;
                setupRound();
                m_state = 4;
                break;
            case 3:
                m_nextState = 6;
                break;
            case 1:
                if (*(u8*)(((char*)g_GameGlobal->m_resultInfo) + 0x1378) == 9) {
                    m_nextState = 1;
                    break;
                }
                {
                    s32 t = m_turn + 1;
                    m_turn = t;
                    if (m_isSingle == 0 && m_isCombi == 0 && m_playerCount > t) goto d1c;
                    if (m_isSingle != 0 || m_isCombi != 0 || m_round >= 1) goto d14;
                    m_turn = 0;
                    m_round = m_round + 1;
                    goto d1c;
                d14:
                    m_nextState = 6;
                    goto d28;
                d1c:
                    m_state = 4;
                    fn_1_34FA0(this);
                }
                break;
            }
        d28:
            if ((s32)m_state != 4) {
                m_state = 8;
                m_memoryLayout = 13;
            }
            repeat = 1;
            break;
        }
        case 6:
            mgr->setNextSequence("sqPrizeCheck", 0xd);
            break;
        case 7:
            m_state = 8;
            m_nextState = 1;
            m_memoryLayout = 13;
            repeat = 1;
            break;
        case 8:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 9;
            break;
        case 9:
            repeat = 1;
            m_state = m_nextState;
            break;
        }
    }
}

void sqHomerun::exit() { }

extern "C" void sqWriteMetamorphosisHumanFighter__Fv();
extern "C" void fn_8010F960(u16, void*, void*, int);
extern "C" void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);

// HYPOTHESIS: sets up the melee of the next turn: counts the players that take part, decides between single, combi and
// versus play and lets fn_1_350F8 / fn_1_34FA0 fill the fighters.
void sqHomerun::setupRound() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    u8* sel = (u8*)g_GameGlobal->m_selCharData;
    gmMeleeInitData* init = &melee->m_meleeInitData;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(melee);
    int count = 0;
    m_turn = count;
    m_playerCount = count;
    m_round = count;
    u8* p = sel;
    for (int i = 0; i < 4; i++, p += 0x5c) {
        if (p[0xb9] != 3) {
            m_playerCount++;
        }
    }
    int one = (m_playerCount == 1);
    m_isSingle = one;
    int flag = !one && sel[1] == 0;
    m_isCombi = flag;
    if (flag) {
        fn_1_350F8(this);
    } else {
        fn_1_34FA0(this);
    }
    init->m_gameMode = 9;
    init->m_stageKind = 0x34;
    *(u8*)&init->m_isTeams = m_isCombi != 0;
    init->m_gameRule = 1;
    init->m_timeLimitFrames = 600;
    init->m_scoreDisplay = false;
    init->m_0x3_2 = false;
    init->m_0x10 = 0;
    // BYTES: plain byte copies (a bool member would normalise the value)
    *(u8*)&init->m_isHomerunSingle = m_isSingle;
    *(u8*)&init->m_isHomerunCombi = m_isCombi;
    init->m_homerunTeamA = m_turn;
    init->m_homerunTeamB = m_round;
    init->m_0x2_4 = true;
    init->m_homerunScoreA = 0;
    init->m_homerunScoreB = 0;
    init->m_homerunScoreBest = 0;
    *(int*)((u8*)init + 0x74) = 0; // BYTES: the word after the Home-Run Contest records has no member yet
    u32* itSwitch = (u32*)&init->m_itSwitch; // BYTES: the four words are cleared one by one (1, 0, 2, 3)
    itSwitch[1] = 0;
    itSwitch[0] = 0;
    itSwitch[2] = 0;
    itSwitch[3] = 0;
    init->m_itemFrequency = 0;
    if (m_restartFlag) {
        m_restartFlag = 0;
        sqWriteMetamorphosisHumanFighter__Fv();
    }
    fn_8010F960(init->m_stageKind, (u8*)melee + 0x1c, (u8*)melee + 0x5c, 0);
}

extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
extern "C" int getFighterColorFileNo__6muMenuFii(int, int);

// Picks the player that has the turn in the Home-Run Contest (m_turn indexes the players that take part, in select order)
// and gives that player's melee slot the stock (-1); the other fighters are copied as they are.
// TODO(match): 99.24%; the original keeps the loop counter in r28 and `self` in r27 (ours are swapped). About 160
// declaration orders of the locals were tried.
// BYTES: the copy walks the select data and the melee data as byte arrays (a typed gmPlayerInitData walk compiles to a
// pointer increment instead of the fixed offsets of the original).
extern "C" void fn_1_34FA0(sqHomerun* self) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    u8* src = (u8*)g_GameGlobal->m_selCharData;
    u8 costume;
    u8* dst;
    int chosen;
    int i;
    int order[4];
    int* out = order;
    for (int i = 0; i < 4; i++) {
        if (reinterpret_cast<gmSelCharData*>(src)->m_playersInitData[i].m_state != 3) {
            *out++ = i;
        }
    }
    chosen = order[self->m_turn];
    dst = (u8*)melee;
    for (i = 0; i < 4; i++) {
        int character = src[0xb8];
        dst[0x98] = character;
        dst[0x99] = src[0xb9];
        dst[0xa3] = src[0xc3];
        costume = src[0xbd];
        int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(character);
        dst[0x9d] = kind == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(kind, costume);
        dst[0x9e] = src[0xbd];
        dst[0xb0] = src[0xd0];
        dst[0x9f] = src[0xbf];
        dst[0x9a] = i;
        dst[0x9c] = i == chosen ? -1 : 0;
        src += 0x5c;
        dst += 0x5c;
    }
    melee->m_meleeInitData.m_homerunTeamA = self->m_turn;
    melee->m_meleeInitData.m_homerunTeamB = self->m_round;
    melee->m_meleeInitData.m_numPlayers = 2;
}
// TODO: clean up, give variables real names
namespace jj_350F8 {
extern "C" {
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void fn_1_350F8(sqHomerun*) {
    int costume;
    GameGlobal* gg = g_GameGlobal;
    unsigned char* dest = (unsigned char*)gg->m_modeMelee;
    unsigned char* src = (unsigned char*)gg->m_selCharData;
    unsigned char* d = dest;
    int i = 0;
    int minusone = -1;
    int zero = 0;
    for (; i < 4; i++) {
        int kind = src[0xb8];
        d[0x98] = kind;
        d[0x99] = src[0xb9];
        d[0xa3] = zero;
        costume = src[0xbd];
        int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
        int color;
        if (m == 0x28) {
            color = 0;
        } else {
            color = getFighterColorFileNo__6muMenuFii(m, costume);
        }
        d[0x9d] = color;
        d[0x9e] = src[0xbd];
        d[0xb0] = src[0xd0];
        d[0x9f] = src[0xbf];
        d[0x9a] = i;
        *((signed char*)(d + 0x9c)) = -1;
        src += 0x5c;
        d += 0x5c;
    }
    ((gmGlobalModeMelee*)dest)->m_meleeInitData.m_isTeamAttack = false;
    ((gmGlobalModeMelee*)dest)->m_meleeInitData.m_numPlayers = 3;
}
}
}

