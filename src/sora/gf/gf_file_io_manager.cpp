#define GF_FILE_IO_MANAGER_THREAD
#include <ut/ut_bit_array.h>
#include <gf/gf_file_io.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_file_io_request.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>
#include <new>
#include <gf/gf_heap_manager.h>
#include <revolution/DVD/dvdfatal.h>
#include <revolution/NAND/NANDCore.h>
#include <ip/ip_switch.h>
#include <nt/network.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <revolution/VF/d_vf.h>

extern "C" void fn_8001BBB8();
extern "C" s32 VFInitEx(void* buffer, u32 size);

extern "C" int fn_8001EC10(gfFileIORequest* req);
extern "C" int fn_8001D8E8(gfFileIORequest* req);
extern "C" void fn_8001DD0C(gfFileIORequest* req);
extern "C" int fn_8001F0D4(gfFileIORequest* req);
extern "C" int fn_8001E2F8(gfFileIORequest* req);
extern "C" int fn_8001EE94(gfFileIORequest* req);
extern "C" int fn_8001FDDC(gfFileIORequest* req);
extern "C" int fn_800207FC(gfFileIORequest* req);
extern "C" void fn_80142BF0(NetworkUserData* data, int value);

// HYPOTHESIS: the object a request notifies when it is done; the error messages of procRequest name the class. Its
// first word is 0x10000000 while the object is alive and 0x20000000 once it is destroyed.
class gfFileIONotify {
public:
    u32 m_state;
    virtual void notify(gfFileIORequest* req);
};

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

void gfFileIOManager::ipSwitchCallback() {
    ipSwitch::getInstance()->m_keyRecorder->addCallBack((ipKeyRecorder::CallBack*)&s_replayCallback);
}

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
                procRequest(request);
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

void gfFileIOThread::procRequest(gfFileIORequest* req) {
    req->m_isReady = 0;
    switch (req->m_kind) {
        case gfFileIORequest::Read:
            gfFileIO::readFile(req);
            break;
        case gfFileIORequest::Write:
            gfFileIO::writeFile(req);
            break;
        case gfFileIORequest::Del:
            fn_8001EC10(req);
            break;
        case gfFileIORequest::CreateDir:
            fn_8001D8E8(req);
            break;
        case gfFileIORequest::CreateVFSystemFile:
            gfFileIO::createVFSystemFile(req);
            break;
        case gfFileIORequest::MountVF:
            gfFileIO::mountVFSystemFile(req);
            break;
        case gfFileIORequest::UnmountVF:
            gfFileIO::unmountVFSystemFile(req);
            break;
        case gfFileIORequest::FormatVF:
            gfFileIO::formatVFSystemFile(req);
            break;
        case gfFileIORequest::MountSD:
            gfFileIO::mountSD(req);
            break;
        case gfFileIORequest::UnmountSD:
            gfFileIO::unmountSD(req);
            break;
        case 11:
            fn_8001DD0C(req);
            break;
        case gfFileIORequest::CheckFile:
            fn_8001F0D4(req);
            break;
        case gfFileIORequest::CheckDir:
            fn_8001E2F8(req);
            break;
        case gfFileIORequest::CheckFreeSize:
            fn_8001EE94(req);
            break;
        case gfFileIORequest::FindFirst:
            gfFileIO::findfirstFile(req);
            break;
        case gfFileIORequest::FindFileCount:
            fn_8001FDDC(req);
            break;
        case 18:
            gfFileIO::copyToNANDCache(req);
            break;
        case 19:
            fn_800207FC(req);
            break;
        case gfFileIORequest::WriteNAND:
            gfFileIO::writeNandCacheFileCRC(req);
            break;
    }
    req->unk17_b5 = true;
    if (!req->m_isCancelRequested && req->m_notifyCallback != NULL) {
        u32* words = static_cast<u32*>(req->m_notifyCallback);
        const u32& state = static_cast<u32>(words[0]);
        u32 vtable = words[1];
        u32 region = (vtable >> 24) & 0xF0;
        if (state == 0x10000000) {
            bool isValid = false;
            if (region == 0x90 || region == 0x80) {
                isValid = true;
            }
            if (!isValid) {
                OSReport("address:%x, address:%x, [%s] \n", vtable, region, req->m_filepath);
            }
            static_cast<gfFileIONotify*>(req->m_notifyCallback)->notify(req);
        } else if (state == 0x20000000) {
            OSReport(" <gfFileIONotify> allready destroyed address:%x, address:%x, [%s] \n", vtable, region, req->m_filepath);
        } else {
            OSReport(" <gfFileIONotify> ileagalstatus: address:%x, state:0x%08x [%s]\n", vtable, state, req->m_filepath);
        }
    }
    if (req->unk17_b1 && req->m_kind == gfFileIORequest::Read) {
        if (ipSwitch::getInstance()->m_source == 1) {
            fn_80142BF0(g_Network.unk34, req->m_crc16);
        }
    } else if (static_cast<const gfFileIORequest*>(req)->m_kind == gfFileIORequest::Read) {
        if (req->unk18_b7) {
            req->m_isReady = 1;
        }
        if (!req->unk18_b5) {
            req->m_isReady = 1;
        }
    } else {
        req->m_isReady = 1;
    }
    if (req->m_isCancelRequested) {
        if (req->m_kind == gfFileIORequest::Read && req->m_dest != NULL) {
            if (req->m_heap != NULL) {
                gfHeapManager::free(req->m_dest);
            }
            req->m_dest = NULL;
        }
        req->m_isCanceled = true;
        req->m_isReady = 1;
    }
}

