#define SQ_ADVENTURE_IMPL // the character sets of gmAdvData as std::bitset
#include <sq/sq_bitset.h>
#include <mu/mu_adv_selchr_c.h>
#include <stdio.h>
#include <string.h>
#include <types.h>
#include <mu/mu_adv_selchr_b.h>
#include <mt/mt_prng.h>
#include <snd/snd_system.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <math.h>
#include <nw4r/math/math_arithmetic.h>
#include <mu/menu.h>
#include <nw4r/g3d/g3d_scnroot.h>
extern const int lbl_40_rodata_A20[];

// muMenuController::getControllerID(): the pad of the controller (below 0: there is none).
extern "C" int fn_800BA3D8(muMenuController* controller);
extern "C" float fn_40_3EFFC(int kind);
extern "C" void fn_40_41368(muAdvSelchrCTask* task, int second);

// The three Pokemon of the trainer.
extern const u8 lbl_40_rodata_A18[];

// muMenu::exchangeMuSelchkind2GmCharacterKind(int, int, int): the menu passes only the kind.
extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFi(int kind);
// muMenu::exchangeGmCharacterKind2MuSelchkind(int, int, int): the same the other way.
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);

// The init and main function of each step.
static const muAdvSelchrCTask::StepFunc sStepFuncs[muAdvSelchrCTask::Step_Count] = {
    {muAdvSelchrCTask::mainStepAppearInit, muAdvSelchrCTask::mainStepAppearMain},
    {muAdvSelchrCTask::mainStepSelectTeamInit, muAdvSelchrCTask::mainStepSelectTeamMain},
    {muAdvSelchrCTask::mainStepSelectCharInit, muAdvSelchrCTask::mainStepSelectCharMain},
    {muAdvSelchrCTask::mainStepSelectedInit, muAdvSelchrCTask::mainStepSelectedMain},
    {muAdvSelchrCTask::mainStepZombieInit, muAdvSelchrCTask::mainStepZombieMain},
};

// HYPOTHESIS: the static inlines below; the original expands each of these sequences in place, so their names are not known.
static inline MuObject* get(muAdvSelchrCTask* task, int i) {
    return task->m_objects[3 + i];
}
static inline MuObject* getF(muAdvSelchrCTask* task, int i) {
    return task->m_objects[13 + i];
}
static inline nw4r::g3d::ScnMdlExpand* getT(muAdvSelchrCTask* task, int i) {
    return task->m_expands[2 + i];
}
static inline MuObject* getObject(muAdvSelchrCTask* task, int i) {
    return task->m_objects[i];
}
static inline nw4r::g3d::ScnMdlExpand* getExpand(muAdvSelchrCTask* task, int i) {
    return task->m_expands[i];
}
static inline void pan(muAdvSelchrCTask* task, int team) {
    for (int i = 0; i < 10; i++) {
        MuObject* panel = get(task, i);
        if (i == team) {
            panel->m_scnMdl->SetPriorityDrawOpa(0x4C);
            panel->m_scnMdl->SetPriorityDrawXlu(0x4C);
        } else {
            panel->m_scnMdl->SetPriorityDrawOpa(i + 0x43);
            panel->m_scnMdl->SetPriorityDrawXlu(i + 0x43);
        }
    }
}
static inline int findEntry(muAdvSelchrCTask* task, int id) {
    for (int i = 0; i < task->m_numTeams; i++) {
        if (id == task->m_teams[i].m_id) {
            return i;
        }
    }
    return -1;
}
static inline float clampf(register float value, register float min, register float max) {
    register float low = nw4r::math::FSelect(value - min, value, min);
    return nw4r::math::FSelect(low - max, max, low);
}
// Takes the buffer of the file that the handle read (NULL when the read failed).
static inline void takeBuffer(void*& buffer, gfFileIOHandle* handle) {
    if (handle->getReturnStatus() == 0x15) {
        buffer = NULL;
    } else {
        buffer = handle->getBuffer();
        handle->release();
    }
}
static inline gfPadStatus getPadStatus(muMenuController* controller) {
    gfPadStatus status;
    int padNo = fn_800BA3D8(controller);
    if (padNo >= 0) {
        g_gfPadSystem->getSysPadStatus(padNo, &status);
    } else {
        memset(&status, 0, sizeof(status));
    }
    return status;
}
muAdvSelchrCTask* muAdvSelchrCTask::create(const u32* param, Heaps::HeapType instanceHeap, u32 resourceHeap) {
    muAdvSelchrCTask* task = new (instanceHeap) muAdvSelchrCTask();
    task->initProc(param, instanceHeap, resourceHeap);
    return task;
}

