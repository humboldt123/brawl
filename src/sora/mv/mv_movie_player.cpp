#define MV_PLAYER_OPENED_T u8
#define MV_PLAYER_PAUSE_T s8
#include <mv/mv_THPPlayer.h>
#include <mv/mv_THPVideoDecode.h>
#include <mv/mv_movie_player.h>
#include <revolution/DVD/dvdfs.h>
#include <revolution/OS/OSInterrupt.h>
#include <revolution/OS/OSTime.h>
#include <types.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <string.h>
#include <revolution/OS/OSError.h>
#include <nw4r/snd/snd_AxManager.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <GX.h>

// HYPOTHESIS: the timing record of the player.
struct MovieTiming {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern "C" void fn_8007C9DC();
void AttachTevToMat(nw4r::g3d::ScnMdl* model, u32 matId); // 0x8007F640 (map name)
extern "C" void GXInitTexObjData(GXTexObj* obj, void* image);
extern s32 lbl_805A0214;
extern s8 lbl_805A024E;

void mvMoviePlayer::setPause() {
    s32 result;

    if (lbl_805A0214 != 0) {
        result = THPPlayerGetState();
        if (result == 2) {
            THPPlayerPause();
        }
        if (result == 5) {
            fn_8007C9DC();
            THPPlayerClose();
            lbl_805A0214 = 0;
        }
    }
    lbl_805A024E = 1;
}

#include <mv/mv_movie_player.h>
#include <revolution/DVD/dvdfs.h>

extern s32 lbl_805A0214;
extern s8 lbl_805A024E;

void mvMoviePlayer::resetPause() {
    if (lbl_805A0214 != 0) {
        if (THPPlayerGetState() == 4) {
            THPPlayerPlay();
        }
    }
    lbl_805A024E = 0;
}

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
unsigned char lbl_8049DDB0[0x10] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_8049DDC0[0x10] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_8049DDD0[0x20] __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: the two files that read the last frame, then the Y, U and V textures of the frame that is shown.
struct MovieWork {
    DVDFileInfo m_lastFrameFile[2];
    GXTexObj m_frameTex[3];
};
MovieWork lbl_8049DDF0 __attribute__((aligned(8)));

extern "C" void MIXUpdateSettings();
extern void (*lbl_805A0230)();

void CallbackTHPAudioFrame() {
    if (lbl_805A0230) lbl_805A0230();
    BOOL interrupts = OSEnableInterrupts();
    MIXUpdateSettings();
    THPPlayerStreamUpdate();
    OSRestoreInterrupts(interrupts);
}

// TODO: clean up, give variables real names
namespace jj_8007FDF4 {
extern "C" {

extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];

// TODO: clean up, give variables real names
unsigned char *GetTypeObj__Q34nw4r3g3d12ScnMdlSimpleCFv(void) {
    return TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
}

}
}

