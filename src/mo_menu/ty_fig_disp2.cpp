// MATCH-ONLY: the vectors of this unit are copied by the implicit assignment (words); see mt_vector.h.
#define MT_VEC2F_IMPLICIT_ASSIGN
#define MT_VEC2F_SET_INLINE
// MATCH-ONLY: register variables of the paired-single add and scale of prepareFigMdl.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_IMPLICIT_ASSIGN
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_photo.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <if/if_snap_save.h>
#include <memory.h>
#include <mt/mt_matrix.h>
#include <mu/mu_file_io_handle.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <stdio.h>
#include <ty/ty_fig_listmng.h>
#include <types.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_camera.h>
#include <nw4r/g3d/g3d_obj.h>
#include <string.h>
#include <it/it_manager.h>
#include <revolution/GX/GXTypes.h>
#include <revolution/MTX/mtx.h>
#include <gf/gf_pad_system.h>
#include <mt/mt_vector.h>
#include <gf/gf_pad_status.h>
#include <snd/snd_system.h>

// HYPOTHESIS: a pair that the figure menus keep two of in every unit (an id that is 0xFF while it is not used, and a
// state); the pairs are made when the unit starts.
struct muFigPair {
    int m_id;
    int m_state;

    muFigPair(int id, int state) : m_id(id), m_state(state) { }
};

static muFigPair s_pair0(0xFF, 0);
static muFigPair s_pair1(0xFF, 1);

// The trophy screen that shows one trophy and its stand (module sora_menu_main). The class is only described by the members
// the decompiled functions touch.
// Function names come from the sora_menu_main map.
// The scene that runs the screen (sora_scene, sc_ty_fig_disp2.cpp).
class scTyFigDisp2 {
public:
    void addMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void setAnmScn(nw4r::g3d::ResAnmScn* anm);
    void removeAnmScn();
};

class tyFigDisp2Task : public gfTask {
public:
    scTyFigDisp2* m_scene;                  // 0x40
    u8 m_bgNo;                              // 0x44
    u8 m_unk45[0x4C - 0x45];
    struct unk4C_t {
        u8 unk0 : 1;                        // HYPOTHESIS: set while the slot shows a trophy
        u8 unk0_1 : 7;
        int unk4;                           // HYPOTHESIS: the number of the trophy
        float unk8;                         // HYPOTHESIS: the place on the ground (x and z) and the turn of the trophy
        float unkC;
        float unk10;
    };
    unk4C_t unk4C[4];                             // 0x4C
    nw4r::g3d::ResFile unk9C;
    nw4r::g3d::ResFile unkA0;               // HYPOTHESIS: the file of the background
    nw4r::g3d::ResFile unkA4;
    nw4r::g3d::ResFile unkA8;
    void* unkAC;
    nw4r::g3d::ResFile m_resFile;           // 0xB0
    nw4r::g3d::ResFile unkB4[4];
    nw4r::g3d::ResFile unkC4[4];
    MuMsg* m_msg;                           // 0xD4
    tyFigListDataManager* m_list;           // 0xD8
    u8 m_unkDC[0xE8 - 0xDC];
    MuObject* unkE8[32];                    // 0xE8 backgrounds, trophies (4), stands (8), icons (13)
    nw4r::g3d::ScnMdlExpand* unk168[4];
    nw4r::g3d::ScnMdlExpand* unk178;
    nw4r::g3d::ScnMdlExpand* unk17C;
    nw4r::g3d::ScnMdlExpand* unk180;
    u8 m_unk184[0x18C - 0x184];
    nw4r::g3d::ScnGroup* unk18C;
    muMenuController unk190;
    int unk238;                             // HYPOTHESIS: the step
    int unk23C;
    int unk240;
    int m_figSlot;                          // 0x244
    int m_figIndex;                         // 0x248
    u8 m_unk24C[0x254 - 0x24C];
    int unk254;
    u8 unk258;
    u8 unk259;
    u8 m_unk25A[0x264 - 0x25A];
    muFileIOHandle unk264[11];
    muFileIOHandle m_handle;                // 0x290
    int unk294;
    muNoticeWndTask* m_wnd;                 // 0x298
    nw4r::g3d::ScnGroup* m_scnGroup;        // 0x29C
    void* m_figBuf[4];                      // 0x2A0
    void* m_bgBuf[2];                       // 0x2B0
    int m_bgSlot;                           // 0x2B8
    int unk2BC;                             // 0x2BC
    cmPhotoController::unk28_t unk2C0;
    u8 unk2E8;
    int unk2EC[4];
    int unk2FC;

    tyFigDisp2Task();
    static tyFigDisp2Task* create(int a, int b);

    static void mainStepInitialFigLoadInit(tyFigDisp2Task* task);
    static int mainStepInitialFigLoadMain(tyFigDisp2Task* task);
    static void mainStepNoFigureInit(tyFigDisp2Task* task);
    static int mainStepNoFigureMain(tyFigDisp2Task* task);
    static void mainStepSelCommandInit(tyFigDisp2Task* task);
    static int mainStepSelCommandMain(tyFigDisp2Task* task);
    static void mainStepInFigListInit(tyFigDisp2Task* task);
    static int mainStepInFigListMain(tyFigDisp2Task* task);
    static void mainStepLoadFigureInit(tyFigDisp2Task* task);
    static int mainStepLoadFigureMain(tyFigDisp2Task* task);
    static void mainStepMoveFigInit(tyFigDisp2Task* task);
    static int mainStepMoveFigMain(tyFigDisp2Task* task);
    static void mainStepClearFigInit(tyFigDisp2Task* task);
    static int mainStepClearFigMain(tyFigDisp2Task* task);
    static void mainStepOpenBGListInit(tyFigDisp2Task* task);
    static int mainStepOpenBGListMain(tyFigDisp2Task* task);
    static void mainStepInBGListInit(tyFigDisp2Task* task);
    static int mainStepInBGListMain(tyFigDisp2Task* task);
    static void mainStepLoadBGInit(tyFigDisp2Task* task);
    static int mainStepLoadBGMain(tyFigDisp2Task* task);
    static void mainStepCloseBGListInit(tyFigDisp2Task* task);
    static int mainStepCloseBGListMain(tyFigDisp2Task* task);
    static void mainStepAimInit(tyFigDisp2Task* task);
    static int mainStepAimMain(tyFigDisp2Task* task);
    static void mainStepSnapSaveInit(tyFigDisp2Task* task);
    static int mainStepSnapSaveMain(tyFigDisp2Task* task);
    static void mainStepExitConfirmInit(tyFigDisp2Task* task);
    static int mainStepExitConfirmMain(tyFigDisp2Task* task);

    void createModel();
    void changeBG(int bgNo, nw4r::g3d::ResFile* resFile);
    void setFigSlotIconCursorState(int slot, bool isOn);
    void dispCommandCursor(int row, int slot);
    void figureBlinkMain();
    void prepareFigMdl(int slot, int figId, nw4r::g3d::ResFile* resFile);
    void appearFig(int slot, int figId, nw4r::g3d::ResFile* resFile);
    int findFigAppearPosX(float* result, int index, float value);
    Matrix getFigStandNodeMatrix(int slot);
    void getStick(float* x, float* y);
    float getRotControl();
    int correctFig(Vec3f* outPos, int slot, float x, float z);
    s32 getCollisionArea(float* arg1, float* arg2, float* arg3, float* arg4);
    float getCorrectFigY(int slot, float x, float z);
    void setPhotoHelpVisible(int flag);
};

static tyFigDisp2Task* s_task;

void getScalingFactor(Matrix* mtx, Vec3f* scale);

// TODO: clean up, give variables real names
#include <nw4r/g3d/g3d_scnroot.h>

void getScalingFactor(Matrix* mtx, Vec3f* scale);

