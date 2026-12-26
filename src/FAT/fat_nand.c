#include <types.h>
#include <FAT/fat_vf.h>
#include <revolution/OS/OSTime.h>
#include <revolution/OS/OSThread.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
VFNandFuncs lbl_80563798[26] = { 0 };

// Function bodies below are derived from https://github.com/jj-link/brawl.

static inline s32 VFi_NandSeek(NANDFileInfo* info, s32 offset, s32 whence) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDSeek(info, offset, whence);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

static inline s32 VFi_NandWrite(NANDFileInfo* info, const void* buf, u32 length) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDWrite(info, buf, length);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

// HYPOTHESIS: dCommon_CopyPrfFileHeader (map name; defined in fat.c as fn_803C74C8).
void fn_803C74C8(void* dst, u32 size, u32 version, u8 flag);

// HYPOTHESIS: create/delete dispatch like VFi_NandOpenSp: the drive's NAND functions, else the normal
// (handle index -10) or private namespace.
static inline s32 VFi_NandCreateSp(const char* path, u8 perm, u8 attr, u32 i_handleIdx) {
    if (i_handleIdx < 26) {
        if (lbl_80563798[i_handleIdx].create != NULL) {
            return lbl_80563798[i_handleIdx].create(path, perm, attr);
        }
        return VFi_NandCreate(path, perm, attr);
    }
    if (i_handleIdx == (u32)-10) {
        return VFi_NandCreate(path, perm, attr);
    }
    return VFi_NandPrivateCreate(path, perm, attr);
}

static inline s32 VFi_NandDeleteSp(const char* path, u32 i_handleIdx) {
    if (i_handleIdx < 26) {
        if (lbl_80563798[i_handleIdx].remove != NULL) {
            return lbl_80563798[i_handleIdx].remove(path);
        }
        return VFi_NandDelete(path);
    }
    if (i_handleIdx == (u32)-10) {
        return VFi_NandDelete(path);
    }
    return VFi_NandPrivateDelete(path);
}

static inline u16 _UnmountPrfFile(PDM_DISK* p_disk) {
    NANDFileInfo* file_p;
    VF_HANDLE_DRIVE* drive_p;
    s32 err;

    drive_p = VFSysPDMDisk2DriveP(p_disk);
    if (drive_p != NULL) {
        file_p = (NANDFileInfo*)drive_p->file_p;
        err = VFi_NandClose(file_p);
        if (err == 0) {
            return 0;
        }
        dCommon_setLastDeviceErrorToDisk(p_disk, err);
    }
    return 0xFFFF;
}

s32 VFi_NandCreate(const char* path, u8 perm, u8 attr) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDCreate(path, perm, attr);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandPrivateCreate(const char* path, u8 perm, u8 attr) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDPrivateCreate(path, perm, attr);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandDelete(const char* path) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDDelete(path);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

// TODO: clean up, give variables real names
s32 VFi_NandPrivateDelete(const char* path) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDPrivateDelete(path);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

// TODO: clean up, give variables real names
s32 VFi_NandClose(NANDFileInfo* info) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDClose(info);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandOpen(const char* path, NANDFileInfo* info, u8 accType) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDOpen(path, info, accType);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandPrivateOpen(const char* path, NANDFileInfo* info, u8 accType) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDPrivateOpen(path, info, accType);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandRead(NANDFileInfo* info, void* buf, u32 length) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDRead(info, buf, length);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandCreateDir(const char* path, u8 perm, u8 attr) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDCreateDir(path, perm, attr);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandPrivateCreateDir(const char* path, u8 perm, u8 attr) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDPrivateCreateDir(path, perm, attr);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

// TODO: clean up, give variables real names
s32 VFi_NandGetLength(NANDFileInfo* info, u32* length) {
    s32 count = lbl_805A1228;
    s32 result = 0;

    while (count-- > 0) {
        result = NANDGetLength(info, length);
        if (result != -3 && result != -2) {
            return result;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS((s64)lbl_805A122C));
    }
    return result;
}

