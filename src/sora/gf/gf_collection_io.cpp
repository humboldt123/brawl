// BYTES: the static init stores the gfReturnStatusCallback vtable before the derived one, so the base class needs
// its inline constructor; MU_NAME_CPP is the existing opt-in for it in gf_system_callback.h.
#define MU_NAME_CPP
#include <gf/gf_file_io_handle.h>
#include <string.h>
#include <cstring>
#include <gf/gf_collection_io.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <if/if_snap_save.h>
#include <ip/ip_padrec.h>
#include <modding.h>
#include <nt/nt_etc_file.h>
#include <nt/nt_etc_global.h>
#include <sr/sr_getappname.h>
#include <stdio.h>
#include <nt/nt_etc_nwc24.h>
#include <revolution/OS/OSHardware.h>
#include <revolution/OS/OSMutex.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <types.h>

// HYPOTHESIS: stand-ins for callees that are not named yet; the map gives this unit's request workers.
// (GameGlobal::getEnableSaveLoad bit 3 enables VF save/load.)
extern "C" int _processNewFileName__14gfCollectionIOFPQ214gfCollectionIO7Request(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int fn_8003A6F0(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int fn_8003AD48(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int fn_8003B760(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int fn_8003BBDC(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int _processSummary__14gfCollectionIOFPQ214gfCollectionIO7Request(gfCollectionIO* io, gfCollectionIO::Request* request);
extern "C" int fn_8003C4E4(gfCollectionIO* io, gfCollectionIO::Request* request, gfFileIOHandle* handle, bool wait);
extern "C" int fn_8003C934(gfCollectionIO* io, gfCollectionIO::Request* request);

// nteSection: constructor, destructor and the function that sets its data (no names in the symbols yet).
extern "C" void __ct__10nteSectionFv(nteSection* section);
extern "C" void __dt__10nteSectionFv(nteSection* section, int flags);
extern "C" int setSection__10nteSectionFP14nteSectionData(nteSection* section, void* data);

// gfMutex (name from the map) wraps one OSMutex; identified by the destructor the static init registers.
class gfMutex {
public:
    gfMutex() { OSInitMutex(&m_mutex); }
    ~gfMutex();

    OSMutex m_mutex;
};

// HYPOTHESIS: the table of live gfCollectionIO objects (the constructor and destructor fill and clear it); the
// static init clears it with memset, so it has a constructor.
struct gfCollectionIOTable {
    gfCollectionIOTable() { memset(m_ios, 0, sizeof(m_ios)); }

    gfCollectionIO* m_ios[10];
};

// The folder of the data on the SD card. The headers declare it as MOD_PATCH_DIR without const;
// it is in .rodata, so the unit has its own name for it.
static const char s_appFolder[] = "/private/wii/app/";

// HYPOTHESIS: data names are the split's labels.
gfCIOPermitRebootCallback lbl_804976D8;
gfMutex lbl_804976F0;
gfMutex lbl_80497718;
gfMutex lbl_80497740;
gfMutex lbl_80497768;
gfCollectionIOTable lbl_80497780;
OSMutex* lbl_8059C6D4 = &lbl_804976F0.m_mutex;
OSMutex* lbl_8059C6D8 = &lbl_80497718.m_mutex;
u16 lbl_805A00A8;
u16 lbl_805A00AA;
const char* lbl_80423550[] = { "", "al", "rp", "st" };
const char* lbl_80423560[] = { "", "/al", "/rp", "/st" };
const char* lbl_804235B8[] = { "", "al_000000_delivery.bin", "rp_000000_delivery.bin", "st_000000_delivery.bin" };
const char* lbl_80423640[] = { "", "al_000001_sample.bin", "rp_000001_sample.bin", "st_000001_sample.bin",
                               "st_000002_sample.bin", "st_000003_sample.bin" };
const char* lbl_80423680[] = { "", "/al_*.bin", "/rp_*.bin", "/st_*.bin" };
gfDriveState g_gfCollectionIODriveState = { false, 1, 0, 0 };

// HYPOTHESIS: the gfFileIO::SDMountStatus parameter is unused.
extern "C" void fn_80038890(int status) {
    for (u16 i = 0; i < 10; i++) {
        if (lbl_80497780.m_ios[i]) {
            lbl_80497780.m_ios[i]->m_sdChangeCount++;
            return;
        }
    }
}

void gfCollectionIO_DSThread::run() {
    if (m_owner) {
        OSLockMutex(&lbl_80497740.m_mutex);
        {
            gfFileIOHandle handle;
            fn_8003C4E4(m_owner, nullptr, &handle, true);
            while (!handle.isReady()) {
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
        }
        OSUnlockMutex(&lbl_80497740.m_mutex);
    }
}

gfCollectionIO::gfCollectionIO(Heaps::HeapType heap)
    : gfTask("gfCollectionIO", Category_None, 0xE, 6, true), m_heap(heap), m_thread(nullptr) {
    m_wc24 = new (heap) nteWiiConnect24(heap);
    m_isReady = true;
    m_result = 0;
    m_fileName[0] = 0;
    m_request.m_kind = Kind_None;
    unkEC = 0;
    m_listData = 0;
    m_listCount = 0;
    m_dsState = 0;
    m_sdChangeCount = 0;
    m_dsThread = nullptr;
    int i;
    gfCollectionIO** slot;
    for (i = 0, slot = lbl_80497780.m_ios; i < 10; slot++, i++) {
        if (!*slot) {
            lbl_80497780.m_ios[i] = this;
            break;
        }
    }
    gfFileIO::setSDMountStatusCallback(fn_80038890);
    m_sdChangeCount++;
    unk2C_b1 = false;
}

// MATCH-ONLY: every thread test keeps OSIsThreadTerminated(...) == TRUE in a bool first, as an
// inline bool accessor would; the comma form does the same inside the wait loops.
gfCollectionIO::~gfCollectionIO() {
    for (int i = 0; i < 10; i++) {
        if (lbl_80497780.m_ios[i] == this) {
            lbl_80497780.m_ios[i] = nullptr;
            break;
        }
    }
    if (m_dsThread) {
        bool terminated;
        while (terminated = OSIsThreadTerminated(&m_dsThread->m_thread) == TRUE, !terminated) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
        delete m_dsThread;
        m_dsThread = nullptr;
    }
    if (m_thread) {
        bool terminated;
        while (terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE, !terminated) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
        delete m_thread;
        m_thread = nullptr;
    }
    if (m_wc24) {
        delete m_wc24;
        m_wc24 = nullptr;
    }
    OSLockMutex(lbl_8059C6D4);
    if (lbl_805A00A8) {
        lbl_805A00A8--;
        if (m_vfHandle.unmountVF(0)) {
            while (!m_vfHandle.isReady()) {
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            m_vfHandle.getReturnStatus();
            lbl_805A00A8 = 0;
        }
    }
    OSUnlockMutex(lbl_8059C6D4);
    OSLockMutex(lbl_8059C6D8);
    if (lbl_805A00AA) {
        lbl_805A00AA--;
        if (m_sdHandle.unmountSD()) {
            while (!m_sdHandle.isReady()) {
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            m_sdHandle.getReturnStatus();
            lbl_805A00AA = 0;
        }
    }
    OSUnlockMutex(lbl_8059C6D8);
}

void gfCollectionIO::run() {
    OSLockMutex(&lbl_80497740.m_mutex);
    while (!m_handle.isReady()) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }
    m_result = -1;
    switch (m_request.m_kind) {
    case Kind_NewFileName:
        m_result = _processNewFileName__14gfCollectionIOFPQ214gfCollectionIO7Request(this, &m_request);
        break;
    case Kind_Save:
        lbl_804976D8.m_canReturn = false;
        m_result = fn_8003A6F0(this, &m_request);
        lbl_804976D8.m_canReturn = true;
        break;
    case Kind_Load:
        m_result = fn_8003AD48(this, &m_request);
        break;
    case Kind_List:
        m_result = fn_8003B760(this, &m_request);
        break;
    case Kind_ListCount:
        m_result = fn_8003BBDC(this, &m_request);
        break;
    case Kind_Summary:
        m_result = _processSummary__14gfCollectionIOFPQ214gfCollectionIO7Request(this, &m_request);
        break;
    case Kind_DriveStatus:
        m_result = fn_8003C4E4(this, &m_request, nullptr, true);
        break;
    case Kind_Delete:
        lbl_804976D8.m_canReturn = false;
        m_result = fn_8003C934(this, &m_request);
        lbl_804976D8.m_canReturn = true;
        break;
    }
    while (!m_handle.isReady()) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }
    m_isReady = true;
    OSUnlockMutex(&lbl_80497740.m_mutex);
}

void gfCollectionIO::processDefault() {
    switch (m_dsState) {
    case 0:
        if (m_sdChangeCount != 0) {
            m_sdChangeCount = 0;
            m_dsState = 1;
        }
        break;
    case 1:
        m_dsThread = new (m_heap) gfCollectionIO_DSThread(this, m_heap);
        m_dsState++;
        break;
    case 2:
        bool terminated = OSIsThreadTerminated(&m_dsThread->m_thread) == TRUE;
        if (terminated) {
            delete m_dsThread;
            m_dsThread = nullptr;
            m_dsState = 0;
        }
        break;
    }
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (terminated) {
            delete m_thread;
            m_thread = nullptr;
        }
    }
}

bool gfCollectionIO::isDropReady() {
    if (!m_isReady) {
        return false;
    }
    if (m_dsState != 0 || m_sdChangeCount != 0) {
        return false;
    }
    if (m_dsThread) {
        bool terminated = OSIsThreadTerminated(&m_dsThread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
    }
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
    }
    return true;
}

bool gfCollectionIO::requestNewFileNameVF(int fileType) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        m_listCount = 0;
        m_listData = 0;
        return true;
    }
    Request request;
    request.m_kind = Kind_NewFileName;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    request.m_fileName[0] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestNewFileNameSD(int fileType) {
    Request request;
    request.m_kind = Kind_NewFileName;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    request.m_fileName[0] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestSaveVF(int fileType, const char* fileName, void* data, int size, bool unk) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        m_listCount = 0;
        m_listData = 0;
        return true;
    }
    Request request;
    request.m_kind = Kind_Save;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    request.m_data = data;
    request.m_size = size;
    request.unk94 = unk;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestSaveSD(int fileType, const char* fileName, void* data, int size, bool unk) {
    Request request;
    request.m_kind = Kind_Save;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    request.m_data = data;
    request.m_size = size;
    request.unk94 = unk;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestLoadVF(int fileType, const char* fileName) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        m_listCount = 0;
        m_listData = 0;
        return true;
    }
    Request request;
    request.m_kind = Kind_Load;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestLoadSD(int fileType, const char* fileName) {
    Request request;
    request.m_kind = Kind_Load;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestListVF(int fileType) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        m_listCount = 0;
        m_listData = 0;
        return true;
    }
    Request request;
    request.m_kind = Kind_List;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestListSD(int fileType) {
    Request request;
    request.m_kind = Kind_List;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestListCountVF(int fileType) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        m_listCount = 0;
        m_listData = 0;
        return true;
    }
    Request request;
    request.m_kind = Kind_ListCount;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestListCountSD(int fileType) {
    Request request;
    request.m_kind = Kind_ListCount;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestSummaryVF(int fileType, const char* fileName) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        return true;
    }
    Request request;
    request.m_kind = Kind_Summary;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestSummarySD(int fileType, const char* fileName) {
    Request request;
    request.m_kind = Kind_Summary;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestDeleteVF(int fileType, const char* fileName) {
    if (!((g_GameGlobal->getEnableSaveLoad() >> 3) & 1)) {
        m_result = 8;
        m_isReady = true;
        return true;
    }
    Request request;
    request.m_kind = Kind_Delete;
    request.m_device = Device_VF;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

bool gfCollectionIO::requestDeleteSD(int fileType, const char* fileName) {
    Request request;
    request.m_kind = Kind_Delete;
    request.m_device = Device_SD;
    request.m_fileType = fileType;
    strncpy(request.m_fileName, fileName, sizeof(request.m_fileName));
    request.m_fileName[sizeof(request.m_fileName) - 1] = 0;
    if (m_thread) {
        bool terminated = OSIsThreadTerminated(&m_thread->m_thread) == TRUE;
        if (!terminated) {
            return false;
        }
        delete m_thread;
        m_thread = nullptr;
    }
    m_thread = new (m_heap) gfThread(this, 0xF, 0x1800, m_heap);
    if (!m_thread) {
        return false;
    }
    m_isReady = false;
    m_listData = 0;
    m_listCount = 0;
    memcpy(&m_request, &request, sizeof(request));
    OSResumeThread(&m_thread->m_thread);
    return true;
}

void gfCollectionIO::getBasePathVF(int fileType, char* path) {
    strcpy(path, "vf0:");
    strcat(path, lbl_80423560[fileType]);
}

const char* gfCollectionIO::getDeliveryFileName(int fileType) {
    return lbl_804235B8[fileType];
}

const char* gfCollectionIO::getSampleFileName(int fileType, int index) {
    return lbl_80423640[fileType + index];
}

bool gfCollectionIO::isEnableVFSaveLoad() {
    return (g_GameGlobal->getEnableSaveLoad() >> 3) & 1;
}

gfCollSummaryStageEdit::~gfCollSummaryStageEdit() {
    if (unk80) {
        gfHeapManager::free(unk80);
    }
}

gfCollSummaryReplay::~gfCollSummaryReplay() {
    if (unkC4) {
        gfHeapManager::free(unkC4);
    }
}

gfCollSummarySnapShot::~gfCollSummarySnapShot() {
    if (unk5C) {
        gfHeapManager::free(unk5C);
    }
}

bool gfCIOPermitRebootCallback::returnStatus() const {
    return m_canReturn;
}

// TODO: clean up, give variables real names
namespace jj_8003C4A4 {
extern "C" void __dl__FPv(void*);

extern "C" {

// TODO: clean up, give variables real names
void* fn_8003C4A4(void* ptr, int flag) {
    if (ptr != 0 && flag > 0) {
        __dl__FPv(ptr);
    }
    return ptr;
}

}
}

// The magic number of the data of an edited stage.

// The base name of a file by its type (al, rp or st); the paths of the two devices start with these.
extern "C" int getCollectionVFName__14gfSysRecorder2FPc(char* path);

// HYPOTHESIS: inline functions in the original; every request worker has a copy of them.
static inline void waitReady(const gfFileIOHandle& handle) {
    while (!handle.isReady()) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }
}

// Mounts the virtual drive for the first user of it.
static inline bool openVF(gfCollectionIO* io) {
    char path[0x40];
    OSLockMutex(lbl_8059C6D4);
    if (lbl_805A00A8 == 0) {
        getCollectionVFName__14gfSysRecorder2FPc(path);
        if (io->m_vfHandle.mountVF(0, path)) {
            waitReady(io->m_vfHandle);
            if (io->m_vfHandle.getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                return false;
            }
        }
    }
    lbl_805A00A8++;
    OSUnlockMutex(lbl_8059C6D4);
    return true;
}

static inline void closeVF(gfCollectionIO* io) {
    OSLockMutex(lbl_8059C6D4);
    if (lbl_805A00A8 != 0) {
        lbl_805A00A8--;
        if (lbl_805A00A8 == 0 && io->m_vfHandle.unmountVF(0)) {
            waitReady(io->m_vfHandle);
            io->m_vfHandle.getReturnStatus();
            lbl_805A00A8 = 0;
        }
    }
    OSUnlockMutex(lbl_8059C6D4);
}

static inline bool openSD(gfCollectionIO* io) {
    OSLockMutex(lbl_8059C6D8);
    if (lbl_805A00AA == 0 && io->m_sdHandle.mountSD()) {
        waitReady(io->m_sdHandle);
        if (io->m_sdHandle.getReturnStatus() != 0) {
            OSUnlockMutex(lbl_8059C6D8);
            return false;
        }
    }
    lbl_805A00AA++;
    OSUnlockMutex(lbl_8059C6D8);
    return true;
}

static inline void closeSD(gfCollectionIO* io) {
    OSLockMutex(lbl_8059C6D8);
    if (lbl_805A00AA != 0) {
        lbl_805A00AA--;
        if (lbl_805A00AA == 0 && io->m_sdHandle.unmountSD()) {
            waitReady(io->m_sdHandle);
            io->m_sdHandle.getReturnStatus();
            lbl_805A00AA = 0;
        }
    }
    OSUnlockMutex(lbl_8059C6D8);
}

static inline void makeBasePathVF(int fileType, char* path) {
    strcpy(path, "vf0:");
    strcat(path, lbl_80423560[fileType]);
}

static inline void makeBasePathSD(int fileType, char* path) {
    strcpy(path, "sd:");
    strcat(path, s_appFolder);
    strcat(path, srGetAppGamename());
    strcat(path, lbl_80423560[fileType]);
}

// The file is named after its type and the time.
static inline void makeFileName(int fileType, char* name) {
    if (fileType < 1 || fileType > 3) {
        name[0] = '\0';
    } else {
        OSCalendarTime time;
        OSTicksToCalendarTime(OSGetTime(), &time);
        sprintf(name, "%s_%02d%02d%02d_%02d%02d", lbl_80423550[fileType], time.year % 100, time.month + 1, time.mday,
                time.hour, time.min);
    }
}

// Files of the same minute get a number.
static inline void makeFileSuffix(u8 no, char* suffix) {
    if (no) {
        sprintf(suffix, "(%d).bin", no);
    } else {
        strcpy(suffix, ".bin");
    }
}

// gfCollectionIO::_processNewFileName (the map name): finds a file name that is not used yet.
extern "C" int _processNewFileName__14gfCollectionIOFPQ214gfCollectionIO7Request(gfCollectionIO* io, gfCollectionIO::Request* request) {
    int result = 1;
    bool isVFOpen = false;
    bool isSDOpen = false;
    bool isLocked = request->m_device != gfCollectionIO::Device_VF;
    if (isLocked) {
        OSLockMutex(&lbl_80497768.m_mutex);
    }
    char fullPath[0x40];
    char path[0x20];
    char name[0x18];
    char suffix[0x10];
    if (request->m_device == gfCollectionIO::Device_VF) {
        isVFOpen = openVF(io);
        if (lbl_805A00A8 == 0) {
            goto end;
        }
        makeBasePathVF(request->m_fileType, path);
    } else {
        isSDOpen = openSD(io);
        if (lbl_805A00AA == 0) {
            goto end;
        }
        makeBasePathSD(request->m_fileType, path);
    }
    makeFileName(request->m_fileType, name);
    for (u32 i = 0; i < 100; i++) {
        makeFileSuffix(i, suffix);
        sprintf(fullPath, "%s/%s%s", path, name, suffix);
        if (io->m_handle.checkFileRequest(fullPath)) {
            waitReady(io->m_handle);
            if (io->m_handle.getReturnStatus() == 0x11) {
                sprintf(io->m_fileName, "%s%s", name, suffix);
                result = 0;
                break;
            }
        }
    }
end:
    if (isVFOpen) {
        closeVF(io);
    }
    if (isSDOpen) {
        closeSD(io);
    }
    if (isLocked) {
        // BUG: the mutex is locked a second time here; the other workers unlock it at this place. OSUnlockMutex was
        // compiled here and does not match: the original calls OSLockMutex.
        OSLockMutex(&lbl_80497768.m_mutex);
    }
    return result;
}

// The first bytes of the data of every file of the album (nteFileData*::m_data). HYPOTHESIS: the names.
struct gfCollFileHeader {
    wchar_t m_name[5];      // 0x00
    wchar_t m_comment[0x14]; // 0x0A
    u8 _pad32[2];
};

struct gfCollPhotoFile {
    gfCollFileHeader m_header;
    u8 m_kind;              // 0x34
    u32 m_imageSize;        // 0x38
    u8 m_image[1];          // 0x3C
};

// HYPOTHESIS: the data of an edited stage, as far as the summary needs it.
struct gfCollStageData {
    u32 m_magic;            // 0x00
    u32 m_unk4;
    u32 m_imageOffset;      // 0x08
    u32 m_imageSize;        // 0x0C
    u8 m_unk10[7];
    u8 m_unk17;             // 0x17
    u16 m_unk18;            // 0x18
    u16 m_unk1A;
    wchar_t m_comment[0x12]; // 0x1C
};

static inline void setSummaryHeader(gfCollSummaryCommon* summary, const nteFileDataReplay* file) {
    memset(summary->m_unkA, 0, sizeof(summary->m_unkA));
    memcpy(&summary->m_name[0], reinterpret_cast<const gfCollFileHeader*>(file->m_data)->m_name, 0xA);
    memcpy(&summary->m_name[5], reinterpret_cast<const gfCollFileHeader*>(file->m_data)->m_comment, 0x28);
}

// gfCollectionIO::_processSummary (the map name): loads a file and keeps what the menus show of it.
extern "C" int _processSummary__14gfCollectionIOFPQ214gfCollectionIO7Request(gfCollectionIO* io, gfCollectionIO::Request* request) {
    int result = fn_8003AD48(io, request);
    if (result != 0) {
        return result;
    }
    result = 6;
    if (io->m_listData != NULL) {
        int kind;
        nteFileDataReplay* file;
        const gmGlobalModeMelee* melee;
        const gfCollStageData* stage;
        bool hasStage;
        const gfCollPhotoFile* photo;
        gfCollSummaryCommon* summary;
        summary = NULL;
        kind = 0;
        nteSection section;
        if (section.setSection(reinterpret_cast<nteSectionData*>(io->m_listData))) {
            // HYPOTHESIS: the photo and stage data objects have the layout of the replay data object.
            file = static_cast<nteFileDataReplay*>(section.extractData(io->m_heap));
            if (file != NULL) {
                section.getWiiId();
                nteGlobal::getWiiID();
                section.getStateType();
                switch (file->m_type) {
                case 1: {
                    photo = reinterpret_cast<const gfCollPhotoFile*>(file->m_data);
                    if (photo->m_kind <= 1 && photo->m_imageSize == file->m_size - 8) {
                        gfCollSummarySnapShot* snapShot = new (io->m_heap) gfCollSummarySnapShot;
                        summary = snapShot;
                        setSummaryHeader(snapShot, file);
                        snapShot->m_kind = photo->m_kind;
                        snapShot->m_imageSize = photo->m_imageSize;
                        snapShot->unk5C = gfHeapManager::alloc(io->m_heap, photo->m_imageSize);
                        memcpy(snapShot->unk5C, photo->m_image, photo->m_imageSize);
                        kind = 4;
                    }
                    break;
                }
                case 2: {
                    const ipReplayHeader* data = reinterpret_cast<const ipReplayHeader*>(file->m_data + sizeof(gfCollFileHeader));
                    melee = &data->baseInfo;
                    stage =
                        reinterpret_cast<const gfCollStageData*>(reinterpret_cast<const u8*>(data) + data->stageOffset);
                    hasStage = data->stageSize != 0;
                    if (ipKeyRecorder::isSafeData(data, file->m_size) && (!hasStage || stage->m_magic == *(const u32*)"ED01")) {
                        gfCollSummaryReplay* replay = new (io->m_heap) gfCollSummaryReplay;
                        summary = replay;
                        setSummaryHeader(replay, file);
                        replay->m_gameMode = melee->m_meleeInitData.m_gameMode;
                        replay->m_numPlayers = melee->m_meleeInitData.m_numPlayers;
                        for (u8 i = 0; i < 4; i++) {
                            replay->m_characterKinds[i] = melee->m_playersInitData[i].m_characterKind;
                            replay->m_playerStates[i] = melee->m_playersInitData[i].m_state;
                            replay->m_colorFileNos[i] = melee->m_playersInitData[i].m_colorFileNo;
                            memcpy(replay->m_playerNames[i], melee->m_playersInitData[i].m_name, sizeof(replay->m_playerNames[i]));
                        }
                        replay->m_level = melee->m_meleeInitData.m_level;
                        replay->m_stageKind = melee->m_meleeInitData.m_stageKind;
                        if (hasStage) {
                            memcpy(replay->m_stageComment, stage->m_comment, sizeof(replay->m_stageComment));
                            replay->m_stageComment[0x10] = stage->m_unk18;
                            replay->m_stageUnkBC = stage->m_unk17;
                            replay->m_stageImageSize = stage->m_imageSize;
                            if (stage->m_imageSize != 0) {
                                replay->unkC4 = gfHeapManager::alloc(io->m_heap, stage->m_imageSize);
                                memcpy(replay->unkC4, reinterpret_cast<const u8*>(stage) + stage->m_imageOffset, stage->m_imageSize);
                            }
                        }
                        kind = 5;
                    }
                    break;
                }
                case 3: {
                    const gfCollStageData* stage =
                        reinterpret_cast<const gfCollStageData*>(file->m_data + sizeof(gfCollFileHeader));
                    if (stage->m_magic == *(const u32*)"ED01") {
                        gfCollSummaryStageEdit* edit = new (io->m_heap) gfCollSummaryStageEdit;
                        summary = edit;
                        setSummaryHeader(edit, file);
                        memcpy(edit->m_comment, stage->m_comment, sizeof(edit->m_comment));
                        edit->m_comment[0x10] = stage->m_unk18;
                        edit->m_unk78 = stage->m_unk17;
                        edit->m_dataSize = stage->m_imageSize;
                        if (stage->m_imageSize != 0) {
                            edit->unk80 = gfHeapManager::alloc(io->m_heap, stage->m_imageSize);
                            memcpy(edit->unk80, reinterpret_cast<const u8*>(stage) + stage->m_imageOffset, stage->m_imageSize);
                        }
                        kind = 6;
                    }
                    break;
                }
                }
                delete file;
            }
            if (summary != NULL) {
                summary->m_time = section.getCreated();
                summary->m_type = section.getStateType();
            }
        }
        gfHeapManager::free(io->m_listData);
        io->m_summary = summary;
        io->unkEC = kind;
        if (summary != NULL) {
            result = 0;
        }
    }
    return result;
}

// TODO: clean up, give variables real names
namespace jj_800390C8 {
extern "C" int OSIsThreadTerminated(void* thread);

struct Obj {
    unsigned char pad0[0x58];
    void* t58;
    unsigned char flag5c;
    unsigned char pad1[0x188 - 0x5D];
    void* t188;
    int f18c;
    int f190;
};

// TODO: clean up, give variables real names
extern "C" int fn_800390C8(Obj* __restrict self) {
    int r;
    if (self->flag5c == 0) {
        return 0;
    }
    if (self->f18c != 0 || self->f190 != 0) {
        return 0;
    }
    if (self->t188 != 0) {
        r = (OSIsThreadTerminated((char*)self->t188 + 8) - 1) == 0;
        if (!r) {
            return 0;
        }
    }
    if (self->t58 != 0) {
        r = (OSIsThreadTerminated((char*)self->t58 + 8) - 1) == 0;
        if (!r) {
            return 0;
        }
    }
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_8003B420 {

extern "C" {
u8 getEnableSaveLoad__10GameGlobalFv(void* a);
u64 getTimeStampFileDeliv__9nteGlobalFv(void);
u8 getCollectionLifetime__9nteGlobalFv(void);
int getCollectionVFName__14gfSysRecorder2FPc(char* buf);
}
extern "C" void* g_GameGlobal;
extern "C" OSMutex* lbl_8059C6D4;
extern "C" u16 lbl_805A00A8;
extern "C" const char* lbl_80423560[];
extern "C" const char* lbl_804235B8[];

struct Args {
    int unk0;
    int unk4;
    int index;
};

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_8003B420(u8* self, Args* arg) {
    char path[0x40];
    char buf[0x40];
    int ok;

    if (!((getEnableSaveLoad__10GameGlobalFv(g_GameGlobal) >> 3) & 1)) {
        return 0;
    }
    int result = 0;
    s64 t0 = (s64)getTimeStampFileDeliv__9nteGlobalFv();
    s64 t1 = OSGetTime();
    u64 h = getCollectionLifetime__9nteGlobalFv();
    u64 freq = *(u32*)0x800000F8 / 4;
    if (t0 + (s64)((s64)h * 3600LL * freq) < t1) {
        int idx = arg->index;
        strcpy(path, "vf0:");
        strcat(path, lbl_80423560[idx]);
        strcat(path, "/");
        strcat(path, lbl_804235B8[arg->index]);
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4C))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4C))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4C))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                ok = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            ok = 1;
        }
        if (ok != 0) {
            while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x44))->checkFileRequest(path)) {
                while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0 && ((gfFileIOHandle*)(self + 0x44))->del(path)) {
                    while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0) {
                        result = 1;
                    }
                }
            }
            OSLockMutex(lbl_8059C6D4);
            if (lbl_805A00A8 != 0) {
                lbl_805A00A8 = lbl_805A00A8 - 1;
                if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4C))->unmountVF(0)) {
                    while (!((gfFileIOHandle*)(self + 0x4C))->isReady()) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    ((gfFileIOHandle*)(self + 0x4C))->getReturnStatus();
                    lbl_805A00A8 = 0;
                }
            }
            OSUnlockMutex(lbl_8059C6D4);
        }
    }
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_8003CFC0 {
extern "C" void __dt__14gfCollectionIOFv(void*);

extern "C" void fn_8003CFC0(void* self) {
    __dt__14gfCollectionIOFv(reinterpret_cast<u8*>(self) - 0x4);
}
}

