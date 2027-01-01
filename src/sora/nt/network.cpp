#define NT_SHARED_SYNC_LAYOUT
#define MU_NAME_CPP // BYTES: the null m_next of the return status callback base
#include <revolution/OS/OSMutex.h>
#include <nt/nt_offline.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <ip/ip_switch.h>
#include <nt/network.h>
#include <nt/nt_match.h>
#include <nt/nt_net_report.h>
#include <nt/nt_report.h>
#include <nt/nt_send.h>
#include <nt/nt_tr.h>
#include <gf/gf_callback.h>
#include <gf/gf_shutdown_manager.h>
#include <gf/gf_system_callback.h>
#include <gf/gf_trigger_callback.h>
#include <string.h>
#include <types.h>

extern const char lbl_8045F3E0[];
extern const char lbl_8045F280[];
extern const char lbl_8045F490[];
extern u8 lbl_805A0414;
extern NtMatching* lbl_805A0434;
extern u8 lbl_805A03E4;
extern u16 lbl_805A040A;
// The constructor and create of NtMatching, by symbol name until include/nt/nt_match.h (in an open pull request) can declare them.
extern "C" void* __ct__10NtMatchingFv(void* matching);
extern "C" void create__10NtMatchingFb(NtMatching* matching, bool restart);
extern "C" void decodeCmd__4NtTrFUcPUcl(u8 aid, u8* buffer, s32 size); // NtTr::decodeCmd; include/nt/nt_tr.h is in the same pull request

// Starts the end of the network when the game resets.
// HYPOTHESIS: a gfTriggerCallback, like the other callback of the shutdown manager (gfHomeMenu). The static initialiser
// has the trace of an inlined constructor between gfCallBack's and this one.
class ntResetCallback : public gfTriggerCallback {
public:
    virtual void userProc() {
        Network* network = &g_Network;
        if (network != NULL) {
            if (gUnk805a03d8 == 0) {
                network->unk14 = 2;
                return;
            }
            network->unk14 = 0;
            if (ipSwitch::getInstance()->m_source != 1) {
                network->unk18 = 1;
                return;
            }
            network->unk18 = 30;
            network->m_shared->ntRequestExit(0x65);
        }
    }
    virtual ~ntResetCallback() { }
};

// Tells the shutdown manager when the network has ended.
class ntReturnStatusCallback : public gfReturnStatusCallback {
public:
    virtual bool returnStatus() const {
        Network* network = &g_Network;
        if (network == NULL) {
            return true;
        }
        if (!NtBase::isMatchStatusOnline()) {
            return true;
        }
        switch (network->unk14) {
        case 0:
            if (ipSwitch::getInstance()->m_source == 1) {
                if (--network->unk18 > 0) {
                    return false;
                }
            }
            netReport(lbl_8045F490);
            network->disconnectAll(false);
            network->unk14 = 1;
            network->unk18 = 3;
        case 1:
            if (--network->unk18 > 0) {
                return false;
            }
            network->unk14 = 2;
        }
        return true;
    }
};

class ntShutdown : public gfReturnStatusCallback {
public:
    virtual bool returnStatus() const;
};

Network* lbl_805A03B0;
bool s_isShutdownRegistered; // HYPOTHESIS: name; the two callbacks are registered once
Network g_Network;
ntResetCallback s_resetCallback;
ntReturnStatusCallback s_returnStatusCallback;

Network::~Network() {
}

static inline NtMatching* newMatching() {
    void* matching = operator new(0x3558, Heaps::Network);
    if (matching != NULL) {
        matching = __ct__10NtMatchingFv(matching);
    }
    return static_cast<NtMatching*>(matching);
}

// HYPOTHESIS: a 32-character key and its end.
static inline void setMatchingKey(NtMatching* matching, const char* key) {
    matching->_pad33CF[0x20] = 0;
    matching->_pad33CF[0] = 0;
    strncpy(reinterpret_cast<char*>(matching->_pad33CF), key, 0x20);
}

void Network::create(bool restart) {
    NtBase::clearWork();
    if (m_userData == NULL) {
        m_report = new (Heaps::Network) NtReport;
        m_report->createWork();
        if (!s_isShutdownRegistered) {
            s_isShutdownRegistered = true;
            g_gfShutdownManager.unk4.add(&s_resetCallback);
            g_gfShutdownManager.unk8.add(&s_returnStatusCallback);
            unk18 = 0;
        }
    }
    lbl_805A03B0 = &g_Network;
    m_restart = false;
    if (gUnk805a03d8 != 0) {
        netReport("Network env already created\n");
        return;
    }
    m_matching = newMatching();
    create__10NtMatchingFb(m_matching, restart);
    m_shared = new (Heaps::Network) NtShared;
    m_shared->create(lbl_805A040A);
    m_tr = new (Heaps::Network) NtTr;
    m_tr->create();
    m_shared->m_decodeCallback = decodeCmd__4NtTrFUcPUcl;
    setMatchingKey(lbl_805A0434, "SbxDef7C26 ");
    resetMatching();
    gUnk805a03d8 = 2;
}

