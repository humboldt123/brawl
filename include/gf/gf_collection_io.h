#pragma once
#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_system_callback.h>
#include <gf/gf_task.h>
#include <gf/gf_thread.h>
#include <sr/sr_common.h>
#include <string.h>
#include <types.h>

class gfCollectionIO;
class gfCollSummaryCommon;
// HYPOTHESIS: opaque; only its constructor and destructor are used here.
class nteWiiConnect24;

class gfCollectionIO_DSThread : public gfThread {
public:
    gfCollectionIO* m_owner; // 0x340
    u8 unk344[0x4];

    gfCollectionIO_DSThread(gfCollectionIO* owner, Heaps::HeapType heap)
        : gfThread(this, 0xF, 0x1000, heap), m_owner(owner) {
        OSResumeThread(&m_thread);
    }
    virtual void run();
};
static_assert(sizeof(gfCollectionIO_DSThread) == 0x348, "Class is the wrong size!");

class gfCIOPermitRebootCallback : public gfReturnStatusCallback {
public:
    gfCIOPermitRebootCallback() : m_canReturn(true) { }

    bool m_canReturn; // 0x08

    virtual bool returnStatus() const;
};
static_assert(sizeof(gfCIOPermitRebootCallback) == 0xC, "Class is the wrong size!");

class gfCollectionIO : public gfRunnable, public gfTask {
public:
    enum Kind {
        Kind_None,
        Kind_NewFileName,
        Kind_Save,
        Kind_Load,
        Kind_List,
        Kind_ListCount,
        Kind_Summary,
        Kind_DriveStatus,
        Kind_Delete,
    };

    enum Device {
        Device_VF,
        Device_SD,
    };

    // HYPOTHESIS: local type name; the layout is what every request function fills in.
    struct Request {
        int m_kind;              // 0x00
        int m_device;            // 0x04
        int m_fileType;          // 0x08
        char m_fileName[0x80];   // 0x0C
        void* m_data;            // 0x8C
        int m_size;              // 0x90
        bool unk94;              // 0x94
    };

    gfFileIOHandle m_handle;     // 0x44
    gfFileIOHandle m_sdHandle;   // 0x48
    gfFileIOHandle m_vfHandle;   // 0x4C
    Heaps::HeapType m_heap;      // 0x50
    nteWiiConnect24* m_wc24;     // 0x54
    gfThread* m_thread;          // 0x58
    bool m_isReady;              // 0x5C
    int m_result;                // 0x60
    char m_fileName[0x80];       // 0x64
    union {
        char* m_listData;                // 0xE4 HYPOTHESIS: the listed names (then the list request is done) ...
        gfCollSummaryCommon* m_summary;  // ... or the summary that was loaded
    };
    u32 m_listCount;                     // 0xE8 HYPOTHESIS: number of listed names
    int unkEC;
    Request m_request;           // 0xF0
    gfCollectionIO_DSThread* m_dsThread; // 0x188
    int m_dsState;               // 0x18C
    int m_sdChangeCount;         // 0x190

    gfCollectionIO(Heaps::HeapType heap);
    virtual void processDefault();
    virtual ~gfCollectionIO();
    virtual void run();

    bool isDropReady();
    static void getBasePathVF(int fileType, char* path);
    // HYPOTHESIS: parameter types from the callers (file type, file name, data, size, flag).
    bool requestNewFileNameVF(int fileType);
    bool requestNewFileNameSD(int fileType);
    bool requestSaveVF(int fileType, const char* fileName, void* data, int size, bool unk);
    bool requestSaveSD(int fileType, const char* fileName, void* data, int size, bool unk);
    bool requestLoadVF(int fileType, const char* fileName);
    bool requestLoadSD(int fileType, const char* fileName);
    bool requestListVF(int fileType);
    bool requestListSD(int fileType);
    bool requestListCountVF(int fileType);
    bool requestListCountSD(int fileType);
    bool requestSummaryVF(int fileType, const char* fileName);
    bool requestSummarySD(int fileType, const char* fileName);
    bool requestDeleteVF(int fileType, const char* fileName);
    bool requestDeleteSD(int fileType, const char* fileName);
    static const char* getDeliveryFileName(int fileType);
    static const char* getSampleFileName(int fileType, int index);
    static bool isEnableVFSaveLoad();
};
static_assert(sizeof(gfCollectionIO) == 0x194, "Class is the wrong size!");

