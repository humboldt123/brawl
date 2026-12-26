#include <types.h>
#include <revolution/NAND/nand.h>
#include <revolution/OS/OSSemaphore.h>
#include <ogws/revolution/VF/vf_struct.h>

#define SWAP16(v) ((u16)((((v) & 0xFF) << 8) | (((v) >> 8) & 0xFF)))
#define SWAP32(v) ((((v) << 24) | (((v) << 8) & 0xFF0000)) | (((v) >> 24) | (((v) >> 8) & 0xFF00)))

// NAND calls the included nand.h does not declare (the SDK's NANDCore / NANDOpenClose prototypes).
s32 NANDCreateDir(const char* path, u8 perm, u8 attr);
s32 NANDOpen(const char* path, NANDFileInfo* info, u8 mode);
s32 NANDChangeDir(const char* path);

// HYPOTHESIS: entry of the NAND file table (23 entries of 0xF0 bytes) relating a disk to its NAND file.
typedef struct FaNandDskFile {
    void* disk;
    char path[0x50];
    u32 size;
    NANDFileInfo info;
    u32 flags;
    u8 _pad[0xEC - 0xE8];
    s32 last_error; // HYPOTHESIS: last NAND error of this disk, stored by the physical read/write paths.
} FaNandDskFile;

// The NAND driver's function table (defined at the end of the file, after its functions).
extern const struct PDM_FUNCTBL lbl_8041F398;

typedef struct FaDiskTbl {
    const void* p_func;
    u32 ui_ext;
} FaDiskTbl;

// HYPOTHESIS: file-local state, zero-initialized .bss of this unit: the NAND directory path, the table of disk files
// and the semaphore guarding the table (the map names them lbl_80598098, lbl_805980D8 and the semaphore tail).
static u8 lbl_80598098[0x40] __attribute__((aligned(8))) = { 0 };
// No aligned() attribute here: with it CWCC keeps `(i == 0x17) ? -0x16 : 0` as branches, the original is branch-free.
static FaNandDskFile lbl_805980D8[0x17] = { 0 };
// the create info of the semaphore guarding the file table (the layout of pf2.h's PFK_SEMAPHORE_INFO) and the semaphore itself
static struct {
    u32 initial;
    u32 max;
    OSSemaphore* sem;
} lbl_80599668 = { 0 };
static OSSemaphore lbl_80599674 = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
s32 lbl_805A1278 = 0; // set once the file table and its semaphore are initialized
s32 lbl_805A127C = 0;
s32 lbl_805A1280 = 0;
// The 0x1C bytes after lbl_805A1280 up to 0x805A12A0 are link padding: the next unit's (pfd_sddrv) .sbss is
// 32-byte aligned, so nothing of this unit lives there.

// pfk_get_semaphore (the map name); pf2.h calls it by this stand-in name.
extern s32 fn_803EC3D4(s32 resource);
// pfk_release_semaphore (the map name); pf2.h calls it by this stand-in name.
extern s32 fn_803EC418(s32 resource);
s32 fa_nanddrv_CreateNANDFileForDsk(FaNandDskFile* file);
s32 fn_803EC6E8(u8* arg0);
s32 fn_803EC8F0(u8* buf, u32* p_data_sectors);
s32 fn_803ECB5C(u8* vol, u8* buf, s32* outType, s32 sectors);
s32 fa_nanddrv_BuildUpFSInfoSector(u8* buf);
void* VFipf_memset(void* dst, int ch, size_t n);
u32 VFipf_strlen(const char* s);
s32 VFipf_strcmp(const char* s1, const char* s2);
char* VFipf_strcpy(char* dst, const char* src);
s32 pfk_create_semaphore(void* info); // pfk_create_semaphore

s32 fa_nanddrv_physical_read(u32 num_blocks, u8* buf, u32 block, u32 bps, u32* p_num_success, void* p_disk);
s32 fa_nanddrv_physical_write(u32 num_blocks, const u8* buf, u32 block, u32 bps, u32* p_num_success, void* p_disk);

// TODO: clean up, give variables real names
/* jj_803ECFB8 */
extern int NANDInit(void);
extern int NANDGetCurrentDir(void*);
extern void fn_803D80C4(void*);