void Network::resetMatching() {
    if (gUnk805a03d8 != 3) {
        netReport("ネットワーク状態がオンラインではありません\n");
        return;
    }
    g_NtSend->clearSendBuffer();
    m_matching->resetWork();
    m_tr->init(false);
    m_shared->init();
}

int Network::startMatching(int mode, int maxNodes, int minNodes) {
    if (gUnk805a03d8 != 3) {
        netReport(lbl_8045F280, gUnk805a03d8);
        return 0;
    }
    unk1C = mode;
    unk20 = maxNodes;
    unk24 = minNodes;
    resetMatching();
    lbl_805A0434->startMatching(mode, maxNodes, minNodes);
    gUnk805a03d8 = 4;
    return 1;
}

bool ntShutdown::returnStatus() const {
    netReport(lbl_8045F3E0);
    return true;
}

bool Network::retryMatching(int arg1, int arg2) {
    if (gUnk805a03d8 != 3) {
        netReport(lbl_8045F280, gUnk805a03d8);
        return false;
    }
    g_NtAIDBitmap = 0;
    lbl_805A0414 = 0;
    lbl_8059E742 = 0xFF;
    lbl_8059E745 = 0xFF;
    unk1C = arg1;
    unk20 = arg2;
    unk24 = 0;
    lbl_805A0434->retryMatching(arg1, arg2);
    gUnk805a03d8 = 4;
    return true;
}

void Network::alarmCallback(Network* network) {
    if (gUnk805a03d8 != 0 && lbl_805A03E4 == 1) {
        OSResumeThread(&lbl_805A0434->unkA0);
    }
}

void Network::shutdown() {
    netReport("Network::shutdown\n");
    gUnk805a03d8 = 7;
    m_matching->shutdown();
}

