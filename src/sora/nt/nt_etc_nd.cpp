#include <gf/gf_heap_manager.h>
#include <nt/nt_etc_nd.h>
#include <nt/nt_net_report.h>
#include <revolution/DWC/dwc_error.h>
#include <revolution/OS/OSHardware.h>
#include <types.h>

extern "C" {
int DWC_NdInitAsync(const char*, const char*);
int DWC_NdCleanupAsync();
int DWC_NdSetAttr(const char*, const char*, const char*);
int DWC_NdGetFileListNumAsync(int* count);
int DWC_NdGetFileListAsync(nteDLFileEntry* files, int offset, int count);
int DWC_NdGetFileAsync(nteDLFileEntry* file, void* buffer, u32 bufferSize);
int DWC_NdCancelAsync();
int DWC_NdGetProgress(s32* received, s32* total);
// HYPOTHESIS: the DWC Nd state poll (DWC_NdProcess-like); 2 = busy, 1/3 = done, 0/4 = error.
int fn_80355EFC();
}

// Shared net error state, defined in nt_base.cpp.
extern s32 lbl_805A03EC;
extern s32 lbl_805A03F0;
extern s32 lbl_805A03F4;
extern u8 lbl_805A03F8;

// DWC error code that only means the request was cancelled.
static const s32 NdErrorCancelled = -0x7940;
// Number of file list entries fetched by a download request.
static const int NdFileListMax = 20;

nteND::nteND(bool arg) {
    m_request = Request_None;
    m_progressReceived = 0;
    m_progressTotal = 0;
    m_cancelRequested = false;
    m_isStarted = false;
    m_isRunning = true;
    m_listener = NULL;
    unk358 = arg;
}

nteND::~nteND() {
    m_isRunning = false;
    bool isTerminated;
    while (isTerminated = OSIsThreadTerminated(&m_thread) == true, !isTerminated) {
        OSResumeThread(&m_thread);
        OSSleepTicks((s64)((OS_BUS_CLOCK_SPEED / 4) / 1000) * 15);
    }
    netReport("nteND : Terminated\n");
}

void nteND::run() {
    while (m_isRunning) {
        int error = 0;
        u32 size = 0;
        nteDLFileEntry* files = NULL;
        int request = Request_None;

        switch (m_request) {
        case Request_Startup:
            request = Request_Startup;
            if (_processAsync()) {
                m_isStarted = true;
            } else {
                _errorMonitor();
                if (DWC_NdCleanupAsync()) {
                    _processAsync();
                } else {
                    _errorMonitor();
                }
                error = -1;
            }
            break;
        case Request_Finish:
            request = Request_Finish;
            if (_processAsync()) {
                m_isStarted = false;
            } else {
                _errorMonitor();
                error = -1;
            }
            break;
        case Request_Download: {
            request = Request_Download;
            int fileCount = 0;
            if (!DWC_NdGetFileListNumAsync(&fileCount)) {
                netReport("FALSE  nteND:run() PROC_DOWNLOAD (DWC_NdGetFileListNumAsync()==false)\n");
                _errorMonitor();
                error = -1;
                break;
            }
            if (!_processAsync()) {
                netReport("FALSE  nteND:run() PROC_DOWNLOAD (_processAsync()==false (1))\n");
                _errorMonitor();
                error = -1;
                break;
            }
            if (fileCount == 0) {
                netReport("nteND : 読込みファイルが０\n");
                error = 71;
                break;
            }
            files = static_cast<nteDLFileEntry*>(
                gfHeapManager::alloc(Heaps::Network, sizeof(nteDLFileEntry) * NdFileListMax, 0x20));
            if (files == NULL) {
                netReport("FALSE  nteND:run() PROC_DOWNLOAD (gfMemAlloc()==NULL)\n");
                error = -1;
                break;
            }
            if (!DWC_NdGetFileListAsync(files, 0, NdFileListMax)) {
                netReport("FALSE  nteND:run() PROC_DOWNLOAD (DWC_NdGetFileListAsync()==false)\n");
                _errorMonitor();
                error = -1;
                break;
            }
            if (!_processAsync()) {
                netReport("FALSE  nteND:run() PROC_DOWNLOAD (_processAsync()==false (2))\n");
                _errorMonitor();
                error = -1;
                break;
            }
            void* buffer = NULL;
            u32 bufferSize = 0;
            int index = static_cast<nteNDListener*>(m_listener)->selectDLFile(files, fileCount, &buffer, &bufferSize);
            if (index < 0 || index >= fileCount) {
                netReport("nteND : ダウンロードしたいファイルがない!\n");
                error = 714;
                break;
            }
            if (buffer == NULL || files[index].size > bufferSize) {
                netReport("nteND : バッファが足りない!\n");
                error = 4971;
                break;
            }
            nteDLFileEntry* file = &files[index];
            if (!DWC_NdGetFileAsync(file, buffer, bufferSize)) {
                _errorMonitor();
                error = -1;
                break;
            }
            if (!_processAsync()) {
                _errorMonitor();
                error = -1;
                break;
            }
            size = file->size;
            break;
        }
        }

        m_request = Request_None;
        if (files != NULL) {
            gfHeapManager::free(files);
        }
        if (request != Request_None && m_listener != NULL) {
            static_cast<nteNDListener*>(m_listener)->notifyDoneNDProc(request, error, size);
            m_listener = NULL;
        }
        if (!m_isRunning) {
            break;
        }
        netReport("nteND : suspend\n");
        OSSuspendThread(&m_thread);
        netReport("nteND : wakeup\n");
    }
    netReport("nteND :run_exit\n");
}

