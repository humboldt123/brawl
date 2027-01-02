#include <types.h>
#include <FAT/fat_vf.h>
#include <revolution/OS/OSTime.h>
#include <revolution/DVD/dvdfs.h>
#include <revolution/MEM/mem_expHeap.h>
#include <ogws/revolution/VF/pf_filelock.h>

// The VF API half of the code split out of fat.c; its data is still defined there.
// Function bodies are derived from https://github.com/jj-link/brawl.

// HYPOTHESIS: NAND's creation entry takes the requested size, normalized path,
// and path buffer capacity, as used by the VF system-file wrapper.
s32 NAND_CreatePrfFile(u32 size, const s8* path, u32 capacity);

void dTM_GetNowTime(PF_SYS_DATE* sdate, PF_SYS_TIME* stime);

// HYPOTHESIS: callee prototypes local to this unit (not declared by a shared header).
VFTimeStampCallback VFSysSetTimeStampCallback(VFTimeStampCallback callback);

void VFSysInit(void* i_heap_start_address_p, u32 i_size);

// HYPOTHESIS: callee prototypes local to this unit (no shared header declares them).
struct PF_FILE* VFSysCreateFile_current(const s8* i_path_p);

struct PF_FILE* VFSysCreateFile(s32 i_handle_idx, const s8* i_path_p);

s32 VFSysDeleteFile_current(const s8* i_path_p);

s32 VFSysDeleteFile(s32 i_handle_idx, const s8* i_path_p);

// HYPOTHESIS: VFGetFileSize; the two file state calls are VFSysGetFileState and its _current form.
s32 fn_803C61FC(void* o_stat_p, const s8* i_path_p);

s32 fn_803C62DC(void* o_stat_p, s32 i_handle_idx, const s8* i_path_p);

s32 VFipf2_fsfirst(const s8* path, u32 attr, PF_DTA* p_dta);

void VFi_NandSetNANDFuncEx(u32 i_handleIdx);

extern PDM_INIT_DISK lbl_8059FE90;

void VFi_InitSDWrok(void);

// HYPOTHESIS: per-handle device work buffer (0xA0 bytes allocated in VFSysInit):
// VF_HANDLE_DEVICE at 0x0, followed by NAND/DVD file info at 0x10.
typedef struct VFDeviceWork {
    VF_HANDLE_DEVICE device;
    u8 file_info[0x90];
} VFDeviceWork;

int VFipf2_attach(PF_DRV_TBL** drv_tbl);
int VFipf2_errnum(void);
s32 VFipf2_finfo(PF_FILE* p_file, PF_INFO* p_info);
PF_FILE* VFipf2_fopen(const s8* path, const s8* mode);
u32 VFipf2_fread(void* p_buf, u32 size, u32 count, PF_FILE* p_file);
s32 fn_803C2CC4(const s8* path, void* p_stat);
u32 VFipf2_fwrite(void* p_buf, u32 size, u32 count, PF_FILE* p_file);
s32 VFipf2_devinf(s8 drv_char, PF_DEV_INF* dev_inf);
s32 VFipf2_init_prfile2(u32 config, void* param);
s32 VFipf2_remove(const s8* path);
s32 VFIsAvailable(void);
void VFInitEx(void* i_heap_start_address_p, u32 i_size);
void VFFinalize(void);
s32 VFCreateSystemFileNANDFlash(const s8* i_path, u32 i_size);
s32 VF_activate_drive_common(s32 i_handle_idx, const s8* i_sys_file_name_p, void* i_memory_p);
s32 VFMountDriveNANDFlash(const s8* i_drive, const s8* i_sys_file_name_p);
s32 VFMountDriveNANDFlashEx(const s8* i_drive, const s8* i_sys_file_name_p);
s32 VFUnmountDrive(const s8* i_drive);
s32 VFCreateFile(const s8* i_path_p);
struct PF_FILE* VFOpenFile(const s8* i_path_p, const s8* i_mode, u32 i_attr);
s32 VFCloseFile(void* i_file_p);
s32 VFSeekFile(void* i_file_p, s32 i_offset, s32 i_origin);
s32 VFReadFile(void* i_file_p, void* o_buf_p, u32 i_size, u32* o_read_size_p);
s32 VFWriteFile(void* i_file_p, void* i_buf_p, u32 i_size);
s32 VFDeleteFile(const s8* i_path_p);
s32 VFCreateDir(const s8* i_path);
s32 VFChangeDir(const s8* i_path);
s32 VFGetFileSizeByFd(void* i_file_p);
s32 fn_803C3CF8(const s8* i_path_p);
s32 VFFileSearchFirst(void* unk0, const s8* i_path_p, u32 unk2);
s32 VFFileSearchNext(void* info);
s32 VFGetLastError(void);
s32 VFGetLastDeviceError(const s8* i_drive);
s32 VFGetDriveFreeSize(const s8* i_drive);
s32 VFFormatDrive(const s8* i_drive);
s32 VFSetSyncMode(const s8* i_drive, u32 i_mode);
VFTimeStampCallback VFSysGetTimeStampCallback(void);
void fn_803C74C8(void* dst, u32 size, u32 version, u8 flag);
s32 dCommon_FlushFromHandleIdx(s32 i_handle_idx, int i_setLastDeviceError);

// fat.c glued several original files; auto-inlining stays off, as it was there.
#pragma auto_inline off

static inline void VFSysCopyPathSlash(s8* dst, const s8* src, s8 from_ch, s8 to_ch) {
    s32 i;

    VFipf_memset(dst, 0, 255);
    i = 0;
    while (i < 255 && *src != 0) {
        if (*src == from_ch) {
            *dst = to_ch;
        } else {
            *dst = *src;
        }
        src++;
        dst++;
        i++;
    }
}

// TODO: clean up, give variables real names
static inline VF_HANDLE_TYPE* vfsys_get_handle(s32 i_idx) {
    if (i_idx < lbl_805A1210 && lbl_805A1220 != NULL) {
        return &lbl_805A1220[i_idx];
    }
    return NULL;
}

// TODO: clean up, give variables real names
static inline VF_HANDLE_TYPE* vfsys_first_handle(void) {
    if (lbl_805A1210 != 0 && lbl_805A1220 != NULL) {
        return lbl_805A1220;
    }
    return NULL;
}

// TODO: clean up, give variables real names
static inline VF_HANDLE_TYPE* vfsys_vol_to_handle(PF_VOLUME* p_vol) {
    VF_HANDLE_TYPE* handle_p;
    VF_HANDLE_TYPE* end;

    if (p_vol != NULL) {
        handle_p = vfsys_first_handle();
        end = handle_p + lbl_805A1210;
        for (; handle_p != end; ++handle_p) {
            if (handle_p->device_p != NULL && handle_p->drive.pf_drv.drive == p_vol->drv_char) {
                return handle_p;
            }
        }
    }
    return NULL;
}

// TODO: clean up, give variables real names
static inline VF_HANDLE_TYPE* vfsys_file_to_handle(PF_FILE* i_file_p) {
    VF_HANDLE_TYPE* handle_p = NULL;

    if (i_file_p != NULL) {
        PF_SFD* p_sfd = i_file_p->p_sfd;
        if (p_sfd != NULL) {
            VF_HANDLE_TYPE* end;
            PF_VOLUME* p_vol = p_sfd->ffd.p_vol;
            if (p_vol != NULL) {
                handle_p = vfsys_first_handle();
                end = handle_p + lbl_805A1210;
                for (; handle_p != end; ++handle_p) {
                    if (handle_p->device_p != NULL && handle_p->drive.pf_drv.drive == p_vol->drv_char) {
                        return handle_p;
                    }
                }
            }
            handle_p = NULL;
        }
    }
    return handle_p;
}

static inline s32 vfsys_select_volume(s32 i_handle_idx) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);

    if (handle_p != NULL) {
        PF_VOLUME* p_vol = VFiPFVOL_GetVolumeFromDrvChar(handle_p->drive.pf_drv.drive);
        if (p_vol != NULL) {
            VFiPFVOL_SetCurrentVolume(p_vol);
            return 0;
        }
        {
            s32 err = VFipf2_errnum();
            if (err == 0) {
                return -1;
            }
            return err;
        }
    }
    return 0xB003;
}

static inline void vfsys_clear_dev_err(VF_HANDLE_TYPE* handle_p) {
    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
}

// TODO: clean up, give variables real names
static inline VF_DRIVE_INFO* dcommon_get_drive_info(PDM_DISK* p_disk) {
    u32 index = VFSysPDMDisk2HandleIdx(p_disk);

    if (index < 26) {
        return &lbl_80563590[index];
    }
    return NULL;
}

// HYPOTHESIS: the original reads the FAT type through an inlined accessor
// (no dCommon_getFatTypeFromDisk is emitted); FAT16 is the default.
static inline u32 dcommon_get_fat_type(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->fat_type;
    }
    return 1;
}

static inline s32 vfsys_get_empty_handle_idx(u32 count) {
    VF_HANDLE_TYPE* handle;
    VF_HANDLE_TYPE* end;
    s32 idx;

    if (count != 0 && lbl_805A1220 != NULL) {
        handle = lbl_805A1220;
    } else {
        handle = NULL;
    }
    end = handle + count;
    for (idx = 0; handle != end; handle++, idx++) {
        if (handle->device_p == NULL) {
            return idx;
        }
    }
    return -1;
}

static inline s32 dhash_wlen(const u16* p) {
    s32 length = 0;
    while (*p != 0) {
        p++;
        length++;
    }
    return length;
}

static inline s32 dhash_key(const u16* name) {
    s32 length = dhash_wlen(name);
    const u16* pos;
    u32 hash;
    u32 shift;
    u32 i;

    if (length < 8) {
        pos = name;
        hash = 0;
        shift = 0;
        for (i = 0; i < (u32)length; i++) {
            if (shift > 7) shift = 0;
            hash += *pos << (shift * 4);
            pos++;
            shift++;
        }
        return hash % 31;
    }
    return -1;
}

