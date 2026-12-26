#include <types.h>

// Local calls such as setAttr are called out of line in the original.
#pragma auto_inline off

typedef struct { char data[0x18]; } OSMutex;

// HYPOTHESIS: layout from the offsets DWCi_SVLTokenWaitThread and DWC_SvlProcess use.
typedef struct SvlResult {
    int unk0;
    char host[0x41];
    char token[0x174 - 0x45];
} SvlResult;

// HYPOTHESIS: layout of the Nd HTTP parameter block from the offsets the code shows.
typedef struct { char a[0x22]; char b[0x64]; short end; char c[11], d[11], e[11]; char pad; int number; } Entry;
typedef struct NdHttpParam {
    int type;
    void (*callback)(int, int, int);
    void* queue;
    union {
        void* unkC;
        int* number;
        Entry* entries;
    };
    int unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
} NdHttpParam;

// HYPOTHESIS: a buffer-full event supplies the response buffer and its length.
typedef struct {
    int unk00;
    int unk04;
    int unk08;
} NdHttpEvent;

void* memset(void*, int, unsigned long);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
int strncmp(const char*, const char*, unsigned long);
int sprintf(char*, const char*, ...);
int snprintf(char*, unsigned long, const char*, ...);

void OSInitMutex(OSMutex*);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
int OSSendMessage(void*, void*, int);
void OSPanic(const char*, int, const char*, ...);
const char* OSGetAppGamename(void);
int SCGetProductArea(void);
void NETGetWirelessMacAddress(u8*);

int NHTTPStartup(void* (*)(int, int), void (*)(void*), int);
void fn_803962D4(void (*)(void));
int NHTTPCreateConnection(const char*, int, void*, int,
                          int (*)(void*, int, NdHttpEvent*), NdHttpParam*);
int NHTTPStartConnection(int);
int NHTTPGetConnectionStatus(int);
int NHTTPGetConnectionError(void*);
int NHTTPGetProgress(int, int);
int NHTTPGetBodyBuffer(void*, char**, int*);
int NHTTPAddHeaderField(int, const char*, const char*);
int NHTTPAddPostDataAscii(int, const char*, const char*);
int NHTTPi_strToInt(const char*, int);
int NHTTPi_intToStr(char*, int);
int fn_80395E04(int);
int fn_8039602C(int);
NdHttpParam* fn_80396188(void*);
int fn_803968E4(void*, const char*, char**);
int fn_80396A18(int, int);
int fn_80396D18(int);
int fn_80396D78(int);

void* DWC_Alloc(int, unsigned long);
void DWC_Free(s32, void*, s32);
void DWC_Printf(unsigned long, const char*, ...);
void DWCi_SetError(int, int);
long long DWCi_Np_GetConsoleId(void);
void DWCi_Np_CPUCopyFast(void*, const void*, unsigned int);
// HYPOTHESIS: the target is the three-argument wrapper of DWCi_Auth_StartAuthentication at this address.
int fn_80352260(const char*, void*, void*);
SvlResult* fn_80352BE0(void);
int DWCi_Auth_IsFinished(void);
int DWCi_Auth_IsSucceeded(void);
int DWCi_Auth_GetErrorCode(void);
void DWCi_Auth_ProcessAuthentication(void);

// dwc_nd.c
const char* DWCi_SCUTILGetISOCountryCodeA2(void);

void DWCi_NdSetError(int, int);
void freeHttpParam(NdHttpParam*);
int fn_80358490(void*, NdHttpParam*);

