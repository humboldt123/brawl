// MATCH-ONLY: the module has no weak copy of the destructor of the menu controller.
#define MU_MENU_CONTROLLER_TRIVIAL_DTOR
// BYTES: the menu reads the byte of the rule whole (gmSetRule::m_ruleByte).
#define MU_SELCHAR_UNIT_DECLS
#include <StaticAssert.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_name.h>
#include <mu/mu_object.h>
#include <mu/mu_rule.h>
#include <mu/mu_tour_panel_ctrl.h>
#include <mu/mu_tour_table.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

extern "C" void fn_800151FC(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset, int size, u32 id);

// The directions of the pads (gfPadButtons has the names of right and down the other way round).
enum {
    PAD_LEFT = 0x1,
    PAD_RIGHT = 0x2,
    PAD_DOWN = 0x4,
    PAD_UP = 0x8,
};

// The rules of the queue melee (module sora_menu_qm): how many players play a match, how many take part, who leaves after a
// match, and the names of the players. The names of the class and of its functions come from the sora_menu_qm map; the
// parameters, which the map does not have, come from the code and from muTourRuleTask, the same menu of the tournament. The
// fields have the names of that class where they do the same.
class muQueueMeleeRuleTask : public gfTask {
public:
    // HYPOTHESIS: the names follow what processAnim does in each state.
    enum State {
        State_Load = 0,             // waits for the files, then begins or goes back to the names
        State_SelectPlayers = 1,    // how many players play a match (2 ... 4)
        State_SelectEntrants = 2,   // how many players take part (up to 16)
        State_SelectRule = 3,       // who leaves after a match, and how many
        State_Confirm = 4,          // all the rules on one screen
        State_OpenRuleMenu = 5,
        State_RuleMenu = 6,         // the menu of the rules is open
        State_SelectName = 7,       // the 16 places for the names
        State_NameWindow = 8,       // the window where a player picks a name
        State_Question = 9,         // the question before the menu goes on
        State_Leave = 10,           // the menu is over; the scene reads m_result
    };

    struct Slot {
        bool m_isUsed;                      // 0x00
        char m_name[0x15];                  // 0x01 the name that is shown
        int m_nameTag;                      // 0x18 the number of the saved name (0x78: none)
    };

    MenuRoot* m_root;                       // 0x40
    int m_state;                            // 0x44 State
    int m_result;                           // 0x48 how the menu was left (1: on to the entry, 2: back)
    int unk4C;                              // 0x4C
    bool m_transition;                      // 0x50 the title leaves, then the next screen is drawn
    bool m_nameDone;                        // 0x51
    muMenuController m_ctrl;                // 0x54
    MuMsg* m_msg;                           // 0xFC the texts of the screen
    MuMsg* m_msgSlot;                       // 0x100 the names
    Slot m_slots[16];                       // 0x104
    nw4r::g3d::ResFile m_resRuleA;          // 0x2C4 the models of the screen
    nw4r::g3d::ResFile m_resRuleB;          // 0x2C8
    MuObject* m_objs[0x23];                 // 0x2CC
    nw4r::g3d::ScnMdlExpand* m_mdls[6];     // 0x358 the models that the objects are put in
    muObjProcessTask* m_objProc;            // 0x370
    u32 m_playersPerMatch;                  // 0x374
    u32 m_entrants;                         // 0x378 how many players there are
    u32 unk37C;                             // 0x37C HYPOTHESIS: who leaves after a match (0: the losers, 1: the winners)
    u32 unk380;                             // 0x380 HYPOTHESIS: how many leave after a match
    u32 m_cursor;                           // 0x384
    u32 unk388;                             // 0x388 HYPOTHESIS: the line of the question (0: yes, 1: no)
    int m_ctrlPad;                          // 0x38C the pad whose picture is shown
    bool unk390;                            // 0x390 HYPOTHESIS: the cursor is on the button below the names
    bool m_padWarning;                      // 0x391 the warning of the controllers is shown
    muTourPanelCtrlTask* m_panel;           // 0x394
    muRuleTask* m_ruleTask;                 // 0x398 the menu of the rules while it is open
    int unk39C;                             // 0x39C
    nw4r::g3d::ResFile unk3A0;              // 0x3A0
    nw4r::g3d::ResFile m_resNameEntry;      // 0x3A4 "name_entry.brres"
    nw4r::g3d::ResFile unk3A8;              // 0x3A8
    nw4r::g3d::ResFile m_resWifiWnd;        // 0x3AC "wifi_notice_wnd.brres"
    muNameTask* m_nameWnd;                  // 0x3B0 the window where a name is picked
    gfArchive* m_archiveA;                  // 0x3B4
    gfArchive* m_archiveB;                  // 0x3B8
    bool m_loaded[7];                       // 0x3BC the files, the two archives, the camera
    gfFileIOHandle m_files[4];              // 0x3C4
    bool unk3D4;                            // 0x3D4 HYPOTHESIS: a new queue melee; if not, the data of the last one is read back

    muQueueMeleeRuleTask(bool isNew);
    void pushbackPanel(int mode);
    virtual void processAnim();
    virtual ~muQueueMeleeRuleTask();
    void drawSelectRule(bool isChanged, bool isFirst);
    void drawSelectConf(bool isFirst);
    void drawSelectName(u8 wasOnButton, bool isFirst);
    void setHelpPlayerNum(u32 msgIndex, u32 num, u32 helpIndex);
    void setRulePlayerNum(u32 msgIndex, int rule, int min, int max);
    void initMdlData();
};
static_assert(sizeof(muQueueMeleeRuleTask) == 0x3D8, "Class is wrong size!");

// The queue melee keeps its players in the data of the tournament.
static inline muTourData* getTourData() {
    return static_cast<muTourData*>(static_cast<void*>(g_GameGlobal->m_tournamentData));
}

// HYPOTHESIS: an inline helper; the menu always sets both priorities of a model together.
static inline void setPriorityDraw(MuObject* object, int priority) {
    object->m_scnMdl->SetPriorityDrawOpa(priority);
    object->m_scnMdl->SetPriorityDrawXlu(priority);
}

// HYPOTHESIS: an inline getter; the name window's call reads the scene before the buffer of its file.
static inline nw4r::g3d::ScnGroup* getScene(MenuRoot* root) {
    return root->scene;
}

