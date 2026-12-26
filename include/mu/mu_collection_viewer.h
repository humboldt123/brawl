#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <memory.h>
#include <mu/mu_msg.h>
#include <mu/mu_collection.h>
#include <mu/mu_object.h>
#ifdef MU_COLLECTION_VIEWER_UNIT_DECLS
#include <mu/mu_collect_cntrb_wnd.h>
#include <mu/mu_collect_xchg_wnd.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_recorder.h>
#endif
#include <stdio.h>
#include <string.h>
#include <types.h>

namespace nw4r { namespace g3d { class ScnMdlExpand; } }

class muNoticeWndTask;

#ifdef MU_COLLECTION_VIEWER_UNIT_DECLS
namespace utility {

// A hash table of N values with the names of files as keys (open addressing; N is a prime number and there is one entry
// more than that). HYPOTHESIS: the map gives the name (utility::HashMap<muCollectionViewer...>, 42 characters: that fits
// HashMap<Q218muCollectionViewer7Summary,61>); the names of the members are placeholders except operator[].
template <class T, int N>
class HashMap {
public:
    typedef muCollection::FileHandle Key;

    class Iterator;
    struct Entry {
        muCollection::FileHandle m_name;    // 0x00
        u32 m_hash;                         // 0x44 (N: the entry is not used)
        u8 m_value[sizeof(T) + 8];          // 0x48 the value is at the next multiple of 8

        Entry() : m_hash(N) { }
        void clear() {
            m_name.m_name[0] = 0;
            strcat(m_name.m_name, "");
            Iterator(this, this)->~T();
        }
    };

    class Iterator {
    public:
        Entry* m_end;
        Entry* m_entry;

        Iterator(Entry* end, Entry* entry) : m_end(end), m_entry(entry) { }
        bool operator==(const Iterator& other) const { return m_entry == other.m_entry; }
        bool operator!=(const Iterator& other) const { return m_entry != other.m_entry; }
        T* operator->() const { return (T*)(((u32)m_entry->m_value + 7) & ~7); }
        Iterator& operator++() {
            do {
                m_entry++;
            } while (m_entry != m_end && !(m_entry->m_hash < N && m_entry->m_name != ""));
            return *this;
        }
    };

    Entry m_entries[N + 1];                 // 0x0000
    u32 m_num;                              // 0x1930

    HashMap() : m_num(0) { }
    ~HashMap() { clear(); }

    Iterator end() { return Iterator(&m_entries[N + 1], &m_entries[N + 1]); }
    Iterator begin() {
        Iterator it(&m_entries[N + 1], &m_entries[0]);
        ++it;
        return it;
    }
    Iterator find(const char* name, u32& hash);
    Iterator find(const char* name) {
        u32 hash;
        return find(name, hash);
    }
    T& operator[](const Key& name);
    void erase(Iterator it) {
        m_num--;
        it.m_entry->clear();
    }
    void clear();
};

template <class T, int N>
typename HashMap<T, N>::Iterator HashMap<T, N>::find(const char* name, u32& hash) {
    u32 value = 0;
    for (const char* c = name; *c != 0; c++) {
        value = *c + value * 0x89;
    }
    hash = value % N;
    for (u32 i = 0; i < N + 1; i++) {
        Entry* entry = &m_entries[(hash + i) % (N + 1)];
        if (entry->m_hash == N && entry->m_name == "") {
            break;
        }
        if (entry->m_hash == hash && entry->m_name == name) {
            return Iterator(&m_entries[N + 1], entry);
        }
    }
    return end();
}

template <class T, int N>
void HashMap<T, N>::clear() {
    for (u32 i = 0; i < N + 1; i++) {
        if (m_entries[i].m_name != "") {
            m_entries[i].clear();
            m_entries[i].m_hash = N;
        }
    }
    m_num = 0;
}

}
#else
namespace utility {

// The same table for the menus that derive from the viewer: they only look a summary up.
template <class T, int N>
class HashMap {
public:
    T& operator[](const muCollection::FileHandle& name);

    u8 m_unk0000[(N + 1) * 0x68];
    u32 m_num;                              // 0x1930
};

}
#endif