s32 VFi_NandOpenSp(const char* path, void* info, u8 accType, u32 i_handleIdx) {
    NANDFileInfo* file_info = (NANDFileInfo*)info;
    if (i_handleIdx < 26) {
        if (lbl_80563798[i_handleIdx].open != NULL) {
            return lbl_80563798[i_handleIdx].open(path, file_info, accType);
        }
        return VFi_NandOpen(path, file_info, accType);
    }
    if (i_handleIdx == (u32)-10) {
        return VFi_NandOpen(path, file_info, accType);
    }
    return VFi_NandPrivateOpen(path, file_info, accType);
}

// TODO: clean up, give variables real names
void VFi_NandSetNANDFuncNormal(u32 i_handleIdx) {
    if (i_handleIdx < 26) {
        lbl_80563798[i_handleIdx].create = VFi_NandCreate;
        lbl_80563798[i_handleIdx].open = VFi_NandOpen;
        lbl_80563798[i_handleIdx].createDir = VFi_NandCreateDir;
        lbl_80563798[i_handleIdx].remove = VFi_NandDelete;
    }
}

// TODO: clean up, give variables real names
void VFi_NandSetNANDFuncEx(u32 i_handleIdx) {
    if (i_handleIdx < 26) {
        lbl_80563798[i_handleIdx].create = VFi_NandPrivateCreate;
        lbl_80563798[i_handleIdx].open = VFi_NandPrivateOpen;
        lbl_80563798[i_handleIdx].createDir = VFi_NandPrivateCreateDir;
        lbl_80563798[i_handleIdx].remove = VFi_NandPrivateDelete;
    }
}

s32 A32_NANDRead(NANDFileInfo* i_fileInfo_p, void* i_buf, u32 i_size) {
    u8 tmp_buf[32] __attribute__((aligned(64)));
    void* ptr2;
    void* ptr3;
    u32 size1;
    u32 size2;
    u32 size3;
    s32 res;

    if ((i_size & 0x1F) != 0) {
        return 0;
    }

    dCommon_DevideBuff32(i_buf, i_size, &size1, &ptr2, &size2, &ptr3, &size3);
    if (size1 == 0) {
        res = VFi_NandRead(i_fileInfo_p, i_buf, i_size);
        if (res < 0) {
            return res;
        }
    } else {
        res = VFi_NandRead(i_fileInfo_p, tmp_buf, 32);
        if (res < 0) {
            return res;
        }
        VFipf_memcpy(i_buf, tmp_buf, size1);
        res = VFi_NandSeek(i_fileInfo_p, -(s32)size3, 1);
        if (res < 0) {
            return res;
        }
        if (size2 != 0) {
            res = VFi_NandRead(i_fileInfo_p, ptr2, size2);
            if (res < 0) {
                return res;
            }
        }
        if (size3 != 0) {
            res = VFi_NandRead(i_fileInfo_p, tmp_buf, 32);
            if (res < 0) {
                return res;
            }
            VFipf_memcpy(ptr3, tmp_buf, size3);
        }
    }
    return i_size;
}

s32 A32_NANDWrite(NANDFileInfo* i_fileInfo_p, void* i_buf, u32 i_size, PDM_DISK* p_disk) {
    u8 tmp_buf[32] __attribute__((aligned(64)));
    void* ptr2;
    void* ptr3;
    u32 size1;
    u32 size2;
    u32 size3;
    s32 res;

    VFSysGetHandleP(dCommon_getHandleIdxFromDisk(p_disk));
    if ((i_size & 0x1F) != 0) {
        return 0;
    }

    dCommon_DevideBuff32(i_buf, i_size, &size1, &ptr2, &size2, &ptr3, &size3);
    if (size1 == 0) {
        res = VFi_NandWrite(i_fileInfo_p, i_buf, i_size);
        if (res < 0) {
            return res;
        }
    } else {
        VFipf_memcpy(tmp_buf, i_buf, size1);
        res = VFi_NandWrite(i_fileInfo_p, tmp_buf, size1);
        if (res < 0) {
            return res;
        }
        res = VFi_NandWrite(i_fileInfo_p, ptr2, size2 + size3);
        if (res < 0) {
            return res;
        }
    }
    return i_size;
}