static inline VF_HANDLE_TYPE* vfsys_search_to_handle(PF_DTA* info) {
    VF_HANDLE_TYPE* handle_p;
    PF_VOLUME* p_vol = info->p_vol;
    VF_HANDLE_TYPE* end;

    if (p_vol != NULL) {
        handle_p = vfsys_first_handle();
        end = handle_p + lbl_805A1210;
        for (; handle_p != end; ++handle_p) {
            if (handle_p->device_p != NULL && handle_p->drive.pf_drv.drive == p_vol->drv_char) {
                return handle_p;
            }
        }
    }
    return NULL;
}

static inline u32 pfhash_name_length(const s8* name) {
    u32 length = 0;
    while (*name) { name++; length++; }
    return length;
}

static inline s32 dhash_first(const u16* i_Name) {
    int len;
    u32 n;
    u32 hash;
    u32 weight;
    s32 firstHash;
    len = dhash_wlen(i_Name);
    if (len < 8) {
        hash = 0;
        weight = 0;
        for (n = 0; n < (u32)len; n++) {
            if (weight > 7) {
                weight = 0;
            }
            hash += (i_Name[n] << (weight++ * 4));
        }
        firstHash = hash % 31;
    } else {
        firstHash = -1;
    }
    return firstHash;
}

static inline s32 dhash_rehash(s32 firstHash) {
    u32 hashval;
    u32 k;
    for (k = 1; k < 15; k++) {
        hashval = (firstHash + k * k) % 31;
        if (lbl_80563360[hashval].key == 0) {
            return hashval;
        }
    }
    return -1;
}

static inline s32 dhash_new(const u16* i_Name) {
    s32 firstHash;
    s32 newHash;
    firstHash = dhash_first(i_Name);
    if (firstHash != -1) {
        if (lbl_80563360[firstHash].key != 0) {
            return dhash_rehash(firstHash);
        } else {
            return firstHash;
        }
    }
    return -1;
}

static inline int dhash_set_w(const u16* i_Name, u8 i_Arg) {
    s32 newHash;
    newHash = dhash_new(i_Name);
    if (newHash != -1) {
        VFipf_memcpy(&lbl_80563360[newHash], lbl_80563350, 16);
        lbl_80563360[newHash].used = i_Arg;
        return 1;
    }
    return 0;
}

static inline u32 VFSysGetSyncMode(s32 i_handle_idx) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);
    if (handle_p == NULL || handle_p->drive.pf_disk_p == NULL || handle_p->device_p == NULL) {
        return 0;
    }
    return handle_p->device_p->sync_mode;
}

static inline s32 vfsys_set_sync_mode_inl(s32 i_handle_idx, u32 i_mode) {
    VF_HANDLE_TYPE* handle_p;
    VF_HANDLE_DEVICE* device_p;

    handle_p = vfsys_get_handle(i_handle_idx);
    if (handle_p == NULL || handle_p->drive.pf_disk_p == NULL || (device_p = handle_p->device_p) == NULL) {
        return 0xB003;
    }
    if (i_mode <= 1) {
        device_p->sync_mode = i_mode;
        return 0;
    }
    return -1;
}

s32 VFiPFAPI_ParseOpenModeString(const s8* mode_str) {
    s32 mode;
    u32 index;
    if (mode_str == NULL)
        return 10;
    index = 1;
    switch (mode_str[0]) {
    case 'r': mode = 2; break;
    case 'w': mode = 1; break;
    case 'a': mode = 4; break;
    default: return 0;
    }
    if (mode_str[1] == 'b')
        index = 2;
    switch (mode_str[index++]) {
    case 0: return mode;
    case '+': break;
    case 't':
    default: return 0;
    }
    switch (mode_str[index]) {
    case 0: return mode | 8;
    default: return 0;
    }
}

// ---------------------------------------------------------------- pf_apicmn

// TODO: clean up, give variables real names
s32 VFiPFAPI_convertError(s32 err) {
    if (err == 0)
        return 0;
    if (err == -1)
        return -1;
    if (err > 0 && err < 0xA0)
        return lbl_80492730[err];
    if (err == 0x1000)
        return 5;
    return err;
}

s32 VFiPFAPI_convertReturnValue(s32 err) {
    if (err != 0) {
        return -1;
    }
    return 0;
}

void* VFiPFAPI_convertReturnValue2NULL(s32 err, void* p_stream) {
    if (err != 0) {
        return NULL;
    }
    return p_stream;
}

s32 VFiPFAPI_convertReturnValue4unmount(s32 err) {
    if (err == 0) {
        return 0;
    }
    return (err == 1) ? 1 : -1;
}

// ---------------------------------------------------------------- pf_w_* (API wrappers)

// TODO: clean up, give variables real names
int VFipf2_attach(PF_DRV_TBL** drv_tbl) {
    PF_DRV_TBL** p = drv_tbl;
    s32 err;

    if (drv_tbl == NULL || *drv_tbl == NULL) {
        err = 10;
        lbl_8053B248.last_error = err;
    } else {
        for (; *p != NULL; p++) {
            err = VFiPFVOL_attach(*p);
            if (err != 0) {
                return VFiPFAPI_convertReturnValue(err);
            }
        }
    }

    return VFiPFAPI_convertReturnValue(err);
}

s32 VFipf2_chdir(const s8* path) {
    PF_STR str;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = VFiPFDIR_chdir(&str);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue(err);
}

PF_FILE* VFipf2_create(const s8* path) {
    PF_STR str;
    PF_FILE* p_file;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = VFiPFFILE_fopen(&str, 0x19, &p_file);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue2NULL(err, p_file);
}

s32 VFipf2_detach(s8 drv_char) {
    return VFiPFAPI_convertReturnValue(VFiPFVOL_detach(drv_char));
}

int VFipf2_errnum(void) {
    return VFiPFAPI_convertError(VFiPFVOL_errnum());
}

s32 VFipf2_fclose(PF_FILE* p_file) {
    return VFiPFAPI_convertReturnValue(VFiPFFILE_fclose(p_file));
}

s32 VFipf2_finfo(PF_FILE* p_file, PF_INFO* p_info) {
    return VFiPFAPI_convertReturnValue(VFiPFFILE_finfo(p_file, p_info));
}

// TODO: clean up, give variables real names
PF_FILE* VFipf2_fopen(const s8* path, const s8* mode) {
    PF_STR str;
    PF_FILE* p_file;
    s32 open_mode;
    s32 err;

    open_mode = VFiPFAPI_ParseOpenModeString(mode);
    if (open_mode == 0) {
        lbl_8053B248.last_error = 10;
        return NULL;
    }
    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = VFiPFFILE_fopen(&str, open_mode, &p_file);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue2NULL(err, p_file);
}

s32 VFipf2_format(s8 drv_char, const u8* param) {
    return VFiPFAPI_convertReturnValue(fn_803C1F84(drv_char, param));
}

u32 VFipf2_fread(void* p_buf, u32 size, u32 count, PF_FILE* p_file) {
    u32 count_read;

    VFiPFFILE_fread(p_buf, size, count, p_file, &count_read);
    return count_read;
}

s32 VFipf2_fseek(PF_FILE* p_file, s32 offset, s32 origin) {
    return VFiPFAPI_convertReturnValue(VFiPFFILE_fseek(p_file, offset, origin));
}

s32 VFipf2_fsfirst(const s8* path, u32 attr, PF_DTA* p_dta) {
    PF_STR str;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = VFiPFDIR_fsfirst(&str, attr, p_dta);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue(err);
}

s32 VFipf2_fsnext(PF_DTA* p_dta) {
    return VFiPFAPI_convertReturnValue(VFiPFDIR_fsnext(p_dta));
}

s32 fn_803C2CC4(const s8* path, void* p_stat) { // VFipf2_fstat
    PF_STR str;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = fn_803B1D30(&str, p_stat);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue(err);
}

u32 VFipf2_fwrite(void* p_buf, u32 size, u32 count, PF_FILE* p_file) {
    u32 count_written;

    VFiPFFILE_fwrite(p_buf, size, count, p_file, &count_written);
    return count_written;
}

s32 VFipf2_devinf(s8 drv_char, PF_DEV_INF* dev_inf) {
    return VFiPFAPI_convertReturnValue(VFiPFVOL_getdev(drv_char, dev_inf));
}

s32 VFipf2_init_prfile2(u32 config, void* param) {
    s32 err;

    err = VFiPFFATFS_initializeFATFS(config, param);
    if (err == 0) {
        VFiPFSYS_initializeSYS();
    }
    return VFiPFAPI_convertReturnValue(err);
}

s32 VFipf2_mkdir(const s8* path) {
    PF_STR str;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = fn_803B1E20(&str);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue(err);
}

// TODO: clean up, give variables real names
s32 VFipf2_remove(const s8* path) {
    PF_STR str;
    s32 err;

    err = VFiPFSTR_InitStr(&str, path, 1);
    if (err == 0) {
        err = VFiPFFILE_remove(&str);
    } else {
        lbl_8053B248.last_error = err;
    }
    return VFiPFAPI_convertReturnValue(err);
}

s32 VFipf2_unmount(s8 drv_char, u32 mode) {
    return VFiPFAPI_convertReturnValue4unmount(VFiPFVOL_unmount(drv_char, mode));
}

// TODO: clean up, give variables real names
void VFiPF_InitLockFile(void) {
    lbl_805A1200.flock_count = 0;
}

s32 VFiPF_UnLockFile(PF_FILE* p_file) {
    return -1;
}

void VFiPFSYS_initializeSYS(void) {
}

// ---------------------------------------------------------------- pf_system

s32 VFiPFSYS_GetCurrentContextID(s32* context_id) {
    *context_id = 0;
    return 0;
}

void VFiPFSYS_TimeStamp(PF_SYS_DATE* sdate, PF_SYS_TIME* stime) {
    sdate->sys_year = 2000;
    sdate->sys_month = 4;
    sdate->sys_day = 1;
    stime->sys_hour = 0;
    stime->sys_min = 0;
    stime->sys_sec = 0;
    stime->sys_ms = 1;
    dTM_GetNowTime(sdate, stime);
    stime->sys_ms = 1;
}

// ---------------------------------------------------------------- d_vf

// TODO: clean up, give variables real names
s32 VFIsAvailable(void) {
    return lbl_805A1208 != 0;
}