namespace jj_804C {
extern "C" {
extern char lbl_2_data_E50[];
extern char lbl_2_data_E60[];
extern u32 lbl_2_rodata_200[];
void* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(void*, const char*, int, int, int, bool);
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
}

extern "C" char* create__18tyFigDisp1RootTaskFv() {
    char* self = (char*)__nw__FUlQ25Heaps8HeapType(0x44, 2);
    if (self != 0) {
        int i;
        char* dst;
        int off;
        u32* p;
        int z = 0;
        __ct__6gfTaskFPCcQ26gfTask8Categoryiib(self, lbl_2_data_E50, 8, 0xF, 8, true);
        *(char**)(self + 0x3C) = lbl_2_data_E60;
        *(int*)(self + 0x40) = z;
        *(u8*)(self + 0x2C) &= ~2;
        int* work = (int*)gfHeapManager::alloc((Heaps::HeapType)0x2A, 0x10);
        *(int**)(self + 0x40) = work;
        p = lbl_2_rodata_200;
        work[0] = z;
        work[1] = z;
        work = *(int**)(self + 0x40);
        work[2] = z;
        work[3] = z;
        i = 0;
        off = 0;
        for (; i < 2; i++, off += 8, p += 2) {
            MEMAllocator* a = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2A);
            dst = *(char**)(self + 0x40) + off;
            *(nw4r::g3d::ScnRoot**)dst = nw4r::g3d::ScnRoot::Construct(a, 0, p[0], p[1], 0x80, 0x80);
            *(int*)(dst + 4) = z;
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_8148 {
extern "C" {
extern char lbl_2_data_E60[];
void RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(void*);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void free__13gfHeapManagerFPv(void*);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);

void* __dt__18tyFigDisp1RootTaskFv(char* self, int flag) {
    if (self) {
        *(char**)(self + 0x3C) = lbl_2_data_E60;
        if (*(int*)(self + 0x40) != 0) {
            int off;
            int i = 0;
            int z = 0;
            off = 0;
            for (; i < 2; i++, off += 8) {
                char* e = *(char**)(self + 0x40) + off;
                if (*(int*)(e + 4) != 0) {
                    RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(*(void**)e);
                    Destroy__Q34nw4r3g3d6G3dObjFv(*(void**)(e + 4));
                    *(int*)(e + 4) = z;
                }
                char* w = *(char**)(self + 0x40);
                void* obj = *(void**)(w + off);
                if (obj != 0) {
                    Destroy__Q34nw4r3g3d6G3dObjFv(obj);
                    *(int*)(w + off) = z;
                }
            }
            free__13gfHeapManagerFPv(*(void**)(self + 0x40));
            *(int*)(self + 0x40) = 0;
        }
        __dt__6gfTaskFv(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
}

// TODO: clean up, give variables real names
namespace jj_8228 {
extern "C" void GXSetClipMode(int);
extern "C" void CalcWorld__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void CalcMaterial__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void CalcVtx__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void SetCurrentCamera__Q34nw4r3g3d7ScnRootFi(void*, int);
extern "C" void* GetCamera__Q34nw4r3g3d7ScnRootFi(void*, int);
extern "C" void setNwCamera__8gfCameraFPQ34nw4r3g3d6Camera(void*, void*);
extern "C" void CalcView__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void GatherDrawScnObj__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void ZSort__Q34nw4r3g3d7ScnRootFv(void*);
extern "C" void* getManager__15gfCameraManagerFv();
extern int lbl_2_rodata_210;

struct Class_728_base { char pad[0x3c]; };
class Class_728 : public Class_728_base {
public:
    virtual void processDefault();
    virtual void processBegin();
    virtual void processAnim();
    virtual void processUpdate();
    virtual void processPreMapCorrection();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void processCollision();
    virtual void processCatch();
    virtual void processHit();
    virtual void processCamera();
    virtual void processFixCamera();
    virtual void processEffect();
    virtual void processGameProc();
    virtual void processEnd();
    virtual void renderPre__18tyFigDisp1RootTaskFv();
    virtual void renderOpa__18tyFigDisp1RootTaskFv();
    virtual void renderXlu__18tyFigDisp1RootTaskFv();
    virtual void processDebug();
    virtual void renderDebug();
    virtual void init();
    virtual void __dt__18tyFigDisp1RootTaskFv();
    virtual void updateAnim__18tyFigDisp1RootTaskFv();
};

extern "C" void renderPre__18tyFigDisp1RootTaskFv(char* root) {
    void* obj;
    char* dst;
    int off;
    int* p;
    int i;
    GXSetClipMode(0);
    p = &lbl_2_rodata_210;
    i = 0;
    off = 0;
    for (; i < 2; i++) {
        char* base = *reinterpret_cast<char**>(root + 0x40);
        obj = *reinterpret_cast<void**>(base + off);
        if (obj != 0) {
            CalcWorld__Q34nw4r3g3d7ScnRootFv(obj);
            CalcMaterial__Q34nw4r3g3d7ScnRootFv(obj);
            CalcVtx__Q34nw4r3g3d7ScnRootFv(obj);
            SetCurrentCamera__Q34nw4r3g3d7ScnRootFi(obj, 0);
            char* cam = (char*)getManager__15gfCameraManagerFv();
            dst = cam + *p * 0x134;
            void* sp8 = GetCamera__Q34nw4r3g3d7ScnRootFi(obj, 0);
            setNwCamera__8gfCameraFPQ34nw4r3g3d6Camera(dst, &sp8);
            CalcView__Q34nw4r3g3d7ScnRootFv(obj);
            GatherDrawScnObj__Q34nw4r3g3d7ScnRootFv(obj);
            ZSort__Q34nw4r3g3d7ScnRootFv(obj);
        }
        off += 8;
        p++;
    }
    Class_728* self = (Class_728*)root;
    self->updateAnim__18tyFigDisp1RootTaskFv();
}
}

// TODO: clean up, give variables real names
namespace jj_8310 {
struct Obj {
    char pad[0x40];
    char* list;
};

extern "C" {
void G3DState_Invalidate__FUl(unsigned int);
void DrawOpa__Q34nw4r3g3d7ScnRootFv(void*);
}

extern "C" void renderOpa__18tyFigDisp1RootTaskFv(Obj* p) {
    void* item;
    unsigned int off = 0;
    int i = 0;
    for (; i < 2; i++) {
        item = *(void**)(p->list + off);
        if (item != 0) {
            G3DState_Invalidate__FUl(0x7ff);
            DrawOpa__Q34nw4r3g3d7ScnRootFv(item);
        }
        off += 8;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_8388 {
extern "C" {
void G3DState_Invalidate__FUl(s32 a);
void DrawXlu__Q34nw4r3g3d7ScnRootFv(s32 a);
void renderXlu__18tyFigDisp1RootTaskFv(s32* p) {
    s32 v;
    s32 offset = 0;
    for (s32 i = 0; i < 2; i++) {
        s32* arr = (s32*)*(s32**)((char*)p + 0x40);
        v = *(s32*)((char*)arr + offset);
        if (v != 0) {
            G3DState_Invalidate__FUl(0x7ff);
            DrawXlu__Q34nw4r3g3d7ScnRootFv(v);
        }
        offset += 8;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_8400 {
extern "C" void UpdateFrame__Q34nw4r3g3d7ScnRootFv(void*);

class VBase {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
};

extern "C" void updateAnim__18tyFigDisp1RootTaskFv(char* root) {
    int off = 0;
    for (int i = 0; i < 2; i++) {
        char* base = *reinterpret_cast<char**>(root + 0x40);
        void* first = *reinterpret_cast<void**>(base + off);
        if (first != 0) {
            UpdateFrame__Q34nw4r3g3d7ScnRootFv(first);
        }
        VBase* obj = *reinterpret_cast<VBase**>(base + off + 4);
        if (obj != 0) {
            obj->f9();
        }
        off += 8;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_848C {

extern "C" {
void RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(void*);
nw4r::g3d::G3dObj* Construct__Q34nw4r3g3d9AnmScnResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmScnb(void*, int, int*, int);
void SetAnmScn__Q34nw4r3g3d7ScnRootFPQ34nw4r3g3d6AnmScn(void*, nw4r::g3d::G3dObj*);
void CalcWorld__Q34nw4r3g3d7ScnRootFv(void*);
void* GetCamera__Q34nw4r3g3d7ScnRootFi(void*, int);
void setFromNwCameraAllParam__8gfCameraFPQ34nw4r3g3d6Camera(void*, void**);
void calc__8gfCameraFv(void*);
void setNwCamera__8gfCameraFPQ34nw4r3g3d6Camera(void*, void**);
}
extern int lbl_2_rodata_210[];

struct Entry {
    void* object;
    nw4r::g3d::G3dObj* animation;
};
struct Owner {
    char pad[0x40];
    Entry* entries;
};

extern "C" void setScnAnm__18tyFigDisp1RootTaskFiPv(Owner* self, int index, int* resource) {
    Entry* entry;
    void* allocator = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2a);
    entry = &self->entries[index];
    if (entry->animation) {
        RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(entry->object);
        entry->animation->Destroy();
        entry->animation = 0;
    }
    int res = *resource;
    entry->animation = Construct__Q34nw4r3g3d9AnmScnResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmScnb(allocator, 0, &res, 0);
    void* obj = entry->object;
    SetAnmScn__Q34nw4r3g3d7ScnRootFPQ34nw4r3g3d6AnmScn(obj, entry->animation);
    CalcWorld__Q34nw4r3g3d7ScnRootFv(obj);
    if (index == 1) {
        gfCameraManager* manager = gfCameraManager::getManager();
        gfCamera* camera = manager->getCamera(lbl_2_rodata_210[index]);
        void* value = GetCamera__Q34nw4r3g3d7ScnRootFi(obj, 0);
        setFromNwCameraAllParam__8gfCameraFPQ34nw4r3g3d6Camera(camera, &value);
        calc__8gfCameraFv(camera);
        void* value2 = GetCamera__Q34nw4r3g3d7ScnRootFi(obj, 0);
        setNwCamera__8gfCameraFPQ34nw4r3g3d6Camera(camera, &value2);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_85AC {

struct Obj {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual u32 vf13(u32 arg);   // vtable slot 0x34 (after the 2-entry destructor slot)
    char pad[0xe0];
    u32 m_e4;                    // at offset 0xe4
};

struct Slot {
    Obj* obj;
    u32 unk4;                    // 8-byte slot stride
};

struct Owner {
    char pad[0x40];
    Slot* slots;                 // at offset 0x40
};

extern "C" {
u32 addObj__18tyFigDisp1RootTaskFiPv(Owner* self, u32 idx) {
    Obj* o = self->slots[idx].obj;
    return o->vf13(o->m_e4);
}
}
}

// TODO: clean up, give variables real names
namespace jj_85CC {

struct Obj {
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
    virtual void target(int arg) = 0;
};

struct Entry {
    Obj* obj;
    u32 unk4;
};

struct Holder {
    u8 pad[0x40];
    Entry* entries;
};

extern "C" {
void removeObj__18tyFigDisp1RootTaskFiPv(Holder* self, int idx, int arg) {
    self->entries[idx].obj->target(arg);
}
}
}

// TODO: clean up, give variables real names
namespace jj_85EC {
struct Node {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void setCount(int);

    char padding[0xE0];
    int count;
};

struct Entry {
    Node* node;
    unsigned int unused;
};

struct Menu {
    char padding[0x40];
    Entry* entries;
};

extern "C" void fn_2_85EC(Menu* menu, int index) {
    Node* node = menu->entries[index].node;
    while (node->count != 0) {
        if (node->count != 0) {
            node->setCount(node->count - 1);
        }
    }
}
}

extern "C" void fn_2_BA2C(u8* self);
extern "C" int fn_2_BBC4(void* self);

typedef void (*InitFunc)(tyFigDisp2Task* task);
typedef int (*MainFunc)(tyFigDisp2Task* task);

struct lbl_2_rodata_218_t {
    InitFunc m_init;
    MainFunc m_main;
};

static const lbl_2_rodata_218_t lbl_2_rodata_218[17] = {
    { (InitFunc)fn_2_BA2C, (MainFunc)fn_2_BBC4 },
    { tyFigDisp2Task::mainStepInitialFigLoadInit, tyFigDisp2Task::mainStepInitialFigLoadMain },
    { tyFigDisp2Task::mainStepNoFigureInit, tyFigDisp2Task::mainStepNoFigureMain },
    { tyFigDisp2Task::mainStepSelCommandInit, tyFigDisp2Task::mainStepSelCommandMain },
    { tyFigDisp2Task::mainStepInFigListInit, tyFigDisp2Task::mainStepInFigListMain },
    { tyFigDisp2Task::mainStepLoadFigureInit, tyFigDisp2Task::mainStepLoadFigureMain },
    { NULL, NULL },
    { tyFigDisp2Task::mainStepMoveFigInit, tyFigDisp2Task::mainStepMoveFigMain },
    { NULL, NULL },
    { tyFigDisp2Task::mainStepOpenBGListInit, tyFigDisp2Task::mainStepOpenBGListMain },
    { tyFigDisp2Task::mainStepInBGListInit, tyFigDisp2Task::mainStepInBGListMain },
    { tyFigDisp2Task::mainStepLoadBGInit, tyFigDisp2Task::mainStepLoadBGMain },
    { tyFigDisp2Task::mainStepCloseBGListInit, tyFigDisp2Task::mainStepCloseBGListMain },
    { tyFigDisp2Task::mainStepClearFigInit, tyFigDisp2Task::mainStepClearFigMain },
    { tyFigDisp2Task::mainStepAimInit, tyFigDisp2Task::mainStepAimMain },
    { tyFigDisp2Task::mainStepSnapSaveInit, tyFigDisp2Task::mainStepSnapSaveMain },
    { tyFigDisp2Task::mainStepExitConfirmInit, tyFigDisp2Task::mainStepExitConfirmMain },
};

namespace jj_8C74 {
struct Param;
extern "C" void initProc__14tyFigDisp2TaskFv(u8* self, void* scene, Param* param);
}

tyFigDisp2Task* tyFigDisp2Task::create(int a, int b) {
    s_task = new ((Heaps::HeapType)2) tyFigDisp2Task();
    jj_8C74::initProc__14tyFigDisp2TaskFv((u8*)s_task, (void*)a, (jj_8C74::Param*)b);
    return s_task;
}

// TODO: clean up, give variables real names
namespace jj_86B8 {

extern "C" {
extern char lbl_2_data_12B8[];

void* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(void*, const char*, int, int, int, bool);
void fn_800B96E8(void*, int);
void __ct__14muFileIOHandleFv(void*);
void __dt__14muFileIOHandleFv(void*);
void __construct_array(void*, void (*)(void*), void (*)(void*), unsigned long, int);
}

inline void clearWords(int* p, int* e) {
    do {
        *p = 0;
        p++;
    } while (p < e);
}

extern "C" char* __ct__14tyFigDisp2TaskFv(char* self) {
    __ct__6gfTaskFPCcQ26gfTask8Categoryiib(self, "FigDisp2", 8, 0xF, 8, true);
    *(int*)(self + 0x9C) = 0;
    *(char**)(self + 0x3C) = lbl_2_data_12B8;
    *(int*)(self + 0xA0) = 0;
    *(int*)(self + 0xA4) = 0;
    *(int*)(self + 0xA8) = 0;
    *(int*)(self + 0xAC) = 0;
    *(int*)(self + 0xB0) = 0;
    clearWords((int*)(self + 0xB4), (int*)(self + 0xC4));
    clearWords((int*)(self + 0xC4), (int*)(self + 0xD4));
    *(int*)(self + 0xE4) = 0;
    fn_800B96E8(self + 0x190, 0xFF);
    *(u8*)(self + 0x258) = 0;
    *(u8*)(self + 0x259) = 1;
    *(int*)(self + 0x25C) = 0;
    __construct_array(self + 0x264, __ct__14muFileIOHandleFv, __dt__14muFileIOHandleFv, 4, 0xC);
    *(int*)(self + 0x298) = 0;
    *(int*)(self + 0x29C) = 0;
    *(int*)(self + 0x2B8) = 0;
    *(int*)(self + 0x2BC) = 0;
    *(u8*)(self + 0x2E8) = 0;
    *(int*)(self + 0x2FC) = -1;
    *(u8*)(self + 0x2C) &= ~2;
    memset(self + 0x2A0, 0, 0x10);
    memset(self + 0x2B0, 0, 8);
    memset(self + 0x2C0, 0, 0x28);
    return self;
}
}

static char lbl_2_data_EFC[] = "/menu/collection/FigureDisp2.brres";
static char lbl_2_data_F20[] = "/toy/fig/Stand.brres";
static char lbl_2_data_F38[] = "/menu/collection/Figure.brres";
static char lbl_2_data_F58[] = "/info/snap_save.brres";
static char lbl_2_data_F70[] = "/menu/msg/wifi_common.msbin";
static char lbl_2_data_F8C[] = "/info/cmnwindow/wifi_notice_wnd.brres";
static char lbl_2_data_FB4[] = "/menu/defaultcamera/CharacterSelectWide.brres";
static char lbl_2_data_FE4[] = "/menu/defaultcamera/CharacterSelect.brres";
static char lbl_2_data_1010[] = "/toy/fig/ty_fig_disp2.msbin";
static char lbl_2_data_1030[] = "/toy/fig/ty_fig_name_list.msbin";
static char lbl_2_data_1050[] = "/toy/fig/ty_fig_category.msbin";

// TODO: clean up, give variables real names
namespace jj_89F8 {

class MenuObject {
    char pad[0x5C];

public:
    virtual void f0(int);
};

extern "C" {
extern u8 lbl_2_data_12B8[];
extern u8 __dt__14muFileIOHandleFv[];
extern int lbl_2_bss_38;

void exit__6gfTaskFv(void*);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void free__13gfHeapManagerFPv(void*);
void __dt__5MuMsgFv(void*, int);
void cancelRequest__14gfFileIOHandleFv(void*);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);

void* __dt__14tyFigDisp2TaskFv(u8* object, int deleting) {
    if (object) {
        void* p0 = *(void**)(object + 0x298);
        *(void**)(object + 0x3C) = lbl_2_data_12B8;
        if (p0) {
            exit__6gfTaskFv(p0);
        }

        void* p1 = *(void**)(object + 0x29C);
        if (p1) {
            Destroy__Q34nw4r3g3d6G3dObjFv(p1);
        }

        u8* cursor = object;
        for (int i = 0; i < 7; ++i, cursor += 4) {
            void* p = *(void**)(cursor + 0x168);
            if (p) {
                Destroy__Q34nw4r3g3d6G3dObjFv(p);
            }
        }

        cursor = object;
        for (int i = 0; i < 0x20; ++i, cursor += 4) {
            MenuObject* p = *(MenuObject**)(cursor + 0xE8);
            if (p && p) {
                p->f0(1);
            }
        }

        void* q;
        q = *(void**)(object + 0x9C);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xA4);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xA8);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xAC);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xB0);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xE4);
        if (q) free__13gfHeapManagerFPv(q);

        cursor = object;
        for (int i = 0; i < 4; ++i, cursor += 4) {
            void* p = *(void**)(cursor + 0xB4);
            if (p) free__13gfHeapManagerFPv(p);
        }

        q = *(void**)(object + 0xDC);
        if (q) free__13gfHeapManagerFPv(q);
        q = *(void**)(object + 0xE0);
        if (q) free__13gfHeapManagerFPv(q);

        q = *(void**)(object + 0x184);
        if (q) exit__6gfTaskFv(q);
        q = *(void**)(object + 0x188);
        if (q) exit__6gfTaskFv(q);

        q = *(void**)(object + 0x18C);
        if (q) Destroy__Q34nw4r3g3d6G3dObjFv(q);

        q = *(void**)(object + 0xD4);
        if (q) {
            free__13gfHeapManagerFPv(*(void**)((u8*)q + 4));
            __dt__5MuMsgFv(*(void**)(object + 0xD4), 1);
        }

        cursor = object;
        for (int i = 0; i < 4; ++i, cursor += 4) {
            free__13gfHeapManagerFPv(*(void**)(cursor + 0x2A0));
        }

        cursor = object;
        for (int i = 0; i < 2; ++i, cursor += 4) {
            free__13gfHeapManagerFPv(*(void**)(cursor + 0x2B0));
        }

        cursor = object + 0x264;
        for (int i = 0; i < 0xC; ++i, cursor += 4) {
            cancelRequest__14gfFileIOHandleFv(cursor);
        }

        lbl_2_bss_38 = 0;
        __destroy_arr(object + 0x264, (void (*)(void*, int))__dt__14muFileIOHandleFv, 4, 0xC);
        __dt__6gfTaskFv(object, 0);
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}
}

// TODO: clean up, give variables real names
namespace jj_8C74 {
struct Data { u32 first; u32 rest[20]; };
struct Param { u8 kind; Data data; };
extern "C" void initWork__14tyFigDisp2TaskFv(void*);
extern "C" void setObjs__12scTyFigDisp2FPP8MuObjecti(void*, void*, int);
extern "C" void* fn_801AB6CC(MEMAllocator*, void*, int);
extern "C" void initProc__14tyFigDisp2TaskFv(u8* self, void* scene, Param* param) {
    int i;
    u8* p;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2b);
    initWork__14tyFigDisp2TaskFv(self);
    *(void**)(self + 0x40) = scene;
    *(u32*)(self + 0x25c) = *(u32*)(self + 0x48) = param->data.first;
    setObjs__12scTyFigDisp2FPP8MuObjecti(scene, self + 0x108, 4);
    p = self;
    for (i = 0; i < 4; i++, p += 4)
        *(void**)(p + 0x2a0) = gfHeapManager::alloc((Heaps::HeapType)0x2b, 0x400000);
    p = self;
    for (i = 0; i < 2; i++, p += 4)
        *(void**)(p + 0x2b0) = gfHeapManager::alloc((Heaps::HeapType)0x2b, 0x132000);
    void* figure = itManager::getInstance()->m_figureManager;
    if (figure)
        *(u32*)(self + 0xd8) = *(u32*)((u8*)figure + 4);
    else
        *(u32*)(self + 0xd8) = 0;
    *(u8*)(self + 0x44) = param->kind;
    *(Data*)(self + 0x48) = param->data;
    *(u8*)(self + 0x44) = param->kind;
    *(u32*)(self + 0x254) = param->kind;
    *(void**)(self + 0x29c) = fn_801AB6CC(allocator, 0, 1);
    *(u32*)(self + 0x238) = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_8DB8 {
extern "C" void fn_800B96E8(void*, int);
struct Flags { unsigned char flag : 1; unsigned char rest : 7; };
extern "C" void initWork__14tyFigDisp2TaskFv(u8* p) {
    *(u32*)(p + 0x40) = 0;
    *(u32*)(p + 0x9c) = 0;
    *(u32*)(p + 0xa0) = 0;
    *(u32*)(p + 0xa4) = 0;
    *(u32*)(p + 0xa8) = 0;
    *(u32*)(p + 0xe4) = 0;
    *(u32*)(p + 0xb0) = 0;
    *(u32*)(p + 0xe8) = 0;
    *(u32*)(p + 0xec) = 0;
    *(u32*)(p + 0xf0) = 0;
    *(u32*)(p + 0xf4) = 0;
    *(u32*)(p + 0xf8) = 0;
    *(u32*)(p + 0xfc) = 0;
    *(u32*)(p + 0x100) = 0;
    *(u32*)(p + 0x104) = 0;
    *(u32*)(p + 0x108) = 0;
    *(u32*)(p + 0x10c) = 0;
    *(u32*)(p + 0x110) = 0;
    *(u32*)(p + 0x114) = 0;
    *(u32*)(p + 0x118) = 0;
    *(u32*)(p + 0x11c) = 0;
    *(u32*)(p + 0x120) = 0;
    *(u32*)(p + 0x124) = 0;
    *(u32*)(p + 0x128) = 0;
    *(u32*)(p + 0x12c) = 0;
    *(u32*)(p + 0x130) = 0;
    *(u32*)(p + 0x134) = 0;
    *(u32*)(p + 0x138) = 0;
    *(u32*)(p + 0x13c) = 0;
    *(u32*)(p + 0x140) = 0;
    *(u32*)(p + 0x144) = 0;
    *(u32*)(p + 0x148) = 0;
    *(u32*)(p + 0x14c) = 0;
    *(u32*)(p + 0x150) = 0;
    *(u32*)(p + 0x154) = 0;
    *(u32*)(p + 0x158) = 0;
    *(u32*)(p + 0x15c) = 0;
    *(u32*)(p + 0x160) = 0;
    *(u32*)(p + 0x164) = 0;
    *(u32*)(p + 0x168) = 0;
    *(u32*)(p + 0x16c) = 0;
    *(u32*)(p + 0x170) = 0;
    *(u32*)(p + 0x174) = 0;
    *(u32*)(p + 0x178) = 0;
    *(u32*)(p + 0x17c) = 0;
    *(u32*)(p + 0x180) = 0;
    *(u32*)(p + 0x184) = 0;
    *(u32*)(p + 0xd4) = 0;
    *(u32*)(p + 0xd8) = 0;
    fn_800B96E8(p + 0x190, 0xf0);
    float zero = 0.0f;
    *(u32*)(p + 0x238) = 2;
    *(u32*)(p + 0x23c) = 0x11;
    p[0x44] = 0;
    ((Flags*)(p + 0x4c))->flag = 0;
    *(u32*)(p + 0x50) = 0;
    *(float*)(p + 0x54) = zero;
    *(float*)(p + 0x58) = zero;
    *(float*)(p + 0x5c) = zero;
    ((Flags*)(p + 0x60))->flag = 0;
    *(u32*)(p + 0x64) = 0;
    *(float*)(p + 0x68) = zero;
    *(float*)(p + 0x6c) = zero;
    *(float*)(p + 0x70) = zero;
    ((Flags*)(p + 0x74))->flag = 0;
    *(u32*)(p + 0x78) = 0;
    *(float*)(p + 0x7c) = zero;
    *(float*)(p + 0x80) = zero;
    *(float*)(p + 0x84) = zero;
    ((Flags*)(p + 0x88))->flag = 0;
    *(u32*)(p + 0x8c) = 0;
    *(float*)(p + 0x90) = zero;
    *(float*)(p + 0x94) = zero;
    *(float*)(p + 0x98) = zero;
    *(u32*)(p + 0x240) = 0;
    *(u32*)(p + 0x244) = 0;
    *(u32*)(p + 0x248) = -1;
    *(u32*)(p + 0x24c) = 0;
    p[0x250] = 0;
    *(u32*)(p + 0x188) = 0;
    *(u32*)(p + 0x18c) = 0;
    *(u32*)(p + 0x254) = 0;
    *(u32*)(p + 0x2ec) = 0;
    *(u32*)(p + 0x2f0) = 0;
    *(u32*)(p + 0x2f4) = 0;
    *(u32*)(p + 0x2f8) = 0;
}
}

// HYPOTHESIS: the camera of the screen follows the figure of a slot; both are cmPhotoController members.
extern "C" void fn_800A8C18(cmPhotoController* controller, int mode);
extern "C" void fn_800A709C(cmPhotoController* controller, int figNo);
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);

// HYPOTHESIS: a row of the table of the menu models: the model name, the slots of unkE8 it fills and its create argument.
struct lbl_2_rodata_2A8_t {
    const char* m_name;
    u16 m_first;
    u16 m_end;
    u8 unk8;
};

void tyFigDisp2Task::createModel() {
    MEMAllocator* allocator;
    MuObject* object;
    const char* name;
    int j;
    int i;
    int count;
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    {
        nw4r::g3d::ResFile resFile((void*)NULL);
        void* buffer;
        if (unk264[0].getReturnStatus() == 0x15) {
            buffer = NULL;
        } else {
            buffer = unk264[0].getBuffer();
            unk264[0].release();
        }
        if (buffer != NULL) {
            resFile = nw4r::g3d::ResFile(buffer);
            nw4r::g3d::ResFile::Init(&resFile);
        }
        unk9C = resFile;
    }
    static const lbl_2_rodata_2A8_t models[14] = {
        { "MenDisplay2If0000_TopN", 12, 12, 0x14 },
        { "MenDisplay2If0001_TopN", 13, 17, 0x14 },
        { "MenDisplay2If0010_TopN", 17, 17, 0x12 },
        { "MenDisplay2Mv0000_TopN", 18, 18, 0x13 },
        { "MenDisplay2Mv0001_TopN", 19, 23, 0x13 },
        { "MenDisplay2Sc0000_TopN", 23, 23, 0x15 },
        { "MenDisplay2Sc0001_TopN", 24, 24, 0x16 },
        { "InfPause0000_TopN", 25, 25, 0x14 },
        { "InfPause0010_TopN", 26, 26, 0x14 },
        { "InfPause0011_TopN", 27, 27, 0x14 },
        { "InfPause0013_TopN", 28, 28, 0x14 },
        { "InfPause0012_TopN", 29, 29, 0x14 },
        { "InfPause0019_TopN", 30, 30, 0x14 },
        { "InfPause0001_TopN", 31, 31, 0x14 },
    };
    for (i = 0; i < 14; i++) {
        const lbl_2_rodata_2A8_t* model = &models[i];
        count = 1;
        if (model->m_first < model->m_end) {
            count = model->m_end - model->m_first;
        }
        name = model->m_name;
        int first = model->m_first;
        for (j = 0; j < count; j++) {
            object = MuObject::create(&unk9C, name, model->unk8, NULL, Heaps::MenuInstance);
            {
                char animName[0x40];
                strcpy(animName, name);
                strcat(animName, "__0");
                object->changeAnimN(animName);
                if (object->m_modelAnim != NULL) {
                    object->m_modelAnim->setUpdateRate(0.0f);
                }
            }
            unkE8[model->m_first + j] = object;
        }
    }
    u32 size = unk264[1].getSize();
    void* standBuffer;
    if (unk264[1].getReturnStatus() == 0x15) {
        standBuffer = NULL;
    } else {
        standBuffer = unk264[1].getBuffer();
        unk264[1].release();
    }
    for (int i = 0; i < 4; i++) {
        void* copy;
        if (i == 0) {
            copy = standBuffer;
        } else {
            copy = gfHeapManager::alloc(Heaps::MenuResource, size);
            memcpy(copy, standBuffer, size);
        }
        unkB4[i] = nw4r::g3d::ResFile(copy);
        nw4r::g3d::ResFile::Init(&unkB4[i]);
        unkE8[i + 8] = MuObject::create(&unkB4[i], 0x11, NULL, 0, Heaps::MenuInstance);
    }
    char nodeName[8];
    unk178 = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[12]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk178->PushBack(unkE8[i + 13]->m_sceneModel, nodeName);
    }
    unk17C = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[18]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk17C->PushBack(unkE8[i + 19]->m_sceneModel, nodeName);
    }
    unk180 = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, unkE8[23]->m_sceneModel);
    unk180->PushBack(unkE8[24]->m_sceneModel, "pos00");
    unkE8[12]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 13]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unkE8[17]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    unkE8[17]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 19]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    {
        nw4r::g3d::ResFile resFile((void*)NULL);
        void* buffer;
        if (unk264[2].getReturnStatus() == 0x15) {
            buffer = NULL;
        } else {
            buffer = unk264[2].getBuffer();
            unk264[2].release();
        }
        if (buffer != NULL) {
            resFile = nw4r::g3d::ResFile(buffer);
            nw4r::g3d::ResFile::Init(&resFile);
        }
        unkA4 = resFile;
    }
    {
        nw4r::g3d::ResFile resFile((void*)NULL);
        void* buffer;
        if (unk264[3].getReturnStatus() == 0x15) {
            buffer = NULL;
        } else {
            buffer = unk264[3].getBuffer();
            unk264[3].release();
        }
        if (buffer != NULL) {
            resFile = nw4r::g3d::ResFile(buffer);
            nw4r::g3d::ResFile::Init(&resFile);
        }
        unkA8 = resFile;
    }
    void* soundBuffer;
    if (unk264[4].getReturnStatus() == 0x15) {
        soundBuffer = NULL;
    } else {
        soundBuffer = unk264[4].getBuffer();
        unk264[4].release();
    }
    unkAC = soundBuffer;
    {
        nw4r::g3d::ResFile resFile((void*)NULL);
        void* buffer;
        if (unk264[5].getReturnStatus() == 0x15) {
            buffer = NULL;
        } else {
            buffer = unk264[5].getBuffer();
            unk264[5].release();
        }
        if (buffer != NULL) {
            resFile = nw4r::g3d::ResFile(buffer);
            nw4r::g3d::ResFile::Init(&resFile);
        }
        m_resFile = resFile;
    }
    unk18C = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuResource), NULL, 6);
}

static char lbl_2_data_11B8[] = "/menu/collection/FigureDisp2_bg%d.brres";

void tyFigDisp2Task::changeBG(int bgNo, nw4r::g3d::ResFile* resFile) {
    char name[0x40];
    nw4r::g3d::ResAnmScn scn(NULL);
    if (unkE8[unk2BC] != NULL) {
        m_scene->removeMdlLayer2(unkE8[unk2BC]->m_sceneModel);
    }
    if (unkE8[unk2BC + 2] != NULL) {
        m_scene->removeMdlLayer2(unkE8[unk2BC + 2]->m_sceneModel);
    }
    m_scene->removeAnmScn();
    unkA0 = *resFile;
    unk2BC++;
    if (unk2BC >= 2) {
        unk2BC = 0;
    }
    if (unkE8[unk2BC] != NULL) {
        delete unkE8[unk2BC];
    }
    if (unkE8[unk2BC + 2] != NULL) {
        delete unkE8[unk2BC + 2];
    }
    MuObject* object;
    sprintf(name, "MenDisplay2Bg%04d_TopN", bgNo);
    object = MuObject::create(&unkA0, name, 0x10, NULL, Heaps::MenuInstance);
    {
        char animName[0x40];
        strcpy(animName, name);
        strcat(animName, "__0");
        object->changeAnimN(animName);
        if (object->m_modelAnim != NULL) {
            object->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    unkE8[unk2BC] = object;
    m_scene->addMdlLayer2(object->m_sceneModel);
    object->changeAnimN(name);
    sprintf(name, "MenDisplay2Coll%04d_TopN", bgNo);
    object = MuObject::create(&unkA0, name, 0x18, NULL, Heaps::MenuInstance);
    {
        char animName[0x40];
        strcpy(animName, name);
        strcat(animName, "__0");
        object->changeAnimN(animName);
        if (object->m_modelAnim != NULL) {
            object->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    unkE8[unk2BC + 2] = object;
    u32 isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    sprintf(name, "FigureDisplay2_%02d%s", bgNo, isWidescreen ? "_wide" : "");
    scn = unkA0.GetResAnmScn(name);
    scn.Bind(scn);
    m_scene->setAnmScn(&scn);
}

// TODO: clean up, give variables real names
namespace jj_9708 {
extern "C" {
void* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, u32, u32);
void allocMsgBuf__5MuMsgFUlUl(void*, u32, u32);
void setMsgData__5MuMsgFPv(void*, void*);
void attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(void*, u32, void*, u32, float);
void getHScale__5MuMsgFUlf(void*, u32, float);
void setBufField34__7MessageFii(void*, u32, u32);
int getReturnStatus__14gfFileIOHandleCFv(const void*);
void* getBuffer__14gfFileIOHandleCFv(const void*);
void release__14gfFileIOHandleFv(void*);
}

extern "C" void initMsg__14tyFigDisp2TaskFv(u8* s) {
    void* data;
    void** holder;
    u8* p;
    int i;
    void* msg;
    msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(1, 0x2a, 0x2b);
    *reinterpret_cast<void**>(s + 0xd4) = msg;
    allocMsgBuf__5MuMsgFUlUl(msg, 0x100, 7);
    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x284) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x284);
        release__14gfFileIOHandleFv(s + 0x284);
    }
    setMsgData__5MuMsgFPv(msg, data);

    holder = *reinterpret_cast<void***>(s + 0x118);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0, holder[4], 0, 0.0625f);
    getHScale__5MuMsgFUlf(msg, 0, 0.75f);
    setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), 0, 7);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 6, holder[4], 1, 0.0625f);
    setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), 6, 7);

    p = s;
    for (i = 0; i < 4; i++) {
        void** h = *reinterpret_cast<void***>(p + 0x11c);
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, i + 1, h[4], 0, 0.0625f);
        getHScale__5MuMsgFUlf(msg, i + 1, 0.75f);
        setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), i + 1, 7);
        p += 4;
    }

    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x288) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x288);
        release__14gfFileIOHandleFv(s + 0x288);
    }
    *reinterpret_cast<void**>(s + 0xdc) = data;
    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x28c) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x28c);
        release__14gfFileIOHandleFv(s + 0x28c);
    }
    *reinterpret_cast<void**>(s + 0xe0) = data;
}
}

