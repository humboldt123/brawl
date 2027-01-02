#ifndef FAT_FAT_VF_H
#define FAT_FAT_VF_H

// Typed view of the VF library (Nintendo's wrapper around eSOL PrFile2) for the
// FAT units. The structure layouts are the DWARF-derived ones of the Wii Sports
// decompilation (include/ogws/revolution/VF/vf_struct.h); Brawl links a later
// build of the same library, and the sizes below match its .bss objects.
// The FA (SD card) PrFile2 copy in pf_clib.c/pf_str.c already uses these names, so the VF copy gets a _vf suffix.
#define VFipf_toupper VFipf_toupper_vf
#define VFipf_memcpy VFipf_memcpy_vf
#define VFipf_memset VFipf_memset_vf
#define VFipf_strlen VFipf_strlen_vf
#define VFipf_strcpy VFipf_strcpy_vf
#define VFipf_strcmp VFipf_strcmp_vf
#define VFipf_strncmp VFipf_strncmp_vf
#define VFipf_w_strlen VFipf_w_strlen_vf
#define VFipf_w_strcpy VFipf_w_strcpy_vf
#define VFipf_w_strncmp VFipf_w_strncmp_vf
#define VFiPF_GET_LE_U16 VFiPF_GET_LE_U16_vf
#define VFiPFSTR_GetCodeMode VFiPFSTR_GetCodeMode_vf
#define VFiPFSTR_SetLocalStr VFiPFSTR_SetLocalStr_vf
#define VFiPFSTR_GetStrPos VFiPFSTR_GetStrPos_vf
#include <stddef.h>
#include <types.h>
#include <revolution/OS/OSMutex.h>
#include <ogws/revolution/VF/vf_struct.h>
#include <ogws/revolution/VF/pf_cache.h>
#include <ogws/revolution/VF/pf_dir.h>
#include <ogws/revolution/VF/pf_driver.h>
#include <ogws/revolution/VF/pf_entry.h>
#include <ogws/revolution/VF/pf_fat.h>
#include <ogws/revolution/VF/pf_fat12.h>
#include <ogws/revolution/VF/pf_fat16.h>
#include <ogws/revolution/VF/pf_fat32.h>
#include <ogws/revolution/VF/pf_fatfs.h>
#include <ogws/revolution/VF/pf_file.h>
#include <ogws/revolution/VF/pf_path.h>
#include <ogws/revolution/VF/pf_sector.h>
#include <ogws/revolution/VF/pf_service.h>
#include <ogws/revolution/VF/pf_str.h>
#include <ogws/revolution/VF/pf_system.h>
#include <ogws/revolution/VF/pf_api_util.h>
#include <ogws/revolution/VF/pf_volume.h>
#include <ogws/revolution/VF/pdm_bpb.h>
#include <ogws/revolution/VF/pdm_disk.h>
#include <ogws/revolution/VF/pdm_dskmng.h>
#include <ogws/revolution/VF/pdm_mbr.h>
#include <ogws/revolution/VF/pdm_partition.h>
#include <ogws/revolution/VF/nand_drv.h>
#include <ogws/revolution/VF/d_common.h>
#include <ogws/revolution/VF/d_hash.h>
#include <ogws/revolution/VF/d_vf_sys.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FAT_VF_CHECK_LAYOUT(cond) __static_assert(cond, #cond)

FAT_VF_CHECK_LAYOUT(sizeof(PF_CACHE_PAGE) == 0x28);
FAT_VF_CHECK_LAYOUT(sizeof(PF_DIR_ENT) == 0x240);
FAT_VF_CHECK_LAYOUT(sizeof(PF_SFD) == 0x290);
FAT_VF_CHECK_LAYOUT(sizeof(PF_SDD) == 0x280);
FAT_VF_CHECK_LAYOUT(sizeof(PF_FILE) == 0x30);
FAT_VF_CHECK_LAYOUT(sizeof(PF_ENT_ITER) == 0x70);
FAT_VF_CHECK_LAYOUT(sizeof(PF_VOLUME) == 0x1898);
FAT_VF_CHECK_LAYOUT(offsetof(PF_VOLUME, cache) == 0x15E8);
FAT_VF_CHECK_LAYOUT(offsetof(PF_VOLUME, flags) == 0x1878);
FAT_VF_CHECK_LAYOUT(offsetof(PF_VOLUME, p_part) == 0x188C);
FAT_VF_CHECK_LAYOUT(sizeof(PF_VOLUME_SET) == 0x27FB8);
FAT_VF_CHECK_LAYOUT(offsetof(PF_VOLUME_SET, volumes) == 0x48);
FAT_VF_CHECK_LAYOUT(sizeof(PDM_DISK) == 0x34);
FAT_VF_CHECK_LAYOUT(sizeof(PDM_PARTITION) == 0x2C);
FAT_VF_CHECK_LAYOUT(sizeof(PDM_DISK_SET) == 0xB64);
FAT_VF_CHECK_LAYOUT(offsetof(PDM_DISK_SET, partition) == 0x6EC);
FAT_VF_CHECK_LAYOUT(sizeof(VF_DRIVE_INFO) == 0x14);
FAT_VF_CHECK_LAYOUT(sizeof(VF_HANDLE_TYPE) == 0x140);

