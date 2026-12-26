#pragma once

#include <StaticAssert.h>
#include <gf/gf_thread.h>
#include <nt/nt_etc_nd.h>
#include <types.h>

class gfCollectionIO;

// Downloads the distributed settings and the delivered files (snapshots, replays and stages) after the login, once a day.
// HYPOTHESIS: the names of the fields.
class nteCheckData : public gfThread, public nteNDErrorListener, public nteNDListener {
public:
    enum Mode {
        Mode_None,
        Mode_Setting,
        Mode_Deliv,
    };

    bool m_isFinished;              // 0x348
    s32 m_result;                   // 0x34C 0: everything was downloaded
    Heaps::HeapType m_heap;         // 0x350
    s32 m_mode;                     // 0x354 what is being downloaded
    void* m_buffer;                 // 0x358 the file, still encrypted
    bool m_isDownloaded;            // 0x35C the download of the current mode is over
    u32 m_timeout;                  // 0x360 in milliseconds; 0: no limit
    s64 m_lastDownload;             // 0x368
    gfCollectionIO* m_collectionIO; // 0x370
    bool m_isIdle;                  // 0x374
    nteND* m_nd;                    // 0x378
    bool m_isCancelled;             // 0x37C
    bool m_isSettingWanted;         // 0x37D
    bool m_isDelivWanted;           // 0x37E

    // HYPOTHESIS: when set, every file on the server counts as new.
    static bool s_ignoreLastDownload;

    nteCheckData(Heaps::HeapType heap);
    ~nteCheckData();
    virtual void run();
    bool startProc();
    virtual void showError(s32 errorCode, s32 errorType);
    virtual void notifyDoneNDProc(s32 request, s32 error, u32 size);
    // Returns the index of the chosen file or -1.
    virtual s32 selectDLFile(nteDLFileEntry* files, s32 count, void** outBuffer, u32* outSize);
    bool _reflectSetting(void* data, u32 size);
    bool _storeDelivData(void* data, u32 size);

    bool isTerminated() { return OSIsThreadTerminated(&m_thread) == true; }
};
static_assert(sizeof(nteCheckData) == 0x380, "Class is the wrong size!");
