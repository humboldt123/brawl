#include <ut/ut_bit_array.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_file_io_request.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>
#include <new>
#include <gf/gf_heap_manager.h>
#include <gf/gf_file_io.h>
#include <ip/ip_switch.h>
#include <revolution/OS/OSError.h>
#include <revolution/DVD/dvdfatal.h>
#include <revolution/NAND/NANDCore.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <revolution/VF/d_vf.h>

extern "C" void fn_8001BBB8();
extern "C" s32 VFInitEx(void* buffer, u32 size);

// HYPOTHESIS: name; the replay key recorder notifies this object of sync commands.
static gfFileIOReplayCallback s_replayCallback;

int gfFileIOReplayCallback::notify_SyncCommand(u8 command, u16 value) {
    if (command != 0) {
        return 0;
    }
    g_gfFileIOManager->callback(command, value);
    return 1;
}

gfFileIOManager::gfFileIOManager() : m_state(0), m_thread(NULL), m_queue1(NULL), m_requestPool(NULL) {
    unk98 = false;
    m_isIdle = false;
    unk98_b5 = false;
    unk98_b4 = true;
    g_gfFileIOManager = this;
    char homeDir[0x40];
    NANDGetHomeDir(homeDir);
    fn_8001BBB8();
    if (VFIsAvailable() == 0) {
        VFInitEx(gfHeapManager::alloc(Heaps::SystemFW, 0x4000), 0x4000);
    }
    m_requestPool = new (Heaps::SystemFW) gfFileIORequestPool;
    m_queue1 = new (Heaps::SystemFW) gfFileIORequestQueue;
    m_queue2 = new (Heaps::SystemFW) gfFileIORequestQueue;
    m_thread = new (Heaps::SystemFW) gfFileIOThread;
    m_thread->resume();
    unk98_b5 = true;
    DVDSetAutoFatalMessaging(FALSE);
    m_state = 1;
}

gfFileIOManager* gfFileIOManager::create() {
    new (Heaps::SystemFW) gfFileIOManager;
    return g_gfFileIOManager;
}

void gfFileIOManager::syncCallback(u8 command, u16 value) {
    g_gfFileIOManager->callback(command, value);
}

void gfFileIOManager::push(gfFileIORequest* req) {
    m_queue1->push(req);
}

gfFileIORequest* gfFileIOManager::allocRequest() {
    gfFileIORequestPool* pool = m_requestPool;
    gfFileIORequest* req;
    if (pool->m_usedBits->hasUnsetBit()) {
        s32 idx = pool->m_usedBits->getUnsetBit();
        pool->m_usedBits->m_bits[idx >> 5] |= 1 << (idx & 0x1F);
        req = &pool->m_requests[idx];
    } else {
        req = NULL;
    }
    gfFileIORequest* result = NULL;
    if (req != NULL) {
        result = new (req) gfFileIORequest;
    }
    return result;
}

bool gfFileIOManager::freeRequest(gfFileIORequest* req) {
    if (!m_queue1->remove(req)) {
        m_queue2->remove(req);
    }
    gfFileIORequestPool* pool = m_requestPool;
    s32 idx = req - pool->m_requests;
    pool->m_usedBits->m_bits[idx >> 5] &= ~(1 << (idx & 0x1F));
    req->~gfFileIORequest();
    return true;
}

void gfFileIOManager::setSyncMode(bool enable) {
    unk98 = enable;
    m_syncCommands.clear();
    if (!unk98) {
        OSLockMutex(&m_queue1->m_mtx);
        u16 count1 = m_queue1->m_queue->getCount();
        for (u32 i = 0; i < count1; i++) {
            gfFileIORequest* req = m_queue1->m_queue->get(i);
            if (req->m_kind == gfFileIORequest::Read) {
                req->unk17_b1 = 0;
            }
        }
        OSUnlockMutex(&m_queue1->m_mtx);
        OSLockMutex(&m_queue2->m_mtx);
        u16 count2 = m_queue2->m_queue->getCount();
        for (u32 j = 0; j < count2; j++) {
            gfFileIORequest* req = m_queue2->m_queue->get(j);
            if (req->m_kind == gfFileIORequest::Read) {
                req->unk17_b1 = 0;
            }
        }
        OSUnlockMutex(&m_queue2->m_mtx);
    }
}

