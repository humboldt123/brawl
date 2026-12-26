#include <revolution/GX.h>
#include <revolution/OS.h>
#include <types.h>

#include <RVLFaceLib/RFL_MiddleDatabase.h>
#include <RVLFaceLib/RFLi_Model.h>
#include <RVLFaceLib/RFLi_NANDLoader.h>
#include <RVLFaceLib/RFLi_System.h>
#include <RVLFaceLib/RFLi_Texture.h>
extern void* memcpy(void*, const void*, unsigned long);

#define SIZE_VTX_POS(n) ((n) * VTX_POS_SIZE)
#define SIZE_VTX_NRM(n) ((n) * VTX_NRM_SIZE)
#define SIZE_VTX_TXC(n) ((n) * VTX_TXC_SIZE)

// Axis order and signs used when vertices are converted (RFLSetCoordinate).
extern RFLiCoordinateData lbl_80492FC8;

static inline void transformCoordinate(s16* to, const s16* from) {
    to[lbl_80492FC8.rOff] = lbl_80492FC8.rRev ? -from[0] : from[0];
    to[lbl_80492FC8.uOff] = lbl_80492FC8.uRev ? -from[1] : from[1];
    to[lbl_80492FC8.fOff] = lbl_80492FC8.fRev ? -from[2] : from[2];
}

void RFLiInitShapeRes(RFLiShapeRes* shape) {
    void* res;
    u8* ptr8;
    BOOL skipTxc;
    s16* ptr16;

    // Not all shapes have tex coords
    skipTxc = shape->part == RFLiPartsShp_Forehead ||
              shape->part == RFLiPartsShp_Hair ||
              shape->part == RFLiPartsShp_Beard ||
              shape->part == RFLiPartsShp_Nose;

    res = RFLiAlloc32(RFLiGetShapeSize(shape->part, shape->file));
    RFLiLoadShape(shape->part, shape->file, res);

    ptr8 = (u8*)res;
    ptr8 += sizeof(u32);

    // Faceline extra data
    if (shape->part == RFLiPartsShp_Faceline) {
        memcpy(shape->noseTrans, ptr8, sizeof(Vec));
        ptr8 += sizeof(Vec);
        memcpy(shape->beardTrans, ptr8, sizeof(Vec));
        ptr8 += sizeof(Vec);
        memcpy(shape->hairTrans, ptr8, sizeof(Vec));
        ptr8 += sizeof(Vec);
    }

    /**
     * Vertex positions
     */

    if (*(u16*)ptr8 == 0) {
        shape->numVtxPos = 0;
        shape->numVtxNrm = 0;
        shape->numVtxTxc = 0;
        shape->dlSize = 0;
        RFLiFree(res);
        return;
    }

    shape->numVtxPos = *(u16*)ptr8;
    ptr8 += sizeof(u16);

    {
        u32 byteSize;
        int i;

        ptr16 = (s16*)ptr8;
        byteSize = SIZE_VTX_POS(shape->numVtxPos);

        if (shape->transform) {
            s32 s, tx, ty, tz;

            s = 256.0f * shape->posScale;
            tx = 256.0f * shape->posTrans->x;
            ty = 256.0f * shape->posTrans->y;
            tz = 256.0f * shape->posTrans->z;

            for (i = 0; i < shape->numVtxPos; i++) {
                s16 temp[3];

                if (shape->flipX) {
                    temp[0] = ((-ptr16[0] * s) >> 8) + tx;
                } else {
                    temp[0] = ((ptr16[0] * s) >> 8) + tx;
                }

                temp[1] = ((ptr16[1] * s) >> 8) + ty;
                temp[2] = ((ptr16[2] * s) >> 8) + tz;

                transformCoordinate(
                    &shape->vtxPosBuf[i * VTX_COORDS_IN_POS], temp);
                ptr16 += VTX_COORDS_IN_POS;
            }

        } else if (shape->flipX != 0) {
            for (i = 0; i < shape->numVtxPos; i++) {
                s16 temp[3];

                temp[0] = -ptr16[0];
                temp[1] = ptr16[1];
                temp[2] = ptr16[2];

                transformCoordinate(
                    &shape->vtxPosBuf[i * VTX_COORDS_IN_POS], temp);
                ptr16 += VTX_COORDS_IN_POS;
            }
        } else {
            for (i = 0; i < shape->numVtxPos; i++) {
                transformCoordinate(
                    &shape->vtxPosBuf[i * VTX_COORDS_IN_POS], ptr16);
                ptr16 += VTX_COORDS_IN_POS;
            }
        }

        ptr8 += byteSize;
    }

    /**
     * Vertex normals
     */

    shape->numVtxNrm = *(u16*)ptr8;
    ptr8 += sizeof(u16);

    {
        u32 byteSize;
        int i;

        ptr16 = (s16*)ptr8;
        byteSize = SIZE_VTX_NRM(shape->numVtxNrm);

        if (shape->flipX != 0) {
            for (i = 0; i < shape->numVtxNrm; i++) {
                s16 temp[3];

                temp[0] = -ptr16[0];
                temp[1] = ptr16[1];
                temp[2] = ptr16[2];

                transformCoordinate(
                    &shape->vtxNrmBuf[i * VTX_COORDS_IN_NRM], temp);
                ptr16 += VTX_COORDS_IN_NRM;
            }
        } else {
            for (i = 0; i < shape->numVtxNrm; i++) {
                transformCoordinate(
                    &shape->vtxNrmBuf[i * VTX_COORDS_IN_NRM], ptr16);
                ptr16 += VTX_COORDS_IN_NRM;
            }
        }

        ptr8 += byteSize;
    }

    /**
     * Vertex texcoords
     */

    {
        u32 byteSize;

        if (skipTxc) {
            shape->numVtxTxc = 0;
        } else {
            shape->numVtxTxc = *(u16*)ptr8;
            ptr8 += sizeof(u16);

            byteSize = SIZE_VTX_TXC(shape->numVtxTxc);
            memcpy(shape->vtxTxcBuf, ptr8, byteSize);
            ptr8 += byteSize;
        }
    }

    /**
     * Display list
     */

    {
        int i;
        int j;
        u16 vtxNum;
        GXPrimitive prim;
        s32 primitiveNum;

        primitiveNum = *ptr8;
        ptr8 += sizeof(u8);

        DCInvalidateRange(shape->dlBuf, shape->dlBufSize);
        GXBeginDisplayList(shape->dlBuf, shape->dlBufSize);

        for (i = 0; i < primitiveNum; i++) {

            vtxNum = *ptr8++;
            prim = (GXPrimitive)*ptr8++;

            GXBegin(prim, 0, vtxNum);
            {
                for (j = 0; j < vtxNum; j++) {
                    GXPosition1x8(*ptr8++);
                    GXNormal1x8(*ptr8++);

                    if (!skipTxc) {
                        GXTexCoord1x8(*ptr8++);
                    }
                }
            }
            GXEnd();
        }
    }

    shape->dlSize = GXEndDisplayList();
    RFLiFree(res);
}

