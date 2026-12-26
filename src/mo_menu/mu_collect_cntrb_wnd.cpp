#include <gf/gf_task.h>
#include <memory.h>
#include <mu/mu_collect_cntrb_wnd.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <mu/wifi/mu_wifi_data_load_task.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <StaticAssert.h>
#include <types.h>

// (module sora_menu_collect_viewer) Its functions have no names in the map of the module (the names here are made of the
// address of the function).
// something of the save data that the window asks about (HYPOTHESIS: if the contribution is already made)
extern "C" int isInfinityContribute__15nteContributionFv();

#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <string.h>
#include <gf/gf_pad_system.h>
#include <snd/snd_system.h>
#include <ms/ms_message.h>
#include <stdio.h>

// TODO: clean up, give variables real names
namespace jj_A3B4 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* __ct__21muCollectCntrbWndTaskFv(void*);
extern "C" void fn_6_A6BC(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);

extern "C" void* fn_6_A3B4(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h, void* i) {
    void* p = __nw__FUlQ25Heaps8HeapType(0x268, 0x2a);
    if (p)
        p = __ct__21muCollectCntrbWndTaskFv(p);
    fn_6_A6BC(p, a, b, c, d, e, f, g, h, i);
    return p;
}
}

muCollectCntrbWndTask::muCollectCntrbWndTask()
    : gfTask("MuCollectCntrbWnd", Category_Menu, 0xF, 8, true), m_scnGroup(NULL), m_msg(NULL), m_msgData(NULL), m_state(7),
      m_prevState(0xE), m_contribution(NULL), m_unk134(0), m_unk138(0), m_padNo(0), m_wnd(NULL), m_resFile(NULL), m_unk14C(0),
      m_dataLoadTask(NULL), m_unk154(0), m_unk158(0), m_unk15C(0), m_unk160(0) {
    m_flag261 = 0;
    m_context = NULL;
    unk2C_b1 = false;
    m_group70 = NULL;
    for (int i = 0; i < 12; i++) {
        m_objects[i] = NULL;
    }
    memset(m_name0, 0, sizeof(m_name0));
    memset(m_name1, 0, sizeof(m_name1));
    memset(m_name2, 0, sizeof(m_name2));
}

extern "C" void free__13gfHeapManagerFPv(void*);
extern "C" void __dt__15nteContributionFv(void*, int);
// Empty function of main.dol that sits among those of ntFriendInfo (what it is the destructor of is unknown).
extern "C" void fn_8014C960();

muCollectCntrbWndTask::~muCollectCntrbWndTask() {
    if (m_wnd) {
        m_wnd->exit();
    }
    if (m_unk14C) {
        free__13gfHeapManagerFPv(reinterpret_cast<void*>(m_unk14C));
    }
    if (m_contribution) {
        __dt__15nteContributionFv(m_contribution, 1);
    }
    if (m_msg) {
        delete m_msg;
    }
    if (m_group70) {
        m_group70->Destroy();
    }
    for (int i = 0; i < 12; i++) {
        if (m_objects[i]) {
            delete m_objects[i];
        }
    }
    if (m_dataLoadTask) {
        m_dataLoadTask->exit();
    }
    fn_8014C960();
}

