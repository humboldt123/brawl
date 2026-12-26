#include <types.h>
#include <FAT/pf_fat.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

static inline void pffat_flush_page(PF2_VOLUME* p_vol, PF_CACHE_PAGE* p_page) {
    u16 i;

    if (p_page->option == 1) {
        for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
            PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
        }
    }
}

s32 PFFAT12_ReadFATEntry(PF2_VOLUME* p_vol, u16 cluster, u32* p_value) {
    u16 flags = p_vol->bpb.ext_flags;
    u16 fat_offset = (u16)(cluster + (cluster >> 1));
    u16 sector = p_vol->bpb.active_FAT_sector + (fat_offset >> p_vol->bpb.log2_bytes_per_sector);
    u16 pos = fat_offset & (p_vol->bpb.bytes_per_sector - 1);
    s32 err;
    u32 fat_index = 1;
    u8 buf[4];
    u16 entry;
    int action;

    if (flags & 0x80) {
        fat_index = flags & 7;
    }
    do {
        if (pos < p_vol->bpb.bytes_per_sector - 1) {
            err = PFSEC_ReadFAT(p_vol, buf, sector, pos, 2);
        } else {
            // The entry goes on in the next sector.
            err = PFSEC_ReadFAT(p_vol, buf, sector, pos, 1);
            if (err == 0) {
                err = PFSEC_ReadFAT(p_vol, buf + 1, sector + 1, 0, 1);
            }
        }
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            action = p_vol->p_callback(p_vol->p_callback_arg);
            if (action == 0) {
                continue;
            }
            if (action == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                fat_index++;
                sector += (u16)p_vol->bpb.sectors_per_FAT;
                continue;
            }
        }
        if (err != 0) {
            *p_value = -1;
            return err;
        }
    } while (err != 0);
    entry = *(u16*)buf;
    entry = ((entry >> 8) & 0xFF) | ((entry << 8) & 0xFF00);
    if (cluster & 1) {
        *p_value = (entry >> 4) & 0xFFF;
    } else {
        *p_value = entry & 0xFFF;
    }
    return 0;
}

s32 PFFAT12_WriteFATEntry(PF2_VOLUME* p_vol, u16 cluster, u16 value) {
    s32 err;
    u16 fat_offset = (u16)(cluster + (cluster >> 1));
    u16 fat_sector = (u16)(p_vol->bpb.active_FAT_sector + (fat_offset >> p_vol->bpb.log2_bytes_per_sector));
    u16 offset_in_sector = (u16)(fat_offset & (p_vol->bpb.bytes_per_sector - 1));
    u16 word;
    u8 buf[2];
    u16 i;
    s32 first_err;

    if (cluster & 1) {
        err = PFSEC_ReadFAT(p_vol, buf, fat_sector, offset_in_sector, 1);
        if (err != 0) return err;
        word = (u16)((value << 4) + (buf[0] & 0xF));
    } else {
        u16 fat_sector2 = (u16)(p_vol->bpb.active_FAT_sector + ((fat_offset + 1) >> p_vol->bpb.log2_bytes_per_sector));
        u16 offset_in_sector2 = (u16)((fat_offset + 1) & (p_vol->bpb.bytes_per_sector - 1));
        err = PFSEC_ReadFAT(p_vol, buf, fat_sector2, offset_in_sector2, 1);
        if (err != 0) return err;
        word = (u16)(((buf[0] << 8) & 0xF000) + (value & 0xFFF));
    }
    *(u16*)buf = ((word >> 8) & 0xFF) | ((word << 8) & 0xFF00);
    first_err = 0;
    for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
        if (offset_in_sector < p_vol->bpb.bytes_per_sector - 1) {
            err = PFSEC_WriteFAT(p_vol, buf, fat_sector, offset_in_sector, 2);
            if (err != 0 && first_err == 0) first_err = err;
        } else {
            err = PFSEC_WriteFAT(p_vol, buf, fat_sector, offset_in_sector, 1);
            if (err != 0 && first_err == 0) first_err = err;
            err = PFSEC_WriteFAT(p_vol, &buf[1], fat_sector + 1, 0, 1);
            if (err != 0 && first_err == 0) first_err = err;
        }
        fat_sector += p_vol->bpb.sectors_per_FAT;
    }
    return first_err;
}