muAdvSelchrCTask::muAdvSelchrCTask()
    : gfTask("muAdvSelchrC", Category_Menu, 15, 8, true),
      m_unk700(static_cast<void*>(NULL)), m_unk704(static_cast<void*>(NULL)),
      m_unk708(static_cast<void*>(NULL)), m_unk70C(static_cast<void*>(NULL)), m_msg(0), m_step(Step_Appear), m_stepPrev(Step_Count),
      m_timer(0), m_teamCurPos(0), m_unkC20(true), m_state(0),
      unkC28(false), unkC29(false), unkC2A(false), unkC2B(false),
      unkC2C(false), unkC2D(false), unkC2E(false),
      m_pokeTrainerKind(CharKind_PokeTrainer), m_zeldaKind(CharKind_Zelda),
      m_samusKind(CharKind_Samus), m_result(0), m_loaded(false),
      m_instanceHeap(static_cast<Heaps::HeapType>(42)), m_resourceHeap(static_cast<Heaps::HeapType>(43)) {
    unk2C_b1 = false;
    memset(m_teams, 0, sizeof(m_teams) + sizeof(m_numTeams) + sizeof(m_unk6FC));
    m_unk700 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_unk704 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_unk708 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_unk70C = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    for (int index = 0; index < 137; index++) m_objects[index] = 0;
    for (int index = 0; index < 12; index++) m_expands[index] = 0;
    for (int player = 0; player < 2; player++) {
        for (int index = 0; index < 40; index++) m_players[player].m_members[index] = 0;
        m_players[player].m_count = 0;
        m_players[player].m_cursor = 0;
    }
    m_maxPick[0] = 0;
    m_maxPick[1] = 0;
}
void muAdvSelchrCTask::initProc(const u32* param, Heaps::HeapType instanceHeap, u32 resourceHeap) {
    // MATCH-ONLY: the constants of the unit start with these three.
    float unused = 0.0f;
    unused = 2.0f;
    unused = -2.0f;
    m_instanceHeap = instanceHeap;
    m_resourceHeap = static_cast<Heaps::HeapType>(resourceHeap);
    setMenuData(param);
    m_unk6FC = param[1];
    unkC28 = static_cast<const bool*>(static_cast<const void*>(&param[2]))[0];
    unkC29 = static_cast<const bool*>(static_cast<const void*>(&param[2]))[1];
    m_result = *static_cast<muAdvSelchrCResult* const*>(static_cast<const void*>(&param[6]));
    m_result->m_count = 0;
    unkC2A = static_cast<const bool*>(static_cast<const void*>(&param[2]))[2];
    if (unkC2A) {
        restoreResult();
    }
    fn_800B96E8(&m_players[0].m_controller, param[3] & 0xFF);
    if (static_cast<int>(param[4]) >= 0) {
        fn_800B96E8(&m_players[1].m_controller, param[4] & 0xFF);
    }
    if (static_cast<const bool*>(static_cast<const void*>(&param[5]))[0]) {
        unkC2B = true;
    }
    m_loaded = false;
    m_handles[0].readRequest("/menu/adventure/selchrc.brres", m_resourceHeap, 0, 0);
    m_handles[1].readRequest("/menu/adventure/selchrcd_common.brres", m_resourceHeap, 0, 0);
    m_handles[2].readRequest("/menu/adventure/selchr_common.brres", m_resourceHeap, 0, 0);
    m_handles[4].readRequest("/menu/msg/adv_selchrc.msbin", m_resourceHeap, 0, 0);
    if (unkC2B) {
        u8 isWide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
        m_handles[3].readRequest(isWide == 0 ? "/menu/defaultcamera/AdvMovie.brres" : "/menu/defaultcamera/AdvMovieWide.brres",
                                 m_resourceHeap, 0, 0);
    }
}
// Reads the picks of the last time back from the result.
void muAdvSelchrCTask::restoreResult() {
    int index;
    PlayerWork* work = &m_players[0];
    for (int i = 0; i < m_result->m_count; i++) {
        getCharTeam(&index, m_result->m_kind[i]);
        work->m_members[i] = index;
    }
    work->m_count = m_result->m_count;
    int team = getCharTeam(&index, m_result->m_cursorKind);
    work->m_cursor = index;
    m_teamCurPos = findEntry(this, team);
    if (m_result->m_count2 > 0) {
        getCharTeam(&index, m_result->m_kind2);
        m_players[1].m_members[0] = index;
    }
    m_players[1].m_count = m_result->m_count2;
    getCharTeam(&index, m_result->m_cursorKind2);
    m_players[1].m_cursor = index;
}
// HYPOTHESIS: the static inlines below. The menu kind of the index-th character of a set (CharKind_None: there are fewer).
static inline int getTeamMemberKind(const gmAdvData* adv, int team, int index) {
    int i;
    int count = 0;
    for (i = 0; i < 50; i++) {
        if (adv->unk48A8[team].test(i)) {
            if (count == index) {
                return exchangeGmCharacterKind2MuSelchkind__6muMenuFi(i);
            }
            count++;
        }
    }
    return muAdvSelchrCTask::CharKind_None;
}
// The same for the characters that have joined.
static inline int getOpenMemberKind(const gmAdvData* adv, int index) {
    int i;
    int count = 0;
    for (i = 0; i < 50; i++) {
        if (adv->unk4898.test(i)) {
            if (count == index) {
                return exchangeGmCharacterKind2MuSelchkind__6muMenuFi(i);
            }
            count++;
        }
    }
    return muAdvSelchrCTask::CharKind_None;
}
// The bit of each form of the characters that change form (0: another character).
static inline int getPokeTrainerFlag(int kind) {
    return kind == 0x1C ? 1 : kind == 0x1D ? 2 : kind == 0x1E ? 4 : 0;
}
static inline int getZeldaFlag(int kind) {
    return kind == muAdvSelchrCTask::CharKind_Zelda ? 1 : kind == 0xF ? 2 : 0;
}
static inline int getSamusFlag(int kind) {
    return kind == muAdvSelchrCTask::CharKind_Samus ? 1 : kind == 4 ? 2 : 0;
}
// Makes the teams of the menu. param[0] has a bit for each team of the adventure data that the menu shows; 0x400 puts all
// of them in one list, and 0 lists every character that has joined.
void muAdvSelchrCTask::setMenuData(const u32* param) {
    int team;
    int i;
    int count;
    int numTeams = 0;
    bool pokeTrainerSeen = false;
    bool zeldaSeen = false;
    bool samusSeen = false;
    if (param[0] != 0) {
        for (team = 0; team < 10; team++) {
            if (param[0] & (1 << team)) {
                for (i = 0; i < 40; i++) {
                    int kind = getTeamMemberKind(g_GameGlobal->m_advData, team, i);
                    if (kind == CharKind_None) {
                        break;
                    }
                    unkC2C |= getPokeTrainerFlag(kind);
                    unkC2D |= getZeldaFlag(kind);
                    unkC2E |= getSamusFlag(kind);
                }
            }
        }
        int count = 0;
        for (team = 0; team < 10; team++) {
            if (param[0] & (1 << team)) {
                if (param[0] & 0x400) {
                    m_teams[numTeams].m_id = 0;
                } else {
                    m_teams[numTeams].m_id = team;
                    count = 0;
                }
                for (i = 0; i < 40; i++) {
                    int kind = getTeamMemberKind(g_GameGlobal->m_advData, team, i);
                    if (kind == CharKind_None) {
                        break;
                    }
                    kind = normalizeCharKind(kind, &pokeTrainerSeen, &zeldaSeen, &samusSeen);
                    if (kind != CharKind_None) {
                        m_teams[numTeams].m_members[count] = kind;
                        count++;
                    }
                }
                if (!(param[0] & 0x400) && count > 0) {
                    m_teams[numTeams].m_count = count;
                    numTeams++;
                }
            }
        }
        if ((param[0] & 0x400) && count > 0) {
            m_teams[numTeams].m_count = count;
            numTeams++;
        }
        m_numTeams = numTeams;
    } else {
        for (i = 0; i < 40; i++) {
            int kind = getOpenMemberKind(g_GameGlobal->m_advData, i);
            if (kind == CharKind_None) {
                break;
            }
            unkC2C |= getPokeTrainerFlag(kind);
            unkC2D |= getZeldaFlag(kind);
            unkC2E |= getSamusFlag(kind);
        }
        m_teams[0].m_id = 0;
        count = 0;
        for (i = 0; i < 40; i++) {
            int kind = getOpenMemberKind(g_GameGlobal->m_advData, i);
            if (kind == CharKind_None) {
                break;
            }
            kind = normalizeCharKind(kind, &pokeTrainerSeen, &zeldaSeen, &samusSeen);
            if (kind != CharKind_None) {
                m_teams[0].m_members[count] = kind;
                count++;
            }
        }
        if (count > 0) {
            m_teams[0].m_count = count;
            numTeams = 1;
        }
        m_numTeams = numTeams;
    }
    if (unkC2D == 2) {
        m_zeldaKind = 0xF;
    } else {
        m_zeldaKind = CharKind_Zelda;
    }
    if (unkC2E == 2) {
        m_samusKind = 4;
    } else {
        m_samusKind = CharKind_Samus;
    }
    if (m_numTeams <= 0) {
        m_teams[0].m_id = 0;
        m_teams[0].m_members[0] = 0;
        m_teams[0].m_count = 1;
        m_numTeams = 1;
    }
}
// The trainer and the three Pokemon, Zelda and Sheik, Samus and Zero Suit Samus each take one entry: the first of a
// group keeps the group's first kind, the next ones of the same group give CharKind_None.
int muAdvSelchrCTask::normalizeCharKind(int kind, bool* pokeTrainerSeen, bool* zeldaSeen, bool* samusSeen) {
    // BYTES: each range test is one unsigned compare of the distance to the group's first kind (subi/cmplwi).
    if (static_cast<u32>(kind - CharKind_PokeTrainer) <= 3) {
        if (*pokeTrainerSeen) {
            return CharKind_None;
        }
        *pokeTrainerSeen = true;
        return CharKind_PokeTrainer;
    }
    if (static_cast<u32>(kind - CharKind_Zelda) <= 1) {
        if (*zeldaSeen) {
            return CharKind_None;
        }
        *zeldaSeen = true;
        return CharKind_Zelda;
    }
    if (static_cast<u32>(kind - CharKind_Samus) <= 1) {
        if (*samusSeen) {
            return CharKind_None;
        }
        *samusSeen = true;
        return CharKind_Samus;
    }
    return kind;
}

// HYPOTHESIS: the kind of each form of the trainer and the bit of unkC2C that says it is open.
static const u8 sPokes[4][2] = {{0x1B, 7}, {0x1C, 1}, {0x1D, 2}, {0x1E, 4}};