// TODO: clean up, give variables real names
namespace jj_A6BC {
struct Entry { const char* name; unsigned char first, last, argument, pad; };
struct Anim { char pad[0x18]; void* controller; };
struct Object { char pad[0x10]; void* model; Anim* anim; };
struct Menu {
    char pad0[0x40]; Object* objects[12];
    nw4r::g3d::ScnMdlExpand* scenes[4];
    char pad80[0xa8]; int state; char pad12c[4]; void* manager;
    char pad134[0x10]; int arg7; int offset;
    char pad14c[8]; int error; int error2;
    char pad15c[0x108]; void* context;
};
class Controller {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f10(float);
};
extern "C" {
void fn_6_AB48(Menu*, Entry*, int, void*, int, int);
void fn_6_AC44(Menu*, void*, int, int);
void* __ct__15nteContributionFQ25Heaps8HeapType(void*, int);
void fn_800B96E8(void*, int);
void changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
void __ct__10nteSectionFv(void*);
void __dt__10nteSectionFv(void*, int);
int setSection__10nteSectionFP14nteSectionData(void*, int);
int getStateType__10nteSectionFv(void*);
int isAbleToContribute__15nteContributionFv();
}
extern const Entry sSendModels[3];
extern unsigned char sSceneModel[4];
extern const Entry sKeyModels[8];
extern const Entry sWaitModel[1];
extern "C" void fn_6_A6BC(Menu* self, char* context, void* a2, void* a3, void* a4, void* a5, int a6, int a7, int a8, int offset) {
    int temp[2];
    int i;
    int count;
    unsigned char* data;
    void* heap;
    int failed;
    self->scenes[1] = (nw4r::g3d::ScnMdlExpand*)a8;
    self->arg7 = a7;
    self->context = context;
    failed = 0;
    self->offset = offset;
    *(int*)((char*)self + 0x7c) = a6;
    fn_6_AB48(self, (Entry*)sSendModels, 3, a2, offset, 0x2b);
    data = (unsigned char*)((unsigned long)sSceneModel | 0); // MATCH-ONLY: keeps the table address in a register
    heap = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2b);
    count = data[1] - data[0];
    if (count <= 0) count = 1;
    for (i = 0; i < count; i++) {
        nw4r::g3d::ScnMdlExpand* mdl = nw4r::g3d::ScnMdlExpand::Construct((MEMAllocator*)heap, 0, data[3], (nw4r::g3d::ScnMdl*)self->objects[data[2] + i]->model);
        self->scenes[data[0] + i] = mdl;
    }
    fn_6_AB48(self, (Entry*)sKeyModels, 8, a3, offset, 0x2b);
    fn_6_AB48(self, (Entry*)sWaitModel, 1, a4, offset, 0x2b);
    fn_6_AC44(self, a5, 0x2a, 0x2b);
    void* p = operator new(0x390, (Heaps::HeapType)0x2a);
    if (p) p = __ct__15nteContributionFQ25Heaps8HeapType(p, 0x2b);
    self->manager = p;
    fn_800B96E8((char*)self + 0x80, 0xf0);
    Object* obj1 = self->objects[1];
    Object* obj2 = self->objects[2];
    self->scenes[0]->PushBack((nw4r::g3d::ScnObj*)obj1->model, "pos00");
    changeAnimN__8MuObjectFiUlbb(obj1, 1, 3, 0, 0);
    ((Controller*)obj1->anim->controller)->f10(1.0f);
    changeAnimN__8MuObjectFiUlbb(obj2, 1, 1, 0, 0);
    ((Controller*)obj2->anim->controller)->f10(1.0f);
    __ct__10nteSectionFv(temp);
    int ok;
    if (!setSection__10nteSectionFP14nteSectionData(temp, *(int*)(context + 0xe4))) {
        __dt__10nteSectionFv(temp, -1);
        ok = 0;
    } else if (getStateType__10nteSectionFv(temp)) {
        __dt__10nteSectionFv(temp, -1);
        ok = 0;
    } else {
        __dt__10nteSectionFv(temp, -1);
        ok = 1;
    }
    if (!ok) {
        self->error2 = 0;
        failed = 1;
        self->error = 14;
    } else if (!isAbleToContribute__15nteContributionFv()) {
        self->error2 = 0;
        failed = 1;
        self->error = 13;
    }
    int state = 0;
    if (failed) state = 11;
    self->state = state;
}

extern const Entry sSendModels[3] = {
    { "MenColSend0000_TopN", 0, 0, 0, 0 },
    { "MenColSend0001_TopN", 1, 1, 2, 0 },
    { "MenColSend0002_TopN", 2, 2, 1, 0 },
};
// BYTES: a table in .rodata that the compiler does not know to be constant (it reloads it each turn of the loop).
#pragma section ".rodata" ".rodata"
__declspec(section ".rodata") unsigned char sSceneModel[4] = { 0, 0, 0, 8 };
extern const Entry sKeyModels[8] = {
    { "MenSelchrWbase", 3, 3, 3, 0 },
    { "MenSelchrWhiragana", 4, 4, 4, 0 },
    { "MenSelchrWkatakana", 5, 5, 4, 0 },
    { "MenSelchrWalphabet", 6, 6, 4, 0 },
    { "MenSelchrWnumber", 7, 7, 4, 0 },
    { "MenSelchrWeurope", 8, 8, 4, 0 },
    { "MenSelchrWcursor", 9, 9, 5, 0 },
    { "MenSelchrWline", 10, 10, 6, 0 },
    };
extern const Entry sWaitModel[1] = { { "InfCmnWait_TopN", 11, 11, 8, 0 } };
}