// A sync command from the replay recorder: marks the pending read request with the matching checksum as released, or
// queues the command when no such request exists yet.
void gfFileIOManager::callback(u8 command, u16 value) {
    bool found = false;
    OSLockMutex(&m_queue1->m_mtx);
    u16 count1 = m_queue1->m_queue->getCount();
    for (u32 i = 0; i < count1; i++) {
        gfFileIORequest* req = m_queue1->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read && req->unk17_b1 && req->m_crc16 == value) {
            req->unk17_b0 = 1;
            found = true;
            break;
        }
    }
    OSUnlockMutex(&m_queue1->m_mtx);
    if (!found) {
        OSLockMutex(&m_queue2->m_mtx);
        u16 count2 = m_queue2->m_queue->getCount();
        for (u32 i = 0; i < count2; i++) {
            gfFileIORequest* req = m_queue2->m_queue->get(i);
            if (req->m_kind == gfFileIORequest::Read && req->unk17_b1 && req->m_crc16 == value) {
                req->unk17_b0 = 1;
                found = true;
                break;
            }
        }
        OSUnlockMutex(&m_queue2->m_mtx);
        if (!found && m_syncCommands.hasSpace()) {
            m_syncCommands.push(command, value);
        }
    }
}

// HYPOTHESIS: the completion callback of a request: a magic word ahead of the vtable tells a live object (0x10000000)
// from a destroyed one (0x20000000). Names are from the report strings.
struct gfFileIONotifyHeader {
    u32 m_magic;
};
struct gfFileIONotify : public gfFileIONotifyHeader {
    virtual void notify(gfFileIORequest* request);
};

// HYPOTHESIS: the top byte of an address in MEM1 or MEM2.
static inline bool isMemoryRegion(u32 region) {
    return region == 0x90 || region == 0x80;
}

extern "C" {
int fn_800207FC(gfFileIORequest* request);
int fn_8001D8E8(gfFileIORequest* request);
int fn_8001DD0C(gfFileIORequest* request);
int fn_8001E2F8(gfFileIORequest* request);
int fn_8001EC10(gfFileIORequest* request);
int fn_8001EE94(gfFileIORequest* request);
int fn_8001F0D4(gfFileIORequest* request);
int fn_8001FDDC(gfFileIORequest* request);
void fn_80142BF0(void* netBuf, int crc);
extern char g_Network[];
}