static MuAnimNameData lbl_4_data_48[4] = {
    {0.0f, 9.0f, 0, "MenTrnRule0001_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0001_TopN__1", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0001_TopN__2", 1},
    {0.0f, 0.0f, 0, "MenTrnRule0001_TopN__0", 2},
};

static MuAnimNameData lbl_4_data_E0[3] = {
    {0.0f, 5.0f, 0, "MenTrnRule0021_TopN__1", 0xA},
    {0.0f, 5.0f, 0, "MenTrnRule0021_TopN__2", 0xA},
    {0.0f, 5.0f, 0, "MenTrnRule0021_TopN__3", 0xA},
};

static MuAnimNameData lbl_4_data_210[10] = {
    {0.0f, 240.0f, 1, "MenTrnRule0022_TopN__0", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0022_TopN__1", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0022_TopN__2", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0022_TopN__3", 0x11},
    {0.0f, 0.0f, 0, "MenTrnRule0022_TopN__4", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0023_TopN__0", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0023_TopN__1", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0023_TopN__2", 0x11},
    {0.0f, 240.0f, 1, "MenTrnRule0023_TopN__3", 0x11},
    {0.0f, 0.0f, 0, "MenTrnRule0023_TopN__4", 0x11},
};

static MuAnimNameData lbl_4_data_308[2] = {
    {0.0f, 9.0f, 0, "MenTrnRule0033_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0033_TopN__1", 1},
};

static MuAnimNameData lbl_4_data_360[2] = {
    {0.0f, 9.0f, 0, "MenTrnRule0040_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0040_TopN__1", 1},
};

static MuAnimNameData lbl_4_data_3B8[2] = {
    {0.0f, 9.0f, 0, "MenTrnRule0044_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0044_TopN__1", 1},
};

static MuAnimNameData lbl_4_data_410[2] = {
    {0.0f, 9.0f, 0, "MenTrnRule0046_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenTrnRule0046_TopN__1", 1},
};

// The files of the screen (the constructor copies the table as a whole).
struct qmFileTable {
    const char* m_paths[4];
};
extern qmFileTable lbl_4_data_550;

// HYPOTHESIS: an inline helper; its loop does not use the registers that a loop of the constructor itself gets.
static inline void readFiles(muQueueMeleeRuleTask* task, const char** paths) {
    for (u32 i = 0; i < 4; i++) {
        task->m_files[i].readRequest(paths[i], Heaps::MenuResource, 0, 0);
    }
}

muQueueMeleeRuleTask::muQueueMeleeRuleTask(bool isNew)
    : gfTask("muQueueMeleeRuleTask", Category_Info, 0xE, 6, true), m_state(0), m_result(0), unk4C(0), m_transition(false),
      m_nameDone(false), m_cursor(0), m_ctrlPad(0), unk390(false), m_padWarning(false), m_ruleTask(NULL), unk39C(0),
      m_nameWnd(NULL), unk3D4(isNew) {
    unk2C_b1 = false;
    m_root = MenuRoot::create("TourMeleeTask", 0x80, "/menu/defaultcamera/CharacterSelect.brres");
    muObjProcessTask* objProcess = muObjProcessTask::create(Heaps::MenuInstance);
    m_objProc = objProcess;
    objProcess->m_objs = m_objs;
    objProcess->m_count = 0x23;
    for (u32 i = 0; i < 0x23; i++) {
        m_objs[i] = NULL;
    }
    for (u32 i = 0; i < 6; i++) {
        m_mdls[i] = NULL;
    }
    m_resRuleA = nw4r::g3d::ResFile();
    m_resRuleB = nw4r::g3d::ResFile();
    unk3A0 = nw4r::g3d::ResFile();
    m_resNameEntry = nw4r::g3d::ResFile();
    unk3A8 = nw4r::g3d::ResFile();
    m_resWifiWnd = nw4r::g3d::ResFile();
    for (u32 i = 0; i < 7; i++) {
        m_loaded[i] = false;
    }
    m_archiveA = new (Heaps::MenuResource) gfArchive;
    m_archiveB = new (Heaps::MenuResource) gfArchive;
    qmFileTable files = lbl_4_data_550;
    fn_800151FC(m_archiveA, "/menu/tournament/TourRule.pac", Heaps::MenuResource, 0, 0, 0xFF);
    fn_800151FC(m_archiveB, "/menu/main/MenuRule.pac", Heaps::MenuResource, 0, 0, 0xFF);
    readFiles(this, files.m_paths);
    m_msg = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    m_msg->allocMsgBuf(0x100, 0x10);
    m_msgSlot = MuMsg::create(2, Heaps::MenuInstance, Heaps::MenuResource);
    m_msgSlot->allocMsgBuf(0x40, 0x10);
    fn_800B96E8(&m_ctrl, 0xF0);
    // The time of a match is one minute at least, unless the matches are played with stocks.
    gmSetRule* rule = g_GameGlobal->m_setRule;
    if (rule->m_ruleByte != 1 && rule->m_timeMinutes == 0) {
        rule->m_timeMinutes = 1;
    }
}

// BYTES: the strings of this table come after those of the constructor.
qmFileTable lbl_4_data_550 = {
    "/menu/msg/tour_qmelee_rule.msbin",
    "/menu/common/name_entry.brres",
    "/menu/msg/name_remote.msbin",
    "/menu/cmnwindow/wifi_notice_wnd.brres",
};

// Puts the models of a screen in the group that is shown.
void muQueueMeleeRuleTask::pushbackPanel(int mode) {
    switch (mode) {
    case 1:
        m_mdls[0]->Clear();
        m_mdls[0]->PushBack(m_objs[2]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_mdls[2], "pos00");
        break;
    case 2:
        m_mdls[0]->Clear();
        m_mdls[0]->PushBack(m_objs[3]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_objs[4]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_mdls[2], "pos00");
        break;
    case 3:
        m_mdls[0]->Clear();
        m_mdls[0]->PushBack(m_objs[3]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_objs[4]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_objs[5]->m_scnMdl, "pos00");
        m_mdls[0]->PushBack(m_mdls[1], "pos00");
        break;
    case 4:
        m_mdls[0]->Clear();
        m_mdls[0]->PushBack(m_objs[8]->m_scnMdl, "pos02");
        m_mdls[0]->PushBack(m_mdls[3], "pos00");
        break;
    }
}

// HYPOTHESIS: the arrows follow the limits of the number, and the number is shown on the model between them.
static inline void setNumber(muQueueMeleeRuleTask* task, u32 num, u32 min, u32 max) {
    if (num == min) {
        task->m_objs[9]->setFrameVisible(2.0f);
    } else if (num == max) {
        task->m_objs[9]->setFrameVisible(1.0f);
    } else {
        task->m_objs[9]->setFrameVisible(3.0f);
    }
    task->m_objs[10]->setFrameFlg((float)num, 6);
}

// HYPOTHESIS: an inline helper; the arguments are read before the memory of the task is allocated.
static inline muRuleTask* createRuleTask(nw4r::g3d::ScnGroup* group, gfArchive* archive, muPanelCtrlTask* panel, int mode, int priority) {
    muRuleTask* task = new (Heaps::MenuInstance) muRuleTask(group, archive, panel, mode, priority);
    task->init();
    return task;
}

// HYPOTHESIS: an inline helper; the number of connected pads, up to the four players of a match.
static inline u32 countPads() {
    gfPadStatus pad;
    u32 count = 0;
    for (int i = 0; i < 8 && count < 4; i++) {
        g_gfPadSystem->getSysPadStatus(i, &pad);
        if (pad.m_error >= 0) {
            count++;
        }
    }
    return count;
}

// HYPOTHESIS: an inline helper; the number of the slot is read once.
static inline void printSlotName(muQueueMeleeRuleTask* task, u32 slot) {
    task->m_msgSlot->printData(slot, task->m_slots[slot].m_name, strlen(task->m_slots[slot].m_name));
}

void muQueueMeleeRuleTask::processAnim() {
    if (m_transition && m_state != State_Load) {
        // A screen is changing: when the title has left, the next screen is drawn.
        if (m_objs[1]->m_modelAnim->getFrame() >= 5.0f) {
            switch (m_state) {
            case State_SelectPlayers:
                setNumber(this, m_playersPerMatch, 2, 4);
                m_objs[2]->setAnimName(&lbl_4_data_E0[m_playersPerMatch - 2], true);
                pushbackPanel(1);
                m_msg->printIndex(0, 0);
                m_msg->printIndex(1, 0x12);
                m_objs[2]->setFrameFlg(5.0f, 0xA);
                break;
            case State_SelectEntrants:
                setNumber(this, m_entrants, m_playersPerMatch + 1, 0x10);
                m_objs[3]->setFrameVisible((float)m_playersPerMatch);
                m_objs[4]->setFrameVisible((float)(m_entrants - m_playersPerMatch));
                pushbackPanel(2);
                m_msg->printIndex(0, 1);
                setRulePlayerNum(1, 2, m_playersPerMatch + 1, 0x10);
                m_objs[3]->setAnimName(&lbl_4_data_210[4], true);
                m_objs[4]->setAnimName(&lbl_4_data_210[9], true);
                break;
            case State_SelectRule:
                drawSelectRule(true, true);
                break;
            case State_Confirm:
                drawSelectConf(true);
                break;
            }
            m_transition = false;
        }
    } else {
        // The pads: the buttons of the Wii Remote and the Nunchuk are made to look like the ones of the GameCube pad.
        gfPadStatus pads[8];
        bool isMoved = false;
        bool isChanged = false;
        for (int i = 0; i < 8; i++) {
            g_gfPadSystem->getSysPadStatus(i, &pads[i]);
            if (pads[i].m_error >= 0) {
                switch (pads[i].m_controllerType) {
                case gfPadType::WIIMOTE: {
                    const gfPadButtons& buttons = pads[i].m_buttonsPressedThisFrame;
                    if (buttons.bits & 0x200000) {
                        pads[i].m_buttonsPressedThisFrame.bits |= gfPadButtons::X;
                    } else if (buttons.bits & 0x400000) {
                        pads[i].m_buttonsPressedThisFrame.bits |= gfPadButtons::Y;
                    }
                    break;
                }
                case gfPadType::NUNCHUK: {
                    u32 bits = pads[i].m_buttonsPressedThisFrame.bits & ~(gfPadButtons::X | gfPadButtons::Y);
                    pads[i].m_buttonsPressedThisFrame.bits = bits;
                    if (bits & 0x10000) {
                        pads[i].m_buttonsPressedThisFrame.bits |= gfPadButtons::Y;
                    } else if (bits & 0x20000) {
                        pads[i].m_buttonsPressedThisFrame.bits |= gfPadButtons::X;
                    }
                    break;
                }
                }
            }
        }
        gfPadStatus status;
        gfPadStatus ctrlStatus; // the pad whose picture is shown with the names
        gfPadSystem::merge(pads, 8, &status);
        status.clamp();
        fn_800B9984(&m_ctrl);
        status.m_buttonsPressedThisFrame2.bits |= m_ctrl.m_trigger;

        switch (m_state) {
        case State_Load: {
            if (!m_loaded[6]) {
                if (!m_root->m_isLoaded) {
                    break;
                }
                CameraController::getInstance()->changeInput(CameraController::MenuFixed);
                m_loaded[6] = true;
            }
            if (!m_loaded[4]) {
                if (!m_archiveA->unk9) {
                    break;
                }
                m_loaded[4] = true;
            }
            if (!m_loaded[5]) {
                if (!m_archiveB->unk9) {
                    break;
                }
                m_loaded[5] = true;
            }
            for (u32 i = 0; i < 4; i++) {
                if (!m_loaded[i] && m_files[i].m_request != NULL) {
                    if (!m_files[i].isReady()) {
                        return;
                    }
                    m_loaded[i] = true;
                }
            }
            m_resRuleA = nw4r::g3d::ResFile(m_archiveA->getData(Data_Type_Model, 0, 0xFFFE));
            nw4r::g3d::ResFile::Init(&m_resRuleA);
            m_resRuleB = nw4r::g3d::ResFile(m_archiveA->getData(Data_Type_Model, 1, 0xFFFE));
            nw4r::g3d::ResFile::Init(&m_resRuleB);
            unk3A0 = nw4r::g3d::ResFile(m_archiveA->getData(Data_Type_Model, 2, 0xFFFE));
            nw4r::g3d::ResFile::Init(&unk3A0);
            unk3A8 = nw4r::g3d::ResFile(m_archiveA->getData(Data_Type_Model, 3, 0xFFFE));
            nw4r::g3d::ResFile::Init(&unk3A8);
            m_resNameEntry = nw4r::g3d::ResFile(m_files[1].getBuffer());
            nw4r::g3d::ResFile::Init(&m_resNameEntry);
            m_resWifiWnd = nw4r::g3d::ResFile(m_files[3].getBuffer());
            nw4r::g3d::ResFile::Init(&m_resWifiWnd);
            g_sndSystem->playBGM(0x2701, 0, true);
            lbl_805A01D8->m_category = 0x2D;
            initMdlData();
            if (unk3D4) {
                m_state = State_SelectPlayers;
                u32 count = countPads();
                m_playersPerMatch = count;
                if (count < 2) {
                    m_playersPerMatch = 2;
                }
                unk380 = 0;
                unk37C = 0;
                m_entrants = 0x10;
                setNumber(this, m_playersPerMatch, 2, 4);
                m_objs[2]->setAnimName(&lbl_4_data_E0[m_playersPerMatch - 2], true);
                pushbackPanel(1);
                m_msg->printIndex(0, 0);
                m_msg->printIndex(1, 0x12);
                m_objs[2]->setFrameFlg(5.0f, 0xA);
                muTourData* data = getTourData();
                for (u32 i = 0; i < 16; i++) {
                    data->m_entrants[i].m_kind = 2;
                    data->m_entrants[i].m_slot = -1;
                    data->m_entrants[i].m_nameTag = 0x78;
                    data->m_entrants[i].m_character = 0x28;
                }
                g_sndSystem->playSEwithFixEffect(snd_se_menu_Narration_LoserOut, 1.0f, 1.0f);
            } else {
                m_state = State_SelectName;
                muTourData* data = getTourData();
                u8 count = 0;
                m_playersPerMatch = data->m_playersPerMatch;
                unk37C = data->m_unk02;
                unk380 = data->m_unk03;
                for (u32 i = 0; i < 16; i++) {
                    muTourEntrant* entrant = &data->m_entrants[i];
                    if (entrant->m_kind == 0) {
                        m_slots[i].m_isUsed = true;
                        count++;
                    } else {
                        m_slots[i].m_isUsed = false;
                    }
                    m_slots[i].m_nameTag = entrant->m_nameTag;
                    sprintf(m_slots[i].m_name, "%s", entrant->m_name);
                }
                data->m_count = count;
                m_entrants = data->m_count;
                drawSelectName(unk390, true);
                m_ctrlPad = gmGetMenuDecisionPad();
            }
            g_gfApplication->unkD0.endKeepScreen();
            break;
        }
        case State_SelectPlayers:
            if (status.m_buttonsPressedThisFrame2.bits & PAD_LEFT) {
                if (m_playersPerMatch > 2) {
                    isMoved = true;
                    m_playersPerMatch--;
                }
            } else if (status.m_buttonsPressedThisFrame2.bits & PAD_RIGHT) {
                if (m_playersPerMatch < 4) {
                    isMoved = true;
                    m_playersPerMatch++;
                }
            } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_state = State_SelectEntrants;
                m_entrants = m_playersPerMatch + 2;
                for (u32 i = 0; i < m_entrants; i++) {
                    m_slots[i].m_isUsed = true;
                }
                for (u32 i = m_entrants; i < 16; i++) {
                    m_slots[i].m_isUsed = false;
                }
                m_transition = true;
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_result = 2;
                m_state = State_Leave;
                g_gfApplication->unkD0.startKeepScreen();
            }
            if (isMoved) {
                g_sndSystem->playSE(snd_se_system_Counter, -1, 0, 0, -1);
                setNumber(this, m_playersPerMatch, 2, 4);
                m_objs[2]->setAnimName(&lbl_4_data_E0[m_playersPerMatch - 2], true);
            }
            break;
        case State_SelectEntrants:
            if (status.m_buttonsPressedThisFrame2.bits & PAD_LEFT) {
                if (m_entrants > m_playersPerMatch + 1) {
                    isMoved = true;
                    m_entrants--;
                }
            } else if (status.m_buttonsPressedThisFrame2.bits & PAD_RIGHT) {
                if (m_entrants < 16) {
                    isMoved = true;
                    m_entrants++;
                }
            } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_state = State_SelectRule;
                unk380 = m_playersPerMatch / 2;
                m_cursor = 0;
                m_transition = true;
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_state = State_SelectPlayers;
                m_transition = true;
            }
            if (isMoved) {
                g_sndSystem->playSE(snd_se_system_Counter, -1, 0, 0, -1);
                setNumber(this, m_entrants, m_playersPerMatch + 1, 0x10);
                m_objs[3]->setFrameVisible((float)m_playersPerMatch);
                m_objs[4]->setFrameVisible((float)(m_entrants - m_playersPerMatch));
                for (u32 i = 0; i < m_entrants; i++) {
                    m_slots[i].m_isUsed = true;
                }
                for (u32 i = m_entrants; i < 16; i++) {
                    m_slots[i].m_isUsed = false;
                }
            }
            break;
        case State_SelectRule: {
            bool isNumChanged = false;
            if (status.m_buttonsPressedThisFrame2.bits & PAD_LEFT) {
                if (m_cursor == 0) {
                    if (unk37C == 1) {
                        isMoved = true;
                        unk37C = 0;
                    }
                } else if (unk380 > 1) {
                    isMoved = true;
                    unk380--;
                    isNumChanged = true;
                }
            } else if (status.m_buttonsPressedThisFrame2.bits & PAD_RIGHT) {
                if (m_cursor == 0) {
                    if (unk37C == 0) {
                        unk37C = 1;
                        isMoved = true;
                    }
                } else if (unk380 < m_playersPerMatch) {
                    isMoved = true;
                    unk380++;
                    isNumChanged = true;
                }
            } else if ((status.m_buttonsPressedThisFrame2.bits & PAD_UP) && m_cursor == 1) {
                isChanged = true;
                m_cursor = 0;
            } else if ((status.m_buttonsPressedThisFrame2.bits & PAD_DOWN) && m_cursor == 0) {
                isChanged = true;
                m_cursor = 1;
            } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_state = State_Confirm;
                m_cursor = 1;
                m_transition = true;
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_state = State_SelectEntrants;
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_transition = true;
            }
            if (isMoved) {
                g_sndSystem->playSE(snd_se_system_Page_Change, -1, 0, 0, -1);
                drawSelectRule(isNumChanged, false);
            } else if (isChanged) {
                g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
                drawSelectRule(isNumChanged, false);
            }
            break;
        }
        case State_Confirm: {
            if ((status.m_buttonsPressedThisFrame2.bits & PAD_UP) && m_cursor == 1) {
                isMoved = true;
                m_cursor = 0;
            } else if ((status.m_buttonsPressedThisFrame2.bits & PAD_DOWN) && m_cursor == 0) {
                isMoved = true;
                m_cursor = 1;
            } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                if (m_cursor == 0) {
                    m_state = State_OpenRuleMenu;
                    m_root->scene->Remove(m_objs[0]->m_scnMdl);
                    m_root->scene->Remove(m_mdls[0]);
                    m_root->scene->Insert(m_root->scene->Size(), m_objs[0x22]->m_scnMdl);
                } else {
                    m_state = State_SelectName;
                    m_cursor = 0;
                    unk390 = false;
                    m_transition = true;
                    m_nameDone = false;
                    drawSelectName(0, true);
                    m_ctrlPad = muMenuController::getAButtonPushedControllerID();
                }
                if (m_padWarning) {
                    m_objs[12]->setAnimName(&lbl_4_data_308[1], true);
                    m_padWarning = false;
                }
                break;
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_objs[1]->setAnimName(&lbl_4_data_48[1], true);
                m_cursor = 0;
                m_state = State_SelectRule;
                m_transition = true;
                if (m_padWarning) {
                    m_objs[12]->setAnimName(&lbl_4_data_308[1], true);
                    m_padWarning = false;
                    break;
                }
            }
            if (isMoved) {
                g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
                drawSelectConf(false);
            }
            // The notice shows up when there are less controllers than the players in a match need.
            int i;
            u32 count;
            for (i = 0, count = 0; i < 8; i++) {
                gfPadStatus pad;
                g_gfPadSystem->getSysPadStatus(i, &pad);
                if (pad.m_error >= 0) {
                    count++;
                }
            }
            if (count < m_playersPerMatch) {
                if (!m_padWarning) {
                    m_objs[12]->setAnimName(&lbl_4_data_308[0], true);
                    m_padWarning = true;
                }
            } else if (m_padWarning) {
                m_objs[12]->setAnimName(&lbl_4_data_308[1], true);
                m_padWarning = false;
            }
            break;
        }
        case State_OpenRuleMenu:
            m_ruleTask = createRuleTask(m_root->scene, m_archiveB, m_panel, 1, 0x17);
            m_state = State_RuleMenu;
            break;
        case State_RuleMenu:
            if (m_ruleTask->m_end) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_ruleTask->removeObj();
                m_ruleTask->exit();
                m_ruleTask = NULL;
                m_root->scene->Remove(m_objs[0x22]->m_scnMdl);
                m_root->scene->Insert(m_root->scene->Size(), m_objs[0]->m_scnMdl);
                m_root->scene->Insert(m_root->scene->Size(), m_mdls[0]);
                m_state = State_Confirm;
                drawSelectConf(true);
            }
            break;
        case State_SelectName: {
            g_gfPadSystem->getSysPadStatus(m_ctrlPad, &ctrlStatus);
            MuObject* object = m_objs[13];
            float frame;
            if (ctrlStatus.m_error != 0) {
                frame = -1.0f;
            } else {
                switch (ctrlStatus.m_controllerType) {
                case gfPadType::GCC:
                    frame = 0.0f;
                    break;
                case gfPadType::WII_CLASSIC:
                    frame = 3.0f;
                    break;
                case gfPadType::WIIMOTE:
                    frame = 2.0f;
                    break;
                case gfPadType::NUNCHUK:
                    frame = 1.0f;
                    break;
                default:
                    frame = 4.0f;
                    break;
                }
            }
            if (frame >= 0.0f) {
                object->setFrameFlg(frame, 4);
            }
            u8 wasOnButton = unk390;
            if (unk390) {
                if (status.m_buttonsPressedThisFrame2.bits & PAD_UP) {
                    isMoved = true;
                    unk390 = false;
                } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                    g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                    m_state = State_Question;
                    unk388 = 1;
                    m_objs[14]->setAnimName(&lbl_4_data_3B8[0], true);
                    m_objs[14]->changeClrAnimNIf("MenTrnRule0044_TopN__1");
                } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                    g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    m_state = State_Confirm;
                    m_cursor = 1;
                    unk390 = false;
                    m_objs[13]->changeClrAnimNIf("MenTrnRule0040_TopN__0");
                    drawSelectConf(true);
                    m_objs[1]->setFrameVisible(1.0f);
                    m_objs[1]->setAnimName(&lbl_4_data_48[0], true);
                    m_objs[1]->setFrameNode(9.0f);
                    m_objs[13]->setAnimName(&lbl_4_data_360[1], true);
                    m_objs[15]->setAnimName(&lbl_4_data_410[1], true);
                }
            } else {
                if (status.m_buttonsPressedThisFrame2.bits & PAD_LEFT) {
                    if (m_cursor >= 4) {
                        isMoved = true;
                        m_cursor -= 4;
                    }
                } else if (status.m_buttonsPressedThisFrame2.bits & PAD_RIGHT) {
                    if (m_cursor + 4 < 16) {
                        isMoved = true;
                        m_cursor += 4;
                    }
                } else if (status.m_buttonsPressedThisFrame2.bits & PAD_UP) {
                    if (m_cursor % 4 != 0) {
                        isMoved = true;
                        m_cursor--;
                    }
                } else if (status.m_buttonsPressedThisFrame2.bits & PAD_DOWN) {
                    if (m_cursor % 4 < 3) {
                        isMoved = true;
                        m_cursor++;
                    } else if (m_cursor % 4 == 3) {
                        unk390 = true;
                        isMoved = true;
                    }
                } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
                    unk390 = true;
                    isMoved = true;
                } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::X) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Y)) {
                    if (m_slots[m_cursor].m_isUsed) {
                        if (m_entrants > m_playersPerMatch + 1) {
                            isMoved = true;
                            m_slots[m_cursor].m_isUsed = false;
                            m_entrants--;
                        } else {
                            g_sndSystem->playSE(snd_se_system_Beep, -1, 0, 0, -1);
                        }
                    } else {
                        m_slots[m_cursor].m_isUsed = true;
                        isMoved = true;
                        m_entrants++;
                    }
                } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) {
                    if (m_slots[m_cursor].m_isUsed) {
                        g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                        m_nameDone = false;
                        m_state = State_NameWindow;
                        m_nameWnd = muNameTask::create(getScene(m_root), muNameTask::Kind_TrnRule, &unk3A0, &m_resNameEntry, 0xF0, 0x16, NULL, NULL,
                                                       &unk3A8, m_files[2].getBuffer(), &m_resWifiWnd);
                        for (u32 i = 0; i < 16; i++) {
                            if (m_cursor != i) {
                                m_nameWnd->disableSelectName(m_slots[i].m_nameTag);
                            }
                        }
                    }
                } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                    g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    m_state = State_Confirm;
                    m_cursor = 1;
                    unk390 = false;
                    m_objs[13]->changeClrAnimNIf("MenTrnRule0040_TopN__0");
                    drawSelectConf(true);
                    m_objs[1]->setFrameVisible(1.0f);
                    m_objs[1]->setAnimName(&lbl_4_data_48[0], true);
                    m_objs[1]->setFrameNode(9.0f);
                    m_objs[13]->setAnimName(&lbl_4_data_360[1], true);
                    m_objs[15]->setAnimName(&lbl_4_data_410[1], true);
                }
            }
            if (isMoved) {
                g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
                drawSelectName(wasOnButton, false);
            }
            break;
        }
        case State_NameWindow:
            switch (m_nameWnd->m_resultKind) {
            case muNameTask::Result_Chosen:
            case muNameTask::Result_NewName:
                if (!m_nameDone) {
                    m_slots[m_cursor].m_nameTag = m_nameWnd->m_resultNameNo;
                    g_GameGlobal->getName(m_nameWnd->m_resultNameNo, m_slots[m_cursor].m_name);
                    printSlotName(this, m_cursor);
                    m_nameWnd->m_step = muNameTask::Step_Leave;
                    muTourEntrant* entrant = &getTourData()->m_entrants[m_cursor];
                    entrant->m_character = 0x3E;
                    entrant->m_color = 0;
                    m_nameDone = true;
                }
                break;
            case muNameTask::Result_Cancelled:
                if (!m_nameDone) {
                    g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    m_nameDone = true;
                }
                break;
            case muNameTask::Result_Closed:
                m_state = State_SelectName;
                m_nameWnd->exit();
                m_nameWnd = NULL;
                break;
            }
            break;
        case State_Question:
            if ((status.m_buttonsPressedThisFrame2.bits & PAD_UP) && unk388 == 1) {
                g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
                unk388 = 0;
                m_objs[14]->changeClrAnimNIf("MenTrnRule0044_TopN__0");
            } else if ((status.m_buttonsPressedThisFrame2.bits & PAD_DOWN) && unk388 == 0) {
                g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
                unk388 = 1;
                m_objs[14]->changeClrAnimNIf("MenTrnRule0044_TopN__1");
            } else if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start)) {
                if (unk388 == 0) {
                    g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
                    m_result = 1;
                    m_state = State_Leave;
                    muTourData* data = getTourData();
                    data->m_count = m_entrants;
                    data->m_playersPerMatch = m_playersPerMatch;
                    if (unk37C == 0) {
                        data->m_unk02 = 0;
                    } else {
                        data->m_unk02 = 1;
                    }
                    data->m_unk03 = unk380;
                    for (u32 i = 0; i < 16; i++) {
                        muTourEntrant* entrant = &data->m_entrants[i];
                        if (m_slots[i].m_isUsed) {
                            entrant->m_kind = 0;
                        } else {
                            entrant->m_kind = 2;
                        }
                        sprintf(entrant->m_name, "%s", m_slots[i].m_name);
                        entrant->m_nameTag = m_slots[i].m_nameTag;
                    }
                    g_gfApplication->unkD0.startKeepScreen();
                } else {
                    g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    m_objs[14]->setAnimName(&lbl_4_data_3B8[1], true);
                    m_state = State_SelectName;
                }
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) {
                g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                m_objs[14]->setAnimName(&lbl_4_data_3B8[1], true);
                m_state = State_SelectName;
            }
            break;
        }
    }
}

