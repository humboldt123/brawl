#include <types.h>
#include <FAT/fat_vf.h>

// VF library, encoding, string and drive routines.
// Function bodies derived from https://github.com/jj-link/brawl.
#pragma auto_inline off

// TODO: clean up, give variables real names
int VFipf_toupper(int a) {
    if (a < 0x61)
        return a;
    if (a <= 0x7A)
        return a - 0x20;
    return a;
}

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

s32 VFiPFCODE_Combine_Width(s16 oem_width, s16 uni_width) {
    return (oem_width << 0x10) + uni_width;
}

void VFiPFCODE_Divide_Width(unsigned int arg0, short *arg1, short *arg2) {
    *arg1 = arg0 >> 16;
    *arg2 = arg0;
}

// TODO: clean up, give variables real names
u16 VFiPF_GET_LE_U16(const u8* buf) {
    return (buf[0] & ~0xFF00) | ((buf[1] << 8) & 0xFF00);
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

u16 VFiPFSTR_StrLen(PF_STR* p_str) {
    return p_str->p_tail - p_str->p_head;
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