// The scenes that show the collection viewers (module sora_scene; only what the menus need is declared).
// HYPOTHESIS: the names follow how the menus use the fields.
struct muCollectionSceneHolder {
    u8 m_unk00[0x48];
    void* m_scnRoot;                // 0x48 the scene root that the models of the menu are added to
    u8 m_unk4C[0x1A4 - 0x4C];
    u8 m_hasScnRoot;                // 0x1A4
};

struct scCollectionScene {
    u8 m_unk000[0x35C];
    muCollectionSceneHolder** m_holder; // 0x35C
};

// A text for the message window: the data and how much of it is used.
struct muCollectionMsgBuf {
    u8 m_data[0x80];
    int m_size;                     // 0x80

    void append(const char* text, u32 size) {
        int used = m_size;
        memcpy(m_data + used, text, size);
        m_size = used + size;
    }
};

// A name of a model or of an animation: it is built by copying and adding to it.
// HYPOTHESIS: the copies follow from the way the compiler copies a 0x41 byte structure around.
struct muCollectionName {
    char m_str[0x41];

    muCollectionName() { }
    muCollectionName(const char* str) { init(str); }
    void init(const char* str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
    bool operator==(const char* str) const { return strcmp(m_str, str) == 0; }
    void addNumber(int number) { sprintf(m_str + strlen(m_str), "%d", number); }
    void addSeparator() { strcat(m_str, "__"); }
    muCollectionName operator+(const char* str) const {
        muCollectionName result = *this;
        strcat(result.m_str, str);
        return result;
    }
};

// The name of a file of the collection, as the collection hands it out.
// HYPOTHESIS: the size follows from how the name is copied around.
// It is muCollection::FileHandle (the constructor that picks the index-th name is fn_800C3538 of main.dol).
typedef muCollection::FileHandle muCollectionFileName;

// The base of the menus that browse through the pictures of the collection (module sora_menu_collect_viewer). HYPOTHESIS:
// only what the snapshot menu needs is declared; the names of the virtual functions come from the map of that module and
// the unnamed ones keep the offset of their function there.
class muCollectionViewer : public utility::StandardMenu {
public:
    // The files that the menu loads: the first four words of one of them are not known.
    struct MsgFile {
        u8 m_unk00[0x10];
        gfFileIOHandle m_handle;    // 0x10
        u8 m_unk14[4];
    };

    // One medium (the console or the card) that the pictures are on.
    struct Media {
        int m_numPic;               // 0x00
        const char* m_names;        // 0x04 the names of the files, one after the other
        int m_unk08;
        int m_unk0C;
    };

    // The names of the animations of a panel (11 for the left panel and 11 for the right one) and for each state of the
    // panel the one to play. HYPOTHESIS: the sizes follow from how the snapshot menu uses the table.
    struct PanelMotionTable {
        MuAnimNameData m_anim[2][11]; // [panel][animation]
        u8 m_index[12];             // 0x1B8

        PanelMotionTable(const char* nameLeft, const char* nameRight);
    };

    // A mark on a panel: it is attached to the panel while it is on, and for some frames after that.
    // HYPOTHESIS: the names are placeholders (0x1C04 is the offset in Work).
    struct Unk1C04 {
        u8 m_on : 1;                                // 0x0
        s32 m_count : 16;                           // the frames that are left
        MuObject* m_object;                         // 0x4
        MuMsg* m_msg;                               // 0x8 the text to clear when the frames are over
        u32 m_msgIndex;                             // 0xC

#ifdef MU_COLLECTION_VIEWER_UNIT_DECLS
        Unk1C04() : m_on(true), m_count(0), m_object(0), m_msg(0), m_msgIndex(0) { }
#endif
        void unk_update() {
            if (m_count > 0) {
                m_count--;
                if (m_count <= 0 && m_msg != 0) {
                    m_count = 0;
                    m_object->setFrameVisible(0.0f);
                    m_msg->printf(m_msgIndex, "");
                    m_msg = 0;
                    if (!m_on) {
                        m_object->m_sceneModel->DetachFromParent();
                    }
                }
            }
        }
    };

#ifdef MU_COLLECTION_VIEWER_UNIT_DECLS
    // One medium as the viewer keeps it: a copy of the drive of the collection (the map has its constructor and destructor).
    struct MediaData {
        bool m_isExist;             // 0x0 FileInfo::unk0
        u32 m_numPic;               // 0x4 FileInfo::m_count
        muRecorder::Data m_names;   // 0x8 a copy of FileInfo::m_names
        int m_state;                // 0xC FileInfo::m_state

