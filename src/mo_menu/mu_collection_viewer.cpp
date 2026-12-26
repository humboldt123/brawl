#include <types.h>

#define MU_COLLECTION_VIEWER_UNIT_DECLS
#include <mu/mu_collection_viewer.h>
#include <mu/menu.h>
#include <mu/mu_notice_wnd.h>
#include <ms/ms_message.h>
#include <gm/gm_global.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gf/gf_collection_io.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_shutdown_manager.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>

// The base of the menus that browse through the collection (module sora_menu_collect_viewer). Only a part of its functions
// is decompiled.
/// Function names come from the sora_menu_collect_viewer map.

// 0x10 bytes of the game data: two words that tell how the files of each medium are counted
extern int lbl_80423690[4];

inline muRecorder::Data::~Data() { reset(0); }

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
    addObjCore(m_work->m_unk184[3]);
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
    return muCollectionFileName(static_cast<const char*>(m_work->m_drives[m_work->m_curMedia].m_names.unk0), index);
}

int muCollectionViewer::getNumPic(int media) const {
    return m_work->m_drives[media].m_numPic;
}

int muCollectionViewer::getNumPanel(int media) const {
    Work* work = m_work;
    u8 extraPanel = work->m_extraPanel;
    return extraPanel + getNumPic(media);
}

void muCollectionViewer::getNewLabel(muCollectionMsgBuf* buf) { }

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
    addObjCore(m_work->m_unk184[0]);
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
    muCollection* collection = work->m_collection;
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
    muCollection* collection = m_work->m_collection;
    if (collection->m_busy == 0) {
        collection->scanAll(1, unk);
        m_work->m_exitRequest = 6;
    }
}

void muCollectionViewer::controlScan() {
    Work* work = m_work;
    muCollection* collection = work->m_collection;
    if (collection->m_busy == 0) {
        work->m_exitRequest = 0;
    }
}

void muCollectionViewer::controlWaitForDialog(int step) {
    Work* work = m_work;
    muNoticeWndTask* wnd = work->m_wnd.m_task;
    if (wnd == NULL || wnd->m_step == 3) {
        if (wnd != NULL) {
            wnd->exit();
        }
        work->m_wnd.m_task = NULL;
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
        addObjCore(m_work->m_unk184[index]);
    } else {
        removeObjCore(m_work->m_unk184[index]);
    }
}

void muCollectionViewer::unk_64C8(int index) {
    m_work->m_msg->printIndex(0xF, index, m_work->m_msgFile1.m_handle.getBuffer());
}

void muCollectionViewer::closeEraseReportWnd() {
    m_work->m_msg->printf(0xF, "");
    removeObjCore(m_work->m_unk184[3]);
    g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
}