// HYPOTHESIS: the search state of the directory-find calls (PrFile2's PF_DTA).
typedef struct PF_DTA {
    u32 unk0;
    u32 unk4;
    struct PF_VOLUME* p_vol;  // 0x8
    u32 start_cluster;        // 0xC
    u32 index;                // 0x10
    u32 status;               // 0x14
    u8 num_entry_LFNs;        // 0x18
    u8 ordinal;               // 0x19
    u8 check_sum;             // 0x1A
    s8 attr;                  // 0x1B
    u8 pattern[0x208];        // 0x1C
    u16 time;                 // 0x224
    u16 date;                 // 0x226
    u32 file_size;            // 0x228
    u8 attr_out;              // 0x22C
    s8 file_name[13];         // 0x22D
    s8 long_name[0x20A];      // 0x23A
    u16 w_pattern[0x104];     // 0x444
    u16 w_file_name[13];      // 0x64C
    u16 w_long_name[261];     // 0x666
} PF_DTA;
FAT_VF_CHECK_LAYOUT(offsetof(PF_DTA, pattern) == 0x1C);
FAT_VF_CHECK_LAYOUT(offsetof(PF_DTA, w_pattern) == 0x444);
FAT_VF_CHECK_LAYOUT(offsetof(PF_DTA, w_long_name) == 0x666);

// One entry of the per-FAT-type value table (lbl_804169B0); the third word is
// what VFiPFFAT_GetValueOfEOC2 returns.
typedef struct PF_FAT_VALUES {
    u32 bad;
    u32 eoc1;
    u32 eoc2;
    u32 fat0_mask;
    u32 fat1;
} PF_FAT_VALUES;
extern const PF_FAT_VALUES lbl_804169B0[3];

// VFiPFAPI_convertError's PrFile2 -> VF error table.
extern s32 lbl_80492730[0xA0 / 4];

// HYPOTHESIS: d_hash name table entry; dHash_InitHashTable clears key and used.
typedef struct dHashEntry {
    u16 key;
    u8 unk2[14];
    u8 used;
    u8 arg;
} dHashEntry;
FAT_VF_CHECK_LAYOUT(sizeof(dHashEntry) == 0x12);
extern dHashEntry lbl_80563360[31];

typedef s32 (*VFSysCheckExistPrfFileFunc)(struct VF_HANDLE_DEVICE*, const s8*, void*, u32);
extern VFSysCheckExistPrfFileFunc lbl_804927D0[4];

// HYPOTHESIS: the time stamp callback fills the current date and time.
typedef void (*VFTimeStampCallback)(struct PF_SYS_DATE*, struct PF_SYS_TIME*);

// Path separators used by the directory and volume calls.
extern s8 lbl_8059FE30[4];
extern s8 lbl_8059FE60[2];

// HYPOTHESIS: the PrFile2 volume set (VFipf_vol_set in OpenRVL's pf_volume.h) and
// the disk manager's disk/partition set; kept under their address labels.
extern PF_VOLUME_SET lbl_8053B248;
extern PDM_DISK_SET lbl_8053A6E0;

// The VF system layer: its API mutex, per-drive information and handle table.
extern OSMutex lbl_80563200;
extern VF_DRIVE_INFO lbl_80563590[26];
extern PF_SYSTEM_SET lbl_805A1200;  // VFiPF_InitLockFile
extern u32 lbl_805A1208;              // VFIsAvailable
extern u32 lbl_805A120C;              // HYPOTHESIS: API mutex initialized
extern u32 lbl_805A1210;              // number of handles in lbl_805A1220
extern s32 lbl_805A1214;              // last VF error
extern VF_HANDLE_TYPE* lbl_805A1220;  // handle table
extern VFTimeStampCallback lbl_805A1224;