void tyFigDisp2Task::setFigSlotIconCursorState(int slot, bool isOn) {
    float frame = unk4C[slot].unk0 ? 2.0f : 0.0f;
    if (isOn) {
        frame += 1.0f;
    }
    unkE8[slot + 13]->setFrameVisible(frame);
    struct { MuObject* cursor; } work;
    work.cursor = unkE8[17];
    m_scene->removeMdlLayer2(work.cursor->m_sceneModel);
    if (isOn && unk4C[slot].unk0) {
        m_scene->addMdlLayer2(work.cursor->m_sceneModel);
        float x;
        float z;
        Vec3f pos;
        Vec3f objScale;
        Vec3f trans;
        x = unk4C[slot].unk8;
        trans.m_x = unkE8[slot + 4]->m_trans.m_x;
        trans.m_y = unkE8[slot + 4]->m_trans.m_y;
        trans.m_z = unkE8[slot + 4]->m_trans.m_z;
        z = unk4C[slot].unkC;
        float y = trans.m_y;
        pos.m_x = x;
        pos.m_y = y;
        pos.m_z = z;
        work.cursor->setTrans(&pos);
        const Matrix& node = getFigStandNodeMatrix(slot);
        Matrix mtx(true);
        mtx = node;
        Vec3f scale;
        getScalingFactor(&mtx, &scale);
        tyFigListData* data = &m_list->m_data[unk4C[slot].unk0 ? unk4C[slot].unk4 : -1];
        float size = data->unk38 * scale.m_x;
        objScale.m_x = size;
        objScale.m_y = 1.0f;
        objScale.m_z = size;
        work.cursor->setObjScale(&objScale);
    }
}

