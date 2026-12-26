#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <mt/mt_vector.h>
#include <mu/mu_menu_controller.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>

class MuObject;
class MuMsg;
class muNoticeWndTask;
class muObjProcessTask;
class muWifiCntWndTask;
struct muSelectStageObjInfo;
namespace nw4r { namespace g3d {
class ResFile;
class ScnMdlExpand;
} }

// The stage selection screen (module sora_menu_sel_stage). The main menu creates it too, for the My Music option, where
// the player first picks the stage whose music list is shown.
/// Function names come from the sora_menu_sel_stage map; most of them carry no parameters there, so the parameters of the
/// methods with `extern "C"` definitions in the source file are HYPOTHESIS.
class muSelectStageTask : public gfTask {
public:
    // What create is given. The constructor sets the defaults.
    // HYPOTHESIS: the names follow how create, initProcWithScreen and the callers (muProcOptSong, sora_scene) use the members.
    struct Param {
        int m_mode;                         // 0x00 copied to m_mode (2: the My Music option)
        void* m_playedStages;               // 0x04 copied to m_playedStages
        void* m_playedCustom;               // 0x08 copied to m_playedCustom
        void* m_sequentialStarted;          // 0x0C copied to m_sequentialStarted
        void* m_sequentialStages;           // 0x10 copied to m_sequentialStages
        nw4r::g3d::ScnGroup* m_group;       // 0x14 the scene group the screen draws in
        int m_drawPriority;                 // 0x18 the first draw priority of the objects
        void* m_resFile;                    // 0x1C the resource file of the models of the screen
        int m_pointerPlayer;                // 0x20 HYPOTHESIS: the player whose colour the pointer has (-1: none)
        int m_padNo;                        // 0x24 the pad that uses the screen (0xF0: the pad of the system menu)
        int m_editMsgData;                  // 0x28 the message file of the notices about the custom stages (may be 0)
        u8 m_canBack;                       // 0x2C whether the player can go back to the character selection
        void* m_editResFile;                // 0x30 the resource file of the models of the custom stage list
        void* m_thumbResFile;               // 0x34 the resource file with the thumbnails of the custom stages
        void* m_noticeResFile;              // 0x38 the resource file of the notice window
        void* m_loadingResFile;             // 0x3C the resource file of the loading icon
        int m_noticeMsgData;                // 0x40 the message file of the notices (online)
        void* m_countResFile;               // 0x44 the resource file of the countdown (online)
        int m_timeLimit;                    // 0x48 the frames to choose in (online)
        u8 m_isJoinAllowed;                 // 0x4C whether others may join (online)

        Param() {
            m_playedStages = NULL;
            m_playedCustom = NULL;
            m_sequentialStarted = NULL;
            m_sequentialStages = NULL;
            m_resFile = NULL;
#ifdef MU_PROC_OPT_SONG_PARAM_CTOR
            // MATCH-ONLY: muProcOptSong::init materializes the default 1 before -1 and 0xF0.
            m_canBack = 1;
#endif
            m_pointerPlayer = -1;
            m_padNo = 0xF0;
            m_editMsgData = 0;
            m_canBack = 1;
            m_editResFile = NULL;
            m_thumbResFile = NULL;
            m_noticeResFile = NULL;
            m_loadingResFile = NULL;
            m_noticeMsgData = 0;
            m_countResFile = NULL;
            m_timeLimit = 0;
            m_isJoinAllowed = 0;
        }
    };

    enum Mode {
        Mode_Normal = 0,
        Mode_Online = 1,
        Mode_MyMusic = 2,
    };

    enum Step {
        Step_Selecting = 0,
        Step_Leave = 1,         // the player backed out (or the time is up)
        Step_Decided = 2,       // the flash of the decision plays
        Step_DecidedMyMusic = 3,
        Step_Random = 4,
        Step_EditLoading = 5,
        Step_EditError = 6,
        Step_ConfirmLeave = 7,
        Step_Notice = 8,
        Step_ConfirmJoin = 9,
        Step_WaitFiles = 10,
        Step_End = 11,
    };