muQueueMeleeRuleTask::~muQueueMeleeRuleTask() {
    for (u32 i = 0; i < 6; i++) {
        if (m_mdls[i] != NULL) {
            m_mdls[i]->Destroy();
            m_mdls[i] = NULL;
        }
    }
    for (u32 i = 0; i < 0x23; i++) {
        if (m_objs[i] != NULL) {
            delete m_objs[i];
            m_objs[i] = NULL;
        }
    }
    delete m_archiveA;
    delete m_archiveB;
    gfHeapManager::free(m_files[0].getBuffer());
    m_files[0].release();
    gfHeapManager::free(m_files[1].getBuffer());
    m_files[1].release();
    gfHeapManager::free(m_files[2].getBuffer());
    m_files[2].release();
    gfHeapManager::free(m_files[3].getBuffer());
    m_files[3].release();
    delete m_msg;
    delete m_msgSlot;
    m_objProc->exit();
    m_objProc = NULL;
    m_root->exit();
    m_root = NULL;
    if (m_ruleTask != NULL) {
        m_ruleTask->exit();
        m_ruleTask = NULL;
    }
    if (m_nameWnd != NULL) {
        m_nameWnd->exit();
        m_nameWnd = NULL;
    }
    if (m_panel != NULL) {
        m_panel->exit();
        m_panel = NULL;
    }
}