        bool operator==(const muCollection::FileInfo& other) const {
            return m_isExist == other.unk0 && m_numPic == other.m_count && m_state == other.m_state;
        }
        MediaData& operator=(const muCollection::FileInfo& other) {
            m_isExist = other.unk0;
            m_numPic = other.m_count;
            m_names.reset(other.copyFileName(Heaps::MenuResource));
            m_state = other.m_state;
            return *this;
        }
    };

    // The summary of a file that was read, and whether it was. HYPOTHESIS: the name (see utility::HashMap).
    struct Summary : muCollection::Unk1EC {
        bool m_isLoaded;                                // 0x14

        Summary() {
            m_info.reset(0);
            m_decoded.m_pixels.reset(0);
            m_jpegInfo = 0;
            m_isLoaded = false;
        }
    };
    typedef utility::HashMap<Summary, 61> SummaryMap;

    // HYPOTHESIS: a pointer to a task that is ended when another one takes its place (Work::m_wnd at 0x1CFC); it has no name
    // in the maps.
    template <class T>
    class Unk1CFC {
    public:
        Unk1CFC() : m_task(0) { }
        ~Unk1CFC() { reset(0); }
        void reset(T* task) {
            if (m_task != 0) {
                m_task->exit();
            }
            m_task = task;
        }
        T* operator->() const { return m_task; }

        T* m_task;
    };

    class Work {
    public:
        utility::AutoResFile m_brres;       // 0x000 the models
        utility::AutoResFile m_xchgRes;     // 0x034 collect_xchg.brres
        utility::AutoResFile m_nameRes;     // 0x068 name_entry.brres
        utility::AutoResFile m_waitRes;     // 0x09C the wait window
        utility::AutoResFile m_noticeRes;   // 0x0D0 wifi_notice_wnd.brres
        MuObject* m_objs[31];               // 0x104 the models of the menu
        int m_numObjs;                      // 0x180
        nw4r::g3d::ScnMdlExpand* m_unk184[6]; // 0x184 the models that others are attached to
        int m_unk19C;                       // 0x19C
        int m_curMedia;                     // 0x1A0
        MediaData m_drives[2];                  // 0x1A4
        const char* m_matName;              // 0x1C4 the material that shows the picture of a panel
        SummaryMap m_summaries;             // 0x1C8 the summaries that were read
        muCollectionFileName m_reading;   // 0x1AFC the file whose summary is being read
        int m_numFiles;                     // 0x1B40
        muMenuController m_controller;      // 0x1B44
        int m_unk1BEC;                      // 0x1BEC
        int m_panelState;                   // 0x1BF0
        int m_exitRequest;                  // 0x1BF4
        u8 m_preChecked;                    // 0x1BF8
        int m_state;                        // 0x1BFC
        int m_unk1C00;                      // 0x1C00
        Unk1C04 m_unk1C04;                  // 0x1C04
        Unk1C04 m_unk1C14;                  // 0x1C14
        Unk1C04 m_unk1C24;                  // 0x1C24
        Unk1C04 m_unk1C34;                  // 0x1C34
        Unk1C04 m_unk1C44;                  // 0x1C44
        Unk1C04 m_unk1C54;                  // 0x1C54
        Unk1C04 m_unk1C64;                  // 0x1C64
        u8 m_flag1C74;                      // 0x1C74
        u8 m_eraseSelect;                   // 0x1C75
        int m_unk1C78;                      // 0x1C78
        MuMsg* m_msg;                       // 0x1C7C
        utility::AutoFile m_msgFile0;       // 0x1C80
        utility::AutoFile m_msgFile1;       // 0x1C98 save_load.msbin
        utility::AutoFile m_msgFile2;       // 0x1CB0 wifi_common.msbin
        utility::AutoFile m_msgFile3;       // 0x1CC8 collect_xchg_cntrb.msbin
        int m_waitCount;                    // 0x1CE0
        muCollection* m_collection;         // 0x1CE4
        void* m_io;                         // 0x1CE8 what muCollection::lock gave
        bool m_unk1CEC;                     // 0x1CEC
        u8 m_cancelErase;                   // 0x1CED
        u8 m_extraPanel;                    // 0x1CEE
        muRecorder::Data m_unk1CF0;         // 0x1CF0
        u8 m_unk1CF4[4];
        int m_unk1CF8;                      // 0x1CF8 HYPOTHESIS: how many summaries are kept
        Unk1CFC<muNoticeWndTask> m_wnd;     // 0x1CFC the notice window that is open
        Unk1CFC<muCollectXchgWndTask> m_xchgWnd;    // 0x1D00
        Unk1CFC<muCollectCntrbWndTask> m_cntrbWnd;  // 0x1D04

