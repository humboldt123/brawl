#include <gf/gf_thread.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_crypto_aes.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <nt/nt_etc_watching.h>
#include <nt/nt_net_report.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_upload_eval.h>
#include <nt/nt_offline.h>
#include <ip/ip_switch.h>
#include <mt/mt_prng.h>
#include <revolution/DWC/dwc_nastime.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <types.h>

nteWatching::nteWatching(Heaps::HeapType heap) : gfThread(this, 0xF, 0x2000, Heaps::Thread) {
    m_unk348 = 0;
    m_unk34C = 0;
    m_unk358 = 0;
    m_unk350 = 0x64;
    m_sbs = new (heap) nteSBS(1);
    m_sbs->unk50 = this;
    m_sbs->unk4C = this;
    m_heap = heap;
    m_unk398 = 0;
    m_unk38C = 0;
    m_unk390 = 0;
    m_crypto = NULL;
}

nteWatching::~nteWatching() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (!terminated) {
        m_unk398 = 1;
        OSResumeThread(&m_thread);
        bool running;
        while (running = OSIsThreadTerminated(&m_thread) == true, !running) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    if (m_crypto != NULL) {
        delete m_crypto;
        m_crypto = NULL;
    }
    netReport("SBS\x82\xCC\x89\xF0\x95\xFA\n");
    m_sbs->exit();
}

// _storeData is still the extern "C" fn_80156164 below.
extern "C" int fn_80156164(void* self, void* data);

// MATCH-ONLY: same test as nteSBS::isNowInProgress, repeated in one-expression form; calling the member does not
// give the original bytes in the wait loops of run(). HYPOTHESIS: the helper name.
static inline bool isSbsBusy(const nteSBS* sbs) {
    return sbs->unk40 == 1 || sbs->unk44 != 0;
}

