// Public interface of the DWC_ND download library.
#include <DWC/dwci_nd.h>

static OSMutex s_stateMutex;
static int s_resultType;
// BYTES: read twice in fn_80355EFC; the wait thread and the callback write it.
static volatile int s_state;
static NdContext* s_context;

int DWC_GetDateTime(NdDate* date, NdTime* time) {
    long long offset;
    unsigned long long t;
    int ok;
    NdTm* tm;
    t = DWCi_Np_GetTimeInSeconds();
    ok = DWCi_Auth_GetServerTimeOffsetInSeconds(&offset);
    if (ok) {
        t += offset;
    }
    tm = DWCi_Np_UtcToTm(&t);
    date->year = tm->year + 1900;
    date->month = tm->mon;
    date->mday = tm->mday;
    date->yday = tm->yday;
    date->wday = tm->wday;
    time->hour = tm->hour;
    time->min = tm->min;
    time->sec = tm->sec;
    time->msec = 0;
    time->usec = 0;
    return ok;
}

void* DWCi_NdAlloc(int size, int align) {
    return DWC_AllocEx(10, size, align);
}

void DWCi_NdFree(void* buffer) {
    DWC_Free(10, buffer, 0);
}

void DWCi_NdCallback(int a, int b, int c) {
    s_context->callback(a, b, c);
}

void DWCi_NdCleanupCallback(void) {
    void (*cleanup)(void);
    OSJoinThread(&s_context->thread, 0);
    cleanup = s_context->cleanupCallback;
    DWC_Free(10, s_context, 0);
    s_context = 0;
    if (cleanup != 0) {
        cleanup();
    }
}

// Waits for the service locator token, then starts the HTTP side with it.
void* fn_80355834(void* arg) {
    char url[0x100];
    char token[0x190];
    int error;
    NdContext* context;
    char* svlToken;

    DWC_Printf(1, "DWCi_SVLTokenWaitThread()\n");
    while (1) {
        switch (DWC_SvlProcess()) {
        case 3:
            DWC_Printf(1, "DWC_SVL_STATE_SUCCESS\n");
            context = s_context;
            if (strlen(context->svl.host) + strlen("https:///download") > sizeof(url) - 1) {
                DWC_Printf(1, "DWCi_SVLTokenWaitThread: DWCi_NdStartup too long svlhost.\n");
                s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_FATALERR, -1);
                return NULL;
            }
            snprintf(url, sizeof(url), "https://%s/download", context->svl.host);
            svlToken = s_context->svl.token;
            if (DWC_Base64Encode(svlToken, strlen(svlToken), token, sizeof(token)) < 0) {
                DWC_Printf(1, "DWCi_SVLTokenWaitThread: Can't encode SVL token.\n");
                s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_FATALERR, -1);
                return NULL;
            }
            if (!DWCi_NdStartup(DWCi_NdAlloc, DWCi_NdFree, url, token, s_context->gameCode, s_context->password, DWCi_NdCallback)) {
                DWC_Printf(2, "DWCi_SVLTokenWaitThread: DWCi_NdStartup failed.\n");
                s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_FATALERR, -1);
                return NULL;
            }
            DWC_Printf(1, "DWCi_SVLTokenWaitThread: DWCi_NdStartup successed.\n");
            s_context->isConnected = 1;
            s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_NOERR, -1);
            DWC_SvlCleanup();
            return NULL;
        case 4:
            DWC_Printf(1, "DWC_SVL_STATE_ERROR\n");
            DWC_Printf(2, "DWCi_SVLTokenWaitThread: Can't get SVL token.\n");
            DWC_GetLastError(&error);
            DWCi_SetError(14, error);
            s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_HTTPERR, -1);
            DWC_SvlCleanup();
            return NULL;
        case 5:
            DWC_Printf(1, "DWC_SVL_STATE_CANCELED\n");
            s_context->callback(DWC_ND_TYPE_INIT, DWC_ND_CANCELERR, -1);
            DWC_SvlCleanup();
            return NULL;
        }
        OSSleepTicks((u64)(*(u32*)0x800000F8 / 4 / 1000) * 16);
    }
}

void fn_80355AFC(int type, int error, int code) {
    if (error != DWC_ND_NOERR) {
        DWCi_NdSetError(error, code);
    }
    switch (type) {
    case DWC_ND_TYPE_FILE_LIST_NUM:
        DWC_Printf(1, "Get file list num done.\n");
        break;
    case DWC_ND_TYPE_FILE_LIST:
        DWC_Printf(1, "Get file list done.\n");
        break;
    case DWC_ND_TYPE_FILE:
        DWC_Printf(1, "Get file done.\n");
        break;
    case DWC_ND_TYPE_INIT:
        DWC_Printf(1, "Initialize done.\n");
        break;
    }
    switch (error) {
    case DWC_ND_NOERR:
        DWC_Printf(1, "DWC_ND_NOERR\n");
        break;
    case DWC_ND_MEMERR:
        DWC_Printf(1, "DWC_ND_MEMERR\n");
        break;
    case DWC_ND_HTTPERR:
        DWC_Printf(1, "DWC_ND_HTTPERR\n");
        break;
    case DWC_ND_BUFFULLERR:
        DWC_Printf(1, "DWC_ND_BUFFULLERR\n");
        break;
    case DWC_ND_SERVERERR:
        DWC_Printf(1, "DWC_ND_SERVERERR\n");
        break;
    case DWC_ND_CANCELERR:
        DWC_Printf(1, "DWC_ND_CANCELERR\n");
        break;
    }
    OSLockMutex(&s_stateMutex);
    s_state = 3;
    s_resultType = type;
    if (error != DWC_ND_NOERR) {
        DWC_Printf(1, "errorcode = %d\n", code);
        s_state = 4;
    }
    OSUnlockMutex(&s_stateMutex);
}