void muCollectionViewer::closeEraseConfirmWnd() {
    m_work->m_msg->printf(0xC, "");
    m_work->m_msg->printf(0xD, "");
    m_work->m_msg->printf(0xE, "");
    removeObjCore(m_work->m_unk184[3]);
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
    muCollection* collection = m_work->m_collection;
    if (collection->m_busy == 0) {
        g_gfHomeMenu->setBan(0, 5);
        g_gfShutdownManager.unkD = true;
        if (m_work->m_collection->m_result != 0) {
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
    addObjCore(m_work->m_unk184[3]);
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

// MATCH-ONLY: HashMap::find is just over the size that is inlined by itself (the original has the hash of a name as an
// inline function of its own, without a name in the maps).
#pragma inline_max_auto_size(19)

template <class T, int N>
T& utility::HashMap<T, N>::operator[](const Key& name) {
    u32 hash;
    Iterator it = find(name.m_name, hash);
    if (it != end()) {
        return *it.operator->();
    }
    u32 index = 0;
    for (u32 i = 0; i < N + 1; i++) {
        index = (hash + i) % (N + 1);
        if (m_entries[index].m_name == "") {
            break;
        }
    }
    m_num++;
    Entry* entry = &m_entries[index];
    entry->m_name.m_name[0] = 0;
    const char* str = name.m_name;
    strcat(entry->m_name.m_name, str);
    entry->m_hash = hash;
    T* value = (T*)(((u32)entry->m_value + 7) & ~7);
    new (value) T();
    return *value;
}

muCollectionViewer::Work::Work(int numObjs, int unk, const char* name)
    : m_numObjs(numObjs), m_unk19C(unk), m_curMedia(0), m_matName(name), m_numFiles(0), m_panelState(0), m_exitRequest(0),
      m_preChecked(false), m_state(0), m_unk1C00(7), m_flag1C74(0), m_eraseSelect(0), m_unk1C78(0), m_msg(0),
      m_waitCount(0), m_collection(0), m_io(0), m_unk1CEC(false), m_cancelErase(0), m_extraPanel(0), m_unk1CF8(7) {
    // MATCH-ONLY: a second counter, so the loop is not unrolled.
    int num = 31;
    for (u32 i = 0; num-- > 0; i++) {
        m_objs[i] = 0;
    }
    for (u32 i = 0; i < 6; i++) {
        m_unk184[i] = 0;
    }
    fn_800B96E8(&m_controller, 0xF0);
}

muCollectionViewer::Work::~Work() {
    for (u32 i = 0; i < 6; i++) {
        if (m_unk184[i] != 0) {
            m_unk184[i]->Clear();
            m_unk184[i]->Destroy();
        }
    }
    for (u32 i = 0; i < 31; i++) {
        delete m_objs[i];
    }
    delete m_msg;
    if (m_collection != 0) {
        m_collection->exit();
    }
}

void muCollectionViewer::initProc() {
    m_work->m_noticeRes.request("/menu/cmnwindow/wifi_notice_wnd.brres", Heaps::MenuResource, 0);
    m_work->m_xchgRes.request("/menu/collection/collect_xchg.brres", Heaps::MenuResource, 0);
    m_work->m_nameRes.request("menu/common/name_entry.brres", Heaps::MenuResource, 0);
    m_work->m_msgFile2.request("menu/msg/wifi_common.msbin", Heaps::MenuResource, 0);
    m_work->m_msgFile3.request("/menu/msg/collect_xchg_cntrb.msbin", Heaps::MenuResource, 0);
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
    u8 expand[4][3] = {{0, 1, 30}, {1, 3, 3}, {2, 4, 3}, {3, 2, 1}};
    changePicAnim(entries[0].m_name, 13, m_work);
    changePicAnim(wait.m_name, 1, (Work*)&m_work->m_waitRes);
    int i;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    const u8* p;
    for (i = 0, p = expand[0]; i < 4; i++, p += 3) {
        m_work->m_unk184[p[0]] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, p[2], m_work->m_objs[p[1]]->m_sceneModel);
    }
    m_work->m_unk1C04.m_object = m_work->m_objs[5];
    m_work->m_unk1C14.m_object = m_work->m_objs[6];
    m_work->m_unk1C24.m_object = m_work->m_objs[9];
    m_work->m_unk1C34.m_object = m_work->m_objs[10];
    m_work->m_unk1C44.m_object = m_work->m_objs[11];
    m_work->m_unk1C54.m_object = m_work->m_objs[7];
    m_work->m_unk1C64.m_object = m_work->m_objs[8];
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

void muCollectionViewer::getNumPanel(const u8* table, int count) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    const u8* p = table;
    for (int i = 0; i < count; i++) {
        m_work->m_unk184[p[0]] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, p[2], m_work->m_objs[p[1]]->m_sceneModel);
        p += 3;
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
    updateNotice(m_work->m_curMedia);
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

// HYPOTHESIS: the frames of a panel with a picture, by the first byte of the jpeg data.
enum Unk2528Frame { Unk2528Frame_1 = 1, Unk2528Frame_2 = 2 };

void muCollectionViewer::unk_2528(int index, int media) {
    MuObject* object;
    u32 numPanel = getNumPanel(media);
    int panel = index - 3;
    int i = 0;
    if (panel < 0) {
        i = -panel;
        panel = 0;
    }
    for (; i < 7 && (u32)panel < numPanel; i++, panel++) {
        object = m_work->m_objs[i + 12];
        int file = panel;
        if (m_work->m_extraPanel) {
            file--;
        }
        if (m_work->m_extraPanel && file < 0) {
            m_work->m_msg->printf(i + 3, "");
            object->setFrameVisible(6.0f);
        } else {
            m_work->m_msg->printf(i + 3, "%d", file + 1);
            muCollectionFileName name = getFileHandle(file);
            const char* const& str = name.m_name;
            SummaryMap::Iterator it = m_work->m_summaries.find(str);
            if (it == m_work->m_summaries.end()) {
                object->setFrameVisible(3.0f);
            } else {
                Summary* summary = it.operator->();
                if (!summary->m_isLoaded) {
                    object->setFrameVisible(3.0f);
                } else if (summary->m_info.get() == 0) {
                    object->setFrameVisible(4.0f);
                } else if (summary->m_jpegInfo != 0) {
                    object->setFrameVisible(*(u8*)summary->m_jpegInfo ? Unk2528Frame_2 : Unk2528Frame_1);
                    object->changeMaterialTex(m_work->m_matName, summary->m_decoded.m_pixels.unk0,
                                              summary->m_decoded.m_width, summary->m_decoded.m_height);
                } else if (!dispThumbnail(object, summary)) {
                    object->setFrameVisible(0.0f);
                }
            }
        }
    }
    int cur = unk_1B40();
    unk_3194(cur, getNumPanel(m_work->m_curMedia));
    unk_28E0();
    updateNotice(media);
}

void muCollectionViewer::unk_28E0() {
    m_work->m_msg->printf(0, "");
    m_work->m_msg->printf(2, "");
    erasePreviewCore();
    muCollectionMsgBuf buf;
    buf.m_size = 0;
    int id = getCurFileID();
    if (id < 0) {
        getNewLabel(&buf);
    } else {
        muCollectionFileName name = getFileHandle(id);
        const char* str = name.m_name;
        SummaryMap::Iterator it = m_work->m_summaries.find(str);
        if (it != m_work->m_summaries.end()) {
            if (it->m_isLoaded) {
            if (it->m_info.get() != 0) {
                gfCollSummaryCommon* info = it->m_info.get();
                void* data = m_work->m_msgFile2.m_handle.getBuffer();
                int type = info->m_type;
                switch (type) {
                case 0:
                    getMineLabel(&buf);
                    break;
                case 1: {
                    wchar_t utf16[6];
                    memcpy(utf16, info->m_name, 10);
                    utf16[5] = 0;
                    char utf8[0x15];
                    char owner[0x15];
                    owner[0] = 0;
                    Message::utf16to8(utf8, utf16);
                    strcat(owner, utf8);
                    char ownerText[0x21];
                    ownerText[0] = 0;
                    strcat(ownerText, owner);
                    bool isEmpty = strcmp(ownerText, "") == 0;
                    if (isEmpty) {
                        u32 size;
                        char* label;
                        Message::getPrintIndexData(data, 0x24, &label, &size);
                        buf.append(label, size);
                    } else {
                        char text[0x81];
                        text[0] = 0;
                        strcat(text, ownerText);
                        buf.append(text, strlen(text));
                    }
                    break;
                }
                case 2: {
                    u32 size;
                    char* label;
                    Message::getPrintIndexData(data, 0x25, &label, &size);
                    buf.append(label, size);
                    break;
                }
                case 3: {
                    u32 size;
                    char* label;
                    Message::getPrintIndexData(data, 0x23, &label, &size);
                    buf.append(label, size);
                    break;
                }
                }
                OSCalendarTime time;
                if (str[5] == '0' && str[6] == '0') {
                    if (type == 3) {
                        time.year = 2008;
                        time.month = 0;
                        time.mday = 1;
                        time.hour = 0;
                        time.min = 0;
                    } else {
                        OSTicksToCalendarTime(info->m_time, &time);
                    }
                } else {
                    time.year = (name.m_name[3] - '0') * 10 + (name.m_name[4] - '0') + 2000;
                    time.month = (name.m_name[5] - '0') * 10 + (name.m_name[6] - '0') - 1;
                    time.mday = (name.m_name[7] - '0') * 10 + (name.m_name[8] - '0');
                    time.hour = (name.m_name[10] - '0') * 10 + (name.m_name[11] - '0');
                    time.min = (name.m_name[12] - '0') * 10 + (name.m_name[13] - '0');
                }
                if (g_GameGlobal->getLanguage() == 0) {
                    m_work->m_msg->printf(0, "%4d/%2d/%2d %2d:%02d", time.year, time.month + 1, time.mday, time.hour, time.min);
                } else {
                    m_work->m_msg->printf(0, "%2d/%2d/%4d %2d:%02d", time.month + 1, time.mday, time.year, time.hour, time.min);
                }
                dispPreviewCore(info);
            }
            }
        }
    }
    m_work->m_msg->printData(2, buf.m_data, buf.m_size);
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
void* __ct__Q212muCollection10FileHandleFPCc(void*, void*);
}
extern "C" void fn_6_2FC8(void* dst, Obj* obj) {
 unsigned char buf4C[0x44];
 *(Copy*)dst = obj->getIdx() < 0 ? *(Copy*)__ct__Q212muCollection10FileHandleFPCc(buf4C, (void*)"lost") : obj->copyTo(obj->getIdx());
}
}

int muCollectionViewer::getFileIndex(const muCollection::FileKey& key) const {
    MediaData* drive = &m_work->m_drives[key.m_drive];
    muCollectionName name(key.m_name);
    const char* names = static_cast<const char*>(drive->m_names.unk0);
    u32 num = drive->m_numPic;
    for (u32 i = 0; i < num; i++) {
        if (name == names) {
            return i;
        }
        names += strlen(names) + 1;
    }
    return -1;
}

void muCollectionViewer::updateNotice(int media) {
    int id = getCurFileID();
    bool noFile = true;
    bool noErase = true;
    bool noSend = true;
    bool noContribute = true;
    if (id >= 0) {
        muCollectionFileName name = getFileHandle(id);
        const char* const& str = name.m_name;
        SummaryMap::Iterator it = m_work->m_summaries.find(str);
        if (it != m_work->m_summaries.end()) {
            if (it->m_isLoaded) {
                if (it->m_info.get() != 0) {
                    if (it->m_info->m_type != 2) {
                        noContribute = false;
                        noSend = false;
                        noErase = false;
                        noFile = false;
                    }
                } else {
                    noFile = false;
                }
            }
        }
    }
    muCollection::FileInfo* drive = &m_work->m_collection->m_drives[media];
    nw4r::g3d::ScnMdlExpand* panel = m_work->m_unk184[0];
    bool on = noFile || id < 0 || drive->m_count == 0;
    Unk1C04* mark = &m_work->m_unk1C04;
    const char* markNode = "pos10";
    mark->m_on = on;
    mark->m_object->m_sceneModel->DetachFromParent();
    if (on || mark->m_count > 0) {
        panel->PushBack(mark->m_object->m_sceneModel, markNode);
    }
    bool send = noSend || on;
    Unk1C04* sendMark = &m_work->m_unk1C54;
    const char* sendMarkNode = "pos13";
    sendMark->m_on = send;
    sendMark->m_object->m_sceneModel->DetachFromParent();
    if (send || sendMark->m_count > 0) {
        panel->PushBack(sendMark->m_object->m_sceneModel, sendMarkNode);
    }
    bool contribute = noContribute || on;
    if (!m_work->m_flag1C74) {
        contribute = false;
    }
    Unk1C04* contributeMark = &m_work->m_unk1C64;
    const char* contributeMarkNode = "pos14";
    contributeMark->m_on = contribute;
    contributeMark->m_object->m_sceneModel->DetachFromParent();
    if (contribute || contributeMark->m_count > 0) {
        panel->PushBack(contributeMark->m_object->m_sceneModel, contributeMarkNode);
    }
    bool noMedia = !m_work->m_collection->m_drives[m_work->m_curMedia == 0].unk0;
    Unk1C04* mediaMark = &m_work->m_unk1C14;
    const char* mediaMarkNode = "pos12";
    mediaMark->m_on = noMedia;
    mediaMark->m_object->m_sceneModel->DetachFromParent();
    if (noMedia || mediaMark->m_count > 0) {
        m_work->m_unk184[0]->PushBack(mediaMark->m_object->m_sceneModel, mediaMarkNode);
    }
    bool move = (noErase || m_work->m_unk1C04.m_on) || m_work->m_unk1C14.m_on;
    int menuIndex = 2;
    if (media == 0) {
        menuIndex = 1;
    }
    nw4r::g3d::ScnMdlExpand* menu = m_work->m_unk184[menuIndex];
    Unk1C04* copyMark = &m_work->m_unk1C24;
    const char* copyMarkNode = "pos00";
    copyMark->m_on = move;
    copyMark->m_object->m_sceneModel->DetachFromParent();
    if (move || copyMark->m_count > 0) {
        menu->PushBack(copyMark->m_object->m_sceneModel, copyMarkNode);
    }
    Unk1C04* moveMark = &m_work->m_unk1C34;
    const char* moveMarkNode = "pos01";
    moveMark->m_on = move;
    moveMark->m_object->m_sceneModel->DetachFromParent();
    if (move || moveMark->m_count > 0) {
        menu->PushBack(moveMark->m_object->m_sceneModel, moveMarkNode);
    }
    int other = m_work->m_curMedia == 0;
    muCollection::FileInfo* otherDrive = &m_work->m_collection->m_drives[other];
    bool empty = getNumPanel(other) == 0 || !otherDrive->unk0;
    Unk1C04* emptyMark = &m_work->m_unk1C44;
    const char* emptyMarkNode = "pos02";
    emptyMark->m_on = empty;
    emptyMark->m_object->m_sceneModel->DetachFromParent();
    if (empty || emptyMark->m_count > 0) {
        menu->PushBack(emptyMark->m_object->m_sceneModel, emptyMarkNode);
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

int muCollectionViewer::getCurSummary(Summary** summary) {
    *summary = 0;
    if (m_work->m_drives[unk_1A0()].m_numPic == 0) {
        return 0;
    }
    muCollectionFileName name = getFileHandle(getCurFileID());
    const char* const& str = name.m_name;
    SummaryMap::Iterator it = m_work->m_summaries.find(str);
    if (it == m_work->m_summaries.end()) {
        return 1;
    }
    Summary* value = it.operator->();
    if (!value->m_isLoaded) {
        return 1;
    }
    *summary = value;
    return 1;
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
    m_work->m_unk1C04.unk_update();
    m_work->m_unk1C14.unk_update();
    m_work->m_unk1C24.unk_update();
    m_work->m_unk1C34.unk_update();
    m_work->m_unk1C44.unk_update();
    m_work->m_unk1C54.unk_update();
    m_work->m_unk1C64.unk_update();
}

void muCollectionViewer::checkBackgroundLoading() {
    if (m_work->m_exitRequest != 1 && m_work->m_collection->m_busy == 0) {
        if (strcmp(m_work->m_reading.m_name, "") == 0) {
            if (m_work->m_cancelErase) {
                m_work->m_collection->scan(1, 1, 0);
                m_work->m_cancelErase = false;
                return;
            }
            m_work->m_msg->printf(0xB, "%d", getNumPic(m_work->m_curMedia == 0));
            if (getNumPic(m_work->m_curMedia) != 0) {
                switch (m_work->m_panelState) {
                case 2:
                case 3:
                case 4:
                case 5:
                    break;
                default: {
                    int cur = getCurFileID();
                    cur = cur < 0 ? 0 : cur;
                    int num = getNumPic(m_work->m_curMedia);
                    SummaryMap* map = &m_work->m_summaries;
                    int max = m_work->m_unk1CF8;
                    muCollectionFileName next;
                    int half = num / 2;
                    int range = (max - 2) / 2 < half ? (max - 2) / 2 : half;
                    for (int i = 0; i <= range; i++) {
                        int offset = -i;
                        for (int j = 0; j < 2; j++) {
                            muCollectionFileName name = getFileHandle((cur + num + offset) % num);
                            const char* const& str = name.m_name;
                            SummaryMap::Iterator it = map->find(str);
                            if (it == map->end() || !it->m_isLoaded) {
                                next = name;
                                break;
                            }
                            if (offset == 0) {
                                break;
                            }
                            offset = i;
                        }
                        if (strcmp(next.m_name, "") != 0) {
                            break;
                        }
                    }
                    if (strcmp(next.m_name, "") != 0) {
                        if (map->m_num >= max) {
                            const char* names = static_cast<const char*>(m_work->m_drives[m_work->m_curMedia].m_names.unk0);
                            SummaryMap::Iterator it = map->begin();
                            SummaryMap::Iterator far = it;
                            int farthest = 0;
                            for (; it != map->end(); ++it) {
                                const char* file = names;
                                int i;
                                for (i = 0; i < num; i++) {
                                    if (it.m_entry->m_name == file) {
                                        break;
                                    }
                                    file += strlen(file) + 1;
                                }
                                if (i >= num) {
                                    far = it;
                                    farthest = num;
                                } else {
                                    int distance = i - cur;
                                    distance = distance < 0 ? -distance : distance;
                                    int back = num - distance;
                                    back = back < 0 ? -back : back;
                                    distance = distance < back ? distance : back;
                                    if (distance > farthest) {
                                        far = it;
                                        farthest = distance;
                                    }
                                }
                            }
                            if (far != map->find(next.m_name) && far->m_isLoaded) {
                                map->erase(far);
                                unk_2528(m_work->m_numFiles, m_work->m_curMedia);
                            } else {
                                return;
                            }
                        }
                        if (!(*map)[next].m_isLoaded) {
                            muCollection::FileName file;
                            strcat(file.m_name, next.m_name);
                            m_work->m_collection->readSummary(m_work->m_curMedia, file);
                            m_work->m_reading.m_name[0] = 0;
                            strcat(m_work->m_reading.m_name, next.m_name);
                        }
                    }
                    break;
                }
                }
            }
        } else {
            Summary* summary = &m_work->m_summaries[m_work->m_reading];
            *(muCollection::Unk1EC*)summary = m_work->m_collection->getSummary();
            summary->m_isLoaded = true;
            m_work->m_reading.m_name[0] = 0;
            strcat(m_work->m_reading.m_name, "");
            unk_2528(m_work->m_numFiles, m_work->m_curMedia);
        }
    }
}

inline muCollection::Unk1EC muCollection::getSummary() {
    Unk1EC data;
    data.m_decoded = m_summary.m_decoded;
    data.m_info.reset(m_summary.m_info.release());
    data.m_jpegInfo = m_summary.m_jpegInfo;
    return data;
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
    m_work->m_unk184[3]->PushBack(obj->m_sceneModel, (u32)0);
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
        muCollection::FileInfo* drives = m_work->m_collection->m_drives;
        if (!(m_work->m_drives[0] == drives[0]) || !(m_work->m_drives[1] == drives[1])) {
            if (!drives[unk_1A0()].unk0) {
                m_work->m_summaries.clear();
            }
            bool isNew = false;
            int other = m_work->m_curMedia == 0;
            if (!m_work->m_drives[other].m_isExist && m_work->m_collection->m_drives[other].unk0) {
                isNew = true;
            }
            const muCollection::FileInfo* console = &m_work->m_collection->m_drives[0];
            m_work->m_drives[0] = *console;
            const muCollection::FileInfo* card = &m_work->m_collection->m_drives[1];
            m_work->m_drives[1] = *card;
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
    fn_800B9984(&m_work->m_controller);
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
    checkBackgroundLoading();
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
    if (m_work->m_collection->m_busy == 0) {
        m_work->m_preChecked = true;
        if (!m_work->m_drives[0].m_isExist) {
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

// Opens the notice window with a text of `size` characters (the map gives the name without its parameters).
extern "C" void createNoticeWindow__18muCollectionViewerFv(muCollectionViewer* self, const char* text, int size) {
    self->m_work->m_wnd.reset(fn_800BF048(0, text, size, &self->m_work->m_noticeRes, self->getScnRoot(), 0x1A, 0, 0x2A, 0x2B, 0,
                                          0, 0xF0));
    self->m_work->m_state = 1;
}

extern "C" muCollectCntrbWndTask* fn_6_A3B4(void* io, nw4r::g3d::ResFile* xchgRes, nw4r::g3d::ResFile* nameRes,
                                            nw4r::g3d::ResFile* waitRes, void* msgData, void* wifiMsgData,
                                            nw4r::g3d::ResFile* noticeRes, void* scnRoot, int priority);

void muCollectionViewer::controlProc() {
    if (m_work->m_panelState == 0 || m_work->m_panelState == 2 || m_work->m_panelState == 3 || m_work->m_panelState == 4 || m_work->m_panelState == 5) {
        return;
    }
    switch (m_work->m_state) {
    case 0:
        controlPicSelect();
        break;
    case 1:
        controlWaitForDialog(0);
        break;
    case 2:
        controlWaitForDialog(0x1E);
        break;
    case 3:
        controlWaitForDialog(0x22);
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
        controlSendReady();
        break;
    case 32:
        if (m_work->m_collection->m_busy == 0) {
            if (m_work->m_collection->m_result != 0) {
                setPanelStateCore(8, 1);
                m_work->m_state = 0x1E;
            } else {
                void* const& wifiMsgData = m_work->m_msgFile2.m_handle.getBuffer();
                void* const& msgData = m_work->m_msgFile3.m_handle.getBuffer();
                Work* work = m_work;
                m_work->m_xchgWnd.reset(muCollectXchgWndTask::create(work->m_collection->lock(), &work->m_xchgRes, msgData,
                    wifiMsgData, &work->m_noticeRes, getScnRoot(), 0x1A));
                m_work->m_state = 0x21;
            }
        }
        break;
    case 33:
        if (m_work->m_xchgWnd->m_stepResult == 0xF) {
            m_work->m_xchgWnd.reset(0);
            m_work->m_collection->unlock();
            setPanelStateCore(8, 1);
            m_work->m_state = 0x1E;
        }
        break;
    case 34:
        controlContribute();
        break;
    case 35:
        controlContributeReady();
        break;
    case 36:
        if (m_work->m_collection->m_busy == 0) {
            if (m_work->m_collection->m_result != 0) {
                setPanelStateCore(9, 1);
                m_work->m_state = 0x22;
            } else if (m_work->m_io == 0) {
                m_work->m_io = m_work->m_collection->lock();
                m_work->m_state = 0x25;
            }
        }
        break;
    case 37:
        if (g_gfHomeMenu->setBan(1, 6)) {
                void* const& wifiMsgData = m_work->m_msgFile2.m_handle.getBuffer();
                void* const& msgData = m_work->m_msgFile3.m_handle.getBuffer();
                Work* work = m_work;
            m_work->m_cntrbWnd.reset(fn_6_A3B4(work->m_io, &work->m_xchgRes, &work->m_nameRes, &work->m_waitRes, msgData,
                wifiMsgData, &work->m_noticeRes, getScnRoot(), 0x1A));
            m_work->m_state = 0x26;
        }
        break;
    case 38:
        if (m_work->m_cntrbWnd->m_state == 0xD) {
            g_gfHomeMenu->setBan(0, 6);
            m_work->m_cntrbWnd.reset(0);
            m_work->m_collection->unlock();
            m_work->m_io = 0;
            setPanelStateCore(9, 1);
            m_work->m_state = 0x22;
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

void muCollectionViewer::controlSendReady() {
    Summary* summary;
    if (!getCurSummary(&summary)) {
        setPanelStateCore(8, 1);
        m_work->m_state = 0x1E;
    } else if (summary != 0) {
        if (summary->m_info.get() == 0) {
            // The text of the notice and how much of the buffer is used.
            struct {
                char m_data[0x200];
                int m_size;
            } notice;
            notice.m_size = 0;
            struct {
                char* m_text;
                u32 m_size;
            } text;
            Message::getPrintIndexData(m_work->m_msgFile2.m_handle.getBuffer(), 0x3A, &text.m_text, &text.m_size);
            int used = notice.m_size;
            u32 size = text.m_size;
            memcpy(notice.m_data + used, text.m_text, size);
            notice.m_size = used + size;
            createNoticeWindow__18muCollectionViewerFv(this, notice.m_data, notice.m_size);
            setPanelStateCore(8, 1);
            m_work->m_state = 2;
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else if (m_work->m_collection->m_busy == 0) {
            m_work->m_collection->read(m_work->m_curMedia, unk_2FC8());
            m_work->m_state = 0x20;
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

void muCollectionViewer::controlContributeReady() {
    Summary* summary;
    if (!getCurSummary(&summary)) {
        setPanelStateCore(9, 1);
        m_work->m_state = 0x22;
    } else if (summary != 0) {
        if (summary->m_info.get() == 0) {
            // The text of the notice and how much of the buffer is used.
            struct {
                char m_data[0x200];
                int m_size;
            } notice;
            notice.m_size = 0;
            struct {
                char* m_text;
                u32 m_size;
            } text;
            Message::getPrintIndexData(m_work->m_msgFile2.m_handle.getBuffer(), 0x3A, &text.m_text, &text.m_size);
            int used = notice.m_size;
            u32 size = text.m_size;
            memcpy(notice.m_data + used, text.m_text, size);
            notice.m_size = used + size;
            createNoticeWindow__18muCollectionViewerFv(this, notice.m_data, notice.m_size);
            setPanelStateCore(9, 1);
            m_work->m_state = 3;
        } else if (m_work->m_collection->m_busy == 0) {
            m_work->m_collection->read(m_work->m_curMedia, unk_2FC8());
            m_work->m_state = 0x24;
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
        u32 repeat = work->m_controller.m_pressed;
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