// MATCH-ONLY: these constants are read from the original's data labels.
extern const char lbl_80415720[0x41];
extern const char lbl_8041577C[13];
extern const char lbl_8059F518[4];

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss and .sbss of this unit, sizes and order from the
// original layout.
void* lbl_805344C8[4] __attribute__((aligned(8))) = { 0 };
OSMutex lbl_805344D8 __attribute__((aligned(8))) = { 0 };
char lbl_805344F0[0x14] = { 0 };
char lbl_80534504[0x24] = { 0 };
char lbl_80534528[0xC] = { 0 };
char lbl_80534534[0x1C] = { 0 };
char lbl_80534550[0x10] = { 0 };
char lbl_80534560[0x20] = { 0 };
OSMutex lbl_80534580 __attribute__((aligned(8))) = { 0 };
unsigned char lbl_80534598[0x80] __attribute__((aligned(8))) = { 0 };
int lbl_805A0FF8;
int lbl_805A0FFC;
void (*lbl_805A1000)(void);
int lbl_805A1004;
unsigned char lbl_805A1008[0x8] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A1010[0x8] __attribute__((aligned(4))) = { 0 };
void* lbl_805A1018;
void* lbl_805A101C;
void (*lbl_805A1020)(int, int, int);
void (*lbl_805A1024)(void*);
void* (*lbl_805A1028[2])(int, int);
void* lbl_805A1030[2];

// Function bodies below are taken from https://github.com/jj-link/brawl.

int setAttr(int index, const char* attr) {
    if (*attr) {
        int length;
        int encoded;
        void** slot;
        char* value;
        if ((int)strlen(attr) > 10) {
            DWCi_NdSetError(5, 0);
            return 0;
        }
        length = strlen(attr);
        if (length > 10) {
            DWCi_NdSetError(5, 0);
            return 0;
        }
        slot = &lbl_805344C8[index];
        value = lbl_805A1028[0](((length + 2) / 3) * 4 + 1, 4);
        *slot = value;
        if (!value) {
            DWCi_NdSetError(1, 0);
            return 0;
        }
        encoded = fn_80356738((s8*)value, attr, length);
        ((char*)*slot)[encoded] = 0;
    }
    return 1;
}

int DWCi_NdSetAttr(const char* attr0, const char* attr1, const char* attr2) {
    int i;
    void** slot;
    OSLockMutex(&lbl_805344D8);
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    if (setAttr(0, attr0) && setAttr(1, attr1) && setAttr(2, attr2)) {
        OSUnlockMutex(&lbl_805344D8);
        return 1;
    }
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    return 0;
}

static inline int getblock(u8 *out, const char *in, int size) {
    int n = 0;
    int i;
    for (i = 0; i < size; i++) {
        if (*in) {
            *out++ = *in++;
            n++;
        } else {
            *out++ = 0;
        }
    }
    return n;
}
int fn_80356738(s8 *out, const char *in, int size) {
    u8 buf[3];
    int len = 0;
    int n = getblock(buf, in, size > 3 ? 3 : size);
    while (n > 0) {
        int a, b, c, d;
        if (size < 3) buf[2] = 0;
        if (size < 2) buf[1] = 0;
        a = buf[0] >> 2;
        b = ((buf[0] << 4) | (buf[1] >> 4)) & 0x3F;
        c = ((buf[1] << 2) | (buf[2] >> 6)) & 0x3F;
        d = buf[2] & 0x3F;
        out[0] = lbl_80415720[a];
        out[1] = lbl_80415720[b];
        out[2] = n > 1 ? lbl_80415720[c] : 42;
        out[3] = n > 2 ? lbl_80415720[d] : 42;
        size -= n;
        in += n;
        out += 4;
        len += 4;
        if (size == 0) break;
        n = getblock(buf, in, size > 3 ? 3 : size);
    }
    *out = 0;
    return len;
}

unsigned int DWCi_Ndi_decodeBASE64(u8* out, const char* input, int size) {
    u8 block[4];
    s8 decoded[3];
    int length = 0;
    int count = getblock(block, input, 4);
    int value = 0;
    while (count > 0 && value >= 0) {
        int i;
        u8 ch;
        decoded[0] = 0;
        decoded[1] = 0;
        decoded[2] = 0;
        ch = block[0];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[0] = value << 2;
        ch = block[1];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[0] |= value >> 4;
        decoded[1] = value << 4;
        ch = block[2];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[1] |= value >> 2;
        decoded[2] = value << 6;
        ch = block[3];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[2] |= value;
copy:
        for (i = 0; i < count - 1; ++i) {
            *out++ = decoded[i];
        }
        size -= 4;
        length += count - 1;
        input += count;
        if (size <= 0) {
            break;
        }
        count = getblock(block, input, 4);
    }
    *out = 0;
    return length;
}