typedef enum { RFLiOrigin_Center, RFLiOrigin_Left, RFLiOrigin_Right } RFLiOrigin;

typedef struct RFLiTexObj {
    RFLiTexture* texture; // at 0x0
    u8* image;            // at 0x4
    GXTexObj tobj;        // at 0x8
} RFLiTexObj;

typedef struct RFLiPart {
    f32 x;             // at 0x0
    f32 y;             // at 0x4
    f32 width;         // at 0x8
    f32 height;        // at 0xC
    f32 angle;         // at 0x10
    RFLiOrigin origin; // at 0x14
    RFLiTexObj texObj; // at 0x18
} RFLiPart;

typedef struct RFLiFaceParts {
    RFLiPart eyeR;      // at 0x0
    RFLiPart eyeL;      // at 0x40
    RFLiPart eyebrowR;  // at 0x80
    RFLiPart eyebrowL;  // at 0xC0
    RFLiPart mouth;     // at 0x100
    RFLiPart mustacheR; // at 0x140
    RFLiPart mustacheL; // at 0x180
    RFLiPart mole;      // at 0x1C0
} RFLiFaceParts;

// Base rotation of every eye and eyebrow type, in 32nds of a turn.
extern const u8 lbl_8041AE00[];
extern const u8 lbl_8041AE38[];

int RFLiGetMaxMaskRsl(int size);
u32 RFLiGetMaskBufSize(u32 flags);
void RFLiSetFaceParts(const RFLiCharInfo* info, RFLiFaceParts* face, int resolution);
void RFLiSetupCopyTex(GXTexFmt fmt, u16 width, u16 height, void* buffer, const GXColor* clearColor);

int RFLiGetMaxMaskRsl(int size) {
    switch (size) {
    case 0x40:
    case 0x60:
        return 0x40;
    case 0x80:
    case 0xE0:
        return 0x80;
    case 0x100:
    case 0x1E0:
        return 0x100;
    default:
        return 0x40;
    }
}

u32 RFLiGetMaskBufSize(u32 flags) {
    u32 size = 0;
    if (flags & 0x20) {
        size = 0x800;
    }
    if (flags & 0x40) {
        size += 0x2000;
    }
    if (flags & 0x80) {
        size += 0x8000;
    }
    if (flags & 0x100) {
        size += 0x20000;
    }
    return size;
}

extern const GXColor lbl_8041AEA0[];
extern const GXColor lbl_8041AE68[];
extern const unsigned char lbl_805A4A30, lbl_805A4A31, lbl_805A4A32, lbl_805A4A33;

