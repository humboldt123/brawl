#include <types.h>

// HYPOTHESIS: SD driver state; field meanings guessed from the offsets used. The original reloads it on every use.
typedef struct SdDrvState {
    u32 flags;
    u32 bytesPerSector;
    int deviceHandle;
    u32* p_disk;
    int inserted;
    int removed;
    s8 mediaChar;
    u8 unk19[7];
} SdDrvState;

// HYPOTHESIS: an SD card disk descriptor filled by pfd_sddrv_get_disk_info (PDM_DISK_INFO of pf2.h).
typedef struct SdDrvDiskInfo {
    u32 totalSectors;
    u16 cylinders;
    u8 heads;
    u8 sectorsPerTrack;
    u16 bytesPerSector;
    u8 unkA[2];
    u32 mediaAttribute;
    u32 unk10;
} SdDrvDiskInfo;

// The driver state. No aligned() attribute here: with it CWCC keeps `inserted ? 0 : 6` as branches.
volatile SdDrvState lbl_80599680 = { 0 };
// HYPOTHESIS: the card work area and the bounce buffer of unaligned transfers.
u8 lbl_805996A0[0x40] __attribute__((aligned(32))) = { 0 };
u8 lbl_805996E0[0x200] __attribute__((aligned(32))) = { 0 };
void* lbl_805A12A0 = 0; // insert callback
void* lbl_805A12A4 = 0; // eject callback
// HYPOTHESIS: the event the device interrupt handler waits for. The gap before it in .sbss is its alignment.
u32 lbl_805A12C0[2] __attribute__((aligned(32))) = { 0 };

extern int ISD_InitCard(void);
extern int fn_803CC014(int, void*);
extern int ISD_ReadBlock(int, u32, void*, u32);
extern int ISD_ReadMultiBlock(int, u32, void*, u32);
extern int ISD_WriteBlock(int, u32, const void*, u32);
extern int ISD_WriteMultiBlock(int, u32, const void*, u32);
extern int ISD_GetDeviceStatus(int, int*);
extern int ISD_ResetDevice(int);
extern int ISD_RegisterDeviceIntrHandler(int, void*, void*);
extern int ISD_UnregisterDeviceIntrHandler(int);
extern int ISD_UnmountCard(int);
extern int fn_803CC360(int, int, void*, int);
extern void* VFipf_memset(void*, int, u32);
extern void* VFipf_memcpy(void*, const void*, u32);
extern void OSReport(const char*, ...);
// pdm_disk_notify_media_insert (the map name); src/FAT/pf_driver.c calls it by this stand-in name.
extern void fn_803D80C4(u32* p_disk);
// pdm_disk_notify_media_eject (the map name); src/FAT/pf_driver.c defines it by this stand-in name.
extern void fn_803D80B0(u32* p_disk);

int fn_803EDF84(int status);
int fn_803EE098(int status);
int fn_803EE1A0(u32* p_disk);
int fn_803EE3E0(u32* p_disk);
int fn_803EE5A4(u32* p_disk, const u8* p_param);
int pfd_sddrv_pread(u32* p_disk, u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success);
int pfd_sddrv_pwrite(u32* p_disk, const u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success);
int pfd_sddrv_unmount(u32* p_disk);
int fn_803EE67C(u32* p_disk);
int fn_803EE760(u32* p_disk, SdDrvDiskInfo* p_info);
int pfd_sddrv_physical_read(u32 num_sector, u8* p_buf, u32 sector, u32 bps, u32* p_num_success);
int pfd_sddrv_physical_write(u32 num_sector, const u8* p_buf, u32 sector, u32 bps, u32* p_num_success);
int fn_803EED98(u32* p_total_sectors, u16* p_bps);
u8 pfd_get_media_drv_char(u32* p_disk, u8* p_drv_char, u32 count);

// The driver functions in the order of PDM_FUNCTBL (init, finalize, mount, unmount, format, physical read and write,
// disk info); fn_803EE8E0 hands this table to the disk.
void* const lbl_8041F3B8[8] = {
    (void*)fn_803EE1A0,       (void*)fn_803EE67C,     (void*)fn_803EE3E0,      (void*)pfd_sddrv_unmount,
    (void*)fn_803EE5A4,       (void*)pfd_sddrv_pread, (void*)pfd_sddrv_pwrite, (void*)fn_803EE760,
};

