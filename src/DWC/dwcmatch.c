#include <types.h>
#include <GameSpy/qr2/qr2.h>
#include <GameSpy/platform/rvl/dwc/dwci_error.h>

void* memset(void*, int, u32);
void DWC_Printf(u32 level, const char* format, ...);

// HYPOTHESIS: the NAT negotiation block at 0x1A8 of the match control.
typedef struct DWCMatchNNInfo {
    u8 isServer;
    u8 unk1; // HYPOTHESIS: retry count
    u16 port;
    u32 ip;
    int cookie;
} DWCMatchNNInfo;

// HYPOTHESIS: layout of the match control block, only the fields these functions touch.
typedef struct DWCMatchControl {
    void* gpConnection;
    void** gt2Holder; // HYPOTHESIS: points at a struct whose first word is the GT2 socket
    u32 unk8; // HYPOTHESIS: a word argument stored at init
    u8 _0C;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    void* qr2Obj;
    // HYPOTHESIS: the original reloads these state and count bytes on each compare, so they are volatile.
    volatile u8 _14;
    volatile u8 unk15;
    volatile u8 unk16;
    volatile u8 unk17;
    u8 unk18;
    volatile u8 unk19;
    u8 unk1A;
    u8 _1B;
    u32 unk1C;
    s64 unk20; // HYPOTHESIS: an OSTime. The following word is its high half.
    int unk28;
    u8 unk2C;
    u8 _2D;
    u16 unk2E;
    u32 unk30;
    volatile u32 unk34; // HYPOTHESIS: volatile, the original reloads it on each compare
    u32 unk38[0x20];
    u16 unkB8[0x20];
    void* unkF8;
    int unkFC;
    s64 unk100;
    int profiles[0x20]; // HYPOTHESIS: index 0 is this player. Same storage as the old word at 0x108 plus the following list.
    s64 unk188; // HYPOTHESIS: cleared at init as a pair of words
    u8 unk190;
    u8 unk191;
    u16 unk192;
    int unk194;
    s64 unk198;
    s64 unk1A0;
    DWCMatchNNInfo unk1A8;
    int unk1B4;
    u8 unk1B8;
    u8 unk1B9;
    u8 unk1BA;
    u8 _1BB;
    u8 unk1BC;
    u8 unk1BD;
    u8 unk1BE;
    u8 unk1BF;
    u8 unk1C0;
    u8 unk1C1;
    u16 unk1C2;
    u16 unk1C4;
    u16 unk1C6;
    u32 unk1C8;
    u32 unk1CC;
    s64 unk1D0;
    u32 unk1D8;
    u32 _1DC;
    s64 unk1E0;
    u32 unk1E8;
    u32 unk1EC;
    u32 unk1F0; // HYPOTHESIS: cleared at init
    u8 _1F4[4];
    s64 unk1F8;
    s64 unk200;
    s64 unk208;
    s64 unk210;
    volatile u32 unk218; // HYPOTHESIS: this player's profile ID; volatile, the original reloads it on each use
    int unk21C;
    u32 unk220;
    u32 unk224;
    u32 unk228[0x20];
    u16 unk2A8[0x20];
    u8 aidList[1];
    u8 _2E9[0x1F];
    u32 unk308;
    u32 unk30C;
    u32 unk310;
    u32 unk314; // HYPOTHESIS: init argument
    u32 unk318; // HYPOTHESIS: init argument
    u8 unk31C[0x40];
    u32 unk35C; // HYPOTHESIS: cleared at init
    u32 unk360;
    u32 unk364;
    u32 unk368[0x20];
    u8 unk3E8;
    u8 unk3E9;
    u16 unk3EA;
    u32 unk3EC;
    u32 unk3F0[0x20];
    u32 unk470;
    int unk474;
    s64 unk478;
    int unk480;
    int unk484;
    void* unk488;
    void* unk48C;
    u32 unk490; // HYPOTHESIS: cleared at init
    u32 unk494;
    u32 unk498;
    u32 unk49C;
    u32 unk4A0;
    u8 unk4A4;
    u8 unk4A5;
    u8 unk4A6;
    u8 unk4A7;
    s64 unk4A8;
    u8 unk4B0;
    u8 _4B1[7];
    s64 unk4B8; // HYPOTHESIS: cleared at init
    s64 unk4C0;
    void* unk4C8;
    u8 unk4CC[4];
    u8 unk4D0[4];
    u32 unk4D4[0x20]; // HYPOTHESIS: 4-byte reservation copy followed by a 0x80-byte block.
    void* unk554;
    u32 unk558;
    u32 unk55C;
} DWCMatchControl;

// HYPOTHESIS: names and meanings of the .sdata words are guesses from use.
int lbl_8059F0B0 = -1;
int lbl_8059F0B4 = -1;
int lbl_8059F0B8 = 86400000;
int lbl_8059F0BC = 86400000;
int lbl_8059F0C0 = 500;

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
typedef struct DWCMatchEntry {
    u8 unk0;
    u8 unk1; // HYPOTHESIS: 0 when the value is an int, 1 when it is a string
    u16 unk2;
    void* unk4;
    void* unk8; // HYPOTHESIS: points at the caller's value
} DWCMatchEntry;
// HYPOTHESIS: 0x9A entries of 0xC bytes.
DWCMatchEntry lbl_805338B0[0x9A] = { 0 };
unsigned char lbl_80533FE8[0x20] = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
void* lbl_805A0F90 = 0;
int lbl_805A0F94 = 0;
int lbl_805A0F98 = 0;
int lbl_805A0F9C = 0;
int lbl_805A0FA0 = 0;
int lbl_805A0FA4 = 0;
DWCMatchControl* lbl_805A0FA8 = 0;
int DWCi_IsError(void);
void* ServerBrowserGetServer(void* serverBrowser, int index);
int SBServerGetIntValueA(void* server, const char* key, int defaultValue);
char* strchr(const char* string, int character);
void DWCi_Np_CPUCopyFast(void* destination, const void* source, u32 size);
u32 DWC_GetAIDBitmap(void);
u8 DWC_GetMyAID(void);
int DWC_GetState(void);
BOOL DWC_IsServerMyself(void);
void ServerBrowserFree(void* serverBrowser);
void NNFreeNegotiateList(void);
void DWC_Free(int kind, void* allocation, int size);
char* strcpy(char* destination, const char* source);
char* gt2AddressToString(u32 ip, u16 port, char* buffer);
int ServerBrowserSendMessageToServerA(void* serverBrowser, const char* ip, u16 port, char* message, int length);

// HYPOTHESIS: wire layout of a server browser command message.
typedef struct DWCSBCommandMessage {
    char magic[4];
    u32 version;
    u8 command;
    u8 size;
    u16 port;
    u32 ip;
    u32 profileId;
    u32 data[33];
} DWCSBCommandMessage;
s64 OSGetTime(void);
int DWCi_SendReliable(int type, u8 aid, u8* data, int size);
void ServerBrowserClear(void* serverBrowser);
int gpIsBuddy(void* connection, int profile);
void qr2_send_statechanged(void* qr2Obj);
int snprintf(char* buffer, u32 size, const char* format, ...);
void DWC_SetCommonKeyValueString(const char* key, const char* value, char* buffer, int size);
void DWC_AddCommonKeyValueString(const char* key, const char* value, char* buffer, int size);
int DWCi_SetGPStatus(int status, const char* statusString, const char* locationString);
void gt2CloseAllConnectionsHard(void* socket);
void DWCi_SetError(int error, int errorCode);
int DWCi_GetFriendListIndex(u32 pid);
void* ServerBrowserNewA(u32 a, u32 b, u32 c, int d, int e, int f, int g, void* cb, void* userdata);
void* memcpy(void* dst, const void* src, u32 size);
int ServerBrowserCount(void* serverBrowser);
void SBServerAddIntKeyValue(void* server, const char* key, int value);
void ServerBrowserSortA(void* serverBrowser, int ascending, const char* key, int compareMode);
int DWCi_GetMathRand32(int max);
void DWCi_StopLogin(int error, int errorCode);
void DWCi_StopFriendProcess(int error, int errorCode);

void fn_8037B354(int key, const char* name);
// HYPOTHESIS: socket address layout used by the Wii QR2 and NAT callbacks.
typedef struct DWCMatchAddress {
    u8 length;
    u8 family;
    u16 port;
    u32 ip;
} DWCMatchAddress;
u16 SOHtoNs(u16 value);
int memcmp(const void* left, const void* right, u32 size);
extern const u8 lbl_8059FB68[];
void qr2_parse_queryA(void* qr2, u8* data, int size, DWCMatchAddress* from);
void NNProcessData(u8* data, int size, DWCMatchAddress* from);
u16 gt2GetLocalPort(void* socket);
int gt2GetSocketSOCKET(void* socket);
int qr2_init_socketA(void** qr2, int socket, int port, u32 gamename, u32 secret, int ispublic, int natneg, void* serverKeyCb, void* playerKeyCb, void* teamKeyCb, void* keyListCb, void* countCb, void* addErrorCb, void* userdata);
void fn_8033A534(void);
void DWC_CloseConnectionHard(u8 aid);
void gt2Think(void* socket);
void qr2_think(void* qr2);
void NNThink(void);
int ServerBrowserThink(void* serverBrowser);
int ServerBrowserState(void* serverBrowser);
int strncmp(const char* left, const char* right, u32 size);
void ServerBrowserRemoveServer(void* sb, void* server);
u32 SBServerGetPublicInetAddress(void* server);
u16 SBServerGetPublicQueryPort(void* server);
void NNCancel(int cookie);
void** DWCi_GetGT2ConnectionByProfileID(u32 pid, int count);
void gt2CloseConnectionHard(void* conn);
u32 strlen(const char* str);
int gpSendBuddyMessageA(void* conn, u32 pid, const char* msg);
const char* SBServerGetPrivateAddress(void* server);
u32 SBServerGetPrivateInetAddress(void* server);
u16 SBServerGetPrivateQueryPort(void* server);
const char* SBServerGetPublicAddress(void* server);
int SBServerHasPrivateAddress(void* server);
const char* SBServerGetStringValueA(void* server, const char* key, const char* defaultValue);
// HYPOTHESIS: GPBuddyStatus layout for gpGetBuddyStatus.
typedef struct DWCiGPBuddyStatus {
    int profile;
    int status;
    char statusString[256];
    char locationString[256];
    u32 ip;
    u16 port;
} DWCiGPBuddyStatus;

void* DWCi_GetUserData(void);
int DWC_GetGsProfileId(void* userData, void* friendData);
int DWCi_Acc_IsValidFriendData(void* friendData);
int gpGetBuddyIndex(void* conn, int pid, int* index);
int gpGetBuddyStatus(void* conn, int index, DWCiGPBuddyStatus* status);
int DWC_GetCommonValueString(const char* key, char* value, const char* src, char sep);
u32 strtoul(const char* str, char** endptr, int base);
int DWCi_GetProfileIDFromList(u8 idx);
int strcmp(const char* a, const char* b);
void* DWC_Alloc(int kind, u32 size);
u32 ServerBrowserGetMyPublicIPAddr(void* sb);
u32 SOGetHostID(void);
u32 SONtoHl(u32 v);
int ServerBrowserSendNatNegotiateCookieToServerA(void* sb, const char* ip, u16 port, int cookie);
int NNBeginNegotiationWithSocket(int sock, int cookie, int clientIndex, void (*progressCb)(int), void (*completedCb)(int, int, void*, void*), void* userdata);
int ServerBrowserLimitUpdateA(void* sb, int async, int disconnectOnComplete, u8* basicFields, int numBasicFields, const char* serverFilter, int maxServers);
int gt2Connect(void* socket, void* conn, const char* remoteAddr, const char* msg, int msgLen, int timeout, u32 callbacks, int blocking);
int DWCi_GT2GetConnectionListIdx(void);
void** DWCi_GetGT2ConnectionByIdx(int idx);
u8* DWCi_GetConnectionInfoByIdx(int idx);
void gt2SetConnectionData(void* conn, void* data);
void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid);
void gt2Reject(void* conn, const char* msg, int len);
int gt2Accept(void* conn, u32 callbacks);
u16 SONtoHs(u16 value);

void DWCi_NNFreeNegotiateList(void);
BOOL DWC_CancelMatching(void);
u8 fn_8033C180(u8 keyId, const char* keyString, const int* valueSrc);
u8 fn_8033C5D8(u8 keyId, const char* keyString, const char* valueSrc);
int DWC_GetMatchIntValue(int index, const char* key, int defaultValue);
int DWC_SetGT2ConnectionLatencyLimit(int a, int b);
void DWC_GetGT2ConnectionLatencyLimit(int* a, int* b);
int DWC_RequestSuspendMatching(int suspend);
int DWC_GetSuspendMatching(void);
void DWCi_MatchInit(DWCMatchControl* control, void* conn, void** gt2, u32 word8, u32 name, u32 secret, u32 opt1, u32 opt2);
int DWCi_QR2Startup(u32 profileID);
void DWCi_ConnectToAnybodyAsync(u8 numEntry, const char* addFilter, int matchedCb, int matchedParam, void* a4, void* a5, u32 a6, u32 a7, void* a8, const void* a9, void* a10);
void DWCi_SetupGameServer(u8 a0, int a1, int a2, void* a3, void* a4, void* a5, const void* a6, void* a7);
void DWCi_ConnectToGameServerAsync(u32 pid, int a1, int a2, void* a3, void* a4, void* a5, const void* a6, void* a7);
int fn_8033DB6C(u32 a0, int a1, int a2, void* a3, void* a4, u8 a5, void* a6, const void* a7, void* a8);
void DWCi_MatchProcess(BOOL fullSpec);
int DWCi_GT2UnrecognizedMessageCallback(void* socket, u32 ip, u16 port, u8* data, int size);
int DWCi_IsLoginLatencyAcceptable(int a, int b);
int DWCi_IsGT2ConnectLatencyAcceptable(int latency, int level, int arg2, int arg3);
void DWCi_GT2ConnectAttemptCallback(void* socket, void* conn, u32 ip, u16 port, int latency, const char* msg, int msgLen);
void DWCi_GT2ConnectedCallback(void* conn, int result, const char* msg, int msgLen);
void DWCi_MatchGPRecvBuddyMsgCallback(int connection, u32 profileId, u8* message);
void DWCi_StopMatching(DWCErrorType error, int errorCode);
void DWCi_ClearQR2Key(void);
void DWCi_ProcessMatchSynPacket(u8 aid, int type, u8* data);
int DWCi_ProcessMatchClosing(int error, int errorCode);
void DWCi_ProcessMatchSCClosing(int clientPid);
int DWCi_DeleteHostByIndex(int index, int count);
void DWCi_SetNumValidConnection(void);
int DWCi_GetAllAIDList(u8** aidList);
int DWCi_GetValidAIDList(u8** aidList);
int DWCi_GPSetServerStatus(int status);
void DWCi_ShutdownMatch(void);
BOOL DWCi_IsShutdownMatch(void);
int DWCi_GetLatencyLevel(void);
void DWCi_ResetMatchParam(int level);
void DWCi_SetMatchCommonParam(u8 type, u8 count, int callback, int parameter);
void DWCi_CloseMatching(void);
int DWCi_SBUpdateAsync(int pid);
int DWCi_NNStartupAsync(int isServer, int cookie, void* server);
int DWCi_SendMatchCommand(u8 cmd, u32 pid, u32 ip, u16 port, u32* data, int count);
int DWCi_SendSBMsgCommand(u8 command, u32 ip, u16 port, u32* data, int count);
int DWCi_GetGPBuddyAdditionalMsg(char* out, char* message, int index);
int DWCi_ProcessRecvMatchCommand(u8 command, u32 profileId, u32 ip, u16 port, const u32* data, int count);
u8 fn_80346220(u32 pid, u32 ip, u16 port, u32 arg3, int arg4, int arg5);
u8 fn_8034649C(int pid, u32 ip, u16 port, u32 arg3, int arg4, int arg5);
int DWCi_ProcessResvOK(u32 pid, u32 ip, u16 port);
int DWCi_SendResvCommand(u32 pid, int force);
int DWCi_SendResvCommandToFriend(int arg0, int arg1, int arg2);
int DWCi_RetryReserving(u32 pid);
int DWCi_CancelPreConnectedServerProcessWithResetLevel(u32 pid, int level);
int DWCi_CancelPreConnectedClientProcessWithErrorCode(u32 pid, int error, int errorCode);
void DWCi_PostProcessConnection(int arg);
void DWCi_DoCancelMatching(void);
void DWCi_RestartFromCancel(int level);
int DWCi_ResumeMatching(void);
int DWCi_CloseShutdownClientSC(u32 aidBitmap);
void DWCi_SendMatchSynPacket(u8 aid, int type);
int DWCi_ProcessMatchSynTimeout(void);
int DWCi_ProcessCancelMatchSynCommand(u32 pid, int type, u32 cancelPid);
int DWCi_ProcessCancelMatchSynTimeout(void);
int fn_80349C88(int result);
int DWCi_HandleSBError(int result);
int DWCi_HandleQR2Error(int result);
int DWCi_HandleNNError(int result);
int fn_8034A790(int result);
void DWCi_SBCallback(void* sb, int reason, void* server, void* instance);
void DWCi_SBPrintServerData(void* server);
int DWCi_EvaluateServers(int doSort);
void DWCi_RandomizeServers(void);
void DWCi_QR2ServerKeyCallback(int key, void* buffer, void* userdata);
void DWCi_QR2PlayerKeyCallback(void);
void DWCi_QR2TeamKeyCallback(void);
void DWCi_QR2KeyListCallback(int keyType, void* keyBuffer);
int DWCi_QR2CountCallback(void);
void DWCi_QR2AddErrorCallback(int error, const char* errorMessage);
void DWCi_QR2PublicAddrCallback(u32 ip, u16 port);
void DWCi_QR2NatnegCallback(int cookie);
void DWCi_QR2ClientMsgCallback(u8* data, int len);
void DWCi_NNProgressCallback(int state);
void DWCi_NNCompletedCallback(int result, int sock, void* addr, void* userdata);
void DWCi_SetupGameServer_InterChange(int createNew);
int DWCi_SendServerPolling(int unused);
int DWCi_StartupRequestMatching(u8 aid, int suspend, int sendToClients);
int DWCi_StartMatching(void);
int DWCi_RequestSuspendMatching(int suspend);
u8 DWCi_HexAsciiToU8(char high, char low);
DWCMatchControl* DWCi_GetLoginTimeView(void);

static inline u32 DWCi_Swap32(u32 x) {
    u32 swapped = ((x >> 8) & 0x00FF00FF) | ((x << 8) & 0xFF00FF00);
    return (swapped >> 16) | (swapped << 16);
}

static inline u8 DWCi_GetAIDFromProfileID1(int pid) {
    int i;
    for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
        if (pid == lbl_805A0FA8->profiles[i]) {
            return lbl_805A0FA8->aidList[i];
        }
    }
    return 0xFF;
}

static inline u8 DWCi_GetAIDFromProfileID0(DWCMatchControl* control, int pid) {
    int i;
    for (i = 0; i <= lbl_805A0FA8->unkD; i++) {
        if (pid == lbl_805A0FA8->profiles[i]) {
            return lbl_805A0FA8->aidList[i];
        }
    }
    return 0xFF;
}

static inline int DWCi_SendCancelMatchSynCommand(int type, u32 targetPid) {
    u32 data;
    int result;
    DWC_Printf(0x80, "Sent CANCEL SYN %d command to %u.\n", type, targetPid);
    if (type == 0) {
        data = DWCi_Swap32(lbl_805A0FA8->unk224);
        result = DWCi_SendMatchCommand(0xD, targetPid, 0, 0, &data, 1);
    } else if (type == 1) {
        result = DWCi_SendMatchCommand(0xE, targetPid, 0, 0, &data, 0);
    } else {
        result = DWCi_SendMatchCommand(0xF, targetPid, 0, 0, &data, 0);
    }
    if (lbl_805A0FA8->unk16 == 0) {
        result = DWCi_HandleSBError(result);
    } else {
        result = fn_80349C88(result);
    }
    if (result != 0) {
        return 0;
    }
    lbl_805A0FA8->unk200 = OSGetTime();
    return 1;
}

// HYPOTHESIS: same body as DWC_GetSuspendMatching. The original inlines it here and in the callers below.
static inline int DWCi_GetSuspendMatchingInlined(void) {
    int result = -1;
    u32 bitmap;
    int isOther;
    if (lbl_805A0FA8 == 0) {
        return 0;
    }
    bitmap = lbl_805A0FA8->unk1C;
    bitmap &= DWC_GetAIDBitmap();
    if (DWC_IsServerMyself()) {
        if (lbl_805A0FA8->unk1B4 == 0xF) {
            isOther = 1;
        } else {
            isOther = 0;
        }
    } else {
        isOther = 1;
    }
    if (!isOther) {
        bitmap &= ~(1 << DWC_GetMyAID());
    }
    if (!(bitmap ^ DWC_GetAIDBitmap())) {
        result = 1;
    } else if ((bitmap & DWC_GetAIDBitmap()) == 0) {
        result = 0;
    }
    if (result != -1) {
        lbl_805A0FA8->unk28 = (result == 1);
    }
    return lbl_805A0FA8->unk28;
}

static inline int DWCi_IsInFriendIdxList(int pid) {
    int i;
    if (lbl_805A0FA8->unk314 == 0) {
        return 0;
    }
    for (i = 0; i < (int)lbl_805A0FA8->unk35C; i++) {
        int fpid = DWCi_GetProfileIDFromList(lbl_805A0FA8->unk31C[i]);
        if (fpid > 0 && fpid == pid) {
            return 1;
        }
    }
    return 0;
}

static inline u8 DWCi_GetNewKeyId(void) {
    u8 i;
    for (i = 0; i < 0x9A; i++) {
        if (lbl_805338B0[i].unk0 == 0) {
            return i + 0x64;
        }
    }
    return 0;
}

static inline int DWCi_IsPrivateIP(u32 ip) {
    u32 b0 = ip >> 24;
    u32 b1 = (ip >> 16) & 0xFF;
    if (b0 == 10) {
        return 1;
    }
    if (b0 == 172 && b1 >= 16 && b1 <= 31) {
        return 1;
    }
    if (b0 == 192 && b1 == 168) {
        return 1;
    }
    return 0;
}

static inline int DWCi_CalcLatencyLevelFromMs(s32 ms, int overrideLv) {
    int lv;
    if (overrideLv != -1) {
        return overrideLv;
    }
    lv = (ms + 4999) / 5000;
    if (lv > 10) {
        lv = 10;
    }
    return lv;
}

