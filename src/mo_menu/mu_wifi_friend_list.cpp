#define MU_WIFI_FRIEND_LIST_IMPL

#include <gf/gf_heap_manager.h>
#include <gf/gf_mii.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <math.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <ms/ms_tag_processor.h>
#include <mt/mt_vector.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_match.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>
#include <ut/ut_relocate.h>

// The friend list of the Wi-Fi menu (module sora_menu_friend_list). The class is only described by the members the
// decompiled functions touch.
/// Function names come from the sora_menu_friend_list map.

// What the scene hands to the menu (declared the same in src/mo_scene/sora_scene/sc_net_friend_list.cpp).
struct scNetFriendListParam {
    int m_mode;
    nw4r::g3d::ResFile* m_res0;
    nw4r::g3d::ResFile* m_res1;
    nw4r::g3d::ResFile* m_res2;
    nw4r::g3d::ResFile* m_res3;
    void* m_msg;
    void* m_msg2;
    nw4r::g3d::ScnGroup* m_scene;
    void* m_msgCommon;
    void* m_rflRes;
    int m_rflSize;
    u32 m_pad;
    int m_unk30;
};

// main.dol functions without a name (the first argument is the object they belong to)
extern "C" int fn_800CBCB0(muWifiInterfaceTask* task, int* code);
extern "C" int fn_800CCA9C(muWifiInterfaceTask* task, int* unk1, int* unk2);
extern "C" void fn_800CCEC4(muWifiInterfaceTask* task, int unk);
extern "C" u64 fn_800D2120(muWifiInterfaceTask* task, int index);
extern "C" void fn_800D26D0(muWifiInterfaceTask* task, int index, const wchar_t* name);
extern "C" void fn_800D353C(muWifiInterfaceTask* task);
extern "C" int fn_80147784(NtMatching* matching, u64 code, int unk);
extern "C" void fn_8014792C(NtMatching* matching);
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);
extern NtMatching* lbl_805A0434;

class muWifiFriendListTask;
extern "C" u8 fn_14_6538();
extern "C" void initMsg__20muWifiFriendListTaskFPv(muWifiFriendListTask* self, void* msgData);
extern "C" void dispFriendPanel__20muWifiFriendListTaskFiUc(muWifiFriendListTask* self, int panel, u8 index);

// NtMatching::thSaveUserDataNow(): saves the user data of the Wi-Fi in a thread
extern "C" void thSaveUserDataNow__10NtMatchingFv();

// A report of the Wi-Fi code that the release does not print.
void netReport(const char* format, ...) { }

class muWifiFriendListTask : public gfTask {
public:
    // One friend of the list. HYPOTHESIS: the names of the fields follow the getters of muWifiInterfaceTask that fill them.
    struct Friend {
        u8 m_id;                            // 0x00 the number in the friend roster of the Wi-Fi task
        u8 m_icon;                          // 0x01 the icon (0xFF: the Mii of the friend)
        int m_status;                       // 0x04
        u8 m_roundTripTime;                 // 0x08
        char m_name[0x15];                  // 0x09
        char m_comment[0x52];               // 0x1E
        int m_players;                      // 0x70
        u64 m_code;                         // 0x78 the friend code (only while the friend is not registered yet)
    };
    // One icon that can be chosen.
    struct Icon {
        u8 m_kind;                          // 0x00 the icon (0xFF: a Mii)
        u16 m_miiIndex;                     // 0x02
    };
    // What a status of a friend shows: the text, the number of players of the room and the game.
    struct GameInfo {
        u8 m_msgId;
        u8 m_maxPlayers;
        u8 m_game;
    };

    // MuObject::create data of the menu: the model, the entries of m_objs that it fills and the draw priority.
    struct Model {
        const char* m_name;
        u8 m_begin;
        u8 m_end;
        u8 m_priority;
    };
    // A row of m_groups: the entries that it fills, the first object they are made of and how many children they can have.
    struct Group {
        u8 m_begin;
        u8 m_end;
        u8 m_obj;
        u8 m_maxChildren;
    };
    // Where the cursor of the first page can be: the group and the node it is attached to and its frame.
    struct Cursor {
        u8 m_group;
        const char* m_node;
        u8 m_frame;
    };
    // The animation of the base for each state of it: the number (without and with a game mode), the frame of the node and
    // whether the state goes on by itself.
    struct Base {
        u8 m_anim;
        u8 m_animMode;
        u8 m_frame;
        u8 m_isAuto;
    };
    // How the name entry is opened: the group and the object of the window (0xFF: none), the node, and the line of the text.
    struct NameEntry {
        u8 m_group;
        u8 m_allowEmpty;
        u8 m_obj;
        u8 m_node;
        u8 m_hasMsg;
        u8 m_line;
    };
    // A step of the menu.
    struct Step {
        void (*m_init)(muWifiFriendListTask* task);
        int (*m_main)(muWifiFriendListTask* task);
    };

    u8 m_flag40;                            // 0x40 HYPOTHESIS: the menu runs without the Wi-Fi task (a debug mode)
    u8 m_unk41[0x44 - 0x41];
    int m_result;                           // 0x44 how the menu was left (0: not yet)
    union {
        MuObject* m_objs[93];               // 0x48
        struct {
            u8 m_unk48[0x4C - 0x48];
            MuObject* m_obj4C;              // 0x4C
            u8 m_unk50[0x84 - 0x50];
            MuObject* m_obj84;              // 0x84
            MuObject* m_obj88;              // 0x88
            MuObject* m_obj8C;              // 0x8C
            MuObject* m_obj90;              // 0x90
            MuObject* m_obj94;              // 0x94
            MuObject* m_obj98;              // 0x98
            MuObject* m_obj9C;              // 0x9C
            MuObject* m_objA0;              // 0xA0
            MuObject* m_objA4;              // 0xA4
            MuObject* m_objA8;              // 0xA8
            MuObject* m_objAC;              // 0xAC
            MuObject* m_objB0;              // 0xB0
            MuObject* m_objB4;              // 0xB4
            MuObject* m_objB8;              // 0xB8
            MuObject* m_objBC;              // 0xBC
            MuObject* m_objC0;              // 0xC0
            MuObject* m_objC4;              // 0xC4
            MuObject* m_objC8;              // 0xC8
            u8 m_unkCC[0xD4 - 0xCC];
            MuObject* m_objD4;              // 0xD4
            u8 m_unkD8[0x184 - 0xD8];
            MuObject* m_obj184;             // 0x184
            MuObject* m_obj188;             // 0x188
            u8 m_unk18C[0x190 - 0x18C];
            MuObject* m_obj190;             // 0x190
            MuObject* m_obj194;             // 0x194
            MuObject* m_obj198[5];          // 0x198 the sets of keys of the name entry
            MuObject* m_obj1AC;             // 0x1AC
            u8 m_unk1B0[0x1BC - 0x1B0];
        };
    };
    union {
        nw4r::g3d::ScnMdlExpand* m_groups[18]; // 0x1BC
        struct {
            u8 m_unk1BC[0x1E0 - 0x1BC];
            nw4r::g3d::ScnMdlExpand* m_unk1E0; // 0x1E0
            nw4r::g3d::ScnMdlExpand* m_unk1E4; // 0x1E4
            nw4r::g3d::ScnMdlExpand* m_unk1E8; // 0x1E8
            nw4r::g3d::ScnMdlExpand* m_unk1EC; // 0x1EC
            u8 m_unk1F0[0x204 - 0x1F0];
        };
    };
    nw4r::g3d::ScnGroup* m_group204;        // 0x204
    muMenuController m_controller;          // 0x208
    int m_baseState;                        // 0x2B0 HYPOTHESIS: the state that setBaseState sets
    Friend m_friends[64];                   // 0x2B8
    u8 m_friendOrder[64];                         // 0x22B8 the friends in the order of the list
    u64 m_myId;                             // 0x22F8 the friend code of the player
    u8 m_myIcon;                            // 0x2300
    u64 m_myMiiId;                          // 0x2308
    char m_myName[0x15];                    // 0x2310
    char m_myApeal[4][0x51];                // 0x2325
    char m_myComment[0x57];                 // 0x2469
    int m_numFriends;                          // 0x24C0 the number of friends
    int m_stepResult;                       // 0x24C4 the step of the menu, what the main steps return while they wait
    float m_scrollPos;                      // 0x24C8
    MuMsg* m_msg;                           // 0x24CC
    void* m_msgCommon;                      // 0x24D0 the common message file
    int m_globalCursor;                     // 0x24D4
    int m_friendListCursor;                 // 0x24D8
    int m_friendMenuCursor;                 // 0x24DC
    int m_unk24E0;                          // 0x24E0
    int m_friendListScroll;                 // 0x24E4
    bool m_isScrollBar;                     // 0x24E8 the cursor is on the scroll bar
    muNoticeWndTask* m_wnd;                 // 0x24EC
    nw4r::g3d::ResFile* m_resFile;          // 0x24F0
    int m_unk24F4;                          // 0x24F4
    int m_friendCodeCate;                   // 0x24F8
    int m_friendCodeNum;                    // 0x24FC
    char m_friendCode[0x10];                // 0x2500
    int m_profileCate;                      // 0x2510
    int m_unk2514;                          // 0x2514
    int m_profileApeal;                     // 0x2518
    char m_profileText[0x54];               // 0x251C
    MuSelctChrNameEntry m_nameEntry;        // 0x2570
    Icon m_icons[0x100];                    // 0x2604
    int m_iconCount;                        // 0x2A04
    float m_iconScrollPos;                  // 0x2A08
    int m_iconScroll;                       // 0x2A0C
    int m_iconCursorX;                      // 0x2A10
    int m_iconCursorY;                      // 0x2A14
    bool m_isIconScrollBar;                 // 0x2A18
    nw4r::g3d::ScnGroup* m_scnRoot;         // 0x2A1C
    int m_joinStatus;                       // 0x2A20 the status of the friend when the player asked to join
    bool m_isError;                         // 0x2A24
    int m_mode;                             // 0x2A28
    gfMii* m_mii;                           // 0x2A2C
    bool m_isHideBossBattle;                // 0x2A30
    int m_msgId;                            // 0x2A34
    bool m_isMsgCommon;                     // 0x2A38
    u8 m_iconTbl[0x80];                     // 0x2A39
    int m_unk2ABC;                          // 0x2ABC what the menu hands back to the scene
    u32 m_padNo;                            // 0x2AC0
    int m_codeError;                        // 0x2AC4

    muWifiFriendListTask();
    virtual void processDefault();
    virtual ~muWifiFriendListTask();
    static muWifiFriendListTask* create(void* param);
    void initProc(void* param);
    void destroy();
    static muWifiInterfaceTask* getWifiIf();
    void getMyName(char* dst);
    void setMyName(const char* src);
    void getMyApeal(char* dst, int index);
    void setMyApeal(const char* src, int index);
    void getMyComment(char* dst);
    void setMyComment(const char* src);
    void removeObj(MuObject* obj);
    void setVisibleApealPanelHelp(int visible);
    void redrawFriendList();
    void setFriendListScrollPosDirect(float pos);
    void setFriendListCursorPos(int pos);
    void setProfileCursorPos(int index);
    void setBaseState(int state);
    static void initStepAppear(muWifiFriendListTask* task);
    static void initStepInitialError(muWifiFriendListTask* task);
    static int mainStepInitialError(muWifiFriendListTask* task);
    static void initStepToFriendList(muWifiFriendListTask* task);
    static int mainStepToFriendList(muWifiFriendListTask* task);
    static void initFriendList(muWifiFriendListTask* task);
    static void initFromFriendList(muWifiFriendListTask* task);
    static int mainFromFriendList(muWifiFriendListTask* task);
    static void initWaitJoinGamePermitted(muWifiFriendListTask* task);
    static void initFriendCode(muWifiFriendListTask* task);
    static void initProfile(muWifiFriendListTask* task);
    static void initProfileName(muWifiFriendListTask* task);
    static void initSelectIcon(muWifiFriendListTask* task);
    static int mainToFriendMenu(muWifiFriendListTask* task);
    static int mainDeleteFriendDone(muWifiFriendListTask* task);
    static int mainToFriendCode(muWifiFriendListTask* task);
    static int mainFriendCodeError(muWifiFriendListTask* task);
    static int mainFriendCodeToFriendName(muWifiFriendListTask* task);
    static int mainToProfile(muWifiFriendListTask* task);
    static int mainToProfileName(muWifiFriendListTask* task);
    static int mainAppearIconWnd(muWifiFriendListTask* task);
    static void initLeaveIconWnd(muWifiFriendListTask* task);
    static int getProfileCursorPosByCate(int cate, int b, int c);
    static void initFromFriendMenu(muWifiFriendListTask* task);
    static void initFromFriendCode(muWifiFriendListTask* task);
    static void initFriendCodeToFriendName(muWifiFriendListTask* task);
    static void initFriendNameToFriendCode(muWifiFriendListTask* task);
    void dispNumFriend();
    void setGlobalCursorPos(int pos);
    void prepareFriendCodeTextBox(int mode);
    void initNameEntry(int mode);
    void setFriendCodeTextColor(int mode);
    void dispCode();
    static void initJoinGameClosed(muWifiFriendListTask* task);
    static int mainJoinGameClosed(muWifiFriendListTask* task);
    static void initDeleteFriendDone(muWifiFriendListTask* task);
    static void initFriendCodeError(muWifiFriendListTask* task);
    static void initFriendName(muWifiFriendListTask* task);
    static int mainLeaveIconWnd(muWifiFriendListTask* task);
    static void initFromProfile(muWifiFriendListTask* task);
    void flushMyProfile();
    void makeFriendList();
    void addFriendList(u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment, int players);
    void requestCreateMiiTex();
    int makeIconList(void* icons, int max, void* file, u32 size);
    void pasteIconListTex(int objNo, const void* icon);
    void setMyIconList(const void* icon);
    void updateFriendList();
    void sortFriendList();
    void sortFriendListFriendListMode();
    void deleteFriend(unsigned int index);
    void createObjResFile(const void* models, int count, nw4r::g3d::ResFile* resFile, int priority);
    void initDisp();
    void initIconListWnd();
    void baseMain();
    void friendListScrollMain();
    void dispCursor(int cursor);
    void setFriendCodeNumCursorPos(int num);
    void setFriendCodeCursorCate(int cate);
    static void initStepTopMenu(muWifiFriendListTask* task);
    static int mainFriendList(muWifiFriendListTask* task);
    static void initToFriendMenu(muWifiFriendListTask* task);
    static void initFriendMenu(muWifiFriendListTask* task);
    static int mainFriendMenu(muWifiFriendListTask* task);
    static int mainFromFriendMenu(muWifiFriendListTask* task);
    static void initJoinGameConfirm(muWifiFriendListTask* task);
    static int mainJoinGameConfirm(muWifiFriendListTask* task);
    static void initJoinGameMatching(muWifiFriendListTask* task);
    static int mainJoinGameMatching(muWifiFriendListTask* task);
    static int mainJoinGameError(muWifiFriendListTask* task);
    static void initDeleteFriendConfirm(muWifiFriendListTask* task);
    static int mainDeleteFriendConfirm(muWifiFriendListTask* task);
    void iconListWndScrollMain();
    void dispIconList(float pos);
    void dispIconListCursor(int x, int y);
    static int mainProfile(muWifiFriendListTask* task);
    static void initToProfileName(muWifiFriendListTask* task);
    static int mainProfileName(muWifiFriendListTask* task);
    static int mainSelectIcon(muWifiFriendListTask* task);
    static void initAppearIconWnd(muWifiFriendListTask* task);
    static void initToFriendCode(muWifiFriendListTask* task);
    static int mainCreateGame(muWifiFriendListTask* task);
    static int mainFriendCode(muWifiFriendListTask* task);
    static int mainFriendName(muWifiFriendListTask* task);
    static int mainFriendNameToFriendCode(muWifiFriendListTask* task);
    static int mainFromFriendCode(muWifiFriendListTask* task);
    static int mainFromProfile(muWifiFriendListTask* task);
    static int mainStepAppear(muWifiFriendListTask* task);
    static int mainStepTopMenu(muWifiFriendListTask* task);
    static int mainWaitJoinGamePermitted(muWifiFriendListTask* task);

    static const u32 s_sortMasks[5][4];
    static const Model s_models[33];
    static const Group s_groups[15];
    static Model s_titleModel;
    static const Model s_waitModel;
    static const Model s_nameEntryModels[8];
    static const GameInfo s_gameInfo[29];
    static const u8 s_padFrames[4];
    static const Base s_baseStates[17];
    static const Step s_steps[34];
    static const Cursor s_cursors[8];
    static const NameEntry s_nameEntries[7];

    // Inline parts of the functions above (they have no symbols, so the names are not from the map).
    int getStatus(u8 index) {
        int status = m_friends[index].m_status;
        return status;
    }
    u8 getCursorIndex() {
        return m_friendOrder[m_friendListScroll + m_friendListCursor];
    }
    u64 getMyId() {
        return m_myId;
    }
    MuObject* getObj(int index) {
        return m_objs[index];
    }
    int getGlobalCursor() {
        return m_globalCursor;
    }
    nw4r::g3d::ScnMdlExpand* getGroup(int index) {
        return m_groups[index];
    }
    Friend& getCursorFriend() { return m_friends[m_friendOrder[m_friendListScroll + m_friendListCursor]]; }
};

// The parts of the menu that have no symbols (the names are not from the map).
static inline void printApeal(muWifiFriendListTask* task, int index, const char* text);
static inline void updateNameEntryCaret(muWifiFriendListTask* task);
static inline bool isOnline(muWifiFriendListTask* task, int status);
static inline bool isJoinable(muWifiFriendListTask* task, int status);
static inline muWifiFriendListTask::GameInfo getGameInfo(muWifiFriendListTask* task, int status);
static inline u8 getMsgId(muWifiFriendListTask* task, int status);
static inline u8 getMaxPlayers(muWifiFriendListTask* task, int status);
static inline void changeTexByName(MuObject* obj, const char* matName, const char* texName);
static inline void setIconTex(muWifiFriendListTask* task, int objNo, u8 icon);
static inline void setMiiTex(muWifiFriendListTask* task, MuObject* obj, u64 miiId);
static inline bool getFriendMiiTex(gfMii* mii, u8 id, GXTexObj* tex);
static inline void setFriendMiiTex(muWifiFriendListTask* task, MuObject* obj, u8 id);
static inline void dispMyIcon(muWifiFriendListTask* task);
static inline void printFriendCode(muWifiFriendListTask* task, u32 line, u64 code);
static inline void dispMyText(muWifiFriendListTask* task);
static inline void dispFriendWnd(muWifiFriendListTask* task);
static inline void setFriend(muWifiFriendListTask* task, u8 index, u8 id, u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment, int players);
static inline u8 getClosedState();
static inline void putCursor(muWifiFriendListTask* task, MuObject* obj, int cursor);
static inline void moveGlobalCursorTo(muWifiFriendListTask* task, int pos);
static inline void updateNumFriend(muWifiFriendListTask* task) {
    task->dispNumFriend();
}
static inline void moveCursor(muWifiFriendListTask* task, int cursor) {
    task->dispCursor(cursor);
}
static inline void moveGlobalCursor(muWifiFriendListTask* task, int pos) {
    task->setGlobalCursorPos(pos);
}
static inline muWifiInterfaceTask* getWifi() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    return wifi;
}
static inline u8 getSelected(muNoticeWndTask* wnd) {
    return wnd->m_selected;
}

