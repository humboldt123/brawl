// BYTES: the original REL has no weak copy of the destructor of muMenuController in this unit.
#define MU_MENU_CONTROLLER_TRIVIAL_DTOR
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_syssave_task.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/wifi/mu_wifi_data_load_task.h>
#include <nt/nt_etc_nwc24.h>
#include <nt/nt_etc_xchg.h>
#include <nt/nt_offline.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <snd/snd_system.h>
#include <StaticAssert.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// The window of the collection viewer that sends a collection through WiiConnect24 to a friend (module
// sora_menu_collect_viewer).
/// Function names come from the sora_menu_collect_viewer map.
// HYPOTHESIS: two settings of the mails that are sent (nteExchange 0x800: main.dol 0x8014E6A8 and 0x8014E6B4)
extern "C" void fn_8014E6A8(nteExchange* exchange, void* data, int size);
extern "C" void fn_8014E6B4(nteExchange* exchange, int a);
// Empty function of main.dol that sits among those of ntFriendInfo (what it is the destructor of is unknown).
extern "C" void fn_8014C960();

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
    int m_unk75C;                           // 0x75C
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

// The models of the window: the name, the numbers of the objects (first to last) and the draw priority.
struct muCollectXchgWndModel {
    const char* m_name;
    u8 m_first;
    u8 m_last;
    u8 m_priority;
};
// The groups of the window: the numbers of the groups, the first object they are made on and how many children they hold.
struct muCollectXchgWndExpand {
    u8 m_first;
    u8 m_last;
    u8 m_objectNo;
    u8 m_maxChildren;
};
extern const muCollectXchgWndModel lbl_6_rodata_5E0[4];
extern const muCollectXchgWndExpand lbl_6_rodata_600[2];

extern "C" {
void createObjResFile__20muCollectXchgWndTaskFv(muCollectXchgWndTask* self, const muCollectXchgWndModel* models, int count,
                                                nw4r::g3d::ResFile* resFile, int priority, int heap);
void initMsg__20muCollectXchgWndTaskFv(muCollectXchgWndTask* self, void* msgData, u32 heap, u32 msgHeap);

// The name of the map says that the function takes nothing, but the code takes seven arguments.
muCollectXchgWndTask* create__20muCollectXchgWndTaskFv(int unk75C, nw4r::g3d::ResFile* objResFile, void* wndMsgData, void* msgData,
                                                       nw4r::g3d::ResFile* resFile, nw4r::g3d::ScnGroup* scnGroup, int priority) {
    int i;
    muCollectXchgWndTask* task = new (Heaps::MenuInstance) muCollectXchgWndTask();
    task->m_scnGroup = scnGroup;
    task->m_resFile = resFile;
    task->m_priority = priority;
    task->m_unk75C = unk75C;
    task->m_msgData = msgData;
    createObjResFile__20muCollectXchgWndTaskFv(task, lbl_6_rodata_5E0, 4, objResFile, priority, Heaps::MenuResource);
    const muCollectXchgWndExpand* expand = lbl_6_rodata_600;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    for (i = 0; i < 2; i++, expand++) {
        int num = expand->m_last - expand->m_first;
        if (num <= 0) {
            num = 1;
        }
        for (int j = 0; j < num; j++) {
            task->m_expands[expand->m_first + j] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, expand->m_maxChildren,
                                                                                     task->m_objs[expand->m_objectNo + j]->m_sceneModel);
        }
    }
    initMsg__20muCollectXchgWndTaskFv(task, wndMsgData, Heaps::MenuInstance, Heaps::MenuResource);
    task->m_exchange = new (Heaps::MenuInstance) nteExchange(Heaps::MenuResource);
    task->m_exchange->setErrorHandler(&task->m_errorHandler);
    fn_800B96E8(&task->m_controller, 0xF0);
    nw4r::g3d::ScnMdlExpand* list = task->m_expands[1];
    nw4r::g3d::ScnMdlExpand* wnd = task->m_expands[0];
    wnd->PushBack(list, "pos00");
    for (i = 0; i < 7; i++) {
        char name[8];
        sprintf(name, "pos%02d", i);
        list->PushBack(task->m_objs[2 + i]->m_sceneModel, name);
    }
    wnd->PushBack(task->m_objs[9]->m_sceneModel, "pos00");
    task->m_objs[9]->changeAnimN(1, 3, false, false);
    task->m_objs[9]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    task->m_stepResult = 0;
    return task;
}
}