static char lbl_2_data_1238[] = "/toy/fig/%s.brres";

void tyFigDisp2Task::dispCommandCursor(int row, int slot) {
    for (int i = 0; i < 4; i++) {
        setFigSlotIconCursorState(i, false);
    }
    if (row == 0) {
        setFigSlotIconCursorState(slot, true);
    }
    static float frames[4] = { 0.0f, 1.0f, 2.0f, 3.0f };
    float frame = frames[row];
    MuObject* object = unkE8[12];
    object->setFrameVisible(frame);
    object->setFrameNode(frame);
    for (int i = 0; i < 4; i++) {
        m_msg->printf(i + 1, "");
    }
    if (row == 0) {
        m_msg->printIndex(slot + 1, unk4C[slot].unk0 != 0 ? 4 : 3);
        m_msg->printf(0, "");
    } else {
        static u8 messages[4] = { 0, 0, 1, 2 };
        m_msg->printIndex(0, messages[row]);
    }
}

static const float lbl_2_rodata_360[] = { 4.0f };

// TODO: clean up, give variables real names
namespace jj_9BC0 {

typedef void (*FnA)(void*);
typedef s32 (*FnB)(void*);

struct StateEntry {
    FnA a;
    FnB b;
};

extern "C" void fn_800B9984(void* arg);

extern "C" void processDefault__14tyFigDisp2TaskFv(void* self) {
    u8* p = (u8*)self;
    fn_800B9984(p + 0x190);

    s32 cur = *(s32*)(p + 0x238);
    if (*(s32*)(p + 0x23c) != cur) {
        FnA fa = (FnA)lbl_2_rodata_218[cur].m_init;
        if (fa) {
            fa(self);
        }
        *(s32*)(p + 0x23c) = *(s32*)(p + 0x238);
    }

    FnB fb = (FnB)lbl_2_rodata_218[*(s32*)(p + 0x238)].m_main;
    if (fb) {
        *(s32*)(p + 0x238) = fb(self);
    }

    ((tyFigDisp2Task*)self)->figureBlinkMain();
}
}

void tyFigDisp2Task::figureBlinkMain() {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    gfCamera* camera = &controller->getCameraManager()->m_cameras[0];
    bool isShown[4];
    int i;
    if ((u32)unk238 <= 1) {
        return;
    }
    for (i = 0; i < 4; i++) {
        isShown[i] = false;
        if (unk4C[i].unk0) {
            if (unk2EC[i] <= 0) {
                isShown[i] = true;
            } else {
                unk2EC[i]--;
                if (unk2EC[i] % 16 >= 8 || unk2EC[i] <= 0) {
                    isShown[i] = true;
                }
            }
        }
    }
    Vec3f center;
    center.m_x = camera->m_centerPos.m_x;
    center.m_y = camera->m_centerPos.m_y;
    center.m_z = camera->m_centerPos.m_z;
    Vec2f posXZ;
    Vec2f centerXZ;
    centerXZ.m_x = center.m_x;
    centerXZ.m_y = center.m_z;
    for (i = 0; i < 4; i++) {
        if (isShown[i]) {
            Vec3f pos;
            Vec3f trans;
            pos.m_x = unk4C[i].unk8;
            pos.m_z = unk4C[i].unkC;
            trans.m_x = unkE8[i + 4]->m_trans.m_x;
            trans.m_y = unkE8[i + 4]->m_trans.m_y;
            trans.m_z = unkE8[i + 4]->m_trans.m_z;
            pos.m_y = trans.m_y;
            if (pos.m_y <= center.m_y && 20.0f + pos.m_y >= center.m_y) {
                posXZ.m_x = pos.m_x;
                posXZ.m_y = pos.m_z;
                Vec2f diff;
                diff.m_x = posXZ.m_x - centerXZ.m_x;
                diff.m_y = posXZ.m_y - centerXZ.m_y;
                float square = diff.lengthSq();
                float distance;
                if ((float)__fabs(square) <= 1.17549435e-38f) {
                    distance = 0.0f;
                } else {
                    distance = square * rsqrtf(square);
                }
                if (distance < 20.0f) {
                    isShown[i] = false;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        struct { nw4r::g3d::ScnMdlExpand* group; } work;
        work.group = unk168[i];
        m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        if (isShown[i]) {
            m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_9F34 {
extern "C" void updateFrame__12scTyFigDisp2Fv(void*);

extern "C" void processAnim__14tyFigDisp2TaskFv(void* self) {
    updateFrame__12scTyFigDisp2Fv(*reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x40));
}
}

void tyFigDisp2Task::prepareFigMdl(int slot, int figId, nw4r::g3d::ResFile* resFile) {
    MuObject* figure = MuObject::create(resFile, 0x12, NULL, 0, Heaps::MenuResource);
    unkE8[slot + 4] = figure;
        MuObject* stand;
    tyFigListData* data;
    nw4r::g3d::ScnMdlExpand* group = nw4r::g3d::ScnMdlExpand::Construct(gfHeapManager::getMEMAllocator(Heaps::MenuResource), NULL, 1, figure->m_sceneModel);
    unk168[slot] = group;
    stand = unkE8[slot + 8];
    group->PushBack(stand->m_sceneModel, "pos00");
    data = &m_list->m_data[figId];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    figure->getPos(&pos, "transN");
    const Vec3f& offset = Vec3f(data->unk28.m_x, data->unk28.m_y, data->unk28.m_z);
    Vec3fAdd(&pos, &pos, &offset);
    figure->setPos(&pos, "transN");
    figure->getRotate(&rot, "transN");
    rot.m_y += data->unk3C;
    figure->setScale("transN", &rot);
    figure->getAnimScale(&scale, "transN");
    Vec3fScale(&scale, &scale, data->unk34);
    figure->setObjScale(&scale);
    Vec3f standScale(data->unk38, 1.0f, data->unk38);
    stand->setRotate("TopN", &standScale);
    unk4C[slot].unk0 = 1;
    unk4C[slot].unk4 = figId;
    m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)group);
}

void tyFigDisp2Task::appearFig(int slot, int figId, nw4r::g3d::ResFile* resFile) {
    prepareFigMdl(slot, figId, resFile);
    float x;
    float y;
    float step;
    float posX;
    float z;
    Vec3f pos;
    Vec3f scale;
    Matrix mtx(true);
    const Matrix& stand = getFigStandNodeMatrix(slot);
    mtx = stand;
    getScalingFactor(&mtx, &scale);
    const tyFigDisp2Task* self = this;
    tyFigListData* entries = m_list->m_data;
    int selected = self->unk4C[slot].unk0 ? self->unk4C[slot].unk4 : -1;
    float scaleX = scale.m_x;
    float width = entries[selected].unk38;
    step = 6.965f * (width * scaleX);
    float left, top, right, bottom;
    getCollisionArea(&left, &top, &right, &bottom);
    for (z = 0.0f; z < bottom - step; z += step) {
        if (findFigAppearPosX(&x, slot, z)) {
            break;
        }
        if (z > 0.0f && findFigAppearPosX(&x, slot, -z)) {
            break;
        }
    }
    y = getCorrectFigY(slot, x, z);
    // MATCH-ONLY: the two locals live in a struct, which gives them the registers of an inlined function's locals.
    struct {
        MuObject* figure;
        unk4C_t* figPos;
    } work;
    {
        posX = x;
        work.figure = unkE8[slot + 4];
        const Matrix& stand = getFigStandNodeMatrix(slot);
        Matrix node(true);
        node = stand;
        const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
        Vec3f trans;
        Vec3f offset;
        node.mulPos(&origin, &offset);
        trans.m_z = z + offset.m_z;
        trans.m_y = 1.5f + (y + offset.m_y);
        trans.m_x = posX + offset.m_x;
        work.figure->setTrans(&trans);
        work.figPos = &unk4C[slot];
        work.figPos->unk8 = posX;
        work.figPos->unkC = z;
    }
    {
        Vec3f rot(0.0f, 0.0f, 0.0f);
        unkE8[(u32)(slot + 4)]->setObjRotate(&rot);
        work.figPos->unk10 = 0.0f;
    }
    pos.m_x = x;
    pos.m_y = y;
    pos.m_z = z;
    dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->setFigPosList(slot, &pos);
}

int tyFigDisp2Task::findFigAppearPosX(float* result, int index, float value) {
    Vec3f position;
    Matrix matrix(true);
    matrix = getFigStandNodeMatrix(index);
    Vec3f scale;
    getScalingFactor(&matrix, &scale);

    tyFigListData* entries = m_list->m_data;
    int selected = unk4C[index].unk0 ? unk4C[index].unk4 : -1;

    float scaleX = scale.m_x;
    float width = entries[selected].unk38;
    float step = 6.965f * (width * scaleX);

    float left, top, right, bottom;
    if (getCollisionArea(&left, &top, &right, &bottom) == 0) {
        left = -10000.0f;
        right = 10000.0f;
    }

    float distance = 0.0f;
    for (; distance < right - step; distance += step) {
        if (correctFig(&position, index, distance, value) == 0) {
            *result = distance;
            return 1;
        }
        if (distance > 0.0f) {
            if (correctFig(&position, index, -distance, value) == 0) {
                *result = -distance;
                return 1;
            }
        }
    }
    return 0;
}

Matrix tyFigDisp2Task::getFigStandNodeMatrix(int slot) {
    Matrix mtx(true);
    MuObject* figure = unkE8[slot + 4];
    Vec3f rot;
    Vec3f scale;
    rot.m_x = figure->unk48.m_x;
    rot.m_y = figure->unk48.m_y;
    rot.m_z = figure->unk48.m_z;
    const Vec3f& objScale = figure->getObjScale();
    scale.m_x = objScale.m_x;
    scale.m_y = objScale.m_y;
    scale.m_z = objScale.m_z;
    mtx.setSRT(scale, rot, Vec3f(0.0f, 0.0f, 0.0f));
    Matrix node(true);
    node = figure->getNodeMatrix("TopN");
    mtx.mul(&node, &mtx);
    node = figure->getNodeMatrix("rotN");
    mtx.mul(&node, &mtx);
    node = figure->getNodeMatrix("pos00");
    mtx.mul(&node, &mtx);
    Matrix& result = mtx;
    return result;
}

// MATCH-ONLY: declared here and defined after getStick, which puts it behind the conversion constant in the pool.
extern const float lbl_2_rodata_388[1];

void tyFigDisp2Task::getStick(float* x, float* y) {
    float stickX = 0.0f;
    float stickY = 0.0f;
    for (int i = 0; i < 8 && 0.0f == stickX && 0.0f == stickY; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == gfPadError::NONE) {
            if (status.m_buttonsCurrentFrame2.bits & 0xF) {
                if (status.m_buttonsCurrentFrame2.bits & 8) stickY = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 4) stickY = lbl_2_rodata_388[0];
                if (status.m_buttonsCurrentFrame2.bits & 8) stickY = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 2) stickX = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 1) stickX = lbl_2_rodata_388[0];
            } else if (status.m_controllerType != gfPadType::WIIMOTE) {
                s8 absX = status.m_stickX < 0 ? -status.m_stickX : status.m_stickX;
                if (absX > 30) {
                    stickX = (float)(absX - 30) / 98.0f;
                    if (status.m_stickX < 0) stickX = -stickX;
                } else {
                    stickX = 0.0f;
                }
                s8 absY = status.m_stickY < 0 ? -status.m_stickY : status.m_stickY;
                if (absY > 30) {
                    stickY = (float)(absY - 30) / 98.0f;
                    if (status.m_stickY < 0) stickY = -stickY;
                } else {
                    stickY = 0.0f;
                }
            }
        }
    }
    *x = stickX;
    *y = stickY;
}

const float lbl_2_rodata_388[1] = { -1.0f };

float tyFigDisp2Task::getRotControl() {
    float rot = 0.0f;
    for (int i = 0; i < 8 && 0.0f == rot; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == gfPadError::NONE) {
            switch (status.m_controllerType) {
            case gfPadType::GCC:
            case gfPadType::WII_CLASSIC: {
                s8 absX = status.m_subStickX < 0 ? -status.m_subStickX : status.m_subStickX;
                if (absX > 30) {
                    rot = (float)(absX - 30) / 98.0f;
                    if (status.m_subStickX < 0) rot = -rot;
                } else {
                    rot = 0.0f;
                }
                break;
            }
            case gfPadType::NUNCHUK:
                if (status.m_buttonsCurrentFrame2.bits & 0x400) rot = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 0x10) rot = lbl_2_rodata_388[0];
                break;
            case gfPadType::WIIMOTE:
                if (status.m_buttonsCurrentFrame2.bits & 0x200000) rot = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 0x400000) rot = lbl_2_rodata_388[0];
                break;
            }
        }
    }
    return rot;
}