// The screen of who leaves after a match (the losers or the winners) and how many.
void muQueueMeleeRuleTask::drawSelectRule(bool isChanged, bool isFirst) {
    if (m_cursor == 0) {
        m_objs[5]->setFrameNode(0.0f);
        m_objs[6]->setFrameNode(1.0f);
        m_msg->printIndex(0, 2);
    } else {
        m_objs[5]->setFrameNode(1.0f);
        m_objs[6]->setFrameNode(0.0f);
        m_msg->printIndex(0, 3);
    }
    if (unk37C == 0) {
        m_objs[5]->setFrameVisible(2.0f);
        m_msg->printIndex(2, 8);
    } else {
        m_objs[5]->setFrameVisible(1.0f);
        m_msg->printIndex(2, 9);
    }
    if (unk380 == 1) {
        m_objs[6]->setFrameVisible(2.0f);
    } else if (unk380 == m_playersPerMatch) {
        m_objs[6]->setFrameVisible(1.0f);
    } else {
        m_objs[6]->setFrameVisible(3.0f);
    }
    m_objs[7]->setFrameFlg((float)unk380, 6);

    char buffer[0x100];
    int size;
    memset(buffer, 0, sizeof(buffer));
    const char* text = m_msg->getMsgData(unk37C + 0x14, &size);
    memcpy(buffer, text, size);
    int length = size;
    text = m_msg->getMsgData(unk380 + 0x1F, &size);
    memcpy(buffer + length, text, size);
    length += size;
    text = m_msg->getMsgData(0x16, &size);
    memcpy(buffer + length, text, size);
    m_msg->printData(1, buffer, length + size);

    if (isChanged) {
        if (unk380 > m_entrants - m_playersPerMatch) {
            m_objs[3]->setAnimName(&lbl_4_data_210[m_entrants - m_playersPerMatch - 1], true);
            m_objs[4]->setAnimName(&lbl_4_data_210[m_entrants - m_playersPerMatch + 4], true);
        } else {
            m_objs[3]->setAnimName(&lbl_4_data_210[unk380 - 1], true);
            m_objs[4]->setAnimName(&lbl_4_data_210[unk380 + 4], true);
        }
    }
    if (isFirst) {
        m_objs[3]->setFrameVisible((float)m_playersPerMatch);
        m_objs[4]->setFrameVisible((float)(m_entrants - m_playersPerMatch));
        pushbackPanel(3);
    }
}