void NdCleanupCallback(void) {
    OSLockMutex(&s_stateMutex);
    s_state = 3;
    s_resultType = 4;
    OSUnlockMutex(&s_stateMutex);
    DWC_Printf(1, "Cleanup Complete\n");
}

int DWC_NdInitAsync(const char* gameCode, const char* password) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSInitMutex(&s_stateMutex);
    OSLockMutex(&s_stateMutex);
    if (s_state != 0) {
        DWCi_NdSetError(DWC_ND_STATEERR, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    s_state = 2;
    OSUnlockMutex(&s_stateMutex);

    s_context = DWC_AllocEx(10, sizeof(NdContext), 32);
    if (s_context == NULL) {
        DWCi_NdSetError(DWC_ND_MEMERR, 0);
        return 0;
    }
    s_context->isConnected = 0;
    memset(s_context, 0, sizeof(NdContext));
    s_context->callback = fn_80355AFC;
    strncpy(s_context->gameCode, gameCode, sizeof(s_context->gameCode) - 1);
    strncpy(s_context->password, password, sizeof(s_context->password) - 1);
    if (!DWC_SvlInit()) {
        DWC_Printf(1, "DWC_NdInitAsync: DWC_SvlInit failed.\n");
        DWC_Free(10, s_context, 0);
        s_context = NULL;
        return 0;
    }
    if (!DWC_SvlGetTokenAsync("9001", &s_context->svl)) {
        DWC_Printf(1, "DWC_NdInitAsync: DWC_SVLGetTokenAsync failed.\n");
        DWC_Free(10, s_context, 0);
        s_context = NULL;
        return 0;
    }
    DWC_Printf(1, "DWC_NdInitAsync: DWC_SVLGetTokenAsync started.\n");
    OSCreateThread(&s_context->thread, fn_80355834, NULL, s_context->stack + sizeof(s_context->stack), sizeof(s_context->stack), 17, 0);
    OSResumeThread(&s_context->thread);
    return 1;
}

int fn_80355EFC(void) {
    int state;
    int doCleanup = 0;
    int error;
    OSLockMutex(&s_stateMutex);
    error = s_resultType;
    state = s_state;
    if (error == 0 && state == 4) {
        doCleanup = 1;
    } else {
        if ((unsigned int)(s_state - 3) <= 1) {
            s_state = 1;
        }
    }
    if (error == 4) {
        s_state = 0;
        s_resultType = 0;
    }
    OSUnlockMutex(&s_stateMutex);
    if (doCleanup) {
        DWC_NdCleanupAsync();
        s_state = 0;
        s_resultType = 0;
    }
    return state;
}

int DWC_NdCleanupAsync(void) {
    if (s_state == 0) {
        DWCi_NdSetError(2, 0);
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state == 0) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    s_state = 2;
    OSUnlockMutex(&s_stateMutex);
    s_context->cleanupCallback = NdCleanupCallback;
    if (s_context->isConnected == 0) {
        void (*cleanup)(void);
        OSJoinThread(&s_context->thread, 0);
        cleanup = s_context->cleanupCallback;
        DWC_Free(10, s_context, 0);
        s_context = 0;
        if (cleanup != 0) {
            cleanup();
        }
    } else {
        DWCi_NdCleanupAsync(DWCi_NdCleanupCallback);
    }
    return 1;
}

int DWC_NdSetAttr(const char* attr0, const char* attr1, const char* attr2) {
    if (DWCi_IsError()) {
        return 0;
    }
    return DWCi_NdSetAttr(attr0, attr1, attr2);
}

int DWC_NdGetFileListNumAsync(int* num) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    s_state = 2;
    OSUnlockMutex(&s_stateMutex);
    if (DWCi_NdGetFileListNumAsync(num)) {
        return 1;
    }
    OSLockMutex(&s_stateMutex);
    s_state = 1;
    OSUnlockMutex(&s_stateMutex);
    return 0;
}

int DWC_NdGetFileListAsync(NdFileInfo* list, int offset, int num) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    s_state = 2;
    OSUnlockMutex(&s_stateMutex);
    memset(list, 0, num * sizeof(NdFileInfo));
    if (DWCi_NdGetFileListAsync(list, offset, num)) {
        return 1;
    }
    OSLockMutex(&s_stateMutex);
    s_state = 1;
    OSUnlockMutex(&s_stateMutex);
    return 0;
}

int DWC_NdGetFileAsync(NdFileInfo* entry, void* buf, u32 size) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    s_state = 2;
    OSUnlockMutex(&s_stateMutex);
    if (DWCi_NdGetFileAsync(entry, buf, size)) {
        return 1;
    }
    OSLockMutex(&s_stateMutex);
    s_state = 1;
    OSUnlockMutex(&s_stateMutex);
    return 0;
}

int DWC_NdCancelAsync(void) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state != 2) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    OSUnlockMutex(&s_stateMutex);
    if (DWCi_NdCancelAsync()) {
        return 1;
    }
    DWCi_NdSetError(2, 0);
    return 0;
}

int DWC_NdGetProgress(int a, int b) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&s_stateMutex);
    if (s_state != 2) {
        OSUnlockMutex(&s_stateMutex);
        return 0;
    }
    OSUnlockMutex(&s_stateMutex);
    return DWCi_NdGetProgress(a, b);
}