// Steps of the menu without a name
extern "C" void initJoinGameError__20muWifiFriendListTaskFP20muWifiFriendListTask(muWifiFriendListTask* task);
extern "C" void initCreateGame__20muWifiFriendListTaskFP20muWifiFriendListTask(muWifiFriendListTask* task);
extern "C" void fn_14_878C(muWifiFriendListTask* task);
extern "C" void dispMyPanel__20muWifiFriendListTaskFv(muWifiFriendListTask* task);

// HYPOTHESIS: the original gfPadStatus holds three vectors with a copy constructor, so the snapshot copies them as floats.
struct PadVec {
    float m_x, m_y;
    PadVec() { }
    PadVec(const PadVec& v) { m_x = v.m_x; m_y = v.m_y; }
};
struct PadData {
    u32 m_buttons[3];
    u32 m_pressed;
    u32 m_buttons2[2];
    PadVec m_vectors[3];
    u8 m_analog[9];
    int m_type;
};
struct PadInput {
    PadData m_data;
    PadInput(const PadData& data) : m_data(data) { }
};
static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    return status;
}

muWifiFriendListTask* muWifiFriendListTask::create(void* param) {
    muWifiFriendListTask* task = new (Heaps::MenuInstance) muWifiFriendListTask();
    task->initProc(param);
    return task;
}

// TODO: clean up, give variables real names
namespace jj_60 {

class gfTask {
public:
    enum Category {};
};

struct FriendListArr {
    char pad[0x48];
    s32 arr[93];
    s32 arr2[18];
};

extern "C" {
extern u8 lbl_14_data_4C4[];
gfTask* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(
    gfTask*, const char*, gfTask::Category, int, int, bool);
void fn_800B96E8(void*, int);
void __ct__19MuSelctChrNameEntryFv(void*);
}

extern "C" gfTask* __ct__20muWifiFriendListTaskFv(gfTask* obj) {
    __ct__6gfTaskFPCcQ26gfTask8Categoryiib(
        obj, "WifiFriendList", static_cast<gfTask::Category>(8), 0xF, 8, true);
    char* self = reinterpret_cast<char*>(obj);
    *(s8*)(self + 0x40) = 0;
    *(void**)(self + 0x3C) = lbl_14_data_4C4;
    *(s32*)(self + 0x44) = 0;
    *(s32*)(self + 0x204) = 0;
    fn_800B96E8(self + 0x208, 0xFF);
    *(s32*)(self + 0x2B0) = 0;
    *(s32*)(self + 0x24C0) = 0;
    *(s32*)(self + 0x24C4) = 0;
    *(f32*)(self + 0x24C8) = 0.0f;
    *(s32*)(self + 0x24CC) = 0;
    *(s32*)(self + 0x24D0) = 0;
    *(s32*)(self + 0x24D4) = 0;
    *(s32*)(self + 0x24D8) = 0;
    *(s32*)(self + 0x24DC) = 0;
    *(s32*)(self + 0x24E0) = 0;
    *(s32*)(self + 0x24E4) = 0;
    *(s8*)(self + 0x24E8) = 0;
    *(s32*)(self + 0x24EC) = 0;
    *(s32*)(self + 0x24F0) = 0;
    *(s32*)(self + 0x24F4) = 0;
    *(s32*)(self + 0x24F8) = 0;
    *(s32*)(self + 0x24FC) = 0;
    *(s32*)(self + 0x2510) = 0;
    *(s32*)(self + 0x2514) = 0;
    *(s32*)(self + 0x2518) = 0;
    __ct__19MuSelctChrNameEntryFv(self + 0x2570);
    *(s32*)(self + 0x2A04) = 0;
    *(f32*)(self + 0x2A08) = 0.0f;
    *(s32*)(self + 0x2A0C) = 0;
    *(s32*)(self + 0x2A10) = 0;
    *(s32*)(self + 0x2A14) = 0;
    *(s8*)(self + 0x2A18) = 0;
    *(s32*)(self + 0x2A1C) = 0;
    *(s32*)(self + 0x2A20) = 0;
    *(s8*)(self + 0x2A24) = 0;
    *(s32*)(self + 0x2A28) = 0;
    *(s32*)(self + 0x2A2C) = 0;
    *(s32*)(self + 0x2A34) = 0;
    *(s8*)(self + 0x2A38) = 0;
    *(s32*)(self + 0x2ABC) = 0;
    *(s32*)(self + 0x2AC0) = 0;
    *(s32*)(self + 0x2AC4) = 0;
    *(u8*)(self + 0x2C) &= ~2;
    FriendListArr* s = reinterpret_cast<FriendListArr*>(obj);
    for (int i = 0; i < 93; i++) {
        s->arr[i] = 0;
    }
    for (int i = 0; i < 18; i++) {
        s->arr2[i] = 0;
    }
    memset(self + 0x2B8, 0, 0x2000);
    memset(self + 0x22B8, 0, 0x40);
    memset(self + 0x2500, 0, 0xD);
    memset(self + 0x22F8, 0, 0x1C8);
    memset(self + 0x2604, 0, 0x400);
    memset(self + 0x2A39, 0, 0x80);
    return obj;
}
}

void muWifiFriendListTask::destroy() {
    if (m_wnd != NULL) {
        m_wnd->exit();
    }
    if (m_mii != NULL) {
        gfMii::drop();
    }
    exit();
}

muWifiFriendListTask::~muWifiFriendListTask() {
    if (m_scnRoot != NULL) {
        m_scnRoot->Destroy();
    }
    for (int i = 0; i < 18; i++) {
        if (m_groups[i] != NULL) {
            m_groups[i]->Destroy();
        }
    }
    for (int i = 0; i < 93; i++) {
        if (m_objs[i] != NULL) {
            delete m_objs[i];
        }
    }
    if (m_msg != NULL) {
        delete m_msg;
    }
}

#pragma dont_inline on
muWifiInterfaceTask* muWifiFriendListTask::getWifiIf() {
    return g_muWifiInterfaceTask;
}
#pragma dont_inline reset

static inline void createGroup(muWifiFriendListTask* task, const muWifiFriendListTask::Group* group, MEMAllocator* allocator) {
    int count = group->m_end - group->m_begin;
    if (count <= 0) {
        count = 1;
    }
    for (int j = 0; j < count; j++) {
        task->m_groups[group->m_begin + j] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, group->m_maxChildren, task->m_objs[group->m_obj + j]->m_sceneModel);
    }
}

static inline void createGroupList(muWifiFriendListTask* task, MEMAllocator* allocator, const muWifiFriendListTask::Group* group, int num) {
    for (int i = 0; i < num; i++, group++) {
        createGroup(task, group, allocator);
    }
}

static inline void createGroups(muWifiFriendListTask* task) {
    createGroupList(task, gfHeapManager::getMEMAllocator(Heaps::MenuInstance), muWifiFriendListTask::s_groups, 15);
}

static inline void createModels(muWifiFriendListTask* task, nw4r::g3d::ResFile* resFile) {
    gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    task->createObjResFile(muWifiFriendListTask::s_models, 33, resFile, 0);
    muWifiFriendListTask::s_titleModel.m_name = task->m_mode != 0 ? "MenWifiList0100_TopN" : "MenWifiList0001_TopN";
    task->createObjResFile(&muWifiFriendListTask::s_titleModel, 1, resFile, 0);
}
static inline void initMyProfile(muWifiFriendListTask* task) {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    task->m_myId = wifi->getUserID();
    task->m_myIcon = wifi->getMyFriendStatusIcon();
    task->m_myMiiId = wifi->getMyRFLID();
    wchar_t name[6];
    wchar_t comment[22];
    wchar_t apeal[22];
    wifi->getMyFriendStatusName(name);
    Message::utf16to8(task->m_myName, name);
    for (int i = 0; i < 4; i++) {
        wifi->getMyShortComment(i, apeal);
        Message::utf16to8(task->m_myApeal[i], apeal);
    }
    wifi->getMyFriendStatusComment(comment);
    Message::utf16to8(task->m_myComment, comment);
}

void muWifiFriendListTask::initProc(void* paramPtr) {
    scNetFriendListParam* param = static_cast<scNetFriendListParam*>(paramPtr);
    m_flag40 = 0;
    m_mode = param->m_mode;
    m_group204 = param->m_scene;
    m_resFile = param->m_res1;
    m_isHideBossBattle = g_GameGlobal->checkHideMenuBossBattle();
    m_padNo = param->m_pad;
    m_mii = gfMii::create(Heaps::MenuResource, 2);
    m_mii->initialize();
    if (!m_mii->initialize2(param->m_msgCommon)) {
        gfMii::drop();
        m_mii = NULL;
    }
    if (m_mii != NULL) {
        m_mii->initFriendMii(0x40);
    }
    if (!m_flag40) {
        makeFriendList();
    }
    if (!m_flag40) {
        initMyProfile(this);
    }
    if (m_mii != NULL) {
        requestCreateMiiTex();
    }
    m_iconCount = makeIconList(m_icons, 0x100, param->m_rflRes, param->m_rflSize);
    sortFriendList();
    fn_800B96E8(&m_controller, 0xF0);
    if (m_flag40) {
        m_controller.setControllerFlag(0xF7);
    }
    createModels(this, param->m_res0);
    createGroups(this);
    createObjResFile(&s_waitModel, 1, param->m_res2, 0);
    m_obj190->changeNodeAnimN("InfCmnWait_TopN");
    createObjResFile(s_nameEntryModels, 8, param->m_res3, 0x11);
    initMsg__20muWifiFriendListTaskFPv(this, param->m_msg);
    m_msgCommon = param->m_msg2;
    initDisp();
}

static inline void setFriend(muWifiFriendListTask* task, u8 index, u8 id, u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment, int players) {
    task->m_friends[index].m_icon = icon;
    task->m_friends[index].m_status = status;
    task->m_friends[index].m_roundTripTime = roundTripTime;
    strcpy(task->m_friends[index].m_name, name);
    strcpy(task->m_friends[index].m_comment, comment);
    task->m_friends[index].m_players = players;
    task->m_friends[index].m_id = id;
    task->m_friends[index].m_code = code;
}

static inline u8 getFriendId(muWifiFriendListTask* task, u8 index) {
    int id = task->m_friends[index].m_id;
    return id;
}
static inline u8 getFriendIcon(muWifiFriendListTask* task, u8 index) {
    return task->m_friends[index].m_icon;
}
static inline u8 getFriendNo(int i) {
    int id = lbl_805A0434->unk52[i] - 1;
    return id;
}
void muWifiFriendListTask::makeFriendList() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    fn_8014792C(lbl_805A0434);
    m_numFriends = lbl_805A0434->unk3408;
    for (int i = 0; i < m_numFriends; i++) {
        u8 id = getFriendNo(i);
        wchar_t wname[6];
        char name[0x15];
        wifi->getFriendStatusName(id, wname);
        Message::utf16to8(name, wname);
        wchar_t wcomment[22];
        char comment[0x52];
        wifi->getFriendStatusComment(id, wcomment);
        Message::utf16to8(comment, wcomment);
        int status = wifi->getFriendStatusWiFiStatus(id);
        u64 code = status == 0 ? fn_800D2120(wifi, id) : 0;
        setFriend(this, i, id, code, name, status, wifi->getFriendStatusIcon(id), wifi->getFriendStatusRoundTripTime(id), comment,
                  wifi->getFriendStatusEntryPlayers(id));
    }
}

void muWifiFriendListTask::addFriendList(u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment, int players) {
    wchar_t wname[6];
    muWifiInterfaceTask* wifi;
    u8 id;
    if (!m_flag40) {
        wifi = getWifi();
        int const& index = (int)fn_80147784(lbl_805A0434, code, 0);
        fn_800D353C(wifi);
        id = index;
        Message::utf8to16(wname, name);
        fn_800D26D0(wifi, index, wname);
    } else {
        id = m_numFriends;
    }
    setFriend(this, m_numFriends, id, code, name, status, icon, roundTripTime, comment, players);
    m_numFriends++;
}

// TODO: clean up, give variables real names
namespace jj_964 {
extern "C" {
void createMyMiiCandidate__5gfMiiFv(void*);
void setFriendMiiData__5gfMiiFUsPC12RFLStoreData(void*, unsigned char, void*);
void createFriendMii__5gfMiiFv(void*);
void fn_800D2088(int, unsigned char, void*);
void* memset(void*, int, unsigned long);
extern int g_muWifiInterfaceTask;
}

extern "C" void requestCreateMiiTex__20muWifiFriendListTaskFv(unsigned char* self)
{
    unsigned char buf[12];
    unsigned char out[0x4C];
    unsigned char id;
    unsigned char* p;
    int i;
    unsigned char* ptr;

    createMyMiiCandidate__5gfMiiFv(*(void**)(self + 0x2A2C));
    memset(buf, 0, 12);
    p = self;
    i = 0;
    while (i < *(int*)(self + 0x24C0)) {
        if (p[0x2B9] == 0xFF) {
            id = p[0x2B8];
            if (self[0x40] == 0) {
                fn_800D2088(g_muWifiInterfaceTask, id, out);
                ptr = out;
            }
            setFriendMiiData__5gfMiiFUsPC12RFLStoreData(*(void**)(self + 0x2A2C), id, ptr);
        }
        p += 0x80;
        i++;
    }
    createFriendMii__5gfMiiFv(*(void**)(self + 0x2A2C));
}
}

// TODO: clean up, give variables real names
namespace jj_A18 {
typedef unsigned char u8;
typedef wchar_t u16;
typedef unsigned long long u64;

extern "C" {
struct muWifiInterfaceTask;
extern muWifiInterfaceTask* g_muWifiInterfaceTask;

void putMyFriendStatusName__19muWifiInterfaceTaskFPCw(muWifiInterfaceTask*, const u16*);
void fn_800D24CC(muWifiInterfaceTask*, unsigned int);
void setMyRFLID__19muWifiInterfaceTaskFUx(muWifiInterfaceTask*, u64);
void getMyMiiStoreDataByCreateID__5gfMiiFUxP12RFLStoreData(void*, u64, void*);
void fn_800D2520(muWifiInterfaceTask*, const void*);
void fn_800D2AD0(muWifiInterfaceTask*, const u16*, int);
void fn_800D2428(muWifiInterfaceTask*, const u16*);

void flushMyProfile__20muWifiFriendListTaskFv(u8* self) {
    u8 info[84];
    u16 finalText[22];
    u16 entries[22];
    u16 name[6];
    unsigned int selection;
    u64 id;
    const char* entry;
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;

    Message::utf8to16(name, (const char*)self + 0x2310);
    putMyFriendStatusName__19muWifiInterfaceTaskFPCw(task, name);

    selection = self[0x2300];
    fn_800D24CC(task, selection);
    if (selection == 0xFF) {
        id = *(u64*)(self + 0x2308);
        setMyRFLID__19muWifiInterfaceTaskFUx(task, id);
        getMyMiiStoreDataByCreateID__5gfMiiFUxP12RFLStoreData(*(void**)(self + 0x2A2C), id, info);
        fn_800D2520(task, info);
    }

    entry = (const char*)self + 0x2325;
    for (selection = 0; (int)selection < 4; ++selection, entry += 0x51) {
        Message::utf8to16(entries, entry);
        fn_800D2AD0(task, entries, selection);
    }

    Message::utf8to16(finalText, (const char*)self + 0x2469);
    fn_800D2428(task, finalText);
}
}
}

// TODO: clean up, give variables real names
namespace jj_B14 {
extern "C" {
extern void* g_GameGlobal;
void* getGlobalRecordGameDatap__10GameGlobalFv(void*);
int exchangeMuCharKindToMuStockchkind__6muMenuFiii(int);
int fn_800AF6F0(int);
int isCharUsable__6muMenuFiii(int);
u16 getMyMiiCandidateSize__5gfMiiFv(void*);
}
static inline bool usable(int want) {
    for (int k = 0; k < 0x23; ++k) {
        if (fn_800AF6F0(exchangeMuCharKindToMuStockchkind__6muMenuFiii(k)) == want && isCharUsable__6muMenuFiii(k))
            return true;
    }
    return false;
}
extern "C" int makeIconList__20muWifiFriendListTaskFPviPvUl(char* base, u8* out, int max, u8* fileBuf, u32 fileSz) {
    int count = 0;
    char* mgr = (char*)getGlobalRecordGameDatap__10GameGlobalFv(g_GameGlobal);
    utRelocate rel(fileBuf, fileSz);
    u8* tbl = (u8*)rel.getPublicAddress("muFriendIconTbl");
    int i = 0;
    u8* p = tbl;
    for (; *p != 0xff && i < 0x80; p += 3)
        base[0x2a39 + i++] = *p;
    for (; i < 0x80; ++i)
        base[0x2a39 + i] = 0;
    int idx = 0;
    int zero = 0;
    for (p = tbl; *p != 0xff && count < max; p += 3, ++idx) {
        int ok = 0;
        switch (p[1]) {
        case 1:
            if (usable(p[2])) ok = 1;
            break;
        case 2:
            if (isCharUsable__6muMenuFiii(p[2])) ok = 1;
            break;
        case 3:
            if (*(u32*)(mgr + 0x804) >> 31) ok = 1;
            break;
        case 0:
        default:
            ok = 1;
            break;
        }
        if (ok) {
            out[0] = idx;
            ++count;
            *(u16*)(out + 2) = zero;
            out += 4;
        }
    }
    u16 extra;
    if (*(void**)(base + 0x2a2c) == 0)
        extra = 0;
    else
        extra = getMyMiiCandidateSize__5gfMiiFv(*(void**)(base + 0x2a2c));
    for (u16 j = 0; j < extra && count < max; ++j) {
        out[0] = (u8)0xff;
        ++count;
        *(u16*)(out + 2) = j;
        out += 4;
    }
    return count;
}
}

// Gives an object the texture of the file with this name.
static inline void changeTexByName(MuObject* obj, const char* matName, const char* texName) {
    obj->changeMaterialTex(obj->m_resMdl.GetResMat(matName).ptr()->m_id, texName, NULL);
}

static inline void setMiiTex(muWifiFriendListTask* task, MuObject* obj, u64 miiId) {
    const char* matName = "lambert117";
    bool isDone = false;
    GXTexObj tex;
    if (task->m_mii != NULL && task->m_mii->getMyMiiCandidateTextureByCreateID(miiId, &tex)) {
        obj->changeMaterialTex(matName, &tex);
        isDone = true;
    }
    if (!isDone) {
        changeTexByName(obj, matName, "MenWifiListIcn.999");
    }
}

static inline bool getFriendMiiTex(gfMii* mii, u8 id, GXTexObj* tex) {
    if (mii == NULL) {
        return false;
    }
    return mii->getFriendMiiTexture(id, tex);
}

static inline void setFriendMiiTex(muWifiFriendListTask* task, MuObject* obj, u8 id) {
    const char* matName = "lambert117";
    GXTexObj tex;
    if (getFriendMiiTex(task->m_mii, id, &tex)) {
        obj->changeMaterialTex(matName, &tex);
    } else {
        changeTexByName(obj, matName, "MenWifiListIcn.999");
    }
}

