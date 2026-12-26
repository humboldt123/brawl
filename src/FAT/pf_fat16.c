#include <types.h>
#include <FAT/pf_fat.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

s32 PFFAT16_ReadFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32* p_value) {
    u32 offset = cluster * 2;
    u32 sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    u16 pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    u16 buf;
    u16 flags = p_vol->bpb.ext_flags;
    s32 err;
    u32 fat_index = 1;
    int action;

    if (flags & 0x80) {
        fat_index = flags & 7;
    }
    do {
        err = PFSEC_ReadFAT(p_vol, (u8*)&buf, sector, pos, 2);
        if (err == 0x1000 && p_vol->p_callback != NULL) {
            action = p_vol->p_callback(p_vol->p_callback_arg);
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

s32 PFFAT16_WriteFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32 value) {
    u32 offset = cluster * 2;
    u16 sector = p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector);
    u16 pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    u16 buf;
    u32 i;
    s32 first_err = 0;

    buf = ((value >> 8) & 0xFF) | ((value << 8) & 0xFF00);
    for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
        s32 err = PFSEC_WriteFAT(p_vol, (u8*)&buf, sector, pos, 2);
        if (err != 0 && first_err == 0) {
            first_err = err;
        }
        sector += p_vol->bpb.sectors_per_FAT;
    }
    return first_err;
}

s32 PFFAT16_WriteFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32 value, PF_CACHE_PAGE* p_page) {
    u32 offset = cluster * 2;
    u16 sector = p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector);
    u16 pos = offset & (p_vol->bpb.bytes_per_sector - 1);
    u32 i;
    s32 err = 0;
    s32 first_err = 0;

    if (p_page->sector != sector) {
        for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
            s32 werr = PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
            if (werr != 0 && first_err == 0) {
                first_err = werr;
            }
        }
        p_page->sector = sector;
        err = PFSEC_ReadFAT(p_vol, p_page->p_buf, sector, 0, p_vol->bpb.bytes_per_sector);
    }
    p_page->p_buf[pos] = value;
    p_page->p_buf[pos + 1] = value >> 8;
    if (err != 0) {
        first_err = err;
    }
    return first_err;
}

s32 PFFAT16_ReadFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32* p_value, PF_CACHE_PAGE* p_page) {
    u32 offset;
    u32 sector;
    s32 err;
    u32 fat_index;
    u16 i;
    u16 buf;
    int action;

    offset = cluster * 2;
    sector = (u16)(p_vol->bpb.active_FAT_sector + (offset >> p_vol->bpb.log2_bytes_per_sector));
    fat_index = 1;
    if (p_vol->bpb.ext_flags & 0x80) {
        fat_index = p_vol->bpb.ext_flags & 7;
    }
    if (p_page->sector != sector) {
        if (p_page->option == 1) {
            for (i = 0; i < p_vol->bpb.num_active_FATs; i++) {
                PFSEC_WriteFAT(p_vol, p_page->p_buf, p_page->sector + i * p_vol->bpb.sectors_per_FAT, 0, p_vol->bpb.bytes_per_sector);
            }
        }
        do {
            err = PFSEC_ReadFAT(p_vol, p_page->p_buf, sector, 0, p_vol->bpb.bytes_per_sector);
            if (err == 0x1000 && p_vol->p_callback != NULL) {
                action = p_vol->p_callback(p_vol->p_callback_arg);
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
                return err;
            }
            p_page->sector = sector;
        } while (err != 0);
    }
    offset &= p_vol->bpb.bytes_per_sector - 1;
    buf = *(u16*)(p_page->p_buf + offset);
    *p_value = ((buf >> 8) & 0xFF) | ((buf << 8) & 0xFF00);
    return 0;
}
