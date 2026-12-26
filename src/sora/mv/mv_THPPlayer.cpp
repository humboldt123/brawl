#include <mv/mv_THPAudioDecode.h>
#include <mv/mv_THPDraw.h>
#include <mv/mv_THPPlayer.h>
#include <mv/mv_THPRead.h>
#include <mv/mv_THPVideoDecode.h>
#include <revolution/AX/AXAlloc.h>
#include <revolution/AX/AXPB.h>
#include <revolution/AX/AXVPB.h>
#include <revolution/DVD/dvd.h>
#include <revolution/DVD/dvdfs.h>
#include <revolution/GX/GXMisc.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSMessage.h>
#include <revolution/VI/vi.h>
#include <string.h>
#include <types.h>

extern "C" {
void AXSetVoiceCurrentAddr(AXVPB* vpb, u32 address);
void AXSetVoiceSrcRatio(AXVPB* vpb, f32 ratio);
void AXSetVoiceSrcType(AXVPB* vpb, u32 type);
void MIXInitChannel(AXVPB* vpb, u32 mode, int input, int auxA, int auxB, int auxC, int pan, int span, int fader);
void MIXReleaseChannel(AXVPB* vpb);
}

#define THP_ROUNDUP32(x) (((u32)(x) + 31) & ~31)

// HYPOTHESIS: the layout of the memory that SetTHPPlayerWork receives, from the accesses of this unit. unk20 is the
// buffer of the DVD reads (StreamReInit keeps samples in it), unk7A0 and unk7C0 queue the messages of PrepareReady and
// the texture sets that were shown, unk7F4 is the callback that PlayControl replaces. unk7F8 and unk7FC are the voices
// of the right (or only) and the left channel, unk800 and unk804 their stream buffers. unk808 is a ring from unk830 to
// unk834 of the sample counts at which the audio buffers end; unk840 and unk848 count the samples played and written.
struct THPPlayerWork {
    s32 unk0;
    s16 unk20[0x3C0] __attribute__((aligned(32)));
    OSMessageQueue unk7A0;
    OSMessageQueue unk7C0;
    OSMessage unk7E0[2];
    OSMessage unk7E8[3];
    VIRetraceCallback unk7F4;
    AXVPB* unk7F8;
    AXVPB* unk7FC;
    s16* unk800;
    s16* unk804;
    u64 unk808[5];
    s32 unk830;
    s32 unk834;
    u32 unk838;
    u32 unk83C;
    u64 unk840;
    u64 unk848;
};

UnkTHPClass g_thpObject;

// HYPOTHESIS: the step, the file position and the component index of fn_8007BE4C, and the flag of THPPlayerOpen that
// asks for a movie that is read into memory as a whole.
s32 lbl_805A01E8;
u32 lbl_805A01EC;
u32 lbl_805A01F0;
s32 lbl_805A01F4;
THPPlayerWork* lbl_805A01F8;

u32 GetSizeTHPPlayerWork() {
    return sizeof(THPPlayerWork);
}

void SetTHPPlayerWork(void* work) {
    if (lbl_805A01F8) {
        return;
    }
    lbl_805A01F8 = (THPPlayerWork*)work;
    lbl_805A01F8->unk0 = 0;
    lbl_805A01F8->unk7F4 = NULL;
    lbl_805A01F8->unk7F8 = NULL;
    lbl_805A01F8->unk7FC = NULL;
    lbl_805A01F8->unk800 = NULL;
    lbl_805A01F8->unk804 = NULL;
}

void FreeTHPPlayerWork() {
    lbl_805A01F8 = NULL;
}

BOOL THPPlayerInit() {
    memset(&g_thpObject, 0, sizeof(g_thpObject));
    LCEnable();
    OSInitMessageQueue(&lbl_805A01F8->unk7C0, lbl_805A01F8->unk7E8, 3);
    if (!THPInit()) {
        return FALSE;
    }
    lbl_805A01F8->unk0 = 1;
    return TRUE;
}

void movieOpen::freeMovieBuffer() {
    LCDisable();
    if (lbl_805A01F8) {
        lbl_805A01F8->unk0 = 0;
    }
}

BOOL THPPlayerOpen(const char* path, s32 mode) {
    if (!lbl_805A01F8->unk0) {
        return FALSE;
    }
    if (g_thpObject.unkA0) {
        return FALSE;
    }
    memset(&g_thpObject.unk80Width, 0, 12);
    memset(&g_thpObject.unk8C, 0, 16);
    if (!DVDOpen(path, &g_thpObject.m_fInfo)) {
        return FALSE;
    }
    lbl_805A01F4 = mode;
    lbl_805A01E8 = 0;
    return TRUE;
}