static inline int DWCi_CheckSBServerKeys(void* server) {
    if (SBServerGetIntValueA(server, "numplayers", -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValueA(server, "maxplayers", -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValueA(server, "dwc_mtype", -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValueA(server, "dwc_mresv", -1) == -1 &&
        SBServerGetIntValueA(server, "dwc_mresv", 0) == 0) {
        return 0;
    }
    if (SBServerGetIntValueA(server, "dwc_mver", -1) == -1) {
        return 0;
    }
    return SBServerGetIntValueA(server, "dwc_pid", 0);
}

// Not in the original image: the linker stripped it as unused. The name is proven by its own debug
// string below (kept in this unit's .data) and by dwc_match.h.
void DWC_RegisterMatchingStatus(void) {
    DWC_Printf(4, "!!DWC_RegisterMatchingStatus() was called!!\n");
    DWC_Printf(4, "But ignored.\n");
}

void DWCi_NNFreeNegotiateList(void) {
    if (lbl_805A0FA0 == 0) {
        NNFreeNegotiateList();
        return;
    }
    lbl_805A0FA4 = 1;
}

BOOL DWC_CancelMatching(void) {
    BOOL canCancel;
    if (DWCi_IsError()) {
        canCancel = 0;
    } else if (lbl_805A0FA8 == 0 || DWC_GetState() != 5 || lbl_805A0FA8->unk1BD != 0) {
        canCancel = 0;
    } else {
        canCancel = 1;
    }
    if (canCancel) {
        DWCi_DoCancelMatching();
        return 1;
    }
    DWC_Printf(4, "Now unable to cancel.\n");
    return 0;
}

u8 fn_8033C180(u8 keyId, const char* keyString, const int* valueSrc) {
    int idx;
    if (keyString == 0 || valueSrc == 0) {
        return 0;
    }
    if (keyId >= 0x64 && lbl_805338B0[keyId - 0x64].unk0 != 0) {
        if (lbl_805338B0[keyId - 0x64].unk4 != 0 && strcmp((const char*)lbl_805338B0[keyId - 0x64].unk4, keyString) != 0) {
            return 0;
        }
    } else {
        keyId = DWCi_GetNewKeyId();
        if (keyId == 0) {
            return 0;
        }
    }
    idx = keyId - 0x64;
    lbl_805338B0[idx].unk0 = keyId;
    lbl_805338B0[idx].unk1 = 0;
    lbl_805338B0[idx].unk2 = 0;
    if (lbl_805338B0[idx].unk4 != 0) {
        DWC_Free(4, lbl_805338B0[idx].unk4, 0);
    }
    lbl_805338B0[idx].unk4 = DWC_Alloc(4, strlen(keyString) + 1);
    if (lbl_805338B0[idx].unk4 == 0) {
        DWCi_StopMatching(9, -80001);
        return 0;
    }
    strcpy((char*)lbl_805338B0[idx].unk4, keyString);
    DWC_Printf(4, "DWC_AddMatchKeyInt: key='%s', value=%d\n", keyString, *valueSrc);
    lbl_805338B0[idx].unk8 = (void*)valueSrc;
    fn_8037B354(keyId, (const char*)lbl_805338B0[idx].unk4);
    return keyId;
}

u8 fn_8033C5D8(u8 keyId, const char* keyString, const char* valueSrc) {
    int idx;
    if (keyString == 0 || valueSrc == 0) {
        return 0;
    }
    if (keyId >= 0x64 && lbl_805338B0[keyId - 0x64].unk0 != 0) {
        if (lbl_805338B0[keyId - 0x64].unk4 != 0 && strcmp((const char*)lbl_805338B0[keyId - 0x64].unk4, keyString) != 0) {
            return 0;
        }
    } else {
        keyId = DWCi_GetNewKeyId();
        if (keyId == 0) {
            return 0;
        }
    }
    idx = keyId - 0x64;
    lbl_805338B0[idx].unk0 = keyId;
    lbl_805338B0[idx].unk1 = 1;
    lbl_805338B0[idx].unk2 = 0;
    if (lbl_805338B0[idx].unk4 != 0) {
        DWC_Free(4, lbl_805338B0[idx].unk4, 0);
    }
    lbl_805338B0[idx].unk4 = DWC_Alloc(4, strlen(keyString) + 1);
    if (lbl_805338B0[idx].unk4 == 0) {
        DWCi_StopMatching(9, -80001);
        return 0;
    }
    strcpy((char*)lbl_805338B0[idx].unk4, keyString);
    DWC_Printf(4, "DWC_AddMatchKeyString: key='%s' value='%s'\n", keyString, valueSrc);
    lbl_805338B0[idx].unk8 = (void*)valueSrc;
    fn_8037B354(keyId, (const char*)lbl_805338B0[idx].unk4);
    return keyId;
}

int DWC_GetMatchIntValue(int index, const char* key, int defaultValue) {
    void* server;
    if (lbl_805A0FA8 == 0 || DWCi_IsError()) {
        return defaultValue;
    }
    server = ServerBrowserGetServer(lbl_805A0FA8->unkF8, index);
    if (server != 0) {
        return SBServerGetIntValueA(server, key, defaultValue);
    }
    return defaultValue;
}

int DWC_SetGT2ConnectionLatencyLimit(int a, int b) {
    if (b < a) {
        return 0;
    }
    lbl_8059F0B8 = a;
    lbl_8059F0BC = b;
    return 1;
}

void DWC_GetGT2ConnectionLatencyLimit(int* a, int* b) {
    if (a != 0) {
        *a = lbl_8059F0B8;
    }
    if (b != 0) {
        *b = lbl_8059F0BC;
    }
}

int DWC_RequestSuspendMatching(int suspend) {
    return DWCi_RequestSuspendMatching(suspend);
}

int DWC_GetSuspendMatching(void) {
    int result = -1;
    u32 bitmap;
    int isOther;
    if (lbl_805A0FA8 == 0) {
        return 0;
    }
    bitmap = lbl_805A0FA8->unk1C;
    bitmap &= DWC_GetAIDBitmap();
    if (DWC_IsServerMyself()) {
        if (lbl_805A0FA8->unk1B4 == 0xF) {
            isOther = 1;
        } else {
            isOther = 0;
        }
    } else {
        isOther = 1;
    }
    if (!isOther) {
        bitmap &= ~(1 << DWC_GetMyAID());
    }
    if (!(bitmap ^ DWC_GetAIDBitmap())) {
        result = 1;
    } else if ((bitmap & DWC_GetAIDBitmap()) == 0) {
        result = 0;
    }
    if (result != -1) {
        lbl_805A0FA8->unk28 = (result == 1);
    }
    return lbl_805A0FA8->unk28;
}

void DWCi_MatchInit(DWCMatchControl* control, void* conn, void** gt2, u32 word8, u32 name, u32 secret, u32 opt1, u32 opt2) {
    int i;
    DWCMatchEntry* entry;
    lbl_805A0FA8 = control;
    control->gpConnection = conn;
    lbl_805A0FA8->gt2Holder = gt2;
    lbl_805A0FA8->unk8 = word8;
    lbl_805A0FA8->qr2Obj = 0;
    lbl_805A0FA8->unk30 = 0;
    lbl_805A0FA8->unk2E = 0;
    lbl_805A0FA8->unkF8 = 0;
    lbl_805A0FA8->unk1B4 = 0;
    lbl_805A0FA8->_1B = 0;
    lbl_805A0FA8->unk1F0 = 0;
    lbl_805A0FA8->unk218 = 0;
    lbl_805A0FA8->unk30C = name;
    lbl_805A0FA8->unk310 = secret;
    lbl_805A0FA8->unk314 = opt1;
    lbl_805A0FA8->unk318 = opt2;
    memset((u8*)lbl_805A0FA8 + 0x31C, 0, 0x40);
    lbl_805A0FA8->unk35C = 0;
    lbl_805A0FA8->unk480 = 0;
    lbl_805A0FA8->unk484 = 0;
    lbl_805A0FA8->unk490 = 0;
    lbl_805A0FA8->unk494 = 0;
    control = lbl_805A0FA8;
    control->unk4B8 = 0;
    control->unk4C0 = 0;
    control->unk498 = 0;
    lbl_805A0FA8->unk49C = 0;
    lbl_805A0FA8->unk4A0 = 0;
    lbl_805A0FA8->unk4A4 = 0;
    lbl_805A0FA8->unk4A5 = 0;
    lbl_805A0FA8->unk16 = 0;
    lbl_805A0FA8->unk17 = 0;
    lbl_805A0FA8->unk188 = 0;
    DWC_Printf(4, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
    entry = lbl_805338B0;
    for (i = 0; i < 0x9A; i++, entry++) {
        if (entry->unk4 != 0) {
            DWC_Free(4, entry->unk4, 0);
        }
    }
    memset(lbl_805338B0, 0, 0x738);
    DWCi_ResetMatchParam(0);
}

int DWCi_QR2Startup(u32 profileID) {
    DWCMatchControl* control;
    int retry;
    int result;
    if (lbl_805A0FA8->qr2Obj != 0) {
        DWC_Printf(0x40, "QR2 is already set up.\n");
        return 0;
    }
    lbl_805A0FA8->unk218 = profileID;
    for (retry = 0; retry < 1; retry++) {
        control = lbl_805A0FA8;
        result = qr2_init_socketA(
            &control->qr2Obj,
            gt2GetSocketSOCKET(*control->gt2Holder),
            gt2GetLocalPort(*control->gt2Holder),
            control->unk30C,
            control->unk310,
            1,
            1,
            (void*)DWCi_QR2ServerKeyCallback,
            (void*)DWCi_QR2PlayerKeyCallback,
            (void*)DWCi_QR2TeamKeyCallback,
            (void*)DWCi_QR2KeyListCallback,
            (void*)DWCi_QR2CountCallback,
            (void*)DWCi_QR2AddErrorCallback,
            0);
        if (result == 0) {
            break;
        }
        qr2_shutdown(lbl_805A0FA8->qr2Obj);
        lbl_805A0FA8->qr2Obj = 0;
        if (result != 3 || retry == 0) {
            DWCi_HandleQR2Error(result);
            return result;
        }
    }
    lbl_805A0FA8->unk30 = 0;
    lbl_805A0FA8->unk2E = 0;
    qr2_register_publicaddress_callback(lbl_805A0FA8->qr2Obj, (qr2_callback_t)DWCi_QR2PublicAddrCallback);
    qr2_register_natneg_callback(lbl_805A0FA8->qr2Obj, (qr2_callback_t)DWCi_QR2NatnegCallback);
    qr2_register_clientmessage_callback(lbl_805A0FA8->qr2Obj, (qr2_callback_t)DWCi_QR2ClientMsgCallback);
    qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
    return result;
}

void DWCi_ConnectToAnybodyAsync(u8 numEntry, const char* addFilter, int matchedCb, int matchedParam, void* a4, void* a5, u32 a6, u32 a7, void* a8, const void* a9, void* a10) {
    if (lbl_805A0F90 != 0) {
        DWC_Free(4, lbl_805A0F90, 0);
        lbl_805A0F90 = 0;
    }
    if (addFilter != 0) {
        char buf[0x100];
        int len = snprintf(buf, 0x100, "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s", "dwc_mver", 0xB, "dwc_pid", -1, 0x20, 0x20, "dwc_mtype", 3, "dwc_mresv", "dwc_pid");
        int allocSize = (0x100 - len) - strlen(" and ()");
        lbl_805A0F90 = DWC_Alloc(4, allocSize);
        if (lbl_805A0F90 == 0) {
            DWCi_StopMatching(9, -80001);
            return;
        }
        DWCi_Np_CPUCopyFast(lbl_805A0F90, addFilter, allocSize);
        *((char*)lbl_805A0F90 + allocSize - 1) = 0;
    }
    DWCi_SetMatchCommonParam(0, numEntry, matchedCb, matchedParam);
    lbl_805A0FA8->unk488 = a4;
    lbl_805A0FA8->unk48C = a5;
    lbl_805A0FA8->unk490 = a6;
    lbl_805A0FA8->unk494 = a7;
    lbl_805A0FA8->unk4C8 = a8;
    if (a9 != 0) {
        memcpy(lbl_805A0FA8->unk4CC, a9, 4);
    } else {
        memset(lbl_805A0FA8->unk4CC, 0, 4);
    }
    lbl_805A0FA8->unk554 = a10;
    {
        DWCMatchControl* control = lbl_805A0FA8;
        if (control->unkF8 == 0) {
            u32 gamename = control->unk30C;
            control->unkF8 = ServerBrowserNewA(gamename, gamename, control->unk310, 0, 0x14, 1, 0, (void*)DWCi_SBCallback, 0);
        }
    }
    if (lbl_805A0FA8->unkF8 == 0) {
        if (DWCi_HandleSBError(5) != 0) {
            return;
        }
    }
    DWCi_GPSetServerStatus(3);
    {
        if (lbl_805A0FA8->unk30 != 0 && lbl_805A0FA8->unk2E != 0) {
            if (!DWCi_StartMatching()) {
                return;
            }
        } else {
            lbl_805A0FA8->unk1B4 = 0xE;
            lbl_805A0FA8->unk210 = OSGetTime();
        }
    }
    if (lbl_805A0FA8->qr2Obj == 0) {
        DWCi_QR2Startup(lbl_805A0FA8->unk218);
    }
}

void DWCi_SetupGameServer(u8 a0, int a1, int a2, void* a3, void* a4, void* a5, const void* a6, void* a7) {
    DWCMatchControl* control;
    u32 groupId;
    DWCi_SetMatchCommonParam(2, a0, a1, a2);
    lbl_805A0FA8->unk488 = a3;
    lbl_805A0FA8->unk48C = a4;
    lbl_805A0FA8->unk4C8 = a5;
    if (a6 != 0) {
        memcpy(lbl_805A0FA8->unk4CC, a6, 4);
    } else {
        memset(lbl_805A0FA8->unk4CC, 0, 4);
    }
    lbl_805A0FA8->unk554 = a7;
    memcpy(lbl_805A0FA8->unk4D4, lbl_805A0FA8->unk4CC, 4);
    lbl_805A0FA8->profiles[0] = lbl_805A0FA8->unk218;
    lbl_805A0FA8->unk308 = 1;
    lbl_805A0FA8->unkE = 0;
    lbl_805A0FA8->unk1B4 = 0xF;
    if (fn_80349C88(DWCi_GPSetServerStatus(6)) != 0) {
        return;
    }
    lbl_805A0FA8->unk17 = 2;
    if (lbl_805A0FA8->qr2Obj == 0) {
        DWCi_QR2Startup(lbl_805A0FA8->unk218);
    }
    control = lbl_805A0FA8;
    groupId = (DWCi_GetMathRand32(10000000) + control->unk218) + 100000000;
    DWC_Printf(0x200001, "Create New Group ID:%u\n", groupId);
    lbl_805A0FA8->unk4A0 = groupId;
    control = lbl_805A0FA8;
    if (control->unkF8 == 0) {
        u32 gamename = control->unk30C;
        control->unkF8 = ServerBrowserNewA(gamename, gamename, control->unk310, 0, 0x14, 1, 0, (void*)DWCi_SBCallback, 0);
    }
    qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
}

void DWCi_ConnectToGameServerAsync(u32 pid, int a1, int a2, void* a3, void* a4, void* a5, const void* a6, void* a7) {
    u8 buf[4];
    memcpy(buf, a6, 4);
    DWCi_SetMatchCommonParam(3, 0, a1, a2);
    lbl_805A0FA8->unk488 = a3;
    lbl_805A0FA8->unk48C = a4;
    lbl_805A0FA8->unk4C8 = a5;
    memcpy(lbl_805A0FA8->unk4CC, buf, 4);
    lbl_805A0FA8->unk554 = a7;
    lbl_805A0FA8->unk1A = 1;
    {
        lbl_805A0FA8->unk34 = lbl_805A0FA8->unk218;
    }
    lbl_805A0FA8->unk17 = 1;
    lbl_805A0FA8->profiles[0] = pid;
    lbl_805A0FA8->unk1B4 = 3;
    {
        DWCMatchControl* control = lbl_805A0FA8;
        if (control->unkF8 == 0) {
            u32 gamename = control->unk30C;
            control->unkF8 = ServerBrowserNewA(gamename, gamename, control->unk310, 0, 0x14, 1, 0, (void*)DWCi_SBCallback, 0);
        }
    }
    if (lbl_805A0FA8->unkF8 == 0) {
        if (DWCi_HandleSBError(5) != 0) {
            return;
        }
    }
    if (fn_80349C88(DWCi_GPSetServerStatus(5)) != 0) {
        return;
    }
    if (lbl_805A0FA8->qr2Obj == 0) {
        if (DWCi_QR2Startup(lbl_805A0FA8->unk218) != 0) {
            return;
        }
    }
    if (lbl_805A0FA8->unk4A5 == 0) {
        if (lbl_805A0FA8->unk30 != 0 && lbl_805A0FA8->unk2E != 0) {
            if (!DWCi_StartMatching()) {
                return;
            }
        } else {
            lbl_805A0FA8->unk1B4 = 0xE;
            lbl_805A0FA8->unk210 = OSGetTime();
        }
    } else {
        qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
        if (gpIsBuddy(lbl_805A0FA8->gpConnection, lbl_805A0FA8->profiles[0])) {
            int result;
            lbl_805A0FA8->unk1B4 = 3;
            result = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result == 0) {
                return;
            }
            return;
        } else {
            lbl_805A0FA8->unk1B4 = 0xD;
            if (DWCi_HandleSBError(DWCi_SBUpdateAsync(lbl_805A0FA8->profiles[0])) != 0) {
                return;
            }
        }
    }
}

int fn_8033DB6C(u32 a0, int a1, int a2, void* a3, void* a4, u8 a5, void* a6, const void* a7, void* a8) {
    u8 buf[4];
    DWCMatchControl* control = lbl_805A0FA8;
    if (control->unkF8 == 0) {
        u32 gamename = control->unk30C;
        control->unkF8 = ServerBrowserNewA(gamename, gamename, control->unk310, 0, 0x14, 1, 0, (void*)DWCi_SBCallback, 0);
    }
    if (lbl_805A0FA8->unkF8 == 0) {
        if (DWCi_HandleSBError(5) != 0) {
            return -1;
        }
    }
    memcpy(buf, a7, 4);
    DWCi_SetMatchCommonParam(3, 0, a1, a2);
    lbl_805A0FA8->unk4A0 = a0;
    lbl_805A0FA8->unk4A4 = 0;
    lbl_805A0FA8->unk4A5 = a5;
    lbl_805A0FA8->unk4C8 = a6;
    memcpy(lbl_805A0FA8->unk4CC, buf, 4);
    lbl_805A0FA8->unk554 = a8;
    if (lbl_805A0FA8->qr2Obj == 0) {
        if (DWCi_QR2Startup(lbl_805A0FA8->unk218) != 0) {
            return 0;
        }
    }
    {
        if (lbl_805A0FA8->unk30 != 0 && lbl_805A0FA8->unk2E != 0) {
            if (!DWCi_StartMatching()) {
                return 0;
            }
        } else {
            lbl_805A0FA8->unk1B4 = 0xE;
            lbl_805A0FA8->unk210 = OSGetTime();
        }
    }
    lbl_805A0FA8->unk480 = a1;
    lbl_805A0FA8->unk484 = a2;
    lbl_805A0FA8->unk488 = a3;
    lbl_805A0FA8->unk48C = a4;
    lbl_805A0FA8->unk15 = 3;
    lbl_805A0FA8->unk17 = 1;
    qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
    lbl_805A0FA8->unk1C1 = 0;
    lbl_805A0FA8->unk210 = OSGetTime();
    return 1;
}

void DWCi_MatchProcess(BOOL fullSpec) {
    DWCMatchControl* c;
    DWCMatchControl* match;
    int result;
    int i;
    int isMe;
    u32 wait;
    DWCMatchControl* control;
    s64 elapsed;
    if (lbl_805A0FA8 == 0 || DWCi_IsError()) {
        return;
    }
    if (!fullSpec) {
        if (lbl_805A0FA8->qr2Obj != 0) {
            qr2_think(lbl_805A0FA8->qr2Obj);
        }
        if (lbl_805A0FA8->gt2Holder != 0) {
            gt2Think(*lbl_805A0FA8->gt2Holder);
        }
        return;
    }
    c = lbl_805A0FA8;
    if (c->unk1B4 == 0) {
        return;
    }
    switch (c->unk1B4) {
    case 3:
        if (c->unk1D8 != 0) {
            elapsed = OSGetTime() - c->unk1E0;
            control = lbl_805A0FA8;
            if (elapsed / (s64)(*(u32*)0x800000F8 / 4 / 1000) > control->unk1D8) {
                control->unk1D8 = 0;
                if (lbl_805A0FA8->unk4A5 != 0) {
                    DWC_Printf(0x200040, "GroupID Timeout: wait server response %d/%d.\n", lbl_805A0FA8->unk1BE, 5);
                    lbl_805A0FA8->unk1BE++;
                    if (lbl_805A0FA8->unk1BE > 5) {
                        DWCi_StopMatching(6, -80430);
                        return;
                    }
                    DWCi_RetryReserving(0);
                    return;
                } else if (lbl_805A0FA8->unk16 == 3) {
                    DWC_Printf(0x40, "Timeout: wait server response %d/%d.\n", lbl_805A0FA8->unk1BE, 5);
                    lbl_805A0FA8->unk1BE++;
                    if (lbl_805A0FA8->unk1BE > 5) {
                        DWCi_StopMatching(6, -80430);
                        return;
                    }
                    result = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        return;
                    }
                } else {
                    DWC_Printf(0x40, "NN resv(with %u) timed out. Try next server.\n", lbl_805A0FA8->profiles[0]);
                    if (!DWCi_RetryReserving(0)) {
                        return;
                    }
                }
            }
        }
        {
            DWCMatchControl* control = lbl_805A0FA8;
            if (control->unk1CC != 0) {
                wait = control->unkD * 3000 + 3000u;
                if ((s64)(OSGetTime() - control->unk1D0) / (s64)(*(u32*)0x800000F8 / 4 / 1000) >= wait) {
                    result = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 2:
    case 4:
        if (c->unkFC > 0) {
            if (c->unk1B4 == 2) {
                wait = c->unkD * 3000 + 3000u;
            } else {
                wait = (c->unkFC == 1) ? 1000 : 3000;
            }
            if ((s64)(OSGetTime() - c->unk100) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > wait) {
                if (DWCi_HandleSBError(DWCi_SBUpdateAsync(lbl_805A0FA8->unk21C)) != 0) {
                    return;
                }
                lbl_805A0FA8->unkFC = 0;
            }
        }
        break;
    case 6:
        if (c->unk1A0 != 0) {
            if ((s64)(OSGetTime() - c->unk1A0) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 25000) {
                DWC_Printf(0x40, "Timeout: wait gt2Connect().\n");
                lbl_805A0FA8->unk1A0 = 0;
                if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 6, -80430)) {
                    return;
                }
            }
        } else if (c->unk3E8 == 6) {
            if ((s64)(OSGetTime() - c->unk478) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 6000) {
                DWC_Printf(4, "RTT Timeout with DWC_MATCH_STATE_CL_GT2.\n");
                lbl_805A0FA8->unk3E9++;
                if (lbl_805A0FA8->unk3E9 > 5) {
                    lbl_805A0FA8->unk3E8 = 0xFF;
                    lbl_805A0FA8->unk3E9 = 0;
                    DWC_Printf(0x40, "Stop resending command %d.\n", 6);
                    if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 6, -80430)) {
                        return;
                    }
                } else {
                    result = DWCi_SendMatchCommand(6, lbl_805A0FA8->unk470, lbl_805A0FA8->unk3EC, lbl_805A0FA8->unk3EA, lbl_805A0FA8->unk3F0, lbl_805A0FA8->unk474);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 0x10:
        if (c->unk3E8 == 2) {
            if ((c->unk16 == 0 &&
                 (s64)(OSGetTime() - c->unk478) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 6000) ||
                ((match = lbl_805A0FA8)->unk16 != 0 &&
                 (s64)(OSGetTime() - match->unk478) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 19000)) {
                int level;
                int pid;
                DWC_Printf(0x40, "Reservation timeout. Cancel reservation.\n");
                lbl_805A0FA8->unk3E8 = 0xFF;
                lbl_805A0FA8->unk3E9 = 0;
                level = 2;
                pid = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1];
                if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                    level = 1;
                }
                if (!DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level)) {
                    return;
                }
            }
        }
        break;
    case 0x12:
        if (c->unk3E8 == 8 &&
            (s64)(OSGetTime() - c->unk478) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 30000) {
            lbl_805A0FA8->unk3E9++;
            if (lbl_805A0FA8->unk3E9 != 0) {
                lbl_805A0FA8->unk3E8 = 0xFF;
                lbl_805A0FA8->unk3E9 = 0;
                DWC_Printf(0x40, "Wait clients connecting timeout.\n");
                if (lbl_805A0FA8->unk15 == 2) {
                    int level = 2;
                    int pid = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD];
                    if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                        level = 1;
                    }
                    if (!DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level)) {
                        return;
                    }
                } else if (lbl_805A0FA8->unk16 == 2 || lbl_805A0FA8->unk16 == 3) {
                    DWC_Printf(8, "DWCi_RestartFromTimeout() shouldn't be called.\n");
                } else {
                    lbl_805A0FA8->unk1BC = 2;
                    gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                    lbl_805A0FA8->unk1BC = 0;
                    DWC_Printf(0x40, "Closed all connections and restart matching.\n");
                    DWCi_RestartFromCancel(1);
                }
            } else {
                result = DWCi_SendMatchCommand(8, lbl_805A0FA8->unk470, lbl_805A0FA8->unk3EC, lbl_805A0FA8->unk3EA, lbl_805A0FA8->unk3F0, lbl_805A0FA8->unk474);
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    return;
                }
            }
        }
        break;
    case 1:
        if (DWC_GetState() == 5) {
            DWCMatchControl* control = lbl_805A0FA8;
            if ((s64)(OSGetTime() - control->unk210) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 30000) {
                DWC_Printf(0x40, "No data from server %d/%d.\n", lbl_805A0FA8->unk1C1, 5);
                if (lbl_805A0FA8->unk1C1 >= 5) {
                    DWC_Printf(0x40, "Timeout: Connection to server was shut down.\n");
                    if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 6, -80430)) {
                        return;
                    }
                } else {
                    result = DWCi_SendMatchCommand(0x40, lbl_805A0FA8->profiles[0], lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], 0, 0);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        return;
                    }
                    lbl_805A0FA8->unk1C1++;
                    lbl_805A0FA8->unk210 = OSGetTime() - (u64)(*(u32*)0x800000F8 / 4 / 1000) * 24000;
                }
            }
        }
        break;
    case 9: {
        c->unk498 = 0;
        c->unk4A6 = 0;
        c->unk4A7 = 0;
        c->unk498 |= 1 << DWCi_GetAIDFromProfileID0(lbl_805A0FA8, c->unk218);
        isMe = (int)lbl_805A0FA8->unk218 == lbl_805A0FA8->profiles[0];
        if (isMe) {
            DWC_Printf(0x200001, "Reserve: I am Next Server!!\n");
            match = lbl_805A0FA8;
            for (i = 1; i < match->unkE + 1; i++) {
                result = DWCi_SendSBMsgCommand(0x52, match->unk38[i], match->unkB8[i], 0, 0);
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    goto queried;
                }
            }
            lbl_805A0FA8->unk1C1 = 0;
            lbl_805A0FA8->unk210 = OSGetTime();
        queried:
            lbl_805A0FA8->unk1B4 = 0xA;
            qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
            lbl_805A0FA8->unk1C1 = 0;
            lbl_805A0FA8->unk210 = OSGetTime();
        } else {
            qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
            lbl_805A0FA8->unk1B4 = 0xA;
            lbl_805A0FA8->unk1C1 = 0;
            lbl_805A0FA8->unk210 = OSGetTime();
        }
        break;
    }
    case 0xA: {
        isMe = (int)c->unk218 == c->profiles[0];
        if (isMe) {
            if ((s64)(OSGetTime() - c->unk210) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 5000) {
                match = lbl_805A0FA8;
                for (i = 1; i < match->unkE + 1; i++) {
                    result = DWCi_SendSBMsgCommand(0x52, match->unk38[i], match->unkB8[i], 0, 0);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        goto requeried;
                    }
                }
                lbl_805A0FA8->unk1C1 = 0;
                lbl_805A0FA8->unk210 = OSGetTime();
            requeried:
                if (++lbl_805A0FA8->unk4A6 > 5) {
                    DWC_Printf(0x200001, "[Error] Failed Setup Next Server.\n");
                    DWCi_StopMatching(6, -80430);
                    break;
                }
            }
            if (!(lbl_805A0FA8->unk498 ^ lbl_805A0FA8->unk49C)) {
                lbl_805A0FA8->unk1B4 = 0xB;
            }
        } else if ((s64)(OSGetTime() - c->unk210) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 60000) {
            DWC_Printf(0x200001, "Backup message timed out.\n");
            DWCi_StopMatching(6, -80430);
        }
        break;
    }
    case 0xB: {
        isMe = (int)c->unk218 == c->profiles[0];
        if (isMe) {
            DWC_Printf(0x200001, "Server Down Detected!!\n");
            DWCi_SetupGameServer_InterChange(0);
            DWC_Printf(0x200001, "I am New Server!!\n");
            qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
        } else if ((s64)(OSGetTime() - c->unk210) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 20000) {
            lbl_805A0FA8->unk1B4 = 1;
        }
        break;
    }
    case 0xC:
        if (c->unkFC > 0 &&
            (s64)(OSGetTime() - c->unk100) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 8000) {
            if (++lbl_805A0FA8->unk4A4 > 15) {
                DWCi_StopMatching(6, -80430);
            } else {
                DWC_Printf(0x200400, "Retry search host from groupID[%d/%d].\n", lbl_805A0FA8->unk4A4, 15);
                if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0)) != 0) {
                    return;
                }
                lbl_805A0FA8->unkFC = 0;
            }
        }
        break;
    case 0xE:
        if (c->unk30 != 0 && c->unk2E != 0) {
            DWCi_StartMatching();
        } else if ((s64)(OSGetTime() - c->unk210) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 30000) {
            DWCi_StopMatching(6, -80010);
        }
        break;
    default:
        break;
    }
    {
        DWCMatchControl* control = lbl_805A0FA8;
        if ((control->unk1B4 == 0x10 || control->unk1B4 == 5) && control->unk198 != 0 &&
            (s64)(OSGetTime() - control->unk198) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 10000) {
            DWC_Printf(0x40, "Timeout : wait NN retry.\n");
            DWCi_NNCompletedCallback(1, 0, 0, &lbl_805A0FA8->unk1A8);
        }
    }
    if (lbl_805A0FA8->unkF8 != 0) {
        lbl_805A0F98 = 0;
        lbl_805A0F9C = 0;
        ServerBrowserThink(lbl_805A0FA8->unkF8);
        if (lbl_805A0F9C != 0) {
            ServerBrowserFree(lbl_805A0FA8->unkF8);
            lbl_805A0FA8->unkF8 = 0;
        }
        if (lbl_805A0FA8->unkF8 != 0 && ServerBrowserState(lbl_805A0FA8->unkF8) != 0) {
            DWCMatchControl* control = lbl_805A0FA8;
            if (control->unk188 != 0 && OSGetTime() > control->unk188) {
                DWCi_StopMatching(6, -85010);
                DWC_Printf(0x400, "ServerBrowserLimitUpdate timeout.\n");
            }
        }
    }
    {
        qr2_t qr2 = lbl_805A0FA8->qr2Obj;
        if (qr2 != 0) {
            qr2_think(qr2);
            if (qr2->userstatechangerequested == 0) {
                switch (lbl_805A0FA8->unk15) {
                case 0:
                case 1:
                    switch (lbl_805A0FA8->unk1B4) {
                    case 1:
                    case 2:
                    case 3:
                    case 5:
                    case 0x10:
                        qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
                        break;
                    }
                    break;
                case 2:
                    if (lbl_805A0FA8->unk1B4 == 0x10) {
                        qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
                    }
                    break;
                }
            }
        }
    }
    lbl_805A0FA4 = 0;
    lbl_805A0FA0 = 1;
    NNThink();
    lbl_805A0FA0 = 0;
    if (lbl_805A0FA4 == 1) {
        lbl_805A0FA4 = 0;
        NNFreeNegotiateList();
    }
    if (lbl_805A0FA8->gt2Holder != 0) {
        gt2Think(*lbl_805A0FA8->gt2Holder);
    }
    {
        DWCMatchControl* control = lbl_805A0FA8;
        if (control->unk1B4 == 0x17 &&
            (s64)(OSGetTime() - control->unk208) / (s64)(*(u32*)0x800000F8 / 4 / 1000) > 3000) {
            DWC_Printf(4, "RTT Timeout with DWCi_MatchProcess.\n");
            DWC_Printf(0x40, "Timeout : Wait prior profileID.\n");
            if (DWCi_ResumeMatching() != 0) {
                return;
            }
        }
    }
    DWCi_SendServerPolling(0);
    if (!DWCi_ProcessMatchSynTimeout()) {
        return;
    }
    if (!DWCi_ProcessCancelMatchSynTimeout()) {
        return;
    }
}