namespace jj_8003CFC8 {
extern "C" void processDefault__14gfCollectionIOFv(void*);

// TODO: clean up, give variables real names
extern "C" void fn_8003CFC8(void* self) {
    processDefault__14gfCollectionIOFv(reinterpret_cast<u8*>(self) - 0x4);
}
}

#include <sr/sr_getappname.h>
// TODO: clean up, give variables real names
namespace jj_8003A6F0 {

extern "C" {
int getCollectionVFName__14gfSysRecorder2FPc(char*);
void __ct__11gfCryptoESPFv(void*);
int encrypt__11gfCryptoESPFPCvUlQ25Heaps8HeapType(void*, unsigned int, unsigned int, int);
void __dt__11gfCryptoESPFv(void*, int);
int fn_8003C4E4(void*, int, int, int);
int sprintf(char*, const char*, ...);
}
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;
extern "C" const char* lbl_80423560[];

struct Args {
    int unk0;
    int mode;
    int index;
    char name[0x80];
    void* data;
    int length;
    u8 flag;
};

extern "C" int fn_8003A6F0(u8* self, Args* arg) {
    int result = 3;
    u32 locked = (u32)(-arg->mode | arg->mode) >> 31;
    int vf;
    int sd;
    char path[0x20];
    char buf2[0x40];
    char buf[0x40];
    char thread[0x371];

    if (locked != 0) OSLockMutex(&lbl_80497768.m_mutex);
    vf = 0;
    sd = 0;
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4c))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4c))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                vf = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            vf = 1;
        }
        if (lbl_805A00A8 == 0) goto cleanup;
        {
            int index = arg->index;
            strcpy(path, "vf0:");
            strcat(path, lbl_80423560[index]);
        }
    } else {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
            while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D8);
                sd = 0;
            } else {
                goto sd_inc;
            }
        } else {
sd_inc:
            lbl_805A00AA = lbl_805A00AA + 1;
            OSUnlockMutex(lbl_8059C6D8);
            sd = 1;
        }
        if (lbl_805A00AA == 0) goto cleanup;
        {
            int index = arg->index;
            strcpy(path, "sd:");
            strcat(path, s_appFolder);
            strcat(path, srGetAppGamename());
            strcat(path, lbl_80423560[index]);
        }
    }
    if (!((gfFileIOHandle*)(self + 0x44))->checkDirRequest(path)) {
        result = 3;
    } else {
        while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
        }
        if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0x12) {
            if (((gfFileIOHandle*)(self + 0x44))->createDirRequest(path)) {
                while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() != 0) goto cleanup;
            } else {
                goto cleanup;
            }
        }
        sprintf(buf2, "%s/%s", path, arg->name);
        if (arg->flag != 0 && ((gfFileIOHandle*)(self + 0x44))->checkFileRequest(buf2)) {
            while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0) {
                if (((gfFileIOHandle*)(self + 0x44))->del(buf2)) {
                    while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() != 0) goto cleanup;
                } else {
                    goto cleanup;
                }
            }
        }
        if (arg->mode == 0) {
            if (((gfFileIOHandle*)(self + 0x44))->writeRequest(buf2, arg->data, arg->length, 0)) {
                goto final_loop;
            } else {
                goto cleanup;
            }
        } else {
            __ct__11gfCryptoESPFv(thread);
            *(u8*)(thread + 0x370) = 1;
            if (encrypt__11gfCryptoESPFPCvUlQ25Heaps8HeapType(thread, (unsigned int)arg->data, (unsigned int)arg->length, *(int*)(self + 0x50)) != 0) {
                while (*(u8*)(thread + 0x360) == 0) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                if (*(int*)(thread + 0x364) != 0) {
                    __dt__11gfCryptoESPFv(thread, -1);
                    goto cleanup;
                }
                if (((gfFileIOHandle*)(self + 0x44))->writeRequest(buf2, *(void**)(thread + 0x368), *(int*)(thread + 0x36c), 0) == 0) {
                    __dt__11gfCryptoESPFv(thread, -1);
                    goto cleanup;
                } else {
                    goto d054_c;
                }
            } else {
                __dt__11gfCryptoESPFv(thread, -1);
                goto cleanup;
            }
d054_c:
            __dt__11gfCryptoESPFv(thread, -1);
        }
