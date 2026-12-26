#pragma once

#include <types.h>
#include <FAT/pf2.h>

// The FAT code of the second PrFile2 copy: pf_fat.c and one file per kind of FAT (pf_fat12.c, pf_fat16.c, pf_fat32.c).

// HYPOTHESIS: layout of the second PrFile2 volume as far as the FAT code uses it; the BPB leads
// it as in the VF copy, and the driver callback with its argument sit near the end.
struct PF2_VOLUME {
    PF_BPB bpb;
    u32 num_free_clusters;
    u32 last_free_cluster;
    u8 unk40[0x1F84 - 0x40];
    void* p_callback_arg;
    u8 unk1F88[0x1FAC - 0x1F88];
    u16 fsi_flag;
    u8 unk1FAE[0x1FC0 - 0x1FAE];
    int (*p_callback)(void*);
};

s32 PFFAT12_ReadFATEntry(PF2_VOLUME* p_vol, u16 cluster, u32* p_value);
s32 PFFAT12_WriteFATEntry(PF2_VOLUME* p_vol, u16 cluster, u16 value);
s32 PFFAT12_WriteFATEntryWithBuf(PF2_VOLUME* p_vol, u16 cluster, u16 value, PF_CACHE_PAGE* p_page);
s32 PFFAT12_ReadFATEntryWithBuf(PF2_VOLUME* p_vol, u16 cluster, u32* p_value, PF_CACHE_PAGE* p_page);

s32 PFFAT16_ReadFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32* p_value);
s32 PFFAT16_WriteFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32 value);
s32 PFFAT16_WriteFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32 value, PF_CACHE_PAGE* p_page);
s32 PFFAT16_ReadFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32* p_value, PF_CACHE_PAGE* p_page);

s32 PFFAT32_ReadFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32* p_value);
s32 PFFAT32_WriteFATEntry(PF2_VOLUME* p_vol, u32 cluster, u32 value);
s32 PFFAT32_WriteFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32 value, PF_CACHE_PAGE* p_page);
s32 PFFAT32_ReadFATEntryWithBuf(PF2_VOLUME* p_vol, u32 cluster, u32* p_value, PF_CACHE_PAGE* p_page);

s32 PFFAT_ReadFATSector(PF2_VOLUME* p_vol, PF_CACHE_PAGE* p_page, u32 cluster);
s32 PFFAT_SearchForNumFreeClusters(PF2_VOLUME* p_vol, u32 start_cluster, u32 end_cluster, u32 num_cluster, u32* p_start_free_cluster, u32* p_last_free_cluster);
s32 PFFAT_ResetCluster(PF_VOLUME* p_vol, u32 cluster);
s32 PFFAT_FindClusterLink(PF_FFD* p_ffd, u32 chain_index, u32* p_cluster, u32* is_found);
s32 PFFAT_FindClusterLinkWithBuf(PF_FFD* p_ffd, u32 chain_index, u32* p_cluster, u32* is_found, PF_CACHE_PAGE* p_page);
s32 PFFAT_ReadCluster(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32* p_next_cluster, u32* p_chk_clstlnk);
s32 PFFAT_ReadClusterWithBuf(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32* p_next_cluster, u32* p_chk_clstlnk, PF_CACHE_PAGE* p_page);
s32 PFFAT_WriteCluster(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32 next_cluster, u32 use_clstlnk);
s32 PFFAT_WriteClusterWithBuf(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32 next_cluster, u32 use_clstlnk, PF_CACHE_PAGE* p_page);
s32 PFFAT_DoAllocateChain(struct PF_FFD* p_ffd, u32 chain_len, u32 chain_index, u32* p_chain_start, u32* p_last_allocated, u32 reset_cluster);
s32 PFFAT_GetClusterInChain(struct PF_FFD* p_ffd, u32 chain_index, u32 mode, u32 num_cluster, u32* locate_start, u32* locate_end);
s32 PFFAT_GetClusterContinuousSectorInChain(PF_FFD* p_ffd, u32 initial_cluster, u32 chain_index, u32 size, u32* p_num_sector);
s32 PFFAT_GetClusterAllocatedInChain(PF_FFD* p_ffd, u32 initial_cluster, u32 chain_index, u32 size, u32* p_num_clusters);
s32 PFFAT_GetClusterSpecified(PF_FFD* p_ffd, u32 chain_index, u32 may_allocate, u32* p_cluster);
s32 PFFAT_GetClusterAllocated(PF_FFD* p_ffd, u32 chain_index, u32 num_cluster, u32* p_cluster);
// The sector of a file sector index. Same as VFiPFFAT_GetSector of the VF copy (fat.c),
// without the sector count output; the FA build divides by the BPB sizes instead of shifting.
s32 PFFAT_GetSector(PF_FFD* p_ffd, u32 file_sector_index, u32 mode, u32 size, u32* p_sector);
u32 PFFAT_GetSectorSpecified(PF_FFD* p_ffd, u32 index, u32 may_allocate, u32* p_cluster);
int PFFAT_GetSectorAllocated(PF_FFD* p_ffd, u32 index, u32 size, u32* p_cluster);
s32 PFFAT_getContinuousSector(PF_FFD* p_ffd, u32 file_sector_index, u32 size, u32* p_sector, u32* p_num_sector);
int PFFAT_CountAllocatedClusters(PF_FFD* p_ffd, u32 size, u32* p_num_alloc_clusters);
s32 PFFAT_CountFreeClusters(PF2_VOLUME* p_vol, u32* p_num_free_clusters);
s32 PFFAT_FreeChain(PF_FFD* p_ffd, u32 cluster, u32 chain_index, u32 size);
s32 PFFAT_getBeforeChain(PF2_VOLUME* p_vol, u32 cluster, u32 target_cluster, u32* p_before_cluster);
s32 PFFAT_InitFATRegion(PF2_VOLUME* p_vol);
s32 PFFAT_MakeRootDir(PF2_VOLUME* p_vol);
s32 PFFAT_RefreshFSINFO(PF2_VOLUME* p_vol);
void PFFAT_InitHint(PF_FAT_HINT* p_hint);
int PFFAT_ResetFFD(PF_FFD* p_ffd, u32* p_start_cluster);
// PFFAT_InitFFD; the FFD layout is the VF one.
int PFFAT_InitFFD(PF_FFD* p_ffd, PF_FAT_HINT* p_hint, PF_VOLUME* p_vol, u32* p_start_cluster);
int PFFAT_FinalizeFFD(PF_FFD* p_ffd);
