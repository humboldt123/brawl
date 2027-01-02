#include <types.h>
#include <FAT/fat_vf.h>

// VF boot records, disks and partitions.
// Function bodies derived from https://github.com/jj-link/brawl.
#pragma auto_inline off

PDM_DISK_SET lbl_8053A6E0 = { 0 };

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

// TODO: clean up - inline helper adapted from the ogws pdm_bpb.c donor (static + inlined in retail)
static inline s32 VFipdm_bpb_load_string(const u8* buf, u32 length, u8* p_string) {
    u32 i;
    if (buf == NULL || p_string == NULL || length == 0) {
        return 1;
    }
    for (i = 0; i < length; ++i) {
        p_string[i] = buf[i];
    }
    return 0;
}

// TODO: clean up - inline helper adapted from the ogws pdm_bpb.c donor (static + inlined in retail)
static inline void VFipdm_bpb_calculate_specific_bpb_fields(PDM_BPB* p_bpb) {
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

// TODO: clean up, give variables real names
void VFipdm_part_set_driver_error_code(PDM_PARTITION* p_part, s32 error_code) {
    lbl_8053A6E0.partition[(u32)p_part & 0xFF].driver_last_error = error_code;
}

// TODO: clean up, give variables real names
s32 VFipdm_part_get_driver_error_code(PDM_PARTITION* p_part) {
    u8 index = (u32)p_part;

    return lbl_8053A6E0.partition[index].driver_last_error;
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

// ---------------------------------------------------------------- pdm_mbr

// MATCH-ONLY, HYPOTHESIS: a separate source file in the original, so it calls VFipdm_disk_check_disk_handle.
#pragma push

#pragma dont_inline on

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
#pragma pop