s32 PFFAT12_WriteFATEntryWithBuf(PF2_VOLUME* p_vol, u16 cluster, u16 value, PF_CACHE_PAGE* p_page) {
    int offset;
    u32 sector;
    u16 pos;
    u32 next;
    u16 i;
    s32 err;
    s32 first_err;

    offset = (u16)(cluster + (cluster >> 1));
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    err = 0;
    first_err = 0;

    if (p_page->sector != sector) {
        for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
            s32 werr = PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
            if (werr != 0 && first_err == 0) {
                first_err = werr;
            }
        }
        err = PFSEC_ReadFAT(p_vol, p_page->p_buf, sector, 0, p_vol->bpb.bytes_per_sector);
        if (err != 0) {
            return err;
        }
        p_page->sector = sector;
    }
    if (cluster & 1) {
        p_page->p_buf[pos] = (p_page->p_buf[pos] & 0x0F) | ((value << 4) & 0xF0);
        if (pos == p_vol->bpb.bytes_per_sector - 1u) {
            for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
                s32 werr = PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
                if (werr != 0 && first_err == 0) {
                    first_err = werr;
                }
            }
            next = sector + 1;
            err = PFSEC_ReadFAT(p_vol, p_page->p_buf, next, 0, p_vol->bpb.bytes_per_sector);
            if (err != 0) {
                return err;
            }
            p_page->sector = next;
            p_page->p_buf[0] = value >> 4;
        } else {
            p_page->p_buf[pos + 1] = value >> 4;
        }
    } else {
        p_page->p_buf[pos] = value;
        if (pos == p_vol->bpb.bytes_per_sector - 1u) {
            for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
                s32 werr = PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
                if (werr != 0 && first_err == 0) {
                    first_err = werr;
                }
            }
            next = sector + 1;
            err = PFSEC_ReadFAT(p_vol, p_page->p_buf, next, 0, p_vol->bpb.bytes_per_sector);
            if (err != 0) {
                return err;
            }
            p_page->sector = next;
            p_page->p_buf[0] = (p_page->p_buf[0] & 0xF0) | (value >> 8);
        } else {
            p_page->p_buf[pos + 1] = (p_page->p_buf[pos + 1] & 0xF0) | (value >> 8);
        }
    }
    if (err != 0) {
        first_err = err;
    }
    return first_err;
}

s32 PFFAT12_ReadFATEntryWithBuf(PF2_VOLUME* p_vol, u16 cluster, u32* p_value, PF_CACHE_PAGE* p_page) {
    u32 offset;
    u32 sector;
    u32 fat_index;
    s32 err;
    s32 result;

    offset = (u16)(cluster + (cluster >> 1));
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    if ((p_vol->bpb.ext_flags & 0x80) == 0) {
        fat_index = 1;
    } else {
        fat_index = p_vol->bpb.ext_flags & 7;
    }

    err = 0;
    do {
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            result = p_vol->p_callback(p_vol->p_callback_arg);
            if (result == 0) {
                err = 0;
                continue;
            }
            if (result == 1 && p_vol->bpb.num_active_FATs >= 2 && fat_index < p_vol->bpb.num_active_FATs) {
                fat_index++;
                sector += p_vol->bpb.sectors_per_FAT;
                err = 0;
                continue;
            }
        } else {
            if (p_page->sector != sector) {
                pffat_flush_page(p_vol, p_page);
                err = PFSEC_ReadFAT(p_vol, p_page->p_buf, sector, 0, p_vol->bpb.bytes_per_sector);
                if (err != 0) {
                    continue;
                }
                p_page->sector = sector;
            }
            offset &= p_vol->bpb.bytes_per_sector - 1;
            if (offset == p_vol->bpb.bytes_per_sector - 1) {
                *p_value = p_page->p_buf[offset];
                pffat_flush_page(p_vol, p_page);
                err = PFSEC_ReadFAT(p_vol, p_page->p_buf, sector + 1, 0, p_vol->bpb.bytes_per_sector);
                if (err != 0) {
                    continue;
                }
                p_page->sector = sector + 1;
                *p_value += p_page->p_buf[0] << 8;
            } else {
                *p_value = (p_page->p_buf[offset + 1] << 8) + p_page->p_buf[offset];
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