void RFLiSetup2DCameraAndParam(void);
void RFLiDrawQuad(float, float, float, float, float, int);
void RFLiSetTev4Mouth(unsigned int);
void RFLiSetTev4Eye(unsigned int, unsigned int);

#define SETUP() \
    GXSetNumTevStages(1); \
    GXSetTevSwapMode(0, 0, 0); \
    GXSetTevOrder(0, 0, 0, 4); \
    GXSetTevColorIn(0, 15, 15, 15, 2); \
    GXSetTevAlphaIn(0, 7, 7, 7, 4); \
    GXSetTevColorOp(0, 0, 0, 0, 1, 0); \
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0)

#define DRAW(part) \
    GXLoadTexObj(&face->part.texObj.tobj, 0); \
    RFLiDrawQuad(face->part.x, face->part.y, face->part.width, \
                face->part.height, face->part.angle, face->part.origin)

// HYPOTHESIS: the base color comes from an inline helper; its temporary is placed below the call temporaries.
static inline GXColor RFLiMakeBaseColor(void) {
    GXColor c;
    c.r = lbl_805A4A30;
    c.g = lbl_805A4A31;
    c.b = lbl_805A4A32;
    c.a = lbl_805A4A33;
    return c;
}

void RFLiCapture(u8* buffer, const RFLiCharInfo* info, RFLiFaceParts* face, int resolution)
{
    float viewport[6];
    GXColor base;
    unsigned int mustacheColor0, eyebrowColor0, mustacheColor1, eyebrowColor1;

    GXInvalidateTexAll();
    GXGetViewportv(viewport);
    RFLiSetup2DCameraAndParam();
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetTevDirect(2);
    GXSetBlendMode(1, 7, 6, 15);
    GXSetColorUpdate(1);
    mustacheColor0 = info->beard.color;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AEA0[mustacheColor0]);
    DRAW(mustacheR);
    DRAW(mustacheL);
    RFLiSetTev4Mouth(info->mouth.color);
    DRAW(mouth);
    eyebrowColor0 = info->eyebrow.color;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AE68[eyebrowColor0]);
    DRAW(eyebrowR);
    DRAW(eyebrowL);
    RFLiSetTev4Eye(info->eye.color, info->eye.type);
    DRAW(eyeR);
    DRAW(eyeL);
    SETUP();
    base = RFLiMakeBaseColor();
    GXSetTevColor(GX_TEVREG0, base);
    DRAW(mole);
    GXSetColorUpdate(0);
    GXCopyTex(buffer, 1);
    GXPixModeSync();
    GXSetBlendMode(1, 7, 1, 15);
    mustacheColor1 = info->beard.color;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AEA0[mustacheColor1]);
    DRAW(mustacheR);
    DRAW(mustacheL);
    RFLiSetTev4Mouth(info->mouth.color);
    DRAW(mouth);
    eyebrowColor1 = info->eyebrow.color;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AE68[eyebrowColor1]);
    DRAW(eyebrowR);
    DRAW(eyebrowL);
    RFLiSetTev4Eye(info->eye.color, info->eye.type);
    DRAW(eyeR);
    DRAW(eyeL);
    SETUP();
    GXSetTevColor(GX_TEVREG0, base);
    DRAW(mole);
    GXSetColorUpdate(1);
    GXDrawDone();
    DCInvalidateRange(buffer, resolution * resolution * 2);
    GXCopyTex(buffer, 1);
    GXPixModeSync();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
}


void RFLiInitTexRes(GXTexObj* texObj, RFLiPartsShpTex part, u16 file, void* buffer) {
    u32 texSize;
    RFLiTexture* tex;

    tex = (RFLiTexture*)RFLiAlloc32(RFLiGetShpTexSize(part, file));
    RFLiLoadShpTexture(part, file, tex);

    switch (part) {
    case RFLiPartsShpTex_Face:
        texSize = tex->height * tex->width * 2;
        break;
    case RFLiPartsShpTex_Cap:
    case RFLiPartsShpTex_Noseline:
        texSize = tex->height * tex->width / 2;
        break;
    case RFLiPartsShpTex_Glass:
        texSize = tex->height * tex->width;
        break;
    }

    memcpy(buffer, RFLiGetTexImage(tex), texSize);
    GXInitTexObj(texObj, buffer, tex->width, tex->height, tex->format, tex->wrapS, tex->wrapT, 0);
    GXInitTexObjLOD(texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    RFLiFree(tex);
}

// HYPOTHESIS: parameter names; the first argument is the texture-copy format.
void RFLiSetupCopyTex(GXTexFmt fmt, u16 width, u16 height, void* buffer, const GXColor* clearColor) {
    GXColor fogColor = {0, 0, 0, 0};
    GXColor clear;

    GXSetFog(GX_FOG_NONE, fogColor, 1.0f, 1.0f, 0.0f, 0.0f);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetDstAlpha(0, 0);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
    GXSetCopyFilter(0, NULL, 0, NULL);
    GXSetCopyClamp(3);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, fmt, 0);
    clear = *clearColor;
    GXSetCopyClear(clear, 0xFFFFFF);
    DCInvalidateRange(buffer, height * (width * 2));
    GXCopyTex(buffer, 1);
    GXPixModeSync();
}

