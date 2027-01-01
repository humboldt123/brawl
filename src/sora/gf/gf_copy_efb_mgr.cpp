#include <gf/gf_copyefb.h>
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

namespace nw4r {
namespace g3d {
namespace G3DState {
const GXRenderModeObj* GetRenderModeObj();
}
} // namespace g3d
} // namespace nw4r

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

static gfCopyEFBMgr* lbl_805A0070;

extern "C" void fn_8002FDF4() {
    gfCopyEFBMgr* mgr = new (Heaps::SystemFW) gfCopyEFBMgr;
    if (mgr != NULL) {
        mgr->m_104 = false;
        mgr->m_108 = 200;
        mgr->m_copyEFBs[0].m_texBuffer = NULL;
        mgr->m_copyEFBs[0].m_isValid = false;
        mgr->m_copyEFBs[1].m_texBuffer = NULL;
        mgr->m_copyEFBs[1].m_isValid = false;
    }
    lbl_805A0070 = mgr;
}

gfCopyEFBMgr* gfCopyEFBMgr::getInstance() {
    return lbl_805A0070;
}

bool gfCopyEFBMgr::isValid(int index) {
    return m_copyEFBs[index].m_isValid;
}

GXTexObj* gfCopyEFBMgr::getCopyEFBTex(int index) {
    return &m_copyEFBs[index].m_gxTexObj;
}

void gfCopyEFBMgr::getEFB(int index) {
    gfCopyEFB* efb = &m_copyEFBs[index];
    if (efb->m_texBuffer != NULL) {
        GXSetTexCopySrc(0, 0, efb->m_width, efb->m_height);
        GXSetTexCopyDst(efb->m_width, efb->m_height, efb->m_format, FALSE);
        GXCopyTex(efb->m_texBuffer, FALSE);
        efb->m_isValid = true;
    }
}

void gfCopyEFBMgr::createCopyEFB(int index, HeapType heapType) {
    gfCopyEFB* efb = &m_copyEFBs[index];
    if (efb->m_texBuffer == NULL) {
        const GXRenderModeObj* mode = nw4r::g3d::G3DState::GetRenderModeObj();
        efb->m_width = mode->fbWidth;
        efb->m_height = mode->efbHeight;
        efb->m_format = GX_TF_RGB565;
        efb->m_texBufferSize = GXGetTexBufferSize(efb->m_width, efb->m_height, efb->m_format, FALSE, 0);
        efb->m_texBuffer = gfHeapManager::alloc(heapType, efb->m_texBufferSize);
        DCInvalidateRange(efb->m_texBuffer, efb->m_texBufferSize);
        GXInitTexObj(&efb->m_gxTexObj, efb->m_texBuffer, efb->m_width, efb->m_height, efb->m_format, GX_CLAMP, GX_CLAMP, FALSE);
        GXInitTexObjLOD(&efb->m_gxTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, FALSE, FALSE, GX_ANISO_1);
        efb->m_isValid = false;
    }
}

// Draws the copied frame over the whole screen, tinted with the color (its alpha is the opacity).
void gfCopyEFBMgr::drawCopyEFB(int index, const GXColor* color) {
    if (!m_copyEFBs[index].m_isValid) {
        return;
    }
    GXInvalidateTexAll();
    GXTexObj texObj = m_copyEFBs[index].m_gxTexObj;
    u16 width = m_copyEFBs[index].m_width;
    u16 height = m_copyEFBs[index].m_height;
    const GXRenderModeObj* mode = nw4r::g3d::G3DState::GetRenderModeObj();
    nw4r::g3d::CameraData cameraData;
    nw4r::g3d::Camera camera(&cameraData);
    camera.Init();
    camera.SetOrtho(0.0f, mode->viHeight, 0.0f, mode->viWidth, 0.0f, 1.0f);
    camera.GXSetViewport();
    camera.GXSetProjection();
    camera.GXSetScissor();
    camera.GXSetScissorBoxOffset();
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX_IDENT, FALSE, GX_DUALMTX_IDENT);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, *color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    Mtx posMtx;
    PSMTXIdentity(posMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2u8(0, 0);
    GXPosition3f32(width, 0.0f, 0.0f);
    GXTexCoord2u8(1, 0);
    GXPosition3f32(width, height, 0.0f);
    GXTexCoord2u8(1, 1);
    GXPosition3f32(0.0f, height, 0.0f);
    GXTexCoord2u8(0, 1);
    GXEnd();
}
