#include <gf/gf_copyefb.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_display.h>
#include <gf/gf_draw.h>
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

bool gfCopyEFBMgr::isValid(int index) {
    return m_copyEFBs[index].m_isValid;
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

GXTexObj* gfCopyEFBMgr::getCopyEFBTex(int index) {
    return &m_copyEFBs[index].m_gxTexObj;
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
