#pragma once
// Local BrawlHeaders shadow: input-product, stop and exit callbacks, local packet size API and
// the AID/user-id accessors used by the online menu task.

#include <StaticAssert.h>
#include <nt/d_net_connect.h>
#include <nt/etc/nt_etc_dwc.h>
#include <nt/nt_report.h>
#include <DWC.h>
#include <NHTTP.h>
#include <types.h>

struct NetworkUserData;

class NtMatching;
class NtTr;

// HYPOTHESIS: the sync ring owns this NtBuffer extension at offset 0x22C.
struct NtBufferWork : NtBuffer {
    s32 m_ringCapacity;
    s32 m_ringStride;
    s32 m_ringRead;
    s32 m_ringWrite;

    ~NtBufferWork() {
        if (!unkC && m_buf)
            gfHeapManager::free(m_buf);
        m_buf = nullptr;
        m_size = 0;
        unk8 = 0;
        m_ringCapacity = 0;
        m_ringStride = 0;
        m_ringRead = 0;
        m_ringWrite = 0;
    }
};
static_assert(sizeof(NtBufferWork) == 0x24, "Class is the wrong size!");

// HYPOTHESIS: this derived buffer owns the OSMutex initialized at offset 0x17C.
struct NtBufferMutex : NtBuffer {
    OSMutex m_mutex;
};

class NtShared {
public:
    NtShared();
    void init(); // name from the map
    ~NtShared();
    typedef void (*ntPutProductDataCallback_t)(void**, u32*);
    typedef void (*ntConsumedDataCallback_t)(const u16*);
    static void ntSetPutProductDataCallback(ntPutProductDataCallback_t cb);
    static void ntDecodeCmd(u8 aid, u8* buffer, int size);
#ifdef NT_SHARED_SYNC_LAYOUT
    static void ntSetConsumedDataCallback(ntConsumedDataCallback_t cb);
#else
    static void ntSetConsumedDataCallback(ntConsumedDataCallback_t cb) {
        NtConsumedDataCallback = cb;
    }
#endif
    // HYPOTHESIS: the parameter lists come from the nt_sync call sites of the stored pointers;
    // the storage names follow NtConsumedDataCallback.
    typedef void (*ntStopCallback_t)(u16, u8);
    // HYPOTHESIS: the original calls the setters out of line.
    static void ntSetStopCallback(ntStopCallback_t cb) __attribute__((never_inline));
    typedef void (*ntExitCallback_t)(u8, u16, u8);
    static void ntSetExitCallback(ntExitCallback_t cb) __attribute__((never_inline));
    // HYPOTHESIS: the parameter lists come from the register use in st_operator_network.
    static void ntStartSync(NetworkUserData* data);
    static bool ntRequestStop(NetworkUserData* data, u8 arg);
    static bool ntRequestExit(NetworkUserData* data, u8 arg);
    void ntCalcSRTT();
    // HYPOTHESIS: false starts a fresh request; true reuses the current tail.
    int ntCmdRequestSync(bool reuseTail);
#ifdef NT_SHARED_SYNC_LAYOUT
    // HYPOTHESIS: control packet header, two type bits over six payload bits.
    struct SyncPacket {
        u8 m_type : 2;
        u8 m_low6 : 6;
        u8 m_byte1;
        u8 m_byte2;
    };
    // HYPOTHESIS: the state of one console in a request node.
    struct SyncInfo {
        u8 m_mask;
        u8 m_priority;
        char _pad2[2];
        s32 m_data;
        u8 m_state;
        u8 m_result;
        u16 m_unkA;
        u32 m_unkC;
        u32 m_unk10;
        u32 m_unk14;
    };
    struct SyncRequestNode {
        s32 m_command;
        SyncRequestNode* m_next;
        SyncRequestNode* m_previous;
        u8 m_active;
        u8 m_priority;
        u16 m_sequence;
        SyncPacket m_packet;
        char _pad13;
        SyncInfo m_players[4];
        u8* m_unk74;
    };
    static_assert(sizeof(SyncRequestNode) == 0x78, "Class is the wrong size!");
    bool ntDeleteSession(SyncRequestNode* request);
    union SyncCommandFlags {
        u8 m_byte;
        struct Bits {
            u8 m_flags : 6;
            u8 m_low : 2;
        } m_bits;
    };
    struct SyncCommandPacket {
        u8 m_byte0;
        u8 m_byte1;
        SyncCommandFlags m_byte2;
        u8 m_byte3;
        u8 m_bytes4To19[0x10];
        f32 m_unk14;
    };
    static_assert(sizeof(SyncCommandPacket) == 0x18, "Class is the wrong size!");