// Unnamed buffers defined in fat.c.
extern u8 lbl_80563218[0x68];
extern u8 lbl_80563280[0xD0];
extern u8 lbl_80563350[0x10];
extern unsigned char lbl_805A1218[0x4] __attribute__((aligned(4)));
extern unsigned char lbl_805A121C[0x4] __attribute__((aligned(4)));

// Functions of this library that our symbols do not name yet. HYPOTHESIS names
// from the Wii Sports VF headers, by address order.
int VFipf_toupper(int c);                                    // VFipf_toupper
void* VFipf_memcpy(void* dst, const void* src, u32 length); // VFipf_memcpy
void* VFipf_memset(void* dst, int c, u32 length);           // VFipf_memset
u32 VFipf_strlen(const s8* s);                              // VFipf_strlen
s8* VFipf_strcpy(s8* dst, const s8* src);                   // VFipf_strcpy
s32 VFipf_strcmp(u8* s1, u8* s2);                           // VFipf_strcmp
s32 VFipf_strncmp(u8* s1, u8* s2, u32 length);               // VFipf_strncmp
s32 VFiPFCODE_Combine_Width(s16 oem_width, s16 uni_width);
void VFiPFCODE_Divide_Width(unsigned int width, short* oem_width, short* uni_width);
u16 VFiPF_GET_LE_U16(const u8* buf);                            // VFiPF_GET_LE_U16
s32 VFipf_w_strlen(const u16* s);
u16* VFipf_w_strcpy(u16* dst, const u16* src);
s32 VFipf_w_strncmp(u16* s1, u16* s2, s32 length);
void fn_803A9958(u8* p_str, u32 length);
void fn_803A9A70(PF_STR* p_str, u32 code_mode);
s32 fn_803ACCC8(PDM_DISK* p_disk, u16 part_id, PDM_PARTITION** pp_part); // VFipdm_part_open_partition
void VFiPFCLUSTER_UpdateLastAccessCluster(PF_FILE* p_file, u32 sector);
s32 VFiPFCLUSTER_AppendCluster(PF_FILE* p_file, u32 byte, u32* p_success, u32* sector);
s32 VFiPFCLUSTER_GetAppendSize(PF_FILE* p_file, u32* p_size);
s32 VFipdm_disk_do_get_permission(struct PDM_DISK* p_disk, struct PDM_DISK* lp_disk);        // VFipdm_disk_do_get_permission
s32 VFipdm_disk_open_disk(struct PDM_INIT_DISK* p_init_disk_tbl, struct PDM_DISK** pp_disk); // VFipdm_disk_open_disk
s32 VFipdm_disk_close_disk(struct PDM_DISK* p_disk);                                  // VFipdm_disk_close_disk
s32 fn_803B11A4(struct PF_VOLUME* p_vol, struct PF_STR* p_path);
s32 VFiPFDIR_p_fsnext(PF_DTA* p_dta);
s32 VFiPFDIR_p_fsfirst(struct PF_VOLUME* p_vol, struct PF_STR* p_path, s8 attr, PF_DTA* p_dta);
s32 VFiPFDIR_fsnext(PF_DTA* p_dta);
s32 fn_803B0920(struct PF_VOLUME* p_vol, struct PF_STR* p_path, u32 unk2, PF_DTA* p_dta);
s32 fn_803B1E20(struct PF_STR* p_path);
s32 VFiPFDIR_chdir(struct PF_STR* p_path);
s32 VFiPFENT_RecalcEntryIterator(struct PF_ENT_ITER* p_iter, u32 may_allocate);
s32 VFiPFENT_ITER_IteratorInitialize(struct PF_ENT_ITER* p_iter, u32 index_start_from);
s32 VFiPFENT_ITER_Advance(struct PF_ENT_ITER* p_iter, u32 may_allocate);
s32 VFiPFENT_ITER_GetEntryOfPath(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, struct PF_VOLUME* p_vol, struct PF_STR* p_path, u32 no_look_last_token);
s32 fn_803B4910(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, struct PF_VOLUME* p_vol, struct PF_STR* p_path, u32 wildcard, u32 no_look_last_token);
s32 fn_803B5644(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, struct PF_VOLUME* p_vol, struct PF_STR* p_path);
s32 fn_803BD16C(struct PF_STR* p_path, struct PF_STR* p_dir_path, struct PF_STR* p_filename, u32 wildcard); // VFiPFPATH_DoSplitPath
s32 fn_803BE3D0(struct PF_STR* p_path, struct PF_STR* p_dir_path, struct PF_STR* p_filename);
void fn_803BF90C(u8* pattern, u8* unk, struct PF_STR* p_filename);
s32 VFiPFCODE_CP932_OEM2Unicode(const s8* cp932_src, u16* uc_dst);
s32 VFiPFCODE_CP932_Unicode2OEM(const u16* uc_src, s8* cp932_dst);
s32 VFiPFCODE_CP932_OEMCharWidth(const s8* buf);
s32 VFiPFCODE_CP932_isOEMMBchar(u32 value, s32 type);
s32 VFiPFCODE_CP932_UnicodeCharWidth(const u16* buf);
u32 VFiPFCODE_CP932_isUnicodeMBchar(u16 uc_src, u32 num);
s32 fn_803B1D30(struct PF_STR* p_path, void* p_stat);
s32 VFipf2_chdir(const s8* path);
struct PF_FILE* VFipf2_create(const s8* path);
s32 fn_803C1F84(s8 drv_char, const u8* param);
s32 VFipf2_format(s8 drv_char, const u8* param);
s32 VFipf2_fsnext(PF_DTA* p_dta);
s32 VFipf2_mkdir(const s8* path);
s32 VFipf2_detach(s8 drv_char);
s32 VFipf2_fclose(struct PF_FILE* p_file);
s32 VFipf2_fseek(struct PF_FILE* p_file, s32 offset, s32 origin);
s32 VFipf2_unmount(s8 drv_char, u32 mode);
s8* VF_path2handleidx(s32* o_handle_idx_p, const s8* i_path_p);
s32 fn_803C63FC(void* unk0, s8* path, u32 unk2);
s32 fn_803C64EC(void* unk0, s32 handle_idx, s8* path, u32 unk3);
void fn_803C68D8(u32 i_handleIdx);
// Per-drive NAND access functions (normal or private namespace).
typedef struct VFNandFuncs {
    s32 (*create)(const char* path, u8 perm, u8 attr);
    s32 (*open)(const char* path, struct NANDFileInfo* info, u8 accType);
    s32 (*createDir)(const char* path, u8 perm, u8 attr);
    s32 (*remove)(const char* path);
} VFNandFuncs;
FAT_VF_CHECK_LAYOUT(sizeof(VFNandFuncs) == 0x10);
extern VFNandFuncs lbl_80563798[26];

