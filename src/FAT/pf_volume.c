#include <types.h>
#include <FAT/pf2.h>
s32 pdm_part_get_driver_error_code(void* p_part);
s32 pdm_part_logical_read(void* p_part, u8* buf, u32 lsector, u32 num_sector, u16 bps, u32* p_num_success);
int pdm_part_unmount(void* p_part, u32 mode);
int pdm_part_register_callback(void* p_part, PDM_CALLBACKS* callbacks);
int pdm_part_init(void* p_part);
int pdm_part_unregister_callback(void* p_part);

// HYPOTHESIS: the BIOS parameter block fields of a PrFile2 volume.
typedef struct PF2_BPB {
    u16 bytes_per_sector;
    u16 reserved_sectors;
    u16 root_entries;
    u8 sectors_per_cluster;
    u8 num_fats;
    u32 total_sectors;
    u32 fat_size;
    u8 unk10[0xC];
    u32 fat_type;
    u8 sector_shift;
    u8 cluster_shift;
    u16 unk22;
    u16 root_dir_sectors;
    u8 unk26[6];
    u32 root_start;
    u32 data_start;
    u32 num_clusters;
} PF2_BPB;

// HYPOTHESIS: layout of the PrFile2 volume fields these functions touch.
struct PF2_VOLUME {
    union {
        u8 unk0[0x1648];
        u16 bytes_per_sector;  // HYPOTHESIS: 0x0, the BPB's first field
        PF2_BPB bpb;           // HYPOTHESIS: the BPB is at the start of the volume
        // HYPOTHESIS: the BPB fields PF2_BPB leaves unnamed, and the FSINFO values after it
        struct {
            u8 _pad0[0x10];
            u32 root_dir_cluster;
            u16 fs_info_sector;
            u16 backup_boot_sector;
            u16 ext_flags;
            u8 media;
            u8 _pad1B[0x22 - 0x1B];
            u8 num_active_fats;
            u8 _pad23[0x28 - 0x23];
            u32 active_fat_sector;
            u8 _pad2C[0x38 - 0x2C];
            u32 num_free_clusters;
            u32 last_free_cluster;
        };
    };
    char label[0xC];
    u8 unk1654[0x1F84 - 0x1654];
    s32 last_error;
    u8 unk1F88[4];
    u16 flags;
    u8 unk1F8E[0x1FBC - 0x1F8E];
    void* p_part;
    union {
        u8 unk1FC0[8];
        struct {
            u8 _pad1FC0[4];
            void* format_param;  // HYPOTHESIS: 0x1FC4, from the media information
        };
    };
};

// HYPOTHESIS: the PrFile2 volume set; 26 volumes follow a 0xA0 byte header.
extern struct PF2_VOLUME_SET {
    u8 unk0[0x44];
    s32 last_error;
    u8 unk48[0xA0 - 0x48];
    PF2_VOLUME volumes[26];
} lbl_805644C0;

// HYPOTHESIS: the media insert and eject callback pair.
struct PDM_CALLBACKS {
    void (*insert)(u32);
    void (*eject)(u32);
};

void PFDRV_LoadVolumeLabelFromBuf(PF2_VOLUME* p_vol, u8* buf) {
    VFipf_memcpy(p_vol->label, buf, 11);
    p_vol->label[11] = 0;
}

void PFDRV_MediaEject(u32 part) {
    int i;

    for (i = 0; i < 26; i++) {
        PF2_VOLUME* p_vol = &lbl_805644C0.volumes[i];
        if ((u32)p_vol->p_part == part) {
            if (p_vol->flags & 8) {
                p_vol->flags |= 0x20;
            }
            p_vol->flags &= ~0xC;
        }
    }
}

// TODO: clean up, give variables real names
/* jj_803D6D0C */
#define lbl_805644C0 ((char*)&lbl_805644C0)
static inline void mark(char *p, u32 arg0) {
    if (*(u32 *)(p + 0x1FBC) == arg0)
        *(u16 *)(p + 0x1F8C) |= 0x14;
}
// TODO: clean up, give variables real names
void PFDRV_MediaInsert(u32 arg0) {
    char *p;
    int i;
    p = lbl_805644C0 + 0xA0;
    for (i = 0; i < 26; i++) {
        mark(p, arg0);
        p += 0x1FC8;
    }
}
#undef lbl_805644C0


