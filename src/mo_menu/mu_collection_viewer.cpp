#include <types.h>

#include <mu/mu_collection_viewer.h>
#include <mu/menu.h>
#include <mu/mu_notice_wnd.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gf/gf_collection_io.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_shutdown_manager.h>
#include <gm/gm_global.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>

// The base of the menus that browse through the collection (module sora_menu_collect_viewer). Only a part of its functions
// is decompiled.
/// Function names come from the sora_menu_collect_viewer map.

// 0x10 bytes of the game data: two words that tell how the files of each medium are counted
extern int lbl_80423690[4];

muCollectionViewer::PanelMotionTable::PanelMotionTable(const char* nameLeft, const char* nameRight) {
    MuAnimNameData left[11] = {
        {0.0f, 9.0f, 0, nameLeft, 0x11},
        {9.0f, 9.0f, 0, nameLeft, 0x11},
        {10.0f, 15.0f, 0, nameLeft, 0x11},
        {16.0f, 19.0f, 0, nameLeft, 0x11},
        {20.0f, 24.0f, 0, nameLeft, 0x11},
        {25.0f, 29.0f, 0, nameLeft, 0x11},
        {30.0f, 30.0f, 0, nameLeft, 0x11},
        {31.0f, 31.0f, 0, nameLeft, 0x11},
        {31.0f, 31.0f, 0, nameLeft, 0x11},
        {31.0f, 31.0f, 0, nameLeft, 0x11},
        {31.0f, 31.0f, 0, nameLeft, 0x11},
    };
    MuAnimNameData right[11] = {
        {0.0f, 9.0f, 0, nameRight, 0x01},
        {9.0f, 9.0f, 0, nameRight, 0x01},
        {10.0f, 15.0f, 0, nameRight, 0x01},
        {16.0f, 19.0f, 0, nameRight, 0x01},
        {20.0f, 24.0f, 0, nameRight, 0x01},
        {25.0f, 29.0f, 0, nameRight, 0x01},
        {30.0f, 30.0f, 0, nameRight, 0x01},
        {31.0f, 31.0f, 0, nameRight, 0x01},
        {32.0f, 32.0f, 0, nameRight, 0x01},
        {33.0f, 33.0f, 0, nameRight, 0x01},
        {34.0f, 34.0f, 0, nameRight, 0x01},
    };
    u8 index[11] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    memcpy(m_anim[0], left, sizeof(left));
    memcpy(m_anim[1], right, sizeof(right));
    memcpy(m_index, index, sizeof(index));
}

// The constants of the unit start with 0.0f and 2.0f: these two functions come first for that.
// TODO: clean up, give variables real names
namespace jj_3B1C {
struct Vt {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual float s9();
};

struct C { char pad[0xc]; Vt* vt; };
struct B { char pad[0x14]; C* c; };
struct A { char pad[0x108]; B* b; };
struct Root { char pad[0x1ac]; A* a; };

extern "C" bool fn_6_3B1C(Root* r) {
    return r->a->b->c->vt->s9() != 0.0f;
}
}

void muCollectionViewer::openEraseReportWnd() {
    m_work->m_objs[2]->setFrameNode(2.0f);
    addObjCore(m_work->m_objs[35]);
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

u32 muCollectionViewer::getCurFileID() const {
    Work* work = m_work;
    int numFiles;
    if (work->m_extraPanel) {
        numFiles = work->m_numFiles - 1;
    } else {
        numFiles = work->m_numFiles;
    }
    u32 numPic = getNumPic(work->m_curMedia);
    u32 id = 0x80000000;
    if ((u32)numFiles < numPic) {
        id = numFiles;
    }
    return id;
}

muCollectionFileName muCollectionViewer::getFileHandle(int index) {
    return muCollectionFileName(m_work->m_media[m_work->m_curMedia].m_names, index);
}

int muCollectionViewer::getNumPic(int media) const {
    return m_work->m_media[media].m_numPic;
}

int muCollectionViewer::getNumPanel(int media) const {
    Work* work = m_work;
    u8 extraPanel = work->m_extraPanel;
    return extraPanel + getNumPic(media);
}

void muCollectionViewer::getNewLabel() { }

int muCollectionViewer::dispThumbnail(MuObject* object, void* summary) {
    return 0;
}

void muCollectionViewer::dispPreviewCore(void* info) { }

void muCollectionViewer::erasePreviewCore() { }

int muCollectionViewer::unk_2FA0() {
    Work* work = m_work;
    int* table = lbl_80423690;
    if (work->m_curMedia == 0) {
        return table[3];
    }
    return table[2];
}

void muCollectionViewer::unk_3134() {
    addObjCore(m_work->m_objs[23]->m_sceneModel);
    addObjCore(m_work->m_objs[32]);
}

void muCollectionViewer::unk_3194(int cur, int count) {
    int left = cur > 0;
    int right;
    if (count != 0) {
        right = (u32)(count - 1) > (u32)cur;
    } else {
        right = 0;
    }
    unk_31D8(left, right);
}

void muCollectionViewer::onLoadFailed() { }

void muCollectionViewer::controlBrowsing() { }

void muCollectionViewer::controlBrowsingLoading() { }

void muCollectionViewer::controlPopUpStart() { }

void muCollectionViewer::controlPopUp() { }

void muCollectionViewer::controlPopUpCheckStart() { }

void muCollectionViewer::controlPopUpChecking() { }

void muCollectionViewer::controlNewDataStart() { }

void muCollectionViewer::controlNewDataChecking() { }

void muCollectionViewer::controlNewData() { }

void muCollectionViewer::controlNewDataExit() { }

void muCollectionViewer::controlScanStart(int drive, int unk, int unk2) {
    Work* work = m_work;
    muCollection* collection = (muCollection*)work->m_collection;
    if (collection->m_busy == 0) {
        if (unk2 == 0 && collection->m_result != 0) {
            work->m_exitRequest = 0;
        } else {
            collection->scan(drive, unk, unk2);
            m_work->m_exitRequest = 6;
        }
    }
}

void muCollectionViewer::controlScanAllStart(int unk) {
    muCollection* collection = (muCollection*)m_work->m_collection;
    if (collection->m_busy == 0) {
        collection->scanAll(1, unk);
        m_work->m_exitRequest = 6;
    }
}

void muCollectionViewer::controlScan() {
    Work* work = m_work;
    muCollection* collection = (muCollection*)work->m_collection;
    if (collection->m_busy == 0) {
        work->m_exitRequest = 0;
    }
}

void muCollectionViewer::controlWaitForDialog(int step) {
    Work* work = m_work;
    muNoticeWndTask* wnd = work->m_wnd;
    if (wnd == NULL || wnd->m_step == 3) {
        if (wnd != NULL) {
            wnd->exit();
        }
        work->m_wnd = NULL;
        m_work->m_state = step;
    }
}

void muCollectionViewer::closeWaitWnd() {
    m_work->m_objs[22]->m_scnMdl->DetachFromParent();
}

void muCollectionViewer::endErase() {
    closeEraseReportWnd();
    m_work->m_state = 7;
    addObjCore(m_work->m_objs[23]->m_sceneModel);
}

void muCollectionViewer::endCopy() {
    closeEraseReportWnd();
    m_work->m_state = 10;
}

void muCollectionViewer::openMediaMenu(int attach, int second) {
    int index = 2;
    if (second == 0) {
        index = 1;
    }
    if (attach != 0) {
        addObjCore(*(MuObject**)((char*)m_work + index * 4 + 0x184));
    } else {
        removeObjCore(*(MuObject**)((char*)m_work + index * 4 + 0x184));
    }
}

void muCollectionViewer::unk_64C8(int index) {
    m_work->m_msg->printIndex(0xF, index, m_work->m_msgFile[1].m_handle.getBuffer());
}

void muCollectionViewer::closeEraseReportWnd() {
    m_work->m_msg->printf(0xF, "");
    removeObjCore(m_work->m_objs[35]);
    g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
}

void muCollectionViewer::closeEraseConfirmWnd() {
    m_work->m_msg->printf(0xC, "");
    m_work->m_msg->printf(0xD, "");
    m_work->m_msg->printf(0xE, "");
    removeObjCore(m_work->m_objs[35]);
}

void muCollectionViewer::beginCopy(int flag) {
    openWaitWnd();
    openEraseReportWnd();
    unk_64C8(flag != 0 ? ReportMsg_Copy : ReportMsg_Move);
    int state = 0xE;
    if (flag != 0) {
        state = 0xB;
    }
    m_work->m_state = state;
}

void muCollectionViewer::controlErasing() {
    muCollection* collection = (muCollection*)m_work->m_collection;
    if (collection->m_busy == 0) {
        g_gfHomeMenu->setBan(0, 5);
        g_gfShutdownManager.unkD = true;
        if (((muCollection*)m_work->m_collection)->m_result != 0) {
            endErase();
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0x28), -1, 0, 0, -1);
            closeWaitWnd();
            unk_64C8(6);
            m_work->m_waitCount = 0;
            m_work->m_state = 0x14;
        }
    }
}

