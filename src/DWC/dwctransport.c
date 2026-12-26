#include <types.h>

// HYPOTHESIS: Brawl's DWC transport connection layout, stride 0x48, sendState at 0x1C.
typedef struct DWCTransportConnectionView
{
    u8* sendBuffer;
    u8* recvBuffer;
    int recvBufferSize;
    int sendingSize;
    int recvingSize;
    int requestSendSize;
    int requestRecvSize;
    u8 sendState;
    u8 recvState;
    u8 lastRecvState;
    u8 pads[3];
    u16 lastRecvType;
    u8 unk24[4];
    s64 recvTick;
    u32 recvTimeoutTime;
    s64 keepAliveTick;
    s64 lastRecvTick;
} DWCTransportConnectionView;

// HYPOTHESIS: Brawl's DWC transport header layout, as DWCstTransportHeader.
typedef struct DWCTransportHeaderView
{
    int size;
    u16 type;
    char magicStrings[2];
} DWCTransportHeaderView;

// HYPOTHESIS: Brawl's DWC transport info, 32 connections followed by callbacks.
typedef struct DWCTransportInfoView
{
    DWCTransportConnectionView connections[32];
    void (*sendCallback)(int size, u8 aid);
    void (*recvCallback)(u8 aid, u8* buffer, int size);
    void (*recvTimeoutCallback)(u8 aid);
    void (*pingCallback)(int latency, u8 aid);
    u16 sendSplitMax;
} DWCTransportInfoView;

static DWCTransportInfoView* s_transportInfo;

extern void* memset(void*, int, unsigned long);
extern s64 OSGetTime(void);
extern u8 DWCi_GetConnectionAID(void* connection);
extern void DWC_Printf(unsigned long level, const char* format, ...);

extern int DWCi_IsError(void);
extern int DWC_IsValidAID(u8 aid);
extern int DWCi_IsValidAID(u8 aid);
extern u8 DWC_GetMyAID(void);
extern int DWC_GetAIDList(u8** aidList);
extern void* DWCi_GetGT2Connection(u8 aid);
extern int gt2Send(void* connection, const void* message, int len, int reliable);
extern int gt2GetOutgoingBufferFreeSpace(void* connection);
extern char* strncpy(char* dest, const char* src, unsigned long count);

enum {
    TRANSPORT_USER_DATA = 1,
    TRANSPORT_SYSTEM_MATCH_FIRST = 2,
    TRANSPORT_SYSTEM_MATCH_LAST = 4,
    TRANSPORT_KEEP_ALIVE = 5
};

static inline u16 swap16(u16 value) {
    return (u16)((value >> 8) | (value << 8));
}

static inline u32 swap32(u32 value) {
    u32 tmp = ((value >> 8) & 0x00FF00FF) | ((value << 8) & 0xFF00FF00);
    return (tmp >> 16) | (tmp << 16);
}

// Room left in the outgoing buffer once GT2's own reserve is taken off.
static inline int getSendableSize(u8 aid) {
    int size = gt2GetOutgoingBufferFreeSpace(DWCi_GetGT2Connection(aid)) - 0x207;
    return size & -(size > 0); // BYTES: a conditional (size > 0 ? size : 0) compiles to a branch or a sign mask here
}

static inline int getMinimumSendSize(u16 type) {
    switch (type) {
    case TRANSPORT_SYSTEM_MATCH_FIRST:
    case 3:
    case TRANSPORT_SYSTEM_MATCH_LAST:
        return sizeof(DWCTransportHeaderView) + 4;
    case TRANSPORT_KEEP_ALIVE:
        return sizeof(DWCTransportHeaderView) + 4;
    default:
        return sizeof(DWCTransportHeaderView);
    }
}

static inline DWCTransportConnectionView* getConnection(u8 aid) {
    int offset = aid * sizeof(DWCTransportConnectionView);
    return (DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset);
}