final_loop:
        while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
        }
        if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0) {
            result = 0;
            fn_8003C4E4(self, 0, 0, 1);
        }
    }
cleanup:
    if (vf != 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 != 0) {
            lbl_805A00A8 = lbl_805A00A8 - 1;
            if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4c))->unmountVF(0)) {
                while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x4c))->getReturnStatus();
                lbl_805A00A8 = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D4);
    }
    if (sd != 0) {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA != 0) {
            lbl_805A00AA = lbl_805A00AA - 1;
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                lbl_805A00AA = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D8);
    }
    if (locked != 0) OSUnlockMutex(&lbl_80497768.m_mutex);
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_8003AD48 {

extern "C" {
int getCollectionVFName__14gfSysRecorder2FPc(char*);
void* __ct__11gfCryptoESPFv(void*);
int decrypt__11gfCryptoESPFPCvUlQ25Heaps8HeapType(void*, void*, unsigned int, int);
void* __dt__11gfCryptoESPFv(void*, int);
int getDataType__10nteSectionFv(void*);
}
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;
extern "C" const char* lbl_80423560[];

struct Args { int unk0; int mode; int index; char name[1]; };

extern "C" int fn_8003AD48(u8* self, Args* arg) {
    char path[0x40];
    char buf[0x40];
    char thread[0x380];
    char sp8[8];
    int result = 4;
    bool locked;
    int vf;
    int sd;

    *(int*)(self + 0xEC) = 0;
    locked = arg->mode != 0;
    if (locked) OSLockMutex(&lbl_80497768.m_mutex);
    vf = 0;
    sd = 0;
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4c))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4c))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                vf = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            vf = 1;
        }
        if (lbl_805A00A8 == 0) goto cleanup;
        int index = arg->index;
        strcpy(path, "vf0:");
        strcat(path, lbl_80423560[index]);
    } else {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
            while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D8);
                sd = 0;
            } else {
                goto sd_inc;
            }
        } else {
sd_inc:
            lbl_805A00AA = lbl_805A00AA + 1;
            OSUnlockMutex(lbl_8059C6D8);
            sd = 1;
        }
        if (lbl_805A00AA == 0) goto cleanup;
        int index = arg->index;
        strcpy(path, "sd:");
        strcat(path, s_appFolder);
        strcat(path, srGetAppGamename());
        strcat(path, lbl_80423560[index]);
    }
    strcat(path, "/");
    strcat(path, arg->name);

    if (((gfFileIOHandle*)(self + 0x44))->checkFileRequest(path)) {
        while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
        }
        if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() != 0) {
            *(void**)(self + 0xE4) = 0;
            *(int*)(self + 0xE8) = 0;
            goto cleanup;
        }
        if ((u32)((gfFileIOHandle*)(self + 0x44))->getSize() > 0x64000) {
            *(void**)(self + 0xE4) = 0;
            *(int*)(self + 0xE8) = 0;
            goto cleanup;
        }
        if (((gfFileIOHandle*)(self + 0x44))->readRequest(path, *(Heaps::HeapType*)(self + 0x50), 0, 0)) {
            while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() != 0) {
                *(void**)(self + 0xE4) = 0;
                *(int*)(self + 0xE8) = 0;
                goto cleanup;
            }
            if (arg->mode == 0) {
                *(void**)(self + 0xE4) = ((gfFileIOHandle*)(self + 0x44))->getBuffer();
                *(int*)(self + 0xE8) = ((gfFileIOHandle*)(self + 0x44))->getSize();
                goto block_48;
            }
            __ct__11gfCryptoESPFv(thread);
            {
                unsigned int size = ((gfFileIOHandle*)(self + 0x44))->getSize();
                if (decrypt__11gfCryptoESPFPCvUlQ25Heaps8HeapType(thread, ((gfFileIOHandle*)(self + 0x44))->getBuffer(), size, *(int*)(self + 0x50)) != 0) {
                    while (*(u8*)(thread + 0x360) == 0) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    if (*(int*)(thread + 0x364) != 0) {
                        gfHeapManager::free(((gfFileIOHandle*)(self + 0x44))->getBuffer());
                        *(void**)(self + 0xE4) = 0;
                        *(int*)(self + 0xE8) = 0;
                        __dt__11gfCryptoESPFv(thread, -1);
                        goto cleanup;
                    }
                    gfHeapManager::free(((gfFileIOHandle*)(self + 0x44))->getBuffer());
                    *(void**)(self + 0xE4) = *(void**)(thread + 0x368);
                    *(int*)(self + 0xE8) = *(int*)(thread + 0x36C);
                    goto thread_done;
                }
                gfHeapManager::free(((gfFileIOHandle*)(self + 0x44))->getBuffer());
                *(void**)(self + 0xE4) = 0;
                *(int*)(self + 0xE8) = 0;
                __dt__11gfCryptoESPFv(thread, -1);
                goto cleanup;
            }
        }
        goto cleanup;
    }
    goto cleanup;

