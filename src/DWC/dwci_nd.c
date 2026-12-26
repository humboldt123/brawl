// HTTP side of the DWC_ND download library. The name comes from its OSPanic calls.
#include <DWC/dwci_nd.h>

#pragma auto_inline off


static const char s_base64Table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-";
// Request names in the base64 variant above: "count", "list" and "contents".
static const char s_actionCount[] = "Y291bnQ*";
static const char s_actionList[] = "bGlzdA**";
static const char s_actionContents[] = "Y29udGVudHM*";

// User parameter of an HTTP request.
typedef struct NdHttpParam {
    int type;
    NdCallback callback;
    void* messageQueue;
    void* output;
    int outputSize;
    void* buffer;
    void* encodedOffset;
    void* encodedNum;
} NdHttpParam;

static char* s_attrs[3];
static OSMutex s_connectionMutex;
// Encoded POST values that every request carries.
static char s_macAddress[0x14];
static char s_userAgent[0x24];
static char s_gameCode[0xc];
static char s_consoleId[0x1c];
static char s_downloadGameCode[0x10];
static char s_password[0x20];
static OSMutex s_busyMutex;
static char s_fileNumBuffer[0x80];
static NdAlloc s_alloc;
static NdFree s_free;
static NdCallback s_callback;
static char* s_url;
static char* s_token;
static char s_region[8];
static char s_country[8];
static int s_connection;
static void (*s_cleanupCallback)(void);
static int s_isBusy;
static int s_isStarted;

NdHttpParam* fn_80396188(int connection);
int fn_80356738(char* out, const char* in, int size);
unsigned int fn_803568D0(char* out, const char* in, int size);
int fn_80358490(int connection, NdHttpParam* param);
void freeHttpParam(NdHttpParam* param);

// Length of the encoded form of `size` bytes.
#define ND_ENCODED_LENGTH(size) (((size) + 2) / 3 * 4)
#define ND_ATTR_LENGTH_MAX 10

int setAttr(int index, const char* attr) {
    int end;
    int length;
    if (attr[0] != '\0') {
        if ((int)strlen(attr) > ND_ATTR_LENGTH_MAX) {
            DWCi_NdSetError(DWC_ND_PARAMERR, 0);
            return 0;
        }
        length = strlen(attr);
        if (length > ND_ATTR_LENGTH_MAX) {
            DWCi_NdSetError(DWC_ND_PARAMERR, 0);
            return 0;
        }
        s_attrs[index] = s_alloc(ND_ENCODED_LENGTH(length) + 1, 4);
        if (s_attrs[index] == NULL) {
            DWCi_NdSetError(DWC_ND_MEMERR, 0);
            return 0;
        }
        end = fn_80356738(s_attrs[index], attr, length);
        s_attrs[index][end] = '\0';
    }
    return 1;
}

static inline void freeAttrs(void) {
    int i;
    for (i = 0; i < 3; i++) {
        if (s_attrs[i] != NULL) {
            s_free(s_attrs[i]);
            s_attrs[i] = NULL;
        }
    }
}

int DWCi_NdSetAttr(const char* attr0, const char* attr1, const char* attr2) {
    OSLockMutex(&s_connectionMutex);
    freeAttrs();
    if (setAttr(0, attr0) && setAttr(1, attr1) && setAttr(2, attr2)) {
        OSUnlockMutex(&s_connectionMutex);
        return 1;
    }
    freeAttrs();
    OSUnlockMutex(&s_connectionMutex);
    return 0;
}

static inline int getblock(u8 *out, const char *in, int size) {
    int n = 0;
    int i;
    for (i = 0; i < (size > 3 ? 3 : size); i++) {
        if (*in) {
            *out++ = *in++;
            n++;
        } else {
            *out++ = 0;
        }
    }
    return n;
}