int DWCi_GT2UnrecognizedMessageCallback(void* socket, u32 ip, u16 port, u8* data, int size) {
    DWCMatchAddress from;
    u8 first;
    if (size == 0 || data == 0) {
        return 0;
    }
    memset(&from, 0, sizeof(from));
    from.family = 2;
    from.ip = ip;
    from.port = SOHtoNs(port);
    first = data[0];
    if ((first == 0xFE && data[1] == 0xFD) || first == '\\') {
        DWC_Printf(0x40, "GT2 Unrecognized : Received QR2 data.\n");
        if (lbl_805A0FA8->qr2Obj != 0) {
            qr2_parse_queryA(lbl_805A0FA8->qr2Obj, data, size, &from);
        } else {
            DWC_Printf(0x40, "  ignore qr2 message.\n");
        }
    } else if (memcmp(data, lbl_8059FB68, 6) == 0) {
        DWC_Printf(0x40, "GT2 Unrecognized : Received NN data.\n");
        NNProcessData(data, size, &from);
    } else if (first == 0xFE && data[1] == 0xFE) {
        DWC_Printf(0x80, "GT2 Unrecognized : Not Connected gt2 data.\n");
        return 0;
    } else {
        DWC_Printf(8, "GT2 Unrecognized : Received unrecognized data.\n");
        return 0;
    }
    return 1;
}

int DWCi_IsLoginLatencyAcceptable(int a, int b) {
    if (lbl_805A0F94 == 0) {
        return 1;
    }
    if (a == 0 || b == 0) {
        return 0;
    }
    return __abs(a - b) <= 1;
}

int DWCi_IsGT2ConnectLatencyAcceptable(int latency, int level, int arg2, int arg3) {
    int ret = 0;
    DWC_Printf(0x200000, "Check Latency...\n");
    if (!DWCi_IsLoginLatencyAcceptable(DWCi_GetLatencyLevel(), level)) {
        DWC_Printf(0x200000, "reject latency(0).\n");
    } else if (latency <= lbl_8059F0B8) {
        DWC_Printf(0x200000, "accept latency(1).\n");
        ret = 1;
    } else if (lbl_8059F0BC <= latency) {
        DWC_Printf(0x200000, "reject latency(2).\n");
    } else if (arg2 == 1) {
        DWC_Printf(0x200000, "accept latency(3).\n");
        ret = 1;
    } else if (arg2 > 1 && latency <= arg3 + lbl_8059F0C0) {
        DWC_Printf(0x200000, "accept latency(4).\n");
        ret = 1;
    } else {
        DWC_Printf(0x200000, "reject latency(5).\n");
    }
    return ret;
}

void DWCi_GT2ConnectAttemptCallback(void* socket, void* conn, u32 ip, u16 port, int latency, const char* msg, int msgLen) {
    int idx;
    int pid = 0;
    int llv = -1;
    int numPlayers = -1;
    int threshold = -1;
    if (lbl_805A0FA8 != 0 && lbl_805A0FA8->unk1B4 == 5) {
        DWC_Printf(0x80, "DWCi_GT2ConnectAttemptCallback in DWC_MATCH_STATE_CL_NN\n");
        return;
    }
    if (lbl_805A0FA8 == 0 || lbl_805A0FA8->unk1B4 != 6 || lbl_805A0FA8->unk1BD != 0) {
        gt2Reject(conn, "Init state", -1);
        DWC_Printf(0x80, "gt2Reject was called : Init state\n");
        return;
    }
    if (lbl_8059F0B4 != -1) {
        DWC_Printf(0x200000, "[DEBUG] latency has replaced. (%d -> %d)\n", latency, lbl_8059F0B4);
        latency = lbl_8059F0B4;
    }
    DWC_Printf(0x200000, "Got DWCi_GT2ConnectAttemptCallback latency(%d) msg(%s)\n", latency, msg);
    if (msg != 0 && msgLen != 0) {
        char* endptr;
        pid = strtoul(msg, &endptr, 10);
        if (*endptr == ':') {
            const char* msgEnd = msg + msgLen - 1;
            endptr++;
            if (endptr < msgEnd) {
                llv = strtoul(endptr, &endptr, 10);
            } else {
                gt2Reject(conn, "illegal sever msg", -1);
                DWC_Printf(0x80, "gt2Reject was called : illegal sever msg[1]\n");
                return;
            }
            endptr++;
            if (endptr < msgEnd && endptr[-1] == ':') {
                numPlayers = strtoul(endptr, &endptr, 10);
            } else {
                gt2Reject(conn, "illegal sever msg", -1);
                DWC_Printf(0x80, "gt2Reject was called : illegal sever msg[2]\n");
                return;
            }
            endptr++;
            if (endptr < msgEnd && endptr[-1] == ':') {
                threshold = strtoul(endptr, &endptr, 10);
            } else {
                gt2Reject(conn, "illegal sever msg", -1);
                DWC_Printf(0x80, "gt2Reject was called : illegal sever msg[3]\n");
                return;
            }
        }
    }
    DWC_Printf(0x200000, "remote PID                     = %d\n", pid);
    if (llv != -1) {
        DWC_Printf(0x200000, "remote loginLatency Level      = %d\n", llv);
        DWC_Printf(0x200000, "remote numConnection           = %d\n", numPlayers);
        DWC_Printf(0x200000, "remote GT2ConnectJudgeLatency  = %d\n", threshold);
        DWC_Printf(0x200000, "local  latencyJudgeBase        = %d\n", lbl_805A0FA8->unk558);
    } else {
        DWC_Printf(0x200000, "remote loginLatency Level none.(not server)\n");
    }
    idx = DWCi_GT2GetConnectionListIdx();
    if (idx == -1) {
        gt2Reject(conn, "Server full", -1);
        DWC_Printf(0x80, "gt2Reject was called : Server full\n");
        DWCi_StopMatching(6, -87100);
        return;
    }
    {
        DWCMatchControl* c = lbl_805A0FA8;
        u16 hostPort;
        if (ip != c->unk228[c->unkD] || (hostPort = SONtoHs(port), hostPort != c->unk2A8[c->unkD])) {
            if (pid == lbl_805A0FA8->profiles[lbl_805A0FA8->unkD]) {
                DWC_Printf(8, "gt2Connect() came before NN complete.\n");
                lbl_805A0FA8->unk228[lbl_805A0FA8->unkD] = ip;
                lbl_805A0FA8->unk2A8[lbl_805A0FA8->unkD] = SONtoHs(port);
            } else {
                gt2Reject(conn, "Unknown connect attempt", -1);
                DWC_Printf(8, "gt2Reject was called : Unknown connect attempt from %s\n", gt2AddressToString(ip, port, 0));
                return;
            }
        }
    }
    if (llv != -1 && !DWCi_IsGT2ConnectLatencyAcceptable(latency, llv, numPlayers, threshold)) {
        gt2Reject(conn, "Latency not acceptable", -1);
        DWC_Printf(0x200000, "gt2Reject was called : Latency not acceptable (remote info: %s)\n", gt2AddressToString(ip, port, 0));
        if (lbl_805A0FA8->unk4A5 == 2) {
            lbl_805A0FA8->unk4A5 = 0;
            DWC_Printf(0x200000, "retry.\n");
        } else if (lbl_805A0FA8->unk4A5 == 1) {
            DWC_Printf(0x200000, "stop.\n");
        }
        if (lbl_805A0FA8->unk1A0 != 0) {
            DWC_Printf(0x200000, "with NN.\n");
            lbl_805A0FA8->unk1A0 = 0;
            if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 0x12, -80920)) {
                return;
            }
        } else if (lbl_805A0FA8->unk3E8 == 6) {
            DWC_Printf(0x200000, "without NN.\n");
            lbl_805A0FA8->unk3E8 = 0xFF;
            lbl_805A0FA8->unk3E9 = 0;
            DWC_Printf(0x40, "Stop resending command %d.\n", 6);
            if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 0x12, -80920)) {
                return;
            }
        }
        return;
    }
    lbl_805A0FA8->unk1A0 = 0;
    if (!gt2Accept(conn, lbl_805A0FA8->unk8)) {
        DWC_Printf(8, "Unexpected failure to gt2Accept.\n");
        DWCi_StopMatching(6, -80410);
        return;
    }
    DWC_Printf(0x80, "Accepted connection from %s (latency %d)\n", gt2AddressToString(ip, port, 0), latency);
    lbl_805A0FA8->unk3E8 = 0xFF;
    lbl_805A0FA8->unk3E9 = 0;
    if (lbl_805A0FA8->unkD == 0) {
        lbl_805A0FA8->unk1C2 = (latency >> 1) >= 0xFFFF ? 0xFFFF : latency >> 1;
        if (lbl_805A0FA8->unk55C == 0) {
            lbl_805A0FA8->unk55C = latency;
        }
    }
    {
        void** pConn = DWCi_GetGT2ConnectionByIdx(idx);
        u8* info = DWCi_GetConnectionInfoByIdx(idx);
        *pConn = conn;
        lbl_805A0FA8->unkD++;
        info[0] = idx;
        info[1] = lbl_805A0FA8->aidList[lbl_805A0FA8->unkD - 1];
        *(u16*)(info + 2) = 0;
        *(u32*)(info + 4) = 0;
        DWCi_ResetLastSomeDataRecvTimeByAid(info[1]);
        gt2SetConnectionData(conn, info);
    }
    DWCi_PostProcessConnection(2);
}

void DWCi_GT2ConnectedCallback(void* conn, int result, const char* msg, int msgLen) {
    if (lbl_805A0FA8 == 0 || (lbl_805A0FA8->unk1B4 != 6 && lbl_805A0FA8->unk1B4 != 0x11)) {
        DWC_Printf(0x80, "gt2ConnectedCallback: Already cancel\n");
        return;
    }
    if (result != 0) {
        if (msg == 0) {
            msg = "";
        }
        DWC_Printf(0x80, "GT2 connect failed %d: %s\n", result, msg);
        if (result == 5) {
            return;
        }
        if (result == 6) {
            lbl_805A0FA8->_0C++;
            if (lbl_805A0FA8->_0C > 5) {
                int level;
                u32 pid;
                DWC_Printf(0x80, "gt2Connect() retry over.\n");
                lbl_805A0FA8->_0C = 0;
                level = 2;
                pid = lbl_805A0FA8->profiles[lbl_805A0FA8->_14];
                if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                    level = 1;
                }
                DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level);
            } else {
                char initMsg[24];
                DWCMatchControl* c;
                int err;
                DWC_Printf(0x80, "Retry to gt2Connect.\n");
                if (lbl_805A0FA8->unk1B4 == 0x11) {
                    int llv = DWCi_GetLatencyLevel();
                    snprintf(initMsg, 0x18, "%u:%02d:%02d:%d", lbl_805A0FA8->unk218, llv, lbl_805A0FA8->unkE + 1, lbl_805A0FA8->unk558);
                    DWC_Printf(0x200004, "Send server info(%s).\n", initMsg);
                } else {
                    DWC_Printf(0x200004, "not Send server info .\n");
                    snprintf(initMsg, 0x18, "%u", lbl_805A0FA8->unk218);
                }
                c = lbl_805A0FA8;
                err = gt2Connect(*c->gt2Holder, 0, gt2AddressToString(c->unk228[c->_14], c->unk2A8[c->_14], 0), initMsg, -1, 5000, c->unk8, 0);
                if (err == 1) {
                    fn_8034A790(err);
                } else if (err != 0) {
                    int level = 2;
                    u32 pid = lbl_805A0FA8->profiles[lbl_805A0FA8->_14];
                    if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                        level = 1;
                    }
                    if (DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level) == 0) {
                        return;
                    }
                }
            }
        } else if (strcmp(msg, "Latency not acceptable") == 0) {
            DWC_Printf(0x200004, "GT2 REJECTED.\n");
            lbl_805A0FA8->_0C = 0;
            if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                u8 savedIdx;
                DWC_Printf(0x200004, "Not connected once before. restart.\n");
                if (lbl_805A0FA8->unk16 == 1) {
                    savedIdx = lbl_805A0FA8->unk1B9;
                }
                DWCi_CancelPreConnectedServerProcessWithResetLevel(lbl_805A0FA8->profiles[lbl_805A0FA8->_14], 1);
                if (lbl_805A0FA8->unk16 == 1) {
                    lbl_805A0FA8->unk1B9 = savedIdx;
                }
            } else {
                int level;
                u32 pid;
                DWC_Printf(0x200004, "CANCEL.\n");
                level = 2;
                pid = lbl_805A0FA8->profiles[lbl_805A0FA8->_14];
                if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                    level = 1;
                }
                DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level);
            }
        } else {
            int level = 2;
            u32 pid = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1];
            if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                level = 1;
            }
            if (DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level) == 0) {
                return;
            }
        }
    } else {
        int idx;
        DWC_Printf(0x80, "GT2 connected.\n");
        idx = DWCi_GT2GetConnectionListIdx();
        if (idx == -1) {
            DWC_Printf(8, "Don't continue matching without closing connections!!\n");
            DWCi_StopMatching(6, -87100);
        } else {
            void** pConn = DWCi_GetGT2ConnectionByIdx(idx);
            u8* info = DWCi_GetConnectionInfoByIdx(idx);
            *pConn = conn;
            lbl_805A0FA8->unkD++;
            info[0] = idx;
            *(u16*)(info + 2) = 0;
            *(u32*)(info + 4) = 0;
            info[1] = lbl_805A0FA8->aidList[lbl_805A0FA8->unkD];
            gt2SetConnectionData(conn, info);
            DWCi_ResetLastSomeDataRecvTimeByAid(info[1]);
            if (lbl_805A0FA8->unk1B4 == 0x11) {
                DWCi_PostProcessConnection(0);
            } else {
                DWCi_PostProcessConnection(1);
            }
        }
    }
}

void DWCi_MatchGPRecvBuddyMsgCallback(int connection, u32 profileId, u8* message) {
    u8 data[128][4];
    char text[16];
    int count;
    int j;
    DWC_Printf(0x40, "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n", message[0], profileId);
    for (count = 0; count < 128; count++) {
        if (DWCi_GetGPBuddyAdditionalMsg(text, (char*)(message + 1), count) == -1) {
            break;
        }
        for (j = 0; j < 4; j++) {
            data[count][j] = DWCi_HexAsciiToU8(text[j * 2], text[j * 2 + 1]);
        }
    }
    DWCi_ProcessRecvMatchCommand(message[0], profileId, 0, 0, (u32*)data, count);
}

void DWCi_StopMatching(DWCErrorType error, int errorCode) {
    if (lbl_805A0FA8 == 0 || error == 0) {
        return;
    }
    lbl_805A0FA8->unk1BC = 2;
    gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
    lbl_805A0FA8->unk1BC = 0;
    DWCi_SetError(error, errorCode);
    DWCi_GPSetServerStatus(1);
    {
        DWCMatchControl* control = lbl_805A0FA8;
        ((void (*)(int, int, int, int, int, int))control->unk480)(
            error, 0, control->unk224 == 0 ? 1 : 0, control->unk15 == 2 ? 1 : 0,
            DWCi_GetFriendListIndex(control->unk224), control->unk484);
    }
    DWCi_CloseMatching();
}

void DWCi_ClearQR2Key(void) {
    if (lbl_805A0FA8->unk15 != 2) {
        lbl_805A0FA8->_14 = 0;
        lbl_805A0FA8->unk18 = 0;
        qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
    }
}

void DWCi_ProcessMatchSynPacket(u8 aid, int type, u8* data) {
    DWC_Printf(0x80, "Received SYN %d packet from aid %d.\n", type - 2, aid);
    switch (type) {
    case 2:
        if (lbl_805A0FA8->unk1B4 == 1) {
            u8 idx;
            if (data[0] == 1) {
                lbl_805A0FA8->unk224 = 0;
            }
            idx = data[1];
            lbl_805A0FA8->aidList[idx] = data[2];
            lbl_805A0FA8->profiles[idx] = lbl_805A0FA8->unk218;
            if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
                lbl_805A0FA8->unk18 = lbl_805A0FA8->unkD;
            }
            lbl_805A0FA8->unk1C1 = 0;
            lbl_805A0FA8->unk1B4 = 8;
        }
        DWCi_SendMatchSynPacket(aid, 3);
        break;
    case 3:
        if (lbl_805A0FA8->unk1B4 == 0x15) {
            u16 val;
            u32 bitmap;
            int i;
            val = data[0] | (data[1] << 8);
            lbl_805A0FA8->unk1E8 |= (1 << aid);
            if (val > lbl_805A0FA8->unk1C2) {
                lbl_805A0FA8->unk1C2 = val;
            }
            if (lbl_805A0FA8->unk558 == 0) {
                DWC_Printf(0x200000, "Update gt2ConnectionLatencyJudgeBase\n");
                lbl_805A0FA8->unk558 = (u32)val << 1;
            }
            bitmap = 0;
            for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                bitmap |= (1 << lbl_805A0FA8->aidList[i]);
            }
            if (bitmap == lbl_805A0FA8->unk1E8) {
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    DWCi_SendMatchSynPacket(lbl_805A0FA8->aidList[i], 4);
                }
                lbl_805A0FA8->unk1B4 = 0x16;
                DWC_Printf(0x80, "Wait max latency %d msec.\n", lbl_805A0FA8->unk1C2);
            }
        } else {
            DWCi_SendMatchSynPacket(aid, 4);
        }
        break;
    case 4:
        if (lbl_805A0FA8->unk1B4 == 8) {
            lbl_805A0FA8->unk558 = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
            DWC_Printf(0x200000, "Got SVR gt2ConnectionLatencyJudgeBase:%d\n", lbl_805A0FA8->unk558);
            DWCi_PostProcessConnection(4);
        }
        break;
    }
}

int DWCi_ProcessMatchClosing(int error, int errorCode) {
    if (DWC_GetState() != 5) {
        return 0;
    }
    if (lbl_805A0FA8->unk15 == 2) {
        DWC_Printf(4, "DWCi_ProcessMatchClosing: SC_SV.\n");
        return 1;
    }
    if (error != 0) {
        DWCi_StopMatching(error, errorCode - 80000);
        return 1;
    }
    lbl_805A0FA8->aidList[0] = 0;
    if (lbl_805A0FA8->unk1BD == 1 || ((u8)(lbl_805A0FA8->unk1BC + 0xFF) <= 1)) {
        return 1;
    }
    if (lbl_805A0FA8->unk1A8.cookie != 0) {
        NNCancel(lbl_805A0FA8->unk1A8.cookie);
        lbl_805A0FA8->unk1A8.cookie = 0;
    }
    if (lbl_805A0FA8->unkD != 0) {
        if (lbl_805A0FA8->unk1BC == 0) {
            lbl_805A0FA8->unk1BC = 3;
            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
        }
    } else {
        if (lbl_805A0FA8->unk15 == 3) {
            DWCi_StopMatching(6, -80430);
        } else if (lbl_805A0FA8->unk220 != 0) {
            DWC_Printf(0x40, "Reserve NN to %u.\n", lbl_805A0FA8->unk220);
            DWCi_ResumeMatching();
        } else if (lbl_805A0FA8->unk1B4 == 1) {
            DWC_Printf(0x40, "Wait prior profileID.\n");
            lbl_805A0FA8->unk1B4 = 0x17;
            lbl_805A0FA8->unk208 = OSGetTime();
        } else {
            DWC_Printf(0x40, "Restart matching immediately.\n");
            DWCi_RestartFromCancel(1);
        }
    }
    return 1;
}

void DWCi_ProcessMatchSCClosing(int clientPid) {
    int level;
    if (lbl_805A0FA8->unk1BC == 2) {
        return;
    }
    level = 2;
    if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
        if (lbl_805A0FA8->unkF == 0) {
            level = 1;
        }
    }
    DWCi_CancelPreConnectedServerProcessWithResetLevel(clientPid, level);
}

int DWCi_DeleteHostByIndex(int index, int count) {
    int pid;
    int i;
    if (lbl_805A0FA8 == 0) {
        return 0;
    }
    pid = lbl_805A0FA8->profiles[index];
    lbl_805A0FA8->unk308 &= ~(1 << lbl_805A0FA8->aidList[index]);
    DWCi_SetNumValidConnection();
    if (index < count - 1) {
        for (i = 0; i < count - index - 1; i++) {
            lbl_805A0FA8->unk38[index + i] = lbl_805A0FA8->unk38[index + i + 1];
            lbl_805A0FA8->unkB8[index + i] = lbl_805A0FA8->unkB8[index + i + 1];
            lbl_805A0FA8->profiles[index + i] = lbl_805A0FA8->profiles[index + i + 1];
            lbl_805A0FA8->unk228[index + i] = lbl_805A0FA8->unk228[index + i + 1];
            lbl_805A0FA8->unk2A8[index + i] = lbl_805A0FA8->unk2A8[index + i + 1];
            lbl_805A0FA8->aidList[index + i] = lbl_805A0FA8->aidList[index + i + 1];
        }
    }
    if (count > 0) {
        lbl_805A0FA8->unk38[count - 1] = 0;
        lbl_805A0FA8->unkB8[count - 1] = 0;
        lbl_805A0FA8->profiles[count - 1] = 0;
        lbl_805A0FA8->unk228[count - 1] = 0;
        lbl_805A0FA8->unk2A8[count - 1] = 0;
        lbl_805A0FA8->aidList[count - 1] = 0;
    }
    return pid;
}

void DWCi_SetNumValidConnection(void) {
    int count = -1;
    int i;
    for (i = 0; i < 32; i++) {
        if ((1 << i) & lbl_805A0FA8->unk308) {
            count++;
        }
    }
    if (count == -1) {
        lbl_805A0FA8->unkE = 0;
    } else {
        lbl_805A0FA8->unkE = count;
    }
}

int DWCi_GetAllAIDList(u8** aidList) {
    if (lbl_805A0FA8 == 0) {
        return 0;
    }
    *aidList = lbl_805A0FA8->aidList;
    return lbl_805A0FA8->unkD + 1;
}

int DWCi_GetValidAIDList(u8** aidList) {
    int i;
    if (lbl_805A0FA8 == 0) {
        return 0;
    }
    memset(lbl_80533FE8, 0, 0x20);
    for (i = 0; i <= lbl_805A0FA8->unkE; i++) {
        if ((lbl_805A0FA8->unk308 & (1 << lbl_805A0FA8->aidList[i])) == 0) {
            break;
        }
        lbl_80533FE8[i] = lbl_805A0FA8->aidList[i];
    }
    *aidList = lbl_80533FE8;
    return lbl_805A0FA8->unkE + 1;
}

int DWCi_GPSetServerStatus(int status) {
    char value[12];
    char buffer[39];
    snprintf(value, 12, "%u", lbl_805A0FA8->unk19 + 1);
    DWC_SetCommonKeyValueString("SCM", value, buffer, 0x2F);
    snprintf(value, 12, "%u", lbl_805A0FA8->unkD + 1);
    DWC_AddCommonKeyValueString("SCN", value, buffer, 0x2F);
    DWC_AddCommonKeyValueString("MDF", lbl_805A0FA8->unk1BA != 0 ? "Y" : "N", buffer, 0x2F);
    snprintf(value, 12, "%u", 11);
    DWC_AddCommonKeyValueString("VER", value, buffer, 0x2F);
    snprintf(value, 12, "%u", DWCi_GetLatencyLevel());
    DWC_AddCommonKeyValueString("LLV", value, buffer, 0x2F);
    return DWCi_SetGPStatus(status, buffer, 0);
}

void DWCi_ShutdownMatch(void) {
    int i;
    DWCMatchEntry* entry;
    lbl_805A0FA8 = 0;
    if (lbl_805A0F90 != 0) {
        DWC_Free(4, lbl_805A0F90, 0);
        lbl_805A0F90 = 0;
    }
    entry = lbl_805338B0;
    for (i = 0; i < 0x9A; i++, entry++) {
        if (entry->unk4 != 0) {
            DWC_Free(4, entry->unk4, 0);
        }
    }
    memset(lbl_805338B0, 0, 0x738);
}

BOOL DWCi_IsShutdownMatch(void) {
    return lbl_805A0FA8 == 0;
}