        Work(int numObjs, int unk, const char* name);
        virtual ~Work();                    // the vtable is at 0x1D08
    };
#else
    // The summary of a file that was read (see muCollection::Summary), and whether it was.
    struct Summary {
        u8 m_unk00[0xC];
        void* m_info;                       // 0x0C
        void* m_jpegInfo;                   // 0x10 the picture inside m_info
        bool m_isLoaded;                    // 0x14
    };
    typedef utility::HashMap<Summary, 61> SummaryMap;

    class Work {
    public:
        int m_unk000;
        u8 m_unk004[0x10];
        MsgFile m_brres;            // 0x014 the models (a loader of the menu: it is reset, then asked to read a file)
        u8 m_brresFlag;             // 0x02C
        u8 m_unk02D[0x34 - 0x2D];
        u8 m_unk034[0x34];          // 0x034 an utility::AutoResFile: collect_xchg.brres
        u8 m_unk068[0x34];          // 0x068 an utility::AutoResFile: name_entry.brres
        int m_unk09C;
        u8 m_unk0A0[0x10];
        MsgFile m_wait;             // 0x0B0 the wait window
        u8 m_waitFlag;              // 0x0C8
        u8 m_unk0C9[0xD0 - 0xC9];
        u8 m_unk0D0[0x34];          // 0x0D0 an utility::AutoResFile: wifi_notice_wnd.brres
        union {
            MuObject* m_objs[39];   // 0x104 the models of the menu
            struct {
                MuObject* m_unk104[32];
                nw4r::g3d::ScnMdlExpand* m_unk184[7]; // 0x184 the models that others are attached to
            };
        };
        int m_curMedia;             // 0x1A0
        u8 m_hasCard;               // 0x1A4 HYPOTHESIS: the SD card has files (else the menu starts on it)
        u8 m_unk1A5[3];
        Media m_media[2];           // 0x1A8
        SummaryMap m_summaries;     // 0x1C8 the summaries that were read
        u8 m_unk1AFC[0x1B40 - 0x1AFC];
        int m_numFiles;             // 0x1B40
        u8 m_unk1B44[0x1B50 - 0x1B44];
        u32 m_repeat;               // 0x1B50 HYPOTHESIS: the held menu buttons (1: one way, 2: the other way)
        u32 m_trigger;              // 0x1B54 HYPOTHESIS: the direction buttons of this frame with key repeat (1, 2, 4, 8)
        u8 m_unk1B58[0x1BF0 - 0x1B58];
        int m_panelState;           // 0x1BF0
        int m_exitRequest;          // 0x1BF4
        u8 m_preChecked;            // 0x1BF8 HYPOTHESIS: the first scan of the media is done
        u8 m_unk1BF9[3];
        int m_state;                // 0x1BFC
        int m_unk1C00;              // 0x1C00
        Unk1C04 m_unk1C04;                  // 0x1C04
        Unk1C04 m_unk1C14;                  // 0x1C14
        Unk1C04 m_unk1C24;                  // 0x1C24
        Unk1C04 m_unk1C34;                  // 0x1C34
        Unk1C04 m_unk1C44;                  // 0x1C44
        Unk1C04 m_unk1C54;                  // 0x1C54
        Unk1C04 m_unk1C64;                  // 0x1C64
        u8 m_flag1C74;              // 0x1C74
        u8 m_eraseSelect;           // 0x1C75 HYPOTHESIS: the answer that the erase confirm window shows (1: yes)
        u8 m_unk1C76[0x1C7C - 0x1C76];
        MuMsg* m_msg;               // 0x1C7C the texts
        MsgFile m_msgFile[4];       // 0x1C80
        int m_waitCount;            // 0x1CE0 frames the report of the erase is shown
        void* m_collection;         // 0x1CE4
        u8 m_unk1CE8[0x1CEC - 0x1CE8];
        bool m_unk1CEC;             // 0x1CEC gfFileIO::checkSDInserted of the last frame
        u8 m_cancelErase;           // 0x1CED HYPOTHESIS: the erase confirm window is closed as if cancelled
        u8 m_extraPanel;            // 0x1CEE
        u8 m_unk1CEF[0x1CF0 - 0x1CEF];
        int m_unk1CF0;              // 0x1CF0
        u8 m_unk1CF4[0x1CF8 - 0x1CF4];
        int m_unk1CF8;              // 0x1CF8
        muNoticeWndTask* m_wnd;     // 0x1CFC the notice window that is open
        u8 m_unk1D00[0x1D08 - 0x1D00];

