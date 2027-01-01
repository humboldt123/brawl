#include <types.h>
// The combined unit exports the entry helpers. Keep its declarations local:
// the sibling pf_entry.h gives those helpers internal linkage.
#define RVL_SDK_VF_PF_ENTRY_H
// The header prototype has one argument. The body also reads the format
// parameter in r4, which its caller leaves untouched. Hide that prototype
// so the call and the definition can disagree the way the two original
// files did.
#define fn_803C1F84 fn_803C1F84_decl
#include <FAT/fat_vf.h>
#undef fn_803C1F84
s32 fn_803C1F84(s8 drv_char, const u8* param);
s32 fn_803C093C(PF_VOLUME* p_vol, const u8* param);
#include <revolution/OS/OSTime.h>

u32 VFiPFENT_compareAttr(u8, u8, u8);
s32 VFiPFENT_compareEntryName(PF_DIR_ENT*, PF_STR*, u8);
s32 VFiPFENT_getEntry(PF_DIR_ENT*, PF_ENT_ITER*, PF_STR*, u8, u8, u32*);
s32 VFiPFENT_searchEmptyTailSFN(PF_FFD*, u32, const s8*, u32*);
s32 VFiPFENT_findEmptyTailSFN(PF_DIR_ENT*, const s8*, u32*);
u8 VFiPFENT_CalcCheckSum(PF_DIR_ENT*);
void VFiPFENT_LoadShortNameFromBuf(PF_DIR_ENT*, const u8*);
void VFiPFENT_loadEntryNumericFieldsFromBuf(PF_DIR_ENT*, const u8*);
s32 VFiPFENT_LoadLFNEntryFieldsFromBuf(PF_DIR_ENT*, const u8*);
void VFiPFENT_storeLFNEntryFieldsToBuf(u8*, PF_DIR_ENT*, u8, u8, u32);
s32 VFiPFENT_findEntryPos(PF_FFD*, PF_DIR_ENT*, u32, PF_STR*, u8, u8, u32*, u32*);

s32 VFiPFENT_findEntry(PF_FFD*, PF_DIR_ENT*, u32, PF_STR*, u8, u8);
s32 VFiPFENT_allocateEntryPos(PF_DIR_ENT*, u8, PF_FFD*, u32*, PF_STR*, u32*);
s32 VFiPFENT_allocateEntry(PF_DIR_ENT*, u8, PF_FFD*, u32*, PF_STR*);
s32 VFiPFENT_GetRootDir(PF_VOLUME*, PF_DIR_ENT*);
s32 VFiPFENT_MakeRootDir(PF_VOLUME*);
s32 VFiPFENT_updateEntry(PF_DIR_ENT*, u32);
s32 VFiPFENT_AdjustSFN(PF_DIR_ENT*, s8*);
s32 VFiPFENT_RemoveEntry(PF_DIR_ENT*, PF_ENT_ITER*);
u8 VFiPFENT_getcurrentDateTimeForEnt(u16*, u16*);

// HYPOTHESIS: the disk manager set and the PrFile2 volume set (see fat_vf.h);
// the remaining buffers are still untyped, sizes from the original .bss layout.
PDM_DISK_SET lbl_8053A6E0 = { 0 };
PF_VOLUME_SET lbl_8053B248 = { 0 };
OSMutex lbl_80563200 = { 0 };
u8 lbl_80563218[0x68] = { 0 };
u8 lbl_80563280[0xD0] = { 0 };
u8 lbl_80563350[0x10] = { 0 };
dHashEntry lbl_80563360[31] = { 0 };
VF_DRIVE_INFO lbl_80563590[26] = { 0 };

// HYPOTHESIS: the zero-initialized .sbss of this unit, order from the original layout.
PF_SYSTEM_SET lbl_805A1200 = { 0 };
u32 lbl_805A1208 = 0;
u32 lbl_805A120C = 0;
u32 lbl_805A1210 = 0;
s32 lbl_805A1214 = 0;
unsigned char lbl_805A1218[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A121C[0x4] __attribute__((aligned(4))) = { 0 };
VF_HANDLE_TYPE* lbl_805A1220 = NULL;
VFTimeStampCallback lbl_805A1224 = NULL;

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own. HYPOTHESIS: this unit spans
// several original source files, so its functions are not auto-inlined into one
// another; helpers the original inlined are marked inline.
// Checked: without this pragma 53 functions in this unit stop matching.
#pragma auto_inline off

// HYPOTHESIS: config and param are unused; the manager only clears the disk set
// and the per-disk and per-partition lock handles.
s32 VFipdm_init_diskmanager(u32 config, void* param) {
    s32 i;

    VFipf_memset(&lbl_8053A6E0, 0, sizeof(lbl_8053A6E0));
    for (i = 0; i < 26; i++) {
        lbl_8053A6E0.disk[i].disk_lock_handle = NULL;
    }
    for (i = 0; i < 26; i++) {
        lbl_8053A6E0.partition[i].part_lock_handle = NULL;
    }
    return 0;
}

s32 VFiPFFILE_remove(PF_STR* p_path_str) {
    PF_DIR_ENT* p_open;
    PF_ENT_ITER iter;
    PF_DIR_ENT ent;
    PF_DIR_ENT* p_ent;
    PF_VOLUME* p_vol;
    s32 err;
    u32 start_cluster;

    if (p_path_str == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = VFiPFPATH_GetVolumeFromPath(p_path_str);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    err = VFiPFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->cache.signature = NULL;
    err = VFiPFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, p_path_str, 0);
    switch (err) {
    case 0:
        break;
    default:
        goto after_free;
    }
    // HYPOTHESIS: 0x19 is the directory, volume, and read-only attributes.
    if ((ent.attr & 0x19) != 0) {
        err = 11;
        goto after_free;
    }
    p_ent = &ent;
    p_open = NULL;
    {
        u32 opened;

        if (p_ent == NULL) {
            opened = 0;
        } else {
            VFiPFFILE_GetOpenedFile(p_ent, &p_open);
            // HYPOTHESIS: the opened test is a 0/1 value, not a direct pointer compare.
            opened = (-(u32)p_open | (u32)p_open) >> 31;
        }
        if (opened != 0) {
            err = 0x13;
            goto after_free;
        }
    }
    start_cluster = ent.start_cluster;
    err = VFiPFENT_RemoveEntry(&ent, &iter);
    switch (err) {
    case 0:
        break;
    default:
        goto after_free;
    }
    err = VFiPFFAT_FreeChain(&iter.ffd, start_cluster, (u32)-1, ent.file_size);
after_free:
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = VFiPFCACHE_FlushFATCache(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    }
    return err;
}

// HYPOTHESIS: NAND's creation entry takes the requested size, normalized path,
// and path buffer capacity, as used by the VF system-file wrapper.
s32 NAND_CreatePrfFile(u32 size, const s8* path, u32 capacity);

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

s32 VFSysCreatePrfFileNANDFlash(const s8* i_path, u32 i_size) {
    s8 path[256];
    VFSysCopyPathSlash(path, i_path, '\\', '/');
    if (VFSysCheckExistPrfFile_nandflash_sub(path, -10) == 0xB001)
        return NAND_CreatePrfFile(i_size, path, 256);
    return 0;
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

// ---------------------------------------------------------------- pf_clib

void* VFipf_memcpy(void* dst, const void* src, u32 length) { // VFipf_memcpy
    u8* d = dst;
    const u8* s = src;

    if (((u32)d % 4) == 0 && ((u32)s % 4) == 0) {
        for (; length > 3; length -= 4) {
            *(u32*)d = *(u32*)s;
            d += 4;
            s += 4;
        }
    }
    for (; length != 0; length--) {
        *d++ = *s++;
    }
    return dst;
}

// TODO: clean up, give variables real names
int VFipf_toupper(int a) {
    if (a < 0x61)
        return a;
    if (a <= 0x7A)
        return a - 0x20;
    return a;
}

// TODO: clean up, give variables real names
void* VFipf_memset(void* dst, int c, u32 length) {
    u8* p = dst;
    u32* word;
    u32 fill;

    while (((u32)p & 3) && length) {
        *p++ = c;
        --length;
    }

    fill = c | (c << 8) | ((c << 24) | (c << 16));

    word = (u32*)p;
    while (length > 3) {
        *word++ = fill;
        length -= 4;
    }
    p = (u8*)word;

    while (length--) {
        *p++ = c;
    }

    return dst;
}

// TODO: clean up, give variables real names
u32 VFipf_strlen(const s8* s) {
    const s8* p;

    for (p = s; *p != 0; p++) {
    }
    return p - s;
}

// TODO: clean up, give variables real names
s8* VFipf_strcpy(s8* dst, const s8* src) {
    s8* d = dst;

    while ((*d = *src) != 0) {
        src++;
        d++;
    }
    return dst;
}

// TODO: clean up, give variables real names
s32 VFipf_strcmp(u8 *arg0, u8 *arg1) {
    u8 c;
    u8 d;
    while ((c = *arg0) != 0 && (d = *arg1) != 0 && c == d) {
        arg0++;
        arg1++;
    }
    return c - *arg1;
}

// TODO: clean up, give variables real names
s32 VFipf_strncmp(u8 *s1, u8 *s2, u32 n) {
    u32 i;
    u8 c1;

    for (i = n; i != 0; i--) {
        c1 = *s1;
        if (c1 == 0 || *s2 == 0 || c1 != *s2) {
            return c1 - *s2;
        }
        s1++;
        s2++;
    }
    return 0;
}

// ---------------------------------------------------------------- pf_code / pf_str

int VFiPFCODE_Combine_Width(int arg0, int arg1) {
    return (arg0 << 0x10) + arg1;
}

void VFiPFCODE_Divide_Width(unsigned int arg0, short *arg1, short *arg2) {
    *arg1 = arg0 >> 16;
    *arg2 = arg0;
}

// TODO: clean up, give variables real names
u16 VFiPF_GET_LE_U16(const u8* buf) {
    return (buf[0] & ~0xFF00) | ((buf[1] << 8) & 0xFF00);
}

void fn_803A9A70(PF_STR* p_str, u32 code_mode) { // VFiPFSTR_SetCodeMode
    p_str->code_mode = code_mode;
}

u32 VFiPFSTR_GetCodeMode(PF_STR* p_str) { // VFiPFSTR_GetCodeMode
    return p_str->code_mode;
}

// TODO: clean up, give variables real names
void VFiPFSTR_SetLocalStr(PF_STR* p_str, s8* p_local) {
    if (p_str->code_mode == 1 || p_local == NULL) {
        p_str->p_local = p_str->p_head;
        return;
    }
    p_str->p_local = p_local;
}

// TODO: clean up, give variables real names
s8* VFiPFSTR_GetStrPos(PF_STR* p_str, u32 target) {
    if (target == 1) {
        return (s8*)p_str->p_head;
    }
    if (target == 2) {
        return (s8*)p_str->p_tail;
    }
    return (s8*)p_str->p_local;
}

// TODO: clean up, give variables real names
s32 VFiPFSTR_InitStr(PF_STR* p_str, const s8* s, u32 code_mode) {
    if (p_str == NULL || s == NULL) {
        return 10;
    }
    if (code_mode == 1) {
        p_str->p_head = s;
        p_str->p_tail = s + VFipf_strlen(s);
    } else if (code_mode == 2) {
        p_str->p_head = s;
        p_str->p_tail = s + VFipf_w_strlen((const u16*)s) * 2;
    } else {
        return 10;
    }
    p_str->code_mode = code_mode;
    return 0;
}

void VFiPFSTR_MoveStrPos(PF_STR* p_str, s16 num_s8) {
    s16 i;
    s16 offset;
    const s8* p;
    const u16* w;
    s32 size;
    offset = 0;
    if (p_str->code_mode == 1) {
        p = p_str->p_head;
        while (num_s8 != 0) {
            if (lbl_8053B248.codeset.is_oem_mb_char(*p, 1)) {
                offset++;
            }
            offset++;
            num_s8--;
        }
    } else {
        w = (const u16*)p_str->p_head;
        for (i = 0; i < num_s8; i++) {
            size = lbl_8053B248.codeset.unicode_char_width(w);
            w += size;
            offset += (s16)size;
        }
    }
    p_str->p_head += offset;
}

u16 VFiPFSTR_StrLen(PF_STR* p_str) {
    return p_str->p_tail - p_str->p_head;
}

s32 VFiPFSTR_StrCmp(const PF_STR* p_str, const s8* s) {
    if (p_str->code_mode == 1) {
        return VFipf_strcmp((u8*)p_str->p_head, (u8*)s);
    }
    {
    const u16* wide = (const u16*)p_str->p_head;
    u16 unicode;
    u16 ch;
    do {
        lbl_8053B248.codeset.oem2unicode(s, &unicode);
        ch = *wide;
        s++;
        wide++;
        if (ch != unicode) break;
        if (wide[-1] == 0) break;
    } while (unicode != 0);
    return wide[-1] - unicode;
    }
}

s32 VFiPFSTR_StrNCmp(PF_STR* p_str, const s8* s, u32 target, s16 offset, u16 num) {
    const s8* p;

    if (p_str->code_mode == 1 || target == 3) {
        if (target == 1) {
            p = p_str->p_head + offset;
        } else if (target == 2) {
            p = p_str->p_tail + offset;
        } else {
            p = p_str->p_local + offset;
        }
        return VFipf_strncmp((u8*)p, (u8*)s, num);
    }
    {
        const u16* wide;
        u16 unicode;
        u16 ch;

        if (target == 1) {
            wide = (const u16*)p_str->p_head + offset;
        } else {
            wide = (const u16*)p_str->p_tail + offset;
        }
        do {
            lbl_8053B248.codeset.oem2unicode(s, &unicode);
            ch = *wide;
            s++;
            num--;
            wide++;
            if (ch != unicode) break;
            if (num == 0) break;
            if (wide[-1] == 0) break;
        } while (unicode != 0);
        return wide[-1] - unicode;
    }
}

void VFiPFSTR_ToUpperNStr(PF_STR* p_str, u16 num, s8* dest) {
    u32 c;
    int is_lower;
    if (p_str->code_mode == 1) {
        const s8* p = p_str->p_head;
        while (num != 0 && *p != 0) {
            *dest = VFipf_toupper(*p);
            dest++;
            p++;
            num--;
        }
    } else {
        const u16* w = (const u16*)p_str->p_head;
        while (num != 0 && *w != 0) {
            c = *w;
            is_lower = c >= 0x61 && c <= 0x7a;
            if (is_lower) {
                c -= 0x20;
            }
            dest[0] = c;
            dest[1] = (u8)(c >> 8);
            w++;
            num--;
            dest += 2;
        }
        *dest = 0;
    }
    *dest = 0;
}

// TODO: clean up, give variables real names
s32 VFipf_w_strlen(const u16* s) {
    const u16* p = s;

    while (*p != 0) {
        p++;
    }
    return (s32)((u32)p - (u32)s) >> 1;
}

// TODO: clean up, give variables real names
u16* VFipf_w_strcpy(u16* dst, const u16* src) {
    u16* d = dst;

    while ((*d = *src) != 0) {
        src++;
        d++;
    }
    return dst;
}

// TODO: clean up, give variables real names
s32 VFipf_w_strncmp(u16 *arg0, u16 *arg1, s32 arg2) {
    u16 *s1 = arg0;
    u16 *s2 = arg1;
    s32 n = arg2;

    while (n != 0) {
        u16 c1 = *s1;
        if (c1 == 0 || *s2 == 0 || c1 != *s2) {
            return c1 - *s2;
        }
        s1++;
        s2++;
        n--;
    }
    return 0;
}

// ---------------------------------------------------------------- pf_driver

s32 VFiPFDRV_GetBPBInformation(u8* p_buf, PF_BPB* p_bpb) {
    PDM_BPB bpb;

    if (VFipdm_bpb_get_bpb_information(p_buf, &bpb) != 0) {
        return 7;
    }
    p_bpb->bytes_per_sector = bpb.bytes_per_sector;
    p_bpb->num_reserved_sectors = bpb.num_reserved_sectors;
    p_bpb->num_root_dir_entries = bpb.num_root_dir_entries;
    p_bpb->sectors_per_cluster = bpb.sectors_per_cluster;
    p_bpb->num_FATs = bpb.num_FATs;
    p_bpb->total_sectors = bpb.total_sectors;
    p_bpb->sectors_per_FAT = bpb.sectors_per_FAT;
    p_bpb->root_dir_cluster = bpb.root_dir_cluster;
    p_bpb->fs_info_sector = bpb.fs_info_sector;
    p_bpb->backup_boot_sector = bpb.backup_boot_sector;
    p_bpb->ext_flags = bpb.ext_flags;
    p_bpb->media = bpb.media;
    p_bpb->fat_type = bpb.fat_type;
    p_bpb->log2_bytes_per_sector = bpb.log2_bytes_per_sector;
    p_bpb->log2_sectors_per_cluster = bpb.log2_sectors_per_cluster;
    p_bpb->num_active_FATs = bpb.num_active_FATs;
    p_bpb->num_root_dir_sectors = bpb.num_root_dir_sectors;
    p_bpb->active_FAT_sector = bpb.active_FAT_sector;
    p_bpb->first_root_dir_sector = bpb.first_root_dir_sector;
    p_bpb->first_data_sector = bpb.first_data_sector;
    p_bpb->num_clusters = bpb.num_clusters;
    return 0;
}

u32 VFiPFDRV_IsInserted(PF_VOLUME* p_vol) {
    u32 is_insert;

    VFipdm_part_check_media_insert(p_vol->p_part, &is_insert);
    return is_insert;
}

u32 VFiPFDRV_IsDetected(PF_VOLUME* p_vol) {
    u32 is_detect;

    VFipdm_part_check_media_detect(p_vol->p_part, &is_detect);
    return is_detect;
}

u32 VFiPFDRV_IsWProtected(PF_VOLUME* p_vol) {
    u32 is_wprotect;

    VFipdm_part_check_media_write_protect(p_vol->p_part, &is_wprotect);
    return is_wprotect;
}

s32 VFiPFDRV_init(PF_VOLUME* p_vol) {
    if (p_vol == NULL) {
        return 10;
    }
    return 0;
}

s32 VFiPFDRV_finalize(PF_VOLUME* p_vol) {
    return p_vol ? 0 : 10;
}

// TODO: clean up, give variables real names
s32 VFiPFDRV_unmount(PF_VOLUME* p_vol, u32 mode) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFipdm_part_release_permission(p_vol->p_part, mode == 1);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

s32 VFiPFDRV_format(PF_VOLUME* p_vol, const u8* param) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }
    if (!(p_vol->flags & 2)) {
        err = VFipdm_part_get_permission(p_vol->p_part);
        if (err != 0) {
            if (err == 0x15) {
                driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
                lbl_8053B248.last_driver_error = driver_error;
                p_vol->last_driver_error = driver_error;
                return 0x1000;
            }
            return -1;
        }
    }
    err = VFipdm_part_format(p_vol->p_part, param);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    if (!(p_vol->flags & 2)) {
        err = VFipdm_part_release_permission(p_vol->p_part, 1);
        if (err != 0) {
            if (err == 0x15) {
                driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
                lbl_8053B248.last_driver_error = driver_error;
                p_vol->last_driver_error = driver_error;
                return 0x1000;
            }
            return -1;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
s32 VFiPFDRV_lread(PF_VOLUME* p_vol, u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFipdm_part_logical_read(p_vol->p_part, buf, sector, num_sectors, p_vol->bpb.bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
s32 VFiPFDRV_lwrite(PF_VOLUME* p_vol, const u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFipdm_part_logical_write(p_vol->p_part, buf, sector, num_sectors, p_vol->bpb.bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

// ---------------------------------------------------------------- pdm_bpb / pdm_disk

s32 VFipdm_bpb_check_boot_sector(u8* buf, u32* is_boot) {
    u16 bytes_per_sector;
    u8 sectors_per_cluster;
    u8 media;

    if (buf == NULL || is_boot == NULL) {
        return 1;
    }
    *is_boot = 1;
    if (!((buf[0] == 0xEB && buf[2] == 0x90) || buf[0] == 0xE9)) {
        *is_boot = 0;
    }
    if (!(buf[0x1FE] == 0x55 && buf[0x1FF] == 0xAA)) {
        *is_boot = 0;
    }
    bytes_per_sector = buf[0xB] | (buf[0xC] << 8);
    if (!(bytes_per_sector == 0x200 || bytes_per_sector == 0x400 || bytes_per_sector == 0x800 || bytes_per_sector == 0x1000)) {
        *is_boot = 0;
    }
    sectors_per_cluster = buf[0xD];
    if (!(sectors_per_cluster == 1 || sectors_per_cluster == 2 || sectors_per_cluster == 4 || sectors_per_cluster == 8 || sectors_per_cluster == 0x10 || sectors_per_cluster == 0x20 || sectors_per_cluster == 0x40 || sectors_per_cluster == 0x80)) {
        *is_boot = 0;
    }
    media = buf[0x15];
    if (!(media == 0xF0 || media == 0xF8 || media == 0xF9 || media == 0xFA || media == 0xFB || media == 0xFC || media == 0xFD || media == 0xFE || media == 0xFF)) {
        *is_boot = 0;
    }
    return 0;
}

s32 VFipdm_bpb_check_fsinfo_sector(u8* buf, u32* is_fsinfo) {
    u32 lead_sig;
    u32 struct_sig;
    u32 trail_sig;

    if (buf == NULL || is_fsinfo == NULL) {
        return 1;
    }
    lead_sig = buf[0] | (buf[1] << 8) | (buf[2] << 16) | (buf[3] << 24);
    struct_sig = buf[0x1E4] | (buf[0x1E5] << 8) | (buf[0x1E6] << 16) | (buf[0x1E7] << 24);
    trail_sig = buf[0x1FC] | (buf[0x1FD] << 8) | (buf[0x1FE] << 16) | (buf[0x1FF] << 24);
    if (lead_sig == 0x41615252 && struct_sig == 0x61417272 && trail_sig == 0xAA550000) {
        *is_fsinfo = 1;
    } else {
        *is_fsinfo = 0;
    }
    return 0;
}

s32 VFipdm_bpb_get_fsinfo_information(u8* buf, PDM_FSINFO* p_fsinfo) {
    if (buf == NULL || p_fsinfo == NULL) {
        return 1;
    }
    p_fsinfo->free_count = buf[0x1E8] | (buf[0x1E9] << 8) | (buf[0x1EA] << 16) | (buf[0x1EB] << 24);
    p_fsinfo->next_free = buf[0x1EC] | (buf[0x1ED] << 8) | (buf[0x1EE] << 16) | (buf[0x1EF] << 24);
    return 0;
}

s32 VFipdm_bpb_set_fsinfo_information(PDM_FSINFO* p_fsinfo, u8* buf) {
    if (buf == NULL || p_fsinfo == NULL) {
        return 1;
    }
    buf[0] = 0x52;
    buf[1] = 0x52;
    buf[2] = 0x61;
    buf[3] = 0x41;
    buf[0x1E4] = 0x72;
    buf[0x1E5] = 0x72;
    buf[0x1E6] = 0x41;
    buf[0x1E7] = 0x61;
    buf[0x1E8] = p_fsinfo->free_count;
    buf[0x1E9] = p_fsinfo->free_count >> 8;
    buf[0x1EA] = p_fsinfo->free_count >> 16;
    buf[0x1EB] = p_fsinfo->free_count >> 24;
    buf[0x1EC] = p_fsinfo->next_free;
    buf[0x1ED] = p_fsinfo->next_free >> 8;
    buf[0x1EE] = p_fsinfo->next_free >> 16;
    buf[0x1EF] = p_fsinfo->next_free >> 24;
    buf[0x1FC] = 0;
    buf[0x1FD] = 0;
    buf[0x1FE] = 0x55;
    buf[0x1FF] = 0xAA;
    return 0;
}

s32 VFipdm_disk_convert_sector_into_block(PDM_DISK* p_disk, u32 sector, u32 num_sector, u16 bps, u32* p_block, u32* p_num_block) {
    u32 ratio;
    s32 err = 0;

    *p_block = sector;
    *p_num_block = num_sector;
    if (bps > 0x200) {
        ratio = (bps >> 9) & 0x7F;
        if (ratio == 2) *p_block *= 2;
        else if (ratio == 4) *p_block *= 4;
        else if (ratio == 8) *p_block *= 8;
        if (ratio == 2) *p_num_block *= 2;
        else if (ratio == 4) *p_num_block *= 4;
        else if (ratio == 8) *p_num_block *= 8;
    } else if (bps < 0x200) {
        err = 4;
    }
    return err;
}

s32 VFipdm_disk_convert_block_into_sector(PDM_DISK* p_disk, u32 block, u32 num_block, u16 bps, u32* p_sector, u32* p_num_sector) {
    u32 ratio;
    s32 err = 0;

    *p_sector = block;
    *p_num_sector = num_block;
    if (bps > 0x200) {
        ratio = (bps >> 9) & 0x7F;
        if (ratio == 2) *p_sector >>= 1;
        else if (ratio == 4) *p_sector >>= 2;
        else if (ratio == 8) *p_sector >>= 3;

        if (ratio == 2) *p_num_sector >>= 1;
        else if (ratio == 4) *p_num_sector >>= 2;
        else if (ratio == 8) *p_num_sector >>= 3;
    } else if (bps < 0x200) {
        err = 4;
    }
    return err;
}

// Disk and partition handles encode the table index (bits 0-7), the handle kind
// (bits 8-15: 3 = disk, 4 = partition) and the slot signature (bits 16-31).
// TODO: clean up, give variables real names
static inline s32 pdm_disk_search_handle(PDM_DISK* p_disk, PDM_DISK* lp_disk, u16* p_handle_no) {
    u16 handle_no;

    for (handle_no = 0; handle_no < 26; handle_no++) {
        if (lbl_8053A6E0.disk_handle[handle_no].handle == lp_disk &&
            ((u32)p_disk >> 16) == lbl_8053A6E0.disk_handle[handle_no].signature) {
            break;
        }
    }
    if (handle_no >= 26) {
        return 1;
    }
    *p_handle_no = handle_no;
    return 0;
}

// MATCH-ONLY: the original inlines this into the other pdm_disk functions; auto_inline reproduces that.
#pragma push
#pragma auto_inline on
s32 VFipdm_disk_check_disk_handle(PDM_DISK* p_disk) {
    u32 disk_no = (u32)p_disk & 0xFF;
    u32 disk_id = (u32)p_disk & 0xFF00;
    u32 disk_sig = (u32)p_disk >> 16;
    u16 handle_no;
    PDM_DISK* lp_disk;

    if (disk_no >= 26 || disk_id != 0x300 || disk_sig > lbl_8053A6E0.disk[disk_no].signature) {
        return 1;
    }
    lp_disk = &lbl_8053A6E0.disk[disk_no];
    return pdm_disk_search_handle(p_disk, lp_disk, &handle_no);
}
#pragma pop

s32 VFipdm_disk_release_part_permission(PDM_DISK* p_disk, u32 mode) {
    u32 index;
    s32 err;
    PDM_DISK* p_entry;

    if (p_disk == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.disk[index];
    if (p_entry->disk_lock_cnt == 0) {
        return 0xE;
    }
    err = 0;
    if (p_entry->disk_lock_cnt == 1) {
        err = p_entry->disk_tbl.p_func->unmount(p_disk);
        if (err != 0) {
            if (p_entry->p_cur_part != NULL) {
                VFipdm_part_set_driver_error_code(p_entry->p_cur_part, err);
            }
            err = 0x15;
        }
    }
    if (err == 0 || mode == 1) {
        p_entry->disk_lock_cnt--;
        if (p_entry->disk_lock_cnt == 0) {
            p_entry->status &= ~2;
        }
    }
    return err;
}

s32 VFipdm_disk_physical_read(PDM_DISK* p_disk, u8* buf, u32 psector, u32 num_sector, u16 bps, u32* p_num_success) {
    u32 index;
    s32 err;
    s32 drv_err;
    PDM_DISK* p_entry;
    u32 block;
    u32 num_block;
    u32 sector;

    if (p_disk == NULL || buf == NULL || num_sector == 0 || bps == 0 || p_num_success == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.disk[index];
    err = VFipdm_disk_convert_sector_into_block(p_entry, psector, num_sector, bps, &block, &num_block);
    if (err != 0) {
        return err;
    }
    drv_err = p_entry->disk_tbl.p_func->physical_read(p_disk, buf, block, num_block, p_num_success);
    VFipdm_disk_convert_block_into_sector(p_entry, block, *p_num_success, bps, &sector, p_num_success);
    if (drv_err != 0) {
        if (p_entry->p_cur_part != NULL) {
            VFipdm_part_set_driver_error_code(p_entry->p_cur_part, drv_err);
        }
        return 0x15;
    }
    return 0;
}

s32 VFipdm_disk_physical_write(PDM_DISK* p_disk, const u8* buf, u32 psector, u32 num_sector, u16 bps, u32* p_num_success) {
    u32 index;
    s32 err;
    s32 drv_err;
    PDM_DISK* p_entry;
    u32 block;
    u32 num_block;
    u32 sector;

    if (p_disk == NULL || buf == NULL || num_sector == 0 || bps == 0 || p_num_success == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.disk[index];
    err = VFipdm_disk_convert_sector_into_block(p_entry, psector, num_sector, bps, &block, &num_block);
    if (err != 0) {
        return err;
    }
    drv_err = p_entry->disk_tbl.p_func->physical_write(p_disk, (u8*)buf, block, num_block, p_num_success);
    VFipdm_disk_convert_block_into_sector(p_entry, block, *p_num_success, bps, &sector, p_num_success);
    if (drv_err != 0) {
        if (p_entry->p_cur_part != NULL) {
            VFipdm_part_set_driver_error_code(p_entry->p_cur_part, drv_err);
        }
        return 0x15;
    }
    return 0;
}

s32 VFipdm_disk_format(PDM_DISK* p_disk, const u8* param) {
    u32 index;
    s32 err;
    s32 drv_err;
    PDM_DISK* p_entry;

    if (p_disk == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.disk[index];
    drv_err = p_entry->disk_tbl.p_func->format(p_disk, (u8*)param);
    if (drv_err != 0) {
        if (p_entry->p_cur_part != NULL) {
            VFipdm_part_set_driver_error_code(p_entry->p_cur_part, drv_err);
        }
        return 0x15;
    }
    return 0;
}

s32 VFipdm_disk_get_lba_size(PDM_DISK* p_disk, u16* p_lba_size) {
    u32 index;
    s32 err;

    if (p_disk == NULL || p_lba_size == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    *p_lba_size = lbl_8053A6E0.disk[index].disk_info.bytes_per_sector;
    return 0;
}

s32 VFipdm_disk_get_media_information(PDM_DISK* p_disk, PDM_DISK_INFO* p_disk_info) {
    u32 index;
    s32 err;

    if (p_disk == NULL || p_disk_info == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    *p_disk_info = lbl_8053A6E0.disk[index].disk_info;
    return 0;
}

s32 VFipdm_disk_check_media_insert(PDM_DISK* p_disk, u32* is_insert) {
    u32 index;
    s32 err;

    if (p_disk == NULL || is_insert == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    if (lbl_8053A6E0.disk[index].status & 4) {
        *is_insert = 1;
    } else {
        *is_insert = 0;
    }
    return 0;
}

s32 VFipdm_disk_set_disk(PDM_DISK* p_disk, PDM_PARTITION* p_part) {
    u32 index;
    s32 err;

    if (p_disk == NULL || p_part == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    lbl_8053A6E0.disk[index].p_cur_part = p_part;
    return 0;
}

void VFipdm_disk_notify_media_insert(PDM_DISK* p_disk) {
    u32 index = (u32)p_disk & 0xFF;
    s32 err;

    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return;
    }
    lbl_8053A6E0.disk[index].status |= 0x2C;
    VFipdm_part_set_change_media_state(p_disk, 1);
}

s32 VFipdm_disk_do_get_permission(PDM_DISK* p_disk, PDM_DISK* lp_disk) { // VFipdm_disk_do_get_permission
    s32 err;

    if (lp_disk->disk_lock_cnt == 0 || (lp_disk->status & 0x20)) {
        err = lp_disk->disk_tbl.p_func->mount(p_disk);
        if (err != 0) {
            if (lp_disk->p_cur_part != NULL) {
                VFipdm_part_set_driver_error_code(lp_disk->p_cur_part, err);
            }
            return 0x15;
        }
        err = lp_disk->disk_tbl.p_func->get_disk_info(p_disk, &lp_disk->disk_info);
        if (err != 0) {
            if (lp_disk->p_cur_part != NULL) {
                VFipdm_part_set_driver_error_code(lp_disk->p_cur_part, err);
            }
            return 0x15;
        }
        if (lp_disk->disk_info.bytes_per_sector & 0x1FF) {
            return 0x16;
        }
        if (lp_disk->disk_info.media_attr & 1) {
            lp_disk->status |= 0x10;
        } else {
            lp_disk->status &= ~0x10;
        }
        lp_disk->status |= 2;
        lp_disk->status &= ~0x20;
    }
    lp_disk->disk_lock_cnt++;
    return 0;
}

// TODO: clean up, give variables real names
s32 VFipdm_disk_get_part_permission(PDM_DISK* p_disk) {
    u32 index;
    s32 err;

    if (p_disk == NULL) {
        return 1;
    }
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err) {
        return err;
    }
    return VFipdm_disk_do_get_permission(p_disk, &lbl_8053A6E0.disk[index]);
}

// ---------------------------------------------------------------- pdm_partition

// TODO: clean up, give variables real names
static inline s32 pdm_part_check_handle(u32 handle) {
    u32 index = handle & 0xFF;
    u32 kind = handle & 0xFF00;
    u32 signature = handle >> 16;
    PDM_PARTITION* p_part;
    u16 i;

    if (index >= 26 || kind != 0x400 || signature > lbl_8053A6E0.partition[index].signature) {
        return 1;
    }
    p_part = &lbl_8053A6E0.partition[index];
    for (i = 0; i < 26; i++) {
        if (lbl_8053A6E0.partition_handle[i].handle == p_part && (handle >> 16) == lbl_8053A6E0.partition_handle[i].signature) {
            break;
        }
    }
    return i >= 26;
}

// TODO: clean up, give variables real names
static inline s32 pdm_part_find_handle(u32 handle, PDM_PARTITION* p_part, u16* p_handle_no) {
    u16 i;

    for (i = 0; i < 26; i++) {
        if (lbl_8053A6E0.partition_handle[i].handle == p_part && (handle >> 16) == lbl_8053A6E0.partition_handle[i].signature) {
            break;
        }
    }
    if (i >= 26) {
        return 1;
    }
    *p_handle_no = i;
    return 0;
}

// TODO: clean up, give variables real names
s32 VFipdm_part_close_partition(PDM_PARTITION* p_part) {
    u32 index;
    s32 err;
    PDM_PARTITION* lp_part;
    u32 status;
    u16 i;

    if (p_part == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }

    lp_part = &lbl_8053A6E0.partition[index];
    status = lp_part->status;
    if (!(status & 1)) {
        return 12;
    }
    if ((status & 2) == 2) {
        return 13;
    }

    err = pdm_part_find_handle((u32)p_part, lp_part, &i);
    if (err) {
        return err;
    }

    if (lp_part->open_part_cnt == 1) {
        lp_part->status &= ~1;
        lbl_8053A6E0.num_partition--;
    }
    lp_part->open_part_cnt--;
    lbl_8053A6E0.partition_handle[i].handle = NULL;
    return 0;
}

u32 VFipdm_part_chg_ltop(PDM_PARTITION* p_part, u32 sector, u16 bps) {
    u16 lba_size;
    u32 phys;
    u32 lba_ratio;
    u32 bps_ratio;

    VFipdm_disk_get_lba_size(p_part->p_disk, &lba_size);
    if (bps == lba_size) {
        phys = p_part->mbr_sector + sector;
        return phys + p_part->start_sector;
    }
    lba_ratio = (lba_size >> 9) & 0x7F;
    phys = p_part->start_sector + p_part->mbr_sector;
    if (lba_ratio == 2) phys <<= 1;
    else if (lba_ratio == 4) phys <<= 2;
    else if (lba_ratio == 8) phys <<= 3;
    bps_ratio = (bps >> 9) & 0x7F;
    if (bps_ratio == 2) phys >>= 1;
    else if (bps_ratio == 4) phys >>= 2;
    else if (bps_ratio == 8) phys >>= 3;
    return sector + phys;
}

s32 VFipdm_part_format(PDM_PARTITION* p_part, const u8* param) {
    u32 index;
    s32 err;
    PDM_PARTITION* p_entry;

    if (p_part == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.partition[index];
    err = VFipdm_disk_set_disk(p_entry->p_disk, p_part);
    if (err != 0) {
        return err;
    }
    err = VFipdm_disk_format(p_entry->p_disk, param);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFipdm_part_logical_read(PDM_PARTITION* p_part, u8* buf, u32 lsector, u32 num_sector, u16 bps, u32* p_num_success) {
    u32 index;
    s32 err;
    PDM_PARTITION* p_entry;

    if (p_part == NULL || buf == NULL || num_sector == 0 || bps == 0 || p_num_success == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.partition[index];
    err = VFipdm_disk_set_disk(p_entry->p_disk, p_part);
    if (err != 0) {
        return err;
    }
    if (p_entry->total_sector <= lsector) {
        return 0x12;
    }
    if (p_entry->total_sector < lsector + num_sector) {
        num_sector -= (lsector + num_sector) - p_entry->total_sector;
    }
    err = VFipdm_disk_physical_read(p_entry->p_disk, buf, VFipdm_part_chg_ltop(p_entry, lsector, bps), num_sector, bps, p_num_success);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFipdm_part_logical_write(PDM_PARTITION* p_part, const u8* buf, u32 lsector, u32 num_sector, u16 bps, u32* p_num_success) {
    u32 index;
    s32 err;
    PDM_PARTITION* p_entry;

    if (p_part == NULL || buf == NULL || num_sector == 0 || bps == 0 || p_num_success == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    p_entry = &lbl_8053A6E0.partition[index];
    err = VFipdm_disk_set_disk(p_entry->p_disk, p_part);
    if (err != 0) {
        return err;
    }
    if (p_entry->total_sector <= lsector) {
        return 0x12;
    }
    if (p_entry->total_sector < lsector + num_sector) {
        num_sector -= (lsector + num_sector) - p_entry->total_sector;
    }
    err = VFipdm_disk_physical_write(p_entry->p_disk, buf, VFipdm_part_chg_ltop(p_entry, lsector, bps), num_sector, bps, p_num_success);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFipdm_part_check_media_write_protect(PDM_PARTITION* p_part, u32* p_flag) {
    u32 index;
    s32 err;

    if (p_part == NULL || p_flag == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    if (lbl_8053A6E0.partition[index].status & 0x10) {
        *p_flag = 1;
    } else {
        *p_flag = 0;
    }
    return 0;
}

s32 VFipdm_part_check_media_insert(PDM_PARTITION* p_part, u32* p_flag) {
    u32 index;
    s32 err;

    if (p_part == NULL || p_flag == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    if (lbl_8053A6E0.partition[index].status & 4) {
        *p_flag = 1;
    } else {
        *p_flag = 0;
    }
    return 0;
}

s32 VFipdm_part_check_media_detect(PDM_PARTITION* p_part, u32* p_flag) {
    u32 index;
    s32 err;

    if (p_part == NULL || p_flag == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    if (lbl_8053A6E0.partition[index].status & 8) {
        *p_flag = 1;
    } else {
        *p_flag = 0;
    }
    return 0;
}

s32 VFipdm_part_get_media_information(PDM_PARTITION* p_part, PDM_DISK_INFO* p_disk_info) {
    u32 index;
    s32 err;

    if (p_part == NULL || p_disk_info == NULL) {
        return 1;
    }
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err) {
        return err;
    }
    err = VFipdm_disk_get_media_information(lbl_8053A6E0.partition[index].p_disk, p_disk_info);
    if (err != 0) {
        return err;
    }
    return 0;
}

// TODO: clean up, give variables real names
void VFipdm_part_set_driver_error_code(PDM_PARTITION* p_part, s32 error_code) {
    lbl_8053A6E0.partition[(u32)p_part & 0xFF].driver_last_error = error_code;
}

// TODO: clean up, give variables real names
s32 VFipdm_part_get_driver_error_code(PDM_PARTITION* p_part) {
    u8 index = (u32)p_part;

    return lbl_8053A6E0.partition[index].driver_last_error;
}

// ---------------------------------------------------------------- pdm_mbr

// MATCH-ONLY, HYPOTHESIS: a separate source file in the original, so it calls VFipdm_disk_check_disk_handle.
#pragma push
#pragma dont_inline on

// TODO: clean up, give variables real names
s32 VFipdm_mbr_check_master_boot_record(PDM_DISK* p_disk, u8* buf, u32* is_master_boot) {
    u32 is_boot;
    PDM_MBR mbr;
    PDM_DISK* lp_disk;
    PDM_PART_TBL* p_tbl;
    s32 err;
    s32 i;

    if (p_disk == NULL || buf == NULL || is_master_boot == NULL) {
        return 1;
    }
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err != 0) {
        return err;
    }
    *is_master_boot = 0;
    if (buf[0x1FE] != 0x55 || buf[0x1FF] != 0xAA) {
        return 0;
    }
    VFipdm_mbr_get_table(buf, 0, &mbr);

    lp_disk = &lbl_8053A6E0.disk[(u8)(u32)p_disk];
    p_tbl = mbr.partition_table;
    for (i = 0; i < 4; i++) {
        u32 num;
        u32 start;

        start = p_tbl[i].lba_start_sector;
        num = p_tbl[i].lba_num_sectors;
        if (num > (u32)(-1 - start) || start + num > lp_disk->disk_info.total_sectors) {
            *is_master_boot = 0;
            break;
        }
        if (start != 0) {
            *is_master_boot = 1;
        }
    }

    if (*is_master_boot == 0 && mbr.partition_table[0].lba_start_sector == 0 && mbr.partition_table[1].lba_start_sector == 0 &&
        mbr.partition_table[2].lba_start_sector == 0 && mbr.partition_table[3].lba_start_sector == 0) {
        VFipdm_bpb_check_boot_sector(buf, &is_boot);
        if (is_boot == 0) {
            *is_master_boot = 1;
        } else {
            *is_master_boot = 0;
        }
    }
    return 0;
}

s32 VFipdm_mbr_get_mbr_part_table(PDM_DISK* p_disk, PDM_MBR* p_mbr) {
    u8 buf[0x200];
    u32 num_success;
    u32 is_master;
    s32 err;

    if (p_disk == NULL || p_mbr == NULL) {
        return 1;
    }
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err != 0) {
        return err;
    }
    err = VFipdm_disk_physical_read(p_disk, buf, 0, 1, 0x200, &num_success);
    if (err != 0) {
        return err;
    }
    VFipdm_mbr_check_master_boot_record(p_disk, buf, &is_master);
    if (is_master != 0) {
        VFipdm_mbr_get_table(buf, 0, p_mbr);
    } else {
        return 5;
    }
    return 0;
}

s32 VFipdm_mbr_get_epbr_part_table(PDM_DISK* p_disk, PDM_MBR* p_mbr) {
    u8 buf[0x200];
    PDM_DISK_INFO disk_info;
    u32 num_success;
    u32 is_master;
    u32 sector;
    u16 i;
    s32 err;

    if (p_disk == NULL || p_mbr == NULL) {
        return 1;
    }
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err != 0) {
        return err;
    }
    sector = 0;
    for (i = 0; i < 4; i++) {
        if (p_mbr->partition_table[i].partition_type == 5 || p_mbr->partition_table[i].partition_type == 0xF) {
            sector = p_mbr->epbr_base_sector + p_mbr->partition_table[i].lba_start_sector;
            break;
        }
    }
    if (i == 4) {
        return 7;
    }
    err = VFipdm_disk_get_media_information(p_disk, &disk_info);
    if (err != 0) {
        return err;
    }
    err = VFipdm_disk_physical_read(p_disk, buf, sector * (disk_info.bytes_per_sector >> 9), 1, 0x200, &num_success);
    if (err != 0) {
        return err;
    }
    VFipdm_mbr_check_master_boot_record(p_disk, buf, &is_master);
    if (is_master != 0) {
        VFipdm_mbr_get_table(buf, sector, p_mbr);
    } else {
        return 6;
    }
    return 0;
}

#pragma pop

// ---------------------------------------------------------------- pdm_dskmng

// TODO: clean up, give variables real names
s32 VFipdm_open_disk(PDM_INIT_DISK* p_init_disk_tbl, PDM_DISK** pp_disk) {
    s32 err;

    if (pp_disk == NULL) {
        return 1;
    }
    *pp_disk = NULL;
    err = VFipdm_disk_open_disk(p_init_disk_tbl, pp_disk);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 fn_803ACCC8(PDM_DISK* p_disk, u16 part_id, PDM_PARTITION** pp_part); // VFipdm_part_open_partition

s32 fn_803ACCC8(PDM_DISK* p_disk, u16 part_id, PDM_PARTITION** pp_part) { // VFipdm_part_open_partition
    PDM_PARTITION* p_part;
    u16 part_no;
    u16 handle_no;
    u32 is_insert;
    s32 err;

    if (p_disk == NULL || pp_part == NULL) {
        return 1;
    }
    err = VFipdm_part_get_handle(p_disk, part_id, &p_part, &part_no, &handle_no);
    if (err != 0) {
        return err;
    }
    p_part->signature++;
    p_part->signature &= 0xFFFF;
    p_part->open_part_cnt++;
    lbl_8053A6E0.partition_handle[handle_no].signature = p_part->signature;
    lbl_8053A6E0.partition_handle[handle_no].handle = p_part;
    err = VFipdm_disk_check_media_insert(p_disk, &is_insert);
    if (err != 0) {
        return err;
    }
    if (is_insert != 0) {
        p_part->status |= 4;
    }
    *pp_part = (PDM_PARTITION*)((part_no & 0xFF) | 0x400 | (lbl_8053A6E0.partition[part_no].signature << 16));
    return 0;
}

s32 VFipdm_open_partition(PDM_DISK* p_disk, s32 part_id, PDM_PARTITION** pp_part) {
    s32 err;

    if (p_disk == NULL) {
        return 1;
    }
    if (pp_part == NULL) {
        return 1;
    }
    *pp_part = NULL;
    err = fn_803ACCC8(p_disk, part_id, pp_part);
    if (err != 0) {
        return err;
    }
    return 0;
}

// TODO: clean up, give variables real names
s32 VFipdm_close_disk(PDM_DISK* p_disk) {
    if (p_disk == NULL) {
        return 1;
    }
    return VFipdm_disk_close_disk(p_disk);
}

s32 VFipdm_close_partition(PDM_PARTITION* p_part) {
    s32 err;

    if (p_part == NULL) {
        return 1;
    }
    err = VFipdm_part_close_partition(p_part);
    if (err != 0) {
        return err;
    }
    return 0;
}

// ---------------------------------------------------------------- pf_cache

u32 VFiPFCACHE_SearchForFreePage(PF_CACHE_PAGE* p_head, PF_CACHE_PAGE** pp_page) {
    PF_CACHE_PAGE* p_page = p_head->p_prev;

    while (p_page != p_head) {
        if (!(p_page->stat & 1)) {
            *pp_page = p_page;
            return 1;
        }
        if (p_page->sector != 0xFFFFFFFF) {
            *pp_page = p_page;
            return 0;
        }
        p_page = p_page->p_prev;
    }
    if (!(p_page->stat & 1)) {
        *pp_page = p_page;
        return 1;
    }
    if (p_page->sector != 0xFFFFFFFF) {
        *pp_page = p_page;
        return 0;
    }
    *pp_page = NULL;
    return 0;
}

s32 VFiPFCACHE_FlushPageIfNeeded(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    u32 num_success;
    u8* p_mod_sbuf;
    u32 num_sector;
    u32 sector;
    s32 err;

    if (p_page != NULL && (p_page->stat & 2)) {
        if (p_page->sector != 0xFFFFFFFF) {
            p_mod_sbuf = p_page->p_mod_sbuf;
            sector = p_page->sector + ((u32)(p_mod_sbuf - p_page->buffer) >> p_vol->bpb.log2_bytes_per_sector);
            num_sector = ((u32)p_page->p_mod_ebuf >> p_vol->bpb.log2_bytes_per_sector) - ((u32)p_mod_sbuf >> p_vol->bpb.log2_bytes_per_sector) + 1;
            err = VFiPFDRV_lwrite(p_vol, p_mod_sbuf, sector, num_sector, &num_success);
            if (err != 0) return err;
            if (num_success != num_sector) return 0x11;
            if (p_page->stat & 4) {
                err = VFiPFFAT_UpdateAlternateFATEntry(p_vol, p_mod_sbuf, sector, num_sector);
                if (err != 0) return err;
            }
            p_page->p_mod_sbuf = NULL;
            p_page->p_mod_ebuf = NULL;
            p_page->stat &= ~2;
        }
    }
    return 0;
}

static inline void pfcache_free_page(PF_CACHE_PAGE** pp_head, PF_CACHE_PAGE* p_page) {
    PF_CACHE_PAGE* p_head;

    p_page->stat &= 0xFFFC;
    p_page->p_mod_sbuf = NULL;
    p_page->p_mod_ebuf = NULL;
    p_page->sector = 0xFFFFFFFF;
    p_page->signature = NULL;
    p_head = *pp_head;
    if (p_page == p_head) {
        *pp_head = p_page->p_next;
    } else if (p_page != p_head->p_prev) {
        p_page->p_prev->p_next = p_page->p_next;
        p_page->p_next->p_prev = p_page->p_prev;
        p_head = *pp_head;
        p_page->p_next = p_head;
        p_page->p_prev = (*pp_head)->p_prev;
        p_head->p_prev = p_page;
        p_page->p_prev->p_next = p_page;
    }
}

s32 VFiPFCACHE_DoReadPage(PF_VOLUME* p_vol, PF_CACHE_PAGE** pp_head, u32 sector, PF_CACHE_PAGE** pp_page, u32 set_sig) {
    u32 num_success;
    u32 is_hit;
    s32 err;
    PF_CACHE_PAGE* p_page;

    err = VFiPFCACHE_DoAllocatePage(p_vol, pp_head, sector, pp_page, &is_hit);
    if (err != 0) {
        return err;
    }
    if (is_hit == 0) {
        p_page = *pp_page;
        err = VFiPFDRV_lread(p_vol, p_page->buffer, p_page->sector, p_page->size, &num_success);
        if (err != 0) {
            pfcache_free_page(pp_head, *pp_page);
            return err;
        }
        p_page = *pp_page;
        if (num_success != p_page->size && p_vol->bpb.total_sectors != p_page->sector + num_success) {
            pfcache_free_page(pp_head, p_page);
            return 0x11;
        }
        p_page->stat = p_page->stat & ~2;
        (*pp_page)->p_mod_sbuf = NULL;
        (*pp_page)->p_mod_ebuf = NULL;
        if (set_sig != 0) {
            (*pp_page)->signature = p_vol->cache.signature;
        } else {
            (*pp_page)->signature = NULL;
        }
    }
    return 0;
}

s32 VFiPFCACHE_DoFlushCache(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_head) {
    PF_CACHE_PAGE* p_page;
    s32 err;
    u32 is_modified;
    u32 is_flushed;
    int is_ok;

    is_flushed = 0;
    p_page = p_head;
    err = 0;

    if (!(p_head->stat & 1)) {
        return 0;
    }

    do {
        s32 ret;

        if (!(p_page->stat & 1)) {
            break;
        }

        is_modified = 0;
        if (p_page != NULL && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) {
            is_modified = 1;
        }

        ret = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
        if (is_modified != 0 && ret == 0) {
            is_flushed = 1;
        }

        if (ret != 0 && err == 0) {
            err = ret;
        }

        p_page = p_page->p_next;
    } while (p_page != p_head);

    if (is_flushed != 0) {
        is_ok = err == 0;
        if (dCommon_FlushFromVol(p_vol, is_ok) != 0 && is_ok == 1) {
            return 0x11;
        }
    }

    return err;
}

void VFiPFCACHE_SetCache(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_cache_page, u8 (*p_cache_buf)[512], u16 num_fat_pages, u16 num_data_pages) {
    p_vol->cache.pages = p_cache_page;
    p_vol->cache.buffers = p_cache_buf;
    p_vol->cache.num_fat_pages = num_fat_pages;
    p_vol->cache.num_data_pages = num_data_pages;
}

void VFiPFCACHE_SetFATBufferSize(PF_VOLUME* p_vol, u32 size) {
    if (size != 0) {
        p_vol->cache.fat_buff_size = size;
    }
}

void VFiPFCACHE_SetDataBufferSize(PF_VOLUME* p_vol, u32 size) {
    if (size != 0) {
        p_vol->cache.data_buff_size = size;
    }
}

s32 VFiPFCACHE_UpdateModifiedSector(PF_CACHE_PAGE* p_page) {
    if (p_page->p_mod_sbuf == NULL) {
        p_page->stat |= 2;
        p_page->p_mod_ebuf = p_page->p_mod_sbuf = p_page->p_buf;
    } else if (p_page->p_buf < p_page->p_mod_sbuf) {
        p_page->p_mod_sbuf = p_page->p_buf;
    } else if (p_page->p_buf > p_page->p_mod_ebuf) {
        p_page->p_mod_ebuf = p_page->p_buf;
    }

    return 0;
}

void VFiPFCACHE_FreeFATPage(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    PF_CACHE_PAGE* p_head = p_vol->cache.p_current_fat;

    if (p_head == NULL) {
        return;
    }
    p_page->p_mod_sbuf = NULL;
    p_page->stat = p_page->stat & 0xFFFC;
    p_page->p_mod_ebuf = NULL;
    p_page->sector = 0xFFFFFFFF;
    p_page->signature = NULL;
    p_head = p_vol->cache.p_current_fat;
    if (p_page == p_head) {
        p_vol->cache.p_current_fat = p_page->p_next;
        return;
    }
    if (p_page == p_head->p_prev) {
        return;
    }
    p_page->p_prev->p_next = p_page->p_next;
    p_page->p_next->p_prev = p_page->p_prev;
    p_head = p_vol->cache.p_current_fat;
    p_page->p_next = p_head;
    p_page->p_prev = p_vol->cache.p_current_fat->p_prev;
    p_head->p_prev = p_page;
    p_page->p_prev->p_next = p_page;
}

void VFiPFCACHE_FreeDataPage(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    PF_CACHE_PAGE* p_head;
    u16 stat;

    if (p_vol->cache.p_current_data == NULL) {
        return;
    }
    stat = p_page->stat;
    p_page->p_mod_sbuf = NULL;
    p_page->stat = stat & 0xFFFC;
    p_page->p_mod_ebuf = NULL;
    p_page->sector = 0xFFFFFFFF;
    p_page->signature = NULL;
    p_head = p_vol->cache.p_current_data;
    if (p_page == p_head) {
        p_vol->cache.p_current_data = p_page->p_next;
        return;
    }
    if (p_page == p_head->p_prev) {
        return;
    }
    p_page->p_prev->p_next = p_page->p_next;
    p_page->p_next->p_prev = p_page->p_prev;
    p_head = p_vol->cache.p_current_data;
    p_page->p_next = p_head;
    p_page->p_prev = p_vol->cache.p_current_data->p_prev;
    p_head->p_prev = p_page;
    p_page->p_prev->p_next = p_page;
}

s32 VFiPFCACHE_ReadFATPage(PF_VOLUME* p_vol, u32 sector, PF_CACHE_PAGE** pp_page) {
    s32 err = VFiPFCACHE_DoReadPage(p_vol, &p_vol->cache.p_current_fat, sector, pp_page, 0);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_ReadDataPage(PF_VOLUME* p_vol, u32 sector, PF_CACHE_PAGE** pp_page, u32 set_sig) {
    s32 err = VFiPFCACHE_DoReadPage(p_vol, &p_vol->cache.p_current_data, sector, pp_page, set_sig);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_AllocateFATPage(PF_VOLUME* p_vol, u32 sector, PF_CACHE_PAGE** pp_page) {
    s32 err;
    u32 is_hit;

    if (p_vol->cache.p_current_fat == NULL) {
        p_vol->cache.pages->buffer = (u8*)p_vol->cache.buffers;
        p_vol->cache.pages->p_buf = (u8*)p_vol->cache.buffers;
        *pp_page = p_vol->cache.pages;
        return 0;
    }
    err = VFiPFCACHE_DoAllocatePage(p_vol, &p_vol->cache.p_current_fat, sector, pp_page, &is_hit);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_AllocateDataPage(PF_VOLUME* p_vol, u32 sector, PF_CACHE_PAGE** pp_page) {
    s32 err;
    u32 is_hit;

    if (p_vol->cache.p_current_data == NULL) {
        p_vol->cache.pages->buffer = (u8*)p_vol->cache.buffers;
        p_vol->cache.pages->p_buf = (u8*)p_vol->cache.buffers;
        *pp_page = p_vol->cache.pages;
        return 0;
    }
    err = VFiPFCACHE_DoAllocatePage(p_vol, &p_vol->cache.p_current_data, sector, pp_page, &is_hit);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_WriteFATPage(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    s32 err = VFiPFCACHE_DoWritePage(p_vol, &p_vol->cache.p_current_fat, p_page, 0);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_WriteDataPage(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page, u32 set_sig) {
    s32 err = VFiPFCACHE_DoWritePage(p_vol, &p_vol->cache.p_current_data, p_page, set_sig);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_WriteFATSectorAndFreeIfNeeded(PF_VOLUME* p_vol, const u8* p_buf, u32 sector) {
    s32 err;

    if (sector >= p_vol->bpb.total_sectors) {
        return 0x10;
    }

    err = VFiPFCACHE_DoWriteSector(p_vol, &p_vol->cache.p_current_fat, p_buf, sector);
    if (err != 0) {
        return err;
    }
    return 0;
}

PF_CACHE_PAGE* VFiPFCACHE_SearchDataCache(PF_VOLUME* p_vol, u32 sector) {
    return VFiPFCACHE_SearchForPage(p_vol, p_vol->cache.p_current_data, sector);
}

s32 VFiPFCACHE_FlushDataCacheSpecific(PF_VOLUME* p_vol, void* signature) {
    s32 err;
    PF_CACHE_PAGE* p_head;
    PF_CACHE_PAGE* p_page;
    u32 is_modified;
    u32 is_flushed;

    err = 0;
    is_flushed = 0;
    if ((p_vol->cache.mode & 7) != 0) {
        p_head = p_vol->cache.p_current_data;
        if (p_head->signature == NULL || p_head->signature == signature) {
            if (p_head != NULL && (p_head->stat & 2) && p_head->sector != 0xFFFFFFFF) {
                is_flushed = 1;
            }
            err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_head);
            if (err != 0) {
                return err;
            }
        }
        for (p_page = p_head->p_next; p_page != p_head; p_page = p_page->p_next) {
            if (p_page->signature == NULL || p_page->signature == signature) {
                is_modified = 0;
                if (p_page != NULL && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) {
                    is_modified = 1;
                }
                err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
                if (err != 0) {
                    if (is_flushed != 0) {
                        dCommon_FlushFromVol(p_vol, 0);
                    }
                    return err;
                }
                if (is_modified != 0) {
                    is_flushed = 1;
                }
            }
        }
        if (is_flushed != 0) {
            if (dCommon_FlushFromVol(p_vol, 1) != 0) {
                return 0x11;
            }
        }
    }
    return err;
}

s32 VFiPFCACHE_FlushFATCache(PF_VOLUME* p_vol) {
    s32 err = VFiPFCACHE_DoFlushCache(p_vol, p_vol->cache.p_current_fat);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_FlushAllCaches(PF_VOLUME* p_vol) {
    s32 err;

    err = VFiPFCACHE_DoFlushCache(p_vol, p_vol->cache.p_current_fat);
    if (err != 0) {
        return err;
    }
    err = VFiPFCACHE_DoFlushCache(p_vol, p_vol->cache.p_current_data);
    if (err != 0) {
        return err;
    }
    return 0;
}

// ---------------------------------------------------------------- pf_dir

s32 VFiPFDIR_p_fsfirst(PF_VOLUME* p_vol, PF_STR* p_path, s8 attr, PF_DTA* p_dta) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    PF_STR dir_path;
    PF_STR filename;
    s32 err;

    err = fn_803BE3D0(p_path, &dir_path, &filename);
    if (err != 0) return err;

    err = fn_803B5644(&iter, &ent, p_vol, &dir_path);
    if (err != 0) return err;

    if (!(ent.attr & 0x10)) return 0x14;

    p_dta->start_cluster = ent.start_cluster;
    p_dta->index = 0;
    p_dta->p_vol = ent.p_vol;
    p_dta->attr = attr;
    p_dta->status = 0;

    if (VFiPFSTR_GetCodeMode(&filename) == 1) {
        fn_803BF90C(p_dta->pattern, NULL, &filename);
        p_dta->status |= 1;
    } else {
        fn_803BF90C(p_dta->pattern, (u8*)p_dta->w_pattern, &filename);
        p_dta->status |= 2;
    }

    return VFiPFDIR_p_fsnext(p_dta);
}

void VFiPFDIR_FinalizeAllDirs(PF_VOLUME* p_vol) {
    u32 i;
    u32 zero;
    PF_SDD* p_sdd;

    zero = 0;
    i = 0;
    do {
        p_sdd = &p_vol->sdds[(u16)i];
        p_sdd->stat = zero;
        VFiPFFAT_FinalizeFFD(&p_sdd->ffd);
        i++;
    } while (i < 3);

    p_vol->udds[0].stat &= ~1;
    p_vol->udds[1].stat &= ~1;
    p_vol->udds[2].stat &= ~1;
    p_vol->num_opened_directories = 0;
}

s32 VFiPFDIR_fsnext(PF_DTA* p_dta) {
    PF_VOLUME* p_vol;
    s32 err;

    if (p_dta == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = p_dta->p_vol;
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = VFiPFDIR_p_fsnext(p_dta);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    }
    return err;
}

s32 VFiPFDIR_chdir(PF_STR* p_path) {
    PF_VOLUME* p_vol;
    s32 err;

    if (p_path == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    if (VFiPFSTR_StrNCmp(p_path, lbl_8059FE30, 1, 0, 1) == 0) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    p_vol = VFiPFPATH_GetVolumeFromPath(p_path);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 9;
        return 9;
    }

    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    err = fn_803B11A4(p_vol, p_path);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    } else {
        VFiPFVOL_SetCurrentVolume(p_vol);
    }

    return err;
}

// TODO: clean up, give variables real names
void fn_803B2968(unsigned char *p)
{
    int i;

    p[0] = 0x2E;
    for (i = 1; i < 11; i++) {
        p[i] = 0x20;
    }
}

// TODO: clean up, give variables real names
void fn_803B29A0(unsigned char *p)
{
    int i;

    for (i = 0; i < 2; i++) {
        p[i] = 0x2E;
    }
    for (i = 2; i < 11; i++) {
        p[i] = 0x20;
    }
}

// ---------------------------------------------------------------- pf_entry

s32 VFiPFENT_findEmptyTailSFN(PF_DIR_ENT* p_ent_containig_dir, const s8* name, u32* p_tails) {
    PF_FAT_HINT hint;
    PF_FFD ffd;
    u32 tail_index;
    s32 err;
    u32 i;
    PF_VOLUME* p_vol = p_ent_containig_dir->p_vol;

    *p_tails = 1;
    VFiPFFAT_InitFFD(&ffd, &hint, p_ent_containig_dir->p_vol, &p_ent_containig_dir->start_cluster);
    for (tail_index = 1; tail_index <= 999999; tail_index += p_vol->tail_entry.tracker_size * 32) {
        err = VFiPFENT_searchEmptyTailSFN(&ffd, tail_index, name, p_vol->tail_entry.tracker_bits);
        if (err != 0) return err;
        for (i = 0; i < p_vol->tail_entry.tracker_size; i++) {
            if (p_vol->tail_entry.tracker_bits[i] != 0xFFFFFFFF) {
                while (p_vol->tail_entry.tracker_bits[i] & 1) {
                    p_vol->tail_entry.tracker_bits[i] >>= 1;
                    ++*p_tails;
                }
                tail_index = 1000000;
                break;
            }
            *p_tails += 32;
        }
    }
    return 0;
}

s32 VFiPFENT_compareEntryName(PF_DIR_ENT* p_ent, PF_STR* p_pattern, u8 attr) {
    u8 buf[11];
    u8 sum;
    u16 i;
    s32 result = 1;

    if (p_ent->num_entry_LFNs != 0 && p_ent->ordinal == 1) {
        VFiPFPATH_putShortName(buf, p_ent->short_name, 0);
        sum = 0;
        for (i = 0; i < 11; i++) {
            sum = (u8)(((sum & 1) ? 0x80 : 0) + (sum >> 1) + buf[i]);
        }
        if (p_ent->check_sum == sum) {
            result = VFiPFPATH_cmpNameUni(p_ent->long_name, p_pattern) != 0;
        }
    }
    if (result == 1) {
        if ((lbl_8053B248.setting & 2) == 2 && !(attr & 8)) {
            if (VFiPFPATH_cmpName(p_ent->short_name, p_pattern, 0) == 0) result = 0;
        } else {
            if (VFiPFPATH_cmpName(p_ent->short_name, p_pattern, 1) == 0) result = 0;
        }
    }
    return result;
}

s32 VFiPFDIR_fsfirst(PF_STR* p_path, u32 attr, PF_DTA* p_dta) {
    PF_VOLUME* p_vol;
    s32 err;

    if (p_path == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = VFiPFPATH_GetVolumeFromPath(p_path);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 9;
        return 9;
    }
    if (p_dta == NULL) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    if (attr != 0x7F && ((attr & 0xFFFFFF00) || (s32)(attr & 0x18) == 0x18)) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    // BYTES: the original entry point receives the full attribute word.
    err = ((s32 (*)(PF_VOLUME*, PF_STR*, u32, PF_DTA*))VFiPFDIR_p_fsfirst)(p_vol, p_path, attr, p_dta);
    if (err != 0) {
        p_dta->p_vol = NULL;
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    }
    return err;
}

u8 VFiPFENT_CalcCheckSum(PF_DIR_ENT* p_ent) {
    u8 buf[11];
    u8 sum;
    u16 i;

    VFiPFPATH_putShortName(buf, p_ent->short_name, 0);
    sum = 0;
    for (i = 0; i < 11; i++) {
        sum = (u8)(((sum & 1) ? 0x80 : 0) + (sum >> 1) + buf[i]);
    }
    return sum;
}

void VFiPFENT_LoadShortNameFromBuf(PF_DIR_ENT* p_ent, const u8* buf) {
    VFiPFPATH_getShortName(p_ent->short_name, buf, buf[0xb]);
    if (p_ent->short_name[0] == 5) {
        p_ent->short_name[0] = -0x1B;
    }
}

// The SDK byte swap macros (FAT fields are little endian). A swapped 16-bit value stored to a u16 compiles to sthbrx.
#define VF_SWAP16(x) ((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00))
#define VF_SWAP32(x) (((x) >> 24) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))
// TODO: clean up - the donor spellings (no outer parentheses) used by the donor bodies below
#define SWAP16(x) (((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)
#define SWAP32(x) ((x) >> 24) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24)

// Prototypes of functions that are used before their definition.
s32 VFiPFENT_ITER_Retreat(PF_ENT_ITER* p_iter, u32 may_allocate);
s32 VFiPFPATH_GetNextTokenOfPath(PF_STR* p_str, u32 wildcard);
u32 VFiPFPATH_MatchFileNameWithPattern(const s8* file_name, PF_STR* p_pattern, u32 is_long_name);
u32 VFiPFPATH_parseShortName(s8* pDest, PF_STR* p_pattern);
// The character class table of the path parser (bit 0: valid in a long name, bit 1: valid in a short name).
extern const u8 lbl_80416950[96];
#define VFipf_valid_fn_char lbl_80416950

u32 VFiPFENT_compareAttr(u8 attr, u8 attr_required, u8 attr_unwanted) {
    u32 match;

    match = 1;
    if (attr == 0) {
        attr = 0x40;
    }
    if (attr_required & 0x80) {
        s32 unwanted = attr_unwanted & 0x7F;
        s32 required = attr_required & 0x7F;

        if ((required != 0 && (attr & required) != required) ||
            (unwanted != 0 && (attr & unwanted) == unwanted)) {
            match = 0;
        }
    } else if (attr_required != 0x7F && attr != attr_required &&
               ((attr & attr_required) == 0 || (attr & attr_unwanted) != 0)) {
        match = 0;
    }
    return match;
}

void VFiPFENT_loadEntryNumericFieldsFromBuf(PF_DIR_ENT* p_ent, const u8* buf) {
    p_ent->attr = buf[0x0B];
    p_ent->small_letter_flag = buf[0x0C];
    p_ent->create_time_ms = buf[0x0D];
    p_ent->create_time = VF_SWAP16(*(u16*)(buf + 0x0E));
    p_ent->create_date = VF_SWAP16(*(u16*)(buf + 0x10));
    p_ent->access_date = VF_SWAP16(*(u16*)(buf + 0x12));
    p_ent->modify_time = VF_SWAP16(*(u16*)(buf + 0x16));
    p_ent->modify_date = VF_SWAP16(*(u16*)(buf + 0x18));
    p_ent->file_size = VF_SWAP32(*(u32*)(buf + 0x1C));
    p_ent->start_cluster = ((VF_SWAP16(*(u16*)(buf + 0x14))) << 16) | ((u16)(VF_SWAP16(*(u16*)(buf + 0x1A))));
}

static inline void pfent_store_numeric(u8* buf, const PF_DIR_ENT* p_ent) {
    buf[0x0B] = p_ent->attr;
    buf[0x0C] = p_ent->small_letter_flag;
    buf[0x0D] = p_ent->create_time_ms;
    *(u16*)(buf + 0x0E) = VF_SWAP16(p_ent->create_time);
    *(u16*)(buf + 0x10) = VF_SWAP16(p_ent->create_date);
    *(u16*)(buf + 0x12) = VF_SWAP16(p_ent->access_date);
    *(u16*)(buf + 0x16) = VF_SWAP16(p_ent->modify_time);
    *(u16*)(buf + 0x18) = VF_SWAP16(p_ent->modify_date);
    *(u16*)(buf + 0x14) = VF_SWAP16((u16)(p_ent->start_cluster >> 16));
    *(u16*)(buf + 0x1A) = VF_SWAP16(p_ent->start_cluster);
    *(u32*)(buf + 0x1C) = VF_SWAP32(p_ent->file_size);
}

void fn_803B2B3C(u8* buf, const PF_DIR_ENT* p_ent) {
    pfent_store_numeric(buf, p_ent);
}

s32 VFiPFENT_findEntry(PF_FFD* p_ffd, PF_DIR_ENT* p_ent, u32 index_search_from, PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted) {
    u32 lpos;
    u32 ppos;

    return VFiPFENT_findEntryPos(p_ffd, p_ent, index_search_from, p_pattern, attr_required, attr_unwanted, &lpos, &ppos);
}

s32 VFiPFENT_allocateEntry(PF_DIR_ENT* p_ent, u8 num_entries, PF_FFD* p_ffd, u32* p_next_chain, PF_STR* p_filename) {
    u32 pos;

    return VFiPFENT_allocateEntryPos(p_ent, num_entries, p_ffd, p_next_chain, p_filename, &pos);
}

s32 VFiPFCLUSTER_GetAppendSize(PF_FILE* p_file, u32* p_size) {
    const u8* base;
    u32 rem;
    u32 max_chain;
    PF_SFD* p_sfd;
    PF_VOLUME* p_vol;
    u32 cluster_size;
    u32 aligned;
    u32 start_cluster;
    u32 file_size;
    u32 total;
    u32 num;
    u32 target;
    u32 cluster;
    u32 next;
    u32 eoc;
    u32 bit0;
    s32 err;

    base = (const u8*)&lbl_8053B248;
    *p_size = 0;
    if (base > (const u8*)p_file || base + sizeof(lbl_8053B248) < (const u8*)p_file) {
        return 10;
    }
    if (p_file == NULL) {
        goto bad26;
    }
    p_sfd = p_file->p_sfd;
    if (p_sfd == NULL) {
        goto bad26;
    }
    if ((p_file->stat & 1) == 0) {
        goto bad26;
    }
    bit0 = p_sfd->stat & 1;
    if (bit0 == 0) {
        goto bad26;
    }
    if ((p_sfd->stat & 2) != 0) {
        goto check_sfd_again;
    }
bad26:
    return 0x26;
check_sfd_again:
    if (bit0 == 0) {
        goto bad26b;
    }
    if ((p_sfd->stat & 2) != 0) {
        goto sfd_ok;
    }
bad26b:
    return 0x26;
sfd_ok:
    if (p_file == NULL) {
        p_vol = NULL;
    } else {
        p_vol = p_sfd->dir_entry.p_vol;
    }
    if (p_vol == NULL) {
        return 0x26;
    }
    start_cluster = p_sfd->dir_entry.start_cluster;
    cluster_size = (u32)p_vol->bpb.bytes_per_sector << p_vol->bpb.log2_sectors_per_cluster;
    if (start_cluster == 0) {
        goto done;
    }
    file_size = p_sfd->dir_entry.file_size;
    max_chain = p_sfd->ffd.last_cluster.max_chain_index;
    rem = file_size % cluster_size;
    aligned = file_size + (rem != 0 ? cluster_size - rem : 0);
    if (max_chain != 0) {
        total = (max_chain + 1) * cluster_size;
        goto store;
    }
    if (file_size != 0) {
        err = VFiPFFAT_TraceClustersChain(&p_sfd->ffd, start_cluster, file_size, &target, &cluster);
        if (err != 0) {
            return err;
        }
    } else {
        cluster = start_cluster;
    }
    eoc = VFiPFFAT_GetValueOfEOC2(p_vol);
    num = 0;
    while (cluster != eoc) {
        num++;
        err = VFiPFFAT_ReadValueToSpecifiedCluster(p_vol, cluster, &next);
        if (err != 0) {
            return err;
        }
        cluster = next;
    }
    total = aligned + num * cluster_size;
store:
    *p_size = total - aligned;
done:
    return 0;
}

s32 VFiPFFILE_p_finfo(PF_FILE* p_file, PF_INFO* p_info) {
    PF_VOLUME* p_vol;
    u32 cluster_size;
    u32 rem;
    s32 err;

    p_file->p_sfd->ffd.p_hint = &p_file->hint;
    if (p_file == NULL) {
        p_vol = NULL;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    p_info->file_size = p_file->p_sfd->dir_entry.file_size;
    p_info->io_pointer = p_file->cursor.position;
    cluster_size = p_vol->bpb.bytes_per_sector << p_vol->bpb.log2_sectors_per_cluster;
    if (p_file->p_sfd->dir_entry.start_cluster != 0) {
        err = VFiPFCLUSTER_GetAppendSize(p_file, &p_info->allocated_size);
        if (err != 0) {
            return err;
        }
        rem = p_file->p_sfd->dir_entry.file_size % cluster_size;
        p_info->empty_size = p_info->allocated_size + (rem != 0 ? cluster_size - rem : 0);
    } else {
        p_info->allocated_size = 0;
        p_info->empty_size = 0;
    }
    p_info->lock_mode = p_file->p_sfd->lock.mode & 3;
    p_info->lock_owner = p_file->p_sfd->lock.owner;
    p_info->lock_count = p_file->lock_count;
    p_info->lock_tcount = p_file->p_sfd->lock.count;
    return 0;
}

s32 VFiPFVOL_detach(s8 drv_char) {
    s16 index = VFipf_toupper(drv_char) - 'A';
    PF_VOLUME* p_vol;
    s32 err;

    if (index < 0 || index >= 26) {
        p_vol = NULL;
    } else {
        p_vol = &lbl_8053B248.volumes[index];
    }
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if (p_vol->flags & 2) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    if (!(p_vol->flags & 1)) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    err = VFiPFDRV_finalize(p_vol);
    err = (err != 0) ? err : 0;
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->flags &= ~1;
    lbl_8053B248.num_attached_drives--;
    return 0;
}

s32 VFiPFENT_GetRootDir(PF_VOLUME* p_vol, PF_DIR_ENT* p_ent) {
    if (p_vol == NULL) {
        return 10;
    }
    if (p_ent == NULL) {
        return 10;
    }
    if (!(p_vol->flags & 2)) {
        return 9;
    }
    p_ent->p_vol = p_vol;
    p_ent->long_name[0] = '\\';
    p_ent->long_name[1] = 0;
    p_ent->num_entry_LFNs = 0;
    p_ent->ordinal = 0;
    p_ent->check_sum = 0;
    p_ent->short_name[0] = '\\';
    p_ent->short_name[1] = 0;
    p_ent->small_letter_flag = 0;
    p_ent->attr = 0x10;
    p_ent->create_time_ms = 0;
    p_ent->create_time = 0;
    p_ent->create_date = 0;
    p_ent->access_date = 0;
    p_ent->modify_time = 0;
    p_ent->modify_date = 0;
    p_ent->file_size = 0;
    p_ent->path_len = 3;
    p_ent->start_cluster = 1;
    p_ent->entry_sector = 0xFFFFFFFF;
    p_ent->entry_offset = 0;
    return 0;
}

u8 VFiPFENT_getcurrentDateTimeForEnt(u16* p_date, u16* p_time) {
    PF_SYS_DATE sdate;
    PF_SYS_TIME stime;

    VFiPFSYS_TimeStamp(&sdate, &stime);
    *p_date = (((sdate.sys_year - 1980) << 9) & 0xFE00) | ((sdate.sys_month << 5) & 0x1E0) | (sdate.sys_day & 0x1F);
    *p_time = (((stime.sys_hour << 11) & 0xF800) | ((stime.sys_min << 5) & 0x7E0) | ((stime.sys_sec >> 1) & 0x1F));
    return stime.sys_ms;
}

static inline s32 pfent_iter_initialize(PF_ENT_ITER* p_iter, u32 index_start_from) {
    u32 num_success;
    s32 err;
    u32 index;
    s32 status;
    s32 read_err;
    u8 log2;

    p_iter->p_vol = p_iter->ffd.p_vol;
    if (p_iter->p_vol == NULL)
        return 10;

    index = p_iter->index;
    log2 = p_iter->p_vol->bpb.log2_bytes_per_sector - 5;
    p_iter->log2_entries_per_sector = log2;
    p_iter->index = index_start_from;
    p_iter->offset_mask = (1 << p_iter->log2_entries_per_sector) - 1;
    p_iter->index = index_start_from;
    p_iter->file_sector_index = 0xFFFFFFFF;

    err = VFiPFENT_RecalcEntryIterator(p_iter, 0);
    if (err != 0) {
        p_iter->index = index;
        VFiPFENT_RecalcEntryIterator(p_iter, 0);
    } else {
        if (p_iter->sector == 0xFFFFFFFF) {
            status = 16;
        } else {
            read_err = VFiPFSEC_ReadData(p_iter->p_vol, p_iter->buf, p_iter->sector, p_iter->offset, 32, &num_success, 0);
            status = 17;
            if (num_success == 32)
                status = read_err;
        }
        err = status != 0 ? status : 0;
    }

    return err;
}

s32 VFiPFENT_ITER_IteratorInitialize(PF_ENT_ITER* p_iter, u32 index_start_from) {
    u32 num_success;
    s32 err;
    u32 index;
    s32 status;
    s32 read_err;
    u8 log2;

    p_iter->p_vol = p_iter->ffd.p_vol;
    if (p_iter->p_vol == NULL)
        return 10;

    index = p_iter->index;
    log2 = p_iter->p_vol->bpb.log2_bytes_per_sector - 5;
    p_iter->file_sector_index = 0xFFFFFFFF;
    p_iter->index = index_start_from;
    p_iter->log2_entries_per_sector = log2;
    p_iter->offset_mask = (1 << p_iter->log2_entries_per_sector) - 1;

    err = VFiPFENT_RecalcEntryIterator(p_iter, 0);
    if (err != 0) {
        p_iter->index = index;
        VFiPFENT_RecalcEntryIterator(p_iter, 0);
    } else {
        if (p_iter->sector == 0xFFFFFFFF) {
            status = 16;
        } else {
            read_err = VFiPFSEC_ReadData(p_iter->p_vol, p_iter->buf, p_iter->sector, p_iter->offset, 32, &num_success, 0);
            status = 17;
            if (num_success == 32)
                status = read_err;
        }
        err = status != 0 ? status : 0;
    }

    return err;
}

// HYPOTHESIS: VFiPFENT_ITER_FindEntry (named by the map); DoFindEntry is defined elsewhere in the original unit.
s32 VFiPFENT_ITER_DoFindEntry(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted, u32* p_is_found, u32 is_skip);

s32 fn_803B555C(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted, u32* p_is_found, u32 is_skip) {
    s32 err;

    if (p_ent == NULL) {
        return 10;
    }
    if (p_pattern->p_head == NULL) {
        return 10;
    }
    if (VFiPFSTR_StrLen(p_pattern) == 0) {
        return 10;
    }
    if (p_is_found == NULL) {
        return 10;
    }
    *p_is_found = 0;
    if ((attr_required & attr_unwanted) != 0) {
        return 10;
    }
    err = VFiPFENT_ITER_DoFindEntry(p_iter, p_ent, p_pattern, attr_required, attr_unwanted, p_is_found, is_skip);
    return err != 0 ? err : 0;
}

// HYPOTHESIS: VFiPF_LE16_TO_U16_STR (named by the map): swaps each byte pair of a UTF-16 string.
void fn_803A9958(u8* p_str, u32 length) {
    u32 i;

    for (i = 0; i < length; i += 2) {
        const char tmp = p_str[i];
        p_str[i] = p_str[i + 1];
        p_str[i + 1] = tmp;
    }
}

s32 VFiPFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src) {
    const u16* cur;
    s32 index;
    s16 oem_width;
    s16 uni_width;
    u16 dot[2];
    u16 space[2];

    if ((lbl_8053B248.setting & 2) == 2) {
        dot[0] = '.';
        dot[1] = 0;
        space[0] = ' ';
        space[1] = 0;
        cur = src;
        while (*cur != 0) {
            if (VFipf_w_strncmp((u16*)src, dot, 1) == 0) {
                *dst = '.';
            } else if (VFipf_w_strncmp((u16*)src, space, 1) == 0) {
                *dst = ' ';
            } else {
                *dst = '_';
            }
            dst++;
            src++;
            cur++;
        }
    } else {
        index = 0;
        while (src[index] != 0) {
            s32 width = lbl_8053B248.codeset.unicode2oem(src + index, dst);
            VFiPFCODE_Divide_Width(width, &oem_width, &uni_width);
            dst += oem_width;
            index += uni_width >> 1;
        }
    }
    *dst = 0;
    return 0;
}

// HYPOTHESIS: VFiPFPATH_SetSearchPattern (named by the map).
void fn_803BF90C(u8* short_pattern, u8* long_pattern_bytes, PF_STR* p_pattern) {
    u16* long_pattern = (u16*)long_pattern_bytes;
    u16 star[2];

    if (VFiPFSTR_GetCodeMode(p_pattern) == 1) {
        if (VFipf_strcmp((u8*)p_pattern->p_head, (u8*)"*.*") == 0) {
            VFipf_strcpy((s8*)short_pattern, (const s8*)"*");
        } else {
            VFipf_strcpy((s8*)short_pattern, (const s8*)p_pattern->p_head);
        }
    } else {
        if (VFiPFSTR_StrCmp(p_pattern, (const s8*)"*.*") == 0) {
            star[0] = '*';
            star[1] = 0;
            VFipf_w_strcpy(long_pattern, star);
        } else {
            VFipf_w_strcpy(long_pattern, (const u16*)p_pattern->p_head);
        }
        if ((lbl_8053B248.setting & 2) == 2) {
            lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 1;
            VFiPFPATH_transformFromUnicodeToNormal((s8*)short_pattern, long_pattern);
            lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 2;
        } else {
            VFiPFPATH_transformFromUnicodeToNormal((s8*)short_pattern, long_pattern);
        }
    }
}

s32 VFiPFPATH_cmpName(const s8* sShort, PF_STR* p_pattern, u32 is_short_search) {
    u32 is_end = 0;
    char buf[13];
    char* cur = buf;
    const s8* pattern = VFiPFSTR_GetStrPos(p_pattern, 3);

    VFipf_strcpy((s8*)buf, sShort);
    if ((lbl_8053B248.setting & 2) == 2 && VFiPFSTR_GetCodeMode(p_pattern) == 2) {
        if (VFipf_strcmp((u8*)buf, (u8*)".") != 0 && VFipf_strcmp((u8*)buf, (u8*)"..") != 0
            && VFiPFPATH_CheckExtShortName(p_pattern, 3, 1) == 0 && is_short_search == 0) {
            return 1;
        }
    }
    if (VFipf_strcmp((u8*)pattern, (u8*)"*.") == 0) {
        while (*cur != 0 && *cur != '.') {
            cur++;
        }
        if (*cur == 0) {
            cur[0] = '.';
            cur[1] = 0;
        }
    } else if (*pattern == 0) {
        return 1;
    } else if (buf[0] == 0) {
        return 1;
    }
    return VFiPFPATH_cmpNameImpl((const s8*)buf, pattern, &is_end);
}

s32 VFiPFENT_MakeRootDir(PF_VOLUME* p_vol) {
    PF_CACHE_PAGE* p_page;
    u32 written;
    u32 sector;
    s32 err;

    if (p_vol == NULL) {
        return 10;
    }
    switch (p_vol->bpb.fat_type) {
    case 2:
        VFiPFFAT_MakeRootDir(p_vol);
        break;
    case 0:
    case 1:
        err = VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
        if (err != 0) {
            return err;
        }
        VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);
        for (sector = p_vol->bpb.first_root_dir_sector; sector < p_vol->bpb.first_data_sector; sector++) {
            err = VFiPFSEC_WriteData(p_vol, p_page->p_buf, sector, 0, p_vol->bpb.bytes_per_sector, &written, 0);
            if (err != 0) {
                VFiPFCACHE_FreeDataPage(p_vol, p_page);
                return err;
            }
            if (written != p_vol->bpb.bytes_per_sector) {
                VFiPFCACHE_FreeDataPage(p_vol, p_page);
                return 17;
            }
        }
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        break;
    default:
        return 7;
    }
    VFiPFVOL_LoadVolumeLabelFromBuf((const u8*)"NO NAME    ", p_vol);
    return 0;
}

s32 VFiPFPATH_putShortName(u8* pDirEntry, const s8* short_name, u8 attr) {
    s32 i = 0;

    while (i < 8 && *short_name != 0 && *short_name != '.') {
        *pDirEntry++ = *short_name++;
        i++;
    }
    if (i == 0) {
        i = 0;
        while (i < 2 && *short_name != 0) {
            *pDirEntry++ = *short_name++;
            i++;
        }
    }
    if (i > 8) {
        return 10;
    }
    if ((attr & 8) == 0) {
        while (i < 8) {
            *pDirEntry++ = ' ';
            i++;
        }
    }
    if (*short_name != 0) {
        if ((attr & 8) == 0) {
            short_name++;
        }
        while (*short_name != 0) {
            *pDirEntry++ = *short_name++;
            i++;
        }
    }
    while (i < 11) {
        *pDirEntry++ = ' ';
        i++;
    }
    return 0;
}

static inline s32 pfent_iter_advance(PF_ENT_ITER* p_iter, u32 may_allocate) {
    u32 num_success;
    u32 index;
    u32 next;
    s32 err;
    s32 status;

    index = p_iter->index;
    next = index + 1;
    if (index != next || p_iter->sector != 0xFFFFFFFF || may_allocate == 0) {
        p_iter->index = next;
        err = VFiPFENT_RecalcEntryIterator(p_iter, may_allocate);
        if (err != 0) {
            p_iter->index = index;
            VFiPFENT_RecalcEntryIterator(p_iter, 0);
        } else {
            if (p_iter->sector == 0xFFFFFFFF) {
                status = 0x10;
            } else {
                s32 read_err = VFiPFSEC_ReadData(p_iter->p_vol, p_iter->buf, p_iter->sector, p_iter->offset, 0x20, &num_success, 0);
                status = 0x11;
                if (num_success == 0x20)
                    status = read_err;
            }
            err = status != 0 ? status : 0;
        }
        if (err != 0)
            return err;
    }
    return 0;
}

s32 VFiPFENT_ITER_Advance(PF_ENT_ITER* p_iter, u32 may_allocate) {
    return pfent_iter_advance(p_iter, may_allocate);
}

// The iterator's sector-read helper also handles callers already at the end.
static inline s32 pfent_iter_read(PF_ENT_ITER* p_iter) {
    u32 num_success;
    s32 status;
    s32 err;

    if (p_iter->sector == 0xFFFFFFFF) {
        status = 0x10;
    } else {
        err = VFiPFSEC_ReadData(p_iter->p_vol, p_iter->buf, p_iter->sector, p_iter->offset, 0x20, &num_success, 0);
        status = 0x11;
        if (num_success == 0x20) status = err;
    }
    return status;
}

u32 VFiPFENT_ITER_IsAtLogicalEnd(PF_ENT_ITER* p_iter) {
    u32 sector_index;
    u32 index;
    s32 err;

    if (p_iter->sector == 0xFFFFFFFF || p_iter->buf[0] == 0 || p_iter->index >= 999999) {
        sector_index = p_iter->file_sector_index;
        index = p_iter->index;
        p_iter->index = (sector_index + 1) << p_iter->log2_entries_per_sector;
        err = VFiPFENT_RecalcEntryIterator(p_iter, 0);
        if (err != 0) {
            p_iter->index = index;
            p_iter->file_sector_index = sector_index;
            return 1;
        }
        if (p_iter->sector != 0xFFFFFFFF) {
            return pfent_iter_read(p_iter) != 0;
        }
        return 1;
    }
    return 0;
}

s32 VFiPFENT_ITER_FindCluster(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, u32 cluster, u32* p_is_found);

// The common body of GetEntryOfPath and its pattern variant below: walks the tokens of a path from the root or the current
// directory, finds each entry in turn and keeps the length of the path to the entry up to date, shortening it on "..".
// wildcard: the last token may be a pattern, and no length is kept. no_look_last_token: stop before the last token.
s32 fn_803B4910(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, PF_VOLUME* p_vol, PF_STR* p_path, u32 wildcard, u32 no_look_last_token) {
    PF_STR token;
    PF_FAT_HINT hint;
    PF_DIR_ENT dir_ent;
    const s8* p_pos;
    u32 is_found;
    u32 cluster;
    u32 name_len;
    s32 err;

    if (VFiPFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1) == 0) {
        VFiPFSTR_MoveStrPos(p_path, 2);
    }
    if (VFiPFSTR_StrNCmp(p_path, (const s8*)"\\", 1, 0, 1) == 0 || VFiPFSTR_StrNCmp(p_path, (const s8*)"/", 1, 0, 1) == 0) {
        err = VFiPFENT_GetRootDir(p_vol, p_ent);
        if (err != 0) {
            return err;
        }
        if ((u16)VFiPFSTR_StrNumChar(p_path, 1) == 1 && VFiPFSTR_StrNCmp(p_path, (const s8*)"", 2, 0, 1) == 0) {
            return 0;
        }
    } else {
        err = VFiPFVOL_GetCurrentDir(p_vol, p_ent);
        if (err != 0) {
            return err;
        }
    }

    p_pos = VFiPFSTR_GetStrPos(p_path, 1);
    VFiPFFAT_InitFFD(&p_iter->ffd, &hint, p_vol, &p_iter->ffd.start_cluster);
    p_iter->ffd.start_cluster = p_ent->start_cluster;
    VFiPFPATH_InitTokenOfPath(&token, (s8*)p_pos, VFiPFSTR_GetCodeMode(p_path));

    for (err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard); token.p_head != NULL; err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard)) {
        if (err != 0) {
            return err;
        }
        if (no_look_last_token != 0 && VFiPFSTR_StrNCmp(&token, (const s8*)"", 2, 0, 1) == 0) {
            break;
        }
        if (!(p_ent->attr & 0x10)) {
            return 2;
        }
        if ((u16)VFiPFSTR_StrLen(&token) == 0) {
            return 2;
        }
        p_iter->ffd.start_cluster = p_ent->start_cluster;
        VFiPFFAT_ResetFFD(&p_iter->ffd, &p_iter->ffd.start_cluster);
        err = pfent_iter_initialize(p_iter, 0);
        if (err != 0) {
            return err;
        }
        cluster = *p_iter->ffd.p_start_cluster;
        name_len = 0;
        if (VFiPFSTR_StrNCmp(&token, (const s8*)"..\\", 1, 0, 3) == 0 || VFiPFSTR_StrNCmp(&token, (const s8*)"../", 1, 0, 3) == 0 ||
            VFiPFSTR_StrCmp(&token, (const s8*)"..") == 0) {
            if (VFipf_strcmp((u8*)p_ent->short_name, (u8*)"..") != 0) {
                if (p_ent->num_entry_LFNs != 0) {
                    name_len = VFiPFPATH_GetLengthFromUnicode(p_ent->long_name) + 1;
                } else {
                    name_len = VFiPFPATH_GetLengthFromShortname(p_ent->short_name) + 1;
                }
            }
        }
        err = VFiPFENT_ITER_DoFindEntry(p_iter, p_ent, &token, 0x7F, 0, &is_found, 1);
        if (err != 0) {
            return err;
        }
        if (is_found == 0) {
            err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);
            if (err != 0) {
                return err;
            }
            return (token.p_head == NULL) + 2;
        }
        if (wildcard == 0) {
            if ((p_ent->attr & 0x10) && p_ent->start_cluster == 1) {
                p_ent->path_len = 3;
            } else if ((p_ent->attr & 0x10) && VFipf_strcmp((u8*)p_ent->short_name, (u8*)"..") == 0) {
                if (name_len != 0) {
                    p_ent->path_len -= name_len;
                } else {
                    dir_ent.start_cluster = p_ent->start_cluster;
                    VFiPFFAT_ResetFFD(&p_iter->ffd, &dir_ent.start_cluster);
                    err = pfent_iter_initialize(p_iter, 0);
                    if (err != 0) {
                        return err;
                    }
                    err = VFiPFENT_ITER_FindCluster(p_iter, &dir_ent, cluster, &is_found);
                    if (err != 0) {
                        return err;
                    }
                    if (is_found == 0) {
                        return 2;
                    }
                    if (dir_ent.num_entry_LFNs != 0) {
                        p_ent->path_len -= VFiPFPATH_GetLengthFromUnicode(dir_ent.long_name) + 1;
                    } else {
                        p_ent->path_len -= VFiPFPATH_GetLengthFromShortname(dir_ent.short_name) + 1;
                    }
                }
            } else if (!(p_ent->attr & 0x10) || p_ent->short_name[0] != '.') {
                p_ent->path_len = p_ent->path_len + (u16)VFiPFSTR_StrNumChar(&token, 1) + 1;
                if (VFiPFSTR_StrNCmp(&token, (const s8*)"", 2, 0, 1) != 0) {
                    p_ent->path_len -= (u16)VFiPFSTR_StrNumChar(&token, 2);
                }
            }
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
s32 VFiPFENT_ITER_GetEntryOfPath(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, PF_VOLUME* p_vol, PF_STR* p_path, u32 no_look_last_token) {
    return fn_803B4910(p_iter, p_ent, p_vol, p_path, 0, no_look_last_token);
}

// TODO: clean up, give variables real names
s32 fn_803B5644(PF_ENT_ITER* p_iter, PF_DIR_ENT* p_ent, PF_VOLUME* p_vol, PF_STR* p_path) {
    return fn_803B4910(p_iter, p_ent, p_vol, p_path, 1, 1);
}

// ---------------------------------------------------------------- pf_fat

s32 VFiPFFAT32_WriteFATEntry(PF_VOLUME* p_vol, u32 cluster, u32 value) {
    u32 fat_value = value;
    u32 sector;
    u16 pos;
    u32 offset;
    u32 entry;
    s32 err;

    if (p_vol == NULL) return 10;
    if ((cluster < 2 || cluster >= p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) return 14;
    offset = cluster * 4;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    err = VFiPFSEC_ReadFAT(p_vol, (u8*)&entry, sector, pos, 4);
    if (err != 0) return err;
    entry = ((entry << 24) | ((entry << 8) & 0xFF0000)) | ((entry >> 24) | ((entry >> 8) & 0xFF00));
    entry &= 0xF0000000;
    entry |= fat_value & 0x0FFFFFFF;
    entry = ((entry << 24) | ((entry << 8) & 0xFF0000)) | ((entry >> 24) | ((entry >> 8) & 0xFF00));
    return VFiPFSEC_WriteFAT(p_vol, (u8*)&entry, sector, pos, 4);
}

s32 VFiPFFAT_SearchForNumFreeClusters(PF_VOLUME* p_vol, u32 start_cluster, u32 end_cluster, u32 num_cluster, u32* p_start_free_cluster, u32* p_last_free_cluster) {
    u32 limit;
    u32 num_free;
    u32 best_start;
    u32 best_num;
    u32 wrapped;
    u32 first_cluster;
    u32 value;
    PF_CACHE_PAGE* p_page;
    s32 err;

    *p_start_free_cluster = 0xFFFFFFFF;
    *p_last_free_cluster = 0xFFFFFFFF;
    wrapped = 0;
    num_free = 0;
    best_start = 0xFFFFFFFF;
    limit = p_vol->bpb.num_clusters + 2;
    best_num = 0;
    if (start_cluster < 2 || start_cluster >= limit) {
        start_cluster = 2;
    }
    if (end_cluster < 2 || end_cluster >= limit) {
        end_cluster = limit - 1;
    }
    first_cluster = start_cluster;
    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, start_cluster);
    if (err != 0) {
        return err;
    }
    p_page->option = 0;

    while (start_cluster <= end_cluster) {
        if (limit <= start_cluster) {
            start_cluster = 2;
        }
        switch (p_vol->bpb.fat_type) {
        case FAT_12:
            err = VFiPFFAT12_ReadFATEntryPage(p_vol, (u16)start_cluster, &value, &p_page);
            break;
        case FAT_16:
            err = VFiPFFAT16_ReadFATEntryPage(p_vol, start_cluster, &value, &p_page);
            break;
        case FAT_32:
            err = VFiPFFAT32_ReadFATEntryPage(p_vol, start_cluster, &value, &p_page);
            break;
        default:
            err = 0xF;
            break;
        }
        if (err != 0) {
            return err;
        }
        if (value == 0) {
            if (*p_start_free_cluster == 0xFFFFFFFF) {
                *p_start_free_cluster = start_cluster;
            }
            num_free++;
            if (num_free >= num_cluster) {
                *p_last_free_cluster = start_cluster;
                return 0;
            }
        } else {
            if (best_num < num_free) {
                best_start = *p_start_free_cluster;
                best_num = num_free;
            }
            *p_start_free_cluster = 0xFFFFFFFF;
            num_free = 0;
        }
        start_cluster++;
        if (wrapped == 0 && num_free == 0 && start_cluster > 2 && start_cluster == end_cluster) {
            end_cluster = first_cluster;
            start_cluster = 2;
            wrapped = 1;
        }
    }

    if (best_num < num_free) {
        best_start = *p_start_free_cluster;
        best_num = num_free;
    }
    if (best_num != 0) {
        *p_start_free_cluster = best_start;
        *p_last_free_cluster = (best_num + best_start) - 1;
    }
    return 0;
}

s32 VFiPFFAT_UpdateFATEntry(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    s32 err = 0;

    if ((p_page->stat & 2) == 2) {
        err = VFiPFCACHE_WriteFATPage(p_vol, p_page);
    }

    return err;
}

// HYPOTHESIS: fsi_flag bit 1 means an FSINFO sector exists, bit 2 means its free count is stale.
s32 fn_803B80F0(PF_VOLUME* p_vol) { // VFiPFFAT_RefreshFSINFO
    u16 flag;
    s32 err;

    err = 0;
    if (p_vol->bpb.fat_type != FAT_32) {
        return 0xC;
    }
    flag = p_vol->fsi_flag;
    if ((flag & 2) == 0) {
        return 0x24;
    }
    if ((flag & 4) != 0) {
        err = VFiPFDRV_StoreFreeCountToFSINFO(p_vol);
    }
    return err;
}

s32 VFiPFFAT_GetContinuousSector(PF_FFD* p_ffd, u32 file_sector_index, u32 size, u32* p_sector, u32* p_num_sector) {
    PF_VOLUME* p_vol;
    u32 cluster;
    u32 sector;
    s32 err;

    cluster = 0xFFFFFFFF;
    if (p_ffd == NULL) {
        return 10;
    }
    if (p_ffd->p_hint == NULL) {
        return 10;
    }
    if (p_ffd->file_version == 0) {
        return 10;
    }
    if (p_ffd->p_hint->file_version > p_ffd->file_version) {
        return 10;
    }
    p_vol = p_ffd->p_vol;
    if (p_vol->drv_char < 'A' || p_vol->drv_char > 'Z') {
        return 0x23;
    }
    if (file_sector_index >= ((0xFFFFFFFF >> p_vol->bpb.log2_bytes_per_sector) + 1)) {
        return 0x25;
    }

    sector = *p_sector;
    if (sector != 0xFFFFFFFF) {
        cluster = ((sector - p_vol->bpb.first_data_sector) >> p_vol->bpb.log2_sectors_per_cluster) + 2;
    } else {
        err = VFiPFFAT_GetSectorSpecified(p_ffd, file_sector_index, 0, p_sector);
        if (err != 0) {
            return err;
        }
        sector = *p_sector;
        if (sector != 0xFFFFFFFF) {
            cluster = ((sector - p_vol->bpb.first_data_sector) >> p_vol->bpb.log2_sectors_per_cluster) + 2;
        }
    }

    if (sector != 0xFFFFFFFF) {
        *p_num_sector = (p_vol->bpb.first_data_sector + ((cluster - 1) << p_vol->bpb.log2_sectors_per_cluster)) - sector;
    } else {
        *p_num_sector = 0;
    }

    if (*p_sector != 0xFFFFFFFF && (*p_num_sector << p_vol->bpb.log2_bytes_per_sector) < size) {
        err = VFiPFFAT_GetClusterContinuousSectorInChain(p_ffd, cluster, (file_sector_index >> p_vol->bpb.log2_sectors_per_cluster) + 1, size, p_num_sector);
        if (err != 0) {
            return err;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
s32 VFiPFFAT_MakeRootDir(PF_VOLUME* p_vol) {
    u32 num_success;
    PF_CACHE_PAGE* p_page;
    s32 err;
    u32 sector;
    u32 i;
    enum FatType fat_type = p_vol->bpb.fat_type;
    u32 cluster = p_vol->bpb.root_dir_cluster;
    u32 eoc = lbl_804169B0[fat_type].eoc2;

    switch (fat_type) {
    case FAT_12:
        if (eoc > 0xFFF) err = 0x10;
        else err = VFiPFFAT12_WriteFATEntry(p_vol, cluster, eoc);
        break;
    case FAT_16:
        if (eoc > 0xFFFF) err = 0x10;
        else err = VFiPFFAT16_WriteFATEntry(p_vol, cluster, eoc);
        break;
    case FAT_32:
        if (eoc > 0xFFFFFFF) err = 0x10;
        else err = VFiPFFAT32_WriteFATEntry(p_vol, cluster, eoc);
        break;
    default:
        err = 0xF;
    }
    if (err != 0) return err;
    err = VFiPFCACHE_FlushFATCache(p_vol);
    if (err != 0) return err;
    err = VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
    if (err != 0) return err;
    VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);
    sector = p_vol->bpb.first_data_sector + ((p_vol->bpb.root_dir_cluster - 2) << p_vol->bpb.log2_sectors_per_cluster);
    for (i = 0; i < p_vol->bpb.sectors_per_cluster; i++) {
        err = VFiPFSEC_WriteData(p_vol, p_page->p_buf, sector + i, 0, p_vol->bpb.bytes_per_sector, &num_success, 0);
        if (err != 0) {
            VFiPFCACHE_FreeDataPage(p_vol, p_page);
            return err;
        }
        if (num_success != p_vol->bpb.bytes_per_sector) {
            VFiPFCACHE_FreeDataPage(p_vol, p_page);
            return 0x11;
        }
    }
    VFiPFCACHE_FreeDataPage(p_vol, p_page);
    return 0;
}

void VFiPFFAT_InitHint(PF_FAT_HINT* p_hint) {
    p_hint->chain_index = 0;
    p_hint->cluster = 0;
    p_hint->file_version = 0;
}

s32 VFiPFFAT_ReadValueToSpecifiedCluster(PF_VOLUME* p_vol, u32 cluster, u32* value) {
    s32 err;

    switch (p_vol->bpb.fat_type) {
    case FAT_12:
        err = VFiPFFAT12_ReadFATEntry(p_vol, (u16)cluster, value);
        break;
    case FAT_16:
        err = VFiPFFAT16_ReadFATEntry(p_vol, cluster, value);
        break;
    case FAT_32:
        err = VFiPFFAT32_ReadFATEntry(p_vol, cluster, value);
        break;
    default:
        err = 0xF;
        *value = 0xFFFFFFFF;
        break;
    }
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFFAT_FinalizeFFD(PF_FFD* p_ffd) {
    if (p_ffd == NULL) {
        return 10;
    }
    p_ffd->cluster_link.buffer = NULL;
    return 0;
}

// TODO: clean up, give variables real names
u32 VFiPFFAT_GetValueOfEOC2(PF_VOLUME* p_vol) {
    return lbl_804169B0[p_vol->bpb.fat_type].eoc2;
}

s32 VFiPFFAT_ResetFFD(PF_FFD* p_ffd, u32* p_start_cluster) {
    if (p_ffd == NULL) {
        return 10;
    }
    if (p_start_cluster == NULL) {
        return 10;
    }
    p_ffd->p_start_cluster = p_start_cluster;
    p_ffd->file_version = 1;
    if (p_ffd->p_hint != NULL) {
        p_ffd->p_hint->file_version = 0;
    }
    p_ffd->last_access_cluster.cluster = 0;
    p_ffd->last_access_cluster.chain_index = 0;
    p_ffd->last_cluster.num_last_cluster = 0;
    p_ffd->last_cluster.max_chain_index = 0;
    p_ffd->cluster_link.buffer = NULL;
    return 0;
}

s32 VFiPFFAT_InitFFD(PF_FFD* p_ffd, PF_FAT_HINT* p_hint, PF_VOLUME* p_vol, u32* p_start_cluster) {
    if (p_ffd == NULL) {
        return 10;
    }
    if (p_start_cluster == NULL) {
        return 10;
    }
    p_ffd->p_hint = p_hint;
    p_ffd->p_vol = p_vol;
    if (p_ffd != NULL && p_start_cluster != NULL) {
        p_ffd->p_start_cluster = p_start_cluster;
        p_ffd->file_version = 1;
        if (p_hint != NULL) {
            p_hint->file_version = 0;
        }
        p_ffd->last_access_cluster.cluster = 0;
        p_ffd->last_access_cluster.chain_index = 0;
        p_ffd->last_cluster.num_last_cluster = 0;
        p_ffd->last_cluster.max_chain_index = 0;
        p_ffd->cluster_link.buffer = NULL;
    }
    return 0;
}

s32 VFiPFFAT16_WriteFATEntry(PF_VOLUME* p_vol, u32 cluster, u32 value) {
    u32 offset;
    u16 entry;
    u16 sector;
    u16 pos;

    if (p_vol == NULL) {
        return 10;
    }
    if (cluster < 2 || cluster >= p_vol->bpb.num_clusters + 2) {
        if (cluster != 0 && cluster != 1) {
            return 14;
        }
    }
    offset = cluster << 1;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = (u16)(offset & (p_vol->bpb.bytes_per_sector - 1));
    entry = ((value << 8) & 0xFF00) | ((value >> 8) & 0xFF);
    return VFiPFSEC_WriteFAT(p_vol, (const u8*)&entry, sector, pos, 2);
}

s32 VFiPFFAT_UpdateAlternateFATEntry(PF_VOLUME* p_vol, u8* p_buf, u32 sector, u32 size) {
    u32 sectors_per_fat;
    u32 diff;
    u32 quot;
    u32 num_success;
    s32 err;
    s32 result;
    u32 fat_index;

    sectors_per_fat = p_vol->bpb.sectors_per_FAT;
    diff = sector - p_vol->bpb.num_reserved_sectors;
    quot = diff / sectors_per_fat;
    result = 0;
    if (quot != 0) {
        sector = diff - quot * sectors_per_fat;
        fat_index = 0;
    } else {
        sector = sector + sectors_per_fat;
        fat_index = 1;
    }
    while (fat_index < p_vol->bpb.num_active_FATs) {
        err = VFiPFDRV_lwrite(p_vol, p_buf, sector, size, &num_success);
        if (err != 0 && result == 0) {
            result = err;
        }
        if (num_success != size) {
            result = 0x11;
        }
        fat_index++;
        sector += p_vol->bpb.sectors_per_FAT;
    }
    return result;
}

// ---------------------------------------------------------------- pf_file

void VFiPFCLUSTER_UpdateLastAccessCluster(PF_FILE* p_file, u32 sector);

u32 VFiPFFILE_Cursor_AdvanceToRead(PF_FILE* p_file, u32 n, u32 sector) {
    u32 new_sector;
    u32 sector_offset;
    u32 ok;
    PF_VOLUME* p_vol;
    PF_VOLUME* p_vol_end;

    ok = 1;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    sector_offset = p_file->cursor.offset_in_sector + n;
    new_sector = sector + (sector_offset >> p_vol->bpb.log2_bytes_per_sector);
    if (p_file->cursor.position + n < p_file->p_sfd->dir_entry.file_size) {
        if (((p_vol->bpb.bytes_per_sector - 1) & sector_offset) != 0) {
            p_file->cursor.sector = new_sector;
        } else {
            p_file->cursor.sector = 0xFFFFFFFF;
        }
        p_file->cursor.position = p_file->cursor.position + n;
    } else if (p_file->p_sfd->dir_entry.file_size == 0) {
        p_file->cursor.sector = 0xFFFFFFFF;
        p_file->cursor.position = 0;
        if (n != 0) {
            ok = 0;
        }
    } else {
        ok = 0;
        p_file->cursor.sector = 0xFFFFFFFF;
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
    }
    if (p_file == NULL) {
        p_vol_end = NULL;
    } else {
        p_vol_end = p_file->p_sfd->dir_entry.p_vol;
    }
    p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol_end->bpb.log2_bytes_per_sector;
    p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol_end->bpb.bytes_per_sector - 1);
    VFiPFCLUSTER_UpdateLastAccessCluster(p_file, new_sector);
    return ok;
}

s32 VFiPFFILE_fopen(PF_STR* p_path_str, s32 mode, PF_FILE** pp_file) {
    PF_VOLUME* p_vol;
    s32 err;

    if (pp_file == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    *pp_file = NULL;
    if (p_path_str == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = VFiPFPATH_GetVolumeFromPath(p_path_str);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if (VFiPFDRV_IsWProtected(p_vol) != 0 && mode != 2) {
        return 11;
    }
    err = VFiPFFILE_p_fopen(p_vol, p_path_str, mode, pp_file);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->num_opened_files++;
    return err;
}

s32 VFiPFFILE_fread(u8* p_buf, u32 size, u32 count, PF_FILE* p_file, u32* p_count_read) {
    const u8* base;
    PF_SFD* p_sfd;
    PF_VOLUME* p_vol;
    u32 bit0;
    u32 size_read;
    s32 err;

    if (p_count_read == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    *p_count_read = 0;
    base = (const u8*)&lbl_8053B248;
    if (base > (const u8*)p_file || base + sizeof(lbl_8053B248) < (const u8*)p_file) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if (p_file == NULL) {
        p_vol = NULL;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 0x26;
        p_file->p_sfd->ffd.p_vol->last_error = 0x26;
        p_file->last_error = 0x26;
        return 0x26;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if (p_file == NULL) {
        goto bad26;
    }
    p_sfd = p_file->p_sfd;
    if (p_sfd == NULL) {
        goto bad26;
    }
    if ((p_file->stat & 1) == 0) {
        goto bad26;
    }
    bit0 = p_sfd->stat & 1;
    if (bit0 == 0) {
        goto bad26;
    }
    if ((p_sfd->stat & 2) != 0) {
        goto check_sfd_again;
    }
bad26:
    lbl_8053B248.last_error = 0x26;
    p_vol->last_error = 0x26;
    return 0x26;
check_sfd_again:
    if (bit0 == 0) {
        goto bad26b;
    }
    if ((p_sfd->stat & 2) != 0) {
        goto sfd_ok;
    }
bad26b:
    lbl_8053B248.last_error = 0x26;
    p_vol->last_error = 0x26;
    return 0x26;
sfd_ok:
    if (p_buf == NULL || count == 0 || size == 0) {
        lbl_8053B248.last_error = 10;
        p_file->p_sfd->ffd.p_vol->last_error = 10;
        p_file->last_error = 10;
        return 10;
    }
    p_vol->cache.signature = p_file;
    err = VFiPFFILE_p_fread(p_vol, p_buf, size, count, p_file, &size_read);
    *p_count_read = size_read;
    p_vol->cache.signature = NULL;
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_file->p_sfd->ffd.p_vol->last_error = err;
        p_file->last_error = err;
    }
    return err;
}

s32 VFiPFFILE_Cursor_Read(PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    u32 num_read;
    s32 err;
    PF_VOLUME* p_vol;

    p_file->p_sfd->ffd.p_hint = &p_file->hint;
    *p_size_read = 0;
    if (p_file == NULL) p_vol = NULL; else p_vol = p_file->p_sfd->dir_entry.p_vol;
    err = VFiPFFILE_Cursor_ReadHeadSector(p_vol, p_file, p_buf, size, &num_read);
    *p_size_read += num_read;
    if (err != 0) return err;
    if (num_read >= size) return 0;
    size -= num_read;
    while (size >= p_vol->bpb.bytes_per_sector) {
        err = VFiPFFILE_Cursor_ReadBodySectors(p_vol, p_file, p_buf + *p_size_read, size, &num_read);
        *p_size_read += num_read;
        if (err != 0) return err;
        if (num_read == 0) break;
        size -= num_read;
    }
    err = VFiPFFILE_Cursor_ReadTailSector(p_vol, p_file, p_buf + *p_size_read, size, &num_read);
    *p_size_read += num_read;
    if (err != 0) return err;
    return 0;
}

s32 VFiPFFILE_GetOpenedFile(PF_DIR_ENT* p_ent, PF_DIR_ENT** pp_open_ent) {
    int i;

    if (p_ent == NULL || pp_open_ent == NULL || p_ent->p_vol == NULL) {
        return 10;
    }
    *pp_open_ent = NULL;
    for (i = 0; i < 5; i++) {
        if ((p_ent->p_vol->sfds[i].stat & 1) && (p_ent->p_vol->sfds[i].stat & 2) &&
            p_ent->p_vol == p_ent->p_vol->sfds[i].dir_entry.p_vol &&
            p_ent->entry_sector == p_ent->p_vol->sfds[i].dir_entry.entry_sector &&
            p_ent->entry_offset == p_ent->p_vol->sfds[i].dir_entry.entry_offset) {
            *pp_open_ent = &p_ent->p_vol->sfds[i].dir_entry;
        }
    }
    return 0;
}

void VFiPFFILE_FinalizeAllFiles(PF_VOLUME* p_vol) {
    u16 i;
    PF_SFD* p_sfd;

    for (i = 0; i < 5; i++) {
        p_sfd = &p_vol->sfds[i];
        p_sfd->stat = 0;
        VFiPFFAT_FinalizeFFD(&p_sfd->ffd);
    }
    p_vol->ufds[0].stat &= ~1;
    p_vol->ufds[1].stat &= ~1;
    p_vol->ufds[2].stat &= ~1;
    p_vol->ufds[3].stat &= ~1;
    p_vol->ufds[4].stat &= ~1;
    p_vol->num_opened_files = 0;
}

// ---------------------------------------------------------------- pf_path

// TODO: clean up, give variables real names
s32 VFiPFPATH_SplitPath(PF_STR* p_path, PF_STR* p_dir_path, PF_STR* p_filename) {
    return fn_803BD16C(p_path, p_dir_path, p_filename, 0);
}

// TODO: clean up, give variables real names
s32 fn_803BE3D0(PF_STR* p_path, PF_STR* p_dir_path, PF_STR* p_filename) {
    return fn_803BD16C(p_path, p_dir_path, p_filename, 1);
}

s32 VFiPFPATH_cmpNameUni(const u16* p_name, PF_STR* sPattern) {
    return VFiPFPATH_MatchFileNameWithPattern((const s8*)p_name, sPattern, 1) == 0;
}

// TODO: clean up, give variables real names
s32 VFiPFPATH_cmpTailSFN(const s8* sfn_name, const s8* pattern) {
    return VFipf_strcmp((u8*)sfn_name, (u8*)pattern) != 0;
}

void VFiPFPATH_InitTokenOfPath(PF_STR* p_str, s8* path, u32 code_mode) {
    p_str->p_head = path;
    p_str->p_tail = path;
    p_str->code_mode = code_mode;
}

// TODO: clean up, give variables real names
PF_VOLUME* VFiPFPATH_GetVolumeFromPath(PF_STR* p_path) {
    s8 drv_char;

    if (VFiPFSTR_StrLen(p_path) == 0) {
        return NULL;
    }
    if (VFiPFSTR_StrNumChar(p_path, 1) >= 2 && VFiPFSTR_StrNCmp(p_path, lbl_8059FE60, 1, 1, 1) == 0) {
        VFiPFSTR_ToUpperNStr(p_path, 1, &drv_char);
        return VFiPFVOL_GetVolumeFromDrvChar(drv_char);
    }
    return VFiPFVOL_GetCurrentVolume();
}

// TODO: clean up, give variables real names
s32 VFiPFPATH_transformInUnicode(u16* sDestStr, const s8* sSrcStr) {
    s16 oem_width;
    s16 uni_width;
    s32 offset;
    s32 num_char;

    num_char = 0;
    offset = 0;
    while (sSrcStr[offset] != 0) {
        s32 width = lbl_8053B248.codeset.oem2unicode(sSrcStr + offset, sDestStr);
        VFiPFCODE_Divide_Width(width, &oem_width, &uni_width);
        num_char++;
        sDestStr += uni_width >> 1;
        offset += oem_width;
    }
    *sDestStr = 0;
    return num_char;
}

s32 VFiPFPATH_parseShortNameNumeric(s8* buf, u32 num);

static inline int update_suffix(s8 *buf, u32 num, int i, int j,
                                u32 ext, u32 end, u32 *count,
                                u32 *position)
{
    s8 digits[8];
    s8 *p = digits;
    s8 *dst, *src;

    *count = 0;
    while (num != 0) {
        *p++ = num % 10 + '0';
        num /= 10;
        (*count)++;
    }

    if (i + (*count) >= ext) {
        (*position) = i + (*count) + 1;
        if ((*position) > 8)
            (*position) = 8;

        *(buf + (*position) + 4) = buf[end];
        *(buf + (*position) + 3) = *(buf + ext + 2);
        *(buf + (*position) + 2) = *(buf + ext + 1);
        *(buf + (*position) + 1) = buf[ext];
        buf[(*position)] = buf[j];
    }

    if (i + (*count) >= 8)
        i = 7 - (*count);

    buf[i++] = 0x7E;
    src = digits + (*count);
    dst = buf + i;

    while ((*count) > 0) {
        *dst++ = *--src;
        (*count)--;
    }

    return 0;
}

s32 VFiPFPATH_parseShortNameNumeric(s8 *buf, u32 num)
{
    int i, j;
    u32 n, ext, end, pos;

    if (num == 0)
        return 0;

    i = 1;
    while (buf[i] != 0x7E)
        i++;

    j = i + 1;
    while (buf[j] != '.' && buf[j] != 0)
        j++;

    ext = j + 1;
    if (buf[j] == '.' && buf[ext] != 0) {
        end = ext + 1;
        while (buf[end] != 0)
            end++;
    } else {
        end = ext;
    }

    return update_suffix(buf, num, i, j, ext, end, &n, &pos);
}

// ---------------------------------------------------------------- pf_sector

// TODO: clean up, give variables real names
s32 VFiPFSEC_ReadFAT(PF_VOLUME* p_vol, u8* p_buf, u32 sector, u16 offset, u16 size) {
    PF_CACHE_PAGE* p_page;
    s32 err;

    if (p_vol == NULL) return 10;
    if (p_buf == NULL) return 10;
    if ((p_vol->flags & 1) == 0 || VFiPFDRV_IsInserted(p_vol) == 0) {
        return 9;
    }
    err = VFiPFCACHE_ReadFATPage(p_vol, sector, &p_page);
    if (err != 0) return err;
    VFipf_memcpy(p_buf, p_page->p_buf + offset, size);
    return 0;
}

s32 VFiPFSEC_WriteFAT(PF_VOLUME* p_vol, const u8* p_buf, u32 sector, u16 offset, u16 size) {
    PF_CACHE_PAGE* p_page;
    s32 err;

    if (p_vol == NULL) return 10;
    if (p_buf == NULL) return 10;
    if ((p_vol->flags & 1) == 0 || VFiPFDRV_IsInserted(p_vol) == 0 || VFiPFDRV_IsWProtected(p_vol) != 0) {
        return 9;
    }
    err = VFiPFCACHE_ReadFATPage(p_vol, sector, &p_page);
    if (err != 0) return err;
    VFipf_memcpy(p_page->p_buf + offset, p_buf, size);
    err = VFiPFCACHE_WriteFATPage(p_vol, p_page);
    if (err != 0) return err;
    return 0;
}

// ---------------------------------------------------------------- pf_volume

static inline s32 pfvol_release_driver(PF_VOLUME* p_vol, u32 mode) {
    s32 err = VFiPFDRV_unmount(p_vol, mode);

    if (err != 0)
        return err;

    if (p_vol->flags & 2)
        p_vol->current_dir[0].stat = 0;

    p_vol->flags &= ~2;
    return 0;
}

// TODO: clean up, give variables real names
s32 VFiPFVOL_p_unmount(PF_VOLUME* p_vol, u32 mode) {
    s32 result = 0;
    s32 err;

    if (!(p_vol->flags & 2))
        return 9;

    VFiPFFILE_FinalizeAllFiles(p_vol);
    VFiPFDIR_FinalizeAllDirs(p_vol);
    err = VFiPFCACHE_FlushAllCaches(p_vol);

    if (err != 0)
        result = err;

    if (err == 0 || (mode & 1)) {
        VFiPFCACHE_FreeAllCaches(p_vol);
        err = pfvol_release_driver(p_vol, mode);
        if (err != 0 && result == 0)
            result = err;
    }

    if (result == 0 || (mode & 1))
        --lbl_8053B248.num_mounted_volumes;

    return result;
}

// TODO: clean up, give variables real names
PF_VOLUME* VFiPFVOL_GetVolumeFromDrvChar(s8 drv_char) {
    s16 index = VFipf_toupper(drv_char) - 'A';

    if (index < 0 || index >= 26) {
        return NULL;
    }
    return &lbl_8053B248.volumes[index];
}

// TODO: clean up, give variables real names
void VFiPFVOL_LoadVolumeLabelFromBuf(const u8* buf, PF_VOLUME* p_vol) {
    VFipf_memcpy(p_vol->label, buf, 11);
    p_vol->label[11] = 0;
}

// TODO: clean up, give variables real names
s32 VFiPFVOL_errnum(void) {
    return lbl_8053B248.last_error;
}

// TODO: clean up, give variables real names
s32 VFiPFVOL_unmount(s8 drv_char, u32 mode) {
    s16 index;
    PF_VOLUME* p_vol;
    s32 result;
    s32 err;

    result = 0;
    index = VFipf_toupper(drv_char) - 'A';
    if (index < 0 || index >= 26) {
        p_vol = NULL;
    } else {
        p_vol = &lbl_8053B248.volumes[index];
    }
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if (!(p_vol->flags & 1)) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if (mode != 0 && !(mode & 1)) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    if (((p_vol->flags >> 1) & 1) & VFiPFDRV_IsDetected(p_vol)) {
        VFiPFFILE_FinalizeAllFiles(p_vol);
        VFiPFDIR_FinalizeAllDirs(p_vol);
        VFiPFCACHE_FreeAllCaches(p_vol);
        if (VFiPFDRV_unmount(p_vol, 1) == 0) {
            if (p_vol->flags & 2) {
                p_vol->current_dir[0].stat = 0;
            }
            p_vol->flags &= ~2;
        }
        lbl_8053B248.num_mounted_volumes--;
    }
    if (!(p_vol->flags & 2)) {
        return 0;
    }
    if (p_vol->num_opened_files != 0 || p_vol->num_opened_directories != 0) {
        result = 1;
        lbl_8053B248.last_error = 0x13;
        p_vol->last_error = 0x13;
        if (!(mode & 1)) {
            return 0x13;
        }
    }
    err = VFiPFVOL_p_unmount(p_vol, mode);
    if (err != 0 && result == 0) {
        result = 1;
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        if (!(mode & 1)) {
            result = err;
        }
    }
    return result;
}

// ---------------------------------------------------------------- pf_code (CP932)

s32 VFiPFCODE_CP932_OEMCharWidth(const s8* buf) {
    u16 uc;
    s16 oem_width;
    s16 uni_width;

    VFiPFCODE_Divide_Width(VFiPFCODE_CP932_OEM2Unicode(buf, &uc), &oem_width, &uni_width);
    return oem_width;
}

s32 VFiPFCODE_CP932_isOEMMBchar(u32 value, s32 type)
{
    u8 c = value;

    switch (type) {
    case 1:
        return (c >= 0x81U && c <= 0x9FU) ||
               (c >= 0xE0U && c <= 0xFCU);
    case 2:
        return (c >= 0x40U && c <= 0x7EU) ||
               (c >= 0x80U && c <= 0xFCU);
    default:
        return 0;
    }
}

s32 VFiPFCODE_CP932_UnicodeCharWidth(const u16* buf) {
    s8 oem[4];
    s16 oem_width;
    s16 uni_width;

    VFiPFCODE_Divide_Width(VFiPFCODE_CP932_Unicode2OEM(buf, oem), &oem_width, &uni_width);
    return uni_width;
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

s32 VFipf2_format(s8 drv_char) {
    // The wrapper passes only the drive. The callee still reads r4.
    return VFiPFAPI_convertReturnValue(((s32 (*)(s8))fn_803C1F84)(drv_char));
}

// HYPOTHESIS: VFiPFVOL_format. The second argument is the format parameter
// forwarded to the mount helper; the public wrapper does not pass one.
s32 fn_803C1F84(s8 drv_char, const u8* param) {
    s16 index;
    PF_VOLUME* p_vol;
    s32 err;

    index = VFipf_toupper(drv_char) - 'A';
    if (index < 0 || index >= 26) {
        p_vol = NULL;
    } else {
        p_vol = &lbl_8053B248.volumes[index];
    }
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if (!(p_vol->flags & 1)) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    if (VFiPFDRV_IsInserted(p_vol) == 0) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    if (p_vol->num_opened_files != 0) {
        VFiPFFILE_FinalizeAllFiles(p_vol);
        VFiPFCACHE_FreeAllCaches(p_vol);
    }
    if (p_vol->num_opened_directories != 0) {
        VFiPFDIR_FinalizeAllDirs(p_vol);
    }
    err = fn_803C093C(p_vol, param);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->fsi_flag |= 4;
    if (p_vol->bpb.fat_type == FAT_32) {
        p_vol->num_free_clusters = p_vol->bpb.num_clusters - 1;
    } else {
        p_vol->num_free_clusters = p_vol->bpb.num_clusters;
    }
    return 0;
}

u32 VFipf2_fread(void* p_buf, u32 size, u32 count, PF_FILE* p_file) {
    u32 count_read;

    VFiPFFILE_fread(p_buf, size, count, p_file, &count_read);
    return count_read;
}

s32 VFipf2_fseek(PF_FILE* p_file, s32 offset, s32 origin) {
    return VFiPFAPI_convertReturnValue(VFiPFFILE_fseek(p_file, offset, origin));
}

s32 VFipf2_fsnext(PF_DTA* p_dta) {
    return VFiPFAPI_convertReturnValue(VFiPFDIR_fsnext(p_dta));
}

s32 fn_803B1D30(PF_STR* p_path, void* p_stat);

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

s32 VFiPFVOL_InitModule(u32 config, void* param);

s32 VFiPFFATFS_initializeFATFS(u32 config, void* param) {
    return VFiPFVOL_InitModule(config, param);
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

u32 VFiPFCODE_CP932_isUnicodeMBchar(u16 uc_src, u32 num);

// HYPOTHESIS: bits outside 0x00030000 are rejected, and setting both of those bits is rejected.
// The 0x00010000 test is applied to the volume-set config twice.
s32 VFiPFVOL_InitModule(u32 config, void* param) {
    PF_VOLUME* p_vol;
    s32 i;

    if ((config & ~0x00030000u) != 0) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if ((config & 0x00030000u) == 0x00030000u) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    if ((config & 0x00010000u) != 0) {
        lbl_8053B248.config |= 0x00010000u;
    } else {
        lbl_8053B248.config &= ~0x00010000u;
    }
    lbl_8053B248.current_vol[0].p_vol = &lbl_8053B248.volumes[0];
    lbl_8053B248.current_vol[0].stat |= 1;
    lbl_8053B248.num_attached_drives = 0;
    lbl_8053B248.num_mounted_volumes = 0;
    if ((config & 0x00010000u) != 0) {
        lbl_8053B248.config |= 0x00010000u;
    } else {
        lbl_8053B248.config &= ~0x00010000u;
    }
    lbl_8053B248.param = param;
    lbl_8053B248.last_error = 0;
    lbl_8053B248.last_driver_error = 0;
    lbl_8053B248.setting = 1;
    lbl_8053B248.codeset.oem2unicode = VFiPFCODE_CP932_OEM2Unicode;
    lbl_8053B248.codeset.unicode2oem = VFiPFCODE_CP932_Unicode2OEM;
    lbl_8053B248.codeset.oem_char_width = VFiPFCODE_CP932_OEMCharWidth;
    lbl_8053B248.codeset.is_oem_mb_char = (u32 (*)(const s8, u32))VFiPFCODE_CP932_isOEMMBchar;
    lbl_8053B248.codeset.unicode_char_width = VFiPFCODE_CP932_UnicodeCharWidth;
    lbl_8053B248.codeset.is_unicode_mb_char = VFiPFCODE_CP932_isUnicodeMBchar;
    p_vol = &lbl_8053B248.volumes[0];
    i = 0;
    do {
        VFipf_memset(p_vol, 0, sizeof(*p_vol));
        i += 1;
        p_vol += 1;
    } while (i < 26);
    VFiPF_InitLockFile();
    return 0;
}

// ---------------------------------------------------------------- pf_system

s32 VFiPFSYS_GetCurrentContextID(s32* context_id) {
    *context_id = 0;
    return 0;
}

void dTM_GetNowTime(PF_SYS_DATE* sdate, PF_SYS_TIME* stime);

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

// HYPOTHESIS: callee prototypes local to this unit (not declared by a shared header).
VFTimeStampCallback VFSysSetTimeStampCallback(VFTimeStampCallback callback);
void VFSysInit(void* i_heap_start_address_p, u32 i_size);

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

// HYPOTHESIS: callee prototypes local to this unit (no shared header declares them).
struct PF_FILE* VFSysCreateFile_current(const s8* i_path_p);
struct PF_FILE* VFSysCreateFile(s32 i_handle_idx, const s8* i_path_p);
s32 VFSysDeleteFile_current(const s8* i_path_p);
s32 VFSysDeleteFile(s32 i_handle_idx, const s8* i_path_p);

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

s32 VFGetFileSizeByFd(void* i_file_p) {
    s32 size = -1;
    s32 err = VFSysGetFileSizeByFd(&size, i_file_p);
    if (err != 0) {
        VFSysSetLastError(err);
    }
    return size;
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

// HYPOTHESIS: VFGetFileSize; the two file state calls are VFSysGetFileState and its _current form.
s32 fn_803C61FC(void* o_stat_p, const s8* i_path_p);
s32 fn_803C62DC(void* o_stat_p, s32 i_handle_idx, const s8* i_path_p);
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

// TODO: clean up, give variables real names
static inline VF_HANDLE_TYPE* vfsys_get_handle(s32 i_idx) {
    if (i_idx < lbl_805A1210 && lbl_805A1220 != NULL) {
        return &lbl_805A1220[i_idx];
    }
    return NULL;
}

// TODO: clean up, give variables real names
VF_HANDLE_TYPE* VFSysGetHandleP(s32 i_idx) {
    if (i_idx < lbl_805A1210 && lbl_805A1220 != NULL) {
        return &lbl_805A1220[i_idx];
    }
    return NULL;
}

VF_HANDLE_DRIVE* VFSysGetDriveP(s32 i_idx) {
    VF_HANDLE_TYPE* handle_p = vfsys_get_handle(i_idx);

    if (handle_p != NULL) {
        return &handle_p->drive;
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

#include <revolution/DVD/dvdfs.h>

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

s32 VFSysCheckExistPrfFile_nandflash(VF_HANDLE_DEVICE* i_device_p, const s8* i_prf_file_name_p, void* i_memory_p, u32 i_handle_idx) {
    return VFSysCheckExistPrfFile_nandflash_sub(i_prf_file_name_p, i_handle_idx);
}

s32 VFSysCheckExistPrfFile_ram(VF_HANDLE_DEVICE* i_device_p, const s8* i_prf_file_name_p, void* i_memory_p, u32 i_handle_idx) {
    return dCommon_IsPrfFile(i_memory_p) ? 0 : 0xB006;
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

s32 VFipf2_fsfirst(const s8* path, u32 attr, PF_DTA* p_dta);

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

// TODO: clean up, give variables real names
s32 VFSysGetLastError(void) {
    return lbl_805A1214;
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

// TODO: clean up, give variables real names
static inline VF_DRIVE_INFO* dcommon_get_drive_info(PDM_DISK* p_disk) {
    u32 index = VFSysPDMDisk2HandleIdx(p_disk);

    if (index < 26) {
        return &lbl_80563590[index];
    }
    return NULL;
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

// HYPOTHESIS: the original reads the FAT type through an inlined accessor
// (no dCommon_getFatTypeFromDisk is emitted); FAT16 is the default.
static inline u32 dcommon_get_fat_type(PDM_DISK* p_disk) {
    VF_DRIVE_INFO* p_info = dcommon_get_drive_info(p_disk);

    if (p_info != NULL) {
        return p_info->fat_type;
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

void VFipdm_part_set_change_media_state(PDM_DISK* p_disk, u32 event) {
    u16 i;

    for (i = 0; i < 26; i++) {
        if ((lbl_8053A6E0.partition[i].status & 1) && lbl_8053A6E0.partition[i].p_disk == p_disk) {
            if (event == 0) {
                lbl_8053A6E0.partition[i].status &= ~4;
            } else {
                lbl_8053A6E0.partition[i].status |= 4;
            }
            lbl_8053A6E0.partition[i].status |= 8;
        }
    }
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

// ---------------------------------------------------------------- trivial stubs and thunks

#include <ogws/revolution/VF/pf_filelock.h>

void VFi_NandSetNANDFuncEx(u32 i_handleIdx);

s32 VFGetLastError(void) {
    return VFSysGetLastError();
}

void VFSysSetNandFuncEx(u32 i_handle_idx) {
    VFi_NandSetNANDFuncEx(i_handle_idx);
}

void fn_803C68D8(u32 i_handleIdx) {
    VFi_NandSetNANDFuncNormal(i_handleIdx);
}

u32 VFiPFCODE_CP932_isUnicodeMBchar(u16 uc_src, u32 num) {
    return 0;
}

s32 VFiPF_UnLockFile(PF_FILE* p_file) {
    return -1;
}

void VFiPFSYS_initializeSYS(void) {
}

void dCommon_PrintSignature(struct PR_BINHEADER* i_header_p) {
}

s32 dCommon_getHandleIdxFromDisk(PDM_DISK* p_disk) {
    return VFSysPDMDisk2HandleIdx(p_disk);
}

u16 VFiPFSTR_StrNumChar(PF_STR* p_str, u32 target) {
    const s8* p;
    u16 count;
    if (target == 1) {
        p = p_str->p_head;
    } else {
        p = p_str->p_tail;
    }
    if (p_str->code_mode == 1) {
        count = 0;
        while (*p != 0) {
            if (lbl_8053B248.codeset.is_oem_mb_char(*p, 1)) {
                p++;
            }
            p++;
            count++;
        }
    } else {
        count = 0;
        while (p[0] != 0 || p[1] != 0) {
            p += lbl_8053B248.codeset.unicode_char_width((const u16*)p);
            count++;
        }
    }
    return count;
}

// ---------------------------------------------------------------- pf_cache (adapted from PFCACHE_*)

PF_CACHE_PAGE* VFiPFCACHE_SearchForPage(PF_VOLUME* p_vol, PF_CACHE_PAGE* p_head, u32 sector) {
    PF_CACHE_PAGE* p_page;

    if (sector == 0xFFFFFFFF) {
        return 0;
    }
    if (!(p_head->stat & 1)) {
        return 0;
    }
    if (p_head->sector <= sector && p_head->sector + p_head->size - 1 >= sector) {
        p_head->p_buf = p_head->buffer + ((sector - p_head->sector) << p_vol->bpb.log2_bytes_per_sector);
        return p_head;
    }
    for (p_page = p_head->p_next; p_page != p_head; p_page = p_page->p_next) {
        if (!(p_page->stat & 1)) {
            return 0;
        }
        if (p_page->sector <= sector && p_page->sector + p_page->size - 1 >= sector) {
            p_page->p_buf = p_page->buffer + ((sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector);
            return p_page;
        }
    }
    return 0;
}

s32 VFiPFCACHE_ReadDataPageAndFlushIfNeeded(PF_VOLUME* p_vol, u32 sector, PF_CACHE_PAGE** pp_page, u32 set_sig) {
    s32 err = VFiPFCACHE_DoReadPageAndFlushIfNeeded(p_vol, &p_vol->cache.p_current_data, sector, pp_page, set_sig);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_ReadDataNumSector(PF_VOLUME* p_vol, u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    s32 err;

    if (sector >= p_vol->bpb.total_sectors) {
        return 0x10;
    }

    err = VFiPFCACHE_DoReadNumSector(p_vol, &p_vol->cache.p_current_data, p_buf, sector, num_sector, p_num_success);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_WriteDataNumSectorAndFreeIfNeeded(PF_VOLUME* p_vol, const u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    s32 err;

    if (sector >= p_vol->bpb.total_sectors) {
        return 0x10;
    }
    err = VFiPFCACHE_DoWriteNumSectorAndFreeIfNeeded(p_vol, &p_vol->cache.p_current_data, p_buf, sector, num_sector, p_num_success);
    if (err != 0) {
        return err;
    }
    return 0;
}

// ---- pf_cache cont.
s32 VFiPFCACHE_InitCaches(PF_VOLUME* p_vol) {
    s32 err;

    p_vol->cache.mode = ((p_vol->cache.mode & ~1) | 2) & ~4;
    VFipf_memset(p_vol->cache.buffers, 0, (p_vol->cache.num_fat_pages + p_vol->cache.num_data_pages) << 9);
    err = VFiPFCACHE_InitPageList(p_vol, &p_vol->cache.p_current_fat, p_vol->cache.pages, p_vol->cache.buffers, p_vol->cache.num_fat_pages, p_vol->cache.fat_buff_size, 1);
    if (err != 0) {
        return err;
    }
    err = VFiPFCACHE_InitPageList(p_vol, &p_vol->cache.p_current_data, p_vol->cache.pages + p_vol->cache.num_fat_pages, p_vol->cache.buffers + p_vol->cache.num_fat_pages, p_vol->cache.num_data_pages, p_vol->cache.data_buff_size, 0);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFCACHE_DoWritePage(PF_VOLUME* p_vol, PF_CACHE_PAGE** pp_head, PF_CACHE_PAGE* p_page, u32 set_sig) {
    PF_CACHE_PAGE* p_head;
    s32 err;
    // HYPOTHESIS: set when a dirty page was written, requests a device flush.
    u32 need_flush = 0;

    p_head = *pp_head;
    if (p_page != p_head) {
        if (p_page == p_head->p_prev) {
            *pp_head = p_page;
        } else {
            p_page->p_prev->p_next = p_page->p_next;
            p_page->p_next->p_prev = p_page->p_prev;
            p_head = *pp_head;
            p_page->p_next = p_head;
            p_page->p_prev = (*pp_head)->p_prev;
            p_head->p_prev = p_page;
            p_page->p_prev->p_next = p_page;
            *pp_head = p_page;
        }
    }
    if (p_page->p_mod_sbuf == 0) {
        p_page->stat |= 2;
        p_page->p_mod_sbuf = p_page->p_buf;
        p_page->p_mod_ebuf = p_page->p_buf;
    } else if (p_page->p_buf < p_page->p_mod_sbuf) {
        p_page->p_mod_sbuf = p_page->p_buf;
    } else if (p_page->p_buf > p_page->p_mod_ebuf) {
        p_page->p_mod_ebuf = p_page->p_buf;
    }
    if (set_sig != 0) {
        p_page->signature = p_vol->cache.signature;
    } else {
        p_page->signature = 0;
    }
    if ((p_vol->cache.mode & 1) || ((p_vol->cache.mode & 4) && (p_page->stat & 4))) {
        if (p_page != 0 && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) {
            need_flush = 1;
        }
        err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
        if (err != 0) {
            return err;
        }
        if (need_flush != 0) {
            if (dCommon_FlushFromVol(p_vol, 1) != 0) {
                return 0x11;
            }
        }
    }
    return 0;
}

s32 VFiPFCACHE_DoWriteSector(PF_VOLUME* p_vol, PF_CACHE_PAGE** pp_head, const u8* p_buf, u32 sector) {
    PF_CACHE_PAGE* p_page;
    u32 num_success;
    s32 err;
    // HYPOTHESIS: set when a dirty page was written, requests a device flush.
    u32 need_flush = 0;

    p_page = VFiPFCACHE_SearchForPage(p_vol, *pp_head, sector);
    if (p_page != 0) {
        VFipf_memcpy(p_page->p_buf, p_buf, p_vol->bpb.bytes_per_sector);
        if (p_page->p_mod_sbuf == 0) {
            p_page->stat |= 2;
            p_page->p_mod_sbuf = p_page->p_buf;
            p_page->p_mod_ebuf = p_page->p_buf;
        } else if (p_page->p_buf < p_page->p_mod_sbuf) {
            p_page->p_mod_sbuf = p_page->p_buf;
        } else if (p_page->p_buf > p_page->p_mod_ebuf) {
            p_page->p_mod_ebuf = p_page->p_buf;
        }
        if (p_page != 0 && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) {
            need_flush = 1;
        }
        err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
        if (err != 0) {
            return err;
        }
        if (need_flush != 0) {
            if (dCommon_FlushFromVol(p_vol, 1) != 0) {
                return 0x11;
            }
        }
    } else {
        err = VFiPFDRV_lwrite(p_vol, p_buf, sector, 1, &num_success);
        if (err != 0) {
            return err;
        }
        if (num_success != 1) {
            return 0x11;
        }
        if (dCommon_FlushFromVol(p_vol, 1) != 0) {
            return 0x11;
        }
    }
    return 0;
}

// ---------------------------------------------------------------- pf_path (adapted from PFPATH_*)

extern s8 lbl_8059FE88;
extern s8 lbl_8059FE89;

u32 VFiPFPATH_CheckExtShortNameSignature(PF_STR* p_str) {
    s32 result = 0;
    s8 signature[2];
    signature[0] = lbl_8059FE88;
    signature[1] = lbl_8059FE89;
    if (p_str == NULL) {
        return 10;
    }
    if (VFiPFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        result = 1;
    }
    return result;
}

extern s8 lbl_805A49E0;
extern s8 lbl_805A49E1;
extern s8 lbl_8059FE64[4];
extern s8 lbl_8059FE74[2];
extern s8 lbl_8059FE78[2];

u32 VFiPFPATH_GetExtShortNameIndex(PF_STR* p_str, u32* p_index) {
    s8 signature[2];
    s32 wide_off;
    u32 result;
    s16 pos;
    s32 value;
    s32 found;

    signature[0] = lbl_805A49E0;
    signature[1] = lbl_805A49E1;
    result = 0;
    if (p_str == NULL || p_index == NULL) {
        return 10;
    }
    if (VFiPFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        value = 0;
        pos = 2;
        wide_off = 4;
        while (pos < 8 || VFiPFSTR_StrNCmp(p_str, lbl_8059FE64, 1, pos, 1) != 0) {
            s16 digit;
            if (VFiPFSTR_GetCodeMode(p_str) == 1) {
                digit = (s8)(VFiPFSTR_GetStrPos(p_str, 1)[pos]) - '0';
            } else {
                digit = *(const u16*)(VFiPFSTR_GetStrPos(p_str, 1) + wide_off) - '0';
            }
            if (digit < 0 || digit > 9) {
                break;
            }
            value *= 10;
            value += digit;
            wide_off += 2;
            pos++;
        }
        if (pos == 8) {
            found = 0;
            if (VFiPFSTR_StrNCmp(p_str, lbl_8059FE74, 1, pos, 1) == 0
                || VFiPFSTR_StrNCmp(p_str, lbl_8059FE78, 1, pos, 1) == 0) {
                found = 1;
            }
            if (found == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)0, 1, pos, 1) == 0) {
                *p_index = value;
                result = 1;
            }
        }
    }
    return result;
}

u32 VFiPFPATH_GetLengthFromShortname(const s8* sSrc) {
    s32 i;
    u32 length;

    i = 0;
    length = 0;
    while (sSrc[i] != 0) {
        if (i == 8 && (sSrc[i] != ' ' || sSrc[i + 1] != ' ' || sSrc[i + 2] != ' ')) {
            length++;
        }
        if (sSrc[i] != ' ') {
            length++;
        }
        i++;
    }
    return length;
}


// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
s32 VFiPFPATH_AdjustExtShortName(s8* pName, u32 position) {
    u32 num;
    u32 i;
    u32 div1;
    u32 div2;

    s8** pName_copy;

    if (pName == 0) {
        return 10;
    }

    pName += 7;
    i = 7;
    div1 = 10;
    div2 = 1;

    while ((i > 1) && (position != 0)) {
        num = position / div1;
        num = position - (num * div1);
        pName_copy = &pName;

        if (num != 0) {
            position = position - num;
            num = num / div2;
            // TODO: Fakematch
            *(*pName_copy) = (s8)((*pName) + ((s8)num));
        }

        div1 *= 10;
        i -= 1;
        pName -= 1;
        div2 *= 10;
    }

    return 0;
}


u32 VFiPFPATH_GetLengthFromUnicode(const u16* str) {
    s32 index = 0;
    s32 length = 0;
    s16 oem_width;
    s16 uni_width;
    s8 buf[2];
    while (str[index] != 0) {
        s32 width = lbl_8053B248.codeset.unicode2oem(str + index, buf);
        VFiPFCODE_Divide_Width(width, &oem_width, &uni_width);
        length += oem_width;
        index += uni_width >> 1;
    }
    return length;
}

// ---------------------------------------------------------------- pf_file / pf_cluster (adapted)

s32 VFiPFFILE_p_fread(PF_VOLUME* p_vol, u8* p_buf, u32 size, u32 count, PF_FILE* p_file, u32* p_count_read) {
    u32 size_read;
    s32 err;

    size_read = 0;
    *p_count_read = 0;
    if ((p_file->open_mode & 8) == 0 && ((p_file->open_mode & 1) != 0 || (p_file->open_mode & 4) != 0)) {
        return 10;
    }
    if ((p_file->p_sfd->lock.mode & 3) != 0 && p_file->lock_count == 0) {
        return 25;
    }
    if (p_file->cursor.position >= p_file->p_sfd->dir_entry.file_size) {
        return 28;
    }
    err = VFiPFFILE_Cursor_Read(p_file, p_buf, size * count, &size_read);
    *p_count_read = size_read / size;
    if (err != 0) {
        return err;
    }
    return 0;
}

void VFiPFCLUSTER_UpdateLastAccessCluster(PF_FILE* p_file, u32 sector) {
    PF_BPB* bpb;
    u32 index;

    if (p_file->cursor.position == 0) {
        p_file->p_sfd->ffd.last_access_cluster.cluster = 0;
        p_file->p_sfd->ffd.last_access_cluster.chain_index = 0;
        return;
    }
    if (p_file == 0) {
        bpb = 0;
    } else {
        bpb = &p_file->p_sfd->dir_entry.p_vol->bpb;
    }
    if ((p_file->cursor.position & (bpb->bytes_per_sector - 1)) == 0) {
        index = p_file->cursor.file_sector_index;
        if ((index & (bpb->sectors_per_cluster - 1)) == 0) {
            if (index == 0) {
                return;
            }
            index--;
            p_file->p_sfd->ffd.last_access_cluster.chain_index = index >> bpb->log2_sectors_per_cluster;
            p_file->p_sfd->ffd.last_access_cluster.cluster = ((sector - 1 - bpb->first_data_sector) >> bpb->log2_sectors_per_cluster) + 2;
            return;
        }
    }
    p_file->p_sfd->ffd.last_access_cluster.chain_index = p_file->cursor.file_sector_index >> bpb->log2_sectors_per_cluster;
    p_file->p_sfd->ffd.last_access_cluster.cluster = ((sector - bpb->first_data_sector) >> bpb->log2_sectors_per_cluster) + 2;
}

s32 VFiPFDIR_p_fstat(PF_VOLUME* p_vol, PF_STR* p_path, void* p_stat);

s32 fn_803B1D30(PF_STR* p_path, void* p_stat) { // VFiPFDIR_fstat
    PF_VOLUME* p_vol;
    s32 err;

    if (p_path == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = VFiPFPATH_GetVolumeFromPath(p_path);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 9;
        return 9;
    }
    if (p_stat == NULL) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = VFiPFDIR_p_fstat(p_vol, p_path, p_stat);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    }
    return err;
}


s32 VFiPFFAT_GetSectorAllocated(PF_FFD* p_ffd, u32 file_sector_index, u32 size, u32* p_sector, u32* p_num_sector) {
    PF_VOLUME* p_vol;
    s32 err;

    if (p_ffd == NULL) {
        return 10;
    }
    if (p_ffd->p_hint == NULL) {
        return 10;
    }
    if (p_ffd->file_version == 0) {
        return 10;
    }
    if (p_ffd->p_hint->file_version > p_ffd->file_version) {
        return 10;
    }
    p_vol = p_ffd->p_vol;
    if (p_vol->drv_char < 'A' || p_vol->drv_char > 'Z') {
        return 0x23;
    }
    if (file_sector_index >= ((0xFFFFFFFF >> p_vol->bpb.log2_bytes_per_sector) + 1)) {
        return 0x25;
    }
    err = VFiPFFAT_GetSector(p_ffd, file_sector_index, 2, size, p_sector, p_num_sector);
    if (err != 0) {
        return err;
    }
    return 0;
}

void VFipdm_bpb_calculate_common_bpb_fields(PDM_BPB* p_bpb) {
    u16 n;
    u32 root_dir_sectors;
    u32 first_data_sector;
    u32 num_clusters;

    p_bpb->log2_bytes_per_sector = 0;
    for (n = p_bpb->bytes_per_sector; (n >>= 1) != 0;) {
        p_bpb->log2_bytes_per_sector++;
    }
    p_bpb->log2_sectors_per_cluster = 0;
    for (n = p_bpb->sectors_per_cluster; (n >>= 1) != 0;) {
        p_bpb->log2_sectors_per_cluster++;
    }
    root_dir_sectors = (p_bpb->bytes_per_sector + p_bpb->num_root_dir_entries * 32 - 1) >> p_bpb->log2_bytes_per_sector;
    p_bpb->num_root_dir_sectors = root_dir_sectors;
    first_data_sector = (u16)root_dir_sectors + p_bpb->num_reserved_sectors + p_bpb->num_FATs * p_bpb->sectors_per_FAT;
    p_bpb->first_data_sector = first_data_sector;
    num_clusters = (p_bpb->total_sectors - first_data_sector) >> p_bpb->log2_sectors_per_cluster;
    p_bpb->num_clusters = num_clusters;
    if (num_clusters < 0xFF5) {
        p_bpb->fat_type = 0;
    } else if (num_clusters < 0xFFF5) {
        p_bpb->fat_type = 1;
    } else {
        p_bpb->fat_type = 2;
    }
}

s32 VFiPFFAT_ReadFATSector(PF_VOLUME* p_vol, PF_CACHE_PAGE** p_page, u32 cluster) {
    u32 offset;
    s32 err;
    u32 fat_idx;
    u32 sector;
    s32 action;

    switch (p_vol->bpb.fat_type) {
    case 0:
        offset = (u16)(cluster + (cluster >> 1));
        break;
    case 1:
        offset = cluster << 1;
        break;
    case 2:
        offset = cluster << 2;
        break;
    default:
        return 15;
    }
    fat_idx = 1;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    if (p_vol->bpb.ext_flags & 0x80) {
        fat_idx = p_vol->bpb.ext_flags & 7;
    }
    do {
        err = VFiPFCACHE_ReadFATPage(p_vol, sector, p_page);
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
            if (action == 0) {
                continue;
            }
            if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_idx < p_vol->bpb.num_active_FATs) {
                sector += p_vol->bpb.sectors_per_FAT;
                fat_idx++;
                continue;
            }
        }
        if (err != 0) {
            return err;
        }
    } while (err != 0);
    return err;
}

s32 VFiPFFAT_GetBeforeChain(PF_VOLUME* p_vol, u32 start_cluster, u32 lActive, u32* p_cluster) {
    u32 next_cluster;
    PF_CACHE_PAGE* p_page;
    u32 limit;
    s32 err;

    if (p_vol == NULL) {
        *p_cluster = 0xFFFFFFFF;
        return 10;
    }
    if (start_cluster < 2 || start_cluster >= p_vol->bpb.num_clusters + 2) {
        *p_cluster = 0xFFFFFFFF;
        return 10;
    }
    limit = lbl_804169B0[p_vol->bpb.fat_type].eoc1;
    *p_cluster = 0xFFFFFFFF;
    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, start_cluster);
    if (err != 0) {
        return err;
    }
    p_page->option = 0;
    while (start_cluster < limit) {
        switch (p_vol->bpb.fat_type) {
        case FAT_12:
            err = VFiPFFAT12_ReadFATEntryPage(p_vol, (u16)start_cluster, &next_cluster, &p_page);
            break;
        case FAT_16:
            err = VFiPFFAT16_ReadFATEntryPage(p_vol, start_cluster, &next_cluster, &p_page);
            break;
        case FAT_32:
            err = VFiPFFAT32_ReadFATEntryPage(p_vol, start_cluster, &next_cluster, &p_page);
            break;
        default:
            err = 0xF;
            break;
        }
        if (err != 0) {
            return err;
        }
        if (lActive == next_cluster) {
            *p_cluster = start_cluster;
            return 0;
        }
        start_cluster--;
        if (start_cluster < 2 || start_cluster >= p_vol->bpb.num_clusters + 2) {
            if (start_cluster < limit) {
                *p_cluster = lActive;
                return 0;
            }
        }
    }
    return 0xD;
}

s32 VFiPFFAT_TraceClustersChain(PF_FFD* p_ffd, u32 start_clst, u32 size, u32* p_target_clst, u32* p_next_clst) {
    PF_VOLUME* p_vol;
    u32 last_cluster;
    u32 chain_index;
    u32 num_clusters;
    u32 bytes_per_cluster;
    u32 next_cluster;
    u32 chk_clstlnk;
    PF_CACHE_PAGE* p_page;
    u32 i;
    s32 err;

    *p_target_clst = 0;
    *p_next_clst = 0;
    last_cluster = start_clst;
    if (p_ffd == NULL) {
        return 10;
    }
    if (p_ffd->p_hint == NULL) {
        return 10;
    }
    if (p_ffd->file_version == 0) {
        return 10;
    }
    if (p_ffd->p_hint->file_version > p_ffd->file_version) {
        return 10;
    }
    p_vol = p_ffd->p_vol;
    if (p_vol->drv_char < 'A' || p_vol->drv_char > 'Z') {
        return 0x23;
    }
    if (p_vol == NULL) {
        return 10;
    }
    if (*p_ffd->p_start_cluster < 2) {
        return 0;
    }
    if (start_clst < 2) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    if (size == 0xFFFFFFFF) {
        if (p_ffd->last_cluster.num_last_cluster != 0) {
            *p_target_clst = p_ffd->last_cluster.num_last_cluster;
            *p_next_clst = lbl_804169B0[p_vol->bpb.fat_type].eoc2;
            return 0;
        }
    }
    bytes_per_cluster = p_vol->bpb.bytes_per_sector << p_vol->bpb.log2_sectors_per_cluster;
    num_clusters = size / bytes_per_cluster;
    if (size % bytes_per_cluster != 0) {
        num_clusters++;
    }
    if (*p_ffd->p_start_cluster == start_clst) {
        chain_index = 1;
    } else {
        chain_index = p_ffd->p_hint->chain_index + 1;
    }
    next_cluster = 0xFFFFFFFF;
    chk_clstlnk = 1;
    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, start_clst);
    if (err != 0) {
        return err;
    }
    for (i = 0; i < num_clusters; i++) {
        err = VFiPFFAT_ReadClusterPage(p_ffd, start_clst, chain_index, &next_cluster, &chk_clstlnk, &p_page);
        if (err != 0) {
            return err;
        }
        last_cluster = start_clst;
        if (next_cluster == lbl_804169B0[p_vol->bpb.fat_type].eoc2) {
            p_ffd->last_cluster.num_last_cluster = start_clst;
            p_ffd->last_cluster.max_chain_index = chain_index - 1;
            break;
        }
        start_clst = next_cluster;
        chain_index++;
    }
    p_ffd->p_hint->chain_index = chain_index - 1;
    *p_target_clst = last_cluster;
    *p_next_clst = next_cluster;
    return 0;
}

static inline s32 vffat_refresh_fsinfo(PF_VOLUME* p_vol) {
    u16 flag;
    s32 err;

    err = 0;
    if (p_vol->bpb.fat_type != FAT_32) {
        return 0xC;
    }
    flag = p_vol->fsi_flag;
    if ((flag & 2) == 0) {
        return 0x24;
    }
    if ((flag & 4) != 0) {
        err = VFiPFDRV_StoreFreeCountToFSINFO(p_vol);
    }
    return err;
}

s32 VFiPFFAT_CountFreeClusters(PF_VOLUME* p_vol, u32* p_num_free_clusters) {
    s32 err;
    u32 cluster;
    u32 value;
    PF_CACHE_PAGE* p_page;

    if (p_vol == NULL) {
        return 10;
    }
    if (p_vol->bpb.fat_type != FAT_12 && p_vol->bpb.fat_type != FAT_16 && p_vol->bpb.fat_type != FAT_32) {
        return 0xF;
    }
    if ((p_vol->fsi_flag & 4) != 0 && p_vol->num_free_clusters != 0xFFFFFFFF) {
        *p_num_free_clusters = p_vol->num_free_clusters;
        return 0;
    }
    *p_num_free_clusters = 0xFFFFFFFF;
    cluster = 2;
    if ((p_vol->fsi_flag & 1) != 0 && p_vol->bpb.fat_type == FAT_32) {
        err = VFiPFDRV_GetFSINFOInformation(p_vol);
        if (err != 0) {
            return err;
        }
        *p_num_free_clusters = p_vol->num_free_clusters;
    }
    if (*p_num_free_clusters == 0xFFFFFFFF) {
        err = VFiPFFAT_ReadFATSector(p_vol, &p_page, 2);
        if (err != 0) {
            return err;
        }
        p_page->option = 0;
        for (; cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2; cluster++) {
            switch (p_vol->bpb.fat_type) {
            case FAT_12:
                err = VFiPFFAT12_ReadFATEntryPage(p_vol, (u16)cluster, &value, &p_page);
                break;
            case FAT_16:
                err = VFiPFFAT16_ReadFATEntryPage(p_vol, cluster, &value, &p_page);
                break;
            case FAT_32:
                err = VFiPFFAT32_ReadFATEntryPage(p_vol, cluster, &value, &p_page);
                break;
            default:
                err = 0xF;
                break;
            }
            if (err != 0) {
                return err;
            }
            if (value == 0) {
                (*p_num_free_clusters)++;
            }
        }
        p_vol->num_free_clusters = *p_num_free_clusters;
        if (p_vol->bpb.fat_type == FAT_32 && (p_vol->fsi_flag & 2) != 0) {
            if (vffat_refresh_fsinfo(p_vol) != 0) {
                p_vol->num_free_clusters = 0xFFFFFFFF;
                p_vol->fsi_flag &= ~4;
            }
        }
    }
    p_vol->fsi_flag |= 4;
    return 0;
}

s32 VFiPFFAT_GetClusterAllocatedInChain(PF_FFD* p_ffd, u32 initial_cluster, u32 chain_index, u32 size, u32* p_num_clusters) {
    PF_VOLUME* p_vol;
    u32 next_cluster;
    u32 cluster;
    u32 chk_clstlnk;
    s32 err;
    PF_CACHE_PAGE* p_page;
    u32 bytes;

    cluster = initial_cluster;
    p_vol = p_ffd->p_vol;
    next_cluster = 0xFFFFFFFF;
    chk_clstlnk = 1;
    bytes = 0;
    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, cluster);
    if (err != 0) {
        return err;
    }
    while (next_cluster != 0) {
        bytes += p_vol->bpb.bytes_per_sector << p_vol->bpb.log2_sectors_per_cluster;
        (*p_num_clusters)++;
        if (bytes >= size) {
            break;
        }
        err = VFiPFFAT_ReadClusterPage(p_ffd, cluster, chain_index, &next_cluster, &chk_clstlnk, &p_page);
        if (err != 0) {
            return err;
        }
        if (next_cluster == lbl_804169B0[p_vol->bpb.fat_type].eoc2) {
            p_ffd->last_cluster.num_last_cluster = cluster;
            p_ffd->last_cluster.max_chain_index = chain_index - 1;
            break;
        }
        cluster = next_cluster;
        chain_index++;
    }
    return 0;
}

s32 VFiPFFAT_CountAllocatedClusters(PF_FFD* p_ffd, u32 size, u32* p_num_alloc_clusters) {
    PF_VOLUME* p_vol;
    s32 err;
    u32 cluster;
    u32 chain_index;

    *p_num_alloc_clusters = 0;
    if (p_ffd == NULL) {
        return 10;
    }
    if (p_ffd->p_hint == NULL) {
        return 10;
    }
    if (p_ffd->file_version == 0) {
        return 10;
    }
    if (p_ffd->p_hint->file_version > p_ffd->file_version) {
        return 10;
    }
    p_vol = p_ffd->p_vol;
    if (p_vol->drv_char < 'A' || p_vol->drv_char > 'Z') {
        return 0x23;
    }
    if (*p_ffd->p_start_cluster < 2) {
        return 0;
    }
    if (p_ffd->last_cluster.num_last_cluster != 0) {
        *p_num_alloc_clusters = p_ffd->last_cluster.max_chain_index + 1;
        return 0;
    }
    if (p_ffd->p_hint->cluster != 0) {
        if (size <= ((p_ffd->p_hint->chain_index + 1) << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster))) {
            *p_num_alloc_clusters = p_ffd->p_hint->chain_index + 1;
            return 0;
        }
        *p_num_alloc_clusters = p_ffd->p_hint->chain_index;
        p_vol = p_ffd->p_vol;
        size -= p_ffd->p_hint->chain_index << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster);
        cluster = p_ffd->p_hint->cluster;
        chain_index = p_ffd->p_hint->chain_index + 1;
    } else {
        cluster = *p_ffd->p_start_cluster;
        chain_index = 1;
    }
    err = VFiPFFAT_GetClusterAllocatedInChain(p_ffd, cluster, chain_index, size, p_num_alloc_clusters);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 VFiPFFAT_GetClusterContinuousSectorInChain(PF_FFD* p_ffd, u32 initial_cluster, u32 chain_index, u32 size, u32* p_num_sector) {
    PF_VOLUME* p_vol;
    u32 next_cluster;
    u32 chk_clstlnk;
    PF_CACHE_PAGE* p_page;
    s32 err;
    u32 cluster;

    cluster = initial_cluster;
    p_vol = p_ffd->p_vol;
    next_cluster = 0xFFFFFFFF;
    chk_clstlnk = 1;
    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, cluster);
    if (err != 0) {
        return err;
    }
    while (next_cluster != 0) {
        err = VFiPFFAT_ReadClusterPage(p_ffd, cluster, chain_index, &next_cluster, &chk_clstlnk, &p_page);
        if (err != 0) {
            return err;
        }
        if (cluster + 1 != next_cluster) {
            if (next_cluster == lbl_804169B0[p_vol->bpb.fat_type].eoc2) {
                p_ffd->last_cluster.num_last_cluster = cluster;
                p_ffd->last_cluster.max_chain_index = chain_index - 1;
            }
            break;
        }
        p_ffd->p_hint->chain_index++;
        p_ffd->p_hint->cluster = next_cluster;
        *p_num_sector += p_vol->bpb.sectors_per_cluster;
        if ((*p_num_sector << p_vol->bpb.log2_bytes_per_sector) >= size) {
            break;
        }
        cluster = next_cluster;
        chain_index++;
    }
    return 0;
}

s32 VFipdm_mbr_get_table(u8* buf, u32 sector, PDM_MBR* p_mbr_tbl) {
    u8* p;
    u32 i;
    u16 v;

    if (buf == NULL || p_mbr_tbl == NULL) {
        return 1;
    }
    if (sector == 0) {
        p_mbr_tbl->epbr_base_sector = 0;
        p_mbr_tbl->current_sector = 0;
    } else {
        if (p_mbr_tbl->epbr_base_sector == 0) {
            p_mbr_tbl->epbr_base_sector = sector;
        }
        p_mbr_tbl->current_sector = sector;
    }
    p = buf + 0x1BE;
    for (i = 0; i < 4; i++) {
        p_mbr_tbl->partition_table[i].boot_flag = p[0];
        p_mbr_tbl->partition_table[i].partition_type = p[4];
        p_mbr_tbl->partition_table[i].s_head = p[1];
        v = p[2] | (p[3] << 8);
        p_mbr_tbl->partition_table[i].s_cylinder = ((v << 2) & 0x300) + (v >> 8);
        p_mbr_tbl->partition_table[i].s_sector = v & 0x3F;
        p_mbr_tbl->partition_table[i].e_head = p[5] | (p[6] << 8);
        v = p[6] | (p[7] << 8);
        p_mbr_tbl->partition_table[i].e_cylinder = ((v << 2) & 0x300) + (v >> 8);
        p_mbr_tbl->partition_table[i].e_sector = v & 0x3F;
        p_mbr_tbl->partition_table[i].lba_start_sector = p[8] | (p[9] << 8) | (p[10] << 16) | (p[11] << 24);
        p_mbr_tbl->partition_table[i].lba_num_sectors = p[12] | (p[13] << 8) | (p[14] << 16) | (p[15] << 24);
        p += 16;
    }
    return 0;
}

#include <revolution/MEM/mem_expHeap.h>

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

extern PDM_INIT_DISK lbl_8059FE90;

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

s32 VFipdm_disk_open_disk(PDM_INIT_DISK* p_init_disk_tbl, PDM_DISK** pp_disk) { // VFipdm_disk_open_disk
    PDM_DISK* p_disk;
    u16 disk_no;
    u16 handle_no;
    s32 err;

    if (pp_disk == NULL || p_init_disk_tbl == NULL || p_init_disk_tbl->p_func == NULL) return 1;
    err = VFipdm_disk_get_handle(p_init_disk_tbl, &p_disk, &disk_no, &handle_no);
    if (err != 0) return err;
    p_disk->signature++;
    p_disk->signature &= 0xFFFF;
    p_disk->open_disk_cnt++;
    lbl_8053A6E0.disk_handle[handle_no].signature = p_disk->signature;
    lbl_8053A6E0.disk_handle[handle_no].handle = p_disk;
    *pp_disk = (PDM_DISK*)((disk_no & 0xFF) | 0x300 | (lbl_8053A6E0.disk[disk_no].signature << 16));
    if (p_disk->open_disk_cnt == 1) {
        err = p_disk->disk_tbl.p_func->init(*pp_disk);
        if (err != 0) {
            if (p_disk->open_disk_cnt == 1) {
                p_disk->status &= ~1;
                lbl_8053A6E0.num_allocated_disk--;
            }
            p_disk->open_disk_cnt--;
            lbl_8053A6E0.disk_handle[handle_no].handle = NULL;
            return 21;
        }
    }
    return 0;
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

s32 VFipdm_part_get_start_sector(PDM_PARTITION* p_part) {
    PDM_MBR mbr;
    PDM_DISK_INFO info;
    u16 part_id = p_part->part_id;
    u16 i;
    s32 err;

    err = VFipdm_mbr_get_mbr_part_table(p_part->p_disk, &mbr);
    if (err != 0 && err != 5) return err;
    if (err != 5) {
        if (part_id < 4) {
            if (mbr.partition_table[part_id].lba_start_sector == 0) return 7;
            p_part->start_sector = mbr.partition_table[part_id].lba_start_sector;
            p_part->total_sector = mbr.partition_table[part_id].lba_num_sectors;
            p_part->partition_type = mbr.partition_table[part_id].partition_type;
            p_part->mbr_sector = mbr.current_sector;
        } else {
            for (i = 4; ; i++) {
                err = VFipdm_mbr_get_epbr_part_table(p_part->p_disk, &mbr);
                if (err != 0 && err != 6) return err;
                if (err != 6) {
                    if (part_id == i) {
                        p_part->start_sector = mbr.partition_table[0].lba_start_sector;
                        p_part->total_sector = mbr.partition_table[0].lba_num_sectors;
                        p_part->partition_type = mbr.partition_table[0].partition_type;
                        p_part->mbr_sector = mbr.current_sector;
                        break;
                    }
                } else return 7;
            }
        }
    } else {
        if (part_id >= 1) return 7;
        err = VFipdm_disk_get_media_information(p_part->p_disk, &info);
        if (err != 0) return err;
        p_part->start_sector = 0;
        p_part->total_sector = info.total_sectors;
        p_part->partition_type = 0;
        p_part->mbr_sector = 0;
    }
    return 0;
}

void VFiPFENT_storeLFNEntryFieldsToBuf(u8* buf, PF_DIR_ENT* p_ent, u8 ord, u8 sum, u32 is_last) {
    u16* name;
    u16* end;
    u16* pos;

    if (is_last) buf[0] = ord | 0x40;
    else buf[0] = ord;
    buf[11] = 15;
    buf[13] = sum;
    buf[12] = 0;
    *(u16*)(buf + 26) = 0;
    name = p_ent->long_name + (u32)(ord - 1) * 13;
    if (is_last) {
        end = name + 13;
        for (pos = name; pos < end; pos++) {
            if (*pos == 0) {
                pos++;
                break;
            }
        }
        for (; pos < end; pos++) *pos = 0xFFFF;
    }
    VFipf_memcpy(buf + 1, name, 10);
    VFipf_memcpy(buf + 14, name + 5, 12);
    VFipf_memcpy(buf + 28, name + 11, 4);
    fn_803A9958(buf + 1, 10);
    fn_803A9958(buf + 14, 12);
    fn_803A9958(buf + 28, 4);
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

s32 VFipdm_part_get_handle(PDM_DISK* p_disk, u16 part_id, PDM_PARTITION** pp_part, u16* p_part_no, u16* p_handle_no) {
    u16 handle_no;
    PDM_PARTITION* free_part;
    u16 free_no;
    u16 part_no;

    *pp_part = NULL;
    free_part = NULL;
    free_no = 0;
    for (handle_no = 0; handle_no < 26; handle_no++) {
        if (lbl_8053A6E0.partition_handle[handle_no].handle == NULL) break;
    }
    if (handle_no >= 26) return 10;
    *p_handle_no = handle_no;
    for (part_no = 0; part_no < 26; part_no++) {
        if (!(lbl_8053A6E0.partition[part_no].status & 1)) {
            if (free_part == NULL) {
                free_part = &lbl_8053A6E0.partition[part_no];
                free_no = part_no;
            }
        } else if (part_id == lbl_8053A6E0.partition[part_no].part_id && lbl_8053A6E0.partition[part_no].p_disk == p_disk) {
            *pp_part = &lbl_8053A6E0.partition[part_no];
            *p_part_no = part_no;
            return 0;
        }
    }
    if (free_part == NULL) return 10;
    free_part->status |= 1;
    lbl_8053A6E0.num_partition++;
    free_part->p_disk = p_disk;
    free_part->part_id = part_id;
    *pp_part = free_part;
    *p_part_no = free_no;
    return 0;
}

s32 VFiPFENT_RecalcEntryIterator(PF_ENT_ITER* p_iter, u32 may_allocate) {
    PF_CACHE_PAGE* page;
    u32 num_success;
    u32 old_sector;
    u32 sector;
    u32 i;
    s32 err;

    sector = p_iter->index >> p_iter->log2_entries_per_sector;
    old_sector = p_iter->file_sector_index;
    if (sector != old_sector) {
        p_iter->file_sector_index = sector;
        err = VFiPFFAT_GetSectorSpecified(&p_iter->ffd, sector, 0, &p_iter->sector);
        if (err != 0) return err;
        if (p_iter->sector == 0xFFFFFFFF && may_allocate) {
            err = VFiPFFAT_GetSectorSpecified(&p_iter->ffd, sector, 1, &p_iter->sector);
            if (err != 0) return err;
            if (p_iter->sector != 0xFFFFFFFF && old_sector != 0xFFFFFFFF) {
                err = VFiPFCACHE_AllocateDataPage(p_iter->p_vol, 0xFFFFFFFF, &page);
                if (err != 0) return err;
                VFipf_memset(page->p_buf, 0, p_iter->p_vol->bpb.bytes_per_sector);
                for (i = 0; i < p_iter->p_vol->bpb.sectors_per_cluster; i++) {
                    err = VFiPFSEC_WriteData(p_iter->p_vol, page->p_buf, p_iter->sector + i, 0, p_iter->p_vol->bpb.bytes_per_sector, &num_success, 0);
                    if (err != 0) {
                        VFiPFCACHE_FreeDataPage(p_iter->p_vol, page);
                        return err;
                    }
                    if (num_success != p_iter->p_vol->bpb.bytes_per_sector) {
                        VFiPFCACHE_FreeDataPage(p_iter->p_vol, page);
                        return 17;
                    }
                }
                VFiPFCACHE_FreeDataPage(p_iter->p_vol, page);
            }
        }
    }
    p_iter->offset = (p_iter->index & p_iter->offset_mask) << 5;
    return 0;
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

void VFi_InitSDWrok(void);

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

s32 VFiPFENT_LoadLFNEntryFieldsFromBuf(PF_DIR_ENT* p_ent, const u8* buf) {
    u32 last;
    u16* name;
    u8 ord = buf[0];
    u8 sum = buf[13];
    u16* end;

    if ((ord & ~0x40) > 20) {
        p_ent->ordinal = 0;
        p_ent->check_sum = 0;
        p_ent->num_entry_LFNs = 0;
        return 33;
    }
    if (ord & 0x40) {
        p_ent->num_entry_LFNs = 0;
        ord &= ~0x40;
        last = 1;
    } else {
        last = 0;
        if (p_ent->num_entry_LFNs == 0) return 33;
        if (ord != p_ent->ordinal - 1 || sum != p_ent->check_sum) {
            p_ent->ordinal = 0;
            p_ent->check_sum = 0;
            p_ent->num_entry_LFNs = 0;
            return 33;
        }
    }
    p_ent->ordinal = ord;
    p_ent->check_sum = sum;
    name = p_ent->long_name + (u32)(ord - 1) * 13;
    VFipf_memcpy(name, buf + 1, 10);
    VFipf_memcpy(name + 5, buf + 14, 12);
    VFipf_memcpy(name + 11, buf + 28, 4);
    fn_803A9958((u8*)name, 10);
    fn_803A9958((u8*)(name + 5), 12);
    fn_803A9958((u8*)(name + 11), 4);
    if (last) {
        end = name + 13;
        *end = 0;
        for (; name < end; name++) {
            if (*name == 0) {
                name++;
                break;
            }
        }
        for (; name < end; name++) {
            if (*name != 0xFFFF) {
                p_ent->num_entry_LFNs = 0;
                return 33;
            }
        }
    }
    p_ent->num_entry_LFNs++;
    return 0;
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


s32 VFiPFFAT_GetSectorSpecified(PF_FFD* p_ffd, u32 file_sector_index, u32 may_allocate, u32* p_sector) {
    PF_VOLUME* p_vol;
    s32 err;
    u32 num_sector;
    if (p_ffd == NULL) return 10;
    if (p_ffd->p_hint == NULL) return 10;
    if (p_ffd->file_version == 0) return 10;
    if (p_ffd->p_hint->file_version > p_ffd->file_version) return 10;
    p_vol = p_ffd->p_vol;
    if (p_vol->drv_char < 'A' || p_vol->drv_char > 'Z') return 0x23;
    if (file_sector_index >= ((0xFFFFFFFF >> p_vol->bpb.log2_bytes_per_sector) + 1)) return 0x25;
    err = VFiPFFAT_GetSector(p_ffd, file_sector_index, may_allocate ? 1 : 0, 0, p_sector, &num_sector);
    if (err != 0) return err;
    return 0;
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

static inline s32 vffat_allocate_cluster(PF_FFD* p_ffd, u32 chain_index, u32 num_cluster, u32* p_cluster, u32* p_num_cluster) {
    u32 locate_start;
    u32 locate_end;
    s32 err;

    *p_cluster = 0xFFFFFFFF;
    err = VFiPFFAT_GetClusterInChain(p_ffd, chain_index, 2, num_cluster, &locate_start, &locate_end);
    if (err != 0) return err;
    *p_num_cluster = locate_end - locate_start + 1;
    if (locate_start >= 2 && locate_start < p_ffd->p_vol->bpb.num_clusters + 2) *p_cluster = locate_start;
    return 0;
}

s32 VFiPFFAT_GetClusterAllocated(PF_FFD* p_ffd, u32 chain_index, u32 num_cluster, u32* p_cluster, u32* p_num_cluster) {
    PF_FAT_HINT* p_hint;
    PF_VOLUME* p_vol;
    s32 err;
    u32 fat_type;

    p_vol = p_ffd->p_vol;
    fat_type = p_vol->bpb.fat_type;
    p_hint = p_ffd->p_hint;
    if (*p_ffd->p_start_cluster == 1) {
        if (fat_type <= 1) {
            *p_cluster = 0xFFFFFFFF;
            return 0;
        }
        *p_ffd->p_start_cluster = p_vol->bpb.root_dir_cluster;
    }
    err = vffat_allocate_cluster(p_ffd, chain_index, num_cluster, p_cluster, p_num_cluster);
    if (err != 0) return err;
    if (*p_cluster == 0xFFFFFFFF) return 0;
    p_hint->file_version = p_ffd->file_version;
    p_hint->chain_index = chain_index;
    p_hint->cluster = *p_cluster;
    return 0;
}

static inline s32 vffat_specify_cluster(PF_FFD* p_ffd, u32 chain_index, u32 may_allocate, u32* p_cluster) {
    u32 locate_start;
    u32 locate_end;
    s32 err;

    *p_cluster = 0xFFFFFFFF;
    err = VFiPFFAT_GetClusterInChain(p_ffd, chain_index, may_allocate ? 1 : 0, 0, &locate_start, &locate_end);
    if (err != 0) return err;
    if (locate_end >= 2 && locate_end < p_ffd->p_vol->bpb.num_clusters + 2) *p_cluster = locate_end;
    return 0;
}

s32 VFiPFFAT_GetClusterSpecified(PF_FFD* p_ffd, u32 chain_index, u32 may_allocate, u32* p_cluster) {
    PF_FAT_HINT* p_hint;
    PF_VOLUME* p_vol;
    s32 err;
    u32 found;
    u32 fat_type;

    p_vol = p_ffd->p_vol;
    fat_type = p_vol->bpb.fat_type;
    p_hint = p_ffd->p_hint;
    if (*p_ffd->p_start_cluster == 0 && !may_allocate) {
        *p_cluster = 0xFFFFFFFF;
        return 0;
    }
    if (*p_ffd->p_start_cluster == 1) {
        if (fat_type <= 1) {
            *p_cluster = 0xFFFFFFFF;
            return 0;
        }
        *p_ffd->p_start_cluster = p_vol->bpb.root_dir_cluster;
    }
    if (p_ffd->cluster_link.buffer != NULL && !may_allocate) {
        err = VFiPFFAT_FindClusterLink(p_ffd, chain_index, p_cluster, &found);
        if (err != 0) return err;
        if (found == 1) {
            p_hint->file_version = p_ffd->file_version;
            p_hint->chain_index = chain_index;
            p_hint->cluster = *p_cluster;
            return 0;
        }
    }
    err = vffat_specify_cluster(p_ffd, chain_index, may_allocate, p_cluster);
    if (err != 0) return err;
    if (*p_cluster == 0xFFFFFFFF) return 0;
    p_hint->file_version = p_ffd->file_version;
    p_hint->chain_index = chain_index;
    p_hint->cluster = *p_cluster;
    return 0;
}

static inline s32 vffat_root_sector(PF_VOLUME* p_vol, u32 index, u32* p_sector) {
    if (p_vol->bpb.fat_type != FAT_12 && p_vol->bpb.fat_type != FAT_16) return 12;
    if (index >= p_vol->bpb.num_root_dir_sectors) {
        *p_sector = 0xFFFFFFFF;
        return 0;
    }
    *p_sector = p_vol->bpb.first_root_dir_sector + index;
    return 0;
}

s32 VFiPFFAT_GetSector(PF_FFD* p_ffd, u32 file_sector_index, u32 mode, u32 size, u32* p_sector, u32* p_num_sector) {
    u32 cluster;
    u32 num_cluster = 0;
    PF_VOLUME* p_vol;
    u32 fat_type;
    u32 num_sector;
    u32 chain_index;
    s32 err;

    p_vol = p_ffd->p_vol;
    fat_type = p_vol->bpb.fat_type;
    if (*p_ffd->p_start_cluster == 1 && fat_type <= 1) {
        err = vffat_root_sector(p_vol, file_sector_index, p_sector);
        return err != 0 ? err : 0;
    }
    chain_index = file_sector_index >> p_vol->bpb.log2_sectors_per_cluster;
    if (mode == 2) {
        num_sector = (size >> p_vol->bpb.log2_bytes_per_sector) + ((size & (p_vol->bpb.bytes_per_sector - 1)) != 0);
        err = VFiPFFAT_GetClusterAllocated(p_ffd, chain_index,
            (num_sector >> p_vol->bpb.log2_sectors_per_cluster) + (((p_vol->bpb.sectors_per_cluster - 1) & num_sector) != 0), &cluster, &num_cluster);
        if (err != 0) return err;
        *p_num_sector = num_cluster << p_vol->bpb.log2_sectors_per_cluster;
    } else {
        err = VFiPFFAT_GetClusterSpecified(p_ffd, chain_index, mode, &cluster);
        if (err != 0) return err;
        *p_num_sector = 1 << p_vol->bpb.log2_sectors_per_cluster;
    }
    if (cluster == 0xFFFFFFFF) {
        *p_sector = 0xFFFFFFFF;
        return 0;
    }
    *p_sector = p_vol->bpb.first_data_sector + ((cluster - 2) << p_vol->bpb.log2_sectors_per_cluster) + (file_sector_index & (p_vol->bpb.sectors_per_cluster - 1));
    return 0;
}

static inline s32 vfdrv_load_fsinfo(PF_VOLUME* p_vol, u8* buf) {
    PDM_FSINFO info;
    if (VFipdm_bpb_get_fsinfo_information(buf, &info) != 0) return 7;
    if (info.free_count >= 2 && info.free_count < p_vol->bpb.num_clusters + 2) p_vol->num_free_clusters = info.free_count;
    if (info.next_free >= 2 && info.next_free < p_vol->bpb.num_clusters + 2) p_vol->last_free_cluster = info.next_free;
    return 0;
}

s32 VFiPFDRV_GetFSINFOInformation(PF_VOLUME* p_vol) {
    PF_CACHE_PAGE* p_page;
    u32 num_success;
    u32 valid;
    s32 err;

    err = VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
    if (err != 0) return err;
    err = VFipdm_part_logical_read(p_vol->p_part, p_page->buffer, p_vol->bpb.fs_info_sector, 1, p_vol->bpb.bytes_per_sector, &num_success);
    if (err != 0) {
        if (err == 21) {
            p_vol->last_driver_error = lbl_8053B248.last_driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            err = 0x1000;
        } else err = -1;
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return err;
    }
    if (VFipdm_bpb_check_fsinfo_sector(p_page->buffer, &valid) != 0) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return -1;
    }
    if (!valid) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return 7;
    }
    if (vfdrv_load_fsinfo(p_vol, p_page->buffer) != 0) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return -1;
    }
    VFiPFCACHE_FreeDataPage(p_vol, p_page);
    return 0;
}

// Inline driver forms used by the FSINFO writer; the public entry points remain out of line.
static inline s32 vfdrv_lread(PF_VOLUME* p_vol, u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFipdm_part_logical_read(p_vol->p_part, buf, sector, num_sectors, p_vol->bpb.bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

static inline s32 vfdrv_lwrite(PF_VOLUME* p_vol, const u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFipdm_part_logical_write(p_vol->p_part, buf, sector, num_sectors, p_vol->bpb.bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

s32 VFiPFDRV_StoreFreeCountToFSINFO(PF_VOLUME* p_vol) {
    PF_CACHE_PAGE* p_page;
    u32 num_success;
    s32 err;

    err = VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
    if (err != 0) return err;
    err = vfdrv_lread(p_vol, p_page->p_buf, p_vol->bpb.fs_info_sector, 1, &num_success);
    if (err != 0 || num_success != 1) err = 17;
    if (err == 0) {
        p_page->p_buf[0x1E8] = p_vol->num_free_clusters;
        p_page->p_buf[0x1E9] = p_vol->num_free_clusters >> 8;
        p_page->p_buf[0x1EA] = p_vol->num_free_clusters >> 16;
        p_page->p_buf[0x1EB] = p_vol->num_free_clusters >> 24;
        err = vfdrv_lwrite(p_vol, p_page->p_buf, p_vol->bpb.fs_info_sector, 1, &num_success);
        if (err != 0 || num_success != 1) err = 17;
    }
    VFiPFCACHE_FreeDataPage(p_vol, p_page);
    return err;
}

// HYPOTHESIS: the directory stat record, from the fields copied by p_fstat.
typedef struct VF_DIR_STAT {
    u32 file_size;
    u16 access_date;
    u16 modify_time;
    u16 modify_date;
    u16 create_time;
    u16 create_date;
    u16 create_time_ms;
    u8 attr;
} VF_DIR_STAT;

static inline void vfdir_get_opened_dir(PF_DIR_ENT* p_ent, PF_DIR_ENT** pp_open_ent) {
    int i;

    *pp_open_ent = NULL;
    for (i = 0; i < 3; i++) {
        if ((p_ent->p_vol->sdds[i].stat & 1) && (p_ent->p_vol->sdds[i].stat & 2) &&
            p_ent->p_vol == p_ent->p_vol->sdds[i].dir_entry.p_vol &&
            p_ent->entry_sector == p_ent->p_vol->sdds[i].dir_entry.entry_sector &&
            p_ent->entry_offset == p_ent->p_vol->sdds[i].dir_entry.entry_offset) {
            *pp_open_ent = &p_ent->p_vol->sdds[i].dir_entry;
        }
    }
}

s32 VFiPFDIR_p_fstat(PF_VOLUME* p_vol, PF_STR* p_path, void* p_stat) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    PF_DIR_ENT* p_open_ent;
    VF_DIR_STAT* stat = p_stat;
    s32 err;

    err = VFiPFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, p_path, 0);
    if (err != 0) return err;
    p_open_ent = NULL;
    if ((ent.attr & 0x10) && p_vol->num_opened_directories != 0) {
        vfdir_get_opened_dir(&ent, &p_open_ent);
    } else if (!(ent.attr & 0x10) && !(ent.attr & 8) && p_vol->num_opened_files != 0) {
        VFiPFFILE_GetOpenedFile(&ent, &p_open_ent);
    }
    if (p_open_ent == NULL) p_open_ent = &ent;
    stat->file_size = p_open_ent->file_size;
    stat->attr = p_open_ent->attr;
    if (stat->attr == 0) stat->attr = 0x40;
    stat->modify_time = p_open_ent->modify_time;
    stat->modify_date = p_open_ent->modify_date;
    stat->access_date = p_open_ent->access_date;
    stat->create_time = p_open_ent->create_time;
    stat->create_date = p_open_ent->create_date;
    stat->create_time_ms = p_open_ent->create_time_ms;
    return 0;
}

s32 VFiPFFAT_FindClusterLink(PF_FFD* p_ffd, u32 chain_index, u32* p_cluster, u32* is_found) {
    u32 next_cluster = 0xFFFFFFFF;
    PF_CACHE_PAGE* p_page;
    u32 cluster;
    u32 remaining;
    u32 index;
    s32 err;

    *is_found = 0;
    if (p_ffd->cluster_link.position == 0) return 0;
    if (p_ffd->cluster_link.save_index >= chain_index) {
        index = chain_index / (p_ffd->cluster_link.interval + 1);
        remaining = chain_index % (p_ffd->cluster_link.interval + 1);
        if (remaining == 0) {
            *p_cluster = p_ffd->cluster_link.buffer[index];
            *is_found = 1;
        } else {
            cluster = p_ffd->cluster_link.buffer[index];
            err = VFiPFFAT_ReadFATSector(p_ffd->p_vol, &p_page, cluster);
            if (err != 0) return err;
            while (remaining != 0) {
                switch (p_ffd->p_vol->bpb.fat_type) {
                case FAT_12:
                    err = VFiPFFAT12_ReadFATEntryPage(p_ffd->p_vol, (u16)cluster, &next_cluster, &p_page);
                    break;
                case FAT_16:
                    err = VFiPFFAT16_ReadFATEntryPage(p_ffd->p_vol, cluster, &next_cluster, &p_page);
                    break;
                case FAT_32:
                    err = VFiPFFAT32_ReadFATEntryPage(p_ffd->p_vol, cluster, &next_cluster, &p_page);
                    break;
                default:
                    err = 15;
                    break;
                }
                if (err != 0) return err;
                cluster = next_cluster;
                if (cluster == 0) return 13;
                remaining--;
            }
            if (next_cluster == 0) return 13;
            if (next_cluster == lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2) return 0;
            *p_cluster = next_cluster;
            *is_found = 1;
        }
    } else {
        return 0;
    }
    return 0;
}

s32 VFiPFFAT_FindClusterLinkPage(PF_FFD* p_ffd, u32 chain_index, u32* p_cluster, u32* is_found, PF_CACHE_PAGE* p_page) {
    u32 next_cluster = 0xFFFFFFFF;
    u32 remaining;
    u32 cluster;
    u32 index;
    s32 err;

    *is_found = 0;
    if (p_ffd->cluster_link.position == 0) return 0;
    if (p_ffd->cluster_link.save_index >= chain_index) {
        index = chain_index / (p_ffd->cluster_link.interval + 1);
        remaining = chain_index % (p_ffd->cluster_link.interval + 1);
        if (remaining == 0) {
            *p_cluster = p_ffd->cluster_link.buffer[index];
            *is_found = 1;
        } else {
            cluster = p_ffd->cluster_link.buffer[index];
            while (remaining != 0) {
                switch (p_ffd->p_vol->bpb.fat_type) {
                case FAT_12:
                    err = VFiPFFAT12_ReadFATEntryPage(p_ffd->p_vol, (u16)cluster, &next_cluster, &p_page);
                    break;
                case FAT_16:
                    err = VFiPFFAT16_ReadFATEntryPage(p_ffd->p_vol, cluster, &next_cluster, &p_page);
                    break;
                case FAT_32:
                    err = VFiPFFAT32_ReadFATEntryPage(p_ffd->p_vol, cluster, &next_cluster, &p_page);
                    break;
                default:
                    err = 15;
                    break;
                }
                if (err != 0) return err;
                cluster = next_cluster;
                if (cluster == 0) return 13;
                remaining--;
            }
            if (next_cluster == 0) return 13;
            if (next_cluster == lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2) return 0;
            *p_cluster = next_cluster;
            *is_found = 1;
        }
    } else {
        return 0;
    }
    return 0;
}

s32 VFiPFDRV_mount(PF_VOLUME* p_vol) {
    PDM_DISK_INFO info;
    PF_CACHE_PAGE* p_page;
    u32 num_success;
    u32 valid;
    s32 err;
    s32 driver_error;

    if (p_vol == NULL) return 10;
    err = VFipdm_part_get_permission(p_vol->p_part);
    if (err != 0) {
        if (err == 21) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            return 0x1000;
        }
        return -1;
    }
    if (VFipdm_part_get_media_information(p_vol->p_part, &info) != 0) {
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return -1;
    }
    if (info.media_attr & 2) {
        const u8* format_param = info.format_param;
        p_vol->flags |= 0x10;
        p_vol->format_param = format_param;
    }
    if (info.media_attr & 8) p_vol->flags |= 0x20;
    VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
    err = VFipdm_part_logical_read(p_vol->p_part, p_page->buffer, 0, 1, 512, &num_success);
    if (err != 0) {
        if (err == 21) {
            driver_error = VFipdm_part_get_driver_error_code(p_vol->p_part);
            lbl_8053B248.last_driver_error = driver_error;
            p_vol->last_driver_error = driver_error;
            err = 0x1000;
        } else err = -1;
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return err;
    }
    if (VFipdm_bpb_check_boot_sector(p_page->buffer, &valid) != 0) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return -1;
    }
    if (!valid) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return 7;
    }
    err = VFiPFDRV_GetBPBInformation(p_page->buffer, &p_vol->bpb);
    if (err != 0) {
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
        VFipdm_part_release_permission(p_vol->p_part, 1);
        return err;
    }
    VFiPFCACHE_FreeDataPage(p_vol, p_page);
    p_vol->num_free_clusters = 0xFFFFFFFF;
    p_vol->last_free_cluster = 0xFFFFFFFF;
    if (p_vol->bpb.fat_type == FAT_32) err = VFiPFDRV_GetFSINFOInformation(p_vol);
    return err;
}

s32 VFiPFFAT_ReadClusterPage(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32* p_next_cluster, u32* p_use_clstlnk, PF_CACHE_PAGE** pp_page) {
    s32 err;
    u32 next_cluster;

    *p_next_cluster = 0xFFFFFFFF;
    if (p_ffd->cluster_link.buffer != NULL && *p_use_clstlnk == 1) {
        err = VFiPFFAT_FindClusterLinkPage(p_ffd, chain_index, p_next_cluster, p_use_clstlnk, *pp_page);
        if (err != 0) return err;
    }
    if (p_ffd->cluster_link.buffer == NULL || *p_use_clstlnk == 0) {
        switch (p_ffd->p_vol->bpb.fat_type) {
        case FAT_12:
            err = VFiPFFAT12_ReadFATEntryPage(p_ffd->p_vol, (u16)cluster, p_next_cluster, pp_page);
            break;
        case FAT_16:
            err = VFiPFFAT16_ReadFATEntryPage(p_ffd->p_vol, cluster, p_next_cluster, pp_page);
            break;
        case FAT_32:
            err = VFiPFFAT32_ReadFATEntryPage(p_ffd->p_vol, cluster, p_next_cluster, pp_page);
            break;
        default:
            err = 15;
            break;
        }
        if (err != 0) return err;
        next_cluster = *p_next_cluster;
        if (next_cluster == 0) return 13;
        if (next_cluster == 0xFFFFFFFF) return 6;
        if (p_ffd->cluster_link.buffer != NULL && next_cluster != lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2 &&
            p_ffd->cluster_link.max_count > p_ffd->cluster_link.position && p_ffd->cluster_link.max_count != 0) {
            if (chain_index == p_ffd->cluster_link.position * (p_ffd->cluster_link.interval + 1)) {
                p_ffd->cluster_link.interval_offset = 0;
                p_ffd->cluster_link.buffer[p_ffd->cluster_link.position] = next_cluster;
                p_ffd->cluster_link.position++;
            } else {
                p_ffd->cluster_link.interval_offset++;
            }
            p_ffd->cluster_link.save_index = chain_index;
        }
    }
    return 0;
}

s32 VFiPFFAT_WriteCluster(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32 next_cluster, u32 use_clstlnk) {
    u32 index;
    u32 interval;
    u32 found_cluster;
    u32* buffer;
    s32 err;

    switch (p_ffd->p_vol->bpb.fat_type) {
    case FAT_12:
        if (next_cluster > 0xFFF) err = 16;
        else err = VFiPFFAT12_WriteFATEntry(p_ffd->p_vol, (u16)cluster, (u16)next_cluster);
        break;
    case FAT_16:
        if (next_cluster > 0xFFFF) err = 16;
        else err = VFiPFFAT16_WriteFATEntry(p_ffd->p_vol, cluster, next_cluster);
        break;
    case FAT_32:
        if (next_cluster > 0xFFFFFFF) err = 16;
        else err = VFiPFFAT32_WriteFATEntry(p_ffd->p_vol, cluster, next_cluster);
        break;
    default:
        err = 15;
        break;
    }
    if (err != 0) return err;
    buffer = p_ffd->cluster_link.buffer;
    if (buffer != NULL && use_clstlnk == 1) {
        if (next_cluster == 0) {
            interval = p_ffd->cluster_link.interval + 1;
            index = chain_index / interval;
            if (p_ffd->cluster_link.max_count >= index) {
                if (chain_index % interval == 0) buffer[index] = 0;
                if (p_ffd->cluster_link.save_index >= chain_index) {
                    p_ffd->cluster_link.save_index = chain_index - 1;
                    p_ffd->cluster_link.position = (chain_index - 1) / (p_ffd->cluster_link.interval + 1);
                    p_ffd->cluster_link.interval_offset = (chain_index - 1) % (p_ffd->cluster_link.interval + 1);
                }
            }
        } else if (cluster != lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2) {
            err = VFiPFFAT_FindClusterLink(p_ffd, chain_index, &found_cluster, &use_clstlnk);
            if (err != 0) return err;
            if (!use_clstlnk && p_ffd->cluster_link.max_count > p_ffd->cluster_link.position && p_ffd->cluster_link.max_count != 0) {
                if (chain_index == p_ffd->cluster_link.position * (p_ffd->cluster_link.interval + 1)) {
                    p_ffd->cluster_link.interval_offset = 0;
                    p_ffd->cluster_link.buffer[p_ffd->cluster_link.position] = cluster;
                    p_ffd->cluster_link.position++;
                } else {
                    p_ffd->cluster_link.interval_offset++;
                }
                p_ffd->cluster_link.save_index = chain_index;
            }
        }
    }
    return 0;
}

s32 VFipdm_disk_get_handle(PDM_INIT_DISK* p_init_disk_tbl, PDM_DISK** pp_disk, u16* p_disk_no, u16* p_handle_no) {
    u16 handle_no;
    u16 free_no;
    PDM_DISK* free_disk;
    u16 disk_no;

    *pp_disk = NULL;
    free_disk = NULL;
    free_no = 0;
    for (handle_no = 0; handle_no < 26; handle_no++) {
        if (lbl_8053A6E0.disk_handle[handle_no].handle == NULL) break;
    }
    if (handle_no >= 26) return 8;
    *p_handle_no = handle_no;
    for (disk_no = 0; disk_no < 26; disk_no++) {
        if (!(lbl_8053A6E0.disk[disk_no].status & 1)) {
            if (free_disk == NULL) {
                free_disk = &lbl_8053A6E0.disk[disk_no];
                free_no = disk_no;
            }
        } else if (lbl_8053A6E0.disk[disk_no].p_init_disk_tbl->p_func == p_init_disk_tbl->p_func &&
                   p_init_disk_tbl->ui_ext == lbl_8053A6E0.disk[disk_no].p_init_disk_tbl->ui_ext) {
            *pp_disk = &lbl_8053A6E0.disk[disk_no];
            *p_disk_no = disk_no;
            return 0;
        }
    }
    if (free_disk == NULL) return 8;
    p_init_disk_tbl->p_func(&free_disk->disk_tbl, p_init_disk_tbl->ui_ext);
    free_disk->p_init_disk_tbl = p_init_disk_tbl;
    free_disk->status |= 1;
    lbl_8053A6E0.num_allocated_disk++;
    *pp_disk = free_disk;
    *p_disk_no = free_no;
    return 0;
}

s32 VFipdm_part_release_permission(PDM_PARTITION* p_part, u32 mode) {
    u32 index;
    s32 err;
    PDM_PARTITION* p_entry;
    s32 result = 0;

    if (p_part == NULL) return 1;
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err != 0) return err;
    p_entry = &lbl_8053A6E0.partition[index];
    if (!(p_entry->status & 2)) return 14;
    err = VFipdm_disk_set_disk(p_entry->p_disk, p_part);
    if (err != 0) return err;
    err = VFipdm_disk_release_part_permission(p_entry->p_disk, mode);
    if (err != 0) result = err;
    if (result == 0 || mode == 1) {
        p_entry->status &= ~2;
        p_entry->status &= ~0x18;
    }
    return result;
}

s32 VFipdm_part_get_permission(PDM_PARTITION* p_part) {
    u32 index;
    PDM_PARTITION* p_entry;
    PDM_DISK_INFO info;
    s32 err;

    if (p_part == NULL) return 1;
    index = (u32)p_part & 0xFF;
    err = pdm_part_check_handle((u32)p_part);
    if (err != 0) return err;
    p_entry = &lbl_8053A6E0.partition[index];
    if (!(p_entry->status & 2)) {
        err = VFipdm_disk_set_disk(p_entry->p_disk, p_part);
        if (err != 0) return err;
        err = VFipdm_disk_get_part_permission(p_entry->p_disk);
        if (err != 0) return err;
        err = VFipdm_disk_get_media_information(p_entry->p_disk, &info);
        if (err != 0) {
            VFipdm_disk_release_part_permission(p_entry->p_disk, 1);
            return err;
        }
        if (info.media_attr & 1) p_entry->status |= 0x10;
        else p_entry->status &= ~0x10;
        err = VFipdm_part_get_start_sector(p_entry);
        if (err != 0) {
            VFipdm_disk_release_part_permission(p_entry->p_disk, 1);
            return err;
        }
    } else return 13;
    p_entry->status |= 2;
    p_entry->status &= ~8;
    return 0;
}

s32 VFipdm_disk_close_disk(PDM_DISK* p_disk) {
    u32 index;
    s32 err;
    u16 handle_no;
    PDM_DISK* p_entry;
    u32 status;

    if (p_disk == NULL) return 1;
    index = (u32)p_disk & 0xFF;
    err = VFipdm_disk_check_disk_handle(p_disk);
    if (err != 0) return err;
    p_entry = &lbl_8053A6E0.disk[index];
    status = p_entry->status;
    if (!(status & 1)) return 13;
    if ((status & 2) == 2) return 13;
    err = pdm_disk_search_handle(p_disk, p_entry, &handle_no);
    if (err != 0) return err;
    if (p_entry->open_disk_cnt == 1) {
        err = p_entry->disk_tbl.p_func->finalize(p_disk);
        if (err != 0) {
            if (p_entry->p_cur_part != NULL) VFipdm_part_set_driver_error_code(p_entry->p_cur_part, err);
            return 21;
        }
    }
    if (p_entry->open_disk_cnt == 1) {
        p_entry->status &= ~1;
        lbl_8053A6E0.num_allocated_disk--;
    }
    p_entry->open_disk_cnt--;
    lbl_8053A6E0.disk_handle[handle_no].handle = NULL;
    return 0;
}

s32 VFiPFCACHE_DoReadPageAndFlushIfNeeded(PF_VOLUME* p_vol, PF_CACHE_PAGE** pp_head, u32 sector, PF_CACHE_PAGE** pp_page, u32 set_sig) {
    u32 num_success;
    u32 is_hit;
    s32 err;
    PF_CACHE_PAGE* p_page;
    u32 is_modified = 1;

    err = VFiPFCACHE_DoAllocatePage(p_vol, pp_head, sector, pp_page, &is_hit);
    if (err != 0) {
        return err;
    }
    if (is_hit == 0) {
        p_page = *pp_page;
        err = VFiPFDRV_lread(p_vol, p_page->buffer, p_page->sector, p_page->size, &num_success);
        if (err != 0) {
            pfcache_free_page(pp_head, *pp_page);
            return err;
        }
        p_page = *pp_page;
        if (num_success != p_page->size && p_vol->bpb.total_sectors != p_page->sector + num_success) {
            pfcache_free_page(pp_head, p_page);
            return 0x11;
        }
        p_page->stat = p_page->stat & ~2;
        (*pp_page)->p_mod_sbuf = NULL;
        (*pp_page)->p_mod_ebuf = NULL;
        if (set_sig != 0) {
            (*pp_page)->signature = p_vol->cache.signature;
        } else {
            (*pp_page)->signature = NULL;
        }
    } else if (set_sig != 0 && ((*pp_page)->stat & 2) && (p_vol->cache.mode & 2) &&
               (*pp_page)->signature != p_vol->cache.signature) {
        p_page = *pp_page;
        if (p_page != NULL && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) is_modified = 1;
        err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
        if (err != 0) {
            *pp_page = NULL;
            return err;
        }
        if (is_modified != 0) {
            if (dCommon_FlushFromVol(p_vol, 1) != 0) return 17;
        }
    }
    return 0;
}

static inline s32 pfvol_mount_if_needed(PF_VOLUME* p_vol) {
    s32 err;
    if (!(p_vol->flags & 2)) {
        err = VFiPFVOL_DoMountVolume(p_vol);
        if (err != 0) return err;
        p_vol->fsi_flag &= ~7;
        lbl_8053B248.num_mounted_volumes++;
    }
    return 0;
}

static inline void pfvol_discard_media(PF_VOLUME* p_vol) {
    VFiPFFILE_FinalizeAllFiles(p_vol);
    VFiPFDIR_FinalizeAllDirs(p_vol);
    VFiPFCACHE_FreeAllCaches(p_vol);
    pfvol_release_driver(p_vol, 1);
    lbl_8053B248.num_mounted_volumes--;
}

static inline s32 pfvol_check_media(PF_VOLUME* p_vol) {
    s32 err;
    if (VFiPFDRV_IsInserted(p_vol)) {
        if (VFiPFDRV_IsDetected(p_vol)) {
            if (p_vol->flags & 2) pfvol_discard_media(p_vol);
            err = pfvol_mount_if_needed(p_vol);
            if (err != 0) return err;
        }
    } else if (p_vol->flags & 2) {
        if (VFiPFDRV_IsDetected(p_vol)) pfvol_discard_media(p_vol);
        p_vol->flags &= ~2;
    }
    return 0;
}

s32 VFiPFVOL_CheckForRead(PF_VOLUME* p_vol) {
    s32 err;
    if (p_vol == NULL) return 10;
    err = pfvol_check_media(p_vol);
    if (err != 0) return err;
    return (p_vol->flags & 2) ? 0 : 9;
}

s32 VFiPFVOL_CheckForWrite(PF_VOLUME* p_vol) {
    s32 err;
    if (p_vol == NULL) return 10;
    err = pfvol_check_media(p_vol);
    if (err != 0) return err;
    if (!(p_vol->flags & 2)) return 9;
    return VFiPFDRV_IsWProtected(p_vol) ? 11 : 0;
}

// HYPOTHESIS: slot zero is the fallback context; this build has no additional slots.
static inline u32 pfvol_context_active(s32 context_id) {
    u32 i;
    for (i = 1; i < 1; i++) {
        if ((lbl_8053B248.context[i].stat &= 1) && context_id == lbl_8053B248.context[i].context_id) return 1;
    }
    return 0;
}

void VFiPFVOL_SetCurrentVolume(PF_VOLUME* p_vol) {
    s32 context_id;
    u32 i;
    VFiPFSYS_GetCurrentContextID(&context_id);
    for (i = 1; i < 1; i++) {
        if ((lbl_8053B248.current_vol[i].stat & 1) && context_id == lbl_8053B248.current_vol[i].context_id) {
            lbl_8053B248.current_vol[i].p_vol = p_vol;
            break;
        }
    }
    if (i == 1 && pfvol_context_active(context_id)) {
        for (i = 1; i < 1; i++) {
            if (!(lbl_8053B248.current_vol[i].stat & 1)) {
                lbl_8053B248.current_vol[i].stat |= 1;
                lbl_8053B248.current_vol[i].context_id = context_id;
                lbl_8053B248.current_vol[i].p_vol = p_vol;
                break;
            }
        }
    }
    lbl_8053B248.current_vol[0].p_vol = p_vol;
}

PF_VOLUME* VFiPFVOL_GetCurrentVolume(void) {
    PF_VOLUME* p_vol = NULL;
    s32 context_id;
    u32 i;
    VFiPFSYS_GetCurrentContextID(&context_id);
    for (i = 1; i < 1; i++) {
        if ((lbl_8053B248.current_vol[i].stat & 1) && context_id == lbl_8053B248.current_vol[i].context_id) {
            p_vol = lbl_8053B248.current_vol[i].p_vol;
            break;
        }
    }
    if (i == 1) {
        if (pfvol_context_active(context_id)) {
            for (i = 1; i < 1; i++) {
                if (!(lbl_8053B248.current_vol[i].stat & 1)) {
                    lbl_8053B248.current_vol[i].stat |= 1;
                    lbl_8053B248.current_vol[i].context_id = context_id;
                    p_vol = lbl_8053B248.current_vol[i].p_vol;
                    break;
                }
            }
        } else p_vol = lbl_8053B248.current_vol[0].p_vol;
    }
    return p_vol;
}

s32 VFiPFVOL_GetCurrentDir(PF_VOLUME* p_vol, PF_DIR_ENT* p_current_dir) {
    s32 context_id;
    u32 i;
    if (p_vol == NULL) return 10;
    if (!(p_vol->flags & 2)) return 9;
    VFiPFSYS_GetCurrentContextID(&context_id);
    for (i = 1; i < 1; i++) {
        if ((p_vol->current_dir[i].stat & 1) && context_id == p_vol->current_dir[i].context_id) {
            *p_current_dir = p_vol->current_dir[i].directory;
            break;
        }
    }
    if (i == 1) {
        if (pfvol_context_active(context_id)) {
            for (i = 1; i < 1; i++) {
                if (!(p_vol->current_dir[i].stat & 1)) {
                    p_vol->current_dir[i].stat |= 1;
                    p_vol->current_dir[i].context_id = context_id;
                    *p_current_dir = p_vol->current_dir[i].directory;
                    break;
                }
            }
        } else *p_current_dir = p_vol->current_dir[0].directory;
    }
    return 0;
}

s32 fn_803C1054(PF_VOLUME* p_vol, PF_DIR_ENT* p_current_dir) {
    s32 context_id;
    u32 i;
    if (p_vol == NULL) return 10;
    if (!(p_vol->flags & 2)) return 9;
    VFiPFSYS_GetCurrentContextID(&context_id);
    for (i = 1; i < 1; i++) {
        if ((p_vol->current_dir[i].stat & 1) && context_id == p_vol->current_dir[i].context_id) {
            p_vol->current_dir[i].directory = *p_current_dir;
            break;
        }
    }
    if (i == 1 && pfvol_context_active(context_id)) {
        for (i = 1; i < 1; i++) {
            if (!(p_vol->current_dir[i].stat & 1)) {
                p_vol->current_dir[i].stat |= 1;
                p_vol->current_dir[i].context_id = context_id;
                p_vol->current_dir[i].directory = *p_current_dir;
                break;
            }
        }
    }
    p_vol->current_dir[0].directory = *p_current_dir;
    return 0;
}

s32 fn_803C093C(PF_VOLUME* p_vol, const u8* param) {
    s32 err;
    u32 mounted = 0;
    u32 cache_mode = 0;
    u16 fsi_flag = 0;
    u32 num_free;

    if (p_vol == NULL) return 10;
    if (VFiPFDRV_IsWProtected(p_vol)) return 11;
    err = VFiPFDRV_format(p_vol, param);
    if (err != 0) return err;
    if (p_vol->flags & 2) {
        cache_mode = p_vol->cache.mode;
        fsi_flag = p_vol->fsi_flag;
        mounted = 1;
        VFiPFCACHE_FreeAllCaches(p_vol);
        err = VFiPFVOL_p_unmount(p_vol, 0);
        if (err != 0) return err;
    }
    err = pfvol_mount_if_needed(p_vol);
    if (err != 0) return err;
    if (mounted == 1) {
        p_vol->cache.mode = cache_mode;
        p_vol->fsi_flag = fsi_flag;
    }
    if (p_vol->flags & 0x20) {
        if (p_vol->bpb.fat_type == FAT_32 && (p_vol->fsi_flag & 2)) {
            p_vol->fsi_flag |= 4;
            fn_803B80F0(p_vol);
        } else {
            p_vol->fsi_flag &= ~4;
            if (p_vol->bpb.fat_type != FAT_32) p_vol->fsi_flag &= ~3;
            err = VFiPFFAT_CountFreeClusters(p_vol, &num_free);
            if (err != 0) return err;
        }
        return 0;
    }
    err = VFiPFFAT_InitFATRegion(p_vol);
    if (err != 0) return err;
    err = VFiPFENT_MakeRootDir(p_vol);
    if (err != 0) return err;
    if (p_vol->bpb.fat_type != FAT_32) p_vol->fsi_flag &= ~3;
    if (p_vol->bpb.fat_type == FAT_32 && (p_vol->fsi_flag & 2)) {
        err = fn_803B80F0(p_vol);
        if (err != 0) return err;
    }
    return 0;
}


s32 VFiPFENT_AdjustSFN(PF_DIR_ENT* p_ent, s8* p_short_name) {
    u32 tail;
    s32 err;
    u32 index = 1;
    while (p_short_name[index] != '~' && p_short_name[index] && index < 7) index++;
    if (index < 7 && p_short_name[index] == '~') {
        index++;
        while (p_short_name[index] >= '0' && p_short_name[index] <= '9') index++;
        if (p_short_name[index] == '.' || p_short_name[index] == 0) {
            err = VFiPFENT_findEmptyTailSFN(p_ent, p_short_name, &tail);
            if (err) return err;
            if (tail != 1) VFiPFPATH_parseShortNameNumeric(p_short_name, tail);
        }
    }
    return 0;
}

void VFiPFCACHE_FreeAllCaches(PF_VOLUME* p_vol) {
    PF_CACHE_PAGE* p_head;
    PF_CACHE_PAGE* p_page;
    while ((p_page = p_vol->cache.p_current_fat)->stat & 1) {
        if (p_page != NULL) {
    p_page->stat &= 0xFFFC;
    p_page->p_mod_sbuf = NULL;
    p_page->p_mod_ebuf = NULL;
    p_page->sector = 0xFFFFFFFF;
    p_page->signature = NULL;
    p_head = p_vol->cache.p_current_fat;
    if (p_page == p_head) {
        p_vol->cache.p_current_fat = p_page->p_next;
    } else if (p_page != p_head->p_prev) {
        p_page->p_prev->p_next = p_page->p_next;
        p_page->p_next->p_prev = p_page->p_prev;
        p_page->p_next = p_vol->cache.p_current_fat;
        p_page->p_prev = (p_vol->cache.p_current_fat)->p_prev;
        p_page->p_next->p_prev = p_page;
        p_page->p_prev->p_next = p_page;
    }
        }
    }
    while ((p_page = p_vol->cache.p_current_data)->stat & 1) {
        if (p_page != NULL) {
    p_page->stat &= 0xFFFC;
    p_page->p_mod_sbuf = NULL;
    p_page->p_mod_ebuf = NULL;
    p_page->sector = 0xFFFFFFFF;
    p_page->signature = NULL;
    p_head = p_vol->cache.p_current_data;
    if (p_page == p_head) {
        p_vol->cache.p_current_data = p_page->p_next;
    } else if (p_page != p_head->p_prev) {
        p_page->p_prev->p_next = p_page->p_next;
        p_page->p_next->p_prev = p_page->p_prev;
        p_page->p_next = p_vol->cache.p_current_data;
        p_page->p_prev = (p_vol->cache.p_current_data)->p_prev;
        p_page->p_next->p_prev = p_page;
        p_page->p_prev->p_next = p_page;
    }
        }
    }
}

s32 VFiPFFAT16_ReadFATEntry(PF_VOLUME* p_vol, u32 cluster, u32* p_value) {
    u32 offset;
    u32 sector;
    u16 pos;
    u16 buf;
    u16 flags;
    s32 err;
    u32 fat_index;
    int action;

    if (p_vol == NULL) { *p_value = -1; return 10; }
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) {
        *p_value = -1;
        return 14;
    }
    offset = cluster * 2;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    fat_index = 1;
    flags = p_vol->bpb.ext_flags;

    if (flags & 0x80) {
        fat_index = flags & 7;
    }
    do {
        err = VFiPFSEC_ReadFAT(p_vol, (u8*)&buf, sector, pos, 2);
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
            if (action == 0) {
                continue;
            }
            if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                fat_index++;
                sector += p_vol->bpb.sectors_per_FAT;
                continue;
            }
        }
        if (err != 0) {
            *p_value = -1;
            return err;
        }
    } while (err != 0);
    *p_value = ((buf >> 8) & 0xFF) | ((buf << 8) & 0xFF00);
    return 0;
}

s32 VFiPFFAT32_ReadFATEntry(PF_VOLUME* p_vol, u32 cluster, u32* p_value) {
    u32 offset;
    u32 sector;
    u16 pos;
    u32 buf;
    s32 err;
    u32 fat_index;
    int action;

    if (p_vol == NULL) { *p_value = -1; return 10; }
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) {
        *p_value = -1;
        return 14;
    }
    offset = cluster * 4;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    fat_index = 1;

    if (p_vol->bpb.ext_flags & 0x80) {
        fat_index = p_vol->bpb.ext_flags & 7;
    }
    do {
        err = VFiPFSEC_ReadFAT(p_vol, (u8*)&buf, sector, pos, 4);
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
            if (action == 0) {
                continue;
            }
            if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                fat_index++;
                sector += p_vol->bpb.sectors_per_FAT;
                continue;
            }
        }
        if (err != 0) {
            *p_value = -1;
            return err;
        }
    } while (err != 0);
    *p_value = ((buf >> 24) | ((buf >> 8) & 0xFF00) | ((buf & 0xFF00) << 8) | (buf << 24)) & 0x0FFFFFFF;
    return 0;
}


s32 VFiPFFAT16_ReadFATEntryPage(PF_VOLUME* p_vol, u32 cluster, u32* p_value, PF_CACHE_PAGE** pp_page) {
    s32 err = 0;
    u32 offset;
    u32 sector;
    u32 fat_index;
    s32 action;
    u16 buf;
    if (p_vol == NULL) return 10;
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) return 14;
    offset = cluster * 2;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    fat_index = 1;
    if (p_vol->bpb.ext_flags & 0x80) fat_index = p_vol->bpb.ext_flags & 7;
    if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
        if ((*pp_page)->option == 1) {
            err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
            if (err) return err;
        }
        do {
            err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
            if (err == 0x1000 && p_vol->p_callback != NULL) {
                action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
                if (action == 0) continue;
                if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                    fat_index++;
                    sector += p_vol->bpb.sectors_per_FAT;
                    continue;
                }
            }
            if (err) return err;
        } while (err);
    } else if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
        (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
    }
    offset &= p_vol->bpb.bytes_per_sector - 1;
    buf = *(u16*)((*pp_page)->p_buf + offset);
    *p_value = ((buf >> 8) & 0xFF) | ((buf << 8) & 0xFF00);
    return err;
}

s32 VFiPFFAT32_ReadFATEntryPage(PF_VOLUME* p_vol, u32 cluster, u32* p_value, PF_CACHE_PAGE** pp_page) {
    s32 err = 0;
    u32 offset;
    u32 sector;
    u32 fat_index;
    s32 action;
    u32 buf;
    if (p_vol == NULL) return 10;
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) return 14;
    offset = cluster * 4;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    fat_index = 1;
    if (p_vol->bpb.ext_flags & 0x80) fat_index = p_vol->bpb.ext_flags & 7;
    if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
        if ((*pp_page)->option == 1) {
            err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
            if (err) return err;
        }
        do {
            err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
            if (err == 0x1000 && p_vol->p_callback != NULL) {
                action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
                if (action == 0) continue;
                if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                    fat_index++;
                    sector += p_vol->bpb.sectors_per_FAT;
                    continue;
                }
            }
            if (err) return err;
        } while (err);
    } else if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
        (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
    }
    offset &= p_vol->bpb.bytes_per_sector - 1;
    buf = *(u32*)((*pp_page)->p_buf + offset);
    *p_value = ((buf >> 24) | ((buf >> 8) & 0xFF00) | ((buf & 0xFF00) << 8) | (buf << 24)) & 0x0FFFFFFF;
    return err;
}

s32 VFiPFFAT32_WriteFATEntryPage(PF_VOLUME* p_vol, u32 cluster, u32 value, PF_CACHE_PAGE** pp_page) {
    u32 offset;
    s32 err = 0;
    u32 sector;
    u32 pos;
    u32 fat_index;
    s32 action;
    u32 buf;
    if (p_vol == NULL) return 10;
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) return 14;
    offset = cluster * 4;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = (u16)(offset & (p_vol->bpb.bytes_per_sector - 1));
    if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
        err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
        if (err) return err;
        fat_index = 1;
        if (p_vol->bpb.ext_flags & 0x80) fat_index = p_vol->bpb.ext_flags & 7;
        do {
            err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
            if (err == 0x1000 && p_vol->p_callback != NULL) {
                action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
                if (action == 0) continue;
                if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                    fat_index++;
                    sector += p_vol->bpb.sectors_per_FAT;
                    continue;
                }
            }
            if (err) return err;
        } while (err);
    } else if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
        (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
    }
    buf = *(u32*)((*pp_page)->p_buf + pos);
    buf = ((buf << 24) | ((buf << 8) & 0xFF0000)) | ((buf >> 24) | ((buf >> 8) & 0xFF00));
    buf = (value & 0x0FFFFFFF) | (buf & 0xF0000000);
    *(u32*)((*pp_page)->p_buf + pos) = ((buf << 24) | ((buf << 8) & 0xFF0000)) | ((buf >> 24) | ((buf >> 8) & 0xFF00));
    VFiPFCACHE_UpdateModifiedSector(*pp_page);
    return err;
}

static inline u32 pfhash_name_length(const s8* name) {
    u32 length = 0;
    while (*name) { name++; length++; }
    return length;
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

s32 VFiPFENT_RemoveEntry(PF_DIR_ENT* p_ent, PF_ENT_ITER* p_iter) {
    u8 deleted[1] = { 0xE5 };
    u32 written;
    s32 err;
    u32 i;
    PF_VOLUME* p_vol;
    p_vol = p_ent->p_vol;
    if (p_vol == NULL) return 10;
    if (p_ent == NULL) return 10;
    if (p_iter == NULL) return 10;
    if (p_ent->num_entry_LFNs && !(p_ent->small_letter_flag & 0x18)) {
        for (i = 1; i <= p_ent->num_entry_LFNs; i++) {
            err = VFiPFENT_ITER_Retreat(p_iter, 0);
            if (err) return err;
            err = VFiPFSEC_WriteData(p_vol, deleted, p_iter->sector, p_iter->offset, 1, &written, 0);
            if (err) return err;
            if (written != 1) return 17;
        }
    }
    err = VFiPFSEC_WriteData(p_vol, deleted, p_ent->entry_sector, p_ent->entry_offset, 1, &written, 0);
    if (err) return err;
    if (written != 1) return 17;
    err = VFiPFCACHE_FlushDataCacheSpecific(p_vol, NULL);
    if (err) return err;
    return 0;
}

static inline s32 pfvol_init_root_dir(PF_VOLUME* p_vol) {
    s32 context_id;
    s32 err;
    u32 i;
    if (!(p_vol->flags & 2)) return 9;
    VFiPFSYS_GetCurrentContextID(&context_id);
    p_vol->current_dir[0].stat |= 1;
    if (pfvol_context_active(context_id)) {
        // HYPOTHESIS: the optional per-context directory slot follows slot zero.
        p_vol->current_dir[1].stat |= 1;
        p_vol->current_dir[1].context_id = context_id;
    }
    for (i = 0; i < 1; i++) {
        err = VFiPFENT_GetRootDir(p_vol, &p_vol->current_dir[i].directory);
        if (err != 0) {
            return err;
        }
    }
    return 0;
}

s32 VFiPFVOL_DoMountVolume(PF_VOLUME* p_vol) {
    s32 err;
    err = VFiPFDRV_mount(p_vol);
    if (err) return err;
    if (!p_vol->bpb.bytes_per_sector || (p_vol->bpb.bytes_per_sector & 511)) return 15;
    err = VFiPFCACHE_InitCaches(p_vol);
    if (err) return err;
    p_vol->flags |= 2;
    err = pfvol_init_root_dir(p_vol);
    if (!err && (p_vol->flags & 0x10)) {
        err = VFiPFDRV_format(p_vol, p_vol->format_param);
        if (!err && !(p_vol->flags & 0x20)) {
            err = VFiPFFAT_InitFATRegion(p_vol);
            if (!err) err = VFiPFENT_MakeRootDir(p_vol);
        }
    }
    if (err) p_vol->flags &= ~2;
    return err;
}

#pragma push
#pragma opt_propagation off
s32 fn_803B1E20(PF_STR* p_path) {
    PF_FILE* p_file;
    s32 err;
    PF_VOLUME* p_vol;
    const s8* root;
    if (p_path == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    // MATCH-ONLY: the NULL is set in the argument list; the value stays in one register up to the signature store.
    if (VFiPFSTR_StrNCmp(p_path, lbl_8059FE30, 1, (s32)(p_file = NULL), 1) == 0) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = VFiPFPATH_GetVolumeFromPath(p_path);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 9;
        return 9;
    }
    err = VFiPFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->cache.signature = p_file;
    err = fn_803B0920(p_vol, p_path, 0, 0);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
    } else {
        err = VFiPFCACHE_FlushFATCache(p_vol);
        if (err != 0) {
            lbl_8053B248.last_error = err;
            p_vol->last_error = err;
        } else {
            err = VFiPFCACHE_FlushDataCacheSpecific(p_vol, NULL);
            if (err != 0) {
                lbl_8053B248.last_error = err;
                p_vol->last_error = err;
            }
        }
    }
    p_vol->cache.signature = NULL;
    return err;
}
#pragma pop

void VFiPFPATH_getLongNameformShortName(s8* short_name, s8* long_name, u8 flag) {
    s32 i;
    s32 end;
    for (i = 0; i < 8; i++) {
        if (!short_name[i] || short_name[i] == '.') break;
        if ((flag & 8) && short_name[i] >= 'A' && short_name[i] <= 'Z')
            long_name[i] = short_name[i] + 32;
        else long_name[i] = short_name[i];
    }
    if (short_name[i] == '.') long_name[i++] = '.';
    end = i + 3;
    for (; i < end; i++) {
        if (!short_name[i]) break;
        if ((flag & 16) && short_name[i] >= 'A' && short_name[i] <= 'Z')
            long_name[i] = short_name[i] + 32;
        else long_name[i] = short_name[i];
    }
    long_name[i] = 0;
}

s32 VFiPFENT_updateEntry(PF_DIR_ENT* p_ent, u32 is_archive) {
    u8 buf[32];
    u32 written;
    PF_VOLUME* p_vol;
    s32 err;
    if (p_ent == NULL) return 10;
    p_vol = p_ent->p_vol;
    if (p_vol == NULL) return 10;
    if (p_ent->entry_sector < p_vol->bpb.first_data_sector - p_vol->bpb.num_root_dir_sectors) return 28;
    if (p_ent->entry_sector >= p_vol->bpb.total_sectors) return 16;
    if (p_ent->start_cluster == 1) return 14;
    if (is_archive == 1) p_ent->attr |= 32;
    VFiPFPATH_putShortName(buf, p_ent->short_name, p_ent->attr);
    if (buf[0] == 0xE5) buf[0] = 5;
    pfent_store_numeric(buf, p_ent);
    err = VFiPFSEC_WriteData(p_vol, buf, p_ent->entry_sector, p_ent->entry_offset, 32, &written, 0);
    if (err) return err;
    return written != 32 ? 17 : 0;
}

s32 VFiPFFAT16_WriteFATEntryPage(PF_VOLUME* p_vol, u32 cluster, u32 value, PF_CACHE_PAGE** pp_page) {
    s32 err = 0;
    u32 sector;
    u32 pos;
    u32 fat_index;
    s32 action;
    u32 offset;
    if (p_vol == NULL) return 10;
    if (!(cluster >= 2 && cluster < p_vol->bpb.num_clusters + 2) && cluster != 0 && cluster != 1) return 14;
    offset = cluster * 2;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (cluster * 2 >> p_vol->bpb.log2_bytes_per_sector));
    pos = (u16)(offset & (p_vol->bpb.bytes_per_sector - 1));
    if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
        err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
        if (err) return err;
        fat_index = 1;
        if (p_vol->bpb.ext_flags & 0x80) fat_index = p_vol->bpb.ext_flags & 7;
        do {
            err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
            if (err == 0x1000 && p_vol->p_callback != NULL) {
                action = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
                if (action == 0) continue;
                if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                    fat_index++;
                    sector += p_vol->bpb.sectors_per_FAT;
                    continue;
                }
            }
            if (err) return err;
        } while (err);
    } else if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
        (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
    }
    (*pp_page)->p_buf[pos] = value;
    (*pp_page)->p_buf[pos + 1] = value >> 8;
    VFiPFCACHE_UpdateModifiedSector(*pp_page);
    return err;
}

static inline void VFiPFFILE_Cursor_Recalc(struct PF_FILE* p_file) {
    PF_VOLUME* p_vol;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
    p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
}

static inline void pffile_move_cursor(struct PF_FILE* p_file, u32 pos) {
    struct PF_VOLUME* p_vol;
    u32 pre_sec_off;
    u32 post_sec_off;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    pre_sec_off = (p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector) + ((p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    post_sec_off = (pos >> p_vol->bpb.log2_bytes_per_sector) + ((pos & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    if (pre_sec_off != post_sec_off) {
        p_file->cursor.sector = -1;
    }

    p_file->cursor.position = pos;
    VFiPFFILE_Cursor_Recalc(p_file);
}

void VFiPFFILE_Cursor_MoveToClusterEnd(PF_FILE* p_file, u32 size) {
    PF_VOLUME* p_vol;
    u32 num_alloc_clusters;
    p_vol = p_file == NULL ? NULL : p_file->p_sfd->dir_entry.p_vol;
    VFiPFFAT_CountAllocatedClusters(&p_file->p_sfd->ffd, size, &num_alloc_clusters);
    if (num_alloc_clusters > (0xFFFFFFFF >> (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster)))
        pffile_move_cursor(p_file, 0xFFFFFFFF);
    else pffile_move_cursor(p_file, num_alloc_clusters << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster));
}


// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
s32 VFiPFPATH_getShortName(s8* short_name, const u8* pDirEntry, u8 attr) {
    s32 i;
    s32 nLen;

    i = 0;
    nLen = -1;
    for (i = 0; i < 8; i++) {
        short_name[i] = pDirEntry[i];
        if ((s32)short_name[i] != ' ') {
            nLen = i;
        }
    }

    short_name += (nLen += 1);
    if (nLen == 0) {
        return 10;
    }

    nLen = 7;
    for (i = 8; i < 11; i++) {
        if (pDirEntry[i] != ' ') {
            nLen = i;
        }
    }

    if (nLen > 7) {
        if ((attr & 8) == 0) {
            *short_name++ = '.';
        }
        for (i = 8; i <= nLen; i++) {
            *short_name++ = pDirEntry[i];
        }
    }
    *short_name = '\0';
    return 0;
}


s32 VFiPFCACHE_DoAllocatePage(PF_VOLUME* p_vol, PF_CACHE_PAGE** pp_head, u32 sector, PF_CACHE_PAGE** pp_page, u32* p_is_hit) {
    s32 err;
    u32 is_modified = 0;
    PF_CACHE_PAGE* p_page;
    PF_CACHE_PAGE* p_head;
    *pp_page = VFiPFCACHE_SearchForPage(p_vol, *pp_head, sector);
    if (*pp_page) *p_is_hit = 1;
    else {
        *p_is_hit = 0;
        if (!VFiPFCACHE_SearchForFreePage(*pp_head, pp_page)) {
            if (*pp_page == NULL) {
                *pp_page = NULL;
                return 30;
            }
            p_page = *pp_page;
            if (p_page != NULL && (p_page->stat & 2) && p_page->sector != 0xFFFFFFFF) is_modified = 1;
            err = VFiPFCACHE_FlushPageIfNeeded(p_vol, p_page);
            if (err) { *pp_page = NULL; return err; }
            (*pp_page)->p_mod_sbuf = NULL;
            (*pp_page)->p_mod_ebuf = NULL;
            if (is_modified && dCommon_FlushFromVol(p_vol, 1)) return 17;
        }
        if (sector != 0xFFFFFFFF) {
            if ((*pp_page)->stat & 4) {
                (*pp_page)->sector = sector - sector % (*pp_page)->size;
                (*pp_page)->p_buf = (*pp_page)->buffer + ((sector % (*pp_page)->size) << p_vol->bpb.log2_bytes_per_sector);
            } else {
                if (p_vol->bpb.fat_type == 2 &&
                    (sector < p_vol->bpb.first_data_sector || sector >= p_vol->bpb.total_sectors) &&
                    sector == p_vol->bpb.fs_info_sector) (*pp_page)->size = 1;
                (*pp_page)->sector = sector - sector % (*pp_page)->size;
                (*pp_page)->p_buf = (*pp_page)->buffer + ((sector % (*pp_page)->size) << p_vol->bpb.log2_bytes_per_sector);
            }
        } else {
            (*pp_page)->sector = sector;
            (*pp_page)->p_buf = (*pp_page)->buffer;
        }
        (*pp_page)->stat |= 1;
    }
    p_page = *pp_page;
    p_head = *pp_head;
    if (p_page != p_head) {
        if (p_page == p_head->p_prev) *pp_head = p_page;
        else {
            p_page->p_prev->p_next = p_page->p_next;
            p_page->p_next->p_prev = p_page->p_prev;
            p_head = *pp_head;
            p_page->p_next = p_head;
            p_page->p_prev = (*pp_head)->p_prev;
            p_head->p_prev = p_page;
            p_page->p_prev->p_next = p_page;
            *pp_head = p_page;
        }
    }
    return 0;
}

s32 VFiPFFAT12_WriteFATEntry(struct PF_VOLUME* p_vol, u16 cluster, u16 value) {
    s32 err;
    u16 fat_offset;
    u16 fat_sector;
    u16 offset_in_sector;
    u16 fat_sector2;
    u16 offset_in_sector2;
    u16 word;
    u8 buf[2];

    if (!p_vol) {
        return 10;
    }
    if (!((cluster >= 2) && (cluster < p_vol->bpb.num_clusters + 2)) && (cluster != 0) && (cluster != 1)) {
        return 14;
    }

    fat_offset = (u16)(cluster + (cluster >> 1));
    fat_sector = (u16)(p_vol->bpb.active_FAT_sector + (fat_offset >> p_vol->bpb.log2_bytes_per_sector));
    offset_in_sector = (u16)(fat_offset & (p_vol->bpb.bytes_per_sector - 1));

    if ((cluster & 1) != 0) {
        err = VFiPFSEC_ReadFAT(p_vol, buf, fat_sector, offset_in_sector, 1);
        if (err != 0) {
            return err;
        }
        word = (u16)((value << 4) + (buf[0] & 0xF));
    } else {
        fat_sector2 = (u16)(p_vol->bpb.active_FAT_sector + ((fat_offset + 1) >> p_vol->bpb.log2_bytes_per_sector));
        offset_in_sector2 = (u16)((fat_offset + 1) & (p_vol->bpb.bytes_per_sector - 1));

        err = VFiPFSEC_ReadFAT(p_vol, buf, fat_sector2, offset_in_sector2, 1);
        if (err != 0) {
            return err;
        }
        word = (u16)(((buf[0] << 8) & 0xF000) + (value & 0xFFF));
    }

    *(u16*)buf = (((word) >> 8) & 0xFF) | (((word) << 8) & 0xFF00);

    if (offset_in_sector < p_vol->bpb.bytes_per_sector - 1) {
        err = VFiPFSEC_WriteFAT(p_vol, buf, fat_sector, offset_in_sector, 2);
    } else {
        err = VFiPFSEC_WriteFAT(p_vol, buf, fat_sector, offset_in_sector, 1);
        if (err == 0) {
            err = VFiPFSEC_WriteFAT(p_vol, &buf[1], fat_sector + 1, 0, 1);
        }
    }

    return err;
}

struct PF_SFD* VFiPFFILE_GetSFD(struct PF_VOLUME* p_vol, struct PF_DIR_ENT* p_ent) {
    u32 i;
    u32 sfd_num;
    struct PF_SFD* p_first_free_SFD;

    sfd_num = 0;
    p_first_free_SFD = NULL;
    for (i = 0; i < 5; ++i) {
        if ((p_vol->sfds[i].stat & 1) == 0 || (p_vol->sfds[i].stat & 1) != 0 && ((p_vol->sfds[i].stat == 0) & 2) != 0) {
            if (!p_first_free_SFD) {
                p_first_free_SFD = &p_vol->sfds[i];
                sfd_num = i;
            }
        } else {
            if (p_ent->p_vol == p_vol->sfds[i].dir_entry.p_vol && p_ent->entry_sector == p_vol->sfds[i].dir_entry.entry_sector && p_ent->entry_offset == p_vol->sfds[i].dir_entry.entry_offset) {
                ++p_vol->sfds[i].num_handlers;
                return &p_vol->sfds[i];
            }
        }
    }
    if (!p_first_free_SFD) {
        return NULL;
    }

    p_first_free_SFD->stat = 3;
    p_first_free_SFD->num_handlers = 1;
    p_first_free_SFD->dir_entry = *p_ent;
    p_first_free_SFD->lock.mode = 0;
    p_first_free_SFD->lock.count = 0;
    p_first_free_SFD->lock.wcount = 0;
    p_first_free_SFD->lock.owner = NULL;
    p_first_free_SFD->lock.resource = 0;
    VFiPFFAT_InitFFD(&p_first_free_SFD->ffd, NULL, p_ent->p_vol, &p_first_free_SFD->dir_entry.start_cluster);

    if ((p_vol->cluster_link.flag & 1) != 0) {
        p_first_free_SFD->ffd.cluster_link.buffer = &p_vol->cluster_link.buffer[sfd_num * p_vol->cluster_link.link_max];
        VFipf_memset(p_first_free_SFD->ffd.cluster_link.buffer, 0, 4 * p_vol->cluster_link.link_max);
        p_first_free_SFD->ffd.cluster_link.max_count = p_vol->cluster_link.link_max;
        p_first_free_SFD->ffd.cluster_link.interval = p_vol->cluster_link.interval;
        p_first_free_SFD->ffd.cluster_link.interval_offset = 0;
        p_first_free_SFD->ffd.cluster_link.position = 0;
        p_first_free_SFD->ffd.cluster_link.save_index = 0;
        if (p_ent->file_size) {
            if (p_first_free_SFD->ffd.cluster_link.max_count) {
                *p_first_free_SFD->ffd.cluster_link.buffer = p_ent->start_cluster;
                ++p_first_free_SFD->ffd.cluster_link.position;
            }
        }
    }

    return p_first_free_SFD;
}

s32 VFiPFFILE_Cursor_ReadBodySectors(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 num_sector;
    u32 max_readable_size;  // Present in DWARF but unused here.
    u32 success_size;

    *p_size_read = 0;
    num_sector = 0;

    err = VFiPFFAT_GetContinuousSector(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, size, &p_file->cursor.sector, &num_sector);
    if (err) {
        return err;
    }

    if (p_file->cursor.sector == -1) {
        {
            PF_VOLUME* p_set_vol;
            u32 pre_sec_off;
            u32 post_sec_off;
            u32 pos = p_file->p_sfd->dir_entry.file_size;

            if (p_file == 0) {
                p_set_vol = 0;
            } else {
                p_set_vol = p_file->p_sfd->dir_entry.p_vol;
            }
            pre_sec_off = (p_file->cursor.position >> p_set_vol->bpb.log2_bytes_per_sector) + ((p_file->cursor.position & (p_set_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
            post_sec_off = (pos >> p_set_vol->bpb.log2_bytes_per_sector) + ((pos & (p_set_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
            if (pre_sec_off != post_sec_off) {
                p_file->cursor.sector = -1;
            }
            p_file->cursor.position = pos;
            {
                PF_VOLUME* p_recalc_vol;
                if (p_file == 0) {
                    p_recalc_vol = 0;
                } else {
                    p_recalc_vol = p_file->p_sfd->dir_entry.p_vol;
                }
                p_file->cursor.file_sector_index = p_file->cursor.position >> p_recalc_vol->bpb.log2_bytes_per_sector;
                p_file->cursor.offset_in_sector = p_file->cursor.position & (p_recalc_vol->bpb.bytes_per_sector - 1);
            }
        }
        return 28;
    }

    if (size > (num_sector << p_vol->bpb.log2_bytes_per_sector)) {
        size = num_sector << p_vol->bpb.log2_bytes_per_sector;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        size = size - (size & (p_vol->bpb.bytes_per_sector - 1));
        if (size < p_vol->bpb.bytes_per_sector) {
            return 0;
        }
    }

    err = VFiPFSEC_ReadData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    VFiPFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    return 0;
}

s32 VFiPFFAT12_ReadFATEntry(struct PF_VOLUME* p_vol, u16 cluster, u32* p_value) {
    s32 err;
    u16 fat_offset;
    u16 fat_sector;
    u16 offset_in_sector;
    u16 word;
    u8 buf[2];
    u32 current_fat;
    s32 result;

    if (!p_vol) {
        *p_value = -1;
        return 10;
    }
    if (!((cluster >= 2) && (cluster < p_vol->bpb.num_clusters + 2)) && (cluster != 0) && (cluster != 1)) {
        *p_value = -1;
        return 14;
    }

    fat_offset = (u16)(cluster + (cluster >> 1));
    fat_sector = (u16)(p_vol->bpb.active_FAT_sector + (fat_offset >> p_vol->bpb.log2_bytes_per_sector));
    offset_in_sector = (u16)(fat_offset & (p_vol->bpb.bytes_per_sector - 1));

    if ((p_vol->bpb.ext_flags & 0x80) == 0) {
        current_fat = 1;
    } else {
        current_fat = (u32)(p_vol->bpb.ext_flags & 7);
    }

    do {
        if (offset_in_sector < p_vol->bpb.bytes_per_sector - 1) {
            err = VFiPFSEC_ReadFAT(p_vol, buf, fat_sector, offset_in_sector, 2);
        } else {
            err = VFiPFSEC_ReadFAT(p_vol, buf, fat_sector, offset_in_sector, 1);
            if (err == 0) {
                err = VFiPFSEC_ReadFAT(p_vol, &buf[1], fat_sector + 1, 0, 1);
            }
        }

        if (err == 0x1000 && p_vol->p_callback != 0) {
            result = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);

            if (result == 0) {
                continue;
            }

            if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && current_fat < (u32)p_vol->bpb.num_active_FATs) {
                current_fat++;
                fat_sector += (u16)p_vol->bpb.sectors_per_FAT;
                continue;
            }
        }

        if (err != 0) {
            *p_value = -1;
            return err;
        }
    } while (err != 0);

    word = *(u16*)buf;
    word = (((word) >> 8) & 0xFF) | (((word) << 8) & 0xFF00);
    if ((cluster & 1) != 0) {
        *p_value = word >> 4;
    } else {
        *p_value = word & 0xFFF;
    }

    return 0;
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

int dHash_SetArg(const s8* i_Name, u8 i_Arg) {
    if (_MakeWStr(i_Name) != 0) {
        return dhash_set_w((const u16*)lbl_80563350, i_Arg);
    }
    return 0;
}

extern const u16 lbl_804169F0[45][189];
s32 fn_803BD16C(struct PF_STR* p_path, struct PF_STR* p_dir_path, struct PF_STR* p_filename, u32 wildcard) {
    s8* p;
    s8* p_tail_prev;
    u32 code_mode;
    struct PF_STR token;
    struct PF_STR token_prev;
    s32 err;

    if (p_dir_path == NULL) {
        return 10;
    }

    code_mode = VFiPFSTR_GetCodeMode(p_path);
    fn_803A9A70(p_dir_path, code_mode);
    fn_803A9A70(p_filename, code_mode);

    p_dir_path->p_head = NULL;
    if (p_filename != NULL) {
        p_filename->p_head = NULL;
    }

    if (VFiPFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1) == 0) {
        VFiPFSTR_MoveStrPos(p_path, 2);
    }

    p = (s8*)p_path->p_head;
    token.p_head = p;
    token.p_tail = p;
    token.code_mode = code_mode;
    err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);

    switch (err) { case 0: break; default: return err; }

    if (token.p_head == NULL || (u16)VFiPFSTR_StrLen(&token) == 0) {
        return 2;
    }

    if (p_path->p_tail < token.p_tail) {
        return 2;
    }

    token_prev = token;

    while (1) {
        if (VFiPFSTR_StrNCmp(&token, (const s8*)"", 2, 0, 1) == 0) {
            p = (s8*)token_prev.p_tail;
            break;
        }

        err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);
        switch (err) { case 0: break; default: return err; }

        if ((u16)VFiPFSTR_StrLen(&token) == 0) {
            return 2;
        }

        if (p_path->p_tail < token.p_tail) {
            break;
        }

        if (token.p_head == NULL) {
            break;
        }

        p_tail_prev = (s8*)token_prev.p_tail;
        p = p_tail_prev;
        token_prev = token;
    }

    p_dir_path->p_head = p_path->p_head;
    p_dir_path->p_tail = p;
    if (p_filename != NULL) {
        *p_filename = token_prev;
    }

    return 0;
}



s32 VFiPFFAT_WriteClusterPage(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32 next_cluster, u32 use_clstlnk, PF_CACHE_PAGE** p_page) {
    u32 index;
    u32 interval;
    u32 found_cluster;
    u32* buffer;
    s32 err;

    switch (p_ffd->p_vol->bpb.fat_type) {
    case FAT_12:
        if (next_cluster > 0xFFF) err = 16;
        else err = VFiPFFAT12_WriteFATEntryPage(p_ffd->p_vol, (u16)cluster, (u16)next_cluster, p_page);
        break;
    case FAT_16:
        if (next_cluster > 0xFFFF) err = 16;
        else err = VFiPFFAT16_WriteFATEntryPage(p_ffd->p_vol, cluster, next_cluster, p_page);
        break;
    case FAT_32:
        if (next_cluster > 0xFFFFFFF) err = 16;
        else err = VFiPFFAT32_WriteFATEntryPage(p_ffd->p_vol, cluster, next_cluster, p_page);
        break;
    default:
        err = 15;
        break;
    }
    switch (err) { case 0: break; default: return err; }
    buffer = p_ffd->cluster_link.buffer;
    if (buffer != NULL && use_clstlnk == 1) {
        if (next_cluster == 0) {
            interval = p_ffd->cluster_link.interval + 1;
            index = chain_index / interval;
            if (p_ffd->cluster_link.max_count >= index) {
                if (chain_index % interval == 0) buffer[index] = 0;
                if (p_ffd->cluster_link.save_index >= chain_index) {
                    p_ffd->cluster_link.save_index = chain_index - 1;
                    p_ffd->cluster_link.position = (chain_index - 1) / (p_ffd->cluster_link.interval + 1);
                    p_ffd->cluster_link.interval_offset = (chain_index - 1) % (p_ffd->cluster_link.interval + 1);
                }
            }
        } else if (cluster != lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2) {
            err = VFiPFFAT_FindClusterLinkPage(p_ffd, chain_index, &found_cluster, &use_clstlnk, *p_page);
            switch (err) { case 0: break; default: return err; }
            if (!use_clstlnk && p_ffd->cluster_link.max_count > p_ffd->cluster_link.position && p_ffd->cluster_link.max_count != 0) {
                if (chain_index == p_ffd->cluster_link.position * (p_ffd->cluster_link.interval + 1)) {
                    p_ffd->cluster_link.interval_offset = 0;
                    p_ffd->cluster_link.buffer[p_ffd->cluster_link.position] = cluster;
                    p_ffd->cluster_link.position++;
                } else {
                    p_ffd->cluster_link.interval_offset++;
                }
                p_ffd->cluster_link.save_index = chain_index;
            }
        }
    }
    return 0;
}

s32 VFiPFFILE_finfo(struct PF_FILE* p_file, struct PF_INFO* p_info) {
    struct PF_VOLUME* p_vol;
    struct PF_CURSOR save_cursor;
    struct PF_FAT_HINT save_hint;
    s32 err;

    if ((u32)&lbl_8053B248 > (u32)p_file || (u32)&lbl_8053B248 + 0x27FB8 < (u32)p_file) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 38;
        return 38;
    }

    err = VFiPFVOL_CheckForRead(p_vol);
    if (err) {
        lbl_8053B248.last_error = err;
        p_file->p_sfd->ffd.p_vol->last_error = err;
        p_file->last_error = err;
        return err;
    }

    if (!p_file || !p_file->p_sfd || (p_file->stat & 1) == 0 || (p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }

    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }

    if (p_info == NULL) {
        lbl_8053B248.last_error = 10;
        p_file->p_sfd->ffd.p_vol->last_error = 10;
        p_file->last_error = 10;
        return 10;
    }

    p_vol->cache.signature = p_file;
    save_cursor = p_file->cursor;
    save_hint = p_file->hint;

    err = VFiPFFILE_p_finfo(p_file, p_info);

    p_file->cursor = save_cursor;
    p_file->hint = save_hint;
    p_vol->cache.signature = NULL;

    if (err) {
        lbl_8053B248.last_error = err;
        p_file->p_sfd->ffd.p_vol->last_error = err;
        p_file->last_error = err;
        return err;
    }

    return 0;
}

s32 VFiPFCLUSTER_AppendCluster(struct PF_FILE* p_file, u32 byte, u32* p_success, u32* sector) {
    s32 err;
    struct PF_VOLUME* p_vol;
    u32 num_sector;
    u32 max_appendable_size;
    struct PF_CURSOR save_cursor;
    struct PF_FAT_HINT save_hint;

    *p_success = 0;

    if ((u32)&lbl_8053B248 > (u32)p_file || (u32)&lbl_8053B248 + 0x27FB8 < (u32)p_file) {
        return 10;
    }
    if (!p_file || !p_file->p_sfd || (p_file->stat & 1) == 0 || (p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        return 38;
    }
    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        return 38;
    }
    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    if (!p_vol) {
        return 38;
    }

    save_cursor = p_file->cursor;
    save_hint = p_file->hint;
    p_file->p_sfd->ffd.p_hint = &p_file->hint;

    *sector = (u32)-1;
    if ((p_vol->fsi_flag & 4) != 0 && (p_vol->num_free_clusters != (u32)-1) && (p_vol->num_free_clusters == 0)) {
        return 6;
    }

    VFiPFFILE_Cursor_MoveToClusterEnd(p_file, p_file->p_sfd->dir_entry.file_size + byte);
    if (p_file->cursor.position == (u32)-1) {
        *p_success = 0;
        return 37;
    }

    err = VFiPFFAT_GetSectorAllocated(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, byte, sector, &num_sector);
    if (err) {
        p_file->cursor = save_cursor;
        p_file->hint = save_hint;
        return err;
    } else {
        p_file->cursor = save_cursor;
        p_file->hint = save_hint;

        max_appendable_size = num_sector << p_vol->bpb.log2_bytes_per_sector;
        if (byte < max_appendable_size) {
            max_appendable_size = byte;
        }

        *p_success = max_appendable_size;
        return 0;
    }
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

static inline struct PF_CACHE_PAGE* VFiPFCACHE_SearchForUsedPage(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE** pp_head, struct PF_CACHE_PAGE* p_page) {
    struct PF_CACHE_PAGE* lp_page;

    if (!p_page) {
        lp_page = *pp_head;

    } else {
        lp_page = p_page->p_next;
        if (lp_page == *pp_head) {
            return 0;
        }
    }

    while ((lp_page->stat & 1) != 0) {
        if (lp_page->sector != -1) {
            lp_page->p_buf = lp_page->buffer;
            return lp_page;
        }
        lp_page = lp_page->p_next;
    }
    return 0;
}

s32 VFiPFCACHE_DoReadNumSector(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE** pp_head, u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    struct PF_CACHE_PAGE* p_page;
    s32 err;
    u32 num_rest_sector;
    u32 num_success_sector;

    *p_num_success = 0;

    err = VFiPFDRV_lread(p_vol, p_buf, sector, num_sector, p_num_success);
    switch (err) { case 0: break; default: return err; }

    p_page = NULL;
    num_success_sector = *p_num_success;
    num_rest_sector = *p_num_success;

    do {
        p_page = VFiPFCACHE_SearchForUsedPage(p_vol, pp_head, p_page);

        if (p_page != NULL && p_page->sector != 0xFFFFFFFF) {
            if (p_page->sector <= sector && p_page->sector + p_page->size >= sector + num_success_sector) {
                VFipf_memcpy(p_buf, &p_page->buffer[(sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector], num_success_sector << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= num_success_sector;
            } else if (p_page->sector >= sector && p_page->sector + p_page->size <= sector + num_success_sector) {
                VFipf_memcpy(&p_buf[(p_page->sector - sector) << p_vol->bpb.log2_bytes_per_sector], p_page->buffer, p_page->size << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size;
            } else if (p_page->sector > sector && p_page->sector < sector + num_success_sector && p_page->sector + p_page->size >= sector + num_success_sector) {
                VFipf_memcpy(&p_buf[(p_page->sector - sector) << p_vol->bpb.log2_bytes_per_sector], p_page->buffer, (p_page->size - ((p_page->sector + p_page->size) - (sector + num_success_sector))) << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size - ((p_page->sector + p_page->size) - (sector + num_success_sector));
            } else if (p_page->sector < sector && p_page->sector + p_page->size > sector && p_page->sector + p_page->size <= sector + num_success_sector) {
                VFipf_memcpy(p_buf, &p_page->buffer[(sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector], (p_page->size - (sector - p_page->sector)) << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size - (sector - p_page->sector);
            }
        }
    } while (p_page && num_rest_sector);

    if (*p_num_success != num_sector && sector + *p_num_success != p_vol->bpb.total_sectors) {
        return 17;
    } else {
        return 0;
    }
}

s32 VFiPFFILE_p_fwrite(struct PF_VOLUME* p_vol, u8* p_buf, u32 size, u32 count, struct PF_FILE* p_file, u32* p_count_written) {
    u32 append_size;
    struct PF_CACHE_PAGE* p_page;
    u32 size_written;
    s32 err;

    size_written = 0;
    *p_count_written = 0;
    if ((p_file->open_mode & 8) == 0 && (p_file->open_mode & 2) != 0) {
        return 10;
    }
    if ((p_file->p_sfd->lock.mode & 3) != 0 && ((p_file->p_sfd->lock.mode & 1) != 0 || (p_file->p_sfd->lock.mode & 2) != 0 && !p_file->lock_count)) {
        return 25;
    }

    if ((p_file->open_mode & 4) != 0) {
        pffile_move_cursor(p_file, p_file->p_sfd->dir_entry.file_size);
    }

    if (p_file->cursor.position > p_file->p_sfd->dir_entry.file_size) {
        append_size = p_file->cursor.position - p_file->p_sfd->dir_entry.file_size;
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
        p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
        err = VFiPFCACHE_AllocateDataPage(p_vol, -1, &p_page);
        switch (err) { case 0: break; default: return err; }
        VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);
        while (append_size) {
            if (append_size > p_vol->bpb.bytes_per_sector) {
                err = VFiPFFILE_Cursor_Write(p_file, p_page->p_buf, p_vol->bpb.bytes_per_sector, &size_written);
                switch (err) { case 0: break; default: return err; }
            } else {
                err = VFiPFFILE_Cursor_Write(p_file, p_page->p_buf, append_size, &size_written);
                switch (err) { case 0: break; default: return err; }
                break;
            }
            append_size -= p_vol->bpb.bytes_per_sector;
        }
        VFiPFCACHE_FreeDataPage(p_vol, p_page);
    }
    err = VFiPFFILE_Cursor_Write(p_file, p_buf, size * count, &size_written);
    *p_count_written = size_written / size;
    switch (err) { case 0: break; default: return err; }
    return 0;
}

s32 VFiPFFILE_fwrite(u8* p_buf, u32 size, u32 count, struct PF_FILE* p_file, u32* p_count_written) {
    struct PF_VOLUME* p_vol;
    u32 count_written;
    s32 err;

    if (p_count_written == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    *p_count_written = 0;

    if ((u32)&lbl_8053B248 > (u32)p_file || (u32)&lbl_8053B248 + 0x27FB8 < (u32)p_file) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 38;
        p_file->p_sfd->ffd.p_vol->last_error = 38;
        p_file->last_error = 38;
        return 38;
    }

    err = VFiPFVOL_CheckForWrite(p_vol);
    if (err) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    if (!p_file || !p_file->p_sfd || (p_file->stat & 1) == 0 || (p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }

    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }

    if (p_buf == NULL || count == 0 || size == 0) {
        lbl_8053B248.last_error = 10;
        p_file->p_sfd->ffd.p_vol->last_error = 10;
        p_file->last_error = 10;
        return 10;
    }

    p_vol->cache.signature = p_file;
    err = VFiPFFILE_p_fwrite(p_vol, p_buf, size, count, p_file, &count_written);
    *p_count_written = count_written;
    p_vol->cache.signature = NULL;

    if (err) {
        lbl_8053B248.last_error = err;
        p_file->p_sfd->ffd.p_vol->last_error = err;
        p_file->last_error = err;
    }

    if (count_written > 0) {
        VFiPFENT_getcurrentDateTimeForEnt(&p_file->p_sfd->dir_entry.modify_date, &p_file->p_sfd->dir_entry.modify_time);
        p_file->p_sfd->dir_entry.access_date = p_file->p_sfd->dir_entry.modify_date;
        p_file->p_sfd->stat |= 4;
    }

    return err;
}

static inline u32 VFiPFFILE_Cursor_AdvanceToWrite(struct PF_FILE* p_file, u32 n, u32 sector) {
    u32 res;  // Present in DWARF but unused here.
    struct PF_VOLUME* p_vol;
    u32 wk_sector;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    wk_sector = sector + ((p_file->cursor.offset_in_sector + n) >> p_vol->bpb.log2_bytes_per_sector);
    if (((p_vol->bpb.bytes_per_sector - 1) & (p_file->cursor.offset_in_sector + n)) != 0) {
        p_file->cursor.sector = sector + ((p_file->cursor.offset_in_sector + n) >> p_vol->bpb.log2_bytes_per_sector);
    } else {
        p_file->cursor.sector = -1;
    }
    p_file->cursor.position += n;
    if (p_file->cursor.position > p_file->p_sfd->dir_entry.file_size) {
        p_file->p_sfd->dir_entry.file_size = p_file->cursor.position;
    }

    VFiPFFILE_Cursor_Recalc(p_file);
    VFiPFCLUSTER_UpdateLastAccessCluster(p_file, wk_sector);
    return 1;
}

static inline s32 VFiPFFILE_Cursor_WriteBodySectors(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 success_size;

    *p_size_write = 0;
    err = VFiPFSEC_WriteData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }

    *p_size_write = success_size;
    VFiPFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);
    return 0;
}

s32 VFiPFFILE_Cursor_WriteHeadSector(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 max_writable_size;
    u32 success_size;

    *p_size_write = 0;
    if (p_file->cursor.offset_in_sector == 0) {
        return 0;
    }

    max_writable_size = p_vol->bpb.bytes_per_sector - p_file->cursor.offset_in_sector;
    if (size > max_writable_size) {
        size = max_writable_size;
    }

    if (p_file->cursor.sector == -1) {
        err = VFiPFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        switch (err) { case 0: break; default: return err; }
        if (p_file->cursor.sector == -1) {
            pffile_move_cursor(p_file, p_file->p_sfd->dir_entry.file_size);
            return 28;
        }
    }
    err = VFiPFSEC_WriteData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_write = success_size;
    VFiPFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);

    return 0;
}

s32 VFiPFFILE_Cursor_Write_Overwrite(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 success_size;
    u32 num_sector;
    u32 max_writable_size;

    max_writable_size = size;
    *p_size_write = 0;
    err = VFiPFFAT_GetContinuousSector(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, size, &p_file->cursor.sector, &num_sector);
    switch (err) { case 0: break; default: return err; }

    if (!num_sector || p_file->cursor.sector == -1) {
        pffile_move_cursor(p_file, p_file->p_sfd->dir_entry.file_size);
        return 28;
    } else {
        if (max_writable_size > num_sector << p_vol->bpb.log2_bytes_per_sector) {
            max_writable_size = num_sector << p_vol->bpb.log2_bytes_per_sector;
        }
        err = VFiPFFILE_Cursor_WriteBodySectors(p_vol, p_file, &p_buf[*p_size_write], max_writable_size, &success_size);
        *p_size_write = success_size;
        switch (err) { case 0: break; default: return err; }
    }
    return 0;
}

static inline s32 VFiPFFILE_Cursor_Write_Append(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write, u32* p_num_append) {
    s32 err;
    u32 written;
    u32 sector;
    u32 num_success;

    *p_size_write = 0;
    *p_num_append = 0;
    err = VFiPFCLUSTER_AppendCluster(p_file, size, &num_success, &sector);
    switch (err) { case 0: break; default: return err; }
    p_file->cursor.sector = sector;
    if (num_success == 0) {
        return 0;
    }
    *p_num_append = num_success;
    err = VFiPFFILE_Cursor_WriteBodySectors(p_vol, p_file, &p_buf[*p_size_write], num_success, &written);
    *p_size_write += written;
    return (err != 0) ? err : 0;
}

s32 VFiPFFILE_Cursor_Write(struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    struct PF_VOLUME* p_vol;
    s32 err;
    u32 size_write;
    u32 num_alloc_clusters;
    u32 append_size;
    u32 overwrite_size;

    p_file->p_sfd->ffd.p_hint = &p_file->hint;
    *p_size_write = 0;
    if (0xFFFFFFFF - p_file->cursor.position < size) {
        size = 0xFFFFFFFF - p_file->cursor.position;
        lbl_8053B248.last_error = 37;
        p_file->p_sfd->ffd.p_vol->last_error = 37;
        p_file->last_error = 37;
    }

    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;

    err = VFiPFFILE_Cursor_WriteHeadSector(p_vol, p_file, p_buf, size, &size_write);
    *p_size_write += size_write;
    switch (err) { case 0: break; default: return err; }
    if (size_write >= size) {
        return 0;
    }
    size -= size_write;

    err = VFiPFFAT_CountAllocatedClusters(&p_file->p_sfd->ffd, p_file->cursor.position + size, &num_alloc_clusters);
    switch (err) { case 0: break; default: return err; }
    if (p_file->cursor.position + size > num_alloc_clusters << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster)) {
        append_size = p_file->cursor.position + size - (num_alloc_clusters << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster));
        overwrite_size = size - append_size;
    } else {
        overwrite_size = size;
        append_size = 0;
    }

    while (overwrite_size != 0 && overwrite_size >= p_vol->bpb.bytes_per_sector) {
        err = VFiPFFILE_Cursor_Write_Overwrite(p_vol, p_file, &p_buf[*p_size_write], overwrite_size, &size_write);
        *p_size_write += size_write;
        switch (err) { case 0: break; default: return err; }
        overwrite_size -= size_write;
        size -= size_write;
    }

    while (append_size != 0 && size >= p_vol->bpb.bytes_per_sector) {
        err = VFiPFFILE_Cursor_Write_Append(p_vol, p_file, &p_buf[*p_size_write], append_size, &size_write, &overwrite_size);
        *p_size_write += size_write;
        switch (err) { case 0: break; default: return err; }
        if (overwrite_size == 0) {
            return 0;
        }
        append_size -= overwrite_size;
        size -= size_write;
    }

    err = VFiPFFILE_Cursor_WriteTailSector(p_vol, p_file, &p_buf[*p_size_write], size, append_size, &size_write);
    *p_size_write += size_write;
    switch (err) { case 0: break; default: return err; }
    return 0;
}

// Converts one CP932 character to Unicode; returns the combined widths (CP932 bytes, Unicode bytes). Undefined codes become
// '_'.
#pragma push
#pragma schedule once
s32 VFiPFCODE_CP932_OEM2Unicode(const s8* cp932_src, u16* uc_dst) {
    s32 i;
    s32 j;
    u8 cp932_lead;
    u8 cp932_trail;

    cp932_lead = cp932_src[0];
    cp932_trail = cp932_src[1];

    if (cp932_lead < 0x80) {
        *uc_dst = cp932_lead;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    // half-width katakana
    if (cp932_lead >= 0xA1 && cp932_lead <= 0xDF) {
        *uc_dst = (u16)(cp932_lead + 0xFEC0);
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (cp932_lead == 0x80 || cp932_lead == 0x85 || cp932_lead == 0x86 || cp932_lead == 0xA0 || cp932_lead == 0xEB ||
        cp932_lead == 0xEC || (cp932_lead >= 0xEF && cp932_lead <= 0xF9) || (cp932_lead >= 0xFD && cp932_lead == 0xFF)) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (cp932_trail >= 0xFD) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (cp932_lead >= 0x81 && cp932_lead <= 0x84) {
        i = cp932_lead - 0x81;
    } else if (cp932_lead >= 0x87 && cp932_lead <= 0x9F) {
        i = cp932_lead - 0x83;
    } else if (cp932_lead >= 0xE0 && cp932_lead <= 0xEA) {
        i = cp932_lead - 0xC3;
    } else if (cp932_lead >= 0xED && cp932_lead <= 0xEE) {
        i = cp932_lead - 0xC5;
    } else if (cp932_lead >= 0xFA && cp932_lead <= 0xFC) {
        i = cp932_lead - 0xD0;
    } else {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    j = cp932_trail - 0x40;
    if (j < 0 || j >= 189) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    *uc_dst = lbl_804169F0[i][j];
    if (*uc_dst == 0) {
        *uc_dst = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }
    return VFiPFCODE_Combine_Width(2, 2);
}
#pragma pop

s32 VFiPFCODE_CP932_Unicode2OEM(const u16* uc_src, s8* cp932_dst) {
    s32 i;
    s32 j;
    u16* p_table;
    u8 uc_lead;
    u8 uc_trail;
    u16 uc;
    u16 cp932;

    u16 temp;  // Extra variable. Not in DWARF.

    uc_lead = *uc_src & 0xFF;
    uc_trail = *uc_src >> 8;

    if ((uc_lead < 0x80) && (uc_trail == 0)) {
        cp932_dst[0] = (u8)uc_lead;
        cp932_dst[1] = 0;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    uc = (u16)((uc_trail << 8) + uc_lead);
    if ((0xFF61 <= uc) && (uc <= 0xFF9F)) {
        temp = (u16)(uc - 0xFEC0);
        cp932_dst[0] = (u8)(temp);
        cp932_dst[1] = 0;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if (uc == 0x5F) {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    i = 0;
    while (i < 45) {
        p_table = (u16*)lbl_804169F0[i];
        j = 0;
        while (j < 189) {
            if (*p_table == uc) {
                break;
            }
            j++;
            p_table++;
        }
        if (j < 189) {
            break;
        }
        i++;
    }

    if (j == 189) {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    if ((i >= 0) && (i <= 3)) {
        cp932 = ((i + 0x81) << 8) | (j + 0x40);
    } else if ((i >= 4) && (i <= 0x1C)) {
        cp932 = ((i + 0x83) << 8) | (j + 0x40);
    } else if ((i >= 0x1D) && (i <= 0x27)) {
        cp932 = ((i + 0xC3) << 8) | (j + 0x40);
    } else if ((i >= 0x28) && (i <= 0x29)) {
        cp932 = ((i + 0xC5) << 8) | (j + 0x40);
    } else if ((i >= 0x2A) && (i <= 0x2C)) {
        cp932 = ((i + 0xD0) << 8) | (j + 0x40);
    } else {
        cp932_dst[0] = 0x5F;
        return VFiPFCODE_Combine_Width(1, 2);
    }

    cp932_dst[1] = (u8)(cp932 & 0xFF);
    cp932_dst[0] = (cp932 >> 8) & 0xFF;
    return VFiPFCODE_Combine_Width(2, 2);
}

s32 VFiPFSEC_WriteData(struct PF_VOLUME* p_vol, const u8* p_buf, u32 sector, u16 offset, u32 size, u32* p_success_size, u32 set_sig) {
    s32 err;
    struct PF_CACHE_PAGE* p_page;
    u32 num_success;
    u32 num_sector;
    u32 adjust_sector;
    u32 rest_sector;

    *p_success_size = 0;

    if (!p_vol) {
        return 10;
    }
    if (!p_buf) {
        return 10;
    }
    if (((p_vol->flags & 1) == 0) || !VFiPFDRV_IsInserted(p_vol) || VFiPFDRV_IsWProtected(p_vol)) {
        return 9;
    }
    if (offset != 0 || size < p_vol->bpb.bytes_per_sector) {
        err = VFiPFCACHE_ReadDataPageAndFlushIfNeeded(p_vol, sector, &p_page, set_sig);
        switch (err) { case 0: break; default: return err; }

        VFipf_memcpy(&p_page->p_buf[offset], (void*)p_buf, size);

        err = VFiPFCACHE_WriteDataPage(p_vol, p_page, set_sig);
        switch (err) { case 0: break; default: return err; }
        *p_success_size = size;
    } else {
        if ((offset == 0) && ((size & (p_vol->bpb.bytes_per_sector - 1)) == 0)) {
            err = VFiPFCACHE_WriteDataNumSectorAndFreeIfNeeded(p_vol, p_buf, sector, size >> p_vol->bpb.log2_bytes_per_sector, &num_success);
            switch (err) { case 0: break; default: return err; }

            *p_success_size = num_success << p_vol->bpb.log2_bytes_per_sector;
            if (num_success != (size >> p_vol->bpb.log2_bytes_per_sector)) {
                return 17;
            }
        } else {
            if (offset == 0) {
                u32 num_sector = size >> p_vol->bpb.log2_bytes_per_sector;
                u32 rest_sector = (sector + num_sector) % p_vol->cache.data_buff_size;

                if (num_sector > rest_sector) {
                    u32 adjust_sector = num_sector - rest_sector;
                    err = VFiPFCACHE_WriteDataNumSectorAndFreeIfNeeded(p_vol, p_buf, sector, adjust_sector, &num_success);
                    switch (err) { case 0: break; default: return err; }

                    *p_success_size = num_success << p_vol->bpb.log2_bytes_per_sector;

                    if (num_success != adjust_sector) {
                        return 17;
                    }

                    sector += adjust_sector;
                    num_sector -= adjust_sector;
                }

                if (num_sector != 0) {
                    err = VFiPFCACHE_ReadDataPageAndFlushIfNeeded(p_vol, sector, &p_page, set_sig);
                    switch (err) { case 0: break; default: return err; }

                    VFipf_memcpy(p_page->p_buf, (void*)(p_buf + *p_success_size), num_sector << p_vol->bpb.log2_bytes_per_sector);

                    err = VFiPFCACHE_WriteDataPage(p_vol, p_page, set_sig);
                    switch (err) { case 0: break; default: return err; }

                    *p_success_size += num_sector << p_vol->bpb.log2_bytes_per_sector;
                }
                goto end;
            }
            return 10;
        }
    }
end:
    return 0;
}

s32 VFiPFFILE_Cursor_ReadTailSector(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 success_size;

    *p_size_read = 0;
    if (size == 0) {
        return 0;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        if (size == 0) {
            return 0;
        }
    }

    if (p_file->cursor.sector == -1) {
        err = VFiPFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        switch (err) { case 0: break; default: return err; }
        if (p_file->cursor.sector == -1) {
            pffile_move_cursor(p_file, p_file->p_sfd->dir_entry.file_size);
            return 28;
        }
        if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
            pffile_move_cursor(p_file, p_file->p_sfd->dir_entry.file_size);
            return 27;
        }
    }

    err = VFiPFSEC_ReadData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    VFiPFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    return 0;
}

s32 VFiPFCACHE_InitPageList(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE** pp_head, struct PF_CACHE_PAGE* pages, u8 (*buffers)[512], u16 num, u32 size, u32 is_fat) {
    u32 i;
    u32 bps_per_buf;

    *pp_head = pages;
    bps_per_buf = (p_vol->bpb.bytes_per_sector >> 9) * size;

    if (is_fat == 1 && num / bps_per_buf < 1 || !is_fat && num / bps_per_buf < 2) {
        return 30;
    }

    if (num / bps_per_buf == 1) {
        pages->p_prev = pages;
        pages->p_next = pages;
        pages->buffer = *buffers;
        pages->p_buf = *buffers;
        pages->p_mod_sbuf = 0;
        pages->p_mod_ebuf = 0;
        pages->size = size;
        pages->sector = -1;
        pages->option = 0;
        pages->signature = 0;
        pages->stat &= 0xFFFCu;
        if (is_fat) {
            pages->stat |= 4u;
        } else {
            pages->stat &= ~4u;
        }
        return 0;
    } else {
        pages->p_prev = &pages[num - num % bps_per_buf - bps_per_buf];
        pages->p_next = &pages[bps_per_buf];
        pages->buffer = *buffers;
        pages->p_buf = *buffers;
        pages->p_mod_sbuf = 0;
        pages->p_mod_ebuf = 0;
        pages->size = size;
        pages->sector = -1;
        pages->option = 0;
        pages->signature = 0;
        pages->stat &= 0xFFFCu;
        if (is_fat) {
            pages->stat |= 4u;
        } else {
            pages->stat &= ~4u;
        }

        for (i = bps_per_buf; i < num - num % bps_per_buf - bps_per_buf; i += bps_per_buf) {
            pages[i].p_prev = &pages[i - bps_per_buf];
            pages[i].p_next = &pages[i + bps_per_buf];
            pages[i].buffer = &(*buffers)[512 * i];
            pages[i].p_buf = &(*buffers)[512 * i];
            pages[i].p_mod_sbuf = 0;
            pages[i].p_mod_ebuf = 0;
            pages[i].size = size;
            pages[i].sector = -1;
            pages[i].option = 0;
            pages[i].signature = 0;
            pages[i].stat &= 0xFFFCu;
            if (is_fat) {
                pages[i].stat |= 4u;
            } else {
                pages[i].stat &= ~4u;
            }
        }

        pages[num - num % bps_per_buf - bps_per_buf].p_prev = &pages[num - num % bps_per_buf - bps_per_buf - bps_per_buf];
        pages[num - num % bps_per_buf - bps_per_buf].p_next = pages;
        pages[num - num % bps_per_buf - bps_per_buf].buffer = &(*buffers)[512 * (num - num % bps_per_buf - bps_per_buf)];
        pages[num - num % bps_per_buf - bps_per_buf].p_buf = &(*buffers)[512 * (num - num % bps_per_buf - bps_per_buf)];
        pages[num - num % bps_per_buf - bps_per_buf].p_mod_sbuf = 0;
        pages[num - num % bps_per_buf - bps_per_buf].p_mod_ebuf = 0;
        pages[num - num % bps_per_buf - bps_per_buf].size = size;
        pages[num - num % bps_per_buf - bps_per_buf].sector = -1;
        pages[num - num % bps_per_buf - bps_per_buf].option = 0;
        pages[num - num % bps_per_buf - bps_per_buf].signature = 0;
        pages[(num - (num % bps_per_buf)) - bps_per_buf].stat &= 0xFFFCu;
        if (is_fat) {
            pages[(num - (num % bps_per_buf)) - bps_per_buf].stat |= 4;
        } else {
            pages[(num - (num % bps_per_buf)) - bps_per_buf].stat &= (~0x4);
        }
        return 0;
    }
}

s32 fn_803B11A4(PF_VOLUME* p_vol, PF_STR* path) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    s32 err;
    if ((VFiPFSTR_StrNCmp(path, (const s8*)"\\", 1, 0, 1) == 0 ||
         VFiPFSTR_StrNCmp(path, (const s8*)"/", 1, 0, 1) == 0) &&
        VFiPFSTR_StrNCmp(path, (const s8*)"", 1, 1, 1) == 0) {
        err = VFiPFENT_GetRootDir(p_vol, &ent);
        switch (err) { case 0: break; default: return err; }
        err = fn_803C1054(p_vol, &ent);
        return err ? err : 0;
    }
    if ((u16)VFiPFSTR_StrNumChar(path, 1) == 2 &&
        VFiPFSTR_StrNCmp(path, (const s8*)":", 1, 1, 1) == 0) return 0;
    if ((u16)VFiPFSTR_StrNumChar(path, 1) == 3 &&
        VFiPFSTR_StrNCmp(path, (const s8*)":", 1, 1, 1) == 0 &&
        (VFiPFSTR_StrNCmp(path, (const s8*)"\\", 1, 2, 1) == 0 ||
         VFiPFSTR_StrNCmp(path, (const s8*)"/", 1, 2, 1) == 0)) {
        err = VFiPFENT_GetRootDir(p_vol, &ent);
        switch (err) { case 0: break; default: return err; }
        err = fn_803C1054(p_vol, &ent);
        return err ? err : 0;
    }
    if (VFiPFSTR_StrNCmp(path, (const s8*)":", 1, 1, 1) == 0 &&
        (VFiPFSTR_StrNCmp(path, (const s8*)"\\", 1, 2, 1) == 0 ||
         VFiPFSTR_StrNCmp(path, (const s8*)"/", 1, 2, 1) == 0))
        VFiPFSTR_MoveStrPos(path, 2);
    err = VFiPFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, path, 0);
    switch (err) { case 0: break; default: return err; }
    if (!(ent.attr & 0x10)) return 20;
    err = fn_803C1054(p_vol, &ent);
    return err ? err : 0;
}

#define VFiPFCACHE_ClearModified VFiPFCACHE_ClearModified_inl
// TODO: clean up - inline helper adapted from the ogws pf_cache.c donor (static + inlined in retail)
static inline s32 VFiPFCACHE_ClearModified_inl(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE* p_head) {
    struct PF_CACHE_PAGE* p_page;

    p_page = p_head;
    do {
        if ((p_page->stat & 1) == 0) {
            break;
        }
        p_page->stat &= ~2u;
        p_page = p_page->p_next;
    } while (p_page != p_head);

    return 0;
}

#define VFiPFFILE_ReleaseSFD VFiPFFILE_ReleaseSFD_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline s32 VFiPFFILE_ReleaseSFD_inl(struct PF_SFD* p_sfd) {
    if (!--p_sfd->num_handlers) {
        p_sfd->stat &= ~1u;
        p_sfd->ffd.cluster_link.buffer = 0;
    }
    return 0;
}

#define VFiPFFILE_ReleaseUFD VFiPFFILE_ReleaseUFD_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline s32 VFiPFFILE_ReleaseUFD_inl(struct PF_FILE* p_file) {
    p_file->stat &= ~1u;
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
u32 VFiPFPATH_CheckExtShortName(struct PF_STR* p_str, u32 target, u32 wildcard) {
    u32 result;
    s16 i;
    s16 num;
    u32 is_wildcard;
    s8 sig[2] = { 1, 2 };
    s8* p_c;
    u16* p_wc;

    result = 0;
    is_wildcard = 0;

    if (p_str == NULL) {
        return 10;
    }

    if (VFiPFSTR_StrNCmp(p_str, sig, target, 0, 2) == 0 || (VFiPFSTR_StrNCmp(p_str, (const s8*)"?", target, 0, 1) == 0 && (VFiPFSTR_StrNCmp(p_str, (const s8*)"?", target, 1, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"*", target, 0, 1) == 0)) || VFiPFSTR_StrNCmp(p_str, (const s8*)"*", target, 0, 1) == 0) {
        i = 2;
        goto jump;
        while (1) {
            if ((u32)VFiPFSTR_GetCodeMode(p_str) == 1) {
                p_c = (s8*)VFiPFSTR_GetStrPos(p_str, target);
                num = p_c[i] - '0';
            } else {
                p_wc = (u16*)VFiPFSTR_GetStrPos(p_str, target);
                num = p_wc[i] - '0';
            }

            if (num < 0 || num > 9) {
                if (wildcard == 0) {
                    break;
                }

                if (VFiPFSTR_StrNCmp(p_str, (const s8*)"*", target, i, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"?", target, i, 1) == 0) {
                    if (wildcard == 1 && VFiPFSTR_StrNCmp(p_str, (const s8*)"*", target, i, 1) == 0) {
                        is_wildcard = 1;
                    }
                } else {
                    break;
                }
            }

            i++;
        jump:;
            if (i < 8) {
                if ((VFiPFSTR_StrNCmp(p_str, (const s8*)"\\", target, i, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"/", target, i, 1) == 0) == 0 && (VFiPFSTR_StrNCmp(p_str, (const s8*)" ", target, i, 1) != 0 && VFiPFSTR_StrNCmp(p_str, (const s8*)"", target, i, 1) != 0)) {
                    continue;
                }
            }
            break;
        }

        if (i == 8 || is_wildcard == 1) {
            if (((VFiPFSTR_StrNCmp(p_str, (const s8*)" ", target, i, 1) == 0) || (VFiPFSTR_StrNCmp(p_str, (const s8*)"\\", target, i, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"/", target, i, 1) == 0) == 0) || (VFiPFSTR_StrNCmp(p_str, (const s8*)"", target, i, 1) == 0)) {
                result = i;
            }
        }
    }
    return result;
}

// TODO: clean up - body adapted from the ogws pf_sector.c donor; give variables real names
s32 VFiPFSEC_ReadData(struct PF_VOLUME* p_vol, u8* p_buf, u32 sector, u16 offset, u32 size, u32* p_success_size, u32 set_sig) {
    struct PF_CACHE_PAGE* p_page;
    u32 num_success;
    u32 num_sector;
    u32 adjust_sector;
    u32 rest_sector;
    s32 err;

    u32 cache_remaining_sectors;  // Extra variable. Not in DWARF.

    *p_success_size = 0;
    if (!p_vol) {
        return 10;
    }
    if (!p_buf) {
        return 10;
    }
    if (((p_vol->flags & 1) == 0) || !VFiPFDRV_IsInserted(p_vol)) {
        return 9;
    }
    if (offset != 0 || size < p_vol->bpb.bytes_per_sector) {
        err = VFiPFCACHE_ReadDataPage(p_vol, sector, &p_page, set_sig);
        if (err) {
            return err;
        }
        VFipf_memcpy(p_buf, &p_page->p_buf[offset], size);
        *p_success_size = size;
    } else if (offset == 0 && (size & (p_vol->bpb.bytes_per_sector - 1)) == 0) {
        err = VFiPFCACHE_ReadDataNumSector(p_vol, p_buf, sector, size >> p_vol->bpb.log2_bytes_per_sector, &num_success);
        if (err) {
            return err;
        }
        *p_success_size += num_success << p_vol->bpb.log2_bytes_per_sector;
        if (num_success != (size >> p_vol->bpb.log2_bytes_per_sector)) {
            return 17;
        }
    } else {
        if (offset == 0) {
            p_page = VFiPFCACHE_SearchDataCache(p_vol, sector);
            if (p_page) {
                cache_remaining_sectors = p_page->sector + p_page->size - sector;
                num_sector = size >> p_vol->bpb.log2_bytes_per_sector;
                if (cache_remaining_sectors <= num_sector) {
                    VFipf_memcpy(p_buf, p_page->p_buf, cache_remaining_sectors << p_vol->bpb.log2_bytes_per_sector);
                    *p_success_size += cache_remaining_sectors << p_vol->bpb.log2_bytes_per_sector;
                    sector += cache_remaining_sectors;
                    size -= cache_remaining_sectors << p_vol->bpb.log2_bytes_per_sector;
                } else {
                    if (cache_remaining_sectors > num_sector) {
                        VFipf_memcpy(p_buf, p_page->p_buf, size);
                        *p_success_size += size;
                        size = 0;
                    }
                }
            }
            if (size != 0) {
                num_sector = size >> p_vol->bpb.log2_bytes_per_sector;
                rest_sector = (sector + num_sector) % p_vol->cache.data_buff_size;
                if (num_sector > rest_sector) {
                    adjust_sector = num_sector - rest_sector;
                    err = VFiPFCACHE_ReadDataNumSector(p_vol, p_buf + *p_success_size, sector, adjust_sector, &num_success);
                    if (err) {
                        return err;
                    }
                    *p_success_size += num_success << p_vol->bpb.log2_bytes_per_sector;
                    if (num_success != adjust_sector) {
                        return 17;
                    }
                    sector += adjust_sector;
                    num_sector -= adjust_sector;
                }
                if (num_sector != 0) {
                    err = VFiPFCACHE_ReadDataPage(p_vol, sector, &p_page, set_sig);
                    if (err) {
                        return err;
                    }
                    VFipf_memcpy(p_buf + *p_success_size, p_page->p_buf, num_sector << p_vol->bpb.log2_bytes_per_sector);
                    *p_success_size += num_sector << p_vol->bpb.log2_bytes_per_sector;
                }
            }
            goto end;
        }
        return 10;
    }
end:
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_createEmptyFile(struct PF_VOLUME* p_vol, struct PF_DIR_ENT* p_file_ent, struct PF_STR* p_filename, u32 namelength) {
    struct PF_DIR_ENT ent;
    u8 buf[32];
    u32 position;
    u8 num_entry_LFNs;
    u32 i;
    u8 sum;
    u32 OldSector;
    u32 NextChain[2];
    struct PF_FFD ffd;
    struct PF_FAT_HINT hint;
    u32 success_size;
    s32 pozIdx;
    s32 err;

    ent = *p_file_ent;
    VFiPFFAT_InitFFD(&ffd, &hint, ent.p_vol, &ent.start_cluster);

    if (p_vol->num_opened_files >= 5) {
        return 21;
    }

    err = VFiPFPATH_parseShortName((s8*)p_file_ent->short_name, p_filename);
    if (err != 0) {
        if (p_file_ent->short_name[0] == 0) {
            return 1;
        }
    }

    if (err != 0) {
        err = VFiPFENT_AdjustSFN(&ent, (s8*)p_file_ent->short_name); /* &ent not p_file_ent */
        if (err) {
            return err;
        }
        if (VFiPFSTR_GetCodeMode(p_filename) == 1) {
            VFiPFPATH_transformInUnicode((u16*)p_file_ent->long_name, (const s8*)VFiPFSTR_GetStrPos(p_filename, 1));
        } else {
            VFipf_w_strcpy((u16*)p_file_ent->long_name, (const u16*)VFiPFSTR_GetStrPos(p_filename, 1));
        }
    } else {
        p_file_ent->long_name[0] = 0;
    }

    if (p_vol->bpb.fat_type == FAT_32) {
        p_file_ent->start_cluster = 1;
    } else {
        p_file_ent->start_cluster = 0;
    }

    p_file_ent->file_size = 0;
    p_file_ent->p_vol = p_vol;
    p_file_ent->small_letter_flag = 0;
    p_file_ent->attr = 0x20;

    p_file_ent->create_time_ms = VFiPFENT_getcurrentDateTimeForEnt(&p_file_ent->create_date, &p_file_ent->create_time);
    p_file_ent->access_date = p_file_ent->create_date;
    p_file_ent->modify_time = p_file_ent->create_time;
    p_file_ent->modify_date = p_file_ent->create_date;

    if (p_file_ent->long_name[0] != 0 && (p_file_ent->small_letter_flag & 0x18) == 0) {
        num_entry_LFNs = namelength / 13 + (namelength % 13 != 0);
        err = VFiPFENT_allocateEntryPos(p_file_ent, num_entry_LFNs + 1, &ffd, NextChain, p_filename, (u32*)&pozIdx);
        if (err) {
            return err;
        }

        if ((lbl_8053B248.setting & 2) == 2) {
            VFiPFPATH_AdjustExtShortName((s8*)p_file_ent->short_name, pozIdx);
        }

        p_file_ent->num_entry_LFNs = num_entry_LFNs;
        OldSector = p_file_ent->entry_sector;
        sum = VFiPFENT_CalcCheckSum(p_file_ent);

        position = (u32)NextChain;
        for (i = num_entry_LFNs; i >= 1; i--) {
            VFiPFENT_storeLFNEntryFieldsToBuf(buf, p_file_ent, i, sum, i == num_entry_LFNs);
            err = VFiPFSEC_WriteData(p_vol, buf, OldSector, p_file_ent->entry_offset, 32, &success_size, 0);
            if (err) {
                return err;
            }
            if (success_size != 32) {
                return 17;
            }
            p_file_ent->entry_offset += 32;
            if (p_file_ent->entry_offset >= p_vol->bpb.bytes_per_sector) {
                p_file_ent->entry_offset = 0;
                OldSector = *(u32*)position;
                position += 4;
            }
        }
        p_file_ent->entry_sector = OldSector;
    } else {
        err = VFiPFENT_allocateEntry(p_file_ent, 1, &ffd, NextChain, p_filename);
        if (err) {
            return err;
        }
    }

    if (p_file_ent->start_cluster == 1) {
        p_file_ent->start_cluster = 0;
    }

    return VFiPFENT_updateEntry(p_file_ent, 1);
}

// TODO: clean up - body adapted from the ogws pf_entry.c donor; give variables real names
s32 VFiPFENT_searchEmptyTailSFN(struct PF_FFD* p_ffd, u32 tail_index, const s8* pattern, u32* p_tail_bit) {
    struct PF_ENT_ITER iter;
    u8 attr;
    s32 err;
    u32 bit_pos;
    u32 sfn_taillen;
    u32 sfn_baselen;
    u32 i;
    s8 sfnbuf[13];
    s8 patbuf[13];
    struct PF_VOLUME* p_vol;

    p_vol = p_ffd->p_vol;
    VFipf_memset(p_tail_bit, 0, 4 * p_vol->tail_entry.tracker_size);
    iter.ffd = *p_ffd;
    for (err = VFiPFENT_ITER_IteratorInitialize(&iter, 0); !VFiPFENT_ITER_IsAtLogicalEnd(&iter); err = VFiPFENT_ITER_Advance(&iter, 0)) {
        if (err) {
            return err;
        }
        if (!iter.buf[0]) {
            break;
        }
        if (iter.buf[0] != 229 && (iter.buf[11] & 0xF) != 0xF && (iter.buf[11] & 8) == 0) {
            VFiPFPATH_getShortName(sfnbuf, iter.buf, 0);
            for (sfn_taillen = 1; sfnbuf[sfn_taillen] != 126 && sfnbuf[sfn_taillen] && sfn_taillen < 7; ++sfn_taillen);
            if (sfn_taillen < 7 && sfnbuf[sfn_taillen] == 126) {
                for (sfn_baselen = sfn_taillen + 1; sfnbuf[sfn_baselen] >= 48 && sfnbuf[sfn_baselen] <= 57; ++sfn_baselen);
                if (sfnbuf[sfn_baselen] == 46 || !sfnbuf[sfn_baselen]) {
                    i = sfn_baselen - sfn_taillen - 1;
                    bit_pos = 0;
                    while (i) {
                        bit_pos = bit_pos * 10;
                        bit_pos += sfnbuf[sfn_baselen - i] - 48;
                        i--;
                    }
                    VFipf_strcpy(patbuf, pattern);
                    VFiPFPATH_parseShortNameNumeric(patbuf, bit_pos);
                    if (!VFiPFPATH_cmpTailSFN(sfnbuf, patbuf) && bit_pos >= tail_index && bit_pos < 32 * p_vol->tail_entry.tracker_size + tail_index) {
                        bit_pos -= tail_index;
                        p_tail_bit[bit_pos >> 5] |= 1u << bit_pos;
                    }
                }
            }
        }
    }
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_entry.c donor; give variables real names
s32 VFiPFENT_findEntryPos(struct PF_FFD* p_ffd, struct PF_DIR_ENT* p_ent, u32 index_search_from, struct PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted, u32* p_lpos, u32* p_ppos) {
    s32 err;
    struct PF_ENT_ITER iter;
    u32 logical_index;
    u32 is_extsfn;

    is_extsfn = 0;

    if (!p_ffd) {
        *p_lpos = 999999;
        *p_ppos = 999999;
        return 10;
    }

    if (!p_ent) {
        *p_lpos = 999999;
        *p_ppos = 999999;
        return 10;
    }

    if (index_search_from >= 999999) {
        *p_lpos = 999999;
        *p_ppos = 999999;
        return 10;
    }

    if (!p_pattern) {
        *p_lpos = 999999;
        *p_ppos = 999999;
        return 10;
    }

    if ((attr_required & attr_unwanted) != 0) {
        *p_lpos = 999999;
        *p_ppos = 999999;
        return 10;
    }

    *p_lpos = 0;
    *p_ppos = 0;

    p_ent->num_entry_LFNs = 0;
    p_ent->ordinal = 0;
    p_ent->check_sum = 0;
    p_ent->long_name[0] = 0;

    logical_index = 0;

    if ((lbl_8053B248.setting & 2) == 2) {
        is_extsfn = VFiPFPATH_GetExtShortNameIndex(p_pattern, &index_search_from);
    }

    iter.ffd = *p_ffd;

    if (is_extsfn == 1) {
        err = VFiPFENT_ITER_IteratorInitialize(&iter, index_search_from - 1);
        if (err != 0) {
            *p_lpos = 999999;
            *p_ppos = 999999;
            return err;
        }

        err = VFiPFENT_getEntry(p_ent, &iter, p_pattern, attr_required, attr_unwanted, &logical_index);

        if (err == 0) {
            *p_lpos = 999999;
            *p_ppos = 999999;
            return 3;
        }

        if ((iter.buf[0] & 0x40) != 0) {
            err = VFiPFENT_ITER_IteratorInitialize(&iter, index_search_from);
            if (err != 0) {
                *p_lpos = 999999;
                *p_ppos = 999999;
                return err;
            }

            err = VFiPFENT_getEntry(p_ent, &iter, p_pattern, attr_required, attr_unwanted, &logical_index);

            if (err == 0) {
                p_ent->p_vol = p_ffd->p_vol;
                *p_lpos = logical_index;
                *p_ppos = iter.index;
                return 0;
            }
        }

    } else {
        err = VFiPFENT_ITER_IteratorInitialize(&iter, index_search_from);
        while (VFiPFENT_ITER_IsAtLogicalEnd(&iter) == 0) {
            if (err != 0) {
                *p_lpos = 999999;
                *p_ppos = 999999;
                return err;
            }
            if (iter.buf[0] == 0) {
                break;
            }
            if (iter.buf[0] == 0xE5) {
                p_ent->num_entry_LFNs = 0;
                p_ent->long_name[0] = 0;

            } else {
                err = VFiPFENT_getEntry(p_ent, &iter, p_pattern, attr_required, attr_unwanted, &logical_index);

                if (err == 0) {
                    p_ent->p_vol = p_ffd->p_vol;
                    *p_lpos = logical_index;
                    *p_ppos = iter.index;
                    return 0;
                }
            }

            err = VFiPFENT_ITER_Advance(&iter, 0);
        }
    }

    *p_lpos = 999999;
    *p_ppos = 999999;
    return 3;
}

// TODO: clean up - body adapted from the ogws pf_entry.c donor; give variables real names
s32 VFiPFENT_allocateEntryPos(struct PF_DIR_ENT* p_ent, u8 num_entries, struct PF_FFD* p_ffd, u32* p_next_chain, struct PF_STR* p_filename, u32* p_pos) {
    s32 err;
    struct PF_VOLUME* p_vol;
    struct PF_ENT_ITER iter;
    struct PF_DIR_ENT wk_ent;
    u32 wk_sector;
    u16 wk_offset;
    u32 prev_sector;
    u32 next_sector1;
    u32 next_sector2;
    u32 is_found;
    u32 sector;
    u32 count_unused_entries;
    u32 physical_index;
    u32 dummy_index;

    if (!p_ffd) {
        return 10;
    }
    if (!p_ffd->p_vol) {
        return 10;
    }
    if (!num_entries) {
        return 10;
    }
    if (num_entries > 21) {
        return 10;
    }

    if ((lbl_8053B248.setting & 2) == 2) {
        if ((u32)VFiPFPATH_CheckExtShortNameSignature(p_filename) == 1) {
            return 1;
        }
    }

    p_vol = p_ffd->p_vol;
    count_unused_entries = 0;
    physical_index = 0;

    wk_sector = -1;
    wk_offset = 0;
    p_next_chain[1] = -1;
    p_next_chain[0] = -1;
    prev_sector = -1;
    next_sector2 = -1;
    next_sector1 = -1;
    is_found = 0;

    iter.sector = 0;
    iter.index = 0;
    iter.ffd = *p_ffd;
    err = VFiPFENT_ITER_IteratorInitialize(&iter, 0);

    while (1) {
        if (err != 0) {
            if (err == 16) {
                break;
            }
            return err;
        }

        if (iter.sector == -1) {
            break;
        }
        if (is_found == 0 && count_unused_entries == 0) {
            wk_offset = iter.offset;
            wk_sector = iter.sector;
            prev_sector = iter.sector;
        }
        if (is_found == 0) {
            if (iter.buf[0] == 0 || iter.buf[0] == 0xE5) {
                if (prev_sector != iter.sector) {
                    if (next_sector1 == -1) {
                        next_sector1 = iter.sector;
                    } else {
                        next_sector2 = iter.sector;
                    }
                    prev_sector = iter.sector;
                }
                count_unused_entries++;
            } else {
                count_unused_entries = 0;
                next_sector1 = -1;
                next_sector2 = -1;
            }
        }
        if (count_unused_entries >= num_entries) {
            if (is_found == 0) {
                physical_index = iter.index;
                is_found = 1;
            }
            if (iter.buf[0] == 0) {
                break;
            }
        }
        if (iter.buf[0] != 0 && iter.buf[0] != 0xE5) {
            err = VFiPFENT_getEntry(&wk_ent, &iter, p_filename, 0x7F, 0, &dummy_index);
            if (err == 0) {
                *p_ent = wk_ent;
                p_ent->p_vol = p_ffd->p_vol;
                return 8;
            }
        }
        if (iter.offset + 32 == p_vol->bpb.bytes_per_sector) {
            err = VFiPFFAT_GetSectorSpecified(p_ffd, iter.file_sector_index + 1, 0, &sector);
            if (err != 0) {
                return err;
            }
            if (sector == -1 && is_found == 1) {
                break;
            }
        }
        err = VFiPFENT_ITER_Advance(&iter, 1);
    }

    if (is_found == 0) {
        return 5;
    }

    p_next_chain[0] = next_sector1;
    p_next_chain[1] = next_sector2;
    p_ent->entry_sector = wk_sector;
    p_ent->entry_offset = wk_offset;
    *p_pos = physical_index;
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_fat12.c donor; give variables real names
s32 VFiPFFAT12_ReadFATEntryPage(struct PF_VOLUME* p_vol, u16 cluster, u32* p_value, struct PF_CACHE_PAGE** pp_page) {
    s32 err;
    u32 offset;
    u32 sector;
    u32 current_fat;
    s32 result;

    if (!p_vol) {
        return 10;
    }
    if (!((cluster >= 2) && (cluster < p_vol->bpb.num_clusters + 2)) && (cluster != 0) && (cluster != 1)) {
        return 14;
    }

    offset = (u16)(cluster + (cluster >> 1));
    sector = p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector) & 0xFFFF;

    if ((p_vol->bpb.ext_flags & 0x80) == 0) {
        current_fat = 1;
    } else {
        current_fat = (u32)(p_vol->bpb.ext_flags & 7);
    }

    err = 0;
    do {
        if (err == 0x1000 && p_vol->p_callback != 0) {
            result = ((s32 (*)(s32))p_vol->p_callback)(p_vol->last_driver_error);
            if (result == 0) {
                err = 0;
                continue;
            }
            if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && current_fat < (u32)p_vol->bpb.num_active_FATs) {
                current_fat++;
                sector += p_vol->bpb.sectors_per_FAT;
                err = 0;
                continue;
            }

        } else {
            if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
                if ((*pp_page)->option == 1) {
                    err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
                    if (err != 0) {
                        return err;
                    }
                }

                err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
                if (err != 0) {
                    continue;
                }
            } else {
                if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
                    (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
                }
            }

            offset &= (p_vol->bpb.bytes_per_sector - 1);

            if (offset == p_vol->bpb.bytes_per_sector - 1) {
                *p_value = (*pp_page)->p_buf[offset];
                sector++;

                if ((*pp_page)->sector > sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= sector) {
                    if ((*pp_page)->option == 1) {
                        err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
                        if (err != 0) {
                            return err;
                        }
                    }

                    err = VFiPFCACHE_ReadFATPage(p_vol, sector, pp_page);
                    if (err != 0) {
                        return err;
                    }
                } else {
                    if (sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
                        (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
                    }
                }

                *p_value += ((*pp_page)->p_buf[0] << 8);
            } else {
                *p_value = ((*pp_page)->p_buf[offset + 1] << 8) + (*pp_page)->p_buf[offset];
            }
        }
        break;
    } while (1);
    if (err != 0) {
        *p_value = -1;
        return err;
    }

    if ((cluster & 1) != 0) {
        *p_value >>= 4;
    } else {
        *p_value &= 0xFFF;
    }

    return 0;
}

// TODO: clean up - body adapted from the ogws pf_fat12.c donor; give variables real names
s32 VFiPFFAT12_WriteFATEntryPage(struct PF_VOLUME* p_vol, u16 cluster, u16 value, struct PF_CACHE_PAGE** pp_page) {
    s32 err;
    u32 fat_offset;
    u32 fat_sector;
    u16 offset_in_sector;
    u32 current_fat;
    s32 result;

    err = 0;
    if (!p_vol) {
        return 10;
    }

    if (!((cluster >= 2) && (cluster < p_vol->bpb.num_clusters + 2)) && (cluster != 0) && (cluster != 1)) {
        return 14;
    }

    fat_offset = (u16)(cluster + (cluster >> 1));
    fat_sector = (u16)(p_vol->bpb.active_FAT_sector + (fat_offset >> p_vol->bpb.log2_bytes_per_sector));
    offset_in_sector = (u16)(fat_offset & (p_vol->bpb.bytes_per_sector - 1));

    if ((*pp_page)->sector > fat_sector || (*pp_page)->sector + p_vol->cache.fat_buff_size <= fat_sector) {
        err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
        if (err != 0) {
            return err;
        }

        if ((p_vol->bpb.ext_flags & 0x80) == 0) {
            current_fat = 1;
        } else {
            current_fat = (p_vol->bpb.ext_flags) & 7;
        }

        do {
            err = VFiPFCACHE_ReadFATPage(p_vol, fat_sector, pp_page);
            if (err != 0x1000 || p_vol->p_callback == 0) {
                goto check;
            }

            result = ((long (*)(long))p_vol->p_callback)(p_vol->last_driver_error);
            if (result != 0) {
                if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && current_fat < p_vol->bpb.num_active_FATs) {
                    current_fat++;
                    fat_sector += p_vol->bpb.sectors_per_FAT;
                } else {
                check:;
                    if (err != 0) {
                        return err;
                    }
                }
            }
        } while (err != 0);

    } else {
        if (fat_sector != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
            (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
        }
    }

    if ((cluster & 1) != 0) {
        (*pp_page)->p_buf[offset_in_sector] = (u8)(((*pp_page)->p_buf[offset_in_sector] & 0x0F) | ((value << 4) & 0xF0));
        VFiPFCACHE_UpdateModifiedSector(*pp_page);

        if (offset_in_sector == (u32)(p_vol->bpb.bytes_per_sector - 1)) {
            if ((*pp_page)->sector > fat_sector + 1 || (*pp_page)->sector + p_vol->cache.fat_buff_size <= fat_sector + 1) {
                err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
                if (err != 0) {
                    return err;
                }

                if ((p_vol->bpb.ext_flags & 0x80) == 0) {
                    current_fat = 1;
                } else {
                    current_fat = (p_vol->bpb.ext_flags) & 7;
                }

                do {
                    err = VFiPFCACHE_ReadFATPage(p_vol, fat_sector + 1, pp_page);
                    if (err != 0x1000 || p_vol->p_callback == 0) {
                        goto check2;
                    }

                    result = ((long (*)(long))p_vol->p_callback)(p_vol->last_driver_error);
                    if (result != 0) {
                        if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && current_fat < p_vol->bpb.num_active_FATs) {
                            current_fat++;
                            fat_sector += p_vol->bpb.sectors_per_FAT;
                        } else {
                        check2:;
                            if (err != 0) {
                                return err;
                            }
                        }
                    }
                } while (err != 0);

                VFiPFCACHE_UpdateModifiedSector(*pp_page);
            } else {
                if (fat_sector + 1 != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
                    (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
                    VFiPFCACHE_UpdateModifiedSector(*pp_page);
                }
            }

            (*pp_page)->p_buf[0] = (u8)(value >> 4);
        } else {
            (*pp_page)->p_buf[offset_in_sector + 1] = (u8)(value >> 4);
        }
    } else {
        (*pp_page)->p_buf[offset_in_sector] = (u8)value;
        VFiPFCACHE_UpdateModifiedSector(*pp_page);

        if (offset_in_sector == (u32)(p_vol->bpb.bytes_per_sector - 1)) {
            if ((*pp_page)->sector > fat_sector + 1 || (*pp_page)->sector + p_vol->cache.fat_buff_size <= fat_sector + 1) {
                err = VFiPFFAT_UpdateFATEntry(p_vol, *pp_page);
                if (err != 0) {
                    return err;
                }

                if ((p_vol->bpb.ext_flags & 0x80) == 0) {
                    current_fat = 1;
                } else {
                    current_fat = (p_vol->bpb.ext_flags) & 7;
                }

                do {
                    err = VFiPFCACHE_ReadFATPage(p_vol, fat_sector + 1, pp_page);
                    if (err != 0x1000 || p_vol->p_callback == 0) {
                        goto check3;
                    }

                    result = ((long (*)(long))p_vol->p_callback)(p_vol->last_driver_error);
                    if (result != 0) {
                        if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && current_fat < p_vol->bpb.num_active_FATs) {
                            current_fat++;
                            fat_sector += p_vol->bpb.sectors_per_FAT;
                        } else {
                        check3:;
                            if (err != 0) {
                                return err;
                            }
                        }
                    }
                } while (err != 0);

                VFiPFCACHE_UpdateModifiedSector(*pp_page);
            } else {
                if (fat_sector + 1 != (*pp_page)->sector + (((*pp_page)->p_buf - (*pp_page)->buffer) >> p_vol->bpb.log2_bytes_per_sector)) {
                    (*pp_page)->p_buf += p_vol->bpb.bytes_per_sector;
                    VFiPFCACHE_UpdateModifiedSector(*pp_page);
                }
            }

            (*pp_page)->p_buf[0] = ((*pp_page)->p_buf[0] & 0xF0) | (u8)(value >> 8);
        } else {
            (*pp_page)->p_buf[offset_in_sector + 1] = (u8)((value >> 8) | ((*pp_page)->p_buf[offset_in_sector + 1] & 0xF0));
        }
    }

    return err;
}

// TODO: clean up - body adapted from the ogws pf_cache.c donor; give variables real names
s32 VFiPFCACHE_DoWriteNumSectorAndFreeIfNeeded(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE** pp_head, const u8* p_buf, u32 sector, u32 num_sector, u32* p_num_success) {
    struct PF_CACHE_PAGE* p_page;
    s32 err;
    u32 num_rest_sector;
    u8* p_sbuf;
    u8* p_ebuf;

    p_page = NULL;
    num_rest_sector = num_sector;
    *p_num_success = 0;

    do {
        p_page = VFiPFCACHE_SearchForUsedPage(p_vol, pp_head, p_page);

        if (p_page != NULL && p_page->sector != 0xFFFFFFFF) {
            if (p_page->sector <= sector && p_page->sector + p_page->size >= sector + num_sector) {
                VFipf_memcpy(&p_page->buffer[(sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector], (void*)p_buf, num_sector << p_vol->bpb.log2_bytes_per_sector);
                *p_num_success += num_rest_sector;
                num_rest_sector = 0;
                p_page->stat |= 2;
                p_sbuf = &p_page->buffer[(sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector];
                p_ebuf = p_sbuf + ((num_sector - 1) << p_vol->bpb.log2_bytes_per_sector);
                if (!p_page->p_mod_sbuf) {
                    p_page->p_mod_sbuf = p_sbuf;
                    p_page->p_mod_ebuf = p_ebuf;
                } else if (p_sbuf < p_page->p_mod_sbuf) {
                    p_page->p_mod_sbuf = p_sbuf;
                } else if (p_page->p_mod_ebuf < p_ebuf) {
                    p_page->p_mod_ebuf = p_ebuf;
                }
            } else if (p_page->sector >= sector && p_page->sector + p_page->size <= sector + num_sector) {
                VFipf_memcpy(p_page->buffer, (void*)&p_buf[(p_page->sector - sector) << p_vol->bpb.log2_bytes_per_sector], p_page->size << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size;
                *p_num_success += p_page->size;
                p_page->stat |= 2;
                p_page->p_mod_sbuf = p_page->buffer;
                p_page->p_mod_ebuf = &p_page->buffer[(p_page->size - 1) << p_vol->bpb.log2_bytes_per_sector];
            } else if (p_page->sector > sector && p_page->sector < sector + num_sector && p_page->sector + p_page->size >= sector + num_sector) {
                VFipf_memcpy(p_page->buffer, (void*)&p_buf[(p_page->sector - sector) << p_vol->bpb.log2_bytes_per_sector], (p_page->size - ((p_page->sector + p_page->size) - (sector + num_sector))) << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size - ((p_page->sector + p_page->size) - (sector + num_sector));
                *p_num_success += p_page->size - ((p_page->sector + p_page->size) - (sector + num_sector));
                p_page->stat |= 2;
                p_ebuf = &p_page->buffer[(p_page->size - ((p_page->sector + p_page->size) - (sector + num_sector)) - 1) << p_vol->bpb.log2_bytes_per_sector];
                p_page->p_mod_sbuf = p_page->buffer;
                if (!p_page->p_mod_ebuf || p_page->p_mod_ebuf < p_ebuf) {
                    p_page->p_mod_ebuf = p_ebuf;
                }
            } else if (p_page->sector < sector && p_page->sector + p_page->size > sector && p_page->sector + p_page->size <= sector + num_sector) {
                VFipf_memcpy(&p_page->buffer[(sector - p_page->sector) << p_vol->bpb.log2_bytes_per_sector], (void*)p_buf, (p_page->size - (sector - p_page->sector)) << p_vol->bpb.log2_bytes_per_sector);
                num_rest_sector -= p_page->size - (sector - p_page->sector);
                *p_num_success += p_page->size - (sector - p_page->sector);
                p_page->stat |= 2;
                p_sbuf = &p_page->buffer[(p_page->size - (sector - p_page->sector) - 1) << p_vol->bpb.log2_bytes_per_sector];
                if (!p_page->p_mod_sbuf || p_sbuf < p_page->p_mod_sbuf) {
                    p_page->p_mod_sbuf = p_sbuf;
                }
                p_page->p_mod_ebuf = &p_page->buffer[(p_page->size - 1) << p_vol->bpb.log2_bytes_per_sector];
            }
        }
    } while (p_page && num_rest_sector);

    if (num_rest_sector != 0 || (p_vol->cache.mode & 1) != 0) {
        err = VFiPFDRV_lwrite(p_vol, p_buf, sector, num_sector, p_num_success);
        if (err) {
            return err;
        }
        if (dCommon_FlushFromVol(p_vol, 1)) {
            return 17;
        }
    }

    if ((p_vol->cache.mode & 1) != 0 && num_sector != num_rest_sector) {
        VFiPFCACHE_ClearModified(p_vol, p_vol->cache.p_current_data);
    }

    return 0;
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_fclose(struct PF_FILE* p_file) {
    struct PF_VOLUME* p_vol;
    s32 err;

    if ((u32)&lbl_8053B248 > (u32)p_file || (u32)&lbl_8053B248 + 0x27FB8 < (u32)p_file) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    err = VFiPFVOL_CheckForRead(p_vol);
    if (err) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    if (VFiPFDRV_IsWProtected(p_vol) && p_file->open_mode != 2) {
        return 11;
    }

    if (!p_file || !p_file->p_sfd || (p_file->stat & 1) == 0 || (p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }

    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    p_vol->cache.signature = p_file;

    if (p_file->p_sfd->num_handlers - 1 <= 0 && (p_file->p_sfd->dir_entry.attr & 0x19) == 0 && !VFiPFDRV_IsWProtected(p_vol) && ((p_file->p_sfd->stat & 4) || (p_vol->file_config & 1) != 1)) {
        err = VFiPFENT_updateEntry(&p_file->p_sfd->dir_entry, 1);
    }

    if (p_file->lock_count > 0) {
        if (p_file->p_sfd->lock.mode & 1) {
            p_file->p_sfd->lock.count -= p_file->lock_count;
            p_file->lock_count = 0;
            if (p_file->p_sfd->lock.count == 0) {
                VFiPF_UnLockFile(p_file);
            }
            p_file->p_sfd->lock.mode &= ~3;
        } else if (p_file->p_sfd->lock.owner != p_file) {
            err = 25;
        } else {
            p_file->p_sfd->lock.count = 0;
            p_file->lock_count = 0;
            p_file->p_sfd->lock.owner = NULL;
            VFiPF_UnLockFile(p_file);
            p_file->p_sfd->lock.mode &= ~3;
        }
    }

    if (err) {
        lbl_8053B248.last_error = err;
        p_file->p_sfd->ffd.p_vol->last_error = err;
        p_file->last_error = err;
    } else {
        if (p_vol->cache.mode & 2) {
            err = VFiPFCACHE_FlushFATCache(p_vol);
            if (err) {
                lbl_8053B248.last_error = err;
                p_file->p_sfd->ffd.p_vol->last_error = err;
                p_file->last_error = err;
            } else {
                err = VFiPFCACHE_FlushDataCacheSpecific(p_vol, p_file);
                if (err) {
                    lbl_8053B248.last_error = err;
                    p_file->p_sfd->ffd.p_vol->last_error = err;
                    p_file->last_error = err;
                }
            }
        }
        if (err == 0) {
            VFiPFFILE_ReleaseSFD(p_file->p_sfd);
            VFiPFFILE_ReleaseUFD(p_file);
            p_vol->num_opened_files--;
        }
    }

    p_vol->cache.signature = NULL;
    return err;
}

#define VFiPFFAT_AllocateChain VFiPFFAT_AllocateChain_inl
// TODO: clean up - inline helper adapted from the ogws pf_fat.c donor (static + inlined in retail)
static inline s32 VFiPFFAT_AllocateChain_inl(PF_FFD* p_ffd, u32 chain_len, u32 chain_index, u32* p_chain_start, u32* p_last_allocated) {
    s32 err;

    err = VFiPFFAT_DoAllocateChain(p_ffd, chain_len, chain_index, p_chain_start, p_last_allocated);
    if (err) {
        if (*p_chain_start != -1) {
            VFiPFFAT_FreeChain(p_ffd, *p_chain_start, chain_index, -1);
        }
        *p_chain_start = -1;
        *p_last_allocated = -1;
        return err;
    }
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_fat.c donor; give variables real names
s32 VFiPFFAT_GetClusterInChain(struct PF_FFD* p_ffd, u32 chain_index, u32 mode, u32 num_cluster, u32* locate_start, u32* locate_end) {
    s32 err;
    u32 bad;
    u32 eoc1;
    u32 current_cluster;
    u32 next_cluster;
    u32 trace_cnt;
    u32 append_cnt;
    u32 search_index;
    u32* p_chain_start;
    u32 chain_start;
    u32 check_use;
    struct PF_CACHE_PAGE* p_page;

    p_page = 0;
    bad = lbl_804169B0[p_ffd->p_vol->bpb.fat_type].bad;
    eoc1 = lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc1;
    *locate_end = -1;
    *locate_start = -1;

    if (p_ffd->last_access_cluster.chain_index != 0 && p_ffd->last_access_cluster.chain_index <= chain_index) {
        chain_start = p_ffd->last_access_cluster.cluster;
        p_chain_start = &chain_start;
        trace_cnt = chain_index - p_ffd->last_access_cluster.chain_index;
        search_index = p_ffd->last_access_cluster.chain_index + 1;
    } else {
        p_chain_start = p_ffd->p_start_cluster;
        trace_cnt = chain_index;
        search_index = 1;
    }

    current_cluster = *p_chain_start;
    next_cluster = *p_chain_start;

    if (mode == 2) {
        if (trace_cnt != 0 && num_cluster != 0) {
            trace_cnt += num_cluster - 1;
        } else {
            trace_cnt = num_cluster;
        }
        append_cnt = trace_cnt;
        if (p_ffd->last_cluster.num_last_cluster != 0) {
            trace_cnt = 0;
            append_cnt = p_ffd->last_cluster.max_chain_index + num_cluster - chain_index;
            current_cluster = p_ffd->last_cluster.num_last_cluster;
            next_cluster = lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2;
            search_index = p_ffd->last_cluster.max_chain_index + 1;
        }
    } else {
        if (mode == 1 && current_cluster == 0) {
            trace_cnt++;
        }
        append_cnt = trace_cnt;
    }

    if (trace_cnt != 0) {
        err = VFiPFFAT_ReadFATSector(p_ffd->p_vol, &p_page, current_cluster);
        if (err) {
            return err;
        }
        p_page->option = 0;
        check_use = 1;

        while (trace_cnt-- != 0 && current_cluster < bad) {
            if (current_cluster != 0) {
                err = VFiPFFAT_ReadClusterPage(p_ffd, current_cluster, search_index, &next_cluster, &check_use, &p_page);
                if (err != 0 && next_cluster != (u32)-1) {
                    return err;
                }
            } else {
                search_index--;
                next_cluster = lbl_804169B0[p_ffd->p_vol->bpb.fat_type].eoc2;
            }

            if ((next_cluster < 2 || next_cluster >= (p_ffd->p_vol->bpb.num_clusters + 2)) && next_cluster < eoc1) {
                return 14;
            }

            if (mode != 0 && next_cluster >= eoc1) {
                break;
            }

            current_cluster = next_cluster;
            search_index++;
        }
        append_cnt = trace_cnt;
    }

    if (mode != 0 && next_cluster >= eoc1) {
        *locate_start = 0;
        err = VFiPFFAT_AllocateChain(p_ffd, append_cnt + 1, search_index, locate_start, &next_cluster);
        if (err) {
            return err;
        }
        if (next_cluster == -1) {
            return 6;
        }
        if (*p_chain_start == 0) {
            *p_chain_start = *locate_start;
        } else {
            err = VFiPFFAT_WriteCluster(p_ffd, current_cluster, search_index - 1, *locate_start, 1);
            if (err) {
                return err;
            }
        }
        current_cluster = next_cluster;
    }

    *locate_end = current_cluster;
    return 0;
}

#define VFiPFFAT_UpdateFATEntry VFiPFFAT_UpdateFATEntry_inl
// TODO: clean up - inline helper adapted from the ogws pf_fat.c donor (static + inlined in retail)
static inline s32 VFiPFFAT_UpdateFATEntry_inl(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE* p_page) {
    s32 err;

    err = 0;
    if ((p_page->stat & 2) == 2) {
        err = VFiPFCACHE_WriteFATPage(p_vol, p_page);
    }
    return err;
}

#define VFiPFFAT_RefreshFSINFO VFiPFFAT_RefreshFSINFO_inl
// TODO: clean up - inline helper adapted from the ogws pf_fat.c donor (static + inlined in retail)
static inline s32 VFiPFFAT_RefreshFSINFO_inl(PF_VOLUME* p_vol) {
    s32 err;

    err = 0;
    if (p_vol->bpb.fat_type != FAT_32) {
        return 12;
    }
    if ((p_vol->fsi_flag & 2) == 0) {
        return 36;
    } else if ((p_vol->fsi_flag & 4) != 0) {
        err = VFiPFDRV_StoreFreeCountToFSINFO(p_vol);
    }
    return err;
}

// TODO: clean up - body adapted from the ogws pf_fat.c donor; give variables real names
s32 VFiPFFAT_DoAllocateChain(struct PF_FFD* p_ffd, u32 chain_len, u32 chain_index, u32* p_chain_start, u32* p_last_allocated) {
    struct PF_VOLUME* p_vol;
    u32 eoc2;
    enum FatType fat_type;
    u32 first_allocated_cluster;
    u32 last_allocated_cluster;
    u32 start_cluster;
    s32 err;
    struct PF_CACHE_PAGE* p_page;

    s32 i;

    p_vol = p_ffd->p_vol;
    fat_type = p_vol->bpb.fat_type;
    eoc2 = lbl_804169B0[fat_type].eoc2;
    *p_chain_start = -1;
    *p_last_allocated = -1;
    last_allocated_cluster = -1;

    err = VFiPFFAT_SearchForNumFreeClusters(p_vol, p_vol->last_free_cluster, -1, chain_len, &first_allocated_cluster, &last_allocated_cluster);
    if (err) {
        return err;
    }
    if (first_allocated_cluster == -1) {
        return 0;
    }

    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, first_allocated_cluster);
    if (err) {
        return err;
    }

    p_page->option = 0;
    for (i = first_allocated_cluster; i < last_allocated_cluster; i++) {
        err = VFiPFFAT_WriteClusterPage(p_ffd, i, chain_index, i + 1, 1, &p_page);
        if (err) {
            return err;
        }
        if ((p_vol->fsi_flag & 4) && p_vol->num_free_clusters != -1 && p_vol->num_free_clusters != 0) {
            if (p_vol->bpb.fat_type != FAT_32 || last_allocated_cluster != p_vol->bpb.root_dir_cluster) {
                p_vol->num_free_clusters--;
            }
        }
        if (*p_chain_start == -1) {
            *p_chain_start = i;
        }
        *p_last_allocated = i;
        chain_index++;
    }

    if (last_allocated_cluster != -1) {
        err = VFiPFFAT_WriteClusterPage(p_ffd, last_allocated_cluster, chain_index, eoc2, 1, &p_page);
        if (err) {
            return err;
        }
        if (*p_chain_start == -1) {
            *p_chain_start = i;
        }
        *p_last_allocated = i;
        if (p_vol->num_free_clusters != -1 && p_vol->num_free_clusters != 0) {
            if (p_vol->bpb.fat_type != FAT_32 || last_allocated_cluster != p_vol->bpb.root_dir_cluster) {
                p_vol->num_free_clusters--;
            }
        }
    }

    p_vol->last_free_cluster = last_allocated_cluster + 1;
    p_ffd->last_cluster.num_last_cluster = last_allocated_cluster;
    p_ffd->last_cluster.max_chain_index = chain_index;
    *p_last_allocated = last_allocated_cluster;

    err = VFiPFFAT_UpdateFATEntry(p_vol, p_page);
    if (err != 0) {
        return err;
    }

    if (p_vol->bpb.fat_type == FAT_32 && (p_vol->fsi_flag & 2)) {
        if (VFiPFFAT_RefreshFSINFO(p_vol)) {
            p_vol->num_free_clusters = -1;
            p_vol->fsi_flag &= ~4;
        }
    }
    return 0;
}

#define VFiPFPATH_UNI_ConvertFWchar VFiPFPATH_UNI_ConvertFWchar_inl
// TODO: clean up - inline helper adapted from the ogws pf_path.c donor (static + inlined in retail)
static inline u32 VFiPFPATH_UNI_ConvertFWchar_inl(u16 src, u16* dst) {
    if (0xFF41 <= src && src <= 0xFF5A) {
        *dst = src - 0x20;
        return 1;
    } else {
        return 0;
    }
}

#define VFiPFPATH_OEM_ConvertFWchar VFiPFPATH_OEM_ConvertFWchar_inl
// TODO: clean up - inline helper adapted from the ogws pf_path.c donor (static + inlined in retail)
static inline u32 VFiPFPATH_OEM_ConvertFWchar_inl(const s8* src, u16* dst) {
    lbl_8053B248.codeset.oem2unicode(src, dst);
    if (VFiPFPATH_UNI_ConvertFWchar(*dst, dst) == 1) {
        lbl_8053B248.codeset.unicode2oem(dst, (s8*)dst);
        *dst = (u16)(*dst);
        return 1;
    }
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
u16 VFiPFPATH_GetNextCharOfPattern(struct PF_STR* p_pattern, u32 is_long_name) {
    u16 twc;
    u16 wc;
    u16 tmp_wc;
    s8 pattern[3];

    if (p_pattern->code_mode == 1) {
        pattern[0] = *p_pattern->p_head++;
        pattern[1] = 0;

        if (pattern[0] == 0 || p_pattern->p_tail < p_pattern->p_head) {
            return 0;
        }

        if (lbl_8053B248.codeset.is_oem_mb_char(pattern[0], 1) != 0) {
            pattern[1] = *p_pattern->p_head++;
            twc = ((u8)pattern[0] << 8) + (u8)pattern[1];
        } else {
            twc = pattern[0];
        }

        if (is_long_name != 0) {
            lbl_8053B248.codeset.oem2unicode(pattern, &twc);
        }
    } else {
        pattern[0] = *(u16*)p_pattern->p_head;
        pattern[1] = (s8)((*(u16*)p_pattern->p_head) >> 8);
        p_pattern->p_head += 2;
        pattern[2] = 0;

        if ((pattern[0] == 0 && pattern[1] == 0) || p_pattern->p_tail < p_pattern->p_head) {
            return 0;
        }

        twc = ((u8)pattern[1] << 8) + (u8)pattern[0];

        if (is_long_name == 0) {
            lbl_8053B248.codeset.unicode2oem(&twc, (s8*)&wc);
            if (lbl_8053B248.codeset.is_oem_mb_char(wc >> 8, 1) != 0) {
                twc = wc;
            } else {
                twc = pattern[0];
            }
        }
    }

    twc = (twc >= 0x61 && twc <= 0x7A) ? twc - 0x20 : twc;

    if (is_long_name != 0) {
        if (VFiPFPATH_UNI_ConvertFWchar(twc, &tmp_wc) == 1) {
            twc = tmp_wc;
        }
    } else {
        if (VFiPFPATH_OEM_ConvertFWchar((const s8*)&twc, &tmp_wc) == 1) {
            twc = tmp_wc;
        }
    }

    return twc;
}

// TODO: clean up - body adapted from the ogws pf_entry.c donor; give variables real names
s32 VFiPFENT_getEntry(struct PF_DIR_ENT* p_ent, struct PF_ENT_ITER* p_iter, struct PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted, u32* logical_index) {
    s32 err;
    s32 is_match;
    u32 is_valid;
    u8 attr;
    s32 lengthName;
    s8 filename[13];

    attr = p_iter->buf[11];
    is_valid = attr & 0xF;

    if ((s32)is_valid == 0xF) {
        is_match = 1;
    } else {
        if (VFiPFENT_compareAttr(attr, attr_required, attr_unwanted) == 0) {
            is_match = 1;
        } else {
            if ((attr & 8) != 0) {
                p_ent->num_entry_LFNs = 0;
                p_ent->long_name[0] = 0;
            }

            VFiPFPATH_getShortName((s8*)p_ent->short_name, p_iter->buf, p_iter->buf[11]);
            if (p_ent->short_name[0] == 5) {
                p_ent->short_name[0] = 0xE5;
            }

            is_match = VFiPFENT_compareEntryName(p_ent, p_pattern, attr);

            if (is_match == 1) {
                (*logical_index)++;
            }
        }
    }

    if (is_match == 1) {
        if ((s32)is_valid == 0xF) {
            if (VFiPFENT_LoadLFNEntryFieldsFromBuf(p_ent, p_iter->buf) != 0) {
                p_ent->num_entry_LFNs = 0;
                p_ent->long_name[0] = 0;
            }
        } else {
            p_ent->num_entry_LFNs = 0;
            p_ent->long_name[0] = 0;
        }
        return -1;
    }

    if (p_ent->num_entry_LFNs == 0 && (p_iter->buf[12] & 0x18) != 0) {
        u16 i;
        u8 sum;
        u8 sum_buf[16];

        VFiPFPATH_getLongNameformShortName((s8*)p_ent->short_name, filename, p_iter->buf[12]);
        lengthName = VFiPFPATH_transformInUnicode((u16*)p_ent->long_name, filename);

        p_ent->num_entry_LFNs = (lengthName / 13) + (lengthName % 13 != 0);

        VFiPFPATH_putShortName(sum_buf, (s8*)p_ent->short_name, 0);
        sum = 0;
        for (i = 0; i < 11; i++) {
            sum = (sum >> 1) + ((sum & 1) ? 0x80 : 0) + sum_buf[i];
        }
        p_ent->check_sum = sum;
        p_ent->ordinal = 1;
    }

    p_ent->attr = p_iter->buf[11];
    p_ent->small_letter_flag = p_iter->buf[12];
    p_ent->create_time_ms = p_iter->buf[13];
    p_ent->create_time = SWAP16(*(u16*)&p_iter->buf[14]);
    p_ent->create_date = SWAP16(*(u16*)&p_iter->buf[16]);
    p_ent->access_date = SWAP16(*(u16*)&p_iter->buf[18]);
    p_ent->modify_time = SWAP16(*(u16*)&p_iter->buf[22]);
    p_ent->modify_date = SWAP16(*(u16*)&p_iter->buf[24]);
    p_ent->file_size = SWAP32(*(u32*)&p_iter->buf[28]);

    p_ent->start_cluster = ((SWAP16(*(u16*)&p_iter->buf[20])) << 16) | ((u16)(SWAP16(*(u16*)&p_iter->buf[26])));

    p_ent->entry_sector = p_iter->sector;
    p_ent->entry_offset = p_iter->offset;

    if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 0) {
        p_ent->start_cluster = 1;
    }
    return 0;
}

#define VFiPFFAT_ReadFATEntryPage VFiPFFAT_ReadFATEntryPage_inl
// TODO: clean up - inline helper adapted from the ogws pf_fat.c donor (static + inlined in retail)
static inline s32 VFiPFFAT_ReadFATEntryPage_inl(struct PF_VOLUME* p_vol, u32 cluster, u32* p_value, struct PF_CACHE_PAGE** p_page) {
    s32 err;

    err = 0xf;
    switch (p_vol->bpb.fat_type) {
        case FAT_12:
            return VFiPFFAT12_ReadFATEntryPage(p_vol, (u16)cluster, p_value, p_page);
        case FAT_16:
            return VFiPFFAT16_ReadFATEntryPage(p_vol, cluster, p_value, p_page);
        case FAT_32:
            return VFiPFFAT32_ReadFATEntryPage(p_vol, cluster, p_value, p_page);
        default:
            break;
    }
    return err;
}

// TODO: clean up - body adapted from the ogws pf_fat.c donor; give variables real names
s32 VFiPFFAT_FreeChain(struct PF_FFD* p_ffd, u32 start_cluster, u32 chain_index, u32 size) {
    s32 err;
    struct PF_VOLUME* p_vol;
    u32 eoc1;
    u32 next_cluster;
    u32 file_size;
    u32 clst_size;
    struct PF_CACHE_PAGE* p_page;
    u32 sector;

    u32 current_cluster;
    u32 save_start_cluster;
    u32 save_num_clusters;

    p_vol = p_ffd->p_vol;
    if (p_vol == NULL) {
        return 10;
    }
    if ((start_cluster < 2 || start_cluster >= p_vol->bpb.num_clusters + 2) && start_cluster != 0) {
        return 14;
    }
    if (start_cluster == 0) {
        return 0;
    }

    eoc1 = lbl_804169B0[p_vol->bpb.fat_type].eoc1;
    if (size != 0) {
        file_size = size;
        clst_size = p_vol->bpb.bytes_per_sector << p_vol->bpb.log2_sectors_per_cluster;
    } else {
        return 0;
    }

    err = VFiPFFAT_ReadFATSector(p_vol, &p_page, start_cluster);
    if (err) {
        return err;
    }
    p_page->option = 1;

    current_cluster = start_cluster;
    next_cluster = start_cluster;
    save_start_cluster = start_cluster;
    save_num_clusters = 1;

    while (current_cluster < eoc1) {
        if (size != 0 && file_size == 0) {
            break;
        }
        sector = p_page->sector;
        err = VFiPFFAT_ReadFATEntryPage(p_vol, current_cluster, &next_cluster, &p_page);
        if (err) {
            return err;
        }
        if (next_cluster == 0) {
            err = VFiPFFAT_UpdateFATEntry(p_vol, p_page);
            if (err) {
                return err;
            }
            return 0;
        }

        if (sector != p_page->sector) {
            err = VFiPFFAT_ReadFATSector(p_vol, &p_page, current_cluster);
            if (err) {
                return err;
            }
        }

        if (chain_index != 0xFFFFFFFF) {
            err = VFiPFFAT_WriteClusterPage(p_ffd, current_cluster, chain_index, 0, 1, &p_page);
            chain_index++;
        } else {
            // err = VFiPFFAT_WriteFATEntryPage(p_vol, current_cluster, 0, &p_page);
            switch (p_vol->bpb.fat_type) {
                case FAT_12:
                    err = VFiPFFAT12_WriteFATEntryPage(p_vol, (u16)current_cluster, 0, &p_page);
                    break;
                case FAT_16:
                    err = VFiPFFAT16_WriteFATEntryPage(p_vol, current_cluster, 0, &p_page);
                    break;
                case FAT_32:
                    err = VFiPFFAT32_WriteFATEntryPage(p_vol, current_cluster, 0, &p_page);
                    break;
                default:
                    err = 15;
                    break;
            }
        }
        if (err) {
            return err;
        }
        save_start_cluster = next_cluster;
        save_num_clusters = 1;

        if (size != 0 && file_size != 0) {
            if (clst_size >= file_size) {
                file_size = 0;
            } else {
                file_size -= clst_size;
            }
        }
        if (p_vol->num_free_clusters != -1) {
            p_vol->num_free_clusters++;
        }
        current_cluster = next_cluster;
    }

    err = VFiPFFAT_UpdateFATEntry(p_vol, p_page);
    if (err) {
        return err;
    }

    if (p_vol->bpb.fat_type == FAT_32 && (p_vol->fsi_flag & 2)) {
        if (VFiPFFAT_RefreshFSINFO(p_vol)) {
            p_vol->num_free_clusters = -1;
            p_vol->fsi_flag &= ~4;
        }
    }
    return 0;
}

#define VFiPFFAT_WriteFATEntry VFiPFFAT_WriteFATEntry_inl
// TODO: clean up - inline helper adapted from the ogws pf_fat.c donor (static + inlined in retail)
static inline s32 VFiPFFAT_WriteFATEntry_inl(struct PF_VOLUME* p_vol, u32 cluster, u32 value) {
    switch (p_vol->bpb.fat_type) {
        case FAT_12:
            if (value > 0xFFF) {
                return 16;
            }
            return VFiPFFAT12_WriteFATEntry(p_vol, (u16)cluster, (u16)value);
        case FAT_16:
            if (value > 0xFFFF) {
                return 16;
            }
            return VFiPFFAT16_WriteFATEntry(p_vol, cluster, value);
        case FAT_32:
            if (value > 0x0FFFFFFF) {
                return 16;
            }
            return VFiPFFAT32_WriteFATEntry(p_vol, cluster, value);
        default:
            break;
    }
    return 15;
}

// TODO: clean up - body adapted from the ogws pf_fat.c donor; give variables real names
s32 VFiPFFAT_InitFATRegion(struct PF_VOLUME* p_vol) {
    u32 sector;
    struct PF_CACHE_PAGE* p_page;
    s32 err;

    if (p_vol == NULL) {
        return 10;
    }
    if (p_vol->bpb.fat_type != FAT_12 && p_vol->bpb.fat_type != FAT_16 && p_vol->bpb.fat_type != FAT_32) {
        return 15;
    }
    err = VFiPFCACHE_AllocateFATPage(p_vol, -1, &p_page);
    if (err) {
        return err;
    }

    VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);
    for (sector = p_vol->bpb.num_reserved_sectors; sector < p_vol->bpb.first_root_dir_sector; sector++) {
        err = VFiPFCACHE_WriteFATSectorAndFreeIfNeeded(p_vol, p_page->p_buf, sector);
        if (err) {
            VFiPFCACHE_FreeFATPage(p_vol, p_page);
            return err;
        }
    }

    VFiPFCACHE_FreeFATPage(p_vol, p_page);

    err = VFiPFFAT_WriteFATEntry(p_vol, 0, p_vol->bpb.media | lbl_804169B0[p_vol->bpb.fat_type].fat0_mask);
    if (err) {
        return err;
    }
    err = VFiPFFAT_WriteFATEntry(p_vol, 1, lbl_804169B0[p_vol->bpb.fat_type].fat1);
    if (err) {
        return err;
    }
    err = VFiPFCACHE_FlushFATCache(p_vol);
    if (err) {
        return err;
    }
    return 0;
}

#define VFiPFFILE_Cursor_SetPosition VFiPFFILE_Cursor_SetPosition_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline void VFiPFFILE_Cursor_SetPosition_inl(struct PF_FILE* p_file, u32 pos) {
    struct PF_VOLUME* p_vol;
    u32 pre_sec_off;
    u32 post_sec_off;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    pre_sec_off = (p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector) + ((p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    post_sec_off = (pos >> p_vol->bpb.log2_bytes_per_sector) + ((pos & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    if (pre_sec_off != post_sec_off) {
        p_file->cursor.sector = -1;
    }

    p_file->cursor.position = pos;
    VFiPFFILE_Cursor_Recalc(p_file);
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_Cursor_ReadHeadSector(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 max_readable_size;
    u32 success_size;

    *p_size_read = 0;
    if (p_file->cursor.offset_in_sector == 0) {
        return 0;
    }

    max_readable_size = p_vol->bpb.bytes_per_sector - p_file->cursor.offset_in_sector;
    if (size > max_readable_size) {
        size = max_readable_size;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        if (size < max_readable_size) {
            return 0;
        }
    }

    if (p_file->cursor.sector == -1) {
        err = VFiPFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            VFiPFFILE_Cursor_SetPosition(p_file, p_file->p_sfd->dir_entry.file_size);
            return 28;
        }
        if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
            VFiPFFILE_Cursor_SetPosition(p_file, p_file->p_sfd->dir_entry.file_size);
            return 27;
        }
    }

    err = VFiPFSEC_ReadData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    VFiPFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    return 0;
}

#define VFiPFFILE_Cursor_Initialize VFiPFFILE_Cursor_Initialize_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline void VFiPFFILE_Cursor_Initialize_inl(struct PF_FILE* p_file) {
    p_file->cursor.sector = -1;
    VFiPFFILE_Cursor_SetPosition(p_file, 0);
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_fseek(struct PF_FILE* p_file, s32 lOffset, s32 nOrigin) {
    struct PF_VOLUME* p_vol;
    s32 err;
    u32 file_io;
    u32 wk_offset;

    if ((u32)&lbl_8053B248 > (u32)p_file || (u32)&lbl_8053B248 + 0x27FB8 < (u32)p_file) {
        lbl_8053B248.last_error = 10;
        return 10;
    }
    p_vol = (p_file == 0) ? (0) : (p_file->p_sfd->dir_entry.p_vol);
    if (p_vol == 0) {
        lbl_8053B248.last_error = 38;
        return 38;
    }
    err = VFiPFVOL_CheckForRead(p_vol);
    if (err) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if (((((!p_file) || (!p_file->p_sfd)) || ((p_file->stat & 1) == 0)) || ((p_file->p_sfd->stat & 1) == 0)) || ((p_file->p_sfd->stat & 2) == 0)) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }
    if (((p_file->p_sfd->stat & 1) == 0) || ((p_file->p_sfd->stat & 2) == 0)) {
        lbl_8053B248.last_error = 38;
        p_vol->last_error = 38;
        return 38;
    }
    switch (nOrigin) {
        case 1:
            file_io = p_file->cursor.position;
            break;
        case 0:
            file_io = 0;
            break;
        case 2:
            file_io = p_file->p_sfd->dir_entry.file_size;
            break;
        default:
            lbl_8053B248.last_error = 10;
            p_file->p_sfd->ffd.p_vol->last_error = 10;
            p_file->last_error = 10;
            return 10;
    }

    if (lOffset & 0x80000000) {
        wk_offset = ((~lOffset) & 0x7FFFFFFF) + 1;
        if (file_io < wk_offset) {
            lbl_8053B248.last_error = 10;
            p_file->p_sfd->ffd.p_vol->last_error = 10;
            p_file->last_error = 10;
            return 10;
        }
        file_io -= wk_offset;
    } else {
        if (((u32)lOffset) > (0xFFFFFFFF - file_io)) {
            lbl_8053B248.last_error = 37;
            p_file->p_sfd->ffd.p_vol->last_error = 37;
            p_file->last_error = 37;
            return 37;
        }
        file_io += lOffset;
    }
    VFiPFFILE_Cursor_Initialize(p_file);
    VFiPFFILE_Cursor_SetPosition(p_file, file_io);
    return err;
}

// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
s32 VFiPFPATH_cmpNameImpl(const s8* sName, const s8* sPattern, u32* p_is_end) {
    s32 pw;
    s32 nw;
    s32 ret;
    u16 p;
    u16 n;
    u16 tp;
    u16 tn;

    while (*sPattern != '\0') {
        pw = lbl_8053B248.codeset.oem_char_width(sPattern);
        nw = lbl_8053B248.codeset.oem_char_width(sName);

        p = (pw == 1) ? (VFipf_toupper(*sPattern)) : ((u16)VFiPF_GET_LE_U16((const u8*)sPattern));
        n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));

        if (pw == 2 && VFiPFPATH_OEM_ConvertFWchar(sPattern, &tp) == 1) {
            p = tp;
        }

        if (nw == 2 && VFiPFPATH_OEM_ConvertFWchar(sName, &tn) == 1) {
            n = tn;
        }

        sPattern += pw;

        switch (p) {
            case '?': {
                if (n == 0) {
                    return 1;
                }
                break;
            }
            case '*': {
                do {
                    pw = lbl_8053B248.codeset.oem_char_width(sPattern);
                    p = (pw == 1) ? (VFipf_toupper(*sPattern)) : ((u16)VFiPF_GET_LE_U16((const u8*)sPattern));

                    sPattern += pw;

                    if (p == '?') {
                        if (n == 0) {
                            return 1;
                        }
                        sName += nw;
                        nw = lbl_8053B248.codeset.oem_char_width(sName);
                        n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));
                    }
                } while (p == '?' || p == '*');

                if (p == 0) {
                    return 0;
                }

                while (n != 0) {
                    sName += nw;
                    if (n == p) {
                        ret = VFiPFPATH_cmpNameImpl(sName, sPattern, p_is_end);
                        if (ret == 0) {
                            return 0;
                        }
                        if (*p_is_end != 0) {
                            return ret;
                        }
                    }

                    nw = lbl_8053B248.codeset.oem_char_width(sName);
                    n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));
                }

                if (*sName == '\0' || *sPattern == '\0') {
                    *p_is_end = 1;
                }
            }

            default: {
                if (n != p) {
                    return 1;
                }
                break;
            }
        }

        sName += nw;
    }

    return *sName != '\0';
}

#define VFiPFFILE_Cursor_MoveToEnd VFiPFFILE_Cursor_MoveToEnd_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline void VFiPFFILE_Cursor_MoveToEnd_inl(struct PF_FILE* p_file) {
    VFiPFFILE_Cursor_SetPosition(p_file, p_file->p_sfd->dir_entry.file_size);
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_Cursor_WriteTailSector(struct PF_VOLUME* p_vol, struct PF_FILE* p_file, u8* p_buf, u32 size, u32 append_size, u32* p_size_write) {
    s32 err;
    u32 sector;
    u32 success_size;

    *p_size_write = 0;
    if (size == 0) {
        return 0;
    }

    if (size > p_vol->bpb.bytes_per_sector - p_file->cursor.offset_in_sector || size > p_vol->bpb.bytes_per_sector) {
        return 26;
    }

    if (append_size != 0) {
        err = VFiPFCLUSTER_AppendCluster(p_file, append_size, &size, &sector);
        if (err) {
            return err;
        }
        if (size == 0) {
            return 0;
        }
        p_file->cursor.sector = sector;
    } else if (p_file->cursor.sector == -1) {
        err = VFiPFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            VFiPFFILE_Cursor_MoveToEnd(p_file);
            return 28;
        }
    }

    err = VFiPFSEC_WriteData(p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }

    *p_size_write = success_size;
    VFiPFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);

    return 0;
}

#define VFiPFVOL_FinalizeCurrentDir VFiPFVOL_FinalizeCurrentDir_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_FinalizeCurrentDir_inl(struct PF_VOLUME* p_vol) {
    u32 i;

    if ((p_vol->flags & 2) == 0) {
        return 9;
    }
    for (i = 0; i < 1; i++) {
        p_vol->current_dir[i].stat = 0;
    }

    return 0;
}

#define VFiPFVOL_DoUnmountVolume VFiPFVOL_DoUnmountVolume_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_DoUnmountVolume_inl(struct PF_VOLUME* p_vol, u32 mode) {
    s32 err;

    err = VFiPFDRV_unmount(p_vol, mode);
    if (err) {
        return err;
    }

    VFiPFVOL_FinalizeCurrentDir(p_vol);
    p_vol->flags &= ~2u;
    return 0;
}

#define VFiPFVOL_UnmountVolumeByEject VFiPFVOL_UnmountVolumeByEject_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline void VFiPFVOL_UnmountVolumeByEject_inl(struct PF_VOLUME* p_vol) {
    VFiPFFILE_FinalizeAllFiles(p_vol);
    VFiPFDIR_FinalizeAllDirs(p_vol);
    VFiPFCACHE_FreeAllCaches(p_vol);
    VFiPFVOL_DoUnmountVolume(p_vol, 1);
    lbl_8053B248.num_mounted_volumes--;
}

#define VFiPFVOL_p_mount VFiPFVOL_p_mount_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_p_mount_inl(struct PF_VOLUME* p_vol) {
    s32 err;

    if ((p_vol->flags & 2) == 0) {
        err = VFiPFVOL_DoMountVolume(p_vol);
        if (err != 0) {
            return err;
        }

        p_vol->fsi_flag &= ~7;
        lbl_8053B248.num_mounted_volumes++;
    }
    return 0;
}

#define VFiPFVOL_CheckMediaInsert VFiPFVOL_CheckMediaInsert_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_CheckMediaInsert_inl(struct PF_VOLUME* p_vol) {
    s32 err;

    if (VFiPFDRV_IsInserted(p_vol) != 0) {
        if (VFiPFDRV_IsDetected(p_vol) != 0) {
            if ((p_vol->flags & 2) != 0) {
                VFiPFVOL_UnmountVolumeByEject(p_vol);
            }
            err = VFiPFVOL_p_mount(p_vol);
            if (err != 0) {
                return err;
            }
        }
    } else {
        if ((p_vol->flags & 2) != 0) {
            if (VFiPFDRV_IsDetected(p_vol) != 0) {
                VFiPFVOL_UnmountVolumeByEject(p_vol);
            }
            p_vol->flags &= ~2;
        }
    }
    return 0;
}

#define VFiPFVOL_CheckForRead VFiPFVOL_CheckForRead_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_CheckForRead_inl(struct PF_VOLUME* p_vol) {
    s32 err;

    if (p_vol == NULL) {
        return 10;
    }

    err = VFiPFVOL_CheckMediaInsert(p_vol);
    if (err != 0) {
        return err;
    }

    if (!(p_vol->flags & 2)) {
        return 9;
    }

    return 0;
}

#define VFiPFVOL_GetVolumeFromDrvChar VFiPFVOL_GetVolumeFromDrvChar_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline struct PF_VOLUME* VFiPFVOL_GetVolumeFromDrvChar_inl(s8 drv_char) {
    struct PF_VOLUME* p_vol;  // Present in DWARF but unused here.
    s16 vol_idx;

    vol_idx = VFipf_toupper(drv_char) - 'A';
    if (vol_idx < 0 || vol_idx >= 26) {
        return NULL;
    }

    return &lbl_8053B248.volumes[vol_idx];
}

// TODO: clean up - body adapted from the ogws pf_volume.c donor; give variables real names
s32 VFiPFVOL_getdev(s8 drv_char, struct PF_DEV_INF* dev_inf) {
    struct PF_VOLUME* p_vol;
    s32 err;

    p_vol = VFiPFVOL_GetVolumeFromDrvChar(drv_char);
    if (p_vol == NULL) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    if (dev_inf == NULL) {
        lbl_8053B248.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }

    err = VFiPFVOL_CheckForRead(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    dev_inf->bps = p_vol->bpb.bytes_per_sector;
    dev_inf->spc = p_vol->bpb.sectors_per_cluster;
    dev_inf->cls = p_vol->bpb.num_clusters;

    err = VFiPFFAT_CountFreeClusters(p_vol, &dev_inf->ecl);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    return 0;
}

#define VFiPFVOL_p_attach VFiPFVOL_p_attach_inl
// TODO: clean up - inline helper adapted from the ogws pf_volume.c donor (static + inlined in retail)
static inline s32 VFiPFVOL_p_attach_inl(struct PF_VOLUME* p_vol, struct PF_DRV_TBL* p_drv, s16 vol_idx) {
    s32 err;

    VFipf_memset(p_vol, 0, sizeof(struct PF_VOLUME));
    p_vol->p_part = p_drv->p_part;
    p_vol->drv_char = vol_idx + 'A';
    p_vol->tail_entry.tracker_size = 1;
    p_vol->tail_entry.tracker_bits = p_vol->tail_entry.tracker_buff;

    err = VFiPFDRV_init(p_vol);
    if (err != 0) {
        return err;
    }

    VFiPFCACHE_SetCache(p_vol, p_drv->cache->pages, p_drv->cache->buffers, p_drv->cache->num_fat_pages, p_drv->cache->num_data_pages);
    VFiPFCACHE_SetFATBufferSize(p_vol, p_drv->cache->num_fat_buf_size);
    VFiPFCACHE_SetDataBufferSize(p_vol, p_drv->cache->num_data_buf_size);
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_volume.c donor; give variables real names
s32 VFiPFVOL_attach(struct PF_DRV_TBL* p_drv) {
    s32 vol_idx;
    struct PF_VOLUME* p_vol;
    s32 err;

    if (p_drv == NULL || p_drv->cache->num_fat_pages < 1 || p_drv->cache->num_data_pages < 2 || p_drv->cache->pages == NULL || p_drv->cache->buffers == NULL || ((u32)p_drv->cache->pages & 3) != 0 || ((u32)p_drv->cache->buffers & 3) != 0) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    if (p_drv->cache->num_fat_buf_size == 0) {
        p_drv->cache->num_fat_buf_size = 1;
    }
    if (p_drv->cache->num_data_buf_size == 0) {
        p_drv->cache->num_data_buf_size = 1;
    }

    if (p_drv->cache->num_fat_pages / p_drv->cache->num_fat_buf_size < 1) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    if (p_drv->cache->num_data_pages / p_drv->cache->num_data_buf_size < 2) {
        lbl_8053B248.last_error = 10;
        return 10;
    }

    p_drv->stat = 0;
    p_drv->drive = 0;

    for (vol_idx = 0; vol_idx < 26; vol_idx++) {
        p_vol = &lbl_8053B248.volumes[vol_idx];
        if ((p_vol->flags & 1) == 0) {
            break;
        }
    }

    if (vol_idx < 0 || vol_idx >= 26 || lbl_8053B248.num_attached_drives < 0 || lbl_8053B248.num_attached_drives >= 26) {
        lbl_8053B248.last_error = 4;
        return 4;
    }

    p_vol->num_free_clusters = -1;
    p_vol->last_free_cluster = -1;

    err = VFiPFVOL_p_attach(p_vol, p_drv, vol_idx);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        return err;
    }

    p_vol->flags |= 1;
    p_drv->stat |= 1;
    p_vol->drv_char = vol_idx + 'A';
    p_drv->drive = vol_idx + 'A';

    lbl_8053B248.num_attached_drives++;

    err = VFiPFVOL_CheckMediaInsert(p_vol);
    if (err != 0) {
        lbl_8053B248.last_error = err;
        p_vol->last_error = err;
        return 0;
    }

    err = VFiPFDRV_IsInserted(p_vol);
    if (err != 0) {
        err = VFiPFVOL_p_mount(p_vol);
        if (err != 0) {
            lbl_8053B248.last_error = err;
            p_vol->last_error = err;
            return 0;
        }
        p_drv->stat |= 2;
    }

    return 0;
}

#define VFipdm_bpb_load_string VFipdm_bpb_load_string_inl
// TODO: clean up - inline helper adapted from the ogws pdm_bpb.c donor (static + inlined in retail)
static inline s32 VFipdm_bpb_load_string_inl(const u8* buf, u32 length, u8* p_string) {
    u32 i;
    if (buf == NULL || p_string == NULL || length == 0) {
        return 1;
    }
    for (i = 0; i < length; ++i) {
        p_string[i] = buf[i];
    }
    return 0;
}

#define VFipdm_bpb_calculate_specific_bpb_fields VFipdm_bpb_calculate_specific_bpb_fields_inl
// TODO: clean up - inline helper adapted from the ogws pdm_bpb.c donor (static + inlined in retail)
static inline void VFipdm_bpb_calculate_specific_bpb_fields_inl(PDM_BPB* p_bpb) {
    switch ((s32)p_bpb->fat_type) {
        case PDM_FAT_12:
        case PDM_FAT_16: {
            p_bpb->active_FAT_sector = p_bpb->num_reserved_sectors;
            p_bpb->num_active_FATs = p_bpb->num_FATs;
            p_bpb->first_root_dir_sector = p_bpb->num_reserved_sectors + (p_bpb->num_FATs * p_bpb->sectors_per_FAT);
        } break;
        case PDM_FAT_32: {
            p_bpb->first_root_dir_sector = p_bpb->first_data_sector + ((p_bpb->root_dir_cluster - 2) << p_bpb->log2_sectors_per_cluster);
            if (p_bpb->ext_flags & 0x80) {
                p_bpb->num_active_FATs = 1;
                p_bpb->active_FAT_sector = p_bpb->num_reserved_sectors + ((p_bpb->ext_flags & 0x7) * p_bpb->sectors_per_FAT);
            } else {
                p_bpb->num_active_FATs = p_bpb->num_FATs;
                p_bpb->active_FAT_sector = p_bpb->num_reserved_sectors;
            }
        }
    }
}

// TODO: clean up - body adapted from the ogws pdm_bpb.c donor; give variables real names
s32 VFipdm_bpb_get_bpb_information(u8* buf, struct PDM_BPB* p_bpb) {
    s32 result;
    int i;

    if (buf == 0 || p_bpb == 0) {
        return 1;
    }

    result = 0;

    VFipdm_bpb_load_string(buf, 3, p_bpb->jump_boot);
    VFipdm_bpb_load_string(buf + 3, 8, p_bpb->oem_name);

    p_bpb->bytes_per_sector = buf[0xB] | (buf[0xC] << 8);
    p_bpb->sectors_per_cluster = buf[0xD];
    p_bpb->num_reserved_sectors = buf[0xE] | (buf[0xF] << 8);
    p_bpb->num_FATs = buf[0x10];
    p_bpb->num_root_dir_entries = buf[0x11] | (buf[0x12] << 8);

    p_bpb->total_sectors16 = buf[0x13] | (buf[0x14] << 8);
    p_bpb->media = buf[0x15];
    p_bpb->sectors_per_FAT16 = buf[0x16] | (buf[0x17] << 8);
    p_bpb->sector_per_track = buf[0x18] | (buf[0x19] << 8);
    p_bpb->num_heads = buf[0x1A] | (buf[0x1B] << 8);
    p_bpb->num_hidden_sectors = buf[0x1C] | (buf[0x1D] << 8) | (buf[0x1E] << 16) | (buf[0x1F] << 24);
    p_bpb->total_sectors32 = buf[0x20] | (buf[0x21] << 8) | (buf[0x22] << 16) | (buf[0x23] << 24);

    p_bpb->total_sectors = (p_bpb->total_sectors16 == 0) ? p_bpb->total_sectors32 : (u32)p_bpb->total_sectors16;

    if (p_bpb->sectors_per_FAT16 == 0) {
        p_bpb->sectors_per_FAT = (p_bpb->sectors_per_FAT32 = buf[0x24] | (buf[0x25] << 8) | (buf[0x26] << 16) | (buf[0x27] << 24));
    } else {
        p_bpb->sectors_per_FAT = p_bpb->sectors_per_FAT16;
        p_bpb->sectors_per_FAT32 = 0;
    }

    VFipdm_bpb_calculate_common_bpb_fields(p_bpb);

    switch ((s32)p_bpb->fat_type) {
        case PDM_FAT_12:
        case PDM_FAT_16: {
            if (p_bpb->sectors_per_FAT16 == 0) {
                result = 4;
            }

            p_bpb->ext_flags = 0;
            p_bpb->fs_version = 0;
            p_bpb->root_dir_cluster = 0;
            p_bpb->fs_info_sector = 0;
            p_bpb->backup_boot_sector = 0;

            p_bpb->drive = buf[0x24];
            p_bpb->boot_sig = buf[0x26];
            p_bpb->vol_id = buf[0x27] | (buf[0x28] << 8) | (buf[0x29] << 16) | (buf[0x2A] << 24);

            VFipdm_bpb_load_string(buf + 0x2b, 11, p_bpb->vol_label);
            VFipdm_bpb_load_string(buf + 0x36, 8, p_bpb->fs_type);
        } break;
        case PDM_FAT_32: {
            if (p_bpb->total_sectors16 != 0 || p_bpb->sectors_per_FAT16 != 0) {
                result = 4;
            }

            p_bpb->ext_flags = buf[0x28] | (buf[0x29] << 8);
            p_bpb->fs_version = buf[0x2A] | (buf[0x2B] << 8);
            p_bpb->root_dir_cluster = buf[0x2C] | (buf[0x2D] << 8) | (buf[0x2E] << 16) | (buf[0x2F] << 24);
            p_bpb->fs_info_sector = (buf[0x31] << 8) | buf[0x30];
            p_bpb->backup_boot_sector = (buf[0x33] << 8) | buf[0x32];

            p_bpb->drive = buf[0x40];
            p_bpb->boot_sig = buf[0x42];
            p_bpb->vol_id = buf[0x43] | (buf[0x44] << 8) | (buf[0x45] << 16) | (buf[0x46] << 24);

            VFipdm_bpb_load_string(buf + 0x47, 11, p_bpb->vol_label);
            VFipdm_bpb_load_string(buf + 0x52, 8, p_bpb->fs_type);

            if (p_bpb->fs_version != 0) {
                result = 4;
            }
        } break;
        default:
            result = 4;
    }

    VFipdm_bpb_calculate_specific_bpb_fields(p_bpb);

    return result;
}

#define VFiPFENT_ITER_IsAtPhysicalEnd VFiPFENT_ITER_IsAtPhysicalEnd_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline u32 VFiPFENT_ITER_IsAtPhysicalEnd_inl(struct PF_ENT_ITER* p_iter) {
    return p_iter->sector == 0xFFFFFFFF;
}

#define VFiPFENT_ITER_LoadEntry VFiPFENT_ITER_LoadEntry_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline s32 VFiPFENT_ITER_LoadEntry_inl(struct PF_ENT_ITER* p_iter) {
    u32 success_size;
    s32 err;

    if (p_iter->sector == 0xFFFFFFFF) {
        return 0x10;
    }
    err = VFiPFSEC_ReadData(p_iter->p_vol, p_iter->buf, p_iter->sector, p_iter->offset, 0x20, &success_size, 0);
    if (success_size != 0x20) {
        return 0x11;
    }
    return err;
}

#define VFiPFENT_ITER_DoMoveTo VFiPFENT_ITER_DoMoveTo_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline s32 VFiPFENT_ITER_DoMoveTo_inl(struct PF_ENT_ITER* p_iter, u32 index, u32 may_allocate) {
    u32 prev_index;
    s32 err;

    prev_index = p_iter->index;
    p_iter->index = index;
    err = VFiPFENT_RecalcEntryIterator(p_iter, may_allocate);
    if (err) {
        p_iter->index = prev_index;
        VFiPFENT_RecalcEntryIterator(p_iter, 0);
    } else {
        err = VFiPFENT_ITER_LoadEntry(p_iter);
        // idk
        return err & ((-err | err) >> 31);
    }
    return err;
}

#define VFiPFENT_ITER_MoveTo VFiPFENT_ITER_MoveTo_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline s32 VFiPFENT_ITER_MoveTo_inl(struct PF_ENT_ITER* p_iter, u32 index, u32 may_allocate) {
    s32 err;

    if (p_iter->index != index || !VFiPFENT_ITER_IsAtPhysicalEnd(p_iter) || may_allocate == 0) {
        err = VFiPFENT_ITER_DoMoveTo(p_iter, index, may_allocate);
        if (err != 0) {
            return err;
        }
    }

    return 0;
}

#define VFiPFENT_ITER_Advance VFiPFENT_ITER_Advance_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline s32 VFiPFENT_ITER_Advance_inl(struct PF_ENT_ITER* p_iter, u32 may_allocate) {
    return VFiPFENT_ITER_MoveTo(p_iter, p_iter->index + 1, may_allocate);
}

// TODO: clean up - body adapted from the ogws pf_entry_iterator.c donor; give variables real names
s32 VFiPFENT_ITER_FindCluster(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, u32 cluster, u32* p_is_found) {
    u8 attr;
    s32 err;
    s32 lengthName;
    s8 filename[13];

    err = 0;
    if (p_iter == NULL || p_ent == NULL) {
        return 0xA;
    }

    *p_is_found = 0;
    p_ent->num_entry_LFNs = 0;
    p_ent->ordinal = 0;
    p_ent->check_sum = 0;

    while (!VFiPFENT_ITER_IsAtLogicalEnd(p_iter)) {
        if (err != 0) {
            return err;
        }

        if (p_iter->buf[0] == 0xE5) {
            p_ent->num_entry_LFNs = 0;
            p_ent->long_name[0] = 0;
        } else {
            attr = p_iter->buf[11];
            if ((attr & 0xF) == 0xF) {
                err = VFiPFENT_LoadLFNEntryFieldsFromBuf(p_ent, p_iter->buf);
                if (err != 0) {
                    p_ent->num_entry_LFNs = 0;
                    p_ent->long_name[0] = 0;
                }
            } else if ((attr & 0x8) != 0) {
                p_ent->num_entry_LFNs = 0;
                p_ent->long_name[0] = 0;
            } else if ((attr & 0x10) == 0) {
                p_ent->num_entry_LFNs = 0;
                p_ent->long_name[0] = 0;
            } else {
                if (cluster != ((((((u32)((u16*)p_iter->buf)[10] >> 8) & 0xFF) | (((u32)((u16*)p_iter->buf)[10] << 8) & 0xFF00)) << 16) | ((((u32)((u16*)p_iter->buf)[13] << 8) & 0xFF00) | (((u32)((u16*)p_iter->buf)[13] >> 8) & 0xFF)))) {
                    p_ent->num_entry_LFNs = 0;
                    p_ent->long_name[0] = 0;
                } else {
                    *p_is_found = 1;
                    VFiPFENT_LoadShortNameFromBuf(p_ent, p_iter->buf);

                    if (p_ent->num_entry_LFNs != 0 && p_ent->ordinal == 1 && p_ent->check_sum == VFiPFENT_CalcCheckSum(p_ent)) {
                        VFiPFENT_loadEntryNumericFieldsFromBuf(p_ent, p_iter->buf);
                        p_ent->entry_sector = p_iter->sector;
                        p_ent->entry_offset = p_iter->offset;
                        p_ent->p_vol = p_iter->ffd.p_vol;

                        if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster != cluster) {
                            p_ent->num_entry_LFNs = 0;
                            p_ent->long_name[0] = 0;
                            goto next_entry;
                        }
                        if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 0) {
                            p_ent->start_cluster = 1;
                        }
                    }

                    if ((p_iter->buf[12] & 0x18) != 0) {
                        VFiPFPATH_getLongNameformShortName(p_ent->short_name, filename, p_iter->buf[12]);
                        lengthName = VFiPFPATH_transformInUnicode(p_ent->long_name, filename);
                        p_ent->num_entry_LFNs = (lengthName / 13) + ((lengthName % 13) != 0);
                        p_ent->check_sum = VFiPFENT_CalcCheckSum(p_ent);
                        p_ent->ordinal = 1;
                    }

                    VFiPFENT_loadEntryNumericFieldsFromBuf(p_ent, p_iter->buf);
                    p_ent->entry_sector = p_iter->sector;
                    p_ent->entry_offset = p_iter->offset;
                    p_ent->p_vol = p_iter->ffd.p_vol;

                    return 0;
                }
            }
        }
    next_entry:
        err = VFiPFENT_ITER_Advance(p_iter, 0);
    }

    return 0;
}

#define VFiPFENT_ITER_IteratorInitialize VFiPFENT_ITER_IteratorInitialize_inl
// TODO: clean up - inline helper adapted from the ogws pf_entry_iterator.c donor (static + inlined in retail)
static inline s32 VFiPFENT_ITER_IteratorInitialize_inl(struct PF_ENT_ITER* p_iter, u32 index_start_from) {
    s32 err;

    p_iter->p_vol = p_iter->ffd.p_vol;
    if (p_iter->ffd.p_vol == NULL) {
        return 0xA;
    }
    p_iter->log2_entries_per_sector = p_iter->ffd.p_vol->bpb.log2_bytes_per_sector - 5;
    p_iter->offset_mask = (1 << p_iter->log2_entries_per_sector) - 1;
    p_iter->file_sector_index = 0xFFFFFFFF;
    err = VFiPFENT_ITER_DoMoveTo(p_iter, index_start_from, 0);
    return err;
}

// TODO: clean up - body adapted from the ogws pf_entry_iterator.c donor; give variables real names
s32 VFiPFENT_ITER_DoFindEntry(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, struct PF_STR* p_pattern, u8 attr_required, u8 attr_unwanted, u32* p_is_found, u32 is_skip) {
    u8 attr;
    s32 err;
    s32 lengthName;
    s8 filename[13];
    u32 index_search_from;
    u32 is_extsfn;

    err = 0;
    *p_is_found = 0;
    is_extsfn = 0;

    if (*p_iter->ffd.p_start_cluster == 1 && (VFiPFSTR_StrNCmp(p_pattern, (const s8*)"..\\", 1, 0, 3) == 0 || VFiPFSTR_StrNCmp(p_pattern, (const s8*)"../", 1, 0, 3) == 0 || VFiPFSTR_StrCmp(p_pattern, (const s8*)"..") == 0)) {
        return 2;
    } else {
        if (VFiPFSTR_StrNCmp(p_pattern, (const s8*)".\\", 1, 0, 2) == 0 || VFiPFSTR_StrCmp(p_pattern, (const s8*)".") == 0) {
            if (is_skip == 0 && (*p_iter->ffd.p_start_cluster == 1 || (p_iter->ffd.p_vol->bpb.fat_type == FAT_32 && *p_iter->ffd.p_start_cluster == p_iter->ffd.p_vol->bpb.root_dir_cluster))) {
                err = VFiPFENT_GetRootDir(p_iter->p_vol, p_ent);
                if (err != 0) {
                    return err;
                }
                is_skip = 1;
            }
            if (is_skip == 1) {
                *p_is_found = 1;
                return 0;
            }
        }

        p_ent->num_entry_LFNs = 0;
        p_ent->ordinal = 0;
        p_ent->check_sum = 0;
        p_ent->long_name[0] = 0;

        if ((lbl_8053B248.setting & 2) == 2) {
            is_extsfn = VFiPFPATH_GetExtShortNameIndex(p_pattern, &index_search_from);
        }

        if (is_extsfn == 1) {
            err = VFiPFENT_ITER_IteratorInitialize(p_iter, index_search_from - 1);

            while (1) {
                if (err) {
                    return err;
                }

                attr = p_iter->buf[11];
                if ((attr & 0xF) == 0xF) {
                    err = VFiPFENT_LoadLFNEntryFieldsFromBuf(p_ent, p_iter->buf);
                    if (err != 0) {
                        p_ent->num_entry_LFNs = 0;
                        p_ent->long_name[0] = 0;
                        goto retreat;
                    }
                    if ((p_iter->buf[0] & 0x40) == 0) {
                        goto retreat;
                    }
                } else {
                    return 0;
                }

                err = VFiPFENT_ITER_IteratorInitialize(p_iter, index_search_from);
                if (err != 0) {
                    return err;
                }

                attr = p_iter->buf[11];
                if (attr == 0) {
                    attr = 0x40;
                }

                if ((attr_required & 0x80) != 0) {
                    attr_required &= 0x7F;
                    attr_unwanted &= 0x7F;
                    if ((attr_required != 0 && attr_required != (attr_required & attr)) || (attr_unwanted != 0 && attr_unwanted == (attr_unwanted & attr))) {
                        err = -1;
                    }
                } else {
                    if (attr_required != 0x7F && attr != attr_required && ((attr & attr_required) == 0 || (attr & attr_unwanted) != 0)) {
                        err = -1;
                    }
                }

                if (err == -1) {
                    return 0;
                } else if ((attr & 8) != 0) {
                    return 3;
                } else {
                    VFiPFENT_LoadShortNameFromBuf(p_ent, p_iter->buf);
                    if (!VFiPFPATH_MatchFileNameWithPattern(p_ent->short_name, p_pattern, 0)) {
                        break;
                    }
                    VFiPFENT_loadEntryNumericFieldsFromBuf(p_ent, p_iter->buf);
                    p_ent->entry_sector = p_iter->sector;
                    p_ent->entry_offset = p_iter->offset;
                    p_ent->p_vol = p_iter->ffd.p_vol;

                    if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 0) {
                        p_ent->start_cluster = 1;
                    }
                    *p_is_found = 1;
                    return 0;
                }

            retreat:
                err = VFiPFENT_ITER_Retreat(p_iter, 0);
            }
        } else {
            while (!VFiPFENT_ITER_IsAtLogicalEnd(p_iter)) {
                if (err != 0) {
                    return err;
                }
                if (p_iter->buf[0] == 0) {
                    break;
                }
                if (p_iter->buf[0] == 0xE5) {
                    p_ent->num_entry_LFNs = 0;
                    p_ent->long_name[0] = 0;
                } else {
                    attr = p_iter->buf[11];
                    if ((attr & 0xF) == 0xF) {
                        if (VFiPFENT_LoadLFNEntryFieldsFromBuf(p_ent, p_iter->buf) != 0) {
                            p_ent->num_entry_LFNs = 0;
                            p_ent->long_name[0] = 0;
                        }
                    } else {
                        if (attr == 0) {
                            attr = 0x40;
                        }

                        if ((attr_required & 0x80) != 0) {
                            attr_required &= 0x7F;
                            attr_unwanted &= 0x7F;
                            if ((attr_required != 0 && attr_required != (attr_required & attr)) || (attr_unwanted != 0 && attr_unwanted == (attr_unwanted & attr))) {
                                err = -1;
                            }
                        } else {
                            if (attr_required != 0x7F && attr != attr_required && ((attr & attr_required) == 0 || (attr & attr_unwanted) != 0)) {
                                err = -1;
                            }
                        }

                        if (err == -1) {
                            p_ent->num_entry_LFNs = 0;
                            p_ent->long_name[0] = 0;
                        } else {
                            if ((attr & 8) != 0) {
                                p_ent->num_entry_LFNs = 0;
                                p_ent->long_name[0] = 0;
                            }
                            VFiPFENT_LoadShortNameFromBuf(p_ent, p_iter->buf);

                            if (p_ent->num_entry_LFNs != 0 && p_ent->ordinal == 1 && p_ent->check_sum == VFiPFENT_CalcCheckSum(p_ent) && (err = VFiPFPATH_MatchFileNameWithPattern((const s8*)p_ent->long_name, p_pattern, 1)) != 0) {
                                VFiPFENT_loadEntryNumericFieldsFromBuf(p_ent, p_iter->buf);
                                p_ent->entry_sector = p_iter->sector;
                                p_ent->entry_offset = p_iter->offset;
                                p_ent->p_vol = p_iter->ffd.p_vol;

                                if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 0) {
                                    p_ent->start_cluster = 1;
                                }
                                *p_is_found = 1;
                                return 0;
                            }

                            err = VFiPFPATH_MatchFileNameWithPattern(p_ent->short_name, p_pattern, 0);
                            if (err != 0) {
                                if ((p_iter->buf[12] & 0x18) != 0) {
                                    VFiPFPATH_getLongNameformShortName(p_ent->short_name, filename, p_iter->buf[12]);
                                    lengthName = VFiPFPATH_transformInUnicode(p_ent->long_name, filename);
                                    p_ent->num_entry_LFNs = (lengthName / 13) + ((lengthName % 13) != 0);
                                    p_ent->check_sum = VFiPFENT_CalcCheckSum(p_ent);
                                    p_ent->ordinal = 1;
                                }
                                VFiPFENT_loadEntryNumericFieldsFromBuf(p_ent, p_iter->buf);
                                p_ent->entry_sector = p_iter->sector;
                                p_ent->entry_offset = p_iter->offset;
                                p_ent->p_vol = p_iter->ffd.p_vol;

                                if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 0) {
                                    p_ent->start_cluster = 1;
                                }
                                *p_is_found = 1;
                                return 0;
                            }

                            p_ent->num_entry_LFNs = 0;
                            p_ent->long_name[0] = 0;
                        }
                    }
                }
                err = VFiPFENT_ITER_Advance(p_iter, 0);
            }
        }
    }
    return 0;
}

#define cp932_to_unicode lbl_804169F0

// TODO: clean up - body adapted from the ogws pf_entry_iterator.c donor; give variables real names
s32 VFiPFENT_ITER_Retreat(struct PF_ENT_ITER* p_iter, u32 may_allocate) {
    u32 before_cluster;
    u32 cur_cluster;
    s32 err;

    if (p_iter == NULL) {
        return 0xA;
    }
    if (p_iter->index == 0) {
        return 0;
    }
    if (p_iter->file_sector_index != (p_iter->index - 1) >> p_iter->log2_entries_per_sector) {
        cur_cluster = ((p_iter->sector - p_iter->p_vol->bpb.first_data_sector) >> p_iter->p_vol->bpb.log2_sectors_per_cluster) + 2;
        if ((p_iter->file_sector_index % p_iter->p_vol->bpb.sectors_per_cluster == 0) || p_iter->p_vol->bpb.sectors_per_cluster == 1) {
            if (p_iter->p_vol->bpb.fat_type == FAT_32 || (*p_iter->ffd.p_start_cluster > 1 && p_iter->p_vol->bpb.first_data_sector <= p_iter->sector)) {
                err = VFiPFFAT_GetBeforeChain(p_iter->p_vol, cur_cluster, cur_cluster, &before_cluster);
                if (err != 0) {
                    return err;
                }
                if (before_cluster == 0xFFFFFFFF) {
                    return 0xE;
                }
            } else {
                before_cluster = *p_iter->ffd.p_start_cluster;
            }
        } else {
            before_cluster = cur_cluster;
        }

        p_iter->index--;
        p_iter->file_sector_index--;

        if (p_iter->p_vol->bpb.fat_type == FAT_32 || (*p_iter->ffd.p_start_cluster > 1 && p_iter->p_vol->bpb.first_data_sector <= p_iter->sector)) {
            p_iter->sector = p_iter->p_vol->bpb.first_data_sector + ((before_cluster - 2) << p_iter->p_vol->bpb.log2_sectors_per_cluster) + (p_iter->file_sector_index & (p_iter->p_vol->bpb.sectors_per_cluster - 1));
        } else {
            p_iter->sector--;
        }

        p_iter->offset = (p_iter->index & p_iter->offset_mask) << 5;
        return VFiPFENT_ITER_MoveTo(p_iter, p_iter->index, may_allocate);
    } else {
        return VFiPFENT_ITER_MoveTo(p_iter, p_iter->index - 1, may_allocate);
    }
}

#define VFiPFFILE_GetFreeUFD VFiPFFILE_GetFreeUFD_inl
// TODO: clean up - inline helper adapted from the ogws pf_file.c donor (static + inlined in retail)
static inline struct PF_FILE* VFiPFFILE_GetFreeUFD_inl(struct PF_VOLUME* p_vol) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if ((p_vol->ufds[i].stat & 1) == 0) {
            return &p_vol->ufds[i];
        }
    }
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_file.c donor; give variables real names
s32 VFiPFFILE_p_fopen(struct PF_VOLUME* p_vol, struct PF_STR* p_path_str, s32 mode, struct PF_FILE** pp_file) {
    struct PF_DIR_ENT ent;
    struct PF_ENT_ITER iter;
    struct PF_SFD* p_sfd;
    struct PF_FILE* p_file;
    s32 err;
    u16 access_time;
    struct PF_STR file_str;
    struct PF_STR dir_str;
    struct PF_FFD ffd;
    struct PF_FAT_HINT hint;
    s8 tmp_local[512];
    s32 namelength;

    *pp_file = NULL;

    err = VFiPFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, p_path_str, 1);
    if (err != 0) {
        return err;
    }

    if ((ent.attr & 0x10) == 0) {
        return 1;
    }

    err = VFiPFPATH_SplitPath(p_path_str, &dir_str, &file_str);
    if (err != 0) {
        return 1;
    }

    namelength = VFiPFSTR_StrNumChar(&file_str, 1);
    if (namelength > 255) {
        return 1;
    }

    if (VFiPFSTR_GetCodeMode(&file_str) == 2) {
        VFiPFPATH_transformFromUnicodeToNormal(tmp_local, (const u16*)VFiPFSTR_GetStrPos(&file_str, 1));
    }
    VFiPFSTR_SetLocalStr(&file_str, tmp_local);

    if ((mode & 2) != 0) {
        VFiPFFAT_InitFFD(&ffd, &hint, ent.p_vol, &ent.start_cluster);
        err = VFiPFENT_findEntry(&ffd, &ent, 0, &file_str, 0x7F, 0);
        if (err != 0) {
            return 3;
        }

        if ((mode & 8) != 0 && (ent.attr & 1) != 0) {
            return 10;
        }

        if ((ent.attr & 0x10) != 0) {
            return 23;
        }

        VFiPFENT_getcurrentDateTimeForEnt(&ent.access_date, &access_time);
    } else {
        if (namelength + ent.path_len > 259) {
            return 1;
        }

        err = VFiPFFILE_createEmptyFile(p_vol, &ent, &file_str, namelength);
        if (err == 8) {
            if ((mode & 0x10) != 0) {
                return 8;
            }

            if ((mode & 1) != 0) {
                s32 is_open;
                struct PF_DIR_ENT* p_open_ent;
                p_open_ent = NULL;
                if (&ent == NULL) {
                    is_open = 0;
                } else {
                    VFiPFFILE_GetOpenedFile(&ent, &p_open_ent);
                    is_open = (p_open_ent != NULL);
                }
                if (is_open) {
                    return 8;
                }
            }

            if ((ent.attr & 1) != 0 && ((mode & 1) != 0 || (mode & 4) != 0 || (mode & 8) != 0)) {
                return 10;
            }

            if ((ent.attr & 0x10) != 0) {
                return 23;
            }

            if ((mode & 1) != 0) {
                if (ent.start_cluster >= 2 && ent.start_cluster != (u32)-1 && ent.file_size != 0) {
                    VFiPFFAT_FreeChain(&iter.ffd, ent.start_cluster, -1, ent.file_size);
                }
                ent.start_cluster = 0;
                ent.file_size = 0;
                VFiPFENT_getcurrentDateTimeForEnt(&ent.modify_date, &ent.modify_time);
                ent.access_date = ent.modify_date;
            } else {
                VFiPFENT_getcurrentDateTimeForEnt(&ent.access_date, &access_time);
            }
        } else if (err != 0) {
            return err;
        }
    }

    p_vol = ent.p_vol;
    p_sfd = VFiPFFILE_GetSFD(p_vol, &ent);
    if (p_sfd == NULL) {
        return 21;
    }

    p_file = VFiPFFILE_GetFreeUFD(p_vol);
    if (p_file == NULL) {
        p_sfd->num_handlers--;
        if (p_sfd->num_handlers == 0) {
            p_sfd->stat &= ~1;
            p_sfd->ffd.cluster_link.buffer = 0;
        }
        return 22;
    }

    p_file->p_sfd = p_sfd;
    p_file->stat = 1;
    p_file->open_mode = mode;
    p_file->last_error = 0;
    p_file->lock_count = 0;
    VFiPFFAT_InitHint(&p_file->hint);

    VFiPFFILE_Cursor_Initialize(p_file);

    if ((mode & 0x1) != 0) {
        p_file->p_sfd->stat |= 4u;
    }
    if ((p_file->open_mode & 4) != 0) {
        VFiPFFILE_Cursor_MoveToEnd(p_file);
    }

    *pp_file = p_file;
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
s32 VFiPFPATH_GetNextTokenOfPath(struct PF_STR* p_str, u32 wildcard) {
    u32 extsfn_len;
    u32 code_mode;

    p_str->p_head = p_str->p_tail;
    extsfn_len = 0;

    if (VFiPFSTR_StrNCmp(p_str, (const s8*)"", 1, 0, 1) == 0) {
        p_str->p_tail = 0;
        p_str->p_head = 0;
        return 0;
    }

    if (VFiPFSTR_StrNCmp(p_str, (const s8*)"\\", 1, 0, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"/", 1, 0, 1) == 0) {
        VFiPFSTR_MoveStrPos(p_str, 1);
    }

    if (VFiPFSTR_StrNCmp(p_str, (const s8*)"\\", 1, 0, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"/", 1, 0, 1) == 0) {
        return 2;
    }

    code_mode = VFiPFSTR_GetCodeMode(p_str);
    p_str->p_tail = p_str->p_head;

    if ((lbl_8053B248.setting & 2) == 2) {
        extsfn_len = VFiPFPATH_CheckExtShortName(p_str, 2, wildcard);
        if (extsfn_len != 0) {
            if (code_mode == 1) {
                p_str->p_tail += extsfn_len;
            } else {
                p_str->p_tail += extsfn_len * 2;
            }
        }
    }

    if (extsfn_len == 0) {
        while (VFiPFSTR_StrNCmp(p_str, (const s8*)"", 2, 0, 1) != 0) {
            if (code_mode == 1 && lbl_8053B248.codeset.is_oem_mb_char(*p_str->p_tail, 1) != 0) {
                p_str->p_tail++;
                if (lbl_8053B248.codeset.is_oem_mb_char(*p_str->p_tail, 2) == 0 || *p_str->p_tail == '\0') {
                    return 2;
                }
            } else {
                if (VFiPFSTR_StrNCmp(p_str, (const s8*)"\\", 2, 0, 1) == 0 || VFiPFSTR_StrNCmp(p_str, (const s8*)"/", 2, 0, 1) == 0) {
                    break;
                }

                if ((lbl_8053B248.config & 0x10000) == 0) {
                    if (code_mode == 1 && (u8)*p_str->p_tail < 0x80 && ((u8)*p_str->p_tail < 0x20 || (VFipf_valid_fn_char[(u8)*p_str->p_tail - 0x20] & 1) == 0)) {
                        goto check_wildcard;
                    } else if (code_mode == 2) {
                        u16 bVar1 = (u64)(((u8)p_str->p_tail[0] << 8) + (u8)p_str->p_tail[1]);
                        u32 bVar3 = 1;

                        if (bVar1 < 0x80) {
                            s32 bVar2 = 0;

                            if ((u8)bVar1 >= 0x20 && ((u8)bVar1 & 0xFF00) == 0) {
                                if ((VFipf_valid_fn_char[(u8)((u8)bVar1 - 0x20)] & 1) != 0) {
                                    bVar2 = 1;
                                }
                            }
                            if (bVar2 == 0) {
                                bVar3 = 0;
                            }
                        }

                        if (bVar3 == 0) {
                        check_wildcard:
                            if (wildcard == 0 || (VFiPFSTR_StrNCmp(p_str, (const s8*)"*", 2, 0, 1) != 0 && VFiPFSTR_StrNCmp(p_str, (const s8*)"?", 2, 0, 1) != 0)) {
                                return 2;
                            }
                        }
                    }
                }
            }

            if (code_mode == 1) {
                p_str->p_tail += 1;
            } else {
                p_str->p_tail += 2;
            }
        }
    }
    return 0;
}

// TODO: clean up - body adapted from the ogws pf_path.c donor; give variables real names
u32 VFiPFPATH_parseShortName(s8* pDest, struct PF_STR* p_pattern) {
    s32 width;
    const s8* p_cur_src;
    u32 is_create_long;
    u32 is_create_tail;
    u16* p_name_cnt;
    u16 num_base;
    u16 num_ext;
    u16 last_width;
    u16 prev_last_width;
    u16 src_dot;
    u16 prev_src_dot;
    u16 src_pos;
    u16 dst_pos;
    u16 ext_pos;
    u16 move_cnt;
    s16 i;
    u16 wchar;
    u16 t_wchar;

    is_create_long = 0;
    is_create_tail = 0;
    p_cur_src = VFiPFSTR_GetStrPos(p_pattern, 3);

    if ((lbl_8053B248.setting & 2) == 0) {
        while (*p_cur_src == ' ' || *p_cur_src == '.') {
            is_create_tail = 1;
            p_cur_src++;
        }

        src_dot = 0;
        prev_src_dot = 0;
        src_pos = 0;
        while (p_cur_src[src_pos] != '\0') {
            if (p_cur_src[src_pos] == '.') {
                if (src_dot != 0) {
                    prev_src_dot = src_dot;
                }
                src_dot = src_pos;
            }
            src_pos++;
        }

        if (src_dot != 0 && p_cur_src[src_dot + 1] == '\0') {
            if (prev_src_dot != 0) {
                src_dot = prev_src_dot;
            }
            is_create_tail = 1;
        }

        dst_pos = 0;
        src_pos = 0;
        num_base = 0;
        num_ext = 0;
        p_name_cnt = &num_base;
        last_width = 1;
        prev_last_width = 1;

        while (num_ext < 3 && p_cur_src[src_pos] != '\0') {
            if (num_base != 8 && (src_dot == 0 || src_pos != src_dot) || p_name_cnt == &num_ext) {
                if ((p_cur_src[src_pos] != ' ') && (p_cur_src[src_pos] != '.')) {
                    width = lbl_8053B248.codeset.oem_char_width(p_cur_src + src_pos);

                    if (width != 1) {
                        if (src_pos < src_dot || src_dot == 0) {
                            if ((num_base + width) > 8) {
                                is_create_tail = 1;
                                goto jump;  // remove me!
                            }
                        }

                        if (src_dot != 0 && src_pos > src_dot) {
                            if ((num_ext + width) > 3) {
                                is_create_tail = 1;
                                break;
                            }
                        }

                        if (p_name_cnt == &num_base) {
                            prev_last_width = last_width;
                            last_width = width;
                        }

                        while (width != 0) {
                            wchar = ((((u8)p_cur_src[src_pos]) << 8)) + ((u8)p_cur_src[src_pos + 1]);
                            if (VFiPFPATH_OEM_ConvertFWchar(p_cur_src + src_pos, &t_wchar)) {
                                wchar = t_wchar;
                                is_create_long = 1;
                            }

                            pDest[dst_pos] = (s8)(wchar >> 8);
                            pDest[dst_pos + 1] = (s8)wchar;
                            dst_pos += 2;
                            width -= 2;
                            src_pos += 2;
                            *p_name_cnt += 2;
                        }
                        src_pos -= (u8)1;
                    } else {
                        if (p_name_cnt == &num_base) {
                            prev_last_width = last_width;
                            last_width = 1;
                        }

                        if ((lbl_8053B248.config & 0x10000) || (u8)p_cur_src[src_pos] >= 0x80 || ((u8)p_cur_src[src_pos] >= 0x20 && (VFipf_valid_fn_char[(u8)p_cur_src[src_pos] - 0x20] & 2))) {
                            pDest[dst_pos] = VFipf_toupper(p_cur_src[src_pos]);
                            dst_pos++;
                            (*p_name_cnt)++;

                            if (p_cur_src[src_pos] >= 'a' && p_cur_src[src_pos] <= 'z') {
                                is_create_long = 1;
                            }
                        } else {
                            is_create_tail = 1;

                            pDest[dst_pos] = '_';
                            dst_pos++;
                            (*p_name_cnt)++;
                        }
                    }
                } else {
                    is_create_tail = 1;
                }
            } else {
                p_name_cnt = &num_ext;
                if (p_cur_src[src_pos] != '\0') {
                    if (p_cur_src[src_pos] != '.') {
                        is_create_tail = 1;
                    }
                }
                if ((src_dot)) {
                    pDest[dst_pos++] = '.';
                    src_pos = src_dot;
                } else {
                    break;
                }
            }
        jump:
            src_pos++;
        }

        if ((num_ext == 3) && (p_cur_src[src_pos] != '\0')) {
            is_create_tail = 1;
        }
        pDest[dst_pos] = '\0';

        if (is_create_tail != 0) {
            dst_pos = num_base;
            if (num_base == 8) {
                if (last_width != 1) {
                    dst_pos = 8 - last_width;
                } else {
                    dst_pos = 8 - ((prev_last_width == 1) ? 2 : (prev_last_width + 1));
                }
            } else if (num_base == 7) {
                dst_pos = dst_pos - prev_last_width;
            }

            ext_pos = dst_pos + 2;
            if (ext_pos < num_base) {
                move_cnt = num_base - ext_pos;
                for (i = -1; i < ((num_ext + 1)); i++) {
                    pDest[num_base + i] = pDest[(num_base + move_cnt) + i];
                }
            } else if (ext_pos > num_base) {
                move_cnt = ext_pos - num_base;
                for (i = num_ext + 1; i >= 0; i--) {
                    pDest[(num_base + move_cnt) + i] = pDest[num_base + i];
                }
            }

            if (num_base != 0) {
                if ((lbl_8053B248.setting & 2) != 2) {
                    pDest[dst_pos++] = '~';
                    pDest[dst_pos++] = '1';
                } else {
                    pDest[(dst_pos++)] = '_';
                    pDest[(dst_pos++)] = '_';
                }
            }
            is_create_long = 1;
        }

        if ((u32)VFiPFSTR_GetCodeMode(p_pattern) == 2) {
            is_create_long = 1;
        }
    } else {
        while ((*p_cur_src) != '\0' && !is_create_tail) {
            if (*p_cur_src != '.' && *p_cur_src != ' ') {
                is_create_tail = 1;
            }
            p_cur_src++;
        }

        if (is_create_tail != 0) {
            pDest[0] = 1;
            pDest[1] = 2;
            pDest[2] = '0';
            pDest[3] = '0';
            pDest[4] = '0';
            pDest[5] = '0';
            pDest[6] = '0';
            pDest[7] = '0';
            pDest[8] = '\0';
        } else {
            pDest[0] = '\0';
        }
        is_create_long = 1;
    }

    return is_create_long;
}

// HYPOTHESIS: per-handle device work buffer (0xA0 bytes allocated in VFSysInit):
// VF_HANDLE_DEVICE at 0x0, followed by NAND/DVD file info at 0x10.
typedef struct VFDeviceWork {
    VF_HANDLE_DEVICE device;
    u8 file_info[0x90];
} VFDeviceWork;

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

    if (((s32 (*)(s8, const u8*))VFipf2_format)(handle_p->drive.pf_drv.drive, NULL) == 0) {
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

extern s8 lbl_805A49D8;
extern s8 lbl_805A49D9;
extern s8 lbl_8059FE68[2];
extern s8 lbl_8059FE6C[3];

static inline u32 vfipfpath_check_ext_sfn_sig_inl(PF_STR* p_str) {
    s32 result = 0;
    s8 signature[2];
    signature[0] = lbl_8059FE88;
    signature[1] = lbl_8059FE89;
    if (p_str == NULL) {
        return 10;
    }
    if (VFiPFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        result = 1;
    }
    return result;
}

static inline u16 VFiPFPATH_GetNextCharOfFileName(PF_FILE_NAME_ITER* p_name) {
    u16 wc;
    u16 tmp_wc;

    if (p_name->is_long_name != 0) {
        if (p_name->index > 522) {
            return 0;
        }
        wc = *(const u16*)(p_name->buf + p_name->index);
        p_name->index += 2;
        wc = (wc >= 0x61 && wc <= 0x7A) ? wc - 0x20 : wc;
        if (VFiPFPATH_UNI_ConvertFWchar(wc, &tmp_wc) == 1) {
            wc = tmp_wc;
        }
    } else {
        s32 c;
        if (p_name->index >= 12) {
            return 0;
        }
        c = p_name->buf[p_name->index++];
        if (lbl_8053B248.codeset.is_oem_mb_char(c, 1) != 0) {
            u8 c2 = p_name->buf[p_name->index++];
            c = (u16)(((u8)c << 8) + c2);
        }
        wc = ((u16)c >= 0x61 && (u16)c <= 0x7A) ? (u16)c - 0x20 : (u16)c;
    }
    return wc;
}

u32 VFiPFPATH_MatchFileNameWithPattern(const s8* file_name, PF_STR* p_pattern, u32 is_long_name) {
    PF_FILE_NAME_ITER name_iter;
    PF_STR pat;
    s8 signature[2];
    u32 is_match = 1;
    u16 c_name;
    u16 c_pat;

    signature[0] = lbl_805A49D8;
    signature[1] = lbl_805A49D9;
    name_iter.buf = file_name;
    name_iter.dot_inserted = 0;
    name_iter.is_long_name = is_long_name;
    name_iter.index = 0;
    pat = *p_pattern;

    if (VFiPFSTR_GetCodeMode(p_pattern) == 1) {
        if (is_long_name == 0 && (lbl_8053B248.setting & 2) == 2 &&
            vfipfpath_check_ext_sfn_sig_inl(&pat) == 1 &&
            VFipf_strncmp((u8*)file_name, (u8*)signature, 2) == 0) {
            name_iter.index += 2;
            pat.p_head += 2;
        }
    } else {
        if ((lbl_8053B248.setting & 2) == 2 && is_long_name == 0 &&
            VFiPFSTR_StrNCmp(p_pattern, lbl_8059FE68, 1, 0, 1) != 0 &&
            VFiPFSTR_StrNCmp(p_pattern, lbl_8059FE6C, 1, 0, 2) != 0 &&
            VFiPFPATH_CheckExtShortName(p_pattern, 1, 0) == 0) {
            is_match = 0;
        }
    }

    if (is_match == 1) {
        c_name = VFiPFPATH_GetNextCharOfFileName(&name_iter);
        c_pat = VFiPFPATH_GetNextCharOfPattern(&pat, is_long_name);
        is_match = VFiPFPATH_DoMatchFileNameWithPattern(c_name, &name_iter, c_pat, &pat, is_long_name);
    }

    return is_match;
}

u32 VFiPFPATH_DoMatchFileNameWithPattern(u16 c_name, PF_FILE_NAME_ITER* p_name, u16 c_pat, PF_STR* p_pattern, u32 is_long_name) {
    PF_FILE_NAME_ITER tmp_name;
    PF_STR tmp_pat;

    while (c_pat != 0) {
        switch (c_pat) {
        case '?':
            if (c_name == 0) {
                return 0;
            }
            break;
        case '*':
            c_pat = VFiPFPATH_GetNextCharOfPattern(p_pattern, is_long_name);
            while (c_pat == '*' || c_pat == '?') {
                c_pat = VFiPFPATH_GetNextCharOfPattern(p_pattern, is_long_name);
            }
            if (c_pat == 0) {
                return 1;
            }
            while (c_name != 0) {
                if (c_name == c_pat) {
                    tmp_name = *p_name;
                    tmp_pat = *p_pattern;
                    c_name = VFiPFPATH_GetNextCharOfFileName(&tmp_name);
                    c_pat = VFiPFPATH_GetNextCharOfPattern(&tmp_pat, is_long_name);
                    if (VFiPFPATH_DoMatchFileNameWithPattern(c_name, &tmp_name, c_pat, &tmp_pat, is_long_name) != 0) {
                        return 1;
                    }
                }
                c_name = VFiPFPATH_GetNextCharOfFileName(p_name);
            }
            return 0;
        default:
            if (c_name != c_pat) {
                return 0;
            }
            break;
        }
        c_name = VFiPFPATH_GetNextCharOfFileName(p_name);
        c_pat = VFiPFPATH_GetNextCharOfPattern(p_pattern, is_long_name);
    }
    return c_name == 0;
}

static inline void VFiPFDIR_GetOpenedDir(PF_DIR_ENT* p_ent, PF_DIR_ENT** pp_ent) {
    PF_VOLUME* p_vol = p_ent->p_vol;
    u32 i;

    *pp_ent = NULL;
    for (i = 0; i < 3; i++) {
        if ((p_vol->sdds[i].stat & 1) != 0 && (p_vol->sdds[i].stat & 2) != 0 &&
            p_ent->p_vol == p_vol->sdds[i].dir_entry.p_vol &&
            p_ent->entry_sector == p_vol->sdds[i].dir_entry.entry_sector &&
            p_ent->entry_offset == p_vol->sdds[i].dir_entry.entry_offset) {
            *pp_ent = &p_vol->sdds[i].dir_entry;
        }
    }
}

s32 VFiPFDIR_p_fsnext(PF_DTA* p_dta) {
    PF_DIR_ENT ent;
    PF_FFD ffd;
    PF_FAT_HINT hint;
    PF_STR pattern_str;
    PF_DIR_ENT* p_ent_out;
    u32 lpos;
    u32 ppos;
    s32 err;

    lpos = 0;
    ppos = 0;
    if ((p_dta->status & 1) == 1) {
        err = VFiPFSTR_InitStr(&pattern_str, (s8*)p_dta->pattern, 1);
    } else {
        err = VFiPFSTR_InitStr(&pattern_str, (s8*)p_dta->w_pattern, 2);
    }
    if (err != 0) {
        return err;
    }
    VFiPFSTR_SetLocalStr(&pattern_str, (s8*)p_dta->pattern);

    while (ppos < 999999) {
        if (p_dta->index >= 999999) {
            return 10;
        }
        ent.start_cluster = p_dta->start_cluster;
        VFiPFFAT_InitFFD(&ffd, &hint, p_dta->p_vol, &ent.start_cluster);
        err = VFiPFENT_findEntryPos(&ffd, &ent, p_dta->index, &pattern_str, p_dta->attr, 0, &lpos, &ppos);
        if (err != 0) {
            return err;
        }
        p_dta->index = ppos + 1;
        if (ppos != 999999) {
            break;
        }
        return 3;
    }

    VFipf_strcpy(p_dta->file_name, ent.short_name);
    if ((p_dta->status & 2) == 2) {
        VFiPFPATH_transformInUnicode(p_dta->w_file_name, p_dta->file_name);
    }
    if (ent.long_name[0] != 0) {
        if ((lbl_8053B248.setting & 2) == 2) {
            lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 1;
            VFiPFPATH_transformFromUnicodeToNormal(p_dta->long_name, ent.long_name);
            lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 2;
        } else {
            VFiPFPATH_transformFromUnicodeToNormal(p_dta->long_name, ent.long_name);
        }
        if ((p_dta->status & 2) == 2) {
            VFipf_w_strcpy(p_dta->w_long_name, ent.long_name);
        }
    } else {
        p_dta->long_name[0] = 0;
        if ((p_dta->status & 2) == 2) {
            p_dta->w_long_name[0] = 0;
        }
    }

    p_ent_out = NULL;
    if ((ent.attr & 0x10) != 0 && p_dta->p_vol->num_opened_directories != 0) {
        VFiPFDIR_GetOpenedDir(&ent, &p_ent_out);
    } else if ((ent.attr & 0x10) == 0 && (ent.attr & 0x08) == 0 && p_dta->p_vol->num_opened_files != 0) {
        VFiPFFILE_GetOpenedFile(&ent, &p_ent_out);
    }
    if (p_ent_out == NULL) {
        p_ent_out = &ent;
    }
    p_dta->file_size = p_ent_out->file_size;
    p_dta->time = p_ent_out->modify_time;
    p_dta->date = p_ent_out->modify_date;
    p_dta->attr_out = p_ent_out->attr;
    if (p_dta->attr_out == 0) {
        p_dta->attr_out = 0x40;
    }
    p_dta->num_entry_LFNs = p_ent_out->num_entry_LFNs;
    p_dta->ordinal = p_ent_out->ordinal;
    p_dta->check_sum = p_ent_out->check_sum;
    return 0;
}

#undef VFiPFENT_ITER_IteratorInitialize

// Creates the directory named by p_path; p_dta, when given, receives its directory-find record.
s32 fn_803B0920(PF_VOLUME* p_vol, PF_STR* p_path, u32 unk2, PF_DTA* p_dta) {
    PF_DIR_ENT parent_ent;
    PF_DIR_ENT new_ent;
    s8 local_str[512];
    PF_ENT_ITER iter;
    PF_FFD ffd;
    u8 buf[32];
    PF_STR dir_path;
    PF_STR filename;
    PF_FAT_HINT hint;
    u32 next_chain[2];
    u32 is_found;
    PF_CACHE_PAGE* p_page;
    u32 sector;
    u32 success_size;
    u32 sec_idx;
    u32* p_next;
    u32 pos;
    u16 prev_offset;
    u8 num_entry_LFNs;
    u16 namelength;
    u8 sum;
    u32 i;
    u32 old_sector;
    u32 cluster;
    s32 err;

    num_entry_LFNs = 0;
    sector = 0;

    err = VFiPFPATH_SplitPath(p_path, &dir_path, &filename);
    if (err != 0) {
        return err;
    }

    err = VFiPFENT_ITER_GetEntryOfPath(&iter, &parent_ent, p_vol, &dir_path, 1);
    if (err != 0) {
        return err;
    }
    if (!(parent_ent.attr & 0x10)) {
        return 20;
    }

    namelength = VFiPFSTR_StrNumChar(&filename, 1);
    if (namelength > 0xFF) {
        return 1;
    }
    if (namelength + parent_ent.path_len > 0x103) {
        return 2;
    }

    if (VFiPFSTR_GetCodeMode(&filename) == 2) {
        VFiPFPATH_transformFromUnicodeToNormal(local_str, (const u16*)VFiPFSTR_GetStrPos(&filename, 1));
    }
    VFiPFSTR_SetLocalStr(&filename, local_str);

    if (p_dta != NULL) {
        p_dta->unk0 = 0;
        p_dta->unk4 = 0;
        p_dta->start_cluster = parent_ent.start_cluster;
        p_dta->p_vol = parent_ent.p_vol;
        p_dta->attr = 0x10;
        if (VFiPFSTR_GetCodeMode(&filename) == 1) {
            fn_803BF90C(p_dta->pattern, NULL, &filename);
            p_dta->status |= 1;
        } else {
            fn_803BF90C(p_dta->pattern, (u8*)p_dta->w_pattern, &filename);
            p_dta->status |= 2;
        }
    }

    VFiPFFAT_InitFFD(&ffd, &hint, p_vol, &parent_ent.start_cluster);
    iter.ffd = ffd;
    VFiPFFAT_ResetFFD(&iter.ffd, &parent_ent.start_cluster);
    err = VFiPFENT_ITER_IteratorInitialize(&iter, 0);
    if (err != 0) {
        return err;
    }
    VFipf_memcpy(&new_ent, &parent_ent, sizeof(PF_DIR_ENT));
    err = fn_803B555C(&iter, &new_ent, &filename, 0x10, 0, &is_found, 1);
    if (err != 0) {
        return err;
    }
    if (is_found != 0) {
        return 8;
    }

    err = VFiPFPATH_parseShortName(new_ent.short_name, &filename);
    if (err != 0) {
        if (new_ent.short_name[0] == 0) {
            return 1;
        }
    }
    if (err != 0) {
        err = VFiPFENT_AdjustSFN(&parent_ent, new_ent.short_name);
        if (err != 0) {
            return err;
        }
        if (VFiPFSTR_GetCodeMode(&filename) == 1) {
            namelength = (u16)VFiPFPATH_transformInUnicode(new_ent.long_name, VFiPFSTR_GetStrPos(&filename, 1));
        } else {
            VFipf_w_strcpy(new_ent.long_name, (const u16*)VFiPFSTR_GetStrPos(&filename, 1));
        }
    } else {
        new_ent.long_name[0] = 0;
    }

    new_ent.start_cluster = 0;
    new_ent.file_size = 0;
    new_ent.p_vol = p_vol;
    new_ent.small_letter_flag = 0;
    new_ent.attr = 0x10;
    new_ent.create_time_ms = VFiPFENT_getcurrentDateTimeForEnt(&new_ent.create_date, &new_ent.create_time);
    new_ent.access_date = new_ent.create_date;
    new_ent.modify_time = new_ent.create_time;
    new_ent.modify_date = new_ent.create_date;

    prev_offset = new_ent.entry_offset;
    if (new_ent.long_name[0] != 0 && (new_ent.small_letter_flag & 0x18) == 0) {
        num_entry_LFNs = namelength / 13U + (namelength % 13U != 0);
        err = VFiPFENT_allocateEntryPos(&new_ent, num_entry_LFNs + 1, &ffd, next_chain, &filename, &pos);
        if (err != 0) {
            return err;
        }
        if ((lbl_8053B248.setting & 2) == 2) {
            VFiPFPATH_AdjustExtShortName(new_ent.short_name, pos);
        }
    } else {
        err = VFiPFENT_allocateEntryPos(&new_ent, 1, &ffd, next_chain, &filename, &pos);
        if (err != 0) {
            return err;
        }
    }

    VFiPFFAT_ResetFFD(&ffd, &new_ent.start_cluster);
    err = VFiPFFAT_GetSectorSpecified(&ffd, 0, 1, &sector);
    if (err != 0) {
        return err;
    }
    if (sector == 0xFFFFFFFF) {
        return 6;
    }

    cluster = ffd.p_hint->cluster;
    if (p_vol->bpb.fat_type == FAT_32 && *iter.ffd.p_start_cluster == p_vol->bpb.root_dir_cluster &&
        prev_offset == 0 && cluster == p_vol->bpb.root_dir_cluster) {
        iter.ffd = ffd;
        err = VFiPFENT_ITER_IteratorInitialize(&iter, num_entry_LFNs);
        if (err != 0) {
            return err;
        }
        if (iter.buf[0] == 0) {
            VFiPFFAT_ResetFFD(&ffd, &new_ent.start_cluster);
            *ffd.p_start_cluster = 0;
            ffd.p_hint->cluster = 0;
            cluster = p_vol->bpb.root_dir_cluster + 1;
            err = VFiPFFAT_GetSectorSpecified(&ffd, 0, 1, &sector);
            if (err != 0) {
                return err;
            }
        }
    }

    err = VFiPFCACHE_AllocateDataPage(p_vol, 0xFFFFFFFF, &p_page);
    if (err != 0) {
        return err;
    }
    VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);

    for (sec_idx = p_vol->bpb.sectors_per_cluster; sec_idx != 0; sec_idx--) {
        if (sec_idx == 1) {
            fn_803B2968(p_page->p_buf);
            fn_803B2B3C(p_page->p_buf, &new_ent);

            fn_803B29A0(p_page->p_buf + 32);
            if (parent_ent.entry_sector == 0xFFFFFFFF) {
                new_ent.start_cluster = 0;
            } else {
                new_ent.start_cluster = parent_ent.start_cluster;
            }
            fn_803B2B3C(p_page->p_buf + 32, &new_ent);
        }
        err = VFiPFSEC_WriteData(p_vol, p_page->p_buf, sec_idx + sector - 1, 0, p_vol->bpb.bytes_per_sector, &success_size, 0);
        if (err != 0) {
            break;
        }
        if (success_size != p_vol->bpb.bytes_per_sector) {
            err = 17;
            break;
        }
    }
    VFiPFCACHE_FreeDataPage(p_vol, p_page);
    if (err != 0) {
        return err;
    }

    new_ent.num_entry_LFNs = num_entry_LFNs;
    old_sector = new_ent.entry_sector;
    sum = VFiPFENT_CalcCheckSum(&new_ent);
    if ((new_ent.small_letter_flag & 0x18) == 0) {
        p_next = next_chain;
        for (i = num_entry_LFNs; i >= 1; i--) {
            VFiPFENT_storeLFNEntryFieldsToBuf(buf, &new_ent, i, sum, i == num_entry_LFNs);
            err = VFiPFSEC_WriteData(p_vol, buf, old_sector, new_ent.entry_offset, 32, &success_size, 0);
            if (err != 0) {
                return err;
            }
            if (success_size != 32) {
                return 17;
            }
            new_ent.entry_offset += 32;
            if (new_ent.entry_offset >= p_vol->bpb.bytes_per_sector) {
                new_ent.entry_offset = 0;
                old_sector = *p_next++;
            }
        }
        new_ent.entry_sector = old_sector;
    }
    new_ent.start_cluster = cluster;
    err = VFiPFENT_updateEntry(&new_ent, 0);
    if (err != 0) {
        return err;
    }

    if (p_dta != NULL) {
        p_dta->index = pos + 1;
        VFipf_strcpy(p_dta->file_name, new_ent.short_name);
        if ((p_dta->status & 2) == 2) {
            VFiPFPATH_transformInUnicode(p_dta->w_file_name, p_dta->file_name);
        }
        if (new_ent.long_name[0] != 0) {
            if ((lbl_8053B248.setting & 2) == 2) {
                lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 1;
                VFiPFPATH_transformFromUnicodeToNormal(p_dta->long_name, new_ent.long_name);
                lbl_8053B248.setting = (lbl_8053B248.setting & ~3) | 2;
            } else {
                VFiPFPATH_transformFromUnicodeToNormal(p_dta->long_name, new_ent.long_name);
            }
            if ((p_dta->status & 2) == 2) {
                VFipf_w_strcpy(p_dta->w_long_name, new_ent.long_name);
            }
            p_dta->ordinal = 1;
            p_dta->check_sum = sum;
        } else {
            p_dta->long_name[0] = 0;
            if ((p_dta->status & 2) == 2) {
                p_dta->w_long_name[0] = 0;
            }
            p_dta->ordinal = 0;
            p_dta->check_sum = 0;
        }
        p_dta->file_size = new_ent.file_size;
        p_dta->time = new_ent.modify_time;
        p_dta->date = new_ent.modify_date;
        p_dta->attr_out = new_ent.attr;
        p_dta->num_entry_LFNs = new_ent.num_entry_LFNs;
    }
    return 0;
}
