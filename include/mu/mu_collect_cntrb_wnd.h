#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <mu/mu_menu_controller.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <types.h>

class MuMsg;
class MuObject;
class muNoticeWndTask;
class muWifiDataLoadTask;

// The window of the collection viewer that sends a collection to the server that the other players download it from
// (module sora_menu_collect_viewer). A step machine like the one of muWifiCnctWndTask: each state has a function for
// when it is entered and a function that runs each frame and gives the next state.
class muCollectCntrbWndTask : public gfTask {
public:
    MuObject* m_objects[12];                // 0x40 the models of the window: 0 the window, 1 and 2 the pictures, 3 the text
    nw4r::g3d::ScnMdlExpand* m_group70;     // 0x70
    nw4r::g3d::ScnGroup* m_scnGroup;        // 0x74
    MuMsg* m_msg;                           // 0x78
    void* m_msgData;                        // 0x7C
    muMenuController m_controller;          // 0x80
    union {
        int m_state;                        // 0x128 the step; what the main steps return while they wait
        u32 m_stateIndex;                   // BYTES: the table of the steps is indexed by the unsigned view
    };
    int m_prevState;                        // 0x12C the step whose enter function ran last
    void* m_contribution;                   // 0x130 HYPOTHESIS: the object that sends the data (nteContribution, 0x390 bytes)
    int m_unk134;
    int m_unk138;
    int m_padNo;                            // 0x13C the pad of the player (the keyboard takes it)
    muNoticeWndTask* m_wnd;                 // 0x140
    nw4r::g3d::ResFile* m_resFile;          // 0x144
    int m_priority;                         // 0x148
    int m_unk14C;
    muWifiDataLoadTask* m_dataLoadTask;     // 0x150
    int m_unk154;
    int m_unk158;
    int m_unk15C;
    int m_unk160;
    char m_name0[0x15];                     // 0x164
    char m_name1[0x29];                     // 0x179
    u8 m_unk1A2[2];
    MuSelctChrNameEntry m_nameEntry;        // 0x1A4
    char m_name2[0x29];                     // 0x238
    u8 m_flag261;                           // 0x261
    u8 m_unk262[2];
    void* m_context;                        // 0x264

    muCollectCntrbWndTask();
    virtual void processDefault();
    virtual ~muCollectCntrbWndTask();

    int fn_B0B8();
    void fn_B0FC();
    int fn_B4A8();
    void fn_B4EC();
    void fn_B6E0();
    void fn_B910();
    int fn_BF0C();
    void fn_BF60();
    int fn_BF7C();
    void fn_B758();
    int fn_B7CC();
    void fn_B820();
    int fn_B8A4();
    int fn_BCA8();
    int fn_BD70();
};
static_assert(sizeof(muCollectCntrbWndTask) == 0x268, "Class is wrong size!");