// The models of the three files of the menu.
static const muAdvSelchrBModel sMenuModels[4] = {
    {"MenAdvChrC0000_TopN", 2, 2, 0x43},
    {"MenAdvChrC0001_TopN", 3, 0xD, 0x43},
    {"MenAdvChrC0002_TopN", 0x35, 0x35, 0x4E},
    {"MenAdvChrC0003_TopN", 0x88, 0x88, 0x41},
};
static const muAdvSelchrBModel sMenuModels2[2] = {
    {"MenAdvChrCd0000_TopN", 1, 1, 0x42},
    {"MenAdvChrCd0001_TopN", 0xD, 0x35, 0x4D},
};
static const muAdvSelchrBModel sCommonModels[5] = {
    {"MenAdvChrCmn1000_TopN", 0, 0, 0x40},
    {"MenAdvChrCmn0000_TopN", 0x36, 0x36, 0x4F},
    {"MenAdvChrCmn0001_TopN", 0x37, 0x37, 0x4F},
    {"MenAdvChrCmn0002_TopN", 0x38, 0x60, 0x50},
    {"MenAdvChrCmn0002_TopN", 0x60, 0x88, 0x50},
};
// The groups: the first and the last index, the object with the model and how many children the group has.
static const u8 sGroups[3][4] = {{0, 0, 1, 1}, {1, 1, 2, 0xB}, {2, 0xC, 3, 0x52}};

// The team that has the character (the characters that change form are found by the group's first kind), and where
// in the team it is.
int muAdvSelchrCTask::getCharTeam(int* index, int kind) {
    // BYTES: the same unsigned range tests as normalizeCharKind.
    if (static_cast<u32>(kind - CharKind_PokeTrainer) <= 3) {
        kind = CharKind_PokeTrainer;
    }
    if (static_cast<u32>(kind - CharKind_Zelda) <= 1) {
        kind = CharKind_Zelda;
    }
    if (static_cast<u32>(kind - CharKind_Samus) <= 1) {
        kind = CharKind_Samus;
    }
    for (int team = 0; team < m_numTeams; team++) {
        for (int i = 0; i < m_teams[team].m_count; i++) {
            if (kind == m_teams[team].m_members[i]) {
                *index = i;
                return m_teams[team].m_id;
            }
        }
    }
    return 10;
}

int muAdvSelchrCTask::getTeamMember(int team, int index) {
    return m_teams[team].m_members[index];
}

// The kind of the member with the form that is shown for the characters that change form.
int muAdvSelchrCTask::getTeamMemberDetail(int team, int index) {
    int kind = m_teams[team].m_members[index];
    // BUG: the trainer is tested twice (the second test can never be true); the code without it does not match.
    // HYPOTHESIS: the original tested two names of the same kind.
    if (kind == CharKind_PokeTrainer) {
        return m_pokeTrainerKind;
    } else if (kind == CharKind_PokeTrainer) {
        return m_pokeTrainerKind;
    } else if (kind == CharKind_Zelda) {
        return m_zeldaKind;
    } else if (kind == CharKind_Samus) {
        return m_samusKind;
    }
    return kind;
}

int muAdvSelchrCTask::getNumTeamMember(int team) {
    return m_teams[team].m_count;
}

MuObject* muAdvSelchrCTask::getFaceObj(int team, int index) {
    return m_objects[m_teams[team].m_top + index + Obj_Face];
}

bool muAdvSelchrCTask::isPlayerJoined(int player) {
    return fn_800BA3D8(&m_players[player].m_controller) >= 0;
}

int muAdvSelchrCTask::getTeamCurPos() {
    return m_teamCurPos;
}

// How many lines of seven faces the team takes.
int muAdvSelchrCTask::getNumTeamLine(int team) {
    int lines = (m_teams[team].m_count + 6) / 7;
    return lines;
}

int muAdvSelchrCTask::getCharCursorPos(int player) {
    return m_players[player].m_cursor;
}

void muAdvSelchrCTask::setCharCursorPos(int player, int pos) {
    m_players[player].m_cursor = pos;
}

// Where the character at the position is in the picks of the player that picked it (-1: no player picked it).
int muAdvSelchrCTask::getMemberNumber(int pos) {
    // BYTES: the counter is declared before the pointer to the player's data (the register order needs it).
    int player = 0;
    PlayerWork* work = m_players;
    for (; player < 2; player++, work++) {
        if (isPlayerJoined(player)) {
            for (int i = 0; i < work->m_count; i++) {
                if (pos == work->m_members[i]) {
                    return i;
                }
            }
        }
    }
    return -1;
}

// Whether the cursor of the player can be on the position: nobody picked the character, and the cursors of the players
// before it are not on it.
bool muAdvSelchrCTask::canLocateCursor(int player, int pos) {
    if (getMemberNumber(pos) >= 0) {
        return false;
    }
    for (int i = player - 1; i >= 0; i--) {
        if (m_players[i].m_cursor == pos) {
            return false;
        }
    }
    return true;
}

// How many characters of the current team nobody picked.
int muAdvSelchrCTask::getNumFreeChar() {
    int count = 0;
    for (int pos = 0; pos < m_teams[m_teamCurPos].m_count; pos++) {
        if (getMemberNumber(pos) == -1) {
            count++;
        }
    }
    return count;
}

// Puts the cursor of the player on the face at the position.
void muAdvSelchrCTask::moveCharCursor(int player, int pos) {
    // MATCH-ONLY: the comma forms keep the two pointers in the original's registers where the function is expanded.
    nw4r::g3d::ScnMdlExpand* expand = (0, m_expands[static_cast<u32>(m_teamCurPos + 2)]);
    MuObject* cursor = (0, m_objects[player == 0 ? Obj_Cursor : Obj_Cursor2]);
    expand->Remove(cursor->m_sceneModel);
    char nodeName[8];
    sprintf(nodeName, "pos%02d", pos);
    expand->PushBack(cursor->m_sceneModel, nodeName);
}

// Shows the number of the pick of the player on the face at the position.
void muAdvSelchrCTask::dispNumber(int player, int pos, int number) {
    int base = player == 0 ? Obj_Number1 : Obj_Number2;
    MuObject* numberObj = getObject(this, base + number - 1);
    numberObj->setFrameTex(number);
    nw4r::g3d::ScnMdlExpand* expand = m_expands[static_cast<u32>(m_teamCurPos + 2)];
    char nodeName[8];
    sprintf(nodeName, "pos%02d", pos);
    expand->PushBack(numberObj->m_sceneModel, nodeName);
}

void muAdvSelchrCTask::removeNumber(int player, int number) {
    int base = Obj_Number2;
    if (player == 0) {
        base = Obj_Number1;
    }
    m_expands[static_cast<u32>(m_teamCurPos + 2)]->Remove(m_objects[base + number - 1]->m_sceneModel);
}

int muAdvSelchrCTask::mainStepSelectedMain(muAdvSelchrCTask* task) {
    if (++task->m_timer >= 2) {
        task->m_state = 2;
        return Step_Zombie;
    }
    return task->m_step;
}

void muAdvSelchrCTask::mainStepZombieInit(muAdvSelchrCTask* task) { }

int muAdvSelchrCTask::mainStepZombieMain(muAdvSelchrCTask* task) {
    return task->m_step;
}

bool muAdvSelchrCTask::isSelected() {
    if (m_step >= Step_Selected && m_stepPrev >= Step_Selected) {
        return true;
    }
    return false;
}

muAdvSelchrCTask::PlayerWork::PlayerWork() { }

muAdvSelchrCTask::PlayerWork::~PlayerWork() { }

int muAdvSelchrCTask::getDirButtonRepeat(int player) {
    return m_players[player].m_controller.m_trigger;
}

void muAdvSelchrCTask::mainStepSelectedInit(muAdvSelchrCTask* task) {
    int anim = 3;
    MuObject* object = task->m_objects[1];
    if (task->m_unkC28[1]) {
        anim = 1;
    }
    task->storeResult();
    object->changeAnimN(anim, 0x11, true, false);
    task->m_timer = 0;
}

int muAdvSelchrCTask::mainStepAppearMain(muAdvSelchrCTask* task) {
    MuObject* object = task->m_objects[1];
    if (object->isNodeAnimFinished() && object->isClrAnimFinished()) {
        if (task->m_numTeams <= 1 || task->m_unkC28[2]) {
            return 2;
        }
        return 1;
    }
    return task->m_step;
}