bool gfFileIOManager::update() {
    if (m_state != 1) {
        return m_isIdle;
    }
    bool isIdle = true;
    OSLockMutex(&m_queue1->m_mtx);
    u16 count1 = m_queue1->m_queue->getCount();
    for (u32 i = 0; i < count1; i++) {
        gfFileIORequest* req = m_queue1->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read && req->unk17_b1) {
            if (m_syncCommands.m_count != 0) {
                for (u32 j = 0; j < m_syncCommands.m_count; j++) {
                    SyncCommand command = m_syncCommands.m_elements[j];
                    if (command.value == req->m_crc16) {
                        for (int k = j; k < m_syncCommands.m_count - 1; k++) {
                            m_syncCommands.m_elements[k] = m_syncCommands.m_elements[k + 1];
                        }
                        m_syncCommands.m_count--;
                        req->unk17_b0 = true;
                        break;
                    }
                }
            }
            if (req->unk17_b0) {
                isIdle = false;
                break;
            }
        }
    }
    OSUnlockMutex(&m_queue1->m_mtx);
    OSLockMutex(&m_queue2->m_mtx);
    u32 count2 = m_queue2->m_queue->getCount();
    for (u32 i = 0; count2 > i; i++) {
        gfFileIORequest* req = m_queue2->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read) {
            if (req->unk17_b1) {
                if (req->unk17_b0) {
                    req->m_isReady = 1;
                } else if (m_syncCommands.m_count != 0) {
                    for (u32 j = 0; j < m_syncCommands.m_count; j++) {
                        SyncCommand command = m_syncCommands.m_elements[j];
                        if (command.value == req->m_crc16) {
                            for (int k = j; k < m_syncCommands.m_count - 1; k++) {
                                m_syncCommands.m_elements[k] = m_syncCommands.m_elements[k + 1];
                            }
                            m_syncCommands.m_count--;
                            req->unk17_b0 = true;
                            req->m_isReady = 1;
                            break;
                        }
                    }
                }
            } else {
                req->m_isReady = 1;
            }
            if (req->m_isReady == 1) {
                if (req->unk18_b5) {
                    if (!req->unk18_b6) {
                        ipKeyRecorder* recorder = ipSwitch::getInstance()->m_keyRecorder;
                        if (recorder->m_mode == ipKeyRecorder::Recording) {
                            recorder->setSyncCommand(0, req->m_crc16);
                        }
                    }
                    req->unk18_b6 = true;
                }
                m_queue2->m_queue->remove(req);
                if (req->unk17_b2) {
                    freeRequest(req);
                }
                count2--;
                i--;
            }
        }
    }
    OSUnlockMutex(&m_queue2->m_mtx);
    m_isIdle = isIdle;
    return isIdle;
}