// HYPOTHESIS: THPPlayerOpenProc of the sora map. Reads the header and the component records of the movie, one step per
// call; returns 1 at the end and -1 for a file that is not a movie.
extern "C" s32 fn_8007BE4C() {
    switch (lbl_805A01E8) {
    case 0:
        DVDReadAsyncPrio(&g_thpObject.m_fInfo, lbl_805A01F8->unk20, 0x40, 0, NULL, 2);
        lbl_805A01E8++;
        break;
    case 1:
        if (DVDGetCommandBlockStatus(&g_thpObject.m_fInfo.block) == 0) {
            lbl_805A01E8++;
        }
        break;
    case 2:
        memcpy(g_thpObject.unk3C, lbl_805A01F8->unk20, 0x30);
        if (strcmp(g_thpObject.unk3C, "THP") != 0) {
            DVDClose(&g_thpObject.m_fInfo);
            return -1;
        }
        if (g_thpObject.unk40 != 0x11000) {
            DVDClose(&g_thpObject.m_fInfo);
            return -1;
        }
        lbl_805A01EC = g_thpObject.unk5C;
        DVDReadAsyncPrio(&g_thpObject.m_fInfo, lbl_805A01F8->unk20, 0x20, lbl_805A01EC, NULL, 2);
        lbl_805A01E8++;
        break;
    case 3:
        if (DVDGetCommandBlockStatus(&g_thpObject.m_fInfo.block) == 0) {
            lbl_805A01E8++;
        }
        break;
    case 4:
        memcpy(&g_thpObject.unk6C, lbl_805A01F8->unk20, sizeof(g_thpObject.unk6C));
        lbl_805A01EC += sizeof(g_thpObject.unk6C);
        g_thpObject.unkA7Flag = 0;
        lbl_805A01F0 = 0;
        lbl_805A01E8++;
        break;
    case 5:
        if (lbl_805A01F0 < g_thpObject.unk6C.length) {
            switch ((u8)g_thpObject.unk6C.buf[lbl_805A01F0]) {
            case 0:
                DVDReadAsyncPrio(&g_thpObject.m_fInfo, lbl_805A01F8->unk20, 0x20, lbl_805A01EC, NULL, 2);
                break;
            case 1:
                DVDReadAsyncPrio(&g_thpObject.m_fInfo, lbl_805A01F8->unk20, 0x20, lbl_805A01EC, NULL, 2);
                break;
            default:
                DVDClose(&g_thpObject.m_fInfo);
                return -1;
            }
            lbl_805A01E8++;
        } else {
            lbl_805A01E8 += 2;
        }
        break;
    case 6:
        if (DVDGetCommandBlockStatus(&g_thpObject.m_fInfo.block) == 0) {
            switch ((u8)g_thpObject.unk6C.buf[lbl_805A01F0]) {
            case 0:
                memcpy(&g_thpObject.unk80Width, lbl_805A01F8->unk20, 12);
                lbl_805A01EC += 12;
                break;
            case 1:
                memcpy(&g_thpObject.unk8C, lbl_805A01F8->unk20, 16);
                g_thpObject.unkA7Flag = 1;
                lbl_805A01EC += 16;
                break;
            }
            lbl_805A01F0++;
            lbl_805A01E8--;
        }
        break;
    case 7:
        g_thpObject.unkA5 = 0;
        g_thpObject.unkA4 = 0;
        g_thpObject.unkA6 = 0;
        g_thpObject.unkB0 = lbl_805A01F4;
        g_thpObject.unkA0 = TRUE;
        return 1;
    }
    return 0;
}

BOOL THPPlayerClose() {
    if (g_thpObject.unkA0 && !g_thpObject.unkA4) {
        g_thpObject.unkA0 = FALSE;
        DVDClose(&g_thpObject.m_fInfo);
        return TRUE;
    }
    return FALSE;
}

u32 THPPlayerCalcNeedMemory() {
    u32 size;
    if (g_thpObject.unkA0 != 0) {
        if (g_thpObject.unkB0 != 0) {
            size = THP_ROUNDUP32(g_thpObject.unk58);
        } else {
            size = THP_ROUNDUP32(g_thpObject.unk44) * 6;
        }
        u32 pixels = g_thpObject.unk80Width * g_thpObject.unk84;
        size += THP_ROUNDUP32(pixels) * 3;
        size += THP_ROUNDUP32(pixels / 4) * 3;
        size += THP_ROUNDUP32(pixels / 4) * 3;
        if (g_thpObject.unkA7Flag != 0) {
            size += THP_ROUNDUP32(g_thpObject.unk48 * 4) * 6;
            u32 sampleBytes = THP_ROUNDUP32((u32)(0.5f + (float)(g_thpObject.unk90 * 0x28) / 1000.0f)) * 2;
            size += g_thpObject.unk8C * sampleBytes;
        }
        return size + 0x1000;
    }
    return 0;
}