// TODO: clean up, give variables real names
namespace jj_A970 {

struct Obj {
    int type;
    int pad4;
    virtual void destroy(int);
    char* data;
};

struct Owner {
    char pad[0xE4];
    int value;
};

extern "C" {
void __ct__10nteSectionFv(void*);
void __dt__10nteSectionFv(void*, int);
void setSection__10nteSectionFP14nteSectionData(void*, int);
void __ct__7nteFileFQ25Heaps8HeapType(void*, int);
void __dt__7nteFileFv(void*, int);
void makeFile__7nteFileFPUc(void*, void*);
void addSection__7nteFileFP14nteSectionData(void*, int);
int getDataFileSize__7nteFileFv(void*);
int getData__10nteSectionFv(void*);
Obj* extractData__10nteSectionFQ25Heaps8HeapType(void*, int);
u64 getCreated__10nteSectionFv(void*);
void createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(void*, void*, u64, int, int, int);
}

extern "C" void* fn_6_A970(void* unused, int* out1, int* out2,
                            Owner* owner, void* arg4, void* arg5) {
    char writer[0xB4];
    char source[8];
    char target[8];
    Obj* obj;
    void* res;
    int size;

    __ct__10nteSectionFv(source);
    __ct__10nteSectionFv(target);
    __ct__7nteFileFQ25Heaps8HeapType(writer, 0x2B);
    setSection__10nteSectionFP14nteSectionData(source, owner->value);
    obj = extractData__10nteSectionFQ25Heaps8HeapType(source, 0x2B);

    switch (obj->type) {
    case 1:
        memcpy(obj->data, arg4, 0xA);
        memcpy(obj->data + 0xA, arg5, 0x28);
        arg5 = (void*)1;
        break;
    case 2:
        memcpy(obj->data, arg4, 0xA);
        memcpy(obj->data + 0xA, arg5, 0x28);
        arg5 = (void*)0;
        break;
    case 3:
        memcpy(obj->data, arg4, 0xA);
        memcpy(obj->data + 0xA, arg5, 0x28);
        arg5 = (void*)2;
        break;
    }

    createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(target, obj, getCreated__10nteSectionFv(source), 0x2B, 2, 0);
    if (obj != 0) {
        obj->destroy(1);
    }
    addSection__7nteFileFP14nteSectionData(writer, getData__10nteSectionFv(target));
    size = getDataFileSize__7nteFileFv(writer);
    res = gfHeapManager::alloc((Heaps::HeapType)0x2B, size, 0x20);
    makeFile__7nteFileFPUc(writer, res);
    *out1 = size;
    *out2 = (int)arg5;
    __dt__7nteFileFv(writer, -1);
    __dt__10nteSectionFv(target, -1);
    __dt__10nteSectionFv(source, -1);
    return res;
}
}

// TODO: clean up, give variables real names
namespace jj_AB48 {
struct MuObject {
    char pad[0x14];
    void* animation;
};

struct Entry {
    const char* name;
    unsigned char first, last, argument, pad;
};

struct Menu {
    char pad[0x40];
    MuObject* objects[1];
};

extern "C" {

void* create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
    void*, const char*, int, void*, int);
void changeAnimN__8MuObjectFPCc(void*, const char*);
void setUpdateRate__16gfModelAnimationFf(void*, float);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
}

extern "C" void fn_6_AB48(Menu* self, Entry* entries, int count,
                         void* resourceFile, int offset, int heap) {
    int num;
    int i = 0;
    int j;
    Entry* entry = entries;
    MuObject* object;
    const char* name;
    char animationName[0x40];

    while (i < count) {
        num = 1;
        if (entry->first < entry->last)
            num = entry->last - entry->first;

        j = 0;
        while (j < num) {
            object = (MuObject*)create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                resourceFile, entry->name, entry->argument + offset, 0, heap);
            name = entry->name;
            self->objects[entry->first + j] = object;
            strcpy(animationName, name);
            strcat(animationName, "__0");
            changeAnimN__8MuObjectFPCc(object, animationName);
            if (object->animation)
                setUpdateRate__16gfModelAnimationFf(object->animation, 0.0f);
            ++j;
        }
        ++i;
        ++entry;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_AC44 {

struct CollectViewer {
    char pad00[0x40];
    MuObject* objects[12];
    char pad70[8];
    MuMsg* msg;
};

extern "C" {
MuMsg* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, HeapType, u32);
void setFontWidthModeFixed__5MuMsgFUlf(MuMsg*, u32, float);
void setFontType__5MuMsgFUlUl(MuMsg*, u32, u32);
}

extern "C" void fn_6_AC44(CollectViewer* self, void* data, HeapType heap, u32 heap2) {
    MuObject* obj;
    MuMsg* msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(3, heap, heap2);
    self->msg = msg;
    msg->allocMsgBuf(0x100, 5);
    msg->setMsgData(data);

    obj = self->objects[0];
    msg->attachScnMdlSimple(0, obj->m_sceneModel, 0, 0.0625f);
    msg->setAlignMode(0, MuMsg::Align_Left);
    msg->setFontColor(0, 0, 0, 0, 0xff);
    setFontWidthModeFixed__5MuMsgFUlf(msg, 0, 30.0f);
    setFontType__5MuMsgFUlUl(msg, 0, 1);

    msg->attachScnMdlSimple(1, obj->m_sceneModel, 1, 0.0625f);
    msg->setAlignMode(1, MuMsg::Align_Left);
    msg->setFontColor(1, 0, 0, 0, 0xff);
    setFontWidthModeFixed__5MuMsgFUlf(msg, 1, 30.0f);
    setFontType__5MuMsgFUlUl(msg, 1, 1);

    msg->attachScnMdlSimple(2, obj->m_sceneModel, 2, 0.0625f);
    msg->printIndex(2, 4);
    msg->attachScnMdlSimple(3, obj->m_sceneModel, 3, 0.0625f);
    msg->printIndex(3, 5);

    msg->attachScnMdlSimple(4, self->objects[3]->m_sceneModel, 0, 0.0625f);
    setFontType__5MuMsgFUlUl(msg, 4, 1);
    msg->setAlignMode(4, MuMsg::Align_Left);
    setFontWidthModeFixed__5MuMsgFUlf(msg, 4, 28.0f);
}
}

