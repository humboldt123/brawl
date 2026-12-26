#include <types.h>
#include <FAT/pf2.h>
#include <FAT/sdiapi.h>
#include <revolution/OS.h>

// PrFile2's driver for the SD card slot.

// HYPOTHESIS: the disk and partition handles of pf_driver.c, as far as this driver reads them.
typedef struct SdPartition {
    u32 status;
    void* p_disk;
    u8 unk8[0x28 - 8];
} SdPartition;

extern struct {
    u8 unk0[0x61C];
    SdPartition partition[26];
} lbl_805639C0;

// HYPOTHESIS: the volume set (see pf_volapi.c); each volume knows its partition and drive letter.
typedef struct SdVolume {
    u8 unk0[0x1F8E];
    u8 drv_char;
    u8 unk1F8F[0x1FBC - 0x1F8F];
    SdPartition* p_part;
    u8 unk1FC0[8];
} SdVolume;

extern struct {
    u8 unk0[0xA0];
    SdVolume volume[26];
} lbl_805644C0;

typedef struct SdDisk SdDisk;

#define SDDRV_STATE_INIT 1
#define SDDRV_STATE_MOUNT 2
#define SDDRV_STATE_HOST_INIT 4

// HYPOTHESIS: driver state; the interrupt callbacks change it, so every use reloads it.
typedef struct SdDrvState {
    u32 flags;
    u32 block_size;
    ISDCard* p_card;
    SdDisk* p_disk;
    u32 is_inserted;
    u32 is_replaced;
    s8 drv_char;
    u8 unk19[7];
} SdDrvState;

#define DEVICE_STATUS_INSERTED 1
#define DEVICE_STATUS_REMOVED 2
#define DEVICE_STATUS_WRITE_PROTECTED 4
#define DEVICE_STATUS_MEMORY_CARD 0x10000

#define DEVICE_INTR_INSERT 1
#define DEVICE_INTR_REMOVAL 2

#define SD_BUFFER_SIZE 0x200

// pdm_disk_notify_media_eject, pdm_disk_notify_media_insert and pdm_part_is_opened (the map names)
extern void fn_803D80B0(SdDisk* p_disk);
extern void fn_803D80C4(SdDisk* p_disk);
extern int fn_803D8988(const SdPartition* p_part);

s32 fn_803EE1A0(SdDisk* p_disk);
s32 fn_803EE67C(SdDisk* p_disk);
s32 fn_803EE3E0(SdDisk* p_disk);
s32 pfd_sddrv_unmount(SdDisk* p_disk);
s32 fn_803EE5A4(SdDisk* p_disk);
s32 pfd_sddrv_pread(SdDisk* p_disk, u8* buf, u32 block, u32 num_block, u32* p_num_success);
s32 pfd_sddrv_pwrite(SdDisk* p_disk, const u8* buf, u32 block, u32 num_block, u32* p_num_success);
s32 fn_803EE760(SdDisk* p_disk, PDM_DISK_INFO* p_info);
s32 pfd_sddrv_physical_read(u32 num_block, u8* buf, u32 block, u32 block_size, u32* p_num_success);
s32 pfd_sddrv_physical_write(u32 num_block, const u8* buf, u32 block, u32 block_size, u32* p_num_success);
s32 fn_803EED98(u32* p_total_sectors, u16* p_bytes_per_sector);
u8 pfd_get_media_drv_char(SdDisk* p_disk, u8* p_drv_char, u32 max_count);
s32 fn_803EE098(s32 status, void* p_intr);

// The driver's function table, in the order of pf_driver.c's PF2_PDM_DRIVER.
static const struct {
    s32 (*init)(SdDisk* p_disk);
    s32 (*finalize)(SdDisk* p_disk);
    s32 (*mount)(SdDisk* p_disk);
    s32 (*unmount)(SdDisk* p_disk);
    s32 (*format)(SdDisk* p_disk);
    s32 (*physical_read)(SdDisk* p_disk, u8* buf, u32 block, u32 num_block, u32* p_num_success);
    s32 (*physical_write)(SdDisk* p_disk, const u8* buf, u32 block, u32 num_block, u32* p_num_success);
    s32 (*get_disk_info)(SdDisk* p_disk, PDM_DISK_INFO* p_info);
} sddrv_func = {
    fn_803EE1A0, fn_803EE67C, fn_803EE3E0, pfd_sddrv_unmount, fn_803EE5A4, pfd_sddrv_pread, pfd_sddrv_pwrite, fn_803EE760,
};