static inline bool getCandidateMiiTex(gfMii* mii, u16 index, GXTexObj* tex) {
    if (mii == NULL) {
        return false;
    }
    return mii->getMyMiiCandidateTexture(index, tex);
}

static inline void setCandidateMiiTex(muWifiFriendListTask* task, MuObject* obj, u16 index) {
    const char* matName = "lambert117";
    GXTexObj tex;
    if (getCandidateMiiTex(task->m_mii, index, &tex)) {
        obj->changeMaterialTex(matName, &tex);
    } else {
        changeTexByName(obj, matName, "MenWifiListIcn.999");
    }
}

void muWifiFriendListTask::pasteIconListTex(int objNo, const void* icon) {
    const Icon* entry = static_cast<const Icon*>(icon);
    if (entry->m_kind == 0xFF) {
        setCandidateMiiTex(this, getObj(objNo), entry->m_miiIndex);
    } else {
        setIconTex(this, objNo, entry->m_kind);
    }
}

static inline u8 getIconTexNo(muWifiFriendListTask* task, u8 icon) {
    if (icon < 0x80) {
        return task->m_iconTbl[icon];
    }
    return 0;
}

static inline void setIconTex(muWifiFriendListTask* task, int objNo, u8 icon) {
    char name[0x20];
    sprintf(name, "MenWifiListIcn.%03d", getIconTexNo(task, icon));
    changeTexByName(task->getObj(objNo), "lambert117", name);
}

// TODO: clean up, give variables real names
namespace jj_ED0 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

struct Input {
    u8 kind;
    u8 pad;
    u16 index;
};

struct Object {
    u8 pad0[0x2300];
    u8 kind;
    u8 pad1[7];
    u64 value;
    u8 pad2[0x71C];
    void* context;
};

extern "C" u64 getMyMiiID__5gfMiiFUs(void*, u16);

extern "C" void setMyIconList__20muWifiFriendListTaskFPCv(Object* self, const Input* input) {
    if (input->kind != 0xFF) {
        self->kind = input->kind;
    } else {
        self->kind = 0xFF;
        self->value = getMyMiiID__5gfMiiFUs(self->context, input->index);
    }
}
}