namespace jj_8007F3AC {
extern "C" {
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
}

// TODO: clean up, give variables real names
extern "C" void* fn_8007F3AC(void* p, int n) {
    if (p) {
        __dt__6gfTaskFv(p, 0);
        if (n > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

extern u8 lbl_805A024A;
extern u8 lbl_805A024C[2];
extern s32 lbl_805A0238;
extern void* lbl_805A022C;
extern s32 lbl_805A0250;
extern s32 lbl_805A0254;
extern s32 lbl_805A0258;

// TODO: clean up, give variables real names
u8 mvMoviePlayer::isOpened() {
    return lbl_805A0214 ? lbl_805A024A : 0;
}

// TODO: clean up, give variables real names
void mvMoviePlayer::loadLastFrameInfo() {
    if (lbl_805A0214 != 0) {
        DVDOpen((const char*)lbl_8049DDD0, &lbl_8049DDF0.m_lastFrameFile[0]);
        DVDReadAsyncPrio(&lbl_8049DDF0.m_lastFrameFile[0], lbl_805A022C, 0x20, g_thpObject.unk64, 0, 2);
        lbl_805A024C[0] = 1;
    }
}

// TODO: clean up, give variables real names
bool mvMoviePlayer::isLoadedLastFrameInfo() {
    if (lbl_805A024C[0] != 0 && DVDGetCommandBlockStatus((DVDCommandBlock*)&lbl_8049DDF0.m_lastFrameFile[0]) == 0) {
        return true;
    }
    return false;
}

// TODO: clean up, give variables real names
void mvMoviePlayer::closeLastFrameInfo() {
    if (lbl_805A024C[0] != 0) {
        DVDClose(&lbl_8049DDF0.m_lastFrameFile[0]);
        lbl_805A024C[0] = 0;
    }
}

// TODO: clean up, give variables real names
void mvMoviePlayer::getVideoSize(int* width, int* height) {
    *width = ((int*)lbl_8049DDB0)[0];
    *height = ((int*)lbl_8049DDB0)[1];
}

int mvMoviePlayer::getVideoState() {
    return THPPlayerGetState();
}

// TODO: clean up, give variables real names
int mvMoviePlayer::getTotalFrame() {
    return lbl_805A0238;
}

// TODO: clean up, give variables real names
void mvMoviePlayer::play() {
    if (lbl_805A0214) {
        THPPlayerPlay();
    }
}

// TODO: clean up, give variables real names
void mvMoviePlayer::setScnMdl(nw4r::g3d::ScnMdl* model, int unk) {
    lbl_805A0250 = (s32)model;
    lbl_805A0254 = unk;
    lbl_805A0258 = 0;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void mvMoviePlayer::loadLastFrame() {
    if (lbl_805A0214 != 0) {
        MovieWork* work = &lbl_8049DDF0;
        int size = ((int*)lbl_805A022C)[1];
        DVDOpen((const char*)lbl_8049DDD0, &work->m_lastFrameFile[1]);
        DVDReadAsyncPrio(&work->m_lastFrameFile[1], lbl_805A022C, size, g_thpObject.unk68, 0, 2);
        lbl_805A024C[1] = 1;
    }
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
bool mvMoviePlayer::isLoadedLastFrame() {
    if (lbl_805A024C[1] != 0) {
        if (DVDGetCommandBlockStatus((DVDCommandBlock*)&lbl_8049DDF0.m_lastFrameFile[1]) == 0) {
            return true;
        }
    }
    return false;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void mvMoviePlayer::closeLastFrame() {
    if (lbl_805A024C[1] != 0) {
        DVDClose(&lbl_8049DDF0.m_lastFrameFile[1]);
        lbl_805A024C[1] = 0;
    }
}

// TODO: clean up, give variables real names
s8 mvMoviePlayer::isPause() const {
    return lbl_805A024E;
}

// TODO: clean up, give variables real names
void mvMoviePlayer::setLastFrame() {
    if (lbl_805A0214 != 0) {
        THPPlayerPause();
        THPVideoDecodeOneShot((u32*)lbl_805A022C);
    }
}



// TODO: clean up, give variables real names
void mvMoviePlayer::prepare(int unk) {
    if (lbl_805A0214 != 0) {
        MovieTiming* timing = (MovieTiming*)lbl_8049DDC0;
        u32 divisor = timing->unkC;
        u32 remainder;
        if (divisor != 1) {
            remainder = OSGetTick() % timing->unkC;
        } else {
            remainder = 0;
        }
        THPPlayerPrepare(0, unk, remainder);
    }
}

// TODO: clean up, give variables real names
namespace jj_8007E99C {
extern "C" {

void MIXInit(void);
int AXRegisterCallback(int);
void AXRegisterAuxACallback(int, int);
int GetSizeTHPReadWork__Fv(void);
void* alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(int, unsigned long);
void SetTHPReadWork__FP11THPReadWork(void*);
int fn_8007E3A4(void);
void SetTHPVideoDecWork__FP15THPVideoDecWork(void*);
int GetSizeTHPAudioDecWork__Fv(void);
void SetTHPAudioDecWork__FP15THPAudioDecWork(void*);
int GetSizeTHPPlayerWork__Fv(void);
void SetTHPPlayerWork__FPv(void*);
void Disable__Q34nw4r2ut2LCFv(void);
void THPPlayerInit__Fv(void);
void CallbackTHPAudioFrame__Fv(void);

extern "C" int lbl_805A0210;
extern "C" int lbl_805A025C;
extern "C" int lbl_805A0230;
extern "C" void* lbl_805A021C;
extern "C" void* lbl_805A0220;
extern "C" void* lbl_805A0224;
extern "C" void* lbl_805A0228;
extern "C" unsigned char lbl_805A024C[2];
extern "C" unsigned char lbl_805A024E;
extern "C" unsigned char lbl_805A024A;

int __ct__13mvMoviePlayerFv(int arg0) {
    int tmp = lbl_805A0210;
    lbl_805A025C = arg0;
    lbl_805A0210 = tmp + 1;
    MIXInit();
    lbl_805A0230 = AXRegisterCallback((int)CallbackTHPAudioFrame__Fv);
    AXRegisterAuxACallback(0, 0);
    lbl_805A021C = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(0x2a, GetSizeTHPReadWork__Fv());
    SetTHPReadWork__FP11THPReadWork(lbl_805A021C);
    lbl_805A0220 = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(0x2a, fn_8007E3A4());
    SetTHPVideoDecWork__FP15THPVideoDecWork(lbl_805A0220);
    lbl_805A0224 = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(0x2a, GetSizeTHPAudioDecWork__Fv());
    SetTHPAudioDecWork__FP15THPAudioDecWork(lbl_805A0224);
    lbl_805A0228 = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(0x2a, GetSizeTHPPlayerWork__Fv());
    SetTHPPlayerWork__FPv(lbl_805A0228);
    Disable__Q34nw4r2ut2LCFv();
    THPPlayerInit__Fv();
    lbl_805A024C[1] = 0;
    lbl_805A024C[0] = 0;
    lbl_805A024E = 0;
    lbl_805A024A = 0;
    return arg0;
}

}
}

// TODO: clean up, give variables real names
namespace jj_8007EA78 {
extern "C" {
void exit__6gfTaskFv(void*);
void fn_8007C9DC();
void THPPlayerClose__Fv();
void FreeTHPReadWork__Fv();
void fn_8007E3C8();
void FreeTHPAudioDecWork__Fv();
void FreeTHPPlayerWork__Fv();
void free__13gfHeapManagerFPv(void*);
void freeMovieBuffer__9movieOpenFv();
void DVDClose(void*);
void Enable__Q34nw4r2ut2LCFv();
void AXRegisterCallback(int);
void __dl__FPv(void*);
// BYTES: this function indexes the two file records from the start of the object.
struct FileRecord { char d[0x3c]; };
extern "C" FileRecord lbl_8049DDF0[2];
extern "C" int lbl_805A0210;
extern "C" int lbl_805A0214;
extern "C" void* lbl_805A0218;
extern "C" void* lbl_805A021C;
extern "C" void* lbl_805A0220;
extern "C" void* lbl_805A0224;
extern "C" void* lbl_805A0228;
extern "C" void* lbl_805A022C;
extern "C" int lbl_805A0230;
extern "C" unsigned char lbl_805A024C[2];
extern "C" int lbl_805A0250;
extern "C" int lbl_805A025C;
extern "C" void* lbl_805A0260;

void* __dt__13mvMoviePlayerFv(void* p, int n) {
    if (p != 0) {
        if (lbl_805A0260 != 0) {
            exit__6gfTaskFv(lbl_805A0260);
            lbl_805A0260 = 0;
        }
        if (lbl_805A0214 != 0) {
            fn_8007C9DC();
            THPPlayerClose__Fv();
            lbl_805A0214 = 0;
        }
        FreeTHPReadWork__Fv();
        fn_8007E3C8();
        FreeTHPAudioDecWork__Fv();
        FreeTHPPlayerWork__Fv();
        if (lbl_805A0218 != 0) { free__13gfHeapManagerFPv(lbl_805A0218); lbl_805A0218 = 0; }
        if (lbl_805A021C != 0) { free__13gfHeapManagerFPv(lbl_805A021C); lbl_805A021C = 0; }
        if (lbl_805A0220 != 0) { free__13gfHeapManagerFPv(lbl_805A0220); lbl_805A0220 = 0; }
        if (lbl_805A0224 != 0) { free__13gfHeapManagerFPv(lbl_805A0224); lbl_805A0224 = 0; }
        if (lbl_805A0228 != 0) { free__13gfHeapManagerFPv(lbl_805A0228); lbl_805A0228 = 0; }
        if (lbl_805A022C != 0) { free__13gfHeapManagerFPv(lbl_805A022C); lbl_805A022C = 0; }
        freeMovieBuffer__9movieOpenFv();
        for (int i = 0; i < 2; i++) {
            if (lbl_805A024C[i] != 0) {
                DVDClose(&lbl_8049DDF0[i]);
                lbl_805A024C[i] = 0;
            }
        }
        Enable__Q34nw4r2ut2LCFv();
        lbl_805A0210--;
        AXRegisterCallback(lbl_805A0230);
        lbl_805A0230 = 0;
        lbl_805A0250 = 0;
        lbl_805A025C = 0;
        if (n > 0) __dl__FPv(p);
    }
    return p;
}
}
}



extern s32 lbl_805A0214;
extern void* lbl_805A0218;
extern s32 lbl_805A0244;
extern u8 lbl_805A0248;
extern u8 lbl_805A0249;
extern u8 lbl_805A024A;
extern s8 lbl_805A024E;
extern s32 lbl_805A023C;
extern u32 lbl_805A0240;
extern movieOpen* lbl_805A0260;

// HYPOTHESIS: the meaning of the three numbers.
void mvMoviePlayer::openMovie(const char* path, int unk1, int unk2, int unk3) {
    strcpy((char*)lbl_8049DDD0, path);
    if (lbl_805A0214 != 0) {
        fn_8007C9DC();
        THPPlayerClose();
        gfHeapManager::free(lbl_805A0218);
        lbl_805A0218 = NULL;
        lbl_805A0214 = 0;
    }
    lbl_805A024E = 0;
    if (!THPPlayerOpen(path, 0)) {
        OSPanic("mv_movie_player.cpp", 0xD6, "Failed to open the THP file\n");
    }
    lbl_805A0244 = unk1;
    lbl_805A0248 = unk3;
    lbl_805A0249 = unk2;
    lbl_805A024A = 0;
    lbl_805A0214 = 1;
    lbl_805A023C = 0;
    lbl_805A0240 = 0;
    lbl_805A0260 = new (Heaps::MenuInstance) movieOpen("movieOpen");
}

extern "C" int fn_8007BE4C();
extern "C" BOOL fn_8007C2E4(u8* buffer);
extern "C" void MIXSetPan(_AXVPB*, int);
extern "C" void MIXSetFader(_AXVPB*, int);
extern "C" void MIXAuxAPreFader(_AXVPB*);
extern "C" void MIXSetInput(_AXVPB*, int);
extern "C" void MIXAuxBPostFader(_AXVPB*);

extern u32 lbl_805A0234;
extern void* lbl_805A022C;
extern s32 lbl_805A0238;

// Waits for the reader of the movie, then allocates its buffers, starts the audio and ends the task.
void movieOpen::processDefault() {
    if (fn_8007BE4C() > 0) {
        THPPlayerGetVideoInfo(lbl_8049DDB0);
        THPPlayerGetAudioInfo(lbl_8049DDC0);
        lbl_805A0218 = gfHeapManager::alloc(Heaps::MenuInstance, THPPlayerCalcNeedMemory());
        if (lbl_805A0218 == NULL) {
            OSPanic("mv_movie_player.cpp", 0x2AC, "Cannot allocate the memory");
        }
        fn_8007C2E4(static_cast<u8*>(lbl_805A0218));
        u32 audioTrack = lbl_805A0234;
        if (audioTrack > ((MovieTiming*)lbl_8049DDC0)->unkC) {
            audioTrack = 0;
        }
        if (lbl_805A0249) {
            lbl_805A022C = gfHeapManager::alloc(Heaps::MenuInstance, (g_thpObject.unk44 + 0x1F) & ~0x1F);
            if (lbl_805A022C == NULL) {
                OSPanic("mv_movie_player.cpp", 0x2C2, "Can't allocate the memory of last frame.\n");
            }
        } else if (!THPPlayerPrepare(0, lbl_805A0244, audioTrack)) {
            OSPanic("mv_movie_player.cpp", 0x2C8, "Failed to prepare\n");
        }
        lbl_805A0238 = THPPlayerGetTotalFrame();
        _AXVPB* right;
        _AXVPB* left;
        THPPlayerGetStreamAXPB(&right, &left);
        if (right) {
            MIXAuxBPostFader(right);
            MIXSetInput(right, 0);
            MIXAuxAPreFader(right);
            MIXSetFader(right, 0);
        }
        if (left) {
            MIXAuxBPostFader(left);
            MIXSetInput(left, 0);
            MIXAuxAPreFader(left);
            MIXSetFader(left, 0);
        }
        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() == 3) {
            if (right) {
                MIXSetPan(right, 0x40);
            }
            if (left) {
                MIXSetPan(left, 0x40);
            }
        }
        if (lbl_805A0248) {
            THPPlayerPlay();
        }
        lbl_805A024A = 1;
        lbl_805A0260->exit();
        lbl_805A0260 = NULL;
    }
}

extern s32 lbl_805A0258;
extern int TYPE_NAME__Q34nw4r3g3d6ScnMdl[];

// HYPOTHESIS: the virtual of G3dObj that returns the type object of the class (vtable +0x14, the slot the original
// calls); the shared header lacks it.
struct mvG3dTypeView : public nw4r::g3d::G3dObj {
    virtual const int* GetTypeObj() const;
};

// HYPOTHESIS: the parts of a material that only this setup uses; each wraps one pointer as in NW4R.
namespace nw4r {
namespace g3d {
struct ResMatIndData {
    u8 unk0;
};
class ResGenMode : public ResCommon<ResMatIndData> {
public:
    ResGenMode(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetNumTevStages(u8 num);
    void GXSetNumTexGens(u8 num);
    void GXSetNumChans(u8 num);
};
class ResMatMisc : public ResCommon<ResMatIndData> {
public:
    ResMatMisc(void* data) : ResCommon<ResMatIndData>(data) { }
    void SetLightSetIdx(int index);
};
class ResMatPix : public ResCommon<ResMatIndData> {
public:
    ResMatPix(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetBlendMode(GXBlendMode type, GXBlendFactor src, GXBlendFactor dst, GXLogicOp op);
    void DCStore(bool sync);
};
class ResMatTexCoordGen : public ResCommon<ResMatIndData> {
public:
    ResMatTexCoordGen(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetTexCoordGen2(GXTexCoordID id, GXTexGenType type, GXTexGenSrc src, u8 normalize, u32 postMtx);
    void DCStore(bool sync);
};
class ResTev : public ResCommon<ResMatIndData> {
public:
    ResTev(void* data) : ResCommon<ResMatIndData>(data) { }
    void SetNumTevStages(u8 num);
    void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);
    void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d);
    void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, u8 clamp, GXTevRegID out);
    void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d);
    void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, u8 clamp, GXTevRegID out);
    void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);
    void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);
    void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras, GXTevSwapSel tex);
    void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan r, GXTevColorChan g, GXTevColorChan b,
                               GXTevColorChan a);
    void DCStore(bool sync);
};
} // namespace g3d
} // namespace nw4r