static inline void initTexObj(RFLiTexObj* texObj) {
    RFLiTexture* tex = texObj->texture;

    GXInitTexObj(&texObj->tobj, RFLiGetTexImage(tex), tex->width, tex->height, tex->format, 0, 0, 0);
    GXInitTexObjLOD(&texObj->tobj, tex->minFilt, tex->magFilt, tex->minLOD, tex->maxLOD, tex->lodBias,
                    tex->enableBiasClamp, tex->enableEdgeLOD, tex->enableMaxAniso);
}

// Changes the eye type and corrects the rotation so that the eye keeps its angle.
static inline void setEyeType(RFLiCharInfo* dst, const RFLiCharInfo* src, int type) {
    int rotate;

    dst->eye.type = type;
    rotate = lbl_8041AE00[src->eye.type] - lbl_8041AE00[dst->eye.type] + dst->eye.rotate;
    if (rotate < 0) {
        dst->eye.rotate = 0;
    } else if (rotate > 7) {
        dst->eye.rotate = 7;
    } else {
        dst->eye.rotate = rotate;
    }
}

static inline void turnEye(RFLiCharInfo* dst, int amount) {
    int rotate = dst->eye.rotate + amount;

    if (rotate < 0) {
        dst->eye.rotate = 0;
    } else if (rotate > 7) {
        dst->eye.rotate = 7;
    } else {
        dst->eye.rotate = rotate;
    }
}

static inline void turnEyebrow(RFLiCharInfo* dst, int amount) {
    int rotate = dst->eyebrow.rotate + amount;

    if (rotate < 0) {
        dst->eyebrow.rotate = 0;
    } else if (rotate > 11) {
        dst->eyebrow.rotate = 11;
    } else {
        dst->eyebrow.rotate = rotate;
    }
}