// NAND retry policy: number of attempts and the delay between them (ms)
extern s32 lbl_805A1228;
extern s32 lbl_805A122C;
extern const struct PDM_FUNCTBL lbl_8041AC68;  // nanddrv function table
s32 VFi_nanddrv_init_drv_tbl(PDM_DISK_TBL* p_disk_tbl, u32 ui_ext);

s32 VFi_NandCreate(const char* path, u8 perm, u8 attr);
s32 VFi_NandPrivateCreate(const char* path, u8 perm, u8 attr);
s32 VFi_NandDelete(const char* path);
s32 VFi_NandPrivateDelete(const char* path);
s32 VFi_NandOpen(const char* path, struct NANDFileInfo* info, u8 accType);
s32 VFi_NandPrivateOpen(const char* path, struct NANDFileInfo* info, u8 accType);
s32 VFi_NandCreateDir(const char* path, u8 perm, u8 attr);
s32 VFi_NandPrivateCreateDir(const char* path, u8 perm, u8 attr);
s32 nanddrv_pwrite(struct PDM_DISK* p_disk, const u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success);
s32 nanddrv_finalize(struct PDM_DISK* p_disk);
s32 nanddrv_get_disk_info(struct PDM_DISK* p_disk, struct PDM_DISK_INFO* p_disk_info);
s32 dCommon_FlushFromVol(struct PF_VOLUME* p_vol, int i_setLastDeviceError);

// Callees of the d_vf wrappers; real names from the map.
void VFSysFinalize(void);
s32 VFSysFileSearchNext(void* info);
s32 VFSysFormatDrive(s32 handle_idx);
s32 VFSysCreatePrfFileNANDFlash(const s8* i_path, u32 i_size);
s32 VFSysCreateDir(s32 handle_idx, const s8* path);
s32 VFSysCreateDir_current(const s8* path);
s32 VFSysChangeDir(s32 handle_idx, const s8* path);
s32 VFSysChangeDir_current(const s8* path);
s32 VFiPFDIR_fsfirst(struct PF_STR* p_path, u32 attr, PF_DTA* p_dta);

#ifdef __cplusplus
}
#endif

#endif
