#include <types.h>
#include <FAT/pf2.h>
#include <revolution/FA/FA.h>
#include <FAT/fa_api.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
// HYPOTHESIS: per drive letter ('A'..'Z'): the opened disk and the partition handle of the attached drive.
void* lbl_80597FB0[26] = { 0 };
void* lbl_80598018[26] = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
// HYPOTHESIS: FAInit state flags: PrFile2 initialized, FAInit running, volume layer initialized.
int lbl_805A1268 = 0;
int lbl_805A126C = 0;
int lbl_805A1270[2] = { 0 };

// Function bodies below are derived from https://github.com/jj-link/brawl.

// HYPOTHESIS: disk driver table entry: the driver's table initializer and its extension argument.
typedef struct FaInitDisk {
    void* init_drv_tbl;
    u32 ui_ext;
} FaInitDisk;

extern void fn_803EE8E0(void);          // the SD card driver's table initializer (pfd_sddrv.c)
extern void fa_nanddrv_init_drv_tbl(void); // the NAND driver's table initializer (pfd_nand.c)

// Device kinds 0 (SD card) and 2 (NAND); kind 1 has no driver.
FaInitDisk lbl_80493088[3] = {
    { (void*)fn_803EE8E0, 0 },
    { NULL, 0 },
    { (void*)fa_nanddrv_init_drv_tbl, 0 },
};

// the disk driver table and its entry count
struct {
    FaInitDisk* tbl;
    u32 count;
} lbl_8059FF10 = { lbl_80493088, 3 };

// HYPOTHESIS: drive table of an attached drive (the same layout pf_volapi.c's PFVOL_attach reads).
typedef struct FaDrvTbl {
    void* p_part;
    void* cache;
    s8 drive;
    u8 stat;
} FaDrvTbl;

extern void* memcpy(void*, const void*, unsigned long);
extern int pdm_open_disk(void* p_vol, u32* p_result);
extern int pdm_open_partition(void* p_vol, const u8* param, u32* p_result);
extern int fn_803EB528(s32* drv_list, void* dev);
extern int pfd_sddrv_is_media_insert(void);

// HYPOTHESIS: attaches a drive: kinds 0..2 open the disk and partition of that device first, kind 3 takes the
// partition already in the table; kind 2 additionally copies a 0x4E byte device description plus its parameter.
// The caller passes the drive table (gfFileIo's lbl_80494928).
int fn_803EBC54(u32 kind, const void* dev, u32 devParam, FaDrvTbl* drv) {
    u32 disk;
    FaDrvTbl* list[2];
    u8 devCopy[0x58];
    int idx;

    if (kind >= 4) {
        return -2;
    }
    if (drv == NULL) {
        return -2;
    }
    if (kind == 2 && dev == NULL) {
        return -2;
    }
    if (kind == 3 && drv->p_part == NULL) {
        return -2;
    }
    if (kind <= 2) {
        if (pdm_open_disk(lbl_8059FF10.tbl + (u8)kind, &disk) != 0) {
            return -1;
        }
        if (pdm_open_partition((void*)disk, NULL, (u32*)drv) != 0) {
            return -1;
        }
    }
    list[0] = drv;
    list[1] = NULL;
    if (kind == 2) {
        // BYTES: the 0x4E byte device record is followed by its parameter word at +0x50 (the layout fn_803EB528 reads).
        memcpy(devCopy, dev, 0x4E);
        *(u32*)(devCopy + 0x50) = devParam;
    }
    if ((kind == 2 ? fn_803EB528((s32*)list, devCopy) : fn_803EB528((s32*)list, NULL)) != 0) {
        return -1;
    }
    idx = drv->drive - 'A';
    if (kind <= 2) {
        lbl_80597FB0[idx] = (void*)disk;
        lbl_80598018[idx] = drv->p_part;
        if (kind == 0 && pfd_sddrv_is_media_insert() != 0) {
            list[0]->stat |= 0x10;
        }
    } else {
        lbl_80597FB0[idx] = NULL;
        lbl_80598018[idx] = NULL;
    }
    return 0;
}

FACallbacks lbl_80598080 = { 0 };

// TODO: clean up, give variables real names
int FAClosedir(FAHandle* handle) {
    int err = fn_803EB5D8(handle);

    if (err != 0) {
        return -1;
    }
    return 0;
}

int FAErrnum(void) {
    int err = fn_803EB5FC();

    if (err == 5) {
        return 5;
    }
    if (err == 0) {
        return 0;
    }
    return err;
}

