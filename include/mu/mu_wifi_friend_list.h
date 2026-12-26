#pragma once

#include <StaticAssert.h>
#include <gf/gf_mii.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <nt/nt_match.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <string.h>
#include <types.h>

// The friend list of the Wi-Fi menu (module sora_menu_friend_list). The names of the functions come from the map of the
// module; the names of the fields follow how the functions use them.

class muWifiInterfaceTask;
extern NtMatching* lbl_805A0434;

// What the menu gives the task when it opens the friend list.
struct muWifiFriendListParam {
    int m_mode;                             // 0x00 muWifiFriendListTask::Mode
    nw4r::g3d::ResFile* m_resFile;          // 0x04 the models of the friend list
    nw4r::g3d::ResFile* m_noticeResFile;    // 0x08 the models of the notice windows
    nw4r::g3d::ResFile* m_waitResFile;      // 0x0C the model of the "please wait" mark
    nw4r::g3d::ResFile* m_nameResFile;      // 0x10 the models of the name entry
    void* m_msgData;                        // 0x14 the texts of the friend list
    void* m_errorMsgData;                   // 0x18 the texts of the errors of the network
    nw4r::g3d::ScnMdlExpand* m_parent;      // 0x1C the group that the friend list is attached to
    void* m_miiData;                        // 0x20 the data that gfMii needs
    u8* m_iconData;                         // 0x24 the relocatable file with the table of the icons, and its size
    u32 m_iconDataSize;                     // 0x28
    int m_padNo;                            // 0x2C the pad of the player that opened the menu
};

class muWifiFriendListTask : public gfTask {
public:
    enum {
        NumFriends = 0x40,
        NumPanels = 4,          // three friends are visible, a fourth one while the list moves
        NumVisibleFriends = 3,
        IconColumns = 6,
        NumVisibleIconRows = 6,
        NumIconObjs = 42,
        IconMii = 0xFF,         // the icon is a Mii and not a picture
    };

    // Which game the friend list was opened for.
    enum Mode {
        Mode_FriendList = 0,
        Mode_Melee = 1,
        Mode_Battle100 = 2,
        Mode_Homerun = 3,
        Mode_BossBattle = 4,
    };

    // The models of the task (m_objs).
    enum ObjNo {
        Obj_Root = 0,
        Obj_Base = 1,
        Obj_List = 2,
        Obj_Panel = 3,
        Obj_PanelIcon = 7,
        Obj_PanelSignal = 11,
        Obj_ScrollBarBack = 15,
        Obj_ScrollBar = 16,
        Obj_MyPanel = 17,
        Obj_MyIcon = 18,
        Obj_Cursor = 19,
        Obj_FriendMenuCursor = 20,
        Obj_FriendMenu = 21,
        Obj_FriendMenuPanel = 22,
        Obj_Card = 23,
        Obj_CardIcon = 24,
        Obj_NumFriend = 25,
        Obj_FriendCode = 26,
        Obj_NameLine = 27,
        Obj_CodeKeys = 28,
        Obj_CodeDone = 29,
        Obj_ProfileCursor = 30,
        Obj_Profile = 31,
        Obj_IconWnd = 32,
        Obj_IconList = 33,
        Obj_IconScrollBar = 35,
        Obj_Icon = 36,
        Obj_IconCursor = 78,
        Obj_IconPos = 79,
        Obj_NamePad = 80,
        Obj_IconListBack = 81,
        Obj_Wait = 82,
        Obj_NameBase = 83,
        Obj_NameKeys = 84,
        Obj_NameCursor = 89,
        Obj_NameCaret = 90,
        NumObjs = 93,
    };

    // The groups of models (m_groups).
    enum GroupNo {
        Group_Base = 0,
        Group_List = 1,
        Group_Panel = 2,
        Group_ScrollBar = 6,
        Group_MyPanel = 7,
        Group_FriendMenu = 8,
        Group_Card = 9,
        Group_FriendCode = 10,
        Group_Profile = 11,
        Group_IconWnd = 12,
        Group_IconList = 13,
        Group_Icons = 14,
        Group_IconScrollBar = 15,
        Group_NameText = 16,
        Group_Notice = 17,
        NumGroups = 18,
    };

    // The places of the cursor (sCursorPos).
    enum CursorPos {
        Cursor_MyProfile = 0,
        Cursor_AddFriend = 1,
        Cursor_FirstFriend = 2,
        Cursor_FriendList = 6,
        Cursor_None = 7,
        NumCursorPos = 8,
    };

