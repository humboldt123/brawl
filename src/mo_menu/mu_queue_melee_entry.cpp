// MATCH-ONLY: the module has no weak copy of the destructor of the menu controller.
#define MU_MENU_CONTROLLER_TRIVIAL_DTOR
#define MU_MENU_EXCHANGE_GM_CHARACTER_KIND
#define G3D_SCN_GROUP_CLEAR
#include <cm/cm_camera_controller.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/menu.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// The entry screen of the queue melee (module sora_menu_qm): the line of the players, and the players who are next.
// The names of the classes and of their functions come from the sora_menu_qm map; the parameters (which the map does
// not have) come from the code. Members and tables without a known name are named by their offset.

// What the scene (scQMEntry) hands to the entry menu for one seat; the names are those of sc_qm_entry.cpp.
struct scQMEntrySlot {
    int m_tag;              // 0x00 the number of the saved name
    char m_name[0x18];      // 0x04 the name that is shown
    int m_order;            // 0x1C
    int m_character;        // 0x20 the fighter of the seat
    u8 m_costume;           // 0x24
    u8 m_number;            // 0x25
    u8 m_unk26[2];
};
static_assert(sizeof(scQMEntrySlot) == 0x28, "Class is wrong size!");

// The tournament of the game data; the names are those of sc_qm_entry.cpp.
struct scQMEntrySeat {
    u8 m_kind;              // 0x00
    u8 m_unk01;
    char m_name[0x15];      // 0x02
    u8 m_tag;               // 0x17 the number of the saved name (0x78: none)
    u8 m_number;            // 0x18
    u8 m_unk19;
    u8 m_character;         // 0x1A the fighter of the seat
    u8 m_unk1B;
    u8 m_costume;           // 0x1C
    u8 m_unk1D;
    u16 m_unk1E;
    int m_order;            // 0x20 the place of the seat
    u8 m_unk24[4];
};
static_assert(sizeof(scQMEntrySeat) == 0x28, "Class is wrong size!");

struct scQMEntryTournament {
    u8 m_count;             // 0x00 how many seats are used
    u8 m_playing;           // 0x01 how many play
    u8 m_unk02;
    u8 m_limit;             // 0x03
    u8 m_unk04[4];
    scQMEntrySeat m_seats[16]; // 0x08
};

// One player of the queue.
class muQueueMeleePlayer {
public:
    int unk0;                               // 0x00 HYPOTHESIS: the step of the player (the cases of calc)
    muMenuController unk4;                  // 0x04
    u32 unkAC;                              // 0xAC HYPOTHESIS: the line of the Yes/No choice
    u32 unkB0;                              // 0xB0 HYPOTHESIS: the line of the second choice
    int unkB4;                              // 0xB4 HYPOTHESIS: the choice that is open
    int unkB8;                              // 0xB8 the pad of the player (-1: none)
    int unkBC;                              // 0xBC HYPOTHESIS: how many places the player still has to move
    u32 unkC0;                              // 0xC0 HYPOTHESIS: how many places the player has moved
    MuObject* unkC4;                        // 0xC4
    MuObject* unkC8;                        // 0xC8
    MuObject* unkCC;                        // 0xCC
    MuObject* unkD0;                        // 0xD0
    MuObject* unkD4;                        // 0xD4 the picture of the controller
    MuObject* unkD8;                        // 0xD8
    MuObject* unkDC;                        // 0xDC
    nw4r::g3d::ScnMdlExpand* unkE0;         // 0xE0
    nw4r::g3d::ScnMdlExpand* unkE4;         // 0xE4

    ~muQueueMeleePlayer() { }
    int calc(const int* pads, bool isActive, int tag, bool canLeave);
    void setCtrlFrame(bool isVisible);
};
static_assert(sizeof(muQueueMeleePlayer) == 0xE8, "Class is wrong size!");

class muQueueMeleeEntryTask : public gfTask {
public:
    MenuRoot* unk40;                        // 0x40
    int unk44;                              // 0x44 HYPOTHESIS: the step of the screen
    int m_result;                           // 0x48 how the menu was left (1: on, 2: back)
    MuMsg* unk4C;                           // 0x4C the message of the screen
    MuMsg* unk50;                           // 0x50 the names of the players
    muQueueMeleePlayer unk54[16];           // 0x54
    u32 unkED4;                             // 0xED4 how many play
    u32 unkED8;                             // 0xED8 how many are in the queue
    u32 unkEDC;                             // 0xEDC
    u32 unkEE0;                             // 0xEE0
    u32 unkEE4;                             // 0xEE4 how many came in
    scQMEntrySlot unkEE8[16];               // 0xEE8
    int unk1168[16];                        // 0x1168 the seats in the order of the queue
    int unk11A8[4];                         // 0x11A8
    u8 unk11B8;                             // 0x11B8 a bit for each player who is ready
    u8 unk11B9;                             // 0x11B9 a bit for each player
    int unk11BC[4];                         // 0x11BC the pads that are taken
    u32 unk11CC[8];                         // 0x11CC how long B is held on each pad
    u32 unk11EC;                            // 0x11EC
    u32 unk11F0;                            // 0x11F0 the player who chooses
    bool unk11F4;                           // 0x11F4
    u32 unk11F8[4];                         // 0x11F8
    u32 unk1208;                            // 0x1208 the size of the queue model
    int unk120C;                            // 0x120C
    nw4r::g3d::ResFile unk1210;             // 0x1210 the models
    nw4r::g3d::ResFile unk1214;             // 0x1214 the pictures of the fighters
    MuObject* unk1218[60];                  // 0x1218
    nw4r::g3d::ScnMdlExpand* unk1308[33];   // 0x1308
    muObjProcessTask* unk138C;              // 0x138C
    bool unk1390[3];                        // 0x1390 which files are loaded
    bool unk1393;                           // 0x1393
    gfFileIOHandle unk1394[3];              // 0x1394
    bool unk13A0;                           // 0x13A0 whether the models are made

    muQueueMeleeEntryTask(const void* slots, int* order, int count, int playing);
    virtual void processAnim();
    virtual ~muQueueMeleeEntryTask();
    int setQueueModel(u32 count);
    void changeQueueSet(bool isForced);
    void initMdlData();
    // Waits for the files, then makes the models.
    void waitLoad();
};
static_assert(sizeof(muQueueMeleeEntryTask) == 0x13A4, "Class is wrong size!");

// The animations of the queue model, one for each of its sizes.
static MuAnimNameData lbl_4_data_860[3] = {
    {0.0f, 19.0f, 0, "MenTrnChng0001_TopN__0", 3},
    {0.0f, 19.0f, 0, "MenTrnChng0001_TopN__1", 3},
    {0.0f, 19.0f, 0, "MenTrnChng0001_TopN__2", 3},
};