// The functions of the steps. HYPOTHESIS: the step machine is a table of plain functions (the original has the table in .rodata
// with the member functions and the free functions of this unit, as entries).
typedef int (*StepMainFunc)(muCollectCntrbWndTask*);
typedef void (*StepInitFunc)(muCollectCntrbWndTask*);
struct CntrbStepFuncs {
    StepInitFunc m_init;
    StepMainFunc m_main;
};
// BYTES: the table holds the addresses of the member functions as plain functions, so they are named by their mangled names.
extern "C" {
void fn_6_AFAC(muCollectCntrbWndTask*);
int fn_B0B8__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_B0FC__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_6_B100(muCollectCntrbWndTask*);
void fn_6_B404(muCollectCntrbWndTask*);
int fn_B4A8__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_B4EC__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_6_B514(muCollectCntrbWndTask*);
void fn_B6E0__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_6_B70C(muCollectCntrbWndTask*);
void fn_B758__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_B7CC__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_B820__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_B8A4__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_B910__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_6_B954(muCollectCntrbWndTask*);
void fn_6_B9CC(muCollectCntrbWndTask*);
int fn_6_BB34(muCollectCntrbWndTask*);
void fn_6_BC2C(muCollectCntrbWndTask*);
int fn_BCA8__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_6_BCFC(muCollectCntrbWndTask*);
int fn_BD70__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_6_BDDC(muCollectCntrbWndTask*);
int fn_BF0C__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
void fn_BF60__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
int fn_BF7C__21muCollectCntrbWndTaskFv(muCollectCntrbWndTask*);
}

static const CntrbStepFuncs sStepFuncs[14] = {
    { fn_6_AFAC, fn_B0B8__21muCollectCntrbWndTaskFv },
    { fn_B0FC__21muCollectCntrbWndTaskFv, fn_6_B100 },
    { fn_6_B404, fn_B4A8__21muCollectCntrbWndTaskFv },
    { fn_B4EC__21muCollectCntrbWndTaskFv, fn_6_B514 },
    { fn_B6E0__21muCollectCntrbWndTaskFv, fn_6_B70C },
    { fn_B758__21muCollectCntrbWndTaskFv, fn_B7CC__21muCollectCntrbWndTaskFv },
    { fn_B820__21muCollectCntrbWndTaskFv, fn_B8A4__21muCollectCntrbWndTaskFv },
    { fn_B910__21muCollectCntrbWndTaskFv, fn_6_B954 },
    { fn_6_B9CC, fn_6_BB34 },
    { fn_6_BC2C, fn_BCA8__21muCollectCntrbWndTaskFv },
    { fn_6_BCFC, fn_BD70__21muCollectCntrbWndTaskFv },
    { fn_6_BDDC, fn_BF0C__21muCollectCntrbWndTaskFv },
    { fn_BF60__21muCollectCntrbWndTaskFv, fn_BF7C__21muCollectCntrbWndTaskFv },
    { NULL, NULL },
};

void muCollectCntrbWndTask::processDefault() {
    fn_800B9984(&m_controller);
    if (m_prevState != m_state) {
        if (sStepFuncs[m_stateIndex].m_init != NULL) {
            sStepFuncs[m_stateIndex].m_init(this);
        }
        m_prevState = m_state;
    }
    if (sStepFuncs[m_stateIndex].m_main != NULL) {
        m_state = sStepFuncs[m_stateIndex].m_main(this);
    }
}

// TODO: clean up, give variables real names
namespace jj_AECC {
extern "C" void init__19MuSelctChrNameEntryFPvPQ34nw4r3g3d6ScnMdlP8MuObjectPP8MuObjectP8MuObjectP8MuObjectiP5MuMsgib(void*, int, int, MuObject*, void*, MuObject*, int, int, MuMsg*, int, int);
struct Viewer {
 char pad[0x4c];
 MuObject* obj1;
 char field50[0x14];
 MuObject* obj2;
 int field68;
 char pad6c[4];
 int field70;
 int field74;
 MuMsg* msg;
 char pad7c[0x128];
};
extern "C" void fn_6_AECC(Viewer* self, int flag) {
 float frame;
 int a, b;
 MuMsg* c;
 int d;
 if (flag) {
  frame = 1.0f;
  a = 0;
  b = 1;
  c = 0;
  d = 1;
  self->msg->printf(4, "");
 } else {
  a = self->field68;
  c = self->msg;
  b = 4;
  frame = 0.0f;
  d = 0;
 }
 self->obj1->setFrameVisible(frame);
 self->obj2->setFrameVisible(frame);
 init__19MuSelctChrNameEntryFPvPQ34nw4r3g3d6ScnMdlP8MuObjectPP8MuObjectP8MuObjectP8MuObjectiP5MuMsgib((char*)self + 0x1a4, self->field74, self->field70, self->obj1, self->field50, self->obj2, a, b, c, 0, d);
}
}

