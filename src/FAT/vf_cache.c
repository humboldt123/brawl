#include <types.h>
#include <FAT/fat_vf.h>

// VF cache and cluster routines, derived from https://github.com/jj-link/brawl.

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

// TODO: clean up - inline helper adapted from the ogws pf_cache.c donor (static + inlined in retail)
static inline s32 VFiPFCACHE_ClearModified(struct PF_VOLUME* p_vol, struct PF_CACHE_PAGE* p_head) {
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

PF_CACHE_PAGE* VFiPFCACHE_SearchDataCache(PF_VOLUME* p_vol, u32 sector) {
    return VFiPFCACHE_SearchForPage(p_vol, p_vol->cache.p_current_data, sector);
}

s32 VFiPFCACHE_FlushFATCache(PF_VOLUME* p_vol) {
    s32 err = VFiPFCACHE_DoFlushCache(p_vol, p_vol->cache.p_current_fat);
    if (err != 0) {
        return err;
    }
    return 0;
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