    // HYPOTHESIS: these are the owned NtBuffer members torn down by the nt_sync destructor.
    void* m_vtable;
    void (*m_unk4)(u8 aid, u8* buffer, s32 size);
    char _pad8[9];
    u8 m_unk11;
    u8 m_unk12;
    u8 m_unk13;
    u8 m_requestCount;
    u8 m_unk15;
    u8 m_unk16;
    char _pad17;
    f32 m_unk18;
    f32 m_unk1C;
    SyncRequestNode* m_nodeStorage;
    char _pad24[0x14];
    NtBuffer m_unk38;
    s32 m_unk4C;
    s32 m_unk50;
    s32 m_unk54;
    NtBuffer m_unk58[4];
    s32 m_status;
    u8 m_unkAC;
    char _padAD[3];
    // HYPOTHESIS: per-player sync state, four entries of 0x20 bytes starting at 0xB0.
    struct SyncPeer {
        s8 m_active;
        u8 m_value;
        u8 m_unk2;
        u8 m_unk3;
        u16 m_unk4;
        char _pad6[2];
        f32 m_roundTripTime;
        f32 m_unkC;
        char _pad10[8];
        u32 m_unk18;
        u16 m_unk1C;
        u16 m_unk1E;
    };
    SyncPeer m_peers[4];
    s32 m_unk130;
    s32 m_unk134;
    s32 m_unk138;
    s32 m_unk13C;
    u16 m_unk140;
    u16 m_syncSequence;
    u16 m_unk144;
    u16 m_unk146;
    u16 m_unk148;
    char _pad14A[2];
    u32 m_unk14C;
    NtBuffer m_unk150;
    s32 m_unk164;
    NtBufferMutex m_unk168;
    u32 m_unk194;
    u32 m_unk198_b0 : 8;
    u32 m_unk198_b8 : 24;
    char _pad19C[0xB];
    s8 m_unk1A7;
    char _pad1A8;
    u8 m_unk1A9;
    u8 m_unk1AA;
    char _pad1AB[2];
    u8 m_unk1AD;
    char _pad1AE[2];
    s32 m_unk1B0;
    // HYPOTHESIS: smoothed round-trip time in ticks (fn_80140C84) and its last change.
    u32 m_unk1B4;
    s32 m_unk1B8;
    u8 m_unk1BC;
    char _pad1BD;
    u16 m_unk1BE;
    u32 m_unk1C0;
    s32 m_unk1C4;
    s32 m_unk1C8;
    s32 m_unk1CC;
    s32 m_unk1D0;
    s32 m_unk1D4;
    // HYPOTHESIS: packed state word at 0x1D8.
    union {
        struct {
            bool m_closeWaitFlag : 1;
            s32 m_state : 8;
            u32 m_rest : 23;
        };
        struct {
            u8 _pad1D8[2];
            u8 m_closeWait;
            u8 _pad1DB;
        };
    };
    s32 m_closeWaitFrames;
    s32 m_unk1E0;
    void ntSetCloseWait(u16 unused, u8 closeWait);
    // HYPOTHESIS: u16 and the pending load-sync ring buffer at 0x22C.
    u16 m_unk1E4;
    char _pad1E6[2];
    s32 m_unk1E8;
    s32 m_unk1EC;
    s32 m_unk1F0;
    f32 m_unk1F4;
    f32 m_unk1F8;
    f32 m_unk1FC;
    f32 m_unk200;
    f32 m_unk204;
    f32 m_unk208;
    f32 m_unk20C;
    f32 m_unk210;
    f32 m_unk214;
    f32 m_unk218;
    f32 m_unk21C;
    f32 m_unk220;
    f32 m_unk224;
    f32 m_unk228;
    NtBufferWork m_ringBuffer;
    // HYPOTHESIS: a pending gfFileIOManager sync: the consoles that reported it (one bit per AID), its round and id
    // (ntRecvSyncLoadData releases it through gfFileIOManager::syncCallback once every active console has reported).
    struct FileSyncEntry {
        u8 m_mask;
        u8 m_round;
        u16 m_id;
        u32 m_unk4;
    };
    FileSyncEntry m_fileSyncs[0x40];
    SyncRequestNode* m_head;
    SyncRequestNode* m_tail;
    SyncRequestNode* m_freeList;
    void ntProductMakeControlSignal(u16 seq, SyncPacket* packet, SyncInfo* info);
    void ntBufferControl();
    // HYPOTHESIS: the flag also restores the round-trip times of the consoles.
    void resetSequence(u16 sequence, int resetRoundTripTime);
    void create(s32 size);
    static int ntCollectData(u8 aid, s32 size, u8* buffer);
    void ntConsumeData();
    void ntProductData();
    void ntRecvSyncLoadData(u8 aid, u16 id, u32 arg, u16 frame);
#endif
private:
#ifdef NT_SHARED_SYNC_LAYOUT
    // HYPOTHESIS: the callers pass the sequence (and the size of the consumed data) as well; the callbacks leave them out.
    static void (*NtPutProductDataCallback)(void**, u32*, u16);
    static void (*NtConsumedDataCallback)(const u16*, u32, u16);
#else
    static ntPutProductDataCallback_t NtPutProductDataCallback;
    static ntConsumedDataCallback_t NtConsumedDataCallback;
#endif
    static ntStopCallback_t NtStopCallback;
    static ntExitCallback_t NtExitCallback;
};
#ifdef NT_SHARED_SYNC_LAYOUT
static_assert(sizeof(NtShared) == 0x45C, "Class is the wrong size!");
#endif
// TODO size