void VFInitEx(void* i_heap_start_address_p, u32 i_size) {
    if (lbl_805A120C == 0) {
        OSInitMutex(&lbl_80563200);
        lbl_805A120C = 1;
    }
    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    if (lbl_805A1208 == 0) {
        lbl_805A1208 = 1;
        VFSysInit(i_heap_start_address_p, i_size);
        VFipdm_init_diskmanager(0, 0);
        VFipf2_init_prfile2(0, 0);
        dHash_InitHashTable();
        VFSysSetTimeStampCallback(NULL);
    }
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
}

void VFFinalize(void) {
    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    if (lbl_805A1208 != 0) {
        VFSysFinalize();
        lbl_805A1208 = 0;
    }
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
}

s32 VFCreateSystemFileNANDFlash(const s8* i_path, u32 i_size) {
    s32 err;
    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysCreatePrfFileNANDFlash(i_path, i_size);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

s32 VF_activate_drive_common(s32 i_handle_idx, const s8* i_sys_file_name_p, void* i_memory_p) {
    s32 err;
    VF_HANDLE_DRIVE* p_drive;
    PF_DRV_TBL* drv_tbl[2];

    err = VFSysCheckExistPrfFile(i_handle_idx, i_sys_file_name_p, i_memory_p);
    if (err != 0) {
        VFSysSetLastError(err);
        return err;
    }

    err = VFSysMountDrv(i_handle_idx, i_sys_file_name_p, i_memory_p);
    if (err != 0) {
        VFSysSetLastError(err);
        return err;
    }

    p_drive = VFSysGetDriveP(i_handle_idx);
    if (p_drive == NULL) {
        VFSysSetLastError(0xB002);
        return 0xB002;
    }

    drv_tbl[0] = &p_drive->pf_drv;
    drv_tbl[1] = NULL;
    if (VFipf2_attach(drv_tbl) != 0) {
        err = VFipf2_errnum();
        VFSysSetLastError(err);
        VFipdm_close_partition(p_drive->pf_part_p);
        return err;
    }

    return 0;
}

s32 VFMountDriveNANDFlash(const s8* i_drive, const s8* i_sys_file_name_p) {
    s32 handle_idx;
    s32 err;
    s32 result;
    s32 arg;

    err = 0xB004;
    handle_idx = -1;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    if (dHash_GetArg(i_drive) == -1) {
        result = VFSysSetDeviceNANDFlash(&handle_idx, NULL, 0);
        err = result;
        if (result == 0) {
            dHash_SetArg(i_drive, (u8)handle_idx);
        }
    }

    VFSysSetLastError(err);

    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }

    if (err == 0 || err == 0xB004) {
        if (lbl_805A120C != 0) {
            OSLockMutex(&lbl_80563200);
        }

        arg = dHash_GetArg(i_drive);
        fn_803C68D8(arg);
        err = VF_activate_drive_common(arg, i_sys_file_name_p, NULL);

        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }

        if (err != 0 && err != 0xB005) {
            if (lbl_805A120C != 0) {
                OSLockMutex(&lbl_80563200);
            }

            if (VFSysUnsetDevice(dHash_GetArg(i_drive)) == 0) {
                dHash_DeleteData(i_drive);
            }

            if (lbl_805A120C != 0) {
                OSUnlockMutex(&lbl_80563200);
            }
        }
    }

    return err;
}

s32 VFMountDriveNANDFlashEx(const s8* i_drive, const s8* i_sys_file_name_p) {
    s32 handle_idx;
    s32 err;
    s32 result;
    s32 arg;

    err = 0xB004;
    handle_idx = -1;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    if (dHash_GetArg(i_drive) == -1) {
        result = VFSysSetDeviceNANDFlash(&handle_idx, NULL, 0);
        err = result;
        if (result == 0) {
            dHash_SetArg(i_drive, (u8)handle_idx);
        }
    }

    VFSysSetLastError(err);

    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }

    if (err == 0 || err == 0xB004) {
        if (lbl_805A120C != 0) {
            OSLockMutex(&lbl_80563200);
        }

        arg = dHash_GetArg(i_drive);
        VFSysSetNandFuncEx(arg);
        err = VF_activate_drive_common(arg, i_sys_file_name_p, NULL);

        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }

        if (err != 0 && err != 0xB005) {
            if (lbl_805A120C != 0) {
                OSLockMutex(&lbl_80563200);
            }

            if (VFSysUnsetDevice(dHash_GetArg(i_drive)) == 0) {
                dHash_DeleteData(i_drive);
            }

            if (lbl_805A120C != 0) {
                OSUnlockMutex(&lbl_80563200);
            }
        }
    }

    return err;
}

s32 VFUnmountDrive(const s8* i_drive) {
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysUnmountDrv(dHash_GetArg(i_drive), 0);
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    if (err == 0) {
        if (lbl_805A120C != 0) {
            OSLockMutex(&lbl_80563200);
        }
        err = VFSysUnsetDevice(dHash_GetArg(i_drive));
        if (err == 0) {
            dHash_DeleteData(i_drive);
        }
        VFSysSetLastError(err);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
    }
    return err;
}

s8* VF_path2handleidx(s32* o_handle_idx_p, const s8* i_path_p) {
    s8 name[8];
    const s8* src = i_path_p;
    s32 len = 0;
    s8* result = (s8*)i_path_p;

    *o_handle_idx_p = -1;
    VFipf_memset(name, 0, 8);
    for (; *src != 0; src++, len++) {
        if (*src == '\\' || *src == '/') {
            break;
        }
        if (*src == ':') {
            *o_handle_idx_p = dHash_GetArg(name);
            if (*o_handle_idx_p == -1 || len > 7) {
                result = NULL;
            } else {
                result = (s8*)(src + 1);
            }
            break;
        }
        if (len < 7) {
            name[len] = *src;
        }
    }
    return result;
}

s32 VFCreateFile(const s8* i_path_p) {
    s32 handle_idx = -1;
    s8* path;
    s32 result;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path_p);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return 0;
    }

    if (handle_idx != -1) {
        result = (s32)VFSysCreateFile(handle_idx, path);
    } else {
        result = (s32)VFSysCreateFile_current(path);
    }

    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return result;
}

struct PF_FILE* VFOpenFile(const s8* i_path_p, const s8* i_mode, u32 i_attr) {
    s32 handle_idx = -1;
    s8* path;
    struct PF_FILE* file;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path_p);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return NULL;
    }

    if (handle_idx != -1) {
        file = VFSysOpenFile(handle_idx, path, i_mode);
    } else {
        file = VFSysOpenFile_current(path, i_mode);
    }

    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return file;
}

s32 VFCloseFile(void* i_file_p) {
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysCloseFile(i_file_p);
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFSeekFile(void* i_file_p, s32 i_offset, s32 i_origin) {
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysSeekFile(i_file_p, i_offset, i_origin);
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFReadFile(void* i_file_p, void* o_buf_p, u32 i_size, u32* o_read_size_p) {
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysReadFile(o_read_size_p, o_buf_p, i_size, i_file_p);
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFWriteFile(void* i_file_p, void* i_buf_p, u32 i_size) {
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    err = VFSysWriteFile(i_buf_p, i_size, i_file_p);
    VFSysSetLastError(err);

    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }

    return err;
}

s32 VFDeleteFile(const s8* i_path_p) {
    s32 handle_idx = -1;
    s8* path;
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path_p);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return 0xB003;
    }

    if (handle_idx != -1) {
        err = VFSysDeleteFile(handle_idx, path);
    } else {
        err = VFSysDeleteFile_current(path);
    }

    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

s32 VFCreateDir(const s8* i_path) {
    s32 handle_idx = -1;
    s8* path;
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return 0xB003;
    }

    if (handle_idx != -1) {
        err = VFSysCreateDir(handle_idx, path);
    } else {
        err = VFSysCreateDir_current(path);
    }

    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

s32 VFChangeDir(const s8* i_path) {
    s32 handle_idx = -1;
    s8* path;
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return 0xB003;
    }

    if (handle_idx != -1) {
        err = VFSysChangeDir(handle_idx, path);
    } else {
        err = VFSysChangeDir_current(path);
    }

    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

s32 VFGetFileSizeByFd(void* i_file_p) {
    s32 size = -1;
    s32 err = VFSysGetFileSizeByFd(&size, i_file_p);
    if (err != 0) {
        VFSysSetLastError(err);
    }
    return size;
}

s32 fn_803C3CF8(const s8* i_path_p) {
    s32 handle_idx = -1;
    // HYPOTHESIS: the file state block is 0x20 bytes with the size first.
    struct { s32 size; u8 rest[0x18]; } st;
    s8* path;
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path_p);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        err = 0xB003;
    } else {
        if (handle_idx != -1) {
            err = fn_803C62DC(&st, handle_idx, path);
        } else {
            err = fn_803C61FC(&st, path);
        }
        VFSysSetLastError(err);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
    }
    if (err == 0) {
        return st.size;
    }
    return -1;
}

s32 VFFileSearchFirst(void* unk0, const s8* i_path_p, u32 unk2) {
    s32 handle_idx = -1;
    s8* path;
    s32 err;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }

    path = VF_path2handleidx(&handle_idx, i_path_p);
    if (path == NULL) {
        VFSysSetLastError(0xB003);
        if (lbl_805A120C != 0) {
            OSUnlockMutex(&lbl_80563200);
        }
        return 0xB003;
    }

    if (handle_idx != -1) {
        err = fn_803C64EC(unk0, handle_idx, path, unk2);
    } else {
        err = fn_803C63FC(unk0, path, unk2);
    }

    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }

    return err;
}