    // What was chosen (m_selKind).
    enum SelKind {
        Sel_Random = 0,
        Sel_Stage = 1,
        Sel_CustomStages = 2,   // the panel of the custom stages (My Music)
        Sel_CustomStage = 3,
    };

    enum { Page_Num = 3, Page_Custom = 2 };
    enum { EditLine_Num = 7, EditLine_Visible = 6 };

    // The indices of the objects of the screen (m_objs).
    enum ObjIndex {
        Obj_Bg = 0,
        Obj_Back = 2,
        Obj_Rule1 = 3,
        Obj_Rule2 = 4,
        Obj_Preview = 11,
        Obj_IconPos = 12,
        Obj_EditPos = 13,
        Obj_Icon = 14,          // one for each panel of the page
        Obj_IconShadow = 53,
        Obj_EditBase = 92,
        Obj_EditLine = 93,      // EditLine_Num of them
        Obj_ScrollUp = 100,
        Obj_ScrollDown = 101,
        Obj_ScrollBase = 102,
        Obj_ScrollBar = 103,
        Obj_PageChange = 104,
        Obj_Wait = 106,
        Obj_Pointer = 107,
        Obj_Cursor = 108,
        Obj_PlayerEnter = 109,
        Obj_Loading = 110,
        Obj_Decide = 111,
        Obj_Num = 112
    };

    // What the pointer is on (m_pointed): 0 nothing, 2.. a panel, 41.. a line of the custom stages, or one of these.
    enum Article {
        Article_None = 0,
        Article_Icon = 2,
        Article_EditLine = 41,
        Article_ScrollUp = 48,
        Article_ScrollDown = 49,
        Article_ScrollBar = 50,
        Article_ScrollPageUp = 51,
        Article_ScrollPageDown = 52,
        Article_PageChange = 53,
        Article_Random = 54,
        Article_Back = 55,
    };

    // The poses of the animations of the panels.
    enum AnimPose { Pose_Idle = 0, Pose_Focus = 1, Pose_Appear = 2, Pose_Leave = 3 };

    // The stages of one page that can be chosen (indices into the page of the stage table; 0xFF: the custom stages).
    struct ThumbTbl {
        u8* m_entries;
        u8 m_count;
    };

    // One line of the list of the custom stages.
    struct EditEntry {
        u8 m_device : 1;            // the device of the file (0: the NAND, 1: the SD card)
        u8 m_rest : 7;
        int m_index;                // the index of the file in the list of the device
        int m_file;                 // the loaded file data (-1: not loaded)
    };

    // One stage that can be chosen (the page, the index in the page, the stage kind). HYPOTHESIS: the three words can
    // also be read as an array (the copies that the functions keep stay in memory).
    struct StageRef {
        union {
            struct {
                int m_page;
                int m_index;
                int m_stage;
            };
            int m_values[3];
        };
    };

    // A request to put the pointer on a panel or a line in the next frame.
    struct PointerJump {
        u8 m_isRequested;
        int m_isEditLine;
        int m_index;
    };