muCollectXchgWndTask::muCollectXchgWndTask()
    : gfTask("MuCollectXchgWnd", Category_Menu, 0xF, 8, true), m_scnGroup(NULL), m_msg(NULL), m_msgData(NULL), m_stepResult(3),
      m_prevStep(0x10), m_numFriend(0), m_exchange(NULL), m_topFriend(0), m_cursor(0), m_unk748(0), m_unk74C(0), m_wnd(NULL),
      m_resFile(NULL), m_unk75C(0), m_unk760(NULL), m_unk764(0), m_unk768(1), m_unk76C(0), m_dataLoadTask(NULL), m_unk774(0),
      m_msgId(0), m_unk77C(0), m_unk780(0), m_libState(0), m_statusWait(0) {
    unk2C_b1 = false;
    for (int i = 0; i < 2; i++) {
        m_expands[i] = NULL;
    }
    for (int i = 0; i < 10; i++) {
        m_objs[i] = NULL;
    }
    memset(m_friends, 0, sizeof(m_friends));
}

muCollectXchgWndTask::~muCollectXchgWndTask() {
    if (m_wnd) {
        m_wnd->exit();
    }
    if (m_unk760) {
        gfHeapManager::free(m_unk760);
    }
    if (m_exchange) {
        delete m_exchange;
    }
    if (m_msg) {
        delete m_msg;
    }
    for (int i = 0; i < 2; i++) {
        if (m_expands[i]) {
            m_expands[i]->Destroy();
        }
    }
    for (int i = 0; i < 10; i++) {
        if (m_objs[i]) {
            delete m_objs[i];
        }
    }
    if (m_dataLoadTask) {
        m_dataLoadTask->exit();
    }
    fn_8014C960();
}

// TODO: clean up, give variables real names
namespace jj_8870 {

struct SwitchObject {
    int type;
    int pad4;
    virtual void destroy(int);
    void* data;
};

extern "C" {
void fn_80153488(void*);
void fn_80153498(void*, int);
int fn_80153504(void*, int);
void fn_80153610(void*, void*, u64, int, int, int);
int fn_80153810(void*);
SwitchObject* extractData__10nteSectionFQ25Heaps8HeapType(void*, int);
int getStateType__10nteSectionFv(void*);
u64 getCreated__10nteSectionFv(void*);
void* getSize__10nteSectionFv(void*);
void __ct__7nteFileFQ25Heaps8HeapType(void*, int);
void __dt__7nteFileFv(void*, int);
void makeFile__7nteFileFPUc(void*, void*);
int getDataFileSize__7nteFileFv(void*);
int addSection__7nteFileFP14nteSectionData(void*, int);
s16 fn_8014E708(void*);
}

extern "C" void* makeAttachData__20muCollectXchgWndTaskFv(void*, s16* outId, int* outSize, void** outType, void* input) {
    char source[8];
    char target[8];
    char writer[0xC4];
    SwitchObject* object;
    s16 id;
    int size;

    fn_80153488(source);
    fn_80153488(target);
    __ct__7nteFileFQ25Heaps8HeapType(writer, 0x2B);
    if (fn_80153504(source, *(int*)((char*)input + 0xE4)) == 0) {
        __dt__7nteFileFv(writer, -1);
        fn_80153498(target, -1);
        fn_80153498(source, -1);
        return 0;
    }
    if (getStateType__10nteSectionFv(source) != 0 && getStateType__10nteSectionFv(source) != 1) {
        __dt__7nteFileFv(writer, -1);
        fn_80153498(target, -1);
        fn_80153498(source, -1);
        return 0;
    }
    object = extractData__10nteSectionFQ25Heaps8HeapType(source, 0x2B);
    switch (object->type) {
    case 1:
        {
            ntFriendInfo* info = ntFriendInfo::getInstance();
            void* destination = object->data;
            void* name = *(void**)info;
            memcpy(destination, (char*)name + 0x4F0, 0xA);
        }
        input = (void*)1;
        break;
    case 2:
        {
            ntFriendInfo* info = ntFriendInfo::getInstance();
            void* destination = object->data;
            void* name = *(void**)info;
            memcpy(destination, (char*)name + 0x4F0, 0xA);
        }
        input = (void*)2;
        break;
    case 3:
        {
            ntFriendInfo* info = ntFriendInfo::getInstance();
            void* destination = object->data;
            void* name = *(void**)info;
            memcpy(destination, (char*)name + 0x4F0, 0xA);
        }
        input = (void*)3;
        break;
    }
    fn_80153610(target, object, getCreated__10nteSectionFv(source), 0x2B, 1, 0);
    id = fn_8014E708(getSize__10nteSectionFv(target));
    if (object != 0) {
        object->destroy(1);
    }
    addSection__7nteFileFP14nteSectionData(writer, fn_80153810(target));
    size = getDataFileSize__7nteFileFv(writer);
    object = (SwitchObject*)gfHeapManager::alloc((Heaps::HeapType)0x2B, size, 0x20);
    makeFile__7nteFileFPUc(writer, object);
    *outId = id;
    *outSize = size;
    *outType = input;
    __dt__7nteFileFv(writer, -1);
    fn_80153498(target, -1);
    fn_80153498(source, -1);
    return object;
}
}