s32 VFFileSearchNext(void* info) {
    s32 err;
    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysFileSearchNext(info);
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

s32 VFGetLastError(void) {
    return VFSysGetLastError();
}

// TODO: clean up, give variables real names
s32 VFGetLastDeviceError(const s8* i_drive) {
    s32 err;
    s32 handle_idx;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    if (i_drive != NULL) {
        handle_idx = dHash_GetArg(i_drive);
        err = VFSysGetLastDeviceError(handle_idx);
    } else {
        err = VFSysGetLastDeviceError_current();
    }
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFGetDriveFreeSize(const s8* i_drive)
{
    s32 size;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    if (i_drive != NULL) {
        size = VFSysGetDriveFreeSize(dHash_GetArg(i_drive));
    } else {
        VFSysSetLastError(-1);
        size = -1;
    }
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return size;
}

s32 VFFormatDrive(const s8* i_drive) {
    s32 err;
    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    err = VFSysFormatDrive(dHash_GetArg(i_drive));
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFSetSyncMode(const s8* i_drive, u32 i_mode) {
    s32 err;
    s32 handle_idx;

    if (lbl_805A120C != 0) {
        OSLockMutex(&lbl_80563200);
    }
    if (i_drive != NULL) {
        handle_idx = dHash_GetArg(i_drive);
        err = VFSysSetSyncMode(handle_idx, i_mode);
    } else {
        err = -1;
    }
    VFSysSetLastError(err);
    if (lbl_805A120C != 0) {
        OSUnlockMutex(&lbl_80563200);
    }
    return err;
}

// ---------------------------------------------------------------- d_vf_sys

// TODO: clean up, give variables real names
void VFSysSetLastError(s32 i_err) {
    if (i_err != 0) {
        lbl_805A1214 = i_err;
    }
}

void VFSys_create_cache(VF_HANDLE_TYPE* i_handle_p, u32 i_pages, struct MEMiHeapHead* i_heap_handle) {
    VF_HANDLE_CACHE* cache;
    u32 page_size;
    u32 buffer_size;
    u32 total_pages;

    if (i_handle_p == NULL) return;
    cache = &i_handle_p->drive.cache;
    total_pages = i_pages * 2;
    if (cache->pf_cache_page_p == NULL && cache->pf_cache_buf_p == NULL) {
        buffer_size = total_pages * 512;
        page_size = total_pages * sizeof(PF_CACHE_PAGE);
        cache->pf_cache_page_p = i_heap_handle == NULL ? NULL : MEMAllocFromExpHeapEx(i_heap_handle, page_size, 4);
        cache->pf_cache_buf_p = i_heap_handle == NULL ? NULL : MEMAllocFromExpHeapEx(i_heap_handle, buffer_size, 4);
        if (cache->pf_cache_page_p != NULL && cache->pf_cache_buf_p != NULL) {
            VFipf_memset(cache->pf_cache_page_p, 0, page_size);
            VFipf_memset(cache->pf_cache_buf_p, 0, buffer_size);
            cache->heap_handle = i_heap_handle;
            cache->cache_pages = i_pages;
        } else if (cache != NULL) {
            if (cache->pf_cache_page_p != NULL && cache->heap_handle != NULL) {
                MEMFreeToExpHeap(cache->heap_handle, cache->pf_cache_page_p);
            }
            if (cache->pf_cache_buf_p != NULL && cache->heap_handle != NULL) {
                MEMFreeToExpHeap(cache->heap_handle, cache->pf_cache_buf_p);
            }
            if (cache != NULL) {
                cache->heap_handle = NULL;
                cache->cache_pages = 0;
                cache->pf_cache_page_p = NULL;
                cache->pf_cache_buf_p = NULL;
            }
        }
    }
}

// TODO: clean up, give variables real names
VF_HANDLE_TYPE* VFSysGetHandleP(s32 i_idx) {
    if (i_idx < lbl_805A1210 && lbl_805A1220 != NULL) {
        return &lbl_805A1220[i_idx];
    }
    return NULL;
}

s32 VFSysHandleP2Idx(VF_HANDLE_TYPE* i_handle_p) {
    VF_HANDLE_TYPE* handle;
    VF_HANDLE_TYPE* end;
    s32 index;
    u32 count;

    if (i_handle_p != NULL) {
        count = lbl_805A1210;
        if (count != 0 && lbl_805A1220 != NULL) {
            handle = lbl_805A1220;
        } else {
            handle = NULL;
        }
        end = handle + count;
        index = 0;
        for (; handle != end; handle++, index++) {
            if (i_handle_p == handle) {
                return index;
            }
        }
    }
    return -1;
}

VF_HANDLE_TYPE* VFSysVol2HandleP(PF_VOLUME* i_vol_p) {
    VF_HANDLE_TYPE* handle;
    VF_HANDLE_TYPE* end;
    u32 count;

    if (i_vol_p != NULL) {
        count = lbl_805A1210;
        if (count != 0 && lbl_805A1220 != NULL) {
            handle = lbl_805A1220;
        } else {
            handle = NULL;
        }
        end = handle + count;
        for (; handle != end; handle++) {
            if (handle->device_p != NULL && handle->drive.pf_drv.drive == i_vol_p->drv_char) {
                return handle;
            }
        }
    }
    return NULL;
}

int VFSysPDMDisk2HandleIdx(const PDM_DISK* i_disk_p) {
    s32 index;
    VF_HANDLE_TYPE* handle;
    u32 count;
    u32 i;

    index = -1;
    if (i_disk_p != NULL) {
        count = lbl_805A1210;
        if (count != 0 && lbl_805A1220 != NULL) {
            handle = lbl_805A1220;
        } else {
            handle = NULL;
        }
        for (i = 0; i < count; handle++, i++) {
            if (i_disk_p == handle->drive.pf_disk_p) {
                index = i;
                break;
            }
        }
    }
    return index;
}

VF_HANDLE_DRIVE* VFSysGetDriveP(s32 i_idx) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_idx);

    if (handle_p != NULL) {
        return &handle_p->drive;
    }
    return NULL;
}

VF_HANDLE_DRIVE* VFSysPDMDisk2DriveP(PDM_DISK* disk_p) {
    VF_HANDLE_TYPE* handle_p;

    if (disk_p != NULL) {
        handle_p = vfsys_get_handle(dCommon_getHandleIdxFromDisk(disk_p));
        if (handle_p != NULL) {
            return &handle_p->drive;
        }
        return NULL;
    }
    return NULL;
}

void VFSysInit(void* i_heap_start_address_p, u32 i_size) {
    VF_HANDLE_TYPE* end;
    VF_HANDLE_TYPE* handle;
    void** work;
    u32 count;
    u32 i;
    u32 capacity = i_size >> 14;

    // HYPOTHESIS: these VF globals contain the default heap and work-array state.
    if (i_heap_start_address_p != NULL && i_size != 0 && *(struct MEMiHeapHead**)lbl_805A1218 == NULL) {
        *(struct MEMiHeapHead**)lbl_805A1218 = MEMCreateExpHeapEx(i_heap_start_address_p, i_size, 0);
    }
    {
        u32 limit = 26;
        if (capacity <= 26) limit = capacity;
        lbl_805A1210 = limit;
    }
    if (lbl_805A1220 == NULL) {
        lbl_805A1220 = *(struct MEMiHeapHead**)lbl_805A1218 == NULL ? NULL :
            MEMAllocFromExpHeapEx(*(struct MEMiHeapHead**)lbl_805A1218, lbl_805A1210 * sizeof(VF_HANDLE_TYPE), 32);
    }
    {
        u32 num_handles = lbl_805A1210;
        if (num_handles != 0 && lbl_805A1220 != NULL) handle = lbl_805A1220;
        else handle = NULL;
        end = handle + num_handles;
        for (; handle != end; handle++) {
            VFipf_memset(handle, 0, sizeof(*handle));
            if (&handle->drive.cache != NULL) {
                handle->drive.cache.heap_handle = NULL;
                handle->drive.cache.cache_pages = 0;
                handle->drive.cache.pf_cache_page_p = NULL;
                handle->drive.cache.pf_cache_buf_p = NULL;
            }
        }
    }
    count = lbl_805A1210;
    if (*(u32*)lbl_805A121C == 0) {
        work = (void**)lbl_80563218;
        for (i = 0; i < count; i++, work++) {
            *work = *(struct MEMiHeapHead**)lbl_805A1218 == NULL ? NULL :
                MEMAllocFromExpHeapEx(*(struct MEMiHeapHead**)lbl_805A1218, 0xA0, 32);
        }
        *(u32*)lbl_805A121C = 1;
    }
    dCommon_initDriveInfo();
    lbl_805A1214 = 0;
    lbl_805A122C = 2;
    lbl_805A1228 = 8;
    VFi_InitSDWrok();
}

void VFSysFinalize(void) {
    u32 i;
    u32 count;
    void** work;
    struct MEMiHeapHead* heap;
    VF_HANDLE_CACHE* cache;
    VF_HANDLE_TYPE* end;
    VF_HANDLE_TYPE* handle;

    if (lbl_805A1220 != NULL) {
        u32 num_handles = lbl_805A1210;
        if (num_handles != 0 && lbl_805A1220 != NULL) handle = lbl_805A1220;
        else handle = NULL;
        if (handle != NULL) {
            end = handle + num_handles;
            for (; handle != end; handle++) {
                if (handle != NULL) {
                    cache = &handle->drive.cache;
                    heap = cache->heap_handle;
                    if (cache != NULL) {
                        if (cache->pf_cache_page_p != NULL && heap != NULL) MEMFreeToExpHeap(heap, cache->pf_cache_page_p);
                        if (cache->pf_cache_buf_p != NULL && cache->heap_handle != NULL) MEMFreeToExpHeap(cache->heap_handle, cache->pf_cache_buf_p);
                        if (cache != NULL) {
                            cache->heap_handle = NULL;
                            cache->cache_pages = 0;
                            cache->pf_cache_page_p = NULL;
                            cache->pf_cache_buf_p = NULL;
                        }
                    }
                    if (heap != *(struct MEMiHeapHead**)lbl_805A1218 && heap != NULL) MEMDestroyExpHeap(heap);
                }
            }
        }
        {
            void* handles = lbl_805A1220;
            if (*(struct MEMiHeapHead**)lbl_805A1218 != NULL) MEMFreeToExpHeap(*(struct MEMiHeapHead**)lbl_805A1218, handles);
        }
        lbl_805A1220 = NULL;
    }
    count = lbl_805A1210;
    if (*(u32*)lbl_805A121C != 0) {
        work = (void**)lbl_80563218;
        for (i = 0; i < count; i++, work++) {
            if (*work != NULL) {
                if (*(struct MEMiHeapHead**)lbl_805A1218 != NULL) MEMFreeToExpHeap(*(struct MEMiHeapHead**)lbl_805A1218, *work);
                *work = NULL;
            }
        }
        *(u32*)lbl_805A121C = 0;
    }
    if (*(struct MEMiHeapHead**)lbl_805A1218 != NULL) {
        MEMDestroyExpHeap(*(struct MEMiHeapHead**)lbl_805A1218);
        *(struct MEMiHeapHead**)lbl_805A1218 = NULL;
    }
    lbl_805A1210 = 0;
}

s32 VFSysSetDeviceNANDFlash(s32* o_handle_idx, void* i_heap_p, u32 i_size) {
    struct MEMiHeapHead* heap;
    u32 count;
    VF_HANDLE_TYPE* handle_p;
    u32 pages;
    VF_HANDLE_DEVICE* device_p;
    s32 idx;
    PDM_INIT_DISK* init_disk_p;

    count = lbl_805A1210;
    idx = vfsys_get_empty_handle_idx(count);
    if (idx < count && lbl_805A1220 != NULL) {
        handle_p = &lbl_805A1220[idx];
    } else {
        handle_p = NULL;
    }
    *o_handle_idx = -1;
    if (handle_p == NULL) {
        return 0xB002;
    }
    init_disk_p = &((PDM_INIT_DISK*)lbl_80563280)[idx];
    VFipf_memcpy(init_disk_p, &lbl_8059FE90, sizeof(PDM_INIT_DISK));
    init_disk_p->ui_ext = idx;
    if (VFipdm_open_disk(init_disk_p, &handle_p->drive.pf_disk_p) == 0) {
        device_p = ((VF_HANDLE_DEVICE**)lbl_80563218)[idx];
        VFipf_memset(device_p, 0, sizeof(VF_HANDLE_DEVICE));
        device_p->status = 0;
        device_p->sync_mode = 0;
        device_p->type = 0;
        handle_p->device_p = device_p;
        *o_handle_idx = idx;
        vfsys_clear_dev_err(handle_p);
        if (handle_p != NULL) {
            heap = *(struct MEMiHeapHead**)lbl_805A1218;
            pages = 8;
            if (i_heap_p != NULL && i_size > 0x2800) {
                struct MEMiHeapHead* h = MEMCreateExpHeapEx(i_heap_p, i_size, 0);
                if (h != NULL) {
                    heap = h;
                    pages = i_size / 0x500;
                }
            }
            VFSys_create_cache(handle_p, pages, heap);
        }
        return 0;
    }
    VFipf_memset(handle_p, 0, sizeof(VF_HANDLE_TYPE));
    if (&handle_p->drive.cache != NULL) {
        handle_p->drive.cache.heap_handle = NULL;
        handle_p->drive.cache.cache_pages = 0;
        handle_p->drive.cache.pf_cache_page_p = NULL;
        handle_p->drive.cache.pf_cache_buf_p = NULL;
    }
    return VFipf2_errnum();
}

s32 VFSysUnsetDevice(s32 i_handle_idx) {
    VF_HANDLE_TYPE* handle = vfsys_get_handle(i_handle_idx);
    VF_HANDLE_CACHE* cache;
    struct MEMiHeapHead* heap;

    if (handle == NULL || handle->drive.pf_disk_p == NULL) return 0xB003;
    if (handle != NULL && handle->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle->drive.pf_disk_p, 0);
    }
    if (VFipdm_close_disk(handle->drive.pf_disk_p) != 0) return VFipf2_errnum();
    if (handle != NULL) {
        cache = &handle->drive.cache;
        heap = cache->heap_handle;
        if (cache != NULL) {
            if (cache->pf_cache_page_p != NULL && heap != NULL) MEMFreeToExpHeap(heap, cache->pf_cache_page_p);
            if (cache->pf_cache_buf_p != NULL && cache->heap_handle != NULL) MEMFreeToExpHeap(cache->heap_handle, cache->pf_cache_buf_p);
            if (cache != NULL) {
                cache->heap_handle = NULL;
                cache->cache_pages = 0;
                cache->pf_cache_page_p = NULL;
                cache->pf_cache_buf_p = NULL;
            }
        }
        // HYPOTHESIS: this global holds the default VF cache heap.
        if (heap != *(struct MEMiHeapHead**)lbl_805A1218 && heap != NULL) MEMDestroyExpHeap(heap);
    }
    VFipf_memset(handle, 0, sizeof(*handle));
    if (&handle->drive.cache != NULL) {
        handle->drive.cache.heap_handle = NULL;
        handle->drive.cache.cache_pages = 0;
        handle->drive.cache.pf_cache_page_p = NULL;
        handle->drive.cache.pf_cache_buf_p = NULL;
    }
    return 0;
}