// HYPOTHESIS: m_unk34C is the result (1 running, 0 done, 2 net error, 3 SBS error), m_unk350 the request
// (0 upload, 1 download, 0x64 none), m_unk388/m_unk390 the error flags with m_unk38C the error code, m_unk398 the
// abort request and m_unk384 the countdown in seconds; the strings name the steps.
void nteWatching::run() {
    m_unk34C = 1;
    if (m_unk398) {
        return;
    }
    m_unk388 = 0;
    m_unk390 = 0;
    s64 start = OSGetTime();

    DWCAccUserData* userData = ntFriendInfo::getInstance()->getUserData();
    if (!ntFriendInfo::getInstance()->isValid(userData)) {
        ntFriendInfo::getInstance()->resetData();
        userData = ntFriendInfo::getInstance()->getUserData();
    }

    netReport("\x1b[31m [startupSBS] \x1b[00m\n");
    if (!m_sbs->startupSBS(userData, "smashbrosxwii", "3AxIg4", 44)) {
        netReport("!!!startupSBS Failed \n");
        goto setResult;
    }

    netReport("\x1b[31m [startupSBS-Wait] \x1b[00m\n");
    while (!m_sbs->_fInitialized) {
        if (m_unk398) {
            goto finishSBS;
        }
        if (!isInTime(start)) {
            m_unk38C = 10204;
            m_unk390 = 1;
            goto finishSBS;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }

    if (m_unk350 == 0) {
        s32 winCount[50];
        netReport("\x1b[31m [Upload] \x1b[00m\n");
        if (m_crypto == NULL) {
            netReport("アップするデータが生成できないため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        if (!m_sbs->downloadWinCount(winCount)) {
            netReport("!!!downloadWinCount Failed \n");
            goto finishSBS;
        }
        netReport("SBS Upload-1\n");
        while (isSbsBusy(m_sbs)) {
            if (m_unk398) {
                goto finishSBS;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                goto finishSBS;
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
        netReport("SBS Upload-2\n");
        if (m_sbs->unk58 != 0) {
            netReport("各キャラ勝利数の取得に失敗したため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        netReport("SBS Upload-3\n");
        if (!_judgeUpload(winCount)) {
            netReport("評価が低いため、Uploadしませんでした\n");
            m_unk34C = 0;
            goto finishSBS;
        }
        netReport("SBS Upload-4\n");

        s32 kinds[4];
        int count = 0;
        int winner = 0;
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        for (int i = 0; i < 7; i++) {
            if (result->m_playersResultInfo[i].m_state <= 1) {
                kinds[count] = result->m_playersResultInfo[i].m_characterKind;
                if (result->m_playersResultInfo[i].m_rank == 0) {
                    winner = count;
                }
                count++;
            }
        }
        m_sbs->updateBattleInfo(winner, kinds[0], kinds[1], kinds[2], kinds[3], count);

        netReport("SBS Upload-5\n");
        if (m_sbs->upload(0, m_crypto->m_dst, m_crypto->m_dstSize)) {
            netReport("SBS Upload-6\n");
            while (isSbsBusy(m_sbs)) {
                if (m_unk398) {
                    goto finishSBS;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    goto finishSBS;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            netReport("SBS Upload-7\n");
            if (m_sbs->unk58 == 0) {
                m_unk34C = 0;
            }
        }
    } else if (m_unk350 == 1) {
        netReport("\x1b[31m [Download] \x1b[00m\n");
        bool stored = false;
        u8 tries = 0;
        void* buffer = NULL;
        while (!stored && tries <= 2) {
            DWCDate date;
            DWCTime time;
            OSCalendarTime calendar;

            buffer = gfHeapManager::alloc(m_heap, 0x4B400, 32);
            if (buffer == NULL) {
                netReport("バッファが確保できませんでした\n");
                break;
            }
            if (!m_sbs->download(buffer, 0x4B400, &date, &time)) {
                break;
            }
            while (isSbsBusy(m_sbs)) {
                if (m_unk398) {
                    break;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    break;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            if (m_unk398) {
                break;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                break;
            }
            if (m_sbs->unk58 != 0) {
                break;
            }

            gfCryptoAES crypto;
            crypto.m_freeDst = true;
            if (!crypto.decrypt(buffer, 0x4B400, m_heap)) {
                break;
            }
            while (!crypto.m_isDone) {
                if (m_unk398) {
                    break;
                }
                if (!isInTime(start)) {
                    m_unk38C = 10204;
                    m_unk390 = 1;
                    break;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            if (m_unk398) {
                break;
            }
            if (!isInTime(start)) {
                m_unk38C = 10204;
                m_unk390 = 1;
                break;
            }
            if (crypto.m_result != 0) {
                break;
            }

            gfHeapManager::free(buffer);
            buffer = NULL;

            OSTicksToCalendarTime(m_sbs->cnvTime(&date, &time), &calendar);
            netReport("配信時間： %04d年%02d月%02d日 %02d:%02d:%02d\n", calendar.year, calendar.month + 1, calendar.mday,
                      calendar.hour, calendar.min, calendar.sec);
            OSTicksToCalendarTime(m_sbs->getTime(), &calendar);
            netReport("現在時間： %04d年%02d月%02d日 %02d:%02d:%02d\n", calendar.year, calendar.month + 1, calendar.mday,
                      calendar.hour, calendar.min, calendar.sec);

            s64 delivered = m_sbs->cnvTime(&date, &time);
            s64 diff = m_sbs->getTime() - delivered;
            u16 countdown = 0;
            u16 elapsed = diff / OS_TIME_SPEED;
            if (elapsed <= 30) {
                countdown = 45 - elapsed;
            } else if (elapsed <= 60) {
                countdown = 75 - elapsed;
            }
            if (countdown >= 15 && countdown <= 45) {
                if (fn_80156164(this, crypto.m_dst)) {
                    m_unk384 = countdown;
                    stored = true;
                    m_unk34C = 0;
                    netReport("カウントダウン %d 秒\n", countdown);
                } else {
                    m_unk38C = 10203;
                    m_unk390 = 1;
                    break;
                }
            }
            tries++;
            if (!stored) {
                netReport("ちなみに失敗したカウントダウン時間 [%d]\n", countdown);
            }
        }
        if (!stored && !m_unk390) {
            m_unk38C = 10205;
            m_unk390 = 1;
        }
        if (buffer != NULL) {
            gfHeapManager::free(buffer);
        }
    }

finishSBS:
    netReport("\x1b[31m [finishSBS] \x1b[00m\n");
    if (m_sbs->isNowInProgress()) {
        m_sbs->cancel();
        while (isSbsBusy(m_sbs)) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    if (!m_sbs->finishSBS()) {
        OSReport("Fail finishSBS\n");
    }
    while (isSbsBusy(m_sbs)) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }

setResult:
    if (m_unk388 == 1 && m_unk34C == 1) {
        m_unk34C = 2;
    }
    if (m_unk390 == 1 && m_unk34C == 1) {
        m_unk34C = 3;
    }
    if (m_unk34C == 1) {
        if (m_unk350 == 1) {
            m_unk38C = 10203;
            m_unk34C = 3;
        } else {
            m_unk34C = 0;
        }
    }
    m_unk348 = 1;
    netReport("\x1b[31m [Termnated] \x1b[00m\n");
}

bool nteWatching::download() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (terminated) {
        return false;
    }
    if (m_unk350 != 0x64) {
        return false;
    }
    m_unk350 = 1;
    OSResumeThread(&m_thread);
    return true;
}

bool nteWatching::cancel() {
    bool terminated = OSIsThreadTerminated(&m_thread) == true;
    if (terminated) {
        return false;
    }
    if (m_unk350 == 0x64) {
        return false;
    }
    m_sbs->cancel();
    m_unk398 = 1;
    netReport("\x1b[31m [cancel] \x1b[00m\n");
    return true;
}

namespace jj_80155C50 {

extern "C" {
int fn_80155F54(void* self, void** out1, int* out2);
void* __ct__11gfCryptoAESFv();
void* __dt__11gfCryptoAESFv(void* self, int flag);
int encrypt__11gfCryptoAESFPCvUlQ25Heaps8HeapType(void* self, void* a, int b, int c);
void netReport__FPCce(const char* fmt, ...);
void* __nw__FUlQ25Heaps8HeapType(unsigned long size, int heap);
}

inline bool terminated(u8* thread) {
    return OSIsThreadTerminated((OSThread*)(thread + 8)) == 1;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int upload__11nteWatchingFv(void* arg0) {
    u8* self = (u8*)arg0;
    void* heap;
    int r;

    if (terminated(self)) {
        return 0;
    }
    if (*(int*)(self + 0x350) != 0x64) {
        return 0;
    }
    netReport__FPCce("nteWatching::upload()\n");
    if (*(void**)(self + 0x39c) == 0) {
        void* spC = 0;
        int sp8 = 0;
        if (fn_80155F54(self, &spC, &sp8) != 0) {
            heap = __nw__FUlQ25Heaps8HeapType(0x388, *(int*)(self + 0x354));
            if (heap != 0) {
                heap = __ct__11gfCryptoAESFv();
            }
            *(void**)(self + 0x39c) = heap;
            netReport__FPCce("nteWatching::upload() create gfCryptoAES %p\n", heap);
            heap = *(void**)(self + 0x39c);
            if (heap != 0) {
                *(u8*)((u8*)heap + 0x380) = 1;
                r = encrypt__11gfCryptoAESFPCvUlQ25Heaps8HeapType(*(void**)(self + 0x39c), spC, sp8, *(int*)(self + 0x354));
                if (r != 0) {
                    netReport__FPCce("nteWatching::upload() start encrypt pBuffer(%p), dwSizeFileData=%d, _nHeapType=%d\n", spC, sp8, *(int*)(self + 0x354));
                    while (*(u8*)((u8*)*(void**)(self + 0x39c) + 0x370) == 0) {
                        OSSleepTicks((*(u32*)0x800000F8 / 4) / 1000);
                    }
                }
                netReport__FPCce("nteWatching::upload() end encrypt\n");
                if (*(int*)((u8*)*(void**)(self + 0x39c) + 0x374) != 0) {
                    netReport__FPCce("nteWatching::upload() end encrypt faild!!!\n");
                    __dt__11gfCryptoAESFv(*(void**)(self + 0x39c), 1);
                    *(void**)(self + 0x39c) = 0;
                }
                if (spC != 0) {
                    gfHeapManager::free(spC);
                }
            }
        }
    }
    *(int*)(self + 0x350) = 0;
    OSResumeThread((OSThread*)(self + 8));
    return 1;
}
}

void nteWatching::showError(s32 kind, s32 code) {
    netReport("\x1b[31m nteWatching : Error = %d \x1b[00m\n");
    if (code == 6) {
        m_unk398 = 1;
    } else if (code == 7) {
        m_unk398 = 1;
    }
    if (kind != 0) {
        m_unk388 = 1;
    }
}

void nteWatching::notifySBSEndProc(s32 arg, s32 code) {
    s32 err = m_sbs->getErrorCode(code);
    if (err != 0) {
        m_unk38C = err;
        m_unk390 = 1;
        m_unk398 = 1;
    }
}

namespace jj_80155F54 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern "C" {
    void* getInstance__8ipSwitchFv(void);
    void netReport__FPCce(const char*, ...);
    void getBufferData__13ipKeyRecorderFPPvPUl(void*, void**, int*);
    void clearOnamae__13ipKeyRecorderFP14ipReplayHeader(int);
    u8 getUploadSizeLimit__9nteGlobalFv(void);
    void __ct__17nteFileDataReplayFQ25Heaps8HeapType(void*, int);
    void __dt__17nteFileDataReplayFv(void*, int);
    void setData__17nteFileDataReplayFPvUl(void*, int, int);
    void __ct__10nteSectionFv(void*);
    void __dt__10nteSectionFv(void*, int);
    void createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(void*, void*, u64, int, int, int);
    void __ct__7nteFileFQ25Heaps8HeapType(void*, int);
    void __dt__7nteFileFv(void*, int);
    void makeFile__7nteFileFPUc(void*, void*);
    int getData__10nteSectionFv(void*);
    int getDataFileSize__7nteFileFv(void*);
    int addSection__7nteFileFP14nteSectionData(void*, int);
    void* alloc__13gfHeapManagerFQ25Heaps8HeapTypeUll(int, int, int);
    u64 OSGetTime(void);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80155F54(void* arg0, void** arg1, int* arg2) {
    int spC = 0;
    int sp8 = 0;
    char sp10[8];
    char sp18[0x14];
    char sp2C[0xB4];
    u8* inst;
    u16 lim;
    int type;
    void* heap;

    inst = (u8*)getInstance__8ipSwitchFv();
    if (((u8*)*(void**)(inst + 0x18))[0x3B] != 0) {
        netReport__FPCce("KeyRecordバッファがオーバーフローしている\n");
        return 0;
    }
    inst = (u8*)getInstance__8ipSwitchFv();
    getBufferData__13ipKeyRecorderFPPvPUl(*(void**)(inst + 0x18), (void**)&spC, &sp8);
    clearOnamae__13ipKeyRecorderFP14ipReplayHeader(spC);
    lim = (u16)((u8)getUploadSizeLimit__9nteGlobalFv() * 0xE10 + 0x168);
    if (*(u16*)(*(u8**)(*(u8**)((u8*)getInstance__8ipSwitchFv() + 0x18) + 0x24) + 6) > lim) {
        netReport__FPCce("Uploadしていい限界を超えている\n");
        return 0;
    }
    __ct__17nteFileDataReplayFQ25Heaps8HeapType(sp18, 0x2A);
    setData__17nteFileDataReplayFPvUl(sp18, spC, sp8);
    __ct__10nteSectionFv(sp10);
    {
        u64 t = OSGetTime();
        createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(sp10, sp18, t, 0x2A, 0, 0);
    }
    __ct__7nteFileFQ25Heaps8HeapType(sp2C, 0x2A);
    if (addSection__7nteFileFP14nteSectionData(sp2C, getData__10nteSectionFv(sp10)) == 0) {
        netReport__FPCce("ファイルの生成に失敗\n");
        __dt__7nteFileFv(sp2C, -1);
        __dt__10nteSectionFv(sp10, -1);
        __dt__17nteFileDataReplayFv(sp18, -1);
        return 0;
    }
    type = getDataFileSize__7nteFileFv(sp2C);
    heap = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUll(0x2A, type, 0x20);
    if (heap == 0) {
        netReport__FPCce("メモリがたんねぇ\n");
        __dt__7nteFileFv(sp2C, -1);
        __dt__10nteSectionFv(sp10, -1);
        __dt__17nteFileDataReplayFv(sp18, -1);
        return 0;
    }
    makeFile__7nteFileFPUc(sp2C, heap);
    *arg2 = type;
    *arg1 = heap;
    __dt__7nteFileFv(sp2C, -1);
    __dt__10nteSectionFv(sp10, -1);
    __dt__17nteFileDataReplayFv(sp18, -1);
    return 1;
}
}

namespace jj_80156164 {
extern "C" {

struct SwObj {
    int type;
    int pad4;
    void** vt;
    int unkC;
    int unk10;
};

struct SwInst {
    char pad[0x18];
    int unk18;
};

struct Class_80454F64_base { char pad[0x8]; };
class Class_80454F64 : public Class_80454F64_base {
public:
    virtual void __dt__15cmPhotoCallBackFv(int);
};

struct Class_80461670_base { char pad[0x8]; };
class Class_80461670 : public Class_80461670_base {
public:
    virtual void __dt__18nteFileDataSettingFv();
};

struct Class_80461684_base { char pad[0x8]; };
class Class_80461684 : public Class_80461684_base {
public:
    virtual void __dt__16nteFileDataStageFv();
};

struct Class_80461698_base { char pad[0x8]; };
class Class_80461698 : public Class_80461698_base {
public:
    virtual void __dt__17nteFileDataReplayFv();
};

struct Class_804616AC_base { char pad[0x8]; };
class Class_804616AC : public Class_804616AC_base {
public:
    virtual void __dt__16nteFileDataPhotoFv();
};

struct Class_80466494_base { char pad[0x8]; };
class Class_80466494 : public Class_80466494_base {
public:
    virtual void __dt__Q34nw4r3g3d24ScnGroupExGatherSelectorFv();
};

struct Class_80466B80_base { char pad[0x8]; };
class Class_80466B80 : public Class_80466B80_base {
public:
    virtual void __dt__Q34nw4r3snd18SoundArchivePlayerFv();
};

struct Class_80466D44_base { char pad[0x8]; };
class Class_80466D44 : public Class_80466D44_base {
public:
    virtual void __dt__Q44nw4r3snd6detail5VoiceFv();
};

struct Class_80488350_base { char pad[0x8]; };
class Class_80488350 : public Class_80488350_base {
public:
    virtual void __dt__16hkNullContactMgrFv();
};

unsigned char getSections_Direct__7nteFileFPCUc(void*);
void* getSectionData_Direct__7nteFileFPUcUl(void*, int);
void __ct__10nteSectionFv(void*);
void __dt__10nteSectionFv(void*, int);
int setSection__10nteSectionFP14nteSectionData(void*, int);
SwObj* extractData__10nteSectionFQ25Heaps8HeapType(void*, int);
void* getInstance__8ipSwitchFv(void);
int setBufferData__13ipKeyRecorderFPCvUl(int, void*, int);
void netReport__FPCce(const char*, ...);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_80156164(void* self, void* arg1) {
    char buf[0x10];
    int q;
    SwObj* obj;
    unsigned int ok;
    int v;
    int a;
    int t;

    t = getSections_Direct__7nteFileFPCUc(arg1);
    if ((unsigned char)t != 1) {
        netReport__FPCce("大観戦のデータは１セクションで構成されているはずです sections=[%d]\n", t);
        return 0;
    }

    __ct__10nteSectionFv(buf);
    v = (int)getSectionData_Direct__7nteFileFPUcUl(arg1, 0);
    if (setSection__10nteSectionFP14nteSectionData(buf, v) == 0) {
        netReport__FPCce("\x1b[31mファイルのVersion,またはCRCが一致しません\x1b[00m\n");
        __dt__10nteSectionFv(buf, -1);
        return 0;
    }

    obj = extractData__10nteSectionFQ25Heaps8HeapType(buf, *(int*)((char*)self + 0x354));
    if (obj == 0) {
        netReport__FPCce("ファイルが変です\n");
        __dt__10nteSectionFv(buf, -1);
        return 0;
    }

    ok = 0;
    t = obj->type;
    if (t != 2) {
        netReport__FPCce("このデータは[%d]です。　　リプレイじゃない!!\n", t);
    } else {
        q = obj->unkC + 0x34;
        a = obj->unk10;
        {
            SwInst* inst = (SwInst*)getInstance__8ipSwitchFv();
            if (setBufferData__13ipKeyRecorderFPCvUl(inst->unk18, (void*)q, a) != 0) {
                ok = 1;
            } else {
                netReport__FPCce("ipSwitchにデータをセットできませんでした\n");
            }
        }

        if (ok == 1) {
            char* s = (char*)self;
            char* p = (char*)q + 0x18;
            unsigned char i;
            s[0x35C] = ((unsigned char)p[0x8] >> 2) & 0x3F;
            s[0x35D] = ((unsigned char)p[0x9] >> 2) & 7;
            *(unsigned short*)&s[0x35E] = *(unsigned short*)&p[0x1A];
            s[0x386] = p[0x13];

            for (i = 0; i < 7; i++) {
                s[0x360 + i] = p[0x98 + i * 0x5C];
                s[0x367 + i] = p[0x9E + i * 0x5C];
                s[0x36E + i] = p[0xA3 + i * 0x5C];
                s[0x375 + i] = p[0x99 + i * 0x5C];
                s[0x37C + i] = p[0x9A + i * 0x5C];
            }

            *(unsigned short*)&s[0x384] = 0;
        }
    }

    if (obj != 0) {
        ((Class_80454F64*)obj)->__dt__15cmPhotoCallBackFv(1);
    }

    __dt__10nteSectionFv(buf, -1);
    return ok;
}

}
}

// TODO: clean up, give variables real names
namespace jj_80157048 {
typedef unsigned char u8;
typedef int s32;

struct Slot {
    s32 key;
    s32 cnt;
};

// TODO: clean up, give variables real names
extern "C" s32 fn_80157048(s32 unused, u8* data) {
    Slot slots[7];
    s32 i;
    s32 idx;
    u8 key;
    s32* p;
    s32 val;

    for (i = 0; i < 7; i++) {
        slots[i].key = -1;
        slots[i].cnt = 0;
    }

    for (i = 0; i < 7; i++) {
        if (data[0x25] <= 1) {
            key = data[0x24];
            p = (s32*)&slots[0].key;
            for (idx = 0; idx < 7; idx++) {
                val = *p;
                if (val < 0) {
                    slots[idx].key = key;
                    slots[idx].cnt = 1;
                    break;
                } else if ((s32)key == val) {
                    slots[idx].cnt++;
                    break;
                }
                p += 2;
            }
        }
        data += 0x2AC;
    }

    s32 ret = 0;
    for (i = 0; i < 7; i++) {
        if (slots[i].key >= 0 && ret < slots[i].cnt) {
            ret = slots[idx].cnt;
        }
    }
    return ret;
}
}




extern "C" s32 fn_80157048(s32 unused, u8* data);

// Reads a big-endian mask of 64 bits.
static inline u64 readMask(const u8* p) {
    return ((u64)p[0] << 56) + ((u64)p[1] << 48) + ((u64)p[2] << 40) + ((u64)p[3] << 32) + ((u64)p[4] << 24) +
           ((u64)p[5] << 16) + ((u64)p[6] << 8) + (u64)p[7];
}
// The average of m_unk22C over the human players (state 0).
static inline int getHumanAverage(gmResultInfo* result, const int* hits) {
    int sum = 0;
    int humans = 0;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state == 0) {
            sum += hits[i];
            humans++;
        }
    }
    int average = 0;
    if (humans != 0) {
        average = sum / humans;
    }
    return average;
}

// Decides at random, from the server settings and the finished match, whether to upload it (map name
// nteWatching::_judgeUpload); winCount holds the server's win count of each character kind.
bool nteWatching::_judgeUpload(s32* winCount) {
    nteGlobal::setTryUpload(nteGlobal::getTryUpload() + 1);
    const nteUploadSetting* setting = reinterpret_cast<const nteUploadSetting*>(nteGlobal::getUploadSetting());

    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int chara;
    int players = 0;
    int humans = 0;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state == 0) {
            players++;
            humans++;
        } else if (result->m_playersResultInfo[i].m_state == 1) {
            players++;
        }
    }

    if (setting->m_rates.m_uploadRepeatedly == 0 && nteGlobal::getULCount() != 0) {
        return false;
    }

    if (setting->m_rates.m_checkCharaStage == 0) {
        netReport("Uploadしてはいけないキャラを無視します\n");
    } else {
        u64 stageMask;
        stageMask = readMask(setting->m_stageMask);
        u16 stage = result->m_stageKind;
        u32 bit = 1 << (stage - 32);
        if (stage < 32) {
            bit = 1 << stage;
        }
        if (stage < 32) {
            netReport("32 より小さいステージです\n");
            if (!(reinterpret_cast<u32*>(&stageMask)[1] & bit)) {
                netReport("Uploadしてはいけないステージでした\n");
                return false;
            }
        } else {
            netReport("32 より大きいステージです\n");
            if (!(reinterpret_cast<u32*>(&stageMask)[0] & bit)) {
                netReport("Uploadしてはいけないステージでした\n");
                return false;
            }
        }
        netReport("Uploadして良いステージです\n");

        u64 charaMask;
        charaMask = readMask(setting->m_charaMask);
        for (chara = 0; chara < 7; chara++) {
            if (result->m_playersResultInfo[chara].m_state <= 1) {
                u64 allowed = charaMask;
                allowed &= 1ULL << result->m_playersResultInfo[chara].m_characterKind;
                if (!allowed) {
                    netReport("Uploadしてはいけないキャラが含まれている mask %012llu cKind %d\n", charaMask,
                              result->m_playersResultInfo[chara].m_characterKind);
                    return false;
                }
            }
        }
    }

    int rate = setting->m_rates.m_serverLoadRate;
    if (rate <= randi(99)) {
        netReport("サーバ負荷対策に引っかかりました\n");
        return false;
    }

    switch (fn_80157048(reinterpret_cast<s32>(this), reinterpret_cast<u8*>(result))) {
    case 2:
        rate = setting->m_rates.m_overlapRate[0];
        break;
    case 3:
        rate = setting->m_rates.m_overlapRate[1];
        break;
    case 4:
        rate = setting->m_rates.m_overlapRate[2];
        break;
    default:
        rate = 100;
        break;
    }
    if (rate <= randi(99)) {
        netReport("キャラかぶり対策に引っかかりました\n");
        return false;
    }

    if (result->m_isTeams == 1) {
        rate = setting->m_rates.m_teamRate;
        if (rate <= randi(99)) {
            netReport("チームバトル対策に引っかかりました\n");
            return false;
        }
    }

    rate = 0;
    switch (players) {
    case 4:
        switch (humans) {
        case 4:
            rate = setting->m_rates.m_players4Rate[0];
            break;
        case 3:
            rate = setting->m_rates.m_players4Rate[1];
            break;
        case 2:
            rate = setting->m_rates.m_players4Rate[2];
            break;
        case 1:
            rate = setting->m_rates.m_players4Rate[3];
            break;
        }
        break;
    case 3:
        switch (humans) {
        case 3:
            rate = setting->m_rates.m_players3Rate[0];
            break;
        case 2:
            rate = setting->m_rates.m_players3Rate[1];
            break;
        case 1:
            rate = setting->m_rates.m_players3Rate[2];
            break;
        }
        break;
    case 2:
        switch (humans) {
        case 2:
            rate = setting->m_rates.m_players2Rate[0];
            break;
        case 1:
            rate = setting->m_rates.m_players2Rate[1];
            break;
        }
        break;
    }
    if (rate <= randi(99)) {
        netReport("プレーヤー対策に引っかかりました\n");
        netReport("プレーヤ数　%d/%d　　UL確率 %d%%\n", humans, players, rate);
        return false;
    }

    int correct;
    u32 total = 0;
    for (int i = 0; i < 46; i++) {
        total += winCount[i];
    }
    int average = total / 35;

    int winner = 0x3E;
    gmResultInfo* winResult = g_GameGlobal->m_resultInfo;
    for (int i = 0; i < 7; i++) {
        if (winResult->m_playersResultInfo[i].m_state <= 1 && winResult->m_playersResultInfo[i].m_rank == 0) {
            winner = winResult->m_playersResultInfo[i].m_characterKind;
            break;
        }
    }
    if (winner == 0x3E) {
        netReport("勝利キャラがわかりませんでした\n");
        return false;
    }

    // Characters with several forms count the wins of all of them.
    int wins = winCount[winner];
    switch (winner) {
    case 3:
    case 4:
        wins = winCount[3] + winCount[4];
        break;
    case 12:
    case 44:
        wins = winCount[12] + winCount[44];
        break;
    case 14:
    case 15:
        wins = winCount[14] + winCount[15];
        break;
    case 17:
    case 18:
        netReport("何で？(ポポとナナが勝利者として登録されている)\n");
    case 16:
        wins = winCount[16] + (winCount[17] + winCount[18]);
        break;
    case 23:
    case 45:
        wins = winCount[23] + winCount[45];
        break;
    case 29:
    case 31:
    case 33:
        wins = winCount[29] + winCount[31] + winCount[33];
        break;
    }

    int ratio = 0;
    if (average != 0) {
        ratio = wins * 100 / average;
    }
    if (ratio <= 20) {
        correct = setting->m_rates.m_winCorrect[10];
    } else if (ratio <= 40) {
        correct = setting->m_rates.m_winCorrect[9];
    } else if (ratio <= 60) {
        correct = setting->m_rates.m_winCorrect[8];
    } else if (ratio <= 80) {
        correct = setting->m_rates.m_winCorrect[7];
    } else if (ratio <= 100) {
        correct = setting->m_rates.m_winCorrect[6];
    } else if (ratio <= 120) {
        correct = setting->m_rates.m_winCorrect[5];
    } else if (ratio <= 140) {
        correct = setting->m_rates.m_winCorrect[4];
    } else if (ratio <= 160) {
        correct = setting->m_rates.m_winCorrect[3];
    } else if (ratio <= 180) {
        correct = setting->m_rates.m_winCorrect[2];
    } else if (ratio <= 200) {
        correct = setting->m_rates.m_winCorrect[1];
    } else {
        correct = setting->m_rates.m_winCorrect[0];
    }
    netReport("平均値%dに対する勝利回数の補正値(nCorrectValue)が %dでした\n", ratio, correct);

    int hitRate = 0;
    int hits[7];
    for (int i = 0; i < 7; i++) {
        hits[i] = result->m_playersResultInfo[i].m_unk22C;
    }
    int hitSum = 0;
    int hitHumans = 0;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state == 0) {
            hitSum += hits[i];
            hitHumans++;
        }
    }
    int hitAverage = 0;
    if (hitHumans != 0) {
        hitAverage = hitSum / hitHumans;
    }
    if (hitAverage >= setting->m_rates.m_hitThreshold[0]) {
        hitRate = correct + 100;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[1]) {
        hitRate = correct + 75;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[2]) {
        hitRate = correct + 50;
    } else if (hitAverage >= setting->m_rates.m_hitThreshold[3]) {
        hitRate = correct + 25;
    }
    netReport("Human合計はじき回数 %d / Human %d = 平均はじき回数 %d\n", hitSum, hitHumans, hitAverage);
    if (setting->m_rates.m_hitThreshold[0] == 0) {
        netReport("激しく動いている試合の評価を無視します\n");
    } else if (hitRate <= randi(99)) {
        netReport("激しく動いている試合判定で引っかかりました UL率 %d%%\n", hitRate);
        return false;
    }
    if (hitRate > 100) {
        hitRate = 100;
    }
    ipReplayHeader* header = ipSwitch::getInstance()->m_keyRecorder->m_buffer;
    header->m_uploadJudgeRate = hitRate;

    int eval = nteUpdateEvaluator::getInstance()->getUnk4();
    eval += nteUpdateEvaluator::getInstance()->getUnkC();
    if (players == 2) {
        netReport("対戦プレイヤー数が2\n");
        int sum2 = 0;
        int humans2 = 0;
        for (int i = 0; i < 7; i++) {
            if (result->m_playersResultInfo[i].m_state == 0) {
                sum2 += hits[i];
                humans2++;
            }
        }
        int average2 = 0;
        if (humans2 != 0) {
            average2 = sum2 / humans2;
        }
        if (average2 >= setting->m_rates.m_hitThreshold[0]) {
            eval += setting->m_rates.m_twoPlayerBonus[0];
        } else if (average2 >= setting->m_rates.m_hitThreshold[1]) {
            eval += setting->m_rates.m_twoPlayerBonus[1];
        } else if (average2 >= setting->m_rates.m_hitThreshold[2]) {
            eval += setting->m_rates.m_twoPlayerBonus[2];
        } else if (average2 >= setting->m_rates.m_hitThreshold[3]) {
            eval += setting->m_rates.m_twoPlayerBonus[3];
        }
    }

    bool noDamage = false;
    for (int i = 0; i < 7; i++) {
        if (result->m_playersResultInfo[i].m_state <= 1 && result->m_playersResultInfo[i].m_takeDamage == 0) {
            noDamage = true;
            break;
        }
    }
    if (noDamage) {
        eval -= setting->m_rates.m_noDamagePenalty;
    }

    nteUpdateEvaluator::getInstance()->DamagePostProcess();
    eval -= nteUpdateEvaluator::getInstance()->getUnk10();
    eval += correct;
    if (eval <= randi(99)) {
        netReport("良い試合展開ではなかった\n");
        netReport("UL確率 %d%%\n", eval);
        return false;
    }
    if (eval > 100) {
        eval = 100;
    }
    header = ipSwitch::getInstance()->m_keyRecorder->m_buffer;
    header->m_uploadRate = eval;
    netReport("良い試合展開でした %d\n", eval);
    nteGlobal::addULCount();
    nteGlobal::setUploaded(nteGlobal::getUploaded() + 1);
    return true;
}
