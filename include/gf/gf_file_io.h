#pragma once

// Local BrawlHeaders shadow: verified gfFileIO file-system signatures (map names, register use).

#include <StaticAssert.h>
#include <gf/gf_callback.h>
#include <gf/gf_file_io_request.h>
#include <revolution/DVD/dvd.h>
#include <stddef.h>
#include <types.h>

class gfFileIO {
public:
    // HYPOTHESIS: the callback receives the SD mount status (1 inserted, 2 ejected, 3 write-protected)
    typedef void (*MountStatusCB)(int status);
    enum FS_TYPE {
        MCS,
        DVD,
        NAND,
        SD,
        VF
    };

    class ErrorCallback : public gfCallBack { };

    static int readFile(gfFileIORequest* request);
    static int readDVDFile(gfFileIORequest* request);
    static int readSDFile(gfFileIORequest* request);
    static int readNANDFile(gfFileIORequest* request);
    static int readVFFile(gfFileIORequest* request);
    static int writeFile(gfFileIORequest* request);
    static int writeSDFile(gfFileIORequest* request);
    static int writeVFFile(gfFileIORequest* request);
    static int writeNANDFile(gfFileIORequest* request);
    static int writeNandCacheFile(gfFileIORequest* request);
    static int writeNandCacheFileCRC(gfFileIORequest* request);
    static int deleteFile(gfFileIORequest* request);
    static int createDir(gfFileIORequest* request);
    static int createDirNAND(gfFileIORequest* request);
    static int createDirSD(gfFileIORequest* request);
    static int createDirVF(gfFileIORequest* request);
    static int createVFSystemFile(gfFileIORequest* request);
    static int mountVFSystemFile(gfFileIORequest* request);
    static int unmountVFSystemFile(gfFileIORequest* request);
    static int formatVFSystemFile(gfFileIORequest* request);
    static int mountSD(gfFileIORequest* request);
    static int unmountSD(gfFileIORequest* request);
    // The bytes leave no return value: the status goes to the request only.
    static void readDir(gfFileIORequest* request);
    static int readDirNAND(gfFileIORequest* request);
    static int readDirVFSub(const char* path, gfFileIORequest* request);
    static int checkFreeSize(gfFileIORequest* request);
    static FS_TYPE checkFSType(const char* filepath);
    static int checkFile(const char* filepath);
    static int checkFile(gfFileIORequest* request);
    static int checkFileNAND(gfFileIORequest* request);
    static int checkFileSD(gfFileIORequest* request);
    static int checkFileVF(gfFileIORequest* request);
    static int checkDir(gfFileIORequest* request);
    static int checkDirSD(gfFileIORequest* request);
    static int checkDirVF(gfFileIORequest* request);
    static int findfirstFile(gfFileIORequest* request);
    static int findfirstSD(gfFileIORequest* request);
    static int findfirstVF(gfFileIORequest* request);
    static int findFileCount(gfFileIORequest* request);
    static int copyToNANDCache(gfFileIORequest* request);
    static int deleteFromNANDCache(gfFileIORequest* request);
    static bool checkSDInserted();
    static bool checkSDWriteProtected();
    static void FAInsertCallback();
    static void FAEjectCallback();
    static const DVDDiskID* getDVDDiskId();
    // HYPOTHESIS: both take the search pattern itself (passed straight to the find-first call)
    static int getFileNumSD(const char* path);
    static int getFileNumVF(const char* path);
    static int getFileSize(const char* path);
    static int getFindFirstFileSD(gfFileIORequest* request);
    // HYPOTHESIS: the real worker fills a name table: (search path, buffer, buffer size, max entry length)
    static int getFindFirstFileSD(const char* path, char* buffer, u32 totalSize, u32 maxLen);
    static int getFindFirstFileVF(gfFileIORequest* request);
    static int getFindFirstFileVF(const char* path, char* buffer, u32 totalSize, u32 maxLen);
    static int gfFACreateDir(const char* filepath);
    // HYPOTHESIS: NAND result code plus a flag that suppresses the busy/alloc-failed error
    static void gfNandErrorCheck(s32 result, int quiet);
    // HYPOTHESIS: writes the temporary path of filepath (prefix plus CRC16 in hex) into buf
    static void gfNANDSetTmpPath(char* buf, const char* filepath);
    static int gfVFCreateDir(const char* filepath);
    // HYPOTHESIS: receives the VF error code
    static void gfVFErrorCheck(s32 error);
    static void initialize();
    static void server();
    static void setPermissionNANDFile(const char* request, unsigned int perms);
    static void setFatalErrorCallback(ErrorCallback* cb);
    static void setSDMountStatusCallback(MountStatusCB cb);
};