// Creates the NAND file that backs a PrFile drive: a 0x20-byte header followed by zeros up to size bytes.
// A failed write closes and deletes the file again.
static inline u8 GetNandPerm(u32 permFlags) {
    u8 perm;

    perm = 0;
    if (permFlags & 0x1) {
        perm |= NAND_PERM_RUSR;
    }
    if (permFlags & 0x2) {
        perm |= NAND_PERM_WUSR;
    }
    if (permFlags & 0x4) {
        perm |= NAND_PERM_RGRP;
    }
    if (permFlags & 0x8) {
        perm |= NAND_PERM_WGRP;
    }
    if (permFlags & 0x10) {
        perm |= NAND_PERM_ROTH;
    }
    if (permFlags & 0x20) {
        perm |= NAND_PERM_WOTH;
    }

    return perm;
}

s32 _CreatePrfFile(u32 size, const char* path, u32 version, u32 permFlags, u32 i_handleIdx) {
    NANDFileInfo info;
    u8 buf[0x200] __attribute__((aligned(64)));
    u8 perm;
    s16 err;
    s32 result;
    u32 remaining;

    if (size & 0x1F) {
        return -8;
    }

    perm = GetNandPerm(permFlags);
    err = VFi_NandCreateSp(path, perm, 0, i_handleIdx);
    if (err != 0) {
        return err;
    }
    result = VFi_NandOpenSp(path, &info, NAND_ACCESS_WRITE, i_handleIdx);
    if (result != 0) {
        // HYPOTHESIS: the open error is returned narrowed like the create error.
        return (s16)result;
    }

    fn_803C74C8(buf, size, version, 0);
    result = VFi_NandWrite(&info, buf, 0x20);
    remaining = size - 0x20;
    if (result < 0) {
        VFi_NandClose(&info);
        VFi_NandDeleteSp(path, i_handleIdx);
        return result;
    }

    VFipf_memset(buf, 0, sizeof(buf));
    for (; remaining >= sizeof(buf); remaining -= sizeof(buf)) {
        result = VFi_NandWrite(&info, buf, sizeof(buf));
        if (result < 0) {
            VFi_NandClose(&info);
            VFi_NandDeleteSp(path, i_handleIdx);
            return result;
        }
    }
    if (remaining != 0) {
        result = VFi_NandWrite(&info, buf, remaining);
        if (result < 0) {
            VFi_NandClose(&info);
            VFi_NandDeleteSp(path, i_handleIdx);
            return result;
        }
    }
    VFi_NandClose(&info);
    return 0;
}

s32 NAND_CreatePrfFile(u32 size, const s8* path, u32 version) {
    return _CreatePrfFile(size, (const char*)path, version, 3, (u32)-10);
}

s32 VFi_NandFlushNANDFromHandleIdx(s32 i_handleIdx, int i_setLastDeviceError) {
    VF_HANDLE_DRIVE* drive_p;
    VF_HANDLE_TYPE* handle_p;
    s8* filename;
    NANDFileInfo* file_p;
    s32 err;

    drive_p = VFSysGetDriveP(i_handleIdx);
    handle_p = VFSysGetHandleP(i_handleIdx);
    if (handle_p != NULL && handle_p->device_p != NULL && handle_p->device_p->sync_mode == 1) {
        return 0;
    }
    if (drive_p != NULL) {
        file_p = (NANDFileInfo*)drive_p->file_p;
        filename = (s8*)drive_p->pf_filename;
        err = VFi_NandClose(file_p);
        if (err < 0) {
            if (i_setLastDeviceError != 0) {
                dCommon_setLastDeviceErrorToDisk2(i_handleIdx, err);
            }
            return err;
        }
        err = VFi_NandOpenSp((const char*)filename, file_p, 3, i_handleIdx);
        if (err < 0) {
            if (i_setLastDeviceError != 0) {
                dCommon_setLastDeviceErrorToDisk2(i_handleIdx, err);
            }
            return err;
        }
    }
    return 0;
}