void* VFipf_memcpy(void* dst, const void* src, u32 length);

// HYPOTHESIS: static helper of the original (inlined at every call); the callers' register use needs it.
static s32 fa_nanddrv_GetDskFile(void* p_disk, FaNandDskFile** pp) {
    u16 i;
    for (i = 0; i < 0x17; i++) {
        if (lbl_805980D8[i].disk == p_disk) {
            *pp = &lbl_805980D8[i];
            break;
        }
    }
    return (i == 0x17) ? -0x16 : 0;
}

// HYPOTHESIS: static helper of the original (inlined at every call); the callers' register use needs it.
static void fa_nanddrv_SetLastError(void* p_disk, s32 err) {
    u16 i;
    for (i = 0; i < 0x17; i++) {
        if (lbl_805980D8[i].disk == p_disk) {
            lbl_805980D8[i].last_error = err;
            break;
        }
    }
}

// HYPOTHESIS: static helper of the original (inlined); clears the disk's last error, -0x16 when the disk has no entry.
static s32 fa_nanddrv_ClearLastError(void* p_disk) {
    u16 i;
    for (i = 0; i < 0x17; i++) {
        if (lbl_805980D8[i].disk == p_disk) {
            lbl_805980D8[i].last_error = 0;
            break;
        }
    }
    return (i == 0x17) ? -0x16 : 0;
}

int fn_803ECFB8(void* arg0);
s32 fa_nanddrv_finalize(void* p_disk);
s32 fa_nanddrv_mount(void* p_disk);
s32 fa_nanddrv_unmount(void* p_disk);
s32 fa_nanddrv_format(void* p_disk);
s32 fa_nanddrv_pread(u32* p_disk, u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success);
s32 fa_nanddrv_pwrite(u32* p_disk, const u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success);
s32 fa_nanddrv_get_disk_info(void* p_disk, PDM_DISK_INFO* p_disk_info);

// The driver functions in the order of PDM_FUNCTBL (init, finalize, mount, unmount, format, physical read and write,
// disk info); fa_nanddrv_init_drv_tbl hands this table to the disk.
const struct PDM_FUNCTBL lbl_8041F398 = {
    (long (*)(struct PDM_DISK*))fn_803ECFB8,
    (long (*)(struct PDM_DISK*))fa_nanddrv_finalize,
    (long (*)(struct PDM_DISK*))fa_nanddrv_mount,
    (long (*)(struct PDM_DISK*))fa_nanddrv_unmount,
    (long (*)(struct PDM_DISK*, unsigned char*))fa_nanddrv_format,
    (long (*)(struct PDM_DISK*, unsigned char*, unsigned long, unsigned long, unsigned long*))fa_nanddrv_pread,
    (long (*)(struct PDM_DISK*, unsigned char*, unsigned long, unsigned long, unsigned long*))fa_nanddrv_pwrite,
    (long (*)(struct PDM_DISK*, struct PDM_DISK_INFO*))fa_nanddrv_get_disk_info,
};

s32 fa_nanddrv_RelateNANDFileToDsk(void* p_disk, FaNandDskFile* file, int create) {
    s32 result = NANDChangeDir((const char*)lbl_80598098);
    if (result != 0) {
        return result;
    }
    if (file->flags & 4) {
        result = 0;
    } else {
        result = NANDOpen(file->path, &file->info, 3);
    }
    if (create != 0) {
        result = -0xc;
    }
    switch (result) {
    case -0xc:
        result = fa_nanddrv_CreateNANDFileForDsk(file);
        if (result == 0) {
            file->disk = p_disk;
        }
        break;
    case 0:
        file->disk = p_disk;
        result = 0;
        break;
    }
    return result;
}