    int m_mode;                     // 0x40
    u8 m_isPointerUnplaced;         // 0x44 the pointer has not been put on the first panel yet
    muObjProcessTask* m_objTask;    // 0x48 updates the objects of the screen
    nw4r::g3d::ScnGroup* m_parentGroup; // 0x4C
    nw4r::g3d::ScnGroup* m_group;   // 0x50 the group of the screen
    MuObject* m_objs[Obj_Num];      // 0x54 the objects of the screen (see ObjIndex)
    nw4r::g3d::ScnMdlExpand* m_expands[4]; // 0x214 the panels, the list of custom stages, the scroll bar, the background
    int m_step;                     // 0x224 see Step
    int m_page;                     // 0x228
    ThumbTbl m_thumbs[Page_Num];    // 0x22C
    int m_pointed;                  // 0x244 see Article
    int m_pointedThumb;             // 0x248 the last panel the pointer was on (-1: none)
    int m_pointedEdit;              // 0x24C the custom stage the pointer is on (-1: none)
    int m_frame;                    // 0x250 the frames since the selection started
    int m_selKind;                  // 0x254 what was chosen (see SelKind)
    int m_selStage;                 // 0x258 the stage kind, or the index of the custom stage
    u8 m_altButton;                 // 0x25C a button that was held for the choice (1: X or Y, 2: L or R)
    int m_padNo;                    // 0x260 the pad that chose
    s64* m_playedStages;            // 0x264 the stages that the random choice has had
    u32* m_playedCustom;            // 0x268 the same for the custom stages
    s64* m_sequentialStages;        // 0x26C
    u8* m_sequentialStarted;        // 0x270
    int m_decision;                 // 0x274 1 when a stage was chosen, 2 when the screen has closed, 3 after a notice
    int m_pointerPad;               // 0x278 the pad that moves the pointer
    PointerJump m_pointerJump;      // 0x27C
    void* m_editMsgData;            // 0x288 the message file of the notices about the custom stages (may be NULL)
    EditEntry m_editList[2000];     // 0x28C
    int m_editNum;                  // 0x604C
    float m_editPosY;               // 0x6050 the height of the list when it is not scrolled between two lines
    int m_dispEditNum;              // 0x6054 the lines that are shown
    u8 m_canScrollUp;               // 0x6058
    u8 m_canScrollDown;             // 0x6059
    int m_revisionNand;             // 0x605C the revisions of the file lists that m_editList was made from
    int m_revisionSd;               // 0x6060
    MuMsg* m_msg;                   // 0x6064
    nw4r::g3d::ResFile* m_noticeResFile; // 0x6068
    muNoticeWndTask* m_notice;      // 0x606C the notice that is open
    void* m_noticeMsgData;          // 0x6070
    nw4r::g3d::ResFile* m_countResFile; // 0x6074
    muWifiCntWndTask* m_countWnd;   // 0x6078 the countdown (online)
    int m_timeLimit;                // 0x607C the frames that are left (online)
    int m_unk6080;
    u8 m_joinAid;                   // 0x6084 the console and the player that ask to join
    u8 m_joinPlayer;                // 0x6085
    float m_editScroll;             // 0x6088 the first line that is shown
    int m_editScrollTarget;         // 0x608C
    float m_dispEditScroll;         // 0x6090 the scroll value the lines were made for
    u8 m_isDragScrollBar;           // 0x6094
    muMenuController m_controller;  // 0x6098
    int m_loadWait;                 // 0x6140 the frames that the loading icon stays at least
    u8 m_isJoinAllowed;             // 0x6144
    int m_joinState;                // 0x6148 HYPOTHESIS: 0 asking, 1 waiting for the answer, 2 done, 3 failed
    int m_drawPriority;             // 0x614C
    u8 m_canBack;                   // 0x6150
    StageRef m_random;              // 0x6154 the stage that the random choice took
    int m_randomStep;               // 0x6160 1 the custom stage is loading, 2 its line is loading, 3 done
    int m_randomLine;               // 0x6164 the line of the custom stage on the screen
    u8 m_unk6168;                   // 0x6168 a custom stage could not be read, so only the other stages are used
    u8 m_isPlayDecideSe;            // 0x6169 HYPOTHESIS: the decision stops the music and plays its jingle