// HYPOTHESIS: the table has the kind of each of the four forms and the bit of m_unkC28[4] that says it is unlocked.
int muAdvSelchrCTask::getNextPoke(int kind, bool forward) {
    int index;
    for (index = 0; index < 4; index++) {
        if (kind == sPokes[index][0]) {
            break;
        }
    }
    if (forward) {
        do {
            index++;
            if (index >= 4) {
                index = 0;
            }
        } while (kind != sPokes[index][0] && (m_unkC28[4] & sPokes[index][1]) == 0);
    } else {
        do {
            index--;
            if (index < 0) {
                index = 3;
            }
        } while (kind != sPokes[index][0] && (m_unkC28[4] & sPokes[index][1]) == 0);
    }
    return sPokes[index][0];
}

// Stores what the players picked in the result of the scene; the trainer is stored as one of the Pokemon that are
// unlocked, picked at random.
void muAdvSelchrCTask::storeResult() {
    if (m_result == NULL) {
        return;
    }
    memset(m_result, 0, sizeof(*m_result));
    int pokes[3];
    int count = 0;
    for (int i = 0; i < 3; i++) {
        int kind = lbl_40_rodata_A18[i];
        u8 bit;
        if (kind == 0x1C) {
            bit = 1;
        } else if (kind == 0x1D) {
            bit = 2;
        } else {
            bit = kind == 0x1E ? 4 : 0;
        }
        if (bit & m_unkC28[4]) {
            pokes[count++] = kind;
        }
    }
    int poke;
    if (count <= 0) {
        poke = CharKind_None;
    } else {
        poke = pokes[randi(count)];
    }
    int team = m_teamCurPos;
    for (int i = 0; i < m_players[0].m_count; i++) {
        int kind = getTeamMemberDetail(team, m_players[0].m_members[i]);
        m_result->m_kind[i] = kind;
        m_result->m_gmKind[i] = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(kind == CharKind_PokeTrainer ? poke : kind);
    }
    m_result->m_count = m_players[0].m_count;
    m_result->m_count2 = m_players[1].m_count;
    if (isPlayerJoined(1)) {
        int pick = m_players[1].m_count == 0 ? m_players[0].m_members[0] : m_players[1].m_members[0];
        m_result->m_kind2 = getTeamMemberDetail(team, pick);
        int kind = m_result->m_kind2;
        m_result->m_gmKind2 = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(kind == CharKind_PokeTrainer ? poke : kind);
        m_result->m_count2 = m_players[1].m_count;
    } else {
        m_result->m_kind2 = CharKind_None;
    }
    m_result->m_cursorKind = getTeamMemberDetail(team, m_players[0].m_cursor);
    if (isPlayerJoined(1) == true) {
        int pick = m_players[1].m_count == 0 ? m_players[0].m_cursor : m_players[1].m_cursor;
        m_result->m_cursorKind2 = getTeamMemberDetail(team, pick);
    } else {
        m_result->m_cursorKind2 = CharKind_None;
    }
}

gfPadStatus muAdvSelchrCTask::getPadStatus(int player) {
    gfPadStatus status;
    int padNo = fn_800BA3D8(&m_players[player].m_controller);
    if (padNo >= 0) {
        g_gfPadSystem->getSysPadStatus(padNo, &status);
    } else {
        memset(&status, 0, sizeof(status));
    }
    return status;
}

int muAdvSelchrCTask::findNextCharCursorPos(int player, int pos) {
    int next = pos;
    int count = m_teams[m_teamCurPos].m_count;
    do {
        next++;
        if (next >= count) {
            next = 0;
        }
        if (canLocateCursor(player, next)) {
            return next;
        }
    } while (next != pos);
    return -1;
}

int muAdvSelchrCTask::findLocateCursorPosX(int player, int team, int row, int column) {
    int count = m_teams[team].m_count;
    int lines = count / 7;
    int remainder = count % 7;
    bool full = remainder == 0;
    if (full) remainder = 7;
    if (!full) lines++;
    int width = row < lines - 1 ? 7 : remainder;
    int left;
    int right = column + 1;
    left = column - 1;
    while (right < width || left >= 0) {
        if (right < width && row * 7 + right < m_teams[team].m_count && canLocateCursor(player, row * 7 + right)) {
            return right;
        }
        if (left >= 0 && row * 7 + left < m_teams[team].m_count && canLocateCursor(player, row * 7 + left)) {
            return left;
        }
        right++;
        left--;
    }
    return -1;
}


void muAdvSelchrCTask::createObjResFile(const void* modelData, int count, nw4r::g3d::ResFile* resFile) {
    int num;
    int model;
    int index;
    const muAdvSelchrBModel* models = static_cast<const muAdvSelchrBModel*>(modelData);
    MuObject* object;
    for (model = 0; model < count; model++, models++) {
        num = 1;
        if (models->m_start < models->m_end) num = models->m_end - models->m_start;
        for (index = 0; index < num; index++) {
            object = MuObject::create(resFile, models->m_name, models->m_priority, NULL, m_resourceHeap);
            m_objects[models->m_start + index] = object;
            char animName[0x40];
            strcpy(animName, models->m_name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim) object->m_modelAnim->setUpdateRate(0.0f);
        }
    }
}