// Encodes with s_base64Table ('*' pads the last block). Returns the encoded length.
int fn_80356738(char* out, const char* in, int size) {
    u8 buf[3];
    int length = 0;
    int n = getblock(buf, in, size);
    while (n > 0) {
        int a, b, c, d;
        if (size < 3) buf[2] = 0;
        if (size < 2) buf[1] = 0;
        a = buf[0] >> 2;
        b = ((buf[0] << 4) | (buf[1] >> 4)) & 0x3F;
        c = ((buf[1] << 2) | (buf[2] >> 6)) & 0x3F;
        d = buf[2] & 0x3F;
        out[0] = s_base64Table[a];
        out[1] = s_base64Table[b];
        out[2] = n > 1 ? s_base64Table[c] : '*';
        out[3] = n > 2 ? s_base64Table[d] : '*';
        size -= n;
        in += n;
        out += 4;
        length += 4;
        if (size == 0) break;
        n = getblock(buf, in, size);
    }
    *out = 0;
    return length;
}

static inline int getEncodedBlock(u8* out, const char* in, int size) {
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

static inline int decodeChar(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26;
    }
    if (c >= '0' && c <= '9') {
        return c - '0' + 52;
    }
    if (c == '.') {
        return 62;
    }
    if (c == '-') {
        return 63;
    }
    return -1;
}

// Decodes the base64 variant that fn_80356738 writes.
unsigned int fn_803568D0(char* out, const char* in, int size) {
    u8 block[4];
    unsigned int total = 0;
    int value;
    int i;
    char decoded[3];
    int n = getEncodedBlock(block, in, 4);
    value = 0;
    while (n > 0 && value >= 0) {
        decoded[0] = 0;
        decoded[1] = 0;
        decoded[2] = 0;
        value = decodeChar(block[0]);
        if (value >= 0) {
            decoded[0] = value << 2;
            value = decodeChar(block[1]);
            if (value >= 0) {
                decoded[0] |= value >> 4;
                decoded[1] = value << 4;
                value = decodeChar(block[2]);
                if (value >= 0) {
                    decoded[1] |= value >> 2;
                    decoded[2] = value << 6;
                    value = decodeChar(block[3]);
                    if (value >= 0) {
                        decoded[2] |= value;
                    }
                }
            }
        }
        for (i = 0; i < n - 1; i++) {
            *out++ = decoded[i];
        }
        in += n;
        total = total + n - 1;
        size -= 4;
        if (size <= 0) {
            break;
        }
        n = getEncodedBlock(block, in, 4);
    }
    *out = '\0';
    return total;
}

static inline char* copyString(const char* string) {
    int length = strlen(string);
    char* copy = s_alloc(length + 1, 4);
    if (copy != NULL) {
        DWCi_Np_CPUCopyFast(copy, string, length);
        copy[length] = '\0';
    }
    return copy;
}

static inline void writeHex(char* out, const u8* byte, int digits) {
    int i;
    int n = 0;
    u32 value = *byte;
    for (i = 1; i <= digits; i++) {
        u32 digit = (value >> ((digits - i) * 4)) & 0xf;
        if (digit < 10) {
            out[n++] = digit + '0';
        } else {
            out[n++] = digit + 'a' - 10;
        }
    }
}