int DWCi_NdStartup(void* (*alloc)(int, int), void (*release)(void*),
                   const char* url, const char* token, const char* gameCode,
                   const char* password, void (*callback)(int, int, int)) {
    char console[20];
    char game[12];
    char app[12];
    char address[12];
    u8 mac[6];
    char area[4];
    char* out;
    int i;
    u8 nibble;
    unsigned long value;
    int j;
    const u8* bytes;
    int at;
    const char* country;

    lbl_805A1028[0] = alloc;
    lbl_805A1024 = release;
    lbl_805A1020 = callback;
    lbl_805344C8[0] = 0;
    lbl_805344C8[1] = 0;
    lbl_805344C8[2] = 0;
    lbl_805A1004 = 0;
    lbl_805A1018 = 0;
    lbl_805A101C = 0;
    NETGetWirelessMacAddress(mac);
    bytes = mac;
    at = 0;
    for (i = 0; i < 6; ++i, at += 2, ++bytes) {
        char* digit;
        value = *bytes;
        digit = address + at;
        for (j = 1; j <= 2; ++j) {
            out = digit;
            nibble = (value >> (4 * (2 - j))) & 15;
            if (nibble < 10) {
                *out = nibble + '0';
                out++;
            } else {
                *out = 'a' + nibble - 10;
                out++;
            }
            digit = out;
        }
    }
    fn_80356738((s8*)lbl_805344F0, address, 12);
    snprintf(lbl_80534504, 33, "RVL SDK/1.0");
    {
        const char* text = url;
        char* copy;
        int length;
        length = strlen(text);
        copy = lbl_805A1028[0](length + 1, 4);
        if (copy) {
            DWCi_Np_CPUCopyFast(copy, text, length);
            copy[length] = 0;
        }
        lbl_805A101C = copy;
    }
    if (!lbl_805A101C) {
        goto failed;
    }
    {
        const char* text = token;
        char* copy;
        int length;
        length = strlen(text);
        copy = lbl_805A1028[0](length + 1, 4);
        if (copy) {
            DWCi_Np_CPUCopyFast(copy, text, length);
            copy[length] = 0;
        }
        lbl_805A1018 = copy;
    }
    if (!lbl_805A1018) {
        goto failed;
    }
    strcpy(app, OSGetAppGamename());
    fn_80356738((s8*)lbl_80534528, app, 4);
    sprintf(console, "%016lld", DWCi_Np_GetConsoleId());
    fn_80356738((s8*)lbl_80534534, console, 16);
    sprintf(game, "%s%s", "RVL-", gameCode);
    lbl_80534550[fn_80356738((s8*)lbl_80534550, game, 8)] = 0;
    lbl_80534560[fn_80356738((s8*)lbl_80534560, password, 16)] = 0;
    OSInitMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSInitMutex(&lbl_805344D8);
    if (NHTTPStartup(alloc, release, 17) != -1) {
        sprintf(area, "%02d", (s8)SCGetProductArea());
        fn_80356738((s8*)lbl_805A1010, area, 2);
        country = DWCi_SCUTILGetISOCountryCodeA2();
        if (country) {
            fn_80356738((s8*)lbl_805A1008, country, 2);
        } else {
            fn_80356738((s8*)lbl_805A1008, lbl_8059F518, 2);
        }
        lbl_805A0FF8 = 1;
        return 1;
    }
    lbl_805A1024(lbl_805A1018);
    lbl_805A1024(lbl_805A101C);
    DWCi_NdSetError(8, 0);
    return 0;

failed:
    if (lbl_805A1018) {
        lbl_805A1024(lbl_805A1018);
    }
    if (lbl_805A101C) {
        lbl_805A1024(lbl_805A101C);
    }
    DWCi_NdSetError(1, 0);
    return 0;
}

void nhttpCleanupCallback(void) {
    int i;
    void** slot;
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    lbl_805A1024(lbl_805A1018);
    lbl_805A1024(lbl_805A101C);
    lbl_805A1000();
}