thread_done:
    __dt__11gfCryptoESPFv(thread, -1);
block_48:
    __ct__10nteSectionFv((nteSection*)sp8);
    if (setSection__10nteSectionFP14nteSectionData((nteSection*)sp8, *(void**)(self + 0xE4)) == 0) {
        if (*(void**)(self + 0xE4) != 0) {
            gfHeapManager::free(*(void**)(self + 0xE4));
        }
        *(void**)(self + 0xE4) = 0;
        result = 6;
        *(int*)(self + 0xE8) = 0;
        __dt__10nteSectionFv((nteSection*)sp8, -1);
    } else {
        int kind = 0;
        switch (getDataType__10nteSectionFv(sp8)) {
        case 1:
            kind = 1;
            break;
        case 2:
            kind = 2;
            break;
        case 3:
            kind = 3;
            break;
        }
        if (kind == 0 || arg->index != kind) {
            if (*(void**)(self + 0xE4) != 0) {
                gfHeapManager::free(*(void**)(self + 0xE4));
            }
            *(void**)(self + 0xE4) = 0;
            result = 6;
            *(int*)(self + 0xE8) = 0;
            __dt__10nteSectionFv((nteSection*)sp8, -1);
        } else {
            __dt__10nteSectionFv((nteSection*)sp8, -1);
            switch (arg->index) {
            case 1:
                *(int*)(self + 0xEC) = 1;
                break;
            case 2:
                *(int*)(self + 0xEC) = 2;
                break;
            case 3:
                *(int*)(self + 0xEC) = 3;
                break;
            }
            result = 0;
        }
    }