extern const muCollectXchgWndModel lbl_6_rodata_5E0[4] = {
    { "MenColChng0000_TopN", 0, 0, 0 },
    { "MenColChng0001_TopN", 1, 1, 1 },
    { "MenColChng0002_TopN", 2, 9, 1 },
    { "MenColChng0003_TopN", 9, 9, 2 },
};
extern const muCollectXchgWndExpand lbl_6_rodata_600[2] = {
    { 0, 0, 0, 2 },
    { 1, 1, 1, 7 },
};

extern "C" void createObjResFile__20muCollectXchgWndTaskFv(muCollectXchgWndTask* self, const muCollectXchgWndModel* models, int count,
                                                           nw4r::g3d::ResFile* resFile, int priority, int heap) {
    int num;
    int i;
    int j;
    const muCollectXchgWndModel* model = models;
    MuObject* object;
    for (i = 0; i < count; i++, model++) {
        num = 1;
        if (model->m_first < model->m_last) {
            num = model->m_last - model->m_first;
        }
        for (j = 0; j < num; j++) {
            object = MuObject::create(resFile, model->m_name, model->m_priority + priority, NULL, static_cast<HeapType>(heap));
            self->m_objs[model->m_first + j] = object;
            char animName[0x40];
            strcpy(animName, model->m_name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

extern "C" void initMsg__20muCollectXchgWndTaskFv(muCollectXchgWndTask* self, void* msgData, u32 heap, u32 msgHeap) {
    int i;
    MuObject* object;
    MuMsg* msg = MuMsg::create(1, static_cast<HeapType>(heap), msgHeap);
    self->m_msg = msg;
    msg->allocMsgBuf(0x100, 0xB);
    msg->setMsgData(msgData);

    object = self->m_objs[0];
    msg->attachScnMdlSimple(0, object->m_sceneModel, 0, 0.0625f);
    msg->printIndex(0, 0, NULL);
    msg->attachScnMdlSimple(1, object->m_sceneModel, 1, 0.0625f);
    msg->attachScnMdlSimple(2, object->m_sceneModel, 2, 0.0625f);
    msg->printIndex(2, 4, NULL);
    msg->attachScnMdlSimple(3, object->m_sceneModel, 3, 0.0625f);
    msg->printIndex(3, 5, NULL);
    for (i = 0; i < 7; i++) {
        msg->attachScnMdlSimple(i + 4, self->m_objs[2 + i]->m_sceneModel, 0, 0.0625f);
    }
}

// The functions of a step: one for when it starts and one that runs each frame and gives the next step. The table holds
// plain function pointers, so the steps are declared here by the names of the map.
struct muCollectXchgWndStep {
    void (*m_init)(muCollectXchgWndTask* task);
    int (*m_main)(muCollectXchgWndTask* task);
};

extern "C" {
void mainStepLibOpenInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepLibOpenMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepCheckStatusInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepCheckStatusMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepWrongDataInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepWrongDataMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepLoadWifiDataInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepLoadWifiDataMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepMakeFriendListInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepMakeFriendListMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepAppearInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepAppearMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepNoFriendInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepNoFriendMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepSelectingInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepSelectingMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepCancelConfirmInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepCancelConfirmMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepSendOverInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepSendOverMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepSendConfirmInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepSendConfirmMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepSendInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepSendMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepSendCompleteInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepSendCompleteMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepErrorInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepErrorMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
void mainStepLeaveInit__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
int mainStepLeaveMain__20muCollectXchgWndTaskFv(muCollectXchgWndTask* task);
}

extern const muCollectXchgWndStep lbl_6_rodata_610[16] = {
    { mainStepLibOpenInit__20muCollectXchgWndTaskFv, mainStepLibOpenMain__20muCollectXchgWndTaskFv },
    { mainStepCheckStatusInit__20muCollectXchgWndTaskFv, mainStepCheckStatusMain__20muCollectXchgWndTaskFv },
    { mainStepWrongDataInit__20muCollectXchgWndTaskFv, mainStepWrongDataMain__20muCollectXchgWndTaskFv },
    { mainStepLoadWifiDataInit__20muCollectXchgWndTaskFv, mainStepLoadWifiDataMain__20muCollectXchgWndTaskFv },
    { mainStepMakeFriendListInit__20muCollectXchgWndTaskFv, mainStepMakeFriendListMain__20muCollectXchgWndTaskFv },
    { mainStepAppearInit__20muCollectXchgWndTaskFv, mainStepAppearMain__20muCollectXchgWndTaskFv },
    { mainStepNoFriendInit__20muCollectXchgWndTaskFv, mainStepNoFriendMain__20muCollectXchgWndTaskFv },
    { mainStepSelectingInit__20muCollectXchgWndTaskFv, mainStepSelectingMain__20muCollectXchgWndTaskFv },
    { mainStepCancelConfirmInit__20muCollectXchgWndTaskFv, mainStepCancelConfirmMain__20muCollectXchgWndTaskFv },
    { mainStepSendOverInit__20muCollectXchgWndTaskFv, mainStepSendOverMain__20muCollectXchgWndTaskFv },
    { mainStepSendConfirmInit__20muCollectXchgWndTaskFv, mainStepSendConfirmMain__20muCollectXchgWndTaskFv },
    { mainStepSendInit__20muCollectXchgWndTaskFv, mainStepSendMain__20muCollectXchgWndTaskFv },
    { mainStepSendCompleteInit__20muCollectXchgWndTaskFv, mainStepSendCompleteMain__20muCollectXchgWndTaskFv },
    { mainStepErrorInit__20muCollectXchgWndTaskFv, mainStepErrorMain__20muCollectXchgWndTaskFv },
    { mainStepLeaveInit__20muCollectXchgWndTaskFv, mainStepLeaveMain__20muCollectXchgWndTaskFv },
    { NULL, NULL },
};

void muCollectXchgWndTask::processDefault() {
    if (m_unk774 == 0) {
        if (m_errorHandler.m_kind != 0) {
            m_unk77C = m_errorHandler.m_kind;
            m_unk780 = m_errorHandler.m_code;
            m_unk774 = 1;
            m_stepResult = 0xD;
        }
    }
    fn_800B9984(&m_controller);
    if (m_prevStep != m_stepResult) {
        if (lbl_6_rodata_610[m_stepIndex].m_init != NULL) {
            lbl_6_rodata_610[m_stepIndex].m_init(this);
        }
        m_prevStep = m_stepResult;
    }
    if (lbl_6_rodata_610[m_stepIndex].m_main != NULL) {
        m_stepResult = lbl_6_rodata_610[m_stepIndex].m_main(this);
    }
}

// TODO: clean up, give variables real names
namespace jj_8DD4 {
extern "C" {
unsigned long writeTagClear__7MessageFPc(char*);
void getPrintIndexData__7MessageFPvUlPPcPUl(
    void*, unsigned long, char**, unsigned long*);
void* memcpy(void*, const void*, unsigned long);
int sprintf(char*, const char*, ...);
void printData__5MuMsgFUlPCvi(void*, unsigned long, char*, unsigned long);
}

struct MessageHolder {
    char pad[4];
    void* data;
};

struct Viewer {
    char pad[0x74];
    MessageHolder* message;
};

extern "C" void dispDataPoint__20muCollectXchgWndTaskFv(
    Viewer* self, unsigned long a, unsigned long b)
{
    char buffer[256];
    char number[24];
    char* data;
    unsigned long size;

    unsigned long pos = writeTagClear__7MessageFPc(buffer);
    getPrintIndexData__7MessageFPvUlPPcPUl(
        self->message->data, 1, &data, &size);
    memcpy(buffer + pos, data, size);
    pos += size;

    if (a > 99)
        a = 99;

    int len = sprintf(number, "%d", a);
    memcpy(buffer + pos, number, len);
    pos += len;

    getPrintIndexData__7MessageFPvUlPPcPUl(
        self->message->data, 2, &data, &size);
    memcpy(buffer + pos, data, size);
    pos += size;

    if (b > 99)
        b = 99;

    len = sprintf(number, "%d", b);
    memcpy(buffer + pos, number, len);
    pos += len;

    getPrintIndexData__7MessageFPvUlPPcPUl(
        self->message->data, 3, &data, &size);
    memcpy(buffer + pos, data, size);
    pos += size;

    buffer[pos] = 0;
    printData__5MuMsgFUlPCvi(self->message, 1, buffer, pos);
}
}

int muCollectXchgWndTask::selectFriendList() {
    int cursor = m_cursor;
    int top = m_topFriend;
    int row = m_unk748;
    int col = m_unk74C;
    int action = 0;
    u32 buttons = m_controller.m_trigger;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);

    if (buttons & 8) {
        if (--cursor < 0) {
            cursor = 0;
            if (--top < 0) {
                top = 0;
            }
        }
    }
    if (buttons & 4) {
        if (top + cursor < m_numFriend - 1) {
            if (++cursor >= 7) {
                cursor = 6;
                top++;
            }
        }
    }
    if (buttons & 2) {
        row = 1;
        int count = 0;
        for (int i = 0; i < m_numFriend; i++) {
            if (m_friends[i].m_selected) {
                count++;
            }
        }
        if (count <= 0) {
            col = 1;
        }
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x100) {
        int index = top + cursor;
        int count = 0;
        bool select = m_friends[index].m_selected == 0;
        for (int i = 0; i < m_numFriend; i++) {
            if (m_friends[i].m_selected) {
                count++;
            }
        }
        if (select) {
            if (count < 8) {
                m_friends[index].m_selected = 1;
                m_objs[2 + cursor]->setFrameMatCol(1.0f);
                count++;
                m_objs[0]->setFrameVisible(count);
                if (count >= 8) {
                    row = 1;
                    col = 0;
                }
                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            } else {
                action = 3;
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            }
        } else {
            m_friends[index].m_selected = 0;
            m_objs[2 + cursor]->setFrameMatCol(0.0f);
            count--;
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        }
        m_objs[0]->setFrameVisible(count);
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x200) {
        action = 2;
    }
    if (top != m_topFriend || cursor != m_cursor || row != m_unk748 || col != m_unk74C) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    }
    if (top != m_topFriend) {
        int index = top;
        for (int i = 0; i < 7 && index < m_numFriend; i++, index++) {
            char name[0x30];
            Message::utf16to8(name, m_friends[index].m_name);
            m_msg->printf(i + 4, name);
            m_objs[2 + i]->setFrameMatCol(m_friends[index].m_selected ? 1.0f : 0.0f);
        }
        m_topFriend = top;
    }
    if (cursor != m_cursor || row != m_unk748 || col != m_unk74C) {
        MuObject* object = m_objs[9];
        float frame;
        if (row == 0) {
            frame = 1.0f + cursor;
        } else {
            frame = 8.0f + col;
        }
        object->setFrameNode(frame);
        object->setFrameVisible(frame);
        m_unk748 = row;
        m_cursor = cursor;
        m_unk74C = col;
    }
    switch (action) {
    case 1:
        g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
        break;
    case 2:
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        break;
    }
    return action;
}

// TODO: clean up, give variables real names
namespace jj_93B0 {

extern "C" {
extern gfPadSystem* g_gfPadSystem;
extern sndSystem* g_sndSystem;

int getSysPadStatus__11gfPadSystemFiP11gfPadStatus(gfPadSystem*, int, gfPadStatus*);
void setFrameNode__8MuObjectFf(void*, float);
void setFrameVisible__8MuObjectFf(void*, float);
int playSE__9sndSystemF5SndIDiiii(sndSystem*, int, int, int, int, int);

struct Menu {
    char pad0[0x64];
    void* object;                        /* 0x64 */
    char pad68[0x8c - 0x68];
    u32 buttons;                         /* 0x8c */
    char pad90[0x72c - 0x90];
    int count;                           /* 0x72c */
    char pad730[0x744 - 0x730];
    int frameBase;                       /* 0x744 */
    int row;                             /* 0x748 */
    int col;                             /* 0x74c */
};

int selectCommand__20muCollectXchgWndTaskFv(Menu* self) {
    gfPadStatus status;
    int row = self->row;
    int col = self->col;
    int action = 0;
    u32 buttons = self->buttons;

    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);

    if (buttons & 8) {
        if (--col < 0)
            col = 0;
        int c = 0;
        char* p = (char*)self;
        for (int i = 0; i < self->count; i++) {
            if (*(unsigned char*)(p + 0x142) != 0)
                c++;
            p += 0x18;
        }
        if (c <= 0)
            col = 1;
    }
    if (buttons & 4) {
        if (++col >= 2)
            col = 1;
    }
    if (buttons & 1) {
        row = 0;
        if (self->count <= 0)
            row = 1;
    }
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & 0x100) {
        if (col == 0)
            action = 1;
        if (col == 1)
            action = 2;
    }
    if (pressed & 0x200) {
        action = 2;
    }
    if (row != self->row || col != self->col) {
        int base = self->frameBase;
        void* object = self->object;
        float frame;
        if (row == 0) {
            frame = 1.0f + (float)base;
        } else {
            frame = 8.0f + (float)col;
        }
        setFrameNode__8MuObjectFf(object, frame);
        setFrameVisible__8MuObjectFf(object, frame);
        self->row = row;
        self->col = col;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    }
    switch (action) {
    case 1:
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0x13, -1, 0, 0, -1);
        break;
    case 2:
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 2, -1, 0, 0, -1);
        break;
    }
    return action;
}
}
}