static inline int isSendableReliable(u16 type, u8 aid, int offset) {
    int freeSize;
    if (DWCi_IsError() || (type == TRANSPORT_USER_DATA && !DWC_IsValidAID(aid)) || !DWCi_IsValidAID(aid)) {
        DWC_Printf(8, "aid %d is unavailable.\n", aid);
        return 0;
    }
    if ((int)((DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset))->sendState == 1) {
        DWC_Printf(0x8000, "+++ Cannot send to %d from %d (busy)\n", aid, DWC_GetMyAID());
        return 0;
    }
    freeSize = getSendableSize(aid);
    if (freeSize < getMinimumSendSize(type)) {
        DWC_Printf(0x8000, "+++ Cannot send to %d from %d (outgoing buffer is not enough) %d < %d\n", aid, DWC_GetMyAID(), freeSize, getMinimumSendSize(type));
        return 0;
    }
    return 1;
}

extern void DWCi_SetError(int lastError, int errorCode);
extern void DWCi_Np_CPUCopyFast(void* destination, const void* source, u32 size);
extern int gt2GetIncomingBufferFreeSpace(void* connection);

void DWCs_HandleReliableMessage(void* connection, u8* message, int size);
extern void* DWC_GetLastSocketError(void);
extern void DWC_CloseConnectionHard(u8 aid);

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TICKS_PER_MILLISECOND ((OS_BUS_CLOCK / 4) / 1000)

// HYPOTHESIS: the DWC control object; only the flag that marks a close caused by a timeout is known.
typedef struct DWCControlView {
    u8 unk0[0x11D8];
    u8 isTimeoutClose;
} DWCControlView;

extern int memcmp(const void* a, const void* b, unsigned long n);
void DWCs_RecvDataHeader(u8 aid, const u8* message, int size);
void DWCs_RecvDataBody(u8 aid, const u8* buffer, int size);
extern void DWCi_ProcessMatchSynPacket(u8 aid, int type, u8* data);

static inline u16 getPacketType(const u8* message) {
    DWCTransportHeaderView header;
    DWCi_Np_CPUCopyFast(&header, message, sizeof(header));
    if (memcmp(header.magicStrings, "DT", 2) == 0) {
        return swap16(header.type);
    }
    return 0;
}

extern int DWC_GetState(void);
extern void gt2Ping(void* connection);

int DWCi_SendReliable(u16 type, u8 aid, const void* buffer, int size) {
    int offset = aid * sizeof(DWCTransportConnectionView);
    DWCTransportConnectionView* conn = (DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset);
    DWCTransportHeaderView header;

    if (!isSendableReliable(type, aid, offset)) {
        return 0;
    }
    conn->sendState = 1;
    conn->sendBuffer = (u8*)buffer;
    conn->sendingSize = 0;
    conn->requestSendSize = size;
    strncpy(header.magicStrings, "DT", 2);
    header.type = swap16(type);
    header.size = swap32(size);
    gt2Send(DWCi_GetGT2Connection(aid), &header, sizeof(header), 1);
    if (size > s_transportInfo->sendSplitMax) {
        size = s_transportInfo->sendSplitMax;
    }
    if (size > getSendableSize(aid)) {
        return 1;
    }
    gt2Send(DWCi_GetGT2Connection(aid), buffer, size, 1);
    conn->sendingSize += size;
    if (conn->sendingSize == conn->requestSendSize) {
        int sentSize = conn->requestSendSize;
        conn->sendState = 0;
        conn->sendBuffer = 0;
        conn->sendingSize = 0;
        conn->requestSendSize = 0;
        if (s_transportInfo->sendCallback != 0 && type == TRANSPORT_USER_DATA) {
            s_transportInfo->sendCallback(sentSize, aid);
        }
    }
    return 1;
}

int DWC_SendUnreliable(u8 aid, const void* buffer, int size)
{
    if (DWCi_IsError()) {
        return 0;
    }
    if (!DWC_IsValidAID(aid)) {
        DWC_Printf(8, "aid %d is now unavailable.\n", aid);
        return 0;
    }
    if (size > s_transportInfo->sendSplitMax) {
        DWC_Printf(0x8000, "+++ SendUnreliable size is too large ( %d > %d )\n", size, s_transportInfo->sendSplitMax);
        return 0;
    }
    gt2Send(DWCi_GetGT2Connection(aid), buffer, size, 0);
    if (s_transportInfo->sendCallback != 0) {
        s_transportInfo->sendCallback(size, aid);
    }
    return 1;
}