int tyFigDisp2Task::correctFig(Vec3f* outPos, int slot, float x, float z) {
    int isCorrected = 0;
    Vec3f pos(x, 0.0f, z);
    Vec3f other;
    Vec3f push;
    Vec3f diff;
    Vec3f scale;
    Vec3f otherScale;
    Vec3f disp;
    Matrix mtx(true);
    const Matrix& node = getFigStandNodeMatrix(slot);
    mtx = node;
    getScalingFactor(&mtx, &scale);
    tyFigListData* data = &m_list->m_data[unk4C[slot].unk0 ? unk4C[slot].unk4 : -1];
    float size = 6.965f * (data->unk38 * scale.m_x);
    other.m_z = 0.0f;
    other.m_y = 0.0f;
    other.m_x = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (i != slot && unk4C[i].unk0) {
            other.m_x = unk4C[i].unk8;
            other.m_z = unk4C[i].unkC;
            Matrix otherMtx(true);
            otherMtx = getFigStandNodeMatrix(i);
            getScalingFactor(&otherMtx, &otherScale);
            tyFigListData* otherData = &m_list->m_data[unk4C[i].unk0 ? unk4C[i].unk4 : -1];
            float otherSize = 6.965f * (otherData->unk38 * otherScale.m_x);
            Vec3fSub(&disp, &pos, &other);
            float square = disp.m_z * disp.m_z + (disp.m_x * disp.m_x + disp.m_y * disp.m_y);
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) {
                distance = 0.0f;
            } else {
                distance = square * rsqrtf(square);
            }
            float minDistance = size + otherSize;
            if (distance >= minDistance) {
                continue;
            }
            if (distance > 0.0f) {
                const float& rate = (minDistance - distance) / distance;
                Vec3fSub(&diff, &pos, &other);
                float diffY, diffX, diffZ, pushZ;
                diffX = diff.m_x;
                diffY = diff.m_y;
                diffZ = diff.m_z;
                diffX *= rate;
                diffY *= rate;
                pushZ = diffZ * rate;
                push.m_x = diffX;
                push.m_y = diffY;
                push.m_z = pushZ;
            } else {
                push.m_x = minDistance;
                push.m_y = 0.0f;
                push.m_z = 0.0f;
            }
            Vec3fAdd(&pos, &pos, &push);
            isCorrected = 1;
        }
    }
    float left, top, right, bottom;
    if (!getCollisionArea(&left, &top, &right, &bottom)) {
        return isCorrected;
    }
    if (pos.m_x < left + size) {
        pos.m_x = left + size;
        isCorrected = 1;
    }
    if (pos.m_x > right - size) {
        pos.m_x = right - size;
        isCorrected = 1;
    }
    if (pos.m_z < top + size) {
        pos.m_z = top + size;
        isCorrected = 1;
    }
    if (pos.m_z > bottom - size) {
        pos.m_z = bottom - size;
        isCorrected = 1;
    }
    if (isCorrected) {
        outPos->m_x = pos.m_x;
        outPos->m_y = pos.m_y;
        outPos->m_z = pos.m_z;
    }
    return isCorrected;
}

static const u8 lbl_2_rodata_38C[4] = { 0x13, 0x16, 0x15, 0x14 };

namespace nw4r {
namespace g3d {
struct ResVtxPosData {
    u8 unk0[0x1E];
    u16 numPos; // 0x1E
};

class ResVtxPos {
public:
    ResVtxPosData* m_data;
    ResVtxPos(void* data) : m_data((ResVtxPosData*)data) { }
    void GetVtxAttrFmt(GXCompCnt* count, GXCompType* type, u8* frac) const;
    void GetArray(const void** base, u8* stride) const;
};
}
}

// TODO: clean up, give variables real names
namespace jj_B048 {

extern "C" void* GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(void* handle, int index);
extern "C" s32 GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(void* handle);
}

s32 tyFigDisp2Task::getCollisionArea(f32* arg1, f32* arg2, f32* arg3, f32* arg4) {
    char* self = (char*)this;
    void* sp8;
    Vec a;
    Vec b;
    char* base;
    char* p;
    char* obj;
    s32 count;
    s32 i;
    char* q;

    sp8 = 0;
    base = self + (*(s32*)(self + 0x2BC) + 2) * 4;
    p = *(char**)(base + 0xE8);
    obj = *(char**)(p + 0x10);
    sp8 = *(void**)(obj + 0xE8);
    count = jj_B048::GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&sp8);
    if (count == 0) {
        return 0;
    }
    for (i = 0; (u32)i < (u32)count; i++) {
        q = (char*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&sp8, i);
        a = *(Vec*)(q + 0x20);
        b = *(Vec*)(q + 0x2C);
        if (i <= 0) {
            *arg1 = a.x;
            *arg2 = a.z;
            *arg3 = b.x;
            *arg4 = b.z;
        } else {
            if (a.x < *arg1) {
                *arg1 = a.x;
            }
            if (b.x > *arg3) {
                *arg3 = b.x;
            }
            if (a.z < *arg2) {
                *arg2 = a.z;
            }
            if (b.z > *arg4) {
                *arg4 = b.z;
            }
        }
    }
    return 1;
}

float tyFigDisp2Task::getCorrectFigY(int slot, float x, float z) {
    float squareSize;
    Vec2f edge;
    Vec2f normal;
    Vec2f target(x, z);
    nw4r::g3d::ResMdl mdl(NULL);
    nw4r::g3d::ResVtxPos vtx(NULL);
    GXCompCnt compCnt;
    GXCompType compType;
    const Vec3f* positions;
    u8 frac = 0;
    u8 stride;
    float height = -10000.0f;
    mdl = unkE8[unk2BC + 2]->m_sceneModel->m_resMdl;
    u32 count = jj_B048::GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    if (count == 0) {
        return 0.0f;
    }
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetVtxAttrFmt(&compCnt, &compType, &frac);
        vtx.GetArray((const void**)&positions, &stride);
        const Vec3f* first = positions;
        if (height >= first->m_y) {
            continue;
        }
        positions++;
        int j;
        for (j = 1; j < vtx.m_data->numPos - 1; j++) {
            const Vec3f* next = positions + 1;
            edge.set(positions->m_x - first->m_x, positions->m_z - first->m_z);
            normal.set(-(target.m_y - first->m_z), target.m_x - first->m_x);
            if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                edge.set(next->m_x - positions->m_x, next->m_z - positions->m_z);
                normal.set(-(target.m_y - positions->m_z), target.m_x - positions->m_x);
                if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                    edge.set(first->m_x - next->m_x, first->m_z - next->m_z);
                    normal.set(-(target.m_y - next->m_z), target.m_x - next->m_x);
                    if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                        break;
                    }
                }
            }
            positions = next;
        }
        if (j < vtx.m_data->numPos - 1) {
            height = positions->m_y;
        }
    }
    Matrix mtx(true);
    mtx = getFigStandNodeMatrix(slot);
    Vec3f scale;
    getScalingFactor(&mtx, &scale);
    tyFigListData* data = &m_list->m_data[unk4C[slot].unk0 ? unk4C[slot].unk4 : -1];
    float size = 6.965f * (data->unk38 * scale.m_x);
    squareSize = size * size;
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetArray((const void**)&positions, &stride);
        if (height >= positions->m_y) {
            continue;
        }
        int j;
        for (j = 0; j < vtx.m_data->numPos; j++) {
            Vec2f position(positions->m_x, positions->m_z);
            Vec2f diff;
            diff.m_x = target.m_x - position.m_x;
            diff.m_y = target.m_y - position.m_y;
            if (diff.lengthSq() < squareSize) {
                break;
            }
            positions++;
        }
        if (j < vtx.m_data->numPos) {
            height = positions->m_y;
        }
    }
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetArray((const void**)&positions, &stride);
        const Vec3f* first = positions;
        if (height >= first->m_y) {
            continue;
        }
        positions++;
        int j;
        for (j = 1; j < vtx.m_data->numPos - 1; j++) {
            const Vec3f* next = positions + 1;
            float length;
            float distance;
            edge.m_y = positions->m_z - first->m_z;
            edge.m_x = positions->m_x - first->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(1.0f / length, &edge);
                normal.set(target.m_x - first->m_x, target.m_y - first->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            edge.m_y = next->m_z - positions->m_z;
            edge.m_x = next->m_x - positions->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(1.0f / length, &edge);
                normal.set(target.m_x - positions->m_x, target.m_y - positions->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            edge.m_y = first->m_z - next->m_z;
            edge.m_x = first->m_x - next->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(1.0f / length, &edge);
                normal.set(target.m_x - next->m_x, target.m_y - next->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            positions = next;
        }
        if (j < vtx.m_data->numPos - 1) {
            height = positions->m_y;
        }
    }
    if (-10000.0f == height) {
        height = 0.0f;
    }
    if (!unk259) {
        height -= 1.48f;
    }
    return height;
}

// TODO: clean up, give variables real names
namespace jj_B918 {

static inline unsigned char readControllerMap(const unsigned char* map, int index)
{
    return index[map];
}

extern "C" {
void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void setTrans__8MuObjectFP5Vec3f(void*, const float*);
}

}

static const u8 lbl_2_rodata_394[4] = { 0x1A, 0x1B, 0x1C, 0x1D };

void tyFigDisp2Task::setPhotoHelpVisible(int flag)
{
    using namespace jj_B918;
    char* self = (char*)this;
    gfPadStatus status;
    unsigned int index;

    removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
              *(void**)(*(char**)(self + 0x14c) + 0x10));

    const unsigned char* table = lbl_2_rodata_394;
    for (unsigned int i = 0; i < 4; ++i, ++table) {
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
                  *(void**)(*(char**)(self + 0xe8 + *table * 4) + 0x10));
    }

    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
              *(void**)(*(char**)(self + 0x14c) + 0x10));

    g_gfPadSystem->getSysPadStatus(*(int*)(self + 0x25c), &status);

    void* context = *(void**)(self + 0x40);
    table = lbl_2_rodata_394;
    unsigned int padType = status.m_controllerType;
    table += padType;
    index = *table;

    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(context,
              *(void**)(*(char**)(self + 0xe8 + index * 4) + 0x10));

    void* object = *(void**)(self + 0xe8 + (unsigned char)index * 4);
    if (flag) {
        float pos[3];
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        setTrans__8MuObjectFP5Vec3f(object, pos);
    } else {
        float pos[3];
        pos[0] = 0.0f;
        pos[1] = 50.0f;
        pos[2] = 0.0f;
        setTrans__8MuObjectFP5Vec3f(object, pos);
    }
}

static const u32 lbl_2_rodata_3A0[4] = { 0x200, 0x200, 0x40, 0x400 };
static const u32 lbl_2_rodata_3B0[4] = { 0x10, 0xC000, 0x200000, 0x200000 };

// TODO: clean up, give variables real names
namespace jj_BA2C {
extern "C" {
void readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(void* self, const char* name, int heap, int a, int b);
void readRequest__14gfFileIOHandleFPCcPvii(void* self, const char* name, void* buf, int a, int b);
void* getGlobalRecordMenuDatap__10GameGlobalFv(void* global);
extern void* g_GameGlobal;

void fn_2_BA2C(u8* self) {
    char buf[64];
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x264, lbl_2_data_EFC, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x268, lbl_2_data_F20, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x26c, lbl_2_data_F38, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x270, lbl_2_data_F58, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x274, lbl_2_data_F70, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x278, lbl_2_data_F8C, 0x2b, 0, 0);
    u8* rec = (u8*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal);
    u8* handle = self + 0x280;
    char* name = lbl_2_data_FE4;
    if ((rec[0x28] >> 7) & 1) {
        name = lbl_2_data_FB4;
    }
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(handle, name, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x284, lbl_2_data_1010, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x288, lbl_2_data_1030, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x28c, lbl_2_data_1050, 0x2b, 0, 0);
    sprintf(buf, lbl_2_data_11B8, self[0x44]);
    readRequest__14gfFileIOHandleFPCcPvii(self + 0x290, buf, *(void**)(self + *(int*)(self + 0x2b8) * 4 + 0x2b0), 0, 0);
    int n = *(int*)(self + 0x2b8) + 1;
    *(int*)(self + 0x2b8) = n;
    if (n >= 2) {
        *(int*)(self + 0x2b8) = 0;
    }
}
}
}

static MuAnimIdxData lbl_2_data_127C[3] = {
    { 0.0f, 0.0f, 0, 0, 0x12 },
    { 0.0f, 19.0f, 0, 0, 0x12 },
    { 20.0f, 38.0f, 0, 0, 0x12 },
};

// TODO: clean up, give variables real names
namespace jj_BBC4 {
extern "C" {
int isReady__14gfFileIOHandleCFv(const void*);
int isLoadFinish__20tyFigListDataManagerFv(void*);
int getReturnStatus__14gfFileIOHandleCFv(const void*);
void* getBuffer__14gfFileIOHandleCFv(const void*);
void release__14gfFileIOHandleFv(void*);
void Init__Q34nw4r3g3d7ResFileFPv(void*);
void* GetResAnmScn__Q34nw4r3g3d7ResFileCFi(void*, int);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(void*, void*);
void setInfoCamAnm__12scTyFigDisp2FPQ34nw4r3g3d9ResAnmScn(int, void*);
void setCameraFromScene__12scTyFigDisp2Fv(int);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(int, int);
void initMsg__14tyFigDisp2TaskFv(void*);
void setAnimIdx__8MuObjectFP13MuAnimIdxDatab(int, void*, int);
void endKeepScreen__17gfKeepFrameBufferFv(void*);
extern char* g_gfApplication;
}

extern "C" int fn_2_BBC4(void* arg0) {
    char* self = (char*)arg0;
    void* buf;
    int i = 0;
    char* h = self + 0x264;
    do {
        if (!isReady__14gfFileIOHandleCFv(h)) {
            return 0;
        }
        i++;
        h += 4;
    } while (i < 11);

    if (!isLoadFinish__20tyFigListDataManagerFv(*(void**)(self + 0xD8))) {
        return 0;
    }
    if (!isReady__14gfFileIOHandleCFv(self + 0x290)) {
        return 0;
    }

    void* sp10;
    void* spC;
    int sp8;
    ((tyFigDisp2Task*)self)->createModel();
    sp8 = 0;
    buf = 0;
    setCameraFromScene__12scTyFigDisp2Fv(*(int*)(self + 0x40));
    spC = buf;
    if (getReturnStatus__14gfFileIOHandleCFv(self + 0x280) == 0x15) {
        buf = 0;
    } else {
        buf = getBuffer__14gfFileIOHandleCFv(self + 0x280);
        release__14gfFileIOHandleFv(self + 0x280);
    }
    if (buf != 0) {
        spC = buf;
        Init__Q34nw4r3g3d7ResFileFPv(&spC);
    }
    *(void**)(self + 0xE4) = spC;

    void* r = GetResAnmScn__Q34nw4r3g3d7ResFileCFi(self + 0xE4, 0);
    sp8 = (int)r;
    sp10 = r;
    Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&sp8, &sp10);
    setInfoCamAnm__12scTyFigDisp2FPQ34nw4r3g3d9ResAnmScn(*(int*)(self + 0x40), &sp8);
    initMsg__14tyFigDisp2TaskFv(self);