cleanup:
    if (vf != 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 != 0) {
            lbl_805A00A8 = lbl_805A00A8 - 1;
            if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4c))->unmountVF(0)) {
                while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x4c))->getReturnStatus();
                lbl_805A00A8 = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D4);
    }
    if (sd != 0) {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA != 0) {
            lbl_805A00AA = lbl_805A00AA - 1;
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                lbl_805A00AA = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D8);
    }
    if (locked) OSUnlockMutex(&lbl_80497768.m_mutex);
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_8003B760 {

extern "C" {
void fn_8003B420(void*);
int getCollectionVFName__14gfSysRecorder2FPc(char*);
}
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;
extern "C" const char* lbl_80423560[];
extern "C" const char* lbl_80423680[];

struct Args { int unk0; int mode; int index; };

extern "C" int fn_8003B760(u8* self, Args* arg) {
    char path[0x40];
    char buf[0x40];
    int result = 4;
    fn_8003B420(self);
    bool locked = arg->mode != 0;
    if (locked) OSLockMutex(&lbl_80497768.m_mutex);
    int vf = 0;
    int sd = 0;
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4c))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4c))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                vf = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            vf = 1;
        }
        if (lbl_805A00A8 == 0) goto cleanup;
    } else {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
            while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D8);
                sd = 0;
            } else {
                goto sd_inc;
            }
        } else {
sd_inc:
            lbl_805A00AA = lbl_805A00AA + 1;
            OSUnlockMutex(lbl_8059C6D8);
            sd = 1;
        }
        if (lbl_805A00AA == 0) goto cleanup;
    }
    {
        int index = arg->index;
        if (arg->mode == 0) {
            strcpy(path, "vf0:");
            strcat(path, lbl_80423560[index]);
        } else {
            strcpy(path, "sd:");
            strcat(path, s_appFolder);
            strcat(path, srGetAppGamename());
            strcat(path, lbl_80423560[index]);
        }
        strcat(path, lbl_80423680[index]);
        if (!((gfFileIOHandle*)(self + 0x44))->findfirstRequest(path, *(HeapType*)(self + 0x50))) {
            *(void**)(self + 0xe4) = 0;
            *(int*)(self + 0xe8) = 0;
        } else {
            while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            switch (((gfFileIOHandle*)(self + 0x44))->getReturnStatus()) {
            case 0:
                *(void**)(self + 0xe4) = ((gfFileIOHandle*)(self + 0x44))->getBuffer();
                *(int*)(self + 0xe8) = ((gfFileIOHandle*)(self + 0x44))->getSize();
                break;
            case 17:
                *(void**)(self + 0xe4) = 0;
                *(int*)(self + 0xe8) = 0;
                break;
            default:
                *(void**)(self + 0xe4) = 0;
                *(int*)(self + 0xe8) = 0;
                goto failed;
            }
            result = 0;
            *(int*)(self + 0xec) = 7;
failed:
            if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() != 0 &&
                ((gfFileIOHandle*)(self + 0x44))->getBuffer() != 0) {
                gfHeapManager::free(((gfFileIOHandle*)(self + 0x44))->getBuffer());
            }
        }
    }