volatile SdDrvState sddrv_state;
ISDCard sddrv_card __attribute__((aligned(32)));
u8 sddrv_buffer[SD_BUFFER_SIZE] __attribute__((aligned(32)));
void (*insert_callback)(s8 drv_char) = NULL;
void (*eject_callback)(s8 drv_char) = NULL;
u32 device_intr __attribute__((aligned(32))) = 0;

// pfd_st_inter_callback (the map name)
s32 fn_803EDF84(s32 status, void* p_intr) {
    u8 drv_char;

    if ((status & DEVICE_INTR_INSERT) != DEVICE_INTR_INSERT) {
        return 0;
    }
    if (sddrv_state.p_card != NULL) {
        device_intr = DEVICE_INTR_REMOVAL;
        if (ISD_RegisterDeviceIntrHandler(sddrv_state.p_card, fn_803EE098, &device_intr) != 0) {
            OSReport("ERR:Failed to regist intr handler. pfd_st_inter_callback()\n");
        }
    }
    if (sddrv_state.p_disk != NULL) {
        if (sddrv_state.drv_char == 0) {
            if (pfd_get_media_drv_char(sddrv_state.p_disk, &drv_char, 1) == 1) {
                sddrv_state.drv_char = drv_char;
            }
        }
        fn_803D80C4(sddrv_state.p_disk);
        if (sddrv_state.drv_char != 0) {
            if (insert_callback != NULL) {
                insert_callback(sddrv_state.drv_char);
            }
        }
    }
    sddrv_state.is_inserted = 1;
    sddrv_state.is_replaced = 1;
    return 0;
}

// pfd_st_removal_callback (the map name)
s32 fn_803EE098(s32 status, void* p_intr) {
    u8 drv_char;

    if ((status & DEVICE_INTR_REMOVAL) != DEVICE_INTR_REMOVAL) {
        return 0;
    }
    sddrv_state.is_inserted = 0;
    if (sddrv_state.p_card != NULL) {
        device_intr = DEVICE_INTR_INSERT;
        if (ISD_RegisterDeviceIntrHandler(sddrv_state.p_card, fn_803EDF84, &device_intr) != 0) {
            OSReport("ERR:Failed to regist intr handler. pfd_st_removal_callback()\n");
        }
    }
    if (sddrv_state.p_disk != NULL) {
        if (sddrv_state.drv_char == 0) {
            if (pfd_get_media_drv_char(sddrv_state.p_disk, &drv_char, 1) == 1) {
                sddrv_state.drv_char = drv_char;
            }
        }
        fn_803D80B0(sddrv_state.p_disk);
        if (sddrv_state.drv_char != 0) {
            if (eject_callback != NULL) {
                eject_callback(sddrv_state.drv_char);
            }
        }
    }
    return 0;
}

// pfd_sddrv_init (the map name)
s32 fn_803EE1A0(SdDisk* p_disk) {
    ISDCard* p_card;
    u32 status;
    int err;
    SdDisk* none = NULL; // MATCH-ONLY: the original compares the handle with a register that holds 0

    if (p_disk == none) {
        return 1;
    }
    if (sddrv_state.flags & SDDRV_STATE_INIT) {
        OSReport("INFO SD Card driver is already initialize. pfd_sddrv_init()\n");
        if (p_disk != sddrv_state.p_disk) {
            return 11;
        }
        return 0;
    }
    if (!(sddrv_state.flags & SDDRV_STATE_HOST_INIT)) {
        sddrv_state.block_size = SD_BUFFER_SIZE;
        VFipf_memset(&sddrv_card, 0, sizeof(sddrv_card));
        if (ISD_InitCard() != 0) {
            OSReport("ERR:Failed to init SD Card Driver in pfd_sddrv_init()\n");
            return 0x15;
        }
        sddrv_state.flags |= SDDRV_STATE_HOST_INIT;
    }
    VFipf_memset(&sddrv_card, 0, sizeof(sddrv_card));
    p_card = &sddrv_card;
    err = ISD_MountCard(0, &p_card);
    if (err != 0) {
        OSReport("ERR SD card can not mount [ret = 0x%x]. pfd_sddrv_init()\n", err);
        return 0x15;
    }
    err = ISD_GetDeviceStatus(p_card, &status);
    if (err != 0) {
        OSReport("ERR Failed to get sd card status. [ret = 0x%x]\n", err);
        return 0x15;
    }
    if (status & DEVICE_STATUS_INSERTED) {
        sddrv_state.is_inserted = 1;
    }
    sddrv_state.p_card = p_card;
    if (sddrv_state.is_inserted) {
        device_intr = DEVICE_INTR_REMOVAL;
        err = ISD_RegisterDeviceIntrHandler(p_card, fn_803EE098, &device_intr);
        if (err != 0) {
            OSReport("ERR:Failed to regist intr handler1 [ret = 0x%x] pfd_sddrv_init()\n", err);
            ISD_UnmountCard(p_card);
            sddrv_state.p_card = NULL;
            return 0x15;
        }
    } else {
        device_intr = DEVICE_INTR_INSERT;
        err = ISD_RegisterDeviceIntrHandler(p_card, fn_803EDF84, &device_intr);
        if (err != 0) {
            OSReport("ERR:Failed to regist intr handler1 [ret = 0x%x] pfd_sddrv_init()\n", err);
            ISD_UnmountCard(p_card);
            sddrv_state.p_card = NULL;
            return 0x15;
        }
    }
    sddrv_state.p_disk = p_disk;
    sddrv_state.flags |= SDDRV_STATE_INIT;
    return 0;
}