u32 PFDRV_IsInserted(PF2_VOLUME* p_vol) {
    return (p_vol->flags >> 2) & 1;
}

u32 PFDRV_IsMountRequested(PF2_VOLUME* p_vol) {
    return (p_vol->flags >> 4) & 1;
}

void PFDRV_ClearMountRequested(PF2_VOLUME* p_vol) {
    p_vol->flags &= ~0x10;
}

u32 PFDRV_IsUnmountRequested(PF2_VOLUME* p_vol) {
    return (p_vol->flags >> 5) & 1;
}

void PFDRV_ClearUnmountRequested(PF2_VOLUME* p_vol) {
    p_vol->flags &= ~0x20;
}

int fn_803D7418(PF2_VOLUME* p_vol, u8* buf);
s32 pdm_part_is_boot_sector(const u8* buf);

int PFDRV_init(PF2_VOLUME* p_vol) {
    PDM_CALLBACKS callbacks;
    int err;

    callbacks.insert = PFDRV_MediaInsert;
    callbacks.eject = PFDRV_MediaEject;
    if (pdm_part_register_callback(p_vol->p_part, &callbacks) != 0) {
        return -1;
    }
    err = pdm_part_init(p_vol->p_part);
    if (err != 0) {
        pdm_part_unregister_callback(p_vol->p_part);
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

s32 pdm_part_mount(void* p_part);
s32 fn_803D89A4(void* p_part, PDM_DISK_INFO* p_info);
int pdm_bpb_InitVolumeWithFSINFOSector(PF2_BPB* p_bpb, u8* buf, u32* p_free_count, u32* p_next_free);

int PFDRV_mount(PF2_VOLUME* p_vol) {
    PDM_DISK_INFO info;
    u32 is_hit;
    PF_CACHE_PAGE* p_page;
    u32 num_success;
    int err;

    err = pdm_part_mount(p_vol->p_part);
    if (err != 0) {
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            return 0x1000;
        }
        return -1;
    }
    if (fn_803D89A4(p_vol->p_part, &info) != 0) {
        pdm_part_unmount(p_vol->p_part, 0);
        return -1;
    }
    if (info.media_attr & 1) {
        p_vol->flags |= 2;
    } else {
        p_vol->flags &= ~2;
    }
    if (info.media_attr & 2) {
        void* format_param = info.format_param;
        p_vol->flags |= 0x40;
        p_vol->format_param = format_param;
    }
    if (info.media_attr & 8) {
        p_vol->flags |= 0x80;
    }
    PFCACHE_AllocateDataPage((PF_VOLUME*)p_vol, 0xFFFFFFFF, &p_page, &is_hit);
    err = pdm_part_logical_read(p_vol->p_part, p_page->buffer, 0, 1, 0x200, &num_success);
    if (err != 0) {
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            err = 0x1000;
        } else {
            err = -1;
        }
        PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
        pdm_part_unmount(p_vol->p_part, 0);
        return err;
    }
    if (fn_803D7418(p_vol, p_page->buffer) != 0) {
        PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
        pdm_part_unmount(p_vol->p_part, 0);
        return 7;
    }
    p_vol->num_free_clusters = 0xFFFFFFFF;
    p_vol->last_free_cluster = 0xFFFFFFFF;
    if ((s32)p_vol->bpb.fat_type == 2) {
        err = pdm_part_logical_read(p_vol->p_part, p_page->buffer, p_vol->fs_info_sector, 1, 0x200, &num_success);
        if (err != 0) {
            if (err == 0x15) {
                s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
                lbl_805644C0.last_error = code;
                p_vol->last_error = code;
                err = 0x1000;
            } else {
                err = -1;
            }
            PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
            pdm_part_unmount(p_vol->p_part, 0);
            return err;
        }
        if (pdm_bpb_InitVolumeWithFSINFOSector(&p_vol->bpb, p_page->buffer, &p_vol->num_free_clusters, &p_vol->last_free_cluster) != 0) {
            PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
            pdm_part_unmount(p_vol->p_part, 0);
            return -1;
        }
    }
    PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
    return 0;
}