// TODO: clean up, give variables real names
namespace jj_AFAC {
extern "C" void printf__5MuMsgFUlPCce(void*, unsigned long, const char*, ...);
extern "C" void setFrameNode__8MuObjectFf(void*, float);
extern "C" void setFrameVisible__8MuObjectFf(void*, float);
extern "C" int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
struct Display {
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
    virtual void call(void*, void*);
    char pad[0xe4 - 4];
    void* value;
};
struct ViewerData {
    char pad0[0x40];
    void* object40;
    void* object44;
    char pad48[0x70 - 0x48];
    void* object70;
    Display* object74;
    void* msg;
    char pad7c[0x134 - 0x7c];
    int mode;
    int extra;
    char pad13c[0x164 - 0x13c];
    char text0[0x15];
    char text1[1];
};
extern "C" void fn_6_AFAC(ViewerData* self) {
    printf__5MuMsgFUlPCce(self->msg, 0, self->text0);
    printf__5MuMsgFUlPCce(self->msg, 1, self->text1);
    int mode = self->mode;
    int extra = self->extra;
    void* object = self->object44;
    float frame = 1.0f + (float)mode;
    if (mode == 2) {
        frame += (float)extra;
    }
    setFrameNode__8MuObjectFf(object, frame);
    setFrameVisible__8MuObjectFf(object, frame);
    Display* display = self->object74;
    display->call(display->value, self->object70);
    changeAnimN__8MuObjectFiUlbb(self->object40, 0, 1, 1, 0);
}
}

int muCollectCntrbWndTask::fn_B0B8() {
    if (m_objects[0]->isNodeAnimFinished()) {
        return 1;
    }
    return m_state;
}

void muCollectCntrbWndTask::fn_B0FC() { }

// TODO: clean up, give variables real names
namespace jj_B100 {

extern "C" {
extern gfPadSystem* g_gfPadSystem;
extern sndSystem* g_sndSystem;

int getSysPadStatus__11gfPadSystemFiP11gfPadStatus(gfPadSystem*, int, gfPadStatus*);
void setFrameNode__8MuObjectFf(void*, float);
void setFrameVisible__8MuObjectFf(void*, float);
int playSE__9sndSystemF5SndIDiiii(sndSystem*, int, int, int, int, int);
int getAButtonPushedControllerID__16muMenuControllerFv();
int strlenUtf8__14msTagProcessorFPCci(void*, int);

struct Menu {
    char pad0[0x44];
    void* object;
    char pad48[0x48];
    u32 buttons;
    char pad94[0x94];
    int state;
    char pad12c[8];
    int row;
    int column;
    int accepted;
    char pad140[0x121];
    u8 mode;
};

int fn_6_B100(Menu* self) {
    gfPadStatus status;
    int action = 0;
    int row = self->row;
    int column = self->column;
    u32 buttons = self->buttons;

    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);

    if (buttons & 8) {
        if (--row < 0)
            row = 0;
    }
    if (buttons & 4) {
        if (++row >= 3)
            row = 2;
    }
    if (row == 2) {
        if (buttons & 1) {
            if (--column < 0)
                column = 0;
        }
        if (buttons & 2) {
            if (++column >= 2)
                column = 1;
        }
    }

    if (row != self->row || column != self->column) {
        self->row = row;
        self->column = column;
        void* object = self->object;
        float frame = 1.0f + row;
        if (row == 2)
            frame += column;
        setFrameNode__8MuObjectFf(object, frame);
        setFrameVisible__8MuObjectFf(object, frame);
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    }

    if (status.m_buttonsPressedThisFrame.bits & 0x100) {
        self->accepted = getAButtonPushedControllerID__16muMenuControllerFv();
        switch (row) {
        case 0:
            action = 1;
            break;
        case 1:
            action = 2;
            break;
        case 2:
            action = 4;
            if (column == 0)
                action = 3;
            break;
        }
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x200)
        action = 4;

    int state;
    switch (action) {
    case 1:
        self->mode = 0;
        state = 2;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);
        break;
    case 2:
        self->mode = 1;
        state = 2;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);
        break;
    case 3:
        if (strlenUtf8__14msTagProcessorFPCci((char*)self + 0x164, 0x7FFF) > 0 &&
            strlenUtf8__14msTagProcessorFPCci((char*)self + 0x179, 0x7FFF) > 0) {
            state = 6;
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0x13, -1, 0, 0, -1);
        } else {
            state = 5;
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 3, -1, 0, 0, -1);
        }
        break;
    case 4:
        state = 10;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 2, -1, 0, 0, -1);
        break;
    default:
        state = self->state;
        break;
    }
    return state;
}
}
}