// pfd_sddrv_mount (its messages)
s32 fn_803EE3E0(SdDisk* p_disk) {
    u32 count;
    int err;
    u32 ocr;
    u8 cid[16];
    u16 rca;

    if (p_disk == NULL) {
        return 1;
    }
    sddrv_state.is_replaced = 0;
    if (!sddrv_state.is_inserted) {
        return 6;
    }
    if (sddrv_state.flags & SDDRV_STATE_MOUNT) {
        OSReport("INFO sdcard alrady mounted. pfd_sddrv_mount()\n");
        return 0;
    }
    for (count = 0; count < 5; count++) {
        if (!sddrv_state.is_inserted) {
            return 6;
        }
        err = ISD_ResetDevice(sddrv_state.p_card);
        if (err == 0) {
            break;
        }
        OSReport("ERROR Failed to SD Card Reset [ret = 0x%x]. pfd_sddrv_mount()\n", err);
    }
    if (count == 5) {
        return 0x15;
    }
    if (sddrv_state.is_replaced) {
        return 6;
    }
    ocr = 0;
    if (ISD_ReadCardRegister(sddrv_state.p_card, 0x29, &ocr, sizeof(ocr)) != 0) {
        OSReport("ERR Failed to read OCR reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    VFipf_memset(cid, 0, sizeof(cid));
    if (ISD_ReadCardRegister(sddrv_state.p_card, 0xA, cid, sizeof(cid)) != 0) {
        OSReport("ERR Failed to read CID reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    rca = 0;
    if (ISD_ReadCardRegister(sddrv_state.p_card, 3, &rca, sizeof(rca)) != 0) {
        OSReport("ERR Failed to read RCA reg. pfd_sddrv_mount()\n");
        return 0x15;
    }
    sddrv_state.flags |= SDDRV_STATE_MOUNT;
    return 0;
}

// pfd_sddrv_format, from its place in the function table: cards are not formatted, only checked for.
s32 fn_803EE5A4(SdDisk* p_disk) {
    if (p_disk == NULL) {
        return 1;
    }
    if (!sddrv_state.is_inserted) {
        return 6;
    }
    return 0;
}

s32 pfd_sddrv_pread(SdDisk* p_disk, u8* buf, u32 block, u32 num_block, u32* p_num_success) {
    if (p_disk == NULL || buf == NULL || p_num_success == NULL) {
        return 1;
    }
    return pfd_sddrv_physical_read(num_block, buf, block, sddrv_state.block_size, p_num_success);
}

s32 pfd_sddrv_pwrite(SdDisk* p_disk, const u8* buf, u32 block, u32 num_block, u32* p_num_success) {
    if (p_disk == NULL || buf == NULL || p_num_success == NULL) {
        return 1;
    }
    return pfd_sddrv_physical_write(num_block, buf, block, sddrv_state.block_size, p_num_success);
}

s32 pfd_sddrv_unmount(SdDisk* p_disk) {
    if (p_disk == NULL) {
        return 1;
    }
    if (sddrv_state.flags & SDDRV_STATE_MOUNT) {
        sddrv_state.flags &= ~SDDRV_STATE_MOUNT;
    }
    return 0;
}

// pfd_sddrv_finalize (the map name)
s32 fn_803EE67C(SdDisk* p_disk) {
    int err;

    if (p_disk == NULL) {
        return 1;
    }
    if (sddrv_state.flags & SDDRV_STATE_MOUNT) {
        sddrv_state.flags &= ~SDDRV_STATE_MOUNT;
    }
    if (sddrv_state.flags & SDDRV_STATE_INIT) {
        err = ISD_UnregisterDeviceIntrHandler(sddrv_state.p_card);
        if (err != 0) {
            OSReport("WARNING Faild to UnregisterDeviceIntrHandler sd card [ret = %d]\n", err);
        }
        err = ISD_UnmountCard(sddrv_state.p_card);
        if (err != 0) {
            OSReport("WARNING Faild to unmount sd card [ret = %d]\n", err);
        }
        sddrv_state.p_card = NULL;
    }
    sddrv_state.flags &= ~SDDRV_STATE_INIT;
    sddrv_state.is_inserted = 0;
    sddrv_state.p_disk = NULL;
    sddrv_state.drv_char = 0;
    return 0;
}

// pfd_sddrv_get_disk_info (its messages)
s32 fn_803EE760(SdDisk* p_disk, PDM_DISK_INFO* p_info) {
    u32 status;
    int err;

    if (p_disk == NULL || p_info == NULL) {
        return 1;
    }
    if (!(sddrv_state.flags & SDDRV_STATE_MOUNT)) {
        return 15;
    }
    if (sddrv_state.is_replaced) {
        return 15;
    }
    if (!sddrv_state.is_inserted) {
        return 6;
    }
    err = ISD_GetDeviceStatus(sddrv_state.p_card, &status);
    if (err != 0) {
        OSReport("ERR Failed to get sd card status. [ret = 0x%x]\n", err);
        return 0x15;
    }
    if (!(status & DEVICE_STATUS_INSERTED)) {
        OSReport("INFO Card not inserted! in pfd_sddrv_get_disk_info()\n");
        return 6;
    }
    if (status & DEVICE_STATUS_REMOVED) {
        OSReport("INFO Card removed! in pfd_sddrv_get_disk_info()\n");
        return 6;
    }
    if (!(status & DEVICE_STATUS_MEMORY_CARD)) {
        OSReport("INFO SD card type is not memory. in pfd_sddrv_get_disk_info()\n");
        return 0x15;
    }
    p_info->media_attr = 4;
    if (status & DEVICE_STATUS_WRITE_PROTECTED) {
        p_info->media_attr |= 1;
    }
    err = fn_803EED98((u32*)&p_info->total_sectors, &p_info->bytes_per_sector);
    if (err != 0) {
        OSReport("ERR Failed to read master boot sector. pfd_sddrv_get_disk_info()\n");
        return err;
    }
    p_info->cylinders = 0;
    p_info->heads = 0;
    p_info->sectors_per_track = 0;
    p_info->format_param = NULL;
    return 0;
}

// Fills in the driver slot of a disk that is being opened (PF2_PDM_INIT_DISK's function).
typedef struct SdDriverSlot {
    const void* p_driver;
    u32 driver_param;
} SdDriverSlot;

s32 fn_803EE8E0(SdDriverSlot* p_slot, u32 param) {
    p_slot->driver_param = param;
    p_slot->p_driver = &sddrv_func;
    return 0;
}

int pfd_sddrv_registar_callback(void (*insert_cb)(s8 drv_char), void (*eject_cb)(s8 drv_char)) {
    insert_callback = insert_cb;
    eject_callback = eject_cb;
    return 0;
}

s32 pfd_sddrv_is_media_insert(void) {
    u8 drv_char;

    if (sddrv_state.flags & SDDRV_STATE_INIT) {
        if (sddrv_state.drv_char == 0) {
            if (pfd_get_media_drv_char(sddrv_state.p_disk, &drv_char, 1) == 1) {
                sddrv_state.drv_char = drv_char;
            }
        }
        if (sddrv_state.is_inserted) {
            fn_803D80C4(sddrv_state.p_disk);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 pfd_sddrv_physical_read(u32 num_block, u8* buf, u32 block, u32 block_size, u32* p_num_success) {
    u32 address;
    u32 size;
    u32 i;
    int err;

    if (!(sddrv_state.flags & SDDRV_STATE_MOUNT)) {
        *p_num_success = 0;
        return 15;
    }
    if (sddrv_state.is_replaced) {
        return 15;
    }
    size = num_block * block_size;
    if (size == 0) {
        *p_num_success = 0;
        return 1;
    }
    address = block * block_size;
    *p_num_success = -1;
    if (((u32)buf & 0x1F) == 0) {
        if (!sddrv_state.is_inserted) {
            *p_num_success = 0;
            return 6;
        }
        if (num_block == 1) {
            err = ISD_ReadBlock(sddrv_state.p_card, address, buf, size);
            if (err != 0) {
                OSReport("INFO Failed to read SD card1 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        } else {
            err = ISD_ReadMultiBlock(sddrv_state.p_card, address, buf, size);
            if (err != 0) {
                OSReport("INFO Failed to read SD card2 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < num_block; i++) {
            if (!sddrv_state.is_inserted) {
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 6;
            }
            err = ISD_ReadBlock(sddrv_state.p_card, address, sddrv_buffer, block_size);
            if (err != 0) {
                OSReport("INFO Failed to read SD card3 [ret = 0x%x] pfd_sddrv_physical_read()\n", err);
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 0x15;
            }
            VFipf_memcpy(buf, sddrv_buffer, block_size);
            buf += block_size;
            address += block_size;
        }
    }
    *p_num_success = num_block;
    return 0;
}

s32 pfd_sddrv_physical_write(u32 num_block, const u8* buf, u32 block, u32 block_size, u32* p_num_success) {
    u32 address;
    u32 size;
    u32 i;
    int err;

    if (!(sddrv_state.flags & SDDRV_STATE_MOUNT)) {
        *p_num_success = 0;
        return 15;
    }
    if (sddrv_state.is_replaced) {
        return 15;
    }
    size = num_block * block_size;
    if (size == 0) {
        *p_num_success = 0;
        return 1;
    }
    address = block * block_size;
    *p_num_success = -1;
    if (((u32)buf & 0x1F) == 0) {
        if (!sddrv_state.is_inserted) {
            *p_num_success = 0;
            return 6;
        }
        if (num_block == 1) {
            err = ISD_WriteBlock(sddrv_state.p_card, address, buf, size);
            if (err != 0) {
                OSReport("INFO Failed to write SD card1 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        } else {
            err = ISD_WriteMultiBlock(sddrv_state.p_card, address, buf, size);
            if (err != 0) {
                OSReport("INFO Failed to write SD card2 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                *p_num_success = 0;
                return 0x15;
            }
        }
    } else {
        for (i = 0; i < num_block; i++) {
            if (!sddrv_state.is_inserted) {
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 6;
            }
            VFipf_memcpy(sddrv_buffer, (void*)buf, block_size);
            err = ISD_WriteBlock(sddrv_state.p_card, address, sddrv_buffer, block_size);
            if (err != 0) {
                OSReport("INFO Failed to write SD card3 [ret = 0x%x] pfd_sddrv_physical_write()\n", err);
                if (i != 0) {
                    *p_num_success = i;
                    return 0;
                }
                *p_num_success = 0;
                return 0x15;
            }
            buf += block_size;
            address += block_size;
        }
    }
    *p_num_success = num_block;
    return 0;
}

// pfd_sddrv_get_total_sectors (its message): the capacity from the CSD register, in 512 byte sectors.
s32 fn_803EED98(u32* p_total_sectors, u16* p_bytes_per_sector) {
    u32 csd[4];
    u16 mult;
    u16 read_bl_len;
    u32 block_count;
    u32 c_size;

    if (!sddrv_state.is_inserted) {
        return 6;
    }
    VFipf_memset(csd, 0, sizeof(csd));
    if (ISD_ReadCardRegister(sddrv_state.p_card, 9, csd, sizeof(csd)) != 0) {
        OSReport("ERR Failed to get CSD Info. pfd_sddrv_get_total_sectors()\n");
        return 0x15;
    }
    read_bl_len = (csd[2] >> 8) & 0xF;
    c_size = (csd[2] & 3) << 10 | csd[1] >> 22;
    mult = 1 << (((csd[1] >> 7) & 7) + 2);
    block_count = (c_size + 1) * mult;
    read_bl_len = read_bl_len < 9 ? 9 : read_bl_len;
    read_bl_len = read_bl_len > 11 ? 11 : read_bl_len;
    read_bl_len = read_bl_len - 9;
    *p_total_sectors = block_count * (u16)(1 << read_bl_len);
    *p_bytes_per_sector = 0x200;
    return 0;
}

// Collects the drive letters mounted on a disk; returns how many there are.
u8 pfd_get_media_drv_char(SdDisk* p_disk, u8* p_drv_char, u32 max_count) {
    u32 i;
    u16 j;
    u8 count;
    u8* p_out;
    SdVolume* p_vol;
    SdPartition* p_part;

    if (p_drv_char == NULL || max_count == 0) {
        return 0;
    }
    p_out = p_drv_char;
    p_part = lbl_805639C0.partition;
    count = 0;
    for (i = 0; i < 26; i++, p_part++) {
        if (fn_803D8988(p_part) && p_part->p_disk == p_disk) {
            p_vol = lbl_805644C0.volume;
            for (j = 0; j < 26; j++, p_vol++) {
                if (p_vol->p_part == p_part) {
                    count++;
                    *p_out++ = p_vol->drv_char;
                    if (count == max_count) {
                        break;
                    }
                }
            }
        }
        if (count == max_count) {
            break;
        }
    }
    return count;
}