// Draws the face parts of every requested expression and copies them to the mask textures.
void RFLiMakeTexture(const RFLiCharInfo* info, u8** buffers, u32 resolution) {
    RFLiCharInfo infos[RFLExp_Max];
    RFLiFaceParts faces[RFLExp_Max];
    void** eyeBuffers[RFLExp_Max];
    void** mouthBuffers[RFLExp_Max];
    RFLiTexture** eyeTextures[RFLExp_Max];
    RFLiTexture** mouthTextures[RFLExp_Max];
    const u32 eyeSize = RFLiGetTexSize(RFLiPartsTex_Eye, 0);
    const u32 eyebrowSize = RFLiGetTexSize(RFLiPartsTex_Eyebrow, 0);
    const u32 mouthSize = RFLiGetTexSize(RFLiPartsTex_Mouth, 0);
    const u32 mustacheSize = RFLiGetTexSize(RFLiPartsTex_Mustache, 0);
    const u32 moleSize = RFLiGetTexSize(RFLiPartsTex_Mole, 0);
    void* eyeBuffer = NULL;
    void* eyebrowBuffer = NULL;
    void* mouthBuffer = NULL;
    void* mustacheBuffer = NULL;
    void* moleBuffer = NULL;
    void* eyeSmileBuffer = NULL;
    void* mouthAngerBuffer = NULL;
    void* eyeSorrowBuffer = NULL;
    void* mouthSorrowBuffer = NULL;
    void* eyeSurpriseBuffer = NULL;
    void* eyeBlinkBuffer = NULL;
    void* mouthOpenBuffer = NULL;
    RFLiTexture* eyeTex = NULL;
    RFLiTexture* eyebrowTex = NULL;
    RFLiTexture* mouthTex = NULL;
    RFLiTexture* mustacheTex = NULL;
    RFLiTexture* moleTex = NULL;
    RFLiTexture* eyeSmileTex = NULL;
    RFLiTexture* mouthAngerTex = NULL;
    RFLiTexture* eyeSorrowTex = NULL;
    RFLiTexture* mouthSorrowTex = NULL;
    RFLiTexture* eyeSurpriseTex = NULL;
    RFLiTexture* eyeBlinkTex = NULL;
    RFLiTexture* mouthOpenTex = NULL;
    u32 scissorX, scissorY, scissorWidth, scissorHeight;
    int maskSize;
    u32 bufferSize;
    int first;
    int i;

    eyeBuffers[RFLExp_Normal] = &eyeBuffer;
    eyeBuffers[RFLExp_Smile] = &eyeSmileBuffer;
    eyeBuffers[RFLExp_Anger] = &eyeBuffer;
    eyeBuffers[RFLExp_Sorrow] = &eyeSorrowBuffer;
    eyeBuffers[RFLExp_Surprise] = &eyeSurpriseBuffer;
    eyeBuffers[RFLExp_Blink] = &eyeBlinkBuffer;
    eyeBuffers[RFLExp_OpenMouth] = &eyeBuffer;

    mouthBuffers[RFLExp_Normal] = &mouthBuffer;
    mouthBuffers[RFLExp_Smile] = &mouthBuffer;
    mouthBuffers[RFLExp_Anger] = &mouthAngerBuffer;
    mouthBuffers[RFLExp_Sorrow] = &mouthSorrowBuffer;
    mouthBuffers[RFLExp_Surprise] = &mouthBuffer;
    mouthBuffers[RFLExp_Blink] = &mouthBuffer;
    mouthBuffers[RFLExp_OpenMouth] = &mouthOpenBuffer;

    eyeTextures[RFLExp_Normal] = &eyeTex;
    eyeTextures[RFLExp_Smile] = &eyeSmileTex;
    eyeTextures[RFLExp_Anger] = &eyeTex;
    eyeTextures[RFLExp_Sorrow] = &eyeSorrowTex;
    eyeTextures[RFLExp_Surprise] = &eyeSurpriseTex;
    eyeTextures[RFLExp_Blink] = &eyeBlinkTex;
    eyeTextures[RFLExp_OpenMouth] = &eyeTex;

    mouthTextures[RFLExp_Normal] = &mouthTex;
    mouthTextures[RFLExp_Smile] = &mouthTex;
    mouthTextures[RFLExp_Anger] = &mouthAngerTex;
    mouthTextures[RFLExp_Sorrow] = &mouthSorrowTex;
    mouthTextures[RFLExp_Surprise] = &mouthTex;
    mouthTextures[RFLExp_Blink] = &mouthTex;
    mouthTextures[RFLExp_OpenMouth] = &mouthOpenTex;

    if (buffers[RFLExp_Normal] != NULL) {
        infos[RFLExp_Normal] = *info;
    }
    if (buffers[RFLExp_Smile] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_Smile];
        *expInfo = *info;
        setEyeType(expInfo, info, 48);
    }
    if (buffers[RFLExp_Anger] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_Anger];
        *expInfo = *info;
        turnEyebrow(expInfo, 2);
        turnEye(expInfo, 2);
        expInfo->mouth.type = 10;
    }
    if (buffers[RFLExp_Sorrow] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_Sorrow];
        *expInfo = *info;
        turnEyebrow(expInfo, -2);
        turnEye(expInfo, -2);
        expInfo->mouth.type = 12;
    }
    if (buffers[RFLExp_Surprise] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_Surprise];
        *expInfo = *info;
        expInfo->eyebrow.y -= 2;
        setEyeType(expInfo, info, 49);
    }
    if (buffers[RFLExp_Blink] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_Blink];
        *expInfo = *info;
        setEyeType(expInfo, info, 26);
    }
    if (buffers[RFLExp_OpenMouth] != NULL) {
        RFLiCharInfo* expInfo = &infos[RFLExp_OpenMouth];
        *expInfo = *info;
        expInfo->mouth.type = 24;
    }

    for (i = 0; i < RFLExp_Max; i++) {
        if (buffers[i] != NULL) {
            if (*eyeBuffers[i] == NULL) {
                *eyeBuffers[i] = RFLiAlloc32(eyeSize);
            }
            if (*mouthBuffers[i] == NULL) {
                *mouthBuffers[i] = RFLiAlloc32(mouthSize);
            }
            if (eyebrowBuffer == NULL) {
                eyebrowBuffer = RFLiAlloc32(eyebrowSize);
            }
            if (mustacheBuffer == NULL) {
                mustacheBuffer = RFLiAlloc32(mustacheSize);
            }
            if (moleBuffer == NULL) {
                moleBuffer = RFLiAlloc32(moleSize);
            }
            if (*eyeTextures[i] == NULL) {
                *eyeTextures[i] = RFLiLoadTexture(RFLiPartsTex_Eye, infos[i].eye.type, *eyeBuffers[i]);
                DCStoreRange(*eyeBuffers[i], eyeSize);
            }
            if (*mouthTextures[i] == NULL) {
                *mouthTextures[i] = RFLiLoadTexture(RFLiPartsTex_Mouth, infos[i].mouth.type, *mouthBuffers[i]);
                DCStoreRange(*mouthBuffers[i], mouthSize);
            }
            if (eyebrowTex == NULL) {
                eyebrowTex = RFLiLoadTexture(RFLiPartsTex_Eyebrow, infos[i].eyebrow.type, eyebrowBuffer);
                DCStoreRange(eyebrowBuffer, eyebrowSize);
            }
            if (mustacheTex == NULL) {
                mustacheTex = RFLiLoadTexture(RFLiPartsTex_Mustache, infos[i].beard.mustache, mustacheBuffer);
                DCStoreRange(mustacheBuffer, mustacheSize);
            }
            if (moleTex == NULL) {
                moleTex = RFLiLoadTexture(RFLiPartsTex_Mole, infos[i].mole.type, moleBuffer);
                DCStoreRange(moleBuffer, moleSize);
            }

            faces[i].eyeR.texObj.texture = *eyeTextures[i];
            faces[i].eyeL.texObj.texture = *eyeTextures[i];
            faces[i].eyebrowR.texObj.texture = eyebrowTex;
            faces[i].eyebrowL.texObj.texture = eyebrowTex;
            faces[i].mouth.texObj.texture = *mouthTextures[i];
            faces[i].mustacheR.texObj.texture = mustacheTex;
            faces[i].mustacheL.texObj.texture = mustacheTex;
            faces[i].mole.texObj.texture = moleTex;
            initTexObj(&faces[i].eyeR.texObj);
            initTexObj(&faces[i].eyeL.texObj);
            initTexObj(&faces[i].eyebrowR.texObj);
            initTexObj(&faces[i].eyebrowL.texObj);
            initTexObj(&faces[i].mouth.texObj);
            initTexObj(&faces[i].mustacheR.texObj);
            initTexObj(&faces[i].mustacheL.texObj);
            initTexObj(&faces[i].mole.texObj);
        }
    }

    maskSize = RFLiGetMaxMaskRsl(resolution);
    for (first = 0; first < RFLExp_Max; first++) {
        if (buffers[first] != NULL) {
            break;
        }
    }
    {
        GXColor clear = {0, 0, 0, 0};
        RFLiSetupCopyTex(GX_TF_RGB5A3, maskSize, maskSize, buffers[first], &clear);
    }

    bufferSize = RFLiGetMaskBufSize(resolution);
    for (i = 0; i < RFLExp_Max; i++) {
        if (buffers[i] != NULL) {
            DCInvalidateRange(buffers[i], bufferSize);
        }
    }

    GXGetScissor(&scissorX, &scissorY, &scissorWidth, &scissorHeight);
    for (i = 0; i < RFLExp_Max; i++) {
        u8* buffer = buffers[i];

        if (buffer != NULL) {
            if (resolution & 256) {
                GXSetTexCopySrc(0, 0, 256, 256);
                GXSetTexCopyDst(256, 256, GX_TF_RGB5A3, 0);
                GXSetScissor(0, 0, 256, 256);
                RFLiSetFaceParts(&infos[i], &faces[i], 256);
                RFLiCapture(buffer, &infos[i], &faces[i], 256);
                buffer += 256 * 256 * 2;
            }
            if (resolution & 128) {
                GXSetTexCopySrc(0, 0, 128, 128);
                GXSetTexCopyDst(128, 128, GX_TF_RGB5A3, 0);
                GXSetScissor(0, 0, 128, 128);
                RFLiSetFaceParts(&infos[i], &faces[i], 128);
                RFLiCapture(buffer, &infos[i], &faces[i], 128);
                buffer += 128 * 128 * 2;
            }
            if (resolution & 64) {
                GXSetTexCopySrc(0, 0, 64, 64);
                GXSetTexCopyDst(64, 64, GX_TF_RGB5A3, 0);
                GXSetScissor(0, 0, 64, 64);
                RFLiSetFaceParts(&infos[i], &faces[i], 64);
                RFLiCapture(buffer, &infos[i], &faces[i], 64);
                buffer += 64 * 64 * 2;
            }
            if (resolution & 32) {
                GXSetTexCopySrc(0, 0, 32, 32);
                GXSetTexCopyDst(32, 32, GX_TF_RGB5A3, 0);
                GXSetScissor(0, 0, 32, 32);
                RFLiSetFaceParts(&infos[i], &faces[i], 32);
                RFLiCapture(buffer, &infos[i], &faces[i], 32);
            }
        }
    }

    if (eyeBuffer != NULL) {
        RFLiFree(eyeBuffer);
    }
    if (eyebrowBuffer != NULL) {
        RFLiFree(eyebrowBuffer);
    }
    if (mouthBuffer != NULL) {
        RFLiFree(mouthBuffer);
    }
    if (mustacheBuffer != NULL) {
        RFLiFree(mustacheBuffer);
    }
    if (moleBuffer != NULL) {
        RFLiFree(moleBuffer);
    }
    if (eyeSmileBuffer != NULL) {
        RFLiFree(eyeSmileBuffer);
    }
    if (mouthAngerBuffer != NULL) {
        RFLiFree(mouthAngerBuffer);
    }
    if (eyeSorrowBuffer != NULL) {
        RFLiFree(eyeSorrowBuffer);
    }
    if (mouthSorrowBuffer != NULL) {
        RFLiFree(mouthSorrowBuffer);
    }
    if (eyeSurpriseBuffer != NULL) {
        RFLiFree(eyeSurpriseBuffer);
    }
    if (eyeBlinkBuffer != NULL) {
        RFLiFree(eyeBlinkBuffer);
    }
    if (mouthOpenBuffer != NULL) {
        RFLiFree(mouthOpenBuffer);
    }
    GXSetScissor(scissorX, scissorY, scissorWidth, scissorHeight);
}