s32 VFSysCheckExistPrfFile_nandflash_sub(const s8* i_prf_file_name_p, u32 i_handle_idx) {
    s32 i;
    s8* dst;
    const s8* src = i_prf_file_name_p;
    NANDFileInfo info;
    s8 path[255];
    u8 buf[32] __attribute__((aligned(32)));
    u32 length;
    s32 length_err;
    s32 err = 0xB001;

    dst = path;
    VFipf_memset(dst, 0, 255);
    i = 0;
    while (i < 255 && *src != 0) {
        if (*src == 0x5C) *dst = '/';
        else *dst = *src;
        src++;
        dst++;
        i++;
    }
    if (VFi_NandOpenSp((const char*)path, &info, 1, i_handle_idx) == 0) {
        length = 0;
        length_err = VFi_NandGetLength(&info, &length);
        if (VFi_NandRead(&info, buf, 32) >= 0 && length_err >= 0 && dCommon_IsPrfFile(buf) &&
            length == ((buf[8] << 24) | (buf[9] << 16) | (buf[10] << 8) | buf[11])) {
            err = 0;
        } else err = 0xB006;
        VFi_NandClose(&info);
    }
    return err;
}

s32 VFSysCheckExistPrfFile_nandflash(VF_HANDLE_DEVICE* i_device_p, const s8* i_prf_file_name_p, void* i_memory_p, u32 i_handle_idx) {
    return VFSysCheckExistPrfFile_nandflash_sub(i_prf_file_name_p, i_handle_idx);
}

s32 VFSysCheckExistPrfFile_ram(VF_HANDLE_DEVICE* i_device_p, const s8* i_prf_file_name_p, void* i_memory_p, u32 i_handle_idx) {
    return dCommon_IsPrfFile(i_memory_p) ? 0 : 0xB006;
}

s32 VFSysCheckExistPrfFile_dvd(struct VF_HANDLE_DEVICE* i_device_p, const s8* i_prf_file_name_p, void* i_memory_p, u32 i_handle_idx) {
    s32 i;
    const s8* src = i_prf_file_name_p;
    s8* dst;
    s8 path[255];
    DVDFileInfo info;
    u8 buf[0x20] __attribute__((aligned(32)));
    u32 length;
    s32 err = 0xB001;

    dst = path;
    VFipf_memset(dst, 0, 255);
    i = 0;
    while (i < 255 && *src != 0) {
        if (*src == '/') {
            *dst = 0x5C;
        } else {
            *dst = *src;
        }
        src++;
        dst++;
        i++;
    }
    if (DVDOpen((const char*)path, &info)) {
        s32 read = DVDReadPrio(&info, buf, 0x20, 0, 2);
        length = info.size;
        if (read && dCommon_IsPrfFile(buf) && length == ((buf[8] << 24) | (buf[9] << 16) | (buf[10] << 8) | buf[11])) {
            err = 0;
        } else {
            err = 0xB006;
        }
        DVDClose(&info);
    }
    return err;
}

// TODO: clean up, give variables real names
s32 VFSysCheckExistPrfFile(s32 i_handle_idx, const s8* i_prf_file_name_p, void* i_memory_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);
    VF_HANDLE_DEVICE* device_p;
    u32 type;

    if (handle_p == NULL || (device_p = handle_p->device_p) == NULL) {
        return 0xB003;
    }

    type = device_p->type;
    if (type < 4) {
        VFSysCheckExistPrfFileFunc func = lbl_804927D0[type];
        if (func != NULL) {
            return func(device_p, i_prf_file_name_p, i_memory_p, i_handle_idx);
        }
        return 0;
    }

    return -1;
}

s32 VFSysCreatePrfFileNANDFlash(const s8* i_path, u32 i_size) {
    s8 path[256];
    VFSysCopyPathSlash(path, i_path, '\\', '/');
    if (VFSysCheckExistPrfFile_nandflash_sub(path, -10) == 0xB001)
        return NAND_CreatePrfFile(i_size, path, 256);
    return 0;
}

s32 VFSysMountDrv(s32 i_handle_idx, const s8* i_prf_file_name_p, void* i_memory_p) {
    VF_HANDLE_TYPE* handle_p;

    handle_p = vfsys_get_handle(i_handle_idx);
    if (handle_p == NULL || handle_p->device_p == NULL) {
        return 0xB003;
    }
    if (handle_p->drive.pf_disk_p == NULL) {
        return 0xB003;
    }
    if (handle_p->drive.pf_drv.cache != NULL) {
        return 0xB005;
    }
    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }

    handle_p->drive.pf_cache_set.pages = handle_p->drive.cache.pf_cache_page_p;
    handle_p->drive.pf_cache_set.buffers = handle_p->drive.cache.pf_cache_buf_p;
    handle_p->drive.pf_cache_set.num_fat_pages = handle_p->drive.cache.cache_pages;
    handle_p->drive.pf_cache_set.num_data_pages = handle_p->drive.cache.cache_pages;
    handle_p->drive.pf_cache_set.num_fat_buf_size = 1;

    if (VFipdm_open_partition(handle_p->drive.pf_disk_p, 0, &handle_p->drive.pf_part_p) == 0) {
        handle_p->drive.pf_drv.p_part = handle_p->drive.pf_part_p;
        handle_p->drive.pf_drv.cache = &handle_p->drive.pf_cache_set;

        switch (handle_p->device_p->type) {
        case 1:
            handle_p->drive.file_p = i_memory_p;
            break;
        case 0:
            handle_p->drive.file_p = ((VFDeviceWork**)lbl_80563218)[i_handle_idx]->file_info;
            VFSysCopyPathSlash((s8*)handle_p->drive.pf_filename, i_prf_file_name_p, '\\', '/');
            break;
        case 2:
            handle_p->drive.file_p = ((VFDeviceWork**)lbl_80563218)[i_handle_idx]->file_info;
            VFSysCopyPathSlash((s8*)handle_p->drive.pf_filename, i_prf_file_name_p, '/', '\\');
            break;
        case 3:
            break;
        default:
            VFSysCopyPathSlash((s8*)handle_p->drive.pf_filename, i_prf_file_name_p, '/', '\\');
            break;
        }

        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
        dCommon_setFileSizeToDisk(handle_p->drive.pf_disk_p, 0x19000);
        return 0;
    }
    return VFipf2_errnum();
}