// HYPOTHESIS: THPPlayerSetBuffer of the sora map. Lays the read buffers (or the movie data), the texture sets, the audio
// buffers and the stream buffers out in the given memory.
extern "C" BOOL fn_8007C2E4(u8* buffer) {
    if (g_thpObject.unkA0 != 0 && g_thpObject.unkA4 == 0) {
        u32 i;
        u8* ptr;
        if (g_thpObject.unkB0 != 0) {
            g_thpObject.unkB4 = (u32*)buffer;
            ptr = buffer + g_thpObject.unk58;
        } else {
            ptr = buffer;
            for (i = 0; i < 6; i++) {
                g_thpObject.unkF0[i][0] = (u32)ptr;
                ptr += THP_ROUNDUP32(g_thpObject.unk44);
            }
        }
        u32 ySize = THP_ROUNDUP32(g_thpObject.unk80Width * g_thpObject.unk84);
        u32 uvSize = THP_ROUNDUP32(g_thpObject.unk80Width * g_thpObject.unk84 / 4);
        for (i = 0; i < 3; i++) {
            g_thpObject.unk138[i].ytexture = ptr;
            DCInvalidateRange(ptr, ySize);
            ptr += ySize;
            g_thpObject.unk138[i].utexture = ptr;
            DCInvalidateRange(ptr, uvSize);
            ptr += uvSize;
            g_thpObject.unk138[i].vtexture = ptr;
            DCInvalidateRange(ptr, uvSize);
            ptr += uvSize;
        }
        if (g_thpObject.unkA7Flag != 0) {
            for (i = 0; i < 6; i++) {
                g_thpObject.unk168[i].buffer = (s16*)ptr;
                g_thpObject.unk168[i].curPtr = (s16*)ptr;
                g_thpObject.unk168[i].validSample = 0;
                ptr += THP_ROUNDUP32(g_thpObject.unk48 * 4);
            }
            lbl_805A01F8->unk800 = (s16*)ptr;
            ptr += THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f)) * 2;
            if (g_thpObject.unk8C == 2) {
                lbl_805A01F8->unk804 = (s16*)ptr;
                ptr += THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f)) * 2;
            }
        }
        g_thpObject.unk9C = ptr;
        return TRUE;
    }
    return FALSE;
}