#pragma auto_inline off
void muWifiFriendListTask::getMyName(char* dst) {
    strcpy(dst, m_myName);
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::setMyName(const char* src) {
    strcpy(m_myName, src);
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::getMyApeal(char* dst, int index) {
    strcpy(dst, m_myApeal[index]);
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::setMyApeal(const char* src, int index) {
    strcpy(m_myApeal[index], src);
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::getMyComment(char* dst) {
    strcpy(dst, m_myComment);
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::setMyComment(const char* src) {
    strcpy(m_myComment, src);
}
#pragma auto_inline reset

// MATCH-ONLY: the callers do not inline it.
#pragma auto_inline off
void muWifiFriendListTask::updateFriendList() {
    u8 id;
    u8 icon;
    if (!m_flag40) {
        u8 i;
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        for (i = 0; i < m_numFriends; i++) {
            id = getFriendId(this, i);
            wchar_t wname[6];
            char name[0x15];
            wifi->getFriendStatusName(id, wname);
            Message::utf16to8(name, wname);
            wchar_t wcomment[22];
            char comment[0x52];
            wifi->getFriendStatusComment(id, wcomment);
            Message::utf16to8(comment, wcomment);
            icon = getFriendIcon(this, i);
            u64 code = m_friends[i].m_status == 0 ? fn_800D2120(wifi, id) : m_friends[i].m_code;
            setFriend(this, (int)i, id, code, name, wifi->getFriendStatusWiFiStatus(id), icon, wifi->getFriendStatusRoundTripTime(id), comment,
                      wifi->getFriendStatusEntryPlayers(id));
        }
    }
}
#pragma auto_inline reset

const u32 muWifiFriendListTask::s_sortMasks[5][4] = {
    {0, 0, 0, 0},
    {0x00080000, 0x00800000, 0x02008008, 0},
    {0x00100000, 0x04010010, 0, 0},
    {0x00200000, 0x01000000, 0x08020020, 0},
    {0x00400000, 0x10040040, 0, 0},
};

const muWifiFriendListTask::Model muWifiFriendListTask::s_models[33] = {
    {"MenWifiList0000_TopN", 0, 0, 1},      {"MenWifiList0002_TopN", 2, 2, 2},      {"MenWifiList0003_TopN", 3, 7, 11},
    {"MenWifiList0003_TopN", 17, 17, 3},    {"MenWifiList0004_TopN", 25, 25, 5},    {"MenWifiList0005_TopN", 7, 11, 12},
    {"MenWifiList0005_TopN", 18, 18, 4},    {"MenWifiList0006_TopN", 11, 15, 12},   {"MenWifiList0007_TopN", 19, 19, 16},
    {"MenWifiList0026_TopN", 80, 80, 10},   {"MenWifiList0024_TopN", 15, 15, 11},   {"MenWifiList0025_TopN", 16, 16, 12},
    {"MenWifiList0031_TopN", 91, 91, 1},    {"MenWifiList0032_TopN", 92, 92, 1},    {"MenWifiList0007_TopN", 20, 20, 15},
    {"MenWifiList0013_TopN", 22, 22, 13},   {"MenWifiList0008_TopN", 21, 21, 14},   {"MenWifiList0009_TopN", 23, 23, 33},
    {"MenWifiList0005_TopN", 24, 24, 34},   {"MenWifiList0010_TopN", 26, 26, 6},    {"MenWifiList0030_TopN", 27, 27, 8},
    {"MenWifiList0011_TopN", 28, 28, 6},    {"MenWifiList0012_TopN", 29, 29, 6},    {"MenWifiList0020_TopN", 30, 30, 9},
    {"MenWifiList0021_TopN", 31, 31, 7},    {"MenWifiList0022_TopN", 32, 32, 17},   {"MenWifiList0023_TopN", 33, 33, 17},
    {"MenWifiList0024_TopN", 34, 34, 18},   {"MenWifiList0029_TopN", 35, 35, 19},   {"MenWifiList0005_TopN", 36, 78, 21},
    {"MenWifiList0027_TopN", 81, 81, 20},   {"MenWifiList0014_TopN", 78, 78, 22},   {"MenWifiList0028_TopN", 79, 79, 17},
};

const muWifiFriendListTask::Group muWifiFriendListTask::s_groups[15] = {
    {0, 0, 1, 5},    {1, 1, 2, 6},    {2, 6, 3, 2},    {6, 6, 15, 1},   {7, 7, 17, 1},
    {8, 8, 21, 1},   {9, 9, 23, 2},   {10, 10, 26, 6}, {11, 11, 30, 4}, {12, 12, 32, 3},
    {13, 13, 33, 1}, {14, 14, 79, 43}, {15, 15, 34, 1}, {16, 16, 91, 1}, {17, 17, 92, 1},
};

muWifiFriendListTask::Model muWifiFriendListTask::s_titleModel = {NULL, 1, 1, 2};

const muWifiFriendListTask::Model muWifiFriendListTask::s_waitModel = {"InfCmnWait_TopN", 82, 82, 32};

const muWifiFriendListTask::Model muWifiFriendListTask::s_nameEntryModels[8] = {
    {"MenSelchrWbase", 83, 83, 0},     {"MenSelchrWhiragana", 84, 84, 1}, {"MenSelchrWkatakana", 85, 85, 1},
    {"MenSelchrWalphabet", 86, 86, 1}, {"MenSelchrWnumber", 87, 87, 1},   {"MenSelchrWeurope", 88, 88, 1},
    {"MenSelchrWcursor", 89, 89, 2},   {"MenSelchrWline", 90, 90, 3},
};

static inline bool isOnline(muWifiFriendListTask* task, int status) {
    if (status == 0 || status == 2) {
        return false;
    }
    return true;
}

static inline bool isJoinable(muWifiFriendListTask* task, int status) {
    if (status >= 0x13 && status < 0x19) {
        if (status == 0x16 && !task->m_isHideBossBattle) {
            return false;
        }
        return true;
    }
    return false;
}

void muWifiFriendListTask::sortFriendList() {
    if (m_mode == 0) {
        sortFriendListFriendListMode();
        return;
    }
    u32 statuses;
    const u32* first = s_sortMasks[m_mode];
    u32 rest = 0xFFFFFFFF;
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        statuses = first[i];
        if (statuses == 0) {
            break;
        }
        for (u8 j = 0; j < m_numFriends; j++) {
            if (statuses & (1 << m_friends[j].m_status)) {
                m_friendOrder[count++] = j;
            }
        }
        rest &= statuses ^ 0xFFFFFFFF;
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        if (isOnline(this, m_friends[i].m_status) && (rest & (1 << m_friends[i].m_status))) {
            m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        if (!isOnline(this, m_friends[i].m_status)) {
            m_friendOrder[count++] = i;
        }
    }
}

static inline void sortFriendsByFriendListMode(muWifiFriendListTask* t) {
    int count = 0;
    for (u8 i = 0; i < t->m_numFriends; i++) {
        if (isJoinable(t, t->m_friends[i].m_status)) {
            t->m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < t->m_numFriends; i++) {
        int status = t->m_friends[i].m_status;
        if (!isJoinable(t, status) && status != 0 && status != 2) {
            t->m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < t->m_numFriends; i++) {
        if (!isOnline(t, t->m_friends[i].m_status)) {
            t->m_friendOrder[count++] = i;
        }
    }
}
#pragma push
#pragma auto_inline off
void muWifiFriendListTask::sortFriendListFriendListMode() {
    sortFriendsByFriendListMode(this);
}
#pragma pop

// TODO: clean up, give variables real names
namespace jj_13CC {
extern "C" {
void* memmove(void* dst, const void* src, unsigned int n);
int deleteFriend__10NtMatchingFi(void* arg0, unsigned char arg1);
void fn_800D353C(int task);
}

extern "C" int g_muWifiInterfaceTask;
extern "C" int lbl_805A0434;

extern "C" void deleteFriend__20muWifiFriendListTaskFUi(unsigned char* self, unsigned int idx) {
    unsigned char* p;
    unsigned char* slot = self + ((idx << 7) & 0x7F80);
    unsigned char* dst = slot + 0x2B8;
    unsigned char r31 = slot[0x2B8];
    int r6 = *(int*)(self + 0x24C0) - (int)idx - 1;
    int count;
    int j;
    int k;
    int task;

    if (r6 > 0) {
        memmove(dst, self + ((idx + 1) << 7) + 0x2B8, r6 << 7);
    }

    count = *(int*)(self + 0x24C0);
    for (j = 0; j < count; j++) {
        if (idx == self[0x22B8 + j]) {
            break;
        }
    }

    if (count - j - 1 > 0) {
        memmove(self + 0x22B8 + j, self + 0x22B9 + j, count - j - 1);
    }

    *(int*)(self + 0x24C0) = *(int*)(self + 0x24C0) - 1;

    for (k = 0; k < *(int*)(self + 0x24C0); k++) {
        p = self + k;
        if (p[0x22B8] >= idx) {
            p[0x22B8] = (unsigned char)(p[0x22B8] - 1);
        }
    }

    if (self[0x40] == 0) {
        task = g_muWifiInterfaceTask;
        deleteFriend__10NtMatchingFi((void*)lbl_805A0434, r31);
        fn_800D353C(task);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_14F0 {
typedef unsigned char u8;

struct Entry {
    const char* name;
    u8 begin;
    u8 end;
    u8 kind;
};

struct Owner {
    char pad[0x48];
    void* objs[1];
};

extern "C" {

void* create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(void*, const char*, int, void*, int);
void changeAnimN__8MuObjectFPCc(void*, const char*);
void setUpdateRate__16gfModelAnimationFf(void*, float);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
}

extern "C" void createObjResFile__20muWifiFriendListTaskFPCviPQ34nw4r3g3d7ResFilei(void* self, Entry* entries, int count, void* resFile, int argB) {
    char buf[0x48];
    int n;
    int i;
    int j;
    Entry* entry = entries;
    void* obj;

    for (i = 0; i < count; i++, entry++) {
        n = 1;
        if (entry->begin < entry->end) {
            n = entry->end - entry->begin;
        }
        for (j = 0; j < n; j++) {
            obj = create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                resFile, entry->name, entry->kind + argB, 0, 0x2a);
            const char* name = entry->name;
            ((Owner*)self)->objs[entry->begin + j] = obj;
            strcpy(buf, name);
            strcat(buf, "__0");
            changeAnimN__8MuObjectFPCc(obj, buf);
            if (*(void**)((char*)obj + 0x14) != 0) {
                setUpdateRate__16gfModelAnimationFf(*(void**)((char*)obj + 0x14), 0.0f);
            }
        }
    }
}
}

void muWifiFriendListTask::removeObj(MuObject* obj) {
    m_group204->Remove(obj->m_sceneModel);
}

// Makes the text writer of the menu.
static inline void setCodeColor(muWifiFriendListTask* task) {
    for (int i = 0; i < 3; i++) {
        task->m_msg->setFontColor(0x18 + i, 0xFF, 0xFF, 0xFF, 0xFF);
    }
}

extern "C" void initMsg__20muWifiFriendListTaskFPv(muWifiFriendListTask* self, void* msgData) {
    int i;
    int j;
    MuObject* obj;
    int line;
    MuMsg* msg = MuMsg::create(3, Heaps::MenuInstance, Heaps::MenuResource);
    self->m_msg = msg;
    msg->allocMsgBuf(0x100, 0x2C);
    msg->setMsgData(msgData);

    obj = self->getObj(17);
    msg->attachScnMdlSimple(0, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0, MuMsg::Align_Left);
    msg->setEdgeEnable(0, true);
    msg->setEdge(0, 0x4F, 0x3A, 0x3E, 3.0f);
    msg->setFontType(0, 1);
    msg->attachScnMdlSimple(1, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(1, 0xAC, 0x6D, 0x6D, 0xFF);
    msg->setAlignMode(1, MuMsg::Align_Left);
    msg->setFontType(1, 1);
    msg->attachScnMdlSimple(2, obj->m_sceneModel, 3, 0.0625f);
    msg->setFontColor(2, 0xAC, 0x6D, 0x6D, 0xFF);
    msg->setAlignMode(2, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(2, 30.0f);
    msg->setFontType(2, 1);

    for (j = 0; j < 4; j++) {
        obj = self->getObj(3 + j);
        line = 3 + j;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, 0, 0.0625f);
        msg->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setEdgeEnable(line, true);
        msg->setEdge(line, 0x3F, 0x3A, 0x4F, 3.0f);
        msg->setFontType(line, 1);
        line = 7 + j;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, 2, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        line = 0xB + j;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, 3, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        line = 0xF + j;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, 4, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Right);
        msg->setFontColor(line, 0x21, 0x60, 0xE0, 0xFF);
        msg->setFontType(line, 1);
    }

    msg->attachScnMdlSimple(0x13, self->m_objAC->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x13, 0xE7, 0xE4, 0xE7, 0xFF);
    msg->setFontType(0x13, 1);

    obj = self->getObj(23);
    msg->attachScnMdlSimple(0x14, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x14, 0, 0, 0, 0xFF);
    msg->setFontType(0x14, 1);
    msg->attachScnMdlSimple(0x15, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(0x15, 0, 0, 0, 0xFF);
    msg->attachScnMdlSimple(0x16, obj->m_sceneModel, 2, 0.0625f);
    msg->setFontColor(0x16, 0x21, 0x60, 0xE0, 0xFF);
    msg->setFontType(0x16, 1);

    obj = self->getObj(26);
    msg->attachScnMdlSimple(0x17, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x17, 0xF2, 0x4D, 0x4D, 0xFF);
    msg->setFontType(0x17, 1);
    for (i = 0; i < 3; i++) {
        line = 0x18 + i;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, i + 1, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        msg->setFontWidthModeFixed(line, 43.0f);
    }
    setCodeColor(self);
    msg->attachScnMdlSimple(0x1B, obj->m_sceneModel, 4, 0.0625f);
    msg->setFontColor(0x1B, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0x1B, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(0x1B, 43.0f);
    msg->setFontType(0x1B, 1);

    obj = self->getObj(28);
    for (i = 0; i < 10; i++) {
        line = 0x1C + i;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, i, 0.0625f);
        msg->setFontColor(line, 0x57, 0x57, 0x57, 0xFF);
        msg->setFontType(line, 1);
    }

    obj = self->getObj(31);
    for (i = 0; i < 4; i++) {
        line = 0x26 + i;
        msg->attachScnMdlSimple(line, obj->m_sceneModel, i, 0.0625f);
        msg->setFontColor(line, 0x4F, 0x3A, 0x3E, 0xFF);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        msg->setFontWidthModeFixed(line, 30.2f);
    }
    msg->attachScnMdlSimple(0x2A, obj->m_sceneModel, 4, 0.0625f);

    msg->attachScnMdlSimple(0x2B, self->m_obj194->m_sceneModel, 0, 0.0625f);
    msg->setFontType(0x2B, 1);
    msg->setAlignMode(0x2B, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(0x2B, 28.0f);
}

#pragma dont_inline on
void muWifiFriendListTask::setFriendCodeTextColor(int mode) {
    int color = 0xC6;
    if (mode != 0) {
        color = 0xFF;
    }
    for (int i = 0; i < 3; i++) {
        m_msg->setFontColor(0x18 + i, color, color, color, 0xFF);
    }
}
#pragma dont_inline reset

#pragma opt_propagation off
void muWifiFriendListTask::initDisp() {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    MuObject* obj = m_objs[0];
    m_group204->Insert(m_group204->Size(), obj->m_sceneModel);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    m_group204->Insert(m_group204->Size(), m_groups[0]);
    nw4r::g3d::ScnMdlExpand* group = m_groups[0];
    group->PushBack(m_groups[1], "pos02");
    if (m_mode == 0) {
        group->PushBack(m_groups[7], "pos00");
        group->PushBack(m_objAC->m_sceneModel, "pos01");
    } else {
        float frame;
        switch (m_mode) {
        case 1:
            frame = 0.0f;
            break;
        case 2:
            frame = 1.0f;
            break;
        case 3:
            frame = 2.0f;
            break;
        case 4:
            frame = 3.0f;
            break;
        case 0:
            break;
        }
        m_obj4C->setFrameVisible(frame);
    }
    m_obj8C->setFrameMatCol(0.0f);
    m_groups[7]->PushBack(m_obj90->m_sceneModel, "pos00");
    // BYTES: the icon part is written out here (same steps as dispMyIcon); only the text part is a helper (its name is a guess).
    if (m_myIcon != 0xFF) {
        char name[0x20];
        sprintf(name, "MenWifiListIcn.%03d", getIconTexNo(this, m_myIcon));
        MuObject* icon = getObj(18);
        changeTexByName(icon, "lambert117", name);
    } else {
        u64 miiId = m_myMiiId;
        MuObject* icon = getObj(18);
        setMiiTex(this, icon, miiId);
    }
    dispMyText(this);
    for (int i = 0; i < 4; i++) {
        m_objs[3 + i]->setFrameMatCol(1.0f);
        nw4r::g3d::ScnMdlExpand* const& panel = getGroup(2 + i);
        panel->PushBack(m_objs[7 + i]->m_sceneModel, "pos00");
        panel->PushBack(m_objs[11 + i]->m_sceneModel, "pos01");
    }
    m_obj84->setFrameVisible(1.0f);
    m_groups[6]->PushBack(m_obj88->m_sceneModel, "pos00");
    MuObject* bar = m_obj88;
    bar->changeAnimN(1, 2, false, false);
    bar->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_group204->Insert(m_group204->Size(), m_obj188->m_sceneModel);
    updateNumFriend(this);
    setFriendListScrollPosDirect(0.0f);
    for (int i = 0; i < 10; i++) {
        m_msg->printf(0x1C + i, "%d", i);
    }
    MuObject* num = m_objB8;
    num->changeAnimN(1, 3, false, false);
    num->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    MuObject* button = m_objBC;
    button->changeAnimN(1, 3, false, false);
    button->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    MuObject* caret = m_objB4;
    caret->changeAnimN(1, 3, false, false);
    caret->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_group204->Insert(m_group204->Size(), m_groups[16]);
    m_groups[9]->PushBack(m_objA8->m_sceneModel, "pos00");
    MuObject* cursor = m_obj94;
    cursor->changeAnimN(1, 1, false, false);
    cursor->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    moveGlobalCursorTo(this, 0);
    MuObject* menuCursor = m_obj98;
    menuCursor->changeAnimN(1, 1, false, false);
    menuCursor->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_groups[8]->PushBack(m_obj98->m_sceneModel, "pos00");
    m_scnRoot = fn_801AB6CC(allocator, NULL, 0x10);
    nw4r::g3d::ScnMdlExpand* wnd = m_groups[17];
    wnd->PushBack(m_scnRoot, "pos00");
    m_group204->Insert(m_group204->Size(), wnd);
    moveGlobalCursorTo(this, 0);
    initIconListWnd();
    m_stepResult = 0;
    const Step* step = &s_steps[0];
    if (s_steps[0].m_init != NULL) {
        step->m_init(this);
    }
}
#pragma opt_propagation reset

void muWifiFriendListTask::setVisibleApealPanelHelp(int visible) {
    if (visible) {
        m_msg->printIndex(0x2A, 0x12, NULL);
    } else {
        m_msg->printf(0x2A, "");
    }
}

// TODO: clean up, give variables real names
namespace jj_24CC {

extern "C" void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(void*, void*, char*);
extern "C" void setFrameNode__8MuObjectFf(void*, float);
extern "C" int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);


struct FriendListVirtual {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(float);
};

struct FriendListInner {
    char pad[0x18];
    FriendListVirtual* object;
};

struct FriendListMiddle {
    char pad[0x14];
    FriendListInner* inner;
};

extern "C" void initIconListWnd__20muWifiFriendListTaskFv(void* self) {
    char* base = (char*)self;
    int frame = (*(int*)(base + 0x2A04) + 5) / 6;
    void* model = *(void**)(base + 0x1F0);

    if (frame > 6) {
        void* scene = *(void**)(base + 0xD4);
        void* extra = *(void**)(base + 0x1F8);
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
            extra, *(void**)((char*)scene + 0x10), "pos00");
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
            model, extra, "pos00");
        frame = 6;
    }

    setFrameNode__8MuObjectFf(*(void**)(base + 0xCC),
                              (float)frame - 1.0f);

    void* sceneModel = *(void**)(base + 0x1EC);
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
        sceneModel, model, "pos00");
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
        sceneModel, *(void**)((char*)*(void**)(base + 0x18C) + 0x10),
        "pos00");
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
        *(void**)(base + 0x1EC), *(void**)(base + 0x1F4), "pos00");

    FriendListMiddle* first = (FriendListMiddle*)*(void**)(base + 0x180);
    first->inner->object->v8(1.0f);

    changeAnimN__8MuObjectFiUlbb(*(void**)(base + 0xD4), 1, 2, 0, 0);

    FriendListMiddle* second = (FriendListMiddle*)*(void**)(base + 0xD4);
    second->inner->object->v8(1.0f);
}
}

static inline void dispMyIcon(muWifiFriendListTask* task) {
    if (task->m_myIcon != 0xFF) {
        setIconTex(task, 18, task->m_myIcon);
    } else {
        setMiiTex(task, task->getObj(18), task->m_myMiiId);
    }
}

static inline u64 getUpper(u64 code) { return code / 10000; }
static inline void printFriendCode(muWifiFriendListTask* task, u32 line, u64 code) {
    u64 upper = getUpper(code);
    task->m_msg->printf(line, "%04d-%04d-%04d", (u16)(upper / 10000 % 10000), (u16)(upper % 10000), (u16)(code % 10000));
}

static inline void dispMyText(muWifiFriendListTask* task) {
    char text[0x54];
    strcpy(text, task->m_myName);
    task->m_msg->printf(0, text);
    printFriendCode(task, 1, task->getMyId());
    strcpy(text, task->m_myComment);
    task->m_msg->printf(2, text);
}

// Shows the icon, the name, the friend code and the comment of the player.
#pragma auto_inline off
extern "C" void dispMyPanel__20muWifiFriendListTaskFv(muWifiFriendListTask* self) {
    dispMyIcon(self);
    char text[0x54];
    strcpy(text, self->m_myName);
    self->m_msg->printf(0, text);
    printFriendCode(self, 1, self->getMyId());
    strcpy(text, self->m_myComment);
    self->m_msg->printf(2, text);
}
#pragma auto_inline reset

// Shows a friend on a panel of the list.
static inline void dispSignal(muWifiFriendListTask* task, int objNo, int time) {
    float frame = 5.0f - time;
    MuObject* obj = task->m_objs[objNo];
    obj->setFrameMatCol(frame);
    obj->setFrameVisible(frame);
}

extern "C" void dispFriendPanel__20muWifiFriendListTaskFiUc(muWifiFriendListTask* self, int panel, u8 index) {
    if (self->m_friends[index].m_icon != 0xFF) {
        setIconTex(self, panel + 7, self->m_friends[index].m_icon);
    } else {
        setFriendMiiTex(self, self->getObj(panel + 7), self->m_friends[index].m_id);
    }
    char text[0x54];
    strcpy(text, self->m_friends[index].m_name);
    self->m_msg->printf(panel + 3, text);
    int status = self->getStatus(index);
    u8 r, g, b;
    u8 r2, g2, b2;
    if (isOnline(self, status)) {
        bool isMode = false;
        switch (self->m_mode) {
        case 1:
            if (status == 0x13 || status == 0x17) {
                isMode = true;
            }
            break;
        case 2:
            if (status == 0x14) {
                isMode = true;
            }
            break;
        case 3:
            if (status == 0x15 || status == 0x18) {
                isMode = true;
            }
            break;
        case 4:
            if (status == 0x16) {
                isMode = true;
            }
            break;
        default:
            if (status >= 0x13 && status < 0x19) {
                isMode = true;
            }
            break;
        }
        if (isMode) {
            r = 200;
            g = 0;
            b = 0;
        } else {
            r = 110;
            g = 142;
            b = 190;
        }
        r2 = 110;
        g2 = 142;
        b2 = 190;
    } else {
        r = 150;
        g = 150;
        b = 150;
        r2 = 150;
        g2 = 150;
        b2 = 150;
    }
    int line = panel + 7;
    self->m_msg->setFontColor(line, r, g, b, 0xFF);
    self->m_msg->printIndex(line, getMsgId(self, status), NULL);
    line = panel + 0xB;
    self->m_msg->setFontColor(line, r2, g2, b2, 0xFF);
    if (status != 0) {
        strcpy(text, self->m_friends[index].m_comment);
        self->m_msg->printf(line, text);
    } else if (self->m_friends[index].m_code != 0) {
        printFriendCode(self, line, self->m_friends[index].m_code);
    } else {
        self->m_msg->printf(line, "");
    }
    dispSignal(self, panel + 11, self->m_friends[index].m_roundTripTime);
    line = panel + 0xF;
    int maxPlayers = getMaxPlayers(self, status);
    if (maxPlayers > 0) {
        self->m_msg->printf(line, "%d/%d", self->m_friends[index].m_players, maxPlayers);
    } else {
        self->m_msg->printf(line, "");
    }
}

const muWifiFriendListTask::GameInfo muWifiFriendListTask::s_gameInfo[29] = {
    {0, 0, 6}, {1, 0, 6}, {2, 0, 6}, {3, 0, 6}, {4, 0, 6}, {5, 0, 6}, {6, 0, 6}, {7, 0, 6},
    {8, 0, 6}, {9, 0, 6}, {10, 0, 6}, {7, 0, 6}, {8, 0, 6}, {9, 0, 6}, {10, 0, 6}, {3, 0, 6},
    {4, 0, 6}, {5, 0, 6}, {6, 0, 6}, {11, 4, 0}, {12, 2, 1}, {13, 2, 2}, {14, 2, 3}, {15, 4, 4},
    {16, 2, 5}, {3, 0, 6}, {4, 0, 6}, {5, 0, 6}, {6, 0, 6},
};

static inline muWifiFriendListTask::GameInfo getGameInfo(muWifiFriendListTask* task, int status) {
    muWifiFriendListTask::GameInfo info;
    info.m_msgId = muWifiFriendListTask::s_gameInfo[status].m_msgId;
    info.m_maxPlayers = muWifiFriendListTask::s_gameInfo[status].m_maxPlayers;
    info.m_game = muWifiFriendListTask::s_gameInfo[status].m_game;
    if (!task->m_isHideBossBattle && (status == 6 || status == 0x12 || status == 0x16 || status == 0x1C)) {
        info.m_msgId = 0x11;
        info.m_game = 6;
    }
    return info;
}

static inline u8 getMsgId(muWifiFriendListTask* task, int status) {
    return getGameInfo(task, status).m_msgId;
}

static inline u8 getMaxPlayers(muWifiFriendListTask* task, int status) {
    return getGameInfo(task, status).m_maxPlayers;
}

void muWifiFriendListTask::dispNumFriend() {
    m_msg->printf(0x13, "%d/%d", m_numFriends, 0x40);
    m_objAC->setFrameMatCol(0x40 - m_numFriends <= 0 ? 1.0f : 0.0f);
    nw4r::g3d::ScnMdlExpand* group = getGroup(0);
    nw4r::g3d::ScnMdlExpand* list = getGroup(6);
    group->Remove(list);
    if (m_numFriends > 3) {
        group->PushBack(list, "pos03");
    }
}

void muWifiFriendListTask::redrawFriendList() {
    setFriendListScrollPosDirect(m_scrollPos);
}

void muWifiFriendListTask::setFriendListScrollPosDirect(float pos) {
    int i;
    nw4r::g3d::ScnMdlExpand* group;
    Vec3f trans;
    int count;
    int index;
    MuObject* base;
    float rest;
    group = m_groups[1];
    base = m_objs[2];
    for (i = 0; i < 4; i++) {
        group->Remove(m_groups[2 + i]);
    }
    count = 3;
    rest = fmod(pos, 1.0);
    if (0.0f != rest) {
        count = 4;
    }
    index = (int)pos;
    for (i = 0; i < count && index < m_numFriends; i++, index++) {
        dispFriendPanel__20muWifiFriendListTaskFiUc(this, i, m_friendOrder[index]);
        char name[8];
        sprintf(name, "pos%02d", i + 1);
        group->PushBack(m_groups[2 + i], name);
        base->getPos(&trans, name);
        trans.m_y = 7.9f * (-i + rest);
        base->setPos(&trans, name);
    }
    if (m_numFriends > 3) {
        base = m_obj88;
        base->getPos(&trans, "downN");
        float rate = 3.0f / m_numFriends;
        trans.m_y = -2.0f + -17.0f * rate;
        base->setPos(&trans, "downN");
        base->getPos(&trans, "upN");
        float height = __fabsf(-17.0f);
        float size = height * rate;
        trans.m_y = pos / (m_numFriends - 3) * -(height - size);
        base->setPos(&trans, "upN");
    }
    m_scrollPos = pos;
}

const u8 muWifiFriendListTask::s_padFrames[4] = {0, 1, 2, 3};

void muWifiFriendListTask::processDefault() {
    if (!m_isError) {
        int error;
        int code;
        if (m_flag40) {
            gfPadStatus pad;
            error = 0;
            g_gfPadSystem->getSysPadStatus(3, &pad);
            if (pad.m_buttonsPressedThisFrame.bits & 0x200) {
                m_isError = true;
                error = 1;
                code = 12345;
            }
        } else {
            error = fn_800CBCB0(g_muWifiInterfaceTask, &code);
        }
        if (error != 0) {
            int const& errorCode = (int)code;
            if (m_wnd != NULL) {
                m_wnd->deleteWnd();
                m_wnd->exit();
                m_wnd = NULL;
            }
            m_scnRoot->Remove(m_groups[9]);
            m_scnRoot->Remove(m_obj190->m_sceneModel);
            m_wnd = fn_800BEEB8(0, m_msgCommon, muWifiInterfaceTask::getErrorMsgID(error), m_resFile, m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
            if (muWifiInterfaceTask::haveErrorCode(error)) {
                char text[0x80];
                u32 len;
                char* msg;
                Message::getPrintIndexData(m_msgCommon, 0x13, &msg, &len);
                memcpy(text, msg, len);
                len += sprintf(text + len, "%05d", errorCode);
                m_wnd->dispSubMsg(text);
            }
            m_isError = true;
        }
    }
    if (m_isError) {
        if (m_wnd != NULL && m_wnd->m_step == 3) {
            if (!m_flag40) {
                lbl_805A0434->freeDisplayOrder();
            }
            m_stepResult = 0x21;
            m_result = 8;
        }
        return;
    }
    updateFriendList();
    if (m_stepResult == 2) {
        sortFriendList();
    }
    fn_800B9984(&m_controller);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_padNo, &pad);
    m_obj4C->setFrameTex((float)s_padFrames[pad.m_controllerType]);
    int step = m_stepResult;
    if (muWifiFriendListTask::s_steps[step].m_main != NULL) {
        int next = muWifiFriendListTask::s_steps[step].m_main(this);
        if (next != step) {
            if (next == 0x21 && !m_flag40) {
                lbl_805A0434->freeDisplayOrder();
            }
            m_stepResult = next;
            if (muWifiFriendListTask::s_steps[next].m_init != NULL) {
                muWifiFriendListTask::s_steps[next].m_init(this);
            }
        }
    }
    baseMain();
    dispMyIcon(this);
    friendListScrollMain();
    iconListWndScrollMain();
}

const muWifiFriendListTask::Base muWifiFriendListTask::s_baseStates[17] = {
    {0, 0, 6, 0},    {0, 0, 0, 1}, {1, 0xFF, 0, 1}, {1, 0xFF, 6, 0}, {2, 0xFF, 0, 1}, {3, 0xFF, 0, 1},
    {3, 0xFF, 6, 0}, {4, 0xFF, 0, 1}, {5, 3, 0, 1}, {5, 3, 6, 0},    {6, 4, 0, 1},    {7, 1, 0, 1},
    {7, 1, 6, 0},    {8, 2, 0, 1}, {9, 5, 0, 1},    {9, 5, 6, 0},    {10, 6, 0, 1},
};

#pragma dont_inline on
void muWifiFriendListTask::setBaseState(int state) {
    const Base* base = &s_baseStates[state];
    MuObject* obj = m_obj4C;
    obj->changeAnimN(m_mode != 0 ? base->m_animMode : base->m_anim, 1, base->m_isAuto != 0, false);
    obj->setFrameNode((float)base->m_frame);
    float frame;
    if (m_numFriends <= 0) {
        frame = 0.0f;
    } else if (state >= 0xB && state <= 0x10) {
        frame = 2.0f;
    } else {
        frame = 1.0f;
    }
    obj->setFrameMatCol(frame);
    m_baseState = state;
}
#pragma dont_inline reset

// TODO: clean up, give variables real names
namespace jj_3508 {
struct Entry { unsigned char a, b, c, enabled; };
extern Entry lbl_14_rodata_290[];
extern "C" int isNodeAnimFinished__8MuObjectFv(void*);
extern "C" int setBaseState__20muWifiFriendListTaskFi(void*, int);
extern "C" void baseMain__20muWifiFriendListTaskFv(void* self) {
    unsigned int state = *(unsigned int*)((char*)self + 0x2b0);
    if (lbl_14_rodata_290[state].enabled && isNodeAnimFinished__8MuObjectFv(*(void**)((char*)self + 0x4c))) {
        switch (state) {
        case 1: case 4: case 7: case 10: case 13:
            setBaseState__20muWifiFriendListTaskFi(self, 0); break;
        case 2: setBaseState__20muWifiFriendListTaskFi(self, 3); break;
        case 5: setBaseState__20muWifiFriendListTaskFi(self, 6); break;
        case 8: setBaseState__20muWifiFriendListTaskFi(self, 9); break;
        case 11: setBaseState__20muWifiFriendListTaskFi(self, 12); break;
        case 14: setBaseState__20muWifiFriendListTaskFi(self, 15); break;
        case 16: setBaseState__20muWifiFriendListTaskFi(self, 12); break;
        }
    }
}
}

// MATCH-ONLY: the callers do not inline it.
#pragma auto_inline off
// MATCH-ONLY: like the other functions here that place a cursor (initDisp, mainFriendList, mainFromFriendMenu), this one
// keeps its single-use locals (scroll, step) in registers of their own.
#pragma opt_propagation off
void muWifiFriendListTask::friendListScrollMain() {
    float pos = m_scrollPos;
    float diff;
    if (0.0f != (diff = (float)m_friendListScroll - pos)) {
        if (nw4r::math::FAbs(diff) >= 0.01f) {
            pos += diff / 5.0f;
        } else {
            pos = m_friendListScroll;
        }
    }
    setFriendListScrollPosDirect(pos);
    int step = m_unk24E0;
    if (step == 1) {
        int cursor;
        if (m_friendListCursor >= 0 && m_friendListCursor < 3 && !m_isScrollBar) {
            cursor = m_friendListCursor + 2;
            int scroll = m_friendListScroll;
            if (scroll > pos) {
                cursor++;
            }
            m_obj88->setFrameVisible(0.0f);
        } else {
            cursor = 7;
        }
        putCursor(this, m_obj94, cursor);
        if (m_isScrollBar) {
            m_obj88->setFrameVisible(1.0f);
        }
    }
}
#pragma opt_propagation reset
#pragma auto_inline reset

const muWifiFriendListTask::Step muWifiFriendListTask::s_steps[34] = {
    {initStepAppear, mainStepAppear},
    {initStepInitialError, mainStepInitialError},
    {initStepTopMenu, mainStepTopMenu},
    {initStepToFriendList, mainStepToFriendList},
    {initFriendList, mainFriendList},
    {initFromFriendList, mainFromFriendList},
    {initToFriendMenu, mainToFriendMenu},
    {initFriendMenu, mainFriendMenu},
    {initFromFriendMenu, mainFromFriendMenu},
    {initJoinGameConfirm, mainJoinGameConfirm},
    {initJoinGameClosed, mainJoinGameClosed},
    {initJoinGameMatching, mainJoinGameMatching},
    {initWaitJoinGamePermitted, mainWaitJoinGamePermitted},
    {initJoinGameError__20muWifiFriendListTaskFP20muWifiFriendListTask, mainJoinGameError},
    {initDeleteFriendConfirm, mainDeleteFriendConfirm},
    {initDeleteFriendConfirm, mainDeleteFriendConfirm},
    {initDeleteFriendDone, mainDeleteFriendDone},
    {initToFriendCode, mainToFriendCode},
    {initFriendCode, mainFriendCode},
    {initFriendCodeError, mainFriendCodeError},
    {initFromFriendCode, mainFromFriendCode},
    {initFriendCodeToFriendName, mainFriendCodeToFriendName},
    {initFriendName, mainFriendName},
    {initFriendNameToFriendCode, mainFriendNameToFriendCode},
    {fn_14_878C, mainToProfile},
    {initProfile, mainProfile},
    {initFromProfile, mainFromProfile},
    {initToProfileName, mainToProfileName},
    {initProfileName, mainProfileName},
    {initAppearIconWnd, mainAppearIconWnd},
    {initSelectIcon, mainSelectIcon},
    {initLeaveIconWnd, mainLeaveIconWnd},
    {initCreateGame__20muWifiFriendListTaskFP20muWifiFriendListTask, mainCreateGame},
    {NULL, NULL},
};

const muWifiFriendListTask::Cursor muWifiFriendListTask::s_cursors[8] = {
    {0, "pos00", 0}, {0, "pos01", 1}, {1, "pos01", 2}, {1, "pos02", 3},
    {1, "pos03", 4}, {1, "pos04", 4}, {1, "pos00", 5}, {0, NULL, 0},
};

// HYPOTHESIS: putting a cursor object to its place is one inline of its own (the name is a guess).
static inline void putCursor(muWifiFriendListTask* task, MuObject* obj, int cursor) {
    // MATCH-ONLY: the struct around the pointer gives it the register of the original.
    struct {
        const muWifiFriendListTask::Cursor* cur;
    } loop;
    int i;
    for (i = 0, loop.cur = muWifiFriendListTask::s_cursors; i < 8; i++, loop.cur++) {
        task->m_groups[loop.cur->m_group]->Remove(obj->m_sceneModel);
    }
    if (cursor != 7) {
        task->m_groups[muWifiFriendListTask::s_cursors[cursor].m_group]->PushBack(obj->m_sceneModel, muWifiFriendListTask::s_cursors[cursor].m_node);
        obj->setFrameNode((float)muWifiFriendListTask::s_cursors[cursor].m_frame);
    }
}

static inline void moveGlobalCursorTo(muWifiFriendListTask* task, int pos) {
    MuObject* obj;
    int cursor;
    switch (pos) {
    case 0:
        cursor = 0;
        break;
    case 1:
        cursor = 1;
        break;
    case 2:
        cursor = 6;
        break;
    }
    obj = task->m_obj94;
    putCursor(task, obj, cursor);
    task->m_globalCursor = pos;
}

void muWifiFriendListTask::dispCursor(int cursor) {
    MuObject* obj = getObj(19);
    for (int i = 0; i < 8; i++) {
        m_groups[s_cursors[i].m_group]->Remove(obj->m_sceneModel);
    }
    if (cursor != 7) {
        m_groups[s_cursors[cursor].m_group]->PushBack(obj->m_sceneModel, s_cursors[cursor].m_node);
        obj->setFrameNode((float)s_cursors[cursor].m_frame);
    }
}

void muWifiFriendListTask::setGlobalCursorPos(int pos) {
    int cursor;
    switch (pos) {
    case 0:
        cursor = 0;
        break;
    case 1:
        cursor = 1;
        break;
    case 2:
        cursor = 6;
        break;
    }
    moveCursor(this, cursor);
    m_globalCursor = pos;
}

void muWifiFriendListTask::setFriendListCursorPos(int pos) {
    m_friendListCursor = pos;
}

// TODO: clean up, give variables real names
namespace jj_39BC {
extern "C" {

void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(void*, void*, char*);
void setFrameVisible__8MuObjectFf(void*, float);
}

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void remove(int);

    char pad[0xE0];
    int count;
};

struct Object {
    char pad[0x10];
    void* model;
};

struct Menu {
    char pad0[0xB0];
    void* object;
    char pad1[4];
    Object* first;
    Object* second;
    char pad2[0x124];
    Scene* scene;
};

extern "C" void prepareFriendCodeTextBox__20muWifiFriendListTaskFi(Menu* self, int mode) {
    Scene* scene = self->scene;
    while (scene->count != 0) {
        if (scene->count != 0) {
            scene->remove(scene->count - 1);
        }
    }

    float frame;
    if (mode == 0) {
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
            scene, self->first->model, "pos00");
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
            scene, self->second->model, "pos00");
        frame = 0.0f;
    } else {
        frame = 1.0f;
    }

    setFrameVisible__8MuObjectFf(self->object, frame);
}
}

// TODO: clean up, give variables real names
namespace jj_3A7C {
extern "C" {
void setFrameNode__8MuObjectFf(void*, float);
void setFrameVisible__8MuObjectFf(void*, float);
unsigned long strlen(const char*);
}

struct Menu {
    char pad0[0xB8];
    void* object;
    void* other;
    char pad1[0x2438];
    int state;
    int mode;
    char text[1];
};

extern "C" void setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(Menu* self, int mode) {
    float frame = mode;
    void* object = self->object;
    setFrameNode__8MuObjectFf(object, frame);
    setFrameVisible__8MuObjectFf(object, frame);
    float visible;
    if (strlen(self->text) >= 12) {
        visible = 1.0f;
    } else {
        visible = 0.0f;
    }
    setFrameVisible__8MuObjectFf(self->other, visible);
    self->mode = mode;
    self->state = 0;
}
}

// The frame of the first entry of the friend menu.
static const float s_friendMenuFrame[1] = {6.0f};

void muWifiFriendListTask::setFriendCodeCursorCate(int cate) {
    float frame;
    MuObject* obj = m_objB8;
    switch (cate) {
    case 0:
        frame = m_friendCodeNum;
        break;
    case 1:
        frame = 10.0f;
        break;
    case 2:
        frame = 11.0f;
        break;
    }
    obj->setFrameNode(frame);
    obj->setFrameVisible(frame);
    float button;
    if (cate == 2) {
        button = 2.0f;
    } else if (strlen(m_friendCode) >= 12) {
        button = 1.0f;
    } else {
        button = 0.0f;
    }
    m_objBC->setFrameVisible(button);
    m_objBC->setFrameNode(button);
    m_friendCodeCate = cate;
}

// TODO: clean up, give variables real names
namespace jj_3C50 {

extern "C" void printf__5MuMsgFUlPCce(void*, unsigned long, const char*, ...);

extern "C" void dispCode__20muWifiFriendListTaskFv(void* self) {
    char* base = (char*)self;
    int i;
    unsigned offset = 0;
    unsigned len = strlen(base + 0x2500);
    i = 0;

    for (; i < 3 && offset < len; i++) {
        char buf[4];
        int j = 0;
        while (j < 4 && offset < len) {
            buf[j] = (base + offset)[0x2500];
            j++;
            offset++;
        }
        buf[j] = 0;
        printf__5MuMsgFUlPCce(*(void**)(base + 0x24CC), i + 0x18, buf);
    }

    for (; i < 3; i++) {
        printf__5MuMsgFUlPCce(*(void**)(base + 0x24CC), i + 0x18, "");
    }
}
}

#pragma auto_inline off
int muWifiFriendListTask::getProfileCursorPosByCate(int cate, int b, int c) {
    int pos = cate;
    switch (cate) {
    case 0:
        if (b == 0) {
            pos = 0;
        } else {
            pos = 1;
        }
        break;
    case 1:
        pos = c + 2;
        break;
    case 2:
        pos = 6;
        break;
    }
    return pos;
}
#pragma auto_inline reset

#pragma auto_inline off
void muWifiFriendListTask::setProfileCursorPos(int index) {
    m_objC0->changeAnimN(index, 1, false, false);
}
#pragma auto_inline reset

const muWifiFriendListTask::NameEntry muWifiFriendListTask::s_nameEntries[7] = {
    {10, 0, 0xFF, 6, 1, 0x1B}, {11, 0, 90, 0, 1, 0x2B},  {11, 1, 0xFF, 1, 0, 0}, {11, 1, 0xFF, 2, 0, 0},
    {11, 1, 0xFF, 3, 0, 0},    {11, 1, 0xFF, 4, 0, 0},   {11, 1, 0xFF, 5, 1, 2},
};
// The model of the title, which depends on whether the menu was opened for a game mode.

#pragma dont_inline on
void muWifiFriendListTask::initNameEntry(int mode) {
    u32 objNo;
    bool allowEmpty;
    nw4r::g3d::ScnMdlExpand* group;
    MuObject* line;
    float frame;
    group = m_groups[s_nameEntries[mode].m_group];
    allowEmpty = s_nameEntries[mode].m_allowEmpty != 0;
    objNo = s_nameEntries[mode].m_obj;
    if (objNo != 0xFF) {
        line = m_objs[(u8)objNo];
        frame = 0.0f;
    } else {
        line = NULL;
        frame = allowEmpty ? 1.0f : 2.0f;
    }
    m_obj194->setFrameVisible(frame);
    m_obj1AC->setFrameVisible(frame);
    m_nameEntry.init(m_group204, (nw4r::g3d::ScnMdl*)group, m_obj194, m_obj198, m_obj1AC, line, s_nameEntries[mode].m_line,
                     s_nameEntries[mode].m_hasMsg ? m_msg : NULL, 0, allowEmpty);
    if (!allowEmpty) {
        m_nameEntry.m_padNo = m_padNo;
    }
    if (objNo == 0xFF) {
        char name[8];
        sprintf(name, "pos%02d", s_nameEntries[mode].m_node);
        m_groups[16]->PushBack(m_objB4->m_sceneModel, name);
    }
}
#pragma dont_inline reset

void muWifiFriendListTask::initStepAppear(muWifiFriendListTask* task) {
    task->setBaseState(1);
}

// TODO: clean up, give variables real names
namespace jj_3EFC {
typedef unsigned char u8;
typedef unsigned long long u64;

extern "C" {
void flushMyProfile__20muWifiFriendListTaskFv(void* self);
int getMyMiiStoreDataByCreateID__5gfMiiFUxP12RFLStoreData(void* p, u64 id, void* info);

int mainStepAppear__20muWifiFriendListTaskFP20muWifiFriendListTask(void* self) {
    u8* s = (u8*)self;
    int state = *(int*)(s + 0x24c4);
    if (*(int*)(s + 0x2b0) != 1) {
        void* p = *(void**)(s + 0x2a2c);
        state = 0;
        if (p != 0) {
            if (s[0x2300] == 0xff) {
                u8 info[80];
                if (getMyMiiStoreDataByCreateID__5gfMiiFUxP12RFLStoreData(p, *(u64*)(s + 0x2308), info) == 0) {
                    state = 2;
                }
            }
        } else {
            state = 1;
        }
        if (state == 0) {
            state = 2;
        } else {
            if (state == 1) {
                *(int*)(s + 0x2a34) = 0x15;
            } else {
                *(int*)(s + 0x2a34) = 0x16;
            }
            state = 1;
            s[0x2300] = 0;
        }
        if (s[0x40] == 0) {
            flushMyProfile__20muWifiFriendListTaskFv(self);
        }
    }
    return state;
}
}
}

void muWifiFriendListTask::initStepInitialError(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), task->m_msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0x1E, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainStepInitialError(muWifiFriendListTask* task) {
    if (task->m_wnd->m_step == 3) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return 2;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initStepTopMenu(muWifiFriendListTask* task) {
    moveGlobalCursor(task, task->getGlobalCursor());
    task->m_unk24E0 = 0;
    updateNumFriend(task);
}

// TODO: clean up, give variables real names
namespace jj_4238 {


struct RawPadStatus {
    u32 words[16];
};

struct Vec2 {
    float x;
    float y;
    Vec2() {}
    Vec2(const Vec2& other) {
        x = other.x;
        y = other.y;
    }
};

struct PadStatus {
    u32 words[6];
    Vec2 vectors[3];
    unsigned char bytes[9];
    int last;
};

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void remove(void*);
};

struct Object {
    char pad[0x10];
    void* model;
};

struct Entry {
    unsigned char scene;
    char pad[3];
    char* node;
    unsigned char frame;
    char tail[3];
};

extern "C" {
extern gfPadSystem* g_gfPadSystem;
extern const Entry lbl_14_rodata_3E8[];

void getSysPadStatus__11gfPadSystemFiP11gfPadStatus(void*, int, RawPadStatus*);
void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(void*, void*, char*);
void setFrameNode__8MuObjectFf(void*, float);
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
}

inline RawPadStatus getRawPadStatus() {
    RawPadStatus status;
    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);
    return status;
}

struct Input {
    PadStatus status;

    Input(const PadStatus& source) : status(source) {}
};

inline void updateSelection(char* self, int choice) {
    Object* object;
    int selected;

    switch (choice) {
    case 0:
        selected = 0;
        break;
    case 1:
        selected = 1;
        break;
    case 2:
        selected = 6;
        break;
    }

    object = *(Object**)(self + 0x94);
    for (int i = 0; i < 8; i++) {
        Scene* scene =
            *(Scene**)(self + 0x1BC + lbl_14_rodata_3E8[i].scene * 4);
        scene->remove(object->model);
    }

    if (selected != 7) {
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(
            *(void**)(self + 0x1BC +
                      lbl_14_rodata_3E8[selected].scene * 4),
            object->model,
            lbl_14_rodata_3E8[selected].node);

        setFrameNode__8MuObjectFf(
            object, (float)lbl_14_rodata_3E8[selected].frame);
    }
}

extern "C" int mainStepTopMenu__20muWifiFriendListTaskFP20muWifiFriendListTask(char* self) {
    int choice;
    int state = *(int*)(self + 0x24C4);

    choice = *(int*)(self + 0x24D4);

    Input input(*(PadStatus*)&getRawPadStatus());
    u32 buttons = *(u32*)(self + 0x218);

    if (buttons & 8) {
        if (--choice < 0)
            choice = 0;

        if (choice == 1) {
            if (*(int*)(self + 0x2A28) != 0 ||
                64 - *(int*)(self + 0x24C0) <= 0)
                --choice;
        }
    }

    if (buttons & 4) {
        if (++choice >= 3)
            choice = 2;

        if (choice == 1) {
            if (*(int*)(self + 0x2A28) != 0 ||
                64 - *(int*)(self + 0x24C0) <= 0) {
                choice = *(int*)(self + 0x24C0) <= 0 ? 0 : choice + 1;
            }
        }

        if (*(int*)(self + 0x24C0) <= 0 && choice == 2)
            choice = 1;
    }

    if (choice != *(int*)(self + 0x24D4)) {
        updateSelection(self, choice);
        *(int*)(self + 0x24D4) = choice;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    }

    if (input.status.words[3] & 0x200) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 2, -1, 0, 0, -1);
        *(int*)(self + 0x44) = 7;
        state = 0x21;
    }

    if ((input.status.words[3] & 0x100) ||
        (input.status.words[3] & 0x1000)) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);

        switch (*(int*)(self + 0x24D4)) {
        case 0:
            if (*(int*)(self + 0x2A28) == 0)
                state = 0x18;
            else
                state = 0x20;
            break;
        case 1:
            state = 0x11;
            break;
        case 2:
            state = 3;
            break;
        }
    }

    if (choice == 2 && *(int*)(self + 0x24C0) <= 3) {
        *(int*)(self + 0x24E0) = 1;
        state = 4;
        *(int*)(self + 0x24D8) = 0;
    }

    return state;
}
}

