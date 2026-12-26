#define GF_APPLICATION_LAYOUT
#include <ad/ad_keep_manager.h>
#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <ef/ef_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_archive_manager.h>
#include <gf/gf_boot_task.h>
#include <gf/gf_camera.h>
#include <gf/gf_collection_io.h>
#include <gf/gf_copyefb.h>
#include <gf/gf_draw.h>
#include <gf/gf_error_check.h>
#include <gf/gf_error_manager.h>
#include <gf/gf_file_io.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_module.h>
#include <gf/gf_monitor.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gf/gf_scene.h>
#include <gf/gf_shutdown_manager.h>
#include <gf/gf_slow_manager.h>
#include <gf/gf_sys_recorder2.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <havok/hkRegistry.h>
#include <ip/ip_padconfig.h>
#include <ip/ip_switch.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <nt/network.h>
#include <nt/nt_offline.h>
#include <nt/nt_report.h>
#include <nw4r/ef.h>
#include <revolution/DVD.h>
#include <revolution/GX.h>
#include <revolution/GX/GXInit.h>
#include <revolution/NAND.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <string.h>
#include <types.h>

namespace nw4r {
namespace g3d {
void G3dInit(bool enableLockedCache);
void G3dReset();
} // namespace g3d
} // namespace nw4r

extern "C" {
void AXQuit();
void srand(unsigned int seed);
void fn_8020A37C();
void fn_800242DC();
void fn_800244C4(const void* heapInfos);
void fn_80026B14();
void fn_80022DE4();
void fn_80022F84(gfFileIOManager* manager);
void fn_80026CBC(gfModuleManager* manager);
void fn_8002FDF4();
void fn_800367C8();
void fn_80036C5C(gfHomeMenu* homeMenu);
void fn_800374DC(gfHomeMenu* homeMenu, gfFrameBuffer* frameBuffer);
void fn_8005A470(gmSysSave* sysSave);
void fn_8005E6C0();
void fn_80146950(Network* network);
void fn_80147394();
void fn_801473A0();
void KPADDisableDPD(s32 chan);
}

// HYPOTHESIS: the heap tables of the first heaps (gf_boot_task.cpp creates the later ones the same way).
extern const char lbl_80421788[];
extern const char lbl_80421890[];
extern gfSRPermitRebootCallback lbl_804953A0;
extern gfCIOPermitRebootCallback lbl_804976D8;
extern gfSysRecorder2* lbl_805A0078;
extern gmSysSave* lbl_805A00FC;

// HYPOTHESIS: the registration records of three Havok classes without virtual functions; the table of the linked
// types points at them.
hkStaticTypeInfo lbl_80494890("hkCollidable", NULL, NULL, NULL);
hkStaticTypeInfo lbl_804948A0("hkConstraintInfo", NULL, NULL, NULL);
hkStaticTypeInfo lbl_804948B0("hkMaterial", NULL, NULL, NULL);

gfApplication* g_gfApplication;
// HYPOTHESIS: the singleton of gfErrorManager (stored by gfApplication::init).
gfErrorManager* lbl_8059FFB0;

gfApplication::gfApplication() :
    m_sceneManager(NULL),
    m_taskScheduler(NULL),
    unkDC(0),
    m_monitorThread(NULL),
    m_pauseState(0),
    m_pauseFlags(0),
    unkED_20(false),
    m_errorSuspended(false),
    unkED_08(true),
    m_lowEffectEnabled(true),
    unkEE_80(false),
    m_unkEE_40(false),
    unkEE_08(false),
    unkEE_04(false),
    unkEE_02(false),
    m_skipLowEffect(false),
    m_lowEffectActive(false),
    unkF0(0),
    unkF1(0),
    unkF2(0),
    unkF3(0),
    unkF4(1),
    unkF5(0),
    unkF6(0),
    unkF7(0),
    m_frameRate(60),
    unkFC(60),
    unk100(0),
    m_skipCounter(0),
    unk10C(NULL) {
    m_bootParam.m_arg0 = NULL;
    g_gfApplication = this;
}

gfApplication::~gfApplication() { }

void gfApplication::setPause(int value, int index) {
    m_pauseFlags = (m_pauseFlags & ~(1 << index)) | (value << index);
}

void gfApplication::clearPause() {
    m_pauseFlags = 0;
}