bool nteND::startupND(void* listener, const char* arg2, const char* arg3) {
    if (m_isStarted)
        return true;
    if (!listener)
        return false;
    if (!m_isRunning)
        return false;
    while (!isIdle()) {
        OSSleepTicks((s64)((OS_BUS_CLOCK_SPEED / 4) / 1000) * 15);
    }
    if (!DWC_NdInitAsync(arg2, arg3)) {
        _errorMonitor();
        return false;
    }
    m_listener = listener;
    m_request = Request_Startup;
    OSResumeThread(&m_thread);
    return true;
}

bool nteND::finishND(void* listener) {
    if (!listener)
        return false;
    if (!m_isRunning)
        return false;
    while (!isIdle()) {
        OSSleepTicks((s64)((OS_BUS_CLOCK_SPEED / 4) / 1000) * 15);
    }
    if (!DWC_NdCleanupAsync()) {
        _errorMonitor();
        return false;
    }
    m_listener = listener;
    m_request = Request_Finish;
    OSResumeThread(&m_thread);
    return true;
}

bool nteND::download(void* listener, const char* arg2, const char* arg3, const char* arg4) {
    if (!listener)
        return false;
    if (!m_isRunning)
        return false;
    while (!isIdle()) {
        OSSleepTicks((s64)((OS_BUS_CLOCK_SPEED / 4) / 1000) * 15);
    }
    if (!DWC_NdSetAttr(arg2, arg3, arg4)) {
        netReport("FALSE  nteND:download() キャンセルしました (DWC_NdSetAttr()==false)\n");
        _errorMonitor();
        return false;
    }
    m_cancelRequested = false;
    m_listener = listener;
    m_request = Request_Download;
    m_progressReceived = 0;
    m_progressTotal = 0;
    OSResumeThread(&m_thread);
    return true;
}

// BYTES: the original calls _processAsync out of line from run(); -ipa file would inline it.
#pragma push
#pragma dont_inline on
bool nteND::_processAsync() {
    do {
        switch (fn_80355EFC()) {
        case 0:
        case 4:
            return false;
        case 1:
        case 3:
            return true;
        case 2:
            if (m_request == Request_Download) {
                if (m_cancelRequested) {
                    if (!DWC_NdCancelAsync())
                        return false;
                } else {
                    s32 received;
                    s32 total;
                    if (DWC_NdGetProgress(&received, &total)) {
                        m_progressReceived = received;
                        m_progressTotal = total;
                    }
                }
            }
            break;
        }
        OSSleepTicks((s64)((OS_BUS_CLOCK_SPEED / 4) / 1000) * 15);
    } while (m_isRunning);

    return false;
}
#pragma pop

bool nteND::_errorMonitor() {
    s32 errorCode;
    s32 errorType;
    s32 result = 0;

    if (unk358) {
        result = lbl_805A03EC;
        errorCode = -lbl_805A03F0;
        errorType = lbl_805A03F4;
        if (lbl_805A03F8) {
            lbl_805A03F8 = 0;
            m_progressReceived = 0;
            m_progressTotal = 0;
            // BYTES: the original string ends in a literal "n" (no newline).
            netReport("nteND : キャンセルしましたn");
            return true;
        }
    }
    if (result == 0)
        result = DWC_GetLastErrorEx(&errorCode, &errorType);
    if (result == 0)
        return true;
    if (errorCode == NdErrorCancelled) {
        m_progressReceived = 0;
        m_progressTotal = 0;
        netReport("nteND : キャンセルしましたn");
        DWC_ClearError();
        return true;
    }
    if (m_errorListener != NULL) {
        if (errorCode < 0)
            errorCode = -errorCode;
        m_errorListener->showError(errorCode, errorType);
    }
    if (!unk358)
        DWC_ClearError();
    return false;
}