#include <gf/gf_pad_system.h>
#include <gf/gf_pad_status.h>
#include <mu/mu_object.h>
// TODO: clean up, give variables real names
namespace jj_3E188 {
extern "C" void fn_40_3E188(unsigned int *ptr)
{
    *ptr = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_3E194 {
class gfFileIOHandle;

extern "C" {
void __dt__14gfFileIOHandleFv(void* p, int flag);
void __dl__FPv(void* p);

void* fn_40_3E194(void* p, int flag) {
    if (p != 0) {
        __dt__14gfFileIOHandleFv(p, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}
}

// TODO: clean up, give variables real names
namespace jj_3E260 {
typedef unsigned char u8;

class AdvStageObj {
    u8 pad[0x5C];
public:
    virtual void f0(int);
};

extern "C" {
extern u8 lbl_40_data_17CFC[];
extern void* g_gfSceneRoot;

void setClearDepthBufferState__11gfSceneRootFQ211gfSceneRoot9LayerTypeb(u8* base, int index, unsigned val);
void __dt__5MuMsgFv(void*, int);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void removeInfoCamResAnm__11gfSceneRootFv(void*);
void cancelRequest__14gfFileIOHandleFv(void*);
void free__13gfHeapManagerFPv(void*);
void fn_40_3E194(void*, int);
void __dt__Q216muAdvSelchrCTask10PlayerWorkFv(void*, int);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);

void* fn_40_3E260(u8* object, int deleting) {
    if (object) {
        *reinterpret_cast<void**>(object + 0x3C) = lbl_40_data_17CFC;
        setClearDepthBufferState__11gfSceneRootFQ211gfSceneRoot9LayerTypeb((u8*)g_gfSceneRoot, 8, 0);

        u8* cursor = object;
        for (int i = 0; i < 0xC; ++i, cursor += 4) {
            void* entry = *reinterpret_cast<void**>(cursor + 0x934);
            if (entry) {
                Destroy__Q34nw4r3g3d6G3dObjFv(entry);
            }
        }

        cursor = object;
        for (int i = 0; i < 0x89; ++i, cursor += 4) {
            AdvStageObj* entry = *reinterpret_cast<AdvStageObj**>(cursor + 0x710);
            if (entry) {
                if (entry) {
                    entry->f0(1);
                }
            }
        }

        if (*(void**)(object + 0x964)) {
            free__13gfHeapManagerFPv(*(void**)((u8*)*(void**)(object + 0x964) + 4));
            __dt__5MuMsgFv(*(void**)(object + 0x964), 1);
        }

        if (*(void**)(object + 0x700)) {
            free__13gfHeapManagerFPv(*(void**)(object + 0x700));
        }
        if (*(void**)(object + 0x704)) {
            free__13gfHeapManagerFPv(*(void**)(object + 0x704));
        }
        if (*(void**)(object + 0x708)) {
            free__13gfHeapManagerFPv(*(void**)(object + 0x708));
        }

        if (*(u8*)(object + 0xC2B)) {
            removeInfoCamResAnm__11gfSceneRootFv(g_gfSceneRoot);
        }

        if (*(void**)(object + 0x70C)) {
            free__13gfHeapManagerFPv(*(void**)(object + 0x70C));
        }

        cursor = object + 0xC40;
        for (int i = 0; i < 5; ++i, cursor += 4) {
            cancelRequest__14gfFileIOHandleFv(cursor);
        }

        __destroy_arr(object + 0xC40, fn_40_3E194, 4, 5);
        __destroy_arr(object + 0x970, __dt__Q216muAdvSelchrCTask10PlayerWorkFv, 0x150, 2);
        __dt__6gfTaskFv(object, 0);

        if (deleting > 0) {
            __dl__FPv(object);
        }
    }

    return object;
}
}
}





// The frame of the picture of the character (muMenu::getStockFrameNo).
extern "C" float fn_40_3EFFC(int kind) {
    return muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(kind)) * 10 + 1;
}

// Puts the faces of the members of each team on the panel of the team.
void muAdvSelchrCTask::attachMemberToTeamPanel() {
    int face = 0;
    for (int team = 0; team < m_numTeams; team++) {
        nw4r::g3d::ScnMdlExpand* expand = m_expands[2 + team];
        m_teams[team].m_top = face;
        for (int i = 0; i < m_teams[team].m_count; i++) {
            MuObject* object = getF(this, face);
            object->setFrameTex(fn_40_3EFFC(getTeamMemberDetail(team, i)));
            char nodeName[8];
            sprintf(nodeName, "pos%02d", i);
            expand->PushBack(object->m_sceneModel, nodeName);
            face++;
        }
    }
}

// Puts the panels of the teams on the list, one after the other.
void muAdvSelchrCTask::prepareTeamPanel() {
    float unused = 0.0625f; // MATCH-ONLY
    int i;
    nw4r::g3d::ScnMdlExpand* list = m_expands[1];
    int line = 0;
    while (!list->Empty()) {
        list->PopBack();
    }
    for (i = 0; i < m_numTeams && line < 12; i++) {
        nw4r::g3d::ScnMdlExpand* expand = getT(this, i);
        int lines = getNumTeamLine(i);
        MuObject* panel = get(this, i);
        panel->setFrameNode(lines - 1);
        panel->setFrameTex(m_teams[i].m_id);
        char nodeName[8];
        sprintf(nodeName, "pos%02d", line);
        list->PushBack(expand, nodeName);
        line += lines;
    }
}

static inline void removeOthers(muAdvSelchrCTask* task, nw4r::g3d::ScnMdlExpand* list, int team) {
    for (int i = 0; i < task->m_numTeams; i++) {
        if (i != team) {
            list->Remove(getT(task, i));
        }
    }
    list->Remove(task->m_objects[0x35]->m_sceneModel);
}
void muAdvSelchrCTask::initDisp() {
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, true);
    for (int i = 0; i < 40; i++) {
        m_objects[Obj_Number2 + i]->setFrameMatCol(1.0f);
    }
    attachMemberToTeamPanel();
    Vec3f trans;
    Vec3f pos2;
    Vec3f pos1;
    pos1.m_x = 0.0f;
    pos1.m_y = 2.0f;
    pos1.m_z = 0.0f;
    pos2.m_x = 0.0f;
    pos2.m_y = -2.0f;
    pos2.m_z = 0.0f;
    m_objects[Obj_Cursor]->setPos(&pos1);
    m_objects[Obj_Cursor2]->setPos(&pos1);
    m_objects[Obj_Number1]->setPos(&pos2);
    nw4r::g3d::ScnMdlExpand* expand = getExpand(this, 0);
    expand->PushBack(m_expands[1], "pos00");
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, static_cast<nw4r::g3d::ScnMdl*>(static_cast<void*>(expand)));
    prepareTeamPanel();
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_objects[136]->m_sceneModel);
    if (m_numTeams <= 1 || unkC2A) {
        MuObject* object = getObject(this, 2);
        trans = object->m_trans;
        trans.m_y = calcTeamListScrollYPos(unkC2A ? m_teamCurPos : 0, false);
        object->setTrans(&trans);
        m_unkC20 = false;
    }
    if (unkC2A) {
        int i;
        for (int player = 0; player < 2; player++) {
            PlayerWork* work = &m_players[player];
            if (isPlayerJoined(player)) {
                for (i = 0; i < work->m_count; i++) {
                    dispNumber(player, work->m_members[i], i + 1);
                }
            }
        }
        removeOthers(this, getExpand(this, 1), m_teamCurPos);
    }
}

static const u8 sPadTypeFrames[4] = {0, 2, 3, 1};
static inline float getPadFrame(muMenuController* controller) {
    gfPadStatus status = getPadStatus(controller);
    return static_cast<float>(static_cast<u32>(sPadTypeFrames[status.m_controllerType]));
}

void muAdvSelchrCTask::mainStepAppearInit(muAdvSelchrCTask* task) {
    task->m_objects[1]->changeAnimN(task->unkC29 ? 0 : 2, 0x11, true, false);
    pan(task, 0);
    if (task->unkC29) {
        task->m_objects[1]->setFrameTex(getPadFrame(&task->m_players[0].m_controller));
    }
}

static inline bool isAllReady(gfFileIOHandle* handles) {
    for (int handle = 0; handle < 5; handle++) {
        if (!handles[handle].isReady()) {
            return false;
        }
    }
    return true;
}

// Sets the camera of the scene from its animation.
static inline void setSceneCamera(muAdvSelchrCTask* t) {
    nw4r::g3d::ResAnmScn anmScn;
    nw4r::g3d::ResFileData* scene;
    void* buffer;
    scene = NULL;
    takeBuffer(buffer, &t->m_handles[3]);
    if (buffer != NULL) {
        scene = static_cast<nw4r::g3d::ResFileData*>(buffer);
        nw4r::g3d::ResFile::Init(&scene);
    }
    t->m_unk70C = nw4r::g3d::ResFile(scene);
    anmScn = t->m_unk70C.GetResAnmScn(0);
    anmScn.Bind();
    g_gfSceneRoot->setInfoCamResAnm(&anmScn);
}

// Makes the animation holders of the models.
static inline void createExpands(muAdvSelchrCTask* task) {
    // MATCH-ONLY: the order of the declarations.
    int index;
    MEMAllocator* allocator;
    const u8(*group)[4] = sGroups;
    int num;
    int j;
    int i;
    int first;
    allocator = gfHeapManager::getMEMAllocator(task->m_resourceHeap);
    for (i = 0; i < 3; i++, group++) {
        num = (*group)[1] - (*group)[0];
        if (num <= 0) {
            num = 1;
        }
        first = (*group)[2];
        for (j = 0; j < num; j++) {
            index = first;
            index += j;
            task->m_expands[(*group)[0] + j] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, (*group)[3], task->m_objects[index]->m_sceneModel);
        }
    }
}

