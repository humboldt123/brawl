#include <types.h>
#include <FAT/fat_vf.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

// The CP932 to Unicode table (see the .inc file for its layout).
const u16 lbl_804169F0[45][189] = {
#include <FAT/pf_cp932_table.inc>
};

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

u32 VFiPFCODE_CP932_isUnicodeMBchar(u16 uc_src, u32 num) {
    return 0;
}