s32 _MountPrfFile(PDM_DISK* p_disk, s8* i_fullpath_p) {
    struct PR_BINHEADER header __attribute__((aligned(64)));
    VF_HANDLE_DRIVE* drive_p;
    NANDFileInfo* file_p;
    s32 handle_idx;
    s32 err;
    enum FatType fat_type;

    drive_p = VFSysPDMDisk2DriveP(p_disk);
    handle_idx = dCommon_getHandleIdxFromDisk(p_disk);
    if (drive_p == NULL) {
        return -20;
    }
    file_p = (NANDFileInfo*)drive_p->file_p;
    err = VFi_NandOpenSp((const char*)i_fullpath_p, file_p, 1, handle_idx);
    if (err == 0) {
        VFipf_memset(&header, 0, sizeof(header));
        err = A32_NANDRead(file_p, &header, sizeof(header));
        if (err < 0) {
            VFi_NandClose(file_p);
            dCommon_setLastDeviceErrorToDisk(p_disk, err);
            return err;
        }
        dCommon_PrintSignature(&header);
        if (!dCommon_IsPrfFile(&header)) {
            VFi_NandClose(file_p);
            return -1;
        }
        dCommon_setFileSizeToDisk(p_disk,
            ((u32)header.fileSize[0] << 24) |
            ((u32)header.fileSize[1] << 16) |
            ((u32)header.fileSize[2] << 8) |
            (u32)header.fileSize[3]);
        fat_type = dCommon_GetNiceFatType(NULL, (dCommon_getFileSizeFromDisk(p_disk) - 0x1F) >> 9, 1, 0x200);
        dCommon_setFatTypeToDisk(p_disk, fat_type);
        dCommon_setResvSecNumToDisk(p_disk, dCommon_GetReservedSecFromFatType(fat_type));
        dCommon_setRootEntNumToDisk(p_disk, dCommon_GetRootEntNumFromFatType(fat_type));
        VFi_NandClose(file_p);
    } else {
        dCommon_setLastDeviceErrorToDisk(p_disk, err);
        return err;
    }
    err = VFi_NandOpenSp((const char*)i_fullpath_p, file_p, 3, handle_idx);
    if (err == 0) {
        return 0;
    }
    dCommon_setLastDeviceErrorToDisk(p_disk, err);
    return err;
}

s32 nanddrv_BuildUpFSInfoSector(u8* buf) {
    return dCommon_MakeFsInfoSec(buf, 0x200) == 0 ? 0 : -0x15;
}

s32 nanddrv_BuildUpBootSector(PDM_DISK* p_disk, u8* buf, enum FatType* type) {
    u32 total_sectors;
    u32 root_ent_num;

    total_sectors = lbl_8053A6E0.disk[(u8)(u32)p_disk].disk_info.total_sectors;
    root_ent_num = dCommon_getRootEntNumFromDisk(p_disk);
    dCommon_MakeBootSector(buf, type, total_sectors, 1, 0x200, 0xEB, 0x90, 0x3F, dCommon_getResvSecNumFromDisk(p_disk), root_ent_num, 0xF0);
    dCommon_setFatTypeToDisk(p_disk, *type);
    return 0;
}

s32 nanddrv_init(PDM_DISK* p_disk) {
    if (p_disk == NULL) {
        return -0x14;
    }
    dCommon_setFatTypeToDisk(p_disk, 1);
    VFipdm_disk_notify_media_insert(p_disk);
    return 0;
}


// TODO: clean up - body adapted from the ogws nand_drv.c donor; give variables real names
s32 nanddrv_mount(struct PDM_DISK* p_disk) {
    struct VF_HANDLE_DRIVE* drive_p;
    s32 err;
    if (p_disk == NULL) {
        return -20;
    }
    drive_p = (struct VF_HANDLE_DRIVE*)VFSysPDMDisk2DriveP(p_disk);
    if (drive_p == NULL) {
        return -20;
    }
    err = _MountPrfFile(p_disk, (s8*)drive_p->pf_filename);
    return err == 0 ? 0 : err;
}


s32 nanddrv_format(PDM_DISK* p_disk, const u8* param) {
    return p_disk ? 0 : -20;
}

// TODO: clean up, give variables real names
s32 nanddrv_pread(PDM_DISK* p_disk, u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success) {
    *p_num_success = 0;
    if (p_disk == NULL || p_buf == NULL || num_blocks == 0 || p_num_success == NULL) {
        return -20;
    }
    return nanddrv_physical_read(num_blocks, p_buf, block, 0x200, p_num_success, p_disk);
}

s32 nanddrv_pwrite(PDM_DISK* p_disk, const u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success) {
    *p_num_success = 0;
    if (p_disk == NULL || p_buf == NULL || num_blocks == 0 || p_num_success == NULL) {
        return -20;
    }
    return nanddrv_physical_write(num_blocks, p_buf, block, 0x200, p_num_success, p_disk);
}