int DWCi_NdStartup(NdAlloc alloc, NdFree free, const char* url, const char* token, const char* gameCode, const char* password, NdCallback callback) {
    char consoleId[0x20];
    char downloadGameCode[0xc];
    char appGameName[0xc];
    char macHex[0xc];
    u8 macAddress[6];
    char region[4];
    const char* country;
    int end;
    int i;

    s_alloc = alloc;
    s_free = free;
    s_callback = callback;
    s_attrs[0] = NULL;
    s_attrs[1] = NULL;
    s_attrs[2] = NULL;
    s_connection = 0;
    s_token = NULL;
    s_url = NULL;

    NETGetWirelessMacAddress(macAddress);
    for (i = 0; i < 6; i++) {
        writeHex(&macHex[i * 2], &macAddress[i], 2);
    }
    fn_80356738(s_macAddress, macHex, sizeof(macHex));
    snprintf(s_userAgent, 0x21, "RVL SDK/1.0");

    s_url = copyString(url);
    if (s_url != NULL) {
        s_token = copyString(token);
        if (s_token != NULL) {
            strcpy(appGameName, OSGetAppGamename());
            fn_80356738(s_gameCode, appGameName, 4);
            sprintf(consoleId, "%016lld", DWCi_Np_GetConsoleId());
            fn_80356738(s_consoleId, consoleId, 16);
            sprintf(downloadGameCode, "%s%s", "RVL-", gameCode);
            s_downloadGameCode[fn_80356738(s_downloadGameCode, downloadGameCode, 8)] = '\0';
            s_password[fn_80356738(s_password, password, 16)] = '\0';
            OSInitMutex(&s_busyMutex);
            s_isBusy = 0;
            OSInitMutex(&s_connectionMutex);
            if (NHTTPStartup(alloc, free, 17) != -1) {
                sprintf(region, "%02d", SCGetProductArea());
                fn_80356738(s_region, region, 2);
                country = DWCi_SCUTILGetISOCountryCodeA2();
                if (country != NULL) {
                    fn_80356738(s_country, country, 2);
                } else {
                    fn_80356738(s_country, "", 2);
                }
                s_isStarted = 1;
                return 1;
            }
            s_free(s_token);
            s_free(s_url);
            DWCi_NdSetError(DWC_ND_FATALERR, 0);
            return 0;
        }
    }
    if (s_token != NULL) {
        s_free(s_token);
    }
    if (s_url != NULL) {
        s_free(s_url);
    }
    DWCi_NdSetError(DWC_ND_MEMERR, 0);
    return 0;
}

void nhttpCleanupCallback(void) {
    freeAttrs();
    s_free(s_token);
    s_free(s_url);
    s_cleanupCallback();
}

// Deletes a connection if there is one. Returns 0 if that failed.
// BYTES: the handle lives in memory and its final store survives, so it is volatile.
static inline int deleteConnection(volatile int connection) {
    int result = 1;
    OSLockMutex(&s_connectionMutex);
    if (connection != 0) {
        NHTTPGetConnectionStatus(connection);
        if (NHTTPDeleteConnection(connection) != 0) {
            result = 0;
        } else {
            connection = 0;
        }
    }
    OSUnlockMutex(&s_connectionMutex);
    return result;
}

void DWCi_NdCleanupAsync(void (*callback)(void)) {
    s_isStarted = 0;
    s_cleanupCallback = callback;
    deleteConnection(s_connection);
    NHTTPCleanupAsync(nhttpCleanupCallback);
}

void DWCi_NdSetError(int error, int code) {
    switch (error) {
    case DWC_ND_NOERR:
        break;
    case DWC_ND_MEMERR:
        DWC_Printf(2, "Memory allocation failed.\n");
        DWCi_SetError(9, -31001);
        break;
    case DWC_ND_HTTPERR:
        DWC_Printf(2, "HTTP error occured.\n");
        DWCi_SetError(15, -31020);
        break;
    case DWC_ND_BUFFULLERR:
        DWC_Printf(2, "DWC Download library internal error. HTTP buffer is full.\n");
        DWCi_SetError(9, -31009);
        OSPanic("dwci_nd.c", 582, "DWC_ND internal error. HTTP buffer full.");
        break;
    case DWC_ND_SERVERERR:
        DWC_Printf(2, "Server returned error code: %d.\n", code);
        DWCi_SetError(14, -31000 - code);
        break;
    case DWC_ND_CANCELERR:
        DWC_Printf(2, "Canceled DWC download library function.\n");
        DWCi_SetError(14, -31040);
        break;
    case DWC_ND_PARAMERR:
        DWC_Printf(2, "Some Parameters passed to DWC download library are invalid.\n");
        DWCi_SetError(14, -31030);
        break;
    case DWC_ND_FATALERR:
        DWC_Printf(2, "Fatal error occured.\n");
        DWCi_SetError(9, -31009);
        break;
    case DWC_ND_STATEERR:
        DWC_Printf(2, "Invalid state.\n");
        DWCi_SetError(14, -31010);
        break;
    default:
        OSPanic("dwci_nd.c", 605, "DWCi_NdCallback: Unknown error type.");
        break;
    }
}