// HYPOTHESIS: the display lists of a material, as ogws' ResMat accessors find them.
static inline u8* mvGetDisplayLists(nw4r::g3d::ResMat mat) {
    if (mat.ref().m_offToDisplayLists != 0) {
        return reinterpret_cast<u8*>(&mat.ref()) + mat.ref().m_offToDisplayLists;
    }
    return NULL;
}

// Builds the four TEV stages that turn the three planes of a movie frame into colour on the material.
void AttachTevToMat(nw4r::g3d::ScnMdl* model, u32 matId) {
    nw4r::g3d::ResGenMode genMode(NULL);
    nw4r::g3d::ResMatMisc misc(NULL);
    nw4r::g3d::ResMatTevColor tevColor(NULL);
    nw4r::g3d::ResMatTexCoordGen texCoordGen(NULL);
    nw4r::g3d::ResMatPix pix(NULL);
    nw4r::g3d::ResTexObj texObj(NULL);
    nw4r::g3d::ResTexSrt texSrt(NULL);
    nw4r::g3d::ResTev tev(NULL);
    if (static_cast<mvG3dTypeView*>(static_cast<nw4r::g3d::G3dObj*>(model))->GetTypeObj() == TYPE_NAME__Q34nw4r3g3d6ScnMdl) {
        nw4r::g3d::ScnMdl::CopiedMatAccess access(model, matId);
        genMode = access.GetResGenModeEx();
        misc = access.GetResMatMiscEx();
        tevColor = access.GetResMatTevColorEx();
        texCoordGen = access.GetResMatTexCoordGenEx();
        pix = access.GetResMatPixEx();
        texObj = access.GetResTexObjEx();
        texSrt = access.GetResTexSrtEx();
        tev = access.GetResTevEx();
        access.GetResMatIndMtxAndScaleEx();
    } else {
        nw4r::g3d::ResMat mat = model->GetResMdl().GetResMat(matId);
        u8* data = reinterpret_cast<u8*>(&mat.ref());
        // HYPOTHESIS: the places of the parts inside the material data, as ogws' ResMat accessors have them.
        genMode = nw4r::g3d::ResGenMode(data + 0x14);
        misc = nw4r::g3d::ResMatMisc(data + 0x1C);
        tevColor = mat.GetResMatTevColor();
        texCoordGen = nw4r::g3d::ResMatTexCoordGen(mvGetDisplayLists(mat) + 0xE0);
        pix = nw4r::g3d::ResMatPix(mvGetDisplayLists(mat));
        texObj = nw4r::g3d::ResTexObj(data + 0x3C);
        texSrt = nw4r::g3d::ResTexSrt(data + 0x1A4);
        tev = mat.GetResTev();
    }

    misc.SetLightSetIdx(-1);
    for (int i = 0; i < 8; i++) {
        texObj.Invalidate(static_cast<GXTexMapID>(i));
    }
    *texObj.GetTexObj(GX_TEXMAP0) = lbl_8049DDF0.m_frameTex[0];
    texObj.Validate(GX_TEXMAP0);
    *texObj.GetTexObj(GX_TEXMAP1) = lbl_8049DDF0.m_frameTex[1];
    texObj.Validate(GX_TEXMAP1);
    *texObj.GetTexObj(GX_TEXMAP2) = lbl_8049DDF0.m_frameTex[2];
    texObj.Validate(GX_TEXMAP2);

    genMode.GXSetNumTevStages(4);
    genMode.GXSetNumTexGens(2);
    genMode.GXSetNumChans(0);
    pix.GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    pix.DCStore(false);
    texCoordGen.GXSetTexCoordGen2(GX_TEXCOORD0, static_cast<GXTexGenType>(1), static_cast<GXTexGenSrc>(4), 0, 0x7D);
    texCoordGen.GXSetTexCoordGen2(GX_TEXCOORD1, static_cast<GXTexGenType>(1), static_cast<GXTexGenSrc>(4), 0, 0x7D);
    texCoordGen.DCStore(false);
    texSrt.SetEffectMtx(0, NULL);
    texSrt.SetEffectMtx(1, NULL);
    texSrt.SetMapMode(0, 0, -1, -1);
    texSrt.SetMapMode(1, 0, -1, -1);
    texSrt.ref().m_flags = (texSrt.ref().m_flags & ~0xF) | 0xF;
    texSrt.ref().m_flags = (texSrt.ref().m_flags & ~0xF0) | 0xF0;

    GXColorS10 offsetColor = {-90, 0, -114, 135};
    tevColor.GXSetTevColorS10(GX_TEVREG0, offsetColor);
    GXColor konst0 = {0, 0, 226, 88};
    tevColor.GXSetTevKColor(GX_KCOLOR0, konst0);
    GXColor konst1 = {179, 0, 0, 182};
    tevColor.GXSetTevKColor(GX_KCOLOR1, konst1);
    GXColor konst2 = {255, 0, 255, 128};
    tevColor.GXSetTevKColor(GX_KCOLOR2, konst2);
    tevColor.DCStore(false);

    tev.SetNumTevStages(4);
    tev.GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE0, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(2));
    tev.GXSetTevColorOp(GX_TEVSTAGE0, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE0, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(6),
                        static_cast<GXTevAlphaArg>(1));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE0, static_cast<GXTevOp>(1), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE0, static_cast<GXTevKColorSel>(12));
    tev.GXSetTevKAlphaSel(GX_TEVSTAGE0, static_cast<GXTevKAlphaSel>(28));
    tev.GXSetTevSwapMode(GX_TEVSTAGE0, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE1, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(0));
    tev.GXSetTevColorOp(GX_TEVSTAGE1, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(1), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE1, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(6),
                        static_cast<GXTevAlphaArg>(0));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE1, static_cast<GXTevOp>(1), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE1, static_cast<GXTevKColorSel>(13));
    tev.GXSetTevKAlphaSel(GX_TEVSTAGE1, static_cast<GXTevKAlphaSel>(29));
    tev.GXSetTevSwapMode(GX_TEVSTAGE1, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE2, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(12),
                        static_cast<GXTevColorArg>(0));
    tev.GXSetTevColorOp(GX_TEVSTAGE2, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE2, static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7),
                        static_cast<GXTevAlphaArg>(0));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE2, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevSwapMode(GX_TEVSTAGE2, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE3, static_cast<GXTexCoordID>(0xFF), static_cast<GXTexMapID>(0xFF), static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE3, static_cast<GXTevColorArg>(1), static_cast<GXTevColorArg>(0), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(15));
    tev.GXSetTevColorOp(GX_TEVSTAGE3, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE3, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7),
                        static_cast<GXTevAlphaArg>(7));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE3, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevSwapMode(GX_TEVSTAGE3, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE3, static_cast<GXTevKColorSel>(14));
    tev.GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), static_cast<GXTevColorChan>(0), static_cast<GXTevColorChan>(1),
                              static_cast<GXTevColorChan>(2), static_cast<GXTevColorChan>(3));
    tev.DCStore(false);
}