void muWifiFriendListTask::initStepToFriendList(muWifiFriendListTask* task) {
    task->setBaseState(0xB);
    task->m_objAC->setFrameMatCol(2.0f);
    task->m_unk24E0 = 1;
}

int muWifiFriendListTask::mainStepToFriendList(muWifiFriendListTask* task) {
    if (task->m_baseState != 0xB) {
        return 4;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initFriendList(muWifiFriendListTask* task) { }

#pragma opt_propagation off
int muWifiFriendListTask::mainFriendList(muWifiFriendListTask* task) {
    u32 trigger;
    u32 pressed;
    u32 subRepeat;
    int oldCursor;
    int cursor;
    int oldScroll;
    int scroll;
    bool isTop;
    int step;
    step = task->m_stepResult;
    trigger = task->m_controller.m_trigger;
    pressed = task->m_controller.m_pressed;
    subRepeat = task->m_controller.m_subRepeat;
    isTop = false;
    PadInput pad(*(PadData*)&getSysPad());
    oldCursor = task->m_friendListCursor;
    oldScroll = task->m_friendListScroll;
    cursor = oldCursor;
    scroll = oldScroll;
    int num = task->m_numFriends;
    if (num > 3) {
        if (subRepeat & 8) {
            scroll -= 3;
            if (scroll < 0) {
                scroll = 0;
            }
        }
        if (subRepeat & 4) {
            int max = num - 3;
            scroll += 3;
            if (scroll > max) {
                scroll = max;
            }
        }
        if (oldScroll != scroll) {
            g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
        }
    }
    if (!task->m_isScrollBar) {
        if (trigger & 8) {
            int prevScroll = scroll;
            if (--cursor < 0) {
                if (task->m_numFriends > 3) {
                    if (--scroll < 0) {
                        scroll = task->m_numFriends - 3;
                        cursor = 2;
                    } else {
                        cursor = 0;
                    }
                } else {
                    cursor = 0;
                    isTop = true;
                }
            }
            if (cursor <= 0 && scroll <= 0) {
                task->m_controller.initRepeatCounter(8);
            }
            if (oldCursor != cursor || prevScroll != scroll) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
        }
        if (trigger & 4) {
            int prevScroll = scroll;
            int prevCursor = cursor;
            cursor++;
            if (task->m_numFriends > 3) {
                if (cursor >= 3) {
                    if (task->m_numFriends > 3) {
                        scroll++;
                        if (scroll > task->m_numFriends - 3) {
                            scroll = 0;
                            cursor = 0;
                        } else {
                            cursor = 2;
                        }
                    }
                }
            } else if (cursor >= task->m_numFriends) {
                cursor = task->m_numFriends - 1;
            }
            if (cursor >= 2 && scroll >= task->m_numFriends - 3) {
                task->m_controller.initRepeatCounter(4);
            }
            if (prevCursor != cursor || prevScroll != scroll) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
        }
        if (task->m_numFriends > 3 && (trigger & 2)) {
            task->m_isScrollBar = true;
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
    } else {
        int prevScroll = scroll;
        if (scroll > 0) {
            if (trigger & 8) {
                scroll -= 3;
                if (scroll < 0) {
                    scroll = 0;
                }
            }
        } else if (pressed & 8) {
            scroll = task->m_numFriends - 3;
        }
        if (scroll < task->m_numFriends - 3) {
            if (trigger & 4) {
                scroll += 3;
                if (scroll > task->m_numFriends - 3) {
                    scroll = task->m_numFriends - 3;
                }
            }
        } else if (pressed & 4) {
            scroll = 0;
        }
        if (prevScroll != scroll) {
            g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
        }
        if (trigger & 1) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            task->m_isScrollBar = false;
        }
    }
    if (cursor != task->m_friendListCursor) {
        task->m_friendListCursor = cursor;
    }
    if (scroll != task->m_friendListScroll) {
        task->m_friendListScroll = scroll;
    }
    if (isTop) {
        if (task->m_mode == 0) {
            moveGlobalCursorTo(task, 1);
        } else {
            moveGlobalCursorTo(task, 0);
        }
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        step = 2;
    }
    if (pad.m_data.m_pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        if (task->m_numFriends <= 3) {
            task->m_result = 7;
            step = 0x21;
        } else {
            task->m_obj88->setFrameVisible(0.0f);
            task->m_isScrollBar = false;
            step = 5;
        }
    }
    if (((pad.m_data.m_pressed & 0x100) || (pad.m_data.m_pressed & 0x1000)) && !task->m_isScrollBar) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        step = 6;
    }
    return step;
}
#pragma opt_propagation reset

void muWifiFriendListTask::initFromFriendList(muWifiFriendListTask* task) {
    task->setBaseState(0xD);
    task->m_obj8C->setFrameMatCol(0.0f);
}

int muWifiFriendListTask::mainFromFriendList(muWifiFriendListTask* task) {
    if (task->m_baseState != 0xD) {
        return 2;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initToFriendMenu(muWifiFriendListTask* task) {
    task->setBaseState(task->m_numFriends <= 3 ? 8 : 0xE);
    MuObject* menu = task->m_obj9C;
    task->m_group204->Insert(task->m_group204->Size(), task->m_groups[8]);
    menu->changeAnimN(0, 1, true, false);
    menu->setFrameVisible(isJoinable(task, task->getCursorFriend().m_status) ? 0.0f : 1.0f);
    menu->setFrameMatCol(task->m_mode != 0 ? 1.0f : 0.0f);
    MuObject* panel = task->m_objA0;
    panel->changeAnimN(0, 0x10, true, false);
    panel->setFrameVisible((float)task->m_friendListCursor);
    task->m_group204->Insert(task->m_group204->Size(), panel->m_sceneModel);
    task->m_obj98->setFrameNode(s_friendMenuFrame[0]);
    task->m_friendMenuCursor = 0;
}

int muWifiFriendListTask::mainToFriendMenu(muWifiFriendListTask* task) {
    if (task->m_obj9C->isNodeAnimFinished()) {
        return 7;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initFriendMenu(muWifiFriendListTask* task) {
    moveGlobalCursor(task, task->getGlobalCursor());
    task->m_unk24E0 = 0;
    moveCursor(task, 7);
}

int muWifiFriendListTask::mainFriendMenu(muWifiFriendListTask* task) {
    u32 trigger;
    int step;
    step = task->m_stepResult;
    trigger = task->m_controller.m_trigger;
    PadInput pad(*(PadData*)&getSysPad());
    bool canJoin = isJoinable(task, task->getCursorFriend().m_status);
    task->m_obj9C->setFrameVisible(canJoin ? 0.0f : 1.0f);
    int items[3];
    int count = 0;
    items[count++] = 0;
    if (canJoin) {
        items[count++] = 1;
    }
    if (task->m_mode == 0) {
        items[count++] = 2;
    }
    int i;
    for (i = 0; i < count; i++) {
        int item = items[i];
        if (item == task->m_friendMenuCursor) {
            break;
        }
    }
    if (i >= count) {
        i = 0;
    }
    if (trigger & 8) {
        if (--i < 0) {
            i = 0;
        }
    }
    if (trigger & 4) {
        if (++i >= count) {
            i = count - 1;
        }
    }
    int cursor = items[i];
    if (cursor != task->m_friendMenuCursor) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        task->m_obj98->setFrameNode(s_friendMenuFrame[0] + cursor);
        task->m_friendMenuCursor = cursor;
    }
    if (pad.m_data.m_pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        step = 8;
    }
    if ((pad.m_data.m_pressed & 0x100) || (pad.m_data.m_pressed & 0x1000)) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        switch (cursor) {
        case 0:
            step = 8;
            break;
        case 1:
            step = 9;
            break;
        case 2:
            step = 0xE;
            break;
        }
    }
    return step;
}

void muWifiFriendListTask::initFromFriendMenu(muWifiFriendListTask* task) {
    task->setBaseState(task->m_numFriends <= 3 ? 0xA : 0x10);
    task->m_obj9C->changeAnimN(1, 1, true, false);
    task->m_objA0->changeAnimN(1, 0x10, true, false);
}

#pragma opt_propagation off
int muWifiFriendListTask::mainFromFriendMenu(muWifiFriendListTask* task) {
    bool isSaved = !task->m_flag40 ? lbl_805A0434->isSaveFriendInfoDone() : true;
    if (isSaved && task->m_obj9C->isNodeAnimFinished()) {
        task->m_group204->Remove(task->m_groups[8]);
        task->m_group204->Remove(task->m_objA0->m_sceneModel);
        if (task->m_numFriends <= 0) {
            moveGlobalCursorTo(task, 1);
            moveGlobalCursorTo(task, task->getGlobalCursor());
            task->m_unk24E0 = 0;
            return 2;
        }
        task->m_unk24E0 = 1;
        return 4;
    }
    return task->m_stepResult;
}
#pragma opt_propagation reset

// The window with the friend that the cursor is on.
static inline void dispFriendWnd(muWifiFriendListTask* task) {
    u8 index = task->m_friendOrder[task->m_friendListScroll + task->m_friendListCursor];
    if (task->m_friends[index].m_icon != 0xFF) {
        setIconTex(task, 24, task->m_friends[index].m_icon);
    } else {
        setFriendMiiTex(task, task->getObj(24), task->m_friends[index].m_id);
    }
    char name[0x18];
    strcpy(name, task->m_friends[index].m_name);
    task->m_msg->printf(0x14, name);
    int status = task->m_friends[index].m_status;
    task->m_msg->printIndex(0x15, getMsgId(task, status), NULL);
    int maxPlayers = getMaxPlayers(task, status);
    if (maxPlayers > 0) {
        task->m_msg->printf(0x16, "%d/%d", task->m_friends[index].m_players, maxPlayers);
    } else {
        task->m_msg->printf(0x16, "");
    }
}

void muWifiFriendListTask::initJoinGameConfirm(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), 0x17, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
    dispFriendWnd(task);
    task->m_scnRoot->Insert(task->m_scnRoot->Size(), task->m_groups[9]);
    task->m_joinStatus = task->getCursorFriend().m_status;
}

int muWifiFriendListTask::mainJoinGameConfirm(muWifiFriendListTask* task) {
    dispFriendWnd(task);
    if (task->m_joinStatus != task->getCursorFriend().m_status) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return 0xA;
    }
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        u8 isYes = getSelected(wnd);
        task->m_unk2ABC = wnd->unk124;
        wnd->exit();
        task->m_wnd = NULL;
        if (!isYes) {
            task->m_scnRoot->Remove(task->m_groups[9]);
            return 7;
        }
        u8 game = getGameInfo(task, task->m_joinStatus).m_game;
        if (game == 4 || game == 5) {
            if (!task->m_flag40) {
                muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
                int id = task->getCursorFriend().m_id;
                if (game == 4) {
                    wifi->connectMatchingDaiRantou(id);
                } else {
                    wifi->connectMatchingHomerun(id);
                }
            }
            int result = 6;
            if (game == 4) {
                result = 5;
            }
            task->m_result = result;
            return 0x21;
        }
        return 0xB;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initJoinGameClosed(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), 0x1A, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainJoinGameClosed(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        task->m_scnRoot->Remove(task->m_unk1E0);
        return 7;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initJoinGameMatching(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(2, task->m_msg->getBinary(), 0x18, task->m_resFile, task->m_scnRoot, 0x1F, 0x1E, 0x2A, 0x2B, 0, 0, 0xF0);
    task->m_wnd->setDoneButtonLabel(task->m_msg->getBinary(), 0x25);
    MuObject* obj = task->m_obj190;
    task->m_groups[9]->PushBack(obj->m_sceneModel, "pos01");
    obj->setFrame(0.0f);
    obj->m_modelAnim->setUpdateRate(1.0f);
    if (!task->m_flag40) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        int id = task->getCursorFriend().m_id;
        switch (getGameInfo(task, task->m_joinStatus).m_game) {
        case 0:
        case 4:
            wifi->connectMatchingDaiRantou(id);
            break;
        case 1:
            wifi->connectMatchingBattle100(id);
            break;
        case 2:
        case 5:
            wifi->connectMatchingHomerun(id);
            break;
        case 3:
            wifi->connectMatchingBossBattle(id);
            break;
        }
    }
    task->m_unk24F4 = 0;
}

static inline u8 getClosedState() {
    u8 state = fn_14_6538();
    if (state == 0xFF) {
        state = 4;
    }
    return state;
}

int muWifiFriendListTask::mainJoinGameMatching(muWifiFriendListTask* task) {
    int state = 0;
    dispFriendWnd(task);
    if (!task->m_flag40) {
        int unk1;
        int unk2;
        switch (fn_800CCA9C(g_muWifiInterfaceTask, &unk1, &unk2)) {
        case 1:
            state = 0;
            break;
        case 2:
            state = 1;
            break;
        case 6:
            state = 2;
            break;
        case 7:
            state = 3;
            break;
        default:
            state = 0;
            break;
        }
    }
    if (state == 0) {
        u8 index = task->getCursorIndex();
        muWifiInterfaceTask* wifi = getWifi();
        if (getClosedState() == 4) {
            int status = task->m_friends[index].m_status;
            if (task->m_joinStatus != status) {
                netReport("Friend state changed!! %d -> %d\n", task->m_joinStatus, status);
                if (!task->m_flag40) {
                    fn_800CCEC4(wifi, 0);
                }
                state = 5;
            }
        }
    }
    if (state == 0 && task->m_wnd->m_step == 3) {
        if (!task->m_flag40) {
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
        }
        state = 4;
    }
    if (state == 2 || state == 3 || state == 4 || state == 5) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        task->m_groups[9]->Remove(task->m_obj190->m_sceneModel);
        task->m_scnRoot->Remove(task->m_groups[9]);
        switch (state) {
        case 2:
            task->m_msgId = 0x1B;
            task->m_isMsgCommon = true;
            break;
        case 4:
            task->m_isMsgCommon = false;
            task->m_msgId = 0x19;
            break;
        case 3:
            task->m_msgId = 0x1C;
            task->m_isMsgCommon = true;
            break;
        case 5:
            task->m_isMsgCommon = false;
            task->m_msgId = 0x1A;
            break;
        }
        return 0xD;
    }
    if (state == 1) {
        return 0xC;
    }
    return task->m_stepResult;
}

// TODO: clean up, give variables real names
namespace jj_6538 {
extern "C" unsigned char lbl_8059E742;

extern "C" unsigned char fn_14_6538() {
    return lbl_8059E742;
}
}

void muWifiFriendListTask::initWaitJoinGamePermitted(muWifiFriendListTask* task) {
    task->m_unk24F4 = 0;
}

// TODO: clean up, give variables real names
namespace jj_65A0 {

extern "C" {
int isPermittedEntry__19muWifiInterfaceTaskFi(void*, int);
void fn_800CCEC4(void*, int);
void deleteWnd__15muNoticeWndTaskFv(void*);
extern void* g_muWifiInterfaceTask;
extern unsigned char lbl_14_rodata_21C[0x70];
extern unsigned char lbl_14_rodata_480[0x38];
}

struct MenuObject {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13(void*) = 0;
};

struct Entry {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char pad;
    unsigned short d;
    unsigned char e;
    unsigned char pad2;
};

struct Self {
    char pad0[0x40];
    unsigned char f40;
    char pad41[3];
    int f44;
    char pad48[0x190 - 0x48];
    struct F190 {
        char pad[0x10];
        void* f10;
    } *f190;
    char pad194[0x1e0 - 0x194];
    MenuObject* f1e0;
    char pad1e4[0x24c4 - 0x1e4];
    int f24c4;
    char pad24c8[0x24ec - 0x24c8];
    struct F24EC {
        char pad[0x104];
        int status;
    } *f24ec;
    char pad24f0[0x2a1c - 0x24f0];
    MenuObject* f2a1c;
    int f2a20;
    char pad2a24[0x2a30 - 0x2a24];
    unsigned char f2a30;
    char pad2a31[3];
    int f2a34;
    unsigned char f2a38;
};

extern "C" int mainWaitJoinGamePermitted__20muWifiFriendListTaskFP20muWifiFriendListTask(Self* self) {
    int status;

    if (self->f40 == 0) {
        int result = isPermittedEntry__19muWifiInterfaceTaskFi(g_muWifiInterfaceTask, 0);
        switch (result) {
        case 0:
            status = 0;
            break;
        case 1:
            status = 1;
            break;
        case 2:
            status = 2;
            break;
        }
    }

    if (self->f24ec->status == 3) {
        if (self->f40 == 0) {
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
        }
        status = 4;
    }

    if (status == 1) {
        int index = self->f2a20;
        Entry entry;

        entry.a = lbl_14_rodata_21C[index * 3];
        entry.b = *(&lbl_14_rodata_21C[index * 3] + 1);
        entry.c = *(&lbl_14_rodata_21C[index * 3] + 2);

        if (self->f2a30 == 0 &&
            (index == 6 || index == 0x12 || index == 0x16 || index == 0x1c)) {
            entry.a = 0x11;
            entry.c = 6;
        }

        entry.d = *(unsigned short*)&entry;
        entry.e = entry.c;
        self->f44 = lbl_14_rodata_480[entry.c];
        return 0x21;
    }

    if (status == 2 || status == 4) {
        deleteWnd__15muNoticeWndTaskFv(self->f24ec);
        ((gfTask*)self->f24ec)->exit();
        self->f24ec = 0;
        self->f1e0->v13(self->f190->f10);
        self->f2a1c->v13(self->f1e0);

        if (status == 2) {
            self->f2a34 = 0x1b;
            self->f2a38 = 1;
        } else {
            self->f2a38 = 0;
            self->f2a34 = 0x19;
        }
        return 0xd;
    }

    return self->f24c4;
}
}

// TODO: clean up, give variables real names
namespace jj_6788 {

extern "C" int fn_800BEEB8(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);

extern "C" void initJoinGameError__20muWifiFriendListTaskFP20muWifiFriendListTask(void* self) {
    char* base = (char*)self;
    int val;
    if (*(unsigned char*)(base + 0x2a38) != 0) {
        val = *(int*)(base + 0x24d0);
    } else {
        int* p = *(int**)(base + 0x24cc);
        val = p[1];
    }
    fn_800CCEC4(g_muWifiInterfaceTask, 0x64);
    int a5 = *(int*)(base + 0x2a34);
    int a6 = *(int*)(base + 0x24f0);
    int a7 = *(int*)(base + 0x2a1c);
    int res = fn_800BEEB8(0, val, a5, a6, a7, 0x1f, 0, 0x2a, 0x2b, 0, 0, 0xf0);
    *(int*)(base + 0x24ec) = res;
}
}

int muWifiFriendListTask::mainJoinGameError(muWifiFriendListTask* task) {
    bool isEnd;
    dispFriendWnd(task);
    if (!task->m_flag40) {
        isEnd = g_muWifiInterfaceTask->isEndMatchingEnd();
    }
    if (isEnd && task->m_wnd->m_step == 3) {
        task->m_scnRoot->Remove(task->m_groups[9]);
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return 7;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initDeleteFriendConfirm(muWifiFriendListTask* task) {
    int msgId;
    if (task->m_stepResult == 0xE) {
        msgId = 0x1B;
        dispFriendWnd(task);
        task->m_group204->Insert(task->m_group204->Size(), task->m_groups[9]);
    } else {
        msgId = 0x1C;
    }
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainDeleteFriendConfirm(muWifiFriendListTask* task) {
    dispFriendWnd(task);
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        u8 isYes = getSelected(wnd);
        wnd->exit();
        task->m_wnd = NULL;
        if (!isYes) {
            g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
            task->m_group204->Remove(task->m_groups[9]);
            return 7;
        }
        if (task->m_stepResult == 0xE) {
            return 0xF;
        }
        task->m_group204->Remove(task->m_groups[9]);
        task->deleteFriend(task->m_friendOrder[task->m_friendListScroll + task->m_friendListCursor]);
        updateNumFriend(task);
        int scroll = task->m_numFriends - 3;
        if (scroll >= 0 && scroll < task->m_friendListScroll) {
            task->m_friendListScroll = scroll;
        } else {
            task->redrawFriendList();
        }
        if (task->m_friendListScroll + task->m_friendListCursor >= task->m_numFriends) {
            task->m_friendListCursor = task->m_numFriends - task->m_friendListScroll - 1;
            task->m_objA0->setFrameVisible((float)task->m_friendListCursor);
        }
        return 0x10;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initDeleteFriendDone(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), 0x1D, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainDeleteFriendDone(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        return 8;
    }
    return task->m_stepResult;
}

// TODO: clean up, give variables real names
namespace jj_72DC {
extern "C" int fn_800BEEB8(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);

extern "C" void initCreateGame__20muWifiFriendListTaskFP20muWifiFriendListTask(void* p, int a2, int value) {
    char* self = (char*)p;

    switch (*(int*)(self + 0x2a28)) {
    case 0:
        break;
    case 1:
        value = 0x21;
        break;
    case 2:
        value = 0x22;
        break;
    case 3:
        value = 0x23;
        break;
    case 4:
        value = 0x24;
        break;
    }

    *(int*)(self + 0x24ec) = fn_800BEEB8(
        1, *(int*)(*(int*)(self + 0x24cc) + 4), value,
        *(int*)(self + 0x24f0), *(int*)(self + 0x2a1c),
        0x1f, 0, 0x2a, 0x2b, 0, 0, 0xf0);
}
}

// TODO: clean up, give variables real names
namespace jj_7394 {
extern "C" {
void startMatchingDaiRantou__19muWifiInterfaceTaskFi(void*, int);
void startMatchingBattle100__19muWifiInterfaceTaskFi(void*, int);
void startMatchingHomerun__19muWifiInterfaceTaskFi(void*, int);
void startMatchingBossBattle__19muWifiInterfaceTaskFi(void*, int);
int mainCreateGame__20muWifiFriendListTaskFP20muWifiFriendListTask(unsigned char* self) {
    unsigned char* task = *(unsigned char**)(self + 0x24ec);
    if (task) {
        if (*(int*)(task + 0x104) == 3) {
            unsigned char flag = task[0x100];
            *(int*)(self + 0x2abc) = *(int*)(task + 0x124);
            ((gfTask*)task)->exit();
            *(unsigned char**)(self + 0x24ec) = 0;
            if (!flag) {
                g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
                return 2;
            }
        }
        return *(int*)(self + 0x24c4);
    }
    int result;
    if (!self[0x40]) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        switch (*(int*)(self + 0x2a28)) {
        case 0: break;
        case 1: startMatchingDaiRantou__19muWifiInterfaceTaskFi(wifi, 4); break;
        case 2: startMatchingBattle100__19muWifiInterfaceTaskFi(wifi, 2); break;
        case 3: startMatchingHomerun__19muWifiInterfaceTaskFi(wifi, 2); break;
        case 4: startMatchingBossBattle__19muWifiInterfaceTaskFi(wifi, 2); break;
        }
    }
    switch (*(int*)(self + 0x2a28)) {
    case 0: break;
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 3: result = 3; break;
    case 4: result = 4; break;
    }
    *(int*)(self + 0x44) = result;
    return 0x21;
}
}
}

// TODO: clean up, give variables real names
namespace jj_74F4 {
extern "C" {
int setBaseState__20muWifiFriendListTaskFi(void* self, int v);
void prepareFriendCodeTextBox__20muWifiFriendListTaskFi(void* self, int mode);
int changeAnimN__8MuObjectFiUlbb(void* p, int a, int b, int c, int d);
void dispCode__20muWifiFriendListTaskFv(void* self);
void setFriendCodeTextColor__20muWifiFriendListTaskFi(void* self, int v);
void setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(void* self, int v);
void printIndex__5MuMsgFUlUlPv(void* msg, unsigned long a, unsigned long b, void* c);
void printf__5MuMsgFUlPCce(void* msg, unsigned long idx, const char* fmt, ...);
}

extern char lbl_14_data_568[];

class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void target(void* a, void* b);
};

extern "C" void initToFriendCode__20muWifiFriendListTaskFP20muWifiFriendListTask(void* self) {
    char* s = (char*)self;
    setBaseState__20muWifiFriendListTaskFi(self, 5);
    prepareFriendCodeTextBox__20muWifiFriendListTaskFi(self, 0);
    changeAnimN__8MuObjectFiUlbb(*(void**)(s + 0xb0), 0, 1, 1, 0);
    {
        VObj* o = *(VObj**)(s + 0x204);
        o->target(*(void**)((char*)o + 0xe4), *(void**)(s + 0x1e4));
    }
    printIndex__5MuMsgFUlUlPv(*(void**)(s + 0x24cc), 0x17, 0x13, 0);
    *(unsigned char*)(s + 0x2500) = 0;
    dispCode__20muWifiFriendListTaskFv(self);
    setFriendCodeTextColor__20muWifiFriendListTaskFi(self, 1);
    printf__5MuMsgFUlPCce(*(void**)(s + 0x24cc), 0x1b, lbl_14_data_568);
    setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(self, 0);
}
}

int muWifiFriendListTask::mainToFriendCode(muWifiFriendListTask* task) {
    if (task->m_baseState != 5) {
        return 0x12;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initFriendCode(muWifiFriendListTask* task) { }

// TODO: clean up, give variables real names
namespace jj_75D8 {

extern "C" {
void initRepeatCounter__16muMenuControllerFi(void*, u32);
void setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(void*, int);
void setFriendCodeCursorCate__20muWifiFriendListTaskFi(void*, int);
void dispCode__20muWifiFriendListTaskFv(void*);
void* getWifiIf__20muWifiFriendListTaskFv();
int fn_800D1F04(void*, unsigned long long, unsigned char*, unsigned char*);
}

struct Vec2 {
    float x, y;
    Vec2() {}
    Vec2(const Vec2& v) { x = v.x; y = v.y; }
};
struct PadStatus {
    u32 words[6];
    Vec2 vectors[3];
    unsigned char bytes[9];
    int last;
};
struct Input {
    PadStatus status;
    Input(const PadStatus& v) : status(v) {}
};
static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    return status;
}
extern "C" int mainFriendCode__20muWifiFriendListTaskFP20muWifiFriendListTask(char* self) {
    int flags = *(int*)(self + 0x218);
    Input input(*(PadStatus*)&getSysPad());
    int digit = *(int*)(self + 0x24FC);
    int state = *(int*)(self + 0x24F8);
    switch (state) {
    case 0:
        if (flags & 2) {
            if (++digit >= 10) digit = 0;
            if (digit == 9) initRepeatCounter__16muMenuControllerFi(self + 0x208, 2);
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(self, digit);
        }
        if (flags & 1) {
            if (--digit < 0) digit = 9;
            if (digit == 0) initRepeatCounter__16muMenuControllerFi(self + 0x208, 1);
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            setFriendCodeNumCursorPos__20muWifiFriendListTaskFi(self, digit);
        }
        if ((flags & 4) && state != 1) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            state = 1;
            setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, 1);
        }
        if ((input.status.words[3] & 0x100) || (input.status.words[3] & 0x1000)) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            u32 pos = strlen(self + 0x2500);
            pos = pos < 11 ? pos : 11;
            self[0x2500 + pos] = digit + '0';
            self[0x2501 + pos] = 0;
            dispCode__20muWifiFriendListTaskFv(self);
            if (pos >= 11) {
                state = 2;
                setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, 2);
            }
        }
        break;
    case 1:
        if ((flags & 8) && state != 0) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            state = 0;
            setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, 0);
        }
        if ((flags & 4) && strlen(self + 0x2500) >= 12) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            state = 2;
            setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, 2);
        }
        break;
    case 2:
        if (flags & 8) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            state = 1;
            setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, 1);
        }
        if ((input.status.words[3] & 0x100) || (input.status.words[3] & 0x1000)) {
            unsigned char a, b;
            int result;
            if (*(unsigned char*)(self + 0x40) == 0) {
                unsigned long long number = 0;
                for (int i = 0; i < 12 && (signed char)self[0x2500 + i] != 0; i++)
                    number = number * 10 + ((signed char)self[0x2500 + i] - '0');
                result = fn_800D1F04(getWifiIf__20muWifiFriendListTaskFv(), number, &a, &b);
            } else {
                result = 1;
                a = 0;
                b = 0;
            }
            if (result == 0 || a != 0 || b != 0) {
                if (result == 0) *(int*)(self + 0x2AC4) = 0;
                else if (a != 0) *(int*)(self + 0x2AC4) = 1;
                else *(int*)(self + 0x2AC4) = 2;
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
                return 0x13;
            }
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            return 0x15;
        }
        break;
    }
    int erase = 0;
    if (((input.status.words[5] & 0x100) || (input.status.words[5] & 0x1000)) && state == 1)
        erase = 1;
    if (input.status.words[5] & 0x200) erase = 1;
    if (erase) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        int len = strlen(self + 0x2500);
        if (len == 0) return 0x14;
        (self + len)[0x24FF] = 0;
        dispCode__20muWifiFriendListTaskFv(self);
        if (state == 2) state = 1;
        setFriendCodeCursorCate__20muWifiFriendListTaskFi(self, state);
    }
    return *(int*)(self + 0x24C4);
}
}

