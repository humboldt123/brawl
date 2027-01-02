#include <types.h>
#include <FAT/pf2.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

s32 fn_803D6598(s16 oem_width, s16 uni_width); // PFCODE_Combine_Width (pf_clib.c)

// The CP932 to Unicode table (see the .inc file for its layout).
const u16 lbl_8041B120[45][189] = {
#include <FAT/pf_cp932_table.inc>
};

// PFCODE_CP932_OEM2Unicode: converts one CP932 character to Unicode; returns the combined widths (CP932 bytes, Unicode
// bytes). Undefined codes become '_'. Same as VFiPFCODE_CP932_OEM2Unicode of the VF copy (fat.c).
s32 fn_803EAEAC(const s8* cp932_src, u16* uc_dst) {
    s32 i;
    s32 j;
    u8 cp932_lead;
    u8 cp932_trail;

    cp932_lead = cp932_src[0];
    cp932_trail = cp932_src[1];

    if (cp932_lead < 0x80) {
        *uc_dst = cp932_lead;
        return fn_803D6598(1, 2);
    }

    // half-width katakana
    if (cp932_lead >= 0xA1 && cp932_lead <= 0xDF) {
        *uc_dst = (u16)(cp932_lead + 0xFEC0);
        return fn_803D6598(1, 2);
    }

    if (cp932_lead == 0x80 || cp932_lead == 0x85 || cp932_lead == 0x86 || cp932_lead == 0xA0 || cp932_lead == 0xEB ||
        cp932_lead == 0xEC || (cp932_lead >= 0xEF && cp932_lead <= 0xF9) || (cp932_lead >= 0xFD && cp932_lead == 0xFF)) {
        *uc_dst = 0x5F;
        return fn_803D6598(1, 2);
    }

    if (cp932_trail >= 0xFD) {
        *uc_dst = 0x5F;
        return fn_803D6598(1, 2);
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
        return fn_803D6598(1, 2);
    }

    j = cp932_trail - 0x40;
    if (j < 0 || j >= 189) {
        *uc_dst = 0x5F;
        return fn_803D6598(1, 2);
    }

    *uc_dst = lbl_8041B120[i][j];
    if (*uc_dst == 0) {
        *uc_dst = 0x5F;
        return fn_803D6598(1, 2);
    }
    return fn_803D6598(2, 2);
}

// PFCODE_CP932_Unicode2OEM: converts one Unicode character to CP932 by searching the table. Same as
// VFiPFCODE_CP932_Unicode2OEM of the VF copy (fat.c).
s32 fn_803EB068(const u16* uc_src, s8* cp932_dst) {
    s32 i;
    s32 j;
    u16* p_table;
    u8 uc_lead;
    u8 uc_trail;
    u16 uc;
    u16 cp932;

    uc_lead = *uc_src & 0xFF;
    uc_trail = *uc_src >> 8;

    if ((uc_lead < 0x80) && (uc_trail == 0)) {
        cp932_dst[0] = (u8)uc_lead;
        cp932_dst[1] = 0;
        return fn_803D6598(1, 2);
    }

    uc = (u16)((uc_trail << 8) + uc_lead);
    // half-width katakana
    if ((0xFF61 <= uc) && (uc <= 0xFF9F)) {
        cp932_dst[0] = (u8)(uc - 0xFEC0);
        cp932_dst[1] = 0;
        return fn_803D6598(1, 2);
    }

    if (uc == 0x5F) {
        cp932_dst[0] = 0x5F;
        return fn_803D6598(1, 2);
    }

    i = 0;
    while (i < 45) {
        p_table = (u16*)lbl_8041B120[i];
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
        return fn_803D6598(1, 2);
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
        return fn_803D6598(1, 2);
    }

    cp932_dst[1] = (u8)(cp932 & 0xFF);
    cp932_dst[0] = (cp932 >> 8) & 0xFF;
    return fn_803D6598(2, 2);
}

// TODO: clean up, give variables real names
s16 fn_803EB2D0(const s8* buf) {
    u16 uc;
    short oem_width;
    short uni_width;

    fn_803D65A4(fn_803EAEAC(buf, &uc), &oem_width, &uni_width);
    return oem_width;
}

// TODO: clean up, give variables real names
s32 fn_803EB304(s32 arg0, s32 arg1)
{
    u8 c = arg0;

    switch (arg1) {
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

// TODO: clean up, give variables real names
s16 fn_803EB380(const u16* buf) {
    s8 oem[4];
    short oem_width;
    short uni_width;

    fn_803D65A4(fn_803EB068(buf, oem), &oem_width, &uni_width);
    return uni_width;
}

s32 PFCODE_CP932_isUnicodeMBchar() {
    return 0;
}