void muCollectionViewer::openEraseConfirmWnd(int selected) {
    addObjCore(m_work->m_objs[35]);
    closeWaitWnd();
    m_work->m_msg->printIndex(0xC, 0, NULL);
    dispEraseConfirmWndYesNo(selected);
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

#include <mu/mu_msg.h>
#include <gf/gf_file_io_handle.h>
#include <mu/mu_object.h>
#include <string.h>
// TODO: clean up, give variables real names
namespace jj_180 {
struct Object {
    unsigned char pad00[0x2C];
    unsigned char flags2C;
    unsigned char pad2D[0xF];
    void* table;
    unsigned char pad40[2];
    unsigned char flags42a : 2;
    unsigned char flag42 : 1;
    unsigned char flags42b : 5;
    unsigned char pad43[0x169];
    void* field1AC;
};

extern "C" void __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(Object*, void*, int, int);
extern "C" unsigned char lbl_6_data_270[];

extern "C" Object* __ct__18muCollectionViewerFPCc(Object* self, void* arg) {
    __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(self, arg, 0xF0, 0xFF);
    self->table = lbl_6_data_270;
    self->field1AC = 0;
    self->flag42 = 1;
    self->flags2C &= ~2;
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_1E4 {
extern "C" {
extern unsigned char lbl_6_data_270[];
void __dt__Q27utility12StandardTaskFv(void*, int);
void __dl__FPv(void*);
}

struct ChildBase {
    unsigned char pad[0x1D08];
};

struct Child : ChildBase {
    virtual ~Child();
};

struct Object {
    unsigned char pad0[0x3C];
    void* table;
    unsigned char pad1[0x16C];
    Child* child;
};

extern "C" void* __dt__18muCollectionViewerFv(Object* self, int flag) {
    if (self) {
        self->table = lbl_6_data_270;
        delete self->child;

        if (self) {
            __dt__Q27utility12StandardTaskFv(self, 0);
        }

        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_804 {
typedef unsigned char u8;

struct gfFileIOHandle {
    void release();
    ~gfFileIOHandle();
};

struct CollectViewerObject {
    u8 pad0[8];
    void* node;
    void* vtable;
    gfFileIOHandle handle;
};

extern "C" void clear__Q27utility8AutoFileFv(void*);
extern "C" void removeExist__6utListFP10utListNode(void*, void*);
extern "C" void __dl__FPv(void*);
extern "C" u8 lbl_6_data_510[];
extern "C" u8 lbl_8049E550[];

extern "C" CollectViewerObject* fn_6_804(CollectViewerObject* self, int deleting) {
    if (self != 0) {
        self->vtable = lbl_6_data_510;
        clear__Q27utility8AutoFileFv(self);
        self->handle.release();
        self->handle.~gfFileIOHandle();
        if (self != 0) {
            if (self != 0) {
                removeExist__6utListFP10utListNode(lbl_8049E550, self);
                self->node = 0;
                if (self != 0) {
                    if (self->node != 0) {
                        removeExist__6utListFP10utListNode(0, self);
                        self->node = 0;
                    }
                }
            }
        }
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_8C4 {
extern "C" void fn_6_8C4(u32 *arg0) {
    arg0[2] = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_8D0 {
extern "C" void reset__Q210muRecorder4DataFPv(void*, void*);
extern "C" void __dl__FPv(void*);

extern "C" void* checkLoadFinish__18muCollectionViewerFv(void* ptr, int shouldFree) {
    if (ptr) {
        if (static_cast<char*>(ptr) + 8)
            reset__Q210muRecorder4DataFPv(static_cast<char*>(ptr) + 8, 0);

        if (shouldFree > 0)
            __dl__FPv(ptr);
    }

    return ptr;
}
}

void muCollectionViewer::initProc() {
    ((utility::AutoResFile*)m_work->m_unk0D0)->request("/menu/cmnwindow/wifi_notice_wnd.brres", Heaps::MenuResource, 0);
    ((utility::AutoResFile*)m_work->m_unk034)->request("/menu/collection/collect_xchg.brres", Heaps::MenuResource, 0);
    ((utility::AutoResFile*)m_work->m_unk068)->request("menu/common/name_entry.brres", Heaps::MenuResource, 0);
    ((utility::AutoFile*)&m_work->m_msgFile[2])->request("menu/msg/wifi_common.msbin", Heaps::MenuResource, 0);
    ((utility::AutoFile*)&m_work->m_msgFile[3])->request("/menu/msg/collect_xchg_cntrb.msbin", Heaps::MenuResource, 0);
    muMenu::loadMenuSound();
}


// TODO: clean up, give variables real names
namespace jj_1228 {
struct Viewer {
    unsigned char padding[0x3C];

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
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual int query();
};

extern "C" bool fn_6_1228(Viewer* object) {
    return object->query() != 0;
}
}

// The name of the file with the models of a menu ("Men" and the name of the menu).
// HYPOTHESIS: a string of up to 0x20 characters that is copied by value when appended (as IfFigurePath).
struct Unk1260Str {
    char m_str[0x21];

    Unk1260Str() { }
    Unk1260Str(const char* str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
    Unk1260Str operator+(const char* str) const {
        Unk1260Str result = *this;
        strcat(result.m_str, str);
        return result;
    }
};

// A model for changePicAnim: it is made for the objects m_first to m_last of Work::m_objs.
struct Unk1260Entry {
    char m_name[0x41];
    u8 m_first;
    u8 m_last;
    u8 m_priority;
};

void muCollectionViewer::createObjResFile(const char* name) {
    Unk1260Str file;
    {
        Unk1260Str base("Men");
        file = base + name;
    }
    muCollectionName prefix(file.m_str);
    Unk1260Entry entries[13] = {
        {"", 0, 0, 0x10},
        {"", 1, 1, 0x11},
        {"", 2, 2, 0x18},
        {"", 3, 3, 0x16},
        {"", 4, 4, 0x16},
        {"", 5, 5, 0x15},
        {"", 6, 6, 0x15},
        {"", 7, 7, 0x15},
        {"", 8, 8, 0x15},
        {"", 9, 12, 0x17},
        {"", 12, 19, 0x12},
        {"", 20, 22, 0x12},
        {"", 23, 23, 0x14},
    };
    *(muCollectionName*)entries[0].m_name = prefix + "Bg_TopN";
    *(muCollectionName*)entries[1].m_name = prefix + "Panel_TopN";
    *(muCollectionName*)entries[2].m_name = prefix + "Erase_TopN";
    *(muCollectionName*)entries[3].m_name = prefix + "Sdw_TopN";
    *(muCollectionName*)entries[4].m_name = prefix + "Wii_TopN";
    *(muCollectionName*)entries[5].m_name = prefix + "Notice_TopN";
    *(muCollectionName*)entries[6].m_name = prefix + "Notice_TopN";
    *(muCollectionName*)entries[7].m_name = prefix + "Notice_TopN";
    *(muCollectionName*)entries[8].m_name = prefix + "Notice_TopN";
    *(muCollectionName*)entries[9].m_name = prefix + "Notice_TopN";
    *(muCollectionName*)entries[10].m_name = prefix + "Photo0_TopN";
    *(muCollectionName*)entries[11].m_name = prefix + "Photo1_TopN";
    *(muCollectionName*)entries[12].m_name = prefix + "Cursor_TopN";
    Unk1260Entry wait = {"", 22, 22, 0x19};
    wait.m_name[0] = 0;
    strcat(wait.m_name, "InfCmnWait_TopN");
    // the index in m_unk184, the object and the number of children
    u8 expand[4][3] = {{0, 1, 30}, {1, 3, 2}, {3, 4, 3}, {2, 3, 1}};
    changePicAnim(entries[0].m_name, 13, m_work);
    changePicAnim(wait.m_name, 1, (Work*)&m_work->m_unk09C);
    int i;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    const u8* p;
    for (i = 0, p = expand[0]; i < 4; i++, p += 3) {
        m_work->m_unk184[p[0]] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, p[2], m_work->m_objs[p[1]]->m_sceneModel);
    }
    m_work->m_unk1C04[0].m_object = m_work->m_objs[5];
    m_work->m_unk1C04[1].m_object = m_work->m_objs[6];
    m_work->m_unk1C04[2].m_object = m_work->m_objs[9];
    m_work->m_unk1C04[3].m_object = m_work->m_objs[10];
    m_work->m_unk1C04[4].m_object = m_work->m_objs[11];
    m_work->m_unk1C04[5].m_object = m_work->m_objs[7];
    m_work->m_unk1C04[6].m_object = m_work->m_objs[8];
}

// TODO: clean up, give variables real names
namespace jj_1A38 {
typedef unsigned char u8;

extern "C" {
void* copyFileName__Q212muCollection8FileInfoCFQ25Heaps8HeapType(void*, int);
void reset__Q210muRecorder4DataFPv(void*, void*);
void scanAll__12muCollectionFii(void*, int, int);
void updateButtonCondition__9nteGlobalFv(void);
unsigned long isEnableButton__9nteGlobalFUs(unsigned long);
}

struct Unk104 {
    char pad[0x10];
    void* f10;
};

struct ViewerBase {
    char pad[0x3C];
};

struct Viewer : ViewerBase {
#define SLOT(n) virtual void unused##n();
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6)
    SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    SLOT(28) SLOT(29) SLOT(30) SLOT(31)
#undef SLOT
    virtual void f88();
    virtual void f8C(int);
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9C();
    virtual void fA0();
    virtual void fA4();
    virtual void fA8();
    virtual void fAC();
    virtual void fB0(void*);
    virtual void fB4();
    virtual void fB8();
    virtual void fBC();
    virtual void fC0(int, int);

    char pad40[0x16C];
    struct Data* data;
};

struct Data {
    char pad0[0x104];
    Unk104* field104;
    char pad1[0x1A0 - 0x108];
    int field1A0;
    char pad2[0x1BF4 - 0x1A4];
    int field1BF4;
    char pad3[0x1C74 - 0x1BF8];
    u8 field1C74;
    char pad4[0x1CE4 - 0x1C75];
    char* database;
};

extern "C" void expandPic__18muCollectionViewerFv(Viewer* self) {
    self->f94();
    self->f88();
    self->f8C(1);

    char* d;
    char* src;
    char* base;
    int offB;
    int offD;
    int i;
    i = 0;
    offB = 0;
    offD = 0;
    do {
        d = (char*)self->data + offD;
        base = self->data->database + offB;
        *(u8*)(d + 0x1A4) = *(u8*)(base + 0x358);
        src = base + 0x358;
        *(int*)(d + 0x1A8) = *(int*)(src + 8);
        reset__Q210muRecorder4DataFPv(d + 0x1AC, copyFileName__Q212muCollection8FileInfoCFQ25Heaps8HeapType(src, 0x2B));
        *(int*)(d + 0x1B0) = *(int*)(src + 4);
        i++;
        offB += 0x14;
        offD += 0x10;
    } while (i < 2);

    self->fB0(self->data->field104->f10);
    self->data->field1A0 = 0;
    self->fC0(self->data->field1A0, 0);
    scanAll__12muCollectionFii(self->data->database, 1, 0);
    self->data->field1BF4 = 2;

    int v;
    switch (*(int*)(self->data->database + 0x118)) {
    case 1:
        v = 1;
        break;
    case 2:
        v = 2;
        break;
    case 3:
        v = 4;
        break;
    }
    updateButtonCondition__9nteGlobalFv();
    self->data->field1C74 = (u8)isEnableButton__9nteGlobalFUs(v);
}
}

// TODO: clean up, give variables real names
namespace jj_1BCC {
struct MuObject {
    char pad[0x14];
    void* animation;
};

struct Entry {
    char name[0x41];
    unsigned char first;
    unsigned char last;
    unsigned char argument;
};

struct ObjectList {
    char pad[0x104];
    MuObject* objects[1];
};

struct Menu {
    char pad[0x1ac];
    ObjectList* list;
};

extern "C" {
extern const float lbl_6_rodata_1C4;

void* create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
    void*, const char*, int, void*, int);
void changeAnimN__8MuObjectFPCc(void*, const char*);
void setUpdateRate__16gfModelAnimationFf(void*, float);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
}

extern "C" void changePicAnim__18muCollectionViewerFv(Menu* self, Entry* entries, int count, void* resourceFile) {
    int num;
    int i = 0;
    int j;
    Entry* entry = entries;
    MuObject* object;
    char animationName[0x40];

    while (i < count) {
        num = 1;
        if (entry->first < entry->last)
            num = entry->last - entry->first;

        j = 0;
        while (j < num) {
            object = (MuObject*)create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                resourceFile, entry->name, entry->argument, 0, 42);
            self->list->objects[entry->first + j] = object;
            strcpy(animationName, entry->name);
            strcat(animationName, "__0");
            changeAnimN__8MuObjectFPCc(object, animationName);
            if (object->animation)
                setUpdateRate__16gfModelAnimationFf(
                    object->animation, lbl_6_rodata_1C4);
            ++j;
        }
        ++i;
        ++entry;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_1CC0 {
typedef unsigned char u8;

extern "C" {
void* getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(int);
void* Construct__Q34nw4r3g3d6ScnMdlFPviiPv(void*, int, int, void*);
}

extern "C" void getNumPanel__14muSnapShotTaskFi(u8* self, u8* data, int count) {
    void* heap = getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(0x2b);
    u8* cur = data;
    for (int i = 0; i < count; i++) {
        u8* p = *(u8**)(self + 0x1ac) + (cur[1] << 2);
        void* model = *(void**)(*(u8**)(p + 0x104) + 0x10);
        void* r = Construct__Q34nw4r3g3d6ScnMdlFPviiPv(heap, 0, cur[2], model);
        u8* q = *(u8**)(self + 0x1ac) + (cur[0] << 2);
        *(void**)(q + 0x184) = r;
        cur += 3;
    }
}
}

static inline const char* getResMdlName(MuObject* object) {
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    if (data.m_toName != 0) {
        return (const char*)&data + data.m_toName;
    }
    return NULL;
}

static inline void unk_1D58_1(MuObject* object) {
    object->changeNodeAnimN(getResMdlName(object));
    object->changeTexSrtAnimN(getResMdlName(object));
}

static inline void unk_1D58_0(MuObject* object) {
    object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    unk_1D58_1(object);
}

void muCollectionViewer::unk_1D58() {
    m_work->m_objs[3]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_work->m_objs[4]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    for (int i = 12; i < 19; i++) {
        m_work->m_objs[i]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    }
    unk_1D58_0(m_work->m_objs[22]);
    m_work->m_objs[23]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_work->m_objs[20]->setFrameNode(1.0f);
}

// TODO: clean up, give variables real names
namespace jj_1ECC {
extern "C" {
void* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, u32, u32);
void FUN_800b9448__5MuMsgFUlb(void*, u32, bool);
void FUN_800b9460__5MuMsgFUlUcUcUcf(void*, u32, u8, u8, u8, float);
}
struct ViewerModel {
    char pad[0x10];
    nw4r::g3d::ScnMdlSimple* mdl;
};
struct ViewerData {
    char pad0[0x108];
    ViewerModel* a;
    ViewerModel* b;
    char pad1[0x11c - 0x110];
    ViewerModel* c;
    char pad2[0x1c7c - 0x120];
    MuMsg* msg;
    char pad3[0x1c90 - 0x1c80];
    gfFileIOHandle handle;
};
struct ViewerObj {
    char pad[0x1ac];
    ViewerData* data;
};
extern "C" void fn_6_1ECC(ViewerObj* self, u32 flags) {
    self->data->msg = (MuMsg*)create__5MuMsgFUlQ25Heaps8HeapTypeUl(flags, 0x2a, 0x2b);
    self->data->msg->allocMsgBuf(0x100, 0x16);
    self->data->msg->setMsgData(self->data->handle.getBuffer());

    ViewerModel* a = self->data->a;
    self->data->msg->attachScnMdlSimple(0, a->mdl, 0, 0.0625f);
    self->data->msg->setFontColor(0, 0xED, 0xED, 0xED, 0xFF);
    self->data->msg->attachScnMdlSimple(1, a->mdl, 1, 0.0625f);
    self->data->msg->setFontColor(1, 0, 0, 0, 0xFF);
    self->data->msg->attachScnMdlSimple(2, a->mdl, 0xA, 0.0625f);
    self->data->msg->setFontColor(2, 0xFF, 0xFF, 0xFF, 0xFF);

    ViewerModel* b;
    for (int i = 0; i < 7; i++) {
        u32 id = i + 3;
        self->data->msg->attachScnMdlSimple(id, a->mdl, i + 2, 0.0625f);
        self->data->msg->setFontColor(id, 0xB7, 0xB7, 0xB7, 0xFF);
        FUN_800b9448__5MuMsgFUlb(self->data->msg, id, true);
        FUN_800b9460__5MuMsgFUlUcUcUcf(self->data->msg, id, 0x20, 0x20, 0x20, 3.0f);
    }

    self->data->msg->attachScnMdlSimple(0xB, a->mdl, 9, 0.0625f);
    self->data->msg->setFontColor(0xB, 0x4D, 0x4D, 0x4D, 0xFF);

    b = self->data->b;
    self->data->msg->attachScnMdlSimple(0xC, b->mdl, 0, 0.0625f);
    self->data->msg->setFontColor(0xC, 0x4F, 0x1E, 0x20, 0xFF);
    self->data->msg->attachScnMdlSimple(0xD, b->mdl, 1, 0.0625f);
    self->data->msg->attachScnMdlSimple(0xE, b->mdl, 2, 0.0625f);
    self->data->msg->attachScnMdlSimple(0xF, b->mdl, 3, 0.0625f);
    self->data->msg->setFontColor(0xF, 0x4F, 0x1E, 0x20, 0xFF);

    self->data->msg->attachScnMdlSimple(0x10, self->data->c->mdl, 0, 0.0625f);
    self->data->msg->setFontColor(0x10, 0, 0, 0, 0xFF);
}
}

static inline void unk_21BC_0(nw4r::g3d::ScnMdlExpand* panel, MuObject* object) {
    panel->PushBack(object->m_sceneModel, "pos03");
    object->setFrameVisible(5.0f);
}

void muCollectionViewer::dispPreview(int index, int media) {
    int j;
    int first;
    int pic;
    nw4r::g3d::ScnMdlExpand* panel = m_work->m_unk184[0];
    for (int i = 0; i < 7; i++) {
        panel->Remove(m_work->m_objs[i + 12]->m_sceneModel);
        m_work->m_msg->printf(i + 3, "");
    }
    panel->Remove(m_work->m_objs[20]->m_sceneModel);
    panel->Remove(m_work->m_objs[21]->m_sceneModel);
    u32 numPanel = getNumPanel(media);
    m_work->m_msg->printf(1, "%d", getNumPic(media));
    if (m_work->m_preChecked) {
        m_work->m_msg->printf(0xB, "%d", getNumPic(media == 0));
    } else {
        m_work->m_msg->printf(0xB, "");
    }
    unk_323C(m_work->m_curMedia);
    if (numPanel == 0) {
        unk_21BC_0(panel, m_work->m_objs[12]);
        m_work->m_msg->printf(0, "");
        m_work->m_msg->printf(2, "");
        erasePreviewCore();
    } else {
        // the panels in front of the first picture stay empty
        pic = index - 3;
        if (pic < 0) {
            first = -pic;
            pic = 0;
        } else {
            first = 0;
        }
        char name[16];
        for (j = first; j < 7 && (u32)pic < numPanel; j++, pic++) {
            sprintf(name, "pos%02d", j);
            panel->PushBack(m_work->m_objs[j + 12]->m_sceneModel, name);
        }
        if (first > 0 && numPanel >= 2) {
            sprintf(name, "pos%02d", first - 1);
            panel->PushBack(m_work->m_objs[21]->m_sceneModel, name);
        }
        if (j < 7 && numPanel >= 2) {
            sprintf(name, "pos%02d", j);
            panel->PushBack(m_work->m_objs[20]->m_sceneModel, name);
        }
        unk_2528(index, media);
    }
}

// TODO: clean up, give variables real names
namespace jj_2EC0 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* getBuffer__14gfFileIOHandleCFv(const void*);
extern "C" void* fn_800C35CC(void*, int, int*, int*, void*, int, int, int, int, int, int);

struct Obj {
    char pad[0x3c];
    virtual void v0(void*);
    virtual void v1(void*);
    virtual void v2(void*);
    virtual void v3(void*);
    virtual void v4(void*);
    virtual void v5(void*);
    virtual void v6(void*);
    virtual void v7(void*);
    virtual void v8(void*);
    virtual void v9(void*);
    virtual void v10(void*);
    virtual void v11(void*);
    virtual void v12(void*);
    virtual void v13(void*);
    virtual void v14(void*);
    virtual void v15(void*);
    virtual void v16(void*);
    virtual void v17(void*);
    virtual void v18(void*);
    virtual void v19(void*);
    virtual void v20(void*);
    virtual void v21(void*);
    virtual void v22(void*);
    virtual void v23(void*);
    virtual void v24(void*);
    virtual void v25(void*);
    virtual void v26(void*);
    virtual void v27(void*);
    virtual void v28(void*);
    virtual void v29(void*);
    virtual void v30(void*);
    virtual void v31(void*);
    virtual void v32(void*);
    virtual void v33(void*);
    virtual void v34(void*);
    virtual void v35(void*);
    virtual void v36(void*);
    virtual void v37(void*);
    virtual void v38(void*);
    virtual void v39(void*);
    virtual void v40(void*);
    virtual void v41(void*);
    virtual void v42(void*);
    virtual void v43(void*);
    virtual void v44(void*);
    virtual void v45(void*);
    virtual void v46(void*);
    virtual void v47(void*);
    virtual void v48(void*);
    virtual void v49(void*);
    virtual void v50(void*);
    virtual void v51(void*);
    virtual void v52(void*);
    virtual void v53(void*);
    virtual void v54(void*);
    virtual int v55(void*);
    virtual void v56(void*);
    virtual void v57(void*);
};

extern "C" void fn_6_2EC0(void* self, int arg1)
{
    int vd0;
    int v9c;
    int r8;
    void* obj = __nw__FUlQ25Heaps8HeapType(0x394, 0x2a);
    if (obj != 0) {
        void* buf = getBuffer__14gfFileIOHandleCFv((char*)*(void**)((char*)self + 0x1ac) + 0x1cc0);
        vd0 = *(int*)((char*)*(void**)((char*)self + 0x1ac) + 0xd0);
        void* p = *(void**)((char*)self + 0x1ac);
        v9c = *(int*)((char*)p + 0x9c);
        r8 = ((Obj*)self)->v55(p);
        obj = fn_800C35CC(obj, arg1, &v9c, &vd0, buf, r8, 0x1a, 0x2a, 0x2b, 0, 0xf0);
    }
    *(void**)((char*)*(void**)((char*)self + 0x1ac) + 0x1ce4) = obj;
}
}

// TODO: clean up, give variables real names
namespace jj_2FC8 {
struct Copy { unsigned char data[0x41]; };
class Obj {
public:
 unsigned char pad[0x3C];
 virtual void vf0() = 0;
 virtual void vf1() = 0;
 virtual void vf2() = 0;
 virtual void vf3() = 0;
 virtual void vf4() = 0;
 virtual void vf5() = 0;
 virtual void vf6() = 0;
 virtual void vf7() = 0;
 virtual void vf8() = 0;
 virtual void vf9() = 0;
 virtual void vf10() = 0;
 virtual void vf11() = 0;
 virtual void vf12() = 0;
 virtual void vf13() = 0;
 virtual void vf14() = 0;
 virtual void vf15() = 0;
 virtual void vf16() = 0;
 virtual void vf17() = 0;
 virtual void vf18() = 0;
 virtual void vf19() = 0;
 virtual void vf20() = 0;
 virtual void vf21() = 0;
 virtual void vf22() = 0;
 virtual void vf23() = 0;
 virtual void vf24() = 0;
 virtual void vf25() = 0;
 virtual void vf26() = 0;
 virtual void vf27() = 0;
 virtual void vf28() = 0;
 virtual void vf29() = 0;
 virtual void vf30() = 0;
 virtual void vf31() = 0;
 virtual void vf32() = 0;
 virtual void vf33() = 0;
 virtual void vf34() = 0;
 virtual void vf35() = 0;
 virtual void vf36() = 0;
 virtual void vf37() = 0;
 virtual void vf38() = 0;
 virtual s32 getIdx() = 0;
 virtual Copy copyTo(s32 idx) = 0;
};
extern "C" {
extern unsigned char lbl_6_data_178[0x40];
void* __ct__Q212muCollection10FileHandleFPCc(void*, void*);
}
extern "C" void fn_6_2FC8(void* dst, Obj* obj) {
 unsigned char buf4C[0x44];
 *(Copy*)dst = obj->getIdx() < 0 ? *(Copy*)__ct__Q212muCollection10FileHandleFPCc(buf4C, lbl_6_data_178) : obj->copyTo(obj->getIdx());
}
}

// TODO: clean up, give variables real names
namespace jj_3784 {
typedef unsigned char u8;

extern "C" {
void* copyFileName__Q212muCollection8FileInfoCFQ25Heaps8HeapType(void*, int);
void reset__Q210muRecorder4DataFPv(void*, void*);
void printf__5MuMsgFUlPCce(void*, unsigned long, const char*, ...);
extern char lbl_6_data_0[];
}

struct Node {
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void remove(int);
    char pad[0xE0];
    int count;
};

struct Record {
    u8 kind;
    char pad[3];
    int value;
    int extra;
    char tail[8];
};

struct Entry {
    u8 kind;
    char pad[3];
    int extra;
    void* handle;
    int value;
};

struct Database {
    char pad[0x358];
    Record records[1];
};

struct Data {
    char pad0[0x184];
    Node* node;
    char pad188[0x1A4 - 0x188];
    Entry entries[1];
    char pad1B4[0x1B40 - 0x1B4];
    int value;
    char pad1B44[0x1C7C - 0x1B44];
    void* msg;
    char pad1C80[0x1CE4 - 0x1C80];
    Database* database;
};

struct ViewerBase {
    char pad[0x3C];
};

struct Viewer : ViewerBase {
    virtual void at8();
    virtual void atC();
    virtual void at10();
    virtual void at14();
    virtual void at18();
    virtual void at1C();
    virtual void at20();
    virtual void at24();
    virtual void at28();
    virtual void at2C();
    virtual void at30();
    virtual void at34();
    virtual void at38();
    virtual void at3C();
    virtual void at40();
    virtual void at44();
    virtual void at48();
    virtual void at4C();
    virtual void at50();
    virtual void at54();
    virtual void at58();
    virtual void at5C();
    virtual void at60();
    virtual void at64();
    virtual void at68();
    virtual void at6C();
    virtual void at70();
    virtual void at74();
    virtual void at78();
    virtual void at7C();
    virtual void at80();
    virtual void at84();
    virtual void at88();
    virtual void at8C();
    virtual void at90();
    virtual void at94();
    virtual void at98();
    virtual void at9C();
    virtual void atA0();
    virtual void atA4();
    virtual void atA8();
    virtual void atAC();
    virtual void atB0();
    virtual void atB4();
    virtual void atB8();
    virtual void atBC();
    virtual void atC0();
    virtual void atC4(int);
    virtual void atC8(int, int);
    virtual void atCC();
    virtual void atD0();
    virtual void atD4();
    virtual void atD8();
    virtual void atDC();
    virtual void atE0();
    virtual void atE4();
    virtual void atE8(int, int);

    char pad40[0x16C];
    Data* data;
};

extern "C" void fn_6_3784(Viewer* self, int index, int flag) {
    Record* src = &self->data->database->records[index];
    Entry* dest = &self->data->entries[index];

    dest->kind = src->kind;
    dest->extra = src->extra;
    reset__Q210muRecorder4DataFPv(&dest->handle, copyFileName__Q212muCollection8FileInfoCFQ25Heaps8HeapType(src, 0x2B));
    dest->value = src->value;
    self->data->value = 0;

    dest = (Entry*)self->data->node;
    while (((Node*)dest)->count != 0) {
        if (((Node*)dest)->count != 0)
            ((Node*)dest)->remove(((Node*)dest)->count - 1);
    }

    if (flag) {
        self->atE8(2, 1);
        printf__5MuMsgFUlPCce(self->data->msg, 0, lbl_6_data_0);
        printf__5MuMsgFUlPCce(self->data->msg, 2, lbl_6_data_0);
        self->atD8();
    }

    if (!flag) {
        self->atC4(index);
        self->atC8(self->data->value, index);
    }
}
}

void muCollectionViewer::unk_3B70() {
    switch (m_work->m_panelState) {
    case 0:
        if (!unk_3B1C()) {
            setPanelStateCore(1, 1);
        }
        break;
    case 3:
        if (!unk_3B1C()) {
            dispPreview(unk_1B40(), m_work->m_curMedia);
            setPanelStateCore(1, 1);
        }
        break;
    case 4:
    case 5:
        if (!unk_3B1C()) {
            dispPreview(unk_1B40(), m_work->m_curMedia);
            setPanelStateCore(1, m_work->m_state == 0);
        }
        break;
    case 2:
        if (!unk_3B1C()) {
            unk_38F8(m_work->m_curMedia);
            setPanelStateCore(3, 1);
            m_work->m_msg->printf(0, "");
            m_work->m_msg->printf(2, "");
            erasePreviewCore();
        }
        break;
    case 1:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    m_work->m_unk1C04[0].unk_update();
    m_work->m_unk1C04[1].unk_update();
    m_work->m_unk1C04[2].unk_update();
    m_work->m_unk1C04[3].unk_update();
    m_work->m_unk1C04[4].unk_update();
    m_work->m_unk1C04[5].unk_update();
    m_work->m_unk1C04[6].unk_update();
}


void muCollectionViewer::unk_31D8(int left, int right) {
    int flags = 0;
    if (left) {
        flags |= 1;
    }
    if (right) {
        flags |= 2;
    }
    m_work->m_objs[23]->setFrameTex((float)flags);
}

void muCollectionViewer::unk_38F8(int flag) {
    float frame;
    if (flag == 0) {
        frame = 1.0f;
    } else {
        frame = 0.0f;
    }
    if (m_work->m_flag1C74 == 0) {
        frame += 2.0f;
    }
    m_work->m_objs[1]->setFrameVisible(frame);
}

void muCollectionViewer::openWaitWnd() {
    MuObject* obj = m_work->m_objs[22];
    ((nw4r::g3d::ScnMdlExpand*)m_work->m_objs[35])->PushBack(obj->m_sceneModel, (u32)0);
    obj->setFrameNode(0.0f);
    obj->setFrameTexSrt(0.0f);
    Vec3f trans(0.0f, 7.0f, 0.0f);
    obj->setTrans(&trans);
}

void muCollectionViewer::dispMediaMenuSelect(int selected) {
    float frame = (float)selected;
    m_work->m_objs[3]->setFrameNode(frame);
    m_work->m_objs[4]->setFrameNode(frame);
}

// TODO: clean up, give variables real names
namespace jj_49E4 {
struct B { char pad[0x50]; };
struct VObj : B { virtual ~VObj(); };

struct Out {
    int a;
    int b;
    int c;
    VObj* d;
    int e;
};
struct In {
    char pad[0x1ec];
    int a;
    int b;
    int c;
    VObj* d;
    int e;
};

extern "C" void reset__Q210muRecorder4DataFPv(void*, int);

extern "C" void fn_6_49E4(Out* out, In* in) {
    out->a = 0;
    out->d = 0;
    int t = in->a;
    in->a = 0;
    reset__Q210muRecorder4DataFPv(out, t);
    out->b = in->b;
    out->c = in->c;
    VObj* n = in->d;
    in->d = 0;
    if (out->d != n) {
        delete out->d;
        out->d = n;
    }
    out->e = in->e;
}
}

inline muRecorder::Data::~Data() { reset(0); }

// One medium as the viewer keeps it (Work::m_hasCard and Work::m_media): a copy of the drive of the collection.
struct Unk1A4 {
    bool m_unk00;               // FileInfo::unk0
    u32 m_unk04;                // FileInfo::m_count
    muRecorder::Data m_unk08;   // a copy of FileInfo::m_names
    int m_unk0C;                // FileInfo::m_state

    bool operator==(const muCollection::FileInfo& other) const {
        return m_unk00 == other.unk0 && m_unk04 == other.m_count && m_unk0C == other.m_state;
    }
    Unk1A4& operator=(const muCollection::FileInfo& other) {
        m_unk00 = other.unk0;
        m_unk04 = other.m_count;
        m_unk08.reset(other.copyFileName(Heaps::MenuResource));
        m_unk0C = other.m_state;
        return *this;
    }
};

// Work::m_unk1C8: the summaries that were read, by the name of their file (a hash table; the map calls it
// utility::HashMap). HYPOTHESIS: the names are placeholders.
struct Unk1C8Base {
    muCollection::Summary::Decoded m_decoded;       // 0x00
    std::auto_ptr<gfCollSummaryCommon> m_info;      // 0x0C
    void* m_jpegInfo;                               // 0x10

    // Takes the picture and the summary over from the other one.
    Unk1C8Base& operator=(const Unk1C8Base& other) {
        m_decoded = other.m_decoded;
        // HYPOTHESIS: std::auto_ptr has no release() here, so the pointer is taken out by hand.
        gfCollSummaryCommon** source = reinterpret_cast<gfCollSummaryCommon**>(const_cast<std::auto_ptr<gfCollSummaryCommon>*>(&other.m_info));
        gfCollSummaryCommon* info = *source;
        *source = 0;
        m_info.reset(info);
        m_jpegInfo = other.m_jpegInfo;
        return *this;
    }
};

struct Unk1C8Value : Unk1C8Base {
    bool m_unk14;                                   // 0x14 HYPOTHESIS: the summary was read

    Unk1C8Value() {
        m_info.reset(0);
        m_decoded.m_pixels.reset(0);
        m_jpegInfo = 0;
        m_unk14 = false;
    }
};

struct Unk1C8 {
    static bool isDifferent(const char* a, const char* b) { return strcmp(a, b) != 0; }
    struct Name : muCollectionFileName {
        void init(const char* name) {
            m_name[0] = 0;
            strcat(m_name, name);
        }
        void clear() { init(""); }
    };
    struct Entry {
        Name m_name;                                // 0x00
        u32 m_hash;                                 // 0x44 (61: the entry is not used)
        u8 m_value[sizeof(Unk1C8Value) + 8];        // 0x48 the value is at the next multiple of 8

        Unk1C8Value* value() { return (Unk1C8Value*)(((u32)m_value + 7) & ~7); }
        bool isUsed() const {
            bool used = false;
            if (m_hash < 61 && isDifferent(m_name.m_name, "")) {
                used = true;
            }
            return used;
        }
        void erase() {
            m_name.clear();
            value()->~Unk1C8Value();
            m_hash = 61;
        }
    };

    // A place in the table. HYPOTHESIS: the names of the fields follow from how two of them are compared.
    struct Iterator {
        Entry* m_end;                               // 0x0
        Entry* m_entry;                             // 0x4

        Iterator(Entry* end, Entry* entry) : m_end(end), m_entry(entry) { }
        bool operator==(const Iterator& other) const { return m_entry == other.m_entry; }
        Unk1C8Value* operator->() const { return m_entry->value(); }
        // The next entry that is used.
        Iterator& operator++() {
            do {
                m_entry++;
            } while (m_entry != m_end && !m_entry->isUsed());
            return *this;
        }
    };

    Entry m_entries[62];                            // 0x0000
    u32 m_num;                                      // 0x1930

    static bool isEqual(const char* a, const char* b) { return strcmp(a, b) == 0; }
    // 61 is the number of an entry that is not used, so the numbers of the names are below it.
    static u32 getHash(const char* name) {
        u32 hash = 0;
        for (; *name != 0; name++) {
            hash = *name + hash * 137;
        }
        return hash % 61;
    }
    u32 findUnused(u32 hash) const {
        u32 i;
        u32 index;
        for (i = 0; i < 62; i++) {
            index = (hash + i) % 62;
            if (isEqual(m_entries[index].m_name.m_name, "")) {
                break;
            }
        }
        return index;
    }
    // HYPOTHESIS: the first entry is stepped over, as in the original, so it is never found this way.
    Iterator begin() {
        Iterator it(&m_entries[62], &m_entries[0]);
        ++it;
        return it;
    }
    void erase(Iterator it) {
        m_num--;
        it.m_entry->m_name.clear();
        it->~Unk1C8Value();
    }
    bool isMissing(const Iterator& it) { return it == end() || !it->m_unk14; }
    Iterator end() { return Iterator(&m_entries[62], &m_entries[62]); }
    Iterator find(const char* name) { return find(name, getHash(name)); }
    Iterator find(const muCollectionFileName& name) { return find(name.m_name); }
    Iterator find(const char* name, u32 hash) {
        for (u32 i = 0; i < 62; i++) {
            Entry* entry = &m_entries[(hash + i) % 62];
            u32 entryHash = entry->m_hash;
            if (entryHash == 61 && isEqual(entry->m_name.m_name, "")) {
                break;
            }
            if (entryHash == hash && isEqual(entry->m_name.m_name, name)) {
                return Iterator(&m_entries[62], entry);
            }
        }
        return end();
    }
};

// The empty string is an argument: the compiler keeps its address in a register for the loop.
static inline bool unk_4A8C_1(const char* a, const char* b) {
    return strcmp(a, b) != 0;
}

static inline void unk_4A8C_2(Unk1C8* map) {
    for (u32 i = 0; i < 62; i++) {
        Unk1C8::Entry* entry = &map->m_entries[i];
        if (unk_4A8C_1(entry->m_name.m_name, "")) {
            entry->erase();
        }
    }
    map->m_num = 0;
}

static inline void unk_4A8C_0(nw4r::g3d::ScnGroup* group) {
    while (!group->Empty()) {
        group->PopBack();
    }
}

void muCollectionViewer::update() {
    bool inserted = gfFileIO::checkSDInserted();
    if (m_work->m_unk1CEC != inserted) {
        m_work->m_cancelErase = true;
        m_work->m_unk1CEC = inserted;
    }
    static s64 last = OS_TICKS_TO_MSEC(OSGetTime());
    s64 now = OS_TICKS_TO_MSEC(OSGetTime());
    if (now - last > 500) {
        m_work->m_cancelErase = true;
    }
    last = now;
    if (m_work->m_panelState != 0) {
        muCollection::FileInfo* drives = ((muCollection*)m_work->m_collection)->m_drives;
        if (!(((Unk1A4*)&m_work->m_hasCard)[0] == drives[0]) || !(((Unk1A4*)&m_work->m_hasCard)[1] == drives[1])) {
            if (!drives[unk_1A0()].unk0) {
                unk_4A8C_2((Unk1C8*)m_work->m_unk1C8);
            }
            bool isNew = false;
            int other = m_work->m_curMedia == 0;
            if (!((Unk1A4*)&m_work->m_hasCard)[other].m_unk00 && ((muCollection*)m_work->m_collection)->m_drives[other].unk0) {
                isNew = true;
            }
            const muCollection::FileInfo* console = &((muCollection*)m_work->m_collection)->m_drives[0];
            ((Unk1A4*)&m_work->m_hasCard)[0] = *console;
            const muCollection::FileInfo* card = &((muCollection*)m_work->m_collection)->m_drives[1];
            ((Unk1A4*)&m_work->m_hasCard)[1] = *card;
            if (getNumPanel(m_work->m_curMedia) != 0) {
                int max = getNumPanel(m_work->m_curMedia) - 1;
                m_work->m_numFiles = m_work->m_numFiles < max ? m_work->m_numFiles : max;
            } else {
                m_work->m_numFiles = 0;
            }
            unk_4A8C_0(m_work->m_unk184[0]);
            unk_38F8(m_work->m_curMedia);
            dispPreview(m_work->m_numFiles, m_work->m_curMedia);
            if (isNew) {
                m_work->m_msg->printf(0xB, "");
            }
            m_work->m_cancelErase = true;
        }
    }
    fn_800B9984((muMenuController*)m_work->m_unk1B44);
    m_input = utility::getMenuKey(&m_controller);
    switch (m_work->m_exitRequest) {
    case 0:
        controlProc();
        break;
    case 1:
        controlExit();
        break;
    case 2:
        controlPreCheck();
        break;
    case 6:
        controlScan();
        break;
    case 5:
        controlScanStart(m_work->m_curMedia == 0, m_work->m_extraPanel == 0, 1);
        break;
    case 3:
        controlScanStart(unk_1A0(), 1, 0);
        break;
    case 4:
        controlScanAllStart(0);
        break;
    }
    unk_3B70();
    getSummary();
}

static inline void unk_5018_0(muCollectionViewer* self, MuObject* object) {
    self->addObjCore(object->m_sceneModel);
    object->setFrameNode(0.0f);
    object->setFrameTexSrt(0.0f);
    Vec3f trans(0.0f, 0.0f, 0.0f);
    object->setTrans(&trans);
}

void muCollectionViewer::controlPreCheck() {
    if (m_work->m_waitCount < 0x30) {
        m_work->m_waitCount++;
        if (m_work->m_waitCount == 0x30) {
            unk_5018_0(this, m_work->m_objs[22]);
        }
    }
    if (((muCollection*)m_work->m_collection)->m_busy == 0) {
        m_work->m_preChecked = true;
        if (!m_work->m_hasCard) {
            m_work->m_curMedia = 1;
        } else if (getNumPic(0) == 0 && getNumPic(1) != 0) {
            m_work->m_curMedia = 1;
        }
        onPreCheckFinished();
        unk_3134();
        setPanelStateCore(0, 1);
        m_work->m_msg->printf(0, "");
        m_work->m_msg->printf(2, "");
        erasePreviewCore();
        unk_38F8(m_work->m_curMedia);
        dispPreview(unk_1B40(), m_work->m_curMedia);
        int cur = unk_1B40();
        unk_3194(cur, getNumPanel(m_work->m_curMedia));
        m_work->m_exitRequest = 0;
        removeObjCore(m_work->m_objs[22]->m_sceneModel);
    }
}


// TODO: clean up, give variables real names
namespace jj_535C {
extern "C" {
void exit__6gfTaskFv(void*);
void* fn_800BF048(int, void*, void*, void*, void*, int, int, int,
                 int, int, int, int);
}

struct Slot {
    void* task;

    void set(void* value) {
        if (task)
            exit__6gfTaskFv(task);
        task = value;
    }
};

struct State {
    char pad[0x1bfc];
    int active;
    char pad2[0x1cfc - 0x1c00];
    Slot slot;
};

struct Viewer {
    char pad[0x3c];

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
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void* getDisplay();
};

extern "C" void createNoticeWindow__18muCollectionViewerFv(Viewer* self, void* arg1, void* arg2) {
    void* display = self->getDisplay();

    (*(State**)((char*)self + 0x1ac))->slot.set(
        fn_800BF048(
            0, arg1, arg2,
            (char*)*(State**)((char*)self + 0x1ac) + 0xd0,
            display, 0x1a, 0, 0x2a, 0x2b, 0, 0, 0xf0));

    (*(State**)((char*)self + 0x1ac))->active = 1;
}
}

// TODO: clean up, give variables real names
namespace jj_5A90 {
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
extern void* g_sndSystem;
extern const u8 lbl_6_rodata_5B0[];
extern char lbl_6_data_0[];

void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
int getAButtonPushedControllerID__16muMenuControllerFv();
void printf__5MuMsgFUlPCce(void*, unsigned long, const char*, ...);
}

struct ViewerBase {
    char pad0[0x3C];
};

struct Viewer : ViewerBase {
    virtual void at8();
    virtual void atC();
    virtual void at10();
    virtual void at14();
    virtual void at18();
    virtual void at1C();
    virtual void at20();
    virtual void at24();
    virtual void at28();
    virtual void at2C();
    virtual void at30();
    virtual void at34();
    virtual void at38();
    virtual void at3C();
    virtual void at40();
    virtual void at44();
    virtual void at48();
    virtual void at4C();
    virtual void at50();
    virtual void at54();
    virtual void at58();
    virtual void at5C();
    virtual void at60();
    virtual void at64();
    virtual void at68();
    virtual void at6C();
    virtual void at70();
    virtual void at74();
    virtual void at78();
    virtual void at7C();
    virtual void at80();
    virtual void at84();
    virtual void at88();
    virtual void at8C();
    virtual void at90();
    virtual void at94();
    virtual void at98();
    virtual void at9C();
    virtual void atA0();
    virtual void atA4();
    virtual void atA8();
    virtual void atAC();
    virtual void atB0();
    virtual void atB4();
    virtual void atB8();
    virtual int atBC(int);
    virtual void atC0();
    virtual void atC4();
    virtual void atC8();
    virtual void atCC();
    virtual void atD0();
    virtual void atD4();
    virtual void atD8();
    virtual void atDC();
    virtual void atE0();
    virtual void atE4();
    virtual void atE8(int, int);
    virtual void atEC();
    virtual void atF0();
    virtual void atF4();
    virtual void atF8();
    virtual void atFC();
    virtual void at100(int);
    virtual void at104();
    virtual void at108();
    virtual void at10C();
    virtual void at110();
    virtual void at114();
    virtual void at118();
    virtual void at11C();
    virtual void at120(int, int);
    virtual void at124(int, int);

    char pad40[0x168];
    u32 flags;
    char* data;
};

extern "C" void controlPicSelect__18muCollectionViewerFv(Viewer* self) {
    if (self->flags & 4) {
        self->atF4();
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 2, -1, 0, 0, -1);
    } else if (self->flags & 2) {
        if (self->atBC(*(int*)(self->data + 0x1A0))) {
            self->at100(getAButtonPushedControllerID__16muMenuControllerFv());
        }
    } else if (*(u32*)(self->data + 0x1B50) & 8) {
        self->at124(1, 5);
    } else if (*(u32*)(self->data + 0x1B50) & 4) {
        *(int*)(self->data + 0x1BFC) = *(int*)(self->data + 0x1C00);

        int next;
        switch (*(int*)(self->data + 0x1C00)) {
        case 7:
            next = 6;
            break;
        case 8:
            next = 7;
            break;
        case 30:
            next = 8;
            break;
        case 34:
            next = 9;
            break;
        }

        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
        self->atE8(next, 1);

        if (lbl_6_rodata_5B0[next]) {
            printf__5MuMsgFUlPCce(
                *(void**)(self->data + 0x1C7C), 0, lbl_6_data_0);
            printf__5MuMsgFUlPCce(
                *(void**)(self->data + 0x1C7C), 2, lbl_6_data_0);
            self->atD8();
        }
    } else {
        self->at120(1, 5);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_5C8C {
struct Input {
    char pad[0x1B54];
    unsigned int flags;
};

struct ViewerBase {
    char pad[0x3C];

    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void unused43();
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void unused47();
    virtual void unused48();
    virtual void unused49();
    virtual void unused50();
    virtual void unused51();
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual void unused61();
    virtual void unused62();
    virtual void unused63();
    virtual void unused64();
    virtual void unused65();
    virtual void unused66();
    virtual void unused67();
    virtual void unused68();
    virtual void unused69();
    virtual void unused70();
    virtual void move(int, int);
};

struct Viewer : ViewerBase {
    char pad1[0x168];
    unsigned int flags;
    Input* input;
};

extern "C" int slidePic__18muCollectionViewerFv(Viewer* self, int enabled, int step) {
    int direction = 0;

    if (enabled) {
        unsigned int flags = self->input->flags;
        if (flags & 1)
            direction = -1;
        else if (flags & 2)
            direction = 1;
    }

    if (direction == 0) {
        unsigned int flags = self->flags;
        if (flags & 0x80)
            direction = -step;
        else if (flags & 0x100)
            direction = step;
        else if (flags & 0x20)
            direction = -1;
        else if (flags & 0x40)
            direction = 1;
        else
            return 0;
    }

    self->move(enabled, direction);
    return direction;
}
}

// TODO: clean up, give variables real names
namespace jj_5F24 {
struct Result {
    unsigned char data[0x48];
};

struct Target {
    unsigned char padding[0x350];
    int status;
};

struct State {
    unsigned char padding0[0x1A0];
    int value;
    unsigned char padding1[0x1BFC - 0x1A4];
    int mode;
    unsigned char padding2[0x1CE4 - 0x1C00];
    Target* target;
};

struct ViewerBase {
    unsigned char padding[0x3C];

    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual Result getResult();
};

struct Viewer : ViewerBase {
    unsigned char padding1[0x1AC - 0x40];
    State* state;
};

extern "C" void read__12muCollectionFiQ212muCollection8FileName(Target*, int, const Result*);

extern "C" void controlLoadStart__18muCollectionViewerFv(Viewer* self) {
    State* state = self->state;
    if (state->target->status == 0) {
        read__12muCollectionFiQ212muCollection8FileName(state->target, state->value, &self->getResult());
        self->state->mode = 5;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_5F9C {
struct Pad {
    char pad[0x3c];
};

class Viewer : public Pad {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
};

extern "C" {
void getData__12muCollectionFv(int* p);
void reset__Q210muRecorder4DataFPv(void* p, int v);

void controlLoading__18muCollectionViewerFv(unsigned char* self) {
    unsigned char* obj;
    unsigned char* inner;
    int sp8;

    obj = *(unsigned char**)(self + 0x1ac);
    inner = *(unsigned char**)(obj + 0x1ce4);
    if (*(int*)(inner + 0x350) == 0) {
        if (*(int*)(inner + 0x354) == 0) {
            int v;
            unsigned char* p;
            getData__12muCollectionFv(&sp8);
            p = *(unsigned char**)(self + 0x1ac) + 0x1cf0;
            v = sp8;
            sp8 = 0;
            reset__Q210muRecorder4DataFPv(p, v);
            reset__Q210muRecorder4DataFPv(&sp8, 0);
            obj = *(unsigned char**)(self + 0x1ac);
            *(int*)(obj + 0x1cf4) =
                *(int*)(*(unsigned char**)(obj + 0x1ce4) + 0x1a4);
            obj = *(unsigned char**)(self + 0x1ac);
            *(int*)(obj + 0x1bfc) = 6;
            return;
        } else {
            ((Viewer*)self)->v75();
            obj = *(unsigned char**)(self + 0x1ac);
            *(int*)(obj + 0x1bfc) = 0;
        }
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_604C {
extern "C" {
void reset__Q210muRecorder4DataFPv(void* a, void* b);

void getData__12muCollectionFv(int* a, char* b) {
    *a = 0;
    void* x = *(void**)(b + 0x1A0);
    *(int*)(b + 0x1A0) = 0;
    reset__Q210muRecorder4DataFPv(a, x);
}
}
}

// TODO: clean up, give variables real names
namespace jj_6068 {
typedef unsigned int u32;
typedef unsigned char u8;

struct Resource {
    u8 pad0[0x10];
    void* value;
};

struct ViewerData {
    u8 pad0[0x160];
    Resource* resource;
    u8 pad164[0x1B50 - 0x164];
    u32 input;
    u8 pad1B54[0x1BFC - 0x1B54];
    u32 state;
    u32 previousState;
    u8 flag1;
    u8 pad1C05[0x1C75 - 0x1C05];
    u8 flag2;
};

struct ViewerBase {
    u8 pad0[0x3C];
};

struct ViewerInterface : ViewerBase {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void setResource(void*);
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void unused47();
    virtual void unused48();
    virtual void unused49();
    virtual void unused50();
    virtual void unused51();
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void changeState(int, int);
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual void unused61();
    virtual void unused62();
    virtual void unused63();
    virtual void unused64();
    virtual void unused65();
    virtual void unused66();
    virtual void unused67();
    virtual void unused68();
    virtual void unused69();
    virtual void update(int, int);
    virtual void unused71();
    virtual void unused72();
    virtual void unused73();
    virtual void unused74();
    virtual void unused75();
    virtual void unused76();
    virtual void unused79(int);
};

struct Viewer : ViewerInterface {
    u8 pad40[0x1A8 - 0x40];
    u32 flags;
    ViewerData* data;
};

extern "C" {
extern void* g_sndSystem;
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);

void controlErase__18muCollectionViewerFv(Viewer* self) {
    if (self->flags & 2) {
        if ((self->data->flag1 >> 7) & 1) {
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 3, -1, 0, 0, -1);
            return;
        }
        self->data->flag2 = 0;
        self->unused79(self->data->flag2);
        self->data->state = 9;
        self->setResource(self->data->resource->value);
    } else if ((self->data->input & 8) || (self->flags & 4)) {
        self->data->previousState = self->data->state;
        self->data->state = 0;
        self->changeState(1, 1);
        playSE__9sndSystemF5SndIDiiii(
            g_sndSystem, (-((self->flags >> 2) & 1)) & 2, -1, 0, 0, -1);
    } else if (self->data->input & 2) {
        self->data->state = 8;
        self->changeState(7, 1);
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    } else {
        self->update(0, 5);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_6344 {
extern "C" {
extern char lbl_6_rodata_0[];

void setFrameNode__8MuObjectFf(void*, float);
void setFontColor__5MuMsgFUlUcUcUcUc(
    void*, unsigned long, unsigned char, unsigned char,
    unsigned char, unsigned char);
void printIndex__5MuMsgFUlUlPv(void*, unsigned long, unsigned long, void*);
}

struct Data {
    char pad0[0x10c];
    void* object;
    char pad1[0x1c7c - 0x110];
    void* msg;
};

struct Self {
    char pad[0x1ac];
    Data* data;
};

extern "C" void dispEraseConfirmWndYesNo__18muCollectionViewerFv(Self* self, int arg) {
    char* base = lbl_6_rodata_0;

    setFrameNode__8MuObjectFf(
        self->data->object,
        arg ? *(float*)(base + 0x590) : *(float*)(base + 0x1c4));

    int first, second;
    if (arg) {
        first = 0;
        second = 1;
    } else {
        first = 1;
        second = 0;
    }

    int offset = first * 3;
    unsigned char* colors = (unsigned char*)(base + 0x5bc);
    unsigned char* color = colors + offset;

    setFontColor__5MuMsgFUlUcUcUcUc(
        self->data->msg, 13, colors[offset], color[1], color[2], 255);
    printIndex__5MuMsgFUlUlPv(self->data->msg, 13, 1, 0);

    offset = second * 3;
    color = colors + offset;

    setFontColor__5MuMsgFUlUcUcUcUc(
        self->data->msg, 14, colors[offset], color[1], color[2], 255);
    printIndex__5MuMsgFUlUlPv(self->data->msg, 14, 2, 0);
}
}

// TODO: clean up, give variables real names
namespace jj_684C {
typedef unsigned int u32;

struct Result {
    unsigned char data[0x48];
};

struct Manager {
    unsigned char pad[0x350];
    int state;
};

struct Data {
    unsigned char pad0[0x1A0];
    u32 id;
    unsigned char pad1[0x1BF4 - 0x1A4];
    int state;
    unsigned char pad2[4];
    int nextState;
    unsigned char pad3[0x1CE4 - 0x1C00];
    Manager* manager;
};

struct Base {
    unsigned char pad[0x3C];
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual Result collect(Data* p1);
};

struct Viewer : Base {
    unsigned char pad1[0x1AC - 0x40];
    Data* data;
};

extern "C" {
extern void* g_gfHomeMenu;
extern unsigned char g_gfShutdownManager[];

int setBan__10gfHomeMenuFUlUl(void*, u32, u32);
void erase__12muCollectionFiQ212muCollection8FileName(Manager*, u32, const Result&);

void controlEraseReady__18muCollectionViewerFv(Viewer* self) {
    if (setBan__10gfHomeMenuFUlUl(g_gfHomeMenu, 1, 5) &&
        self->data->manager->state == 0) {
        g_gfShutdownManager[0xD] = 0;
        Data* data = self->data;
        data->nextState = 0x13;
        erase__12muCollectionFiQ212muCollection8FileName(self->data->manager, self->data->id, self->collect(data));
        self->data->state = 3;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_69F0 {
extern "C" void fn_800B9F90(void*, void*, int);

struct State {
    unsigned char pad0[0x1B4C];
    int flag;
    unsigned char pad1[0x190];
    int timer;
};

struct Self {
    unsigned char pad0[0x3C];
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
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void callback();
    unsigned char pad1[0x16C];
    State* state;
};

inline int ready(Self* self) {
    int result[16];
    fn_800B9F90(result, (unsigned char*)self + 0x100, 0);
    if (result[0] != 0 || self->state->flag != 0)
        return 1;
    else
        return 0;
}

extern "C" void controlEraseReport__18muCollectionViewerFv(Self* self) {
    if (++self->state->timer >= 120 || ready(self)) {
        self->callback();
    }
}
}

// TODO: clean up, give variables real names
namespace jj_6AE8 {
extern "C" {
void DetachFromParent__Q34nw4r3g3d6G3dObjFv(void*);
extern const float lbl_6_rodata_1C4;
extern const float lbl_6_rodata_1C8;
extern char lbl_6_data_0[];
}
struct ViewerData {
    char pad0[0x160];
    MuObject* object160;
    char pad164[0x1A0 - 0x164];
    int value;
    char pad1A4[0x1C0 - 0x1A4];
    int mode;
    char pad1C4[0x1B50 - 0x1C4];
    u32 input;
    char pad1B54[0x1BFC - 0x1B54];
    int state;
    int previousState;
    char pad1C04[0x1C14 - 0x1C04];
    bool blocked : 1;
    unsigned int timer : 16;
    unsigned int rest : 15;
    MuObject* object;
    MuMsg* currentMessage;
    u32 messageIndex;
    char pad1C24[0x1C7C - 0x1C24];
    MuMsg* message;
    char pad1C80[0x1CA8 - 0x1C80];
    gfFileIOHandle handle;
    char pad1CAC[0x1CC0 - 0x1CAC];
    gfFileIOHandle handle2;
    void show(u32 index, void* buffer) {
        MuMsg* msg = message;
        object->setFrameVisible(lbl_6_rodata_1C8);
        timer = 120;
        currentMessage = msg;
        messageIndex = 16;
        msg->printIndex(16, index, buffer);
    }
};
struct ViewerBase { char pad0[0x3C]; };
struct Viewer : ViewerBase {
    virtual void at8();
    virtual void atC();
    virtual void at10();
    virtual void at14();
    virtual void at18();
    virtual void at1C();
    virtual void at20();
    virtual void at24();
    virtual void at28();
    virtual void at2C();
    virtual void at30();
    virtual void at34();
    virtual void at38();
    virtual void at3C();
    virtual void at40();
    virtual void at44();
    virtual void at48();
    virtual void at4C();
    virtual void at50();
    virtual void at54();
    virtual void at58();
    virtual void at5C();
    virtual void at60();
    virtual void at64();
    virtual void at68();
    virtual void at6C();
    virtual void at70();
    virtual void at74();
    virtual void at78();
    virtual void at7C();
    virtual void at80();
    virtual void at84();
    virtual void at88();
    virtual void at8C();
    virtual void at90();
    virtual void at94();
    virtual void at98();
    virtual void at9C();
    virtual void atA0();
    virtual void atA4();
    virtual void atA8();
    virtual void atAC();
    virtual void atB0();
    virtual void atB4(void*);
    virtual void atB8();
    virtual void atBC();
    virtual void atC0();
    virtual void atC4();
    virtual void atC8();
    virtual void atCC();
    virtual void atD0();
    virtual void atD4();
    virtual void atD8();
    virtual void atDC();
    virtual void atE0();
    virtual void atE4();
    virtual void atE8(int, int);
    virtual void atEC();
    virtual void atF0();
    virtual void atF4();
    virtual void atF8();
    virtual void atFC();
    virtual void at100();
    virtual void at104();
    virtual void at108();
    virtual void at10C();
    virtual void at110();
    virtual void at114();
    virtual void at118();
    virtual void at11C();
    virtual void at120(int, int);
    virtual void at124();
    virtual void at128();
    virtual void at12C();
    virtual void at130();
    virtual void at134();
    virtual void at138();
    virtual void at13C();
    virtual void at140();
    virtual void at144();
    virtual void at148();
    virtual void at14C();
    virtual void at150();
    virtual void at154();
    virtual void at158();
    virtual void at15C();
    virtual void at160();
    virtual void at164();
    virtual void at168();
    virtual void at16C();
    virtual void at170();
    virtual void at174(int, int);

    char pad40[0x1A8 - 0x40];
    u32 flags;
    ViewerData* data;
};
extern "C" void fn_6_6AE8(Viewer* self) {
    if (self->flags & 2) {
        ViewerData* data = self->data;
        if (data->blocked) {
            g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            ViewerData* d = self->data;
            if ((int)(d->value == 0) == 1) {
                if (d->mode == 3) {
                    MuMsg* msg;
                    void* buffer = d->handle2.getBuffer();
                    ViewerData* p = self->data;
                    msg = p->message;
                    p->object->setFrameVisible(lbl_6_rodata_1C8);
                    p->timer = 120;
                    p->currentMessage = msg;
                    p->messageIndex = 16;
                    msg->printIndex(16, 0x51, buffer);
                } else {
                    ViewerData* p;
                    MuMsg* msg;
                    void* buffer = d->handle.getBuffer();
                    p = self->data;
                    msg = p->message;
                    p->object->setFrameVisible(lbl_6_rodata_1C8);
                    p->timer = 120;
                    p->currentMessage = msg;
                    p->messageIndex = 16;
                    msg->printIndex(16, 7, buffer);
                }
            }
        } else {
            if (data->currentMessage) {
                data->timer = 0;
                data->object->setFrameVisible(lbl_6_rodata_1C4);
                data->currentMessage->printf(data->messageIndex, lbl_6_data_0);
                data->currentMessage = 0;
                if (!data->blocked) {
                    DetachFromParent__Q34nw4r3g3d6G3dObjFv(data->object->m_sceneModel);
                }
            }
            self->at174(1, self->data->value);
            self->data->state = 10;
            self->atB4(self->data->object160->m_sceneModel);
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        }
    } else if ((self->data->input & 8) || (self->flags & 4)) {
        self->data->previousState = self->data->state;
        self->data->state = 0;
        self->atE8(1, 1);
        g_sndSystem->playSE((SndID)((self->flags & 4) ? 2 : 0), -1, 0, 0, -1);
    } else if (self->data->input & 1) {
        self->data->state = 7;
        self->atE8(6, 1);
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
    } else if (self->data->input & 2) {
        self->data->state = 30;
        self->atE8(8, 1);
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
    } else {
        self->at120(0, 5);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_6EF8 {
typedef unsigned int u32; typedef unsigned char u8;
struct Resource { u8 pad0[0x10]; void* value; };
struct ViewerData { u8 pad0[0x160]; Resource* resource; u8 pad164[0x3C]; u32 unk1A0; u8 pad1A4[0x19B0]; u32 input; u8 pad1B58[0x9C]; u32 unk1BF4; u8 pad1BF8[4]; u32 state; u8 pad1C00[0x24]; u8 flags1; u8 pad1C25[0xF]; u8 flags2; u8 pad1C35[0xF]; u8 flags3; u8 pad1C45[0x33]; int counter; };
struct ViewerBase { u8 pad0[0x3C]; virtual void at8(); virtual void atC(); virtual void at10(); virtual void at14(); virtual void at18(); virtual void at1C(); virtual void at20(); virtual void at24(); virtual void at28(); virtual void at2C(); virtual void at30(); virtual void at34(); virtual void at38(); virtual void at3C(); virtual void at40(); virtual void at44(); virtual void at48(); virtual void at4C(); virtual void at50(); virtual void at54(); virtual void at58(); virtual void at5C(); virtual void at60(); virtual void at64(); virtual void at68(); virtual void at6C(); virtual void at70(); virtual void at74(); virtual void at78(); virtual void at7C(); virtual void at80(); virtual void at84(); virtual void at88(); virtual void at8C(); virtual void at90(); virtual void at94(); virtual void at98(); virtual void at9C(); virtual void atA0(); virtual void atA4(); virtual void atA8(); virtual void atAC(); virtual void atB0(void*); virtual void atB4(); virtual void atB8(); virtual void atBC(); virtual void atC0(); virtual void atC4(); virtual void atC8(); virtual void atCC(); virtual void atD0(); virtual void atD4(); virtual void atD8(); virtual void atDC(); virtual void atE0(); virtual void atE4(); virtual void atE8(); virtual void atEC(); virtual void atF0(); virtual void atF4(); virtual void atF8(); virtual void atFC(); virtual void at100(); virtual void at104(); virtual void at108(); virtual void at10C(); virtual void at110(); virtual void at114(); virtual void at118(); virtual void at11C(); virtual void at120(int,int); virtual void at124(); virtual void at128(); virtual void at12C(); virtual void at130(); virtual void at134(); virtual void at138(); virtual void at13C(); virtual void at140(); virtual void at144(); virtual void at148(); virtual void at14C(); virtual void at150(); virtual void at154(); virtual void at158(); virtual void at15C(); virtual void at160(); virtual void at164(); virtual void at168(); virtual void at16C(); virtual void at170(); virtual void at174(int,int); virtual void at178(int); virtual void at17C(); virtual void at180(); virtual void at184(); virtual void at188(); virtual void at18C(int); };
struct Viewer : ViewerBase { u8 pad40[0x168]; u32 flags; ViewerData* data; };
extern "C" { extern void* g_sndSystem; void playSE__9sndSystemF5SndIDiiii(void*,int,int,int,int,int);
void controlMediaMenu__18muCollectionViewerFv(Viewer* self) { u32 flags=self->flags; if(flags&4) { self->at174(0,self->data->unk1A0); self->data->state=8; self->atB0(self->data->resource->value); playSE__9sndSystemF5SndIDiiii(g_sndSystem,2,-1,0,0,-1); } else if(flags&2) { int val=self->data->counter; switch(val) { case 1: if((self->data->flags1>>7)&1) playSE__9sndSystemF5SndIDiiii(g_sndSystem,3,-1,0,0,-1); else { playSE__9sndSystemF5SndIDiiii(g_sndSystem,1,-1,0,0,-1); self->at178(1); } break; case 2: if((self->data->flags2>>7)&1) playSE__9sndSystemF5SndIDiiii(g_sndSystem,3,-1,0,0,-1); else { playSE__9sndSystemF5SndIDiiii(g_sndSystem,1,-1,0,0,-1); self->at178(0); } break; case 0: if((self->data->flags3>>7)&1) playSE__9sndSystemF5SndIDiiii(g_sndSystem,3,-1,0,0,-1); else { playSE__9sndSystemF5SndIDiiii(g_sndSystem,1,-1,0,0,-1); self->data->state=17; self->data->unk1BF4=5; } break; } } else { u32 input=self->data->input; if(input&2) { if(self->data->counter<2) { self->data->counter++; self->at18C(self->data->counter); playSE__9sndSystemF5SndIDiiii(g_sndSystem,0,-1,0,0,-1); } } else if(input&1) { if(self->data->counter>0) { self->data->counter--; self->at18C(self->data->counter); playSE__9sndSystemF5SndIDiiii(g_sndSystem,0,-1,0,0,-1); } } else self->at120(0,5); } }
}
}

// TODO: clean up, give variables real names
namespace jj_72B8 {
typedef unsigned int u32;

struct MenuResult {
    unsigned char data[0x44];
};

struct ViewerBase {
    unsigned char pad[0x3C];
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual MenuResult getResult();
};

struct Manager {
    unsigned char pad[0x350];
    int state;
};

struct ViewerData {
    unsigned char pad0[0x1A0];
    u32 id;
    unsigned char pad1[0x1BF4 - 0x1A4];
    int state;
    unsigned char pad2[4];
    int nextState;
    unsigned char pad3[0x1CE4 - 0x1C00];
    Manager* manager;
};

struct Viewer : ViewerBase {
    unsigned char pad1[0x1AC - 0x40];
    ViewerData* data;
};

extern "C" {
extern void* g_gfHomeMenu;
extern unsigned char g_gfShutdownManager[];

int setBan__10gfHomeMenuFUlUl(void*, u32, u32);
void copy__12muCollectionFiQ212muCollection8FileName(Manager*, u32, const MenuResult&);
void move__12muCollectionFiQ212muCollection8FileName(Manager*, u32, const MenuResult&);

void controlCopyReady__18muCollectionViewerFi(Viewer* self, int flag) {
    if (setBan__10gfHomeMenuFUlUl(g_gfHomeMenu, 1, 5) &&
        self->data->manager->state == 0) {
        g_gfShutdownManager[0xD] = 0;
        if (flag) {
            ViewerData* data = self->data;
            copy__12muCollectionFiQ212muCollection8FileName(data->manager, data->id, self->getResult());
            self->data->nextState = 12;
        } else {
            ViewerData* data = self->data;
            move__12muCollectionFiQ212muCollection8FileName(data->manager, data->id, self->getResult());
            self->data->nextState = 15;
        }
        self->data->state = 4;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_73B4 {
typedef unsigned int u32;

struct Pre {
    unsigned char pad[0x3C];
};

struct Base : Pre {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void unused43();
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void unused47();
    virtual void unused48();
    virtual void unused49();
    virtual void unused50();
    virtual void unused51();
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual void unused61();
    virtual void unused62();
    virtual void unused63();
    virtual void unused64();
    virtual void unused65();
    virtual void unused66();
    virtual void unused67();
    virtual void unused68();
    virtual void unused69();
    virtual void unused70();
    virtual void unused71();
    virtual void unused72();
    virtual void unused73();
    virtual void unused74();
    virtual void unused75();
    virtual void unused76();
    virtual void unused77();
    virtual void unused78();
    virtual void unused79();
    virtual void unused80();
    virtual void vf81(int);
    virtual void unused82();
    virtual void unused83();
    virtual void unused84();
    virtual void vf85();
    virtual void unused86();
    virtual void unused87();
    virtual void unused88();
    virtual void unused89();
    virtual void unused90();
    virtual void unused91();
    virtual void unused92();
    virtual void unused93();
    virtual void unused94();
    virtual void unused95();
    virtual void vf96();
};

struct Manager {
    unsigned char pad[0x350];
    int state;
    int unk354;
};

struct Data {
    unsigned char pad0[0x1BFC];
    int nextState;
    unsigned char pad1[0x1CE0 - 0x1C00];
    int unk1CE0;
    Manager* manager;
};

struct Viewer : Base {
    unsigned char pad1[0x1AC - 0x40];
    Data* data;
};

extern "C" {
extern void* g_gfHomeMenu;
extern unsigned char g_gfShutdownManager[];
extern void* g_sndSystem;

int setBan__10gfHomeMenuFUlUl(void*, u32, u32);
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);

void controlCopying__18muCollectionViewerFi(Viewer* self, int flag) {
    if (self->data->manager->state != 0) {
        return;
    }
    setBan__10gfHomeMenuFUlUl(g_gfHomeMenu, 0, 5);
    g_gfShutdownManager[0xD] = 1;
    if (self->data->manager->unk354 != 0) {
        self->vf96();
        return;
    }
    self->vf85();
    self->vf81(flag ? 1 : 3);
    self->data->unk1CE0 = 0;
    self->data->nextState = flag ? 0xD : 0x10;
    playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0x27, -1, 0, 0, -1);
}
}
}

// TODO: clean up, give variables real names
namespace jj_74D0 {
struct Result {
    int value;
    char rest[0x3C];
};

extern "C" void fn_800B9F90(Result*, void*, int);

#define SLOT(n) virtual void v##n();

struct Self {
    char padding[0x3C];
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95)
    virtual void callback();
};

#undef SLOT

inline bool isActive(Self* self) {
    char* p = (char*)self;
    Result result;
    fn_800B9F90(&result, p + 0x100, 0);
    if (result.value != 0 ||
        *(int*)(*(char**)(p + 0x1AC) + 0x1B4C) != 0) {
        return true;
    }
    return false;
}

extern "C" void controlCopyReport__18muCollectionViewerFv(Self* self) {
    char* p = (char*)self;
    char* owner = *(char**)(p + 0x1AC);
    int value = *(int*)(owner + 0x1CE0) + 1;
    *(int*)(owner + 0x1CE0) = value;

    if (value >= 0x78 || isActive(self)) {
        self->callback();
    }
}
}

// TODO: clean up, give variables real names
namespace jj_7564 {
extern "C" {
void reset__Q210muRecorder4DataFPv(void*, int);
extern char lbl_6_data_0[];
extern char lbl_6_data_658[];
}
struct ViewerBase { char pad[0x3C]; };
struct Viewer : ViewerBase {
#define SLOT(n) virtual void unused##n();
    SLOT(1);
    SLOT(2);
    SLOT(3);
    SLOT(4);
    SLOT(5);
    SLOT(6);
    SLOT(7);
    SLOT(8);
    SLOT(9);
    SLOT(10);
    SLOT(11);
    SLOT(12);
    SLOT(13);
    SLOT(14);
    SLOT(15);
    SLOT(16);
    SLOT(17);
    SLOT(18);
    SLOT(19);
    SLOT(20);
    SLOT(21);
    SLOT(22);
    SLOT(23);
    SLOT(24);
    SLOT(25);
    SLOT(26);
    SLOT(27);
    SLOT(28);
    SLOT(29);
    SLOT(30);
    SLOT(31);
    SLOT(32);
    SLOT(33);
    SLOT(34);
    SLOT(35);
    SLOT(36);
    SLOT(37);
    SLOT(38);
    SLOT(39);
    SLOT(40);
    SLOT(41);
    SLOT(42);
    virtual void fB0(void*);
    SLOT(44); SLOT(45);
    virtual int fBC(int);
    virtual void fC0(int, int);
    SLOT(48);
    SLOT(49);
    SLOT(50);
    SLOT(51);
    SLOT(52);
    SLOT(53);
    SLOT(54);
    SLOT(55);
    SLOT(56);
    SLOT(57);
    SLOT(58);
    SLOT(59);
    SLOT(60);
    SLOT(61);
    SLOT(62);
    SLOT(63);
    SLOT(64);
    SLOT(65);
    SLOT(66);
    SLOT(67);
    SLOT(68);
    SLOT(69);
    SLOT(70);
    SLOT(71);
    SLOT(72);
    SLOT(73);
    SLOT(74);
    SLOT(75);
    SLOT(76);
    SLOT(77);
    SLOT(78);
    SLOT(79);
    SLOT(80);
    SLOT(81);
    SLOT(82);
    SLOT(83);
    SLOT(84);
    SLOT(85);
    SLOT(86);
    SLOT(87);
    SLOT(88);
    SLOT(89);
    SLOT(90);
    SLOT(91);
    virtual void f174(int, int);
#undef SLOT
};
struct ResourceBase { char pad[0x50]; };
struct Resource : ResourceBase { virtual void f0(int); };
extern "C" void controlMediaCheck__18muCollectionViewerFv(char* self) {
    int var_r27;
    char* sub;
    char* temp_r26;
    char* name;
    char* fmt;
    unsigned int var_r24;
    Resource* q;
    var_r27 = 0;
    unsigned int idx = (*(unsigned int*)(*(char**)(self + 0x1ac) + 0x1a0) == 0);
    sub = *(char**)(*(char**)(self + 0x1ac) + 0x1ce4) + idx * 0x14;
    if (((Viewer*)self)->fBC(idx) != 0) {
        if (((unsigned char*)sub)[0x358] != 0) var_r27 = 1;
    }
    if (var_r27 != 0) {
        if (*(int*)(*(char**)(*(char**)(self + 0x1ac) + 0x1ce4) + 0x350) == 0) {
            char* temp_r23;
            char* var_r22;
            temp_r26 = *(char**)(self + 0x1ac) + 0x1c8;
            name = lbl_6_data_0;
            var_r22 = temp_r26;
            var_r24 = 0;
            do {
                bool ne = strcmp(var_r22, name) != 0;
                if (ne) {
                    var_r22[0] = 0;
                    strcat(var_r22, lbl_6_data_658);
                    temp_r23 = (char*)(((unsigned long)(var_r22 + 0x4f)) & ~7UL);
                    if (temp_r23 != 0 && temp_r23 != 0) {
                        if (temp_r23 + 0xc != 0) {
                            q = *(Resource**)(temp_r23 + 0xc);
                            if (q != 0) q->f0(1);
                        }
                        if (temp_r23 != 0) {
                            if (temp_r23 != 0) reset__Q210muRecorder4DataFPv(temp_r23, 0);
                        }
                    }
                    *(int*)(var_r22 + 0x44) = 0x3d;
                }
                ++var_r24;
                var_r22 += 0x68;
            } while (var_r24 < 0x3e);
            *(int*)(temp_r26 + 0x1930) = 0;
            ((Viewer*)self)->fC0(idx, 1);
            ((Viewer*)self)->f174(0, *(int*)(*(char**)(self + 0x1ac) + 0x1a0));
            *(int*)(*(char**)(self + 0x1ac) + 0x1a0) = idx;
            *(int*)(*(char**)(self + 0x1ac) + 0x1bfc) = 0;
            ((Viewer*)self)->fB0(*(void**)(*(char**)(*(char**)(self + 0x1ac) + 0x160) + 0x10));
        }
    } else {
        *(int*)(*(char**)(self + 0x1ac) + 0x1bfc) = 10;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_7730 {
typedef unsigned int u32;
typedef unsigned char u8;

struct CollectData {
    u8 pad0[0x1B50];
    u32 input;
    u8 pad1B54[0x1BFC - 0x1B54];
    u32 state;
    u32 previousState;
    u8 pad1C04[0x1C54 - 0x1C04];
    u8 flag1;
    u8 pad1C55[0x1C74 - 0x1C55];
    u8 flag2;
};

struct CollectBase {
    u8 pad0[0x3C];
};

struct CollectInterface : CollectBase {
    virtual void v0();   virtual void v1();
    virtual void v2();   virtual void v3();
    virtual void v4();   virtual void v5();
    virtual void v6();   virtual void v7();
    virtual void v8();   virtual void v9();
    virtual void v10();  virtual void v11();
    virtual void v12();  virtual void v13();
    virtual void v14();  virtual void v15();
    virtual void v16();  virtual void v17();
    virtual void v18();  virtual void v19();
    virtual void v20();  virtual void v21();
    virtual void v22();  virtual void v23();
    virtual void v24();  virtual void v25();
    virtual void v26();  virtual void v27();
    virtual void v28();  virtual void v29();
    virtual void v30();  virtual void v31();
    virtual void v32();  virtual void v33();
    virtual void v34();  virtual void v35();
    virtual void v36();  virtual void v37();
    virtual void v38();  virtual void v39();
    virtual void v40();  virtual void v41();
    virtual void v42();  virtual void v43();
    virtual void v44();  virtual void v45();
    virtual void v46();  virtual void v47();
    virtual void v48();  virtual void v49();
    virtual void v50();  virtual void v51();
    virtual void v52();  virtual void v53();
    virtual void v54();  virtual void v55();
    virtual void changeState(int, int);
    virtual void v59();  virtual void v60();
    virtual void v61();  virtual void v62();
    virtual void v63();  virtual void v64();
    virtual void v65();  virtual void v66();
    virtual void v67();  virtual void v68();
    virtual void v69();  virtual void v70();
    virtual void v71();
    virtual void update(int, int);
};

struct Collect : CollectInterface {
    u8 pad40[0x1A8 - 0x40];
    u32 flags;
    CollectData* data;
};

extern "C" {
extern void* g_sndSystem;
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);

void controlSend__18muCollectionViewerFv(Collect* self) {
    if (self->flags & 2) {
        if ((self->data->flag1 >> 7) & 1) {
            playSE__9sndSystemF5SndIDiiii(
                g_sndSystem, 3, -1, 0, 0, -1);
        } else {
            self->data->state = 0x1F;
            self->changeState(0xA, 1);
            playSE__9sndSystemF5SndIDiiii(
                g_sndSystem, 1, -1, 0, 0, -1);
        }
    } else if ((self->data->input & 8) || (self->flags & 4)) {
        self->data->previousState = self->data->state;
        self->data->state = 0;
        self->changeState(1, 1);
        playSE__9sndSystemF5SndIDiiii(
            g_sndSystem, (self->flags & 4) ? 2 : 0, -1, 0, 0, -1);
    } else if (self->data->input & 1) {
        self->data->state = 8;
        self->changeState(7, 1);
        playSE__9sndSystemF5SndIDiiii(
            g_sndSystem, 0, -1, 0, 0, -1);
    } else if (self->data->flag2 != 0 && (self->data->input & 2)) {
        self->data->state = 0x22;
        self->changeState(9, 1);
        playSE__9sndSystemF5SndIDiiii(
            g_sndSystem, 0, -1, 0, 0, -1);
    } else {
        self->update(0, 5);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_7C90 {
typedef unsigned int u32;
typedef unsigned char u8;

struct ViewerData {
    u8 pad0[0x1B50];
    u32 input;
    u8 pad1B54[0x1BFC - 0x1B54];
    u32 state;
    u32 previousState;
    u8 pad1C04[0x1C64 - 0x1C04];
    u8 flags;
};

struct ViewerBase {
    u8 pad0[0x3C];
};

struct ViewerInterface : ViewerBase {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void unused43();
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void unused47();
    virtual void unused48();
    virtual void unused49();
    virtual void unused50();
    virtual void unused51();
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void changeState(int, int);
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual void unused61();
    virtual void unused62();
    virtual void unused63();
    virtual void unused64();
    virtual void unused65();
    virtual void unused66();
    virtual void unused67();
    virtual void unused68();
    virtual void unused69();
    virtual void update(int, int);
};

struct Viewer : ViewerInterface {
    u8 pad40[0x1A8 - 0x40];
    u32 flags;
    ViewerData* data;
};

extern "C" {
extern void* g_sndSystem;
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);

void controlContribute__18muCollectionViewerFv(Viewer* self) {
    if (self->flags & 2) {
        if ((self->data->flags >> 7) & 1) {
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 3, -1, 0, 0, -1);
        } else {
            self->data->state = 0x23;
            self->changeState(10, 1);
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);
        }
    } else if ((self->data->input & 8) || (self->flags & 4)) {
        self->data->previousState = self->data->state;
        self->data->state = 0;
        self->changeState(1, 1);
        playSE__9sndSystemF5SndIDiiii(
            g_sndSystem, (self->flags & 4) ? 2 : 0, -1, 0, 0, -1);
    } else if (self->data->input & 1) {
        self->data->state = 30;
        self->changeState(8, 1);
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    } else {
        self->update(0, 5);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_8174 {
extern "C" s32 fn_6_8174(void) {
    return 0x1;
}
}




extern "C" void controlEraseConfirm__18muCollectionViewerFv(muCollectionViewer* self) {
    muCollectionViewer::Work* work = self->m_work;
    u8 select = work->m_eraseSelect;
    if ((select == 0 && (self->m_input & 2)) || (self->m_input & 4) || work->m_cancelErase) {
        self->closeEraseConfirmWnd();
        self->m_work->m_state = 7;
        self->addObjCore(self->m_work->m_objs[23]->m_sceneModel);
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    } else if (select != 0 && (self->m_input & 2)) {
        self->openWaitWnd();
        self->closeEraseConfirmWnd();
        self->openEraseReportWnd();
        self->unk_64C8(self->m_work->m_curMedia == 0 ? muCollectionViewer::ReportMsg_EraseConsole : muCollectionViewer::ReportMsg_EraseCard);
        self->m_work->m_state = 0x12;
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        u32 repeat = work->m_repeat;
        if (repeat & 2) {
            if (select != 0) {
                work->m_eraseSelect = 0;
                self->dispEraseConfirmWndYesNo(self->m_work->m_eraseSelect);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        } else if (repeat & 1) {
            if (select == 0) {
                work->m_eraseSelect = 1;
                self->dispEraseConfirmWndYesNo(self->m_work->m_eraseSelect);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        }
    }
}


extern const u8 lbl_6_rodata_5B0[];
extern char lbl_6_data_0[];

extern "C" void slidePicCore__18muCollectionViewerFv(muCollectionViewer* self, int unk, int step) {
    int media = self->m_work->m_curMedia;
    u32 num = self->getNumPanel(media);
    if (num > 1 && step != 0) {
        int cur = self->m_work->m_numFiles;
        int next;
        if (self->m_work->m_panelState != 1) {
            self->dispPreview(cur, media);
        }
        int target = cur + step;
        bool wrapped = false;
        next = (num + target) % num;
        if (next != target) {
            next = step < 0 ? 0 : num - 1;
            if (cur == next) {
                wrapped = true;
                next = step < 0 ? num - 1 : 0;
            }
        }
        self->m_work->m_numFiles = next;
        if (!wrapped) {
            self->setPanelStateCore(step < 0 ? muCollectionViewer::PanelState_SlidePrev : muCollectionViewer::PanelState_SlideNext, unk);
            if (lbl_6_rodata_5B0[step < 0 ? muCollectionViewer::PanelState_SlidePrev : muCollectionViewer::PanelState_SlideNext]) {
                self->m_work->m_msg->printf(0, lbl_6_data_0);
                self->m_work->m_msg->printf(2, lbl_6_data_0);
                self->erasePreviewCore();
            }
        } else {
            self->dispPreview(next, media);
        }
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        self->unk_3194(next, num);
    }
}

// The number of a file among the files of its medium (-1: it is not there).
extern "C" int changeMedia__18muCollectionViewerFv(const muCollectionViewer* self, const muCollection::FileKey* key) {
    const muCollectionViewer::Media* media = &self->m_work->m_media[key->m_drive];
    const muCollectionName name(key->m_name);
    const char* fileName = media->m_names;
    u32 num = media->m_numPic;
    for (u32 i = 0; i < num; i++) {
        if (Unk1C8::isEqual(name.m_str, fileName)) {
            return i;
        }
        fileName += strlen(fileName) + 1;
    }
    return -1;
}

// Looks up the summary of the file that is shown (0 while it is not read). Returns false when the medium has no files.
extern "C" bool checkBackgroundLoading__18muCollectionViewerFv(muCollectionViewer* self, Unk1C8Value** summary) {
    *summary = nullptr;
    if (self->muCollectionViewer::getNumPic(self->m_work->m_curMedia) == 0) {
        return false;
    }
    const muCollectionFileName& name = self->getFileHandle(self->getCurFileID());
    Unk1C8* summaries = reinterpret_cast<Unk1C8*>(self->m_work->m_unk1C8);
    Unk1C8::Iterator it = summaries->find(name.m_name);
    if (it == summaries->end()) {
        return true;
    }
    if (!it->m_unk14) {
        return true;
    }
    *summary = it.operator->();
    return true;
}

// The summary of a file; a file that is not in the table gets a new entry.
// BYTES: getSummary calls it, it is not inlined there.
extern "C" Unk1C8Value* fn_6_8180(Unk1C8* summaries, const muCollectionFileName& name) __attribute__((never_inline));
extern "C" Unk1C8Value* fn_6_8180(Unk1C8* summaries, const muCollectionFileName& name) {
    u32 hash = Unk1C8::getHash(name.m_name);
    Unk1C8::Iterator it = summaries->find(name.m_name, hash);
    if (!(it == summaries->end())) {
        return it.operator->();
    }
    u32 index = summaries->findUnused(hash);
    summaries->m_num++;
    Unk1C8::Entry* entry = &summaries->m_entries[index];
    entry->m_name.init(name.m_name);
    entry->m_hash = hash;
    Unk1C8Value* value = entry->value();
    new (value) Unk1C8Value;
    return value;
}

// Message::getPrintIndexData(data, index, text, size)
extern "C" void getPrintIndexData__7MessageFPvUlPPcPUl(void* data, u32 index, char** text, u32* size);

// muCollection::read(drive, name).
// BYTES: the caller passes the address of the name that unk_2FC8 returned and does not copy it, as it would for a name by value.
extern "C" void read__12muCollectionFiQ212muCollection8FileName(muCollection* collection, int drive, const muCollection::FileName& name);

// The text of a notice: the data and how much of it is used.
struct NoticeText {
    char m_data[0x200];
    int m_size;                                     // 0x200

    NoticeText() : m_size(0) { }
    void append(const char* text, u32 size) {
        int used = m_size;
        memcpy(m_data + used, text, size);
        m_size = used + size;
    }
    void appendMsg(void* msgData, u32 index) {
        char* text;
        u32 size;
        getPrintIndexData__7MessageFPvUlPPcPUl(msgData, index, &text, &size);
        append(text, size);
    }
};

// Opens a notice with one button in place of the one that is open.
static inline void openNotice(muCollectionViewer* self, const char* text, int size) {
    muNoticeWndTask* wnd = fn_800BF048(0, text, size, reinterpret_cast<nw4r::g3d::ResFile*>(self->m_work->m_unk0D0), self->getScnRoot(), 26,
                                       0, 42, 43, 0, 0, 240);
    muCollectionViewer::Work* work = self->m_work;
    if (work->m_wnd != nullptr) {
        work->m_wnd->exit();
    }
    work->m_wnd = wnd;
    self->m_work->m_state = 1;
}

// Before a file is sent: waits for its summary, then reads the file. A file without a summary gets a notice.
extern "C" void controlSendReady__18muCollectionViewerFv(muCollectionViewer* self) {
    Unk1C8Value* summary;
    if (!checkBackgroundLoading__18muCollectionViewerFv(self, &summary)) {
        self->setPanelStateCore(8, 1);
        self->m_work->m_state = 30;
    } else if (summary != nullptr) {
        if (summary->m_info.get() == nullptr) {
            NoticeText notice;
            notice.appendMsg(self->m_work->m_msgFile[2].m_handle.getBuffer(), 58);
            openNotice(self, notice.m_data, notice.m_size);
            self->setPanelStateCore(8, 1);
            self->m_work->m_state = 2;
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else if (static_cast<muCollection*>(self->m_work->m_collection)->m_busy == 0) {
            read__12muCollectionFiQ212muCollection8FileName(static_cast<muCollection*>(self->m_work->m_collection), self->m_work->m_curMedia,
                                                            self->unk_2FC8());
            self->m_work->m_state = 32;
        }
    }
}

// The same before a file is contributed.
extern "C" void controlContributeReady__18muCollectionViewerFv(muCollectionViewer* self) {
    Unk1C8Value* summary;
    if (!checkBackgroundLoading__18muCollectionViewerFv(self, &summary)) {
        self->setPanelStateCore(9, 1);
        self->m_work->m_state = 34;
    } else if (summary != nullptr) {
        if (summary->m_info.get() == nullptr) {
            NoticeText notice;
            notice.appendMsg(self->m_work->m_msgFile[2].m_handle.getBuffer(), 58);
            openNotice(self, notice.m_data, notice.m_size);
            self->setPanelStateCore(9, 1);
            self->m_work->m_state = 3;
        } else if (static_cast<muCollection*>(self->m_work->m_collection)->m_busy == 0) {
            read__12muCollectionFiQ212muCollection8FileName(static_cast<muCollection*>(self->m_work->m_collection), self->m_work->m_curMedia,
                                                            self->unk_2FC8());
            self->m_work->m_state = 36;
        }
    }
}

// Turns a mark on or off: it hangs on its node of the panel while it is on and for the frames that are left after that.
static inline void setMark(muCollectionViewer::Unk1C04* mark, bool on, nw4r::g3d::ScnMdlExpand* panel, const char* nodeName) {
    mark->m_on = on;
    mark->m_object->m_sceneModel->DetachFromParent();
    if (on || mark->m_count > 0) {
        panel->PushBack(mark->m_object->m_sceneModel, nodeName);
    }
}

// Shows on the panels which commands the file that is shown does not allow (the marks are on for those).
// HYPOTHESIS: the names of the locals follow how the flags are combined; what each mark looks like is not known.
void muCollectionViewer::unk_323C(int media) {
    int id = getCurFileID();
    bool noFile = true;
    bool noCopy = true;
    bool noSend = true;
    bool noContribute = true;
    if (id >= 0) {
        const muCollectionFileName& name = getFileHandle(id);
        Unk1C8* summaries = reinterpret_cast<Unk1C8*>(m_work->m_unk1C8);
        Unk1C8::Iterator it = summaries->find(name.m_name);
        if (!(it == summaries->end())) {
            Unk1C8Value* summary = it.operator->();
            if (summary->m_unk14) {
                gfCollSummaryCommon* info = summary->m_info.get();
                if (info != nullptr) {
                    if (info->m_type != 2) {
                        noContribute = false;
                        noSend = false;
                        noCopy = false;
                        noFile = false;
                    }
                } else {
                    noFile = false;
                }
            }
        }
    }
    nw4r::g3d::ScnMdlExpand* menu = m_work->m_unk184[0];
    muCollection::FileInfo* shown = &static_cast<muCollection*>(m_work->m_collection)->m_drives[media];
    bool noErase = false;
    if (noFile || id < 0 || shown->m_count == 0) {
        noErase = true;
    }
    setMark(&m_work->m_unk1C04[0], noErase, menu, "pos10");
    bool sendOff = false;
    if (noSend || noErase) {
        sendOff = true;
    }
    setMark(&m_work->m_unk1C04[5], sendOff, menu, "pos13");
    noContribute = noContribute || noErase;
    if (!m_work->m_flag1C74) {
        noContribute = false;
    }
    setMark(&m_work->m_unk1C04[6], noContribute, menu, "pos14");
    setMark(&m_work->m_unk1C04[1], !static_cast<muCollection*>(m_work->m_collection)->m_drives[m_work->m_curMedia == 0].unk0,
            m_work->m_unk184[0], "pos12");
    bool copyOff = noCopy || m_work->m_unk1C04[0].m_on || m_work->m_unk1C04[1].m_on;
    int menuNo = 2;
    if (media == 0) {
        menuNo = 1;
    }
    nw4r::g3d::ScnMdlExpand* mediaMenu = m_work->m_unk184[menuNo];
    setMark(&m_work->m_unk1C04[2], copyOff, mediaMenu, "pos00");
    setMark(&m_work->m_unk1C04[3], copyOff, mediaMenu, "pos01");
    int other = m_work->m_curMedia == 0;
    muCollection::FileInfo* drive = &static_cast<muCollection*>(m_work->m_collection)->m_drives[other];
    bool otherOff = false;
    if (getNumPanel(other) == 0 || !drive->unk0) {
        otherOff = true;
    }
    setMark(&m_work->m_unk1C04[4], otherOff, mediaMenu, "pos02");
}

extern "C" void changeMaterialTex__8MuObjectFPCcPvUsUs(MuObject* object, const char* name, void* pixels, u16 width, u16 height);
extern "C" void fn_6_28E0(muCollectionViewer* self);

// Shows the seven panels around a file: its number and its picture, or a sign for why there is none.
void muCollectionViewer::unk_2528(int index, int media) {
    u32 numPanel = getNumPanel(media);
    int panel = 0;
    int fileNo = index - 3;
    if (fileNo < 0) {
        panel = -fileNo;
        fileNo = 0;
    }
    for (; panel < 7 && fileNo < numPanel; panel++, fileNo++) {
        MuObject* object = m_work->m_objs[12 + panel];
        int no = fileNo;
        if (m_work->m_extraPanel) {
            no--;
        }
        if (m_work->m_extraPanel && no < 0) {
            m_work->m_msg->printf(panel + 3, "");
            object->setFrameVisible(6.0f);
            continue;
        }
        m_work->m_msg->printf(panel + 3, "%d", no + 1);
        const muCollectionFileName& name = getFileHandle(no);
        Unk1C8* summaries = reinterpret_cast<Unk1C8*>(m_work->m_unk1C8);
        Unk1C8::Iterator it = summaries->find(name.m_name);
        if (it == summaries->end()) {
            object->setFrameVisible(3.0f);
            continue;
        }
        Unk1C8Value* summary = it.operator->();
        if (!summary->m_unk14) {
            object->setFrameVisible(3.0f);
        } else if (summary->m_info.get() == nullptr) {
            object->setFrameVisible(4.0f);
        } else if (summary->m_jpegInfo != nullptr) {
            // HYPOTHESIS: the first byte tells which of the two shapes the picture has.
            int frame = 1;
            if (*static_cast<u8*>(summary->m_jpegInfo) != 0) {
                frame = 2;
            }
            object->setFrameVisible(frame);
            changeMaterialTex__8MuObjectFPCcPvUsUs(object, reinterpret_cast<const char*>(m_work->m_media[1].m_unk0C), summary->m_decoded.m_pixels.unk0,
                                                   summary->m_decoded.m_width, summary->m_decoded.m_height);
        } else if (!dispThumbnail(object, summary)) {
            object->setFrameVisible(0.0f);
        }
    }
    int cur = unk_1B40();
    unk_3194(cur, getNumPanel(m_work->m_curMedia));
    fn_6_28E0(this);
    unk_323C(media);
}

// The two windows of the viewer (Work::m_unk1D00).
struct ViewerWnds {
    gfTask* m_sendWnd;                              // 0x0
    gfTask* m_contributeWnd;                        // 0x4
};

static inline ViewerWnds* getWnds(muCollectionViewer::Work* work) {
    return reinterpret_cast<ViewerWnds*>(work->m_unk1D00);
}

// The collection task while it is locked for the contribute window (Work::m_unk1CE8).
static inline void** getLockedIO(muCollectionViewer::Work* work) {
    return reinterpret_cast<void**>(work->m_unk1CE8);
}

static inline void resetTask(gfTask** slot, gfTask* task) {
    if (*slot != nullptr) {
        (*slot)->exit();
    }
    *slot = task;
}

// The steps of the two windows. HYPOTHESIS: the names, from the values that end them.
struct SendWnd : gfTask {
    enum { Step_End = 15 };
    u8 m_unk40[0x124 - 0x40];
    int m_step;                                     // 0x124
};

struct ContributeWnd : gfTask {
    enum { Step_End = 13 };
    u8 m_unk40[0x128 - 0x40];
    int m_step;                                     // 0x128
};

extern "C" gfTask* create__20muCollectXchgWndTaskFv(void* io, void* xchgRes, void* xchgMsg, void* msg, void* noticeRes, void* scnRoot,
                                                    int drawPrio);
extern "C" gfTask* fn_6_A3B4(void* io, void* xchgRes, void* nameEntryRes, void* unkRes, void* xchgMsg, void* msg, void* noticeRes,
                             void* scnRoot, int drawPrio);

// Runs the step of the menu, unless the panels move.
void muCollectionViewer::controlProc() {
    Work* work = m_work;
    // States 2 to 5 are the ones of the moving panels.
    int panelState = work->m_panelState;
    if (panelState == 0 || panelState == 2 || panelState == 3 || panelState == 4 || panelState == 5) {
        return;
    }
    switch (work->m_state) {
    case 0:
        controlPicSelect();
        break;
    case 1:
        controlWaitForDialog(0);
        break;
    case 2:
        controlWaitForDialog(30);
        break;
    case 3:
        controlWaitForDialog(34);
        break;
    case 4:
        controlLoadStart();
        break;
    case 5:
        controlLoading();
        break;
    case 6:
        controlLoadFinish();
        break;
    case 7:
        controlErase();
        break;
    case 8:
        unk_6AE8();
        break;
    case 9:
        controlEraseConfirm();
        break;
    case 18:
        controlEraseReady();
        break;
    case 19:
        controlErasing();
        break;
    case 20:
        controlEraseReport();
        break;
    case 10:
        controlMediaMenu();
        break;
    case 11:
        controlCopyReady(1);
        break;
    case 12:
        controlCopying(1);
        break;
    case 13:
        controlCopyReport();
        break;
    case 14:
        controlCopyReady(0);
        break;
    case 15:
        controlCopying(0);
        break;
    case 16:
        controlCopyReport();
        break;
    case 17:
        controlMediaCheck();
        break;
    case 30:
        controlSend();
        break;
    case 31:
        controlSendReady__18muCollectionViewerFv(this);
        break;
    case 32: {
        muCollection* collection = static_cast<muCollection*>(work->m_collection);
        if (collection->m_busy == 0) {
            if (collection->m_result != 0) {
                setPanelStateCore(8, 1);
                m_work->m_state = 30;
            } else {
                void* msg = work->m_msgFile[2].m_handle.getBuffer();
                void* xchgMsg = m_work->m_msgFile[3].m_handle.getBuffer();
                Work* res = m_work;
                void* scnRoot = getScnRoot();
                gfTask* wnd = create__20muCollectXchgWndTaskFv(static_cast<muCollection*>(res->m_collection)->lock(), res->m_unk034, xchgMsg, msg,
                                                               res->m_unk0D0, scnRoot, 26);
                resetTask(&getWnds(m_work)->m_sendWnd, wnd);
                m_work->m_state = 33;
            }
        }
        break;
    }
    case 33:
        if (static_cast<SendWnd*>(getWnds(work)->m_sendWnd)->m_step == SendWnd::Step_End) {
            resetTask(&getWnds(work)->m_sendWnd, nullptr);
            static_cast<muCollection*>(m_work->m_collection)->unlock();
            setPanelStateCore(8, 1);
            m_work->m_state = 30;
        }
        break;
    case 34:
        controlContribute();
        break;
    case 35:
        controlContributeReady__18muCollectionViewerFv(this);
        break;
    case 36: {
        muCollection* collection = static_cast<muCollection*>(work->m_collection);
        if (collection->m_busy == 0) {
            if (collection->m_result != 0) {
                setPanelStateCore(9, 1);
                m_work->m_state = 34;
            } else if (*getLockedIO(work) == nullptr) {
                void* io = collection->lock();
                *getLockedIO(m_work) = io;
                m_work->m_state = 37;
            }
        }
        break;
    }
    case 37:
        if (g_gfHomeMenu->setBan(1, 6)) {
            void* msg = m_work->m_msgFile[2].m_handle.getBuffer();
            void* xchgMsg = m_work->m_msgFile[3].m_handle.getBuffer();
            Work* res = m_work;
            gfTask* wnd = fn_6_A3B4(*getLockedIO(res), res->m_unk034, res->m_unk068, &res->m_unk09C, xchgMsg, msg, res->m_unk0D0, getScnRoot(), 26);
            resetTask(&getWnds(m_work)->m_contributeWnd, wnd);
            m_work->m_state = 38;
        }
        break;
    case 38:
        if (static_cast<ContributeWnd*>(getWnds(work)->m_contributeWnd)->m_step == ContributeWnd::Step_End) {
            g_gfHomeMenu->setBan(0, 6);
            resetTask(&getWnds(m_work)->m_contributeWnd, nullptr);
            static_cast<muCollection*>(m_work->m_collection)->unlock();
            *getLockedIO(m_work) = nullptr;
            setPanelStateCore(9, 1);
            m_work->m_state = 34;
        }
        break;
    case 21:
        controlBrowsing();
        break;
    case 22:
        controlBrowsingLoading();
        break;
    case 23:
        controlPopUpStart();
        break;
    case 24:
        controlPopUp();
        break;
    case 25:
        controlPopUpCheckStart();
        break;
    case 26:
        controlPopUpChecking();
        break;
    case 27:
        controlNewDataStart();
        break;
    case 28:
        controlNewData();
        break;
    case 29:
        controlNewDataExit();
        break;
    }
}

// Message::utf16to8(utf8, utf16)
extern "C" void utf16to8__7MessageFPcPCw(char* utf8, const wchar_t* utf16);

static inline void appendMsg(muCollectionMsgBuf* buf, void* msgData, u32 index) {
    char* text;
    u32 size;
    getPrintIndexData__7MessageFPvUlPPcPUl(msgData, index, &text, &size);
    buf->append(text, size);
}

// HYPOTHESIS: strings of 24, 32 and 128 characters; the sizes follow from the places on the stack.
struct OwnerName {
    char m_str[0x19];

    OwnerName(const char* str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
};

struct OwnerLabel {
    char m_str[0x21];

    OwnerLabel(const char* str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
};

struct OwnerText {
    char m_str[0x81];

    OwnerText(const char* str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
};

static inline int getNumber(const char* digits) {
    return (digits[1] - '0') + (digits[0] - '0') * 10;
}

// Shows the date and the owner of the file that is shown.
extern "C" void fn_6_28E0(muCollectionViewer* self) {
    self->m_work->m_msg->printf(0, "");
    self->m_work->m_msg->printf(2, "");
    self->erasePreviewCore();
    muCollectionMsgBuf buf;
    buf.m_size = 0;
    int id = self->getCurFileID();
    if (id < 0) {
        // HYPOTHESIS: the original also passes the text, as it does to getMineLabel; the function is declared without a parameter.
        self->getNewLabel();
    } else {
        const muCollectionFileName& name = self->getFileHandle(id);
        muCollectionViewer::Work* work = self->m_work;
        Unk1C8* summaries = reinterpret_cast<Unk1C8*>(work->m_unk1C8);
        Unk1C8::Iterator it = summaries->find(name);
        if (!(it == summaries->end())) {
            Unk1C8Value* summary = it.operator->();
            if (summary->m_unk14) {
                gfCollSummaryCommon* info = summary->m_info.get();
                if (info != nullptr) {
                    void* msgData = work->m_msgFile[2].m_handle.getBuffer();
                    int type = info->m_type;
                    switch (type) {
                    case 0:
                        self->getMineLabel(&buf);
                        break;
                    case 1: {
                        wchar_t wideOwner[6];
                        memcpy(wideOwner, info->m_name, 10);
                        wideOwner[5] = 0;
                        char utf8Owner[0x18];
                        utf16to8__7MessageFPcPCw(utf8Owner, wideOwner);
                        OwnerName owner(utf8Owner);
                        OwnerLabel label(owner.m_str);
                        if (Unk1C8::isEqual(label.m_str, "")) {
                            appendMsg(&buf, msgData, 36);
                        } else {
                            OwnerText text(label.m_str);
                            buf.append(text.m_str, strlen(text.m_str));
                        }
                        break;
                    }
                    case 2:
                        appendMsg(&buf, msgData, 37);
                        break;
                    case 3:
                        appendMsg(&buf, msgData, 35);
                        break;
                    }
                    // The name of a file holds its date (two letters, then year, month, day, a letter, hour and minute).
                    // HYPOTHESIS: a month of 00 stands for no date.
                    OSCalendarTime date;
                    if (name.m_name[5] == '0' && name.m_name[6] == '0') {
                        if (type == 3) {
                            date.year = 2008;
                            date.month = 0;
                            date.mday = 1;
                            date.hour = 0;
                            date.min = 0;
                        } else {
                            OSTicksToCalendarTime(info->m_time, &date);
                        }
                    } else {
                        date.year = 2000 + getNumber(&name.m_name[3]);
                        date.month = getNumber(&name.m_name[5]) - 1;
                        date.mday = getNumber(&name.m_name[7]);
                        date.hour = getNumber(&name.m_name[10]);
                        date.min = getNumber(&name.m_name[12]);
                    }
                    if (g_GameGlobal->getLanguage() == 0) {
                        self->m_work->m_msg->printf(0, "%4d/%2d/%2d %2d:%02d", date.year, date.month + 1, date.mday, date.hour, date.min);
                    } else {
                        self->m_work->m_msg->printf(0, "%2d/%2d/%4d %2d:%02d", date.month + 1, date.mday, date.year, date.hour, date.min);
                    }
                    self->dispPreviewCore(info);
                }
            }
        }
    }
    self->m_work->m_msg->printData(2, buf.m_data, buf.m_size);
}

extern "C" Unk1C8Base fn_6_49E4(muCollection* collection);
extern "C" void readSummary__12muCollectionFiQ212muCollection8FileName(muCollection* collection, int drive, const muCollectionFileName& name);

// The summaries of the viewer and the name of the file that is read at the moment ("": none). Work::m_unk1C8.
struct SummaryCache {
    Unk1C8 m_map;                                   // 0x0000
    Unk1C8::Name m_reading;                         // 0x1934
};

struct SummaryRequest {
    char m_name[0x41];                              // 0x00
    int m_max;                                      // 0x44 how many summaries are kept

    SummaryRequest(int max) : m_max(max) {
        m_name[0] = 0;
        strcat(m_name, "");
    }
    muCollectionFileName& getName() { return *reinterpret_cast<muCollectionFileName*>(m_name); }
};

static inline bool canErase(const Unk1C8::Iterator& it, const Unk1C8::Iterator& wanted) {
    return it.m_entry != wanted.m_entry && it->m_unk14;
}

static inline int getDistance(int a, int b) {
    int distance = a - b;
    return distance < 0 ? -distance : distance;
}

// Reads the summaries of the files around the one that is shown, one after the other. When the table is full, the one that is
// farthest away is thrown out.
void muCollectionViewer::getSummary() {
    Work* work = m_work;
    if (work->m_exitRequest == 1) {
        return;
    }
    muCollection* collection = static_cast<muCollection*>(work->m_collection);
    if (collection->m_busy != 0) {
        return;
    }
    SummaryCache* cache = reinterpret_cast<SummaryCache*>(work->m_unk1C8);
    if (Unk1C8::isEqual(cache->m_reading.m_name, "")) {
        if (work->m_cancelErase) {
            collection->scan(1, 1, 0);
            m_work->m_cancelErase = false;
            return;
        }
        int numOther = getNumPic(work->m_curMedia == 0);
        m_work->m_msg->printf(11, "%d", numOther);
        if (getNumPic(m_work->m_curMedia) == 0) {
            return;
        }
        int panelState = m_work->m_panelState;
        if (panelState == 2) {
            return;
        }
        if (panelState == 3) {
            return;
        }
        if (panelState == 4) {
            return;
        }
        if (panelState == 5) {
            return;
        }
        int id = getCurFileID();
        int cur = id > 0 ? id : 0;
        int num = getNumPic(m_work->m_curMedia);
        Unk1C8* map = &reinterpret_cast<SummaryCache*>(m_work->m_unk1C8)->m_map;
        SummaryRequest request(m_work->m_unk1CF8);
        int range = num / 2;
        int maxRange = (request.m_max - 2) / 2;
        if (maxRange < range) {
            range = maxRange;
        }
        for (int i = 0; i <= range; i++) {
            int offset = -i;
            for (int side = 0; side < 2; side++) {
                muCollectionFileName name = getFileHandle((offset + (num + cur)) % num);
                Unk1C8::Iterator it = map->find(name);
                bool isMissing = map->isMissing(it);
                if (isMissing) {
                    request.getName() = name;
                    break;
                }
                if (offset == 0) {
                    break;
                }
                offset = i;
            }
            if (Unk1C8::isDifferent(request.m_name, "")) {
                break;
            }
        }
        if (Unk1C8::isDifferent(request.m_name, "")) {
            if (map->m_num >= request.m_max) {
                const char* names = m_work->m_media[m_work->m_curMedia].m_names;
                Unk1C8::Iterator it = map->begin();
                Unk1C8::Iterator farthest = it;
                int maxDistance = 0;
                for (; !(it == map->end()); ++it) {
                    const char* fileName = names;
                    int no;
                    for (no = 0; no < num; no++) {
                        if (Unk1C8::isEqual(it.m_entry->m_name.m_name, fileName)) {
                            break;
                        }
                        fileName += strlen(fileName) + 1;
                    }
                    if (no >= num) {
                        maxDistance = num;
                        farthest = it;
                    } else {
                        int distance = getDistance(no, cur);
                        int around = getDistance(num, distance);
                        if (distance < around) {
                            around = distance;
                        }
                        if (around > maxDistance) {
                            maxDistance = around;
                            farthest = it;
                        }
                    }
                }
                Unk1C8::Iterator wanted = map->find(request.getName());
                if (!canErase(farthest, wanted)) {
                    return;
                }
                map->erase(farthest);
                unk_2528(m_work->m_numFiles, m_work->m_curMedia);
            }
            if (!fn_6_8180(map, request.getName())->m_unk14) {
                readSummary__12muCollectionFiQ212muCollection8FileName(static_cast<muCollection*>(m_work->m_collection), m_work->m_curMedia,
                                                                       request.getName());
                reinterpret_cast<SummaryCache*>(m_work->m_unk1C8)->m_reading.init(request.m_name);
            }
        }
    } else {
        Unk1C8Value* summary = fn_6_8180(&cache->m_map, cache->m_reading);
        static_cast<Unk1C8Base&>(*summary) = fn_6_49E4(static_cast<muCollection*>(m_work->m_collection));
        summary->m_unk14 = true;
        reinterpret_cast<SummaryCache*>(m_work->m_unk1C8)->m_reading.clear();
        unk_2528(m_work->m_numFiles, m_work->m_curMedia);
    }
}