// HYPOTHESIS: the state of the SD card and of the console's memory that gfCollectionIO keeps.
struct gfDriveState {
    bool m_isReady;      // 0x0
    s32 m_status;        // 0x4 the SD card (0 and 2: usable, 1 and 3: windows of muCollection, others: not usable)
    u32 m_sdFreeBlocks;  // 0x8 in units of 128 KiB
    u32 m_vfFreeBlocks;  // 0xC the same for the console
};
extern "C" gfDriveState g_gfCollectionIODriveState;

// HYPOTHESIS: layouts only as far as the destructors show them.
class gfCollSummaryCommon {
public:
    union {
        u8 unk0[0x50];
        // HYPOTHESIS: the fields muSelectStageFileTask::copyFileData reads.
        struct {
            // HYPOTHESIS: an OSTime, so the class is 8-aligned (the original allocates gfCollSummaryStageEdit with 0x88
            // bytes; the members of the derived classes still start in the tail padding at 0x54).
            s64 m_time;             // 0x00 the time of the file
            u8 m_type;              // 0x08
            u8 _pad9;
            wchar_t m_unkA[0xA];    // 0x0A cleared by gfCollectionIO::_processSummary
            wchar_t m_name[0x19];   // 0x1E
        };
    };

    gfCollSummaryCommon() { memset(unk0, 0, sizeof(unk0)); }
    virtual ~gfCollSummaryCommon() { }
};

class gfCollSummaryStageEdit : public gfCollSummaryCommon {
public:
    union {
        u8 unk54[0x2C];
        // HYPOTHESIS: the fields muSelectStageFileTask::copyFileData reads.
        struct {
            wchar_t m_comment[0x12];  // 0x54
            u8 m_unk78;               // 0x78
            u8 _pad79[3];
            u32 m_dataSize;           // 0x7C the size of the compressed image at unk80
        };
    };
    void* unk80;

    gfCollSummaryStageEdit() { memset(unk54, 0, sizeof(unk54) + sizeof(unk80)); }
    virtual ~gfCollSummaryStageEdit();
};

class gfCollSummaryReplay : public gfCollSummaryCommon {
public:
    union {
        u8 unk54[0x70];
        // HYPOTHESIS: copied from the rules of the recorded match and from its stage by gfCollectionIO::_processSummary.
        struct {
            u8 m_gameMode;              // 0x54
            u8 m_numPlayers;            // 0x55
            u8 m_characterKinds[4];     // 0x56
            u8 m_playerStates[4];       // 0x5A
            u8 m_colorFileNos[4];       // 0x5E
            wchar_t m_playerNames[4][6]; // 0x62
            u8 m_level;                 // 0x92
            u16 m_stageKind;            // 0x94
            u16 _pad96;
            wchar_t m_stageComment[0x12]; // 0x98 the rest is of the edited stage
            u8 m_stageUnkBC;            // 0xBC
            u32 m_stageImageSize;       // 0xC0
        };
    };
    void* unkC4;

    gfCollSummaryReplay() { memset(unk54, 0, sizeof(unk54) + sizeof(unkC4)); }
    virtual ~gfCollSummaryReplay();
};

class gfCollSummarySnapShot : public gfCollSummaryCommon {
public:
    union {
        u8 unk54[0x8];
        struct {
            u8 m_kind;              // 0x54
            u32 m_imageSize;        // 0x58 the size of the image at unk5C
        };
    };
    void* unk5C;

    gfCollSummarySnapShot() { memset(unk54, 0, sizeof(unk54) + sizeof(unk5C)); }
    virtual ~gfCollSummarySnapShot();
};