void muWifiFriendListTask::initFriendCodeError(muWifiFriendListTask* task) {
    static const int msgIds[3] = {0x1E, 0x1F, 0x20};
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), msgIds[task->m_codeError], task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainFriendCodeError(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        return 0x12;
    }
    return task->m_stepResult;
}

// MATCH-ONLY: the callee bodies stay calls here.
#pragma dont_inline on
void muWifiFriendListTask::initFromFriendCode(muWifiFriendListTask* task) {
    task->setBaseState(7);
    task->m_objB0->changeAnimN(3, 1, true, false);
    task->dispNumFriend();
    if (task->m_numFriends >= 0x40) {
        task->setGlobalCursorPos(0);
    }
}
#pragma dont_inline reset

// TODO: clean up, give variables real names
namespace jj_7CB4 {
extern "C" void* getWifiIf__20muWifiFriendListTaskFv();
extern "C" void close__19MuSelctChrNameEntryFv(void*);
extern "C" int isSaveFriendInfoDone__10NtMatchingFv(int);
extern int lbl_805A0434;

class Obj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v14(int);
    virtual void v15(int);
};

extern "C" int mainFromFriendCode__20muWifiFriendListTaskFP20muWifiFriendListTask(void* self) {
    unsigned char* p = (unsigned char*)self;
    int r;
    if (p[0x40] == 0) {
        getWifiIf__20muWifiFriendListTaskFv();
        r = isSaveFriendInfoDone__10NtMatchingFv(lbl_805A0434);
    } else {
        r = 1;
    }
    if (r != 0 && *(int*)(p + 0x2b0) != 7) {
        Obj* o = *(Obj**)(p + 0x204);
        o->v15(*(int*)(p + 0x1e4));
        if (*(int*)(p + 0x2570) != 0) {
            close__19MuSelctChrNameEntryFv(p + 0x2570);
        }
        Obj* n = *(Obj**)(p + 0x1fc);
        int c;
        while ((c = *(int*)((char*)n + 0xe4)) != 0) {
            if (c != 0) {
                n->v14(c - 1);
            }
        }
        return 2;
    }
    return *(int*)(p + 0x24c4);
}
}