namespace jj_80146574 {

class Class_8042B6D0 {
public:
    virtual void fn_8004805C(int);
};

struct NetworkWork : NtBase {
    u8 pad8[0x33F4 - 8];
    u8 unk33F4;
};

struct NetworkContext {
    u8 pad0[0x30];
    NetworkWork* work30;
    NtBase* work34;
    NtBase* work38;
    NtReport* work3C;
};

extern "C" char lbl_8045F244[];
extern "C" char lbl_8045F260[];

extern "C" void fn_80149EF8(NetworkWork*);
extern "C" void fn_80143C44(NtBase*);

// TODO: clean up, give variables real names
extern "C" void fn_80146574(NetworkContext* self) {
    if (gUnk805a03d8 == 0) {
        netReport(lbl_8045F244);
        return;
    }
    netReport(lbl_8045F260);
    ntFriendInfo* info = ntFriendInfo::getInstance();
    (*(u8**)info)[0x577] = 2;
    self->work30->unk33F4 = 1;
    fn_80149EF8(self->work30);
    if (self->work30 != 0) {
        reinterpret_cast<Class_8042B6D0*>(self->work30)->fn_8004805C(1);
    }
    self->work30 = 0;
    fn_80143C44(self->work38);
    if (self->work38 != 0) {
        reinterpret_cast<Class_8042B6D0*>(self->work38)->fn_8004805C(1);
    }
    self->work38 = 0;
    reinterpret_cast<NtShared*>(self->work34)->destroy();
    if (self->work34 != 0) {
        reinterpret_cast<Class_8042B6D0*>(self->work34)->fn_8004805C(1);
    }
    self->work34 = 0;
    self->work3C->destroyWork();
    if (self->work3C != 0) {
        reinterpret_cast<Class_8042B6D0*>(self->work3C)->fn_8004805C(1);
    }
    self->work3C = 0;
    gUnk805a03d8 = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_80146950 {

extern "C" {
extern "C" OSMutex lbl_8049EC30;
extern "C" char lbl_8045F1D8[];
extern "C" int gUnk805a03d8;
extern "C" int g_NtMatchingStatus;
extern "C" int lbl_805A03E8;
extern "C" void* lbl_805A0434;
extern "C" void* g_muWifiInterfaceTask;

s32 fn_801DEDC4(OSMutex* m);
void fn_8014A828(void* param);
int fn_80149910(void* p);
void fn_80146574(void* p);
void fn_8004A914(void* p, int v);
void* getInstance__8ipSwitchFv(void);
void netReport__FPCce(const char*, ...);
void fn_800C8F68(const char*, ...);
void fn_800CD340(void* p);
unsigned char fn_800C851C(void);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_80146950(void* arg0) {
    char* base = lbl_8045F1D8;
    if (gUnk805a03d8 != 0 && fn_801DEDC4(&lbl_8049EC30) != 0) {
        fn_8014A828(lbl_805A0434);
        if (lbl_805A03E8 != 0 && *(int*)getInstance__8ipSwitchFv() == 1) {
            fn_8004A914(getInstance__8ipSwitchFv(), 0);
        }
        switch (gUnk805a03d8) {
        case 2:
            if (g_NtMatchingStatus >= 5) gUnk805a03d8 = 3;
            break;
        case 4: {
            static_cast<NtMatching*>(static_cast<void*>(lbl_805A0434))->watchTask();
            g_NtShared->task();
            if (lbl_805A03E8 == 0) {
                char* addr = (char*)lbl_805A0434 + 0x34ac;
                unsigned char c = *addr;
                *addr = c & 0xFFFFFF00;
                if (c != 0) {
                    netReport__FPCce(base + 0x1a0);
                    static_cast<Network*>(arg0)->disconnectAll(true);
                }
            }
            break;
        }
        case 6: {
            static_cast<NtMatching*>(static_cast<void*>(lbl_805A0434))->watchTask();
            g_NtShared->task();
            if (lbl_805A03E8 == 0 && g_NtMatchingStatus == 5) {
                gUnk805a03d8 = 3;
                netReport__FPCce(base + 0x1b4);
                fn_800C8F68(base + 0x1c8);
                if (*(unsigned char*)((char*)arg0 + 0x28) != 0) {
                    *(unsigned char*)((char*)arg0 + 0x28) = 0;
                    netReport__FPCce(base + 0x1dc);
                    *(int*)((char*)arg0 + 0x2c) = 0x78;
                    gUnk805a03d8 = 5;
                } else {
                    char* task = (char*)g_muWifiInterfaceTask;
                    unsigned char idx = fn_800C851C();
                    if (idx == 0xFF) idx = 4;
                    char* q = task + idx * 0x218;
                    q[0xc5] = 0;
                }
            }
            break;
        }
        case 5: {
            int v = *(int*)((char*)arg0 + 0x2c) - 1;
            *(int*)((char*)arg0 + 0x2c) = v;
            if (v <= 0) {
                fn_800C8F68(base + 0x1ec);
                gUnk805a03d8 = 3;
                fn_800CD340(g_muWifiInterfaceTask);
            }
            break;
        }
        case 7:
            if (fn_80149910(lbl_805A0434) != 0) {
                fn_80146574(arg0);
                gUnk805a03d8 = 0;
            }
            break;
        }
        OSUnlockMutex(&lbl_8049EC30);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_801462B8 {
typedef signed short s16;
extern "C" s16 lbl_805A040A;

extern "C" {
void setLocalDataSize__7NetworkFUs(int unused, s16 arg1) {
    lbl_805A040A = arg1;
}
}
}

// TODO: clean up, give variables real names
namespace jj_80146878 {
extern "C" {
extern "C" int gUnk805a03d8;
extern "C" void* g_muWifiInterfaceTask;
extern "C" char lbl_8045F2B8[];
extern "C" char lbl_8045F2F0[];
extern "C" int lbl_805A0434;
void netReport__FPCce(const char*, ...);
int fn_80149644(char* self);
void fn_80146950(void* arg0);
}

extern "C" int disconnectAll__7NetworkFb(void* arg0, int arg1) {
    int value = gUnk805a03d8;
    if (value < 3 || value >= 7) {
        netReport__FPCce(lbl_8045F2B8);
        return 0;
    }
    if (value == 6) {
        netReport__FPCce(lbl_8045F2F0, *(unsigned char*)((char*)arg0 + 0x28));
        if (arg1 == 0) {
            *(unsigned char*)((char*)arg0 + 0x28) = 0;
        }
        return 0;
    }
    *(unsigned char*)((char*)arg0 + 0x28) = (unsigned char)arg1;
    int* p = (int*)((char*)g_muWifiInterfaceTask + 0xfcc);
    *p &= 0x00FFFFFF;
    fn_80149644((char*)lbl_805A0434);
    if (gUnk805a03d8 != 4) {
        return 1;
    }
    gUnk805a03d8 = 6;
    fn_80146950(arg0);
    return 1;
}
}