    int n = *(int*)(self + 0x2B8) - 1;
    if (n < 0) {
        n = 1;
    }
    *(void**)(self + 0xA0) = *(void**)(self + 0x2B0 + n * 4);
    Init__Q34nw4r3g3d7ResFileFPv(self + 0xA0);
    release__14gfFileIOHandleFv(self + 0x290);

    unsigned char* u = (unsigned char*)self;
    int cnt = 0;
    if (((u[0x4C]) >> 7) & 1) {
        cnt = 1;
    }
    if (((u[0x60]) >> 7) & 1) {
        cnt += 1;
    }
    if (((u[0x74]) >> 7) & 1) {
        cnt += 1;
    }
    if (((u[0x88]) >> 7) & 1) {
        cnt += 1;
    }
    if (cnt > 0) {
        return 1;
    }

    endKeepScreen__17gfKeepFrameBufferFv(*(char**)&g_gfApplication + 0xD0);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(int*)(self + 0x40), *(int*)(self + 0x178));
    ((tyFigDisp2Task*)self)->changeBG(*(int*)(self + 0x254), (nw4r::g3d::ResFile*)(self + 0xA0));
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(int*)(self + 0x40), *(int*)(self + 0x29C));

    char* p = self;
    for (int j = 0; j < 4; j++) {
        setAnimIdx__8MuObjectFP13MuAnimIdxDatab(*(int*)(p + 0x108), (char*)lbl_2_data_127C, 0);
        p += 4;
    }
    return 2;
}
}

// TODO: clean up, give variables real names

void tyFigDisp2Task::mainStepInitialFigLoadInit(tyFigDisp2Task* task) {
    char path[0x40];
    for (int i = 0; i < 4; i++) {
        if (task->unk4C[i].unk0) {
            sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->unk4C[i].unk0 ? task->unk4C[i].unk4 : -1].name);
            task->m_handle.readRequest(path, task->m_figBuf[i], 0, 0);
            task->unk294 = i;
            return;
        }
    }
}

int tyFigDisp2Task::mainStepInitialFigLoadMain(tyFigDisp2Task* task) {
    char path[0x40];
    if (!task->m_handle.isReady()) {
        return 1;
    }
    nw4r::g3d::ResFile* resFile = &task->unkC4[task->unk294];
    *resFile = nw4r::g3d::ResFile(task->m_figBuf[task->unk294]);
    nw4r::g3d::ResFile::Init(resFile);
    task->m_handle.release();
    for (task->unk294++; task->unk294 < 4; task->unk294++) {
        int slot = task->unk294;
        if (task->unk4C[slot].unk0) {
            sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->unk4C[slot].unk0 ? task->unk4C[slot].unk4 : -1].name);
            task->m_handle.readRequest(path, task->m_figBuf[slot], 0, 0);
            return 1;
        }
    }
    g_gfApplication->unkD0.endKeepScreen();
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk178);
    task->changeBG(task->unk254, &task->unkA0);
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->m_scnGroup);
    struct { int i; } count;
    for (count.i = 0; count.i < 4; count.i++) {
        task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
    }
    for (int i = 0; i < 4; i++) {
        if (task->unk4C[i].unk0) {
            task->prepareFigMdl(i, task->unk4C[i].unk0 ? task->unk4C[i].unk4 : -1, &task->unkC4[i]);
            float angle;
            float x = task->unk4C[i].unk8;
            float z = task->unk4C[i].unkC;
            float y = task->getCorrectFigY(i, x, z);
            MuObject* const& figure = (MuObject*)task->unkE8[i + 4];
            const Matrix& node = task->getFigStandNodeMatrix(i);
            Matrix mtx(true);
            mtx = node;
            const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
            Vec3f trans;
            Vec3f offset;
            mtx.mulPos(&origin, &offset);
            float transZ = z + offset.m_z;
            float transY = 1.5f + (y + offset.m_y);
            float transX = x + offset.m_x;
            trans.m_z = transZ;
            trans.m_x = transX;
            trans.m_y = transY;
            figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[i];
            figPos->unk8 = x;
            figPos->unkC = z;
            angle = task->unk4C[i].unk10;
            Vec3f rot(0.0f, angle, 0.0f);
            task->unkE8[(u32)(i + 4)]->setObjRotate(&rot);
            task->unk4C[i].unk10 = angle;
        }
    }
    return 3;
}

void tyFigDisp2Task::mainStepNoFigureInit(tyFigDisp2Task* task) {
    task->m_msg->printIndex(6, 5, NULL);
}

// TODO: clean up, give variables real names
namespace jj_C1F8 {

struct Vec2 {
    float x, y;
    Vec2() {}
    Vec2(const Vec2& other) { x = other.x; y = other.y; }
};
struct PadCopy {
    int words[6];
    Vec2 vectors[3];
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8;
    int last;
};

static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xf0, &status);
    return status;
}
}

int tyFigDisp2Task::mainStepNoFigureMain(tyFigDisp2Task* task) {
    using namespace jj_C1F8;
    char* self = (char*)task;
    PadCopy status(*(PadCopy*)&getSysPad());
    if ((status.words[3] != 0) || (*(int*)(self + 0x19c) != 0)) {
        MuMsg* msg = *(MuMsg**)(self + 0xd4);
        msg->printf(6, "");
        if (status.words[3] & 0x1100) {
            return 4;
        }
        return 3;
    }
    return *(int*)(self + 0x238);
}

// TODO: clean up, give variables real names
namespace jj_C398 {

extern "C" {
void* getInstance__16CameraControllerFv();
void* __dynamic_cast(void*, long, const void*, const void*, short);
extern const char lbl_2_data_1360[];
extern const char __RTTI__18gfCameraController[];
}
}

void tyFigDisp2Task::mainStepSelCommandInit(tyFigDisp2Task* task) {
    using namespace jj_C398;
    u8* self = (u8*)task;
    char* cam = (char*)getInstance__16CameraControllerFv();
    char* p = (char*)__dynamic_cast(*(void**)(cam + 0x48), 4, lbl_2_data_1360,
                                    jj_C398::__RTTI__18gfCameraController, 0);
    ((tyFigDisp2Task*)self)->dispCommandCursor(*(u32*)(self + 0x240), *(u32*)(self + 0x244));
    self[0x230] = 1;
    *(u32*)(self + 0x2fc) = *(u32*)(p + 0x40);
}

namespace jj_DC58 {
static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    return status;
}

static inline void copyPadStatus(gfPadStatus& destination, const gfPadStatus& source) {
    destination.m_buttonsCurrentFrame = source.m_buttonsCurrentFrame;
    destination.m_buttonsCurrentFrame2 = source.m_buttonsCurrentFrame2;
    destination.m_buttonsHeld = source.m_buttonsHeld;
    destination.m_buttonsPressedThisFrame = source.m_buttonsPressedThisFrame;
    destination.m_buttonsReleasedThisFrame = source.m_buttonsReleasedThisFrame;
    destination.m_buttonsPressedThisFrame2 = source.m_buttonsPressedThisFrame2;
    destination._0x18 = source._0x18;
    destination._0x1c = source._0x1c;
    destination._0x20 = source._0x20;
    destination._0x24 = source._0x24;
    destination._0x28 = source._0x28;
    destination._0x2c = source._0x2c;
    destination.m_stickX = source.m_stickX;
    destination.m_stickY = source.m_stickY;
    destination.m_subStickX = source.m_subStickX;
    destination.m_subStickY = source.m_subStickY;
    destination.m_lTriggerAnalog = source.m_lTriggerAnalog;
    destination.m_rTriggerAnalog = source.m_rTriggerAnalog;
    destination._0x36 = source._0x36;
    destination._0x37 = source._0x37;
    destination.m_error = source.m_error;
    destination.m_controllerType = source.m_controllerType;
}
}

int tyFigDisp2Task::mainStepSelCommandMain(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    int buttons = task->unk190.m_trigger;
    gfPadStatus status;
    jj_DC58::copyPadStatus(status, jj_DC58::getSysPad());
    int row = task->unk240;
    int slot = task->m_figSlot;
    fn_800A8C18(controller, 1);
    int figNo = controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    if (buttons & 8) {
        if (row >= 1) {
            int next = row - 1;
            next = next > 0 ? next : 0;
            slot = next < 3 ? next : 3;
            row = 0;
        }
        task->unk190.initRepeatCounter(8);
    }
    if (buttons & 4) {
        if (row == 0) {
            int next = slot + 1 > 1 ? slot + 1 : 1;
            row = next < 3 ? next : 3;
        }
        task->unk190.initRepeatCounter(4);
    }
    if (buttons & 2) {
        if (row == 0) {
            slot++;
            if (slot >= 4) {
                slot = 0;
            }
            if (slot >= 3) {
                task->unk190.initRepeatCounter(2);
            }
        } else {
            row++;
            if (row >= 4) {
                row = 1;
            }
            if (row >= 3) {
                task->unk190.initRepeatCounter(2);
            }
        }
    }
    if (buttons & 1) {
        if (row == 0) {
            slot--;
            if (slot < 0) {
                slot = 3;
            }
            if (slot <= 0) {
                task->unk190.initRepeatCounter(1);
            }
        } else {
            row--;
            if (row < 1) {
                row = 3;
            }
            if (row <= 1) {
                task->unk190.initRepeatCounter(1);
            }
        }
    }
    if (row != task->unk240 || slot != task->m_figSlot) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        task->dispCommandCursor(row, slot);
        task->unk240 = row;
        task->m_figSlot = slot;
        if (row == 0 && task->unk4C[slot].unk0 && slot != controller->unk28_0.unk18) {
            controller->unk28_0.unk18 = slot;
            fn_800A709C(controller, slot);
            if (slot >= 0) {
                task->unk2EC[slot] = 30;
            }
            task->unk2FC = slot;
        }
    }
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    int step = task->unk238;
    if (pressed & 0x1100) {
        switch (row) {
        case 1: {
            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (task->unk4C[i].unk0) {
                    count++;
                }
            }
            if (count > 0) {
                step = 13;
            }
            break;
        }
        case 0:
            if (task->unk4C[slot].unk0) {
                step = 7;
            } else {
                step = 4;
            }
            break;
        case 2:
            step = 9;
            break;
        case 3:
            step = 14;
            break;
        }
        if (step != task->unk238) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            task->m_scene->removeMdlLayer2(task->unkE8[17]->m_sceneModel);
            task->unk190.unkA0_0 = 0;
        }
    }
    if (pressed & 0x200) {
        step = 16;
    }
    return step;
}

// TODO: clean up, give variables real names
namespace jj_C8C0 {
extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__14tyFigTableTaskFv(void*, void*, int, int, int);
void drawListPage__14tyFigTableTaskFv(void*);
void setFigureData__14tyFigTableTaskFv(void*, unsigned int, int);
void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
}

struct Class_728_base {
    char pad[0x3c];
};

class Class_728 : public Class_728_base {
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
    char pad[0x1CC];
    unsigned short owned[1];
};

struct Entry {
    unsigned char flag;
    char pad1[3];
    unsigned int idx;
    char pad2[0xC];
};

struct Self {
    char pad0[0x40];
    void* f40;
    char pad44[0x4C - 0x44];
    Entry entries[4];
    char padA0[0xA4 - 0x9C];
    char sub0A4[0xD8 - 0xA4];
    int fD8;
    int fDC;
    int fE0;
    char padE4[0x178 - 0xE4];
    void* f178;
    char pad17C[0x184 - 0x17C];
    Class_728* f184;
    char pad188[0x248 - 0x188];
    unsigned int f248;
    int f24C;
};
}

void tyFigDisp2Task::mainStepInFigListInit(tyFigDisp2Task* task) {
    using namespace jj_C8C0;
    int dc;
    int e0;
    int d8;
    d8 = ((Self*)task)->fD8;
    e0 = ((Self*)task)->fE0;
    dc = ((Self*)task)->fDC;
    Class_728* obj = (Class_728*)__nw__FUlQ25Heaps8HeapType(0x720, 0x2A);
    if (obj != 0) {
        obj = (Class_728*)__ct__14tyFigTableTaskFv(obj, ((Self*)task)->sub0A4, dc, e0, d8);
    }
    obj->slot21();
    ((Self*)task)->f184 = obj;
    Entry* e = ((Self*)task)->entries;
    char* p = (char*)task;
    for (int i = 0; i < 4; i++) {
        unsigned int idx;
        if ((e->flag >> 7) & 1) {
            idx = *(unsigned int*)(p + 0x50);
        } else {
            idx = 0xFFFFFFFF;
        }
        if (idx != 0xFFFFFFFF) {
            Class_728* o = ((Self*)task)->f184;
            if (o->owned[idx] != 0) {
                o->owned[idx] = o->owned[idx] - 1;
                drawListPage__14tyFigTableTaskFv(o);
            }
        }
        e++;
        p += 0x14;
    }
    if (((Self*)task)->f248 != 0xFFFFFFFF) {
        setFigureData__14tyFigTableTaskFv(((Self*)task)->f184, ((Self*)task)->f248, ((Self*)task)->f24C);
    }
    removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(((Self*)task)->f40, ((Self*)task)->f178);
}

// TODO: clean up, give variables real names
namespace jj_C9D4 {
extern "C" {
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void exit__6gfTaskFv(void*);
}
}

int tyFigDisp2Task::mainStepInFigListMain(tyFigDisp2Task* task) {
    using namespace jj_C9D4;
    void* self = (void*)task;
    char* s = (char*)self;
    char* obj = *(char**)(s + 0x184);
    int state = *(int*)(obj + 0x44);
    switch (state)
    {
    case 3:
        exit__6gfTaskFv(obj);
        *(char**)(s + 0x184) = 0;
        addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(char**)(s + 0x40), *(char**)(s + 0x178));
        return *(unsigned char*)(s + 0x250) ? 5 : 3;
    case 0:
        break;
    case 1:
    {
        int idx = *(int*)(obj + 0x140);
        *(int*)(s + 0x248) = *(int*)(obj + idx * 4 + 0x50);
        *(int*)(s + 0x24c) = *(int*)(obj + 0x12c);
        *(unsigned char*)(s + 0x250) = 1;
        break;
    }
    case 2:
        *(unsigned char*)(s + 0x250) = 0;
        break;
    default:
        break;
    }
    return *(int*)(s + 0x238);
}

void tyFigDisp2Task::mainStepLoadFigureInit(tyFigDisp2Task* task) {
    char path[0x40];
    int slot = task->m_figSlot;
    sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->m_figIndex].name);
    task->m_handle.readRequest(path, task->m_figBuf[slot], 0, 0);
}