// HYPOTHESIS: the frame buffer setup of init, a function of its own in the original. init inlines it and the linker
// dropped the unused copy, so the map has no name for it; this one shares the name of the call that it prepares.
// BYTES: compiled ahead of initGraphic, it puts the int-to-float constant first in .sdata2 as in the original.
__declspec(weak) void setBuffer(gfFrameBuffer& frameBuffer, const gfVideo& video) {
    u8* xfb;
    u32 width = (f32)video.m_fbWidth;
    u32 height = (f32)video.m_xfbHeight;
    u32 maxHeight = 574;
    if (height > maxHeight) {
        maxHeight = height;
    }
    xfb = (u8*)ROUND_UP_PTR(OSGetMEM2ArenaLo(), 32);
    OSSetMEM2ArenaLo(xfb + (((u16)width + 15) & 0xFFF0) * maxHeight * 4);
    frameBuffer.m_xfbHeight = height;
    frameBuffer.setBuffer(2, width, height, xfb);
    frameBuffer.setEFB(width, 480, NULL, NULL);
}

void gfApplication::initGraphic() {
    void* fifo = gfHeapManager::alloc(Heaps::RenderFifo, 0x40000);
    if (fifo) {
        memset(fifo, 0, 0x40000);
    }
    GXInit(fifo, 0x40000);

    GXLightObj light;
    GXColor color;
    color.r = color.g = color.b = color.a = 0x80;
    GXInitLightPos(&light, 0.0f, 100.0f, 0.0f);
    GXInitLightColor(&light, color);

    Vec3f dir;
    dir.m_x = -1.0f;
    dir.m_y = -1.0f;
    dir.m_z = -1.0f;
    dir.normalize();
    GXInitLightDir(&light, dir.m_x, dir.m_y, dir.m_z);
    GXInitLightSpot(&light, 44.9f, GX_SP_OFF);
    GXInitLightDistAttn(&light, 100.0f, 0.5f, GX_DA_OFF);
    GXLoadLightObjImm(&light, GX_LIGHT0);
    GXLoadLightObjImm(&light, GX_LIGHT1);
    GXLoadLightObjImm(&light, GX_LIGHT2);
    GXLoadLightObjImm(&light, GX_LIGHT7);

    // HYPOTHESIS: the two words that setEFB stores are the pixel format and the Z format of the EFB.
    GXSetPixelFmt((GXPixelFmt)(u32)m_frameBuffer.m_efbBuffer1, (GXZFmt16)(u32)m_frameBuffer.m_efbBuffer2);
    GXSetScissor(0, 0, m_frameBuffer.m_efbWidth, m_frameBuffer.m_efbHeight);
    GXSetViewport(0.0f, 0.0f, m_frameBuffer.m_efbWidth, m_frameBuffer.m_efbHeight, 0.0f, 1.0f);
    GXSetDither(FALSE);
    m_frameBuffer.setup();
}