s32 fa_nanddrv_CreateNANDFileForDsk(FaNandDskFile* file) {
    // NANDWrite needs 32-byte aligned sources.
    u8 zeros[0x200] __attribute__((aligned(32)));
    u8 boot[0x200] __attribute__((aligned(32)));
    u8 fsinfo[0x200] __attribute__((aligned(32)));
    s32 result;
    u32 remaining;
    s32 type;
    s32 sectors;

    result = fn_803EC6E8((u8*)file);
    if (result != 0) {
        return result;
    }
    VFipf_memset(boot, 0, 0x200);
    sectors = 0;
    fn_803ECB5C((u8*)file, boot, &type, 0);
    if (type != fn_803EC8F0(boot, (u32*)&sectors)) {
        fn_803ECB5C((u8*)file, boot, &type, sectors);
    }
    result = NANDWrite(&file->info, boot, 0x200);
    if (result < 0) {
        NANDClose(&file->info);
        NANDDelete(file->path);
        return result;
    }
    remaining = file->size - 0x200;
    if (type == 2) {
        fa_nanddrv_BuildUpFSInfoSector(fsinfo);
        result = NANDWrite(&file->info, fsinfo, 0x200);
        if (result < 0) {
            NANDClose(&file->info);
            NANDDelete(file->path);
            return result;
        }
        remaining -= 0x200;
    }
    VFipf_memset(zeros, 0, 0x200);
    while (remaining >= 0x200) {
        result = NANDWrite(&file->info, zeros, 0x200);
        if (result < 0) {
            NANDClose(&file->info);
            NANDDelete(file->path);
            return result;
        }
        remaining -= 0x200;
    }
    if (remaining != 0) {
        result = NANDWrite(&file->info, zeros, remaining);
        if (result < 0) {
            NANDClose(&file->info);
            NANDDelete(file->path);
            return result;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
/* jj_803EC6E8 */


// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
s32 fn_803EC6E8(u8 *arg0)
{
    u8 sp8[0x10];
    u16 n;
    u8 *p;
    u16 total;
    u8 *dst;
    s32 r;
    s32 t;

    n = 0;
    total = 0;
    if (*(u32 *)(arg0 + 0xE4) & 4) {
        return 0;
    }
    p = arg0 + 4;
    VFipf_memset(sp8, 0, 0x10);
    dst = sp8;
    for (;;) {
        switch ((s8)*p) {
        case 47:
            if (n == 0) {
                if (total == 0) {
                    r = NANDChangeDir("/");
                    if (r != 0) {
                        return r;
                    }
                }
                p++;
                goto copy;
            }
            if ((s8)p[1] == 0) {
                if (n > 0xC) {
                    return -0x14;
                }
                r = NANDCreate((const char*)sp8, 0x30, 0);
                if (r != 0 && r != -6) {
                    goto done;
                }
                NANDOpen((const char*)sp8, (NANDFileInfo*)(arg0 + 0x58), 3);
                return NANDChangeDir((const char*)lbl_80598098);
            }
            if (n > 0xB) {
                return -0x14;
            }
            if (VFipf_strcmp((const char*)sp8, "..") != 0) {
                r = NANDCreateDir((const char*)sp8, 0x30, 0);
            } else {
                r = 0;
            }
            if (r == 0 || r == -6 || r == -1) {
                t = NANDChangeDir((const char*)sp8);
                if (t != 0) {
                    return t;
                }
            } else {
                return r;
            }
            p++;
            VFipf_memset(sp8, 0, 0x10);
            dst = sp8;
            n = 0;
            goto copy;
        case 0:
            if (n > 0xC) {
                return -0x14;
            }
            r = NANDCreate((const char*)sp8, 0x30, 0);
            if (r != 0 && r != -6) {
                goto done;
            }
            NANDOpen((const char*)sp8, (NANDFileInfo*)(arg0 + 0x58), 3);
            return NANDChangeDir((const char*)lbl_80598098);
        default:
        copy:
            *dst = *p;
            n++;
            total++;
            p++;
            dst++;
            break;
        }
    }
done:
    return r;
}
#undef lbl_805A127C

// HYPOTHESIS: little-endian 16-bit load; the original macro checks the alignment of one address but
// reads the aligned halfword at another, and has no outer parentheses (the root entry count relies on it).
#define LD_LE16_AT(p, q) ((u32)(p) & 1) ? (u16)((p)[0] | ((p)[1] << 8)) : (u16)(((*(u16*)(q) >> 8) & 0xFF) | ((*(u16*)(q) << 8) & 0xFF00))
#define LD_LE32(p) SWAP32(*(u32*)(p))

// fa_nanddrv_VerifyBPB (the map name)
s32 fn_803EC8F0(u8* buf, u32* p_data_sectors) {
    u8 sector_shift;
    u8 cluster_shift;
    u16 bps;
    u16 spc;
    u16 root_sectors;
    u32 fat_size;
    u32 data_start;
    u32 total;
    u32 data_sectors;
    u32 clusters;
    s32 type;

    sector_shift = 0;
    for (bps = 0x200; (bps >>= 1) != 0; sector_shift++) {
    }
    cluster_shift = 0;
    for (spc = 1; (spc >>= 1) != 0; cluster_shift++) {
    }
    root_sectors = ((LD_LE16_AT(buf + 0x11, buf + 0x12) << 5) + 0x1FF) >> sector_shift;
    fat_size = (u16)(LD_LE16_AT(buf + 0x16, buf + 0x16));
    if (fat_size == 0) {
        fat_size = LD_LE32(buf + 0x24);
    }
    data_start = root_sectors + (fat_size << 1) + 1;
    total = LD_LE16_AT(buf + 0x13, buf + 0x14);
    if (total == 0) {
        total = LD_LE32(buf + 0x20);
    }
    data_sectors = total - data_start;
    *p_data_sectors = data_sectors;
    clusters = data_sectors >> cluster_shift;
    if (clusters < 0xFF5) {
        return 0;
    }
    type = 2;
    if (clusters < 0xFFF5) {
        type = 1;
    }
    return type;
}


s32 fa_nanddrv_BuildUpFSInfoSector(u8* buf) {
    VFipf_memset(buf, 0, 0x200);
    if ((u32)buf & 3) {
        buf[0] = 0x52;
        buf[0x1] = 0x52;
        buf[0x2] = 0x61;
        buf[0x3] = 0x41;
    } else {
        *(u32*)buf = 0x52526141;
    }
    if ((u32)(buf + 0x1e4) & 3) {
        buf[0x1e4] = 0x72;
        buf[0x1e5] = 0x72;
        buf[0x1e6] = 0x41;
        buf[0x1e7] = 0x61;
    } else {
        *(u32*)(buf + 0x1e4) = 0x72724161;
    }
    if ((u32)(buf + 0x1e8) & 3) {
        buf[0x1e8] = 0xff;
        buf[0x1e9] = 0xff;
        buf[0x1ea] = 0xff;
        buf[0x1eb] = 0xff;
    } else {
        *(u32*)(buf + 0x1e8) = 0xffffffff;
    }
    if ((u32)(buf + 0x1ec) & 3) {
        buf[0x1ec] = 0xff;
        buf[0x1ed] = 0xff;
        buf[0x1ee] = 0xff;
        buf[0x1ef] = 0xff;
    } else {
        *(u32*)(buf + 0x1ec) = 0xffffffff;
    }
    if ((u32)(buf + 0x1fc) & 3) {
        buf[0x1fc] = 0x0;
        buf[0x1fd] = 0x0;
        buf[0x1fe] = 0x55;
        buf[0x1ff] = 0xaa;
    } else {
        *(u32*)(buf + 0x1fc) = 0x55aa;
    }
    return 0;
}

// TODO: clean up, give variables real names
/* jj_803ECB5C */


// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
s32 fn_803ECB5C(u8* vol, u8* buf, s32* outType, s32 sectors)
{
    u32 nsec;
    u32 spf;
    s32 type;
    u32 tmp;

    if (sectors != 0) {
        nsec = sectors;
    } else {
        nsec = *(u32*)(vol + 0x54) >> 9;
    }

    if (nsec < 0xFF5) {
        type = 0;
        spf = ((((nsec << 2) - nsec) >> 1) + 0x1FF) >> 9;
    } else if (nsec < 0xFFF5) {
        type = 1;
        spf = ((nsec << 1) + 0x1FF) >> 9;
    } else {
        type = 2;
        spf = ((nsec << 2) + 0x1FF) >> 9;
    }

    VFipf_memset(buf, 0, 0x200);

    buf[0] = 0xEB;
    buf[2] = 0x90;
    buf[0x1FE] = 0x55;
    buf[0x1FF] = 0xAA;

    if ((u32)(buf + 0x18) & 1) {
        buf[0x18] = 0x3F;
        buf[0x19] = 0;
    } else {
        *(u16*)(buf + 0x18) = 0x3F00;
    }
    if ((u32)(buf + 0x1A) & 1) {
        buf[0x1A] = 0xFF;
        buf[0x1B] = 0;
    } else {
        *(u16*)(buf + 0x1A) = 0xFF00;
    }
    if ((u32)(buf + 0xB) & 1) {
        buf[0xB] = 0;
        buf[0xC] = 2;
    } else {
        *(u16*)(buf + 0xC) = 2;
    }
    buf[0xD] = 1;
    if ((u32)(buf + 0xE) & 1) {
        buf[0xE] = 1;
        buf[0xF] = 0;
    } else {
        *(u16*)(buf + 0xE) = 0x100;
    }
    tmp = (u32)(buf + 0x11) & 1;
    buf[0x10] = 2;
    if (tmp != 0) {
        buf[0x11] = 0x80;
        buf[0x12] = 0;
    } else {
        *(u16*)(buf + 0x12) = 0x8000;
    }
    buf[0x15] = 0xF0;

    if (nsec < 0x10000) {
        if ((u32)(buf + 0x13) & 1) {
            buf[0x13] = nsec;
            buf[0x14] = nsec >> 8;
        } else {
            *(u16*)(buf + 0x14) = SWAP16(nsec);
        }
        if ((u32)(buf + 0x20) & 3) {
            buf[0x20] = 0;
            buf[0x21] = 0;
            buf[0x22] = 0;
            buf[0x23] = 0;
        } else {
            *(u32*)(buf + 0x20) = 0;
        }
    } else {
        if ((u32)(buf + 0x13) & 1) {
            buf[0x13] = 0;
            buf[0x14] = 0;
        } else {
            *(u16*)(buf + 0x14) = 0;
        }
        if ((u32)(buf + 0x20) & 3) {
            buf[0x20] = nsec;
            buf[0x21] = nsec >> 8;
            buf[0x22] = nsec >> 16;
            buf[0x23] = nsec >> 24;
        } else {
            *(u32*)(buf + 0x20) = SWAP32(nsec);
        }
    }

    if (type == 2) {
        if (tmp != 0) {
            buf[0x11] = 0;
            buf[0x12] = 0;
        } else {
            *(u16*)(buf + 0x12) = 0;
        }
        if ((u32)(buf + 0x24) & 3) {
            buf[0x24] = spf;
            buf[0x25] = spf >> 8;
            buf[0x26] = spf >> 16;
            buf[0x27] = spf >> 24;
        } else {
            *(u32*)(buf + 0x24) = SWAP32(spf);
        }
        if ((u32)(buf + 0x28) & 1) {
            buf[0x28] = 0;
            buf[0x29] = 0;
        } else {
            *(u16*)(buf + 0x28) = 0;
        }
        if ((u32)(buf + 0x2A) & 1) {
            buf[0x2A] = 0;
            buf[0x2B] = 0;
        } else {
            *(u16*)(buf + 0x2A) = 0;
        }
        if ((u32)(buf + 0x2C) & 3) {
            buf[0x2C] = 2;
            buf[0x2D] = 0;
            buf[0x2E] = 0;
            buf[0x2F] = 0;
        } else {
            *(u32*)(buf + 0x2C) = 0x02000000;
        }
        if ((u32)(buf + 0x30) & 1) {
            buf[0x30] = 1;
            buf[0x31] = 0;
        } else {
            *(u16*)(buf + 0x30) = 0x100;
        }
        buf[0x41] = 0;
        buf[0x42] = 0x29;
        if ((u32)(buf + 0x43) & 3) {
            buf[0x43] = 0x34;
            buf[0x44] = 0x12;
            buf[0x45] = 0;
            buf[0x46] = 0;
        } else {
            *(u32*)(buf + 0x4C) = 0x34120000;
        }
    } else {
        if (tmp != 0) {
            buf[0x11] = 0x80;
            buf[0x12] = 0;
        } else {
            *(u16*)(buf + 0x12) = 0x8000;
        }
        if ((u32)(buf + 0x16) & 1) {
            buf[0x16] = spf;
            buf[0x17] = spf >> 8;
        } else {
            *(u16*)(buf + 0x16) = SWAP16(spf);
        }
        buf[0x25] = 0;
        buf[0x26] = 0x29;
        if ((u32)(buf + 0x27) & 3) {
            buf[0x27] = 0x34;
            buf[0x28] = 0x12;
            buf[0x29] = 0;
            buf[0x2A] = 0;
        } else {
            *(u32*)(buf + 0x30) = 0x34120000;
        }
    }

    *outType = type;
    return 0;
}
#define lbl_805A127C (*(int*)&lbl_805A127C)

// TODO: clean up, give variables real names
int fn_803ECFB8(void* arg0) {
    if (arg0 == 0) {
        return -0x14;
    }
    if (lbl_805A127C == 0) {
        if (NANDInit() != 0) {
            return -0x15;
        }
        if (NANDGetCurrentDir(lbl_80598098) != 0) {
            return -0x15;
        }
        lbl_805A127C += 1;
    }
    fn_803D80C4(arg0);
    return 0;
}

s32 fa_nanddrv_mount(void* p_disk) {
    FaNandDskFile* file;
    u16 i;
    FaNandDskFile* p;
    FaNandDskFile* entry;
    s32 result;

    fn_803EC3D4(lbl_805A1280);
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    for (i = 0; i < 0x17; i++) {
        p = &lbl_805980D8[i];
        if (p->disk == p_disk) {
            entry = p;
            break;
        }
    }
    if (((i == 0x17) ? -0x16 : 0) == 0 && (entry->flags & 2)) {
        fn_803EC418(lbl_805A1280);
        return -0x15;
    }
    for (i = 0; i < 0x17; i++) {
        p = &lbl_805980D8[i];
        if (p->disk == p_disk && !(p->flags & 2)) {
            file = p;
            goto found;
        }
    }
    for (i = 0; i < 0x17; i++) {
        p = &lbl_805980D8[i];
        if (p->disk == NULL && p->path[0] != '\0') {
            file = p;
            goto found;
        }
    }
    file = NULL;
found:
    if (file == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x16;
    }
    if (file->disk != NULL) {
        result = 0;
    } else {
        result = fa_nanddrv_RelateNANDFileToDsk(p_disk, file, 0);
    }
    if (result == 0) {
        file->flags |= 2;
    }
    fn_803EC418(lbl_805A1280);
    return result;
}

s32 fa_nanddrv_format(void* p_disk) {
    s32 result;
    FaNandDskFile* file = NULL;
    u16 i;

    fn_803EC3D4(lbl_805A1280);
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    for (i = 0; i < 0x17; i++) {
        FaNandDskFile* p = &lbl_805980D8[i];
        if (p->disk == p_disk) {
            file = p;
            break;
        }
    }
    if (((i == 0x17) ? -0x16 : 0) != 0) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    file->flags |= 4;
    result = fa_nanddrv_RelateNANDFileToDsk(p_disk, file, 1);
    file->flags &= ~4;
    fn_803EC418(lbl_805A1280);
    return result;
}

s32 fa_nanddrv_pread(u32* p_disk, u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success) {
    s32 result;
    fn_803EC3D4(lbl_805A1280);
    *p_num_success = 0;
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    if (p_buf == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    result = fa_nanddrv_physical_read(num_blocks, p_buf, block, 0x200, p_num_success, p_disk);
    if (result != 0) {
        fn_803EC418(lbl_805A1280);
        return result;
    }
    fn_803EC418(lbl_805A1280);
    return 0;
}

s32 fa_nanddrv_pwrite(u32* p_disk, const u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success) {
    s32 result;
    fn_803EC3D4(lbl_805A1280);
    *p_num_success = 0;
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    if (p_buf == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    result = fa_nanddrv_physical_write(num_blocks, p_buf, block, 0x200, p_num_success, p_disk);
    if (result != 0) {
        fn_803EC418(lbl_805A1280);
        return result;
    }
    fn_803EC418(lbl_805A1280);
    return 0;
}

s32 fa_nanddrv_unmount(void* p_disk) {
    FaNandDskFile* file = NULL;
    u16 i;
    s32 result;
    u32 pos;
    s32 ret;

    fn_803EC3D4(lbl_805A1280);
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    result = fa_nanddrv_ClearLastError(p_disk);
    if (result == 0) {
        for (i = 0; i < 0x17; i++) {
            FaNandDskFile* p = &lbl_805980D8[i];
            if (p->disk == p_disk) {
                file = p;
                break;
            }
        }
        if (((i == 0x17) ? -0x16 : 0) != 0) {
            fn_803EC418(lbl_805A1280);
            return -0x14;
        }
        file->flags &= ~2;
        ret = NANDTell(&file->info, &pos);
        if (ret != 0) {
            result = ret;
        } else {
            ret = NANDClose(&file->info);
            if (ret < 0) {
                result = ret;
            } else {
                ret = NANDOpen(file->path, &file->info, 3);
                if (ret < 0) {
                    result = ret;
                } else {
                    ret = NANDSeek(&file->info, pos, 0);
                    result = (ret < 0) ? ret : 0;
                }
            }
        }
        if (result < 0) {
            fa_nanddrv_SetLastError(p_disk, result);
            fn_803EC418(lbl_805A1280);
            return result;
        }
    }
    fn_803EC418(lbl_805A1280);
    return result;
}

s32 fa_nanddrv_finalize(void* p_disk) {
    FaNandDskFile* file;
    s32 result = 0;
    u16 i;

    fn_803EC3D4(lbl_805A1280);
    if (p_disk == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    for (i = 0; i < 0x17; i++) {
        file = &lbl_805980D8[i];
        if (file->disk == p_disk) {
            result = NANDClose(&file->info);
            VFipf_memset(file, 0, 0xF0);
            break;
        }
    }
    fn_803EC418(lbl_805A1280);
    if (result != 0) {
        return -0x14;
    }
    return (i == 0x17) ? -0x16 : 0;
}

s32 fa_nanddrv_get_disk_info(void* p_disk, PDM_DISK_INFO* p_disk_info) {
    FaNandDskFile* file = NULL;
    u16 i;
    u32 total;

    fn_803EC3D4(lbl_805A1280);
    if (p_disk == NULL || p_disk_info == NULL) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    for (i = 0; i < 0x17; i++) {
        FaNandDskFile* p = &lbl_805980D8[i];
        if (p->disk == p_disk) {
            file = p;
            break;
        }
    }
    if (((i == 0x17) ? -0x16 : 0) != 0) {
        fn_803EC418(lbl_805A1280);
        return -0x14;
    }
    total = file->size >> 9;
    p_disk_info->total_sectors = total;
    p_disk_info->cylinders = total / 255 / 63 >> 9;
    p_disk_info->heads = 0xFF;
    p_disk_info->sectors_per_track = 0x3F;
    p_disk_info->bytes_per_sector = 0x200;
    p_disk_info->media_attr = 0;
    p_disk_info->format_param = NULL;
    fn_803EC418(lbl_805A1280);
    return 0;
}

s32 fa_nanddrv_init_drv_tbl(FaDiskTbl* p_disk_tbl, u32 ui_ext) {
    p_disk_tbl->ui_ext = ui_ext;
    p_disk_tbl->p_func = &lbl_8041F398;
    return 0;
}
// HYPOTHESIS: registers a NAND file (path and size) in the file table, once per path; the first call also sets up the table.
s32 fn_803ED8BC(const char* path, u32 size) {
    u16 i;

    if (VFipf_strlen(path) >= 0x4C) {
        return -0x14;
    }
    if (lbl_805A1278 == 0) {
        VFipf_memset(lbl_805980D8, 0, sizeof(lbl_805980D8));
        lbl_805A1278++;
        lbl_80599668.initial = 1;
        lbl_80599668.max = 1;
        lbl_80599668.sem = &lbl_80599674;
        lbl_805A1280 = pfk_create_semaphore(&lbl_80599668);
        if (lbl_805A1280 == 0) {
            return -0x15;
        }
    }
    for (i = 0; i < 0x17; i++) {
        if (VFipf_strcmp(lbl_805980D8[i].path, path) == 0) {
            return 0;
        }
        if (lbl_805980D8[i].disk == NULL) {
            VFipf_strcpy(lbl_805980D8[i].path, path);
            lbl_805980D8[i].size = size;
            break;
        }
    }
    return i == 0x17 ? -0x16 : 0;
}

s32 fa_nanddrv_physical_read(u32 num_blocks, u8* buf, u32 block, u32 bps, u32* p_num_success, void* p_disk) {
    u8 tmp[0x200] __attribute__((aligned(32)));
    u32 pos;
    u32 file_size;
    u32 offset;
    u32 size;
    s32 result;
    FaNandDskFile* file = NULL;

    if (fa_nanddrv_GetDskFile(p_disk, &file) != 0) {
        return -0x14;
    }
    size = num_blocks * bps;
    file_size = file->size;
    offset = block * bps;
    if (NANDTell(&file->info, &pos) != 0 || pos != offset) {
        result = NANDSeek(&file->info, offset, 0);
    } else {
        result = 0;
    }
    if (result >= 0) {
        if (offset + size > file_size) {
            size = file_size - offset;
            offset = 0;
            while (size >= 0x200) {
                result = NANDRead(&file->info, tmp, 0x200);
                if (result < 0) {
                    return -0x16;
                }
                VFipf_memcpy(buf + offset, tmp, result);
                offset += result;
                size -= result;
            }
            if (size != 0) {
                result = NANDRead(&file->info, tmp, size);
                if (result < 0) {
                    return -0x16;
                }
                VFipf_memcpy(buf + offset, tmp, result);
            }
            return -0x16;
        }
        offset = 0;
        while (size >= 0x200) {
            result = NANDRead(&file->info, tmp, 0x200);
            if (result < 0) {
                fa_nanddrv_SetLastError(p_disk, result);
                return result;
            }
            VFipf_memcpy(buf + offset, tmp, result);
            offset += result;
            size -= result;
        }
        if (size != 0) {
            result = NANDRead(&file->info, tmp, size);
            if (result < 0) {
                fa_nanddrv_SetLastError(p_disk, result);
                return result;
            }
            VFipf_memcpy(buf + offset, tmp, result);
        }
        *p_num_success = num_blocks;
        return 0;
    }
    fa_nanddrv_SetLastError(p_disk, result);
    return result;
}

s32 fa_nanddrv_physical_write(u32 num_blocks, const u8* buf, u32 block, u32 bps, u32* p_num_success, void* p_disk) {
    u8 tmp[0x200] __attribute__((aligned(32)));
    u32 pos;
    u32 file_size;
    u32 offset;
    u32 size;
    s32 result;
    FaNandDskFile* file = NULL;

    if (fa_nanddrv_GetDskFile(p_disk, &file) != 0) {
        return -0x14;
    }
    size = num_blocks * bps;
    file_size = file->size;
    offset = block * bps;
    if (NANDTell(&file->info, &pos) != 0 || pos != offset) {
        result = NANDSeek(&file->info, offset, 0);
    } else {
        result = 0;
    }
    if (result >= 0) {
        if (offset + size > file_size) {
            size = file_size - offset;
            offset = 0;
            while (size >= 0x200) {
                VFipf_memcpy(tmp, buf + offset, 0x200);
                result = NANDWrite(&file->info, tmp, 0x200);
                if (result < 0) {
                    return -0x16;
                }
                size -= result;
                offset += result;
            }
            if (size != 0) {
                VFipf_memcpy(tmp, buf + offset, size);
                NANDWrite(&file->info, tmp, size);
            }
            return -0x16;
        }
        offset = 0;
        while (size >= 0x200) {
            VFipf_memcpy(tmp, buf + offset, 0x200);
            result = NANDWrite(&file->info, tmp, 0x200);
            if (result < 0) {
                fa_nanddrv_SetLastError(p_disk, result);
                return result;
            }
            size -= result;
            offset += result;
        }
        if (size != 0) {
            VFipf_memcpy(tmp, buf + offset, size);
            result = NANDWrite(&file->info, tmp, size);
            if (result < 0) {
                fa_nanddrv_SetLastError(p_disk, result);
                return result;
            }
        }
        *p_num_success = num_blocks;
        return 0;
    }
    fa_nanddrv_SetLastError(p_disk, result);
    return result;
}