    // The steps of the task (sSteps).
    enum Step {
        Step_Appear = 0x00,
        Step_InitialError = 0x01,
        Step_TopMenu = 0x02,
        Step_ToFriendList = 0x03,
        Step_FriendList = 0x04,
        Step_FromFriendList = 0x05,
        Step_ToFriendMenu = 0x06,
        Step_FriendMenu = 0x07,
        Step_FromFriendMenu = 0x08,
        Step_JoinGameConfirm = 0x09,
        Step_JoinGameClosed = 0x0A,
        Step_JoinGameMatching = 0x0B,
        Step_WaitJoinGamePermitted = 0x0C,
        Step_JoinGameError = 0x0D,
        Step_DeleteFriendConfirm = 0x0E,
        Step_DeleteFriendConfirm2 = 0x0F,
        Step_DeleteFriendDone = 0x10,
        Step_ToFriendCode = 0x11,
        Step_FriendCode = 0x12,
        Step_FriendCodeError = 0x13,
        Step_FromFriendCode = 0x14,
        Step_FriendCodeToFriendName = 0x15,
        Step_FriendName = 0x16,
        Step_FriendNameToFriendCode = 0x17,
        Step_ToProfile = 0x18,
        Step_Profile = 0x19,
        Step_FromProfile = 0x1A,
        Step_ToProfileName = 0x1B,
        Step_ProfileName = 0x1C,
        Step_AppearIconWnd = 0x1D,
        Step_SelectIcon = 0x1E,
        Step_LeaveIconWnd = 0x1F,
        Step_CreateGame = 0x20,
        Step_End = 0x21,
        NumSteps = 0x22,
    };

    struct StepFuncs {
        void (*m_init)(muWifiFriendListTask* task);
        int (*m_main)(muWifiFriendListTask* task);
    };

    // A model of the table that createObjResFile reads.
    struct ObjEntry {
        const char* m_name;
        u8 m_first;             // 0x4 the first and the last (not included) number in m_objs
        u8 m_end;               // 0x5
        u8 m_priority;          // 0x6
    };

    // A group of models of the table that initProc reads.
    struct GroupEntry {
        u8 m_first;             // 0x0 the first and the last (not included) number in m_groups
        u8 m_end;               // 0x1
        u8 m_objNo;             // 0x2 the first model in m_objs
        u8 m_maxChildren;       // 0x3
    };

    struct CursorEntry {
        u8 m_groupNo;
        const char* m_node;
        u8 m_frame;
    };

    // How the base panel moves to a state (setBaseState).
    struct BaseStateEntry {
        u8 m_anim[2];           // 0x0 the animation for the friend list and for the other modes
        u8 m_frame;             // 0x2
        u8 m_isPlayed;          // 0x3 the animation moves and is not only set
    };

    // HYPOTHESIS: what the menu shows for a status of a friend.
    struct StatusInfo {
        u8 m_msgNo;             // 0x0 the text
        u8 m_maxPlayers;        // 0x1 0 when the players are not shown
        u8 m_gameKind;          // 0x2 what is joined: 0..3 a waiting player, 4 and 5 a game that is open
    };

    // The name entries of the friend name and of the lines of the profile.
    struct NameEntrySetting {
        u8 m_groupNo;           // 0x0
        u8 m_allowEmpty;        // 0x1
        u8 m_lineObjNo;         // 0x2 0xFF for the common line
        u8 m_lineNode;          // 0x3
        u8 m_isMsgUsed;         // 0x4
        u8 m_msgNo;             // 0x5
    };

    struct Friend {
        u8 m_no;                // 0x00 the number of the friend in the user data
        u8 m_icon;              // 0x01
        int m_status;           // 0x04
        u8 m_roundTripTime;     // 0x08
        char m_name[0x15];      // 0x09
        char m_comment[0x51];   // 0x1E
        int m_entryPlayers;     // 0x70
        u64 m_code;             // 0x78
    };
    static_assert(sizeof(Friend) == 0x80, "Class is wrong size!");

    struct Profile {
        u64 m_userId;           // 0x000 the friend code of the player
        u8 m_icon;              // 0x008
        u64 m_miiId;            // 0x010
        char m_name[0x15];      // 0x018
        char m_apeal[4][0x51];  // 0x02D the short comments
        char m_comment[0x51];   // 0x171
    };
    static_assert(sizeof(Profile) == 0x1C8, "Class is wrong size!");

    // An icon that the player can choose.
    struct IconEntry {
        u8 m_icon;              // 0x0 IconMii for a Mii
        u16 m_miiNo;            // 0x2
    };