// TODO: clean up, give variables real names
int FAFclose(FAHandle* handle) {
    int err = fn_803EB620(handle);

    if (err != 0) {
        return -1;
    }
    return 0;
}

extern FAHandle* fn_803EB644(const char*, const char*);

// TODO: clean up, give variables real names
FAHandle* FAFopen(const char* filepath, const char* mode) {
    FAHandle* handle = fn_803EB644(filepath, mode);
    if (handle == NULL)
        return NULL;
    return handle;
}

int FAFread(void* dest, size_t size, size_t num, FAHandle* handle) {
    return fn_803EB6E0(dest, size, num, handle);
}

// TODO: clean up, give variables real names
int FAFseek(FAHandle* handle, int offset, int mode) {
    int err = fn_803EB708(handle, offset, mode);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
int FAFsfirst(const char* pattern, int filter, FAEntryInfo* ret) {
    int err = fn_803EB72C(pattern, filter, ret);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
int FAFsnext(FAEntryInfo* ret) {
    int err = fn_803EB7A0(ret);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
int FAFstat(const char* filepath, FAStat* st) {
    int err = fn_803EB7C4(filepath, st);

    if (err != 0) {
        return -1;
    }
    return 0;
}

int FAFwrite(void* buffer, size_t size, size_t num, FAHandle* handle) {
    return fn_803EB824(buffer, size, num, handle);
}

int FAGetdev(s8 drv_char, PF2_DEV_INF* dev_inf) {
    int err = fn_803EB84C(drv_char, dev_inf);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// HYPOTHESIS: the volume layer initializer of the FA PrFile2 copy (pf_volume.c), called with two null arguments.
extern int fn_803D72BC(void* config, void* param);

// HYPOTHESIS: name from the FA API order (between FAGetdev and FAIsWriteProtected); initializes the volume layer and
// PrFile2 once.
int FAInit(void* config) {
    int err;
    if (lbl_805A126C == 1) {
        return -1;
    }
    lbl_805A126C = 1;
    if (lbl_805A1270[0] == 0) {
        err = fn_803D72BC(NULL, NULL);
        lbl_805A1270[0] = err == 0;
        if (err != 0) {
            lbl_805A126C = 0;
            return -1;
        }
    }
    if (lbl_805A1268 == 0) {
        err = fn_803EB874(config, NULL);
        lbl_805A1268 = err == 0;
        if (err == -1) {
            lbl_805A126C = 0;
            return -1;
        }
    }
    lbl_805A126C = 0;
    return 0;
}

int FAIsWriteProtected(s8 arg0) {
    int result = fn_803EB8B4(arg0);
    if (result != 0 && result != 1) {
        result = -1;
    }
    return result;
}

int FAMkdir(const char* path) {
    int err = fn_803EB8F8(path);

    if (err != 0) {
        return -1;
    }
    return 0;
}

int FAMount(s8 drv_char) {
    int err = fn_803EB948(drv_char);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
FAHandle* FAOpendir(const char* path) {
    FAHandle* dir = fn_803EB970(path);

    if (dir == NULL) {
        dir = NULL;
    }
    return dir;
}

int FARegistCB(int mode, void (*insert_cb)(s8 drv_char), void (*eject_cb)(s8 drv_char)) {
    int result;

    switch (mode) {
    case 0:
        lbl_80598080.unk0 = insert_cb;
        lbl_80598080.unk4 = eject_cb;
        result = pfd_sddrv_registar_callback(FANotifySDInsert, FANotifySDEject);
        break;
    default:
        return -2;
    }
    return -(int)((u32)(-result | result) >> 31);
}

void FANotifySDInsert(s8 drv_char) {
    if (lbl_80598080.unk0) {
        lbl_80598080.unk0(drv_char);
    }
}

void FANotifySDEject(s8 drv_char) {
    if (lbl_80598080.unk4 == NULL) {
        return;
    }
    lbl_80598080.unk4(drv_char);
}

// TODO: clean up, give variables real names
int FARemove(const char* filepath) {
    int err = fn_803EB9C8(filepath);

    if (err != 0) {
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
int fn_803EC22C(s8 drv_char) {
    int result = fn_803EBA18(drv_char);

    if (result == -1) {
        return -1;
    } else if (result == 1) {
        return 1;
    } else {
        if (result != 0) {
            return -1;
        }
        return 0;
    }
}
