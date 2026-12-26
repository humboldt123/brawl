#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <mu/mu_menu_controller.h>
#include <nt/nt_etc_nwc24.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <types.h>

class MuMsg;
class MuObject;
class muNoticeWndTask;
class muWifiDataLoadTask;
class nteExchange;

// The callback that keeps the error of WiiConnect24 for the window.
class muCollectXchgWndCB : public IWiiConnect24_Error {
public:
    int m_kind; // 0x04
    int m_code; // 0x08

    muCollectXchgWndCB() : m_kind(0), m_code(0) { }
    virtual void notify_Error(int kind, int unk, int code);
    virtual ~muCollectXchgWndCB();
};

// A friend of the list of the window.
struct muCollectXchgWndFriend {
    wchar_t m_name[11]; // 0x00
    u8 m_selected;      // 0x16 the collection will be sent to the friend
};
static_assert(sizeof(muCollectXchgWndFriend) == 0x18, "Class is wrong size!");

// The window of the collection viewer that sends a collection through WiiConnect24 to a friend (module
// sora_menu_collect_viewer).
class muCollectXchgWndTask : public gfTask {
public:
    MuObject* m_objs[10];                   // 0x40 the models of the window: 0 the window, 2 to 8 the rows of the list, 9 the cursor
    nw4r::g3d::ScnMdlExpand* m_expands[2];  // 0x68 the groups of the window and of the rows
    nw4r::g3d::ScnGroup* m_scnGroup;        // 0x70
    MuMsg* m_msg;                           // 0x74
    void* m_msgData;                        // 0x78
    muMenuController m_controller;          // 0x7C
    union {
        int m_stepResult;                   // 0x124 the step; HYPOTHESIS: what the main steps return while they wait
        u32 m_stepIndex;                    // BYTES: the table of the steps is indexed by the unsigned view
    };
    int m_prevStep;                         // 0x128 the step whose init function ran last
    muCollectXchgWndFriend m_friends[64];   // 0x12C
    int m_numFriend;                        // 0x72C
    nteExchange* m_exchange;                // 0x730
    muCollectXchgWndCB m_errorHandler;      // 0x734
    int m_topFriend;                        // 0x740 the friend in the first row of the list
    int m_cursor;                           // 0x744 the row of the list the cursor is on
    int m_unk748;                           // 0x748 0: the cursor is on the list, 1: on the buttons below it
    int m_unk74C;                           // 0x74C the button the cursor is on
    muNoticeWndTask* m_wnd;                 // 0x750
    nw4r::g3d::ResFile* m_resFile;          // 0x754
    int m_priority;                         // 0x758
    void* m_unk75C;                         // 0x75C HYPOTHESIS: what muCollection::lock gave
    void* m_unk760;                         // 0x760 HYPOTHESIS: the data to send (makeAttachData)
    int m_unk764;                           // 0x764
    int m_unk768;                           // 0x768
    u16 m_unk76C;                           // 0x76C
    muWifiDataLoadTask* m_dataLoadTask;     // 0x770
    u8 m_unk774;                            // 0x774
    int m_msgId;                            // 0x778
    int m_unk77C;                           // 0x77C
    int m_unk780;                           // 0x780
    int m_libState;                         // 0x784
    int m_statusWait;                       // 0x788

    // HYPOTHESIS: the parameters follow from muCollectionViewer::controlProc: what muCollection::lock gave, the models,
    // the texts (collect_xchg_cntrb.msbin and wifi_common.msbin), the models of the notice window, the scene and the
    // draw priority.
    static muCollectXchgWndTask* create(void* io, nw4r::g3d::ResFile* resFile, void* msgData, void* wifiMsgData,
                                        nw4r::g3d::ResFile* noticeRes, void* scnRoot, int priority);

    muCollectXchgWndTask();
    virtual void processDefault();
    virtual ~muCollectXchgWndTask();

    int selectFriendList();
    int selectCommand();
    void mainStepLibOpenInit();
    int mainStepLibOpenMain();
    void mainStepCheckStatusInit();
    int mainStepCheckStatusMain();
    void mainStepWrongDataInit();
    int mainStepWrongDataMain();
    void mainStepLoadWifiDataInit();
    void mainStepMakeFriendListInit();
    void mainStepAppearInit();
    int mainStepAppearMain();
    int mainStepNoFriendMain();
    void mainStepSelectingInit();
    void mainStepCancelConfirmInit();
    int mainStepCancelConfirmMain();
    void mainStepNoFriendInit();
    void mainStepSendConfirmInit();
    void mainStepSendInit();
    void mainStepSendCompleteInit();
    void mainStepSendOverInit();
    int mainStepSendOverMain();
    int mainStepSendConfirmMain();
    int mainStepSendMain();
    int mainStepSendCompleteMain();
    int mainStepErrorMain();
    void mainStepLeaveInit();
    int mainStepLeaveMain();
};
static_assert(sizeof(muCollectXchgWndTask) == 0x78C, "Class is wrong size!");