// TODO: clean up, give variables real names
s32 VFSysUnmountDrv(s32 i_handle_idx, u32 i_mode) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);
    s32 err;

    if (handle_p == NULL || handle_p->device_p == NULL) {
        return 0xB003;
    }
    if (handle_p->drive.pf_disk_p == NULL) {
        return 0xB003;
    }
    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    err = VFipf2_unmount(handle_p->drive.pf_drv.drive, i_mode);
    if ((i_mode == 0 && err != 0) || (i_mode == 1 && err != 0 && err != 1)) {
        return VFipf2_errnum();
    }
    if (VFipf2_detach(handle_p->drive.pf_drv.drive) != 0) {
        return VFipf2_errnum();
    }
    if (VFipdm_close_partition(handle_p->drive.pf_part_p) == 0) {
        dCommon_setFileSizeToDisk(handle_p->drive.pf_disk_p, 0);
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
        handle_p->drive.pf_drv.p_part = NULL;
        handle_p->drive.pf_drv.cache = NULL;
        handle_p->drive.file_p = NULL;
        VFipf_memset(handle_p->drive.pf_filename, 0, 0xFF);
        return 0;
    }
    return VFipf2_errnum();
}

// HYPOTHESIS: VFSysCreateFile_current; the original also passes a zero second argument to VFipf2_create.
PF_FILE* VFSysCreateFile_current(const s8* i_path_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());
    PF_FILE* file_p;
    s32 err;

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    file_p = ((PF_FILE * (*)(const s8*, int)) VFipf2_create)(i_path_p, 0);
    if (file_p == NULL) {
        err = VFipf2_errnum();
        if (err != 0) {
            lbl_805A1214 = err;
        }
    }
    return file_p;
}

// HYPOTHESIS: VFSysCreateFile; the original also passes a zero second argument to VFipf2_create.
PF_FILE* VFSysCreateFile(s32 i_handle_idx, const s8* i_path_p) {
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;
    PF_FILE* file_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        file_p = ((PF_FILE * (*)(const s8*, int)) VFipf2_create)(i_path_p, 0);
        if (file_p == NULL) {
            err = VFipf2_errnum();
            if (err != 0) {
                lbl_805A1214 = err;
            }
        }
        return file_p;
    }
    if (err != 0) {
        lbl_805A1214 = err;
    }
    return NULL;
}

PF_FILE* VFSysOpenFile_current(const s8* i_path_p, const s8* i_mode) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());
    PF_FILE* file_p;
    s32 err;

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    file_p = VFipf2_fopen(i_path_p, i_mode);
    if (file_p == NULL) {
        err = VFipf2_errnum();
        if (err != 0) {
            lbl_805A1214 = err;
        }
    }
    return file_p;
}

PF_FILE* VFSysOpenFile(s32 i_handle_idx, const s8* i_path_p, const s8* i_mode) {
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;
    PF_FILE* file_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        file_p = VFipf2_fopen(i_path_p, i_mode);
        if (file_p == NULL) {
            err = VFipf2_errnum();
            if (err != 0) {
                lbl_805A1214 = err;
            }
        }
        return file_p;
    }
    if (err != 0) {
        lbl_805A1214 = err;
    }
    return NULL;
}

s32 VFSysCloseFile(PF_FILE* i_file_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_file_to_handle(i_file_p);

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_fclose(i_file_p) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysSeekFile(PF_FILE* i_file_p, s32 i_offset, s32 i_origin) {
    VF_HANDLE_TYPE* handle_p = vfsys_file_to_handle(i_file_p);

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_fseek(i_file_p, i_offset, i_origin) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysReadFile(u32* o_read_size_p, void* o_buf_p, u32 i_size, PF_FILE* i_file_p) {
    PF_INFO info;
    u32 remain;
    VF_HANDLE_TYPE* handle_p;
    s32 err;

    if (o_read_size_p != NULL) {
        *o_read_size_p = 0;
    }
    if (VFipf2_finfo(i_file_p, &info) == 0) {
        remain = info.file_size - i_file_p->cursor.position;
        if (i_size > remain) {
            VFipf_memset(o_buf_p, 0, i_size);
            i_size = remain;
        }
        handle_p = vfsys_file_to_handle(i_file_p);
        if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
            dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
        }
        if (i_size != 0) {
            if (VFipf2_fread(o_buf_p, i_size, 1, i_file_p) == 1) {
                if (o_read_size_p != NULL) {
                    *o_read_size_p = i_size;
                }
                err = 0;
            } else {
                err = VFipf2_errnum();
            }
        } else {
            err = 0;
        }
    } else {
        err = VFipf2_errnum();
    }
    return err;
}

s32 VFSysWriteFile(void* i_buf_p, u32 i_size, PF_FILE* i_file_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_file_to_handle(i_file_p);

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_fwrite(i_buf_p, i_size, 1, i_file_p) == 1) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysDeleteFile_current(const s8* i_path_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_remove(i_path_p) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysDeleteFile(s32 i_handle_idx, const s8* i_path_p) {
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        if (VFipf2_remove(i_path_p) == 0) {
            return 0;
        }
        return VFipf2_errnum();
    }
    return err;
}

s32 VFSysCreateDir_current(const s8* i_path_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_mkdir(i_path_p) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysCreateDir(s32 i_handle_idx, const s8* i_path_p) {
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        if (VFipf2_mkdir(i_path_p) == 0) {
            return 0;
        }
        return VFipf2_errnum();
    }
    return err;
}

s32 VFSysChangeDir_current(const s8* i_path_p) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_chdir(i_path_p) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 VFSysChangeDir(s32 i_handle_idx, const s8* i_path_p) {
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        if (VFipf2_chdir(i_path_p) == 0) {
            return 0;
        }
        return VFipf2_errnum();
    }
    return err;
}

s32 VFSysGetFileSizeByFd(s32* o_size_p, PF_FILE* i_file_p) {
    PF_INFO info;
    *o_size_p = -1;
    if (i_file_p != NULL) {
        if (VFipf2_finfo(i_file_p, &info) == 0) {
            *o_size_p = info.file_size;
            return 0;
        }
        return VFipf2_errnum();
    }
    return -1;
}

s32 fn_803C61FC(void* o_stat_p, const s8* i_path_p) { // VFSysGetFileState_current
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (fn_803C2CC4(i_path_p, o_stat_p) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 fn_803C62DC(void* o_stat_p, s32 i_handle_idx, const s8* i_path_p) { // VFSysGetFileState
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        if (fn_803C2CC4(i_path_p, o_stat_p) == 0) {
            return 0;
        }
        return VFipf2_errnum();
    }
    return err;
}

s32 fn_803C63FC(void* unk0, s8* path, u32 unk2) { // VFSysFileSearchFirst_current
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_fsfirst(path, unk2, unk0) == 0) {
        return 0;
    }
    return VFipf2_errnum();
}

s32 fn_803C64EC(void* unk0, s32 i_handle_idx, s8* path, u32 unk3) { // VFSysFileSearchFirst
    s32 err = vfsys_select_volume(i_handle_idx);
    VF_HANDLE_TYPE* handle_p;

    if (err == 0) {
        handle_p = vfsys_get_handle(i_handle_idx);
        if (handle_p != NULL) {
            vfsys_clear_dev_err(handle_p);
        }
        if (VFipf2_fsfirst(path, unk3, unk0) == 0) {
            return 0;
        }
        return VFipf2_errnum();
    }
    return err;
}

s32 VFSysFileSearchNext(void* info) {
    VF_HANDLE_TYPE* handle_p;
    if (info != NULL) {
        handle_p = vfsys_search_to_handle(info);
        if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
            dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
        }
    }
    if (VFipf2_fsnext(info) == 0) return 0;
    return VFipf2_errnum();
}

s32 VFSysGetDriveFreeSize(s32 i_handle_idx) {
    PF_DEV_INF info;
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);
    s32 err;

    if (handle_p == NULL || handle_p->device_p == NULL) {
        lbl_805A1214 = 0xB003;
        return -1;
    }
    if (handle_p->drive.pf_disk_p == NULL) {
        lbl_805A1214 = 0xB003;
        return -1;
    }
    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }
    if (VFipf2_devinf(handle_p->drive.pf_drv.drive, &info) != 0) {
        err = VFipf2_errnum();
        if (err != 0) lbl_805A1214 = err;
        return -1;
    }
    return info.spc * (info.ecl * info.bps);
}

// TODO: clean up, give variables real names
s32 VFSysGetLastError(void) {
    return lbl_805A1214;
}

s32 VFSysGetLastDeviceError_current(void) {
    VF_HANDLE_TYPE* handle_p = vfsys_vol_to_handle(VFiPFVOL_GetCurrentVolume());

    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        return dCommon_getLastDeviceErrorFromDisk(handle_p->drive.pf_disk_p);
    }
    return -1;
}

s32 VFSysGetLastDeviceError(s32 i_handle_idx) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_handle_idx);

    if (handle_p != NULL) {
        PDM_DISK* p_disk = handle_p->drive.pf_disk_p;
        if (p_disk != NULL)
            return dCommon_getLastDeviceErrorFromDisk(p_disk);
    }
    return -1;
}

void fn_803C68D8(u32 i_handleIdx) {
    VFi_NandSetNANDFuncNormal(i_handleIdx);
}

void VFSysSetNandFuncEx(u32 i_handle_idx) {
    VFi_NandSetNANDFuncEx(i_handle_idx);
}