#include <revolution/MTX.h>

void RFLiSetup2DCameraAndParam(void) {
    Mtx44 proj;
    C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 608.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, 0.0f, 1.0f);
    GXSetZScaleOffset(1.0f, 0.0f);
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
    GXSetAlphaUpdate(1);
    GXSetDither(0);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 60, 0, 125);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
}

void RFLiSetFaceParts(const RFLiCharInfo* info, RFLiFaceParts* face, int resolution) {
    f32 eyeX = 0.88961464f * info->eye.x;
    f32 eyeY = 18.451525f + 1.0760944f * info->eye.y;
    f32 eyeW = 5.34375 * (1.0 + 0.4f * info->eye.scale);
    f32 eyeH = 4.5 * (1.0 + 0.4f * info->eye.scale);
    f32 eyeAngle = 11.25f * ((info->eye.rotate + lbl_8041AE00[info->eye.type]) % 32u);
    f32 eyebrowX = 0.88961464f * info->eyebrow.x;
    f32 eyebrowY = 16.549807f + 1.0760944f * info->eyebrow.y;
    f32 eyebrowW = 5.0625 * (1.0 + 0.4f * info->eyebrow.scale);
    f32 eyebrowH = 4.5 * (1.0 + 0.4f * info->eyebrow.scale);
    f32 eyebrowAngle = 11.25f * ((info->eyebrow.rotate + lbl_8041AE38[info->eyebrow.type]) % 32u);
    f32 mouthY = 29.25885f + 1.0760944f * info->mouth.y;
    f32 mouthW = 6.1875 * (1.0 + 0.4f * info->mouth.scale);
    f32 mouthH = 4.5 * (1.0 + 0.4f * info->mouth.scale);
    f32 mustacheY = 31.763554f + 1.0760944f * info->beard.y;
    f32 mustacheW = 4.5 * (1.0 + 0.4f * info->beard.scale);
    f32 mustacheH = 9.0 * (1.0 + 0.4f * info->beard.scale);
    f32 moleX = 17.766165f + 1.7792293f * info->mole.x;
    f32 moleY = 17.95986f + 1.0760944f * info->mole.y;
    f32 moleW = 1.0 + 0.4f * info->mole.scale;
    f32 moleH = 1.0 + 0.4f * info->mole.scale;
    f32 scale = resolution / 64.0f;

    face->eyeR.x = scale * (32.0f - eyeX);
    face->eyeR.y = eyeY * scale;
    face->eyeR.width = eyeW * scale;
    face->eyeR.height = eyeH * scale;
    face->eyeR.angle = eyeAngle;
    face->eyeR.origin = RFLiOrigin_Right;

    face->eyeL.x = scale * (32.0f + eyeX);
    face->eyeL.y = eyeY * scale;
    face->eyeL.width = eyeW * scale;
    face->eyeL.height = eyeH * scale;
    face->eyeL.angle = 360.0f - eyeAngle;
    face->eyeL.origin = RFLiOrigin_Left;

    face->eyebrowR.x = scale * (32.0f - eyebrowX);
    face->eyebrowR.y = eyebrowY * scale;
    face->eyebrowR.width = eyebrowW * scale;
    face->eyebrowR.height = eyebrowH * scale;
    face->eyebrowR.angle = eyebrowAngle;
    face->eyebrowR.origin = RFLiOrigin_Right;

    face->eyebrowL.x = scale * (32.0f + eyebrowX);
    face->eyebrowL.y = eyebrowY * scale;
    face->eyebrowL.width = eyebrowW * scale;
    face->eyebrowL.height = eyebrowH * scale;
    face->eyebrowL.angle = 360.0f - eyebrowAngle;
    face->eyebrowL.origin = RFLiOrigin_Left;

    face->mouth.x = 32.0f * scale;
    face->mouth.y = mouthY * scale;
    face->mouth.width = mouthW * scale;
    face->mouth.height = mouthH * scale;
    face->mouth.angle = 0.0f;
    face->mouth.origin = RFLiOrigin_Center;

    face->mustacheR.x = 32.0f * scale;
    face->mustacheR.y = mustacheY * scale;
    face->mustacheR.width = mustacheW * scale;
    face->mustacheR.height = mustacheH * scale;
    face->mustacheR.angle = 0.0f;
    face->mustacheR.origin = RFLiOrigin_Right;

    face->mustacheL.x = 32.0f * scale;
    face->mustacheL.y = mustacheY * scale;
    face->mustacheL.width = mustacheW * scale;
    face->mustacheL.height = mustacheH * scale;
    face->mustacheL.angle = 0.0f;
    face->mustacheL.origin = RFLiOrigin_Left;

    face->mole.x = moleX * scale;
    face->mole.y = moleY * scale;
    face->mole.width = moleW * scale;
    face->mole.height = moleH * scale;
    face->mole.angle = 0.0f;
    face->mole.origin = RFLiOrigin_Center;
}