static inline int setBusy(void) {
    int isIdle;
    OSLockMutex(&s_busyMutex);
    isIdle = s_isBusy == 0;
    if (isIdle) {
        s_isBusy = 1;
    }
    OSUnlockMutex(&s_busyMutex);
    return isIdle;
}

static inline void clearBusy(void) {
    OSLockMutex(&s_busyMutex);
    s_isBusy = 0;
    OSUnlockMutex(&s_busyMutex);
}

int DWCi_NdCancelAsync(void) {
    int isIdle;
    int connection;

    if (s_isStarted == 0) {
        return 0;
    }
    isIdle = setBusy();
    if (!isIdle) {
        OSLockMutex(&s_connectionMutex);
        connection = s_connection;
        OSUnlockMutex(&s_connectionMutex);
        return NHTTPCancelConnection(connection) == 0;
    }
    clearBusy();
    return 0;
}

static inline int readFileListNum(int connection, NdHttpParam* param) {
    char* body;
    int ignored;
    int size = NHTTPGetBodyBuffer(connection, &body, &ignored);
    if (size >= 0) {
        *(int*)param->output = NHTTPi_strToInt(body, size);
        if (*(int*)param->output < 0) {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

static inline int isFileComplete(int connection, NdHttpParam* param) {
    char* body;
    int ignored;
    u32 size = NHTTPGetBodyBuffer(connection, &body, &ignored);
    if (size == (u32)param->outputSize) {
        return 1;
    }
    return 0;
}

// Connection callback. Reports the finished request to the user's callback.
int fn_80357438(int connection, int event, NdHttpParam* eventParam) {
    int ignored;
    char* value;
    char* body;
    char decoded[4];
    NdHttpParam* param;
    int type;
    NdCallback callback;
    void* messageQueue;
    int code;
    int isReturnCode;
    int pos;
    int size;
    char* text;
    int start;
    int length;
    int status;
    int error;

    code = -1;
    param = fn_80396188(connection);
    type = param->type;
    callback = param->callback;
    messageQueue = param->messageQueue;

    switch (event) {
    case 3:
        break;
    case 4:
        if (NHTTPGetConnectionError(connection) == 8) {
            error = DWC_ND_CANCELERR;
        } else if (NHTTPGetHeaderField(connection, "HTTPSTATUSCODE", &value) != 3) {
            error = DWC_ND_HTTPERR;
        } else {
            status = NHTTPi_strToInt(value, 3);
            if (status == 302) {
                // The redirect body holds the server's error code: "returncd=<encoded>&...".
                isReturnCode = 0;
                size = NHTTPGetBodyBuffer(connection, &body, &ignored);
                if (size < 0) {
                    error = DWC_ND_HTTPERR;
                } else {
                    text = body;
                    pos = 0;
                    while (pos < size) {
                        start = pos;
                        while (text[pos] != '=' && pos < size) {
                            pos++;
                        }
                        length = pos - start;
                        pos++;
                        if (length == 8) {
                            isReturnCode = strncmp(text + start, "returncd", 8) == 0;
                        }
                        start = pos;
                        while (text[pos] != '&' && text[pos] != '\r' && text[pos] != '\0' && pos < size) {
                            pos++;
                        }
                        length = pos - start;
                        pos++;
                        if (isReturnCode) {
                            if (length == 4) {
                                int decodedLength = fn_803568D0(decoded, text + start, length);
                                decoded[decodedLength] = '\0';
                                code = NHTTPi_strToInt(decoded, decodedLength);
                            }
                            break;
                        }
                    }
                    if (code < 0) {
                        error = DWC_ND_HTTPERR;
                    } else {
                        error = DWC_ND_SERVERERR;
                    }
                }
            } else if (status <= 0 || status != 200) {
                error = DWC_ND_HTTPERR;
            } else {
                switch (type) {
                case DWC_ND_TYPE_FILE_LIST_NUM:
                    error = readFileListNum(connection, param) ? DWC_ND_NOERR : DWC_ND_HTTPERR;
                    break;
                case DWC_ND_TYPE_FILE_LIST:
                    error = fn_80358490(connection, param) ? DWC_ND_NOERR : DWC_ND_HTTPERR;
                    break;
                case DWC_ND_TYPE_FILE:
                    error = isFileComplete(connection, param) ? DWC_ND_NOERR : DWC_ND_HTTPERR;
                    break;
                }
            }
        }
        if (callback != NULL) {
            callback(type, error, code);
        }
        if (messageQueue != NULL) {
            OSSendMessage(messageQueue, NULL, 0);
        }
        freeHttpParam(param);
        clearBusy();
        break;
    case 2:
        eventParam->messageQueue = NULL;
        DWCi_NdSetError(DWC_ND_BUFFULLERR, -1);
        if (callback != NULL) {
            callback(type, DWC_ND_BUFFULLERR, -1);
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
            if (param->encodedNum != 0) {
                s_free(param->encodedNum);
                param->encodedNum = 0;
            }
            if (param->encodedOffset != 0) {
                s_free(param->encodedOffset);
                param->encodedOffset = 0;
            }
            s_free(param->buffer);
            param->buffer = 0;
            break;
        case 3:
            s_free(param->output);
            param->output = 0;
            break;
        }
        s_free(param);
    }
}

// Gives up a request that was set up but not started.
static inline void abortRequest(NdHttpParam* param, int connection) {
    deleteConnection(connection);
    clearBusy();
    freeHttpParam(param);
}

int setupHttp(NdHttpParam** paramOut, int* connectionOut, const char* action, void* buffer, int size) {
    char decoded[0x100];
    int connection;
    NdHttpParam* param = s_alloc(sizeof(NdHttpParam), 4);
    if (param == NULL) {
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    param->callback = s_callback;
    param->messageQueue = NULL;
    if (!setBusy()) {
        freeHttpParam(param);
        DWCi_NdSetError(DWC_ND_STATEERR, 0);
        return 0;
    }
    if (!deleteConnection(s_connection)) {
        return 0;
    }
    connection = NHTTPCreateConnection(s_url, 1, buffer, size, fn_80357438, param);
    if (connection == 0) {
        clearBusy();
        freeHttpParam(param);
        DWCi_NdSetError(DWC_ND_HTTPERR, 0);
        return 0;
    }
    *paramOut = param;
    *connectionOut = connection;
    if (NHTTPSetRootCADefault(connection) != -1
        && NHTTPSetClientCertDefault(connection) != -1
        && NHTTPSetVerifyOption(connection, 2) != -1
        && NHTTPAddHeaderField(connection, "User-Agent", s_userAgent) != -1
        && NHTTPAddPostDataAscii(connection, "gamecd", s_downloadGameCode) != -1
        && NHTTPAddPostDataAscii(connection, "rhgamecd", s_gameCode) != -1
        && NHTTPAddPostDataAscii(connection, "passwd", s_password) != -1
        && NHTTPAddPostDataAscii(connection, "token", s_token) != -1
        && NHTTPAddPostDataAscii(connection, "cfc", s_consoleId) != -1
        && NHTTPAddPostDataAscii(connection, "macadr", s_macAddress) != -1
        && NHTTPAddPostDataAscii(connection, "region", s_region) != -1
        && NHTTPAddPostDataAscii(connection, "country", s_country) != -1
        && NHTTPAddPostDataAscii(connection, "action", action) != -1
        && (s_attrs[0] == NULL || NHTTPAddPostDataAscii(connection, "attr1", s_attrs[0]) != -1)
        && (s_attrs[1] == NULL || NHTTPAddPostDataAscii(connection, "attr2", s_attrs[1]) != -1)
        && (s_attrs[2] == NULL || NHTTPAddPostDataAscii(connection, "attr3", s_attrs[2]) != -1)) {
        fn_803568D0(decoded, s_downloadGameCode, 0x80);
        DWC_Printf(1, "gamecd:%s\n", decoded);
        fn_803568D0(decoded, s_gameCode, 0x80);
        DWC_Printf(1, "rhgamecd:%s\n", decoded);
        fn_803568D0(decoded, s_password, 0x80);
        DWC_Printf(1, "passwd:%s\n", decoded);
        fn_803568D0(decoded, s_token, 0x80);
        DWC_Printf(1, "token:%s\n", decoded);
        fn_803568D0(decoded, s_consoleId, 0x80);
        DWC_Printf(1, "cfc:%s\n", decoded);
        fn_803568D0(decoded, s_macAddress, 0x80);
        DWC_Printf(1, "macaddr:%s\n", decoded);
        fn_803568D0(decoded, s_region, 0x80);
        DWC_Printf(1, "region:%s\n", decoded);
        fn_803568D0(decoded, s_country, 0x80);
        DWC_Printf(1, "country:%s\n", decoded);
        fn_803568D0(decoded, action, 0x80);
        DWC_Printf(1, "action:%s\n", decoded);
        return 1;
    }
    abortRequest(param, connection);
    DWCi_NdSetError(DWC_ND_MEMERR, 0);
    return 0;
}

static inline int startConnection(int connection) {
    OSLockMutex(&s_connectionMutex);
    if (NHTTPStartConnection(connection)) {
        DWCi_NdSetError(DWC_ND_HTTPERR, 0);
        OSUnlockMutex(&s_connectionMutex);
        return 0;
    }
    s_connection = connection;
    OSUnlockMutex(&s_connectionMutex);
    return 1;
}

int DWCi_NdGetFileListNumAsync(int* num) {
    NdHttpParam* param;
    int request;
    if (!setupHttp(&param, &request, s_actionCount, s_fileNumBuffer, sizeof(s_fileNumBuffer))) {
        return 0;
    }
    param->type = DWC_ND_TYPE_FILE_LIST_NUM;
    param->output = num;
    if (!startConnection(request)) {
        return 0;
    }
    return 1;
}

int DWCi_NdGetFileListAsync(NdFileInfo* list, int offset, int num) {
    char number[0xc];
    int end;
    NdHttpParam* param;
    int request;
    int offsetLength;
    int numLength;
    int size = num * 0x100;
    char* buffer;
    char* encodedOffset;
    char* encodedNum;
    if (size < 0x80) {
        size = 0x80;
    }
    buffer = s_alloc(size, 4);
    if (buffer == NULL) {
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    offsetLength = NHTTPi_intToStr(number, offset);
    encodedOffset = s_alloc(ND_ENCODED_LENGTH(offsetLength) + 1, 4);
    if (encodedOffset == NULL) {
        s_free(buffer);
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    end = fn_80356738(encodedOffset, number, offsetLength);
    encodedOffset[end] = '\0';
    numLength = NHTTPi_intToStr(number, num);
    encodedNum = s_alloc(ND_ENCODED_LENGTH(numLength) + 1, 4);
    if (encodedNum == NULL) {
        s_free(encodedOffset);
        s_free(buffer);
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    end = fn_80356738(encodedNum, number, numLength);
    encodedNum[end] = '\0';
    if (!setupHttp(&param, &request, s_actionList, buffer, size)) {
        s_free(encodedNum);
        s_free(encodedOffset);
        s_free(buffer);
        return 0;
    }
    if (NHTTPAddPostDataAscii(request, "offset", encodedOffset) != -1
        && NHTTPAddPostDataAscii(request, "num", encodedNum) != -1) {
        param->type = DWC_ND_TYPE_FILE_LIST;
        param->output = list;
        param->encodedOffset = encodedOffset;
        param->encodedNum = encodedNum;
        param->outputSize = num;
        param->buffer = buffer;
        if (!startConnection(request)) {
            s_free(encodedNum);
            s_free(encodedOffset);
            s_free(buffer);
            return 0;
        }
        return 1;
    }
    s_free(encodedNum);
    s_free(encodedOffset);
    s_free(buffer);
    abortRequest(param, request);
    DWCi_NdSetError(DWC_ND_MEMERR, 0);
    return 0;
}

int DWCi_NdGetFileAsync(NdFileInfo* entry, void* buf, u32 size) {
    NdHttpParam* param;
    int request;
    int encodedLength;
    int length;
    char* encodedName;
    int end;
    if (size < (u32)entry->size) {
        DWCi_NdSetError(DWC_ND_PARAMERR, 0);
        return 0;
    }
    length = strlen(entry->name);
    if (length > 0x20) {
        DWC_Printf(2, "Download buffer is too small.\n");
        DWCi_NdSetError(DWC_ND_PARAMERR, 0);
        return 0;
    }
    if (length > 0) {
        encodedLength = ND_ENCODED_LENGTH(length);
    } else {
        encodedLength = 0;
    }
    encodedName = s_alloc(encodedLength + 1, 4);
    if (encodedName == NULL) {
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    if (!setupHttp(&param, &request, s_actionContents, buf, entry->size)) {
        s_free(encodedName);
        return 0;
    }
    if (encodedLength > 0) {
        end = fn_80356738(encodedName, entry->name, length);
        encodedName[end] = '\0';
        if (NHTTPAddPostDataAscii(request, "contents", encodedName) == -1) {
            goto failed;
        }
    }
    param->type = DWC_ND_TYPE_FILE;
    param->output = encodedName;
    param->outputSize = entry->size;
    if (!startConnection(request)) {
        s_free(encodedName);
        return 0;
    }
    return 1;

failed:
    abortRequest(param, request);
    s_free(encodedName);
    DWCi_NdSetError(DWC_ND_MEMERR, 0);
    return 0;
}

int DWCi_NdGetProgress(int a, int b) {
    if (s_isStarted == 0) {
        return 0;
    }
    return NHTTPGetProgress(a, b) == 0;
}

// Parses the file list reply into the entries. Returns 0 if the text is malformed.
int fn_80358490(int connection, NdHttpParam* param) {
    char* body;
    int ignored;
    char* value;
    char comment[0x68];
    int size, i, pos, field, start, sawReturn, n;
    int result = 0;
    unsigned int length;
    NdFileInfo* entry;
    memset(param->output, 0, param->outputSize * sizeof(NdFileInfo));
    if (NHTTPGetHeaderField(connection, "Content-Length", &value) > 0 && value[0] == '0' && value[1] == 0) {
        return 1;
    }
    size = NHTTPGetBodyBuffer(connection, &body, &ignored);
    if (size > 0) {
        pos = 0;
        for (i = 0; i < param->outputSize; i++) {
            if (pos >= size) {
                result = 1;
                break;
            }
            entry = &((NdFileInfo*)param->output)[i];
            start = pos;
            field = 0;
            sawReturn = 0;
            result = 0;
            while (pos < size) {
                if (body[pos] == '\r') {
                    sawReturn = 1;
                } else if (sawReturn) {
                    if (body[pos] == '\n') {
                        if (field == 5) {
                            if (pos - 1 - start > 8) goto done;
                            n = NHTTPi_strToInt(body + start, pos - 1 - start);
                            if (n < 0) goto done;
                            entry->size = n;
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
                            DWCi_Np_CPUCopyFast(entry->name, body + start, pos - start);
                            break;
                        case 1:
                            n = pos - start;
                            if ((unsigned int)((n & ~3) - (n >> 2)) > 0x66) goto done;
                            length = fn_803568D0(comment, body + start, n);
                            DWCi_Np_CPUCopyFast(entry->comment, comment, length > 0x66 ? 0x66 : length);
                            entry->commentEnd = 0;
                            break;
                        case 2:
                            if ((unsigned int)(pos - start) > 10) goto done;
                            DWCi_Np_CPUCopyFast(entry->attr1, body + start, pos - start);
                            break;
                        case 3:
                            if ((unsigned int)(pos - start) > 10) goto done;
                            DWCi_Np_CPUCopyFast(entry->attr2, body + start, pos - start);
                            break;
                        case 4:
                            if ((unsigned int)(pos - start) > 10) goto done;
                            DWCi_Np_CPUCopyFast(entry->attr3, body + start, pos - start);
                            break;
                        case 5:
                            if (pos - start > 8) goto done;
                            n = NHTTPi_strToInt(body + start, pos - start);
                            if (n < 0) goto done;
                            entry->size = n;
                            break;
                        }
                        field++;
                        start = pos + 1;
                    }
                reset:
                    sawReturn = 0;
                }
                pos++;
            }
        }
    }
done:
    return result;
}