s32 VFSysFormatDrive(s32 i_handle_idx) {
    VF_HANDLE_TYPE* handle_p;
    u32 sync_mode;

    handle_p = vfsys_get_handle(i_handle_idx);
    if (handle_p == NULL || handle_p->device_p == NULL) {
        return 0xB003;
    }
    if (handle_p->drive.pf_disk_p == NULL) {
        return 0xB003;
    }
    if (handle_p != NULL && handle_p->drive.pf_disk_p != NULL) {
        dCommon_setLastDeviceErrorToDisk(handle_p->drive.pf_disk_p, 0);
    }

    sync_mode = VFSysGetSyncMode(i_handle_idx);
    vfsys_set_sync_mode_inl(i_handle_idx, 1);

    if (VFipf2_format(handle_p->drive.pf_drv.drive, NULL) == 0) {
        vfsys_set_sync_mode_inl(i_handle_idx, 0);
        if (dCommon_FlushFromHandleIdx(i_handle_idx, 1) == 0) {
            vfsys_set_sync_mode_inl(i_handle_idx, sync_mode);
            return 0;
        }
        vfsys_set_sync_mode_inl(i_handle_idx, sync_mode);
        return 5;
    }

    vfsys_set_sync_mode_inl(i_handle_idx, 0);
    dCommon_FlushFromHandleIdx(i_handle_idx, 1);
    vfsys_set_sync_mode_inl(i_handle_idx, sync_mode);
    return VFipf2_errnum();
}

s32 VFSysSetSyncMode(s32 i_handle_idx, u32 i_mode) {
    VF_HANDLE_TYPE* handle_p;
    VF_HANDLE_DEVICE* device_p;

    handle_p = vfsys_get_handle(i_handle_idx);
    if (handle_p == NULL || handle_p->drive.pf_disk_p == NULL || (device_p = handle_p->device_p) == NULL) {
        return 0xB003;
    }
    if (i_mode <= 1) {
        device_p->sync_mode = i_mode;
        return 0;
    }
    return -1;
}

// TODO: clean up, give variables real names
VFTimeStampCallback VFSysSetTimeStampCallback(VFTimeStampCallback callback) {
    VFTimeStampCallback old;

    old = lbl_805A1224;
    lbl_805A1224 = callback;
    return old;
}

// TODO: clean up, give variables real names
VFTimeStampCallback VFSysGetTimeStampCallback(void) {
    return lbl_805A1224;
}

int _MakeWStr(const s8* i_Name) {
    u16* dst;
    const s8* p;
    u32 i;
    u32 length;
    s32 skip;
    length = pfhash_name_length(i_Name);
    if (length < 8) {
        length = pfhash_name_length(i_Name);
        dst = (u16*)lbl_80563350;
        for (i = 0, skip = 0; i < length; i++) {
            if (skip) skip = 0;
            else {
                p = i_Name + i;
                if (lbl_8053B248.codeset.is_oem_mb_char(*p, 1)) {
                    skip = 1;
                    *dst = (u16)p[1];
                    *dst |= p[0] << 8;
                } else *dst = *p;
            }
            dst++;
        }
        ((u16*)lbl_80563350)[7] = 0;
        ((u16*)lbl_80563350)[i] = 0;
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------- d_hash

// TODO: clean up, give variables real names
void dHash_InitHashTable(void) {
    int i;
    dHashEntry* p = lbl_80563360;

    for (i = 0; i < 31; ++i, ++p) {
        p->key = 0;
        p->used = 0;
    }
}

s32 dHash_SearchHashW(const u16* i_Name) {
    s32 key = dhash_key(i_Name);
    s32 length;
    s32 i;
    s32 slot;
    s32 j;
    const u16* name;
    const u16* stored;
    s32 equal;

    if (key != -1) {
        length = dhash_wlen(i_Name);
        for (i = 0; i < 15; i++) {
            slot = (key + i * i) % 31;
            // HYPOTHESIS: the first 16 bytes of a hash entry hold its wide name.
            stored = (const u16*)&lbl_80563360[slot];
            if (length == dhash_wlen(stored)) {
                name = i_Name;
                equal = 1;
                for (j = 0; j < length; j++) {
                    if (*name != *stored) {
                        equal = 0;
                        break;
                    }
                    name++;
                    stored++;
                }
                if (equal) return slot;
            }
        }
    }
    return -1;
}

// HYPOTHESIS: _MakeWStr writes the wide name into lbl_80563350, and the byte
// dHash_InitHashTable clears is the value GetArg returns.
int dHash_GetArg(const s8* i_Name) {
    s32 index;

    if (_MakeWStr(i_Name) != 0) {
        index = dHash_SearchHashW((const u16*)lbl_80563350);
        if (index == -1) {
            return -1;
        }
        return lbl_80563360[index].used;
    }
    return -1;
}

int dHash_SetArg(const s8* i_Name, u8 i_Arg) {
    if (_MakeWStr(i_Name) != 0) {
        return dhash_set_w((const u16*)lbl_80563350, i_Arg);
    }
    return 0;
}

int dHash_DeleteData(const s8* i_Name) {
    s32 index;
    dHashEntry* entry;

    if (_MakeWStr(i_Name) != 0) {
        index = dHash_SearchHashW((const u16*)lbl_80563350);
        if (index != -1) {
            if (index >= 0 && index < 31) {
                entry = &lbl_80563360[index];
                entry->key = 0;
                entry->used = 0;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

// HYPOTHESIS: the time stamp callback fills an OSCalendarTime-shaped block (sec, min, hour, mday, mon, year).
void dTM_GetNowTime(PF_SYS_DATE* sdate, PF_SYS_TIME* stime) {
    struct { s32 sec, min, hour, mday, mon, year; } stamp;
    OSCalendarTime cal;
    VFTimeStampCallback callback = VFSysGetTimeStampCallback();

    sdate->sys_year = 0;
    sdate->sys_month = 0;
    sdate->sys_day = 0;
    stime->sys_hour = 0;
    stime->sys_min = 0;
    stime->sys_sec = 0;
    if (callback != NULL) {
        ((void (*)(void*))callback)(&stamp);
        sdate->sys_year = stamp.year;
        sdate->sys_month = stamp.mon;
        sdate->sys_day = stamp.mday;
        stime->sys_hour = stamp.hour;
        stime->sys_min = stamp.min;
        stime->sys_sec = stamp.sec;
    } else {
        OSTicksToCalendarTime(OSGetTime(), &cal);
        sdate->sys_year = cal.year;
        sdate->sys_month = cal.month + 1;
        sdate->sys_day = cal.mday;
        stime->sys_hour = cal.hour;
        stime->sys_min = cal.min;
        stime->sys_sec = cal.sec;
    }
}

// ---------------------------------------------------------------- d_common

// HYPOTHESIS: splits [buf, buf+size) into a head up to the next 32-byte
// boundary, a 32-byte-aligned middle, and a tail of the original misalignment.
// A middle of exactly zero bytes (size 32, unaligned) is reported as empty.
void dCommon_DevideBuff32(void* i_buf, u32 i_size, u32* i_1st_size_p, void* i_2nd_pp, u32* i_2nd_size_p,
                          void* i_3rd_pp, u32* i_3rd_size_p) {
    u32 off;
    u32 head;

    *(void**)i_3rd_pp = NULL;
    *(void**)i_2nd_pp = NULL;
    *i_3rd_size_p = 0;
    *i_2nd_size_p = 0;
    *i_1st_size_p = 0;
    off = (u32)i_buf & 0x1F;
    if (off == 0) {
        *i_1st_size_p = 0;
        *(void**)i_2nd_pp = i_buf;
        *i_2nd_size_p = i_size;
        *(void**)i_3rd_pp = NULL;
        *i_3rd_size_p = 0;
        return;
    }
    head = 0x20 - off;
    {
        u32 mid = i_size;
        mid -= 0x20;

        *i_1st_size_p = head;
        if (mid != 0) {
            *(void**)i_2nd_pp = (u8*)i_buf + head;
            *i_2nd_size_p = mid;
        }
    }
    *i_3rd_size_p = off;
    *(void**)i_3rd_pp = (u8*)i_buf + i_size - off;
}

int dCommon_IsPrfFile(void* i_buff_p) {
    s8 buf[0x20];

    VFipf_memcpy(buf, i_buff_p, 0x20);
    if (!(buf[0] == 'V' && buf[1] == 'F' && buf[2] == 'F' && buf[3] == ' ')) {
        return 0;
    }
    return 1;
}

// HYPOTHESIS: dCommon_CopyPrfFileHeader (named by the map): builds a 0x20-byte PrFile header and copies it to dst.
void fn_803C74C8(void* dst, u32 size, u32 version, u8 flag) {
    u8 h[0x20];

    h[7] = version;
    h[11] = size;
    h[0] = 'V';
    h[1] = 'F';
    h[2] = 'F';
    h[3] = ' ';
    *(u16*)(h + 4) = 0xFEFF;
    h[6] = version >> 8;
    h[8] = size >> 24;
    h[9] = size >> 16;
    h[10] = size >> 8;
    *(u16*)(h + 12) = 0x20;
    *(u16*)(h + 14) = 0;
    h[16] = flag;
    h[17] = 0;
    h[18] = 0;
    h[19] = 0;
    h[20] = 0;
    h[21] = 0;
    h[22] = 0;
    h[23] = 0;
    h[24] = 0;
    h[25] = 0;
    h[26] = 0;
    h[27] = 0;
    h[28] = 0;
    h[29] = 0;
    h[30] = 0;
    h[31] = 0;
    VFipf_memcpy(dst, h, 0x20);
}

void dCommon_PrintSignature(struct PR_BINHEADER* i_header_p) {
}

// TODO: clean up, give variables real names
s32 dCommon_MakeFsInfoSec(u8* buf, u32 fsInfoSize) {
    PDM_FSINFO fsinfo;

    VFipf_memset(buf, 0, fsInfoSize);
    fsinfo.free_count = 0xFFFFFFFF;
    fsinfo.next_free = 0xFFFFFFFF;
    return VFipdm_bpb_set_fsinfo_information(&fsinfo, buf);
}

u32 dCommon_GetPhysicalOffset(u32 arg0, u32 arg1, u32 arg2) {
    return arg1 * (arg0 - arg2) + 0x20;
}

enum FatType dCommon_GetNiceFatType(u32 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 q;

    q = arg1 / arg2;
    if (q < 0xFF5U) {
        if (arg0 != 0) {
            *arg0 = (arg3 + ((q * 4 - q) >> 1) - 1) / arg3;
        }
        return FAT_12;
    }
    if (q < 0xFFF5U) {
        if (arg0 != 0) {
            *arg0 = (arg3 + (q * 2) - 1) / arg3;
        }
        return FAT_16;
    }
    if (arg0 != 0) {
        *arg0 = (arg3 + (q * 4) - 1) / arg3;
    }
    return FAT_32;
}

u32 dCommon_GetReservedSecFromFatType(enum FatType arg0)
{
    if (arg0 == FAT_32) {
        return 0x20;
    }
    return 1;
}

u32 dCommon_GetRootEntNumFromFatType(enum FatType arg0) {
    return arg0 == FAT_32 ? 0 : 0x80;
}

void dCommon_MakeBootSector(u8* buf, enum FatType* type, u32 SPU, u32 SPC, u32 BPS, u8 jump0_1, u8 jump2, u32 secPerTrack, u32 reservedSecNum, u32 rootEntNum, u8 mediaDesc) {
    u32 spf;
    *type = dCommon_GetNiceFatType(&spf, SPU, SPC, BPS);

    VFipf_memset(buf, 0, 0x200);

    buf[0] = jump0_1;
    buf[2] = jump2;
    buf[0x1fe] = 0x55;
    buf[0x1ff] = 0xaa;

    buf[0x18] = secPerTrack & 0xff;
    buf[0x19] = (secPerTrack >> 8) & 0xff;
    buf[0x1a] = 0xff;
    buf[0x1b] = 0;

    buf[0xb] = BPS & 0xff;
    buf[0xc] = (BPS >> 8) & 0xff;
    buf[0xd] = SPC;
    buf[0xe] = reservedSecNum & 0xff;
    buf[0xf] = (reservedSecNum >> 8) & 0xff;
    buf[0x10] = 2;
    buf[0x11] = rootEntNum & 0xff;
    buf[0x12] = (rootEntNum >> 8) & 0xff;
    buf[0x15] = mediaDesc;

    if (SPU < 0x10000) {
        buf[0x13] = SPU & 0xff;
        buf[0x14] = (SPU >> 8) & 0xff;
        buf[0x20] = 0;
        buf[0x21] = 0;
        buf[0x22] = 0;
        buf[0x23] = 0;
    } else {
        buf[0x13] = 0;
        buf[0x14] = 0;
        buf[0x20] = SPU & 0xff;
        buf[0x21] = (SPU >> 8) & 0xff;
        buf[0x22] = (SPU >> 16) & 0xff;
        buf[0x23] = (SPU >> 24) & 0xff;
    }

    if (*type == FAT_32) {
        buf[0xe] = 0x20;
        buf[0xf] = 0;
        buf[0x11] = 0;
        buf[0x12] = 0;

        buf[0x24] = spf & 0xff;
        buf[0x25] = (spf >> 8) & 0xff;
        buf[0x26] = (spf >> 16) & 0xff;
        buf[0x27] = (spf >> 24) & 0xff;
        buf[0x28] = 0;
        buf[0x29] = 0;
        buf[0x2a] = 0;
        buf[0x2b] = 0;
        buf[0x2c] = 2;
        buf[0x2d] = 0;
        buf[0x2e] = 0;
        buf[0x2f] = 0;
        buf[0x30] = 1;
        buf[0x31] = 0;

        buf[0x41] = 0;
        buf[0x42] = 0x29;
        buf[0x43] = 0x34;
        buf[0x44] = 0x12;
        buf[0x45] = 0;
        buf[0x46] = 0;

        buf[0x40] = 0x80;
        buf[0x32] = 6;
        buf[0x33] = 0;
    } else {
        buf[0x11] = rootEntNum;
        buf[0x12] = rootEntNum >> 8;

        buf[0x16] = spf & 0xff;
        buf[0x17] = (spf >> 8) & 0xff;
        buf[0x25] = 0;
        buf[0x26] = 0x29;
        buf[0x27] = 0x34;
        buf[0x28] = 0x12;
        buf[0x29] = 0;
        buf[0x2a] = 0;
        buf[0x24] = 0x80;
    }
}

int dCommon_ReadDummyBPB(u32 num_blocks, u8* buf, u32 block, u32* p_num_success, PDM_DISK* p_disk, s32* p_err,
                         s32 (*makeBS)(PDM_DISK*, u8*, enum FatType*), s32 (*makeFS)(u8*)) {
    enum FatType type;
    VF_DRIVE_INFO* p_info;
    u32 reserved;

    *p_err = 0;
    p_info = dcommon_get_drive_info(p_disk);
    if (p_info != NULL) {
        reserved = p_info->reserved_sec_num;
    } else {
        reserved = 0;
    }
    if (block < reserved) {
        if (block == 0) {
            s32 err = makeBS(p_disk, buf, &type);
            *p_err = err;
            if (err != 0) {
                return 0;
            }
            *p_num_success = num_blocks;
            *p_err = 0;
            return 0;
        }
        if (block == 1) {
            VF_DRIVE_INFO* p_info2 = dcommon_get_drive_info(p_disk);
            u32 fat_type;

            if (p_info2 != NULL) {
                fat_type = p_info2->fat_type;
            } else {
                fat_type = 1;
            }
            if (fat_type == 2) {
                s32 err = makeFS(buf);
                *p_err = err;
                if (err != 0) {
                    return 0;
                }
                *p_num_success = num_blocks;
                *p_err = 0;
                return 0;
            }
        }
        *p_err = -0x16;
        return 0;
    }
    return 1;
}

int dCommon_WriteDummyBPB(u32 num_blocks, u32 block, u32* p_num_success, PDM_DISK* p_disk, s32* p_err) {
    VF_DRIVE_INFO* p_info;
    u32 reserved;

    *p_err = 0;
    p_info = dcommon_get_drive_info(p_disk);
    if (p_info != NULL) {
        reserved = p_info->reserved_sec_num;
    } else {
        reserved = 0;
    }
    if (block < reserved) {
        if (block == 0 || (block == 1 && dcommon_get_fat_type(p_disk) == 2)) {
            *p_num_success = num_blocks;
            *p_err = 0;
            return 0;
        }
        *p_err = -22;
        return 0;
    }
    return 1;
}

void dCommon_initDriveInfo(void) {
    s32 i;
    VF_DRIVE_INFO* p = lbl_80563590;

    for (i = 0; i < 26; i++, p++) {
        p->prf_file_size = 0;
        p->last_device_error = 0;
        p->fat_type = 0;
        p->reserved_sec_num = 0;
        p->root_ent_num = 0;
    }
}

u32 dCommon_getFileSizeFromDisk(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->prf_file_size;
    }
    return 0;
}

void dCommon_setFileSizeToDisk(PDM_DISK* p_disk, u32 i_fileSize) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        p_info->prf_file_size = i_fileSize;
    }
}

s32 dCommon_getLastDeviceErrorFromDisk(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->last_device_error;
    }
    return 0;
}

void dCommon_setLastDeviceErrorToDisk(PDM_DISK* p_disk, s32 i_lastDevErr) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        p_info->last_device_error = i_lastDevErr;
    }
}