    muSelectStageTask();
    static muSelectStageTask* create(const Param* param);
    virtual ~muSelectStageTask();
    void exit();
    void resumeSelect();
    virtual void processDefault();
    void initProcWithScreen(const Param* param);
    void processDefaultWithScreen();
    void processDefaultWithoutScreen();
    // BYTES: the original calls the functions with never_inline; without it the compiler expands them.
    void initMsg() __attribute__((never_inline));
    void onlineProc();
    void selectingProc();
    void randomProc();
    void editLoadingProc() __attribute__((never_inline));
    int buttonProc();
    void movePointer();
    void pointPointer();
    void pointPointerThumb(int article);
    void pointPointerEditList(int article);
    void dispMelee();
    void dispPage(int page);
    void dispEditPage(float scroll) __attribute__((never_inline));
    void dispEditList(float scroll);
    void dispEditLineData(int line, int index);
    int getRuleDispKind();
    void dispMeleeRuleNum(int num);
    void dispPlayerFace(int slot, int state, int selchkind, u32 colorNo, int isTeam, int teamNo);
    void dispPreview(int article);
    void dispEditPreview(int index) __attribute__((never_inline));
    void dispSelStageBackGround();
    void createObj(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* editResFile, nw4r::g3d::ResFile* thumbResFile,
                   nw4r::g3d::ResFile* loadingResFile, int drawPriority);
    void createObjResFile(const muSelectStageObjInfo* infos, int count, nw4r::g3d::ResFile* resFile,
                          nw4r::g3d::ResFile* texResFile, int drawPriority);
    void makeStageThumbTbl();
    void makeEditList();
    void updateEditList();
    void openJoinConfirmDlg(const wchar_t* name);
    int getPointedArticle(const Vec2f* pos);
    int isObjPointed(const Vec2f* pos, MuObject* obj, int number);
    StageRef selectRandom(int useCustom);
    StageRef selectSequential();
    int makeRandomStageListBody(StageRef* list, s64 played, int checkSwitch, int useCustom);

    // HYPOTHESIS: an inline helper (muProcOptSong expands it twice); the decision only counts in mode 2 or once the
    // step is 11.
    int getDecision() const {
        if (m_mode == 2) {
            return m_decision;
        }
        if (m_step != 11) {
            return 0;
        }
        return m_decision;
    }

    // HYPOTHESIS: the screen that picks a stage for the My Music option.
    int isMyMusic() const {
        // MATCH-ONLY: the original computes the comparison as a value before it tests it.
        int isMode = 0;
        isMode |= m_mode == Mode_MyMusic;
        return isMode;
    }

public:
    static const u8 s_pageFrames[4];        // the frame of the panel that changes the page, for the page it leads to
    static const float s_ruleFrames[3];     // the frame of the rule icon for each rule (time, stock, coins)

    // HYPOTHESIS: the inline helpers below have no symbols; the functions of the screen expand the same code.
    static bool isOnlineMode(int mode) { return mode == 1 || mode == 4 || mode == 6; }
    bool isOnline() const { return isOnlineMode(m_mode); }
    bool isJoinStep() const;
    u32 getThumbNum(int page) const;
    u8 getThumb(int page, int index) const;
    int getThumbStage(int page, int index) const;
    float getThumbFrame(int page, int index) const;
    int getNextPage(int page) const;
    int getEditFileKind(const EditEntry* entry) const;
    int findEditEntry(int index) const;
    void deleteEditFiles(int begin, int end);
    void scrollLineUp();
    void scrollLineDown();
    void scrollPageUp();
    void scrollPageDown();
    void stopThumbAnims();
    void setAllThumbAnim(int pose);
    void clearCursor();
    void setThumbCursor(int index);
    void setEditCursor(int index);
    void showPointer();
    void hidePointer();
    Vec2f getPointerPos() const;
    int isPointed(MuObject* obj);
    void setPointerPos(const Vec2f& pos);
    void resetButtons();
    void openNotice(int kind, int msgId, void* msgData);
    void closeNotice();
    void decideRandom(int useCustom);
    void startDecide();
    void startRumble(int pad);
    void setDecisionPad(int pad);
};
static_assert(sizeof(muSelectStageTask) == 0x616C, "Class is wrong size!");
