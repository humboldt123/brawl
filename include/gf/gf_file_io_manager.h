// Local BrawlHeaders shadow: declare the verified replay synchronization API.
#pragma once

#include <StaticAssert.h>
#include <gf/gf_thread.h>
#include <gf/gf_file_io_request.h>
#include <gf/gf_heap_manager.h>
#include <ut/ut_bit_array.h>
#include <types.h>

// The fixed set of requests the manager hands out: a bit set of the ones in use and the request storage.
// HYPOTHESIS: names; the pool reserves 0x80 requests of 0xA4 bytes after a bit set of 0x14 bytes.
struct gfFileIORequestPool {
    s32 unk0;
    utBitArray* m_usedBits;
    gfFileIORequest* m_requests;

    gfFileIORequestPool() {
        unk0 = 0x80;
        utBitArray* bits = static_cast<utBitArray*>(gfHeapManager::alloc(Heaps::SystemFW, 0x5214));
        if (bits) {
            bits->m_count = 0x80;
            bits->clear();
        }
        m_usedBits = bits;
        m_requests = reinterpret_cast<gfFileIORequest*>(&bits->m_bits[4]);
    }
};

// HYPOTHESIS: the worker thread of the manager; run takes the requests off the first queue.
class gfFileIOThread : public gfThread {
public:
    bool m_unk340 : 1;
    u8 unk341[7];

    gfFileIOThread() : gfThread(this, 0xF, 0x3000, Heaps::SystemFW) {
        m_unk340 = false;
    }
    virtual void run();
    void procRequest(gfFileIORequest* request);
};
static_assert(sizeof(gfFileIOThread) == 0x348, "Class is the wrong size!");

class gfFileIOManager {
public:
    s32 m_state; // HYPOTHESIS: 1 once the manager is running
    gfThread* m_thread;
    gfFileIORequestQueue* m_queue1;
    gfFileIORequestQueue* m_queue2;
    gfFileIORequestPool* m_requestPool; // 0x10
    // HYPOTHESIS: sync commands that arrived before their read request.
    struct SyncCommand {
        u8 command;
        u8 unk1;
        u16 value;
    };
    // HYPOTHESIS: a fixed queue like utQueue, whose capacity field is read at run time and whose elements are structs
    // that the generic utQueue (elements assigned from 0) cannot hold.
    struct SyncCommandQueue {
        u16 m_size;
        u16 m_count;
        SyncCommand m_elements[32];

        SyncCommandQueue() {
            m_size = 32;
            m_count = 0;
            SyncCommand* p = m_elements;
            do {
                p->command = 0;
                p->unk1 = 0;
                p->value = 0;
                p++;
            } while (p < m_elements + 32);
        }
        void clear() { m_count = 0; }
        bool hasSpace() const { return m_size - m_count > 0; }
        void push(u8 command, u16 value) {
            SyncCommand& element = m_elements[m_count++];
            element.command = command;
            element.unk1 = value;
            element.value = value;
        }
        u32 getCount() const { return m_count; }
        bool isEmpty() const { return m_count == 0; }
        SyncCommand get(int i) const { return m_elements[i]; }
        void removeAt(int i) {
            for (; i < m_count - 1; i++) {
                m_elements[i].command = m_elements[i + 1].command;
                m_elements[i].unk1 = m_elements[i + 1].unk1;
                m_elements[i].value = m_elements[i + 1].value;
            }
            m_count = m_count - 1;
        }
    };
    SyncCommandQueue m_syncCommands; // 0x14
    bool unk98 : 1;
    bool m_isIdle : 1;   // HYPOTHESIS: 0x40, result of update
    bool unk98_b5 : 1;   // HYPOTHESIS
    bool unk98_b4 : 1;   // HYPOTHESIS
    u8 unk99[0x3];
public:
    u32 getNumActiveRequests() { return m_queue1->getSize(); };

    void setSyncMode(bool enable);

    gfFileIORequest* allocRequest();
    bool freeRequest(gfFileIORequest* req);
    void push(gfFileIORequest* req);
    gfFileIOManager();
    static gfFileIOManager* create();
    static void syncCallback(u8 command, u16 value);
    void callback(u8 command, u16 value);
    static void ipSwitchCallback();
    // HYPOTHESIS: takes the finished read requests off the second queue; true when no request still waits for its command.
    bool update();
};
static_assert(sizeof(gfFileIOManager) == 0x9c, "Wrong size for class!");

extern gfFileIOManager* g_gfFileIOManager;

class IKeyRecord_SyncCommandCallback {
public:
    virtual int notify_SyncCommand(u8 command, u16 value) = 0;
};

class gfFileIOReplayCallback : public IKeyRecord_SyncCommandCallback {
public:
    virtual int notify_SyncCommand(u8 command, u16 value);
};