// Shows the frame on the material of the model: the first call builds the textures, the later ones swap their data.
void SetCurrentFrameTexture(nw4r::g3d::ScnMdl* model, u32 matId, void* yBuffer, void* uBuffer, void* vBuffer, int width,
                            int height) {
    if (lbl_805A0258 == 0) {
        GXInitTexObj(&lbl_8049DDF0.m_frameTex[0], yBuffer, width, height, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&lbl_8049DDF0.m_frameTex[0], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        GXInitTexObj(&lbl_8049DDF0.m_frameTex[1], uBuffer, width >> 1, height >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&lbl_8049DDF0.m_frameTex[1], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        GXInitTexObj(&lbl_8049DDF0.m_frameTex[2], vBuffer, width >> 1, height >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&lbl_8049DDF0.m_frameTex[2], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        AttachTevToMat(model, matId);
        lbl_805A0258 = 1;
    } else {
        nw4r::g3d::ResTexObj texObj(NULL);
        if (static_cast<mvG3dTypeView*>(static_cast<nw4r::g3d::G3dObj*>(model))->GetTypeObj() == TYPE_NAME__Q34nw4r3g3d6ScnMdl) {
            nw4r::g3d::ScnMdl::CopiedMatAccess access(model, matId);
            texObj = access.GetResTexObjEx();
        } else {
            texObj = nw4r::g3d::ResTexObj(&model->GetResMdl().GetResMat(matId).ref().m_resTexObjData);
        }
        GXInitTexObjData(&lbl_8049DDF0.m_frameTex[0], yBuffer);
        GXInitTexObjData(&lbl_8049DDF0.m_frameTex[1], uBuffer);
        GXInitTexObjData(&lbl_8049DDF0.m_frameTex[2], vBuffer);
        *texObj.GetTexObj(GX_TEXMAP0) = lbl_8049DDF0.m_frameTex[0];
        *texObj.GetTexObj(GX_TEXMAP1) = lbl_8049DDF0.m_frameTex[1];
        *texObj.GetTexObj(GX_TEXMAP2) = lbl_8049DDF0.m_frameTex[2];
    }
}

// TODO: clean up, give variables real names
namespace jj_8007EF70 {
extern "C" int THPPlayerGetState__Fv(void);
extern "C" void fn_8007C9DC(void);
extern "C" int THPPlayerClose__Fv(void);
extern "C" void THPPlayerPlay__Fv(void);
extern "C" int THPPlayerPause__Fv(void);
extern "C" int THPPlayerDrawCurrentFrame__Fiiiiii(int, int, int, int, int, int);
extern "C" void THPPlayerDrawDone__Fv(void);
extern "C" char g_thpObject[];
extern "C" int lbl_8049DDB0[4];
extern "C" int lbl_8059DBA0;
extern "C" int lbl_8059DBA4;
extern "C" int lbl_805A0214;
extern "C" int lbl_805A0238;
extern "C" int lbl_805A023C;
extern "C" unsigned int lbl_805A0240;
extern "C" unsigned char lbl_805A024E;
extern "C" int lbl_805A0250;
extern "C" int lbl_805A0254;

extern "C" int drawFrame__13mvMoviePlayerFiiii(int a1, int a2, int a3, int a4, int a5) {
    int ret = -1;
    int st;
    int t;
    unsigned int sum;
    unsigned int* e8;

    if (lbl_805A0214 != 0) {
        st = THPPlayerGetState__Fv();
        if (st == 5) {
            fn_8007C9DC();
            THPPlayerClose__Fv();
            lbl_805A0214 = 0;
            return lbl_805A0238 - 1;
        }
        if (st == 3) {
            return lbl_805A0238 - 1;
        }
        if (lbl_805A024E != 0) {
            if (st == 2) {
                THPPlayerPause__Fv();
            }
        } else if (st == 4) {
            THPPlayerPlay__Fv();
        }
        if (a4 < 0) {
            a4 = lbl_8049DDB0[0];
        }
        if (a5 < 0) {
            a5 = lbl_8049DDB0[1];
        }
        if (lbl_805A0250 == 0) {
            ret = THPPlayerDrawCurrentFrame__Fiiiiii(lbl_8059DBA0, lbl_8059DBA4, a2, a3, a4, a5);
            THPPlayerDrawDone__Fv();
        } else if (*(int*)(g_thpObject + 0xA0) != 0 &&
                   *(unsigned char*)(g_thpObject + 0xA4) != 0 &&
                   *(void**)(g_thpObject + 0xE8) != 0) {
            e8 = *(unsigned int**)(g_thpObject + 0xE8);
            ::SetCurrentFrameTexture((nw4r::g3d::ScnMdl*)lbl_805A0250, lbl_805A0254, (void*)e8[0], (void*)e8[1], (void*)e8[2], a4, a5);
            e8 = *(unsigned int**)(g_thpObject + 0xE8);
            sum = e8[3] + *(unsigned int*)(g_thpObject + 0xC0);
            ret = sum % *(unsigned int*)(g_thpObject + 0x50);
            THPPlayerDrawDone__Fv();
            if (lbl_805A023C != ret) {
                lbl_805A023C = ret;
                lbl_805A0240 = 0;
            } else if (lbl_805A024E == 0) {
                t = lbl_805A0238 - 30;
                lbl_805A0240++;
                if (t < 0) {
                    t = 0;
                }
                if (lbl_805A023C >= t &&
                    (unsigned int)((lbl_805A0238 - lbl_805A023C) * 6) < lbl_805A0240) {
                    ret = lbl_805A0238 - 1;
                }
            }
        }
    }
    return ret;
}
}

// TODO: clean up - lbl_805A025C is the instance pointer (stored by the constructor)
extern "C" int lbl_805A025C;

mvMoviePlayer* mvMoviePlayer::getInstance() {
    return reinterpret_cast<mvMoviePlayer*>(lbl_805A025C);
}

extern "C" double log10(double);
extern "C" void MIXSetInput(_AXVPB*, int);
extern "C" void MIXAuxBPreFader(_AXVPB*);
extern "C" void MIXAuxBPostFader(_AXVPB*);

// HYPOTHESIS: the volume is a percentage; the mixer takes tenths of a decibel.
void mvMoviePlayer::setVolume(int volume) {
    _AXVPB* right;
    _AXVPB* left;
    THPPlayerGetStreamAXPB(&right, &left);
    if (volume > 0) {
        int dB = (int)(10.0 * (20.0 * log10(0.01f * volume)));
        if (right) {
            MIXAuxBPostFader(right);
            MIXSetInput(right, dB);
        }
        if (left) {
            MIXAuxBPostFader(left);
            MIXSetInput(left, dB);
        }
    } else {
        if (right) {
            MIXAuxBPreFader(right);
        }
        if (left) {
            MIXAuxBPreFader(left);
        }
    }
}