// Shows a number with the text that follows it. The map has the function; its code is inlined in both of its callers.
// BYTES: the number is compared unsigned but divided signed.
inline void muQueueMeleeRuleTask::setHelpPlayerNum(u32 msgIndex, u32 num, u32 helpIndex) {
    char buffer[0x80];
    int size;
    int length = 0;
    memset(buffer, 0, sizeof(buffer));
    const char* text;
    if (num >= 10) {
        text = m_msg->getMsgData((int)num / 10 + 0x1F, &size);
        memcpy(buffer, text, size);
        length = size;
    }
    text = m_msg->getMsgData((int)num % 10 + 0x1F, &size);
    memcpy(buffer + length, text, size);
    length += size;
    text = m_msg->getMsgData(helpIndex, &size);
    memcpy(buffer + length, text, size);
    m_msg->printData(msgIndex, buffer, length + size);
}

// The screen with all the rules, before the names are picked.
void muQueueMeleeRuleTask::drawSelectConf(bool isFirst) {
    m_objs[11]->setFrameNode((float)m_cursor);
    m_msg->setAlignMode(1, MuMsg::Align_Center);
    m_msg->printIndex(0, m_cursor + 4);
    m_msg->printIndex(1, m_cursor + 0x17);
    if (isFirst) {
        pushbackPanel(4);
        setHelpPlayerNum(3, m_playersPerMatch, 6);
        setHelpPlayerNum(4, m_entrants, 7);
        m_msg->printIndex(5, unk37C + 8);
        setHelpPlayerNum(6, unk380, 0xA);

        char buffer[0x100];
        int size;
        gmSetRule* rule = g_GameGlobal->m_setRule;
        int length = 0;
        const char* text;
        memset(buffer, 0, sizeof(buffer));
        switch (rule->m_ruleByte) {
        case 0:
            if (rule->m_timeMinutes >= 10) {
                text = m_msg->getMsgData(rule->m_timeMinutes / 10 + 0x1F, &size);
                memcpy(buffer, text, size);
                length = size;
            }
            text = m_msg->getMsgData(rule->m_timeMinutes % 10 + 0x1F, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0x29, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0xB, &size);
            memcpy(buffer + length, text, size);
            length += size;
            break;
        case 1:
            if (rule->m_stockCount >= 10) {
                text = m_msg->getMsgData(rule->m_stockCount / 10 + 0x1F, &size);
                memcpy(buffer, text, size);
                length = size;
            }
            text = m_msg->getMsgData(rule->m_stockCount % 10 + 0x1F, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0x2A, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0xC, &size);
            memcpy(buffer + length, text, size);
            length += size;
            break;
        case 2:
            if (rule->m_timeMinutes >= 10) {
                text = m_msg->getMsgData(rule->m_timeMinutes / 10 + 0x1F, &size);
                memcpy(buffer, text, size);
                length = size;
            }
            text = m_msg->getMsgData(rule->m_timeMinutes % 10 + 0x1F, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0x29, &size);
            memcpy(buffer + length, text, size);
            length += size;
            text = m_msg->getMsgData(0xD, &size);
            memcpy(buffer + length, text, size);
            length += size;
            break;
        }
        m_msg->printData(7, buffer, length);

        memset(buffer, 0, sizeof(buffer));
        text = m_msg->getMsgData(0xE, &size);
        memcpy(buffer, text, size);
        buffer[size] = '\n';
        length = size + 1;
        text = m_msg->getMsgData(0xF, &size);
        memcpy(buffer + length, text, size);
        length += size;
        text = m_msg->getMsgData(m_playersPerMatch + 0x1F, &size);
        memcpy(buffer + length, text, size);
        length += size;
        text = m_msg->getMsgData(0x10, &size);
        memcpy(buffer + length, text, size);
        length += size;
        m_msg->printData(8, buffer, length);
    }
}