void muAdvSelchrCTask::processDefault() {
    if (!m_loaded) {
        if (!isAllReady(m_handles)) {
            return;
        }
        {
        nw4r::g3d::ResFileData* common;
        nw4r::g3d::ResFileData* sub;
        nw4r::g3d::ResFileData* menu;
        void* buffer;
        menu = NULL;
        takeBuffer(buffer, &m_handles[0]);
        if (buffer != NULL) {
            menu = static_cast<nw4r::g3d::ResFileData*>(buffer);
            nw4r::g3d::ResFile::Init(&menu);
        }
        m_unk708 = nw4r::g3d::ResFile(menu);
        createObjResFile(sMenuModels, 4, &m_unk708);
        sub = NULL;
        takeBuffer(buffer, &m_handles[1]);
        if (buffer != NULL) {
            sub = static_cast<nw4r::g3d::ResFileData*>(buffer);
            nw4r::g3d::ResFile::Init(&sub);
        }
        m_unk704 = nw4r::g3d::ResFile(sub);
        createObjResFile(sMenuModels2, 2, &m_unk704);
        common = NULL;
        takeBuffer(buffer, &m_handles[2]);
        if (buffer != NULL) {
            common = static_cast<nw4r::g3d::ResFileData*>(buffer);
            nw4r::g3d::ResFile::Init(&common);
        }
        m_unk700 = nw4r::g3d::ResFile(common);
        createObjResFile(sCommonModels, 5, &m_unk700);
        }
        createExpands(this);
        if (unkC2B) {
            setSceneCamera(this);
        }
        if (m_resourceHeap == Heaps::MenuResource) {
            void* buffer;
            MuMsg* msg = MuMsg::create(1, m_instanceHeap, m_resourceHeap);
            m_msg = msg;
            msg->allocMsgBuf(0x100, 1);
            takeBuffer(buffer, &m_handles[4]);
            msg->setMsgData(buffer);
            msg->attachScnMdlSimple(0, m_objects[1]->m_sceneModel, 0, 0.0625f);
            msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        initDisp();
        m_loaded = true;
        m_state = 1;
    }
    PlayerWork* work = m_players;
    for (int player = 0; player < 2; player++, work++) {
        fn_800B9984(&work->m_controller);
    }
    if (m_loaded) {
        m_objects[1]->setFrameTex(getPadFrame(&m_players[0].m_controller));
    }
    if (m_stepPrev != m_step) {
        if (sStepFuncs[m_step].m_init != NULL) {
            sStepFuncs[m_step].m_init(this);
        }
        m_stepPrev = m_step;
    }
    if (sStepFuncs[m_step].m_main != NULL) {
        m_step = sStepFuncs[m_step].m_main(this);
    }
    float y = calcTeamListScrollYPos(m_teamCurPos, m_unkC20);
    MuObject* object = m_objects[2];
    Vec3f trans;
    trans = object->m_trans;
    float diff = y - trans.m_y;
    if (nw4r::math::FAbs(diff) < 0.1f) {
        trans.m_y = y;
    } else {
        trans.m_y += diff / 10.0f;
    }
    object->setTrans(&trans);
    gfSceneRoot* root = g_gfSceneRoot;
    root->layerUpdateFrame(gfSceneRoot::Layer_Info);
    if (unkC2B) {
        root->unk44->UpdateFrame();
    }
}

// Where the list has to be so that the team is in the middle of the screen.
static inline int getLineStart(muAdvSelchrCTask* task, int team) {
    int line = 0;
    for (int i = 0; i < team; i++) {
        int lines = task->getNumTeamLine(i);
        line += lines;
    }
    return line;
}
static inline int getTotalLines(muAdvSelchrCTask* task) {
    int i;
    int total = 0;
    for (i = 0; i < task->m_numTeams; i++) {
        int lines = task->getNumTeamLine(i);
        total += lines;
    }
    return total;
}

float muAdvSelchrCTask::calcTeamListScrollYPos(int team, bool clamp) {
    MuObject* object = m_objects[2];
    Vec3f pos1;
    Vec3f pos0;
    object->getPos(&pos0, "pos00");
    object->getPos(&pos1, "pos01");
    float height = pos0.m_y - pos1.m_y;
    int total = getTotalLines(this);
    int line = getLineStart(this, team);
    int lines = getNumTeamLine(team);
    float y = height * line - 2.0f * height;
    y += height * (lines - 1) / 2.0f;
    if (lines == 3) {
        y -= 2.0f;
    }
    if (lines == 4) {
        y -= 4.0f;
    }
    if (lines == 5) {
        y -= 6.0f;
    }
    if (clamp && total > 5) {
        y = clampf(y, 0.0f, height * (total - 5));
    }
    return y;
}

struct Masks { u32 a, b; };
extern const Masks lbl_40_rodata_9D8[];
extern const Masks lbl_40_rodata_9F8[];

// Whether the player asks for the next (or the previous) form of the character.
bool muAdvSelchrCTask::isNextSubCharButtonPushed(int player, bool forward) {
    muMenuController* controller = &m_players[player].m_controller;
    gfPadStatus status = ::getPadStatus(controller);
    if (status.m_error != 0) {
        return false;
    }
    const Masks* masks = &lbl_40_rodata_9F8[status.m_controllerType];
    if (forward) {
        masks = &lbl_40_rodata_9D8[status.m_controllerType];
    }
    if (masks->a & controller->m_subPressed) {
        return true;
    }
    return (status.m_buttonsPressedThisFrame.bits & masks->b) != 0;
}

// The position of the cursor for a column and a row of the team.
int muAdvSelchrCTask::selCharCurCursorPos(int column, int row) {
    return column + row * 7;
}

// TODO: clean up, give variables real names
namespace jj_407E8 {
struct FlagObj {
    int unk0;
    int unk4;
    int unk8;
    unsigned int flags;
};

extern "C" int bitcheckEdgeOn__11gfPadStatusCFUl(FlagObj* obj, unsigned int mask) {
    return (obj->flags & mask) != 0;
}
}

// The copy of sndSystem::getInstance (weak in the original).
extern "C" sndSystem* fn_40_41270() {
    return g_sndSystem;
}

// Shows how many characters are left to pick (second: the text for the second player's step).
// HYPOTHESIS: the name; the symbol of the map is not this function's.
extern "C" void fn_40_41368(muAdvSelchrCTask* task, int second) {
    char buf[0x100];
    int size;
    int pos;
    u32 tail;
    int rest = task->m_maxPick[0] - task->m_players[0].m_count;
    if (task->m_maxPick[1] > 0) {
        rest += task->m_maxPick[1] - task->m_players[1].m_count;
    }
    if (task->m_msg != NULL) {
        u32 head = 2;
        if (second != 0) {
            head = 0;
        }
        tail = 3;
        if (second != 0) {
            tail = 1;
        }
        const char* src = task->m_msg->getMsgData(head, &size);
        memcpy(buf, src, size);
        pos = size;
        int len = sprintf(buf + pos, "%d", rest);
        size = len;
        pos += len;
        src = task->m_msg->getMsgData(tail, &size);
        memcpy(buf + pos, src, size);
        task->m_msg->printData(0, buf, pos + size);
    }
}

// TODO: clean up, give variables real names
namespace jj_41834 {
extern "C" void OSReport(const char* fmt, ...);

extern char lbl_40_data_17A88[];

struct Inner {
    char _00[0x50];
    int count;   // 0x50
    int unk54;   // 0x54
    char _58[8];
    int unk60;   // 0x60
};

struct Obj {
    char _00[0xc3c];
    Inner* inner; // 0xc3c
};

extern "C" void initProc__16muAdvSelchrCTaskFv(Obj* arg0) {
    char* base = lbl_40_data_17A88;
    if (arg0->inner != 0) {
        OSReport(base + 0x1e8);
        OSReport(base + 0x210);
        int off;
        int i = 0;
        off = 0;
        while (i < arg0->inner->count) {
            OSReport(base + 0x228, i + 1, *(int*)((char*)arg0->inner + off));
            off += 4;
            i += 1;
        }
        OSReport(base + 0x234);
        OSReport(base + 0x24c, arg0->inner->unk54);
        OSReport(base + 0x258);
        OSReport(base + 0x268, arg0->inner->unk60);
    }
}
}

// MATCH-ONLY: the original calls every accessor of this function out of line.
#pragma push
#pragma dont_inline on
bool muAdvSelchrCTask::selCharMain(int player) {
    int cursorPos;
    int team;
    PlayerWork* work;
    int pos;
    int column;
    int row;
    int remainder;
    int lines;
    bool isPlayed;
    int button;
    int other;
    int otherPos;
    int count;
    int height;
    team = getTeamCurPos();
    isPlayed = false;
    gfPadStatus status;
    status = getPadStatus(player);
    u32 trigger = getDirButtonRepeat(player);
    work = &m_players[player];
    cursorPos = getCharCursorPos(player);
    pos = cursorPos;
    if (work->m_count < m_maxPick[player]) {
        column = cursorPos % 7;
        row = cursorPos / 7;
        remainder = getNumTeamMember(team) % 7;
        if (remainder == 0) {
            remainder = 7;
        }
        lines = getNumTeamLine(team);
        if (trigger & 2) {
            int width = row < lines - 1 ? 7 : remainder;
            int start = column;
            do {
                column++;
                if (column >= width) {
                    column = 0;
                }
                pos = selCharCurCursorPos(column, row);
                if (column == start) {
                    break;
                }
            } while (!canLocateCursor(player, pos));
        }
        if (trigger & 1) {
            int width = row < lines - 1 ? 7 : remainder;
            int start = column;
            do {
                column--;
                if (column < 0) {
                    column = width - 1;
                }
                pos = selCharCurCursorPos(column, row);
                if (column == start) {
                    break;
                }
            } while (!canLocateCursor(player, pos));
        }
        if (trigger & 4) {
            height = lines;
            if (column >= remainder) {
                height = lines - 1;
            }
            int start = row;
            do {
                row++;
                if (row >= height) {
                    row = 0;
                }
                pos = selCharCurCursorPos(column, row);
            } while (!canLocateCursor(player, pos) && row != start);
            if (row == start) {
                row++;
                if (row < lines) {
                    int next = findLocateCursorPosX(player, team, row, column);
                    if (next >= 0) {
                        column = next;
                        pos = selCharCurCursorPos(column, row);
                    }
                }
            }
        }
        if (trigger & 8) {
            if (column >= remainder) {
                lines--;
            }
            int start = row;
            do {
                row--;
                if (row < 0) {
                    row = lines - 1;
                }
                pos = selCharCurCursorPos(column, row);
            } while (!canLocateCursor(player, pos) && row != start);
            if (row == start) {
                if (--row >= 0) {
                    int next = findLocateCursorPosX(player, team, row, column);
                    if (next >= 0) {
                        pos = selCharCurCursorPos(next, row);
                    }
                }
            }
        }
    }
    int kind = getTeamMember(getTeamCurPos(), pos);
    if (kind == CharKind_PokeTrainer || kind == CharKind_Zelda || kind == CharKind_Samus) {
        button = 0;
        if (isNextSubCharButtonPushed(player, true)) {
            button = 1;
        }
        if (isNextSubCharButtonPushed(player, false)) {
            button = 2;
        }
        if (button != 0) {
            switch (kind) {
                case CharKind_PokeTrainer:
                {
                    bool forward = button == 1 ? true : false;
                    m_pokeTrainerKind = getNextPoke(getTeamMemberDetail(getTeamCurPos(), pos), forward);
                    break;
                }
                case CharKind_Zelda:
                    if (unkC2D == 3) {
                        int detail = getTeamMemberDetail(getTeamCurPos(), pos);
                        int next = CharKind_Zelda;
                        if (detail == CharKind_Zelda) {
                            next = CharKind_Zelda + 1;
                        }
                        m_zeldaKind = next;
                    }
                    break;
                case CharKind_Samus:
                    if (unkC2E == 3) {
                        int detail = getTeamMemberDetail(getTeamCurPos(), pos);
                        int next = CharKind_Samus;
                        if (detail == CharKind_Samus) {
                            next = CharKind_Samus + 1;
                        }
                        m_samusKind = next;
                    }
                    break;
            }
            float frame = fn_40_3EFFC(getTeamMemberDetail(team, pos));
            getFaceObj(getTeamCurPos(), pos)->setFrameTex(frame);
        }
    }
    if (status.bitcheckEdgeOn(0x1100) && getMemberNumber(pos) < 0 && work->m_count < m_maxPick[player]) {
        work->m_members[work->m_count] = pos;
        work->m_count++;
        dispNumber(player, pos, work->m_count);
        if (player == 0 && work->m_count < m_maxPick[player]) {
            int next = findNextCharCursorPos(player, pos);
            if (next >= 0) {
                pos = next;
            }
        }
        if (work->m_count < m_maxPick[player]) {
            sndSystem::getInstance()->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        } else {
            sndSystem::getInstance()->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
        }
        fn_40_41368(this, 0);
        isPlayed = true;
    }
    count = m_players[player].m_count;
    if (count < m_maxPick[player] && getNumFreeChar() <= 1) {
        int next = findNextCharCursorPos(player, pos);
        if (next >= 0) {
            pos = next;
        }
        m_players[player].m_members[count] = pos;
        m_players[player].m_count = count + 1;
        dispNumber(player, pos, count + 1);
        fn_40_41368(this, 0);
        return true;
    }
    if (status.bitcheckEdgeOn(0x200)) {
        if (work->m_count <= 0) {
            return false;
        }
        work->m_count--;
        removeNumber(player, work->m_count + 1);
        pos = work->m_members[work->m_count];
        fn_40_41368(this, 0);
        isPlayed = true;
        sndSystem::getInstance()->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    }
    if (pos != getCharCursorPos(player)) {
        moveCharCursor(player, pos);
        setCharCursorPos(player, pos);
        if (isPlayed != true) {
            sndSystem::getInstance()->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
    }
    other = player + 1;
    if (other < 2 && isPlayerJoined(other)) {
        otherPos = m_players[other].m_cursor;
        if (m_maxPick[other] > 0) {
            if (m_maxPick[other] > m_players[other].m_count && !canLocateCursor(other, otherPos)) {
                if (canLocateCursor(other, cursorPos)) {
                    otherPos = cursorPos;
                } else {
                    otherPos = findNextCharCursorPos(other, otherPos);
                }
            }
        } else {
            otherPos = pos;
        }
        if (otherPos != m_players[other].m_cursor) {
            moveCharCursor(other, otherPos);
            setCharCursorPos(other, otherPos);
        }
    }
    return true;
}
#pragma pop

static inline void teamCursorL(muAdvSelchrCTask* task, nw4r::g3d::ScnMdlExpand* expand, MuObject* cursor, int team) {
    expand->Remove(cursor->m_sceneModel);
    cursor->setFrameNode(task->getNumTeamLine(team) - 1);
    int line = 0;
    for (int i = 0; i < team; i++) {
        int lines = task->getNumTeamLine(i);
        line += lines;
    }
    char nodeName[8];
    sprintf(nodeName, "pos%02d", line);
    expand->PushBack(cursor->m_sceneModel, nodeName);
}
static inline void setTeamPanelPriority(muAdvSelchrCTask* task, int team) {
    MuObject* panel;
    for (int i = 0; i < 10; i++) {
        panel = task->m_objects[3 + i];
        if (i == team) {
            panel->m_scnMdl->SetPriorityDrawOpa(0x4C);
            panel->m_scnMdl->SetPriorityDrawXlu(0x4C);
        } else {
            panel->m_scnMdl->SetPriorityDrawOpa(i + 0x43);
            panel->m_scnMdl->SetPriorityDrawXlu(i + 0x43);
        }
    }
}
void muAdvSelchrCTask::mainStepSelectTeamInit(muAdvSelchrCTask* task) {
    task->prepareTeamPanel();
    int team = task->m_teamCurPos;
    nw4r::g3d::ScnMdlExpand* expand = task->m_expands[1];
    MuObject* cursor = task->m_objects[0x35];
    teamCursorL(task, expand, cursor, team);
    int isPrev = team > 0 ? 1 : 0;
    int isNext = team < task->m_numTeams - 1 ? 1 : 0;
    int frame = 0;
    if (isPrev) {
        frame |= 2;
    }
    if (isNext) {
        frame |= 1;
    }
    task->m_objects[1]->setFrameVisible(frame);
    setTeamPanelPriority(task, team);
    task->m_unkC20 = true;
    int rest = task->m_unk6FC;
    char buf[0x100];
    int size;
    int pos = 0;
    const char* src = task->m_msg->getMsgData(0, &size);
    memcpy(buf + pos, src, size);
    pos += size;
    size = sprintf(buf + pos, "%d", rest);
    pos += size;
    src = task->m_msg->getMsgData(1, &size);
    memcpy(buf + pos, src, size);
    pos += size;
    task->m_msg->printData(0, buf, pos);
}

int muAdvSelchrCTask::mainStepSelectTeamMain(muAdvSelchrCTask* task) {
    muMenuController* controller = &task->m_players[0].m_controller;
    u32 trigger = controller->m_trigger;
    gfPadStatus status;
    status = ::getPadStatus(controller);
    nw4r::g3d::ScnMdlExpand* expand;
    MuObject* cursor;
    int team = task->m_teamCurPos;
    int next = team;
    if ((trigger & 8) && team > 0) {
        next = team - 1;
    }
    if ((trigger & 4) && next < task->m_numTeams - 1) {
        next++;
    }
    if (next != team) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    {
    cursor = task->m_objects[0x35];
    expand = task->m_expands[1];
    expand->Remove(cursor->m_sceneModel);
    cursor->setFrameNode(task->getNumTeamLine(next) - 1);
    int line = getLineStart(task, next);
    char nodeName[8];
    sprintf(nodeName, "pos%02d", line);
    expand->PushBack(cursor->m_sceneModel, nodeName);
    }
    int isPrev = next > 0 ? 1 : 0;
    int isNext = next < task->m_numTeams - 1 ? 1 : 0;
    int frame = 0;
    if (isPrev) {
        frame |= 2;
    }
    if (isNext) {
        frame |= 1;
    }
    task->m_objects[1]->setFrameVisible(frame);
    task->m_teamCurPos = next;
    setTeamPanelPriority(task, next);
    }
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & 0x1100) {
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        task->m_players[0].m_count = 0;
        task->m_players[0].m_cursor = 0;
        task->m_players[1].m_count = 0;
        task->m_players[1].m_cursor = 1;
        return Step_SelectChar;
    }
    if (task->m_unkC28[0] && (pressed & 0x200)) {
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        task->m_state = 3;
        return Step_Zombie;
    }
    return task->m_step;
}