void muWifiFriendListTask::initFriendCodeToFriendName(muWifiFriendListTask* task) {
    task->prepareFriendCodeTextBox(1);
    task->m_objB0->changeAnimN(1, 1, true, false);
    task->initNameEntry(0);
    task->m_nameEntry.open(NULL, NULL, 5);
    task->setFriendCodeTextColor(0);
    task->dispCode();
    task->m_msg->printIndex(0x17, 0x14, NULL);
}

int muWifiFriendListTask::mainFriendCodeToFriendName(muWifiFriendListTask* task) {
    if (task->m_objB0->isNodeAnimFinished()) {
        return 0x16;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initFriendName(muWifiFriendListTask* task) {
    MuObject* obj = task->m_objB4;
    obj->setFrameVisible(1.0f);
    obj->setFrameNode((float)task->m_nameEntry.m_caret);
}

// TODO: clean up, give variables real names
namespace jj_7EC4 {

extern f32 lbl_14_rodata_4D0;
extern f64 lbl_14_rodata_4C8;

extern "C" {
s32 main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(void* self, gfPadStatus* pad, char* text, s32 a, s32 b);
void addFriendList__20muWifiFriendListTaskFUxPCciUcUcPCci(void* self, s64 v, char* text, s32 a, s32 b, s32 c, char* d, s32 e);
void sortFriendList__20muWifiFriendListTaskFv(void* self);
void setFriendListScrollPosDirect__20muWifiFriendListTaskFf(void* self, f32 x);
void setFriendListCursorPos__20muWifiFriendListTaskFi(void* self, u32 v);
void redrawFriendList__20muWifiFriendListTaskFv(void* self);
}

struct Node {
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12(s32 n);
    virtual void f13();
    virtual void f14(s32 n);
    char _04[0xE0];
    s32 m_count;
};

struct Self {
    char _000[0x0B4];
    MuObject* m_obj;
    char _0B8[0x1FC - 0x0B8];
    Node* m_node;
    char _200[0x210 - 0x200];
    u32 m_210;
    u32 m_214;
    u32 m_218;
    char _21C[0x24C0 - 0x21C];
    s32 m_count;
    s32 m_state;
    char _24C8[0x24E4 - 0x24C8];
    s32 m_saved;
    char _24E8[0x2500 - 0x24E8];
    char m_digits[0x70];
    char m_sub[0x84];
    s32 m_25F4;
};

inline s32 runInput(Self* self, gfPadStatus pad, char* text, gfPadStatus& tmp) {
    tmp.m_buttonsCurrentFrame = pad.m_buttonsCurrentFrame;
    tmp.m_buttonsCurrentFrame2 = pad.m_buttonsCurrentFrame2;
    tmp.m_buttonsHeld = pad.m_buttonsHeld;
    tmp.m_buttonsPressedThisFrame = pad.m_buttonsPressedThisFrame;
    tmp.m_buttonsReleasedThisFrame = pad.m_buttonsReleasedThisFrame;
    tmp.m_buttonsPressedThisFrame2 = pad.m_buttonsPressedThisFrame2;
    tmp._0x18 = pad._0x18;
    tmp._0x1c = pad._0x1c;
    tmp._0x20 = pad._0x20;
    tmp._0x24 = pad._0x24;
    tmp._0x28 = pad._0x28;
    tmp._0x2c = pad._0x2c;
    tmp.m_stickX = pad.m_stickX;
    tmp.m_stickY = pad.m_stickY;
    tmp.m_subStickX = pad.m_subStickX;
    tmp.m_subStickY = pad.m_subStickY;
    tmp.m_lTriggerAnalog = pad.m_lTriggerAnalog;
    tmp.m_rTriggerAnalog = pad.m_rTriggerAnalog;
    tmp._0x36 = pad._0x36;
    tmp._0x37 = pad._0x37;
    tmp.m_error = pad.m_error;
    tmp.m_controllerType = pad.m_controllerType;
    tmp.m_buttonsCurrentFrame2.bits = self->m_210;
    tmp.m_buttonsPressedThisFrame.bits = self->m_214;
    tmp.m_buttonsPressedThisFrame2.bits = self->m_218;
    return main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(self->m_sub, &tmp, text, 1, 1);
}

inline s32 fetchInput(Self* self, char* text, gfPadStatus& tmp) {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    return runInput(self, pad, text, tmp);
}

extern "C" s32 mainFriendName__20muWifiFriendListTaskFP20muWifiFriendListTask(Self* self) {
    s32 result = self->m_state;
    char flag = 0;
    char text[0x1C];
    gfPadStatus tmp;
    s32 r = fetchInput(self, text, tmp);
    switch (r) {
    case 0: {
        s64 v = 0;
        s32 i = 0;
        while (i < 0xC && self->m_digits[i] != 0) {
            v = v * 10 + (self->m_digits[i] - 0x30);
            i++;
        }
        addFriendList__20muWifiFriendListTaskFUxPCciUcUcPCci(self, v, text, 0, 0, 0, &flag, 0);
        sortFriendList__20muWifiFriendListTaskFv(self);
        s32 n = self->m_count - 3;
        if (n < 0) {
            n = 0;
        }
        self->m_saved = n;
        setFriendListScrollPosDirect__20muWifiFriendListTaskFf(self, (f32)n);
        setFriendListCursorPos__20muWifiFriendListTaskFi(self, (u32)(self->m_count - n - 1));
        redrawFriendList__20muWifiFriendListTaskFv(self);
        result = 0x14;
        break;
    }
    case 1:
        result = 0x17;
        break;
    case 2:
        self->m_obj->setFrameNode((f32)self->m_25F4);
        break;
    case 0x7fffffff:
        break;
    default:
        break;
    }
    if (result != self->m_state) {
        self->m_obj->setFrameVisible(lbl_14_rodata_4D0);
        Node* node = self->m_node;
        while (node->m_count != 0) {
            if (node->m_count != 0) {
                node->f12(node->m_count - 1);
            }
        }
    }
    return result;
}
}

void muWifiFriendListTask::initFriendNameToFriendCode(muWifiFriendListTask* task) {
    task->m_objB0->changeAnimN(2, 1, true, false);
    task->setFriendCodeTextColor(1);
    task->dispCode();
}

// TODO: clean up, give variables real names
namespace jj_8238 {
extern "C" {
int isNodeAnimFinished__8MuObjectFv(void*);
void close__19MuSelctChrNameEntryFv(void*);
void prepareFriendCodeTextBox__20muWifiFriendListTaskFi(void*, int);
void printIndex__5MuMsgFUlUlPv(void*, unsigned long, unsigned long, void*);
int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
}

class Scene {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void remove(int);

    char pad[0xE0];
    int count;
};

struct Menu {
    char pad0[0xB0];
    void* resource;
    char pad1[0x1FC - 0xB4];
    Scene* scene;
    char pad2[0x24C4 - 0x200];
    int ret;
    char pad3[4];
    void* msg;
    char pad4[0x2570 - 0x24D0];
    int state;
};

extern "C" int mainFriendNameToFriendCode__20muWifiFriendListTaskFP20muWifiFriendListTask(Menu* self) {
    if (isNodeAnimFinished__8MuObjectFv(self->resource)) {
        if (self->state != 0) {
            close__19MuSelctChrNameEntryFv(&self->state);
        }
        Scene* scene = self->scene;
        int n;
        while (n = scene->count) {
            if (n == 0)
                continue;
            scene->remove(n - 1);
        }
        prepareFriendCodeTextBox__20muWifiFriendListTaskFi(self, 0);
        printIndex__5MuMsgFUlUlPv(self->msg, 0x17, 0x13, 0);
        changeAnimN__8MuObjectFiUlbb(self->resource, 1, 1, 0, 0);
        return 0x12;
    }
    return self->ret;
}
}

static inline void printApeal(muWifiFriendListTask* task, int index, const char* text) {
    char buf[0x54];
    if (msTagProcessor::strlenUtf8(text, 0x7FFF) > 10) {
        buf[0] = '\0';
        Message::appendSubstr(buf, text, 0, 10);
        int len = strlen(buf);
        char* end = buf;
        end += len;
        *end = '\n';
        strcpy(end + 1, &text[len]);
    } else {
        strcpy(buf, text);
    }
    task->m_msg->printf(index + 0x26, buf);
}

static inline void updateNameEntryCaret(muWifiFriendListTask* task) {
    bool isApeal = task->m_profileCate == 1 ? true : false;
    float frame = task->m_nameEntry.m_caret;
    if (isApeal) {
        frame += 20.0f;
    }
    task->m_objB4->setFrameNode(frame);
}

// MATCH-ONLY: the callers do not inline it.
#pragma auto_inline off
void muWifiFriendListTask::iconListWndScrollMain() {
    float diff = m_iconScroll - m_iconScrollPos;
    if (0.0f != diff) {
        if (__fabsf(diff) >= 0.01f) {
            m_iconScrollPos += diff / 5.0f;
        } else {
            m_iconScrollPos = m_iconScroll;
        }
        dispIconList(m_iconScrollPos);
        dispIconListCursor(m_iconCursorX, m_iconCursorY);
    }
}
#pragma auto_inline reset

#pragma dont_inline on
void muWifiFriendListTask::dispIconList(float pos) {
    int count = m_iconCount;
    nw4r::g3d::ScnMdlExpand* group = m_groups[14];
    for (int i = 0; i < 42; i++) {
        group->Remove(m_objs[36 + i]->m_sceneModel);
    }
    int rows = 6;
    float rest = fmod(pos, 1.0);
    if (0.0f != rest) {
        rows = 7;
    }
    MuObject* base = m_obj184;
    int no = 0;
    int icon = (int)pos * 6;
    for (int row = 0; row < rows && icon < count; row++) {
        for (int i = 0; i < 6; i++) {
            char name[8];
            sprintf(name, "pos%02d", no);
            if (icon < count) {
                pasteIconListTex(no + 36, &m_icons[icon]);
                group->PushBack(m_objs[no + 36]->m_sceneModel, name);
            }
            Vec3f trans;
            base->getPos(&trans, name);
            trans.m_y = 2.6f + 6.4f * (-row + rest);
            base->setPos(&trans, name);
            icon++;
            no++;
        }
    }
    int numRows = (m_iconCount + 5) / 6;
    if (numRows > 6) {
        MuObject* bar = m_objD4;
        Vec3f trans;
        bar->getPos(&trans, "downN");
        float rate = 6.0f / numRows;
        trans.m_y = -2.0f + -32.0f * rate;
        bar->setPos(&trans, "downN");
        bar->getPos(&trans, "upN");
        float height = fabsf(-32.0f);
        trans.m_y = pos / (numRows - 6) * -(height - height * rate);
        bar->setPos(&trans, "upN");
    }
}
#pragma dont_inline reset

// TODO: clean up, give variables real names
namespace jj_8690 {
extern "C" {
extern char lbl_14_data_570[];
extern double fmod(float, double);
void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(void*, void*, char*);
void setFrameVisible__8MuObjectFf(void*, float);
int sprintf(char*, const char*, ...);
}

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void pushback(void*);
};

struct Model {
    char pad[0x10];
    void* model;
};

struct RoData {
    float pad0[4];
    float f10;
    float pad1[3];
    double d20;
    float pad2[5];
    float f3c;
};

extern const RoData lbl_14_rodata_4D8;

struct Menu {
    char pad0[0xD4];
    void* objectD4;
    char pad1[0x180 - 0xD8];
    Model* model180;
    char pad2[0x1F4 - 0x184];
    Scene* scene;
    char pad3[0x2A08 - 0x1F8];
    float frame2A08;
    char pad4[0x2A18 - 0x2A0C];
    unsigned char flag2A18;
};

extern "C" void dispIconListCursor__20muWifiFriendListTaskFii(Menu* self, char* str, int param) {
    const RoData* rodata = &lbl_14_rodata_4D8;
    Scene* scene = self->scene;
    Model* model = self->model180;

    scene->pushback(model->model);

    if (self->flag2A18 == 0) {
        float x = self->frame2A08;
        int frame = (int)x;
        int digits = 6;
        if ((float)fmod(x, rodata->d20) != rodata->f10) {
            digits = 7;
        }
        if (param >= frame && param < frame + digits) {
            char buf[8];
            sprintf(buf, lbl_14_data_570, str + (param - frame) * 6);
            PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(scene, model->model, buf);
        }
        setFrameVisible__8MuObjectFf(self->objectD4, rodata->f10);
    } else {
        setFrameVisible__8MuObjectFf(self->objectD4, rodata->f3c);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_878C {
extern "C" {
void setBaseState__20muWifiFriendListTaskFi(void* self, int a);
void setVisibleApealPanelHelp__20muWifiFriendListTaskFi(void* self, int value);
void dispCursor__20muWifiFriendListTaskFi(void* self, int a);
int getProfileCursorPosByCate__20muWifiFriendListTaskFiii(int mode, int value, int index);
void setProfileCursorPos__20muWifiFriendListTaskFi(void* self, int a);
char* getMyApeal__20muWifiFriendListTaskFPci(char* base, char* dst, int idx);
void appendSubstr__7MessageFPcPCcii(char* dst, char* src, int a, int b);
int strlenUtf8__14msTagProcessorFPCci(char* s, int n);
int changeAnimN__8MuObjectFiUlbb(void* p, int a, int b, int c, int d);
void printf__5MuMsgFUlPCce(void* msg, unsigned long index, const char* fmt, ...);
char* strcpy(char* dst, const char* src);
int strlen(const char* s);
}

struct VFace {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v13(int a, int b);
};

extern "C" void fn_14_878C(char* self) {
    char name[0x54];
    char buf[0x54];

    setBaseState__20muWifiFriendListTaskFi(self, 2);
    VFace* o = *(VFace**)(self + 0x204);
    char* t30 = *(char**)(self + 0xC4);
    o->v13(*(int*)((char*)o + 0xE4), *(int*)(t30 + 0x10));
    changeAnimN__8MuObjectFiUlbb(t30, 0, 3, 1, 0);

    for (int i = 0; i < 4; i++) {
        getMyApeal__20muWifiFriendListTaskFPci(self, name, i);
        if (strlenUtf8__14msTagProcessorFPCci(name, 0x7FFF) > 0xA) {
            buf[0] = 0;
            appendSubstr__7MessageFPcPCcii(buf, name, 0, 0xA);
            int len = strlen(buf);
            char* p = buf;
            p += len;
            *p = 0xA;
            strcpy(p + 1, name + len);
        } else {
            strcpy(buf, name);
        }
        printf__5MuMsgFUlPCce(*(void**)(self + 0x24CC), i + 0x26, buf);
    }

    setVisibleApealPanelHelp__20muWifiFriendListTaskFi(self, 1);
    VFace* o2 = *(VFace**)(self + 0x204);
    o2->v13(*(int*)((char*)o2 + 0xE4), *(int*)(self + 0x1E8));
    changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0xC0), 8, 0x10, 1, 0);
    changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0x8C), 0, 3, 1, 0);
    *(int*)(self + 0x2510) = 0;
    *(int*)(self + 0x2514) = 0;
    *(int*)(self + 0x2518) = 0;
    setProfileCursorPos__20muWifiFriendListTaskFi(self, getProfileCursorPosByCate__20muWifiFriendListTaskFiii(0, 0, 0));
    dispCursor__20muWifiFriendListTaskFi(self, 7);
}
}