// The screen of the names: who plays, the cursor, and the rules above them.
void muQueueMeleeRuleTask::drawSelectName(u8 wasOnButton, bool isFirst) {
    for (int i = 0; i < 16; i++) {
        if (m_slots[i].m_isUsed) {
            m_objs[18 + i]->setFrameMatCol(1.0f);
            setPriorityDraw(m_objs[18 + i], 0x14);
            m_msgSlot->setFontColor(i, 0, 0, 0, 0xFF);
        } else {
            m_objs[18 + i]->setFrameMatCol(0.0f);
            setPriorityDraw(m_objs[18 + i], 0x13);
            m_msgSlot->setFontColor(i, 0xDA, 0xDA, 0xDA, 0xFF);
        }
        m_msgSlot->printData(i, m_slots[i].m_name, strlen(m_slots[i].m_name));
    }
    m_mdls[5]->Remove(m_objs[17]->m_scnMdl);
    if (!unk390) {
        char node[8];
        sprintf(node, "pos%02d", m_cursor);
        m_mdls[5]->PushBack(m_objs[17]->m_scnMdl, node);
    }
    if (wasOnButton != unk390) {
        if (unk390) {
            m_objs[13]->changeClrAnimNIf("MenTrnRule0040_TopN__2");
        } else {
            m_objs[13]->changeClrAnimNIf("MenTrnRule0040_TopN__0");
        }
    }
    setHelpPlayerNum(0xC, m_playersPerMatch, 6);
    setHelpPlayerNum(0xD, m_entrants, 7);
    m_msg->printIndex(0xE, unk37C + 8);
    setHelpPlayerNum(0xF, unk380, 0xA);
    if (isFirst) {
        m_msg->setAlignMode(1, MuMsg::Align_Left);
        m_msg->printIndex(1, 0x19);
        m_mdls[0]->Clear();
        m_msg->printf(0, "");
        m_objs[1]->setFrameVisible(3.0f);
        m_objs[1]->setAnimName(&lbl_4_data_48[2], true);
        m_objs[13]->setAnimName(&lbl_4_data_360[0], true);
        m_objs[15]->setAnimName(&lbl_4_data_410[0], true);
    }
}