int DWCi_GetLatencyLevel(void) {
    s64 ms = lbl_805A0FA8->unk4C0 / (s64)(*(u32*)0x800000F8 / 4 / 1000);
    int level;
    if (lbl_8059F0B0 != -1) {
        return lbl_8059F0B0;
    }
    level = ((int)ms + 4999) / 5000;
    if (level > 10) {
        level = 10;
    }
    return level;
}

void DWCi_ResetMatchParam(int level) {
    lbl_805A0FA8->_0C = 0;
    lbl_805A0FA8->unk190 = 0;
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk192 = DWCi_GetMathRand32(0x10000);
    }
    lbl_805A0FA8->unk194 = 0;
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk198 = 0;
        c->unk1A0 = 0;
        c->unk1B8 = 0;
    }
    lbl_805A0FA8->unk1BD = 0;
    lbl_805A0FA8->unk1BE = 0;
    lbl_805A0FA8->unk1BF = 0;
    lbl_805A0FA8->unk1C0 = 0;
    lbl_805A0FA8->_1BB = 0;
    lbl_805A0FA8->unk1BC = 0;
    lbl_805A0FA8->unk1C4 = 0;
    lbl_805A0FA8->unk1C6 = 0;
    lbl_805A0FA8->unk1C8 = 0;
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk1F8 = 0;
        c->unk208 = 0;
        memset(&c->unk3E8, 0, 0x98);
    }
    if (level == 2) {
        lbl_805A0FA8->_14 = lbl_805A0FA8->unkD;
        if ((int)lbl_805A0FA8->unk17 == 2) {
            lbl_805A0FA8->unk1B4 = 0xF;
        } else if ((int)lbl_805A0FA8->unk17 == 1) {
            lbl_805A0FA8->unk1B4 = 1;
        } else {
            DWC_Printf(0x200008, "DWCi_ResetMatchParam: Host is Free!\n");
        }
        return;
    }
    lbl_805A0FA8->unkD = 0;
    lbl_805A0FA8->unkE = 0;
    lbl_805A0FA8->_14 = 0;
    lbl_805A0FA8->unk1A = 0;
    lbl_805A0FA8->unk34 = 0;
    lbl_805A0FA8->unkFC = 0;
    lbl_805A0FA8->unk1B9 = 0;
    lbl_805A0FA8->unk1C2 = 0;
    lbl_805A0FA8->unk1CC = 0;
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk1D0 = 0;
        c->unk1D8 = 0;
    }
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk1E0 = 0;
        c->unk1E8 = 0;
    }
    lbl_805A0FA8->unk21C = 0;
    lbl_805A0FA8->unk220 = 0;
    lbl_805A0FA8->unk308 = 0;
    memset(lbl_805A0FA8->unk38, 0, 0x80);
    memset(lbl_805A0FA8->unkB8, 0, 0x40);
    memset(lbl_805A0FA8->profiles, 0, 0x80);
    memset(&lbl_805A0FA8->unk1A8, 0, 0xC);
    memset(lbl_805A0FA8->unk228, 0, 0x80);
    memset(lbl_805A0FA8->unk2A8, 0, 0x40);
    memset(lbl_805A0FA8->aidList, 0, 0x20);
    memset(&lbl_805A0FA8->unk360, 0, 0x84);
    lbl_805A0FA8->unk498 = 0;
    lbl_805A0FA8->unk49C = 0;
    lbl_805A0FA8->unk4A4 = 0;
    lbl_805A0FA8->unk4B0 = 1;
    lbl_805A0FA8->unk17 = 0;
    lbl_805A0FA8->unkF = 0;
    lbl_805A0FA8->unk4C8 = 0;
    lbl_805A0FA8->unk554 = 0;
    memset(lbl_805A0FA8->aidList, 0, 0x20);
    if (level == 1) {
        if (lbl_805A0FA8->unk16 == 0) {
            lbl_805A0FA8->unk1B4 = 2;
        } else if (lbl_805A0FA8->unk16 == 1) {
            lbl_805A0FA8->unk1B4 = 3;
        }
        return;
    }
    lbl_805A0FA8->unk15 = 0;
    lbl_805A0FA8->unk18 = 0;
    lbl_805A0FA8->unk2C = 0;
    lbl_805A0FA8->unk224 = 0;
    lbl_805A0FA8->unk1BA = 0;
    lbl_805A0FA8->unk1C1 = 0;
    {
        DWCMatchControl* c = lbl_805A0FA8;
        c->unk210 = 0;
        c->unk488 = 0;
    }
    lbl_805A0FA8->unk48C = 0;
    memset(lbl_805A0FA8->unk4D4, 0, 0x80);
    memset(lbl_805A0FA8->unk4D0, 0, 4);
    memset(lbl_805A0FA8->unk4CC, 0, 4);
    lbl_805A0FA8->unk558 = 0;
    lbl_805A0FA8->unk55C = 0;
}

void DWCi_SetMatchCommonParam(u8 type, u8 count, int callback, int parameter) {
    DWCi_ResetMatchParam(0);
    lbl_805A0FA8->unk15 = type;
    lbl_805A0FA8->unk18 = count;
    lbl_805A0FA8->unk480 = callback;
    lbl_805A0FA8->unk484 = parameter;
    lbl_805A0FA8->unk191 = 0;
    lbl_805A0FA8->aidList[0] = 0;
    fn_8037B354(0x32, "dwc_pid");
    fn_8037B354(0x33, "dwc_mtype");
    fn_8037B354(0x34, "dwc_mresv");
    fn_8037B354(0x35, "dwc_mver");
    fn_8037B354(0x36, "dwc_eval");
    fn_8037B354(0x37, "dwc_groupid");
    fn_8037B354(0x38, "dwc_loginlv");
    lbl_805A0FA8->unk17 = 0;
    fn_8037B354(0x39, "dwc_hoststate");
    lbl_805A0FA8->unk4B0 = 1;
    lbl_805A0FA8->unk19 = count;
    fn_8037B354(0x3A, "dwc_suspend");
    lbl_805A0FA8->unk1C = 0;
    lbl_805A0FA8->unk28 = 0;
    lbl_805A0FA8->unk20 = 0;
}

void DWCi_CloseMatching(void) {
    int i;
    DWCMatchEntry* entry;
    DWC_Printf(0x40, " Close Matching....\n");
    if (lbl_805A0FA8 != 0) {
        if (lbl_805A0FA8->unkF8 != 0) {
            if (lbl_805A0F98 == 0) {
                ServerBrowserFree(lbl_805A0FA8->unkF8);
                lbl_805A0FA8->unkF8 = 0;
            } else {
                lbl_805A0F9C = 1;
            }
        }
        if (lbl_805A0FA0 == 0) {
            NNFreeNegotiateList();
        } else {
            lbl_805A0FA4 = 1;
        }
        lbl_805A0FA8->unk1B4 = 0;
        if (lbl_805A0F90 != 0) {
            DWC_Free(4, lbl_805A0F90, 0);
            lbl_805A0F90 = 0;
        }
        entry = lbl_805338B0;
        for (i = 0; i < 0x9A; i++, entry++) {
            if (entry->unk4 != 0) {
                DWC_Free(4, entry->unk4, 0);
            }
        }
        memset(lbl_805338B0, 0, 0x738);
        lbl_805A0FA8->unk2C = 1;
    }
}

int DWCi_SBUpdateAsync(int pid) {
    enum { HOST_STATE_0 = 0, HOST_STATE_2 = 2 }; // HYPOTHESIS: an enum, its ternary keeps the branch
    char filter[0x100];
    u8 keys[0xD0];
    int keyCount;
    int async = 1;
    int err;
    keyCount = 11;
    keys[0] = 8;
    keys[1] = 0xA;
    keys[2] = 0x32;
    keys[3] = 0x33;
    keys[4] = 0x34;
    keys[5] = 0x35;
    keys[6] = 0x36;
    keys[7] = 0x37;
    keys[8] = 0x38;
    keys[9] = 0x39;
    keys[10] = 0x3A;
    if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
        int i;
        for (i = 0; i < 0x9A; i++) {
            if (lbl_805338B0[i].unk0 != 0) {
                keys[keyCount] = lbl_805338B0[i].unk0;
                keyCount++;
            }
        }
    }
    switch (lbl_805A0FA8->unk1B4) {
    case 2: {
        u32 targetPid = lbl_805A0FA8->unk220;
        if (targetPid == 0) {
            int matchType = lbl_805A0FA8->unk16;
            u8 maxPlayers = lbl_805A0FA8->unk18;
            u32 myPid = lbl_805A0FA8->unk218;
            snprintf(filter, 0x100, "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s", "dwc_mver", 0xB, "dwc_pid", myPid, maxPlayers, maxPlayers, "dwc_mtype", matchType, "dwc_mresv", "dwc_pid");
            if (lbl_805A0F94 == 1) {
                s32 ms = (s32)(lbl_805A0FA8->unk4C0 / (s64)(*(u32*)0x800000F8 / 4 / 1000));
                int overrideLv = lbl_8059F0B0;
                int minLv;
                int maxLv;
                if (DWCi_CalcLatencyLevelFromMs(ms, overrideLv) == 0) {
                    minLv = 0;
                    maxLv = 0;
                } else {
                    minLv = DWCi_CalcLatencyLevelFromMs(ms, overrideLv) - 1;
                    maxLv = DWCi_CalcLatencyLevelFromMs(ms, overrideLv) + 1;
                    if (minLv < 1) {
                        minLv = 1;
                    }
                    if (maxLv > 10) {
                        maxLv = 10;
                    }
                }
                snprintf(filter, 0x100, "%s and (%u <= %s and %s <= %u)", filter, minLv, "dwc_loginlv", "dwc_loginlv", maxLv);
            }
            if (lbl_805A0FA8->unk16 == 0) {
                snprintf(filter, 0x100, "%s and (%s = %u)", filter, "dwc_hoststate", lbl_805A0FA8->unk4B0 != 0 ? HOST_STATE_2 : HOST_STATE_0);
                lbl_805A0FA8->unk4B0 ^= 1;
            }
            snprintf(filter, 0x100, "%s and (%s = %u)", filter, "dwc_suspend", 0);
            if (lbl_805A0F90 != 0) {
                snprintf(filter, 0x100, "%s and (%s)", filter, lbl_805A0F90);
            }
        } else {
            pid = targetPid;
            goto pid_filter;
        }
        break;
    }
    case 3:
    case 4:
    pid_filter:
        snprintf(filter, 0x100, "%s = %u", "dwc_pid", pid);
        lbl_805A0FA8->unk21C = pid;
        break;
    case 9:
    case 10:
    case 11:
        snprintf(filter, 0x100, "%s = %u", "dwc_pid", pid);
        async = 0;
        break;
    case 0xC:
        snprintf(filter, 0x100, "(%s = %u) and (%s = %u) and (%s != %u)", "dwc_groupid", lbl_805A0FA8->unk4A0, "dwc_hoststate", 2, "dwc_pid", lbl_805A0FA8->unk218);
        break;
    case 0xD:
        snprintf(filter, 0x100, "%s = %u", "dwc_pid", pid);
        break;
    default:
        DWC_Printf(2, "---DWCi_SBUpdateAsync() illegal state %d.\n", lbl_805A0FA8->unk1B4);
        break;
    }
    DWC_Printf(0x40, "ServerBrowserFilter : %s\n", filter);
    ServerBrowserClear(lbl_805A0FA8->unkF8);
    err = ServerBrowserLimitUpdateA(lbl_805A0FA8->unkF8, async, 0, keys, keyCount, filter, 6);
    if (err != 0 && err == 2) {
        DWC_Printf(0x400, "Retry\n");
    }
    if (err == 0) {
        lbl_805A0FA8->unk188 = OSGetTime() + (u64)(*(u32*)0x800000F8 / 4 / 1000) * 30000;
        DWC_Printf(4, "ServerBrowserLimitUpdate timeout set.(%s)\n", __FUNCTION__);
    }
    return err;
}

int DWCi_NNStartupAsync(int isServer, int cookie, void* server) {
    int retryCount;
    u32 newCookie;
    int idx = lbl_805A0FA8->_14;
    int needNN;
    int ret = 0;
    DWCMatchNNInfo* info[1]; // MATCH-ONLY: one-element array colours the pointer like an inlined local.
    DWCMatchControl* control;
    if (isServer == 0) {
        newCookie = (lbl_805A0FA8->unk218 & 0xFFFF) | (lbl_805A0FA8->unk192 << 16);
        if (SBServerHasPrivateAddress(server)) {
            if (SBServerGetPublicInetAddress(server) == ServerBrowserGetMyPublicIPAddr(lbl_805A0FA8->unkF8)) {
                DWC_Printf(0x40, "Server[%d] is behind same NAT as me.\n", idx);
                control = lbl_805A0FA8;
                control->unk228[idx] = SBServerGetPrivateInetAddress(server);
                control = lbl_805A0FA8;
                control->unk2A8[idx] = SBServerGetPrivateQueryPort(server);
                needNN = 0;
            } else {
                DWC_Printf(0x40, "Server[%d] is behind NAT.\n", idx);
                needNN = 1;
            }
        } else {
            if (DWCi_IsPrivateIP(SONtoHl(SOGetHostID()))) {
                DWC_Printf(0x40, "Server[%d] is not behind NAT. But I'm behind NAT.\n", idx);
                needNN = 1;
            } else {
                DWC_Printf(0x40, "Both I and Server[%d] are not behind NAT.\n", idx);
                control = lbl_805A0FA8;
                control->unk228[idx] = SBServerGetPublicInetAddress(server);
                control = lbl_805A0FA8;
                control->unk2A8[idx] = SBServerGetPublicQueryPort(server);
                needNN = 0;
            }
        }
        if (needNN != 0) {
            control = lbl_805A0FA8;
            control->unk192 = DWCi_GetMathRand32(0x10000);
            lbl_805A0FA8->unk1A8.cookie = newCookie;
        } else {
            u32 data[2];
            int res;
            data[0] = SOGetHostID();
            data[1] = DWCi_Swap32(gt2GetLocalPort(*lbl_805A0FA8->gt2Holder));
            control = lbl_805A0FA8;
            res = DWCi_SendMatchCommand(6, control->profiles[idx], SBServerGetPublicInetAddress(server), SBServerGetPublicQueryPort(server), data, 2);
            lbl_805A0FA8->unk3E9 = 0;
            if (res != 0) {
                return 2;
            }
            lbl_805A0FA8->unk1A8.cookie = 0;
        }
        lbl_805A0FA8->unk1A8.isServer = 0;
        lbl_805A0FA8->unk1A8.unk1 = 0;
        control = lbl_805A0FA8;
        control->unk1A8.port = SBServerGetPublicQueryPort(server);
        control = lbl_805A0FA8;
        control->unk1A8.ip = SBServerGetPublicInetAddress(server);
    } else {
        lbl_805A0FA8->unk1A8.isServer = 1;
        needNN = 1;
        lbl_805A0FA8->unk1A8.unk1 = 0;
        lbl_805A0FA8->unk1A8.port = 0;
        lbl_805A0FA8->unk1A8.ip = 0;
        lbl_805A0FA8->unk1A8.cookie = cookie;
    }
    if (needNN != 0) {
        control = lbl_805A0FA8;
        info[0] = &control->unk1A8;
        if (info[0]->isServer == 0) {
            if (DWCi_HandleSBError(ServerBrowserSendNatNegotiateCookieToServerA(control->unkF8, gt2AddressToString(info[0]->ip, 0, 0), info[0]->port, info[0]->cookie)) != 0) {
                ret = 2;
                goto end;
            }
            DWC_Printf(0x40, "Send NN cookie = %x.\n", info[0]->cookie);
        }
        // HYPOTHESIS: a retry loop with a limit of one pass. It explains the leftover compares and the early address loads.
        for (retryCount = 0; retryCount < 1; retryCount++) {
            ret = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET(*lbl_805A0FA8->gt2Holder), info[0]->cookie, info[0]->isServer, DWCi_NNProgressCallback, DWCi_NNCompletedCallback, info[0]);
            if (ret != 0) {
                if (ret == 3) {
                    DWC_Printf(4, " dns error occurs when NatNegotiation begin... retry\n");
                }
            }
        }
    } else {
        DWCi_NNCompletedCallback(0, gt2GetSocketSOCKET(*lbl_805A0FA8->gt2Holder), 0, &lbl_805A0FA8->unk1A8);
        lbl_805A0FA8->unk1A0 = 0;
    }
end:
    return ret;
}

int DWCi_SendMatchCommand(u8 cmd, u32 pid, u32 ip, u16 port, u32* data, int count) {
    char addBuf[512];
    char msgBuf[512];
    char hexBuf[16];
    void* conn;
    int hdrLen;
    int addLen;
    u8* p;
    int n;
    int i;
    char* body;
    int ret;
    int len = 0;
    if (gpIsBuddy(lbl_805A0FA8->gpConnection, pid)) {
        DWC_Printf(0x200004, "SEND BUDDY MSG TO PID:%u\n", pid);
        if (data != 0 && count != 0) {
            p = (u8*)data;
            len = snprintf(addBuf, 0x200, "%02x%02x%02x%02x", p[0], p[1], p[2], p[3]);
            p += 4;
            for (i = 1; i < count; i++) {
                n = snprintf(hexBuf, 0x10, "/%02x%02x%02x%02x", p[0], p[1], p[2], p[3]);
                DWCi_Np_CPUCopyFast(addBuf + len, hexBuf, n);
                len += n;
                p += 4;
            }
        }
        addBuf[len] = 0;
        conn = lbl_805A0FA8->gpConnection;
        hdrLen = snprintf(msgBuf, 0x200, "%s%dv%s", "GPCM", 11, "MAT");
        msgBuf[hdrLen] = cmd;
        body = &msgBuf[1] + hdrLen;
        *body = 0;
        addLen = strlen(addBuf);
        DWCi_Np_CPUCopyFast(body, addBuf, addLen);
        body[addLen] = 0;
        ret = gpSendBuddyMessageA(conn, pid, msgBuf);
        DWC_Printf(0x40, "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", cmd, pid);
    } else {
        if (ip == 0 && port == 0) {
            DWC_Printf(0x200004, "SEND SB MSG ip/port CMD(%02x) search[pid=%u]\n", cmd, pid);
            for (i = 0; i < 32; i++) {
                if ((int)pid == lbl_805A0FA8->profiles[i]) {
                    ip = lbl_805A0FA8->unk38[i];
                    port = lbl_805A0FA8->unkB8[i];
                    DWC_Printf(0x200004, "SEND SB MSG ip/port search **found[%d]**\n", i);
                    break;
                }
            }
        }
        DWC_Printf(0x200004, "SEND SB MSG TO IP/PORT:(%08x:%d)\n", ip, port);
        ret = DWCi_SendSBMsgCommand(cmd, ip, port, data, count);
    }
    if (cmd == 2 || cmd == 6 || cmd == 8 || cmd == 9) {
        DWCMatchControl* c;
        lbl_805A0FA8->unk3E8 = cmd;
        lbl_805A0FA8->unk3EA = port;
        lbl_805A0FA8->unk3EC = ip;
        lbl_805A0FA8->unk470 = pid;
        lbl_805A0FA8->unk474 = count;
        {
            s64 t = OSGetTime();
            c = lbl_805A0FA8;
            c->unk478 = t;
        }
        if (data != 0 && count != 0) {
            DWCi_Np_CPUCopyFast(c->unk3F0, data, count * 4);
        }
    }
    return ret;
}

int DWCi_SendSBMsgCommand(u8 command, u32 ip, u16 port, u32* data, int count) {
    int retryCount;
    DWCSBCommandMessage message;
    int result;
    DWCMatchControl* control;
    if (data != 0 && count != 0) {
        DWCi_Np_CPUCopyFast(message.data, data, count * 4);
    } else {
        count = 0;
    }
    strcpy(message.magic, "SBCM");
    message.version = 0x0B000000;
    message.command = command;
    message.size = count * 4;
    message.port = (lbl_805A0FA8->unk2E >> 8) | (lbl_805A0FA8->unk2E << 8);
    message.ip = lbl_805A0FA8->unk30;
    message.profileId = DWCi_Swap32(lbl_805A0FA8->unk218);
    DWC_Printf(0x40, "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", command, ip, port);
    control = lbl_805A0FA8;
    // HYPOTHESIS: a retry loop with a limit of one pass. It explains the leftover compares and the early address loads.
    for (retryCount = 0; retryCount < 1; retryCount++) {
        result = ServerBrowserSendMessageToServerA(control->unkF8, gt2AddressToString(ip, 0, 0), port, (char*)&message, message.size + 0x14);
        if (result == 0) {
            break;
        }
        if (result != 2) {
            break;
        }
    }
    return result;
}

int DWCi_GetGPBuddyAdditionalMsg(char* out, char* message, int index) {
    char* end;
    char* separator;
    int length;
    int i;
    end = strchr(message, 0);
    for (i = 0; i < index; i++) {
        separator = strchr(message, '/');
        if (separator == 0) {
            return -1;
        }
        message = separator + 1;
    }
    separator = strchr(message, '/');
    if (separator == 0) {
        separator = end;
    }
    if (message == separator) {
        return -1;
    }
    length = separator - message;
    DWCi_Np_CPUCopyFast(out, message, length);
    out[length] = 0;
    return length;
}