int PFDRV_unmount(PF2_VOLUME* p_vol, u32 mode) {
    int err;

    err = pdm_part_unmount(p_vol->p_part, mode == 1);
    if (err != 0) {
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
extern int pdm_part_format(void* p_part);

int PFDRV_format(char *arg0) {
    int result;

    result = pdm_part_format(*(void **)(arg0 + 0x1FBC));
    if (result != 0) {
        if (result == 0x15) {
            int t = pdm_part_get_driver_error_code(*(void **)(arg0 + 0x1FBC));
            *(int *)((char*)&lbl_805644C0 + 0x44) = t;
            *(int *)(arg0 + 0x1F84) = t;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

int PFDRV_lread(PF2_VOLUME* p_vol, u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    int err;

    err = pdm_part_logical_read(p_vol->p_part, buf, sector, num_sectors, p_vol->bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

extern int pdm_part_logical_write(void* p_part, const u8* buf, u32 sector, u32 num_sectors, u16 bytes_per_sector, u32* p_num_success);

int PFDRV_lwrite(PF2_VOLUME* p_vol, const u8* buf, u32 sector, u32 num_sectors, u32* p_num_success) {
    int err;

    err = pdm_part_logical_write(p_vol->p_part, buf, sector, num_sectors, p_vol->bytes_per_sector, p_num_success);
    if (err != 0) {
        if (err == 0x15) {
            s32 code = pdm_part_get_driver_error_code(p_vol->p_part);
            lbl_805644C0.last_error = code;
            p_vol->last_error = code;
            return 0x1000;
        }
        return -1;
    }
    return 0;
}

// TODO: clean up, give variables real names
extern s32 pdm_disk_init_disk_manager(void);

// HYPOTHESIS: the volume layer initializer (FAInit passes two null arguments, both unused).
s32 fn_803D72BC(void* config, void* param) {
    return pdm_disk_init_disk_manager();
}

s32 pdm_open_disk(PF2_PDM_INIT_DISK* p_init, PF2_PDM_DISK** pp_disk) {
    s32 err;

    *pp_disk = NULL;
    err = pdm_disk_add_disk(p_init, pp_disk);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 pdm_open_partition(PF2_PDM_DISK* p_disk, u32 partition_id, PF2_PDM_PARTITION** pp_part) {
    s32 err;

    *pp_part = NULL;
    err = pdm_part_get_partition(p_disk, partition_id, pp_part);
    if (err != 0) {
        return err;
    }
    return 0;
}

void pdm_bpb_CalcBPBFields(PF2_BPB* p_bpb) {
    u16 bps = p_bpb->bytes_per_sector;
    u16 spc;
    s32 root_sectors;
    u32 data_start;
    u32 clusters;

    for (p_bpb->sector_shift = 0; (bps >>= 1) != 0; p_bpb->sector_shift++) {
    }
    spc = p_bpb->sectors_per_cluster;
    for (p_bpb->cluster_shift = 0; (spc >>= 1) != 0; p_bpb->cluster_shift++) {
    }
    root_sectors = (p_bpb->bytes_per_sector + (p_bpb->root_entries << 5) - 1) >> p_bpb->sector_shift;
    p_bpb->root_dir_sectors = root_sectors;
    data_start = p_bpb->num_fats * p_bpb->fat_size + ((u16)root_sectors + p_bpb->reserved_sectors);
    p_bpb->data_start = data_start;
    clusters = (p_bpb->total_sectors - data_start) >> p_bpb->cluster_shift;
    p_bpb->num_clusters = clusters;
    if (clusters < 0xFF5) {
        p_bpb->fat_type = 0;
        p_bpb->root_start = p_bpb->reserved_sectors + p_bpb->num_fats * p_bpb->fat_size;
    } else if (clusters < 0xFFF5) {
        p_bpb->fat_type = 1;
        p_bpb->root_start = p_bpb->reserved_sectors + p_bpb->num_fats * p_bpb->fat_size;
    } else {
        p_bpb->fat_type = 2;
        p_bpb->root_start = 0;
    }
}

// HYPOTHESIS: reads a little-endian u16 from a boot sector field that may be unaligned
static inline u16 pdm_bpb_load_u16(const u8* p, const u16* p_aligned) {
    u16 v;

    if ((u32)p & 1) {
        return p[0] | (p[1] << 8);
    }
    v = *p_aligned;
    return (u16)(((v >> 8) & 0xFF) | ((v << 8) & 0xFF00));
}

static inline u32 pdm_bpb_load_u32(const u8* p) {
    u32 raw = *(const u32*)p;

    return (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
}

int fn_803D7418(PF2_VOLUME* p_vol, u8* buf) {
    u32 total_sectors16;
    int result;
    u32 fat_size16;
    u32 fs_version;

    result = 0;
    if (pdm_part_is_boot_sector(buf) == 0) {
        result = 3;
    } else {
        p_vol->bpb.bytes_per_sector = pdm_bpb_load_u16(buf + 0xB, (const u16*)(buf + 0xC));
        p_vol->bpb.sectors_per_cluster = buf[0xD];
        p_vol->bpb.reserved_sectors = pdm_bpb_load_u16(buf + 0xE, (const u16*)(buf + 0xE));
        p_vol->bpb.num_fats = buf[0x10];
        p_vol->bpb.root_entries = pdm_bpb_load_u16(buf + 0x11, (const u16*)(buf + 0x12));
        p_vol->media = buf[0x15];
        total_sectors16 = pdm_bpb_load_u16(buf + 0x13, (const u16*)(buf + 0x14));
        p_vol->bpb.total_sectors = (total_sectors16 == 0) ? pdm_bpb_load_u32(buf + 0x20) : total_sectors16;
        fat_size16 = pdm_bpb_load_u16(buf + 0x16, (const u16*)(buf + 0x16));
        p_vol->bpb.fat_size = (fat_size16 == 0) ? pdm_bpb_load_u32(buf + 0x24) : fat_size16;
        pdm_bpb_CalcBPBFields(&p_vol->bpb);
        switch (p_vol->bpb.fat_type) {
        case 0:
        case 1:
            if (fat_size16 == 0) {
                result = 4;
            }
            break;
        case 2:
            if (total_sectors16 != 0 || fat_size16 != 0) {
                result = 4;
            }
            fs_version = pdm_bpb_load_u16(buf + 0x2A, (const u16*)(buf + 0x2A));
            p_vol->ext_flags = pdm_bpb_load_u16(buf + 0x28, (const u16*)(buf + 0x28));
            p_vol->root_dir_cluster = pdm_bpb_load_u32(buf + 0x2C);
            p_vol->fs_info_sector = pdm_bpb_load_u16(buf + 0x30, (const u16*)(buf + 0x30));
            p_vol->backup_boot_sector = pdm_bpb_load_u16(buf + 0x32, (const u16*)(buf + 0x32));
            p_vol->bpb.root_start = p_vol->bpb.data_start + ((p_vol->root_dir_cluster - 2) << p_vol->bpb.cluster_shift);
            if (fs_version != 0) {
                result = 4;
            }
            break;
        default:
            result = 4;
            break;
        }
        if (p_vol->ext_flags & 0x80) {
            p_vol->num_active_fats = 1;
            p_vol->active_fat_sector = p_vol->bpb.reserved_sectors + (p_vol->ext_flags & 7) * p_vol->bpb.fat_size;
        } else {
            p_vol->num_active_fats = p_vol->bpb.num_fats;
            p_vol->active_fat_sector = p_vol->bpb.reserved_sectors;
        }
    }
    return result;
}

int pdm_bpb_InitVolumeWithFSINFOSector(PF2_BPB* p_bpb, u8* buf, u32* p_free_count, u32* p_next_free) {
    u32* words = (u32*)buf;
    u32 lead_sig;
    u32 struct_sig;
    u32 trail_sig;
    u32 free_count;
    u32 next_free;
    u32 raw;

    *p_free_count = 0xFFFFFFFF;
    *p_next_free = 0xFFFFFFFF;
    raw = words[0];
    lead_sig = (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
    if (lead_sig == 0x41615252) {
        raw = words[0x79];
        struct_sig = (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
        if (struct_sig == 0x61417272) {
            raw = words[0x7F];
            trail_sig = (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
            if (trail_sig == 0xAA550000) {
                raw = words[0x7A];
                free_count = (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
                raw = words[0x7B];
                next_free = (raw >> 24) | ((raw >> 8) & 0xFF00) | ((raw << 8) & 0xFF0000) | (raw << 24);
                if (free_count >= 2 && free_count < p_bpb->num_clusters + 2) {
                    *p_free_count = free_count;
                }
                if (next_free >= 2 && next_free < p_bpb->num_clusters + 2) {
                    *p_next_free = next_free;
                }
            }
        }
    }
    return 0;
}
