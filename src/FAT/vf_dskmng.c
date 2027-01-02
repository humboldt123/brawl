#include <types.h>
#include <FAT/fat_vf.h>

// VF disk manager API.
// Function bodies derived from https://github.com/jj-link/brawl.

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

// TODO: clean up, give variables real names
s32 VFipdm_close_disk(PDM_DISK* p_disk) {
    if (p_disk == NULL) {
        return 1;
    }
    return VFipdm_disk_close_disk(p_disk);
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