int DWCi_ProcessRecvMatchCommand(u8 command, u32 profileId, u32 ip, u16 port, const u32* data, int count) {
    u32 sendData[0x44]; // HYPOTHESIS: length guessed from the stack frame
    int sendCount = 0;
    u32 userData;
    int result;
    int i;
    int isMe;
    if (lbl_805A0FA8 == 0 || lbl_805A0FA8->unk1B4 == 0) {
        return 1;
    }
    if (DWC_GetState() == 5 && lbl_805A0FA8->unk1B4 == 1 && (int)profileId == lbl_805A0FA8->profiles[0]) {
        lbl_805A0FA8->unk1C1 = 0;
        {
            s64 now = OSGetTime();
            lbl_805A0FA8->unk210 = now;
        }
    }
    switch (command) {
    case 1:
    case 0xB:
        if (ip == 0 && port == 0) {
            ip = data[1];
            port = DWCi_Swap32(data[2]);
            DWC_Printf(4, "friend IP:%d.%d.%d.%d, port:%d\n", ip >> 24, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF, port);
        }
        userData = data[4];
        memcpy(lbl_805A0FA8->unk4D0, &userData, 4);
        command = fn_80346220(profileId, ip, port, DWCi_Swap32(data[0]), command == 0xB ? 1 : 0, DWCi_Swap32(data[3]) != 0 ? 1 : 0);
        if (command == 2) {
            lbl_805A0FA8->unk1F0 = 0;
            result = DWCi_ProcessResvOK(profileId, ip, port);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
            {
                DWCMatchControl* control = lbl_805A0FA8;
                if (control->unk15 == 2 && control->unk1B4 != 0x10 && control->unk488 != 0) {
                    ((void (*)(int, void*))control->unk488)(DWCi_GetFriendListIndex(profileId), control->unk48C);
                }
            }
            sendData[0] = DWCi_Swap32(lbl_805A0FA8->_14);
            for (sendCount = 1; sendCount <= lbl_805A0FA8->_14; sendCount++) {
                sendData[sendCount] = DWCi_Swap32(lbl_805A0FA8->profiles[sendCount]);
            }
            sendData[sendCount++] = lbl_805A0FA8->unk30;
            sendData[sendCount++] = DWCi_Swap32(lbl_805A0FA8->unk2E);
            if (lbl_805A0FA8->unk15 == 2) {
                sendData[sendCount++] = DWCi_Swap32(lbl_805A0FA8->unk1BA);
                sendData[sendCount++] = DWCi_Swap32(lbl_805A0FA8->aidList[0]);
                sendData[sendCount++] = DWCi_Swap32(lbl_805A0FA8->unk4A0);
                sendData[sendCount++] = DWCi_Swap32(lbl_805A0FA8->unk19);
                sendData[sendCount++] = *(u32*)lbl_805A0FA8->unk4CC;
                DWC_Printf(0x200001, "Send <DWC_MATCH_COMMAND_RESV_OK> to: [%u]\n", profileId);
                DWC_Printf(0x200001, "Send distantFriend(%d)\n", lbl_805A0FA8->unk1BA);
                DWC_Printf(0x200001, "Send Server AID(%d)\n", lbl_805A0FA8->aidList[0]);
                DWC_Printf(0x200001, "Send Group ID(%d)\n", lbl_805A0FA8->unk4A0);
                DWC_Printf(0x200001, "Send Max Entry(%d)\n", lbl_805A0FA8->unk18);
            }
            lbl_805A0FA8->unk1B4 = 0x10;
        } else if (command == 3) {
            if ((lbl_805A0FA8->unk18 != 0 && lbl_805A0FA8->_14 == lbl_805A0FA8->unk19) ||
                DWCi_GetSuspendMatchingInlined() == 1) {
                if (DWCi_GetSuspendMatchingInlined()) {
                    DWC_Printf(0x200001, "send RESV_DENY. This Domain is already closed.\n");
                    sendData[0] = DWCi_Swap32(0x11);
                } else {
                    DWC_Printf(0x200001, "send RESV_DENY. Game server is fully occupied.\n");
                    sendData[0] = DWCi_Swap32(0x10);
                }
                sendCount = 1;
            } else {
                DWC_Printf(0x200001, "send RESV_DENY. The condition was not satisfied.\n");
                sendData[0] = DWCi_Swap32(0x12);
                sendCount = 1;
            }
        } else if (command == 0x80) {
            sendData[0] = DWCi_Swap32(lbl_805A0FA8->unk4A0);
            sendCount = 1;
        }
        if (command != 0xFF) {
            result = DWCi_SendMatchCommand(command, profileId, ip, port, sendData, sendCount);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
        }
        break;
    case 2: {
        u32 pidCount = DWCi_Swap32(data[0]);
        if (lbl_805A0FA8->unk1B4 != 3) {
            break;
        }
        DWC_Printf(0x40, "Succeeded NN reservation.\n");
        if ((int)profileId != lbl_805A0FA8->unk21C) {
            break;
        }
        lbl_805A0FA8->unk220 = 0;
        lbl_805A0FA8->_1BB = 0;
        lbl_805A0FA8->unk1D8 = 0;
        lbl_805A0FA8->unk1CC = 0;
        lbl_805A0FA8->unk38[0] = data[pidCount + 1];
        lbl_805A0FA8->unkB8[0] = DWCi_Swap32(data[pidCount + 2]);
        lbl_805A0FA8->unk1C8 = data[pidCount + 1];
        lbl_805A0FA8->unk1C6 = DWCi_Swap32(data[pidCount + 2]);
        DWC_Printf(4, "Server IP:%d.%d.%d.%d, port:%d\n", lbl_805A0FA8->unk1C8 >> 24, (lbl_805A0FA8->unk1C8 >> 16) & 0xFF, (lbl_805A0FA8->unk1C8 >> 8) & 0xFF, lbl_805A0FA8->unk1C8 & 0xFF, lbl_805A0FA8->unk1C6);
        if (lbl_805A0FA8->unk15 == 3) {
            u32 serverData;
            lbl_805A0FA8->unk1BA = DWCi_Swap32(data[pidCount + 3]);
            lbl_805A0FA8->aidList[0] = DWCi_Swap32(data[pidCount + 4]);
            lbl_805A0FA8->unk4A0 = DWCi_Swap32(data[pidCount + 5]);
            lbl_805A0FA8->unk19 = DWCi_Swap32(data[pidCount + 6]);
            serverData = data[pidCount + 7];
            memcpy(&lbl_805A0FA8->unk4D4[lbl_805A0FA8->aidList[0]], &serverData, 4);
            DWC_Printf(0x200004, "Recv distantFriend:%d\n", lbl_805A0FA8->unk1BA);
            DWC_Printf(0x200004, "Recv Server AID:%d\n", lbl_805A0FA8->aidList[0]);
            DWC_Printf(0x210000, "Recv GroupID:%u.\n", lbl_805A0FA8->unk4A0);
            DWC_Printf(0x210000, "Recv Max Entry:%d.\n", lbl_805A0FA8->unk18);
            {
                u8* bytes = (u8*)&lbl_805A0FA8->unk4D4[lbl_805A0FA8->aidList[0]];
                DWC_Printf(0x210000, "Recv User Data: 0[%d] 1[%d] 2[%d] 3[%d].\n", bytes[0], bytes[1], bytes[2], bytes[3]);
            }
        }
        if (lbl_805A0FA8->unk16 == 1) {
            int accepted;
            if (lbl_805A0FA8->unk1BA != 0 && lbl_805A0FA8->unk1B4 == 3) {
                accepted = 1;
            } else {
                u32 j;
                for (j = 0; j < pidCount; j++) {
                    if (!DWCi_IsInFriendIdxList(DWCi_Swap32(data[j + 1]))) {
                        accepted = 0;
                        goto checkedServer;
                    }
                    if (lbl_805A0FA8->unk1BA != 0 && lbl_805A0FA8->unk1B4 == 1) {
                        accepted = 1;
                        goto checkedServer;
                    }
                }
                accepted = 1;
            }
        checkedServer:
            if (accepted) {
                if (lbl_805A0FA8->unkD != 0) {
                    u32 copyCount = data[0] + 2;
                    if (copyCount > 2) {
                        DWCi_Np_CPUCopyFast(lbl_805A0FA8->unk368, &data[1], (copyCount - 2) * 4);
                    }
                    lbl_805A0FA8->unk360 = copyCount - 1;
                    lbl_805A0FA8->unk364 = profileId;
                }
            } else {
                DWC_Printf(0x40, "But some clients are not friends.\n");
                result = DWCi_SendMatchCommand(5, profileId, lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], 0, 0);
                lbl_805A0FA8->unk21C = 0;
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    return 0;
                }
                result = DWCi_SendResvCommandToFriend(0, 0, profileId);
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    return 0;
                }
                break;
            }
        }
        if (lbl_805A0FA8->unk16 == 0) {
            if (lbl_805A0FA8->unkD != 0) {
                u32 copyCount = data[0] + 2;
                if (copyCount > 2) {
                    DWCi_Np_CPUCopyFast(lbl_805A0FA8->unk368, &data[1], (copyCount - 2) * 4);
                }
                lbl_805A0FA8->unk360 = copyCount - 1;
                lbl_805A0FA8->unk364 = profileId;
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    result = DWCi_SendMatchCommand(0xA, lbl_805A0FA8->profiles[i], lbl_805A0FA8->unk38[i], lbl_805A0FA8->unkB8[i], &lbl_805A0FA8->unk360, lbl_805A0FA8->unk360 + 1);
                    // MATCH-ONLY: a switch keeps the original's `beq 8; b` pair, an if does not.
                    switch (result) {
                    case 0:
                        break;
                    default:
                        goto closedClients;
                    }
                }
                lbl_805A0FA8->unk1A = 0;
                lbl_805A0FA8->unk34 = 0;
                lbl_805A0FA8->unk1BC = 1;
                gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                lbl_805A0FA8->unk1BC = 0;
                DWC_Printf(0x40, "Closed all connections. Begin NN to %u\n", lbl_805A0FA8->unk21C);
                result = 0;
            closedClients:
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    return 0;
                }
            }
            lbl_805A0FA8->unk1B4 = 5;
            if (DWCi_HandleNNError(DWCi_NNStartupAsync(0, 0, ServerBrowserGetServer(lbl_805A0FA8->unkF8, 0))) != 0) {
                return 0;
            }
        } else {
            lbl_805A0FA8->unk1B4 = 4;
            if (DWCi_HandleSBError(DWCi_SBUpdateAsync(profileId)) != 0) {
                return 0;
            }
        }
        break;
    }
    case 3:
        if (lbl_805A0FA8->unk1B4 == 3 && (int)profileId == lbl_805A0FA8->unk21C) {
            DWC_Printf(0x40, "Reservation was denied by %u.\n", profileId);
            if (count > 0) {
                u32 reason = DWCi_Swap32(data[0]);
                if (reason != 0) {
                    if (reason == 0x10) {
                        DWC_Printf(0x40, "Game server is fully occupied.\n");
                    } else if (reason == 0x11) {
                        DWC_Printf(0x40, "This domain is already closed.\n");
                    } else if (reason == 0x12) {
                        DWC_Printf(0x40, "The condition was not satisfied.\n");
                    }
                    if (lbl_805A0FA8->unk4A5 == 1 || lbl_805A0FA8->unk16 == 3) {
                        DWCi_StopMatching(0xD, 0);
                        return 0;
                    }
                }
            }
            if (lbl_805A0FA8->unk4A5 == 1) {
                DWCi_StopMatching(6, -80410);
                return 0;
            }
            return DWCi_RetryReserving(lbl_805A0FA8->unk21C);
        }
        break;
    case 4:
        if (lbl_805A0FA8->unk1B4 == 3 && (int)profileId == lbl_805A0FA8->unk21C) {
            {
                s64 now = OSGetTime();
                lbl_805A0FA8->unk1E0 = now;
            }
            if ((lbl_805A0FA8->unk220 != 0 && lbl_805A0FA8->_1BB < 0x10) || lbl_805A0FA8->unk15 == 3) {
                lbl_805A0FA8->unk1CC = 1;
                {
                    s64 now = OSGetTime();
                    lbl_805A0FA8->unk1D0 = now;
                }
                if (lbl_805A0FA8->unk15 != 3) {
                    lbl_805A0FA8->_1BB++;
                }
            } else {
                lbl_805A0FA8->unk220 = 0;
                lbl_805A0FA8->_1BB = 0;
                if (lbl_805A0FA8->unk16 == 0) {
                    lbl_805A0FA8->unk1B4 = 2;
                    lbl_805A0FA8->unkFC = 1;
                    {
                        s64 now = OSGetTime();
                        lbl_805A0FA8->unk100 = now;
                    }
                } else if (lbl_805A0FA8->unk16 == 1) {
                    DWCi_SendResvCommandToFriend(1, 0, 0);
                }
            }
        }
        break;
    case 5:
        if (lbl_805A0FA8->unk1A != 0 && (int)profileId == (int)lbl_805A0FA8->unk34) {
            int level;
            if (lbl_805A0FA8->unk15 == 2 && lbl_805A0FA8->unkD == 1 && (int)profileId == lbl_805A0FA8->profiles[1]) {
                gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
            }
            level = 2;
            if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                level = 1;
            }
            if (!DWCi_CancelPreConnectedServerProcessWithResetLevel(profileId, level)) {
                return 0;
            }
        }
        break;
    case 0x80: {
        u32 groupId = DWCi_Swap32(data[0]);
        DWC_Printf(0x200040, "Recv GroupID(%d). Try to connect server from this GroupID.\n", groupId);
        fn_8033A534();
        fn_8033DB6C(groupId, lbl_805A0FA8->unk480, lbl_805A0FA8->unk484, lbl_805A0FA8->unk488, lbl_805A0FA8->unk48C, 2, lbl_805A0FA8->unk4C8, lbl_805A0FA8->unk4CC, lbl_805A0FA8->unk554);
        break;
    }
    case 6: {
        u32 hostIp = data[0];
        u16 hostPort = DWCi_Swap32(data[1]);
        DWCMatchAddress address;
        DWC_Printf(0x40, "NN parent is behind same NAT as me. Received IP %x & port %d\n", hostIp, hostPort);
        if (lbl_805A0FA8->unk1B4 == 1) {
            lbl_805A0FA8->unk1B4 = 5;
        } else if ((lbl_805A0FA8->unk1B4 != 5 && lbl_805A0FA8->unk1B4 != 0x10) || (int)profileId != (int)lbl_805A0FA8->unk34) {
            DWC_Printf(0x40, "But already canceled reservation.\n");
            break;
        }
        lbl_805A0FA8->unk3E8 = 0xFF;
        if ((int)profileId != lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1]) {
            lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1] = profileId;
        }
        address.ip = hostIp;
        address.port = SOHtoNs(hostPort);
        lbl_805A0FA8->unk1A8.isServer = 1;
        {
            DWCMatchControl* control = lbl_805A0FA8;
            DWCi_NNCompletedCallback(0, gt2GetSocketSOCKET(*control->gt2Holder), &address, &control->unk1A8);
        }
        lbl_805A0FA8->unk1A0 = 0;
        break;
    }
    case 7: {
        u8 newAid;
        int newPid;
        if (lbl_805A0FA8->unk1B4 != 1 || (int)profileId != lbl_805A0FA8->profiles[0]) {
            DWC_Printf(4, "Ignore delayed NEW_PID_AID command.\n");
            break;
        }
        lbl_805A0FA8->unk498 = 0;
        newPid = DWCi_Swap32(data[0]);
        newAid = DWCi_Swap32(data[1]);
        if (lbl_805A0FA8->unk16 == 1 && lbl_805A0FA8->unk1BA == 0) {
            sendData[0] = DWCi_Swap32(DWCi_IsInFriendIdxList(newPid));
            DWC_Printf(0x40, "profileID %d is acceptable? - %d.\n", newPid, sendData[0]);
            result = DWCi_SendMatchCommand(0x20, profileId, ip, port, sendData, 1);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
        }
        lbl_805A0FA8->profiles[lbl_805A0FA8->_14 + 1] = newPid;
        lbl_805A0FA8->aidList[lbl_805A0FA8->_14 + 1] = newAid;
        lbl_805A0FA8->unk38[lbl_805A0FA8->_14 + 1] = data[2];
        lbl_805A0FA8->unkB8[lbl_805A0FA8->_14 + 1] = DWCi_Swap32(data[3]);
        userData = data[4];
        memcpy(&lbl_805A0FA8->unk4D4[newAid], &userData, 4);
        qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
        {
            DWCMatchControl* control = lbl_805A0FA8;
            if (control->unk488 != 0) {
                ((void (*)(int, void*))control->unk488)(DWCi_GetFriendListIndex(newPid), control->unk48C);
            }
        }
        DWC_Printf(0x40, "Received new client's profileID = %u & aid = %d.\n", newPid, newAid);
        break;
    }
    case 8: {
        int nextPid;
        u32 index;
        u8 aid;
        u32 nextData;
        if (lbl_805A0FA8->unk1B4 != 1 || (int)profileId != lbl_805A0FA8->profiles[0]) {
            DWC_Printf(4, "Ignore delayed LINK_CLS_REQ command.\n");
            break;
        }
        nextPid = DWCi_Swap32(data[0]);
        if (nextPid == 0) {
            u32 slot = DWCi_Swap32(data[1]);
            lbl_805A0FA8->aidList[slot] = DWCi_Swap32(data[2]);
            lbl_805A0FA8->profiles[slot] = lbl_805A0FA8->unk218;
            DWCi_PostProcessConnection(3);
            break;
        }
        index = DWCi_Swap32(data[1]);
        aid = DWCi_Swap32(data[2]);
        if (nextPid == lbl_805A0FA8->profiles[index] && index == lbl_805A0FA8->unkD - 1) {
            u32 swappedPid = DWCi_Swap32(nextPid);
            DWC_Printf(0x40, "Resend command %d for delayed command %d.\n", 9, 8);
            result = DWCi_SendMatchCommand(9, profileId, lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], &swappedPid, 1);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
            break;
        }
        lbl_805A0FA8->profiles[index] = nextPid;
        lbl_805A0FA8->aidList[index] = aid;
        lbl_805A0FA8->unk38[index] = data[3];
        lbl_805A0FA8->unkB8[index] = DWCi_Swap32(data[4]);
        lbl_805A0FA8->unk1C8 = data[3];
        lbl_805A0FA8->unk1C6 = DWCi_Swap32(data[4]);
        DWC_Printf(4, "Client IP:%d.%d.%d.%d, port:%d\n", lbl_805A0FA8->unk1C8 >> 24, (lbl_805A0FA8->unk1C8 >> 16) & 0xFF, (lbl_805A0FA8->unk1C8 >> 8) & 0xFF, lbl_805A0FA8->unk1C8 & 0xFF, lbl_805A0FA8->unk1C6);
        nextData = data[5];
        memcpy(&lbl_805A0FA8->unk4D4[aid], &nextData, 4);
        lbl_805A0FA8->unk1B4 = 4;
        DWC_Printf(0x40, "Next, try to connect to %u.\n", nextPid);
        if (DWCi_HandleSBError(DWCi_SBUpdateAsync(nextPid)) != 0) {
            return 0;
        }
        lbl_805A0FA8->unk1D8 = 0;
        lbl_805A0FA8->unk1CC = 0;
        break;
    }
    case 9:
        if (lbl_805A0FA8->unk1B4 == 0x12) {
            u32 nextPid = DWCi_Swap32(data[0]);
            if (nextPid == (u32)lbl_805A0FA8->profiles[lbl_805A0FA8->unk1B8 + 1]) {
                lbl_805A0FA8->unk1B8++;
                DWCi_PostProcessConnection(0);
                break;
            }
        }
        DWC_Printf(0x40, "Ignore delayed command %d.\n", 9);
        break;
    case 0xA: {
        int accepted;
        if (lbl_805A0FA8->unk1B4 != 1 && lbl_805A0FA8->unk1B4 != 0x17) {
            DWC_Printf(4, "Ignore delayed CLOSE_LINK command.\n");
            break;
        }
        if (lbl_805A0FA8->unk16 == 0) {
            goto acceptNext;
        }
        {
            u32 pidCount = DWCi_Swap32(data[0]);
            if (lbl_805A0FA8->unk1BA != 0 && lbl_805A0FA8->unk1B4 == 3) {
                accepted = 1;
            } else {
                u32 j;
                for (j = 0; j < pidCount; j++) {
                    if (!DWCi_IsInFriendIdxList(DWCi_Swap32(data[j + 1]))) {
                        accepted = 0;
                        goto checkedNext;
                    }
                    if (lbl_805A0FA8->unk1BA != 0 && lbl_805A0FA8->unk1B4 == 1) {
                        accepted = 1;
                        goto checkedNext;
                    }
                }
                accepted = 1;
            }
        }
    checkedNext:
        if (accepted) {
        acceptNext:
            lbl_805A0FA8->unk220 = DWCi_Swap32(data[1]);
            lbl_805A0FA8->_1BB = 0;
            DWC_Printf(0x40, "Received close command. Next try to %u.\n", DWCi_Swap32(data[1]));
        } else {
            lbl_805A0FA8->unk220 = 0;
            DWC_Printf(0x40, "Received close command. Server %u or its clients are not friends.\n", DWCi_Swap32(data[1]));
        }
        if (lbl_805A0FA8->unkD != 0) {
            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
        } else if (DWCi_ResumeMatching() != 0) {
            return 0;
        }
        break;
    }
    case 0xC:
        if ((int)profileId != lbl_805A0FA8->profiles[0]) {
            DWC_Printf(4, "Ignore delayed CANCEL command.\n");
            break;
        }
        DWC_Printf(0x40, "Received cancel command from %u data[0] = %d.\n", profileId, DWCi_Swap32(data[0]));
        DWC_Printf(4, "numHost nn=%d gt2=%d, state %d\n", lbl_805A0FA8->_14, lbl_805A0FA8->unkD, lbl_805A0FA8->unk1B4);
        if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
            if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(profileId, 6, -80430)) {
                return 0;
            }
        } else if (lbl_805A0FA8->unk15 == 3) {
            lbl_805A0FA8->unk224 = profileId;
            lbl_805A0FA8->unk1BC = 2;
            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
            lbl_805A0FA8->unk1BC = 0;
            DWCi_RestartFromCancel(0);
        }
        break;
    case 0xD:
    case 0xE:
    case 0xF:
        if (!DWCi_ProcessCancelMatchSynCommand(profileId, command, DWCi_Swap32(data[0]))) {
            return 0;
        }
        break;
    case 0x10:
        if ((int)profileId != lbl_805A0FA8->profiles[0]) {
            return 1;
        }
        DWC_Printf(4, "Close shutdown client.\n");
        for (i = 0; i < count; i++) {
            u8 aid = DWCi_GetAIDFromProfileID1(DWCi_Swap32(data[i]));
            if (aid != 0xFF) {
                DWC_CloseConnectionHard(aid);
            }
        }
        break;
    case 0x20:
        if (lbl_805A0FA8->unk16 == 1 && lbl_805A0FA8->unk1BA == 0) {
            for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                if ((int)profileId == lbl_805A0FA8->profiles[i]) {
                    DWC_Printf(0x40, "New client was accepted? - %d.\n", DWCi_Swap32(data[0]));
                    if (DWCi_Swap32(data[0]) == 0) {
                        if (lbl_805A0FA8->unk1B4 == 0x10 || lbl_805A0FA8->unk1B4 == 0x11) {
                            u32 cancelData = 0;
                            result = 0;
                            if (lbl_805A0FA8->unk1A != 0 && lbl_805A0FA8->unk34 != 0 && (int)lbl_805A0FA8->unk34 != (int)lbl_805A0FA8->unk218) {
                                int index = lbl_805A0FA8->unkD + 1;
                                result = DWCi_SendMatchCommand(0xC, lbl_805A0FA8->unk34, lbl_805A0FA8->unk38[index], lbl_805A0FA8->unkB8[index], &cancelData, 1);
                                lbl_805A0FA8->unk1A = 0;
                                lbl_805A0FA8->unk34 = 0;
                            }
                            if (lbl_805A0FA8->unk16 == 0) {
                                result = DWCi_HandleSBError(result);
                            } else {
                                result = fn_80349C88(result);
                            }
                            if (result != 0) {
                                return 0;
                            }
                        }
                        if (lbl_805A0FA8->unk1A8.cookie != 0) {
                            NNCancel(lbl_805A0FA8->unk1A8.cookie);
                            lbl_805A0FA8->unk1A8.cookie = 0;
                        }
                        if (lbl_805A0FA8->unk16 == 2 || lbl_805A0FA8->unk16 == 3) {
                            DWC_Printf(8, "DWCi_RestartFromTimeout() shouldn't be called.\n");
                        } else {
                            lbl_805A0FA8->unk1BC = 2;
                            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                            lbl_805A0FA8->unk1BC = 0;
                            DWC_Printf(0x40, "Closed all connections and restart matching.\n");
                            DWCi_RestartFromCancel(1);
                        }
                    } else {
                        lbl_805A0FA8->unk1F0 |= 1 << DWCi_GetAIDFromProfileID1(profileId);
                    }
                    break;
                }
            }
        }
        break;
    case 0x40:
        for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
            if ((int)profileId == lbl_805A0FA8->profiles[i]) {
                result = DWCi_SendMatchCommand(0x41, profileId, ip, port, 0, 0);
                if (lbl_805A0FA8->unk16 == 0) {
                    result = DWCi_HandleSBError(result);
                } else {
                    result = fn_80349C88(result);
                }
                if (result != 0) {
                    return 0;
                }
                break;
            }
        }
        break;
    case 0x41:
        break;
    case 0x52: {
        u8 aid;
        int isDown;
        isMe = (int)lbl_805A0FA8->unk218 == lbl_805A0FA8->profiles[0];
        if (isMe) {
            DWC_Printf(0x210000, "WARN!! SVDOWNQUERY to Next server!!\n");
            return 0;
        }
        aid = DWCi_GetAIDFromProfileID0(lbl_805A0FA8, lbl_805A0FA8->unk218);
        if (aid == 0xFF) {
            return 0;
        }
        isDown = ((1 << aid) & lbl_805A0FA8->unk498) ? 1 : 0;
        result = DWCi_SendMatchCommand(isDown ? 0x53 : 0x54, profileId, ip, port, 0, 0);
        if (lbl_805A0FA8->unk16 == 0) {
            result = DWCi_HandleSBError(result);
        } else {
            result = fn_80349C88(result);
        }
        if (result != 0) {
            return 0;
        }
        DWC_Printf(0x210000, "Send ServerDown is %s:%u.\n", isDown ? "down" : "alive", profileId);
        {
            s64 now = OSGetTime();
            lbl_805A0FA8->unk210 = now;
        }
        if (isDown) {
            lbl_805A0FA8->unk1B4 = 1;
        }
        break;
    }
    case 0x53: {
        isMe = (int)lbl_805A0FA8->unk218 == lbl_805A0FA8->profiles[0];
        if (isMe) {
            u8 aid = DWCi_GetAIDFromProfileID0(lbl_805A0FA8, profileId);
            if (aid == 0xFF) {
                DWC_Printf(0x210000, "WARN!! idx of PID %u is 0xff.\n", profileId);
                return 0;
            }
            lbl_805A0FA8->unk498 |= 1 << aid;
            DWC_Printf(0x210000, "Recv ServerDown State: ACK:%u.\n", profileId);
            result = DWCi_SendMatchCommand(0x53, profileId, ip, port, 0, 0);
            DWC_Printf(0x210000, "Send ACK to [%u]: IP:%d Port:%d\n", profileId, ip, port);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                DWC_Printf(0x210000, "Send Failed!\n");
                return 0;
            }
        } else {
            DWC_Printf(0x210000, "Recv ACK From Backup.\n");
        }
        break;
    }
    case 0x54:
        if (++lbl_805A0FA8->unk4A7 > lbl_805A0FA8->unkD * 8) {
            fn_8033A534();
        } else {
            DWC_Printf(0x210000, "Recv ServerDown State: NAK:%u.\n", profileId);
            {
                s64 now = OSGetTime();
                lbl_805A0FA8->unk210 = now;
            }
        }
        break;
    case 0x5F:
        DWC_Printf(0x210000, "WARN!! recv SVDOWN_ERR! force shutdown.\n");
        fn_8033A534();
        break;
    case 0x70:
        DWCi_SBUpdateAsync(0);
        lbl_805A0FA8->unk1C1 = 0;
        {
            s64 now = OSGetTime();
            lbl_805A0FA8->unk210 = now;
        }
        lbl_805A0FA8->unk1B4 = 0xC;
        DWC_Printf(0x210000, "Retry SB Search.\n");
        break;
    case 0x81:
        if (lbl_805A0FA8->unk1B4 == 0xA) {
            DWC_Printf(0x210000, "Recv Server Polling: Return WAITNG from SV_DOWN2.\n");
            lbl_805A0FA8->unk1B4 = 1;
        }
        break;
    case 0x82: {
        u32 senderPid = DWCi_Swap32(data[0]);
        u8 fromServer = DWCi_Swap32(data[1]);
        u8 suspend = DWCi_Swap32(data[2]);
        int suspended;
        if (DWCi_GetAIDFromProfileID0(lbl_805A0FA8, senderPid) == 0xFF) {
            DWC_Printf(4, "Ignore suspend cmd(from [%u] who isn't in list).\n", senderPid);
            break;
        }
        if ((int)lbl_805A0FA8->unk17 == 2) {
            u8 aid = DWCi_Swap32(data[3]);
            if (fromServer == 1) {
                DWC_Printf(4, "Ignore suspend cmd(from SV[%u],I'm SV).\n", senderPid);
                break;
            }
            DWC_Printf(0x210000, "Server: AID(%u) suspend(%u).\n", aid, suspend);
            DWCi_StartupRequestMatching(aid, suspend, 1);
            suspended = DWCi_GetSuspendMatchingInlined();
            if ((suspend != 0 && suspended != 0) || (suspend == 0 && suspended == 0)) {
                DWC_Printf(0x210000, "Suspend Matching(%s) completed!\n", suspend ? "TRUE" : "FALSE");
                qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
            }
        } else if ((int)lbl_805A0FA8->unk17 == 1) {
            u32 bitmap = DWCi_Swap32(data[3]);
            if (fromServer == 0) {
                DWC_Printf(4, "Ignore suspend cmd(from CL[%u],I'm CL).\n", senderPid);
                break;
            }
            DWC_Printf(0x210000, "Client: suspend(%u). Bitmap(%u)\n", suspend, bitmap);
            lbl_805A0FA8->unk1C = bitmap;
            suspended = DWCi_GetSuspendMatchingInlined();
            if ((suspend != 0 && suspended != 0) || (suspend == 0 && suspended == 0)) {
                DWC_Printf(0x210000, "Suspend Matching(%s) completed!\n", suspend ? "TRUE" : "FALSE");
                qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
            }
        }
        break;
    }
    default:
        DWC_Printf(2, "Received unexpected matching command 0x%02x.\n", command);
        break;
    }
    return 1;
}

u8 fn_80346220(u32 pid, u32 ip, u16 port, u32 arg3, int arg4, int arg5) {
    u8 ret;
    switch (lbl_805A0FA8->unk17) {
    case 1:
        if (lbl_805A0FA8->unk4A0 != 0) {
            DWC_Printf(0x200040, "I am Client. I have GroupID.\n");
            if (lbl_805A0FA8->unk19 != 0 && lbl_805A0FA8->_14 == lbl_805A0FA8->unk19) {
                DWC_Printf(0x200040, "Deny. NumEntry:%d NNFinishCount: %d\n", lbl_805A0FA8->unk18, lbl_805A0FA8->_14);
                ret = 3;
            } else if (arg3 == 1 && lbl_805A0FA8->unk16 != 1) {
                DWC_Printf(0x200040, "match type is not friend match!\n");
                ret = 3;
            } else if (DWCi_GetSuspendMatchingInlined()) {
                DWC_Printf(0x200040, "Deny. This domain has already been closed.\n");
                ret = 3;
            } else if (arg3 == 1 && !gpIsBuddy(lbl_805A0FA8->gpConnection, pid)) {
                DWC_Printf(0x200040, "but this host is not a friend. Ignore this reservation.\n");
                ret = 0xFF;
            } else if (lbl_805A0FA8->unk4C8 != 0 && !((int (*)(void*, void*))lbl_805A0FA8->unk4C8)(lbl_805A0FA8->unk4D0, lbl_805A0FA8->unk554)) {
                ret = 3;
            } else {
                ret = 0x80;
                DWC_Printf(0x200040, "Send GroupID(%d) NumEntry:%d NNFinishCount: %d\n", lbl_805A0FA8->unk18, lbl_805A0FA8->_14);
            }
        } else {
            ret = 3;
        }
        break;
    case 0:
    case 2:
        ret = fn_8034649C(pid, ip, port, arg3, arg4, arg5);
        break;
    }
    return ret;
}