s32 nanddrv_unmount(PDM_DISK* p_disk) {
    u16 err;
    if (p_disk == NULL) {
        return -20;
    }
    err = _UnmountPrfFile(p_disk);
    if (err == 0) {
        return 0;
    }
    return err;
}

s32 nanddrv_finalize(PDM_DISK* p_disk) {
    if (p_disk == NULL) {
        return -0x14;
    }
    dCommon_setFatTypeToDisk(p_disk, 1);
    return 0;
}

s32 nanddrv_get_disk_info(PDM_DISK* p_disk, PDM_DISK_INFO* p_disk_info) {
    u32 total;

    if (p_disk == NULL || p_disk_info == NULL) {
        return -0x14;
    }
    total = (dCommon_getFileSizeFromDisk(p_disk) - 0x1F) >> 9;
    p_disk_info->total_sectors = total;
    p_disk_info->cylinders = total / 255 / 63 >> 9;
    p_disk_info->heads = 0xFF;
    p_disk_info->sectors_per_track = 0x3F;
    p_disk_info->bytes_per_sector = 0x200;
    p_disk_info->media_attr = 0;
    p_disk_info->format_param = NULL;
    return 0;
}

s32 VFi_nanddrv_init_drv_tbl(PDM_DISK_TBL* p_disk_tbl, u32 ui_ext) {
    p_disk_tbl->ui_ext = ui_ext;
    p_disk_tbl->p_func = &lbl_8041AC68;
    return 0;
}

s32 nanddrv_physical_read(u32 num_blocks, u8* buf, u32 block, u32 bps, u32* p_num_success, PDM_DISK* p_disk) {
    u32 file_size;
    u32 size;
    u32 offset;
    s32 res;
    s32 err;
    VF_HANDLE_DRIVE* drive_p;
    NANDFileInfo* file_p;

    file_size = dCommon_getFileSizeFromDisk(p_disk);
    drive_p = VFSysPDMDisk2DriveP(p_disk);
    if (drive_p == NULL) {
        return -20;
    }
    file_p = (NANDFileInfo*)drive_p->file_p;
    if (dCommon_ReadDummyBPB(num_blocks, buf, block, p_num_success, p_disk, &err, nanddrv_BuildUpBootSector, nanddrv_BuildUpFSInfoSector) == 0) {
        return err;
    }
    size = num_blocks * bps;
    offset = dCommon_GetPhysicalOffset(block, bps, dCommon_getResvSecNumFromDisk(p_disk));
    res = VFi_NandSeek(file_p, offset, 0);
    if (res == offset) {
        if (offset + size > file_size) {
            return -22;
        }
        res = A32_NANDRead(file_p, buf, size);
        if (res == size) {
            *p_num_success = num_blocks;
            return 0;
        }
    }
    dCommon_setLastDeviceErrorToDisk(p_disk, res);
    return res;
}

s32 nanddrv_physical_write(u32 num_blocks, const u8* buf, u32 block, u32 bps, u32* p_num_success, PDM_DISK* p_disk) {
    u32 file_size;
    u32 size;
    u32 offset;
    s32 res;
    s32 err;
    VF_HANDLE_DRIVE* drive_p;
    NANDFileInfo* file_p;

    file_size = dCommon_getFileSizeFromDisk(p_disk);
    drive_p = VFSysPDMDisk2DriveP(p_disk);
    err = 0;
    if (drive_p == NULL) {
        return -20;
    }
    file_p = (NANDFileInfo*)drive_p->file_p;
    if (dCommon_WriteDummyBPB(num_blocks, block, p_num_success, p_disk, &err) == 0) {
        return err;
    }
    size = num_blocks * bps;
    offset = dCommon_GetPhysicalOffset(block, bps, dCommon_getResvSecNumFromDisk(p_disk));
    res = VFi_NandSeek(file_p, offset, 0);
    if (res == offset) {
        if (offset + size > file_size) {
            return -22;
        }
        res = A32_NANDWrite(file_p, (void*)buf, size, p_disk);
        if (res == size) {
            *p_num_success = num_blocks;
            return 0;
        }
    }
    dCommon_setLastDeviceErrorToDisk(p_disk, res);
    return res;
}

// TODO: clean up, give variables real names
/* jj_803CB000 */
void VFi_InitSDWrok(void) {
}