static inline void removeLists(muAdvSelchrCTask* task) {
    nw4r::g3d::ScnMdlExpand* expand = task->m_expands[1];
    int i;
    int team = task->m_teamCurPos;
    for (i = 0; i < task->m_numTeams; i++) {
        if (i != team) {
            expand->Remove(task->m_expands[2 + i]);
        }
    }
    expand->Remove(task->m_objects[0x35]->m_sceneModel);
}
static inline void printRest(muAdvSelchrCTask* task) {
    int rest = task->m_maxPick[0] - task->m_players[0].m_count;
    if (task->m_maxPick[1] > 0) {
        rest += task->m_maxPick[1] - task->m_players[1].m_count;
    }
    if (task->m_msg != NULL) {
        char buf[0x100];
        int size;
        int pos = 0;
        const char* src = task->m_msg->getMsgData(2, &size);
        memcpy(buf + pos, src, size);
        pos += size;
        size = sprintf(buf + pos, "%d", rest);
        pos += size;
        src = task->m_msg->getMsgData(3, &size);
        memcpy(buf + pos, src, size);
        pos += size;
        task->m_msg->printData(0, buf, pos);
    }
}
void muAdvSelchrCTask::mainStepSelectCharInit(muAdvSelchrCTask* task) {
    int frame = 0;
    task->m_objects[1]->setFrameVisible(frame);
    task->m_unkC20 = false;
    removeLists(task);
    int count = task->m_teams[task->m_teamCurPos].m_count;
    task->m_maxPick[0] = task->m_unk6FC < count ? task->m_unk6FC : count;
    task->m_maxPick[1] = 0;
    if (task->isPlayerJoined(1) && task->m_maxPick[0] > 1) {
        task->m_maxPick[0]--;
        task->m_maxPick[1]++;
    }
    for (int i = 0; i < 2; i++) {
        if (task->m_players[i].m_count >= task->m_maxPick[i]) {
            nw4r::g3d::ScnMdlExpand* faces = task->m_expands[static_cast<u32>(task->m_teamCurPos + 2)];
            faces->Remove(task->m_objects[i == 0 ? Obj_Cursor : Obj_Cursor2]->m_sceneModel);
        } else {
            task->moveCharCursor(i, task->getCharCursorPos(i));
        }
    }
    if (task->isPlayerJoined(1) && task->m_maxPick[1] <= 0) {
        MuObject* cursor = task->m_objects[Obj_Cursor2];
        cursor->changeAnimN(0, 0x11, false, false);
        cursor->setFrameNode(1.0f);
        cursor->setFrameMatCol(1.0f);
    }
    printRest(task);
}