void gfApplication::init() {
    unkEE_20 = false;
    unkEE_04 = false;
    unkED_02 = false;
    unkEE_10 = false;

    OSInit();
    VIInit();
    DVDInit();
    NANDInit();
    fn_8020A37C();
    SCInit();
    nw4r::g3d::G3dInit(true);

    m_video.init();
    setBuffer(m_frameBuffer, m_video);
    m_frameBuffer.m_clearColor.r = 0;
    m_frameBuffer.m_clearColor.g = 0;
    m_frameBuffer.m_clearColor.b = 0;
    m_frameBuffer.m_clearColor.a = 0;
    m_frameBuffer.m_clearZ = 0xFFFFFF;
    VIConfigure(&m_video.m_renderMode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();

    OSGetArenaLo();
    OSGetArenaHi();
    u8* arena1Lo = (u8*)OSGetMEM1ArenaLo();
    u8* arena1Hi = (u8*)OSGetMEM1ArenaHi();
    memset(arena1Lo, 0xCC, arena1Hi - arena1Lo);
    u8* arena2Lo = (u8*)OSGetMEM2ArenaLo();
    u8* arena2Hi = (u8*)OSGetMEM2ArenaHi();
    memset(arena2Lo, 0xCC, arena2Hi - arena2Lo);

    fn_800242DC();
    fn_800244C4(lbl_80421788);
    fn_800244C4(lbl_80421890);
    initGraphic();
    gfShutdownManager::initilize();
    gfFileIOManager::create();
    fn_80026B14();
    fn_80022DE4();

    s32 seed = OSGetTick() & 0x07FFFFFF;
    srand(seed);
    srandi(seed);

    gfErrorManager::create();
    lbl_8059FFB0 = gfErrorManager::getInstance();
    gfErrorCheck::init();
    gfArchiveManager::create();
    gfPadSystem::create();
    sndSystem::create();
    g_sndSystem->startLoadThread();
    setPause(0, 0);
    m_sceneManager = gfSceneManager::create();
    m_taskScheduler = gfTaskScheduler::create();
    m_monitorThread = new (Heaps::SystemFW) gfMonitorThread();
    m_monitorThread->unk340 = OSGetCurrentThread();
    m_monitorThread->resume();
    ipPadConfig::getInstance();
    ipSwitch::getInstance();
    GameGlobal::create();
    gfCameraManager::create();
    ntFriendInfo::getInstance();
    fn_8002FDF4();
    gfCopyEFBMgr::getInstance()->createCopyEFB(0, Heaps::CopyFB);
    gfCopyEFBMgr::getInstance()->createCopyEFB(1, Heaps::CopyFB);
    gfSceneRoot::create();
    CameraController::create();
    efManager::create();
    ecMgr::create(0x100, 0x20, 0x40);
    sndBgmRateSystem::create();
    adKeepManager::getInstance()->useInitilizeTiming();
    fn_800367C8();
    NtBase::initStaticWork();
    gfBootTask::create(false);

    m_resetCode = 0;
    unkE4 = 0;
    if ((s32)(OSGetResetCode() >> 31) == 1) {
        m_resetCode = OSGetResetCode();
        if ((m_resetCode & 0xFFFF) == 2) {
            unkE4 = 2;
        } else {
            unkE4 = 1;
        }
    }
    g_gfShutdownManager.unk8.add(&lbl_804953A0);
    g_gfShutdownManager.unk8.add(&lbl_804976D8);
}

void gfApplication::reset() {
    VISetBlack(TRUE);
    VIFlush();
    AXQuit();
    VIWaitForRetrace();
    VIWaitForRetrace();
}

void gfApplication::restart() {
    VISetBlack(TRUE);
    VIFlush();
    AXQuit();
    VIWaitForRetrace();
    VIWaitForRetrace();
    OSRestart(2);
}

void gfApplication::mainLoop() {
    GXSetPixelFmt((GXPixelFmt)(u32)m_frameBuffer.m_efbBuffer1, (GXZFmt16)(u32)m_frameBuffer.m_efbBuffer2);
    GXSetScissor(0, 0, m_frameBuffer.m_efbWidth, m_frameBuffer.m_efbHeight);
    GXSetViewport(0.0f, 0.0f, m_frameBuffer.m_efbWidth, m_frameBuffer.m_efbHeight, 0.0f, 1.0f);
    GXSetDither(FALSE);
    GXSetClipMode(GX_CLIP_ENABLE);
    GXSetCullMode(GX_CULL_NONE);
    mainLoopSub();
}

void gfApplication::mainLoopSub() {
    // MATCH-ONLY: the flags are tested through a const view (the original loads their byte again at each test).
    const gfApplication* self = this;
    for (int i = 0; i < 2; i++) {
        GXColor clear = { 0, 0, 0, 0 };
        GXSetCopyClear(clear, 0xFFFFFF);
        GXCopyDisp(m_frameBuffer.getNextRenderableXFB(), TRUE);
        m_frameBuffer.sync();
        gfDrawSetVtxPosColorPrimEnvironment();
        GXSetZMode(FALSE, GX_ALWAYS, TRUE);
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
        gfCameraManager::getManager()->m_cameras[4].setGX();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXColor black;
        black.r = black.g = black.b = 0;
        black.a = 0xFF;
        GXSetFog(GX_FOG_NONE, black, 0.0f, 10000.0f, 1.0f, 10000.0f);
        GXColor color = black;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXColor1u32(*(u32*)&color);
        GXPosition3f32(0.0f, 480.0f, 0.0f);
        GXColor1u32(*(u32*)&color);
        GXPosition3f32(640.0f, 0.0f, 0.0f);
        GXColor1u32(*(u32*)&color);
        GXPosition3f32(640.0f, 480.0f, 0.0f);
        GXColor1u32(*(u32*)&color);
        GXEnd();
        GXDrawDone();
        m_frameBuffer.nextFrame();
    }

    gfPadSystem* padSystem = g_gfPadSystem;
    padSystem->m_frameCounter = 0;
    m_lowEffectEnabled = false;
    KPADDisableDPD(0);
    KPADDisableDPD(1);
    KPADDisableDPD(2);
    KPADDisableDPD(3);

    while (true) {
        int frames = 1;
        u32 startTick = OSGetTick();
        frameStartInit();
        padSystem->updateSystem();
        fn_80147394();
        if (m_errorSuspended || self->unkED_20 || !unkED_08 || g_gfShutdownManager.isShutdown()) {
            padSystem->m_frameCounter = 0;
            padSystem->clearPadQueue();
            m_skipLowEffect = false;
            fn_80022F84(g_gfFileIOManager);
        } else {
            if (self->unkEE_80) {
                padSystem->m_frameCounter = 0;
                padSystem->clearPadQueue();
            }
            if (self->m_unkEE_40) {
                int passed;
                if (m_lowEffectEnabled) {
                    if (ipSwitch::getInstance()->isPlaying()) {
                        passed = 3;
                    } else {
                        passed = padSystem->m_frameCounter > 1 ? padSystem->m_frameCounter : 1;
                        passed = passed < 3 ? passed : 3;
                        padSystem->consumeFrameCounter(passed);
                        setSkipLowEffect(passed);
                    }
                } else {
                    passed = unkF4;
                    m_skipLowEffect = false;
                    m_skipCounter = 0;
                    m_lowEffectActive = false;
                }
                unkFC -= m_frameRate * passed;
                int numFrames = 0;
                while (unkFC <= 0) {
                    numFrames++;
                    unkFC += 60;
                }
                frames = 0;
                for (u32 i = 0; i < numFrames; i++) {
                    bool isPaused = gameProc(i);
                    if (numFrames > 1 && i == 0) {
                        padSystem->clearPadEdgeRepert();
                    }
                    if (isPaused || ipSwitch::getInstance()->isBreakGameProcLoop() || !m_lowEffectEnabled) {
                        break;
                    }
                    frames++;
                }
                if (m_pauseState & 4) {
                    padSystem->m_frameCounter = 0;
                    padSystem->clearPadQueue();
                }
            }
        }
        fn_801473A0();
        gfErrorCheck::check();
        lbl_8059FFB0->update();
        if (lbl_805A0078) {
            lbl_805A0078->update();
        }
        if (lbl_805A00FC) {
            fn_8005A470(lbl_805A00FC);
        }
        g_sndSystem->update();
        fn_80146950(&g_Network);
        if (m_errorSuspended) {
            nw4r::g3d::G3dReset();
            GXInvalidateVtxCache();
            GXInvalidateTexAll();
            m_frameBuffer.sync();
            m_114.process();
            lbl_8059FFB0->renderPre();
            lbl_8059FFB0->render();
            fn_800374DC(g_gfHomeMenu, &m_frameBuffer);
            if (self->unkED_02) {
                unkED_02 = false;
            }
        } else {
            renderNormal();
        }
        f32 ticks = (s32)(OSGetTick() - startTick);
        f32 time = 59.94006f * (1.0f / OS_TIME_SPEED) * ticks;
        f32 rate = gfSlowManager::getRealTimeRate();
        if (frames == 0) {
            frames++;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        g_sndSystem->setFinalSeqSpeed(rate * (frames / time));
        m_frameBuffer.nextFrame();
        fn_80036C5C(g_gfHomeMenu);
        unk100++;
    }
}

void gfApplication::frameStartInit() {
    // MATCH-ONLY: the flag is tested through a const view (the original loads its byte again for the store below).
    const gfApplication* self = this;
    nw4r::g3d::G3dReset();
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    gfPadSystem* padSystem = g_gfPadSystem;
    gfRumble* rumble = padSystem->m_gfRumble;
    if (self->unkEE_80) {
        m_unkEE_40 = false;
        padSystem->m_flags34.f0 = 1;
        if (rumble) {
            padSystem->m_gfRumble->HSD_PadRumblePauseAll();
        }
        for (int pad = 0; pad < 8; pad++) {
            padSystem->stopMotor(pad);
        }
    } else {
        m_unkEE_40 = true;
        padSystem->m_flags34.f0 = 0;
        if (rumble) {
            padSystem->m_gfRumble->HSD_PadRumbleActiveAll();
        }
    }
    m_errorSuspended = false;
    if (lbl_8059FFB0) {
        const gfErrorManager& errorManager = *lbl_8059FFB0;
        if (errorManager.m_isSuspended) {
            m_errorSuspended = true;
        }
    }
    g_gfShutdownManager.update();
    g_gfArchiveManager->update();
}

bool gfApplication::gameProc(int frame) {
    // HYPOTHESIS: whether the file manager was idle in the last game frame.
    static bool lbl_8059C4AC = true;

    u32 lastPauseState = m_pauseState;
    m_pauseState = m_pauseFlags;
    if (m_pauseState) {
        unkED_01 = false;
    } else {
        unkED_01 = true;
    }
    u32 isSuspended = m_pauseState & 4;
    if ((lastPauseState & 4) != isSuspended) {
        ipSwitch::getInstance()->setSuspendAndResumeState(isSuspended);
    }
    if (lbl_8059C4AC && !ipSwitch::getInstance()->update()) {
        return true;
    }
    fn_80022F84(g_gfFileIOManager);
    if (!g_gfFileIOManager->m_isIdle) {
        lbl_8059C4AC = false;
        return true;
    }
    lbl_8059C4AC = true;
    if (m_lowEffectEnabled && frame == 0 && ipSwitch::getInstance()->isPlaying()) {
        ipSwitch* ipSwitcher = ipSwitch::getInstance();
        setSkipLowEffect(ipSwitcher->m_phaseFrames);
    }
    if (m_pauseState & 4) {
        m_skipLowEffect = false;
    }
    if (unkED_01) {
        nw4r::ef::EffectSystem::GetInstance()->mMemoryManager->GarbageCollection();
    }
    if (unkED_01) {
        gfSlowManager::update();
    }
    m_sceneManager->process();
    m_taskScheduler->process(unkED_01);
    gfFileIO::server();
    fn_80026CBC(g_gfModuleManager);
    m_taskScheduler->updateStatus();
    m_sceneManager->postProcess();
    return m_pauseState != 0;
}

void gfApplication::setSkipLowEffect(u8 level) {
    if (m_lowEffectEnabled) {
        if (m_lowEffectActive) {
            if (level < 3) {
                m_skipCounter += 1;
                if (m_skipCounter > 30u) {
                    m_lowEffectActive = 0;
                }
            } else {
                m_skipCounter = 0;
            }
        } else if (level >= 3) {
            m_skipCounter += 1;
            if (m_skipCounter > 10u) {
                m_skipCounter = 0;
                m_lowEffectActive = 1;
            }
        } else if (m_skipCounter != 0) {
            m_skipCounter -= 1;
        }
    } else {
        m_skipLowEffect = 0;
        m_skipCounter = 0;
        m_lowEffectActive = 0;
    }
    m_skipLowEffect = m_lowEffectActive;
}

void gfApplication::renderNormal() {
    unkD0.update();
    if (m_monitorThread) {
        m_monitorThread->unk350_b6 = true;
        m_monitorThread->m_lastDrawTime = OSGetTime();
        GXDrawDone();
        m_monitorThread->unk350_b6 = false;
    } else {
        GXDrawDone();
    }
    m_taskScheduler->renderPre();
    nw4r::g3d::G3dReset();
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    m_frameBuffer.sync();
    m_114.process();
    m_taskScheduler->render();
    unk118.process();
    if (unkED_02) {
        if (unk10C) {
            GXDrawDone();
            void* texture = unk10C;
            GXSetTexCopySrc(0, 0, 640, 480);
            GXSetTexCopyDst(640, 480, GX_TF_RGBA8, FALSE);
            GXCopyTex(texture, TRUE);
            GXPixModeSync();
            GXInvalidateTexAll();
            unk10C = NULL;
        }
        unkED_02 = false;
    }
    unkD0.render();
    fn_800374DC(g_gfHomeMenu, &m_frameBuffer);
}

void gfApplication::exit() {
    fn_8005E6C0();
}