void DWCi_NdCleanupAsync(void (*callback)(void)) {
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    lbl_805A0FF8 = 0;
    lbl_805A1000 = callback;
    connection = lbl_805A1004;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (fn_80395E04(connection) == 0) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    fn_803962D4(nhttpCleanupCallback);
}

void DWCi_NdSetError(int error, int code) {
    switch (error) {
    case 1:
        DWC_Printf(2, "Memory allocation failed.\n");
        DWCi_SetError(9, -31001);
        break;
    case 3:
        DWC_Printf(2, "HTTP error occured.\n");
        DWCi_SetError(15, -31020);
        break;
    case 4:
        DWC_Printf(2, "DWC Download library internal error. HTTP buffer is full.\n");
        DWCi_SetError(9, -31009);
        OSPanic("dwci_nd.c", 582, "DWC_ND internal error. HTTP buffer full.");
        break;
    case 7:
        DWC_Printf(2, "Server returned error code: %d.\n", code);
        DWCi_SetError(14, -31000 - code);
        break;
    case 6:
        DWC_Printf(2, "Canceled DWC download library function.\n");
        DWCi_SetError(14, -31040);
        break;
    case 5:
        DWC_Printf(2, "Some Parameters passed to DWC download library are invalid.\n");
        DWCi_SetError(14, -31030);
        break;
    case 8:
        DWC_Printf(2, "Fatal error occured.\n");
        DWCi_SetError(9, -31009);
        break;
    case 2:
        DWC_Printf(2, "Invalid state.\n");
        DWCi_SetError(14, -31010);
        break;
    default:
        OSPanic("dwci_nd.c", 605, "DWCi_NdCallback: Unknown error type.");
        break;
    }
}

int DWCi_NdCancelAsync(void) {
    int flag;
    int conn;

    if (lbl_805A0FF8 == 0) {
        return 0;
    }
    OSLockMutex(&lbl_80534580);
    flag = lbl_805A0FFC == 0;
    if (flag) {
        lbl_805A0FFC = 1;
    }
    OSUnlockMutex(&lbl_80534580);
    if (!flag) {
        OSLockMutex(&lbl_805344D8);
        conn = lbl_805A1004;
        OSUnlockMutex(&lbl_805344D8);
        return fn_8039602C(conn) == 0;
    }
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    return 0;
}

int req_callback(void* connection, int event, NdHttpEvent* data) {
    NdHttpParam* param;
    int operation;
    void (*callback)(int, int, int);
    void* queue;
    int code;
    char* response;
    int keyLength;
    int length;
    int value;
    int pos;
    int n;
    int start;
    int size;
    int found;
    int error;

    code = -1;
    param = fn_80396188(connection);
    operation = param->type;
    callback = param->callback;
    queue = param->queue;
    switch (event) {
    case 3:
        break;
    case 4: {
        int capacity;
        char* status;
        char* body;
        int httpStatus;
        if (NHTTPGetConnectionError(connection) == 8) {
            error = 6;
        } else if (fn_803968E4(connection, "HTTPSTATUSCODE", &status) != 3) {
            error = 3;
        } else {
            httpStatus = NHTTPi_strToInt(status, 3);
            if (httpStatus == 302) {
                found = 0;
                size = NHTTPGetBodyBuffer(connection, &body, &capacity);
                if (size < 0) {
                    error = 3;
                } else {
                    pos = 0;
                    response = body;
                    while (pos < size) {
                        start = pos;
                        while (response[pos] != '=' && pos < size) {
                            ++pos;
                        }
                        keyLength = pos++ - start;
                        if (keyLength == 8) {
                            const char* key = "returncd";
                            n = strncmp(response + start, key, 8);
                            found = n == 0;
                        }
                        value = pos;
                        while (response[pos] != '&' && response[pos] != '\r' && response[pos] != 0 && pos < size) {
                            ++pos;
                        }
                        length = pos - value;
                        ++pos;
                        if (found) {
                            if (length == 4) {
                                u8 decoded[4];
                                n = DWCi_Ndi_decodeBASE64(decoded, response + value, length);
                                decoded[n] = 0;
                                code = NHTTPi_strToInt((char*)decoded, n);
                            }
                            break;
                        }
                    }
                    error = code < 0 ? 3 : 7;
                }
            } else if (httpStatus <= 0 || httpStatus != 200) {
                error = 3;
            } else {
                switch (operation) {
                case 1: {
                    int maxLength;
                    char* text;
                    int size = NHTTPGetBodyBuffer(connection, &text, &maxLength);
                    int ok;
                    if (size >= 0) {
                        *param->number = NHTTPi_strToInt(text, size);
                        if (*param->number < 0) {
                            ok = 0;
                            goto parsed;
                        }
                    } else {
                        ok = 0;
                        goto parsed;
                    }
                    ok = 1;
parsed:
                    error = 3;
                    if (ok) {
                        error = 0;
                    }
                    break;
                }
                case 2: {
                    int ok = fn_80358490(connection, param);
                    error = 3;
                    if (ok) {
                        error = 0;
                    }
                    break;
                }
                case 3: {
                    int maxLength;
                    char* content;
                    unsigned int received = NHTTPGetBodyBuffer(connection, &content, &maxLength);
                    error = 3;
                    if (received == (unsigned int)param->unk10) {
                        error = 0;
                    }
                    break;
                }
                }
            }
        }
        if (callback) {
            callback(operation, error, code);
        }
        if (queue) {
            OSSendMessage(queue, 0, 0);
        }
        freeHttpParam(param);
        OSLockMutex(&lbl_80534580);
        lbl_805A0FFC = 0;
        OSUnlockMutex(&lbl_80534580);
        break;
    }
    case 2:
        data->unk08 = 0;
        DWCi_NdSetError(4, -1);
        if (callback) {
            callback(operation, 4, -1);
        }
        break;
    }
    return 0;
}