// HYPOTHESIS: 0.88961464f is shared with an earlier function of this unit that is not decompiled yet,
// so it is referenced by its label to keep the literal pool in the original order.
extern const f32 lbl_805A4A5C;

// HYPOTHESIS: parameter names; flip selects which half of the quad the texture covers.
void RFLiDrawQuad(f32 x, f32 y, f32 width, f32 height, f32 rotZ, int flip) {
    Mtx rot;
    Mtx m;
    f32 left;
    s16 s0;
    s16 s1;

    PSMTXIdentity(m);
    PSMTXScaleApply(m, m, width, height, 1.0f);
    PSMTXRotRad(rot, 0.01745329238474369f * rotZ, 'z');
    PSMTXConcat(rot, m, m);
    PSMTXScaleApply(m, m, lbl_805A4A5C, 0.927667498588562f, 1.0f);
    PSMTXTransApply(m, m, x, y, 0.0f);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    switch (flip) {
    case 0:
        left = -0.5f;
        s0 = 0x100;
        s1 = 0;
        break;
    case 2:
        left = -1.0f;
        s0 = 0x100;
        s1 = 0;
        break;
    case 1:
        left = 0.0f;
        s0 = 0;
        s1 = 0x100;
        break;
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(1.0 + left, -0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s0, 0);
    GXPosition2f32(1.0 + left, 0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s0, 0x100);
    GXPosition2f32(left, 0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s1, 0x100);
    GXPosition2f32(left, -0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s1, 0);
    GXEnd();
}

// HYPOTHESIS: mouth color tables, one GXColor per mouth color index.
extern const GXColor lbl_8041AE88[];
extern const GXColor lbl_8041AE94[];

void RFLiSetTev4Mouth(unsigned int color) {
    GXSetNumTevStages(3);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP1, GX_TEV_SWAP1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, 15, 2, 8, 15);
    GXSetTevAlphaIn(GX_TEVSTAGE0, 7, 7, 7, 4);
    GXSetTevColorOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE1, 3, 2);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, 15, 4, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE1, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE2, 2, 3);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, 15, 12, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE2, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevColor(GX_TEVREG0, lbl_8041AE88[color]);
    GXSetTevColor(GX_TEVREG1, lbl_8041AE94[color]);
}