void InitAllMessageQueue() {
    if (!g_thpObject.unkB0) {
        for (s32 i = 0; i < 6; i++) {
            PushFreeReadBuffer(&g_thpObject.unkF0[i]);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        PushFreeTextureSet(&g_thpObject.unk138[i]);
    }
    if (g_thpObject.unkA7Flag) {
        for (s32 i = 0; i < 6; i++) {
            PushFreeAudioBuffer(&g_thpObject.unk168[i]);
        }
    }
    OSInitMessageQueue(&lbl_805A01F8->unk7A0, lbl_805A01F8->unk7E0, 2);
}

void PrepareReady(bool flag) {
    OSSendMessage(&lbl_805A01F8->unk7A0, (OSMessage)flag, OS_MSG_BLOCKING);
}

bool CreateReadThread(s32 prio);
void PlayControl(u32 retraceCount);

// HYPOTHESIS: name from the THPPlayer sample of the SDK; inlined here, so the sora map does not list it.
static bool WaitUntilPrepare() {
    OSMessage first;
    OSMessage second;
    if (g_thpObject.unkA7Flag) {
        OSReceiveMessage(&lbl_805A01F8->unk7A0, &first, OS_MSG_BLOCKING);
        OSReceiveMessage(&lbl_805A01F8->unk7A0, &second, OS_MSG_BLOCKING);
        if (first && second) {
            return true;
        } else {
            return false;
        }
    } else {
        OSReceiveMessage(&lbl_805A01F8->unk7A0, &first, OS_MSG_BLOCKING);
        if (first) {
            return true;
        } else {
            return false;
        }
    }
}

BOOL THPPlayerPrepare(s32 frame, s32 flag, s32 audioTrack) {
    if (g_thpObject.unkA0 != 0 && g_thpObject.unkA4 == 0) {
        if (frame > 0) {
            if (g_thpObject.unk60 == 0) {
                return FALSE;
            }
            if (g_thpObject.unk50 > (u32)frame) {
                s32 offset = g_thpObject.unk60 + (frame - 1) * 4;
                if (DVDReadPrio(&g_thpObject.m_fInfo, lbl_805A01F8->unk20, 0x20, offset, 2) < 0) {
                    return FALSE;
                }
                g_thpObject.unkB8 = g_thpObject.unk64 + lbl_805A01F8->unk20[0];
                g_thpObject.unkC0 = frame;
                g_thpObject.unkBC = lbl_805A01F8->unk20[1] - lbl_805A01F8->unk20[0];
            } else {
                return FALSE;
            }
        } else {
            g_thpObject.unkB8 = g_thpObject.unk64;
            g_thpObject.unkBC = g_thpObject.unk54;
            g_thpObject.unkC0 = frame;
        }
        if (g_thpObject.unkA7Flag != 0) {
            if (audioTrack < 0 || (u32)audioTrack >= g_thpObject.unk98) {
                return FALSE;
            }
            g_thpObject.unkDC = audioTrack;
        }
        g_thpObject.unkA6 = flag;
        g_thpObject.unkD8 = 0;
        if (g_thpObject.unkB0 != 0) {
            if (DVDReadPrio(&g_thpObject.m_fInfo, g_thpObject.unkB4, g_thpObject.unk58, g_thpObject.unk64, 2) < 0) {
                return FALSE;
            }
            void* movieData = (u8*)g_thpObject.unkB4 + g_thpObject.unkB8 - g_thpObject.unk64;
            CreateVideoDecodeThread(0x14, movieData);
            if (g_thpObject.unkA7Flag != 0) {
                CreateAudioDecodeThread(0xC, movieData);
            }
        } else {
            CreateVideoDecodeThread(0x14, NULL);
            if (g_thpObject.unkA7Flag != 0) {
                CreateAudioDecodeThread(0xC, NULL);
            }
            CreateReadThread(8);
        }
        g_thpObject.unkE0 = -1;
        g_thpObject.unkE4 = 0;
        InitAllMessageQueue();
        VideoDecodeThreadStart();
        if (g_thpObject.unkA7Flag != 0) {
            AudioDecodeThreadStart();
        }
        if (g_thpObject.unkB0 == 0) {
            ReadThreadStart();
        }
        if (!WaitUntilPrepare()) {
            return FALSE;
        }
        g_thpObject.unkA4 = 1;
        g_thpObject.unkA5 = 0;
        g_thpObject.unkE8 = NULL;
        g_thpObject.curAudioBuffer = NULL;
        if (g_thpObject.unkA7Flag != 0) {
            StreamInit();
        }
        lbl_805A01F8->unk7F4 = VISetPostRetraceCallback(PlayControl);
        return TRUE;
    }
    return FALSE;
}

BOOL THPPlayerPlay() {
    if (g_thpObject.unkA0) {
        u8 state = g_thpObject.unkA4;
        if (state == 1 || state == 4) {
            if (state == 4) {
                if (g_thpObject.unkA7Flag) {
                    StreamReInit();
                }
            }
            g_thpObject.unkA4 = 2;
            g_thpObject.unkD0 = 0;
            g_thpObject.unkD4 = 0;
            g_thpObject.unkC8 = -1;
            return TRUE;
        }
    }
    return FALSE;
}

// HYPOTHESIS: THPPlayerStop of the sora map (mv_movie_player.cpp calls it by the address name).
extern "C" void fn_8007C9DC() {
    if (g_thpObject.unkA0 && g_thpObject.unkA4) {
        g_thpObject.unkA5 = 0;
        g_thpObject.unkA4 = 0;
        VISetPostRetraceCallback(lbl_805A01F8->unk7F4);
        if (!g_thpObject.unkB0) {
            DVDCancel(&g_thpObject.m_fInfo.block);
            ReadThreadCancel();
        }
        VideoDecodeThreadCancel();
        if (g_thpObject.unkA7Flag) {
            if (lbl_805A01F8->unk7F8) {
                MIXReleaseChannel(lbl_805A01F8->unk7F8);
                AXFreeVoice(lbl_805A01F8->unk7F8);
                lbl_805A01F8->unk7F8 = NULL;
            }
            if (lbl_805A01F8->unk7FC) {
                MIXReleaseChannel(lbl_805A01F8->unk7FC);
                AXFreeVoice(lbl_805A01F8->unk7FC);
                lbl_805A01F8->unk7FC = NULL;
            }
            AudioDecodeThreadCancel();
        }
        OSMessage message;
        void* texture;
        do {
            if (OSReceiveMessage(&lbl_805A01F8->unk7C0, &message, 0) == TRUE) {
                texture = message;
            } else {
                texture = NULL;
            }
        } while (texture);
        g_thpObject.unkA8 = 0;
        g_thpObject.unkACword = 0;
    }
}

BOOL THPPlayerPause() {
    if (g_thpObject.unkA0 && g_thpObject.unkA4 == 2) {
        g_thpObject.unkA5 = 4;
        g_thpObject.unkA4 = 4;
        if (g_thpObject.unkA7Flag) {
            if (lbl_805A01F8->unk7F8) {
                AXSetVoiceState(lbl_805A01F8->unk7F8, 0);
            }
            if (lbl_805A01F8->unk7FC) {
                AXSetVoiceState(lbl_805A01F8->unk7FC, 0);
            }
        }
        return TRUE;
    }
    return FALSE;
}

// HYPOTHESIS: name from the THPPlayer sample of the SDK; inlined here, so the sora map does not list it.
static BOOL ProperTimingForStart() {
    if (g_thpObject.unk88 & 1) {
        if (VIGetNextField() == 0) {
            return TRUE;
        }
    } else if (g_thpObject.unk88 & 2) {
        if (VIGetNextField() == 1) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    return FALSE;
}

void PlayControl(u32 retraceCount) {
    if (lbl_805A01F8->unk7F4) {
        lbl_805A01F8->unk7F4(retraceCount);
    }
    THPTextureSet* texture = (THPTextureSet*)-1;
    if (g_thpObject.unkA0 && g_thpObject.unkA4 == 2) {
        if (g_thpObject.unkA8 || g_thpObject.unkACword) {
            g_thpObject.unkA5 = 5;
            g_thpObject.unkA4 = 5;
            return;
        }
        g_thpObject.unkC8++;
        if (g_thpObject.unkC8 == 0) {
            if (ProperTimingForStart()) {
                if (g_thpObject.unkA7Flag) {
                    if ((s32)(g_thpObject.unkE0 - g_thpObject.unkE4) <= 1) {
                        texture = (THPTextureSet*)PopDecodedTextureSet(0);
                        g_thpObject.unkE0++;
                    } else {
                        if (lbl_805A01F8->unk7F8) {
                            AXSetVoiceState(lbl_805A01F8->unk7F8, 1);
                        }
                        if (lbl_805A01F8->unk7FC) {
                            AXSetVoiceState(lbl_805A01F8->unk7FC, 1);
                        }
                        g_thpObject.unkA5 = 2;
                    }
                } else {
                    texture = (THPTextureSet*)PopDecodedTextureSet(0);
                }
            } else {
                g_thpObject.unkC8 = -1;
            }
        } else {
            if (g_thpObject.unkA7Flag && g_thpObject.unkC8 == 1 && g_thpObject.unkA5 != 2) {
                if (lbl_805A01F8->unk7F8) {
                    AXSetVoiceState(lbl_805A01F8->unk7F8, 1);
                }
                if (lbl_805A01F8->unk7FC) {
                    AXSetVoiceState(lbl_805A01F8->unk7FC, 1);
                }
                g_thpObject.unkA5 = 2;
            }
            if (ProperTimingForGettingNextFrame()) {
                if (g_thpObject.unkA7Flag) {
                    if ((s32)(g_thpObject.unkE0 - g_thpObject.unkE4) <= 1) {
                        texture = (THPTextureSet*)PopDecodedTextureSet(0);
                        g_thpObject.unkE0++;
                    }
                } else {
                    texture = (THPTextureSet*)PopDecodedTextureSet(0);
                }
            }
        }
        if (texture && (u32)texture != 0xFFFFFFFF) {
            if (g_thpObject.unkE8) {
                OSSendMessage(&lbl_805A01F8->unk7C0, g_thpObject.unkE8, 0);
            }
            g_thpObject.unkE8 = texture;
        }
        if (!(g_thpObject.unkA6 & 1)) {
            if (g_thpObject.unkA7Flag) {
                u32 frame = g_thpObject.unkE4 + g_thpObject.unkC0;
                if (frame == g_thpObject.unk50 && !g_thpObject.curAudioBuffer) {
                    g_thpObject.unkA5 = 3;
                    g_thpObject.unkA4 = 3;
                }
            } else {
                u32 frame;
                if (g_thpObject.unkE8) {
                    frame = g_thpObject.unkE8->frameNumber + g_thpObject.unkC0;
                } else {
                    frame = g_thpObject.unkC0 - 1;
                }
                if (frame == g_thpObject.unk50 - 1 && !texture) {
                    g_thpObject.unkA5 = 3;
                    g_thpObject.unkA4 = 3;
                }
            }
        }
    }
}

BOOL ProperTimingForGettingNextFrame() {
    if (g_thpObject.unk88 & 1) {
        if (VIGetNextField() == 0) {
            return TRUE;
        }
    } else if (g_thpObject.unk88 & 2) {
        if (VIGetNextField() == 1) {
            return TRUE;
        }
    } else {
        s32 rate = 100.0f * g_thpObject.unk4C;
        if ((u32)VIGetTvFormat() == 1) {
            g_thpObject.unkD4 = (g_thpObject.unkC8 * rate) / 5000;
        } else {
            g_thpObject.unkD4 = (g_thpObject.unkC8 * rate) / 5994;
        }
        s32 frame = g_thpObject.unkD4;
        if (g_thpObject.unkD0 != frame) {
            g_thpObject.unkD0 = frame;
            return TRUE;
        }
    }
    return FALSE;
}

s32 THPPlayerDrawCurrentFrame(int width, int height, int x, int y, int polygonWidth, int polygonHeight) {
    if (g_thpObject.unkA0 && g_thpObject.unkA4 && g_thpObject.unkE8) {
        THPGXYuv2RgbSetup(width, height);
        THPTextureSet* texture = g_thpObject.unkE8;
        THPGXYuv2RgbDraw(texture->ytexture, texture->utexture, texture->vtexture, x, y, g_thpObject.unk80Width,
                         g_thpObject.unk84, polygonWidth, polygonHeight);
        THPGXRestore();
        return (g_thpObject.unkE8->frameNumber + g_thpObject.unkC0) % g_thpObject.unk50;
    }
    return -1;
}

BOOL THPPlayerGetVideoInfo(void* info) {
    if (g_thpObject.unkA0) {
        memcpy(info, &g_thpObject.unk80Width, 12);
        return TRUE;
    }
    return FALSE;
}

BOOL THPPlayerGetAudioInfo(void* info) {
    if (g_thpObject.unkA0) {
        memcpy(info, &g_thpObject.unk8C, 16);
        return TRUE;
    }
    return FALSE;
}

u32 THPPlayerGetTotalFrame() {
    if (g_thpObject.unkA0) {
        return g_thpObject.unk50;
    }
    return 0;
}

s32 THPPlayerGetState() {
    return g_thpObject.unkA4;
}

void THPPlayerDrawDone() {
    GXDrawDone();
    if (lbl_805A01F8->unk0) {
        while (true) {
            OSMessage message;
            void* texture;
            if (OSReceiveMessage(&lbl_805A01F8->unk7C0, &message, 0) == TRUE) {
                texture = message;
            } else {
                texture = NULL;
            }
            if (!texture) {
                break;
            }
            PushFreeTextureSet(texture);
        }
    }
}

// HYPOTHESIS: acquires the voices (two for stereo) that play the audio of the movie, points them at the looping stream
// buffers and fills those once.
BOOL StreamInit() {
    AXPBADDR address;
    u32 size = THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f)) * 2;
    lbl_805A01F8->unk7F8 = AXAcquireVoice(AX_PRIORITY_MAX, NULL, 0);
    if (!lbl_805A01F8->unk7F8) {
        return FALSE;
    }
    if (g_thpObject.unk8C == 2) {
        MIXInitChannel(lbl_805A01F8->unk7F8, 0, 0, -904, -904, -904, 0, 127, 0);
    } else {
        MIXInitChannel(lbl_805A01F8->unk7F8, 0, 0, -904, -904, -904, 64, 127, 0);
    }
    void* buffer = OSCachedToPhysical(lbl_805A01F8->unk800);
    u32 start = (u32)buffer >> 1;
    u32 end = (((u32)buffer + size) >> 1) - 1;
    address.loopFlag = 1;
    address.format = 10;
    address.loopAddressHi = start >> 16;
    address.loopAddressLo = start & 0xFFFF;
    address.endAddressHi = end >> 16;
    address.endAddressLo = end & 0xFFFF;
    address.currentAddressHi = start >> 16;
    address.currentAddressLo = start & 0xFFFF;
    AXSetVoiceAddr(lbl_805A01F8->unk7F8, &address);
    if (g_thpObject.unk90 == AX_SAMPLE_RATE) {
        AXSetVoiceSrcType(lbl_805A01F8->unk7F8, 0);
    } else {
        AXSetVoiceSrcType(lbl_805A01F8->unk7F8, 3);
        AXSetVoiceSrcRatio(lbl_805A01F8->unk7F8, g_thpObject.unk90 / 32000.0);
    }
    if (g_thpObject.unk8C == 2) {
        lbl_805A01F8->unk7FC = AXAcquireVoice(AX_PRIORITY_MAX, NULL, 0);
        if (!lbl_805A01F8->unk7FC) {
            MIXReleaseChannel(lbl_805A01F8->unk7F8);
            AXFreeVoice(lbl_805A01F8->unk7F8);
            lbl_805A01F8->unk7F8 = NULL;
            return FALSE;
        }
        MIXInitChannel(lbl_805A01F8->unk7FC, 0, 0, -904, -904, -904, 127, 127, 0);
        buffer = OSCachedToPhysical(lbl_805A01F8->unk804);
        start = (u32)buffer >> 1;
        end = (((u32)buffer + size) >> 1) - 1;
        address.loopFlag = 1;
        address.format = 10;
        address.loopAddressHi = start >> 16;
        address.loopAddressLo = start & 0xFFFF;
        address.endAddressHi = end >> 16;
        address.endAddressLo = end & 0xFFFF;
        address.currentAddressHi = start >> 16;
        address.currentAddressLo = start & 0xFFFF;
        AXSetVoiceAddr(lbl_805A01F8->unk7FC, &address);
        if (g_thpObject.unk90 == AX_SAMPLE_RATE) {
            AXSetVoiceSrcType(lbl_805A01F8->unk7FC, 0);
        } else {
            AXSetVoiceSrcType(lbl_805A01F8->unk7FC, 3);
            AXSetVoiceSrcRatio(lbl_805A01F8->unk7FC, g_thpObject.unk90 / 32000.0);
        }
    }
    lbl_805A01F8->unk830 = 0;
    lbl_805A01F8->unk834 = 0;
    lbl_805A01F8->unk840 = 0;
    lbl_805A01F8->unk848 = 0;
    if (g_thpObject.unk8C == 2) {
        FillStreamBuffer(lbl_805A01F8->unk800, lbl_805A01F8->unk804, size / 2);
        DCFlushRange(lbl_805A01F8->unk800, size);
        DCFlushRange(lbl_805A01F8->unk804, size);
    } else {
        FillStreamBuffer(lbl_805A01F8->unk800, NULL, size / 2);
        DCFlushRange(lbl_805A01F8->unk800, size);
    }
    lbl_805A01F8->unk838 = (u32)OSCachedToPhysical(lbl_805A01F8->unk800) >> 1;
    return TRUE;
}