static inline void removeAllNumbers(muAdvSelchrCTask* task, int player) {
    for (int number = 0; number < 40; number++) {
        task->removeNumber(player, number + 1);
    }
}

static inline bool isStartPushed(muAdvSelchrCTask* task) {
    gfPadStatus status;
    status = task->getPadStatus(0);
    return status.m_buttonsPressedThisFrame.bits & lbl_40_rodata_A20[status.m_controllerType];
}

// MATCH-ONLY: copy of moveCharCursor with the cursor declared first, which is how its expansion here is allocated.
static inline void moveCharCursorStep(muAdvSelchrCTask* task, int player, int pos) {
    MuObject* cursor;
    nw4r::g3d::ScnMdlExpand* expand = task->m_expands[static_cast<u32>(task->m_teamCurPos + 2)];
    cursor = task->m_objects[player == 0 ? muAdvSelchrCTask::Obj_Cursor : muAdvSelchrCTask::Obj_Cursor2];
    expand->Remove(cursor->m_sceneModel);
    char nodeName[8];
    sprintf(nodeName, "pos%02d", pos);
    expand->PushBack(cursor->m_sceneModel, nodeName);
}

int muAdvSelchrCTask::mainStepSelectCharMain(muAdvSelchrCTask* task) {
    for (int i = 0; i < 2; i++) {
        if (task->m_teams[task->m_teamCurPos].m_count <= i) {
            break;
        }
        if (!task->selCharMain(i)) {
            if (task->m_numTeams > 1) {
                for (int player = 0; player < 2; player++) {
                    nw4r::g3d::ScnMdlExpand* faces = task->m_expands[static_cast<u32>(task->m_teamCurPos + 2)];
                    faces->Remove(task->m_objects[player == 0 ? Obj_Cursor : Obj_Cursor2]->m_sceneModel);
                    removeAllNumbers(task, player);
                }
                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                task->m_players[0].m_count = 0;
                task->m_players[0].m_cursor = 0;
                task->m_players[1].m_count = 0;
                task->m_players[1].m_cursor = 1;
                return Step_SelectTeam;
            }
            if (task->m_unkC28[0]) {
                task->m_state = 3;
                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                return Step_Zombie;
            }
        }
        if (i == 0) {
            if (task->m_players[i].m_count >= task->m_maxPick[i]) {
                nw4r::g3d::ScnMdlExpand* faces = task->m_expands[static_cast<u32>(task->m_teamCurPos + 2)];
                faces->Remove(task->m_objects[i == 0 ? Obj_Cursor : Obj_Cursor2]->m_sceneModel);
            } else {
                moveCharCursorStep(task, i, task->m_players[i].m_cursor);
            }
        } else {
            if ((task->m_players[i].m_count < task->m_maxPick[i]
                 || (task->m_maxPick[1] <= 0 && task->m_players[0].m_count < task->m_maxPick[0]))
                && task->isPlayerJoined(i)) {
                moveCharCursorStep(task, i, task->m_players[i].m_cursor);
            } else {
                nw4r::g3d::ScnMdlExpand* faces = task->m_expands[static_cast<u32>(task->m_teamCurPos + 2)];
                faces->Remove(task->m_objects[i == 0 ? Obj_Cursor : Obj_Cursor2]->m_sceneModel);
            }
        }
    }
    if (task->m_players[0].m_count >= task->m_maxPick[0] && task->m_players[1].m_count >= task->m_maxPick[1]) {
        return Step_Selected;
    }
    if (task->m_unkC28[1]) {
        if (isStartPushed(task)) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            task->storeResult();
            task->m_state = 4;
            return Step_Zombie;
        }
    }
    return task->m_step;
}