    u8 m_isOffline;                         // 0x40 HYPOTHESIS: never set; the task then does not use the network
    int m_result;                           // 0x44 what the menu does after the friend list
    MuObject* m_objs[NumObjs];              // 0x48
    nw4r::g3d::ScnMdlExpand* m_groups[NumGroups]; // 0x1BC
    nw4r::g3d::ScnMdlExpand* m_parent;      // 0x204
    muMenuController m_controller;          // 0x208
    int m_baseState;                        // 0x2B0
    Friend m_friends[NumFriends];           // 0x2B8
    u8 m_friendOrder[NumFriends];           // 0x22B8 the friends in the order of the list
    Profile m_profile;                      // 0x22F8
    int m_numFriends;                       // 0x24C0
    int m_step;                             // 0x24C4
    float m_scrollPos;                      // 0x24C8 the place that the list shows (moves to m_scrollTop)
    MuMsg* m_msg;                           // 0x24CC
    void* m_errorMsgData;                   // 0x24D0
    int m_globalCursorPos;                  // 0x24D4
    int m_friendListCursor;                 // 0x24D8 the panel that is selected
    int m_friendMenuCursor;                 // 0x24DC
    int m_isFriendListActive;               // 0x24E0
    int m_scrollTop;                        // 0x24E4 the first friend that is visible
    bool m_isOnScrollBar;                   // 0x24E8
    muNoticeWndTask* m_wnd;                 // 0x24EC
    nw4r::g3d::ResFile* m_resFile;          // 0x24F0
    int m_unk24F4;                          // 0x24F4 set to 0 when a game is joined
    int m_codeCursorCate;                   // 0x24F8 0 the digits, 1 delete, 2 done
    int m_codeDigit;                        // 0x24FC
    char m_code[0xD];                       // 0x2500 the friend code that is typed
    int m_profileCate;                      // 0x2510 0 the icon and the name, 1 the short comments, 2 the comment
    int m_profileColumn;                    // 0x2514 0 the icon, 1 the name
    int m_profileApeal;                     // 0x2518
    char m_entryText[0x54];                 // 0x251C the text of the profile that is typed
    MuSelctChrNameEntry m_nameEntry;        // 0x2570
    IconEntry m_iconList[0x100];            // 0x2604
    int m_numIcons;                         // 0x2A04
    float m_iconScrollPos;                  // 0x2A08
    int m_iconScrollTop;                    // 0x2A0C
    int m_iconColumn;                       // 0x2A10
    int m_iconRow;                          // 0x2A14
    bool m_isOnIconScrollBar;               // 0x2A18
    nw4r::g3d::ScnGroup* m_scnRoot;         // 0x2A1C the group of the notice windows
    int m_joinStatus;                       // 0x2A20 the status of the friend when the player chose to join
    bool m_isNetworkError;                  // 0x2A24
    int m_mode;                             // 0x2A28
    gfMii* m_mii;                           // 0x2A2C
    bool m_isBossBattleOpen;                // 0x2A30
    int m_msgId;                            // 0x2A34 the text of the next notice
    bool m_isErrorMsg;                      // 0x2A38 the text is one of m_errorMsgData
    u8 m_iconTexNo[0x80];                   // 0x2A39 the picture of each icon
    int m_unk2ABC;                          // 0x2ABC a value of the notice window that was answered
    int m_padNo;                            // 0x2AC0
    int m_codeError;                        // 0x2AC4

    static const ObjEntry sObjs[];
    static ObjEntry sBaseObj;
    static const GroupEntry sGroups[];
    static const ObjEntry sWaitObj;
    static const ObjEntry sNameObjs[];
    static const StatusInfo sStatusInfo[];
    static const StepFuncs sSteps[];
    static const CursorEntry sCursorPos[];
    static const NameEntrySetting sNameEntries[];

    muWifiFriendListTask();
    virtual void processDefault();
    virtual ~muWifiFriendListTask();