cleanup:
    if (vf != 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 != 0) {
            lbl_805A00A8 = lbl_805A00A8 - 1;
            if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4c))->unmountVF(0)) {
                while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x4c))->getReturnStatus();
                lbl_805A00A8 = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D4);
    }
    if (sd != 0) {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA != 0) {
            lbl_805A00AA = lbl_805A00AA - 1;
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                lbl_805A00AA = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D8);
    }
    if (locked) OSUnlockMutex(&lbl_80497768.m_mutex);
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_8003BBDC {

extern "C" {
void fn_8003B420(void*);
int getCollectionVFName__14gfSysRecorder2FPc(char*);
}
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;
extern "C" const char* lbl_80423560[];
extern "C" const char* lbl_80423680[];

struct Args { int unk0; int mode; int index; };

extern "C" int fn_8003BBDC(u8* self, Args* arg) {
    char path[0x40];
    char buf[0x40];
    int result = 4;
    bool locked;
    int vf;
    int sd;

    fn_8003B420(self);
    locked = arg->mode != 0;
    if (locked) OSLockMutex(&lbl_80497768.m_mutex);
    vf = 0;
    sd = 0;
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4c))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4c))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                vf = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            vf = 1;
        }
        if (lbl_805A00A8 == 0) goto cleanup;
    } else {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
            while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D8);
                sd = 0;
            } else {
                goto sd_inc;
            }
        } else {
sd_inc:
            lbl_805A00AA = lbl_805A00AA + 1;
            OSUnlockMutex(lbl_8059C6D8);
            sd = 1;
        }
        if (lbl_805A00AA == 0) goto cleanup;
    }
    {
        int index = arg->index;
        if (arg->mode == 0) {
            strcpy(path, "vf0:");
            strcat(path, lbl_80423560[index]);
        } else {
            strcpy(path, "sd:");
            strcat(path, s_appFolder);
            strcat(path, srGetAppGamename());
            strcat(path, lbl_80423560[index]);
        }
        strcat(path, lbl_80423680[index]);
        if (((gfFileIOHandle*)(self + 0x44))->findFileCountRequest(path)) {
            while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            switch (((gfFileIOHandle*)(self + 0x44))->getReturnStatus()) {
            case 0:
                *(int*)(self + 0xe4) = 0;
                *(int*)(self + 0xe8) = ((gfFileIOHandle*)(self + 0x44))->getSize();
                goto block_35;
            case 17:
                *(int*)(self + 0xe4) = 0;
                *(int*)(self + 0xe8) = 0;
block_35:
                result = 0;
                *(int*)(self + 0xec) = 8;
                break;
            }
        }
    }
