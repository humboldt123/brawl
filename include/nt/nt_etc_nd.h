#pragma once

#include <gf/gf_thread.h>
#include <types.h>

// The DWC NAND-download (Nd) file list entry, laid out as in the DWC Nd SDK (DWC_ND_FILENAME_LEN 32,
// DWC_ND_EXPLAIN_LEN 50, DWC_ND_PARAM_LEN 10); the name is from the parameter of nteCheckData::selectDLFile. 0xB0 bytes each (nteND::run allocates 20 in 0xDC0).
struct nteDLFileEntry {
    char name[32 + 1];
    u16 explain[50 + 1];
    char param1[10 + 1];
    char param2[10 + 1];
    char param3[10 + 1];
    u32 size; // compared with the destination buffer size before DWC_NdGetFileAsync
};
static_assert(sizeof(nteDLFileEntry) == 0xB0, "nteDLFileEntry size");

// HYPOTHESIS: the name of the request owner's interface (the method names are nteCheckData's); nteND::run calls slot 0 when a request ends and
// slot 1 to pick the file to download (it returns an index and fills the destination buffer).
class nteNDListener {
public:
    virtual void notifyDoneNDProc(s32 request, s32 error, u32 size) = 0;
    virtual s32 selectDLFile(nteDLFileEntry* files, s32 count, void** buffer, u32* bufferSize) = 0;
};

// HYPOTHESIS: the name of the error owner's interface; nteND::_errorMonitor passes it the DWC error.
class nteNDErrorListener {
public:
    virtual void showError(s32 errorCode, s32 errorType) = 0;
};

class nteND : public gfThread {
public:
    // Requests handed to the worker thread (nteND::run switch).
    enum Request {
        Request_None = 0,
        Request_Startup = 1,
        Request_Finish = 2,
        Request_Download = 3,
    };

    int m_request;
    // Bytes received / total from DWC_NdGetProgress while a download runs.
    s32 m_progressReceived;
    s32 m_progressTotal;
    bool m_cancelRequested;
    bool m_isStarted;
    bool m_isRunning;
    // The request owner (an nteNDListener); the public API takes it as void*.
    void* m_listener;
    nteNDErrorListener* m_errorListener;
    // HYPOTHESIS: set when the shared net error state (nt_base) is checked before the DWC error.
    bool unk358;

    explicit nteND(bool);
    ~nteND();
    virtual void run();
    // HYPOTHESIS: callback parameter types are unknown; strings pass to DWC.
    bool startupND(void*, const char*, const char*);
    bool finishND(void*);
    bool download(void*, const char*, const char*, const char*);
    bool _processAsync();
    bool _errorMonitor();

    // HYPOTHESIS: no request is pending and the worker thread is parked.
    bool isIdle() {
        bool suspended;
        return m_request == Request_None && (suspended = OSIsThreadSuspended(&m_thread) == true, suspended);
    }
};