void muCollectXchgWndTask::mainStepLibOpenInit() {
    if (m_exchange->_requestJob(4, 0)) {
        m_libState = 1;
    } else {
        m_libState = 2;
    }
}

int muCollectXchgWndTask::mainStepLibOpenMain() {
    if (m_libState == 2) {
        m_unk77C = 3;
        m_unk780 = 0;
        m_unk774 = 1;
        return 0xD;
    }
    nteExchange* exchange = m_exchange;
    if (!exchange->m_jobDone) {
        return m_stepResult;
    }
    if (exchange->m_result != 0) {
        return m_stepResult;
    }
    return 1;
}

void muCollectXchgWndTask::mainStepCheckStatusInit() {
    m_exchange->check_getStatus(1);
    m_statusWait = 2;
}

int muCollectXchgWndTask::mainStepCheckStatusMain() {
    m_statusWait--;
    if (m_statusWait >= 0) {
        return m_stepResult;
    }
    return 3;
}

void muCollectXchgWndTask::mainStepWrongDataInit() {
    m_wnd = fn_800BEEB8(0, m_msg->getBinary(), m_msgId, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectXchgWndTask::mainStepWrongDataMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 0xE;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepLoadWifiDataInit() {
    m_dataLoadTask = muWifiDataLoadTask::create(m_resFile, m_scnGroup, m_msgData, m_priority + 3);
}

// TODO: clean up, give variables real names
namespace jj_9808 {
struct Class_27C_base { char pad[0x3c]; };
class Class_27C : public Class_27C_base {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void initProc__18muCollectionViewerFv();
    char padding[8];
    int result;
    char padding2[4];
    int state;
};

struct Viewer {
    char pad0[0x124];
    int state;
    char pad1[0x634];
    int value75c;
    int value760;
    int value764;
    int value768;
    unsigned short value76c;
    char pad2[2];
    Class_27C* dialog;
    char pad3[4];
    int value778;
};

extern "C" {
int makeAttachData__20muCollectXchgWndTaskFv(Viewer*, unsigned short*, int*, int*, int);
void dispDataPoint__20muCollectXchgWndTaskFv(Viewer*, unsigned short, unsigned short);
unsigned short getRemainSendPoint__11nteExchangeFv();

int mainStepLoadWifiDataMain__20muCollectXchgWndTaskFv(Viewer* self) {
    Class_27C* dialog = self->dialog;
    if (dialog->state == 5) {
        int result = dialog->result;
        dialog->initProc__18muCollectionViewerFv();
        self->dialog = 0;
        if (result == 1)
            return 14;
        int value = makeAttachData__20muCollectXchgWndTaskFv(self, &self->value76c, &self->value764, &self->value768, self->value75c);
        self->value760 = value;
        if (value == 0) {
            self->value778 = 9;
            return 2;
        }
        dispDataPoint__20muCollectXchgWndTaskFv(self, self->value76c, getRemainSendPoint__11nteExchangeFv());
        if (getRemainSendPoint__11nteExchangeFv() < self->value76c) {
            self->value778 = 12;
            return 2;
        }
        return 4;
    }
    return self->state;
}
}
}

void muCollectXchgWndTask::mainStepMakeFriendListInit() {
    m_exchange->_requestJob(1, 0);
}

// TODO: clean up, give variables real names
namespace jj_9904 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 friend_getName__15nteWiiConnect24FUl(void*, u32);
void* memset(void*, int, u32);
void* memcpy(void*, const void*, u32);

s32 mainStepMakeFriendListMain__20muCollectXchgWndTaskFv(void* self)
{
    u8* item = (u8*)self;
    if (*(u8*)(*(u8**)(item + 0x730) + 0x8C)) {
        u8* dst = item + 0x12C;
        u32 i = 0;
        while (i < *(u32*)(*(u8**)(item + 0x730) + 0x10) && (s32)i < 0x40) {
            memset(dst, 0, 0x16);
            memcpy(dst, (const void*)friend_getName__15nteWiiConnect24FUl(*(void**)(item + 0x730), i), 0x14);
            ++i;
            dst += 0x18;
        }
        *(u32*)(item + 0x72C) = i;
        return 5;
    }
    return *(s32*)(item + 0x124);
}
}
}