// TODO: clean up, give variables real names
namespace jj_B404 {

extern "C" {
void fn_6_AECC(void* self, int flag);
void open__19MuSelctChrNameEntryFPCcPci(void* self, const char* name, int a, int c);
int changeAnimN__8MuObjectFiUlbb(void* p, int a, int b, int c, int d);
}

extern "C" void fn_6_B404(char* self) {
    char buf[0x30];
    int a;
    int c;
    fn_6_AECC(self, *(unsigned char*)(self + 0x261));
    if (*(unsigned char*)(self + 0x261)) {
        strcpy(buf, self + 0x179);
        a = (int)(self + 0x238);
        c = 10;
    } else {
        strcpy(buf, self + 0x164);
        a = 0;
        c = 5;
    }
    *(int*)(self + 0x234) = *(int*)(self + 0x13c);
    open__19MuSelctChrNameEntryFPCcPci(self + 0x1a4, buf, a, c);
    changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0x40), *(unsigned char*)(self + 0x261) ? 3 : 1, 1, 1, 0);
}
}

int muCollectCntrbWndTask::fn_B4A8() {
    if (m_objects[0]->isNodeAnimFinished()) {
        return 3;
    }
    return m_state;
}

void muCollectCntrbWndTask::fn_B4EC() {
    if (m_flag261 == 0) {
        return;
    }
    m_group70->PushBack(m_objects[2]->m_sceneModel, "pos02");
}

// TODO: clean up, give variables real names
namespace jj_B514 {

extern "C" {
int main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(void*, gfPadStatus*, char*, int, int);
}

class ViewerTarget {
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
    virtual void setModel(nw4r::g3d::ScnMdl*);
};

extern "C" int fn_6_B514(unsigned char* self) {
    gfPadStatus pad;
    char text[0x30];
    int result = *(int*)(self + 0x128);
    int accepted = 0;

    g_gfPadSystem->getSysPadStatus(0xf0, &pad);
    pad.m_buttonsCurrentFrame2.bits = *(unsigned int*)(self + 0x88);
    pad.m_buttonsPressedThisFrame.bits = *(unsigned int*)(self + 0x8c);
    pad.m_buttonsPressedThisFrame2.bits = *(unsigned int*)(self + 0x90);

    switch (main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(self + 0x1a4, &pad, text, 1, 1)) {
    case 0:
        accepted = 1;
        result = 4;
        break;
    case 1:
        result = 4;
        break;
    case 2:
        if (self[0x261] != 0) {
            int value = *(int*)(self + 0x228);
            float frame;
            if (value < 10) {
                frame = (float)value;
            } else {
                frame = 19.0f;
            }
            (*(MuObject**)(self + 0x48))->setFrameNode(frame);
            (*(MuMsg**)(self + 0x78))->printf(1, (const char*)(self + 0x238));
        }
        break;
    case 0x7fffffff:
        break;
    default:
        break;
    }

    if (result != *(int*)(self + 0x128)) {
        if (accepted != 0) {
            if (self[0x261] != 0) {
                strcpy((char*)(self + 0x179), (const char*)(self + 0x238));
                (*(MuMsg**)(self + 0x78))->printf(1, (const char*)(self + 0x179));
            } else {
                strcpy((char*)(self + 0x164), text);
                (*(MuMsg**)(self + 0x78))->printf(0, (const char*)(self + 0x164));
            }
        } else if (self[0x261] != 0) {
            (*(MuMsg**)(self + 0x78))->printf(1, (const char*)(self + 0x179));
        }

        if (self[0x261] != 0) {
            (*(ViewerTarget**)(self + 0x70))->setModel(
                (*(MuObject**)(self + 0x48))->m_sceneModel);
        }
    }

    return result;
}
}

void muCollectCntrbWndTask::fn_B6E0() {
    m_objects[0]->changeAnimN(m_flag261 != 0 ? 4 : 2, 1, true, false);
}

// TODO: clean up, give variables real names
namespace jj_B70C {
extern "C" int isNodeAnimFinished__8MuObjectFv(void*);
extern "C" void close__19MuSelctChrNameEntryFv(void*);

struct MenuCollectViewer {
    unsigned char pad_000[0x40];
    void* resource;
    unsigned char pad_044[0xE4];
    int state;
    unsigned char pad_12C[0x78];
    unsigned char member_1A4;
};

extern "C" int fn_6_B70C(MenuCollectViewer* self) {
    if (isNodeAnimFinished__8MuObjectFv(self->resource)) {
        close__19MuSelctChrNameEntryFv(&self->member_1A4);
        return 1;
    }
    return self->state;
}
}