// pfd_st_inter_callback (the map name)
int fn_803EDF84(int status) {
    u8 mediaChar;
    void (*cb)(s8);
    if ((status & 1) != 1) {
        return 0;
    }
    if (lbl_80599680.deviceHandle != 0) {
        lbl_805A12C0[0] = 2;
        if (ISD_RegisterDeviceIntrHandler(lbl_80599680.deviceHandle, fn_803EE098, lbl_805A12C0) != 0) {
            OSReport("ERR:Failed to regist intr handler. pfd_st_inter_callback()\n");
        }
    }
    if (lbl_80599680.p_disk != 0) {
        if (lbl_80599680.mediaChar == 0) {
            if (pfd_get_media_drv_char(lbl_80599680.p_disk, &mediaChar, 1) == 1) {
                lbl_80599680.mediaChar = mediaChar;
            }
        }
        fn_803D80C4(lbl_80599680.p_disk);
        if (lbl_80599680.mediaChar != 0) {
            cb = (void (*)(s8))lbl_805A12A0;
            if (cb != 0) {
                cb(lbl_80599680.mediaChar);
            }
        }
    }
    lbl_80599680.inserted = 1;
    lbl_80599680.removed = 1;
    return 0;
}

// pfd_st_removal_callback (the map name)
int fn_803EE098(int status) {
    u8 mediaChar;
    void (*cb)(s8);
    if ((status & 2) != 2) {
        return 0;
    }
    lbl_80599680.inserted = 0;
    if (lbl_80599680.deviceHandle != 0) {
        lbl_805A12C0[0] = 1;
        if (ISD_RegisterDeviceIntrHandler(lbl_80599680.deviceHandle, fn_803EDF84, lbl_805A12C0) != 0) {
            OSReport("ERR:Failed to regist intr handler. pfd_st_removal_callback()\n");
        }
    }
    if (lbl_80599680.p_disk != 0) {
        if (lbl_80599680.mediaChar == 0) {
            if (pfd_get_media_drv_char(lbl_80599680.p_disk, &mediaChar, 1) == 1) {
                lbl_80599680.mediaChar = mediaChar;
            }
        }
        fn_803D80B0(lbl_80599680.p_disk);
        if (lbl_80599680.mediaChar != 0) {
            cb = (void (*)(s8))lbl_805A12A4;
            if (cb != 0) {
                cb(lbl_80599680.mediaChar);
            }
        }
    }
    return 0;
}

// pfd_sddrv_init (the map name)
int fn_803EE1A0(u32* p_disk) {
    int handle;
    int status;
    int err;
    if (p_disk == (void*)0) {
        return 1;
    }
    if (lbl_80599680.flags & 1) {
        OSReport("INFO SD Card driver is already initialize. pfd_sddrv_init()\n");
        if (p_disk != lbl_80599680.p_disk) {
            return 0xB;
        }
        return 0;
    }
    if (!(lbl_80599680.flags & 4)) {
        lbl_80599680.bytesPerSector = 0x200;
        VFipf_memset(lbl_805996A0, 0, 0x28);
        if (ISD_InitCard() != 0) {
            OSReport("ERR:Failed to init SD Card Driver in pfd_sddrv_init()\n");
            return 0x15;
        }
        lbl_80599680.flags |= 4;
    }
    VFipf_memset(lbl_805996A0, 0, 0x28);
    handle = (int)lbl_805996A0;
    err = fn_803CC014(0, &handle);
    if (err != 0) {
        OSReport("ERR SD card can not mount [ret = 0x%x]. pfd_sddrv_init()\n", err);
        return 0x15;
    }
    err = ISD_GetDeviceStatus(handle, &status);
    if (err != 0) {
        OSReport("ERR Failed to get sd card status. [ret = 0x%x]\n", err);
        return 0x15;
    }
    if (status & 1) {
        lbl_80599680.inserted = 1;
    }
    lbl_80599680.deviceHandle = handle;
    if (lbl_80599680.inserted != 0) {
        lbl_805A12C0[0] = 2;
        err = ISD_RegisterDeviceIntrHandler(handle, fn_803EE098, lbl_805A12C0);
        if (err != 0) {
            OSReport("ERR:Failed to regist intr handler1 [ret = 0x%x] pfd_sddrv_init()\n", err);
            ISD_UnmountCard(handle);
            lbl_80599680.deviceHandle = 0;
            return 0x15;
        }
    } else {
        lbl_805A12C0[0] = 1;
        err = ISD_RegisterDeviceIntrHandler(handle, fn_803EDF84, lbl_805A12C0);
        if (err != 0) {
            OSReport("ERR:Failed to regist intr handler1 [ret = 0x%x] pfd_sddrv_init()\n", err);
            ISD_UnmountCard(handle);
            lbl_80599680.deviceHandle = 0;
            return 0x15;
        }
    }
    lbl_80599680.p_disk = p_disk;
    lbl_80599680.flags |= 1;
    return 0;
}