// HYPOTHESIS: own and parent AIDs of the current session (0xFF when unset).
extern u8 lbl_8059E742;
extern u8 lbl_8059E745;

// HYPOTHESIS: per-session DWC user data; only the user id is known.
struct NetworkUserData {
    union {
        char unk0[0x3440];
        struct {
            char _padA8[0xA8];
            int unkA8;
            char _padAC[0x134];
            int unk1E0;
        };
    };
    u64 m_userId;
#ifdef MU_WIFI_INTERFACE_TASK_INTERNAL
    // HYPOTHESIS: a 32-bit id the interface task widens into its AID info.
    s32 unk3448;
#endif
};

class Network : public NtBase {
public:
    // HYPOTHESIS: the per-session objects are made by create.
    Network() : m_restart(false), m_userData(nullptr), unk34(nullptr), m_tr(nullptr) { }
    virtual ~Network();
    void create(bool);
    // HYPOTHESIS: parameter and return types of resetMatching and startMatching (names from the map).
    void resetMatching();
    int startMatching(int mode, int maxNodes, int minNodes);
    // HYPOTHESIS: matching arguments are word-sized integers in the menu callers.
    bool retryMatching(int, int);
    bool disconnectAll(bool);
    static void alarmCallback(Network* network);
    void shutdown();
    void setLocalDataSize(u16 size);
    // HYPOTHESIS: the original calls these out of line; their weak copies are
    // emitted in mu_wifi_interface.o.
    static u8 getMyAID() __attribute__((never_inline));
    static u8 getParentAID() __attribute__((never_inline));

private:
    friend class ntReturnStatusCallback;
    friend class ntResetCallback;
    // HYPOTHESIS: callback state, countdown and matching arguments occupy these words.
    char _0x8[0xC];
    s32 unk14;
    s32 unk18;
    int unk1C;
    int unk20;
    int unk24;

public:
    // NtMatching's network thread reads m_restart.
    bool m_restart; // 0x28 HYPOTHESIS: disconnectAll asks netTask to match again with the same arguments
    s32 m_restartWait; // 0x2C HYPOTHESIS: frames until the restart

    // HYPOTHESIS: the field is the NtMatching manager, whose leading bytes hold the user data.
    union {
        NetworkUserData* m_userData;
        NtMatching* m_matching;
    };

    // HYPOTHESIS: a second pointer to the per-session data, read by the stop, exit and sync requests (an NtShared).
    union {
        NetworkUserData* unk34;
        NtShared* m_shared;
    };
    NtTr* m_tr;         // 0x38
    NtReport* m_report; // 0x3C
};

inline u8 Network::getMyAID() {
    return lbl_8059E742;
}

inline u8 Network::getParentAID() {
    return lbl_8059E745;
}
static_assert(sizeof(Network) == 0x40, "Class is wrong size!");

extern Network g_Network;