// HYPOTHESIS: moves the samples that were not played yet to the start of the stream buffers and fills the rest.
void StreamReInit() {
    s32 i;
    u32 bytes;
    u32 played;
    u32 filled;
    u32 size = THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f));
    if (lbl_805A01F8->unk840 == lbl_805A01F8->unk848) {
        lbl_805A01F8->unk848 = 0;
        if (g_thpObject.unk8C == 2) {
            FillStreamBuffer(lbl_805A01F8->unk800, lbl_805A01F8->unk804, size);
        } else {
            FillStreamBuffer(lbl_805A01F8->unk800, NULL, size);
        }
    } else {
        played = lbl_805A01F8->unk840 % size;
        filled = lbl_805A01F8->unk848 % size;
        if (filled == 0) {
            filled = size;
        }
        if (played < filled) {
            memcpy(lbl_805A01F8->unk800, lbl_805A01F8->unk800 + played, bytes = (filled - played) * 2);
            if (g_thpObject.unk8C == 2) {
                memcpy(lbl_805A01F8->unk804, lbl_805A01F8->unk804 + played, bytes);
            }
            for (i = lbl_805A01F8->unk830; i != lbl_805A01F8->unk834;) {
                lbl_805A01F8->unk808[i] = lbl_805A01F8->unk808[i] % size - played;
                i++;
                if (i >= 5) {
                    i = 0;
                }
            }
            u32 samples = size - bytes / 2;
            s16* right = lbl_805A01F8->unk800 + bytes / 2;
            lbl_805A01F8->unk848 = size - samples;
            if (g_thpObject.unk8C == 2) {
                FillStreamBuffer(right, lbl_805A01F8->unk804 + bytes / 2, samples);
            } else {
                FillStreamBuffer(right, NULL, samples);
            }
        } else {
            memcpy(lbl_805A01F8->unk20, lbl_805A01F8->unk800, size / 4);
            bytes = (size - played) * 2;
            memcpy(lbl_805A01F8->unk800, lbl_805A01F8->unk800 + played, bytes);
            memcpy(lbl_805A01F8->unk800 + bytes / 2, lbl_805A01F8->unk20, size / 4);
            if (g_thpObject.unk8C == 2) {
                memcpy(lbl_805A01F8->unk20, lbl_805A01F8->unk804, size / 4);
                memcpy(lbl_805A01F8->unk804, lbl_805A01F8->unk804 + played, bytes);
                memcpy(lbl_805A01F8->unk804 + bytes / 2, lbl_805A01F8->unk20, size / 4);
            }
            for (i = lbl_805A01F8->unk830; i != lbl_805A01F8->unk834;) {
                u64 stamp = lbl_805A01F8->unk808[i] % size;
                if (stamp > size / 2) {
                    lbl_805A01F8->unk808[i] = stamp - played;
                } else {
                    lbl_805A01F8->unk808[i] = stamp + (size - played);
                }
                i++;
                if (i >= 5) {
                    i = 0;
                }
            }
            u32 samples = played - filled;
            s16* right = lbl_805A01F8->unk800 + size - played + filled;
            lbl_805A01F8->unk848 = size - samples;
            if (g_thpObject.unk8C == 2) {
                FillStreamBuffer(right, lbl_805A01F8->unk804 + size - played + filled, samples);
            } else {
                FillStreamBuffer(right, NULL, samples);
            }
        }
    }
    lbl_805A01F8->unk840 = 0;
    if (g_thpObject.unk8C == 2) {
        DCFlushRange(lbl_805A01F8->unk804, size * 2);
        AXSetVoiceCurrentAddr(lbl_805A01F8->unk7FC, (u32)OSCachedToPhysical(lbl_805A01F8->unk804) >> 1);
    }
    DCFlushRange(lbl_805A01F8->unk800, size * 2);
    AXSetVoiceCurrentAddr(lbl_805A01F8->unk7F8, (u32)OSCachedToPhysical(lbl_805A01F8->unk800) >> 1);
    lbl_805A01F8->unk838 = (u32)OSCachedToPhysical(lbl_805A01F8->unk800) >> 1;
}