u8 fn_8034649C(int pid, u32 ip, u16 port, u32 arg3, int arg4, int arg5) {
    u8 ret;
    if (arg5 == 0) {
        if (lbl_805A0FA8->unk16 == 1) {
            if (!gpIsBuddy(lbl_805A0FA8->gpConnection, pid)) {
                return 0xFF;
            }
            if (!DWCi_IsInFriendIdxList(pid)) {
                DWC_Printf(0x40, "This friend doesn't exist in friendIdxList.\n");
                return 3;
            }
        } else if (lbl_805A0FA8->unk16 == 2) {
            if (!gpIsBuddy(lbl_805A0FA8->gpConnection, pid)) {
                return 0xFF;
            }
        }
    }
    {
        DWCMatchControl* c = lbl_805A0FA8;
        u8 maxNum;
        if (c->unk16 == 0 || c->unk16 == 1) {
        }
        maxNum = c->unk19;
        if ((int)c->_14 == (int)maxNum) {
            ret = 3;
        } else if (DWCi_GetSuspendMatchingInlined()) {
            ret = 3;
        } else {
            int state = lbl_805A0FA8->unk1B4;
            if ((state != 0xF && state != 2 && state != 3) || (lbl_805A0FA8->unk30 == 0 && lbl_805A0FA8->unk2E == 0) || (ip == 0 && port == 0)) {
                if (state == 0x10 && pid == (int)lbl_805A0FA8->unk34) {
                    lbl_805A0FA8->unk478 = OSGetTime();
                    return 2;
                }
                {
                    DWC_Printf(0x200040, "please wait: qr2IP:%u qr2Port:%u qr2IPM:%u qr2PortM: %u\n", ip, port, lbl_805A0FA8->unk30, lbl_805A0FA8->unk2E);
                }
                ret = 4;
            } else {
                if (lbl_805A0FA8->unk21C != 0) {
                    if (pid == lbl_805A0FA8->unk21C) {
                        if (arg4 != 0 || ((int)lbl_805A0FA8->unk218 < pid && pid != (int)lbl_805A0FA8->unk220)) {
                            ret = 2;
                        } else {
                            ret = 0xFF;
                        }
                    } else {
                        ret = 3;
                    }
                } else {
                    ret = 2;
                }
            }
        }
    }
    if (ret == 2) {
        if (lbl_805A0FA8->unk4C8 != 0 && !((int (*)(void*, void*))lbl_805A0FA8->unk4C8)(lbl_805A0FA8->unk4D0, lbl_805A0FA8->unk554)) {
            return 3;
        }
        if (lbl_805A0FA8->unk17 == 0) {
            DWCi_SetupGameServer_InterChange(1);
        }
    }
    return ret;
}

int DWCi_ProcessResvOK(u32 pid, u32 ip, u16 port) {
    u32 data[16];
    u8 aid;
    int i;
    int res;
    if (lbl_805A0FA8->unk1A != 0 && (int)pid == (int)lbl_805A0FA8->unk34) {
        return 0;
    }
    lbl_805A0FA8->unk1A = 1;
    lbl_805A0FA8->unk34 = pid;
    lbl_805A0FA8->unk1CC = 0;
    lbl_805A0FA8->unk1D8 = 0;
    qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
    lbl_805A0FA8->unk21C = 0;
    lbl_805A0FA8->profiles[lbl_805A0FA8->_14 + 1] = pid;
    lbl_805A0FA8->unk38[lbl_805A0FA8->_14 + 1] = ip;
    lbl_805A0FA8->unkB8[lbl_805A0FA8->_14 + 1] = port;
    lbl_805A0FA8->unk1C8 = ip;
    lbl_805A0FA8->unk1C6 = port;
    for (aid = 0; aid < 32; aid++) {
        int j[1]; // MATCH-ONLY: one-element array colours the counter like an inlined local.
        for (j[0] = 0; j[0] <= lbl_805A0FA8->_14; j[0]++) {
            if (aid == lbl_805A0FA8->aidList[j[0]]) {
                break;
            }
        }
        if (j[0] > lbl_805A0FA8->_14) {
            break;
        }
    }
    lbl_805A0FA8->aidList[lbl_805A0FA8->_14 + 1] = aid;
    memcpy(&lbl_805A0FA8->unk4D4[aid], lbl_805A0FA8->unk4D0, 4);
    data[0] = DWCi_Swap32(pid);
    data[1] = DWCi_Swap32(lbl_805A0FA8->aidList[lbl_805A0FA8->_14 + 1]);
    data[2] = ip;
    data[3] = DWCi_Swap32(port);
    data[4] = *(u32*)lbl_805A0FA8->unk4D0;
    for (i = 1; i <= lbl_805A0FA8->_14; i++) {
        res = DWCi_SendMatchCommand(7, lbl_805A0FA8->profiles[i], lbl_805A0FA8->unk38[i], lbl_805A0FA8->unkB8[i], data, 5);
        if (res != 0) {
            return res;
        }
    }
    return 0;
}

int DWCi_SendResvCommand(u32 pid, int force) {
    u8 cmd;
    u32 ip = 0;
    u16 port = 0;
    u32 data[16];
    int i;
    if (force != 0 || (lbl_805A0FA8->unk30 == 0 && lbl_805A0FA8->unk2E == 0)) {
        s64 t;
        DWCMatchControl* c;
        lbl_805A0FA8->unk1CC = 1;
        t = OSGetTime();
        c = lbl_805A0FA8;
        c->unk1D0 = t;
        c->profiles[0] = pid;
        if (force == 0) {
            DWC_Printf(4, "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
        }
        return 0;
    } else if (lbl_805A0FA8->unk16 == 0) {
        DWCMatchControl* c;
        void* server = ServerBrowserGetServer(lbl_805A0FA8->unkF8, 0);
        c = lbl_805A0FA8;
        c->profiles[0] = SBServerGetIntValueA(server, "dwc_pid", 0);
        c = lbl_805A0FA8;
        c->unk38[0] = SBServerGetPublicInetAddress(server);
        c = lbl_805A0FA8;
        c->unkB8[0] = SBServerGetPublicQueryPort(server);
        ip = lbl_805A0FA8->unk38[0];
        port = lbl_805A0FA8->unkB8[0];
        lbl_805A0FA8->unk21C = lbl_805A0FA8->profiles[0];
    } else {
        if (lbl_805A0FA8->unk16 == 1) {
            lbl_805A0FA8->profiles[0] = pid;
        }
        lbl_805A0FA8->unk21C = pid;
        if (!gpIsBuddy(lbl_805A0FA8->gpConnection, pid)) {
            void* server = ServerBrowserGetServer(lbl_805A0FA8->unkF8, 0);
            ip = SBServerGetPublicInetAddress(server);
            port = SBServerGetPublicQueryPort(server);
        }
    }
    lbl_805A0FA8->unk1D8 = 6000;
    {
        s64 now = OSGetTime();
        lbl_805A0FA8->unk1E0 = now;
    }
    lbl_805A0FA8->unk1CC = 0;
    cmd = lbl_805A0FA8->unk220 != 0 ? 0xB : 1;
    i = 0;
    data[i++] = DWCi_Swap32(lbl_805A0FA8->unk16);
    data[i++] = lbl_805A0FA8->unk30;
    data[i++] = DWCi_Swap32(lbl_805A0FA8->unk2E);
    data[i++] = DWCi_Swap32(lbl_805A0FA8->unk4A5);
    data[i++] = *(u32*)lbl_805A0FA8->unk4CC;
    return DWCi_SendMatchCommand(cmd, pid, ip, port, data, i);
}

int DWCi_SendResvCommandToFriend(int arg0, int arg1, int arg2) {
    int buddyIdx;
    char valBuf[4];
    DWCiGPBuddyStatus status;
    int advance;
    int startIdx;
    int pid;
    int started;
    if (arg1 != 0) {
        startIdx = lbl_805A0FA8->unk1B9;
    } else {
        int cur = lbl_805A0FA8->unk1B9;
        startIdx = (cur < (int)lbl_805A0FA8->unk35C - 1) ? (cur + 1) : 0;
    }
    advance = (arg1 == 0);
    started = 0;
    while (1) {
        if (advance || started) {
            lbl_805A0FA8->unk1B9++;
            if ((int)lbl_805A0FA8->unk1B9 >= (int)lbl_805A0FA8->unk35C) {
                lbl_805A0FA8->unk1B9 = 0;
            }
        }
        if (started && startIdx == (int)lbl_805A0FA8->unk1B9) {
            s64 t;
            DWCMatchControl* c;
            lbl_805A0FA8->unk1D8 = 3000;
            t = OSGetTime();
            c = lbl_805A0FA8;
            c->unk1E0 = t;
            c->unk1CC = 0;
            return 0;
        }
        started = 1;
        {
            DWCMatchControl* c = lbl_805A0FA8;
            void* userData = DWCi_GetUserData();
            u8 friendIdx = c->unk31C[c->unk1B9];
            pid = DWC_GetGsProfileId(userData, (u8*)c->unk314 + friendIdx * 0xC);
        }
        if (pid == 0 || pid == -1) {
            continue;
        }
        {
            DWCMatchControl* c = lbl_805A0FA8;
            u8 friendIdx = c->unk31C[c->unk1B9];
            if (!DWCi_Acc_IsValidFriendData((u8*)c->unk314 + friendIdx * 0xC)) {
                continue;
            }
        }
        {
            int j;
            for (j = 1; j <= lbl_805A0FA8->unkD; j++) {
                if (pid == lbl_805A0FA8->profiles[j]) {
                    break;
                }
            }
            if (j <= lbl_805A0FA8->unkD) {
                continue;
            }
        }
        valBuf[0] = '0';
        {
            int r1 = gpGetBuddyIndex(lbl_805A0FA8->gpConnection, pid, &buddyIdx);
            int r2 = gpGetBuddyStatus(lbl_805A0FA8->gpConnection, buddyIdx, &status);
            if ((r1 | r2) != 0) {
                continue;
            }
        }
        if (status.status != 4 && status.status != 2) {
            continue;
        }
        if (DWC_GetCommonValueString("LLV", valBuf, status.statusString, '/') == -1) {
            continue;
        }
        {
            int llv = strtoul(valBuf, 0, 10);
            if (!DWCi_IsLoginLatencyAcceptable(DWCi_GetLatencyLevel(), llv)) {
                DWC_Printf(2, "pid(%d) and me is not match login latency LV.\n", pid);
                continue;
            }
        }
        break;
    }
    if (pid == arg2) {
        arg0 = 1;
    }
    return DWCi_SendResvCommand(pid, arg0);
}

int DWCi_RetryReserving(u32 pid) {
    s64 t;
    lbl_805A0FA8->unk220 = 0;
    lbl_805A0FA8->unk21C = 0;
    lbl_805A0FA8->_1BB = 0;
    t = OSGetTime();
    lbl_805A0FA8->unk1E0 = t;
    if (lbl_805A0FA8->unk4A5 == 1) {
        lbl_805A0FA8->unk1B4 = 0xC;
        if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0)) != 0) {
            return 0;
        }
    } else if (lbl_805A0FA8->unk16 == 0) {
        lbl_805A0FA8->unk1B4 = 2;
        if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0)) != 0) {
            return 0;
        }
    } else if (lbl_805A0FA8->unk16 == 1) {
        int result = DWCi_SendResvCommandToFriend(1, 0, pid);
        if (lbl_805A0FA8->unk16 == 0) {
            result = DWCi_HandleSBError(result);
        } else {
            result = fn_80349C88(result);
        }
        if (result != 0) {
            return 0;
        }
    } else if (lbl_805A0FA8->unk16 == 3) {
        DWCi_StopMatching(6, -80410);
        return 0;
    }
    return 1;
}

int DWCi_CancelPreConnectedServerProcessWithResetLevel(u32 pid, int level) {
    if (lbl_805A0FA8->unkD < 0x1F) {
        lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1] = 0;
    }
    lbl_805A0FA8->unk3E8 = 0xFF;
    if (lbl_805A0FA8->unk1A8.cookie != 0) {
        NNCancel(lbl_805A0FA8->unk1A8.cookie);
        lbl_805A0FA8->unk1A8.cookie = 0;
    }
    lbl_805A0FA8->_14 = lbl_805A0FA8->unkD;
    lbl_805A0FA8->unk21C = 0;
    if ((int)lbl_805A0FA8->unk17 == 2) {
        void** conn;
        int i;
        DWC_Printf(4, "DWCi_CancelPreConnectedServerProcess : server\n");
        lbl_805A0FA8->unk1A = 0;
        lbl_805A0FA8->unk34 = 0;
        lbl_805A0FA8->unk1B4 = 0x13;
        lbl_805A0FA8->unk1EC = 0;
        lbl_805A0FA8->unk1C4 = 0;
        lbl_805A0FA8->unk224 = pid;
        conn = DWCi_GetGT2ConnectionByProfileID(pid, lbl_805A0FA8->unkD + 1);
        if (conn != 0) {
            lbl_805A0FA8->unk1BC = 2;
            gt2CloseConnectionHard(*conn);
            lbl_805A0FA8->unk1BC = 0;
        } else {
            int count = lbl_805A0FA8->unkD + 1;
            if (lbl_805A0FA8 != 0) {
                int j;
                for (j = 0; j < count; j++) {
                    if ((int)pid == lbl_805A0FA8->profiles[j]) {
                        DWCi_DeleteHostByIndex(j, count);
                        break;
                    }
                }
            }
        }
        {
            for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                if (!DWCi_SendCancelMatchSynCommand(0, lbl_805A0FA8->profiles[i])) {
                    return 0;
                }
            }
        }
        if (lbl_805A0FA8->unkD == 0) {
            DWCi_RestartFromCancel(level);
        }
    } else {
        DWC_Printf(4, "DWCi_CancelPreConnectedServerProcess : client\n");
    }
    return 1;
}

int DWCi_CancelPreConnectedClientProcessWithErrorCode(u32 pid, int error, int errorCode) {
    int ret = 1;
    if (lbl_805A0FA8->unk4A5 != 0 || lbl_805A0FA8->unk16 == 3) {
        if (lbl_805A0FA8->unkD != 0) {
            lbl_805A0FA8->unk1BC = 2;
            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
            lbl_805A0FA8->unk1BC = 0;
        }
        DWCi_StopMatching(error, errorCode);
        return 0;
    } else {
        lbl_805A0FA8->_14 = lbl_805A0FA8->unkD;
        lbl_805A0FA8->unk220 = 0;
        if (lbl_805A0FA8->unk1A8.cookie != 0) {
            NNCancel(lbl_805A0FA8->unk1A8.cookie);
            lbl_805A0FA8->unk1A8.cookie = 0;
        }
        if (lbl_805A0FA8->unkD != 0) {
            DWC_Printf(0x40, "Close all connection and restart matching.\n");
            if (lbl_805A0FA8->unk16 == 2 || lbl_805A0FA8->unk16 == 3) {
                DWC_Printf(8, "DWCi_RestartFromTimeout() shouldn't be called.\n");
            } else {
                lbl_805A0FA8->unk1BC = 2;
                gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                lbl_805A0FA8->unk1BC = 0;
                DWC_Printf(0x40, "Closed all connections and restart matching.\n");
                DWCi_RestartFromCancel(1);
            }
        } else {
            DWC_Printf(0x40, "Cancel and restart client process.\n");
            lbl_805A0FA8->unk1B4 = 3;
            DWC_Printf(0x40, "Cancel and retry to reserve.\n");
            ret = DWCi_RetryReserving(0);
        }
    }
    return ret;
}

void DWCi_PostProcessConnection(int arg) {
    u32 data[30]; // HYPOTHESIS: length guessed from the stack frame
    int count = 3;
    int i;
    int result;
    switch (arg) {
    case 0:
        if (lbl_805A0FA8->unk1B8 < lbl_805A0FA8->unkD - 1) {
            DWC_Printf(0x40, "Send client-client link request.\n");
            count = 6;
            lbl_805A0FA8->unk1B4 = 0x12;
            data[0] = DWCi_Swap32(lbl_805A0FA8->profiles[lbl_805A0FA8->unk1B8 + 1]);
            data[1] = DWCi_Swap32(lbl_805A0FA8->unk1B8 + 1);
            data[2] = DWCi_Swap32(lbl_805A0FA8->aidList[lbl_805A0FA8->unk1B8 + 1]);
            data[3] = lbl_805A0FA8->unk38[lbl_805A0FA8->unk1B8 + 1];
            data[4] = DWCi_Swap32(lbl_805A0FA8->unkB8[lbl_805A0FA8->unk1B8 + 1]);
            data[5] = lbl_805A0FA8->unk4D4[lbl_805A0FA8->aidList[lbl_805A0FA8->unk1B8 + 1]];
        } else {
            DWC_Printf(0x40, "Tell new client completion of matching.\n");
            lbl_805A0FA8->unk1A = 0;
            lbl_805A0FA8->unk34 = 0;
            {
                s64 now = OSGetTime();
                lbl_805A0FA8->unk4A8 = now;
            }
            qr2_send_statechanged(lbl_805A0FA8->qr2Obj);
            if (lbl_805A0FA8->unk16 == 0) {
                lbl_805A0FA8->unk1B4 = 2;
            } else if (lbl_805A0FA8->unk16 == 1) {
                lbl_805A0FA8->unk1B4 = 3;
            } else {
                lbl_805A0FA8->unk1B4 = 0xF;
            }
            lbl_805A0FA8->unk1B8 = 0;
            if (lbl_805A0FA8->unk15 == 2 || lbl_805A0FA8->unkD == lbl_805A0FA8->unk18) {
                if (lbl_805A0FA8->unk15 == 2) {
                    lbl_805A0FA8->unk224 = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD];
                } else {
                    lbl_805A0FA8->unk224 = 0;
                    lbl_805A0FA8->profiles[0] = lbl_805A0FA8->unk218;
                }
                lbl_805A0FA8->unk1B4 = 0x15;
                lbl_805A0FA8->unk1E8 = 0;
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    DWCi_SendMatchSynPacket(lbl_805A0FA8->aidList[i], 2);
                }
            } else {
                data[0] = 0;
                data[1] = DWCi_Swap32(lbl_805A0FA8->unkD);
                data[2] = DWCi_Swap32(lbl_805A0FA8->aidList[lbl_805A0FA8->unkD]);
                if (lbl_805A0FA8->unk16 == 0) {
                    lbl_805A0FA8->unkFC = 2;
                    {
                        s64 now = OSGetTime();
                        lbl_805A0FA8->unk100 = now;
                    }
                } else if (lbl_805A0FA8->unk16 == 1) {
                    DWCi_SendResvCommandToFriend(1, 0, 0);
                    if (lbl_805A0FA8->unk1BA == 0 && lbl_805A0FA8->unkD >= 2) {
                        u32 bitmap = 0;
                        for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                            bitmap |= 1 << lbl_805A0FA8->aidList[i];
                        }
                        if (lbl_805A0FA8->unk1F0 != (bitmap & ~(1 << lbl_805A0FA8->aidList[lbl_805A0FA8->unkD]))) {
                            DWC_Printf(0x40, "FRIEND_ACCEPT command droped.\n");
                            if (lbl_805A0FA8->unk16 == 2 || lbl_805A0FA8->unk16 == 3) {
                                DWC_Printf(8, "DWCi_RestartFromTimeout() shouldn't be called.\n");
                            } else {
                                lbl_805A0FA8->unk1BC = 2;
                                gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                                lbl_805A0FA8->unk1BC = 0;
                                DWC_Printf(0x40, "Closed all connections and restart matching.\n");
                                DWCi_RestartFromCancel(1);
                            }
                            break;
                        }
                    }
                }
            }
            // MATCH-ONLY: the original loads the value here and does nothing with it.
            if (lbl_805A0FA8->unk15 == 2) {
            }
        }
        if (lbl_805A0FA8->unk1B4 != 0x15) {
            result = DWCi_SendMatchCommand(8, lbl_805A0FA8->profiles[lbl_805A0FA8->unkD], lbl_805A0FA8->unk38[lbl_805A0FA8->unkD], lbl_805A0FA8->unkB8[lbl_805A0FA8->unkD], data, count);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return;
            }
            lbl_805A0FA8->unk3E9 = 0;
        }
        break;
    case 1:
        lbl_805A0FA8->unk1B4 = 1;
        if (lbl_805A0FA8->unk15 == 3) {
            lbl_805A0FA8->unk224 = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD];
        }
        break;
    case 2:
        lbl_805A0FA8->unk1B4 = 1;
        lbl_805A0FA8->unk17 = 1;
        lbl_805A0FA8->unk15 = 3;
        if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
            lbl_805A0FA8->unk1A = 1;
            lbl_805A0FA8->unk34 = lbl_805A0FA8->unk218;
        }
        lbl_805A0FA8->unk1C1 = 0;
        {
            s64 now = OSGetTime();
            lbl_805A0FA8->unk210 = now;
        }
        if (lbl_805A0FA8->unkD > 1) {
            // MATCH-ONLY: the comma expression fixes the register of the pointer.
            u32 pid = DWCi_Swap32((0, lbl_805A0FA8)->profiles[lbl_805A0FA8->unkD - 1]);
            result = DWCi_SendMatchCommand(9, lbl_805A0FA8->profiles[0], lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], &pid, 1);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return;
            }
        }
        break;
    case 3:
        lbl_805A0FA8->unk1B4 = 1;
        lbl_805A0FA8->unk1C1 = 0;
        {
            s64 now = OSGetTime();
            lbl_805A0FA8->unk210 = now;
        }
        lbl_805A0FA8->unk224 = 0;
        break;
    case 4:
        DWC_Printf(0x40, "Accepted connectionCompleted matching!\n");
        lbl_805A0FA8->unkF = 1;
        if (lbl_805A0FA8->unk15 != 2) {
            DWCi_GPSetServerStatus(2);
        }
        {
            DWCMatchControl* control = lbl_805A0FA8;
            ((void (*)(int, int, int, int, int, int))control->unk480)(
                0, 0, control->unk224 == 0 ? 1 : 0, 0,
                DWCi_GetFriendListIndex(control->unk224), control->unk484);
        }
        DWCi_NNFreeNegotiateList();
        if (lbl_805A0FA8->unk15 == 2) {
            if (fn_80349C88(DWCi_GPSetServerStatus(-1)) != 0) {
                return;
            }
            lbl_805A0FA8->unk1B4 = 0xF;
        } else {
            lbl_805A0FA8->unk1B4 = 1;
        }
        lbl_805A0FA8->unk224 = 0;
        lbl_805A0FA8->unk1BD = 0;
        break;
    }
    if (lbl_805A0FA8->unkF8 != 0) {
        ServerBrowserClear(lbl_805A0FA8->unkF8);
        lbl_805A0FA8->unk188 = 0;
    }
}

void DWCi_DoCancelMatching(void) {
    DWC_Printf(4, "CANCEL! state %d, numHost nn=%d gt2=%d.\n", lbl_805A0FA8->unk1B4, lbl_805A0FA8->_14, lbl_805A0FA8->unkD);
    lbl_805A0FA8->unk224 = 0;
    lbl_805A0FA8->unk1BD = 1;
    if (lbl_805A0FA8->unk15 == 3) {
        lbl_805A0FA8->unk1BD = 1;
        if (lbl_805A0FA8->unkD != 0) {
            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
        } else {
            int res = DWCi_SendMatchCommand(5, lbl_805A0FA8->profiles[0], lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], 0, 0);
            lbl_805A0FA8->unk21C = 0;
            if (lbl_805A0FA8->unk16 == 0) {
                res = DWCi_HandleSBError(res);
            } else {
                res = fn_80349C88(res);
            }
            if (res != 0) {
                return;
            }
        }
        if (fn_80349C88(DWCi_GPSetServerStatus(1)) != 0) {
            return;
        }
        DWCi_CloseMatching();
        {
            DWCMatchControl* control = lbl_805A0FA8;
            ((void (*)(int, int, int, int, int, int))control->unk480)(
                0, 1, lbl_805A0FA8->unk224 == 0 ? 1 : 0, lbl_805A0FA8->unk224 != 0 ? 1 : (lbl_805A0FA8->unk15 == 2 ? 1 : 0),
                DWCi_GetFriendListIndex(control->unk224), control->unk484);
        }
        lbl_805A0FA8->unk1BD = 0;
        return;
    }
    {
        if (lbl_805A0FA8->unk1B4 == 3 || lbl_805A0FA8->unk1B4 == 4 || lbl_805A0FA8->unk1B4 == 5 || lbl_805A0FA8->unk1B4 == 6 || lbl_805A0FA8->unk1B4 == 0x10 || lbl_805A0FA8->unk1B4 == 0x11) {
            if (lbl_805A0FA8->unk21C != 0) {
                int res = DWCi_SendMatchCommand(5, lbl_805A0FA8->profiles[0], lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], 0, 0);
                lbl_805A0FA8->unk21C = 0;
                if (lbl_805A0FA8->unk16 == 0) {
                    res = DWCi_HandleSBError(res);
                } else {
                    res = fn_80349C88(res);
                }
                if (res != 0) {
                    return;
                }
            }
            {
                u32 data = 0;
                int res = 0;
                if (lbl_805A0FA8->unk1A != 0 && lbl_805A0FA8->unk34 != 0 && (int)lbl_805A0FA8->unk34 != (int)lbl_805A0FA8->unk218) {
                    res = DWCi_SendMatchCommand(0xC, lbl_805A0FA8->unk34, lbl_805A0FA8->unk38[lbl_805A0FA8->unkD + 1], lbl_805A0FA8->unkB8[lbl_805A0FA8->unkD + 1], &data, 1);
                    lbl_805A0FA8->unk1A = 0;
                    lbl_805A0FA8->unk34 = 0;
                }
                if (lbl_805A0FA8->unk16 == 0) {
                    res = DWCi_HandleSBError(res);
                } else {
                    res = fn_80349C88(res);
                }
                if (res != 0) {
                    return;
                }
            }
        }
    }
    if (lbl_805A0FA8->unk1A8.cookie != 0) {
        NNCancel(lbl_805A0FA8->unk1A8.cookie);
        lbl_805A0FA8->unk1A8.cookie = 0;
    }
    if (lbl_805A0FA8->unkD != 0) {
        lbl_805A0FA8->unk1BD = 1;
        gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
    }
    if (fn_80349C88(DWCi_GPSetServerStatus(1)) != 0) {
        return;
    }
    DWCi_CloseMatching();
    {
        DWCMatchControl* control = lbl_805A0FA8;
        ((void (*)(int, int, int, int, int, int))control->unk480)(
            0, 1, lbl_805A0FA8->unk224 == 0 ? 1 : 0, lbl_805A0FA8->unk224 != 0 ? 1 : (lbl_805A0FA8->unk15 == 2 ? 1 : 0),
            DWCi_GetFriendListIndex(control->unk224), control->unk484);
    }
    lbl_805A0FA8->unk1BD = 0;
}