// TODO: clean up, give variables real names
namespace jj_CB10 {
extern "C" bool isReady__14gfFileIOHandleCFv(const void*);
extern "C" void Init__Q34nw4r3g3d7ResFileFPv(void*);
extern "C" void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
extern "C" void release__14gfFileIOHandleFv(void*);
extern "C" void* g_sndSystem;
}

int tyFigDisp2Task::mainStepLoadFigureMain(tyFigDisp2Task* task) {
    using namespace jj_CB10;
    void* self = (void*)task;
    char* p = (char*)self;
    if (!isReady__14gfFileIOHandleCFv(p + 0x290)) return 5;

    int i = *(int*)(p + 0x244);
    char* q = p + i * 4;
    int x = *(int*)(q + 0x2A0);
    *(int*)(q + 0xC4) = x;

    i = *(int*)(p + 0x244);
    q = p + i * 4;
    Init__Q34nw4r3g3d7ResFileFPv(q + 0xC4);

    i = *(int*)(p + 0x244);
    ((tyFigDisp2Task*)self)->appearFig(i, *(int*)(p + 0x248), (nw4r::g3d::ResFile*)(p + i * 4 + 0xC4));
    playSE__9sndSystemF5SndIDiiii(jj_CB10::g_sndSystem, 0x1EE6, -1, 0, 0, -1);
    release__14gfFileIOHandleFv(p + 0x290);
    return 3;
}

// TODO: clean up, give variables real names
namespace jj_CBC0 {

extern "C" {
void* __dynamic_cast(void*, long, const void*, const void*, long);
void addMdlLayer6__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void setTrans__8MuObjectFP5Vec3f(MuObject*, const Vec3f*);
extern const char lbl_2_data_1360[];
extern const char __RTTI__18gfCameraController[];
}
inline void setFlag(void* p) { *(int*)((char*)p + 12) = 1; }
struct Entry {
    float x;
    float y;
    char pad[12];
};
inline void setPosition(Vec3f* p, float x, float z) { p->m_x = x; p->m_y = 0.0f; p->m_z = z; }
struct Menu {
    char pad0[0x40];
    void* field40;
    char pad44[0x10];
    Entry entries[1];
    char pad68[0xe8 - 0x68];
    MuObject* objects[18];
    MuObject* object130;
    char pad134[0x48];
    void* field17c;
    char pad180[0xc4];
    int index;
};
}

void tyFigDisp2Task::mainStepMoveFigInit(tyFigDisp2Task* task) {
    using namespace jj_CBC0;
    Menu* self = (Menu*)task;
    char* cam = (char*)CameraController::getInstance();
    setFlag(__dynamic_cast(*(void**)(cam + 0x48), 4, lbl_2_data_1360, jj_CBC0::__RTTI__18gfCameraController, 0));
    addMdlLayer6__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->field40, self->field17c);
    Entry* entry = &self->entries[self->index];
    Vec3f pos;
    float x = entry->x;
    float z = entry->y;
    setPosition(&pos, x, z);
    setTrans__8MuObjectFP5Vec3f(self->object130, &pos);
    float zero = 0.0f;
    MuObject* obj;
    const unsigned char* p = lbl_2_rodata_38C;
    int i = 0;
    for (; i < 4; ++i, ++p) {
        obj = self->objects[*p];
        if (zero != obj->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(zero);
            obj->setFrameNode(0.0f);
        }
    }
}

int tyFigDisp2Task::mainStepMoveFigMain(tyFigDisp2Task* task) {
    float speed = 0.05235988f;
    // MATCH-ONLY: the locals live in a struct, which gives them the registers of an inlined function's locals.
    struct {
        cmPhotoController* controller;
        int slot;
        MuObject* figure;
    } work;
    work.controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    gfPadStatus status;
    // MATCH-ONLY: the struct around the pad status makes the first copy a copy of words, as a return value is.
    struct {
        gfPadStatus status;
    } pad, sysPad;
    g_gfPadSystem->getSysPadStatus(0xF0, &sysPad.status);
    pad = sysPad;
    status = pad.status;
    float stickX;
    float stickY;
    float angle;
    float x;
    float y;
    float z;
    Vec3f corrected;
    Vec3f figPos;
    Vec3f cursorPos;
    task->getStick(&stickX, &stickY);
    work.slot = task->m_figSlot;
    x = task->unk4C[work.slot].unk8;
    z = task->unk4C[work.slot].unkC;
    x += stickX;
    z -= stickY;
    if (task->correctFig(&corrected, work.slot, x, z)) {
        x = corrected.m_x;
        z = corrected.m_z;
    }
    y = task->getCorrectFigY(work.slot, x, z);
    {
        work.figure = task->unkE8[work.slot + 4];
        const Matrix& stand = task->getFigStandNodeMatrix(work.slot);
        Matrix node(true);
        node = stand;
        const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
        Vec3f trans;
        Vec3f offset;
        node.mulPos(&origin, &offset);
        trans.m_z = z + offset.m_z;
        trans.m_y = 1.5f + (y + offset.m_y);
        trans.m_x = x + offset.m_x;
        work.figure->setTrans(&trans);
        unk4C_t* place = &task->unk4C[work.slot];
        place->unk8 = x;
        place->unkC = z;
    }
    work.controller->unk64_0 = x;
    work.controller->unk68 = z;
    figPos.m_x = x;
    figPos.m_y = y;
    figPos.m_z = z;
    work.controller->setFigPosList(work.slot, &figPos);
    cursorPos.m_x = x;
    cursorPos.m_y = y;
    cursorPos.m_z = z;
    task->unkE8[18]->setTrans(&cursorPos);
    {
        bool isPushed = stickX > 0.0f;
        MuObject* arrow = task->unkE8[22];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickX < 0.0f;
        MuObject* arrow = task->unkE8[20];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickY > 0.0f;
        MuObject* arrow = task->unkE8[21];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickY < 0.0f;
        MuObject* arrow = task->unkE8[19];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    angle = task->unk4C[task->m_figSlot].unk10;
    float turn = task->getRotControl();
    angle -= turn * speed;
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    if (angle <= -3.1415927f) {
        angle += 6.2831855f;
    }
    int turned = task->m_figSlot;
    Vec3f rot(0.0f, angle, 0.0f);
    task->unkE8[turned + 4]->setObjRotate(&rot);
    task->unk4C[turned].unk10 = angle;
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        cmPhotoController* photo = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        photo->unkC = 0;
        task->m_scene->removeMdlLayer6((nw4r::g3d::ScnMdl*)task->unk17C);
        return 3;
    }
    return task->unk238;
}

// TODO: clean up, give variables real names
namespace jj_D3E8 {
extern "C" {
void* __dynamic_cast(void*, long, const void*, const void*, long);
extern char lbl_2_data_1360[];
extern char __RTTI__18gfCameraController[];
}
}

void tyFigDisp2Task::mainStepClearFigInit(tyFigDisp2Task* task) {
    using namespace jj_D3E8;
    char* cam = (char*)CameraController::getInstance();
    char* p = (char*)__dynamic_cast(*(void**)(cam + 0x48), 4, lbl_2_data_1360, jj_D3E8::__RTTI__18gfCameraController, 0);
    int index = -1;
loop:
    index++;
    if (index >= 4) index = 0;
    if (index == -1) {
        index = -1;
    } else if (!task->unk4C[index].unk0) {
        goto loop;
    }
    task->m_figSlot = index;
    for (int i = 0; i < 4; i++) {
        task->setFigSlotIconCursorState(i, 0);
    }
    task->setFigSlotIconCursorState(index, 1);
    MuObject* obj = task->unkE8[12];
    float frame = lbl_2_rodata_360[0];
    obj->setFrameVisible(frame);
    obj->setFrameNode(frame);
    *((char*)task + 0x230) = 1;
    task->unk2FC = *(int*)(p + 0x40);
}

int tyFigDisp2Task::mainStepClearFigMain(tyFigDisp2Task* task) {
    int figId;
    u32 pressed;
    int slot;
    cmPhotoController* controller;
    // MATCH-ONLY: the structs around single locals (menu, work) order the registers.
    struct { int buttons; } menu;
    controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    fn_800A8C18(controller, 1);
    int figNo = controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    menu.buttons = task->unk190.m_trigger;
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    slot = task->m_figSlot;
    if (menu.buttons & 2) {
        int next = task->m_figSlot;
        do {
            next++;
            if (next >= 4) {
                next = 0;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
            int last = 4;
            do {
                last--;
                if (last < 0) {
                    last = 3;
                }
                if (last == 4) {
                    last = -1;
                    break;
                }
            } while (!task->unk4C[last].unk0);
            if (next == last) {
                task->unk190.initRepeatCounter(2);
            }
        }
    }
    if (menu.buttons & 1) {
        int next = slot;
        do {
            next--;
            if (next < 0) {
                next = 3;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
            int last = -1;
            do {
                last++;
                if (last >= 4) {
                    last = 0;
                }
                if (last == -1) {
                    last = -1;
                    break;
                }
            } while (!task->unk4C[last].unk0);
            if (next == last) {
                task->unk190.initRepeatCounter(1);
            }
        }
    }
    pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & 0x1100) {
        figId = task->unk4C[slot].unk0 ? task->unk4C[slot].unk4 : -1;
        controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        if (slot == controller->unk28_0.unk18) {
            int none = -1;
            controller->unk28_0.unk18 = none;
            fn_800A709C(controller, -1);
            task->unk2FC = none;
        }
        struct { nw4r::g3d::ScnMdlExpand* group; } work;
        work.group = task->unk168[slot];
        task->m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        work.group->Remove(task->unkE8[slot + 8]->m_sceneModel);
        work.group->Destroy();
        task->unk168[slot] = NULL;
        delete task->unkE8[slot + 4];
        task->unkE8[slot + 4] = NULL;
        task->unk4C[slot].unk0 = 0;
        task->unk2EC[slot] = 0;
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->removeFigPosList(slot);
        g_sndSystem->playSE((SndID)0x1EE7, -1, 0, 0, -1);
        int next = slot;
        do {
            next++;
            if (next >= 4) {
                next = 0;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
        } else {
            task->m_figIndex = figId;
            task->unk240 = 0;
            return 3;
        }
    }
    if (slot != task->m_figSlot) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        for (int i = 0; i < 4; i++) {
            task->setFigSlotIconCursorState(i, false);
        }
        task->setFigSlotIconCursorState(slot, true);
        MuObject* object = task->unkE8[12];
        const float& frame = 4.0f;
        object->setFrameVisible(frame);
        object->setFrameNode(frame);
        task->m_figSlot = slot;
        if (slot != controller->unk28_0.unk18) {
            controller->unk28_0.unk18 = slot;
            fn_800A709C(controller, slot);
            if (slot >= 0) {
                task->unk2EC[slot] = 30;
            }
            task->unk2FC = slot;
        }
    }
    if (pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 3;
    }
    return task->unk238;
}

// TODO: clean up, give variables real names
namespace jj_DA98 {
extern "C" void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
extern "C" void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
extern "C" void setFrameNode__8MuObjectFf(void*, float);
extern "C" void setFrameVisible__8MuObjectFf(void*, float);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setFrame(float);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct MuObject {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad0[0x40];
    void* f40;
    unsigned char flag;
    char pad1[0x144 - 0x45];
    MuObject* obj144;
    MuObject* obj148;
    char pad2[0x178 - 0x14C];
    void* f178;
    char pad2b[0x180 - 0x17C];
    void* f180;
    char pad3[0x254 - 0x184];
    int field254;
};
}

void tyFigDisp2Task::mainStepOpenBGListInit(tyFigDisp2Task* task) {
    using namespace jj_DA98;
    Self* self = (Self*)task;
    removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f178);
    jj_DA98::MuObject* obj = self->obj144;
    setFrameNode__8MuObjectFf(obj, 0.0f);
    obj->inner->base->setFrame(1.0f);
    int idx = self->flag;
    self->field254 = idx;
    jj_DA98::MuObject* obj2 = self->obj148;
    float f = (float)idx;
    setFrameNode__8MuObjectFf(obj2, f);
    setFrameVisible__8MuObjectFf(obj2, f);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f180);
}

// TODO: clean up, give variables real names
namespace jj_DB68 {
extern "C" void setFrameNode__8MuObjectFf(void* obj, float frame);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float getFrame();
    virtual void v7();
    virtual void setFrame(float f);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct Obj {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad[0x144];
    Obj* obj;
    char pad2[0x238 - 0x148];
    int field238;
};
}

int tyFigDisp2Task::mainStepOpenBGListMain(tyFigDisp2Task* task) {
    using namespace jj_DB68;
    Self* self = (Self*)task;
    Obj* obj = self->obj;
    float f = obj->inner->base->getFrame();
    int result;
    if (f >= 9.0f) {
        setFrameNode__8MuObjectFf(obj, 9.0f);
        obj->inner->base->setFrame(0.0f);
        result = 10;
    } else {
        result = self->field238;
    }
    return result;
}

// TODO: clean up, give variables real names
namespace jj_DC00 {
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void setValue(float);
};

struct ObjectData {
    char pad[0x0C];
    Target* target;
};

struct MuObject {
    char pad[0x14];
    ObjectData* data;
};

extern "C" {
void setFrameNode__8MuObjectFf(MuObject* obj, float frame);
}
}

void tyFigDisp2Task::mainStepInBGListInit(tyFigDisp2Task* task) {
    using namespace jj_DC00;
    jj_DC00::MuObject* object = (jj_DC00::MuObject*)task;
    object = *(jj_DC00::MuObject**)((char*)object + 0x144);
    setFrameNode__8MuObjectFf(object, 9.0f);
    object->data->target->setValue(0.0f);
}

// TODO: clean up, give variables real names
namespace jj_DC58 {

extern "C" void initRepeatCounter__16muMenuControllerFi(void*, u32);
}

int tyFigDisp2Task::mainStepInBGListMain(tyFigDisp2Task* task) {
    using namespace jj_DC58;
    char* self = (char*)task;
    int flags = *(int*)(self + 0x1A0);
    gfPadStatus status;
    copyPadStatus(status, getSysPad());
    int old = *(int*)(self + 0x254);
    int col = old % 2;
    int row = old / 2;
    if (flags & 2) {
        col = col < 1 ? col + 1 : 0;
        if (col == 1) initRepeatCounter__16muMenuControllerFi(self + 0x190, 2);
    }
    if (flags & 1) {
        col = col > 0 ? col - 1 : 1;
        if (col == 0) initRepeatCounter__16muMenuControllerFi(self + 0x190, 1);
    }
    if (flags & 4) {
        row = row < 1 ? row + 1 : 0;
        if (row == 1) initRepeatCounter__16muMenuControllerFi(self + 0x190, 4);
    }
    if (flags & 8) {
        row = row > 0 ? row - 1 : 1;
        if (row == 0) initRepeatCounter__16muMenuControllerFi(self + 0x190, 8);
    }
    MuObject* object;
    int selected = col + row * 2;
    if (selected != old) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        object = *(MuObject**)(self + 0x148);
        float frame = selected;
        object->setFrameNode(frame);
        object->setFrameVisible(frame);
        *(int*)(self + 0x254) = (u8)selected;
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        if (status.m_buttonsPressedThisFrame.bits & 0x1100) {
            *(u8*)(self + 0x44) = selected;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            return 0xB;
        }
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 0xC;
    }
    return *(int*)(self + 0x238);
}