int muWifiFriendListTask::mainToProfile(muWifiFriendListTask* task) {
    if (task->m_baseState != 2) {
        return 0x19;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initProfile(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainProfile(muWifiFriendListTask* task) {
    u32 trigger = task->m_controller.m_trigger;
    PadInput pad(*(PadData*)&getSysPad());
    // MATCH-ONLY: the category is loaded again for the compare below.
    int cate = *(volatile int*)&task->m_profileCate;
    int unk = task->m_unk2514;
    int apeal = task->m_profileApeal;
    switch (cate) {
    case 0:
        if ((trigger & 2) && unk <= 0) {
            unk = 1;
        }
        if ((trigger & 1) && unk > 0) {
            unk = 0;
        }
        if (trigger & 4) {
            cate = 1;
        }
        break;
    case 1:
        if ((trigger & 2) && (apeal == 0 || apeal == 2)) {
            apeal++;
        }
        if ((trigger & 1) && (apeal == 1 || apeal == 3)) {
            apeal--;
        }
        if (trigger & 8) {
            if (apeal <= 1) {
                cate = 0;
            }
            if (apeal > 1) {
                apeal -= 2;
            }
        }
        if (trigger & 4) {
            if (apeal >= 2) {
                cate = 2;
            } else {
                apeal += 2;
            }
        }
        break;
    case 2:
        if (trigger & 8) {
            cate = 1;
        }
        break;
    }
    if (task->m_profileCate != cate || task->m_unk2514 != unk || task->m_profileApeal != apeal) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
    }
    task->setProfileCursorPos(getProfileCursorPosByCate(cate, unk, apeal));
    task->m_profileCate = cate;
    task->m_unk2514 = unk;
    task->m_profileApeal = apeal;
    if ((pad.m_data.m_pressed & 0x100) || (pad.m_data.m_pressed & 0x1000)) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        if (cate == 0 && unk == 0) {
            return 0x1D;
        }
        return 0x1B;
    }
    if (pad.m_data.m_pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 0x1A;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initFromProfile(muWifiFriendListTask* task) {
    task->setBaseState(4);
    task->m_obj8C->changeAnimN(1, 3, true, false);
    task->m_objC4->changeAnimN(1, 3, true, false);
    task->m_group204->Remove(task->m_unk1E8);
    if (task->m_flag40 == 0) {
        task->flushMyProfile();
        u8* wifi = (u8*)getWifiIf();
        wifi[0xFCA] &= ~0x10;
        thSaveUserDataNow__10NtMatchingFv();
    }
}

// TODO: clean up, give variables real names
namespace jj_8D34 {
extern "C" {
extern char lbl_14_data_584[];
extern float lbl_14_rodata_518;
extern int lbl_805A0434;

void removeObj__20muWifiFriendListTaskFP8MuObject(void* self, int v);
void setVisibleApealPanelHelp__20muWifiFriendListTaskFi(void* self, int v);
void dispCursor__20muWifiFriendListTaskFi(void* self, int v);
void getWifiIf__20muWifiFriendListTaskFv();
void appendSubstr__7MessageFPcPCcii(char* out, char* src, int a, int b);
int strlenUtf8__14msTagProcessorFPCci(char* p, int n);
int isSaveFriendInfoDone__10NtMatchingFv(int x);
void printf__5MuMsgFUlPCce(void* msg, unsigned long idx, const char* fmt, ...);
unsigned long strlen(const char* s);
char* strcpy(char* d, const char* s);
}

class MuObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual float s6();
};

extern "C" int mainFromProfile__20muWifiFriendListTaskFP20muWifiFriendListTask(char* self) {
    char buf[0x60];
    char* d;
    int flag;

    if (*(unsigned char*)(self + 0x40) == 0) {
        getWifiIf__20muWifiFriendListTaskFv();
        flag = isSaveFriendInfoDone__10NtMatchingFv(lbl_805A0434);
    } else {
        flag = 1;
    }

    MuObj* obj = *(MuObj**)(*(char**)(*(char**)(self + 0x4c) + 0x14) + 0xc);
    float f = obj->s6();

    if (f >= lbl_14_rodata_518) {
        d = lbl_14_data_584;
        int i = 0;
        do {
            if (strlenUtf8__14msTagProcessorFPCci(d, 0x7fff) > 10) {
                buf[0] = 0;
                appendSubstr__7MessageFPcPCcii(buf, d, 0, 10);
                int len = (int)strlen(buf);
                buf[len] = 10;
                strcpy(buf + len + 1, d + len);
            } else {
                strcpy(buf, d);
            }
            printf__5MuMsgFUlPCce(*(void**)(self + 0x24cc), i + 0x26, buf);
            i++;
        } while (i < 4);
        setVisibleApealPanelHelp__20muWifiFriendListTaskFi(self, 0);
    }

    if (flag != 0 && *(int*)(self + 0x2b0) != 4) {
        removeObj__20muWifiFriendListTaskFP8MuObject(self, *(int*)(self + 0xc4));
        dispCursor__20muWifiFriendListTaskFi(self, 0);
        return 2;
    }
    return *(int*)(self + 0x24c4);
}
}

void muWifiFriendListTask::initToProfileName(muWifiFriendListTask* task) {
    static const u8 modes[7] = {0, 1, 2, 3, 4, 5, 6};
    task->initNameEntry(modes[getProfileCursorPosByCate(task->m_profileCate, task->m_unk2514, task->m_profileApeal)]);
    char text[0x54];
    char* buf;
    int maxLen;
    switch (task->m_profileCate) {
    case 0:
        task->getMyName(text);
        buf = NULL;
        maxLen = 0;
        break;
    case 1:
        task->getMyApeal(text, task->m_profileApeal);
        buf = task->m_profileText;
        maxLen = 20;
        break;
    case 2:
        task->getMyComment(text);
        buf = task->m_profileText;
        maxLen = 20;
        break;
    }
    task->m_nameEntry.open(text, buf, maxLen);
    if (task->m_profileCate != 0) {
        updateNameEntryCaret(task);
    }
    MuObject* obj = task->m_objC0;
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    obj->changeAnimN(7, 0x10, true, false);
}

int muWifiFriendListTask::mainToProfileName(muWifiFriendListTask* task) {
    if (task->m_objC0->isNodeAnimFinished()) {
        return 0x1C;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initProfileName(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainProfileName(muWifiFriendListTask* task) {
    int step = task->m_stepResult;
    bool isDecided = false;
    char text[0x54];
    PadInput pad(*(PadData*)&getSysPad());
    pad.m_data.m_buttons[1] = task->m_controller.m_held;
    pad.m_data.m_pressed = task->m_controller.m_pressed;
    pad.m_data.m_buttons2[1] = task->m_controller.m_trigger;
    switch (task->m_nameEntry.main((gfPadStatus*)&pad, text, true, true)) {
    case MuSelctChrNameEntry::Result_Decided:
        isDecided = true;
        step = 0x19;
        break;
    case MuSelctChrNameEntry::Result_Cancelled:
        step = 0x19;
        break;
    case MuSelctChrNameEntry::Result_Editing:
        if (task->m_profileCate != 0) {
            updateNameEntryCaret(task);
            if (task->m_profileCate == 1) {
                printApeal(task, task->m_profileApeal, task->m_profileText);
            }
        }
        break;
    case 0x7FFFFFFF:
        break;
    }
    if (step != task->m_stepResult) {
        if (isDecided) {
            switch (task->m_profileCate) {
            case 0:
                task->setMyName(text);
                break;
            case 1:
                task->setMyApeal(text, task->m_profileApeal);
                break;
            case 2:
                task->setMyComment(text);
                break;
            }
        }
        switch (task->m_profileCate) {
        case 0:
        case 2:
            dispMyPanel__20muWifiFriendListTaskFv(task);
            break;
        case 1: {
            char apeal[0x54];
            task->getMyApeal(apeal, task->m_profileApeal);
            printApeal(task, task->m_profileApeal, apeal);
            break;
        }
        }
        task->m_nameEntry.close();
        task->m_msg->printf(0x2B, "");
        MuObject* obj = task->m_objC0;
        obj->setFrameNode(0.0f);
        obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        obj->changeAnimN(8, 0x10, true, false);
        task->m_groups[16]->Remove(task->m_objB4->m_sceneModel);
    }
    return step;
}

// TODO: clean up, give variables real names
namespace jj_9484 {
extern "C" void dispIconList__20muWifiFriendListTaskFf(void*, unsigned int, float, float);
extern "C" void dispIconListCursor__20muWifiFriendListTaskFii(void*, int, int);
extern "C" int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void call(void*, int);
    char pad[0xE4 - 4];
    void* arg;
};

extern "C" void initAppearIconWnd__20muWifiFriendListTaskFP20muWifiFriendListTask(char* self) {
    Object* obj = *(Object**)(self + 0x204);
    obj->call(obj->arg, *(int*)(self + 0x1EC));
    int v = *(int*)(self + 0x2A0C);
    float f = (float)v;
    *(int*)(self + 0x2A0C) = v;
    *(float*)(self + 0x2A08) = f;
    dispIconList__20muWifiFriendListTaskFf(self, (unsigned int)v ^ 0x80000000u, (float)v, f);
    dispIconListCursor__20muWifiFriendListTaskFii(self, *(int*)(self + 0x2A10), *(int*)(self + 0x2A14));
    changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0xC8), 0, 1, 1, 0);
    changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0xC0), 7, 0x10, 1, 0);
}
}

int muWifiFriendListTask::mainAppearIconWnd(muWifiFriendListTask* task) {
    if (task->m_objC8->isNodeAnimFinished()) {
        return 0x1E;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initSelectIcon(muWifiFriendListTask* task) { }

static inline int getIconCursorX(muWifiFriendListTask* task) {
    int x = task->m_iconCursorX;
    return x;
}
int muWifiFriendListTask::mainSelectIcon(muWifiFriendListTask* task) {
    int rows;
    u32 trigger;
    u32 pressed;
    u32 subRepeat;
    int x;
    int y;
    int scroll;
    PadInput pad(*(PadData*)&getSysPad());
    scroll = task->m_iconScroll;
    x = getIconCursorX(task);
    trigger = task->m_controller.m_trigger;
    pressed = task->m_controller.m_pressed;
    subRepeat = task->m_controller.m_subRepeat;
    y = task->m_iconCursorY;
    rows = (task->m_iconCount + 5) / 6;
    int lastColumns = task->m_iconCount % 6;
    if (lastColumns <= 0) {
        lastColumns = 6;
    }
    bool hasScroll = rows > 6;
    if (hasScroll) {
        if (subRepeat & 8) {
            scroll -= 6;
            if (scroll < 0) {
                scroll = 0;
            }
            if (task->m_iconScroll != scroll) {
                g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
            }
        }
        if (subRepeat & 4) {
            int old = scroll;
            scroll += 6;
            if (scroll > rows - 6) {
                scroll = rows - 6;
            }
            if (old != scroll) {
                g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
            }
        }
        int diff = scroll - task->m_iconScroll;
        if (diff != 0) {
            y += diff;
            if (y >= rows - 1 && x >= lastColumns) {
                x = lastColumns - 1;
            }
        }
    }
    if (task->m_isIconScrollBar) {
        int old = scroll;
        if (scroll > 0) {
            if (trigger & 8) {
                scroll -= 6;
                if (scroll < 0) {
                    scroll = 0;
                }
            }
        } else if (pressed & 8) {
            scroll = rows - 6;
        }
        if (scroll < rows - 6) {
            if (trigger & 4) {
                scroll += 6;
                if (scroll >= rows - 6) {
                    scroll = rows - 6;
                }
            }
        } else if (pressed & 4) {
            scroll = 0;
        }
        if (old != scroll) {
            g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
        }
        int diff = scroll - old;
        if (diff != 0) {
            y += diff;
            if (y >= rows - 1 && x >= lastColumns) {
                x = lastColumns - 1;
            }
        }
        if (trigger & 2) {
            x = 0;
            task->m_isIconScrollBar = false;
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
        if (trigger & 1) {
            int columns = 6;
            if (y >= rows - 1) {
                columns = lastColumns;
            }
            x = columns - 1;
            task->m_isIconScrollBar = false;
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
    } else {
        if (trigger & 8) {
            if (--y < 0) {
                y = rows - 1;
            }
            if (y <= 0) {
                task->m_controller.initRepeatCounter(8);
            }
            if (y >= rows - 1 && x >= lastColumns) {
                x = lastColumns - 1;
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
        if (trigger & 4) {
            if (++y >= rows) {
                y = 0;
            }
            if (y >= rows - 1) {
                task->m_controller.initRepeatCounter(4);
                if (x >= lastColumns) {
                    x = lastColumns - 1;
                }
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
        if (y < scroll) {
            scroll = y;
        } else if (y >= scroll + 6) {
            scroll = y - 5;
        }
        if (trigger & 2) {
            int columns = y >= rows - 1 ? lastColumns : 6;
            if (++x >= columns) {
                if (hasScroll) {
                    task->m_isIconScrollBar = true;
                } else {
                    x = 0;
                }
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            if (x >= columns - 1) {
                task->m_controller.initRepeatCounter(2);
            }
        }
        if (trigger & 1) {
            if (--x < 0) {
                if (hasScroll) {
                    task->m_isIconScrollBar = true;
                } else {
                    int columns = 6;
                    if (y >= rows - 1) {
                        columns = lastColumns;
                    }
                    x = columns - 1;
                }
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            if (x <= 0) {
                task->m_controller.initRepeatCounter(1);
            }
        }
    }
    if (scroll != task->m_iconScroll) {
        task->m_iconScroll = scroll;
    }
    if (x != task->m_iconCursorX || y != task->m_iconCursorY) {
        task->dispIconListCursor(x, y);
        task->m_iconCursorX = x;
        task->m_iconCursorY = y;
    }
    if (((pad.m_data.m_pressed & 0x100) || (pad.m_data.m_pressed & 0x1000)) && !task->m_isIconScrollBar) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        task->setMyIconList(&task->m_icons[x + y * 6]);
        dispMyPanel__20muWifiFriendListTaskFv(task);
        return 0x1F;
    }
    if (pad.m_data.m_pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 0x1F;
    }
    return task->m_stepResult;
}

void muWifiFriendListTask::initLeaveIconWnd(muWifiFriendListTask* task) {
    task->m_objC8->changeAnimN(1, 1, true, false);
}

int muWifiFriendListTask::mainLeaveIconWnd(muWifiFriendListTask* task) {
    if (task->m_objC8->isNodeAnimFinished()) {
        task->m_group204->Remove(task->m_unk1EC);
        task->m_objC0->changeAnimN(8, 0x10, true, false);
        return 0x19;
    }
    return task->m_stepResult;
}