void muCollectCntrbWndTask::fn_B758() {
    m_wnd = fn_800BEEB8(0, m_msg->getBinary(), 0x10, m_resFile, m_scnGroup, m_priority + 7, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectCntrbWndTask::fn_B7CC() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 1;
    }
    return m_state;
}

void muCollectCntrbWndTask::fn_B820() {
    int msgId = 0x11 + (isInfinityContribute__15nteContributionFv() != 0);
    m_wnd = fn_800BEEB8(1, m_msg->getBinary(), msgId, m_resFile, m_scnGroup, m_priority + 7, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muCollectCntrbWndTask::fn_B8A4() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        m_wnd = NULL;
        int step = 1;
        if (selected != 0) {
            step = 7;
        }
        return step;
    }
    return m_state;
}

void muCollectCntrbWndTask::fn_B910() {
    m_dataLoadTask = muWifiDataLoadTask::create(m_resFile, m_scnGroup, m_msgData, m_priority + 7);
}

// TODO: clean up, give variables real names
namespace jj_B954 {
struct DialogBase {
    char padding[0x3C];
};

struct Dialog : DialogBase {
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void close();

    char padding1[8];
    int result;
    char padding2[4];
    int state;
};

struct Viewer {
    char padding0[0x128];
    int state;
    char padding1[0x24];
    Dialog* dialog;
};

extern "C" int fn_6_B954(Viewer* self) {
    Dialog* dialog = self->dialog;
    if (dialog->state == 5) {
        int result = dialog->result;
        dialog->close();
        self->dialog = 0;
        return result == 1 ? 12 : 8;
    }
    return self->state;
}
}

// TODO: clean up, give variables real names
namespace jj_B9CC {
extern "C" {
s32 fn_6_A970(char*, s32*, s32*, s32, void*, void*);
void upload__15nteContributionFlPvUl(s32, s32, s32, s32);
s32 fn_800BEEB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void setTrans__8MuObjectFP5Vec3f(void*, float*);
void setFrameTexSrt__8MuObjectFf(void*, float);
}
class Scene {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(void*, void*);
 virtual void f12(); virtual void f13(void*, void*);
};
class Controller {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(float);
};
extern "C" void fn_6_B9CC(char* self) {
    u16 buf2[6];
    u16 buf1[6];
    float vec[3];
    s32 a1c;
    s32 a18;
    void* obj;
    Message::utf8to16((wchar_t*)buf1, self + 0x164);
    Message::utf8to16((wchar_t*)buf2, self + 0x179);
    *(s32*)(self + 0x14C) = fn_6_A970(self, &a1c, &a18, *(s32*)(self + 0x264), buf1, buf2);
    upload__15nteContributionFlPvUl(*(s32*)(self + 0x130), a18, *(s32*)(self + 0x14C), a1c);
    *(s32*)(self + 0x140) = fn_800BEEB8(3, *(s32*)(*(char**)(self + 0x78) + 4), 0x13,
                                        *(s32*)(self + 0x144), *(s32*)(self + 0x74),
                                        *(s32*)(self + 0x148) + 7, 0, 0x2A,
                                        0x2B, 0, 0, 0xF0);
    obj = *(void**)(self + 0x6C);
    vec[0] = 0.0f;
    vec[1] = 10.0f;
    vec[2] = 0.0f;
    setTrans__8MuObjectFP5Vec3f(obj, vec);
    Scene* scene = *(Scene**)(self + 0x74);
    scene->f11(*(void**)((char*)scene + 0xE4), *(void**)((char*)obj + 0x10));
    ((MuObject*)obj)->setFrameNode(0.0f);
    setFrameTexSrt__8MuObjectFf(obj, 0.0f);
    (*(Controller**)(*(char**)((char*)obj + 0x14) + 0xc))->f8(1.0f);
    (*(Controller**)(*(char**)((char*)obj + 0x14) + 0x14))->f8(1.0f);
}
}

// TODO: clean up, give variables real names
namespace jj_BB34 {
extern "C" void exit__6gfTaskFv(void*);
extern "C" int exchangeDWCErrorCode__19muWifiInterfaceTaskFUl(int);
extern "C" int getErrorMsgID__19muWifiInterfaceTaskFi(int);

struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(int); };
struct Sub { char pad[0x10]; int f10; };
struct Data { char pad[0x34c]; unsigned char f34c; char p2[3]; int f350; char p3[0x378-0x354]; int f378; char p4[4]; unsigned int f380; };
struct Self {
    char pad[0x6c]; Sub* f6c; char p1[4]; VObj* f74; char p2[0x128-0x78];
    int f128; char p3[4]; Data* f130; char p4[0x140-0x134]; void* f140; char p5[0x154-0x144];
    int f154; int f158; int f15c; int f160;
};