void muCollectXchgWndTask::mainStepAppearInit() {
    int index = m_topFriend;
    for (int i = 0; i < 7 && index < m_numFriend; i++, index++) {
        char name[0x30];
        Message::utf16to8(name, m_friends[index].m_name);
        m_msg->printf(i + 4, name);
        m_objs[2 + i]->setFrameMatCol(m_friends[index].m_selected ? 1.0f : 0.0f);
    }
    if (m_numFriend <= 0) {
        m_unk748 = 1;
        m_unk74C = 1;
    } else {
        m_unk748 = 0;
        m_cursor = 0;
    }
    int row = m_unk748;
    int col = m_unk74C;
    int cursor = m_cursor;
    MuObject* object = m_objs[9];
    float frame;
    if (row == 0) {
        frame = 1.0f + cursor;
    } else {
        frame = 8.0f + col;
    }
    object->setFrameNode(frame);
    object->setFrameVisible(frame);
    m_scnGroup->Insert(m_scnGroup->Size(), m_expands[0]);
    m_objs[0]->setFrameNode(0.0f);
    m_objs[0]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
}

int muCollectXchgWndTask::mainStepAppearMain() {
    if (m_objs[0]->isNodeAnimFinished()) {
        int step = 7;
        if (m_numFriend <= 0) {
            step = 6;
        }
        return step;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepNoFriendInit() {
    m_wnd = fn_800BEEB8(0, m_msg->getBinary(), 0xB, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectXchgWndTask::mainStepNoFriendMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 7;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepSelectingInit() {
    if (m_numFriend > 0) {
        return;
    }
    m_unk748 = 1;
    m_unk74C = 1;
}

// TODO: clean up, give variables real names
namespace jj_9CA8 {

extern "C" {
extern gfPadSystem* g_gfPadSystem;
int selectFriendList__20muCollectXchgWndTaskFv(void*);
int selectCommand__20muCollectXchgWndTaskFv(void*);
int getSysPadStatus__11gfPadSystemFiP11gfPadStatus(gfPadSystem*, int, gfPadStatus*);
}

struct Self {
    char pad0[0x124];
    int f124;
    char pad128[0x748 - 0x128];
    int state;
};

extern "C" int mainStepSelectingMain__20muCollectXchgWndTaskFv(Self* self) {
    gfPadStatus status;
    int r;

    r = getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);

    switch (self->state) {
    case 0:
        r = selectFriendList__20muCollectXchgWndTaskFv(self);
        break;
    case 1:
        r = selectCommand__20muCollectXchgWndTaskFv(self);
        break;
    }

    switch (r) {
    case 1:
        return 10;
    case 2:
        return 8;
    case 3:
        return 9;
    default:
        return self->f124;
    }
}
}

void muCollectXchgWndTask::mainStepCancelConfirmInit() {
    m_wnd = fn_800BEEB8(1, m_msg->getBinary(), 6, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectXchgWndTask::mainStepCancelConfirmMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        m_wnd = NULL;
        int step = 7;
        if (selected != 0) {
            step = 0xE;
        }
        return step;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepSendOverInit() {
    m_wnd = fn_800BEEB8(0, m_msg->getBinary(), 8, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectXchgWndTask::mainStepSendOverMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 7;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepSendConfirmInit() {
    m_wnd = fn_800BEEB8(1, m_msg->getBinary(), 7, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectXchgWndTask::mainStepSendConfirmMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        m_wnd = NULL;
        int step = 7;
        if (selected != 0) {
            step = 0xB;
        }
        return step;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepSendInit() {
    u8* entry;
    nteExchange* exchange = m_exchange;
    exchange->mail_ClearSendTo();
    fn_8014E6A8(exchange, m_unk760, m_unk764);
    fn_8014E6B4(exchange, m_unk768);
    entry = (u8*)this;
    for (int i = 0; i < m_numFriend; i++) {
        if (entry[0x142] != 0) {
            exchange->mail_AddSendTo(exchange->friend_getWiiID(i));
        }
        entry += 0x18;
    }
    exchange->_requestJob(2, 0);
}

int muCollectXchgWndTask::mainStepSendMain() {
    nteExchange* exchange = m_exchange;
    if (!exchange->m_jobDone) {
        return m_stepResult;
    }
    if (exchange->m_result == 0) {
        return 0xC;
    }
    m_msgId = 9;
    return 2;
}

void muCollectXchgWndTask::mainStepSendCompleteInit() {
    m_wnd = fn_800BEEB8(0, m_msg->getBinary(), 0xA, m_resFile, m_scnGroup, m_priority + 3, 0, 0x2A, 0x2B, 0, 0, 0xF0);
    m_wnd->unk128 = 0x1EF3;
    gmSysSaveTask::create(0x2E);
    gmResetAutosaveDirtyFlag();
}

int muCollectXchgWndTask::mainStepSendCompleteMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 0xE;
    }
    return m_stepResult;
}

// TODO: clean up, give variables real names
namespace jj_A1B4 {

struct Entry6A0 {
    unsigned char key;
    int value;
};

extern "C" gfTask* fn_800BEEB8(int, void*, int, int, int, int, int, int, int, int, int, int);
extern "C" void dispSubMsg__15muNoticeWndTaskFPCc(gfTask*, const char*);
extern "C" const Entry6A0 lbl_6_rodata_6A0[5] = {
    { 1, 0x56 },
    { 2, 0x57 },
    { 3, 0x58 },
    { 5, 0x5A },
    { 6, 0x5B },
};

static inline int lookupId(int kind) {
    int id = 0x59;
    for (int i = 0; i < 5; i++) {
        if (kind == lbl_6_rodata_6A0[i].key) {
            id = lbl_6_rodata_6A0[i].value;
            break;
        }
    }
    return id;
}

extern "C" void mainStepErrorInit__20muCollectXchgWndTaskFv(void* p) {
    char* self = (char*)p;
    gfTask* task = *(gfTask**)(self + 0x750);
    if (task) {
        task->exit();
        *(gfTask**)(self + 0x750) = 0;
    }
    *(gfTask**)(self + 0x750) = fn_800BEEB8(0, *(void**)(self + 0x78), lookupId(*(int*)(self + 0x77c)), *(int*)(self + 0x754), *(int*)(self + 0x70), *(int*)(self + 0x758) + 3, 0, 0x2a, 0x2b, 0, 0, 0xf0);
    if (*(int*)(self + 0x780)) {
        unsigned long size;
        char* data;
        char buffer[128];
        Message::getPrintIndexData(*(void**)(self + 0x78), 0x13, &data, &size);
        memcpy(buffer, data, size);
        size += sprintf(buffer + size, "%06d", *(int*)(self + 0x780));
        dispSubMsg__15muNoticeWndTaskFPCc(*(gfTask**)(self + 0x750), buffer);
    }
}
}

int muCollectXchgWndTask::mainStepErrorMain() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 0xE;
    }
    return m_stepResult;
}

void muCollectXchgWndTask::mainStepLeaveInit() {
    m_scnGroup->Remove(m_expands[0]);
}

int muCollectXchgWndTask::mainStepLeaveMain() {
    return 0xF;
}

muCollectXchgWndCB::~muCollectXchgWndCB() { }

void muCollectXchgWndCB::notify_Error(int kind, int unk, int code) {
    m_kind = kind;
    m_code = code;
}