// HYPOTHESIS: copies up to count samples out of the current audio buffer. The status is 0 when the buffer holds more, 1
// when it was used up and 2 when no decoded buffer is ready.
u32 GetAudioSample(s16* right, s16* left, u32 count, s32* status) {
    u32 sampleNum;
    if (g_thpObject.curAudioBuffer == NULL) {
        if ((g_thpObject.curAudioBuffer = (THPAudioBuffer*)PopDecodedAudioBuffer(0)) == NULL) {
            *status = 2;
            return 0;
        }
    }
    if (g_thpObject.curAudioBuffer->validSample) {
        if (g_thpObject.curAudioBuffer->validSample >= count) {
            sampleNum = count;
        } else {
            sampleNum = g_thpObject.curAudioBuffer->validSample;
        }
        s16* src = g_thpObject.curAudioBuffer->curPtr;
        if (left == NULL) {
            for (u32 i = 0; i < sampleNum; i++) {
                *right = src[1];
                right++;
                src += 2;
            }
        } else {
            for (u32 i = 0; i < sampleNum; i++) {
                *left = src[0];
                left++;
                *right = src[1];
                right++;
                src += 2;
            }
        }
        g_thpObject.curAudioBuffer->validSample -= sampleNum;
        g_thpObject.curAudioBuffer->curPtr = src;
        if (g_thpObject.curAudioBuffer->validSample == 0) {
            PushFreeAudioBuffer(g_thpObject.curAudioBuffer);
            g_thpObject.curAudioBuffer = NULL;
            *status = 1;
        } else {
            *status = 0;
        }
    }
    return sampleNum;
}