cleanup:
    if (vf != 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 != 0) {
            lbl_805A00A8 = lbl_805A00A8 - 1;
            if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4c))->unmountVF(0)) {
                while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x4c))->getReturnStatus();
                lbl_805A00A8 = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D4);
    }
    if (sd != 0) {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA != 0) {
            lbl_805A00AA = lbl_805A00AA - 1;
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                lbl_805A00AA = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D8);
    }
    if (locked) OSUnlockMutex(&lbl_80497768.m_mutex);
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_8003C4E4 {

extern "C" {
u8 getEnableSaveLoad__10GameGlobalFv(void* a);
int getCollectionVFName__14gfSysRecorder2FPc(char* buf);
int checkSDInserted__8gfFileIOFv(void);
int checkSDWriteProtected__8gfFileIOFv(void);
}

extern "C" void* g_GameGlobal;
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;


extern "C" s32 fn_8003C4E4(u8* self, void* unused, gfFileIOHandle* arg2, u32 mode) {
    char buf[0x40];
    s32 size;
    s32 state;

    size = 0;
    state = 1;
    if (arg2 == 0) {
        arg2 = (gfFileIOHandle*)(self + 0x44);
    }
    if ((getEnableSaveLoad__10GameGlobalFv(g_GameGlobal) >> 3) & 1) {
        if (g_gfCollectionIODriveState.m_vfFreeBlocks == 0 || mode == 1) {
            s32 ok;
            OSLockMutex(lbl_8059C6D4);
            if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4C))->mountVF(0, buf))) {
                while (!((gfFileIOHandle*)(self + 0x4C))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                if (((gfFileIOHandle*)(self + 0x4C))->getReturnStatus() != 0) {
                    OSUnlockMutex(lbl_8059C6D4);
                    ok = 0;
                } else {
                    goto vf_inc;
                }
            } else {
vf_inc:
                lbl_805A00A8 = lbl_805A00A8 + 1;
                OSUnlockMutex(lbl_8059C6D4);
                ok = 1;
            }
            if (ok != 0) {
                if (arg2->checkFreeSize("vf0:/")) {
                    while (!arg2->isReady()) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    if (arg2->getReturnStatus() == 0) {
                        g_gfCollectionIODriveState.m_vfFreeBlocks = arg2->getSize();
                    }
                }
                OSLockMutex(lbl_8059C6D4);
                if (lbl_805A00A8 != 0) {
                    lbl_805A00A8 = lbl_805A00A8 - 1;
                    if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4C))->unmountVF(0)) {
                        while (!((gfFileIOHandle*)(self + 0x4C))->isReady()) {
                            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                        }
                        ((gfFileIOHandle*)(self + 0x4C))->getReturnStatus();
                        lbl_805A00A8 = 0;
                    }
                }
                OSUnlockMutex(lbl_8059C6D4);
            }
        }
    } else {
        g_gfCollectionIODriveState.m_vfFreeBlocks = 0;
    }
    if (checkSDInserted__8gfFileIOFv() != 0) {
        if (g_gfCollectionIODriveState.m_status != (state = 0) || mode == 1) {
            s32 ok2;
            OSLockMutex(&lbl_80497768.m_mutex);
            OSLockMutex(lbl_8059C6D8);
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                    OSUnlockMutex(lbl_8059C6D8);
                    ok2 = 0;
                } else {
                    goto sd_inc;
                }
            } else {
sd_inc:
                lbl_805A00AA = lbl_805A00AA + 1;
                OSUnlockMutex(lbl_8059C6D8);
                ok2 = 1;
            }
            if (ok2 != 0) {
                if (checkSDWriteProtected__8gfFileIOFv() != 0) {
                    state = 2;
                }
                if (arg2->checkFreeSize("sd:/")) {
                    while (!arg2->isReady()) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                    if (arg2->getReturnStatus() == 0) {
                        size = arg2->getSize();
                    }
                }
                OSLockMutex(lbl_8059C6D8);
                if (lbl_805A00AA != 0) {
                    lbl_805A00AA = lbl_805A00AA - 1;
                    if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                        while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                        }
                        ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                        lbl_805A00AA = 0;
                    }
                }
                OSUnlockMutex(lbl_8059C6D8);
            } else {
                state = 3;
            }
            OSUnlockMutex(&lbl_80497768.m_mutex);
        }
    }
    if (g_gfCollectionIODriveState.m_status != state || mode == 1) {
        g_gfCollectionIODriveState.m_sdFreeBlocks = size;
        g_gfCollectionIODriveState.m_status = state;
    }
    g_gfCollectionIODriveState.m_isReady = true;
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_8003C934 {

extern "C" {
int getCollectionVFName__14gfSysRecorder2FPc(char*);
int fn_8003C4E4(void*, int, int, int);
}
extern "C" OSMutex* lbl_8059C6D4;
extern "C" OSMutex* lbl_8059C6D8;
extern "C" u16 lbl_805A00A8;
extern "C" u16 lbl_805A00AA;
extern "C" const char* lbl_80423560[];

struct Args { int unk0; int mode; int index; char name[1]; };

extern "C" int fn_8003C934(u8* self, Args* arg) {
    char path[0x40];
    char buf[0x40];
    int result = 7;
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        int ok;
        if (lbl_805A00A8 == 0 && (getCollectionVFName__14gfSysRecorder2FPc(buf), ((gfFileIOHandle*)(self + 0x4c))->mountVF(0, buf))) {
            while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x4c))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D4);
                ok = 0;
            } else {
                goto vf_inc;
            }
        } else {
vf_inc:
            lbl_805A00A8 = lbl_805A00A8 + 1;
            OSUnlockMutex(lbl_8059C6D4);
            ok = 1;
        }
        if (ok == 0) return 7;
        int index = arg->index;
        strcpy(path, "vf0:");
        strcat(path, lbl_80423560[index]);
    } else {
        OSLockMutex(&lbl_80497768.m_mutex);
        OSLockMutex(lbl_8059C6D8);
        int ok;
        if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->mountSD()) {
            while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
            }
            if (((gfFileIOHandle*)(self + 0x48))->getReturnStatus() != 0) {
                OSUnlockMutex(lbl_8059C6D8);
                ok = 0;
            } else {
                goto sd_inc;
            }
        } else {
sd_inc:
            lbl_805A00AA = lbl_805A00AA + 1;
            OSUnlockMutex(lbl_8059C6D8);
            ok = 1;
        }
        if (ok == 0) {
            OSUnlockMutex(&lbl_80497768.m_mutex);
            return 7;
        }
        int index = arg->index;
        strcpy(path, "sd:");
        strcat(path, s_appFolder);
        strcat(path, srGetAppGamename());
        strcat(path, lbl_80423560[index]);
    }
    strcat(path, "/");
    strcat(path, arg->name);
    if (((gfFileIOHandle*)(self + 0x44))->del(path)) {
        while (!((gfFileIOHandle*)(self + 0x44))->isReady()) {
            OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
        }
        if (((gfFileIOHandle*)(self + 0x44))->getReturnStatus() == 0) {
            result = 0;
            fn_8003C4E4(self, 0, 0, 1);
        }
    }
    if (arg->mode == 0) {
        OSLockMutex(lbl_8059C6D4);
        if (lbl_805A00A8 != 0) {
            lbl_805A00A8 = lbl_805A00A8 - 1;
            if (lbl_805A00A8 == 0 && ((gfFileIOHandle*)(self + 0x4c))->unmountVF(0)) {
                while (!((gfFileIOHandle*)(self + 0x4c))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x4c))->getReturnStatus();
                lbl_805A00A8 = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D4);
    } else {
        OSLockMutex(lbl_8059C6D8);
        if (lbl_805A00AA != 0) {
            lbl_805A00AA = lbl_805A00AA - 1;
            if (lbl_805A00AA == 0 && ((gfFileIOHandle*)(self + 0x48))->unmountSD()) {
                while (!((gfFileIOHandle*)(self + 0x48))->isReady()) {
                    OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                }
                ((gfFileIOHandle*)(self + 0x48))->getReturnStatus();
                lbl_805A00AA = 0;
            }
        }
        OSUnlockMutex(lbl_8059C6D8);
        OSUnlockMutex(&lbl_80497768.m_mutex);
    }
    return result;
}
}