int DWC_SetRecvBuffer(u8 aid, u8* recvBuffer, int size)
{
    DWCTransportConnectionView* connection = &s_transportInfo->connections[aid];
    if ((int)connection->recvState == 2)
    {
        DWC_Printf(0x10000, "+++ Cannot set recv buffer\n");
        return 0;
    }
    connection->recvBuffer = recvBuffer;
    connection->recvBufferSize = size;
    connection->recvState = 1;
    connection->recvingSize = 0;
    connection->requestRecvSize = 0;
    return 1;
}

int DWC_SetUserRecvCallback(void* callback)
{
    if (s_transportInfo == 0)
    {
        return 0;
    }
    s_transportInfo->recvCallback = (void (*)(u8, u8*, int))callback;
    return 1;
}

// HYPOTHESIS: the original's DWC_Ping. Nothing calls it, so only its message is left in the game.
int DWC_Ping(u8 aid) {
    int state = DWC_GetState();
    if (state != 4) {
        DWC_Printf(0x8000, "DWC_Ping:not connected yet:%d\n", state);
        return 0;
    }
    if (aid == DWC_GetMyAID() || !DWC_IsValidAID(aid)) {
        return 0;
    }
    gt2Ping(DWCi_GetGT2Connection(aid));
    return 1;
}

void DWCi_InitTransport(DWCTransportInfoView* info)
{
    s_transportInfo = info;
    memset(info, 0, sizeof(DWCTransportInfoView));
    s_transportInfo->sendSplitMax = 0x5B9;
}