// pfd_sddrv_mount (the map name)
int fn_803EE3E0(u32* p_disk) {
    u32 count;
    int err;
    int ocr;
    int cid[4];
    s16 rca;

    if (p_disk == 0) {
        return 1;
    }
    lbl_80599680.removed = 0;
    if (lbl_80599680.inserted == 0) {
        return 6;
    }
    if (lbl_80599680.flags & 2) {
        OSReport("INFO sdcard alrady mounted. pfd_sddrv_mount()\n");
        return 0;
    }
    count = 0;
    for (;;) {
        if (lbl_80599680.inserted == 0) {
            return 6;
        }
        err = ISD_ResetDevice(lbl_80599680.deviceHandle);
        if (err == 0) {
            break;
        }
        OSReport("ERROR Failed to SD Card Reset [ret = 0x%x]. pfd_sddrv_mount()\n", err);
        count++;
        if (count >= 5) {
            break;
        }
    }
    if (count == 5) {
        return 0x15;
    }
    if (lbl_80599680.removed != 0) {
        return 6;
    }
    ocr = 0;
    if (fn_803CC360(lbl_80599680.deviceHandle, 0x29, &ocr, 4) != 0) {
        OSReport("ERR Failed to read OCR reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    VFipf_memset(cid, 0, 0x10);
    if (fn_803CC360(lbl_80599680.deviceHandle, 0xA, cid, 0x10) != 0) {
        OSReport("ERR Failed to read CID reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    rca = 0;
    if (fn_803CC360(lbl_80599680.deviceHandle, 3, &rca, 2) != 0) {
        OSReport("ERR Failed to read RCA reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    lbl_80599680.flags |= 2;
    return 0;
}

// pfd_sddrv_format (the map name)
int fn_803EE5A4(u32* p_disk, const u8* p_param) {
    if (p_disk == 0) {
        return 1;
    }
    return lbl_80599680.inserted ? 0 : 6;
}

int pfd_sddrv_pread(u32* p_disk, u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    if (p_disk == 0 || p_buf == 0 || p_num_success == 0) {
        return 1;
    }
    return pfd_sddrv_physical_read(num_sector, p_buf, sector, lbl_80599680.bytesPerSector, p_num_success);
}

int pfd_sddrv_pwrite(u32* p_disk, const u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    if (p_disk == 0 || p_buf == 0 || p_num_success == 0) {
        return 1;
    }
    return pfd_sddrv_physical_write(num_sector, p_buf, sector, lbl_80599680.bytesPerSector, p_num_success);
}

int pfd_sddrv_unmount(u32* p_disk) {
    if (p_disk == 0) {
        return 1;
    }
    if (lbl_80599680.flags & 2) {
        lbl_80599680.flags &= ~2;
    }
    return 0;
}

// pfd_sddrv_finalize (the map name)
int fn_803EE67C(u32* p_disk) {
    int err;
    if (p_disk == 0) {
        return 1;
    }
    if (lbl_80599680.flags & 2) {
        lbl_80599680.flags &= ~2;
    }
    if (lbl_80599680.flags & 1) {
        err = ISD_UnregisterDeviceIntrHandler(lbl_80599680.deviceHandle);
        if (err != 0) {
            OSReport("WARNING Faild to UnregisterDeviceIntrHandler sd card [ret = %d]\n", err);
        }
        err = ISD_UnmountCard(lbl_80599680.deviceHandle);
        if (err != 0) {
            OSReport("WARNING Faild to unmount sd card [ret = %d]\n", err);
        }
        lbl_80599680.deviceHandle = 0;
    }
    lbl_80599680.flags &= ~1;
    lbl_80599680.inserted = 0;
    lbl_80599680.p_disk = 0;
    lbl_80599680.mediaChar = 0;
    return 0;
}

// pfd_sddrv_get_disk_info (the map name)
int fn_803EE760(u32* p_disk, SdDrvDiskInfo* p_info) {
    int status;
    int err;
    if (p_disk == 0 || p_info == 0) {
        return 1;
    }
    if (!(lbl_80599680.flags & 2)) {
        return 0xF;
    }
    if (lbl_80599680.removed != 0) {
        return 0xF;
    }
    if (lbl_80599680.inserted == 0) {
        return 6;
    }
    err = ISD_GetDeviceStatus(lbl_80599680.deviceHandle, &status);
    if (err != 0) {
        OSReport("ERR Failed to get sd card status. [ret = 0x%x]\n", err);
        return 0x15;
    }
    if (!(status & 1)) {
        OSReport("INFO Card not inserted! in pfd_sddrv_get_disk_info()\n");
        return 6;
    }
    if (status & 2) {
        OSReport("INFO Card removed! in pfd_sddrv_get_disk_info()\n");
        return 6;
    }
    if (!(status & 0x10000)) {
        OSReport("INFO SD card type is not memory. in pfd_sddrv_get_disk_info()\n");
        return 0x15;
    }
    p_info->mediaAttribute = 4;
    if (status & 4) {
        p_info->mediaAttribute |= 1;
    }
    err = fn_803EED98(&p_info->totalSectors, &p_info->bytesPerSector);
    if (err != 0) {
        OSReport("ERR Failed to read master boot sector. pfd_sddrv_get_disk_info()\n");
        return err;
    }
    p_info->cylinders = 0;
    p_info->heads = 0;
    p_info->sectorsPerTrack = 0;
    p_info->unk10 = 0;
    return 0;
}

// HYPOTHESIS: the head of the disk this driver serves.
struct fn_803EE8E0_obj {
    void* p_func;
    int ui_ext;
};

// pfd_sddrv_init_drv_tbl (the map name)
int fn_803EE8E0(struct fn_803EE8E0_obj* self, int ui_ext) {
    self->ui_ext = ui_ext;
    self->p_func = (void*)lbl_8041F3B8;
    return 0;
}

int pfd_sddrv_registar_callback(void* insert_cb, void* eject_cb) {
    lbl_805A12A0 = insert_cb;
    lbl_805A12A4 = eject_cb;
    return 0;
}

int pfd_sddrv_is_media_insert(void) {
    u8 mediaChar;
    if (lbl_80599680.flags & 1) {
        if (lbl_80599680.mediaChar == 0) {
            if (pfd_get_media_drv_char(lbl_80599680.p_disk, &mediaChar, 1) == 1) {
                lbl_80599680.mediaChar = mediaChar;
            }
        }
        if (lbl_80599680.inserted != 0) {
            fn_803D80C4(lbl_80599680.p_disk);
            return 1;
        }
        return 0;
    }
    return 0;
}

int pfd_sddrv_physical_read(u32 num_sector, u8* p_buf, u32 sector, u32 bps, u32* p_num_success) {
    u32 size;
    u32 addr;
    u32 i;
    int err;
    if (!(lbl_80599680.flags & 2)) {
        *p_num_success = 0;
        return 0xF;
    }
    if (lbl_80599680.removed != 0) {
        return 0xF;
    }
    size = num_sector * bps;
    if (size == 0) {
        *p_num_success = 0;
        return 1;
    }
    addr = sector * bps;
    *p_num_success = -1;
    if (((u32)p_buf & 0x1F) == 0) {
        if (lbl_80599680.inserted == 0) {
            *p_num_success = 0;
            return 6;
        }
        if (num_sector == 1) {
            err = ISD_ReadBlock(lbl_80599680.deviceHandle, addr, p_buf, size);
            if (err != 0) {
                OSReport("INFO Failed to read SD card1 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        } else {
            err = ISD_ReadMultiBlock(lbl_80599680.deviceHandle, addr, p_buf, size);
            if (err != 0) {
                OSReport("INFO Failed to read SD card2 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < num_sector; i++) {
            if (lbl_80599680.inserted == 0) {
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 6;
            }
            err = ISD_ReadBlock(lbl_80599680.deviceHandle, addr, lbl_805996E0, bps);
            if (err != 0) {
                OSReport("INFO Failed to read SD card3 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 0x15;
            }
            VFipf_memcpy(p_buf, lbl_805996E0, bps);
            p_buf += bps;
            addr += bps;
        }
    }
    *p_num_success = num_sector;
    return 0;
}

int pfd_sddrv_physical_write(u32 num_sector, const u8* p_buf, u32 sector, u32 bps, u32* p_num_success) {
    u32 size;
    u32 addr;
    u32 i;
    int err;
    if (!(lbl_80599680.flags & 2)) {
        *p_num_success = 0;
        return 0xF;
    }
    if (lbl_80599680.removed != 0) {
        return 0xF;
    }
    size = num_sector * bps;
    if (size == 0) {
        *p_num_success = 0;
        return 1;
    }
    addr = sector * bps;
    *p_num_success = -1;
    if (((u32)p_buf & 0x1F) == 0) {
        if (lbl_80599680.inserted == 0) {
            *p_num_success = 0;
            return 6;
        }
        if (num_sector == 1) {
            err = ISD_WriteBlock(lbl_80599680.deviceHandle, addr, p_buf, size);
            if (err != 0) {
                OSReport("INFO Failed to write SD card1 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        } else {
            err = ISD_WriteMultiBlock(lbl_80599680.deviceHandle, addr, p_buf, size);
            if (err != 0) {
                OSReport("INFO Failed to write SD card2 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < num_sector; i++) {
            if (lbl_80599680.inserted == 0) {
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 6;
            }
            VFipf_memcpy(lbl_805996E0, p_buf, bps);
            err = ISD_WriteBlock(lbl_80599680.deviceHandle, addr, lbl_805996E0, bps);
            if (err != 0) {
                OSReport("INFO Failed to write SD card3 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 0x15;
            }
            p_buf += bps;
            addr += bps;
        }
    }
    *p_num_success = num_sector;
    return 0;
}

// pfd_sddrv_get_total_sectors (the map name)
int fn_803EED98(u32* p_total_sectors, u16* p_bps) {
    u32 csd[4];
    u16 block_num; // block length in 512-byte sectors
    u16 block_len; // READ_BL_LEN, a power of two
    u16 size_mult; // C_SIZE_MULT
    u32 size;      // C_SIZE
    u32 num_block;
    if (lbl_80599680.inserted == 0) {
        return 6;
    }
    VFipf_memset(csd, 0, 0x10);
    if (fn_803CC360(lbl_80599680.deviceHandle, 9, csd, 0x10) != 0) {
        OSReport("ERR Failed to get CSD Info. pfd_sddrv_get_total_sectors()\n");
        return 0x15;
    }
    size = ((csd[2] & 3) << 10) | (csd[1] >> 22);
    size_mult = (csd[1] >> 7) & 7;
    block_len = (csd[2] >> 8) & 0xF;
    num_block = (size + 1) * (u16)(1 << (size_mult + 2));
    block_len = 9 > block_len ? 9 : block_len;
    block_len = block_len > 11 ? 11 : block_len;
    block_num = block_len - 9;
    block_num = 1 << block_num;
    *p_total_sectors = num_block * block_num;
    *p_bps = 0x200;
    return 0;
}

// HYPOTHESIS: a partition of the disk manager (pf_driver.c), only the fields used here.
typedef struct SdDrvPartition {
    u32 status;
    u32* p_disk;
    u8 unk8[0x20];
} SdDrvPartition;

typedef struct SdDrvPartitionManager {
    u8 unk0[0x61C];
    SdDrvPartition partition[26];
} SdDrvPartitionManager;

// HYPOTHESIS: a volume of the volume set (pf_volume.c), only the fields used here.
typedef struct SdDrvVolume {
    u8 unk0[0x1F8E];
    u8 drv_char;
    u8 unk1F8F[0x1FBC - 0x1F8F];
    SdDrvPartition* p_part;
    u8 unk1FC0[0x1FC8 - 0x1FC0];
} SdDrvVolume;

typedef struct SdDrvVolumeSet {
    u8 unk0[0xA0];
    SdDrvVolume volume[26];
} SdDrvVolumeSet;

extern SdDrvPartitionManager lbl_805639C0;
extern SdDrvVolumeSet lbl_805644C0;
extern int fn_803D8988(const SdDrvPartition* p_part);

u8 pfd_get_media_drv_char(u32* p_disk, u8* p_drv_char, u32 count) {
    u32 i;
    u8 found;
    u8* p_out;
    SdDrvPartition* p_part;
    s16 j;
    SdDrvVolume* p_vol;
    if (p_drv_char == 0 || count == 0) {
        return 0;
    }
    p_out = p_drv_char;
    found = 0;
    p_part = lbl_805639C0.partition;
    for (i = 0; i < 26; i++, p_part++) {
        if (fn_803D8988(p_part) != 0 && p_part->p_disk == p_disk) {
            p_vol = lbl_805644C0.volume;
            for (j = 0; j < 26; j++, p_vol++) {
                if (p_vol->p_part == p_part) {
                    found++;
                    *p_out++ = p_vol->drv_char;
                    if (found == count) {
                        break;
                    }
                }
            }
        }
        if (found == count) {
            break;
        }
    }
    return found;
}