void muQueueMeleeRuleTask::setRulePlayerNum(u32 msgIndex, int rule, int min, int max) {
    char buffer[0x80];
    int size;
    memset(buffer, 0, sizeof(buffer));
    const char* text = m_msg->getMsgData(min + 0x1F, &size);
    memcpy(buffer, text, size);
    int length = size;
    text = m_msg->getMsgData(0x2B, &size);
    memcpy(buffer + length, text, size);
    length += size;
    if (max >= 10) {
        text = m_msg->getMsgData(max / 10 + 0x1F, &size);
        memcpy(buffer + length, text, size);
        length += size;
    }
    text = m_msg->getMsgData(max % 10 + 0x1F, &size);
    memcpy(buffer + length, text, size);
    length += size;
    if (rule == 1) {
        text = m_msg->getMsgData(0x12, &size);
    } else {
        text = m_msg->getMsgData(0x13, &size);
    }
    memcpy(buffer + length, text, size);
    m_msg->printData(msgIndex, buffer, length + size);
}

// HYPOTHESIS: an inline helper; the arguments are read before the memory of the task is allocated.
static inline muTourPanelCtrlTask* createPanel(MuObject* option, void* msgData) {
    muTourPanelCtrlTask* panel = new (Heaps::MenuInstance) muTourPanelCtrlTask(option, msgData);
    panel->init();
    return panel;
}