void tyFigDisp2Task::mainStepLoadBGInit(tyFigDisp2Task* task) {
    char path[0x40];
    sprintf(path, lbl_2_data_11B8, task->m_bgNo);
    task->m_handle.readRequest(path, task->m_bgBuf[task->m_bgSlot], 0, 0);
    task->m_bgSlot++;
    if (task->m_bgSlot >= 2) {
        task->m_bgSlot = 0;
    }
}

int tyFigDisp2Task::mainStepLoadBGMain(tyFigDisp2Task* task) {
    nw4r::g3d::ResFile resFile((void*)NULL);
    if (!task->m_handle.isReady()) {
        return 11;
    }
    int bgSlot = task->m_bgSlot - 1;
    if (bgSlot < 0) {
        bgSlot = 1;
    }
    resFile = nw4r::g3d::ResFile(task->m_bgBuf[bgSlot]);
    nw4r::g3d::ResFile::Init(&resFile);
    task->changeBG(task->m_bgNo, &resFile);
    task->m_handle.release();
    struct { int i; } loop;
    for (loop.i = 0; loop.i < 4; loop.i++) {
        if (task->unk4C[loop.i].unk0) {
            float z;
            float x;
            x = task->unk4C[loop.i].unk8;
            z = task->unk4C[loop.i].unkC;
            float y = task->getCorrectFigY(loop.i, x, z);
            struct { MuObject* figure; } work; work.figure = task->unkE8[loop.i + 4];
            Matrix mtx(true);
            mtx = task->getFigStandNodeMatrix(loop.i);
            Vec3f offset;
            mtx.mulPos(&Vec3f(0.0f, 0.0f, 0.0f), &offset);
            Vec3f trans(x + offset.m_x, 1.5f + (y + offset.m_y), z + offset.m_z);
            work.figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[loop.i];
            figPos->unk8 = x;
            figPos->unkC = z;
        }
    }
    return 12;
}

// TODO: clean up, give variables real names
namespace jj_E224 {
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void setValue(float);
};

struct ObjectData {
    char pad[0x0C];
    Target* target;
};

struct MuObject {
    char pad[0x14];
    ObjectData* data;
};

extern "C" {
void setFrameNode__8MuObjectFf(MuObject* obj, float frame);
}
}

void tyFigDisp2Task::mainStepCloseBGListInit(tyFigDisp2Task* task) {
    using namespace jj_E224;
    jj_E224::MuObject* object = (jj_E224::MuObject*)task;
    object = *(jj_E224::MuObject**)((char*)object + 0x144);
    setFrameNode__8MuObjectFf(object, 10.0f);
    object->data->target->setValue(1.0f);
}

// TODO: clean up, give variables real names
namespace jj_E27C {
extern "C" void setFrameNode__8MuObjectFf(void* obj, float frame);
extern "C" void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void* a, void* b);
extern "C" void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void* a, void* b);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float getFrame();
    virtual void v7();
    virtual void setFrame(float f);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct Obj {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad0[0x40];
    void* f40;
    char pad1[0x144 - 0x44];
    Obj* obj;
    char pad2[0x178 - 0x148];
    void* f178;
    char pad2b[0x180 - 0x17C];
    void* f180;
    char pad3[0x238 - 0x184];
    int field238;
};
}

int tyFigDisp2Task::mainStepCloseBGListMain(tyFigDisp2Task* task) {
    using namespace jj_E27C;
    Self* self = (Self*)task;
    Obj* obj = self->obj;
    float f = obj->inner->base->getFrame();
    int result;
    if (f >= 19.0f) {
        setFrameNode__8MuObjectFf(obj, 19.0f);
        obj->inner->base->setFrame(0.0f);
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f180);
        addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f178);
        result = 3;
    } else {
        result = self->field238;
    }
    return result;
}

void tyFigDisp2Task::mainStepAimInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk178);
    task->unk259 = 1;
    task->setPhotoHelpVisible(1);
    struct { int i; } count;
    for (count.i = 0; count.i < 4; count.i++) {
        task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
    }
    struct { int i; } loop;
    for (loop.i = 0; loop.i < 4; loop.i++) {
        if (task->unk4C[loop.i].unk0) {
            float z;
            float x;
            x = task->unk4C[loop.i].unk8;
            z = task->unk4C[loop.i].unkC;
            float y = task->getCorrectFigY(loop.i, x, z);
            struct { MuObject* figure; } work;
            work.figure = task->unkE8[loop.i + 4];
            Matrix mtx(true);
            mtx = task->getFigStandNodeMatrix(loop.i);
            Vec3f offset;
            mtx.mulPos(&Vec3f(0.0f, 0.0f, 0.0f), &offset);
            Vec3f trans(x + offset.m_x, 1.5f + (y + offset.m_y), z + offset.m_z);
            work.figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[loop.i];
            figPos->unk8 = x;
            figPos->unkC = z;
        }
    }
    cmPhotoController* photo =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    if (task->unk2E8) {
        photo->restore(task->unk2C0);
    }
    task->unk2FC = controller->unk28_0.unk18;
}

int tyFigDisp2Task::mainStepAimMain(tyFigDisp2Task* task) {
    // MATCH-ONLY: the structs around single locals (here and below) order the registers.
    struct { cmPhotoController* controller; } camera;
    camera.controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    struct {
        gfPadStatus status;
    } pad, sysPad;
    g_gfPadSystem->getSysPadStatus(0xF0, &sysPad.status);
    pad = sysPad;
    fn_800A8C18(camera.controller, 0);
    int figNo = camera.controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    bool isHelpPressed;
    {
        for (int i = 0; i < 8; i++) {
            gfPadStatus padStatus;
            g_gfPadSystem->getSysPadStatus(i, &padStatus);
            if (padStatus.m_error == gfPadError::NONE &&
                (padStatus.m_buttonsPressedThisFrame.bits & lbl_2_rodata_3A0[padStatus.m_controllerType])) {
                isHelpPressed = true;
                goto isHelpPressed_end;
            }
        }
        isHelpPressed = false;
    }
isHelpPressed_end:
    if (isHelpPressed) {
        // MATCH-ONLY: enum constants keep the branch of the ternary below.
        // HYPOTHESIS: the names of the two animation indices.
        enum {
            Help_Anim_Hide = 1,
            Help_Anim_Show = 2
        };
        int isVisible = task->unk259 == 0;
        task->unk259 = isVisible;
        MuAnimIdxData* anim = &lbl_2_data_127C[isVisible ? Help_Anim_Show : Help_Anim_Hide];
        struct { int i; } count;
        for (count.i = 0; count.i < 4; count.i++) {
            task->unkE8[count.i + 8]->setAnimIdx(anim, false);
        }
        struct { int i; } loop;
        for (loop.i = 0; loop.i < 4; loop.i++) {
            if (task->unk4C[loop.i].unk0) {
                float z;
                float x;
                x = task->unk4C[loop.i].unk8;
                z = task->unk4C[loop.i].unkC;
                float y = task->getCorrectFigY(loop.i, x, z);
                struct { MuObject* figure; } work;
                work.figure = task->unkE8[loop.i + 4];
                Matrix mtx(true);
                const Matrix& stand = task->getFigStandNodeMatrix(loop.i);
                mtx = stand;
                Vec3f offset;
                Vec3f trans;
                const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
                mtx.mulPos(&origin, &offset);
                trans.m_z = z + offset.m_z;
                float transY = 1.5f + (y + offset.m_y);
                trans.m_x = x + offset.m_x;
                trans.m_y = transY;
                work.figure->setTrans(&trans);
                unk4C_t* figPos = &task->unk4C[loop.i];
                figPos->unk8 = x;
                figPos->unkC = z;
            }
        }
    }
    task->setPhotoHelpVisible(task->unk259);
    if (pad.status.m_buttonsPressedThisFrame.bits & 0x1000) {
        memset(&pad.status, 0, sizeof(pad.status));
        camera.controller->updateControl(&pad.status, false);
        task->setPhotoHelpVisible(0);
        task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk178);
        task->unk259 = 1;
        struct { int i; } count;
        for (count.i = 0; count.i < 4; count.i++) {
            task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
        }
        struct { MuObject* figure; } work;
        work.figure = NULL; // MATCH-ONLY: dead, orders the registers of the loop.
        struct { int i; } loop;
        for (loop.i = 0; loop.i < 4; loop.i++) {
            if (task->unk4C[loop.i].unk0) {
                float z;
                float x;
                x = task->unk4C[loop.i].unk8;
                z = task->unk4C[loop.i].unkC;
                float y = task->getCorrectFigY(loop.i, x, z);
                work.figure = task->unkE8[loop.i + 4];
                Matrix mtx(true);
                const Matrix& stand = task->getFigStandNodeMatrix(loop.i);
                mtx = stand;
                Vec3f offset;
                Vec3f trans;
                const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
                mtx.mulPos(&origin, &offset);
                trans.m_z = z + offset.m_z;
                float transY = 1.5f + (y + offset.m_y);
                trans.m_x = x + offset.m_x;
                trans.m_y = transY;
                work.figure->setTrans(&trans);
                unk4C_t* figPos = &task->unk4C[loop.i];
                figPos->unk8 = x;
                figPos->unkC = z;
            }
        }
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        const cmPhotoController::unk28_t& state = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->store();
        task->unk2C0 = state;
        task->unk2E8 = 1;
        return 3;
    }
    bool isShutterPressed;
    {
        for (int i = 0; i < 8; i++) {
            gfPadStatus padStatus;
            g_gfPadSystem->getSysPadStatus(i, &padStatus);
            if (padStatus.m_error == gfPadError::NONE &&
                (padStatus.m_buttonsPressedThisFrame.bits & lbl_2_rodata_3B0[padStatus.m_controllerType])) {
                isShutterPressed = true;
                goto isShutterPressed_end;
            }
        }
        isShutterPressed = false;
    }
isShutterPressed_end:
    if (isShutterPressed) {
        task->unk2EC[0] = 0;
        task->unk2EC[1] = 0;
        task->unk2EC[2] = 0;
        task->unk2EC[3] = 0;
        memset(camera.controller->unk14, 0, sizeof(camera.controller->unk14));
        task->setPhotoHelpVisible(0);
        g_sndSystem->playSE((SndID)4, -1, 0, 0, -1);
        const cmPhotoController::unk28_t& state = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->store();
        task->unk2C0 = state;
        task->unk2E8 = 1;
        return 15;
    }
    return task->unk238;
}

// TODO: clean up, give variables real names
namespace jj_EC88 {
extern "C" {
void* create__14IfSnapSaveTaskFPQ34nw4r3g3d7ResFilePQ34nw4r3g3d7ResFilePvPQ34nw4r3g3d8ScnGroupiQ25Heaps8HeapTypeQ25Heaps8HeapTypeQ25Heaps8HeapType(void* a, void* b, void* c, void* d, int e, int f, int g, int h);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
}
}

void tyFigDisp2Task::mainStepSnapSaveInit(tyFigDisp2Task* task) {
    using namespace jj_EC88;
    char* s = (char*)task;
    *(char*)(*(char**)(*(char**)(s + 0x40) + 0x8) + 0xc) = 1;
    *(void**)(s + 0x188) = create__14IfSnapSaveTaskFPQ34nw4r3g3d7ResFilePQ34nw4r3g3d7ResFilePvPQ34nw4r3g3d8ScnGroupiQ25Heaps8HeapTypeQ25Heaps8HeapTypeQ25Heaps8HeapType(s + 0xa8, s + 0xb0, *(void**)(s + 0xac), *(void**)(s + 0x18c), 1, 0x2a, 0x2b, 0xff);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(s + 0x40), *(void**)(s + 0x18c));
}

// TODO: clean up, give variables real names
namespace jj_ECF4 {
extern "C" {
void exit__6gfTaskFv(void*);
void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
}
}

int tyFigDisp2Task::mainStepSnapSaveMain(tyFigDisp2Task* task) {
    using namespace jj_ECF4;
    void* self = (void*)task;
    void* ptr = *(void**)((unsigned char*)self + 0x188);
    if (static_cast<IfSnapSaveTask*>(ptr)->getState()) {
        exit__6gfTaskFv(ptr);
        *(void**)((unsigned char*)self + 0x188) = 0;
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)((unsigned char*)self + 0x40), *(void**)((unsigned char*)self + 0x18c));
        void* c = *(void**)((unsigned char*)*(void**)((unsigned char*)self + 0x40) + 8);
        *(unsigned char*)((unsigned char*)c + 0xc) = 0;
        return 0xe;
    }
    return *(int*)((unsigned char*)self + 0x238);
}

void tyFigDisp2Task::mainStepExitConfirmInit(tyFigDisp2Task* task) {
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), 6, &task->m_resFile, task->m_scnGroup, 0x17, 0, 0x2A, 0x2B, 0, 1, 0xF0);
}

// TODO: clean up, give variables real names
namespace jj_EDE0 {
extern "C" {
void exit__6gfTaskFv(void* t);
void* setRuleData__12scTyFigDisp2FPCv(void* a, const void* b);
void* getInstance__14gfSceneManagerFv();
void playSE__9sndSystemF5SndIDiiii(void* s, int, int, int, int, int);
extern void* g_sndSystem;
}

struct TaskObj {
    char pad0[0x100];
    u8 flag100;
    char pad1[0x3];
    s32 status104;
};

struct Holder {
    char pad0[0x298];
    TaskObj* task298;
};
}

int tyFigDisp2Task::mainStepExitConfirmMain(tyFigDisp2Task* disp) {
    using namespace jj_EDE0;
    Holder* h = (Holder*)disp;
    TaskObj* task = h->task298;
    if (task->status104 == 3) {
        u8 b = task->flag100;
        exit__6gfTaskFv(task);
        h->task298 = NULL;
        if (b) {
            void* obj = setRuleData__12scTyFigDisp2FPCv(*(void**)((char*)disp + 0x40), (char*)disp + 0x44);
            void* mgr = getInstance__14gfSceneManagerFv();
            *(s32*)((char*)mgr + 0x284) = 0;
            *(s32*)((char*)mgr + 0x288) = 2;
        }
        playSE__9sndSystemF5SndIDiiii(jj_EDE0::g_sndSystem, 6, -1, 0, 0, -1);
        return 3;
    }
    return *(s32*)((char*)disp + 0x238);
}