        Work(int numObjs, int unk, const char* name);
        ~Work();
    };
#endif

    // The states of the panels (setPanelStateCore). HYPOTHESIS: only the ones of the slide are known; the names follow
    // from slidePicCore, which picks one by the direction of the slide.
    enum PanelState {
        PanelState_SlidePrev = 4,
        PanelState_SlideNext = 5,
    };

    // The texts of the report window (unk_64C8). HYPOTHESIS: the names follow from when they are shown.
    enum ReportMsg {
        ReportMsg_Copy = 0,
        ReportMsg_Move = 2,
        ReportMsg_EraseConsole = 4,
        ReportMsg_EraseCard = 5,
    };

    Work* m_work;                   // 0x1AC

    muCollectionViewer(const char* name);
    void initProc();
    virtual ~muCollectionViewer();
    virtual bool checkLoadFinish() const;
    virtual void update();

    virtual void createObjResFile(const char* name);                                    // 0x1260
    virtual void expandPic(int unk);                                                    // 0x1A38
    virtual void changePicAnim(const char* name, int unk, Work* work);                  // 0x1BCC
    virtual void unk_1D58();
    virtual void initMsg();
    virtual void unk_3134();
    virtual void unk_2EC0();
    virtual void getMineLabel(muCollectionMsgBuf* buf);
    virtual void getNewLabel(muCollectionMsgBuf* buf);
    virtual int unk_2FA0();
    virtual u32 getCurFileID() const;
    virtual muCollectionFileName getFileHandle(int index);
    virtual muCollection::FileName unk_2FC8();
    virtual void addObjCore(void* obj);
    virtual void removeObjCore(void* obj);
    virtual int getNumPic(int media) const;
    virtual int getNumPanel(int media) const;
    virtual void unk_3784();
    virtual void unk_38F8(int flag);
    virtual void dispPreview(int index, int media);                                     // 0x21BC
    virtual void unk_2528(int index, int media);
    virtual int dispThumbnail(MuObject* object, void* summary);
    virtual void dispPreviewCore(void* info);
    virtual void erasePreviewCore();
    virtual void unk_3194(int cur, int count);
    virtual void unk_31D8(int left, int right);
    virtual void* getScnRoot();
    virtual void setPanelStateCore(int state, int unk);
    virtual bool unk_3B1C();
    virtual void unk_3B70();
    virtual void cancelAndExit();
    virtual void controlProc();                                                         // 0x5418
    virtual void controlWaitForDialog(int step);                                                // 0x5A1C
    virtual void onDecided();
    virtual void controlExit();
    virtual void controlPreCheck();                                                     // 0x5018
    virtual void onPreCheckFinished();
    virtual void controlScanStart(int drive, int unk, int unk2);                                                    // 0x527C
    virtual void controlScanAllStart(int unk);                                                 // 0x52E8
    virtual void controlScan();                                                         // 0x533C
    virtual void controlPicSelect();                                                    // 0x5A90
    virtual int slidePic(int unk, int unk2);                                            // 0x5C8C
    virtual void slidePicCore(int unk);                                                 // 0x5D4C
    virtual void controlLoadStart();                                                    // 0x5F24
    virtual void controlLoading();                                                      // 0x5F9C
    virtual void controlLoadFinish();
    virtual void onLoadFailed();
    virtual void controlErase();                                                        // 0x6068
    virtual void openEraseConfirmWnd(int selected);                                                 // 0x61FC
    virtual void closeEraseConfirmWnd();                                                // 0x62AC
    virtual void dispEraseConfirmWndYesNo(int selected);                                            // 0x6344
    virtual void openEraseReportWnd();                                                  // 0x6450
    virtual void unk_64C8(int index);
    virtual void closeEraseReportWnd();                                                 // 0x6520
    virtual void controlEraseConfirm();                                                 // 0x65A0
    virtual void openWaitWnd();                                                         // 0x67B8
    virtual void closeWaitWnd();                                                        // 0x683C
    virtual void controlEraseReady();                                                   // 0x684C
    virtual void controlErasing();                                                      // 0x6900
    virtual void controlEraseReport();                                                  // 0x69F0
    virtual void endErase();                                                            // 0x6A84
    virtual void unk_6AE8();
    virtual void openMediaMenu(int attach, int second);                                                       // 0x6E28
    virtual void beginCopy(int flag);                                                           // 0x71E0
    virtual void controlCopyReady(int isCopy);                                                    // 0x72B8
    virtual void controlCopying(int isCopy);                                                      // 0x73B4
    virtual void controlCopyReport();                                                   // 0x74D0
    virtual void endCopy();                                                             // 0x7274
    virtual void dispMediaMenuSelect(int selected);                                                 // 0x6E80
    virtual void controlMediaMenu();                                                    // 0x6EF8
    virtual void controlMediaCheck();                                                   // 0x7564
    virtual void controlBrowsing();
    virtual void controlBrowsingLoading();
    virtual void controlPopUpStart();
    virtual void controlPopUp();
    virtual void controlPopUpCheckStart();
    virtual void controlPopUpChecking();
    virtual void controlNewDataStart();
    virtual void controlNewDataChecking();
    virtual void controlNewData();
    virtual void controlNewDataExit();
    virtual void controlSend();                                                         // 0x7730
    virtual void controlContribute();                                                   // 0x7C90
    virtual void checkBackgroundLoading();                                              // 0x4148

    // The names of the next functions follow from the order of the map.
    // The place of a file on its drive, or -1.
    int getFileIndex(const muCollection::FileKey& key) const;
    // False if there is no file; *summary is NULL until the summary of the current file is there.
    int getCurSummary(Summary** summary);
    void unk_28E0();
    void updateNotice(int media);
    void controlSendReady();
    void controlContributeReady();

    int unk_1A0() const { return m_work->m_curMedia; }
    int unk_1B40() const { return m_work->m_numFiles; }
    // HYPOTHESIS: the parameters follow the callers. The map gives the first one this name too: it makes the groups that
    // the models of the pictures are attached to, from a table with three bytes for each.
    void getNumPanel(const u8* table, int count);                                       // 0x1CC0
};
static_assert(sizeof(muCollectionViewer) == 0x1B0, "Class is wrong size!");
#ifdef MU_COLLECTION_VIEWER_UNIT_DECLS
static_assert(sizeof(muCollectionViewer::Work) == 0x1D0C, "Class is wrong size!");
#else
static_assert(sizeof(muCollectionViewer::Work) == 0x1D08, "Class is wrong size!");
#endif