// TODO: clean up, give variables real names
void dCommon_setLastDeviceErrorToDisk2(s32 i_handleIdx, s32 i_lastDevErr) {
    if (i_handleIdx < 0) {
        return;
    }
    if (i_handleIdx >= 26) {
        return;
    }
    lbl_80563590[i_handleIdx].last_device_error = i_lastDevErr;
}

s32 dCommon_getHandleIdxFromDisk(PDM_DISK* p_disk) {
    return VFSysPDMDisk2HandleIdx(p_disk);
}

void dCommon_setFatTypeToDisk(PDM_DISK* p_disk, u32 i_fatType) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        p_info->fat_type = i_fatType;
    }
}

u32 dCommon_getResvSecNumFromDisk(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->reserved_sec_num;
    }
    return 0;
}

void dCommon_setResvSecNumToDisk(PDM_DISK* p_disk, u32 i_reservedSecNum) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        p_info->reserved_sec_num = i_reservedSecNum;
    }
}

u32 dCommon_getRootEntNumFromDisk(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->root_ent_num;
    }
    return 0;
}

void dCommon_setRootEntNumToDisk(PDM_DISK* p_disk, u32 i_rootEntNum) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        p_info->root_ent_num = i_rootEntNum;
    }
}

s32 dCommon_FlushFromVol(PF_VOLUME* p_vol, int i_setLastDeviceError) {
    s32 err;
    VF_HANDLE_TYPE* handle_p;
    s32 handle_idx;

    handle_p = VFSysVol2HandleP(p_vol);
    err = -1;
    if (handle_p != NULL) {
        VF_HANDLE_DEVICE* device_p = handle_p->device_p;
        if (device_p != NULL) {
            if (device_p->type == 0) {
                handle_idx = VFSysHandleP2Idx(handle_p);
                if (handle_idx != -1) {
                    err = VFi_NandFlushNANDFromHandleIdx(handle_idx, i_setLastDeviceError);
                }
            } else {
                err = 0;
            }
        }
    }
    return err;
}

s32 dCommon_FlushFromHandleIdx(s32 i_handle_idx, int i_setLastDeviceError) {
    s32 err;
    VF_HANDLE_TYPE* handle_p = VFSysGetHandleP(i_handle_idx);

    err = -1;
    if (handle_p != NULL) {
        VF_HANDLE_DEVICE* device_p = handle_p->device_p;
        if (device_p != NULL) {
            if (device_p->type == 0) {
                s32 handle_idx = VFSysHandleP2Idx(handle_p);
                if (handle_idx != -1) {
                    err = VFi_NandFlushNANDFromHandleIdx(handle_idx, i_setLastDeviceError);
                }
            } else {
                err = 0;
            }
        }
    }
    return err;
}