void DWCi_RecvCallback(void* connection, u8* message, int size, int reliable)
{
    DWCTransportConnectionView* conn;
    u8 aid;

    if (s_transportInfo == 0) {
        return;
    }
    if (message == 0 || size == 0) {
        DWC_Printf(8, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }
    aid = DWCi_GetConnectionAID(connection);
    conn = &s_transportInfo->connections[aid];
    conn->lastRecvTick = OSGetTime();
    if (reliable) {
        DWCs_HandleReliableMessage(connection, message, size);
        return;
    }
    aid = DWCi_GetConnectionAID(connection);
    conn = &s_transportInfo->connections[aid];
    if (conn->recvBuffer != 0 && conn->recvBufferSize >= size) {
        DWCi_Np_CPUCopyFast(conn->recvBuffer, message, size);
    } else {
        DWC_Printf(0x10000, "Recv data size is too large (%d > %d)\n", size, conn->recvBufferSize);
        return;
    }
    if (s_transportInfo->recvCallback != 0) {
        s_transportInfo->recvCallback(aid, conn->recvBuffer, size);
    }
    if (s_transportInfo->recvTimeoutCallback != 0 && conn->recvTimeoutTime) {
        conn->recvTick = OSGetTime();
    }
}

void DWCi_PingCallback(void* connection, int latency)
{
    if (s_transportInfo->pingCallback != 0)
    {
        s_transportInfo->pingCallback(latency, DWCi_GetConnectionAID(connection));
    }
}

// Runs every frame: drops silent peers, sends keep-alives and continues the split sends.
void DWCi_TransportProcess(void) {
    u8* aidList;
    u32 ticksPerMillisecond;
    int hostCount;
    DWCTransportConnectionView* conn;
    int i;
    u8 aid;

    if (s_transportInfo == 0) {
        return;
    }
    hostCount = DWC_GetAIDList(&aidList);
    for (i = 0; i < hostCount; i++) {
        aid = aidList[i];
        if (DWC_IsValidAID(aid)) {
            s64 now = OSGetTime();
            conn = &s_transportInfo->connections[aid];
            ticksPerMillisecond = OS_TICKS_PER_MILLISECOND;
            if ((now - conn->lastRecvTick) / ticksPerMillisecond > 30000) {
                DWC_Printf(0x200000, "No data received while timeout time. close this connection(aid<-%d).\n", aid);
                ((DWCControlView*)DWC_GetLastSocketError())->isTimeoutClose = 1;
                DWC_CloseConnectionHard(aid);
                ((DWCControlView*)DWC_GetLastSocketError())->isTimeoutClose = 0;
                return;
            }
            if (conn->keepAliveTick == 0 || (now - conn->keepAliveTick) / ticksPerMillisecond > 20000) {
                u8 packet[4];
                packet[0] = aid;
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = 0;
                DWC_Printf(0x200000, "Sent GT2 Keep Alive packet to aid %d.\n", aid);
                DWCi_SendReliable(TRANSPORT_KEEP_ALIVE, aid, packet, sizeof(packet));
                conn->keepAliveTick = OSGetTime();
            }
            if (s_transportInfo->recvTimeoutCallback != 0) {
                u32 timeout = conn->recvTimeoutTime;
                if (timeout != 0) {
                    u32 elapsed = (now - conn->recvTick) / OS_TICKS_PER_MILLISECOND;
                    if (elapsed > timeout) {
                        DWC_Printf(0x10000, "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n", aid, elapsed, timeout);
                        s_transportInfo->recvTimeoutCallback(aid);
                        conn->recvTick = now;
                    }
                }
            }
        }
        if (aid != DWC_GetMyAID()) {
            DWCTransportConnectionView* conn = &s_transportInfo->connections[aid];
            if ((int)conn->sendState == 1) {
                int size = conn->requestSendSize - conn->sendingSize;
                int freeSize;
                u16 splitMax;
                splitMax = s_transportInfo->sendSplitMax;
                if (size > splitMax) {
                    size = splitMax;
                }
                freeSize = getSendableSize(aid);
                if (freeSize < size) {
                    DWC_Printf(0x8000, "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n", aid, freeSize, size);
                } else {
                    const u8* data = conn->sendBuffer + conn->sendingSize;
                    void* connection = DWCi_GetGT2Connection(aid);
                    gt2Send(connection, data, size, 1);
                    conn->sendingSize += size;
                    if (conn->sendingSize == conn->requestSendSize) {
                        int sentSize = conn->requestSendSize;
                        conn->sendState = 0;
                        conn->sendBuffer = 0;
                        conn->sendingSize = 0;
                        conn->requestSendSize = 0;
                        if (s_transportInfo->sendCallback != 0) {
                            s_transportInfo->sendCallback(sentSize, aid);
                        }
                    }
                }
            }
        }
    }
}

void DWCi_ClearTransConnection(int aid)
{
    if (s_transportInfo == 0) {
        return;
    }
    s_transportInfo->connections[aid].sendingSize = 0;
    s_transportInfo->connections[aid].recvingSize = 0;
    s_transportInfo->connections[aid].requestSendSize = 0;
    s_transportInfo->connections[aid].requestRecvSize = 0;
    s_transportInfo->connections[aid].sendState = 0;
    if (s_transportInfo->connections[aid].recvState != 0) {
        s_transportInfo->connections[aid].recvState = 1;
    }
    s_transportInfo->connections[aid].lastRecvType = 0;
}

void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid)
{
    s_transportInfo->connections[aid].lastRecvTick = OSGetTime();
}

void DWCi_ShutdownTransport(void) {
    s_transportInfo = 0;
}

// Feeds a reliable packet to the state machine of its connection.
void DWCs_HandleReliableMessage(void* connection, u8* message, int size) {
    u8 aid = DWCi_GetConnectionAID(connection);
    int offset = aid * sizeof(DWCTransportConnectionView);
    DWCTransportConnectionView* conn = (DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset);
    int state;
    u16 type;

    state = conn->recvState;
    switch (state) {
    case 0:
        type = getPacketType(message);
        if (type >= TRANSPORT_SYSTEM_MATCH_FIRST && type <= TRANSPORT_SYSTEM_MATCH_LAST) {
            DWCs_RecvDataHeader(aid, message, size);
        } else {
            DWC_Printf(0x10000, "+++ Recv buffer is not set\n");
        }
        break;
    case 1:
        DWCs_RecvDataHeader(aid, message, size);
        break;
    case 2:
        DWCs_RecvDataBody(aid, message, size);
        break;
    case 3:
        conn->recvState = conn->lastRecvState;
        switch (conn->lastRecvType) {
        case TRANSPORT_SYSTEM_MATCH_FIRST:
        case 3:
        case TRANSPORT_SYSTEM_MATCH_LAST:
            DWCi_ProcessMatchSynPacket(aid, conn->lastRecvType, message);
            break;
        case TRANSPORT_KEEP_ALIVE:
            break;
        }
        break;
    case 4:
        DWC_Printf(0x10000, "+++ Recv size is too large ( buffer size = %d < %d )\n", conn->recvBufferSize, size);
        ((DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset))->recvState = 1;
        ((DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset))->recvingSize = 0;
        ((DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset))->requestRecvSize = 0;
        break;
    default:
        DWC_Printf(2, "Recv error (state is %d).\n", state);
        DWCi_SetError(6, -97610);
        break;
    }
}