extern "C" int fn_6_BB34(Self* self) {
    Data* d = self->f130;
    int r = self->f128;
    if (d->f34c) {
        exit__6gfTaskFv(self->f140);
        self->f140 = 0;
        self->f74->v13(self->f6c->f10);
        if (d->f350 != 0) {
            switch (d->f350) {
            case 1:
                break;
            case 3:
                self->f158 = 2;
                self->f160 = d->f380;
                if (d->f380 == 0x27e0) self->f154 = 0x18;
                else self->f154 = 0x17;
                break;
            case 2: {
                self->f158 = 1;
                int v = d->f378;
                self->f160 = v;
                self->f15c = exchangeDWCErrorCode__19muWifiInterfaceTaskFUl(v);
                self->f154 = getErrorMsgID__19muWifiInterfaceTaskFi(self->f15c);
                break;
            }
            }
            r = 11;
        } else {
            r = 9;
        }
    }
    return r;
}
}

// TODO: clean up, give variables real names
namespace jj_BC2C {
extern "C" int fn_800BEEB8(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);

extern "C" void fn_6_BC2C(void* self) {
    char* p = (char*)self;
    int* q = *(int**)(p + 0x78);
    int val = q[1];
    int r = fn_800BEEB8(0, val, 0x14, *(int*)(p + 0x144), *(int*)(p + 0x74), *(int*)(p + 0x148) + 7, 0, 0x2a, 0x2b, 0, 0, 0xf0);
    *(int*)(p + 0x140) = r;
    *(int*)((char*)r + 0x128) = 0x1ef3;
}
}

int muCollectCntrbWndTask::fn_BCA8() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 0xC;
    }
    return m_state;
}

// TODO: clean up, give variables real names
namespace jj_BCFC {
extern "C" int fn_800BEEB8(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);

extern "C" void fn_6_BCFC(char* p) {
    int r = fn_800BEEB8(1, *(int*)(*(int*)(p + 0x78) + 4), 0xf, *(int*)(p + 0x144), *(int*)(p + 0x74), *(int*)(p + 0x148) + 7, 0, 0x2a, 0x2b, 0, 0, 0xf0);
    *(int*)(p + 0x140) = r;
}
}

int muCollectCntrbWndTask::fn_BD70() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        m_wnd = NULL;
        int step = 1;
        if (selected != 0) {
            step = 0xC;
        }
        return step;
    }
    return m_state;
}

// TODO: clean up, give variables real names
namespace jj_BDDC {

extern "C" gfTask* fn_800BEEB8(int, void*, int, int, int, int, int, int, int, int, int, int);
extern "C" int haveErrorCode__19muWifiInterfaceTaskFi(int);
extern "C" void dispSubMsg__15muNoticeWndTaskFPCc(gfTask*, const char*);

extern "C" void fn_6_BDDC(void* p) {
    char* self = (char*)p;
    gfTask* task = *(gfTask**)(self + 0x140);
    if (task) {
        task->exit();
        *(gfTask**)(self + 0x140) = 0;
    }
    void* msg;
    if (*(int*)(self + 0x158) == 1)
        msg = *(void**)(self + 0x7c);
    else
        msg = *(void**)(*(char**)(self + 0x78) + 4);
    *(gfTask**)(self + 0x140) = fn_800BEEB8(0, msg, *(int*)(self + 0x154), *(int*)(self + 0x144), *(int*)(self + 0x74), *(int*)(self + 0x148) + 7, 0, 0x2a, 0x2b, 0, 0, 0xf0);
    int mode = *(int*)(self + 0x158);
    if ((unsigned)(mode - 1) <= 1) {
        if (mode == 1 ? haveErrorCode__19muWifiInterfaceTaskFi(*(int*)(self + 0x15c)) : 1) {
            unsigned long size;
            char* data;
            char buffer[128];
            Message::getPrintIndexData(*(void**)(self + 0x7c), 0x13, &data, &size);
            memcpy(buffer, data, size);
            size += sprintf(buffer + size, "%05d", *(int*)(self + 0x160));
            dispSubMsg__15muNoticeWndTaskFPCc(*(gfTask**)(self + 0x140), buffer);
        }
    }
}
}

int muCollectCntrbWndTask::fn_BF0C() {
    muNoticeWndTask* wnd = m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        m_wnd = NULL;
        return 0xC;
    }
    return m_state;
}

void muCollectCntrbWndTask::fn_BF60() {
    m_scnGroup->Remove(m_group70);
}

int muCollectCntrbWndTask::fn_BF7C() {
    return 0xD;
}

// HYPOTHESIS: six words that no code of the module reads (the last 0x18 bytes of the unit's .rodata): a constant of a
// function the linker dropped. 0x27E0 is the server result that fn_6_BB34 shows as message 0x18.
// BYTES: nothing references the table, so only force_active keeps it in the link, as the original .rodata has it.
#pragma force_active on
extern const u32 lbl_6_rodata_7E8[6] = {0x80, 0x27E0, 1, 8, 3, 1};
#pragma force_active reset