    static muWifiFriendListTask* create(void* param);
    void destroy();
    static muWifiInterfaceTask* getWifiIf();
    void initProc(muWifiFriendListParam* param);
    void makeFriendList();
    void addFriendList(u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment, int entryPlayers);
    // MATCH-ONLY: the attribute; initProc calls this function and MWCC would inline it.
    void requestCreateMiiTex() __attribute__((never_inline));
    void flushMyProfile();
    int makeIconList(IconEntry* list, int max, u8* data, u32 dataSize);
    void pasteIconListTex(int objNo, const IconEntry* icon);
    void setMyIconList(const IconEntry* icon);
    void getMyName(char* dst);
    void setMyName(const char* src);
    void getMyApeal(char* dst, int index);
    void setMyApeal(const char* src, int index);
    void getMyComment(char* dst);
    void setMyComment(const char* src);
    void updateFriendList();
    void sortFriendList();
    void sortFriendListFriendListMode();
    void deleteFriend(u8 index);
    void createObjResFile(const ObjEntry* entries, int count, nw4r::g3d::ResFile* resFile, int priority);
    void removeObj(MuObject* obj);
    void initMsg(void* msgData);
    void setFriendCodeTextColor(int isActive);
    void initDisp();
    void setVisibleApealPanelHelp(int visible);
    void initIconListWnd();
    void dispMyPanel();
    void dispFriendPanel(int panel, u8 index);
    void dispNumFriend();
    void dispCard();
    void dispNetworkError(int error, int errorCode);
    void redrawFriendList();
    void setFriendListScrollPosDirect(float pos);
    void setBaseState(int state);
    void baseMain();
    void friendListScrollMain();
    void dispCursor(int pos);
    void setGlobalCursorPos(int pos);
    void setFriendListCursorPos(int pos);
    void setFriendMenuCursorPos(int pos);
    void prepareFriendCodeTextBox(int mode);
    void setFriendCodeNumCursorPos(int digit);
    void setFriendCodeCursorCate(int cate);
    void dispCode();
    static int getProfileCursorPosByCate(int cate, int column, int apeal);
    void setProfileCursorPos(int pos);
    void initNameEntry(int kind);
    void setNameLineFrame(int caret, bool isApeal);
    void iconListWndScrollMain();
    void dispIconList(float pos);
    void dispIconListCursor(int column, int row);

    static void initStepAppear(muWifiFriendListTask* task);
    static int mainStepAppear(muWifiFriendListTask* task);
    static void initStepInitialError(muWifiFriendListTask* task);
    static int mainStepInitialError(muWifiFriendListTask* task);
    static void initStepTopMenu(muWifiFriendListTask* task);
    static int mainStepTopMenu(muWifiFriendListTask* task);
    static void initStepToFriendList(muWifiFriendListTask* task);
    static int mainStepToFriendList(muWifiFriendListTask* task);
    static void initFriendList(muWifiFriendListTask* task);
    static int mainFriendList(muWifiFriendListTask* task);
    static void initFromFriendList(muWifiFriendListTask* task);
    static int mainFromFriendList(muWifiFriendListTask* task);
    static void initToFriendMenu(muWifiFriendListTask* task);
    static int mainToFriendMenu(muWifiFriendListTask* task);
    static void initFriendMenu(muWifiFriendListTask* task);
    static int mainFriendMenu(muWifiFriendListTask* task);
    static void initFromFriendMenu(muWifiFriendListTask* task);
    static int mainFromFriendMenu(muWifiFriendListTask* task);
    static void initJoinGameConfirm(muWifiFriendListTask* task);
    static int mainJoinGameConfirm(muWifiFriendListTask* task);
    static void initJoinGameClosed(muWifiFriendListTask* task);
    static int mainJoinGameClosed(muWifiFriendListTask* task);
    static void initJoinGameMatching(muWifiFriendListTask* task);
    static int mainJoinGameMatching(muWifiFriendListTask* task);
    static void initWaitJoinGamePermitted(muWifiFriendListTask* task);
    static int mainWaitJoinGamePermitted(muWifiFriendListTask* task);
    static void initJoinGameError(muWifiFriendListTask* task);
    static int mainJoinGameError(muWifiFriendListTask* task);
    static void initDeleteFriendConfirm(muWifiFriendListTask* task);
    static int mainDeleteFriendConfirm(muWifiFriendListTask* task);
    static void initDeleteFriendDone(muWifiFriendListTask* task);
    static int mainDeleteFriendDone(muWifiFriendListTask* task);
    static void initCreateGame(muWifiFriendListTask* task);
    static int mainCreateGame(muWifiFriendListTask* task);
    static void initToFriendCode(muWifiFriendListTask* task);
    static int mainToFriendCode(muWifiFriendListTask* task);
    static void initFriendCode(muWifiFriendListTask* task);
    static int mainFriendCode(muWifiFriendListTask* task);
    static void initFriendCodeError(muWifiFriendListTask* task);
    static int mainFriendCodeError(muWifiFriendListTask* task);
    static void initFromFriendCode(muWifiFriendListTask* task);
    static int mainFromFriendCode(muWifiFriendListTask* task);
    static void initFriendCodeToFriendName(muWifiFriendListTask* task);
    static int mainFriendCodeToFriendName(muWifiFriendListTask* task);
    static void initFriendName(muWifiFriendListTask* task);
    static int mainFriendName(muWifiFriendListTask* task);
    static void initFriendNameToFriendCode(muWifiFriendListTask* task);
    static int mainFriendNameToFriendCode(muWifiFriendListTask* task);
    static void initToProfile(muWifiFriendListTask* task);
    static int mainToProfile(muWifiFriendListTask* task);
    static void initProfile(muWifiFriendListTask* task);
    static int mainProfile(muWifiFriendListTask* task);
    static void initFromProfile(muWifiFriendListTask* task);
    static int mainFromProfile(muWifiFriendListTask* task);
    static void initToProfileName(muWifiFriendListTask* task);
    static int mainToProfileName(muWifiFriendListTask* task);
    static void initProfileName(muWifiFriendListTask* task);
    static int mainProfileName(muWifiFriendListTask* task);
    static void initAppearIconWnd(muWifiFriendListTask* task);
    static int mainAppearIconWnd(muWifiFriendListTask* task);
    static void initSelectIcon(muWifiFriendListTask* task);
    static int mainSelectIcon(muWifiFriendListTask* task);
    static void initLeaveIconWnd(muWifiFriendListTask* task);
    static int mainLeaveIconWnd(muWifiFriendListTask* task);