void DWCi_RestartFromCancel(int level) {
    DWCMatchControl* control;
    if (level == 0) {
        if (fn_80349C88(DWCi_GPSetServerStatus(1)) != 0) {
            return;
        }
        DWCi_CloseMatching();
        control = lbl_805A0FA8;
        ((void (*)(int, int, int, int, int, int))control->unk480)(
            0, 1, lbl_805A0FA8->unk224 == 0 ? 1 : 0, lbl_805A0FA8->unk224 != 0 ? 1 : (lbl_805A0FA8->unk15 == 2 ? 1 : 0),
            DWCi_GetFriendListIndex(control->unk224), control->unk484);
        lbl_805A0FA8->unk1BD = 0;
    } else {
        DWCi_ResetMatchParam(level);
        control = lbl_805A0FA8;
        if (control->unk16 == 2 || control->unk16 == 3) {
            DWCMatchControl* c = lbl_805A0FA8;
            ((void (*)(int, int, int, int, int, int))control->unk480)(
                0, 1, c->unk224 == 0 ? 1 : 0, 0,
                DWCi_GetFriendListIndex(c->unk224), c->unk484);
        } else if (control->unk16 == 0) {
            ((void (*)(int, int, int, int, int, int))control->unk480)(
                0, 1, control->unk224 == 0 ? 1 : 0, 0,
                DWCi_GetFriendListIndex(control->unk224), control->unk484);
            if (level == 1) {
                if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0)) != 0) {
                    return;
                }
            }
        } else if (control->unk16 == 1) {
            ((void (*)(int, int, int, int, int, int))control->unk480)(
                0, 1, control->unk224 == 0 ? 1 : 0, 0,
                DWCi_GetFriendListIndex(control->unk224), control->unk484);
            if (level == 1) {
                DWCi_SendResvCommandToFriend(0, 0, 0);
            }
        } else {
            DWC_Printf(2, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n", control->unk15, level);
        }
    }
}

int DWCi_ResumeMatching(void) {
    int result;
    int handled;
    lbl_805A0FA8->unk1A = 0;
    lbl_805A0FA8->unk34 = 0;
    lbl_805A0FA8->unk1BC = 0;
    if (lbl_805A0FA8->unk220 != 0) {
        if (lbl_805A0FA8->unk16 == 0) {
            lbl_805A0FA8->unk1B4 = 2;
            result = DWCi_SBUpdateAsync(0);
            if (DWCi_HandleSBError(result) != 0) {
                return result;
            }
        } else if (lbl_805A0FA8->unk16 == 1) {
            lbl_805A0FA8->unk1B4 = 3;
            result = DWCi_SendResvCommand(lbl_805A0FA8->unk220, 0);
            if (lbl_805A0FA8->unk16 == 0) {
                handled = DWCi_HandleSBError(result);
            } else {
                handled = fn_80349C88(result);
            }
            if (handled != 0) {
                return result;
            }
        }
    } else {
        DWCi_RestartFromCancel(1);
    }
    return 0;
}

int DWCi_CloseShutdownClientSC(u32 aidBitmap) {
    u32 closedPids[32];
    u32 connectedPids[32];
    int closedCount = 0;
    int connectedCount = 0;
    int result;
    int i;
    {
        for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
            if (aidBitmap & (1 << lbl_805A0FA8->aidList[i])) {
                connectedPids[connectedCount] = lbl_805A0FA8->profiles[i];
                connectedCount++;
            } else {
                closedPids[closedCount] = DWCi_Swap32(lbl_805A0FA8->profiles[i]);
                closedCount++;
            }
        }
    }
    {
        for (i = 0; i < connectedCount; i++) {
            result = DWCi_SendMatchCommand(0x10, connectedPids[i], 0, 0, closedPids, closedCount);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
        }
    }
    lbl_805A0FA8->unk1BC = 2;
    {
        for (i = 0; i < closedCount; i++) {
            u8 aid = DWCi_GetAIDFromProfileID1(closedPids[i]);
            if (aid != 0xFF) {
                DWC_CloseConnectionHard(aid);
            }
        }
    }
    lbl_805A0FA8->unk1BC = 0;
    return 1;
}

void DWCi_SendMatchSynPacket(u8 aid, int type) {
    u8 data[4];
    u8 i;
    DWC_Printf(0x80, "Sent SYN %d packet to aid %d.\n", type - 2, aid);
    switch (type) {
    case 2:
        data[0] = (lbl_805A0FA8->aidList[lbl_805A0FA8->unkD] == aid);
        for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
            if (aid == lbl_805A0FA8->aidList[i]) {
                data[1] = i;
                data[2] = aid;
                break;
            }
        }
        break;
    case 3:
        data[0] = lbl_805A0FA8->unk1C2;
        data[1] = (u32)lbl_805A0FA8->unk1C2 >> 8;
        break;
    case 4:
        data[0] = lbl_805A0FA8->unk558;
        data[1] = lbl_805A0FA8->unk558 >> 8;
        data[2] = lbl_805A0FA8->unk558 >> 16;
        data[3] = lbl_805A0FA8->unk558 >> 24;
        break;
    }
    DWCi_SendReliable(type, aid, data, 4);
    lbl_805A0FA8->unk1F8 = OSGetTime();
}

int DWCi_ProcessMatchSynTimeout(void) {
    DWCMatchControl* control = lbl_805A0FA8;
    u64 elapsed;
    int state = control->unk1B4;
    if (state == 8 || (u32)(state - 0x15) <= 1) {
        elapsed = (OSGetTime() - control->unk1F8) / (s64)(*(u32*)0x800000F8 / 4 / 1000);
    } else {
        return 1;
    }
    switch (lbl_805A0FA8->unk1B4) {
    case 8:
        if (elapsed > 6000) {
            DWC_Printf(0x80, "[SYN] No ACK from server %d/%d.\n", lbl_805A0FA8->unk1C1, 5);
            if (DWC_GetState() == 5 && lbl_805A0FA8->unk1C1 >= 5) {
                DWC_Printf(0x80, "Timeout: [SYN] Connection to server was shut down.\n");
                if (!DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[0], 6, -80430)) {
                    return 0;
                }
            } else {
                lbl_805A0FA8->unk1C1++;
                DWCi_SendMatchSynPacket(lbl_805A0FA8->aidList[0], 3);
            }
        }
        break;
    case 0x15:
        if (elapsed > 6000) {
            lbl_805A0FA8->unk1BF++;
            if (lbl_805A0FA8->unk1BF > 5) {
                DWC_Printf(0x40, "Timeout: wait SYN-ACK (aidbitmap 0x%x). Restart matching.\n", lbl_805A0FA8->unk1E8);
                if (lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) {
                    lbl_805A0FA8->unk1BC = 2;
                    gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                    lbl_805A0FA8->unk1BC = 0;
                    DWCi_RestartFromCancel(1);
                } else {
                    if (!DWCi_CloseShutdownClientSC(lbl_805A0FA8->unk1E8)) {
                        return 0;
                    }
                    if (lbl_805A0FA8->unkD != 0) {
                        lbl_805A0FA8->unk1BF = 0;
                        lbl_805A0FA8->unk1F8 = OSGetTime();
                    } else {
                        int level = 2;
                        u32 clientPid = lbl_805A0FA8->unk224;
                        if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                            level = 1;
                        }
                        if (!DWCi_CancelPreConnectedServerProcessWithResetLevel(clientPid, level)) {
                            return 0;
                        }
                    }
                }
            } else {
                int i;
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    u8 aid = lbl_805A0FA8->aidList[i];
                    if (!(lbl_805A0FA8->unk1E8 & (1 << aid))) {
                        DWCi_SendMatchSynPacket(aid, 2);
                    }
                }
            }
        }
        break;
    case 0x16:
        if (elapsed > lbl_805A0FA8->unk1C2) {
            DWCi_PostProcessConnection(4);
        }
        break;
    }
    return 1;
}

int DWCi_ProcessCancelMatchSynCommand(u32 pid, int type, u32 cancelPid) {
    DWC_Printf(0x80, "Received CANCEL SYN %d command from %u.\n", type - 0xD, pid);
    if (DWC_GetState() != 6) {
        DWC_Printf(0x80, "Ignore delayed CANCEL SYN.\n");
        return 1;
    }
    switch (type) {
    case 0xD:
        if (lbl_805A0FA8->unk1B4 != 7) {
            void** conn;
            lbl_805A0FA8->unk1B4 = 7;
            lbl_805A0FA8->unk224 = cancelPid;
            conn = DWCi_GetGT2ConnectionByProfileID(cancelPid, lbl_805A0FA8->unkD + 1);
            if (conn != 0) {
                lbl_805A0FA8->unk1BC = 2;
                gt2CloseConnectionHard(*conn);
                lbl_805A0FA8->unk1BC = 0;
            } else {
                int count = lbl_805A0FA8->unkD + 1;
                if (lbl_805A0FA8 != 0) {
                    int j;
                    for (j = 0; j < count; j++) {
                        if ((int)cancelPid == lbl_805A0FA8->profiles[j]) {
                            DWCi_DeleteHostByIndex(j, count);
                            break;
                        }
                    }
                }
            }
        }
        if (!DWCi_SendCancelMatchSynCommand(1, pid)) {
            return 0;
        }
        break;
    case 0xE:
        if (lbl_805A0FA8->unk1B4 == 0x13) {
            s64 now = OSGetTime();
            u64 rtt = (u64)(now - lbl_805A0FA8->unk200) / (u64)(*(u32*)0x800000F8 / 4 / 1000);
            u64 half = rtt >> 1;
            u8 aid;
            if (half > 300) {
                u64 adj = half - 300;
                if (adj > lbl_805A0FA8->unk1C4) {
                    lbl_805A0FA8->unk1C4 = adj;
                }
            }
            {
                aid = DWCi_GetAIDFromProfileID1(pid);
                if (aid != 0xFF) {
                    lbl_805A0FA8->unk1EC |= (1 << aid);
                }
            }
            {
            u32 mask = lbl_805A0FA8->unk308 & ~(1 << lbl_805A0FA8->aidList[0]);
            if (mask == lbl_805A0FA8->unk1EC) {
                int i;
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    if (!DWCi_SendCancelMatchSynCommand(2, lbl_805A0FA8->profiles[i])) {
                        return 0;
                    }
                }
                lbl_805A0FA8->unk1B4 = 0x14;
                DWC_Printf(0x80, "Wait max latency %d msec.\n", lbl_805A0FA8->unk1C4);
            }
            }
        } else {
            if (!DWCi_SendCancelMatchSynCommand(2, pid)) {
                return 0;
            }
        }
        break;
    case 0xF:
        if (lbl_805A0FA8->unk1B4 == 7) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return 1;
}

int DWCi_ProcessCancelMatchSynTimeout(void) {
    DWCMatchControl* control = lbl_805A0FA8;
    u64 elapsed;
    int state = control->unk1B4;
    if (state == 7 || (u32)(state - 0x13) <= 1) {
        elapsed = (OSGetTime() - control->unk200) / (s64)(*(u32*)0x800000F8 / 4 / 1000);
    } else {
        return 1;
    }
    switch (lbl_805A0FA8->unk1B4) {
    case 7:
        if (elapsed > 6000) {
            if (!DWCi_SendCancelMatchSynCommand(1, lbl_805A0FA8->profiles[0])) {
                return 0;
            }
        }
        break;
    case 0x13:
        if (elapsed > 6000) {
            lbl_805A0FA8->unk1C0++;
            if (lbl_805A0FA8->unk1C0 > 5) {
                DWC_Printf(0x40, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n", lbl_805A0FA8->unk1EC);
                if (!DWCi_CloseShutdownClientSC(lbl_805A0FA8->unk1EC)) {
                    return 0;
                }
                if (lbl_805A0FA8->unkD != 0) {
                    lbl_805A0FA8->unk1C0 = 0;
                    lbl_805A0FA8->unk200 = OSGetTime();
                } else {
                    DWCi_RestartFromCancel(2);
                }
            } else {
                int i;
                for (i = 1; i <= lbl_805A0FA8->unkD; i++) {
                    u8 aid = lbl_805A0FA8->aidList[i];
                    if (!(lbl_805A0FA8->unk1EC & (1 << aid))) {
                        if (!DWCi_SendCancelMatchSynCommand(0, lbl_805A0FA8->profiles[i])) {
                            return 0;
                        }
                    }
                }
            }
        }
        break;
    case 0x14:
        if (elapsed > lbl_805A0FA8->unk1C4) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return 1;
}

int fn_80349C88(int result) {
    int code;
    int err;
    if (result == 0) {
        return 0;
    }
    DWC_Printf(2, "Match, GP error %d\n", result);
    switch (result) {
    case 1:
        err = 9;
        code = -1;
        break;
    case 2:
        err = 9;
        code = -2;
        break;
    case 3:
        err = 6;
        code = -10;
        break;
    case 4:
        err = 6;
        code = -20;
        break;
    }
    DWCi_StopMatching(err, -81000 + code);
    return result;
}

int DWCi_HandleSBError(int result) {
    int code;
    int err;
    if (result == 0) {
        return 0;
    }
    DWC_Printf(2, "Match, SB error %d\n", result);
    switch (result) {
    case 1:
        err = 6;
        code = -50;
        break;
    case 2:
        err = 6;
        code = -30;
        break;
    case 3:
        err = 6;
        code = -20;
        break;
    case 4:
        err = 6;
        code = -40;
        break;
    case 5:
        err = 9;
        code = -1;
        break;
    case 6:
        err = 9;
        code = -2;
        break;
    }
    DWCi_StopMatching(err, -85000 + code);
    return result;
}

int DWCi_HandleQR2Error(int result) {
    int code;
    int err;
    if (result == 0) {
        return 0;
    }
    DWC_Printf(2, "Match, QR2 error %d\n", result);
    switch (result) {
    case 1:
        err = 6;
        code = -50;
        break;
    case 2:
        err = 6;
        code = -60;
        break;
    case 3:
        err = 6;
        code = -30;
        break;
    case 4:
        err = 6;
        code = -80;
        break;
    case 5:
        err = 6;
        code = -20;
        break;
    }
    switch (DWC_GetState()) {
    case 2:
        DWCi_StopLogin(err, -64000 + code);
        break;
    case 4:
        DWCi_StopFriendProcess(err, -74000 + code);
        break;
    case 5:
        DWCi_StopMatching(err, -84000 + code);
        break;
    default:
        DWCi_SetError(err, -94000 + code);
        break;
    }
    return result;
}

int DWCi_HandleNNError(int result) {
    int code;
    int err;
    if (result == 0) {
        return 0;
    }
    DWC_Printf(2, "Match, NN error %d\n", result);
    switch (result) {
    case 1:
        err = 9;
        code = -1;
        break;
    case 2:
        err = 6;
        code = -50;
        break;
    case 3:
        err = 6;
        code = -30;
        break;
    default:
        break;
    }
    DWCi_StopMatching(err, -86000 + code);
    return result;
}

int fn_8034A790(int result) {
    int code;
    int err;
    if (result == 0) {
        return 0;
    }
    DWC_Printf(2, "Match, GT2 error %d\n", result);
    switch (result) {
    case 1:
        err = 9;
        code = -1;
        break;
    case 2:
    case 5:
        err = 0;
        code = 0;
        result = 0;
        break;
    case 3:
        err = 6;
        code = -10;
        break;
    case 4:
        err = 6;
        code = -30;
        break;
    case 6:
        err = 6;
        code = -70;
        break;
    case 7:
        err = 6;
        code = -80;
        break;
    }
    if (err != 0) {
        DWCi_StopMatching(err, -87000 + code);
    }
    return result;
}

void DWCi_SBCallback(void* sb, int reason, void* server, void* instance) {
    DWC_Printf(0x40, "SBCallback : reason %d (state = %d)\n", reason, lbl_805A0FA8->unk1B4);
    lbl_805A0F98++;
    if ((u32)(reason - 4) <= 1) {
        lbl_805A0FA8->unk188 = 0;
        DWC_Printf(4, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
    } else {
        lbl_805A0FA8->unk188 = OSGetTime() + (u64)(*(u32*)0x800000F8 / 4 / 1000) * 30000;
        DWC_Printf(4, "ServerBrowserLimitUpdate timeout update.(%s)\n", __FUNCTION__);
    }
    switch (reason) {
    case 5:
        break;
    case 0:
        DWCi_SBPrintServerData(server);
        break;
    case 4: {
        int i;
        lbl_805A0FA8->unk188 = 0;
        for (i = 0; i < ServerBrowserCount(sb); i++) {
            server = ServerBrowserGetServer(sb, i);
            if (!DWCi_CheckSBServerKeys(server)) {
                ServerBrowserRemoveServer(sb, server);
                DWC_Printf(0x400, "Deleted server [%d].\n", i);
                i--;
            }
        }
        switch (lbl_805A0FA8->unk1B4) {
        case 2:
            DWCi_EvaluateServers(1);
            DWCi_RandomizeServers();
            if (ServerBrowserCount(sb) != 0) {
                int pid = SBServerGetIntValueA(ServerBrowserGetServer(sb, 0), "dwc_pid", 0);
                DWCMatchControl* control;
                int res;
                lbl_805A0FA8->unk15 = 3;
                lbl_805A0FA8->profiles[0] = pid;
                control = lbl_805A0FA8;
                if (control->unkF8 == 0) {
                    u32 gamename = control->unk30C;
                    control->unkF8 = ServerBrowserNewA(gamename, gamename, control->unk310, 0, 0x14, 1, 0, (void*)DWCi_SBCallback, 0);
                }
                if (lbl_805A0FA8->unkF8 == 0) {
                    if (DWCi_HandleSBError(5) != 0) {
                        break;
                    }
                }
                lbl_805A0FA8->unk1B4 = 3;
                res = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
                if (lbl_805A0FA8->unk16 == 0) {
                    DWCi_HandleSBError(res);
                } else {
                    fn_80349C88(res);
                }
            } else {
                lbl_805A0FA8->unkFC = 2;
                lbl_805A0FA8->unk100 = OSGetTime();
            }
            break;
        case 4: {
            u32 ip = lbl_805A0FA8->unk1C8;
            DWC_Printf(4, "searchIP: %d.%d.%d.%d, searchPort: %d\n", ip >> 24, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF, lbl_805A0FA8->unk1C6);
            while (ServerBrowserCount(sb) != 0) {
                void* srv = ServerBrowserGetServer(sb, 0);
                DWCMatchControl* match = lbl_805A0FA8;
                u32 serverIp = SBServerGetPublicInetAddress(srv);
                if (serverIp == match->unk1C8) {
                    DWCMatchControl* portMatch = lbl_805A0FA8;
                    u16 serverPort = SBServerGetPublicQueryPort(srv);
                    if (serverPort == portMatch->unk1C6) {
                        break;
                    }
                }
                ServerBrowserRemoveServer(sb, srv);
            }
            if (ServerBrowserCount(sb) != 0) {
                int pid = SBServerGetIntValueA(ServerBrowserGetServer(sb, 0), "dwc_pid", 0);
                if (lbl_805A0FA8->unk16 == 1 && pid == lbl_805A0FA8->profiles[0]) {
                    if (DWCi_EvaluateServers(0) != 0) {
                        if (lbl_805A0FA8->unkD != 0) {
                            int res;
                            int k[1]; // MATCH-ONLY: one-element array colours the counter like an inlined local.
                            for (k[0] = 1; k[0] <= lbl_805A0FA8->unkD; k[0]++) {
                                res = DWCi_SendMatchCommand(0xA, lbl_805A0FA8->profiles[k[0]], lbl_805A0FA8->unk38[k[0]], lbl_805A0FA8->unkB8[k[0]], &lbl_805A0FA8->unk360, lbl_805A0FA8->unk360 + 1);
                                // MATCH-ONLY: a switch keeps the original's `beq 8; b` pair, an if does not.
                                switch (res) {
                                case 0:
                                    break;
                                default:
                                    goto err_handle;
                                }
                            }
                            lbl_805A0FA8->unk1A = 0;
                            lbl_805A0FA8->unk34 = 0;
                            lbl_805A0FA8->unk1BC = 1;
                            gt2CloseAllConnectionsHard(*lbl_805A0FA8->gt2Holder);
                            lbl_805A0FA8->unk1BC = 0;
                            DWC_Printf(0x40, "Closed all connections. Begin NN to %u\n", lbl_805A0FA8->unk21C);
                            res = 0;
                        err_handle:
                            if (lbl_805A0FA8->unk16 == 0) {
                                res = DWCi_HandleSBError(res);
                            } else {
                                res = fn_80349C88(res);
                            }
                            if (res != 0) {
                                break;
                            }
                        }
                    } else {
                        int res = DWCi_SendMatchCommand(5, lbl_805A0FA8->profiles[0], lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], 0, 0);
                        lbl_805A0FA8->unk21C = 0;
                        if (lbl_805A0FA8->unk16 == 0) {
                            res = DWCi_HandleSBError(res);
                        } else {
                            res = fn_80349C88(res);
                        }
                        if (res != 0) {
                            break;
                        }
                        lbl_805A0FA8->unk1B4 = 3;
                        res = DWCi_SendResvCommandToFriend(0, 0, lbl_805A0FA8->profiles[0]);
                        if (lbl_805A0FA8->unk16 == 0) {
                            DWCi_HandleSBError(res);
                        } else {
                            fn_80349C88(res);
                        }
                        break;
                    }
                }
                lbl_805A0FA8->unk1B4 = 5;
                DWCi_HandleNNError(DWCi_NNStartupAsync(0, 0, ServerBrowserGetServer(sb, 0)));
            } else {
                lbl_805A0FA8->unkFC = 2;
                lbl_805A0FA8->unk100 = OSGetTime();
            }
            break;
        }
        case 0xC: {
            int cnt = ServerBrowserCount(sb);
            if (cnt != 0) {
                DWCMatchControl* c;
                u32 pid;
                DWC_Printf(0x200400, "Find server num from groupID: %d.\n", cnt);
                c = lbl_805A0FA8;
                pid = SBServerGetIntValueA(ServerBrowserGetServer(sb, 0), "dwc_pid", 0);
                DWCi_ConnectToGameServerAsync(pid, c->unk480, c->unk484, c->unk488, c->unk48C, c->unk4C8, c->unk4CC, c->unk554);
            } else {
                lbl_805A0FA8->unkFC = 2;
                lbl_805A0FA8->unk100 = OSGetTime();
                DWC_Printf(0x200400, "Find server: host not found.\n");
            }
            break;
        }
        case 0xD:
            if (ServerBrowserCount(lbl_805A0FA8->unkF8) != 0) {
                int res = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
                if (lbl_805A0FA8->unk16 == 0) {
                    res = DWCi_HandleSBError(res);
                } else {
                    res = fn_80349C88(res);
                }
                if (res != 0) {
                    return;
                }
                lbl_805A0FA8->unk1B4 = 3;
            } else {
                DWCi_SBUpdateAsync(lbl_805A0FA8->profiles[0]);
            }
            break;
        }
        break;
    }
    }
    lbl_805A0F98--;
}

void DWCi_SBPrintServerData(void* server) {
    DWCMatchEntry* entry;
    int i;
    DWC_Printf(0x400, "SBServerGetPrivateAddress     = %s\n", SBServerGetPrivateAddress(server));
    DWC_Printf(0x400, "SBServerGetPrivateInetAddress = %x\n", SBServerGetPrivateInetAddress(server));
    DWC_Printf(0x400, "SBServerGetPrivateQueryPort   = %d\n", SBServerGetPrivateQueryPort(server));
    DWC_Printf(0x400, "SBServerGetPublicAddress      = %s\n", SBServerGetPublicAddress(server));
    DWC_Printf(0x400, "SBServerGetPublicInetAddres   = %x\n", SBServerGetPublicInetAddress(server));
    DWC_Printf(0x400, "SBServerGetPublicQueryPort    = %d\n", SBServerGetPublicQueryPort(server));
    DWC_Printf(0x400, "SBServerHasPrivateAddress     = %d\n", SBServerHasPrivateAddress(server));
    DWC_Printf(0x400, "numplayers  = %d\n", SBServerGetIntValueA(server, "numplayers", -1));
    DWC_Printf(0x400, "maxplayers  = %d\n", SBServerGetIntValueA(server, "maxplayers", -1));
    DWC_Printf(0x400, "%s     = %u\n", "dwc_pid", SBServerGetIntValueA(server, "dwc_pid", 0));
    DWC_Printf(0x400, "%s   = %u\n", "dwc_mresv", SBServerGetIntValueA(server, "dwc_mresv", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_mtype", SBServerGetIntValueA(server, "dwc_mtype", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_mver", SBServerGetIntValueA(server, "dwc_mver", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_groupid", SBServerGetIntValueA(server, "dwc_groupid", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_loginlv", SBServerGetIntValueA(server, "dwc_loginlv", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_hoststate", SBServerGetIntValueA(server, "dwc_hoststate", -1));
    DWC_Printf(0x400, "%s   = %d\n", "dwc_suspend", SBServerGetIntValueA(server, "dwc_suspend", -1));
    entry = lbl_805338B0;
    for (i = 0; i < 0x9A; i++, entry++) {
        if (entry->unk0 != 0) {
            if (entry->unk1 != 0) {
                const char* val = SBServerGetStringValueA(server, (const char*)entry->unk4, "NONE");
                DWC_Printf(0x400, "%s  = %s\n", entry->unk4, val);
            } else {
                int val = SBServerGetIntValueA(server, (const char*)entry->unk4, -1);
                DWC_Printf(0x400, "%s  = %d\n", entry->unk4, val);
            }
        }
    }
}

int DWCi_EvaluateServers(int doSort) {
    int deleted = 0;
    int i;
    int j;
    int removed;
    void* server;
    int eval;
    for (i = 0; i < ServerBrowserCount(lbl_805A0FA8->unkF8); i++) {
        server = ServerBrowserGetServer(lbl_805A0FA8->unkF8, i);
        if (lbl_805A0FA8->unk16 == 0) {
            int pid = SBServerGetIntValueA(server, "dwc_pid", 0);
            removed = 0;
            for (j = 1; j <= lbl_805A0FA8->unkD; j++) {
                if (pid == lbl_805A0FA8->profiles[j]) {
                    ServerBrowserRemoveServer(lbl_805A0FA8->unkF8, server);
                    removed = 1;
                    i--;
                    break;
                }
            }
            if (removed) {
                continue;
            }
        }
        if (lbl_805A0FA8->unk490 != 0) {
            eval = ((int (*)(int, int))lbl_805A0FA8->unk490)(i, lbl_805A0FA8->unk494);
            if (eval > 0) {
                if (eval > 0x7FFFFF) {
                    eval = 0x7FFFFF;
                }
                SBServerAddIntKeyValue(server, "dwc_eval", (eval << 8) | DWCi_GetMathRand32(0x100));
            } else {
                ServerBrowserRemoveServer(lbl_805A0FA8->unkF8, server);
                DWC_Printf(0x400, "Deleted server [%d] (eval point is %d).\n", i, eval);
                deleted = 1;
                i--;
            }
        } else {
            SBServerAddIntKeyValue(server, "dwc_eval", DWCi_GetMathRand32(0x80));
        }
    }
    if (doSort != 0 && ServerBrowserCount(lbl_805A0FA8->unkF8) != 0) {
        ServerBrowserSortA(lbl_805A0FA8->unkF8, 0, "dwc_eval", 0);
    }
    if (deleted != 0 && ServerBrowserCount(lbl_805A0FA8->unkF8) == 0) {
        return 0;
    }
    return 1;
}

void DWCi_RandomizeServers(void) {
    static const int weights[6] = { 3, 3, 2, 2, 1, 1 };
    int probs[6];
    int i;
    int j;
    u32 randVal;
    int maxEval = 0;
    int totalWeight = 0;
    if (ServerBrowserCount(lbl_805A0FA8->unkF8) <= 1) {
        return;
    }
    for (i = 0; i < ServerBrowserCount(lbl_805A0FA8->unkF8); i++) {
        int eval = SBServerGetIntValueA(ServerBrowserGetServer(lbl_805A0FA8->unkF8, i), "dwc_eval", -1);
        if (eval > maxEval) {
            maxEval = eval;
        }
        totalWeight += weights[i];
    }
    randVal = DWCi_GetMathRand32(100);
    for (j = 0; j < ServerBrowserCount(lbl_805A0FA8->unkF8); j++) {
        if (j == ServerBrowserCount(lbl_805A0FA8->unkF8) - 1) {
            probs[j] = 100;
            break;
        }
        {
            probs[j] = (weights[j] * 100) / totalWeight + ((j > 0) ? probs[j - 1] : 0);
        }
        if (randVal < (u32)probs[j]) {
            break;
        }
    }
    DWC_Printf(0x40, "Server[%d] is selected (%d/100: rand %d)\n", j, probs[j], randVal);
    if (maxEval < 0x7FFFFFFF) {
        maxEval++;
    }
    SBServerAddIntKeyValue(ServerBrowserGetServer(lbl_805A0FA8->unkF8, j), "dwc_eval", maxEval);
    ServerBrowserSortA(lbl_805A0FA8->unkF8, 0, "dwc_eval", 0);
}

// The key name switch and the suspend check are repeated in every case because the original inlines two functions
// here whose names are not known.
void DWCi_QR2ServerKeyCallback(int key, void* buffer, void* userdata) {
    const char* name;
    int suspended;
    int type;
    u32 bitmap;
    int result;
    int isOther;
    switch (key) {
    case 8:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->_14);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->_14);
        break;
    case 10:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->unk19);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->unk19);
        break;
    case 50:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->unk218);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->unk218);
        break;
    case 51:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->unk16);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->unk16);
        break;
    case 52:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->unk34);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->unk34);
        break;
    case 53:
        qr2_buffer_add_int(buffer, 11);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, 11);
        break;
    case 54:
        qr2_buffer_add_int(buffer, 1);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, 1);
        break;
    case 55:
        type = lbl_805A0FA8->unk17;
        qr2_buffer_add_int(buffer, type == 2 ? lbl_805A0FA8->unk4A0 : 0);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        type = lbl_805A0FA8->unk17;
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, type == 2 ? lbl_805A0FA8->unk4A0 : 0);
        break;
    case 56:
        qr2_buffer_add_int(buffer, DWCi_GetLatencyLevel());
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, DWCi_GetLatencyLevel());
        break;
    case 57:
        qr2_buffer_add_int(buffer, lbl_805A0FA8->unk17);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, lbl_805A0FA8->unk17);
        break;
    case 58:
        result = -1;
        if (lbl_805A0FA8 == 0) {
            suspended = 0;
        } else {
            bitmap = lbl_805A0FA8->unk1C;
            bitmap &= DWC_GetAIDBitmap();
            if (DWC_IsServerMyself()) {
                if (lbl_805A0FA8->unk1B4 == 0xF) {
                    isOther = 1;
                } else {
                    isOther = 0;
                }
            } else {
                isOther = 1;
            }
            if (!isOther) {
                bitmap &= ~(1 << DWC_GetMyAID());
            }
            if (!(bitmap ^ DWC_GetAIDBitmap())) {
                result = 1;
            } else if ((bitmap & DWC_GetAIDBitmap()) == 0) {
                result = 0;
            }
            if (result != -1) {
                lbl_805A0FA8->unk28 = (result == 1);
            }
            suspended = lbl_805A0FA8->unk28;
        }
        qr2_buffer_add_int(buffer, suspended);
        switch (key) {
        case 8:
            name = "NUMPLAYERS";
            break;
        case 10:
            name = "MAXPLAYERS";
            break;
        case 50:
            name = "PID";
            break;
        case 51:
            name = "TYPE";
            break;
        case 52:
            name = "RESV";
            break;
        case 53:
            name = "VER";
            break;
        case 54:
            name = "EVAL";
            break;
        case 55:
            name = "GROUPID";
            break;
        case 56:
            name = "LATENCY";
            break;
        case 57:
            name = "HOST";
            break;
        case 58:
            name = "SUSPEND";
            break;
        default:
            name = "Unknown";
            break;
        }
        DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, name, suspended);
        break;
    default: {
        int index = key - 0x64;
        if (index >= 0 && index < 0x9A && lbl_805338B0[index].unk0 != 0) {
            if (lbl_805338B0[index].unk1 != 0) {
                qr2_buffer_addA(buffer, (const char*)lbl_805338B0[index].unk8);
            } else {
                qr2_buffer_add_int(buffer, *(int*)lbl_805338B0[index].unk8);
            }
        }
        break;
    }
    }
}