void FillStreamBuffer(s16* right, s16* left, u32 count) {
    u64 total = lbl_805A01F8->unk848;
    u32 remaining = count;
    s16* rightCursor = right;
    s16* leftCursor = left;
    while (true) {
        s32 status;
        u32 copied = GetAudioSample(rightCursor, leftCursor, remaining, &status);
        total += copied;
        if (status == 0) {
            break;
        }
        if (status == 1) {
            remaining -= copied;
            rightCursor += copied;
            if (leftCursor) {
                leftCursor += copied;
            }
            s32& index = lbl_805A01F8->unk834;
            lbl_805A01F8->unk808[index] = total;
            ++index;
            if (lbl_805A01F8->unk834 >= 5) {
                lbl_805A01F8->unk834 = 0;
            }
        } else {
            memset(rightCursor, 0, remaining * sizeof(s16));
            if (leftCursor) {
                memset(leftCursor, 0, remaining * sizeof(s16));
            }
            break;
        }
    }
    lbl_805A01F8->unk848 += count;
}

// HYPOTHESIS: the audio frame callback. It counts the samples that the voice has played, retires the audio buffers that
// ended and refills the half of the stream buffers that the voice has left.
void THPPlayerStreamUpdate() {
    u32 samples;
    s16* right;
    s16* left;
    u32 length;
    if (lbl_805A01F8 && lbl_805A01F8->unk0) {
        if ((g_thpObject.unkA5 == 2) & (lbl_805A01F8->unk7F8 || lbl_805A01F8->unk7FC)) {
            u32 size = THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f));
            u32 current = (lbl_805A01F8->unk7F8->pb.addr.currentAddressHi << 16) |
                          lbl_805A01F8->unk7F8->pb.addr.currentAddressLo;
            u32 last = lbl_805A01F8->unk838;
            u32 played;
            if (current >= last) {
                played = current - last;
            } else {
                u32 start = (u32)OSCachedToPhysical(lbl_805A01F8->unk800) >> 1;
                played = start + size - last;
                played += current - start;
            }
            lbl_805A01F8->unk840 += played;
            u64 total = lbl_805A01F8->unk840;
            while (lbl_805A01F8->unk830 != lbl_805A01F8->unk834) {
                if (total < lbl_805A01F8->unk808[lbl_805A01F8->unk830]) {
                    break;
                }
                lbl_805A01F8->unk830++;
                if (lbl_805A01F8->unk830 >= 5) {
                    lbl_805A01F8->unk830 = 0;
                }
                g_thpObject.unkE4++;
            }
            u32 start = (u32)OSCachedToPhysical(lbl_805A01F8->unk800) >> 1;
            u32 middle = start + size / 2;
            if (current < lbl_805A01F8->unk838) {
                u32 bytes = THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f));
                samples = bytes / 2;
                right = lbl_805A01F8->unk800 + bytes / 2;
                left = lbl_805A01F8->unk804 + bytes / 2;
                if (g_thpObject.unk8C == 2) {
                    FillStreamBuffer(right, left, samples);
                    length = samples * 2;
                    DCFlushRange(right, length);
                    DCFlushRange(left, length);
                } else {
                    FillStreamBuffer(right, NULL, samples);
                    DCFlushRange(right, samples * 2);
                }
            }
            if (current >= middle && lbl_805A01F8->unk838 < middle) {
                s16* leftStart;
                s16* rightStart;
                samples = THP_ROUNDUP32((u32)(0.5f + (f32)(g_thpObject.unk90 * 0x28) / 1000.0f)) / 2;
                rightStart = lbl_805A01F8->unk800;
                leftStart = lbl_805A01F8->unk804;
                if (g_thpObject.unk8C == 2) {
                    FillStreamBuffer(rightStart, leftStart, samples);
                    length = samples * 2;
                    DCFlushRange(rightStart, length);
                    DCFlushRange(leftStart, length);
                } else {
                    FillStreamBuffer(rightStart, NULL, samples);
                    DCFlushRange(rightStart, samples * 2);
                }
            }
            lbl_805A01F8->unk838 = current;
        }
    }
}

void THPPlayerGetStreamAXPB(_AXVPB** right, _AXVPB** left) {
    *right = lbl_805A01F8->unk7F8;
    *left = lbl_805A01F8->unk7FC;
}