void DWCs_RecvDataHeader(u8 aid, const u8* message, int size)
{
    DWCTransportConnectionView* conn = &s_transportInfo->connections[aid];
    DWCTransportHeaderView header;
    DWCTransportHeaderView check;
    u16 type;
    u32 tmp;
    u32 data;
    u16 sdata;

    conn->lastRecvState = conn->recvState;
    DWCi_Np_CPUCopyFast(&check, message, sizeof(DWCTransportHeaderView));
    if (memcmp(check.magicStrings, "DT", 2) == 0) {
        type = (u16)((check.type >> 8) | (check.type << 8));
    } else {
        type = 0;
    }

    switch (type) {
    case 1:
        if (size != sizeof(DWCTransportHeaderView)) {
            DWC_Printf(0x10000, "+++ Invalid header from aid %d\n", aid);
            return;
        }
        DWCi_Np_CPUCopyFast(&header, message, sizeof(DWCTransportHeaderView));
        data = (u32)header.size;
        tmp = ((data >> 8) & 0x00FF00FF) | ((data << 8) & 0xFF00FF00);
        header.size = (int)((tmp >> 16) | (tmp << 16));
        sdata = header.type;
        header.type = (u16)((sdata >> 8) | (sdata << 8));
        conn->requestRecvSize = header.size;
        conn->recvingSize = 0;
        if (conn->recvBuffer != 0 && conn->recvBufferSize >= conn->requestRecvSize) {
            conn->recvState = 2;
        } else {
            conn->recvState = 4;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        DWC_Printf(0x10000, "Received system header(%d).\n", type);
        conn->recvState = 3;
        break;
    default:
        DWC_Printf(0x10000, "+++ Invalid header from aid %d\n", aid);
        break;
    }
    conn->lastRecvType = type;
}

void DWCs_RecvDataBody(u8 aid, const u8* buffer, int size)
{
    int offset = aid * sizeof(DWCTransportConnectionView);
    DWCTransportConnectionView* conn = (DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset);
    int requestSize;
    int state;

    if ((int)conn->recvState == 2) {
        if (conn->recvingSize + size > conn->recvBufferSize) {
            DWC_Printf(2, "Recv buffer over flow.\n");
            DWCi_SetError(6, -97620);
            return;
        }
        DWCi_Np_CPUCopyFast(conn->recvBuffer + conn->recvingSize, buffer, size);
    }
    conn->recvingSize += size;
    state = ((DWCTransportConnectionView*)((u8*)s_transportInfo->connections + offset))->recvState;
    DWC_Printf(0x10000, "aid = %d size = %d/%d state = %d incoming buffer = %d\n", aid, conn->recvingSize, conn->requestRecvSize, state, gt2GetIncomingBufferFreeSpace(DWCi_GetGT2Connection(aid)));
    requestSize = conn->requestRecvSize;
    if (conn->recvingSize == requestSize) {
        conn->recvState = 1;
        conn->recvingSize = 0;
        conn->requestRecvSize = 0;
        if (s_transportInfo->recvCallback != 0) {
            s_transportInfo->recvCallback(aid, conn->recvBuffer, requestSize);
        }
    }
    if (s_transportInfo->recvTimeoutCallback != 0 && conn->recvTimeoutTime) {
        conn->recvTick = OSGetTime();
    }
}