// HYPOTHESIS: eye color table and the bytes of the three fixed eye colors.
extern const GXColor lbl_8041AE50[];
extern const unsigned char lbl_805A4A50, lbl_805A4A51, lbl_805A4A52, lbl_805A4A53;
extern const unsigned char lbl_805A4A54, lbl_805A4A55, lbl_805A4A56, lbl_805A4A57;
extern const unsigned char lbl_805A4A58, lbl_805A4A59, lbl_805A4A5A, lbl_805A4A5B;

void RFLiSetTev4Eye(unsigned int color, unsigned int type) {
    GXColor col;

    GXSetNumTevStages(3);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP1, GX_TEV_SWAP1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, 15, 2, 8, 15);
    GXSetTevAlphaIn(GX_TEVSTAGE0, 7, 7, 7, 4);
    GXSetTevColorOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP3, GX_TEV_SWAP3);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, 15, 4, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE1, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP2, GX_TEV_SWAP2);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, 15, 12, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE2, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);

    switch (type) {
    case 9:
        col.r = lbl_805A4A50;
        col.g = lbl_805A4A51;
        col.b = lbl_805A4A52;
        col.a = lbl_805A4A53;
        break;
    case 20:
        col.r = lbl_805A4A54;
        col.g = lbl_805A4A55;
        col.b = lbl_805A4A56;
        col.a = lbl_805A4A57;
        break;
    default:
        col.r = lbl_805A4A58;
        col.g = lbl_805A4A59;
        col.b = lbl_805A4A5A;
        col.a = lbl_805A4A5B;
        break;
    }
    GXSetTevColor(GX_TEVREG0, col);
    GXSetTevColor(GX_TEVREG1, lbl_8041AE50[color]);
}