// HYPOTHESIS: the request executor of the file thread: runs one request, calls its callback and marks it done.
// Map name gfFileIOThread::procRequest.
extern "C" void fn_80022790(gfFileIOThread* thread, gfFileIORequest* request) {
    request->m_isReady = 0;
    switch (request->m_kind) {
    case gfFileIORequest::Read:
        gfFileIO::readFile(request);
        break;
    case gfFileIORequest::Write:
        gfFileIO::writeFile(request);
        break;
    case gfFileIORequest::Del:
        fn_8001EC10(request);
        break;
    case gfFileIORequest::CreateDir:
        fn_8001D8E8(request);
        break;
    case gfFileIORequest::CreateVFSystemFile:
        gfFileIO::createVFSystemFile(request);
        break;
    case gfFileIORequest::MountVF:
        gfFileIO::mountVFSystemFile(request);
        break;
    case gfFileIORequest::UnmountVF:
        gfFileIO::unmountVFSystemFile(request);
        break;
    case gfFileIORequest::FormatVF:
        gfFileIO::formatVFSystemFile(request);
        break;
    case gfFileIORequest::MountSD:
        gfFileIO::mountSD(request);
        break;
    case gfFileIORequest::UnmountSD:
        gfFileIO::unmountSD(request);
        break;
    case 11:
        fn_8001DD0C(request);
        break;
    case gfFileIORequest::CheckFile:
        fn_8001F0D4(request);
        break;
    case gfFileIORequest::CheckDir:
        fn_8001E2F8(request);
        break;
    case gfFileIORequest::CheckFreeSize:
        fn_8001EE94(request);
        break;
    case gfFileIORequest::FindFirst:
        gfFileIO::findfirstFile(request);
        break;
    case gfFileIORequest::FindFileCount:
        fn_8001FDDC(request);
        break;
    case 18:
        gfFileIO::copyToNANDCache(request);
        break;
    case 19:
        fn_800207FC(request);
        break;
    case gfFileIORequest::WriteNAND:
        gfFileIO::writeNandCacheFileCRC(request);
        break;
    }
    request->unk17_b5 = true;
    if (!request->m_isCancelRequested) {
        gfFileIONotify* notify = static_cast<gfFileIONotify*>(request->m_notifyCallback);
        if (notify != NULL) {
            u32 magic = notify->m_magic;
            u32 vtable = reinterpret_cast<u32*>(notify)[1];
            u32 region = (vtable & 0xF0000000) >> 24;
            if (magic == 0x10000000) {
                if (!isMemoryRegion(region)) {
                    OSReport("address:%x, address:%x, [%s] \n", vtable, region,
                             request->m_filepath);
                }
                static_cast<gfFileIONotify*>(request->m_notifyCallback)->notify(request);
            } else if (magic == 0x20000000) {
                OSReport(" <gfFileIONotify> allready destroyed address:%x, address:%x, [%s] \n", vtable,
                         region, request->m_filepath);
            } else {
                OSReport(" <gfFileIONotify> ileagalstatus: address:%x, state:0x%08x [%s]\n", vtable, magic,
                         request->m_filepath);
            }
        }
    }
    if (request->unk17_b1 && request->m_kind == gfFileIORequest::Read) {
        if (ipSwitch::getInstance()->m_source == 1) {
            fn_80142BF0(*reinterpret_cast<void**>(g_Network + 0x34), request->m_crc16);
        }
    } else if (request->m_kind == gfFileIORequest::Read) {
        if (request->unk18_b7) {
            request->m_isReady = 1;
        }
        if (!request->unk18_b5) {
            request->m_isReady = 1;
        }
    } else {
        request->m_isReady = 1;
    }
    if (request->m_isCancelRequested) {
        if (request->m_kind == gfFileIORequest::Read && request->m_dest != NULL) {
            if (request->m_heap != NULL) {
                gfHeapManager::free(request->m_dest);
            }
            request->m_dest = NULL;
        }
        request->m_isCanceled = true;
        request->m_isReady = 1;
    }
}

// The loop of the file thread: it takes the next request of the first queue (when the manager is replaying, the first
// one that does not wait for its sync command), runs it, moves a finished read to the second queue and takes it off.
void gfFileIOThread::run() {
    gfFileIOManager* manager = g_gfFileIOManager;
    gfFileIORequestQueue* queue = manager->m_queue1;
    while (true) {
        gfFileIORequest* request = NULL;
        if (!queue->isEmpty() && manager->unk98_b5) {
            bool found = false;
            if (manager->unk98_b4 == 1) {
                for (u32 i = 0; i < queue->getCount(); i++) {
                    request = queue->get(i);
                }
                for (u32 i = 0; i < queue->getCount(); i++) {
                    request = queue->get(i);
                    if (!request->unk18_b4) {
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                request = queue->front();
            }
            if (request->m_isCancelRequested) {
                request->m_isCanceled = true;
                request->m_isReady = 1;
            } else {
                fn_80022790(this, request);
                if (request->m_kind == gfFileIORequest::Read && !request->unk18_b7) {
                    manager->m_queue2->push(request);
                }
                if (request->m_isCancelRequested) {
                    request->m_isCanceled = true;
                }
            }
            if (!found) {
                queue->pop();
            } else {
                queue->remove(request);
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        } else {
            OSSleepTicks(OS_MSEC_TO_TICKS(8LL));
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_80022DE4 {

extern "C" void fn_8004B780(void*, void*);
extern "C" void* lbl_8059FFF0;

// TODO: clean up, give variables real names
extern "C" void fn_80022DE4() {
    fn_8004B780(ipSwitch::getInstance()->m_keyRecorder, &lbl_8059FFF0);
}
}

