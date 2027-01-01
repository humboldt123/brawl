#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026DBF8(TMCC_ImageInfo* img, TMCC_UsrParam* usr) {
    int tilesX;
    int tilesY;

    switch (usr->unk2E) {
    case 0:
        img->cvtFn = fn_8026DCEC;
        img->cvtEdgeFn = fn_8026E2B4;
        break;
    case 1:
        img->cvtFn = fn_8026DF60;
        img->cvtEdgeFn = fn_8026E4AC;
        break;
    case 2:
        img->cvtFn = fn_8026E104;
        img->cvtEdgeFn = fn_8026E6A8;
        break;
    default:
        return -0x70;
    }
    tilesX = (usr->unk30 / 4) + (usr->unk30 % 4 ? 1 : 0);
    tilesY = (usr->unk32 / 4) + (usr->unk32 % 4 ? 1 : 0);
    usr->unk48 = tilesX << 2;
    usr->unk4C = tilesY << 2;
    return 0;
}

// RGBA8 textures are stored as 4x4 tiles, each an AR block (plane 0) followed by a GB block (plane 1)
static inline u16 getTexelRGBA8(u16* src, int stride, int i, int j, int plane) {
    return src[((j & 3) << 2) + (i & 3) + ((((i >> 2) << 1) + plane + (j >> 2) * stride) << 4)];
}

// HYPOTHESIS: a texel holds two 8-bit channels (A,R in plane 0 and G,B in plane 1).
static inline int texelHi(u16 texel) {
    return texel >> 8;
}

static inline int texelLo(u16 texel) {
    return texel & 0xFF;
}

static inline u16 calcY(int r, int g, int b) {
    return (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
}

int fn_8026DCEC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int j;
    u16* src;
    u8* pY;
    u8 r;
    u8 g;
    u8 b;
    u8* pCb;
    u8* pCr;
    int w;
    int h;
    int i;
    int xEnd;
    int yEnd;
    int tileStride;
    int ar;
    int gb;

    tileStride = (usr->unk48 >> 2) << 1;
    pCb = (u8*)mcu->data + 0x100;
    h = 8 / usr->unk2C;
    pCr = (u8*)mcu->data + 0x140;
    w = 32 / usr->unk2C;
    yEnd = y + h;
    pY = (u8*)mcu->data;
    src = usr->unk64;
    xEnd = x + w;

    for (j = y; j < yEnd; j++) {
        for (i = x; i < xEnd; i += 4) {
            ar = getTexelRGBA8(src, tileStride, i, j, 0);
            gb = getTexelRGBA8(src, tileStride, i, j, 1);
            r = texelLo(ar);
            g = texelHi(gb);
            b = texelLo(gb);
            pY[0] = calcY(r, g, b);
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;
            ar = getTexelRGBA8(src, tileStride, i + 1, j, 0);
            gb = getTexelRGBA8(src, tileStride, i + 1, j, 1);
            r = texelLo(ar);
            g = texelHi(gb);
            b = texelLo(gb);
            pY[1] = calcY(r, g, b);
            ar = getTexelRGBA8(src, tileStride, i + 2, j, 0);
            gb = getTexelRGBA8(src, tileStride, i + 2, j, 1);
            r = texelLo(ar);
            g = texelHi(gb);
            b = texelLo(gb);
            pY[2] = calcY(r, g, b);
            ar = getTexelRGBA8(src, tileStride, i + 3, j, 0);
            gb = getTexelRGBA8(src, tileStride, i + 3, j, 1);
            r = texelLo(ar);
            g = texelHi(gb);
            b = texelLo(gb);
            pY[3] = calcY(r, g, b);

            pY += 4;
        }
        pY += 32 - w;
        pCb += (32 - w) >> 2;
        pCr += (32 - w) >> 2;
    }
    return 0;
}

int fn_8026DF60(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int j;
    int g;
    u16* src;
    int b;
    u8* pY;
    int r;
    u8* pCb;
    u8* pCr;
    int i;
    int w;
    int h;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    tileStride = (usr->unk48 >> 2) << 1;
    pCr = (u8*)mcu->data + 0xC0;
    w = 16 / usr->unk2C;
    h = 8 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        for (i = x; i < xEnd; i += 2) {
            g = getTexelRGBA8(src, tileStride, i, j, 1);
            r = getTexelRGBA8(src, tileStride, i, j, 0) & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = calcY(r, g, b);
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            g = getTexelRGBA8(src, tileStride, i + 1, j, 1);
            r = getTexelRGBA8(src, tileStride, i + 1, j, 0) & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += 16 - w;
        pCb += (16 - w) >> 1;
        pCr += (16 - w) >> 1;
    }
    return 0;
}

int fn_8026E104(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u16* row;
    int rowTile;
    int yOdd;
    int j;
    int g;
    u16* src;
    int b;
    u8* pY;
    int r;
    u8* pCb;
    u8* pCr;
    int i;
    int w;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    tileStride = (usr->unk48 >> 2) << 1;
    pCr = (u8*)mcu->data + 0x140;
    w = 16 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + w;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        row = src;
        row += (j & 3) << 2;
        rowTile = (j >> 2) * tileStride;
        yOdd = j & 1;
        for (i = x; i < xEnd; i += 2) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = calcY(r, g, b);
            if (yOdd == 0) {
                *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;
            }

            g = row[((i + 1) & 3) + ((((((i + 1) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 1) & 3) + (((((i + 1) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += 16 - w;
        if (yOdd == 0) {
            pCb += (16 - w) >> 1;
            pCr += (16 - w) >> 1;
        }
    }
    return 0;
}

int fn_8026E2B4(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r, g, b;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 32 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 8 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 3) == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 32; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 3) == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 8; h++) {
        memcpy(pY, pY - 32, 32);
        pY += 32;
        memcpy(pCb, pCb - 8, 8);
        memcpy(pCr, pCr - 8, 8);
        pCb += 8;
        pCr += 8;
    }
    return 0;
}

int fn_8026E4AC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r, g, b;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    pCr = (u8*)mcu->data + 0xC0;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 16 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 8 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 1) == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 16; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 1) == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 8; h++) {
        memcpy(pY, pY - 16, 16);
        pY += 16;
        memcpy(pCb, pCb - 8, 8);
        memcpy(pCr, pCr - 8, 8);
        pCb += 8;
        pCr += 8;
    }
    return 0;
}

int fn_8026E6A8(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int yOdd;
    u16* src;
    int r, g, b;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 16 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 16 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        yOdd = j & 1;
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 1) == 0 && yOdd == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 16; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 1) == 0 && yOdd == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 16; h++) {
        memcpy(pY, pY - 16, 16);
        pY += 16;
        if ((h & 1) == 0) {
            memcpy(pCb, pCb - 8, 8);
            memcpy(pCr, pCr - 8, 8);
            pCb += 8;
            pCr += 8;
        }
    }
    return 0;
}