// Makes the models of the menu, puts the texts on them and gets the groups of the scene ready.
void muQueueMeleeRuleTask::initMdlData() {
    // BYTES: the original has this table (the two values of unk37C) in its .rodata, though nothing reads it.
    const char* const names[2] = {"LOSER", "WINNER"};
    // The number of the model of each object (MenTrnRule<number>_TopN).
    const int modelNo[18] = {0, 1, 21, 22, 23, 24, 25, 31, 26, 30, 31, 32, 33, 40, 44, 46, 60, 62};
    m_objs[0] = MuObject::create(&m_resRuleA, "MenTrnRule0000_TopN", 0x10, NULL, Heaps::MenuInstance);
    m_objs[1] = MuObject::create(&m_resRuleA, "MenTrnRule0001_TopN", 0x11, NULL, Heaps::MenuInstance);
    for (u32 i = 2; i < 18; i++) {
        char name[0x40];
        sprintf(name, "MenTrnRule%04d_TopN", modelNo[i]);
        m_objs[i] = MuObject::create(&m_resRuleA, name, 0x12, NULL, Heaps::MenuInstance);
    }
    setPriorityDraw(m_objs[17], 0x15);
    setPriorityDraw(m_objs[14], 0x15);
    setPriorityDraw(m_objs[4], 0x13);
    for (u32 i = 0; i < 16; i++) {
        m_objs[18 + i] = MuObject::create(&m_resRuleA, "MenTrnRule0061_TopN", 0x13, NULL, Heaps::MenuInstance);
    }
    m_objs[0x22] = MuObject::create(&m_resRuleB, "MenTrnOption0000_TopN", 0x10, NULL, Heaps::MenuInstance);
    m_panel = createPanel(m_objs[0x22], NULL);

    // The groups of the models: how many models each one takes, and the object it is made on.
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    const int groupCapacity[6] = {4, 1, 1, 1, 1, 17};
    const int groupBase[6] = {1, 6, 9, 11, 13, 16};
    for (u32 i = 0; i < 6; i++) {
        u32 size;
        m_mdls[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, groupCapacity[i], m_objs[groupBase[i]]->m_scnMdl);
    }
    m_mdls[1]->PushBack(m_objs[7]->m_scnMdl, "pos00");
    m_mdls[2]->PushBack(m_objs[10]->m_scnMdl, "pos00");
    m_mdls[4]->PushBack(m_mdls[5], "pos00");
    for (u32 i = 0; i < 16; i++) {
        char node[8];
        sprintf(node, "pos%02d", i);
        m_mdls[5]->PushBack(m_objs[18 + i]->m_scnMdl, node);
    }
    m_root->scene->Insert(m_root->scene->Size(), m_objs[0]->m_scnMdl);
    m_root->scene->Insert(m_root->scene->Size(), m_objs[12]->m_scnMdl);
    m_root->scene->Insert(m_root->scene->Size(), m_mdls[0]);
    m_root->scene->Insert(m_root->scene->Size(), m_mdls[4]);
    m_root->scene->Insert(m_root->scene->Size(), m_objs[15]->m_scnMdl);
    m_root->scene->Insert(m_root->scene->Size(), m_objs[14]->m_scnMdl);

    // The start state of the animations of the models.
    m_objs[0]->changeNodeAnimNIf("MenTrnRule0000_TopN__0");
    m_objs[1]->setAnimName(&lbl_4_data_48[3], true);
    m_objs[1]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objs[1]->setFrameVisible(1.0f);
    m_objs[1]->setAnimName(&lbl_4_data_48[0], true);
    m_objs[3]->changeVisAnimNIf("MenTrnRule0022_TopN__0");
    m_objs[3]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objs[4]->changeVisAnimNIf("MenTrnRule0023_TopN__0");
    m_objs[4]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objs[5]->changeVisAnimNIf("MenTrnRule0024_TopN__0");
    m_objs[5]->changeNodeAnimNIf("MenTrnRule0024_TopN__0");
    m_objs[5]->changeClrAnimNIf("MenTrnRule0024_TopN__0");
    m_objs[5]->setUpdateRateFlg(0.0f, 3);
    m_objs[6]->changeVisAnimNIf("MenTrnRule0025_TopN__0");
    m_objs[6]->changeNodeAnimNIf("MenTrnRule0025_TopN__0");
    m_objs[6]->changeClrAnimNIf("MenTrnRule0025_TopN__0");
    m_objs[6]->setUpdateRateFlg(0.0f, 3);
    m_objs[9]->changeVisAnimNIf("MenTrnRule0030_TopN__0");
    m_objs[9]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objs[9]->changeClrAnimNIf("MenTrnRule0030_TopN__0");
    m_objs[10]->changeVisAnimNIf("MenTrnRule0031_TopN__0");
    m_objs[10]->changeTexPatAnimNIf("MenTrnRule0031_TopN__0");
    m_objs[10]->setUpdateRateFlg(0.0f, 6);
    m_objs[7]->changeVisAnimNIf("MenTrnRule0031_TopN__0");
    m_objs[7]->changeTexPatAnimNIf("MenTrnRule0031_TopN__0");
    m_objs[7]->setUpdateRateFlg(0.0f, 6);
    m_objs[11]->changeNodeAnimNIf("MenTrnRule0032_TopN__0");
    m_objs[11]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    m_objs[11]->changeClrAnimNIf("MenTrnRule0032_TopN__0");
    m_objs[13]->changeVisAnimNIf("MenTrnRule0040_TopN__0");
    m_objs[13]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_objs[13]->changeAnimN(0, 4, false, false);
    for (u32 i = 0; i < 16; i++) {
        m_objs[18 + i]->changeClrAnimNIf("MenTrnRule0061_TopN__0");
        m_objs[18 + i]->changeTexPatAnimNIf("MenTrnRule0061_TopN__0");
        m_objs[18 + i]->setUpdateRateFlg(0.0f, 0x14);
        m_objs[18 + i]->setFrameTex((float)(i + 1));
    }
    m_objs[17]->changeClrAnimNIf("MenTrnRule0062_TopN__0");

    // The texts of the models.
    m_msg->setMsgData(m_files[0].getBuffer());
    m_msgSlot->setMsgData(m_msg->getBinary());
    m_msg->attachScnMdlSimple(0, m_objs[1]->m_sceneModel, 0, 1.0f / 16.0f);
    m_msg->attachScnMdlSimple(1, m_objs[1]->m_sceneModel, 1, 1.0f / 16.0f);
    m_msg->attachScnMdlSimple(2, m_objs[5]->m_sceneModel, 0, 1.0f / 16.0f);
    m_msg->attachScnMdlSimple(7, m_objs[11]->m_sceneModel, 0, 1.0f / 16.0f);
    m_msg->attachScnMdlSimple(8, m_objs[12]->m_sceneModel, 0, 1.0f / 16.0f);
    m_msg->attachScnMdlSimple(9, m_objs[13]->m_sceneModel, 0, 1.0f / 22.0f);
    m_msg->attachScnMdlSimple(10, m_objs[13]->m_sceneModel, 1, 1.0f / 22.0f);
    m_msg->attachScnMdlSimple(11, m_objs[14]->m_sceneModel, 0, 1.0f / 16.0f);
    for (int i = 0; i < 4; i++) {
        m_msg->attachScnMdlSimple(i + 3, m_objs[8]->m_sceneModel, i, 1.0f / 16.0f);
        m_msg->attachScnMdlSimple(i + 12, m_objs[15]->m_sceneModel, i, 1.0f / 16.0f);
    }
    for (int i = 0; i < 16; i++) {
        m_msgSlot->attachScnMdlSimple(i, m_objs[18 + i]->m_sceneModel, 0, 1.0f / 16.0f);
        m_msgSlot->setFontType(i, 1);
    }
    const u8 textColorA[9][3] = {
        {200, 200, 200}, {232, 232, 232}, {0, 0, 0}, {10, 80, 160}, {10, 80, 160}, {10, 80, 160}, {10, 80, 160}, {0, 0, 0}, {255, 255, 255},
    };
    for (int i = 0; i <= 8; i++) {
        m_msg->setAlignMode(i, MuMsg::Align_Center);
        m_msg->setFontWidthModeAuto(i);
        m_msg->setFontColor(i, textColorA[i][0], textColorA[i][1], textColorA[i][2], 0xFF);
    }
    m_msg->getWScale(8, 50.0f);
    m_msg->setFontWidthModeProportional(8);
    const u8 textColorB[7][3] = {
        {95, 108, 168}, {95, 108, 168}, {10, 80, 160}, {10, 80, 160}, {10, 80, 160}, {10, 80, 160}, {10, 80, 160},
    };
    for (int i = 9, j = 0; i < 16; i++, j++) {
        if (i == 9 || i == 10) {
            m_msg->setAlignMode(i, MuMsg::Align_Left);
            m_msg->setFontWidthModeAuto(i);
        }
        m_msg->setFontColor(i, textColorB[j][0], textColorB[j][1], textColorB[j][2], 0xFF);
    }
    m_msg->printIndex(10, 0x1B);
    m_msg->printIndex(11, 0x1C);
    for (int i = 0; i < 16; i++) {
        m_msgSlot->setAlignMode(i, MuMsg::Align_Left);
        m_msgSlot->setFontWidthModeAuto(i);
    }

    // The names start with the number of the player.
    for (int i = 0; i < 16; i++) {
        int length = 0;
        m_slots[i].m_isUsed = false;
        m_slots[i].m_nameTag = 0x78;
        int size;
        char* name = m_slots[i].m_name;
        memset(name, 0, sizeof(m_slots[i].m_name));
        const char* text = m_msgSlot->getMsgData(0x1D, &size);
        memcpy(name + length, text, size);
        length += size;
        text = m_msgSlot->getMsgData((i + 1) / 10 + 0x1F, &size);
        memcpy(name + length, text, size);
        length += size;
        text = m_msgSlot->getMsgData((i + 1) % 10 + 0x1F, &size);
        memcpy(name + length, text, size);
    }
}

// MATCH-ONLY: fn_4_350 of the original is the weak constructor of gfFileIOHandle, which the class above already makes under
// its real name. This copy only keeps the name that symbols.txt has for it; it can go once the symbol is renamed.
extern "C" void fn_4_350(int* p) {
    *p = 0;
}
