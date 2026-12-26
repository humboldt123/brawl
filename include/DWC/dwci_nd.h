#ifndef DWCI_ND_H
#define DWCI_ND_H

// Shared by the DWC_ND download library's source files.

#include <types.h>

typedef struct OSMutex { u8 data[0x18]; } OSMutex;
typedef struct OSThread { u8 data[0x318]; } OSThread;
typedef void* (*NdAlloc)(int size, int align);
typedef void (*NdFree)(void* buffer);
typedef void (*NdCallback)(int type, int error, int code);

// DWC_ND error codes, named after the messages the callback prints.
enum {
    DWC_ND_NOERR = 0,
    DWC_ND_MEMERR = 1,
    DWC_ND_STATEERR = 2,
    DWC_ND_HTTPERR = 3,
    DWC_ND_BUFFULLERR = 4,
    DWC_ND_PARAMERR = 5,
    DWC_ND_CANCELERR = 6,
    DWC_ND_SERVERERR = 7,
    DWC_ND_FATALERR = 8
};

// What the callback reports as finished; also the type of an HTTP request.
enum {
    DWC_ND_TYPE_INIT = 0,
    DWC_ND_TYPE_FILE_LIST_NUM = 1,
    DWC_ND_TYPE_FILE_LIST = 2,
    DWC_ND_TYPE_FILE = 3
};

// The service locator result: host and token of the download service.
typedef struct SvlResult {
    int status;
    char host[0x41];
    char token[0x174 - 0x45];
} SvlResult;

typedef struct NdContext {
    NdCallback callback;
    void (*cleanupCallback)(void);
    char gameCode[0x20];
    char password[0x20];
    int isConnected;
    SvlResult svl;
    u8 stack[0x5000];
    OSThread thread;
} NdContext;

void* memset(void*, int, unsigned long);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, unsigned long);
int strncmp(const char*, const char*, unsigned long);
int sprintf(char*, const char*, ...);
int snprintf(char*, unsigned long, const char*, ...);
void OSInitMutex(OSMutex*);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
int OSCreateThread(OSThread*, void* (*)(void*), void*, void*, u32, int, u16);
int OSResumeThread(OSThread*);
int OSJoinThread(void*, void*);
void OSSleepTicks(s64);
int OSSendMessage(void*, void*, int);
void OSPanic(const char*, int, const char*, ...);
const char* OSGetAppGamename(void);
u32 SCGetSimpleAddressID(void);
const char* DWCi_SCUTILGetISOCountryCodeA2(void);
int NETGetWirelessMacAddress(u8*);
s8 SCGetProductArea(void);
unsigned long long DWCi_Np_GetConsoleId(void);
void DWCi_Np_CPUCopyFast(void*, const void*, unsigned int);

void DWC_Printf(unsigned long, const char*, ...);
int DWC_Base64Encode(const char*, unsigned long, char*, unsigned long);
void* DWC_Alloc(int, unsigned long);
void* DWC_AllocEx(int, unsigned long, int);
void DWC_Free(s32, void*, s32);
int DWCi_IsError();
int DWC_GetLastError(int*);
void DWCi_SetError(int, int);
int DWCi_Auth_Svl_StartAuthentication(const char*, void*, void*);
SvlResult* DWCi_Auth_GetSvlResult(void);
int DWCi_Auth_IsFinished(void);
int DWCi_Auth_IsSucceeded(void);
int DWCi_Auth_GetErrorCode(void);
void DWCi_Auth_ProcessAuthentication(void);
int DWCi_Auth_GetServerTimeOffsetInSeconds(long long*);

int NHTTPStartup(NdAlloc, NdFree, int);
void NHTTPCleanupAsync(void*);
int NHTTPCreateConnection(const char*, int, void*, int, void*, void*);
int NHTTPStartConnection(int);
int NHTTPGetConnectionStatus(int);
int NHTTPGetConnectionError(int);
int NHTTPGetProgress(int, int);
int NHTTPGetBodyBuffer(int, char**, int*);
int NHTTPSetRootCADefault(int);
int NHTTPSetClientCertDefault(int);
int NHTTPSetVerifyOption(int, int);
int NHTTPAddHeaderField(int, const char*, const char*);
int NHTTPAddPostDataAscii(int, const char*, const char*);
int NHTTPi_strToInt(const char*, int);
int NHTTPi_intToStr(char*, int);
int NHTTPDeleteConnection(int);
int NHTTPCancelConnection(int);
int NHTTPGetHeaderField(int, const char*, char**);

int DWC_SvlInit(void);
void DWC_SvlCleanup(void);
int DWC_SvlGetTokenAsync(const char*, SvlResult*);
int DWC_SvlProcess(void);
int DWC_NdCleanupAsync(void);
void DWCi_NdSetError(int, int);
int DWCi_NdCancelAsync(void);
int DWCi_NdGetProgress(int, int);
int DWCi_NdSetAttr(const char*, const char*, const char*);
int DWCi_NdGetFileListNumAsync(int*);
int DWCi_NdStartup(NdAlloc, NdFree, const char*, const char*, const char*, const char*, NdCallback);
void DWCi_NdCleanupAsync(void (*)(void));

// Same layouts as DWCDate and DWCTime in dwc_nastime.h.
typedef struct { int mday; int month; int year; int wday; int yday; } NdDate;
typedef struct { int sec; int min; int hour; int msec; int usec; } NdTime;
// HYPOTHESIS: DWCi_Np_UtcToTm converts seconds to a broken-down time with this layout.
typedef struct { int sec; int min; int hour; int mday; int mon; int year; int wday; int yday; } NdTm;
unsigned long long DWCi_Np_GetTimeInSeconds(void);
NdTm* DWCi_Np_UtcToTm(unsigned long long*);

// One entry of the file list. The server sends the fields as text separated by tabs.
typedef struct NdFileInfo {
    char name[0x22];
    char comment[0x64];
    u16 commentEnd;
    char attr1[11];
    char attr2[11];
    char attr3[11];
    int size;
} NdFileInfo;

int DWCi_NdGetFileListAsync(NdFileInfo*, int, int);
int DWCi_NdGetFileAsync(NdFileInfo*, void*, u32);

#endif // DWCI_ND_H