// The animations of the places of the queue (setQueueModel writes the number of the model into the names).
static MuAnimNameData lbl_4_data_A38[17] = {
    {0.0f, 9.0f, 0, "MenTrnChng0004_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnChng0004_TopN__1", 1},
    {0.0f, 9.0f, 0, "MenTrnChng0004_TopN__2", 1},
    {0.0f, 9.0f, 0, "MenTrnChng0004_TopN__3", 1},
    {0.0f, 29.0f, 0, "MenTrnChng0004_TopN__4", 1},
    {0.0f, 29.0f, 0, "MenTrnChng0004_TopN__5", 1},
    {0.0f, 29.0f, 0, "MenTrnChng0004_TopN__6", 1},
    {0.0f, 29.0f, 0, "MenTrnChng0004_TopN__7", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__8", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__9", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__10", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__11", 1},
    {0.0f, 19.0f, 0, "MenTrnChng0004_TopN__12", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__13", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__14", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__15", 1},
    {0.0f, 4.0f, 0, "MenTrnChng0004_TopN__16", 1},
};

// The animations of the panel of a player.
static MuAnimNameData lbl_4_data_C64[9] = {
    {0.0f, 9.0f, 0, "MenTrnChng0011_TopN__0", 0x13},
    {0.0f, 9.0f, 0, "MenTrnChng0011_TopN__1", 0x13},
    {0.0f, 29.0f, 1, "MenTrnChng0011_TopN__2", 0x13},
    {0.0f, 9.0f, 0, "MenTrnChng0011_TopN__3", 0x13},
    {0.0f, 29.0f, 1, "MenTrnChng0011_TopN__4", 0x13},
    {0.0f, 19.0f, 0, "MenTrnChng0011_TopN__5", 0x13},
    {0.0f, 19.0f, 0, "MenTrnChng0011_TopN__6", 0x13},
    {0.0f, 4.0f, 0, "MenTrnChng0011_TopN__7", 0x13},
    {0.0f, 90.0f, 0, "MenTrnChng0011_TopN__8", 0x13},
};

// The files of the screen. BYTES: the strings of this table come after those of the constructor.
extern const char* lbl_4_data_DD8[3];

muQueueMeleeEntryTask::muQueueMeleeEntryTask(const void* slots, int* order, int count, int playing)
    : gfTask("muQueueMeleeEntryTask", Category_Info, 0xE, 6, true), unk44(1), m_result(0), unkED4(playing), unkED8(count), unkEDC(0),
      unkEE0(0), unkEE4(count), unk11B8(0), unk11B9(0), unk11EC(0), unk11F0(0), unk11F4(true), unk120C(0) {
    unk2C_b1 = false;
    for (u32 i = 0; i < 8; i++) {
        unk11CC[i] = 0;
    }
    unk40 = MenuRoot::create("TourMeleeTask", 0x80, "/menu/defaultcamera/CharacterSelect.brres");
    for (u32 i = 0; i < 16; i++) {
        unkEE8[i].m_tag = 0x78;
        unkEE8[i].m_order = -1;
        unkEE8[i].m_character = 0x28;
        unkEE8[i].m_costume = 0;
    }
    const scQMEntrySlot* slot = static_cast<const scQMEntrySlot*>(slots);
    scQMEntrySlot* dest = unkEE8;
    for (u32 i = 0; i < 16; i++, slot++) {
        if (slot->m_order >= 0) {
            memcpy(dest, slot, sizeof(scQMEntrySlot));
            dest++;
        }
    }
    for (u32 i = 0; i < unkED4; i++) {
        unk11A8[i] = order[i];
        unk11F8[i] = 4;
        switch (order[i]) {
        case 3:
            unk11A8[i] = 4;
            unk44 = 2;
            unk11F0 = i;
            unk11EC = unkED4;
            break;
        case 2:
            unk44 = 0;
            unkEDC++;
            break;
        case 1:
            unk11B8 |= 1 << i;
            break;
        case 0:
        case 4:
        case 5:
            break;
        }
    }
    for (u32 i = unkED4; i < 4; i++) {
        unk11A8[i] = 0;
        unk11F8[i] = 4;
    }
    muObjProcessTask* objProc = muObjProcessTask::create(Heaps::MenuInstance);
    unk138C = objProc;
    objProc->m_objs = unk1218;
    objProc->m_count = 60;
    for (u32 i = 0; i < 60; i++) {
        unk1218[i] = NULL;
    }
    for (u32 i = 0; i < 33; i++) {
        unk1308[i] = NULL;
    }
    unk1210 = nw4r::g3d::ResFile();
    unk1214 = nw4r::g3d::ResFile();
    for (u32 i = 0; i < 3; i++) {
        unk1390[i] = false;
    }
    unk1393 = false;
    unk13A0 = false;
    for (u32 i = 0; i < 4; i++) {
        unk11BC[i] = -1;
    }
    for (u32 i = 0; i < unkED4; i++) {
        unk11B9 |= 1 << i;
    }
    for (u32 i = 0; i < 16; i++) {
        unk1168[i] = -1;
    }
    for (u32 i = 0; i < unkED8; i++) {
        if (unkEE8[i].m_order >= 0) {
            unk1168[unkEE8[i].m_order] = i;
        }
    }
    const char* const* files = lbl_4_data_DD8;
    const char* paths[3] = {files[0], files[1], files[2]};
    u32 i = 0;
    const char** path = paths;
    for (; i < 3; path++, i++) {
        // MATCH-ONLY: the cast gives the offset of the file its register after the counter and the path.
        unk1394[static_cast<int>(i)].readRequest(*path, Heaps::MenuResource, 0, 0);
    }
    unk4C = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk4C->allocMsgBuf(0x80, 1);
    unk50 = MuMsg::create(2, Heaps::MenuInstance, Heaps::MenuResource);
    unk50->allocMsgBuf(0x40, unkED8);
}

const char* lbl_4_data_DD8[3] = {
    "/menu/msg/tour_qmelee_rule.msbin",
    "/menu/tournament/TourChange.brres",
    "/menu/common/StockFaceTex.brres",
};

void muQueueMeleeEntryTask::processAnim() {
    nw4r::g3d::ScnMdlExpand* group;
    if (!unk13A0) {
        waitLoad();
        return;
    }
    gfPadStatus pads[8];
    u32 holdTime = 0;
    int holdPad = 0;
    for (int i = 0; i < 8; i++) {
        g_gfPadSystem->getSysPadStatus(i, &pads[i]);
        if (pads[i].m_buttonsCurrentFrame2.bits & gfPadButtons::B) {
            unk11CC[i]++;
            if (unk11CC[i] >= 30) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_result = 2;
                unk44 = 9;
                g_gfApplication->unkD0.startKeepScreen();
                g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = i;
            }
        } else {
            unk11CC[i] = 0;
        }
        if (holdTime < unk11CC[i]) {
            holdTime = unk11CC[i];
            holdPad = i;
        }
    }
    float rate = unk1218[18]->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (0.0f != rate && holdTime == 0) {
        unk1218[18]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        unk1218[18]->setFrameMatCol(0.0f);
    } else if (0.0f == rate && holdTime >= 10) {
        unk1218[18]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unk1218[18]->setFrameNode(holdTime);
    if (holdTime != 0) {
        switch (pads[holdPad].m_controllerType) {
        case gfPadType::GCC:
            unk1218[18]->setFrameVisible(2.0f);
            break;
        case gfPadType::WII_CLASSIC:
            unk1218[18]->setFrameVisible(1.0f);
            break;
        case gfPadType::WIIMOTE:
            unk1218[18]->setFrameVisible(3.0f);
            break;
        case gfPadType::NUNCHUK:
            unk1218[18]->setFrameVisible(4.0f);
            break;
        }
    }
    if (unk54[unk1168[unk11F0]].unk0 != 2 && unk44 == 2) {
        for (u32 i = 0; i < unkED4; i++) {
            int pad = unk11BC[i];
            if (pad >= 0 && (unk11B8 & (1 << i))) {
                if (pads[pad].m_error < 0 || (pads[pad].m_buttonsCurrentFrame2.bits & gfPadButtons::B)) {
                    g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    {
                        muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                        player->unk0 = 0;
                        player->unkE0->Remove(player->unkCC->m_scnMdl);
                        player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                        player->unkC4->setFrameFlg(9.0f, 0x13);
                    }
                    unk11B8 ^= 1 << i;
                    unk11F0 = i;
                    muQueueMeleePlayer* player = &unk54[unk1168[i]];
                    player->unk0 = 2;
                    player->unkAC = 0;
                    player->unkB4 = 2;
                    player->unkE0->Remove(player->unkCC->m_scnMdl);
                    player->unkC4->setAnimName(&lbl_4_data_C64[3], true);
                    player->unkE0->PushBack(player->unkD0->m_scnMdl, "pos02");
                    player->unkD0->changeClrAnimNIf("MenTrnChng0013_TopN__0");
                    player->unkD0->changeNodeAnimNIf("MenTrnChng0013_TopN__0");
                    player->setCtrlFrame(true);
                    player->unkE0->PushBack(player->unkD4->m_scnMdl, "pos04");
                    return;
                }
            }
        }
    }
    switch (unk44) {
    case 1:
        if (0.0f == unk1218[1]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            unk11A8[unkEE0] = 4;
            unkEE0++;
            u32 num;
            while ((num = unkEE0) < unkED4) {
                if (unk11A8[num] == 0 || unk11A8[num] == 2) {
                    {
                        u32 end = unkED8;
                        u32 seat = num + 1;
                        unk1308[0]->Clear();
                        MuObject* const& controller = static_cast<MuObject*>(unk1218[num + 56]);
                        muQueueMeleePlayer* first = &unk54[unk1168[num]];
                        first->unkE4->PushBack(first->unkE0, "pos00");
                        first->unkDC->setAnimName(&lbl_4_data_A38[num], true);
                        first->unkD4 = controller;
                        first->unkC4->setFrameTex(num);
                        first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                        first->unk0 = 7;
                        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
                        for (u32 place = 0; seat < end; seat++, place++) {
                            muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                            group = unk1308[0];
                            if (player->unk0 == 0 || player->unk0 == 8) {
                                player->unkE4->Remove(player->unkE0);
                                char name[8];
                                sprintf(name, "pos%02d", place);
                                group->PushBack(player->unkE0, name);
                                player->unk0 = 0;
                                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                                if (place == 4 || place == 9) {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                                } else {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                                }
                            }
                        }
                    }
                    if (unk11F4) {
                        {
                            muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                            player->unk0 = 1;
                            player->unkC4->setAnimName(&lbl_4_data_C64[1], true);
                            player->unkE0->PushBack(player->unkCC->m_scnMdl, "pos01");
                        }
                        unk11F4 = false;
                    }
                    break;
                }
                unkEE0++;
            }
            if (unkEE0 == unkED4) {
                changeQueueSet(true);
                unk44 = 2;
            }
        }
        break;
    case 4:
        if (0.0f == unk1218[1]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            changeQueueSet(false);
            unk44 = 2;
        }
        break;
    case 5:
        if (0.0f == unk1218[1]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            if (unkEE0 < 2) {
                unk1308[unk1168[unk11F8[0]] + 17]->Remove(unk1218[unkEE0 + 22]->m_scnMdl);
            }
            unkEE0++;
            if (unk11F4) {
                unk11F0 = unk11F8[0];
                {
                    muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                    player->unk0 = 1;
                    player->unkC4->setAnimName(&lbl_4_data_C64[1], true);
                    player->unkE0->PushBack(player->unkCC->m_scnMdl, "pos01");
                }
                unk11F4 = false;
            }
            if (--unkEDC == 0) {
                unk44 = 6;
            } else {
                for (u32 i = 0; i < unkED4; i++) {
                    if (unk54[i].unk0 == 5 || unk54[i].unk0 == 6) {
                        unk54[i].unkBC++;
                    }
                }
                for (u32 i = 0; i < unkEDC; i++) {
                    unk11F8[i] = unk11F8[i + 1];
                }
                u32 num = unk11F8[0];
                unk11BC[num] = -1;
                u32 rest = (unkED8 - unkED4) % 5;
                if (rest != 0) {
                    rest = 5 - rest;
                }
                muQueueMeleePlayer* player = &unk54[unk1168[num]];
                player->unkB8 = -1;
                player->unkBC = rest;
                player->unk0 = 5;
                player->unkE0->Remove(player->unkD0->m_scnMdl);
                player->unkE0->Remove(player->unkD4->m_scnMdl);
                player->unkDC->setAnimName(&lbl_4_data_A38[num + 4], true);
                if (unkED8 > unkED4) {
                    int seat = unk1168[num];
                    unk1168[num] = unk1168[unkED4];
                    for (u32 j = unkED4; j < unkED8 - 1; j++) {
                        unk1168[j] = unk1168[j + 1];
                    }
                    unk1168[unkED8 - 1] = seat;
                }
                if (unk11B8 & (1 << num)) {
                    unk11B8 ^= 1 << num;
                }
                {
                    u32 end = unkED8 - 1;
                    u32 seat = unkED4;
                    unk1308[0]->Clear();
                    MuObject* const& controller = static_cast<MuObject*>(unk1218[num + 56]);
                    muQueueMeleePlayer* first = &unk54[unk1168[num]];
                    first->unkE4->PushBack(first->unkE0, "pos00");
                    first->unkDC->setAnimName(&lbl_4_data_A38[num], true);
                    first->unkD4 = controller;
                    first->unkC4->setFrameTex(num);
                    first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                    first->unk0 = 7;
                    unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
                    for (u32 place = 0; seat < end; seat++, place++) {
                        muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                        group = unk1308[0];
                        if (player->unk0 == 0 || player->unk0 == 8) {
                            player->unkE4->Remove(player->unkE0);
                            char name[8];
                            sprintf(name, "pos%02d", place);
                            group->PushBack(player->unkE0, name);
                            player->unk0 = 0;
                            player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                            player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                            if (place == 4 || place == 9) {
                                MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                object->m_scnMdl->SetPriorityDrawOpa(0x12);
                                object->m_scnMdl->SetPriorityDrawXlu(0x12);
                                MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                other->m_scnMdl->SetPriorityDrawOpa(0x13);
                                other->m_scnMdl->SetPriorityDrawXlu(0x13);
                            } else {
                                MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                object->m_scnMdl->SetPriorityDrawOpa(0x14);
                                object->m_scnMdl->SetPriorityDrawXlu(0x14);
                                MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                other->m_scnMdl->SetPriorityDrawOpa(0x15);
                                other->m_scnMdl->SetPriorityDrawXlu(0x15);
                            }
                        }
                    }
                }
            }
        }
        break;
    case 8:
        if (unk54[unk1168[unk11F0]].unkC4->isNodeAnimFinished()) {
            m_result = 1;
            unk44 = 9;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    }
    for (u32 i = 0; i < unkEE4; i++) {
        int event;
        if (i != unk1168[unk11F0] && unk54[unk1168[unk11F0]].unk0 == 2) {
            event = 0;
        } else {
            event = unk54[i].calc(unk11BC, unk44 == 2, unkEE8[i].m_tag, unkED8 > unkED4 + 1);
        }
        switch (event) {
        case 2:
            unk11BC[unk11F0] = unk54[unk1168[unk11F0]].unkB8;
            if (unk11F0 == unk11EC) {
                unk11EC++;
            }
            break;
        case 5: {
            unk44 = 4;
            unk11BC[unk11F0] = -1;
            u32 num = unk11F0;
            if (unkED8 > unkED4) {
                unk1168[num] = unk1168[unkED4];
                for (u32 j = unkED4; j < unkED8 - 1; j++) {
                    unk1168[j] = unk1168[j + 1];
                }
                unkED8--;
                unk1168[unkED8] = -1;
            }
            if (unk11B8 & (1 << unk11F0)) {
                unk11B8 ^= 1 << unk11F0;
            }
            {
                u32 end = unkED8;
                u32 seat = unkED4;
                u32 num = unk11F0;
                unk1308[0]->Clear();
                MuObject* const& controller = static_cast<MuObject*>(unk1218[num + 56]);
                muQueueMeleePlayer* first = &unk54[unk1168[num]];
                first->unkE4->PushBack(first->unkE0, "pos00");
                first->unkDC->setAnimName(&lbl_4_data_A38[num], true);
                first->unkD4 = controller;
                first->unkC4->setFrameTex(num);
                first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                first->unk0 = 7;
                unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
                for (u32 place = 0; seat < end; seat++, place++) {
                    muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                    group = unk1308[0];
                    if (player->unk0 == 0 || player->unk0 == 8) {
                        player->unkE4->Remove(player->unkE0);
                        char name[8];
                        sprintf(name, "pos%02d", place);
                        group->PushBack(player->unkE0, name);
                        player->unk0 = 0;
                        player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                        player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                        if (place == 4 || place == 9) {
                            MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                            object->m_scnMdl->SetPriorityDrawOpa(0x12);
                            object->m_scnMdl->SetPriorityDrawXlu(0x12);
                            MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                            other->m_scnMdl->SetPriorityDrawOpa(0x13);
                            other->m_scnMdl->SetPriorityDrawXlu(0x13);
                        } else {
                            MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                            object->m_scnMdl->SetPriorityDrawOpa(0x14);
                            object->m_scnMdl->SetPriorityDrawXlu(0x14);
                            MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                            other->m_scnMdl->SetPriorityDrawOpa(0x15);
                            other->m_scnMdl->SetPriorityDrawXlu(0x15);
                        }
                    }
                }
            }
            if (unk11EC < unkED4) {
                unk11F0 = unk11EC;
            } else {
                // MATCH-ONLY: the loop reads the number of players again.
                const u32& count = unkED4;
                u32 next = (unk11F0 + 1) % unkED4;
                for (;;) {
                    if (!(unk11B8 & (1 << next))) {
                        unk11F0 = next;
                        break;
                    }
                    next = (next + 1) % count;
                }
            }
            {
                muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                player->unk0 = 1;
                player->unkC4->setAnimName(&lbl_4_data_C64[1], true);
                player->unkE0->PushBack(player->unkCC->m_scnMdl, "pos01");
            }
            int seat = unk1168[unk11F0];
            unk50->setFontColor(seat, 0, 0, 0, 0xFF);
            unk50->printf(seat, unkEE8[seat].m_name);
            break;
        }
        case 6:
            switch (unk44) {
            case 0: {
                u32 num = unk11F8[0];
                if (i == unk1168[num]) {
                    unk44 = 5;
                    unk11BC[num] = -1;
                    u32 rest = (unkED8 - unkED4) % 5;
                    if (rest != 0) {
                        rest = 5 - rest;
                    }
                    muQueueMeleePlayer* player = &unk54[unk1168[num]];
                    player->unkB8 = -1;
                    player->unkBC = rest;
                    player->unk0 = 5;
                    player->unkE0->Remove(player->unkD0->m_scnMdl);
                    player->unkE0->Remove(player->unkD4->m_scnMdl);
                    player->unkDC->setAnimName(&lbl_4_data_A38[num + 4], true);
                    if (unkED8 > unkED4) {
                        int seat = unk1168[num];
                        unk1168[num] = unk1168[unkED4];
                        for (u32 j = unkED4; j < unkED8 - 1; j++) {
                            unk1168[j] = unk1168[j + 1];
                        }
                        unk1168[unkED8 - 1] = seat;
                    }
                    if (unk11B8 & (1 << num)) {
                        unk11B8 ^= 1 << num;
                    }
                    {
                        u32 end = unkED8 - 1;
                        u32 seat = unkED4;
                        unk1308[0]->Clear();
                        MuObject* const& controller = static_cast<MuObject*>(unk1218[num + 56]);
                        muQueueMeleePlayer* first = &unk54[unk1168[num]];
                        first->unkE4->PushBack(first->unkE0, "pos00");
                        first->unkDC->setAnimName(&lbl_4_data_A38[num], true);
                        first->unkD4 = controller;
                        first->unkC4->setFrameTex(num);
                        first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                        first->unk0 = 7;
                        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
                        for (u32 place = 0; seat < end; seat++, place++) {
                            muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                            group = unk1308[0];
                            if (player->unk0 == 0 || player->unk0 == 8) {
                                player->unkE4->Remove(player->unkE0);
                                char name[8];
                                sprintf(name, "pos%02d", place);
                                group->PushBack(player->unkE0, name);
                                player->unk0 = 0;
                                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                                if (place == 4 || place == 9) {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                                } else {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 2:
            case 3: {
                u32 num = unk11F0;
                unk44 = 6;
                {
                    unk11BC[num] = -1;
                    u32 rest = (unkED8 - unkED4) % 5;
                    if (rest != 0) {
                        rest = 5 - rest;
                    }
                    muQueueMeleePlayer* player = &unk54[unk1168[num]];
                    player->unkB8 = -1;
                    player->unkBC = rest;
                    player->unk0 = 5;
                    player->unkE0->Remove(player->unkD0->m_scnMdl);
                    player->unkE0->Remove(player->unkD4->m_scnMdl);
                    player->unkDC->setAnimName(&lbl_4_data_A38[num + 4], true);
                    if (unkED8 > unkED4) {
                        int seat = unk1168[num];
                        unk1168[num] = unk1168[unkED4];
                        for (u32 j = unkED4; j < unkED8 - 1; j++) {
                            unk1168[j] = unk1168[j + 1];
                        }
                        unk1168[unkED8 - 1] = seat;
                    }
                    if (unk11B8 & (1 << num)) {
                        unk11B8 ^= 1 << num;
                    }
                    {
                        u32 end = unkED8 - 1;
                        u32 seat = unkED4;
                        unk1308[0]->Clear();
                        MuObject* const& controller = static_cast<MuObject*>(unk1218[num + 56]);
                        muQueueMeleePlayer* first = &unk54[unk1168[num]];
                        first->unkE4->PushBack(first->unkE0, "pos00");
                        first->unkDC->setAnimName(&lbl_4_data_A38[num], true);
                        first->unkD4 = controller;
                        first->unkC4->setFrameTex(num);
                        first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                        first->unk0 = 7;
                        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
                        for (u32 place = 0; seat < end; seat++, place++) {
                            muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                            group = unk1308[0];
                            if (player->unk0 == 0 || player->unk0 == 8) {
                                player->unkE4->Remove(player->unkE0);
                                char name[8];
                                sprintf(name, "pos%02d", place);
                                group->PushBack(player->unkE0, name);
                                player->unk0 = 0;
                                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                                if (place == 4 || place == 9) {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                                } else {
                                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                                }
                            }
                        }
                    }
                }
                if (unk11EC < unkED4) {
                    unk11F0 = unk11EC;
                } else {
                    // MATCH-ONLY: the loop reads the number of players again.
                    const u32& count = unkED4;
                    u32 next = (unk11F0 + 1) % unkED4;
                    for (;;) {
                        if (!(unk11B8 & (1 << next))) {
                            unk11F0 = next;
                            break;
                        }
                        next = (next + 1) % count;
                    }
                }
                {
                    muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                    player->unk0 = 1;
                    player->unkC4->setAnimName(&lbl_4_data_C64[1], true);
                    player->unkE0->PushBack(player->unkCC->m_scnMdl, "pos01");
                }
                int seat = unk1168[unk11F0];
                unk50->setFontColor(seat, 0, 0, 0, 0xFF);
                unk50->printf(seat, unkEE8[seat].m_name);
                break;
            }
            case 1:
            case 5:
            case 6:
                break;
            }
            break;
        case 8:
            unk11B8 |= 1 << unk11F0;
            if (unk11B8 == unk11B9) {
                unk44 = 8;
                scQMEntryTournament* tournament = static_cast<scQMEntryTournament*>(static_cast<void*>(g_GameGlobal->m_tournamentData));
                for (u32 j = 0; j < 16; j++) {
                    tournament->m_seats[j].m_order = -1;
                }
                u32 j;
                for (j = 0; j < unkED8; j++) {
                    scQMEntrySeat* seat = &tournament->m_seats[unkEE8[unk1168[j]].m_number - 1];
                    seat->m_order = j;
                    if (j < unkED4) {
                        gmPlayerInitData* initData = &g_GameGlobal->m_selCharData->m_playersInitData[j];
                        if (seat->m_character != 0x29 && seat->m_character != 0x28) {
                            initData->m_characterKind = muMenu::exchangeMuSelchkind2GmCharacterKind(seat->m_character);
                        } else {
                            initData->m_characterKind = 0x3E;
                        }
                        initData->m_colorFileNo = seat->m_costume;
                        initData->m_nameIndex = seat->m_tag;
                        initData->m_controllerNo = unk11BC[j] + 1;
                        initData->m_state = 0;
                        ((u8*)g_GameGlobal->m_selCharData)[j * 4 + 0xA] = seat->m_character;
                        if (seat->m_tag == 0x78) {
                            initData->_0x17 = seat->m_number;
                        } else {
                            initData->_0x17 = 0;
                        }
                    } else if (j < 4) {
                        gmPlayerInitData* initData = &g_GameGlobal->m_selCharData->m_playersInitData[j];
                        initData->m_state = 3;
                        initData->m_characterKind = 0x3E;
                        initData->m_controllerNo = 0;
                        initData->m_nameIndex = 0x78;
                        *(u16*)((u8*)g_GameGlobal->m_selCharData + j * 4 + 0xC) = 0;
                    }
                }
                for (j = unkED8; j < 4; j++) {
                    gmPlayerInitData* initData = &g_GameGlobal->m_selCharData->m_playersInitData[j];
                    initData->m_state = 3;
                    initData->m_characterKind = 0x3E;
                    initData->m_controllerNo = 0;
                    initData->m_nameIndex = 0x78;
                    *(u16*)((u8*)g_GameGlobal->m_selCharData + j * 4 + 0xC) = 0;
                }
                tournament->m_count = unkED8;
            } else {
                if (unk11EC < unkED4) {
                    unk11F0 = unk11EC;
                } else {
                    // MATCH-ONLY: the loop reads the number of players again.
                    const u32& count = unkED4;
                    u32 next = (unk11F0 + 1) % unkED4;
                    for (;;) {
                        if (!(unk11B8 & (1 << next))) {
                            unk11F0 = next;
                            break;
                        }
                        next = (next + 1) % count;
                    }
                }
                {
                    muQueueMeleePlayer* player = &unk54[unk1168[unk11F0]];
                    player->unk0 = 1;
                    player->unkC4->setAnimName(&lbl_4_data_C64[1], true);
                    player->unkE0->PushBack(player->unkCC->m_scnMdl, "pos01");
                }
                int seat = unk1168[unk11F0];
                unk50->setFontColor(seat, 0, 0, 0, 0xFF);
                unk50->printf(seat, unkEE8[seat].m_name);
            }
            break;
        case 3:
            unk11BC[unk11F0] = -1;
            if (unk11F0 == unk11EC - 1) {
                unk11EC--;
            }
            break;
        case 4:
            unk50->setFontColor(i, 0x7A, 0x7A, 0x7A, 0xFF);
            unk50->printf(i, unkEE8[i].m_name);
            unk44 = 3;
            break;
        case 7: {
            if (unk44 == 6) {
                unk44 = 2;
            }
            u32 j;
            for (j = 0; j < unkED8; j++) {
                if (i == unk1168[j]) {
                    break;
                }
            }
            u32 place = j - unkED4;
            muQueueMeleePlayer* player = &unk54[i];
            group = unk1308[0];
            if (player->unk0 == 0 || player->unk0 == 8) {
                player->unkE4->Remove(player->unkE0);
                char name[8];
                sprintf(name, "pos%02d", place);
                group->PushBack(player->unkE0, name);
                player->unk0 = 0;
                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                if (place == 4 || place == 9) {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                } else {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                }
            }
            break;
        }
        case 1:
            unk50->setFontColor(i, 0, 0, 0, 0xFF);
            unk50->printf(i, unkEE8[i].m_name);
            break;
        }
    }
}

// Makes the models of the queue for a number of waiting players and returns the size of the queue model.
int muQueueMeleeEntryTask::setQueueModel(u32 count) {
    int number;
    int size;
    if (count < 6) {
        size = 0;
    } else {
        size = count < 11 ? 1 : 2;
    }
    number = 4 - size;
    char name[0x40];
    sprintf(name, "MenTrnChng%04d_TopN", number);
    for (u32 i = 0; i < unkED8; i++) {
        if (unk1218[i + 2] != NULL) {
            delete unk1218[i + 2];
        }
        unk1218[i + 2] = MuObject::create(&unk1210, name, 0x10, NULL, Heaps::MenuInstance);
    }
    for (u32 i = 0; i < 16; i++) {
        sprintf((char*)lbl_4_data_A38[i].m_name, "MenTrnChng%04d_TopN__%d", number, i);
    }
    unk1208 = size;
    return size;
}

muQueueMeleeEntryTask::~muQueueMeleeEntryTask() {
    unk40->scene->Clear();
    if (unk1210.ptr() != NULL) {
        gfHeapManager::free(unk1210.ptr());
    }
    if (unk1214.ptr() != NULL) {
        gfHeapManager::free(unk1214.ptr());
    }
    for (u32 i = 0; i < 33; i++) {
        if (unk1308[i] != NULL) {
            unk1308[i]->Destroy();
            unk1308[i] = NULL;
        }
    }
    for (u32 i = 0; i < 60; i++) {
        if (unk1218[i] != NULL) {
            delete unk1218[i];
            unk1218[i] = NULL;
        }
    }
    delete unk4C;
    gfHeapManager::free(unk1394[0].getBuffer());
    unk1394[0].release();
    delete unk50;
    unk138C->exit();
    unk138C = NULL;
    unk40->exit();
    unk40 = NULL;
}

// Changes the model of the queue when the number of the waiting players needs another one.
void muQueueMeleeEntryTask::changeQueueSet(bool isForced) {
    u32 count = unkED8 - unkED4;
    if (count == 5 || count == 10 || isForced) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        nw4r::g3d::ScnGroup* group;
        for (u32 i = 0; i < unkED8; i++) {
            group = unk1308[i + 1];
            group->Clear();
            unk1308[i + 1]->Destroy();
        }
        setQueueModel(count);
        for (u32 i = 0; i < unkED8; i++) {
            u32 size;
            unk1308[i + 1] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 1, unk1218[i + 2]->m_scnMdl);
            nw4r::g3d::ScnMdlExpand* group = unk1308[i + 1];
            MuObject* object = unk1218[i + 2];
            unk54[i].unkE4 = group;
            unk54[i].unkDC = object;
            unk40->scene->Insert(unk40->scene->Size(), unk1308[i + 1]);
        }
        for (u32 i = 0; i < unkED4; i++) {
            MuObject* const& object = static_cast<MuObject*>(unk1218[i + 56]);
            muQueueMeleePlayer* player = &unk54[unk1168[i]];
            player->unkE4->PushBack(player->unkE0, "pos00");
            player->unkDC->setAnimName(&lbl_4_data_A38[i], true);
            player->unkD4 = object;
            player->unkC4->setFrameTex(i);
            player->unkDC->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            player->unkDC->setFrameNode(10.0f);
        }
        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
        unk1218[1]->setFrameFlg(lbl_4_data_860[unk1208].unk4, lbl_4_data_860[unk1208].m_flags);
    }
}

// Runs one player for a frame. Returns what the task has to do (0: nothing).
int muQueueMeleePlayer::calc(const int* pads, bool isActive, int tag, bool canLeave) {
    gfPadStatus status;
    if (unkB8 >= 0 && unkB8 < 8) {
        if (unkD4->m_modelAnim->m_anmObjVisRes->GetFrame() > 0.0f) {
            g_gfPadSystem->getSysPadStatus(unkB8, &status);
            MuObject* object = unkD4;
            float frame;
            if (status.m_error != 0) {
                frame = 0.0f;
            } else {
                switch (status.m_controllerType) {
                case gfPadType::GCC:
                    frame = 2.0f;
                    break;
                case gfPadType::WII_CLASSIC:
                    frame = 1.0f;
                    break;
                case gfPadType::WIIMOTE:
                    frame = 3.0f;
                    break;
                case gfPadType::NUNCHUK:
                    frame = 4.0f;
                    break;
                default:
                    frame = 2.0f;
                    break;
                }
            }
            if (frame >= 0.0f) {
                object->setFrameFlg(frame, 2);
            }
        }
    }
    switch (unk0) {
    case 1:
        if (0.0f == unkC4->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            unkC4->setAnimName(&lbl_4_data_C64[2], true);
        }
        for (int i = 0; i < 8; i++) {
            bool isTaken = false;
            for (int j = 0; j < 4; j++) {
                if (i == pads[j]) {
                    isTaken = true;
                    break;
                }
            }
            if (!isTaken) {
                g_gfPadSystem->getSysPadStatus(i, &status);
                if (isActive == true) {
                    if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                        g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                        unkB8 = i;
                        unk0 = 2;
                        fn_800B96E8(&unk4, static_cast<u8>(i));
                        unk0 = 2;
                        unkAC = 0;
                        unkB4 = 2;
                        unkE0->Remove(unkCC->m_scnMdl);
                        unkC4->setAnimName(&lbl_4_data_C64[3], true);
                        unkE0->PushBack(unkD0->m_scnMdl, "pos02");
                        unkD0->changeClrAnimNIf("MenTrnChng0013_TopN__0");
                        unkD0->changeNodeAnimNIf("MenTrnChng0013_TopN__0");
                        setCtrlFrame(true);
                        unkE0->PushBack(unkD4->m_scnMdl, "pos04");
                        setCtrlFrame(true);
                        unk0 = 2;
                        return 2;
                    }
                }
            }
        }
        break;
    case 2: {
        bool isChanged = false;
        if (0.0f == unkC4->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            unkC4->setAnimName(&lbl_4_data_C64[4], true);
        }
        if (!isActive) {
            break;
        }
        g_gfPadSystem->getSysPadStatus(unkB8, &status);
        status.clamp();
        fn_800B9984(&unk4);
        status.m_buttonsPressedThisFrame2.bits |= unk4.m_trigger;
        switch (status.m_controllerType) {
        case gfPadType::WIIMOTE: {
            const gfPadButtons& buttons = status.m_buttonsPressedThisFrame;
            if (buttons.bits & 0x200000) {
                status.m_buttonsPressedThisFrame.bits |= gfPadButtons::X;
            }
            break;
        }
        case gfPadType::NUNCHUK: {
            u32 bits = status.m_buttonsPressedThisFrame.bits;
            status.m_buttonsPressedThisFrame.bits = bits & ~gfPadButtons::X;
            if (bits & 0x10000) {
                status.m_buttonsPressedThisFrame.bits |= gfPadButtons::X;
            }
            break;
        }
        }
        if (status.m_error < 0 || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B)) {
            g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
            switch (unkB4) {
            case 0:
                unkB4 = 2;
                unkE0->Remove(unkD8->m_scnMdl);
                break;
            case 1:
                unkB4 = 2;
                unkE0->Remove(unkD8->m_scnMdl);
                break;
            default:
                unk0 = 1;
                unkB8 = -1;
                unkC4->setAnimName(&lbl_4_data_C64[2], true);
                unkE0->PushBack(unkCC->m_scnMdl, "pos01");
                unkE0->Remove(unkD0->m_scnMdl);
                unkE0->Remove(unkD4->m_scnMdl);
                return 3;
            }
        } else if ((status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DUp) && unkAC == 1 && unkB4 == 2) {
            g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
            unkAC = 0;
            isChanged = true;
        } else if ((status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) && unkAC == 0 && unkB4 == 2) {
            g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
            unkAC = 1;
            isChanged = true;
        } else if ((status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DLeft) && unkB0 == 1 && unkB4 != 2) {
            g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
            unkB0 = 0;
            isChanged = true;
        } else if ((status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) && unkB0 == 0 && unkB4 != 2) {
            g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
            unkB0 = 1;
            isChanged = true;
        } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
            g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
            switch (unkB4) {
            case 0:
                unkE0->Remove(unkD8->m_scnMdl);
                if (unkB0 == 0) {
                    unkB8 = -1;
                    unk0 = 3;
                    unkC4->setAnimName(&lbl_4_data_C64[6], true);
                    unkE0->Remove(unkD0->m_scnMdl);
                    unkE0->Remove(unkD4->m_scnMdl);
                    return 4;
                }
                unkB4 = 2;
                break;
            case 1:
                unkE0->Remove(unkD8->m_scnMdl);
                if (unkB0 == 0) {
                    unkB8 = -1;
                    unk0 = 4;
                    unkC4->setAnimName(&lbl_4_data_C64[7], true);
                    unkE0->Remove(unkD0->m_scnMdl);
                    unkE0->Remove(unkD4->m_scnMdl);
                    return 4;
                }
                unkB4 = 2;
                break;
            default:
                if (unkAC == 1) {
                    unkB4 = 1;
                    unkE0->PushBack(unkD8->m_scnMdl, "pos03");
                    unkD8->changeClrAnimNIf("MenTrnChng0015_TopN__1");
                    unkD8->changeNodeAnimNIf("MenTrnChng0015_TopN__0");
                    unkD8->setFrameVisible(1.0f);
                    unkB0 = 1;
                } else {
                    muMenu::startRumbleController(unkB8, 0x1E, tag == 0x78 ? -1 : tag);
                    unkC4->setAnimName(&lbl_4_data_C64[5], true);
                    unkE0->Remove(unkD0->m_scnMdl);
                    setCtrlFrame(true);
                    unkE0->PushBack(unkD4->m_scnMdl, "pos04");
                    unk0 = 8;
                    return 8;
                }
                break;
            }
        } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::X) && unkB4 == 2) {
            if (canLeave) {
                g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                unkB4 = 0;
                unkE0->PushBack(unkD8->m_scnMdl, "pos03");
                unkD8->changeClrAnimNIf("MenTrnChng0015_TopN__1");
                unkD8->changeNodeAnimNIf("MenTrnChng0015_TopN__0");
                unkD8->setFrameVisible(2.0f);
                unkB0 = 1;
            } else {
                g_sndSystem->playSE(snd_se_system_Beep, -1, 0, 0, -1);
            }
        }
        if (isChanged) {
            if (unkB4 == 2) {
                if (unkAC == 0) {
                    unkD0->changeClrAnimNIf("MenTrnChng0013_TopN__0");
                    unkD0->changeNodeAnimNIf("MenTrnChng0013_TopN__0");
                } else {
                    unkD0->changeClrAnimNIf("MenTrnChng0013_TopN__1");
                    unkD0->changeNodeAnimNIf("MenTrnChng0013_TopN__1");
                }
            } else if (unkB0 == 0) {
                unkD8->changeClrAnimNIf("MenTrnChng0015_TopN__2");
            } else {
                unkD8->changeClrAnimNIf("MenTrnChng0015_TopN__1");
            }
        }
        break;
    }
    case 3:
        if (0.0f == unkC4->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            unkE4->Remove(unkE0);
            unk0 = 8;
            return 5;
        }
        break;
    case 4:
        if (0.0f == unkC4->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            return 6;
        }
        break;
    case 5:
        if (0.0f == unkDC->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            if (unkBC == 0) {
                unk0 = 8;
                return 7;
            }
            unk0 = 6;
            unkDC->setAnimName(&lbl_4_data_A38[8], true);
            unkC0 = 0;
            unkBC--;
        }
        break;
    case 6:
        if (0.0f == unkDC->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            if (unkBC == 0) {
                unk0 = 8;
                return 7;
            }
            unkC0++;
            unkDC->setAnimName(&lbl_4_data_A38[unkC0 + 8], true);
            unkBC--;
            if (unkC0 + 8 == 12) {
                MuObject* object = unkC4;
                object->m_scnMdl->SetPriorityDrawOpa(0x12);
                object->m_scnMdl->SetPriorityDrawXlu(0x12);
                object = unkC8;
                object->m_scnMdl->SetPriorityDrawOpa(0x13);
                object->m_scnMdl->SetPriorityDrawXlu(0x13);
            } else {
                MuObject* object = unkC4;
                object->m_scnMdl->SetPriorityDrawOpa(0x14);
                object->m_scnMdl->SetPriorityDrawXlu(0x14);
                object = unkC8;
                object->m_scnMdl->SetPriorityDrawOpa(0x15);
                object->m_scnMdl->SetPriorityDrawXlu(0x15);
            }
        }
        break;
    case 7:
        if (0.0f == unkC4->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            unk0 = 8;
            return 1;
        }
        break;
    }
    return 0;
}

// Shows the picture of the controller that the player uses.
void muQueueMeleePlayer::setCtrlFrame(bool isVisible) {
    if (isVisible) {
        unkD4->setFrameTex(unkB8 % 4);
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(unkB8, &status);
        if (status.m_error >= 0) {
            switch (status.m_controllerType) {
            case gfPadType::GCC:
                unkD4->setFrameVisible(2.0f);
                break;
            case gfPadType::WII_CLASSIC:
                unkD4->setFrameVisible(1.0f);
                break;
            case gfPadType::WIIMOTE:
                unkD4->setFrameVisible(3.0f);
                break;
            case gfPadType::NUNCHUK:
                unkD4->setFrameVisible(4.0f);
                break;
            }
        } else {
            unkD4->setFrameVisible(0.0f);
        }
    } else {
        unkD4->setFrameVisible(0.0f);
    }
}

// Makes the models of the screen and puts the players at their places.
void muQueueMeleeEntryTask::initMdlData() {
    unk1218[0] = MuObject::create(&unk1210, "MenTrnChng0000_TopN", 0x10, NULL, Heaps::MenuInstance);
    unk1218[1] = MuObject::create(&unk1210, "MenTrnChng0001_TopN", 0x10, NULL, Heaps::MenuInstance);
    if (unk44 == 1) {
        setQueueModel(unkED8);
    } else {
        setQueueModel(unkED8 - unkED4);
    }
    unk1218[18] = MuObject::create(&unk1210, "MenTrnChng0010_TopN", 0x11, NULL, Heaps::MenuInstance);
    unk1218[19] = MuObject::create(&unk1210, "MenTrnChng0015_TopN", 0x16, NULL, Heaps::MenuInstance);
    unk1218[20] = MuObject::create(&unk1210, "MenTrnChng0012_TopN", 0x15, NULL, Heaps::MenuInstance);
    unk1218[21] = MuObject::create(&unk1210, "MenTrnChng0013_TopN", 0x15, NULL, Heaps::MenuInstance);
    unk1218[22] = MuObject::create(&unk1210, "MenTrnChng0017_TopN", 0x16, NULL, Heaps::MenuInstance);
    unk1218[23] = MuObject::create(&unk1210, "MenTrnChng0017_TopN", 0x16, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < unkED8; i++) {
        unk1218[i + 24] = MuObject::create(&unk1210, "MenTrnChng0011_TopN", 0x14, NULL, Heaps::MenuInstance);
        unk1218[i + 40] = MuObject::create(&unk1210, "MenTrnChng0016_TopN", 0x15, NULL, Heaps::MenuInstance);
        int character = unkEE8[i].m_character;
        if (character != 0x29 && character != 0x28) {
            u32 frame = static_cast<float>(muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(character)) * 10 + 1);
            char name[0x40];
            sprintf(name, "InfStc.%03d", frame + unkEE8[i].m_costume);
            MuObject* const& object = static_cast<MuObject*>(unk1218[i + 40]);
            object->changeMaterialTex(object->m_resMdl.GetResMat("lambert87").ref().m_id, name, &unk1214);
        }
    }
    for (u32 i = 0; i < unkED4; i++) {
        unk1218[i + 56] = MuObject::create(&unk1210, "MenTrnChng0014_TopN", 0x15, NULL, Heaps::MenuInstance);
    }
    unk1218[0]->changeNodeAnimNIf("MenTrnChng0000_TopN__0");
    unk1218[18]->changeNodeAnimNIf("MenTrnChng0010_TopN__0");
    unk1218[18]->changeVisAnimNIf("MenTrnChng0010_TopN__0");
    unk1218[18]->changeClrAnimNIf("MenTrnChng0010_TopN__1");
    unk1218[18]->setUpdateRateFlg(0.0f, 0x13);
    unk1218[19]->changeVisAnimNIf("MenTrnChng0015_TopN__0");
    unk1218[19]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    for (u32 i = 0; i < unkED4; i++) {
        unk1218[i + 56]->changeVisAnimNIf("MenTrnChng0014_TopN__0");
        unk1218[i + 56]->changeTexPatAnimNIf("MenTrnChng0014_TopN__0");
        unk1218[i + 56]->setUpdateRateFlg(0.0f, 6);
    }
    for (u32 i = 0; i < unkED8; i++) {
        unk1218[i + 24]->changeTexPatAnimNIf("MenTrnChng0011_TopN__0");
        unk1218[i + 24]->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    }
    unk1218[22]->changeAnimN(0, 2, false, false);
    unk1218[22]->setFrameVisible(1.0f);
    unk1218[23]->changeAnimN(0, 2, false, false);
    unk1218[23]->setFrameVisible(2.0f);
    unk4C->setMsgData(unk1394[0].getBuffer());
    unk4C->attachScnMdlSimple(0, unk1218[21]->m_sceneModel, 0, 0.0625f);
    unk4C->setAlignMode(0, MuMsg::Align_Center);
    unk4C->setFontWidthModeAuto(0);
    unk4C->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    unk4C->printIndex(0, 0x1E);
    for (u32 i = 0; i < unkED8; i++) {
        unk50->attachScnMdlSimple(i, unk1218[i + 24]->m_sceneModel, 0, 0.0625f);
        unk50->setFontType(i, 1);
        unk50->setAlignMode(i, MuMsg::Align_Center);
        unk50->setFontWidthModeAuto(i);
        unk50->setFontColor(i, 0x7A, 0x7A, 0x7A, 0xFF);
        unk50->printf(i, unkEE8[i].m_name);
    }
    nw4r::g3d::ScnMdlExpand* group;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    u32 size;
    unk1308[0] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, unkED8 - 1, unk1218[1]->m_scnMdl);
    for (u32 i = 0; i < unkED8; i++) {
        unk1308[i + 1] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 1, unk1218[i + 2]->m_scnMdl);
        unk1308[i + 17] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 5, unk1218[i + 24]->m_scnMdl);
        unk1308[i + 17]->PushBack(unk1218[i + 40]->m_scnMdl, "pos00");
        MuObject* objD4;
        MuObject* objD8;
        MuObject* objDC;
        nw4r::g3d::ScnMdlExpand* objE0;
        nw4r::g3d::ScnMdlExpand* objE4;
        objE4 = unk1308[i + 1];
        objE0 = unk1308[i + 17];
        objDC = unk1218[i + 2];
        objD8 = unk1218[19];
        objD4 = (0, unk1218[i + 56]);
        MuObject* const& objD0 = static_cast<MuObject*>(unk1218[21]);
        MuObject* const& objCC = static_cast<MuObject*>(unk1218[20]);
        MuObject* const& objC8 = static_cast<MuObject*>(unk1218[i + 40]);
        MuObject* const& objC4 = static_cast<MuObject*>(unk1218[i + 24]);
        unk54[i].unkC4 = objC4;
        unk54[i].unkC8 = objC8;
        unk54[i].unkCC = objCC;
        unk54[i].unkD0 = objD0;
        unk54[i].unkD4 = objD4;
        unk54[i].unkD8 = objD8;
        unk54[i].unkDC = objDC;
        unk54[i].unkE0 = objE0;
        unk54[i].unkE4 = objE4;
        unk54[i].unkB0 = 0;
        unk54[i].unk0 = 8;
    }
    switch (unk44) {
    case 2:
        for (u32 i = 0; i < unkED4; i++) {
            int pad = static_cast<u8>(g_GameGlobal->m_selCharData->m_playersInitData[i].m_controllerNo);
            if (pad == 0) {
                unk11BC[i] = 0;
            } else {
                unk11BC[i] = pad - 1;
            }
            {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                int padNo = unk11BC[i];
                player->unkB8 = padNo;
                fn_800B96E8(&player->unk4, static_cast<u8>(padNo));
            }
            {
                MuObject* const& controller = static_cast<MuObject*>(unk1218[i + 56]);
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unkE4->PushBack(player->unkE0, "pos00");
                player->unkDC->setAnimName(&lbl_4_data_A38[i], true);
                player->unkD4 = controller;
                player->unkC4->setFrameTex(i);
                player->unkDC->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
                player->unkDC->setFrameNode(10.0f);
            }
            {
                int seat = unk1168[i];
                unk50->setFontColor(seat, 0, 0, 0, 0xFF);
                unk50->printf(seat, unkEE8[seat].m_name);
            }
            if (unk11A8[i] == 4) {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unk0 = 2;
                player->unkAC = 0;
                player->unkB4 = 2;
                player->unkE0->Remove(player->unkCC->m_scnMdl);
                player->unkC4->setAnimName(&lbl_4_data_C64[3], true);
                player->unkE0->PushBack(player->unkD0->m_scnMdl, "pos02");
                player->unkD0->changeClrAnimNIf("MenTrnChng0013_TopN__0");
                player->unkD0->changeNodeAnimNIf("MenTrnChng0013_TopN__0");
                player->setCtrlFrame(true);
                player->unkE0->PushBack(player->unkD4->m_scnMdl, "pos04");
            } else {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unkC4->setAnimName(&lbl_4_data_C64[5], true);
                player->unkE0->Remove(player->unkD0->m_scnMdl);
                player->setCtrlFrame(true);
                player->unkE0->PushBack(player->unkD4->m_scnMdl, "pos04");
                player->unkC4->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
                player->unkC4->setFrameNode(lbl_4_data_C64[5].unk4);
            }
        }
        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
        unk1218[1]->setUpdateRateFlg(0.0f, 3);
        unk1218[1]->setFrameFlg(19.0f, 3);
        for (u32 i = unkED4; i < unkED8; i++) {
            // MATCH-ONLY: the comma expressions give both values a register before the pointer of the loop.
            group = (0, unk1308[0]);
            u32 place = (0, i - unkED4);
            muQueueMeleePlayer* player = &unk54[unk1168[i]];
            if (player->unk0 == 0 || player->unk0 == 8) {
                player->unkE4->Remove(player->unkE0);
                char name[8];
                sprintf(name, "pos%02d", place);
                group->PushBack(player->unkE0, name);
                player->unk0 = 0;
                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                if (place == 4 || place == 9) {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                } else {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                }
            }
        }
        break;
    case 0: {
        unk11EC = unkED4;
        if (static_cast<scQMEntryTournament*>(static_cast<void*>(g_GameGlobal->m_tournamentData))->m_unk02 == 0) {
            for (u32 i = 0; i < unkED4; i++) {
                int place = g_GameGlobal->m_resultInfo->m_playersResultInfo[i].m_rank - (unkED4 - unkEDC);
                if (place >= 0) {
                    unk11F8[place] = i;
                }
            }
        } else {
            for (u32 i = 0; i < unkED4; i++) {
                int place = unkEDC - 1 - g_GameGlobal->m_resultInfo->m_playersResultInfo[i].m_rank;
                if (place >= 0) {
                    unk11F8[place] = i;
                }
            }
        }
        u32 waiting = unkED8 - unkED4;
        if (unkEDC > waiting) {
            u32 count = unkEDC - waiting;
            for (u32 i = 0; i < count; i++) {
                unk11A8[unk11F8[0]] = 1;
                unk11B8 |= 1 << unk11F8[0];
                for (u32 j = 0; j < unkEDC; j++) {
                    unk11F8[j] = unk11F8[j + 1];
                }
                unkEDC--;
            }
            for (u32 i = unkEDC; i < 4; i++) {
                unk11F8[i] = 4;
            }
        }
        for (u32 i = 0; i < unkED4; i++) {
            int pad = static_cast<u8>(g_GameGlobal->m_selCharData->m_playersInitData[i].m_controllerNo);
            if (pad == 0) {
                unk11BC[i] = 0;
            } else {
                unk11BC[i] = pad - 1;
            }
            {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                int padNo = unk11BC[i];
                player->unkB8 = padNo;
                fn_800B96E8(&player->unk4, static_cast<u8>(padNo));
            }
            {
                MuObject* const& controller = static_cast<MuObject*>(unk1218[i + 56]);
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unkE4->PushBack(player->unkE0, "pos00");
                player->unkDC->setAnimName(&lbl_4_data_A38[i], true);
                player->unkD4 = controller;
                player->unkC4->setFrameTex(i);
                player->unkDC->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
                player->unkDC->setFrameNode(10.0f);
            }
            if (unk11A8[i] == 2) {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unk0 = 4;
                player->unkE0->Remove(player->unkD0->m_scnMdl);
                player->unkE0->Remove(player->unkD4->m_scnMdl);
                player->unkC4->setAnimName(&lbl_4_data_C64[8], true);
            } else {
                muQueueMeleePlayer* player = &unk54[unk1168[i]];
                player->unkC4->setAnimName(&lbl_4_data_C64[5], true);
                player->unkE0->Remove(player->unkD0->m_scnMdl);
                player->setCtrlFrame(true);
                player->unkE0->PushBack(player->unkD4->m_scnMdl, "pos04");
                player->unkC4->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
                player->unkC4->setFrameNode(lbl_4_data_C64[5].unk4);
                {
                    int seat = unk1168[i];
                    unk50->setFontColor(seat, 0, 0, 0, 0xFF);
                    unk50->printf(seat, unkEE8[seat].m_name);
                }
            }
        }
        unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
        unk1218[1]->setUpdateRateFlg(0.0f, 3);
        unk1218[1]->setFrameFlg(19.0f, 3);
        for (u32 i = unkED4; i < unkED8; i++) {
            // MATCH-ONLY: the comma expressions give both values a register before the pointer of the loop.
            group = (0, unk1308[0]);
            u32 place = (0, i - unkED4);
            muQueueMeleePlayer* player = &unk54[unk1168[i]];
            if (player->unk0 == 0 || player->unk0 == 8) {
                player->unkE4->Remove(player->unkE0);
                char name[8];
                sprintf(name, "pos%02d", place);
                group->PushBack(player->unkE0, name);
                player->unk0 = 0;
                player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                if (place == 4 || place == 9) {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x12);
                    object->m_scnMdl->SetPriorityDrawXlu(0x12);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x13);
                    other->m_scnMdl->SetPriorityDrawXlu(0x13);
                } else {
                    MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                    object->m_scnMdl->SetPriorityDrawOpa(0x14);
                    object->m_scnMdl->SetPriorityDrawXlu(0x14);
                    MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                    other->m_scnMdl->SetPriorityDrawOpa(0x15);
                    other->m_scnMdl->SetPriorityDrawXlu(0x15);
                }
            }
        }
        if (unkEDC != 0) {
            unk1308[unk1168[unkED4] + 17]->PushBack(unk1218[22]->m_scnMdl, "pos00");
        }
        if (unkEDC > 1) {
            unk1308[unk1168[unkED4 + 1] + 17]->PushBack(unk1218[23]->m_scnMdl, "pos00");
        }
        break;
    }
    case 1:
        {
            u32 end = unkED8;
            unk1308[0]->Clear();
            MuObject* const& controller = static_cast<MuObject*>(unk1218[0 + 56]);
            muQueueMeleePlayer* first = &unk54[unk1168[0]];
            first->unkE4->PushBack(first->unkE0, "pos00");
            first->unkDC->setAnimName(&lbl_4_data_A38[0], true);
            first->unkD4 = controller;
            first->unkC4->setFrameTex(0.0f);
            first->unkC4->setAnimName(&lbl_4_data_C64[0], true);
            first->unk0 = 7;
            unk1218[1]->setAnimName(&lbl_4_data_860[unk1208], true);
            u32 seat = 1;
            for (u32 place = 0; seat < end; seat++, place++) {
                muQueueMeleePlayer* player = &unk54[unk1168[seat]];
                group = unk1308[0];
                if (player->unk0 == 0 || player->unk0 == 8) {
                    player->unkE4->Remove(player->unkE0);
                    char name[8];
                    sprintf(name, "pos%02d", place);
                    group->PushBack(player->unkE0, name);
                    player->unk0 = 0;
                    player->unkC4->setAnimName(&lbl_4_data_C64[0], true);
                    player->unkC4->setUpdateRateFlg(0.0f, 0x13);
                    if (place == 4 || place == 9) {
                        MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                        object->m_scnMdl->SetPriorityDrawOpa(0x12);
                        object->m_scnMdl->SetPriorityDrawXlu(0x12);
                        MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                        other->m_scnMdl->SetPriorityDrawOpa(0x13);
                        other->m_scnMdl->SetPriorityDrawXlu(0x13);
                    } else {
                        MuObject* const& object = static_cast<MuObject*>(player->unkC4);
                        object->m_scnMdl->SetPriorityDrawOpa(0x14);
                        object->m_scnMdl->SetPriorityDrawXlu(0x14);
                        MuObject* const& other = static_cast<MuObject*>(player->unkC8);
                        other->m_scnMdl->SetPriorityDrawOpa(0x15);
                        other->m_scnMdl->SetPriorityDrawXlu(0x15);
                    }
                }
            }
        }
        break;
    }
    unk40->scene->Insert(unk40->scene->Size(), unk1218[0]->m_scnMdl);
    unk40->scene->Insert(unk40->scene->Size(), unk1218[18]->m_scnMdl);
    for (u32 i = 0; i < unkED8; i++) {
        unk40->scene->Insert(unk40->scene->Size(), unk1308[i + 1]);
    }
    unk40->scene->Insert(unk40->scene->Size(), unk1308[0]);
}

void muQueueMeleeEntryTask::waitLoad() {
    if (!unk1393) {
        if (!unk40->m_isLoaded) {
            return;
        }
        CameraController::getInstance()->changeInput(CameraController::MenuFixed);
        unk1393 = true;
    }
    for (u32 i = 0; i < 3; i++) {
        if (!unk1390[i] && unk1394[i].m_request != NULL) {
            if (!unk1394[i].isReady()) {
                return;
            }
            unk1390[i] = true;
        }
    }
    unk1210 = nw4r::g3d::ResFile(unk1394[1].getBuffer());
    nw4r::g3d::ResFile::Init(&unk1210);
    unk1394[1].release();
    unk1214 = nw4r::g3d::ResFile(unk1394[2].getBuffer());
    nw4r::g3d::ResFile::Init(&unk1214);
    unk1394[2].release();
    unk13A0 = true;
    g_sndSystem->playBGM(0x2701, 0, true);
    lbl_805A01D8->m_category = 45;
    initMdlData();
    g_gfApplication->unkD0.endKeepScreen();
}