void freeHttpParam(NdHttpParam* param) {
    if (param != 0) {
        switch (param->type) {
        case 0:
        case 1:
            break;
        case 2:
            if (param->unk1C != 0) {
                lbl_805A1024(param->unk1C);
                param->unk1C = 0;
            }
            if (param->unk18 != 0) {
                lbl_805A1024(param->unk18);
                param->unk18 = 0;
            }
            lbl_805A1024(param->unk14);
            param->unk14 = 0;
            break;
        case 3:
            lbl_805A1024(param->unkC);
            param->unkC = 0;
            break;
        }
        lbl_805A1024(param);
    }
}

int setupHttp(NdHttpParam** outParam, int* outRequest, const char* action, void* buffer, int size) {
    u8 decoded[256];
    // MATCH-ONLY: the previous and failed connections occupy separate stack slots.
    volatile int previous;
    volatile int failed;
    int available;
    int request;
    NdHttpParam* param = lbl_805A1028[0](sizeof(NdHttpParam), 4);
    if (!param) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    param->callback = lbl_805A1020;
    param->queue = 0;
    OSLockMutex(&lbl_80534580);
    available = lbl_805A0FFC == 0;
    if (available) {
        lbl_805A0FFC = 1;
    }
    OSUnlockMutex(&lbl_80534580);
    if (!available) {
        freeHttpParam(param);
        DWCi_NdSetError(2, 0);
        return 0;
    }

    previous = lbl_805A1004;
    available = 1;
    OSLockMutex(&lbl_805344D8);
    if (previous) {
        int busy;
        NHTTPGetConnectionStatus(previous);
        busy = fn_80395E04(previous) != 0;
        if (busy) {
            available = 0;
        }
        if (!busy) {
            previous = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    if (!available) {
        return 0;
    }
    request = NHTTPCreateConnection(lbl_805A101C, 1, buffer, size, req_callback, param);
    if (!request) {
        OSLockMutex(&lbl_80534580);
        lbl_805A0FFC = 0;
        OSUnlockMutex(&lbl_80534580);
        freeHttpParam(param);
        DWCi_NdSetError(3, 0);
        return 0;
    }
    *outParam = param;
    *outRequest = request;
    if (fn_80396D18(request) != -1 && fn_80396D78(request) != -1 &&
        fn_80396A18(request, 2) != -1 &&
        NHTTPAddHeaderField(request, "User-Agent", lbl_80534504) != -1 &&
        NHTTPAddPostDataAscii(request, "gamecd", lbl_80534550) != -1 &&
        NHTTPAddPostDataAscii(request, "rhgamecd", lbl_80534528) != -1 &&
        NHTTPAddPostDataAscii(request, "passwd", lbl_80534560) != -1 &&
        NHTTPAddPostDataAscii(request, "token", lbl_805A1018) != -1 &&
        NHTTPAddPostDataAscii(request, "cfc", lbl_80534534) != -1 &&
        NHTTPAddPostDataAscii(request, "macadr", lbl_805344F0) != -1 &&
        NHTTPAddPostDataAscii(request, "region", (char*)lbl_805A1010) != -1 &&
        NHTTPAddPostDataAscii(request, "country", (char*)lbl_805A1008) != -1 &&
        NHTTPAddPostDataAscii(request, "action", action) != -1 &&
        (!lbl_805344C8[0] || NHTTPAddPostDataAscii(request, "attr1", lbl_805344C8[0]) != -1) &&
        (!lbl_805344C8[1] || NHTTPAddPostDataAscii(request, "attr2", lbl_805344C8[1]) != -1) &&
        (!lbl_805344C8[2] || NHTTPAddPostDataAscii(request, "attr3", lbl_805344C8[2]) != -1)) {
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534550, 128);
        DWC_Printf(1, "gamecd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534528, 128);
        DWC_Printf(1, "rhgamecd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534560, 128);
        DWC_Printf(1, "passwd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_805A1018, 128);
        DWC_Printf(1, "token:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534534, 128);
        DWC_Printf(1, "cfc:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_805344F0, 128);
        DWC_Printf(1, "macaddr:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, (char*)lbl_805A1010, 128);
        DWC_Printf(1, "region:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, (char*)lbl_805A1008, 128);
        DWC_Printf(1, "country:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, action, 128);
        DWC_Printf(1, "action:%s\n", decoded);
        return 1;
    }
    failed = request;
    OSLockMutex(&lbl_805344D8);
    if (failed) {
        NHTTPGetConnectionStatus(failed);
        if (!fn_80395E04(failed)) {
            failed = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(param);
    DWCi_NdSetError(1, 0);
    return 0;
}

int DWCi_NdGetFileListNumAsync(int arg) {
    NdHttpParam* param;
    int request;
    int connection;
    int started;
    if (!setupHttp(&param, &request, "Y291bnQ*", lbl_80534598, 0x80)) {
        return 0;
    }
    param->type = 1;
    param->unkC = (void*)arg;
    connection = request;
    OSLockMutex(&lbl_805344D8);
    if (NHTTPStartConnection(connection)) {
        DWCi_NdSetError(3, 0);
        OSUnlockMutex(&lbl_805344D8);
        started = 0;
    } else {
        lbl_805A1004 = connection;
        OSUnlockMutex(&lbl_805344D8);
        started = 1;
    }
    if (!started) {
        return 0;
    }
    return 1;
}

int DWCi_NdGetFileListAsync(void* entries, int offset, int count) {
    char digits[12];
    NdHttpParam* param;
    int request;
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    NdHttpParam* pending;
    int active;
    int size;
    int started;
    void* buffer;
    char* offsetText;
    int written;
    int length;
    int countLength;
    char* countText;
    int capacity;
    size = count << 8;
    if (size < 128) {
        size = 128;
    }
    buffer = lbl_805A1028[0](size, 4);
    if (!buffer) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    length = NHTTPi_intToStr(digits, offset);
    capacity = ((length + 2) / 3) * 4;
    offsetText = lbl_805A1028[0](capacity + 1, 4);
    if (!offsetText) {
        lbl_805A1024(buffer);
        DWCi_NdSetError(1, 0);
        return 0;
    }
    written = fn_80356738((s8*)offsetText, digits, length);
    offsetText[written] = 0;
    countLength = NHTTPi_intToStr(digits, count);
    capacity = ((countLength + 2) / 3) * 4;
    countText = lbl_805A1028[0](capacity + 1, 4);
    if (!countText) {
        lbl_805A1024(offsetText);
        lbl_805A1024(buffer);
        DWCi_NdSetError(1, 0);
        return 0;
    }
    written = fn_80356738((s8*)countText, digits, countLength);
    countText[written] = 0;
    if (!setupHttp(&param, &request, "bGlzdA**", buffer, size)) {
        lbl_805A1024(countText);
        lbl_805A1024(offsetText);
        lbl_805A1024(buffer);
        return 0;
    }
    if (NHTTPAddPostDataAscii(request, "offset", offsetText) != -1 &&
        NHTTPAddPostDataAscii(request, "num", countText) != -1) {
        param->type = 2;
        param->entries = entries;
        param->unk18 = offsetText;
        param->unk1C = countText;
        param->unk10 = count;
        param->unk14 = buffer;
        active = request;
        OSLockMutex(&lbl_805344D8);
        if (NHTTPStartConnection(active)) {
            DWCi_NdSetError(3, 0);
            OSUnlockMutex(&lbl_805344D8);
            started = 0;
        } else {
            lbl_805A1004 = active;
            OSUnlockMutex(&lbl_805344D8);
            started = 1;
        }
        if (!started) {
            lbl_805A1024(countText);
            lbl_805A1024(offsetText);
            lbl_805A1024(buffer);
            return 0;
        }
        return 1;
    }
    lbl_805A1024(countText);
    lbl_805A1024(offsetText);
    lbl_805A1024(buffer);
    connection = request;
    pending = param;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (!fn_80395E04(connection)) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(pending);
    DWCi_NdSetError(1, 0);
    return 0;
}

int DWCi_NdGetFileAsync(Entry* entry, void* output, int capacity) {
    NdHttpParam* param;
    int request;
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    NdHttpParam* pending;
    int size;
    int written;
    int length;
    char* encoded;
    if ((unsigned int)capacity < (unsigned int)entry->number) {
        DWCi_NdSetError(5, 0);
        return 0;
    }
    length = strlen(entry->a);
    if (length > 32) {
        DWC_Printf(2, "Download buffer is too small.\n");
        DWCi_NdSetError(5, 0);
        return 0;
    }
    if (length > 0) {
        size = ((length + 2) / 3) * 4;
    } else {
        size = 0;
    }
    encoded = lbl_805A1028[0](size + 1, 4);
    if (!encoded) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    if (!setupHttp(&param, &request, lbl_8041577C, output, entry->number)) {
        lbl_805A1024(encoded);
        return 0;
    }
    if (size > 0) {
        written = fn_80356738((s8*)encoded, entry->a, length);
        encoded[written] = 0;
        if (NHTTPAddPostDataAscii(request, "contents", encoded) == -1) {
            goto failed;
        }
    }
    param->type = 3;
    param->unkC = encoded;
    param->unk10 = entry->number;
    {
        int active = request;
        int started;
        OSLockMutex(&lbl_805344D8);
        if (NHTTPStartConnection(active)) {
            DWCi_NdSetError(3, 0);
            OSUnlockMutex(&lbl_805344D8);
            started = 0;
        } else {
            lbl_805A1004 = active;
            OSUnlockMutex(&lbl_805344D8);
            started = 1;
        }
        if (!started) {
            lbl_805A1024(encoded);
            return 0;
        }
    }
    return 1;

failed:
    connection = request;
    pending = param;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (!fn_80395E04(connection)) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(pending);
    lbl_805A1024(encoded);
    DWCi_NdSetError(1, 0);
    return 0;
}

int DWCi_NdGetProgress(int a, int b) {
    if (lbl_805A0FF8 == 0) {
        return 0;
    }
    return NHTTPGetProgress(a, b) == 0;
}

int fn_80358490(void* arg0, NdHttpParam* ctx) {
    char* body;
    int ignored;
    char* value;
    double buffer[13];
    int size, i, pos, field, start, cr, n;
    int result = 0;
    unsigned int len;
    Entry* entry;
    memset(ctx->entries, 0, ctx->unk10 * 0xb0);
    if (fn_803968E4(arg0, "Content-Length", &value) > 0 && value[0] == '0' && value[1] == 0) return 1;
    size = NHTTPGetBodyBuffer(arg0, &body, &ignored);
    if (size > 0) {
        pos = 0;
        for (i = 0; i < ctx->unk10; i++) {
            if (pos >= size) { result = 1; break; }
            entry = &ctx->entries[i];
            start = pos;
            field = 0;
            cr = 0;
            result = 0;
            while (pos < size) {
                if (body[pos] == '\r') { cr = 1; }
                else if (cr) {
                    if (body[pos] == '\n') {
                        if (field == 5) {
                            if (pos - 1 - start > 8) goto done;
                            n = NHTTPi_strToInt(body + start, pos - 1 - start);
                            if (n < 0) goto done;
                            entry->number = n;
                        }
                        pos++;
                        result = field >= 5;
                        break;
                    }
                    goto reset;
                } else {
                    if (body[pos] == '\t') {
                        switch (field) {
                            case 0:
                                if ((unsigned int)(pos - start) > 0x20) goto done;
                                DWCi_Np_CPUCopyFast(entry->a, body + start, pos - start); break;
                            case 1:
                                n = pos - start;
                                if ((unsigned int)((n & ~3) - (n >> 2)) > 0x66) goto done;
                                len = DWCi_Ndi_decodeBASE64((u8*)buffer, body + start, n);
                                DWCi_Np_CPUCopyFast(entry->b, buffer, len > 0x66 ? 0x66 : len);
                                entry->end = 0; break;
                            case 2:
                                if ((unsigned int)(pos - start) > 10) goto done;
                                DWCi_Np_CPUCopyFast(entry->c, body + start, pos - start); break;
                            case 3:
                                if ((unsigned int)(pos - start) > 10) goto done;
                                DWCi_Np_CPUCopyFast(entry->d, body + start, pos - start); break;
                            case 4:
                                if ((unsigned int)(pos - start) > 10) goto done;
                                DWCi_Np_CPUCopyFast(entry->e, body + start, pos - start); break;
                            case 5:
                                if (pos - start > 8) goto done;
                                n = NHTTPi_strToInt(body + start, pos - start);
                                if (n < 0) goto done;
                                entry->number = n; break;
                        }
                        field++;
                        start = pos + 1;
                    }
reset:
                    cr = 0;
                }
                pos++;
            }
        }
    }
done:
    return result;
}

// The DWC_Svl functions below belong to dwc_svl.o in the original link map.
int DWC_SvlInit(void) {
    lbl_805A1030[0] = 0;
    return 1;
}

void DWC_SvlCleanup(void) {
    lbl_805A1030[0] = 0;
}

int fn_8035874C(const char* service, SvlResult* result) {
    lbl_805A1030[0] = result;
    return fn_80352260(service, (void*)DWC_Alloc, (void*)DWC_Free);
}

char lbl_8048E660[] = "[svl] Unknown Error Code:%d\n";

int fn_80358764(void) {
    SvlResult* result;
    int error;
    if (DWCi_Auth_IsFinished()) {
        if (DWCi_Auth_IsSucceeded()) {
            result = (SvlResult*)lbl_805A1030[0];
            if (result != 0) {
                *result = *fn_80352BE0();
            }
            if (strlen(result->token) == 0) {
                DWCi_SetError(16, -24101);
                return 4;
            }
            return 3;
        }
        error = DWCi_Auth_GetErrorCode();
        switch (error) {
        case -20100:
        case -20101:
        case -20102:
        case -20103:
        case -20104:
        case -20105:
        case -20106:
        case -20107:
        case -20108:
        case -20109:
        case -20110:
            error -= 4000;
            break;
        default:
            if (error <= -20111 && error >= -20999) {
                error -= 4000;
            } else if (error <= -23000 && error >= -23999) {
                error -= 2000;
            } else {
                DWC_Printf(0x1000000, lbl_8048E660, error);
            }
            break;
        }
        DWCi_SetError(16, error);
        return 4;
    }
    DWCi_Auth_ProcessAuthentication();
    return 2;
}