void DWCi_QR2PlayerKeyCallback(void) {
}

void DWCi_QR2TeamKeyCallback(void) {
}

void DWCi_QR2KeyListCallback(int keyType, void* keyBuffer) {
    DWCMatchEntry* entry;
    int i;
    switch (keyType) {
    case 0:
        qr2_keybuffer_add(keyBuffer, 8);
        qr2_keybuffer_add(keyBuffer, 0xA);
        qr2_keybuffer_add(keyBuffer, 0x32);
        qr2_keybuffer_add(keyBuffer, 0x33);
        qr2_keybuffer_add(keyBuffer, 0x34);
        qr2_keybuffer_add(keyBuffer, 0x35);
        qr2_keybuffer_add(keyBuffer, 0x36);
        qr2_keybuffer_add(keyBuffer, 0x37);
        qr2_keybuffer_add(keyBuffer, 0x38);
        qr2_keybuffer_add(keyBuffer, 0x39);
        qr2_keybuffer_add(keyBuffer, 0x3A);
        entry = lbl_805338B0;
        for (i = 0; i < 0x9A; i++, entry++) {
            if (entry->unk0 != 0) {
                qr2_keybuffer_add(keyBuffer, entry->unk0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    DWC_Printf(0x200, "QR2, Received KeyListReq : keytype %d\n", keyType);
}

int DWCi_QR2CountCallback(void) {
    return 0;
}

void DWCi_QR2AddErrorCallback(int error, const char* errorMessage) {
    DWC_Printf(2, "QR2 Failed query addition to master server %d\n", error);
    DWC_Printf(2, "%s\n", errorMessage);
    DWCi_HandleQR2Error(error);
}

void DWCi_QR2PublicAddrCallback(u32 ip, u16 port) {
    DWC_Printf(0x40, "Got my query IP %d.%d.%d.%d & port %d.\n", ip >> 24, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF, port);
    lbl_805A0FA8->unk30 = ip;
    lbl_805A0FA8->unk2E = port;
}

void DWCi_QR2NatnegCallback(int cookie) {
    DWC_Printf(0x40, "Got NN request, cookie = %x.\n", cookie);
    if (lbl_805A0FA8->unk1B4 == 1) {
        lbl_805A0FA8->unk1B4 = 5;
    } else if (lbl_805A0FA8->unk1B4 != 5 && lbl_805A0FA8->unk1B4 != 0x10) {
        DWC_Printf(0x40, "But already canceled reservation.\n");
        return;
    }
    if (cookie == lbl_805A0FA8->unk194) {
        lbl_805A0FA8->unk190++;
    } else {
        lbl_805A0FA8->unk190 = 0;
        lbl_805A0FA8->unk194 = cookie;
    }
    lbl_805A0FA8->unk198 = 0;
    if (DWCi_HandleNNError(DWCi_NNStartupAsync(1, cookie, 0)) == 0) {
        lbl_805A0FA8->unk3E8 = 0xFF;
    }
}

void DWCi_QR2ClientMsgCallback(u8* data, int len) {
    DWCSBCommandMessage msg;
    int offset = 0;
    if (DWC_GetState() != 5 &&
        !(DWC_GetState() == 6 && (lbl_805A0FA8->unk15 == 2 || lbl_805A0FA8->unk15 == 3))) {
        DWC_Printf(4, "Ignore delayed SB matching command.\n");
        return;
    }
    while (offset + 0x14 <= len) {
        u16 port;
        u32 ver;
        u32 pid;
        DWCi_Np_CPUCopyFast(&msg, data, 0x14);
        port = msg.port;
        ver = msg.version;
        pid = msg.profileId;
        msg.version = DWCi_Swap32(ver);
        msg.port = (port >> 8) | (port << 8);
        msg.profileId = DWCi_Swap32(pid);
        if (strncmp(msg.magic, "SBCM", 4) != 0) {
            DWC_Printf(8, "Got undefined SBcommand.\n");
            return;
        }
        if (msg.version != 0xB) {
            DWC_Printf(8, "Got different version SBcommand.\n");
            return;
        }
        DWCi_Np_CPUCopyFast(msg.data, data + 0x14, msg.size);
        DWC_Printf(0x40, "<SB> RECV-0x%02x <- [%08x:%d] [pid=%u]\n", msg.command, msg.ip, msg.port, msg.profileId);
        if (!DWCi_ProcessRecvMatchCommand(msg.command, msg.profileId, msg.ip, msg.port, msg.data, (int)msg.size >> 2)) {
            return;
        }
        offset += msg.size + 0x14;
    }
}

void DWCi_NNProgressCallback(int state) {
    DWC_Printf(0x40, "NN, Got state update: %d\n", state);
}

void DWCi_NNCompletedCallback(int result, int sock, void* addr, void* userdata) {
    u32 pid;
    int idx;
    int retryCount;
    int retry;
    DWCMatchNNInfo* info;
    int err;
    int level;
    DWCMatchAddress* remote;
    int ret;
    info = (DWCMatchNNInfo*)userdata;
    remote = (DWCMatchAddress*)addr;
    DWC_Printf(0x40, "NN, Complete NAT Negotiation. result : %d\n", result);
    if (info != 0) {
        DWC_Printf(0x40, "NN cookie = %x.\n", info->cookie);
    }
    if ((lbl_805A0FA8->unk1B4 != 5 && lbl_805A0FA8->unk1B4 != 0x10) || info == 0) {
        DWC_Printf(4, "Ignore delayed NN after cancel.\n");
        return;
    }
    if (result == 0) {
        if (remote != 0) {
            DWC_Printf(0x40, "NN, remote address : %s\n", gt2AddressToString(remote->ip, SONtoHs(remote->port), 0));
        }
        info->cookie = 0;
        lbl_805A0FA8->_14++;
        idx = lbl_805A0FA8->_14;
        if (info->isServer != 0) {
            char initMsg[24];
            DWCMatchControl* server;
            if (lbl_805A0FA8->_14 - 1 == lbl_805A0FA8->unk19) {
                lbl_805A0FA8->_14--;
                DWC_Printf(0x40, "But the number of host is full!! ignore this NN.\n");
                return;
            }
            lbl_805A0FA8->unk228[idx] = remote->ip;
            // MATCH-ONLY: the comma expression loads the pointer before the call.
            (0, lbl_805A0FA8)->unk2A8[idx] = SONtoHs(remote->port);
            DWC_Printf(0x40, "NN child finished Nat Negotiation.\n");
            lbl_805A0FA8->unk190 = 0;
            lbl_805A0FA8->unk194 = 0;
            lbl_805A0FA8->unk198 = 0;
            if (lbl_805A0FA8->unk1B4 == 0x10) {
                lbl_805A0FA8->unk1B4 = 0x11;
            } else {
                lbl_805A0FA8->unk1B4 = 6;
            }
            lbl_805A0FA8->_0C = 0;
            DWC_Printf(0x80, "gt2Connect() to pidList[%d] (%s)\n", idx, gt2AddressToString(lbl_805A0FA8->unk228[idx], lbl_805A0FA8->unk2A8[idx], 0));
            if (lbl_805A0FA8->unk1B4 == 0x11) {
                snprintf(initMsg, 0x18, "%u:%02d:%02d:%d", lbl_805A0FA8->unk218, DWCi_GetLatencyLevel(), lbl_805A0FA8->unkE + 1, lbl_805A0FA8->unk558);
                DWC_Printf(0x200004, "Send server info(%s).\n", initMsg);
            } else {
                DWC_Printf(0x200004, "not Send server info .\n");
                snprintf(initMsg, 0x18, "%u", lbl_805A0FA8->unk218);
            }
            server = lbl_805A0FA8;
            err = gt2Connect(*server->gt2Holder, 0, gt2AddressToString(server->unk228[idx], server->unk2A8[idx], 0), initMsg, -1, 5000, server->unk8, 0);
            if (err == 1) {
                fn_8034A790(err);
            } else if (err != 0) {
                level = 2;
                pid = lbl_805A0FA8->profiles[idx];
                if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                    level = 1;
                }
                if (DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level) == 0) {
                    return;
                }
            }
        } else {
            DWC_Printf(0x40, "NN parent finished Nat Negotiation.\n");
            if (remote != 0) {
                lbl_805A0FA8->unk228[idx - 1] = remote->ip;
                {
                    DWCMatchControl* match = lbl_805A0FA8;
                    match->unk2A8[idx - 1] = SONtoHs(remote->port);
                }
            }
            {
                s64 now = OSGetTime();
                lbl_805A0FA8->unk1A0 = now;
            }
            lbl_805A0FA8->unk1B4 = 6;
        }
        return;
    }
    if (info->cookie == 0) {
        DWC_Printf(4, "Ignore delayed NN error after cancel.\n");
        return;
    }
    // MATCH-ONLY: the original assigns the result again in every case, probably an inlined function's return value.
    if (result == 0) {
        result = 0;
    } else {
        DWCErrorType error;
        DWC_Printf(8, "Match, NN result %d\n", result);
        switch (result) {
        case 1:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        case 3:
            result = 3;
            break;
        default:
            error = DWC_ERROR_NETWORK;
            if (error != 0) {
                DWCi_StopMatching(error, -86009);
            }
            break;
        }
    }
    // MATCH-ONLY: written with && so that the three compares are not merged into a range test.
    if (!(result != 2 && result != 1 && result != 3)) {
        if (info->isServer == 0) {
            DWC_Printf(0x40, "Failed %d/%d NN send.\n", info->unk1, 1);
            if (result == 1 || result == 3 || (result == 2 && info->unk1 >= 1)) {
                DWC_Printf(0x40, "Abort NN.\n");
                info->cookie = 0;
                if (lbl_805A0FA8->unk15 != 3) {
                    lbl_805A0FA8->unk191++;
                    DWC_Printf(0x40, "NN failure %d/%d.\n", lbl_805A0FA8->unk191, 5);
                }
                if (lbl_805A0FA8->unk15 == 3 || lbl_805A0FA8->unk191 >= 5) {
                    DWCi_StopMatching(6, -86420);
                    retry = 0;
                } else {
                    retry = 1;
                }
                if (retry != 0) {
                    if (DWCi_CancelPreConnectedClientProcessWithErrorCode(lbl_805A0FA8->profiles[lbl_805A0FA8->unkD], 6, -80430) == 0) {
                        return;
                    }
                }
            } else {
                info->unk1++;
                if (info->isServer == 0) {
                    DWCMatchControl* control = lbl_805A0FA8;
                    if (DWCi_HandleSBError(ServerBrowserSendNatNegotiateCookieToServerA(control->unkF8, gt2AddressToString(info->ip, 0, 0), info->port, info->cookie)) != 0) {
                        ret = 2;
                        goto nnError;
                    }
                    DWC_Printf(0x40, "Send NN cookie = %x.\n", info->cookie);
                }
                // HYPOTHESIS: a retry loop with a limit of one pass. It explains the leftover compares and the early address loads.
                for (retryCount = 0; retryCount < 1; retryCount++) {
                    ret = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET(*lbl_805A0FA8->gt2Holder), info->cookie, info->isServer, DWCi_NNProgressCallback, DWCi_NNCompletedCallback, info);
                    if (ret != 0) {
                        if (ret == 3) {
                            DWC_Printf(4, " dns error occurs when NatNegotiation begin... retry\n");
                        }
                    }
                }
            nnError:
                if (DWCi_HandleNNError(ret) != 0) {
                    return;
                }
            }
        } else {
            DWC_Printf(0x40, "Failed %d/%d NN recv.\n", lbl_805A0FA8->unk190, 1);
            {
                s64 now = OSGetTime();
                lbl_805A0FA8->unk198 = now;
            }
            if (result == 1 || result == 3 || (result == 2 && lbl_805A0FA8->unk190 >= 1)) {
                DWC_Printf(0x40, "Abort NN.\n");
                info->cookie = 0;
                if (lbl_805A0FA8->unk15 != 3 && lbl_805A0FA8->unk15 != 2) {
                    if (lbl_805A0FA8->unk15 != 3) {
                        lbl_805A0FA8->unk191++;
                        DWC_Printf(0x40, "NN failure %d/%d.\n", lbl_805A0FA8->unk191, 5);
                    }
                    if (lbl_805A0FA8->unk15 == 3 || lbl_805A0FA8->unk191 >= 5) {
                        DWCi_StopMatching(6, -86420);
                        retry = 0;
                    } else {
                        retry = 1;
                    }
                    if (retry == 0) {
                        return;
                    }
                }
                lbl_805A0FA8->unk190 = 0;
                lbl_805A0FA8->unk194 = 0;
                lbl_805A0FA8->unk198 = 0;
                level = 2;
                pid = lbl_805A0FA8->profiles[lbl_805A0FA8->unkD + 1];
                if ((lbl_805A0FA8->unk16 == 0 || lbl_805A0FA8->unk16 == 1) && lbl_805A0FA8->unkF == 0) {
                    level = 1;
                }
                if (DWCi_CancelPreConnectedServerProcessWithResetLevel(pid, level) == 0) {
                    return;
                }
            }
        }
    }
}

void DWCi_SetupGameServer_InterChange(int createNew) {
    if (createNew != 0) {
        DWCMatchControl* control;
        u32 groupId;
        lbl_805A0FA8->profiles[0] = lbl_805A0FA8->unk218;
        lbl_805A0FA8->unk308 = 1;
        lbl_805A0FA8->unkE = 0;
        control = lbl_805A0FA8;
        groupId = (DWCi_GetMathRand32(10000000) + control->unk218) + 100000000;
        DWC_Printf(0x200001, "Create New Group ID:%u\n", groupId);
        lbl_805A0FA8->unk4A0 = groupId;
    }
    lbl_805A0FA8->unk15 = 2;
    lbl_805A0FA8->unk1B4 = 0xF;
    lbl_805A0FA8->unk17 = 2;
    lbl_805A0FA8->unk34 = 0;
    lbl_805A0FA8->unk1A = 0;
    fn_80349C88(DWCi_GPSetServerStatus(lbl_805A0FA8->unk16 == 1 ? 4 : 6));
    lbl_805A0FA8->unk21C = 0;
}

int DWCi_SendServerPolling(int unused) {
    return 1;
}

int DWCi_StartupRequestMatching(u8 aid, int suspend, int sendToClients) {
    u8 myAid = DWCi_GetAIDFromProfileID0(lbl_805A0FA8, lbl_805A0FA8->unk218);
    u32 oldBitmap = lbl_805A0FA8->unk1C;
    u32 newBitmap;
    if (suspend != 0) {
        lbl_805A0FA8->unk1C = oldBitmap | (1 << aid);
    } else {
        lbl_805A0FA8->unk1C = oldBitmap & ~(1 << aid);
    }
    newBitmap = lbl_805A0FA8->unk1C;
    if (oldBitmap != newBitmap) {
        if (aid == myAid) {
            DWC_Printf(0x210000, "**Server** AID(%u) suspend(%u) bitmap(%u->%u).\n", aid, suspend, oldBitmap, newBitmap);
        }
        DWCi_GPSetServerStatus(-1);
    }
    if (sendToClients == 0) {
        return 1;
    }
    {
        u32 data[4];
        u32 bitmap = lbl_805A0FA8->unk1C;
        int isOther;
        int i;
        if (DWC_IsServerMyself()) {
            if (lbl_805A0FA8->unk1B4 == 0xF) {
                isOther = 1;
            } else {
                isOther = 0;
            }
        } else {
            isOther = 1;
        }
        if (!isOther) {
            bitmap &= ~(1 << DWC_GetMyAID());
        }
        data[0] = DWCi_Swap32(lbl_805A0FA8->unk218);
        data[1] = DWCi_Swap32(1);
        data[2] = DWCi_Swap32(suspend);
        data[3] = DWCi_Swap32(bitmap);
        {
            for (i = 1; i < lbl_805A0FA8->unkD + 1; i++) {
                if (aid == lbl_805A0FA8->aidList[i]) {
                    int result = DWCi_SendSBMsgCommand(0x82, lbl_805A0FA8->unk38[i], lbl_805A0FA8->unkB8[i], data, 4);
                    if (lbl_805A0FA8->unk16 == 0) {
                        result = DWCi_HandleSBError(result);
                    } else {
                        result = fn_80349C88(result);
                    }
                    if (result != 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

int DWCi_StartMatching(void) {
    int result;
    if (lbl_805A0FA8->unkF8 != 0) {
        ServerBrowserClear(lbl_805A0FA8->unkF8);
    }
    if (lbl_805A0FA8->unk4A5 != 0) {
        lbl_805A0FA8->unk1B4 = 0xC;
    } else if (lbl_805A0FA8->unk16 == 0) {
        lbl_805A0FA8->unk1B4 = 2;
    } else if (lbl_805A0FA8->unk16 == 1) {
        lbl_805A0FA8->unk1B4 = 3;
        result = DWCi_SendResvCommandToFriend(0, 1, 0);
        if (lbl_805A0FA8->unk16 == 0) {
            result = DWCi_HandleSBError(result);
        } else {
            result = fn_80349C88(result);
        }
        if (result != 0) {
            return 0;
        }
        return 1;
    } else {
        if (gpIsBuddy(lbl_805A0FA8->gpConnection, lbl_805A0FA8->profiles[0])) {
            lbl_805A0FA8->unk1B4 = 3;
            result = DWCi_SendResvCommand(lbl_805A0FA8->profiles[0], 0);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
        } else {
            lbl_805A0FA8->unk1B4 = 0xD;
            DWCi_SBUpdateAsync(lbl_805A0FA8->profiles[0]);
        }
        return 1;
    }
    lbl_805A0FA8->unk21C = 0;
    result = DWCi_SBUpdateAsync(lbl_805A0FA8->unk21C);
    if (DWCi_HandleSBError(result) != 0) {
        return 0;
    }
    return 1;
}

int DWCi_RequestSuspendMatching(int suspend) {
    DWCMatchControl* control;
    if (DWCi_IsError() || lbl_805A0FA8 == 0 || lbl_805A0FA8->unk17 == 0 ||
        (DWC_GetState() != 5 && DWC_GetState() != 6) ||
        ((control = lbl_805A0FA8)->unk17 == 0 || (control->unk1B4 != 0xF && control->unk1B4 != 1))) {
        return 0;
    }
    if ((int)control->unk17 == 2) {
        return DWCi_StartupRequestMatching(DWCi_GetAIDFromProfileID0(control, lbl_805A0FA8->unk218), suspend, 0);
    } else {
        s64 elapsed = (OSGetTime() - control->unk20) / (s64)(*(u32*)0x800000F8 / 4 / 1000);
        if (elapsed > 3000) {
            u32 data[4];
            int i;
            int result;
            i = 0;
            data[i++] = DWCi_Swap32(lbl_805A0FA8->unk218);
            data[i++] = 0;
            data[i++] = DWCi_Swap32(suspend);
            data[i++] = DWCi_Swap32(DWC_GetMyAID());
            result = DWCi_SendSBMsgCommand(0x82, lbl_805A0FA8->unk38[0], lbl_805A0FA8->unkB8[0], data, i);
            if (lbl_805A0FA8->unk16 == 0) {
                result = DWCi_HandleSBError(result);
            } else {
                result = fn_80349C88(result);
            }
            if (result != 0) {
                return 0;
            }
            lbl_805A0FA8->unk20 = OSGetTime();
        }
    }
    return 1;
}

u8 DWCi_HexAsciiToU8(char high, char low) {
    u8 highNibble = 0;
    u8 lowNibble = 0;
    if (high >= '0' && high <= '9') {
        highNibble = high - '0';
    } else if (high >= 'a' && high <= 'f') {
        highNibble = high - 'a' + 10;
    } else if (high >= 'A' && high <= 'F') {
        highNibble = high - 'A' + 10;
    }
    if (low >= '0' && low <= '9') {
        lowNibble = low - '0';
    } else if (low >= 'a' && low <= 'f') {
        lowNibble = low - 'a' + 10;
    } else if (low >= 'A' && low <= 'F') {
        lowNibble = low - 'A' + 10;
    }
    return (highNibble << 4) | lowNibble;
}

DWCMatchControl* DWCi_GetLoginTimeView(void) {
    return lbl_805A0FA8;
}
