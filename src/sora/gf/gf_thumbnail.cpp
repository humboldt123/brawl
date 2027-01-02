#include <gf/gf_heap_manager.h>
#include <gf/gf_display.h>
#include <gf/gf_draw.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_thumbnail.h>
#include <mt/mt_matrix.h>
#include <nw4r/g3d/g3d_camera.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/GX.h>
#include <revolution/OS.h>
#include <sr/sr_common.h>
#include <types.h>

extern "C" {
int TMCCJPEGEncGetQFactor(void* work, void* image, int width, int height, int format, u32 maxSize, u32* size, u32* factor);
int TMCCJPEGEncEncode(void* work, void* image, int width, int height, int format, u32 factor, void* out, u32 maxSize, u32* outSize);
}

// HYPOTHESIS: the two getters; both users of the size in this file go through them.
static inline u16 getEfbWidth() {
    return gfFrameBuffer::getInstance()->m_efbWidth;
}

static inline u16 getEfbHeight() {
    return gfFrameBuffer::getInstance()->m_efbHeight;
}

void gfThumbnail::drawSetup() {
    Matrix posMtx;
    nw4r::ut::Color white(255, 255, 255, 255);
    u16 width = getEfbWidth();
    u16 height = getEfbHeight();
    u16 halfWidth = width >> 1;
    int left = -halfWidth;
    u16 halfHeight = height >> 1;
    Mtx44 projMtx;
    C_MTXOrtho(projMtx, halfHeight, -halfHeight, left, halfWidth, 1.0f, 30000.0f);
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 0.99999f);
    GXSetProjection(projMtx, GX_ORTHOGRAPHIC);
    GXSetScissor(0, 0, width, height);
    GXSetScissorBoxOffset(0, 0);
    posMtx._03 = left;
    posMtx._11 = -1.0f;
    posMtx._13 = halfHeight;
    GXLoadPosMtxImm(posMtx.mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetZMode(TRUE, GX_ALWAYS, FALSE);
    gfDrawSetVtxPosColorTexPrimEnvironment();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetClipMode(GX_CLIP_DISABLE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetChanCtrl(GX_COLOR0A0, FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXInvalidateVtxCache();
    GXSetCoPlanar(FALSE);
    GXInvalidateTexAll();
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetFogRangeAdj(FALSE, 0, NULL);
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(TRUE);
    GXSetZCompLoc(TRUE);
}

static inline void loadThumbnailTex(GXTexObj* obj, void* image, u16 width, u16 height) {
    GXInitTexObj(obj, image, width, height, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, FALSE);
    GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, FALSE, FALSE, GX_ANISO_1);
}

// gfThumbnail::createThumbnailImage; it keeps its address name because st_operator_rule_edit_protocol.cpp calls it by that.
// HYPOTHESIS: the first parameter is the number of passes; the callers give 2 and the value passed in is not read.
// The frame is halved twice: each pass copies the EFB at half size and draws the copy back for the next one.
extern "C" bool fn_8002F9E8(int passes, u32 jpegBufferSize, u32* jpegSize, void* pool, void** image, void** jpeg,
                           GXTexObj* texObj) {
    u32 size;
    GXTexObj copyTex;
    u16 height;  // MATCH-ONLY: declared before width
    u16 width;
    void* imageBuffer;
    void* jpegBuffer;
    u32 factor;
    u32 copySize;
    u32 imageSize;
    void* copyBuffer;
    void* work;
    passes = 2;
    width = getEfbWidth();
    height = getEfbHeight();
    copySize = (width >> 1) * (height >> 1) * 4;
    imageSize = (width >> 2) * (height >> 2) * 4;
    imageBuffer = gfMemoryPool::alloc(pool, imageSize, 0x20);
    jpegBuffer = gfMemoryPool::alloc(pool, jpegBufferSize, 0x20);
    copyBuffer = gfMemoryPool::alloc(pool, copySize, 0x20);
    gfThumbnail::drawSetup();
    loadThumbnailTex(&copyTex, copyBuffer, width, height);
    GXLoadTexObj(&copyTex, GX_TEXMAP0);
    while ((u8)passes != 0) {
        GXPixModeSync();
        GXSetZMode(FALSE, GX_ALWAYS, TRUE);
        GXSetTexCopySrc(0, 0, width, height);
        int halfHeight = height >> 1;  // MATCH-ONLY: the halved height is an int until the copy is done
        width >>= 1;
        GXSetTexCopyDst(width, halfHeight, GX_TF_RGBA8, TRUE);
        GXCopyTex(copyBuffer, FALSE);
        DCFlushRange(copyBuffer, copySize);
        passes--;
        height = halfHeight;
        if ((u8)passes == 0) {
            break;
        }
        GXPixModeSync();
        loadThumbnailTex(&copyTex, copyBuffer, width, height);
        GXLoadTexObj(&copyTex, GX_TEXMAP0);
        float t, s;
        s = 0.5f / width;
        t = 0.5f / height;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(0.0f, 0.0f, -10.0f);
        GXTexCoord2f32(s, t);
        GXPosition3f32(0.0f, height, -10.0f);
        GXTexCoord2f32(s, 1.0f + t);
        GXPosition3f32(width, 0.0f, -10.0f);
        GXTexCoord2f32(1.0f + s, t);
        GXPosition3f32(width, height, -10.0f);
        GXTexCoord2f32(1.0f + s, 1.0f + t);
        GXEnd();
    }
    GXDrawDone();
    work = gfMemoryPool::alloc(pool, 0x1C00, 0x20);
    memcpy(imageBuffer, copyBuffer, imageSize);
    DCStoreRange(imageBuffer, imageSize);
    free(copyBuffer);
    // HYPOTHESIS: an original bug: the copy is already freed here (nothing overwrites it before the call).
    TMCCJPEGEncGetQFactor(work, copyBuffer, width, height, GX_TF_RGBA8, jpegBufferSize, &size, &factor);
    TMCCJPEGEncEncode(work, imageBuffer, width, height, GX_TF_RGBA8, factor, jpegBuffer, jpegBufferSize, jpegSize);
    *image = imageBuffer;
    *jpeg = jpegBuffer;
    free(work);
    loadThumbnailTex(texObj, imageBuffer, width, height);
    return true;
}
