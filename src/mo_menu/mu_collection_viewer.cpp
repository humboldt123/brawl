#include <types.h>

#include <mu/mu_collection_viewer.h>
#include <mu/menu.h>
#include <mu/mu_collect_cntrb_wnd.h>
#include <mu/mu_collect_xchg_wnd.h>
#include <mu/mu_notice_wnd.h>
#include <ms/ms_message.h>
#include <nt/nt_etc_global.h>
#include <gm/gm_global.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gf/gf_collection_io.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_shutdown_manager.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>

// The base of the menus that browse through the collection (module sora_menu_collect_viewer).
/// Function names come from the sora_menu_collect_viewer map.

// 0x10 bytes of the game data: two words that tell how the files of each medium are counted
extern int g_gfCollectionIODriveState[4];

// main.dol function that has no name yet: the status of a pad of the controller.
extern "C" gfPadStatus fn_800B9F90(muMenuController* controller, int unk);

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
bool muCollectionViewer::isPanelMotionActive() {
    return m_work->m_objs[1]->m_modelAnim->m_anmObjChrRes->GetUpdateRate() != 0.0f;
}

void muCollectionViewer::openEraseReportWnd() {
    m_work->m_objs[2]->setFrameNode(2.0f);
    addObjCore(m_work->m_unk184[3]);
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

muCollectionViewer::muCollectionViewer(const char* name) : utility::StandardMenu(name, 0xF0, static_cast<Heaps::HeapType>(0xFF)), m_work(NULL) {
    m_unk42_5 = true;
    unk2C_b1 = false;
}

muCollectionViewer::~muCollectionViewer() {
    delete m_work;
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

void muCollectionViewer::loadResource() {
    m_work->m_noticeRes.request("/menu/cmnwindow/wifi_notice_wnd.brres", Heaps::MenuResource, 0);
    m_work->m_xchgRes.request("/menu/collection/collect_xchg.brres", Heaps::MenuResource, 0);
    m_work->m_nameRes.request("menu/common/name_entry.brres", Heaps::MenuResource, 0);
    m_work->m_msgFile2.request("menu/msg/wifi_common.msbin", Heaps::MenuResource, 0);
    m_work->m_msgFile3.request("/menu/msg/collect_xchg_cntrb.msbin", Heaps::MenuResource, 0);
    muMenu::loadMenuSound();
}

bool muCollectionViewer::checkLoadFinish() const {
    return getScnRoot() != 0;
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

void muCollectionViewer::createModelCore(const char* name) {
    Unk1260Str file;
    {
        Unk1260Str base("Men");
        file = base + name;
    }
    muCollectionName prefix(file.m_str);
    Unk1BCC entries[13] = {
        {prefix + "Bg_TopN", 0, 0, 0x10},
        {prefix + "Panel_TopN", 1, 1, 0x11},
        {prefix + "Erase_TopN", 2, 2, 0x18},
        {prefix + "Sdw_TopN", 3, 3, 0x16},
        {prefix + "Wii_TopN", 4, 4, 0x16},
        {prefix + "Notice_TopN", 5, 5, 0x15},
        {prefix + "Notice_TopN", 6, 6, 0x15},
        {prefix + "Notice_TopN", 7, 7, 0x15},
        {prefix + "Notice_TopN", 8, 8, 0x15},
        {prefix + "Notice_TopN", 9, 12, 0x17},
        {prefix + "Photo0_TopN", 12, 19, 0x12},
        {prefix + "Photo1_TopN", 20, 22, 0x12},
        {prefix + "Cursor_TopN", 23, 23, 0x14},
    };
    Unk1BCC wait = {"InfCmnWait_TopN", 22, 22, 0x19};
    // the index in m_unk184, the object and the number of children
    u8 expand[4][3] = {{0, 1, 30}, {1, 3, 3}, {2, 4, 3}, {3, 2, 1}};
    static const int sNumEntries = sizeof(entries) / sizeof(entries[0]);
    static const int sNumWait = 1;
    static const int sNumExpand = sizeof(expand) / sizeof(expand[0]);
    createObjResFile(entries, sNumEntries, &m_work->m_brres);
    createObjResFile(&wait, sNumWait, &m_work->m_waitRes);
    int i;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    const u8* p;
    for (i = 0, p = expand[0]; i < sNumExpand; i++, p += 3) {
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

void muCollectionViewer::initProc(int kind) {
    createMuCollection(kind);
    startAnim();
    initMsg(1);
    for (int i = 0; i < 2; i++) {
        m_work->m_drives[i] = m_work->m_collection->m_drives[i];
    }
    addObjCore(m_work->m_objs[0]->m_sceneModel);
    m_work->m_curMedia = 0;
    changeMedia(m_work->m_curMedia, 0);
    m_work->m_collection->scanAll(1, 0);
    m_work->m_exitRequest = 2;
    int button;
    switch (m_work->m_collection->m_fileType) {
    case 1:
        button = 1;
        break;
    case 2:
        button = 2;
        break;
    case 3:
        button = 4;
        break;
    }
    nteGlobal::updateButtonCondition();
    m_work->m_flag1C74 = nteGlobal::isEnableButton(button);
}

void muCollectionViewer::createObjResFile(const Unk1BCC* entries, int count, nw4r::g3d::ResFile* resFile) {
    int num;
    int i;
    int j;
    const Unk1BCC* entry = entries;
    MuObject* object;
    for (i = 0; i < count; i++, entry++) {
        num = 1;
        if (entry->m_first < entry->m_last) {
            num = entry->m_last - entry->m_first;
        }
        for (j = 0; j < num; j++) {
            object = MuObject::create(resFile, entry->m_name.m_str, entry->m_priority, NULL, Heaps::MenuInstance);
            m_work->m_objs[entry->m_first + j] = object;
            char anim[0x40];
            strcpy(anim, entry->m_name.m_str);
            strcat(anim, "__0");
            object->changeAnimN(anim);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

void muCollectionViewer::createExpMdl(const u8* table, int count) {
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

void muCollectionViewer::startAnim() {
    m_work->m_objs[3]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_work->m_objs[4]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    for (int i = 12; i < 19; i++) {
        m_work->m_objs[i]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    }
    unk_1D58_0(m_work->m_objs[22]);
    m_work->m_objs[23]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_work->m_objs[20]->setFrameNode(1.0f);
}

void muCollectionViewer::initMsg(u32 num) {
    m_work->m_msg = MuMsg::create(num, Heaps::MenuInstance, Heaps::MenuResource);
    m_work->m_msg->allocMsgBuf(0x100, 0x16);
    m_work->m_msg->setMsgData(m_work->m_msgFile0.m_handle.getBuffer());

    MuObject* panel = m_work->m_objs[1];
    m_work->m_msg->attachScnMdlSimple(0, panel->m_sceneModel, 0, 0.0625f);
    m_work->m_msg->setFontColor(0, 0xED, 0xED, 0xED, 0xFF);
    m_work->m_msg->attachScnMdlSimple(1, panel->m_sceneModel, 1, 0.0625f);
    m_work->m_msg->setFontColor(1, 0, 0, 0, 0xFF);
    m_work->m_msg->attachScnMdlSimple(2, panel->m_sceneModel, 0xA, 0.0625f);
    m_work->m_msg->setFontColor(2, 0xFF, 0xFF, 0xFF, 0xFF);
    MuObject* erase;
    for (int i = 0; i < 7; i++) {
        u32 id = i + 3;
        m_work->m_msg->attachScnMdlSimple(id, panel->m_sceneModel, i + 2, 0.0625f);
        m_work->m_msg->setFontColor(id, 0xB7, 0xB7, 0xB7, 0xFF);
        m_work->m_msg->setEdgeEnable(id, true);
        m_work->m_msg->setEdge(id, 0x20, 0x20, 0x20, 3.0f);
    }
    m_work->m_msg->attachScnMdlSimple(0xB, panel->m_sceneModel, 9, 0.0625f);
    m_work->m_msg->setFontColor(0xB, 0x4D, 0x4D, 0x4D, 0xFF);

    erase = m_work->m_objs[2];
    m_work->m_msg->attachScnMdlSimple(0xC, erase->m_sceneModel, 0, 0.0625f);
    m_work->m_msg->setFontColor(0xC, 0x4F, 0x1E, 0x20, 0xFF);
    m_work->m_msg->attachScnMdlSimple(0xD, erase->m_sceneModel, 1, 0.0625f);
    m_work->m_msg->attachScnMdlSimple(0xE, erase->m_sceneModel, 2, 0.0625f);
    m_work->m_msg->attachScnMdlSimple(0xF, erase->m_sceneModel, 3, 0.0625f);
    m_work->m_msg->setFontColor(0xF, 0x4F, 0x1E, 0x20, 0xFF);

    m_work->m_msg->attachScnMdlSimple(0x10, m_work->m_objs[6]->m_sceneModel, 0, 0.0625f);
    m_work->m_msg->setFontColor(0x10, 0, 0, 0, 0xFF);
}

static inline void unk_21BC_0(nw4r::g3d::ScnMdlExpand* panel, MuObject* object) {
    panel->PushBack(object->m_sceneModel, "pos03");
    object->setFrameVisible(5.0f);
}

void muCollectionViewer::expandPic(int index, int media) {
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
        changePicAnim(index, media);
    }
}

// HYPOTHESIS: the frames of a panel with a picture, by the first byte of the jpeg data.
enum Unk2528Frame { Unk2528Frame_1 = 1, Unk2528Frame_2 = 2 };

void muCollectionViewer::changePicAnim(int index, int media) {
    MuObject* object;
    u32 numPanel = getNumPanel(media);
    int panel = index - 3;
    int i = 0;
    if (panel < 0) {
        i = -panel;
        panel = 0;
    }
    for (; i < 7 && (u32)panel < numPanel; i++, panel++) {
        object = (0, m_work->m_objs[i + 12]); // MATCH-ONLY: the comma expression only fixes the register order.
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
    setPicCursorArrowByCurPos(cur, getNumPanel(m_work->m_curMedia));
    dispPreview();
    updateNotice(media);
}

void muCollectionViewer::dispPreview() {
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

void muCollectionViewer::createMuCollection(int kind) {
    void* msgData;
    // The message file is read before the two resource files are copied.
    m_work->m_collection = new (Heaps::MenuInstance)
        muCollection(kind, m_work->m_waitRes, (msgData = m_work->m_msgFile2.m_handle.getBuffer(), m_work->m_noticeRes),
                     msgData, getScnRoot(), 0x1A, Heaps::MenuInstance, Heaps::MenuResource, 0, 0xF0);
}

int muCollectionViewer::getCurFreeBlock() {
    Work* work = m_work;
    int* table = g_gfCollectionIODriveState;
    if (work->m_curMedia == 0) {
        return table[3];
    }
    return table[2];
}

muCollectionFileName muCollectionViewer::getCurrentFileHandle() {
    return static_cast<int>(getCurFileID()) < 0 ? muCollectionFileName("lost") : getFileHandle(getCurFileID());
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

void muCollectionViewer::initDisp() {
    addObjCore(m_work->m_objs[23]->m_sceneModel);
    addObjCore(m_work->m_unk184[0]);
}

void muCollectionViewer::setPicCursorArrowByCurPos(int cur, int count) {
    int left = cur > 0;
    int right;
    if (count != 0) {
        right = (u32)(count - 1) > (u32)cur;
    } else {
        right = 0;
    }
    setPicCursorArrow(left, right);
}

void muCollectionViewer::setPicCursorArrow(int left, int right) {
    int flags = 0;
    if (left) {
        flags |= 1;
    }
    if (right) {
        flags |= 2;
    }
    m_work->m_objs[23]->setFrameTex((float)flags);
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

static inline void unk_4A8C_0(nw4r::g3d::ScnGroup* group) {
    while (!group->Empty()) {
        group->PopBack();
    }
}

void muCollectionViewer::changeMedia(int media, int flag) {
    nw4r::g3d::ScnMdlExpand* panel;
    const muCollection::FileInfo* src = &m_work->m_collection->m_drives[media];
    MediaData* dest = &m_work->m_drives[media];
    dest->m_isExist = src->unk0;
    dest->m_numPic = src->m_count;
    dest->m_names.reset(src->copyFileName(Heaps::MenuResource));
    dest->m_state = src->m_state;
    m_work->m_numFiles = 0;
    panel = m_work->m_unk184[0];
    while (!panel->Empty()) {
        panel->PopBack();
    }
    if (flag) {
        setPanelStateCore(2, 1);
        m_work->m_msg->printf(0, "");
        m_work->m_msg->printf(2, "");
        erasePreviewCore();
    }
    if (!flag) {
        changeMediaIcon(media);
        expandPic(m_work->m_numFiles, media);
    }
}

void muCollectionViewer::changeMediaIcon(int flag) {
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

void muCollectionViewer::panelMain() {
    switch (m_work->m_panelState) {
    case 0:
        if (!isPanelMotionActive()) {
            setPanelStateCore(1, 1);
        }
        break;
    case 3:
        if (!isPanelMotionActive()) {
            expandPic(unk_1B40(), m_work->m_curMedia);
            setPanelStateCore(1, 1);
        }
        break;
    case 4:
    case 5:
        if (!isPanelMotionActive()) {
            expandPic(unk_1B40(), m_work->m_curMedia);
            setPanelStateCore(1, m_work->m_state == 0);
        }
        break;
    case 2:
        if (!isPanelMotionActive()) {
            changeMediaIcon(m_work->m_curMedia);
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
        if (m_work->m_reading == "") {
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
                                changePicAnim(m_work->m_numFiles, m_work->m_curMedia);
                            } else {
                                return;
                            }
                        }
                        if (!(*map)[next].m_isLoaded) {
                            muCollectionFileName file;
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
            changePicAnim(m_work->m_numFiles, m_work->m_curMedia);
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
            changeMediaIcon(m_work->m_curMedia);
            expandPic(m_work->m_numFiles, m_work->m_curMedia);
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
    panelMain();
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
    static const int sWaitFrame = 0x30;
    if (m_work->m_waitCount < sWaitFrame) {
        m_work->m_waitCount++;
        if (m_work->m_waitCount == sWaitFrame) {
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
        initDisp();
        setPanelStateCore(0, 1);
        m_work->m_msg->printf(0, "");
        m_work->m_msg->printf(2, "");
        erasePreviewCore();
        changeMediaIcon(m_work->m_curMedia);
        expandPic(unk_1B40(), m_work->m_curMedia);
        int cur = unk_1B40();
        setPicCursorArrowByCurPos(cur, getNumPanel(m_work->m_curMedia));
        m_work->m_exitRequest = 0;
        removeObjCore(m_work->m_objs[22]->m_sceneModel);
    }
}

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

void muCollectionViewer::createNoticeWindow(const char* text, int size) {
    m_work->m_wnd.reset(fn_800BF048(0, text, size, &m_work->m_noticeRes, getScnRoot(), 0x1A, 0, 0x2A, 0x2B, 0, 0, 0xF0));
    m_work->m_state = 1;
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
        controlMedia();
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

// By the state of the panels: whether the texts and the preview of the current file are cleared when it starts.
static const u8 sUnk5B0[11] = {1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0};

void muCollectionViewer::controlPicSelect() {
    if (m_input & 4) {
        cancelAndExit();
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    } else if (m_input & 2) {
        if (getNumPanel(m_work->m_curMedia)) {
            onDecided(muMenuController::getAButtonPushedControllerID());
        }
    } else if (m_work->m_controller.m_pressed & 8) {
        slidePicCore(1, 5);
    } else if (m_work->m_controller.m_pressed & 4) {
        m_work->m_state = m_work->m_unk1C00;
        int state;
        switch (m_work->m_unk1C00) {
        case 7:
            state = 6;
            break;
        case 8:
            state = 7;
            break;
        case 30:
            state = 8;
            break;
        case 34:
            state = 9;
            break;
        }
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        setPanelStateCore(state, 1);
        if (sUnk5B0[state]) {
            m_work->m_msg->printf(0, "");
            m_work->m_msg->printf(2, "");
            erasePreviewCore();
        }
    } else {
        slidePic(1, 5);
    }
}

int muCollectionViewer::slidePic(int unk, int page) {
    int step = 0;
    if (unk) {
        if (m_work->m_controller.m_trigger & 1) {
            step = -1;
        } else if (m_work->m_controller.m_trigger & 2) {
            step = 1;
        }
    }
    if (step == 0) {
        if (m_input & 0x80) {
            step = -page;
        } else if (m_input & 0x100) {
            step = page;
        } else if (m_input & 0x20) {
            step = -1;
        } else if (m_input & 0x40) {
            step = 1;
        } else {
            return 0;
        }
    }
    slidePicCore(unk, step);
    return step;
}

void muCollectionViewer::slidePicCore(int unk, int step) {
    int media = m_work->m_curMedia;
    u32 num = getNumPanel(media);
    if (num > 1 && step != 0) {
        int cur = m_work->m_numFiles;
        int next;
        if (m_work->m_panelState != 1) {
            expandPic(cur, media);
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
        m_work->m_numFiles = next;
        if (!wrapped) {
            setPanelStateCore(step < 0 ? PanelState_SlidePrev : PanelState_SlideNext, unk);
            if (sUnk5B0[step < 0 ? PanelState_SlidePrev : PanelState_SlideNext]) {
                m_work->m_msg->printf(0, "");
                m_work->m_msg->printf(2, "");
                erasePreviewCore();
            }
        } else {
            expandPic(next, media);
        }
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        setPicCursorArrowByCurPos(next, num);
    }
}

void muCollectionViewer::controlLoadStart() {
    if (m_work->m_collection->m_busy == 0) {
        m_work->m_collection->read(m_work->m_curMedia, getCurrentFileHandle());
        m_work->m_state = 5;
    }
}

void muCollectionViewer::controlLoading() {
    if (m_work->m_collection->m_busy == 0) {
        if (m_work->m_collection->m_result == 0) {
            {
                muRecorder::Data data = m_work->m_collection->getData();
                muRecorder::Data* dest = &m_work->m_unk1CF0;
                void* loaded = data.unk0;
                data.unk0 = 0;
                dest->reset(loaded);
            }
            m_work->m_unk1CF4 = m_work->m_collection->m_loadSize;
            m_work->m_state = 6;
        } else {
            onLoadFailed();
            m_work->m_state = 0;
        }
    }
}

inline muRecorder::Data muCollection::getData() {
    muRecorder::Data data;
    void* loaded = m_loadData.unk0;
    m_loadData.unk0 = 0;
    data.reset(loaded);
    return data;
}

void muCollectionViewer::controlErase() {
    if (m_input & 2) {
        if (m_work->m_unk1C04.m_on) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            return;
        }
        m_work->m_eraseSelect = 0;
        openEraseConfirmWnd(m_work->m_eraseSelect);
        m_work->m_state = 9;
        removeObjCore(m_work->m_objs[23]->m_sceneModel);
    } else if ((m_work->m_controller.m_pressed & 8) || (m_input & 4)) {
        m_work->m_unk1C00 = m_work->m_state;
        m_work->m_state = 0;
        setPanelStateCore(1, 1);
        g_sndSystem->playSE(static_cast<SndID>((m_input & 4) ? 2 : 0), -1, 0, 0, -1);
    } else if (m_work->m_controller.m_pressed & 2) {
        m_work->m_state = 8;
        setPanelStateCore(7, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        slidePic(0, 5);
    }
}

void muCollectionViewer::openEraseConfirmWnd(int selected) {
    addObjCore(m_work->m_unk184[3]);
    closeWaitWnd();
    m_work->m_msg->printIndex(0xC, 0, NULL);
    dispEraseConfirmWndYesNo(selected);
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

void muCollectionViewer::closeEraseConfirmWnd() {
    m_work->m_msg->printf(0xC, "");
    m_work->m_msg->printf(0xD, "");
    m_work->m_msg->printf(0xE, "");
    removeObjCore(m_work->m_unk184[3]);
}

// The colors of the two answers: the one that is not selected and the one that is.
void muCollectionViewer::dispEraseConfirmWndYesNo(int selected) {
    static const u8 colors[2][3] = {{0, 0, 0}, {0x6B, 0x6B, 0x6B}};
    m_work->m_objs[2]->setFrameNode(selected ? 1.0f : 0.0f);
    int yes, no;
    if (selected) {
        yes = 0;
        no = 1;
    } else {
        yes = 1;
        no = 0;
    }
    m_work->m_msg->setFontColor(0xD, colors[yes][0], colors[yes][1], colors[yes][2], 0xFF);
    m_work->m_msg->printIndex(0xD, 1, NULL);
    m_work->m_msg->setFontColor(0xE, colors[no][0], colors[no][1], colors[no][2], 0xFF);
    m_work->m_msg->printIndex(0xE, 2, NULL);
}

void muCollectionViewer::setEraseReportWndMsg(int index) {
    m_work->m_msg->printIndex(0xF, index, m_work->m_msgFile1.m_handle.getBuffer());
}

void muCollectionViewer::closeEraseReportWnd() {
    m_work->m_msg->printf(0xF, "");
    removeObjCore(m_work->m_unk184[3]);
    g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
}

void muCollectionViewer::controlEraseConfirm() {
    Work* work = m_work;
    u8 select = work->m_eraseSelect;
    if ((select == 0 && (m_input & 2)) || (m_input & 4) || work->m_cancelErase) {
        closeEraseConfirmWnd();
        m_work->m_state = 7;
        addObjCore(m_work->m_objs[23]->m_sceneModel);
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    } else if (select != 0 && (m_input & 2)) {
        openWaitWnd();
        closeEraseConfirmWnd();
        openEraseReportWnd();
        setEraseReportWndMsg(m_work->m_curMedia == 0 ? ReportMsg_EraseConsole : ReportMsg_EraseCard);
        m_work->m_state = 0x12;
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        u32 repeat = work->m_controller.m_pressed;
        if (repeat & 2) {
            if (select != 0) {
                work->m_eraseSelect = 0;
                dispEraseConfirmWndYesNo(m_work->m_eraseSelect);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        } else if (repeat & 1) {
            if (select == 0) {
                work->m_eraseSelect = 1;
                dispEraseConfirmWndYesNo(m_work->m_eraseSelect);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        }
    }
}

void muCollectionViewer::openWaitWnd() {
    MuObject* obj = m_work->m_objs[22];
    m_work->m_unk184[3]->PushBack(obj->m_sceneModel, (u32)0);
    obj->setFrameNode(0.0f);
    obj->setFrameTexSrt(0.0f);
    Vec3f trans(0.0f, 7.0f, 0.0f);
    obj->setTrans(&trans);
}

void muCollectionViewer::closeWaitWnd() {
    m_work->m_objs[22]->m_scnMdl->DetachFromParent();
}

void muCollectionViewer::controlEraseReady() {
    if (g_gfHomeMenu->setBan(1, 5) && m_work->m_collection->m_busy == 0) {
        g_gfShutdownManager.unkD = false;
        m_work->m_state = 0x13;
        m_work->m_collection->erase(m_work->m_curMedia, getCurrentFileHandle());
        m_work->m_exitRequest = 3;
    }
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
            setEraseReportWndMsg(6);
            m_work->m_waitCount = 0;
            m_work->m_state = 0x14;
        }
    }
}

void muCollectionViewer::controlEraseReport() {
    if (++m_work->m_waitCount < 120) {
        int isPushed;
        if (fn_800B9F90(&m_controller, 0).m_buttonsCurrentFrame.bits != 0 || m_work->m_controller.m_held != 0) {
            isPushed = 1;
        } else {
            isPushed = 0;
        }
        if (!isPushed) {
            return;
        }
    }
    endErase();
}

void muCollectionViewer::endErase() {
    closeEraseReportWnd();
    m_work->m_state = 7;
    addObjCore(m_work->m_objs[23]->m_sceneModel);
}

void muCollectionViewer::controlMedia() {
    if (m_input & 2) {
        Work* work = m_work;
        if (work->m_unk1C14.m_on) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            int other = m_work->m_curMedia == 0;
            if (other == 1) {
                if (m_work->m_drives[1].m_state == 3) {
                    MuMsg* msg;
                    void* data = m_work->m_msgFile2.m_handle.getBuffer();
                    Work* mark = m_work;
                    msg = mark->m_msg;
                    mark->m_unk1C14.m_object->setFrameVisible(2.0f);
                    mark->m_unk1C14.m_count = 120;
                    mark->m_unk1C14.m_msg = msg;
                    mark->m_unk1C14.m_msgIndex = 16;
                    msg->printIndex(16, 0x51, data);
                } else {
                    Work* work;
                    MuMsg* msg;
                    void* data = m_work->m_msgFile1.m_handle.getBuffer();
                    work = m_work;
                    msg = work->m_msg;
                    work->m_unk1C14.m_object->setFrameVisible(2.0f);
                    work->m_unk1C14.m_count = 120;
                    work->m_unk1C14.m_msg = msg;
                    work->m_unk1C14.m_msgIndex = 16;
                    msg->printIndex(16, 7, data);
                }
            }
        } else {
            Unk1C04* mark = &work->m_unk1C14;
            if (mark->m_msg != NULL) {
                mark->m_count = 0;
                mark->m_object->setFrameVisible(0.0f);
                mark->m_msg->printf(mark->m_msgIndex, "");
                mark->m_msg = NULL;
                if (!mark->m_on) {
                    mark->m_object->m_sceneModel->DetachFromParent();
                }
            }
            openMediaMenu(1, m_work->m_curMedia);
            m_work->m_state = 10;
            removeObjCore(m_work->m_objs[23]->m_sceneModel);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
    } else if ((m_work->m_controller.m_pressed & 8) || (m_input & 4)) {
        m_work->m_unk1C00 = m_work->m_state;
        m_work->m_state = 0;
        setPanelStateCore(1, 1);
        g_sndSystem->playSE(static_cast<SndID>((m_input & 4) ? 2 : 0), -1, 0, 0, -1);
    } else if (m_work->m_controller.m_pressed & 1) {
        m_work->m_state = 7;
        setPanelStateCore(6, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else if (m_work->m_controller.m_pressed & 2) {
        m_work->m_state = 30;
        setPanelStateCore(8, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        slidePic(0, 5);
    }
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

void muCollectionViewer::dispMediaMenuSelect(int selected) {
    float frame = (float)selected;
    m_work->m_objs[3]->setFrameNode(frame);
    m_work->m_objs[4]->setFrameNode(frame);
}

void muCollectionViewer::controlMediaMenu() {
    if (m_input & 4) {
        openMediaMenu(0, m_work->m_curMedia);
        m_work->m_state = 8;
        addObjCore(m_work->m_objs[23]->m_sceneModel);
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    } else if (m_input & 2) {
        switch (m_work->m_unk1C78) {
        case 1:
            if (m_work->m_unk1C24.m_on) {
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                beginCopy(1);
            }
            break;
        case 2:
            if (m_work->m_unk1C34.m_on) {
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                beginCopy(0);
            }
            break;
        case 0:
            if (m_work->m_unk1C44.m_on) {
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                m_work->m_state = 17;
                m_work->m_exitRequest = 5;
            }
            break;
        }
    } else {
        u32 repeat = m_work->m_controller.m_trigger;
        if (repeat & 2) {
            if (m_work->m_unk1C78 < 2) {
                m_work->m_unk1C78++;
                dispMediaMenuSelect(m_work->m_unk1C78);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        } else if (repeat & 1) {
            if (m_work->m_unk1C78 > 0) {
                m_work->m_unk1C78--;
                dispMediaMenuSelect(m_work->m_unk1C78);
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
        } else {
            slidePic(0, 5);
        }
    }
}

void muCollectionViewer::beginCopy(int flag) {
    openWaitWnd();
    openEraseReportWnd();
    setEraseReportWndMsg(flag != 0 ? ReportMsg_Copy : ReportMsg_Move);
    int state = 0xE;
    if (flag != 0) {
        state = 0xB;
    }
    m_work->m_state = state;
}

void muCollectionViewer::endCopy() {
    closeEraseReportWnd();
    m_work->m_state = 10;
}

void muCollectionViewer::controlCopyReady(int flag) {
    if (g_gfHomeMenu->setBan(1, 5) && m_work->m_collection->m_busy == 0) {
        g_gfShutdownManager.unkD = false;
        if (flag) {
            m_work->m_collection->copy(m_work->m_curMedia, getCurrentFileHandle());
            m_work->m_state = 12;
        } else {
            m_work->m_collection->move(m_work->m_curMedia, getCurrentFileHandle());
            m_work->m_state = 15;
        }
        m_work->m_exitRequest = 4;
    }
}

void muCollectionViewer::controlCopying(int flag) {
    if (m_work->m_collection->m_busy == 0) {
        g_gfHomeMenu->setBan(0, 5);
        g_gfShutdownManager.unkD = true;
        if (m_work->m_collection->m_result != 0) {
            endCopy();
        } else {
            closeWaitWnd();
            setEraseReportWndMsg(flag ? 1 : 3);
            m_work->m_waitCount = 0;
            m_work->m_state = flag ? 0xD : 0x10;
            g_sndSystem->playSE(static_cast<SndID>(0x27), -1, 0, 0, -1);
        }
    }
}

void muCollectionViewer::controlCopyReport() {
    if (++m_work->m_waitCount < 120) {
        int isPushed;
        if (fn_800B9F90(&m_controller, 0).m_buttonsCurrentFrame.bits != 0 || m_work->m_controller.m_held != 0) {
            isPushed = 1;
        } else {
            isPushed = 0;
        }
        if (!isPushed) {
            return;
        }
    }
    endCopy();
}

void muCollectionViewer::controlMediaCheck() {
    int other = m_work->m_curMedia == 0;
    muCollection::FileInfo* drive = &m_work->m_collection->m_drives[other];
    bool isEnable = false;
    if (getNumPanel(other) != 0 && drive->unk0) {
        isEnable = true;
    }
    if (isEnable) {
        if (m_work->m_collection->m_busy == 0) {
            m_work->m_summaries.clear();
            changeMedia(other, 1);
            openMediaMenu(0, m_work->m_curMedia);
            m_work->m_curMedia = other;
            m_work->m_state = 0;
            addObjCore(m_work->m_objs[23]->m_sceneModel);
        }
    } else {
        m_work->m_state = 10;
    }
}

void muCollectionViewer::controlSend() {
    if (m_input & 2) {
        if (m_work->m_unk1C54.m_on) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else {
            m_work->m_state = 0x1F;
            setPanelStateCore(10, 1);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
    } else if ((m_work->m_controller.m_pressed & 8) || (m_input & 4)) {
        m_work->m_unk1C00 = m_work->m_state;
        m_work->m_state = 0;
        setPanelStateCore(1, 1);
        g_sndSystem->playSE(static_cast<SndID>((m_input & 4) ? 2 : 0), -1, 0, 0, -1);
    } else if (m_work->m_controller.m_pressed & 1) {
        m_work->m_state = 8;
        setPanelStateCore(7, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else if (m_work->m_flag1C74 && (m_work->m_controller.m_pressed & 2)) {
        m_work->m_state = 0x22;
        setPanelStateCore(9, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        slidePic(0, 5);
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
            createNoticeWindow(notice.m_data, notice.m_size);
            setPanelStateCore(8, 1);
            m_work->m_state = 2;
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else if (m_work->m_collection->m_busy == 0) {
            m_work->m_collection->read(m_work->m_curMedia, getCurrentFileHandle());
            m_work->m_state = 0x20;
        }
    }
}

void muCollectionViewer::controlContribute() {
    if (m_input & 2) {
        if (m_work->m_unk1C64.m_on) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else {
            m_work->m_state = 0x23;
            setPanelStateCore(10, 1);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
    } else if ((m_work->m_controller.m_pressed & 8) || (m_input & 4)) {
        m_work->m_unk1C00 = m_work->m_state;
        m_work->m_state = 0;
        setPanelStateCore(1, 1);
        g_sndSystem->playSE(static_cast<SndID>((m_input & 4) ? 2 : 0), -1, 0, 0, -1);
    } else if (m_work->m_controller.m_pressed & 1) {
        m_work->m_state = 30;
        setPanelStateCore(8, 1);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else {
        slidePic(0, 5);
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
            createNoticeWindow(notice.m_data, notice.m_size);
            setPanelStateCore(9, 1);
            m_work->m_state = 3;
        } else if (m_work->m_collection->m_busy == 0) {
            m_work->m_collection->read(m_work->m_curMedia, getCurrentFileHandle());
            m_work->m_state = 0x24;
        }
    }
}