    // The friend code that is typed.
    u64 getTypedCode() const {
        u64 code = 0;
        for (int i = 0; i < 12 && m_code[i] != '\0'; i++) {
            code = code * 10 + (m_code[i] - '0');
        }
        return code;
    }

    // The rows of icons that the list of the icons has.
    int getNumIconRows() const { return (m_numIcons + IconColumns - 1) / IconColumns; }

    // Shows the list of the icons at a row at once.
    void setIconScrollTopDirect(int top) {
        m_iconScrollTop = top;
        m_iconScrollPos = top;
        dispIconList(top);
    }

    // Lets the player type a name with the pad of the menu (the keys that repeat are the ones of m_controller).
    int editName(gfPadStatus* pad, char* text) {
        pad->m_buttonsCurrentFrame2.bits = m_controller.m_held;
        pad->m_buttonsPressedThisFrame.bits = m_controller.m_pressed;
        pad->m_buttonsPressedThisFrame2.bits = m_controller.m_trigger;
        return m_nameEntry.main(pad, text, true, true);
    }

    void setStep(int step) {
        m_step = step;
        if (sSteps[step].m_init != NULL) {
            sSteps[step].m_init(this);
        }
    }

    // The friend that the cursor of the list is on.
    u8 getSelectedFriendNo() const { return m_friendOrder[m_scrollTop + m_friendListCursor]; }
    const Friend& getSelectedFriend() const { return m_friends[getSelectedFriendNo()]; }

    // Writes what is known of a friend to the list.
    void setFriend(u8 index, u8 no, u64 code, const char* name, int status, u8 icon, u8 roundTripTime, const char* comment,
                   int entryPlayers) {
        m_friends[index].m_icon = icon;
        m_friends[index].m_status = status;
        m_friends[index].m_roundTripTime = roundTripTime;
        strcpy(m_friends[index].m_name, name);
        strcpy(m_friends[index].m_comment, comment);
        m_friends[index].m_entryPlayers = entryPlayers;
        m_friends[index].m_no = no;
        m_friends[index].m_code = code;
    }

    // The friends that can still be added.
    int getNumFree() const { return NumFriends - m_numFriends; }

    // Whether the change of the friends has been saved.
    bool isFriendSaveDone() const { return !m_isOffline ? lbl_805A0434->isSaveFriendInfoDone() : true; }

    // HYPOTHESIS: a friend that is not connected (0 not a friend on both sides yet, 2 offline).
    static bool isOnline(int status) {
        if (status == 0 || status == 2) {
            return false;
        }
        return true;
    }

    // The friend has a game that can be joined.
    bool isWaitingForPlayers(int status) const {
        if (status >= 0x13 && status < 0x19) {
            if (status == 0x16 && !m_isBossBattleOpen) {
                return false;
            }
            return true;
        }
        return false;
    }

    // What the menu shows for a status; the boss battles are shown as another game until the player has opened them.
    StatusInfo getStatusInfo(int status) const {
        StatusInfo info;
        info = sStatusInfo[status];
        if (!m_isBossBattleOpen && (status == 6 || status == 0x12 || status == 0x16 || status == 0x1C)) {
            info.m_msgNo = 0x11;
            info.m_gameKind = 6;
        }
        return info;
    }
};
static_assert(sizeof(muWifiFriendListTask) == 0x2AC8, "Class is wrong size!");
