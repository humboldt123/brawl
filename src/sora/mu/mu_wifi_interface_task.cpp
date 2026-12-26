#define MU_WIFI_NETCOND_OUTLINE
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#define MU_SELCHAR_UNIT_DECLS
#include <types.h>

#include <mu/wifi/mu_wifi_interface.h>
#include <gf/gf_scene.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSMutex.h>
#include <stdio.h>
#include <nt/nt_net_report.h>
#include <nt/network.h>
#include <nt/nt_offline.h>
#include <nt/nt_tr.h>
#include <nt/nt_report.h>
#include <string.h>
#include <nt/nt_match.h>
#include <nt/nt_etc_global.h>
#include <ip/ip_switch.h>
#include <gm/gm_global.h>
#include <gm/gm_common.h>
#include <mt/mt_prng.h>
#include <sr/sr_revision.h>

extern u32 g_NtAIDBitmap;

extern "C" void fn_800CF22C(muWifiInterfaceTask* self);
extern "C" bool fn_800CD340(muWifiInterfaceTask* self);
extern "C" bool isCharUsable__6muMenuFiii(int kind);
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);
extern "C" int exchangeMuCharKindToGmCharacterKind__6muMenuFiii(int kind);
extern "C" bool fn_800526E4();
extern "C" void fn_8014BF68(NtMatching* matching, int zone);

struct muWifiInterfaceTaskFields {
    char pad0[0x44];
    s32 unk44;
    s8 unk48;
    char pad49[0x27];
    char unk70[0xF5A];
    u8 unkFCA;
    char padFCB[0x7D];
    s32 unk1048;
    s32 unk104C;
};

struct NetworkFields {
    char pad0[0x38];
    s32 unk38;
};

struct ntFriendInfoFields {
    char pad0[0x608];
    u8 unk608;
};

extern "C" void fn_80146574(Network* network);
extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int arg1, int arg2, int arg3, int arg4);
extern "C" bool fn_8014592C(void* tr);
extern "C" u64 fn_80052250();

extern void* lbl_805A02A0;
extern const muWifiErrorMsg lbl_80408488[];

extern u8 lbl_805A02A8;

// The report strings share one pool with the mode table (lbl_80457158). The char lbl_... arrays below are strings whose
// functions are not written yet or that the compiler pools in another place; they keep the later offsets right.

// The slot of an assigned player in the parent's info (NULL without a parent or before the assignment arrived).
static inline u8* findAssignedPlayerSlot(muWifiInterfaceTask* task, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &task->m_aidInfos[aid];
    }
    u8* slot;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        slot = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        slot = NULL;
    } else {
        slot = &info->unkE4[index].unk0;
    }
    return slot;
}

static inline u8 getAssignedPlayerKindAt(muWifiInterfaceTask* task, int index) {
    u8* slot = findAssignedPlayerSlot(task, index);
    if (slot == NULL) {
        return 3;
    }
    return *slot;
}

extern u32 g_NtAIDBitmap;

extern u8 lbl_805A0415;

extern int lbl_805A03E8;
extern int lbl_805A03F4;
extern mtRand lbl_805A0420;

// HYPOTHESIS: these one-argument calls use the same exported names as sq_lib.cpp.
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);
extern "C" int getNumCharColor__6muMenuFiii(int kind);

extern s32 lbl_805A03F0;

extern u32 g_NtAIDBitmap;

extern "C" void srand(unsigned int seed);

// muWifiInterfaceTask::startMatchingCommon (the map name); src/sora/mu/mu_wifi_interface_task.cpp calls it by this stand-in name.
extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int arg1, int arg2, int arg3, int arg4);

extern NtMatching* lbl_805A0434;
extern "C" bool fn_801474A0(NtMatching* matching, int index);

extern "C" void fn_8010F960(u8 stage, u8* arg1, u8* arg2, int arg3);
extern "C" void fn_80145B98(NtTr* tr, int arg1);
extern "C" bool fn_800D0AE0(muWifiInterfaceTask* self);
extern "C" void fn_800D0398(muWifiInterfaceTask* self);

extern "C" void netMinReport__FPCce(const char* fmt, ...);

// HYPOTHESIS: the low bit of the byte at 0x56 of the AID info marks the stage as not yet sent.
struct FlagByte {
    u8 unk0_b7 : 7;
    u8 unk0_b0 : 1;
};

extern "C" int fn_800CBCB0(muWifiInterfaceTask* task, int* detail);

extern "C" void fn_800C856C(muWifiInterfaceTask* self, u8 precache);

extern "C" void netMinReport__FPCce(const char* fmt, ...);

// HYPOTHESIS: the top five bits of the word at 0x7C of the AID info hold the wifi status.
struct WifiStatusWord {
    u32 unk0_b27 : 5;
    u32 unk0_b0 : 27;
};

// HYPOTHESIS: bit 1 of the byte at 0x56 of the AID info is a homerun-share flag.
struct FlagByteHomerun {
    u8 unk0_b7 : 1;
    u8 unk0_b6 : 1;
    u8 unk0_b0 : 6;
};

struct Slot8 {
    u8 unk0;
    u8 pad1[7];
};

// HYPOTHESIS: bit 6 of the own AID status tracks whether the matching word is below 0x40.
struct WifiRoomByte {
    u8 hi : 1;
    u8 room : 1;
    u8 lo : 6;
};

struct NtMatchingWord {
    char pad[0x3408];
    s32 value;
};

// HYPOTHESIS: the melee kind is the two-bit field shared with getSelCharMeleeKind.
struct MeleeKindBits {
    u8 unk4 : 4;
    u8 kind : 2;
    u8 unk0 : 2;
};

// HYPOTHESIS: the six-byte player entry of the rule packet (see Unk1000Rule::unkE); the field meaning follows the
// source fields in the select screen data.
struct RulePlayerEntry {
    u8 cpuRank;
    u8 characterKind;
    u8 colorFileNo;
    u8 teamNo;
    u16 handicap;
};

extern s32 g_NtMatchingStatus;
static inline s32 isNtMatchingConnecting() {
    s32 ret = 1;
    if (g_NtMatchingStatus != 7 && g_NtMatchingStatus > 8) {
        ret = 0;
    }
    return ret;
}

static inline muWifiAIDInfo* getParentOrMyAIDInfo(muWifiInterfaceTask* self) {
    muWifiAIDInfo* p;
    u8 pAid = Network::getParentAID();
    if (pAid == 0xFF) {
        p = NULL;
    } else {
        p = &self->m_aidInfos[pAid];
    }
    if (p == NULL) {
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        p = &self->m_aidInfos[myAid];
    }
    return p;
}

static inline bool muWifiIsAIDLive(muWifiInterfaceTask* self, u8 aid) {
    if (aid >= 4) {
        return false;
    }
    return self->getSafeParentAIDInfo()->unk68[aid] == 1;
}

static inline u8 getGameMasterAID(muWifiInterfaceTask* self) {
    muWifiAIDInfo* p = getParentOrMyAIDInfo(self);
    if (muWifiIsAIDLive(self, p->unk79Data)) {
        return p->unk79Data;
    }
    return 0xFF;
}

// The same steps as getGameMasterAID with the AID kept in a local; getMeleeMenuSeq and fn_800D8D60 need this form.
static inline u8 getMeleeMenuSeq_inl0(muWifiInterfaceTask* self) {
    muWifiAIDInfo* p = getParentOrMyAIDInfo(self);
    u8 cand = p->unk79Data;
    bool ok;
    if (cand >= 4) {
        ok = false;
    } else {
        ok = self->getSafeParentAIDInfo()->unk68[cand] == 1;
    }
    if (ok) {
        return p->unk79Data;
    }
    return 0xFF;
}

static inline bool isMyGameMasterHelper(muWifiInterfaceTask* self) {
    u8 master = getMeleeMenuSeq_inl0(self);
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    return master == myAid;
}

static inline bool isMyGameMaster(muWifiInterfaceTask* self) {
    return self->unkFCA_b5_bool || isMyGameMasterHelper(self);
}

static inline bool isPlayerSlotLive(muWifiInterfaceTask* self, u8 aid, int localPlayer) {
    muWifiAIDInfo* safeParent = self->getSafeParentAIDInfo();
    if (safeParent->unk68[aid] != 1) {
        return false;
    }
    return safeParent->unk84[aid][localPlayer].unk0_b24 == 1;
}

extern "C" bool fn_800D051C(muWifiInterfaceTask* self, u32 aid, int localPlayer);
extern "C" bool fn_800D0908(muWifiInterfaceTask* self, u32 aid, int localPlayer);

// Frees one player area.
static inline void muWifiClearPlayerArea(muWifiPlayerArea* area) {
    area->m_aid = 0xFF;
    area->m_localPlayer = 0;
    area->unk4_b24 = 0;
    area->unk2[0] = 0;
    area->unk2[1] = 0;
    area->unk5_b7 = 0;
}

static inline u8 muWifiGetMyAIDClamped() {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    return aid;
}

static inline muWifiAIDInfo* fn_800D467C_inl0(muWifiInterfaceTask* task) {
    return &task->m_aidInfos[muWifiGetMyAIDClamped()];
}

static inline muWifiAIDInfo* muWifiGetParentAIDInfo(muWifiInterfaceTask* task) {
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        return NULL;
    }
    return &task->m_aidInfos[aid];
}

static inline muWifiAIDInfo* muWifiGetSafeParentAIDInfo(muWifiInterfaceTask* task) {
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        return &task->m_aidInfos[muWifiGetMyAIDClamped()];
    }
    muWifiAIDInfo* info = &task->m_aidInfos[parentAID];
    if (!info->unk78_b7) {
        return &task->m_aidInfos[muWifiGetMyAIDClamped()];
    }
    return info;
}

static inline void muWifiSendAIDInfo(muWifiInterfaceTask* task, bool flag, u8 mask) {
    task->m_aidInfos[muWifiGetMyAIDClamped()].unk56_b0_1 = flag;
    fn_800D0AE0(task);
    fn_80145B98(lbl_805A03A8, mask);
}

extern "C" s32 fn_80147784(NtMatching* self, u64 id, s32 flag);

#define MU_WIFI_PUT_STATUS(task, statusVal)                                     \
    do {                                                                        \
        UnkFriendInfo* fi = ntFriendInfo::getInstance()->unk0;                  \
        fi->unk450[0x127] = (statusVal);                                        \
        g_Network.m_userData->unk0[0x33F4] = 1;                                 \
        netReport("Send wifi status %d\n", (statusVal));                                   \
        netMinReport__FPCce("Send wifi status %d\n", (statusVal));                         \
        if (NtBase::isParent()) {                                               \
            muWifiAIDInfo* info = muWifiGetParentAIDInfo((task));               \
            if (info != NULL) {                                                 \
                info->unk7C_b27 = (statusVal);                                  \
                muWifiSendAIDInfo((task), false, 0xFE);                         \
            }                                                                   \
        }                                                                       \
    } while (0)

extern "C" u8 lbl_805A0414;

// Same as MU_WIFI_PUT_STATUS, with the format string taken from the text table (restartMatching keeps the table in a register).
#define MU_WIFI_PUT_STATUS_AT(task, statusVal)                           \
    do {                                                                        \
        ntFriendInfo* friends = ntFriendInfo::getInstance();                    \
        friends->unk0->unk450[0x127] = (statusVal);                             \
        g_Network.m_userData->unk0[0x33F4] = 1;                                 \
        netReport("Send wifi status %d\n", (statusVal));                                \
        netMinReport__FPCce("Send wifi status %d\n", (statusVal));                      \
        if (NtBase::isParent()) {                                               \
            muWifiAIDInfo* info = muWifiGetParentAIDInfo((task));               \
            if (info != NULL) {                                                 \
                info->unk7C_b27 = (statusVal);                                  \
                muWifiSendAIDInfo((task), false, 0xFE);                         \
            }                                                                   \
        }                                                                       \
    } while (0)

extern "C" int startMatching__7NetworkFiii(void* network, int type, int maxNodes, int extra);
extern "C" void resetMatching__7NetworkFv(void* network);

// HYPOTHESIS: the mode flags of the task (unkFC9): bit 7 comes from the mode table, bit 3 too.
struct MuWifiModeFlags {
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 bit5 : 1;
    u8 bit4 : 1;
    u8 bit3 : 1;
    u8 bit2 : 1;
    u8 bit1 : 1;
    u8 bit0 : 1;
};

// HYPOTHESIS: the approval records at 0x6C of the AID info: three entries of (AID, local player, flag), see requestApproval.
struct MuWifiApprovalRecord {
    u8 aid;
    u8 localPlayer;
    u8 flag;
};

// MATCH-ONLY: the unit's short strings are not reproduced in the source yet; they are read from the original's
// data labels.
extern const char lbl_8059E170[3]; // "OK"
extern const char lbl_8059E174[3]; // "NG"

extern "C" u8 lbl_805A0414;
extern "C" void fn_800CD934(void* self, u8 count);

// HYPOTHESIS: muWifiInterfaceTask::startMatchingCommon (map name; the startMatching* wrappers above call it by this stand-in).
// Starts a matching of the given kind (type 1 anybody, 2 host, 3 client) for the rule in `mode`: resets the shared state,
// shuffles the global random seed, flags the own AID info and tells the others which Wi-Fi status is running.
// HYPOTHESIS: the four short comments of the user (forty bytes each).
struct ShortComments {
    u8 unk0[4][40];
};

// HYPOTHESIS: the block layout of the AID info (the widths follow its copy).
struct UnkAIDInfoCopy {
    u32 unk0[0x4E];
    u8 unk138[0xA0];
    u32 unk1D8[0xE];
    u8 unk210;
    u8 unk211;
};

// HYPOTHESIS: an entry of the final player assignment (unkE4 of the parent's AID info).
struct UnkAssignedEntry {
    u8 unk0;    // 0 human, 1 computer, 3 empty
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u16 unk8;
};

// HYPOTHESIS: a computer player of the rule packet (its halfwords 0xE to 0x1F).
struct UnkRulePacket {
    struct Computer {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
        u16 unk4;
    };

    u8 unk0;
    u8 _pad1[0xB];
    u8 unkC;
    Computer computers[3];
};

// The item switch of a node (the member names come from the report formats).
struct CopyWords2 { u32 w[2]; };
struct UnkItemSwitch {
    u64 item;
    u32 pokemon;
    u32 assist;
};

// HYPOTHESIS: one 8-byte entry per mode in the text table (lbl_80457158): three flag bits, then the Wi-Fi status of a
// host/anybody match and the one of a client match (6-bit signed fields).
struct MuWifiModeEntry {
    union {
        struct {
            u8 keepsInfo : 1;     // 0x80, copied to bit 7 of unkFC9
            u8 isHostMode : 1;    // 0x40, copied to bit 3 of unkFC9
            u8 unk0_b5 : 1;
            u8 pad0 : 5;
            u8 unk1;
            u8 unk2;
            u8 unk3;
        };
        struct {
            u32 _pad0 : 16;
            s32 hostStatus : 6;
            u32 _pad2 : 10;
        };
    };
    s32 unk4_b26 : 6;
    s32 clientStatus : 6;
    u32 pad4 : 20;
};

MuWifiModeEntry lbl_80457158[8] = {
    {1, 1, 1, 0, 4, 0x4C, 0xF0, 0x19, 0x3, 0},
    {1, 1, 0, 0, 2, 0x51, 0x00, 0x1A, 0x4, 0},
    {1, 1, 0, 0, 2, 0x55, 0x10, 0x1B, 0x5, 0},
    {1, 1, 0, 0, 2, 0x59, 0x20, 0x1C, 0x6, 0},
    {0, 0, 0, 0, 1, 0x2C, 0xB0, 0x7, 0x7, 0},
    {0, 0, 0, 0, 4, 0x30, 0xC0, 0x8, 0x8, 0},
    {0, 0, 0, 0, 4, 0x34, 0xD0, 0x9, 0x9, 0},
    {0, 0, 0, 0, 4, 0x38, 0xE0, 0xA, 0xA, 0},
};

extern "C" void fn_800C9014(muWifiInterfaceTask* self, int isFinal);
extern "C" void fn_800C9430(muWifiInterfaceTask* self, int arg1);
extern "C" int fn_800C95C4(muWifiInterfaceTask* self, int count, int* kinds);
extern "C" void fn_800CA498(muWifiInterfaceTask* self, int playerAreaNo, u8 charKind, int color);
extern "C" void fn_800CA5F8(muWifiInterfaceTask* self, int slot, u8 color);
extern "C" void fn_800CA73C(muWifiInterfaceTask* self, int stage);
extern "C" void fn_800CA7E8(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule);
extern "C" void fn_800CA988(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule);
extern "C" u8 fn_800CB194(muWifiInterfaceTask* self, int index);
extern "C" u8 fn_800CB4AC(muWifiInterfaceTask* self, int index);
extern "C" u8 fn_800CB568(muWifiInterfaceTask* self, int index);
extern "C" int fn_800CB8F0(muWifiInterfaceTask* self, int index);
extern "C" void fn_800CC440(muWifiInterfaceTask* self);
extern "C" int fn_800CCA9C(muWifiInterfaceTask* self, int* errorIndex, int* errorCode);
extern "C" void fn_800CCCE8(muWifiInterfaceTask* self);
extern "C" void fn_800CCEC4(muWifiInterfaceTask* self);
extern "C" void fn_800CE3F4(muWifiInterfaceTask* self);
extern "C" void fn_800CF770(muWifiInterfaceTask* self, u32 aid);
extern "C" void fn_800CFA64(muWifiInterfaceTask* self);
extern "C" void fn_800CFE1C(muWifiInterfaceTask* self);
extern "C" void fn_800D1314(muWifiInterfaceTask* self, u32 aid);
extern "C" void fn_800D1ADC(muWifiInterfaceTask* self, bool next);
extern "C" bool fn_800D1BC8(muWifiInterfaceTask* self);
extern "C" void fn_800D1E58(muWifiInterfaceTask* self, int flag);
extern "C" bool fn_800D1F04(muWifiInterfaceTask* self, int index);
extern "C" const u8* fn_800D2088(muWifiInterfaceTask* self, int index, u8* out);
extern "C" u64 fn_800D2120(muWifiInterfaceTask* self, int index);
extern "C" void fn_800D2164(muWifiInterfaceTask* self, int index, u8 time);
extern "C" void fn_800D221C(muWifiInterfaceTask* self, u8 status);
extern "C" void fn_800D2428(muWifiInterfaceTask* self, const u8* source);
extern "C" void fn_800D24CC(muWifiInterfaceTask* self, u8 icon);
extern "C" void fn_800D2520(muWifiInterfaceTask* self, const u8* mii);
extern "C" const u8* fn_800D26D0(muWifiInterfaceTask* self, int index, const u8* name);
extern "C" void fn_800D353C(muWifiInterfaceTask* self);
extern "C" bool fn_800D4EF0(muWifiInterfaceTask* self, wchar_t* outName, u8* outAid, u32* outLocal);
extern "C" bool fn_800D54DC(muWifiInterfaceTask* self);
extern "C" void fn_800D55E8(muWifiInterfaceTask* self);
extern "C" void fn_800D78C0(muWifiInterfaceTask* self);
extern "C" void fn_800D846C(muWifiInterfaceTask* self, int kind);
extern "C" void fn_800D88E0(muWifiInterfaceTask* self, const UnkItemSwitch* items, s8 appearance);
extern "C" u64 fn_800D9190(muWifiInterfaceTask* self);
extern "C" void fn_800D9558(muWifiInterfaceTask* self);
extern "C" bool fn_800D99D8();
extern "C" bool fn_800D467C(muWifiInterfaceTask* self);
extern "C" void fn_800CFEB8(muWifiInterfaceTask* self);
extern "C" void fn_800D5A7C(muWifiInterfaceTask* self);
// HYPOTHESIS: the mutex guards the network state (nt_base.cpp locks it as well).
extern OSMutex lbl_8049EC30;
// HYPOTHESIS: report level of the network code.
extern u8 lbl_8059E741;
extern "C" void fn_800DA0B4(u8 status);

char lbl_80457198[0xF] = "muWifiIterface";
char lbl_804571A8[0x35] = "muWifiInterfaceTaskのコンストラクタが呼ばれました。\n";

inline muWifiInterfaceTask::muWifiInterfaceTask() : gfTask(lbl_80457198, Category_Menu, 2, 6, true) {
    unk40 = 1;
    unk44Data = 0;
    unk48 = 0;
    unkFCB_b7 = false;
    m_appNetworkError[0] = 0;
    m_appNetworkError[1] = 0;
    unk1050Data = 70;
    unk2C_b1 = false;
    unk1052Data = 0;
    netReport(lbl_804571A8); // lbl_804571A8
}

muWifiInterfaceTask* muWifiInterfaceTask::create() {
    g_muWifiInterfaceTask = new (Heaps::Network) muWifiInterfaceTask();
    lbl_805A02A0 = g_muWifiInterfaceTask;
    netReport("muWifiInterfaceTaskを作りました。\n"); // "muWifiInterfaceTaskを作りました。\n"
    lbl_805A02A8 = 0;
    return g_muWifiInterfaceTask;
}

void netReport(const char* fmt, ...) {
}

void muWifiInterfaceTask::destroy() {
    if (g_muWifiInterfaceTask != NULL) {
        fn_80146574(&g_Network);
        g_muWifiInterfaceTask->unlink();
        delete g_muWifiInterfaceTask;
        g_muWifiInterfaceTask = NULL;
        lbl_805A02A0 = NULL;
    }
}

void muWifiInterfaceTask::exit() {
    exit();
}

muWifiInterfaceTask::~muWifiInterfaceTask() { }

void muWifiInterfaceTask::processDefault() {
    if (!NtBase::isNetCondOnline()) {
        return;
    }
    u8 closeBitmap = lbl_805A0434->getCloseAIDBitmap();
    if (closeBitmap != 0) {
        for (u32 aid = 0; aid < 4; aid++) {
            if (closeBitmap & (1 << (u8)aid)) {
                lbl_805A03A8->closeAID(aid);
            }
        }
    }
    if (_getNetworkErrorLevel() != 0) {
        return;
    }
    if (gUnk805a03d8 == 4 && unkFD4 != muWifiGetMyAIDClamped()) {
        OSLockMutex(&lbl_8049EC30);
        netReport("■自AID%dがAID%dに変化しました。\n", unkFD4, muWifiGetMyAIDClamped());
        fn_800CFEB8(this);
        OSUnlockMutex(&lbl_8049EC30);
    }
    if (m_limitTime != 0) {
        switch (unk6CData) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            {
                muWifiAIDInfo* info = muWifiGetParentAIDInfo(this);
                int count;
                if (info == NULL) {
                    count = 1;
                } else {
                    count = 0;
                    for (int i = 0; i < 4; i++) {
                        if (static_cast<s32>(info->unk68[i]) == 1) {
                            count++;
                        }
                    }
                }
                if (count > 1) {
                    m_limitTime--;
                }
            }
            break;
        case 7:
            if (static_cast<s32>(unkFD5) == 4) {
                m_limitTime--;
            }
            break;
        }
    }
    if (unkFCC_b24 == 2 && NtTr::isSendQueueEmpty()) {
        unkFCC_b24 = 3;
        requestApproval(0);
    }
    if (NtBase::isParent()) {
        bool isChanged = false;
        muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
        if (NtBase::isParentInit()) {
            netReport("processChangeParent()\n");
            muWifiAIDInfo* own = fn_800D467C_inl0(this);
            own->unk78_b7 = 1;
            muWifiAIDInfo* cleared = fn_800D467C_inl0(this);
            cleared->unk5C = 0;
            cleared->unk60[0] = 0xFF;
            cleared->unk60[1] = 0;
            cleared->unk60[2] = 0;
            for (int i = 0; i < 4; i++) {
                cleared->unk6C[i][0] = 0xFF;
                cleared->unk6C[i][1] = 0;
                cleared->unk6C[i][2] = 0;
            }
            switch (fn_800D467C_inl0(this)->unk55) {
            case 1:
            case 2:
                if (NtBase::isParent()) {
                    muWifiGetParentAIDInfo(this)->unk78_b4 = 0;
                    muWifiSendAIDInfo(this, false, 0xFE);
                    u8 liveBits = getGlobalLiveAIDBitmap();
                    u8 parentAid = Network::getParentAID();
                    netReport("親AID%dがマッチングの再開を要求しました。\n", parentAid);
                    union {
                        u8 u;
                        bool b;
                    } liveBitmap;
                    liveBitmap.u = liveBits;
                    lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
                }
                break;
            case 3:
            case 4:
                break;
            }
            own->unk7B_8 = unk6CData;
            MuWifiModeEntry* entry = &lbl_80457158[unk6CData];
            if (lbl_805A0434->unk33F6) {
                s32 status = entry->unk4_b26;
                MU_WIFI_PUT_STATUS(this, status);
            } else {
                s32 status = entry->hostStatus;
                MU_WIFI_PUT_STATUS(this, status);
            }
            isChanged = true;
        }
        u8 numNodes = 0;
        u8 numPlayers = 0;
        for (u32 aid = 0; aid < 4; aid++) {
            if (parent->unk68[(u8)aid] != 0 && !(g_NtAIDBitmap & (1 << (u8)aid))) {
                parent->unk68[(u8)aid] = 0;
                isChanged = true;
            }
            for (int i = 0; i < 3; i++) {
                s32 state = parent->unk84[(u8)aid][i].unk0_b24;
                if (state == 1) {
                    numNodes++;
                }
                if (state != 0) {
                    numPlayers++;
                }
            }
            if (parent->unk68[(u8)aid] == 2 || parent->unk68[(u8)aid] == 3) {
                numPlayers++;
            }
            muWifiAIDInfo* info = &m_aidInfos[(u8)aid];
            u32 isReceived = info->unk210_b6;
            info->unk210_b6 = 0;
            if (isReceived) {
                info->unk210_b6 = 0;
                if (info->unk56_b0_1) {
                    info->unk56_b0_1 = 0;
                    isChanged = true;
                }
            }
        }
        if ((unkFC9_b7 || unkFCC_b24 == 4) && unkFD5 != numNodes) {
            netReport("processDefault: プレイヤー数が変化しました %d->%d\n", unkFD5, numNodes);
            isChanged = true;
        }
        u8 maxPlayers = lbl_80457158[unk6CData].unk1;
        if (numPlayers >= maxPlayers) {
            numPlayers = maxPlayers;
        }
        fn_800CD934(this, numPlayers);
        bool isUpdated = fn_800D467C(this);
        if (isChanged || isUpdated) {
            netReport("親が共有データをブロードキャストします\n");
            fn_800D0398(this);
            muWifiSendAIDInfo(this, false, 0xFE);
        }
    } else {
        u8 parentAid = Network::getParentAID();
        if (parentAid <= 4) {
            muWifiAIDInfo* info = &m_aidInfos[parentAid];
            u32 isReceived = info->unk210_b6;
            info->unk210_b6 = 0;
            if (isReceived) {
                if (!unkFC9_b7) {
                    fn_800D5A7C(this);
                }
                info->unk210_b6 = 0;
                muWifiAIDInfo* const parent = muWifiGetParentAIDInfo(this);
                if (parent != NULL) {
                    if (parent->unk78_b4 != lbl_805A0434->unk33F6) {
                        netReport("マッチング締め切りの状態が変化しました %s\n", parent->unk78_b4 ? "Suspend" : "Matching");
                        union {
                            u8 u;
                            bool b;
                        } liveBitmap;
                        liveBitmap.u = getGlobalLiveAIDBitmap();
                        if (parent->unk78_b4) {
                            u8 aid = Network::getParentAID();
                            netReport("マッチング締め切りの依頼が親AID%dから来ました liveBitmap = %X\n", aid, liveBitmap.u);
                            lbl_805A0434->requestSuspendMatching(true, liveBitmap.b);
                        } else {
                            u8 aid = Network::getParentAID();
                            netReport("マッチング再開の依頼が親AID%dから来ました\n", aid);
                            lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
                        }
                    }
                }
                fn_800D0398(this);
            }
        }
    }
    exchangeFriendCode();
    NetworkUserData* userData = g_Network.unk34;
    bool isSynchronizing = false;
    if (userData->unkA8 == 6 && userData->unk1E0 == 0) {
        isSynchronizing = true;
    }
    if (!isSynchronizing) {
        muWifiAIDInfo* own = fn_800D467C_inl0(this);
        if (own->unk57_b7 != lbl_805A02A8) {
            own->unk57_b7 = lbl_805A02A8;
            muWifiSendAIDInfo(this, false, 0xFE);
        }
    }
    if (unkFCA_b6) {
        unkFCA_b6 = 0;
        netReport("全てのノードで締め切りが完了しました(gameloop)\n");
        if (lbl_80457158[unk6CData].unk0_b5) {
            muWifiAIDInfo* info = getParentOrMyAIDInfo(this);
            u8 master = muWifiIsAIDLive(this, info->unk79Data) ? info->unk79Data : 0xFF;
            if (master == 0xFF) {
                netReport("sendRuleMastersRule: ルール配布者がいません\n");
            } else {
                bool isMaster = unkFCA_b5_bool || getGameMasterAID(this) == muWifiGetMyAIDClamped();
                if (isMaster) {
                    if (lbl_8059E741 >= 2) {
                        netReport("sizeof AIDInfo = %d\n", sizeof(muWifiAIDInfo));
                    }
                    netReport("ルール設定者AID%dがルールを配布しました\n", muWifiGetMyAIDClamped());
                    unk1000[0] = unk1000[1];
                    unkFC9_b6 = 1;
                    lbl_805A03A8->unk3EBits.unk3E_b3 = 1;
                }
            }
        }
    }
}

s32 NtBase::isNetCondOnline() {
    s32 status = gUnk805a03d8;
    s32 online = 0;
    if (status >= 3 && status <= 6) {
        online = 1;
    }
    return online;
}

bool NtBase::isParent() {
    return lbl_8059E742 == lbl_8059E745 && lbl_8059E742 != 0xFF;
}

bool NtBase::isParentInit() {
    u8 initialized = lbl_805A0415;
    lbl_805A0415 = 0;
    return initialized != 0;
}
extern "C" void fn_800C856C(muWifiInterfaceTask* self, u8 precache) {
    u8 aids[4];
    int stages[4];
    if (!NtBase::isNetCondOnline()) {
        return;
    }
    muWifiAIDInfo* parent = muWifiGetSafeParentAIDInfo(self);
    if ((parent->unk78_b3 >> 2) & 1) {
        return;
    }
    if (ipSwitch::getInstance()->m_source == 1) {
        return;
    }
    if (precache) {
        if (parent->unk78_b4 == 1) {
            return;
        }
        netReport("assignPlayerNo:先読み用割り当て発行\n");
        netMinReport__FPCce("Assign:precache\n");
    } else {
        if (!NtBase::isParent()) {
            return;
        }
        netReport("assignPlayerNo:最終割り当て発行\n");
        netMinReport__FPCce("Assign:final\n");
    }
    MuWifiModeFlags* flags = (MuWifiModeFlags*)&self->unkFC9;
    if (lbl_80457158[self->unk6CData].unk0_b5) {
        if (flags->bit6) {
            self->unk1000[1] = self->unk1000[0];
        } else if (!precache) {
            netReport("■assignPlayerNo: ルール設定者のルールが無いので親のルールを使います。\n");
        }
    }
    int numAIDs = 0;
    UnkAssignedEntry* entries = (UnkAssignedEntry*)parent->unkE4;
    parent->unk3 = self->unk1000[1].unk1;
    if (!precache && parent->unk78_b5 == 1) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        entries[i].unk0 = 3;
        entries[i].unk1 = 0xFF;
        entries[i].unk2 = 0;
        entries[i].unk3 = 0x3E;
        entries[i].unk4 = 0;
        entries[i].unk5 = 0;
        entries[i].unk8 = 0;
        entries[i].unk6 = 0;
    }
    u64 usable = fn_800D9190(self);
    flags->bit2 = 0;
    flags->bit1 = 0;
    if (self->unkFCA_b2) {
        self->unkFCA_b2 = 0;
        gmResetHandiSetting();
    }
    int numPlayers = 0;
    if (precache && muWifiGetMyAIDClamped() == 4) {
        u8 aid = muWifiGetMyAIDClamped();
        entries[0].unk0 = 0;
        entries[0].unk1 = aid;
        entries[0].unk3 = parent->unk38Slots[0].unk2;
        entries[0].unk4 = parent->unk38Slots[0].unk3;
        usable &= ~((u64)1 << exchangeGmCharacterKindToMuCharKind__6muMenuFiii(parent->unk38Slots[0].unk2));
        numPlayers = 1;
    } else {
        for (u8 aid = 0; aid < 4; aid++) {
            if (muWifiIsAIDLive(self, aid)) {
                for (int i = 0; i < 3; i++) {
                    if (isPlayerSlotLive(self, aid, i)) {
                        muWifiAIDInfo::UnkPlayerSlot* slot = &parent->unk84[aid][i];
                        entries[numPlayers].unk0 = 0;
                        entries[numPlayers].unk1 = aid;
                        entries[numPlayers].unk2 = i;
                        entries[numPlayers].unk3 = slot->unk2;
                        entries[numPlayers].unk4 = slot->unk3;
                        if (self->unk6CData != 7) {
                            entries[numPlayers].unk5 = slot->m_teamColor;
                        }
                        if (self->unk1000[1].unk4 == 1) {
                            u16* handicap = g_GameGlobal->getVsModeAutoHandiPlayerVal(numPlayers, 0x78);
                            entries[numPlayers].unk8 = handicap != NULL ? *handicap : 0;
                        } else {
                            entries[numPlayers].unk8 = slot->unk6;
                        }
                        usable &= ~((u64)1 << exchangeGmCharacterKindToMuCharKind__6muMenuFiii(slot->unk2));
                        numPlayers++;
                    }
                }
                stages[numAIDs] = self->m_aidInfos[aid].unk52;
                aids[numAIDs] = aid;
                numAIDs++;
            }
        }
    }
    if (self->unk6CData == 7) {
        fn_800C9014(self, precache);
    }
    if (self->unk6CData == 5 && (s32)(2.0f * lbl_805A0420.randf()) == 0) {
        if (!precache) {
            netReport("assignPlayerNo: CPUを入れることにしました\n");
        }
        for (; numPlayers < 4; numPlayers++) {
            entries[numPlayers].unk0 = 1;
            entries[numPlayers].unk6 = 4;
            int kind;
            if (flags->bit2 == 0) {
                kind = exchangeMuCharKindToGmCharacterKind__6muMenuFiii(self->selectRandomNetCharKind(usable));
            } else {
                kind = 0;
            }
            entries[numPlayers].unk3 = kind;
            entries[numPlayers].unk4 = self->getFreeCharColor(kind, numPlayers);
        }
    }
    if (self->unk6CData == 0) {
        UnkRulePacket* rule = (UnkRulePacket*)&self->unk1000[1];
        int numComputers = rule->unkC;
        if (numComputers > 0 && !precache) {
            netReport("assignPlayerNo: CPを%d個追加します。\n", numComputers);
        }
        int j = 0;
        for (int i = numPlayers; i < 4; i++) {
            if (numComputers > 0) {
                entries[i].unk0 = 1;
                numComputers--;
                entries[i].unk6 = rule->computers[j].unk0;
                entries[i].unk4 = rule->computers[j].unk2;
                entries[i].unk5 = rule->computers[j].unk3;
                entries[i].unk3 = rule->computers[j].unk1;
                entries[i].unk8 = rule->computers[j].unk4;
                j++;
            }
        }
        if (rule->unk0 == 1) {
            fn_800C9430(self, precache);
        }
    }
    if (!precache) {
        if (muWifiGetMyAIDClamped() == 4) {
            return;
        }
        u8 aid = aids[fn_800C95C4(self, numAIDs, stages)];
        if (aid >= 4) {
            return;
        }
        muWifiAIDInfo* selected = &self->m_aidInfos[aid];
        parent->unk10C = selected->unk52;
        parent->unk10DData = selected->_pad53;
        parent->unk110 = selected->unkCData;
        netReport("★★assignPlayerNo:selAID %d  stage %d  sub %d  musicId %d\n", aid, selected->unk52, selected->_pad53, selected->unkCData);
        self->unk1000[1].unk20 = 0xFF;
        self->unk1000[1].unk21 = 0xFF;
        for (u8 node = 0; node < 4; node++) {
            if (muWifiIsAIDLive(self, node)) {
                self->unk1000[1].unk20 &= self->m_aidInfos[node].unk50;
                self->unk1000[1].unk21 &= self->m_aidInfos[node].unk51;
            }
        }
        netReport("Minimum figure rank = 0x%.2X\n", self->unk1000[1].unk20);
        netReport("Minimum seal   rank = 0x%.2X\n", self->unk1000[1].unk21);
        self->fn_800D8AAC();
        parent->unk78_b5 = 1;
        parent->unk78_b2 = fn_800526E4();
        self->m_aidInfos[muWifiGetMyAIDClamped()].unk56_b0_1 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
        lbl_805A03A8->unk3EBits.unk3E_b2 = 1;
        flags->bit4 = 1;
    } else {
        self->m_aidInfos[muWifiGetMyAIDClamped()].unk56_b0_1 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

void netMinReport(const char* fmt, ...) {
    va_list args;
    OSLockMutex(&NtReport::s_ReportMutex);
    va_start(args, fmt);
    OSVReport(fmt, args);
    OSUnlockMutex(&NtReport::s_ReportMutex);
}

// HYPOTHESIS: muWifiInterfaceTask::assignTeamBattleAnybody (map name; its caller assignPlayerNo is not recovered).
// Picks the team colors of an anybody team battle: the two strongest and weakest players (by winning percentage) are
// split up, then one of the three splits is chosen and mirrored at random.
extern "C" void fn_800C9014(muWifiInterfaceTask* self, int isFinal) {
    // The three ways to split four players into two teams, one row per split (a set flag is the first team).
    u8 splits[3][4] = {{1, 1, 0, 0}, {1, 0, 1, 0}, {1, 0, 0, 1}};
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent;
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    if (isFinal == 0 || self->unkFD5 == 4) {
        if (parent != NULL) {
            int sameTeamAsFirst = 1;
            u8 team = parent->unkE4[0].unk5;
            if (team == parent->unkE4[1].unk5) {
                sameTeamAsFirst = 2;
            }
            if (team == parent->unkE4[2].unk5) {
                sameTeamAsFirst++;
            }
            if (team == parent->unkE4[3].unk5) {
                sameTeamAsFirst++;
            }
            if (sameTeamAsFirst == 4) {
                self->unkFCA_b0 = 0;
            }
        }
        if (!self->unkFCA_b0) {
            if (isFinal != 0) {
                netReport("assignTeamBattleAnybody:先読み用割り当て発行\n");
                netMinReport__FPCce("AssignTeam:precache\n");
            } else {
                netReport("assignTeamBattleAnybody:最終割り当て発行\n");
                netMinReport__FPCce("AssignTeam:final\n");
            }
            UnkAssignedEntry* entries = (UnkAssignedEntry*)parent->unkE4;
            if (self->unkFCA_b7) {
                self->unkFCA_b7 = 0;
                int weakestRate = 999;
                int strongestRate = 0;
                int weakest = 0;
                int strongest = 0;
                netReport("assignTeamBattle: group was changed\n");
                for (u8 aid = 0; aid < 4; aid++) {
                    int rate = self->m_aidInfos[aid].unk54;
                    if (weakestRate > rate) {
                        weakestRate = rate;
                        weakest = aid;
                    }
                    if (strongestRate < rate) {
                        strongestRate = rate;
                        strongest = aid;
                    }
                }
                if (weakest > strongest) {
                    int swap = weakest;
                    weakest = strongest;
                    strongest = swap;
                }
                if ((weakest == 0 && strongest == 1) || (weakest == 2 && strongest == 3)) {
                    self->unkFD1 = 0;
                } else if ((weakest == 0 && strongest == 2) || (weakest == 1 && strongest == 3)) {
                    self->unkFD1 = 1;
                } else if ((weakest == 0 && strongest == 3) || (weakest == 1 && strongest == 2)) {
                    self->unkFD1 = 2;
                } else {
                    self->unkFD1 = (s32)(3.0f * lbl_805A0420.randf());
                }
            }
            int step = (s32)(2.0f * lbl_805A0420.randf());
            if (step == 0) {
                step = -1;
            }
            self->unkFD1 = (step + self->unkFD1 + 3) % 3;
            lbl_805A0420.randf();
            const u8* split = splits[self->unkFD1];
            for (u8 i = 0; i < 4; i++) {
                entries[i].unk5 = split[i] ? 0 : 1;
            }
            self->unkFCA_b0 = 1;
            netReport("assignTeamBattle: TeamColor %d:%d:%d:%d\n", entries[0].unk5, entries[1].unk5, entries[2].unk5,
                      entries[3].unk5);
        }
    }
}

char lbl_80457694[0x36] = "assignTeamBattleFriend: team color = %d %d %d %d :%s\n";
char lbl_804576CC[0xA] = "good team";
char lbl_804576D8[0x9] = "bad team";
// The string base stays an explicit local here: with literals the compiler's own base takes the wrong register.
extern "C" void fn_800C9430(muWifiInterfaceTask* self, int arg1) {
    char* base = (char*)lbl_80457158;
    if (arg1 != 0 && self->unkFD5 != 4) {
        return;
    }
    u8 pAid = Network::getParentAID();
    muWifiAIDInfo* parent = (pAid == 0xFF) ? NULL : &self->m_aidInfos[pAid];
    u8 counts[3];
    memset(counts, 0, sizeof(counts));
    int numTeams = 0;
    bool ok = true;
    for (int i = 0; i < 4; i++) {
        if (parent->unkE4[i].unk0 != 3) {
            counts[parent->unkE4[i].unk5]++;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (counts[i] != 0) {
            numTeams++;
        }
    }
    if (numTeams < 2) {
        ok = false;
    }
    u8 t0 = parent->unkE4[0].unk5;
    u8 t1 = parent->unkE4[1].unk5;
    const char* fmt = base + 0x53C;
    u8 t2 = parent->unkE4[2].unk5;
    u8 t3 = parent->unkE4[3].unk5;
    const char* okStr = base + 0x580;
    if (ok) {
        okStr = base + 0x574;
    }
    netReport(fmt, t0, t1, t2, t3, okStr);
    if (!ok) {
        self->unk1000[1].unk0 = 0;
        for (int i = 0; i < 4; i++) {
            parent->unkE4[i].unk5 = 0;
        }
    }
}

extern "C" int fn_800C95C4(muWifiInterfaceTask* self, int count, int* kinds) {
    if (count <= 2) {
        int r = (s32)(count * lbl_805A0420.randf());
        netReport("decideStageKind:2ノード %d\n", r);
        return r;
    }
    u8 matches[4];
    memset(matches, 0, sizeof(matches));
    for (int i = 0; i < count; i++) {
        matches[i] = 0;
        for (int j = 0; j < count; j++) {
            if (kinds[i] == kinds[j]) {
                matches[i]++;
            }
        }
    }
    if (count == 3) {
        netReport("decideStageKind:kind:%d %d %d     num:%d %d %d\n", kinds[0], kinds[1], kinds[2], matches[0], matches[1], matches[2]);
    } else {
        netReport("decideStageKind:kind:%d %d %d %d  num:%d %d %d %d\n", kinds[0], kinds[1], kinds[2], kinds[3],
                  matches[0], matches[1], matches[2], matches[3]);
    }
    if (matches[0] == 1 && matches[1] == 1) {
        if (count == 3) {
            netReport("decideStageKind:全て異なるステージ(1 1 1)\n");
            return (s32)(count * lbl_805A0420.randf());
        }
        if (matches[2] == 1) {
            netReport("decideStageKind:全て異なるステージ(1 1 1 1)\n");
            return (s32)(count * lbl_805A0420.randf());
        }
    }
    if (matches[0] == count) {
        netReport("decideStageKind:全て同じステージ(4 4 4 4) or (3 3 3)\n");
        return (s32)(count * lbl_805A0420.randf());
    }
    if (matches[0] == 2 && matches[1] == 2 && matches[2] == 2 && matches[3] == 2) {
        netReport("decideStageKind:2つのグループ(2 2 2 2)\n");
        return (s32)(count * lbl_805A0420.randf());
    }
    int maj = count - 1;
    if (matches[0] == maj || matches[1] == maj || matches[2] == maj || matches[3] == maj) {
        netReport("decideStageKind:多数決成立(3 3 3 1) または (2 2 1)\n");
        int pick = (s32)(maj * lbl_805A0420.randf());
        int i;
        for (i = 0; i < count; i++) {
            if (matches[i] == maj) {
                pick--;
                if (pick < 0) {
                    break;
                }
            }
        }
        if (i >= count) {
            netReport("decideStageKind:error 不成立1\n");
            i = 0;
        }
        return i;
    }
    if (count == 3) {
        netReport("decideStageKind:不明な3ノードグループ\n");
        return (s32)(count * lbl_805A0420.randf());
    }
    if (matches[0] == 2 || matches[1] == 2 || matches[2] == 2 || matches[3] == 2) {
        netReport("decideStageKind:多数決成立(2 2 1 1)\n");
        int pick = (s32)(2.0f * lbl_805A0420.randf());
        int i;
        for (i = 0; i < count; i++) {
            if (matches[i] == 2) {
                pick--;
                if (pick < 0) {
                    break;
                }
            }
        }
        if (i >= count) {
            netReport("decideStageKind:error 不成立2\n");
            i = 0;
        }
        return i;
    }
    netReport("decideStageKind:error 不成立3\n");
    return (s32)(count * lbl_805A0420.randf());
}

// Function bodies below are taken from https://github.com/jj-link/brawl.

s32 muWifiInterfaceTask::exchangeDWCErrorCode(u32 arg0) {
    if ((arg0 >= 0x4E86U && arg0 <= 0x4E8DU) || (arg0 >= 0x4E8FU && arg0 <= 0x5207U)) {
        return 1;
    }
    if (arg0 == 0x4E85U || (arg0 >= 0x59D8U && arg0 <= 0x5DBFU)) {
        return 2;
    }
    if (arg0 == 0x4E8EU) {
        return 3;
    }
    if (arg0 == 0x7148U) {
        return 7;
    }
    if (arg0 == 0x7149U) {
        return 8;
    }
    if (arg0 == 0x4E84U || (arg0 >= 0xC350U && arg0 <= 0xEA5FU)) {
        return 4;
    }
    if ((arg0 - 0x10000U) == 0x3A2EU) {
        return 5;
    }
    return 6;
}

u32 muWifiInterfaceTask::getErrorMsgID(int index) {
    return lbl_80408488[index].m_msgId;
}

bool muWifiInterfaceTask::haveErrorCode(int index) {
    return lbl_80408488[index].m_haveErrorCode;
}

u32 muWifiInterfaceTask::getBadNameErrorMsgID() {
    return 0xC;
}

void muWifiInterfaceTask::connect(bool arg0) {
    // BYTES: declaration order picks the register assignment
    s32 offset;
    Network* network;
    s32 i;
    muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(this);
    fields->unk48 = arg0;
    fields->unk44 = 1;
    fields->unk1048 = 0;
    fields->unk104C = 0;
    reinterpret_cast<NtBase*>(this)->clearAppErrorStatus();
    network = &g_Network;
    fields->unkFCA &= 0xFFFFFFEF;
    network->create(true);
    i = 0;
    offset = 0;
    do {
        // MATCH-ONLY: char* arithmetic keeps the loaded value as the left add operand
        ntFriendInfoFields* entry = reinterpret_cast<ntFriendInfoFields*>(reinterpret_cast<char*>(*reinterpret_cast<s32*>(ntFriendInfo::getInstance())) + offset);
        if (entry->unk608 != 0) {
            entry->unk608 = 2;
        }
        i += 1;
        offset += 0x89;
    } while (i < 0x40);
    reinterpret_cast<NtTr*>(reinterpret_cast<NetworkFields*>(network)->unk38)->defineBroadcastArea(fields->unk70, 0x218, 0x138, 4);
    fn_800CF22C(this);
}

int muWifiInterfaceTask::getConnectResult(int* errorIndex, int* errorCode, bool* isNewUser) {
    if (errorCode) { *errorCode = 0; }
    if (errorIndex) { *errorIndex = 0; }
    if (isNewUser) {
        *reinterpret_cast<u8*>(isNewUser) = *(reinterpret_cast<u8*>(lbl_805A0434) + 0x343C);
    }
    if (gUnk805a03d8 == 0) {
        return 0;
    }
    int error = fn_800CBCB0(this, errorCode);
    if (error != 0) {
        *errorIndex = error;
        return 3;
    }
    int status = gUnk805a03d8;
    int connecting = 0;
    if (status >= 1 && status < 3) {
        connecting = 1;
    }
    if (connecting) {
        return 1;
    }
    if (lbl_805A03F0 != 0) {
        if (errorCode) { *errorCode = lbl_805A03F0; }
        if (errorIndex) { *errorIndex = exchangeDWCErrorCode(*errorCode); }
        return 3;
    }
    if (isNewUser) {
        *reinterpret_cast<u8*>(isNewUser) = *(reinterpret_cast<u8*>(lbl_805A0434) + 0x343C);
    }
    unk40 = 0;
    fn_800CF22C(this);
    return 2;
}

u64 muWifiInterfaceTask::getUserID() {
    NetworkUserData* userData = g_Network.m_userData;
    if (userData != NULL) {
        return userData->m_userId;
    }
    return 0;
}

bool muWifiInterfaceTask::disconnect() {
    bool connected;
    if (g_muWifiInterfaceTask != NULL && g_muWifiInterfaceTask->unk40 == 0) {
        connected = true;
    } else {
        connected = false;
    }
    if (!connected) {
        return false;
    }
    netReport("muWifiInterfaceTask::disconnect\n");
    g_Network.shutdown();
    unk40 = 1;
    return true;
}

int muWifiInterfaceTask::getDisconnectResult(int* errorIndex) {
    bool connected;
    *errorIndex = 0;
    if (g_muWifiInterfaceTask != NULL && g_muWifiInterfaceTask->unk40 == 0) {
        connected = true;
    } else {
        connected = false;
    }
    if (!connected) {
        netReport("muWifiInterfaceTask: already diconnected!\n");
        return 2;
    }
    if (&g_Network != NULL && gUnk805a03d8 != 0) {
        return 1;
    }
    unk40 = 1;
    return 2;
}

bool muWifiInterfaceTask::isMyPlayerArea(int index) {
    if (index < 0 || index >= 4) {
        return false;
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiPlayerArea* area = &m_playerAreas[index];
    return area->m_aid == aid && !area->unk5_b7;
}

int muWifiInterfaceTask::getMeleeMenuSeq(int playerAreaNo) {
    u8 aid = m_playerAreas[playerAreaNo].m_aid;
    int localPlayer = m_playerAreas[playerAreaNo].m_localPlayer;
    if (isMyGameMaster(this) && m_playerAreas[playerAreaNo].unk5_b7) {
        return 0;
    }
    if (aid == 4) {
        return 0;
    }
    if (aid > 4) {
        return 0;
    }
    if (!isPlayerSlotLive(this, aid, localPlayer)) {
        return 0;
    }
    return m_aidInfos[aid].unk55;
}

namespace jj_800CA18C {
typedef unsigned char u8;
typedef signed int s32;

extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 unk79;
    u8 pad2[0x218 - 0x7A];

    bool isActive() const { return active != 0; }
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

struct EntryView {
    u8 pad[0x70];
    u8 data[0x1A8];

    u8* getData() { return data; }
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

inline Entry* getLocal(void* self) {
    return (Entry*)((unsigned int)self + localIdx() * 0x218 + 0x70);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline u8* getSelectedOrNull(u8* self) {
    unsigned int idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return 0;
    return (u8*)((unsigned int)self + idx * 0x218 + 0x70);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline Entry* getSelectedA(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return getLocal(self);

    Entry* entry = (Entry*)((unsigned int)self + index * 0x218 + 0x70);
    u8 active = entry->active;
    if (active == 0)
        return getLocal(self);
    return entry;
}

// TODO: clean up, give variables real names
inline u8* getSelected(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return (u8*)getLocal(self);

    u8* p = self + idx * 0x218;
    u8* entry = p + 0x70;
    if (!((p[0xE8] >> 7) & 1))
        return (u8*)getLocal(self);
    return entry;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800CA18C(void* self) {
    u8 r31;
    u8* e;
    int sub;
    u8 player;
    u8* slot;
    u8* flag;
    int i;
    int count;
    u8* base = (u8*)self;

    flag = base + 0x51;
    slot = base;
    count = 0;
    i = 0;

    do {
        int isLocal;
        if (i < 0 || i >= 4) {
            isLocal = 0;
        } else {
            u8 idx = localIdx();
            isLocal = 0;
            if (slot[0x4C] == idx && !((*flag >> 7) & 1))
                isLocal = 1;
        }

        if (isLocal) {
            if (!((*flag >> 7) & 1))
                count++;
        } else {
            player = slot[0x4C];
            sub = slot[0x4D];
            int cond = (base[0xFCA] >> 5) & 1;

            if (cond == 0) {
                e = getSelectedOrNull(base);

                if (e == 0)
                    e = (u8*)getLocal(base);

                r31 = e[0x79];
                int v;
                if (r31 >= 4) {
                    v = 0;
                } else {
                    Entry* t = getSelectedA(base);
                    v = (t->states[r31] == 1);
                }

                u8 pick = v ? e[0x79] : 0xFF;
                cond = (pick == localIdx());
            }

            u8 result;
            if (cond != 0 && ((*flag >> 7) & 1)) {
                result = 0;
            } else if (player == 4) {
                result = 0;
            } else if (player > 4) {
                result = 0;
            } else {
                u8* g = getSelected(base);
                int v2;
                if ((g + player)[0x68] != 1) {
                    v2 = 0;
                } else {
                    s32 w = *(s32*)(g + 0x84 + player * 0x18 + sub * 8);
                    v2 = ((w >> 24) == 1);
                }

                if (v2)
                    result = (base + player * 0x218)[0xC5];
                else
                    result = 0;
            }

            if (result)
                count++;
        }

        i++;
        slot += 8;
        flag += 8;
    } while (i < 4);

    return count;
}
}

extern "C" void fn_800CA498(muWifiInterfaceTask* self, int playerAreaNo, u8 charKind, int color) {
    if (playerAreaNo < 0 || playerAreaNo >= 4) {
        netReport("setCharKind:Err playerAreaNo %d\n", playerAreaNo);
        return;
    }
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiPlayerArea* area = &self->m_playerAreas[playerAreaNo];
    if (area->m_aid != myAid) {
        myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        netReport("setCharKind:Err myAID%d != playerArea[%d].AID%d%d\n", myAid, playerAreaNo, area->m_aid);
        return;
    }
    if (area->unk5_b7) {
        return;
    }
    int local = area->m_localPlayer;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    u8* infoPtr = reinterpret_cast<u8*>(&self->m_aidInfos[myAid]);
    *(infoPtr + local * 8 + 0x3A) = charKind;
    if (color >= 0) {
        *(infoPtr + local * 8 + 0x3B) = color;
    }
    reinterpret_cast<u8*>(self)[0xFCA] |= 2;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[myAid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: setTeamColor looks up the slot owned by the own AID in the table at 0x4C and stores the color in the own AID info.
extern "C" void fn_800CA5F8(muWifiInterfaceTask* self, int slot, u8 color) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* entry = reinterpret_cast<u8*>(self) + slot * 8;
    if (entry[0x4C] == aid) {
        int index = entry[0x4D];
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        reinterpret_cast<Slot8*>(reinterpret_cast<u8*>(&self->m_aidInfos[aid]) + 0x3C)[index].unk0 = color;
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 1;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

u8 muWifiInterfaceTask::getTeamColor(int index) {
    int localPlayer = m_playerAreas[index].m_localPlayer;
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    return m_aidInfos[aid].m_localPlayers[localPlayer].m_teamColor;
}

// HYPOTHESIS: setStageKind stores the stage of the own AID and flags the info for sending.
extern "C" void fn_800CA73C(muWifiInterfaceTask* self, int stage) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    info[0x52] = stage;
    fn_8010F960(stage, info + 0x53, info + 0xC, 0);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: setRuleMastersRule stores the rule master's rule as both the cached and the current rule.
extern "C" void fn_800CA7E8(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule) {
    self->unk1000[0] = *rule;
    self->unk1000[1] = *rule;
    self->unkFC9 |= 0x40;
}

// HYPOTHESIS: setGameRule stores the current rule and flags it as set.
extern "C" void fn_800CA988(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule) {
    self->unk1000[1] = *rule;
    self->unkFC9 |= 0x10;
}

namespace jj_800CAA60 {

extern "C" int isParent__6NtBaseFv(void);
extern "C" u8 getParentAID__7NetworkFv(void);
extern "C" u8 getMyAID__7NetworkFv(void);
extern "C" int fn_8014592C(int);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);
extern "C" void setSequenceWatch__10NtMatchingFii(int, int, int);

extern "C" int lbl_805A03A8;
extern "C" int lbl_805A0434;

struct Entry {
    u8 pad0[0x56];
    u8 localFlags : 7;
    u8 lowFlag : 1;
    u8 padBeforeActive[0x78 - 0x57];
    u8 active : 1;
    u8 flags : 7;
    u8 pad1[0x218 - 0x79];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8* getInitial(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return 0;
    return (u8*)&((Parent*)self)->entries[idx];
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline u8* getSelectedForState(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) {
        u8 local = getMyAID__7NetworkFv();
        if (local == 0xFF) local = 4;
        return self + local * 0x218 + 0x70;
    }
    u8* p = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
    if (!((Entry*)p)->active) {
        u8 local = getMyAID__7NetworkFv();
        if (local == 0xFF) local = 4;
        return self + local * 0x218 + 0x70;
    }
    return p;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline int countPlayers(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    s8* p;
    if (idx == 0xFF)
        p = 0;
    else
        p = (s8*)(self + idx * 0x218 + 0x70);
    int count;
    if (p == 0) {
        count = 1;
    } else {
        count = 0;
        if (p[0x68] == 1) count = 1;
        if (p[0x69] == 1) count++;
        if (p[0x6A] == 1) count++;
        if (p[0x6B] == 1) count++;
    }
    return count;
}

inline bool readyStatus(u8* self) {
    u8* p = getInitial(self);
    if (p == 0)
        return 0;
    u8 flags = p[0x78];
    if ((flags >> 7) & 1)
        return (flags >> 6) & 1;
    return 0;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800CAA60(u8* self) {
    u8* initial;
    u8 slot;
    u8* owner;
    int sub;
    u8 player;
    u8* record;
    u8* flag;
    unsigned int i;
    int matches;
    int row;

    if (isParent__6NtBaseFv() != 0) {
        getParentAID__7NetworkFv();
        initial = getInitial(self);
        u8 idx;

        if ((self[0xFC9] >> 3) & 1) {
            if (initial[0x6C] != 0xFF)
                return 0;
            i = 0;
            do {
                u8* p = getSelectedForState(self);
                if ((u32)(p[(u8)i + 0x68] - 2) <= 1)
                    return 0;
                i++;
            } while (i < 4);
        }

        u8 countIdx = getParentAID__7NetworkFv();
        s8* countEntry;
        if (countIdx == 0xFF)
            countEntry = 0;
        else
            countEntry = (s8*)(self + countIdx * 0x218 + 0x70);
        int count;
        if (countEntry == 0) {
            count = 1;
        } else {
            count = 0;
            if (countEntry[0x68] == 1) count = 1;
            if (countEntry[0x69] == 1) count++;
            if (countEntry[0x6A] == 1) count++;
            if (countEntry[0x6B] == 1) count++;
        }
        if (count < 2)
            return 0;

        matches = 0;
        row = 0;
        record = self;
        flag = self + 0x51;
        do {
            player = record[0x4C];
            sub = record[0x4D];
            int cond = (self[0xFCA] >> 5) & 1;
            if (!cond) {
                idx = getParentAID__7NetworkFv();
                if (idx == 0xFF)
                    owner = 0;
                else
                    owner = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
                if (owner == 0) {
                    u8 local = getMyAID__7NetworkFv();
                    if (local == 0xFF) local = 4;
                    owner = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                }
                slot = owner[0x79];
                int valid;
                if (slot >= 4) {
                    valid = 0;
                } else {
                    u8* target;
                    idx = getParentAID__7NetworkFv();
                    if (idx == 0xFF) {
                        u8 local = getMyAID__7NetworkFv();
                        if (local == 0xFF) local = 4;
                        target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                    } else {
                        target = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
                        if (!((target[0x78] >> 7) & 1)) {
                            u8 local = getMyAID__7NetworkFv();
                            if (local == 0xFF) local = 4;
                            target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                        }
                    }
                    valid = (target[slot + 0x68] == 1);
                }
                u8 pick = valid ? owner[0x79] : 0xFF;
                u8 local = getMyAID__7NetworkFv();
                if (local == 0xFF) local = 4;
                cond = (pick == local);
            }

            u8 value;
            if (cond && ((flag[0] >> 7) & 1)) {
                value = 0;
            } else if (player == 4) {
                value = 0;
            } else if (player > 4) {
                value = 0;
            } else {
                u8* target;
                idx = getParentAID__7NetworkFv();
                if (idx == 0xFF) {
                    u8 local = getMyAID__7NetworkFv();
                    if (local == 0xFF) local = 4;
                    target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                } else {
                    u8* base = self + idx * 0x218;
                    target = base + 0x70;
                    if (!((base[0xE8] >> 7) & 1)) {
                        u8 local = getMyAID__7NetworkFv();
                        if (local == 0xFF) local = 4;
                        target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                    }
                }
                int valid;
                if (target[player + 0x68] != 1) {
                    valid = 0;
                } else {
                    int word = *(int*)(target + 0x84 + player * 0x18 + sub * 8);
                    valid = ((word >> 24) == 1);
                }
                if (valid)
                    value = self[player * 0x218 + 0xC5];
                else
                    value = 0;
            }
            if ((int)value == 3)
                matches++;
            row++;
            record += 8;
            flag += 8;
        } while (row < 4);

        if (matches != self[0xFD5])
            return 0;
        int mode = *(int*)(self + 0x6C);
        if (mode == 5 && matches < 4 && *(u16*)(self + 0xFDA) != 0)
            return 0;
        if (mode == 7 && matches < 4)
            return 0;
        if (!fn_8014592C(lbl_805A03A8))
            return 0;

        if (!((initial[0x78] >> 6) & 1)) {
            initial[0x78] |= 0x40;
            idx = getMyAID__7NetworkFv();
            if (idx == 0xFF) idx = 4;
            u8* q = self + idx * 0x218;
            ((Entry*)(q + 0x70))->lowFlag = 0;
            fn_800D0AE0(self, q);
            fn_80145B98(lbl_805A03A8, 0xFE);
            netReport("親がゲーム開始条件成立を送りました。プレイヤー数 %d\n", matches);
            setSequenceWatch__10NtMatchingFii(lbl_805A0434, 1, 0x3C);
        }
        return 1;
    }

    if ((*(int*)(self + 0xFCC) >> 24) != 4)
        return 0;
    int value = readyStatus(self);
    if (!((self[0xFC9] >> 5) & 1) && value != 0) {
        self[0xFC9] |= 0x20;
        netReport("子がゲーム開始条件成立を受け取りました\n");
        setSequenceWatch__10NtMatchingFii(lbl_805A0434, 1, 0x3C);
    }
    return value;
}
}

bool muWifiInterfaceTask::isPlayerAssignRecieved() {
    if (!((unkFC9 >> 4) & 1)) {
        return false;
    }
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport("isPlayerAssignRecieved:この期に及んで親が消えました\n");
        NtMatching::setErrorStatus(12);
        return false;
    }
    if ((info->unk78_b3 >> 2) & 1) {
        u8 ownAid = Network::getMyAID();
        if (ownAid == 0xFF) { ownAid = 4; }
        m_aidInfos[ownAid].unk3 = info->unk3;
    }
    return (info->unk78_b3 >> 2) & 1;
}

u8 muWifiInterfaceTask::getAssignedPlayerKind(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    u8* kind;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        kind = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        kind = NULL;
    } else {
        kind = &info->unkE4[index].unk0;
    }
    if (kind == NULL) {
        return 3;
    }
    return *kind;
}

// HYPOTHESIS: getAssignedPlayerAID reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB194(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    if (entry == NULL) {
        return 0xFF;
    }
    return entry[1];
}

u8 muWifiInterfaceTask::getAssignedPlayerContNum(int index) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    int count;
    for (count = 0; count < 4; count++) {
        if (info->unkE4[count].unk0 != 0) {
            break;
        }
    }
    if (index >= count) {
        return 0;
    }
    return index + 1;
}

u8 muWifiInterfaceTask::getLocalPlayerContNum(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    __typeof__(info->unkE4[0])* player;
    if (info == NULL) { netReport("■getAssignedPlayerData:error 親がいません\n"); player = NULL; }
    else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n"); player = NULL;
    } else { player = &info->unkE4[index]; }
    if (player == NULL) { return 0; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    u8 localPlayer = player->unk2Data;
    for (int area = 0; area < 4; area++) {
        if (aid == m_playerAreas[area].m_aid && localPlayer == m_playerAreas[area].m_localPlayer) {
            return m_playerAreas[area].unk2Data;
        }
    }
    return 0;
}

// HYPOTHESIS: getAssignedPlayerCharKind reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB4AC(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    return entry != NULL ? entry[3] : 0x3E;
}

// HYPOTHESIS: getAssignedPlayerColor reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB568(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    return entry != NULL ? entry[4] : 0;
}

u8 muWifiInterfaceTask::getAssignedTeamColor(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->m_assignedPlayers[index].m_teamColor;
}

u16 muWifiInterfaceTask::getAssignedPlayerHandicap(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    __typeof__(info->unkE4[0])* player;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        player = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        player = NULL;
    } else {
        player = &info->unkE4[index];
    }
    if (player == NULL) { return 0; }
    if (m_assignedMeleeRule[4] == 0) { return 0; }
    return player->unk8;
}

u8 muWifiInterfaceTask::getAssignedCpuLevel(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    u8* level;
    if (info == NULL) {
        netReport("■getAssignedPlayerData:error 親がいません\n");
        level = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport("■getAssignedPlayerData:error 親が割り当てを決めていません\n");
        level = NULL;
    } else {
        level = &info->unkE4[index].unk0;
    }
    return level != NULL ? level[6] : 0;
}

u8 muWifiInterfaceTask::getAssignedHomerunRule() {
    return m_assignedHomerunRule;
}

u8 muWifiInterfaceTask::getAssignedKumiteType() {
    return m_assignedKumiteType;
}

u8* muWifiInterfaceTask::getAssignedMeleeRule() {
    return m_assignedMeleeRule;
}

u8 muWifiInterfaceTask::getAssignedStageKind(u8* substage, u32* music) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0xFF;
    }
    if (!((info->unk78_b3 >> 2) & 1)) {
        return 0xFF;
    }
    *substage = info->unk10DData;
    *music = info->unk110;
    netReport("★★getAssignedStageKind stage%d sub%d musicId%d\n", info->unk10C, *substage, *music);
    return info->unk10C;
}

// HYPOTHESIS: muWifiInterfaceTask::getAssignedPlayerAreaNo (map name; kept fn_ because sq_net_* call it through the symbol).
// The player area (0 to 3) of an assigned player, 4 when none is left, -1 for a computer or an empty slot.
extern "C" int fn_800CB8F0(muWifiInterfaceTask* self, int index) {
    int area;
    switch (getAssignedPlayerKindAt(self, index)) {
    case 0: {
        u8* slot = findAssignedPlayerSlot(self, index);
        for (area = 0; area < 4; area++) {
            if (slot[1] == self->m_playerAreas[area].m_aid && slot[2] == self->m_playerAreas[area].m_localPlayer) {
                break;
            }
        }
        if (area >= 4) {
            netReport("getAssignedPlayerAreaNo: playerNo%d not exist\n", index);
            area = -1;
        }
        break;
    }
    case 1: {
        int humansBefore = 0;
        for (int i = 0; i < index; i++) {
            if ((int)getAssignedPlayerKindAt(self, i) == 1) {
                humansBefore++;
            }
        }
        for (area = 0; area < 4; area++) {
            if (!((self->unkFC9 >> 1) & 1) && self->m_playerAreas[area].unk4_b24 == 1) {
                continue;
            }
            if (humansBefore-- <= 0) {
                break;
            }
        }
        break;
    }
    default:
    case 3:
        area = -1;
        break;
    }
    return area;
}

u8 muWifiInterfaceTask::getAssignedDragoon() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->unk78_b2;
}

// TODO: clean up, give variables real names
namespace jj_800CBCB0 {
struct State { u8 padding[0xFCB]; u8 initialized : 1; u8 otherFlags : 7; };

extern "C" {
int _getNetworkError__19muWifiInterfaceTaskFPi(u8*, int*);
int _getNetworkErrorLevel__19muWifiInterfaceTaskFv(void*);
void flushLogToSDCard__Fv();
void netReport__FPCce(const char*, ...);
int isNetCondOnline__6NtBaseFv();
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__16ntFriendInfoSaveFv(void*);
void startSave__16ntFriendInfoSaveFQ25Heaps8HeapTypeb(void*, int, int);
void netMinReport__FPCce(const char*, ...);
extern "C" int s_savingCount__16ntFriendInfoSave;
}

static inline const char* errorName(int idx) {
    const char* names[15] = {
        "None", "Could not connect", "Rush", "No longer service", "Internet config", "No response", "Common", "Nand short",
        "Nand corruped", "App timeout", "App matching", "App senderr", "App syncerr", "App shutdown", "App Melee alone",
    };
    if (idx < 0 || idx >= 15)
        return "Unknown WiFiError";
    return names[idx];
}

extern "C" int fn_800CBCB0(void* self, int* arg1) {
    int idx = _getNetworkError__19muWifiInterfaceTaskFPi((u8*)self, arg1);
    if (idx == 0)
        return idx;
    int r = _getNetworkErrorLevel__19muWifiInterfaceTaskFv(self);
    if (!((State*)self)->initialized) {
        flushLogToSDCard__Fv();
        if (r != 1) {
            netReport__FPCce("■getNetworkError %s dwc:%d level:%d\n", errorName(idx), *arg1, r);
            netMinReport__FPCce("NetError %s dwc:%d level:%d\n", errorName(idx), *arg1, r);
            return idx;
        }
        ((u8*)self)[0xFCB] |= 0x80;
        if (isNetCondOnline__6NtBaseFv() && s_savingCount__16ntFriendInfoSave == 0) {
            void* obj = __nw__FUlQ25Heaps8HeapType(0x48, 6);
            if (obj) obj = __ct__16ntFriendInfoSaveFv(obj);
            if (obj) startSave__16ntFriendInfoSaveFQ25Heaps8HeapTypeb(obj, 6, 1);
        }
    }
    if (s_savingCount__16ntFriendInfoSave != 0) {
        netReport__FPCce("getNetworkError:SAVE中\n");
        return 0;
    }
    netReport__FPCce("■getNetworkError %s dwc:%d level:%d\n", errorName(idx), *arg1, r);
    netMinReport__FPCce("NetError %s dwc:%d level:%d\n", errorName(idx), *arg1, r);
    return idx;
}
}

int muWifiInterfaceTask::_getNetworkError(int* code) {
    *code = 0;
    if (m_appNetworkError[0] != 0) {
        return m_appNetworkError[0];
    }
    if (&g_Network == NULL) {
        return 0;
    }
    int error = lbl_805A03E8;
    if (error == 0) {
        return 0;
    }
    if (error == 1) {
        *code = lbl_805A03F0;
        return exchangeDWCErrorCode(*code);
    }
    if (!unkFCB_b7) {
        NtBase::setMatchingStatus(10);
    }
    if (error == 7) {
        *code = lbl_805A03F0;
        return exchangeDWCErrorCode(*code);
    }
    switch (error) {
    case 2:
    case 3: return 13;
    case 8: return 9;
    case 4: return 10;
    case 5: return 10;
    case 6: return 13;
    case 9: return 11;
    case 10: return 12;
    case 11: return 11;
    case 12: return 11;
    case 13: return 11;
    case 14: return 13;
    default: return 0;
    }
}

void muWifiInterfaceTask::setAppNetworkError(int error, int detail) {
    if (!unkFCB_b7) {
        m_appNetworkError[0] = error;
        m_appNetworkError[1] = detail;
    }
}

int muWifiInterfaceTask::getNetworkErrorLevel() {
    int level = _getNetworkErrorLevel();
    if (level == 0) { return level; }
    if (!unkFCB_b7) {
        flushLogToSDCard();
        if (level != 1) {
            netReport("getNetworkErrorLevel:%d\n", level);
            return level;
        }
        unkFCB_b7 = true;
        if (NtBase::isNetCondOnline() && ntFriendInfoSave::isNotSaving()) {
            ntFriendInfoSave* save = new ((Heaps::HeapType)6) ntFriendInfoSave;
            if (save != NULL) { save->startSave((Heaps::HeapType)6, true); }
        }
    }
    if (!ntFriendInfoSave::isNotSaving()) {
        netReport("getNetworkErrorLevel:SAVE中\n");
        return 0;
    }
    netReport("getNetworkErrorLevel:%d\n", level);
    return level;
}

int muWifiInterfaceTask::_getNetworkErrorLevel() {
    int level = m_appNetworkError[1];
    if (level != 0) { return level; }
    if (&g_Network == NULL) { return 0; }
    int error = lbl_805A03E8;
    if (error == 0) { return 0; }
    switch (error) {
    case 1: case 2: case 3: return 1;
    case 4: return 2;
    case 6: return 1;
    case 7:
        switch (lbl_805A03F4) {
        case 0: return 0;
        case 1: return 2;
        case 2: case 3: case 6: return 1;
        case 7: return 3;
        default: return 1;
        }
    case 8: return 2;
    case 9: return 2;
    case 10: return 2;
    case 11: return 2;
    case 12: return 2;
    case 13: return 2;
    case 14: return 1;
    default: return 0;
    }
}

int muWifiInterfaceTask::getNetcond() {
    int condition = gUnk805a03d8;
    if (condition < 3) {
        return 0;
    }
    if (condition == 3) {
        return 1;
    }
    if (condition == 4) {
        return 2;
    }
    if (condition == 7) {
        return 3;
    }
    netReport("Unknown Network::Netcond %d\n", condition);
    return 0;
}

// HYPOTHESIS: startWatching publishes wifi status 7, the same update as putMyWifiStatus.
extern "C" void fn_800CC440(muWifiInterfaceTask* self) {
    ntFriendInfo* friendInfo = ntFriendInfo::getInstance();
    friendInfo->unk0->unk450[0x127] = 7;
    g_Network.m_userData->unk0[0x33F4] = 1;
    netReport("Send wifi status %d\n", 7);
    netMinReport__FPCce("Send wifi status %d\n", 7);
    if (NtBase::isParent()) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &self->m_aidInfos[aid];
        }
        if (info != NULL) {
            reinterpret_cast<WifiStatusWord*>(reinterpret_cast<u8*>(info) + 0x7C)->unk0_b27 = 7;
            aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            u8* own = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
            reinterpret_cast<FlagByte*>(&own[0x56])->unk0_b0 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
    }
}

bool muWifiInterfaceTask::startMatchingAnybody(int arg) {
    const char* sequenceName = gfSceneManager::getInstance()->m_currentSequence->m_sequenceName;
    if (strcmp(sequenceName, "sqNetAnyOkiraku") == 0) {
        netReport("おきらく乱闘でマッチングを開始しました。\n");
        fn_800CCF30(this, 4, 5, 1, -1);
    } else if (strcmp(sequenceName, "sqNetAnyTeamMelee") == 0) {
        netReport("チームバトルでマッチングを開始しました。\n");
        fn_800CCF30(this, 4, 7, 1, -1);
    }
    (void)arg;
    return true;
}
// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_80457DA0[0x28] = "タイム乱入でマッチングを開始しました。\n";


void muWifiInterfaceTask::startMatchingDaiRantou(int arg) {
    netReport("大乱闘のサーバとしてマッチングを開始しました。\n");
    __typeof__(unk1000[0])* rule = &unk1000[1];
    memset(rule, 0, sizeof(*rule));
    rule->unk1 = 0;
    rule->unk2 = 2;
    rule->unk3 = 2;
    rule->unk4 = 0;
    rule->unk5 = 10;
    rule->unk6 = 1;
    rule->unk7 = 0;
    rule->unk9 = 0;
    rule->unk8 = 0;
    rule->unkC = 0;
    rule->unkA = 0;
    unk1000[0] = unk1000[1];
    fn_800CCF30(this, arg, 0, 2, -1);
}

void muWifiInterfaceTask::connectMatchingDaiRantou(int arg) {
    netReport("大乱闘のクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 0, 3, arg);
}

void muWifiInterfaceTask::startMatchingBattle100(int arg) {
    netReport("百人組み手のサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 1, 2, -1);
}

void muWifiInterfaceTask::connectMatchingBattle100(int arg) {
    netReport("百人組み手のクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 1, 3, arg);
}

void muWifiInterfaceTask::startMatchingHomerun(int arg) {
    netReport("ホームランコンテストのサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 2, 2, -1);
}

void muWifiInterfaceTask::connectMatchingHomerun(int arg) {
    netReport("ホームランコンテストのクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 2, 3, arg);
}

void muWifiInterfaceTask::startMatchingBossBattle(int arg) {
    netReport("ボスバトルのサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 3, 2, -1);
}

void muWifiInterfaceTask::connectMatchingBossBattle(int arg) {
    netReport("ボスバトルのクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 3, 3, arg);
}

bool muWifiInterfaceTask::isEqualServerGameMode() {
    u8 index = unkFD8;
    if (index >= 0x40) { return false; }
    u8 status = getFriendStatusWiFiStatus(index);
    switch (status) {
    case 19:
    case 23:
    case 25:
        return unk6CData == 0;
    case 20:
    case 26:
        return unk6CData == 1;
    case 21:
    case 27:
        return unk6CData == 2;
    default:
        netReport("isEqualServerGameMode:gameMode:%d  wifiStatus:%d\n", unk6CData, status);
        return false;
    }
}

extern "C" int fn_800CCA9C(muWifiInterfaceTask* self, int* errorIndex, int* errorCode) {
    if (errorCode != NULL) {
        *errorCode = 0;
    }
    if (errorIndex != NULL) {
        *errorIndex = 0;
    }
    if (gUnk805a03d8 == 0) {
        return 0;
    }
    if (lbl_805A03F0 != 0) {
        if (errorCode != NULL) {
            *errorCode = lbl_805A03F0;
        }
        if (errorIndex != NULL) {
            *errorIndex = self->exchangeDWCErrorCode(*errorCode);
        }
        return 3;
    }
    if (self->unkFCC_b24 == 6) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 7;
    }
    if (self->unkFCC_b24 == 7) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    if (self->unkFCC_b24 == 5) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    if (self->unkFCC_b24 != 4 && !self->isEqualServerGameMode()) {
        netReport("getConnectMatchingResult:approvalStep:%d\n", self->unkFCC_b24);
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    s32 connecting = isNtMatchingConnecting();
    s32 res = 2;
    if (connecting) {
        res = 1;
    }
    return res;
}

extern "C" void fn_800CCCE8(muWifiInterfaceTask* self) {
    if (!NtBase::isParent()) {
        return;
    }
    muWifiAIDInfo* parent;
    u8 parentAid = Network::getParentAID();
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    parent->unk78_b4 = 1;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    reinterpret_cast<FlagByte*>(reinterpret_cast<u8*>(&self->m_aidInfos[myAid]) + 0x56)->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    union {
        u8 u;
        bool b;
    } liveBitmap;
    liveBitmap.u = self->getGlobalLiveAIDBitmap();
    u8 pAid = Network::getParentAID();
    netReport("親AID%dがマッチングの締め切りを要求しました。 liveBitmap = %X\n", pAid, liveBitmap.u);
    lbl_805A0434->requestSuspendMatching(true, liveBitmap.b);
}

// HYPOTHESIS: isCloseMatching reads the close flag of the matching manager.
int muWifiInterfaceTask::isCloseMatching() {
    return lbl_805A0434->unk33F6;
}

// HYPOTHESIS: endMatching stays under its fn_ name; it is not a member in the map.
extern "C" void fn_800CCEC4(muWifiInterfaceTask* self) {
    // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
    NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
    muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(self);
    fields->unk1048 = 0;
    fields->unk104C = 0;
    base->clearAppErrorStatus();
}

void muWifiInterfaceTask::clearAppError() {
    m_appNetworkError[0] = 0;
    m_appNetworkError[1] = 0;
    reinterpret_cast<NtBase*>(this)->clearAppErrorStatus();
}

bool muWifiInterfaceTask::isEndMatchingEnd() {
    return gUnk805a03d8 == 3;
}

extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int maxNodes, int mode, int type, int extra) {
    Network* network = &g_Network;
    if (gUnk805a03d8 != 3) {
        netReport("マッチングを開始できる状態ではありません netCond:%d\n", gUnk805a03d8);
        NtMatching::setErrorStatus(0xD);
        return true;
    } else {
        resetMatching__7NetworkFv(network);
        fn_800CF22C(self);
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* own = &self->m_aidInfos[myAid];
        lbl_805A0420.init(OSGetTick());
        u32 seed = lbl_805A0420.generate();
        srand(seed);
        srandi(seed);
        netReport("Shuffle global random seed = %.8X\n", seed);
        myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* seeded = &self->m_aidInfos[myAid];
        seeded->unk130[0] = seed >> 24;
        seeded->unk130[1] = seed >> 16;
        seeded->unk130[2] = seed >> 8;
        seeded->unk130[3] = seed;
        if (NtBase::isParent()) {
            u8 aid = Network::getParentAID();
            self->m_aidInfos[aid].unk210_b6 = 1;
        }
        self->unk6CData = mode;
        own->unk7B_8 = mode;
        MuWifiModeEntry* entry = &lbl_80457158[self->unk6CData];
        MuWifiModeFlags* modeFlags = (MuWifiModeFlags*)&self->unkFC9;
        modeFlags->bit3 = entry->isHostMode;
        modeFlags->bit7 = entry->keepsInfo;
        self->unkFD8 = 0xFF;
        modeFlags->bit6 = 0;
        modeFlags->bit5 = 0;
        modeFlags->bit4 = 0;
        self->unkFCA_b0 = 0;
        self->unkFCA_b7 = 1;
        self->unkFCA_b6 = 0;
        self->unkFCA_b5 = 0;
        self->unkFCA_b2 = 1;
        self->unkFCA_b1 = 0;
        if (type == 2) {
            own->unk78_b7 = 1;
        }
        int rule = 1;
        if (!modeFlags->bit7) {
            memset(own->unk1E0, 0, 10);
            memset(own->unk1EA, 0, 0x1E);
            memset(own->unk208, 0x78, 3);
            memset(self->m_aidInfos[muWifiGetMyAIDClamped()].m_shortComment, 0, 0xA0);
        }
        if (type == 1) {
            startMatching__7NetworkFiii(network, type, maxNodes, -1);
            rule = entry->hostStatus;
            self->unkFCC_b24 = 1;
        } else if (type == 2) {
            startMatching__7NetworkFiii(network, type, maxNodes, -1);
            rule = entry->hostStatus;
            self->unkFCA_b5 = 1;
            self->unkFCC_b24 = 4;
        } else if (type == 3) {
            netReport("クライアントとしてindex%dとマッチングを開始しました\n", extra);
            self->unkFD8 = extra;
            startMatching__7NetworkFiii(network, type, maxNodes, extra);
            rule = entry->clientStatus;
            self->unkFCC_b24 = 1;
            own->unk38Slots[0].unk0_b24 = 0;
        }
        self->m_playerAreas[0].m_aid = muWifiGetMyAIDClamped();
        self->m_playerAreas[0].m_localPlayer = 0;
        self->m_playerAreas[0].unk4_b24 = 1;
        self->m_playerAreas[0].unk2[1] = 0;
        UnkFriendInfo* friendInfo = ntFriendInfo::getInstance()->unk0;
        friendInfo->unk450[0x128] = 1;
        MU_WIFI_PUT_STATUS_AT(self, rule);
    }
    return true;
}
extern "C" bool fn_800CD340(muWifiInterfaceTask* self) {
    muWifiInterfaceTask::Unk1000Rule* rule;
    Network* network = &g_Network;
    if (gUnk805a03d8 != 3) {
        netReport("マッチングを開始できる状態ではありません\n");
        return false;
    }
    MuWifiModeEntry* entry = &lbl_80457158[self->unk6CData];
    MuWifiModeFlags* modeFlags = (MuWifiModeFlags*)&self->unkFC9;
    modeFlags->bit6 = 0;
    modeFlags->bit5 = 0;
    modeFlags->bit4 = 0;
    self->unkFD8 = 0xFF;
    self->unkFCA_b6 = 0;
    self->unkFCA_b5 = 0;
    self->unkFCA_b2 = 1;
    self->unkFCA_b1 = 0;
    network->retryMatching(1, entry->unk1);
    self->unkFCC_b24 = 1;
    if (self->unkFD4 != 4) {
        *(UnkAIDInfoCopy*)&self->m_aidInfos[4] = *(UnkAIDInfoCopy*)&self->m_aidInfos[self->unkFD4];
    }
    self->m_aidInfos[4].unk38Slots[0].unk0_b24 = 1;
    u8* destination;
    const u8* source;
    int count;
    source = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    destination = self->m_aidInfos[4].unk1E0;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    NetworkUserData* userData = network->m_userData;
    self->m_aidInfos[4].unk1D8Id = userData != NULL ? (u64)userData->unk3448 : 0;
    if (self->m_aidInfos[4].unk55 == 0) {
        self->m_aidInfos[4].unk55 = 1;
        netReport("retryMatchingWiFi:meleeMenuSeqが未定義です\n");
    }
    self->m_playerAreas[0].m_aid = 4;
    self->m_playerAreas[0].m_localPlayer = 0;
    self->m_playerAreas[0].unk5_b7 = 0;
    for (int i = 1; i < 4; i++) {
        muWifiClearPlayerArea(&self->m_playerAreas[i]);
    }
    for (u8 aid = 0; aid < 4; aid++) {
        fn_800CF770(self, aid);
    }
    MuWifiModeFlags* flags = (MuWifiModeFlags*)&self->unkFC9;
    flags->bit7 = 0;
    flags->bit6 = 0;
    flags->bit5 = 0;
    flags->bit4 = 0;
    flags->bit3 = 0;
    flags->bit2 = 0;
    flags->bit1 = 0;
    flags->bit0 = 0;
    self->unkFCA_b3 = 0;
    self->unkFCA_b7 = 1;
    self->unkFD0Data = 0;
    self->unkFD4 = 4;
    self->unkFD3 = 0xFF;
    self->unkFD5 = 1;
    self->unkFD6 = 1;
    self->unkFD7 = 4;
    self->m_limitTime = 0;
    self->unkFDE = 0;
    self->unkFC8_b24 = 0;
    memset(self->unkFDF, 0, 4);
    memset(self->unkFE3, 0, 12);
    memset(self->m_playerLive, 0, 4);
    memset(self->m_playerLiveTime, 0, 8);
    rule = &self->unk1000[1];
    memset(rule, 0, sizeof(*rule));
    rule->unk1 = 0;
    rule->unk2 = 2;
    rule->unk3 = 2;
    rule->unk4 = 0;
    rule->unk5 = 10;
    rule->unk6 = 1;
    rule->unk7 = 0;
    rule->unk9 = 0;
    rule->unk8 = 0;
    rule->unkC = 0;
    rule->unkA = 0;
    self->unk1000[0] = self->unk1000[1];
    muWifiAIDInfo* own = &self->m_aidInfos[muWifiGetMyAIDClamped()];
    own->unk56_b4 = 0;
    own->unk78_b3_lo = 1;
    own->unk4Data = srSystemGetRevisionNumber();
    int kind;
    u64 usable = 0;
    for (kind = 0; kind < 0x23; kind++) {
        if (isCharUsable__6muMenuFiii(kind)) {
            usable |= (u64)1 << kind;
        }
    }
    netReport("My usableCharBit %.16llX\n", usable);
    own->unk28 = usable;
    own->unk30 = fn_80052250();
    own->unk56_b2 = 0;
    own->unk8 = 0;
    own->unk3 = 0xFF;
    own->unk210_b7 = 0;
    own->unk210_b6 = 0;
    own->unk57_b7 = 0;
    lbl_805A02A8 = 0;
    self->unkFCD = 0xFF;
    self->unkFCE = 0;
    self->unkFCF = 0;
    own->unk78_b4 = 0;
    own->unk7B_8 = self->unk6CData;
    own->unk64_b2 = 0;
    own->unk65_b1 = 0;
    own->unk66 = 2;
    own->unk67 = 1;
    own->unk7D_b2_6 = 0;
    own->unk7E_b1 = 0;
    own->unk7F = 2;
    own->unk80 = 1;
    self->unkFFCData[0] &= 3;
    self->unkFFD_b1 = 0;
    self->unkFFE = 2;
    self->unkFFF = 1;
    NtMatching* matching = lbl_805A0434;
    fn_8014BF68(matching, 0);
    matching->unk3430 = 0;
    return true;
}

namespace jj_800CD934 {
#pragma switch_tables on

typedef unsigned char u8;

extern "C" int gUnk805a03d8;
extern "C" int lbl_805A03A8;

extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void netReport__FPCce(const char*, ...);
extern "C" void netMinReport__FPCce(const char*, ...);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);
extern "C" void setDirtyFlag__12ntFriendInfoFb(void*, int);

struct NetworkData {
    char pad[0x33F4];
    u8 flag;
};

struct Network {
    char pad[0x30];
    NetworkData* data;
};

extern "C" Network g_Network;

struct Flags {
    u8 rest : 7;
    u8 flag : 1;
};

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 unk79;
    u8 pad2[2];
    unsigned int state : 5;
    unsigned int rest : 27;
    u8 pad3[0x218 - 0x80];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 index = getMyAID__7NetworkFv();
    if (index == 0xFF)
        index = 4;
    return index;
}

inline Entry* getLocal(void* self) {
    return &((Parent*)self)->entries[localIdx()];
}

// TODO: clean up, give variables real names
inline Entry* getSelectedA(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return getLocal(self);
    Entry* entry = &((Parent*)self)->entries[index];
    if (!entry->active)
        return getLocal(self);
    return entry;
}

// TODO: clean up, give variables real names
inline u8* getSelected(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return (u8*)getLocal(self);
    u8* p = self + index * 0x218;
    u8* entry = p + 0x70;
    if (!((p[0xE8] >> 7) & 1))
        return (u8*)getLocal(self);
    return entry;
}

#define SET_STATUS(value)                                                    \
    do {                                                                     \
        ntFriendInfo* info = ntFriendInfo::getInstance();                     \
        (*(u8**)info)[0x577] = (value);                                      \
        g_Network.data->flag = 1;                                            \
        netReport__FPCce("Send wifi status %d\n", (value));                            \
        netMinReport__FPCce("Send wifi status %d\n", (value));                                 \
        if (isParent__6NtBaseFv() != 0) {                                           \
            u8 index = getParentAID__7NetworkFv();                                       \
            Entry* entry;                                                    \
            if (index == 0xFF)                                              \
                entry = 0;                                                   \
            else                                                             \
                entry = &((Parent*)self)->entries[index];                    \
            if (entry != 0) {                                               \
                entry->state = (value);                                     \
                u8 local = getMyAID__7NetworkFv();                                   \
                if (local == 0xFF)                                          \
                    local = 4;                                               \
                u8* p = base + local * 0x218;                               \
                ((Flags*)(p + 0xC6))->flag = 0;                             \
                fn_800D0AE0(self, p);                                       \
                fn_80145B98(lbl_805A03A8, 0xFE);                            \
            }                                                                \
        }                                                                    \
    } while (0)

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800CD934(void* self, u8 count) {
    u8* base = (u8*)self;

    if (gUnk805a03d8 == 4) {
        u8 selected;
        Entry* entry;
        int sub;
        u8 player;

        player = base[0x4C];
        sub = base[0x4D];
        int cond = (base[0xFCA] >> 5) & 1;

        if (cond == 0) {
            u8 index = getParentAID__7NetworkFv();
            if (index == 0xFF)
                entry = 0;
            else
                entry = &((Parent*)base)->entries[index];

            if (entry == 0)
                entry = getLocal(base);

            selected = entry->unk79;
            int valid;
            if (selected >= 4) {
                valid = 0;
            } else {
                Entry* current = getSelectedA(base);
                valid = current->states[selected] == 1;
            }

            u8 pick = valid ? entry->unk79 : 0xFF;
            cond = pick == localIdx();
        }

        if (cond != 0 && ((base[0x51] >> 7) & 1)) {
            player = 0;
        } else if (player == 4) {
            player = 0;
        } else if (player > 4) {
            player = 0;
        } else {
            u8* current = getSelected(base);
            int valid;
            if ((current + player)[0x68] != 1) {
                valid = 0;
            } else {
                s32 word = *(s32*)(current + 0x84 + player * 0x18 + sub * 8);
                valid = (word >> 24) == 1;
            }

            if (valid)
                player = (base + player * 0x218)[0xC5];
            else
                player = 0;
        }

        if (player == 0)
            player = 1;

        int players = player;

        if (base[0xFD6] != count) {
            base[0xFD6] = count;
            u8* info = *(u8**)ntFriendInfo::getInstance();
            if (count > 4)
                count = 4;
            info[0x578] = count;

            if (isParent__6NtBaseFv() != 0) {
                switch (*(unsigned int*)(base + 0x6C)) {
                case 0:
                    if (base[0xFD6] >= 4) {
                        SET_STATUS(0x19);
                    } else if (players != 4) {
                        SET_STATUS(0x13);
                    } else {
                        SET_STATUS(0x17);
                    }
                    break;

                case 1:
                    if (players < 4) {
                        if (base[0xFD6] >= 2) {
                            SET_STATUS(0x1A);
                        } else {
                            SET_STATUS(0x14);
                        }
                    }
                    break;

                case 7:
                    if (players < 4) {
                        if (base[0xFD6] >= 4) {
                            SET_STATUS(0x0A);
                        } else {
                            SET_STATUS(0x0E);
                        }
                    }
                    break;

                case 2:
                    if (players < 4) {
                        if (base[0xFD6] >= 2) {
                            SET_STATUS(0x1B);
                        } else {
                            SET_STATUS(0x15);
                        }
                    }
                    break;

                case 3:
                case 5:
                case 6:
                    break;
                }
            }

            g_Network.data->flag = 1;
            setDirtyFlag__12ntFriendInfoFb(ntFriendInfo::getInstance(), 1);
        }
    }
}
}

// HYPOTHESIS: muWifiInterfaceTask::restartMatching (map name; muSelCharTask_initProc calls it by the symbol).
// Starts the matching again after a game: resets the shared info, lets the parent ask the others to suspend and publishes
// the wifi status for the rule that was played.
extern "C" void fn_800CE3F4(muWifiInterfaceTask* self) {
    self->resetLimitTime(self->unk1050Data);
    fn_800CFA64(self);
    self->unkFCA_b5 = 0;
    self->unkFC9_b6 = 0;
    self->unkFC9_b5 = 0;
    self->unkFC9_b4 = 0;
    self->unkFCA_b0 = 0;
    if (!NtBase::isParent()) {
        return;
    }
    if (NtBase::isParent()) {
        muWifiGetParentAIDInfo(self)->unk78_b4 = 0;
        muWifiSendAIDInfo(self, false, 0xFE);
        u8 liveBits = self->getGlobalLiveAIDBitmap();
        u8 parentAid = Network::getParentAID();
        netReport("親AID%dがマッチングの再開を要求しました。\n", parentAid);
        union {
            u8 u;
            bool b;
        } liveBitmap;
        liveBitmap.u = liveBits;
        lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
    }
    switch (self->unk6CData) {
    case 5:
        MU_WIFI_PUT_STATUS_AT(self, 0xC);
        break;
    case 0:
        if (self->unkFD6 < 4) {
            MU_WIFI_PUT_STATUS_AT(self, 0x13);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, 3);
        }
        break;
    case 1:
        if (self->unkFD6 < 2) {
            MU_WIFI_PUT_STATUS_AT(self, 0x14);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, 4);
        }
        break;
    case 7:
        if (self->unkFD6 < 4) {
            MU_WIFI_PUT_STATUS_AT(self, 0xE);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, 10);
        }
        break;
    case 2:
        if (self->unkFD6 < 2) {
            MU_WIFI_PUT_STATUS_AT(self, 0x15);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, 5);
        }
        break;
    }
    muWifiSendAIDInfo(self, false, 0xFE);
}

void muWifiInterfaceTask::reOpenMatching() {
    if (!NtBase::isParent()) {
        return;
    }
    switch (unk6CData) {
    case 0:
        if (NtBase::isParent()) {
            muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
            parent->unk78_b4 = 0;
            muWifiSendAIDInfo(this, false, 0xFE);
            union {
                u8 u;
                bool b;
            } liveBitmap;
            liveBitmap.u = getGlobalLiveAIDBitmap();
            u8 parentAid = Network::getParentAID();
            netReport("親AID%dがマッチングの再開を要求しました。\n", parentAid);
            lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
        }
        if (unkFD6 < 4) {
            MU_WIFI_PUT_STATUS(this, 0x17);
        } else {
            MU_WIFI_PUT_STATUS(this, 3);
        }
        break;
    default:
        break;
    }
}

void muWifiInterfaceTask::resetLimitTime(int seconds) {
    m_limitTime = seconds * 60;
    netReport("制限時間を%d秒に再設定しました\n", seconds);
}

int muWifiInterfaceTask::getNumNode() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 1;
    }
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if ((int)info->unk68[i] == 1) {
            count++;
        }
    }
    return count;
}
// initAIDInfo
extern "C" void fn_800CF22C(muWifiInterfaceTask* self) {
    for (int i = 0; i < 4; i++) {
        muWifiClearPlayerArea(&self->m_playerAreas[i]);
    }
    for (u8 aid = 0; aid < 5; aid++) {
        fn_800CF770(self, aid);
    }
    muWifiAIDInfo* own = &self->m_aidInfos[muWifiGetMyAIDClamped()];
    own->unk38Slots[0].unk0_b24 = 1;
    u8* destination;
    const u8* source;
    int count;
    source = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    destination = own->unk1E0;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    NetworkUserData* userData = g_Network.m_userData;
    own->unk1D8Id = userData != NULL ? (u64)userData->unk3448 : 0;
    *(ShortComments*)own->m_shortComment = *(ShortComments*)ntFriendInfo::getInstance()->unk0->unk450;
    own->unk55 = 0;
    self->unk6CData = 0;
    MuWifiModeFlags* flags = (MuWifiModeFlags*)&self->unkFC9;
    flags->bit7 = 0;
    flags->bit6 = 0;
    flags->bit5 = 0;
    flags->bit4 = 0;
    flags->bit3 = 0;
    flags->bit2 = 0;
    flags->bit1 = 0;
    flags->bit0 = 0;
    self->unkFCA_b3 = 0;
    self->unkFCA_b7 = 1;
    self->unkFD0Data = 0;
    self->unkFCC_b24 = 0;
    self->unkFD4 = 4;
    self->unkFD3 = 0xFF;
    self->unkFD5 = 1;
    self->unkFD6 = 1;
    self->unkFD7 = 4;
    self->m_limitTime = 0;
    self->unkFDE = 0;
    self->unkFC8_b24 = 0;
    memset(self->unkFDF, 0, 4);
    memset(self->unkFE3, 0, 12);
    memset(self->m_playerLive, 0, 4);
    memset(self->m_playerLiveTime, 0, 8);
    muWifiInterfaceTask::Unk1000Rule* rule = &self->unk1000[1];
    memset(rule, 0, sizeof(*rule));
    rule->unk1 = 0;
    rule->unk2 = 2;
    rule->unk3 = 2;
    rule->unk4 = 0;
    rule->unk5 = 10;
    rule->unk6 = 1;
    rule->unk7 = 0;
    rule->unk9 = 0;
    rule->unk8 = 0;
    rule->unkC = 0;
    rule->unkA = 0;
    self->unk1000[0] = self->unk1000[1];
    own->unk56_b4 = 0;
    own->unk78_b3_lo = 1;
    own->unk4Data = srSystemGetRevisionNumber();
    int kind;
    u64 usable = 0;
    for (kind = 0; kind < 0x23; kind++) {
        if (isCharUsable__6muMenuFiii(kind)) {
            usable |= (u64)1 << kind;
        }
    }
    netReport("My usableCharBit %.16llX\n", usable);
    own->unk28 = usable;
    own->unk30 = fn_80052250();
    own->unk56_b2 = 0;
    own->unk8 = 0;
    own->unk3 = 0xFF;
    own->unk210_b7 = 0;
    own->unk210_b6 = 0;
    own->unk57_b7 = 0;
    lbl_805A02A8 = 0;
    self->unkFCD = 0xFF;
    self->unkFCE = 0;
    self->unkFCF = 0;
    for (int i = 0; i < 4; i++) {
        own->unkE4[i].unk0 = 3;
        own->unkE4[i].unk1[0] = 0xFF;
        own->unkE4[i].unk1[1] = 0;
        own->unkE4[i].unk3 = 0x3E;
        own->unkE4[i].unk4 = 0;
        own->unkE4[i].unk5 = 0;
        own->unkE4[i].unk8 = 0;
        own->unkE4[i].unk6 = 0;
    }
    own->unk64_b2 = 0;
    own->unk65_b1 = 0;
    own->unk66 = 2;
    own->unk67 = 1;
    own->unk7D_b2_6 = 0;
    own->unk7E_b1 = 0;
    own->unk7F = 2;
    own->unk80 = 1;
    self->unkFFC_b2 = 0;
    self->unkFFD_b1 = 0;
    self->unkFFE = 2;
    self->unkFFF = 1;
    NtMatching* matching = lbl_805A0434;
    fn_8014BF68(matching, 0);
    matching->unk3430 = 0;
    netReport("□AIDInfoを初期化しました\n");
}

extern "C" void fn_800CF770(muWifiInterfaceTask* self, u32 aid) {
    muWifiAIDInfo* info = &self->m_aidInfos[aid];
    memset(info, 0, sizeof(muWifiAIDInfo));
    info->unk5C = 0;
    info->unk60[0] = 0xFF;
    info->unk60[1] = 0;
    info->unk60[2] = 0;
    for (int i = 0; i < 4; i++) {
        info->unk6C[i][0] = 0xFF;
        info->unk6C[i][1] = 0;
        info->unk6C[i][2] = 0;
    }
    info->unk0Data[0] = 0;
    self->unkFD2 = 0;
    info->unk1D8Data[1] = 0;
    info->unk1D8Data[0] = 0;
    memset(info->unk1E0, 0, 0xA);
    memset(info->unk1EA, 0, 0x1E);
    memset(info->unk208, 0x78, 3);
    memset(info->m_shortComment, 0, 0xA0);
    info->unk0Data[1] = 0;
    info->unk10 = 0;
    for (int i = 0; i < 3; i++) {
        muWifiAIDInfo::UnkPlayerSlot* slot = &info->unk38Slots[i];
        slot->unk0_b24 = 0;
        slot->unk1 = 0;
        slot->unk2 = 0x3E;
        slot->unk3 = 0;
        slot->m_teamColor = 0;
        slot->unk6 = 0;
    }
    info->unk52 = 0xFF;
    info->unk55 = 0;
    info->unk56_b6 = 0;
    info->unk56_b2_2 = 0;
    info->unk56_b5 = 0;
    info->unk57_b6 = 0;
    info->unk58_b4 = 0;
    info->unk58_b0 = 0;
    info->unk59_b4 = 0;
    info->unk5A = 0;
    info->unk6 = 0;
    info->unk56_b7 = 0;
    info->unk54 = lbl_805A0434->calcWinningPercentage();
    info->unk78_b7 = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            info->unk84[i][j].unk0_b24 = 0;
            info->unk84[i][j].unk1 = 0;
            info->unk84[i][j].unk2 = 0x3E;
            info->unk84[i][j].unk3 = 0;
            info->unk84[i][j].m_teamColor = 0;
            info->unk84[i][j].unk6 = 0;
        }
    }
    info->unk64_b2 = 0;
    info->unk65_b1 = 0;
    info->unk66 = 2;
    info->unk67 = 1;
    info->unk7D_b2_6 = 0;
    info->unk7E_b1 = 0;
    info->unk7F = 2;
    info->unk80 = 1;
}

// HYPOTHESIS: muWifiInterfaceTask::resetShareInfo (map name; kept fn_ like its neighbours).
// Resets the shared state of the own AID and the player areas, then shuffles a new global random seed for everyone.
extern "C" void fn_800CFA64(muWifiInterfaceTask* self) {
    muWifiAIDInfo* own = fn_800D467C_inl0(self);
    own->unk52 = 0xFF;
    own->unk56_b6 = 0;
    own->unk56_b2_2 = 0;
    own->unk56_b5 = 0;
    own->unk58_b4 = 0;
    own->unk5A = 0;
    own->unk54 = lbl_805A0434->calcWinningPercentage();
    self->m_aidInfos[0].unk78_b6 = 0;
    self->m_aidInfos[1].unk78_b6 = 0;
    self->m_aidInfos[2].unk78_b6 = 0;
    self->m_aidInfos[3].unk78_b6 = 0;
    for (int i = 0; i < 4; i++) {
        if (self->m_playerAreas[i].unk5_b7) {
            muWifiClearPlayerArea(&self->m_playerAreas[i]);
        }
    }
    for (u32 aid = 0; aid < 4; aid++) {
        muWifiAIDInfo* info = &self->m_aidInfos[(u8)aid];
        if (muWifiIsAIDLive(self, (u8)aid)) {
            netReport("A:%d me%d ch%2d st%2d ld%d ss%d lim%2d\n", (u8)aid, info->unk55, (s8)info->unk38Slots[0].unk2, (s8)info->unk52, info->unk56_b6,
                      info->unk5A, self->m_limitTime / 60);
        }
    }
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
    if (parent != NULL) {
        for (u32 node = 0; node < 4; node++) {
            if (parent->unk68[(u8)node] == 1) {
                netReport("A:%d ch%2d\n", (u8)node, (s8)parent->unk84[(u8)node][0].unk2);
            }
        }
    }
    lbl_805A0420.init(OSGetTick());
    u32 seed = lbl_805A0420.generate();
    srand(seed);
    srandi(seed);
    netReport("Shuffle global random seed = %.8X\n", seed);
    own = fn_800D467C_inl0(self);
    own->unk130[0] = seed >> 24;
    own->unk130[1] = seed >> 16;
    own->unk130[2] = seed >> 8;
    own->unk130[3] = seed;
    if (NtBase::isParent()) {
        u8 aid = Network::getParentAID();
        self->m_aidInfos[aid].unk210_b6 = 1;
    }
    fn_800D0398(self);
    muWifiSendAIDInfo(self, true, 0xFE);
}

// HYPOTHESIS: resetShareInfoForHomerun clears the homerun flag and the byte at 0x5A of the own AID info, then flags it for sending.
extern "C" void fn_800CFE1C(muWifiInterfaceTask* self) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByteHomerun*>(&info[0x56])->unk0_b6 = 0;
    info[0x5A] = 0;
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// TODO: clean up, give variables real names
namespace jj_800CFEB8 {
struct CopyW_0x4E { u32 w[0x4E]; };
struct CopyB_0xA0 { u8  b[0xA0]; };
struct CopyW_0x0E { u32 w[0x0E]; };

struct Slot {
    u8 pad[0x4C];
    u8 player;  /* 0x4C */
    u8 index;   /* 0x4D */
    u8 pad4E;   /* 0x4E */
    u8 flag4F;  /* 0x4F */
};

struct Flag {
    u32 hi : 8; /* 0x50 */
    u32 lo : 24;
};

struct Entry {
    u8 pad[0xC6];
    u8 bit80 : 1;
    u8 padbits : 6;
    u8 bit0 : 1;
    u8 padbit2 : 1;
    u8 bit40 : 1;
    u8 padbit3 : 6;
    u8 pad2[0x218 - 0xC8];
};

extern "C" u8 getMyAID__7NetworkFv(void);
extern "C" u8 getParentAID__7NetworkFv(void);
extern "C" void netReport__FPCce(const char*, ...);
extern "C" void netMinReport__FPCce(const char*, ...);
extern "C" void setErrorStatus__10NtMatchingFl(int);
extern "C" void fn_800CF770(void*, u32);
extern "C" void** getInstance__12ntFriendInfoFv(void);
extern "C" int isPermitWatching__9nteGlobalFv(void);
extern "C" void fn_800D0398(void*);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);
extern "C" char g_Network[];
extern "C" int lbl_805A03A8;
extern "C" int lbl_805A0434;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
char lbl_8045823C[0x35] = "■■■既に確定しているAID%dが準備状態%dに戻りました\n";
char lbl_80458274[0x34] = "■■■既に確定しているAID%dがAID%dに変化しました!!\n";
char lbl_804582A8[0x15] = "AID changed! %d->%d\n";
// The string base stays an explicit local here: with literals the compiler's own base takes the wrong register.
extern "C" void fn_800CFEB8(u8* self) {
    u8* dst;
    u8* src;
    char* base = (char*)lbl_80457158;

    if (self[0xFD4] != 4) {
        u8 a = getMyAID__7NetworkFv();
        if (a == 0xFF)
            a = 4;
        if (self[0xFD4] != a) {
            u8 b = getMyAID__7NetworkFv();
            if (b == 0xFF)
                b = 4;
            if (b == 4) {
                u8 c = getMyAID__7NetworkFv();
                u8 d = c;
                if (c == 0xFF)
                    d = 4;
                netReport__FPCce(base + 0x10E4, self[0xFD4], d);
            } else {
                u8 c = getMyAID__7NetworkFv();
                u8 d = c;
                if (c == 0xFF)
                    d = 4;
                netReport__FPCce(base + 0x111C, self[0xFD4], d);
            }
            u8 e = getMyAID__7NetworkFv();
            u8 f = e;
            if (e == 0xFF)
                f = 4;
            netMinReport__FPCce(base + 0x1150, self[0xFD4], f);
            setErrorStatus__10NtMatchingFl(0xD);
        }
    } else {
        src = self + self[0xFD4] * 0x218;
        u8 loc = getMyAID__7NetworkFv();
        if (loc == 0xFF)
            loc = 4;
        dst = self + loc * 0x218;

        *(CopyW_0x4E*)(dst + 0x70) = *(CopyW_0x4E*)(src + 0x70);
        *(CopyB_0xA0*)(dst + 0x1A8) = *(CopyB_0xA0*)(src + 0x1A8);
        *(CopyW_0x0E*)(dst + 0x248) = *(CopyW_0x0E*)(src + 0x248);
        dst[0x280] = src[0x280];
        dst[0x281] = src[0x281];
        fn_800CF770(self, self[0xFD4]);

        Slot* slot = (Slot*)self;
        for (s32 i = 0; i < 4; i++) {
            if (self[0xFD4] == slot->player) {
                u8 l = getMyAID__7NetworkFv();
                if (l == 0xFF)
                    l = 4;
                slot->player = l;
            }
            slot = (Slot*)((u8*)slot + 8);
        }

        u8 sel = getMyAID__7NetworkFv();
        if (sel == 0xFF)
            sel = 4;
        char* fr = *(char**)getInstance__12ntFriendInfoFv();
        *(CopyB_0xA0*)(self + sel * 0x218 + 0x1A8) = *(CopyB_0xA0*)(fr + 0x450);

        void* net = *(void**)(g_Network + 0x30);
        u64 value;
        if (net != 0) {
            value = *(u64*)((char*)net + 0x3440);
        } else {
            value = 0;
        }
        *(u64*)(dst + 0x80) = value;

        s32 ret = isPermitWatching__9nteGlobalFv();
        ((Entry*)dst)->bit80 = ret;

        u8 t = getMyAID__7NetworkFv();
        if (t == 0xFF)
            t = 4;

        s32 off;
        Slot* s27;
        Flag* f26;
        s32 off18;
        s32 cnt = 0;
        if (t != 4) {
            s27 = (Slot*)self;
            f26 = (Flag*)(self + 0x50);
            off18 = t * 0x18;
            s32 k = 0;
            off = 0;
            do {
                u8* e;
                u8 g = getParentAID__7NetworkFv();
                if (g == 0xFF) {
                    u8 l = getMyAID__7NetworkFv();
                    if (l == 0xFF)
                        l = 4;
                    e = (u8*)((u32)self + l * 0x218 + 0x70);
                } else {
                    u8* p = self + g * 0x218;
                    e = p + 0x70;
                    if (!((p[0xE8] >> 7) & 1)) {
                        u8 l = getMyAID__7NetworkFv();
                        if (l == 0xFF)
                            l = 4;
                        e = (u8*)((u32)self + l * 0x218 + 0x70);
                    }
                }

                s32 ok;
                if (e[t + 0x68] != 1) {
                    ok = 0;
                } else {
                    s32 w = *(s32*)(off + (u32)(e + off18) + 0x84);
                    ok = ((w >> 24) == 1);
                }

                if (ok != 0) {
                    s27->player = t;
                    s27->index = cnt;
                    cnt = cnt + 1;
                    f26->hi = 1;
                    f26 = (Flag*)((u8*)f26 + 8);
                    s27->flag4F = 0;
                    s27 = (Slot*)((u8*)s27 + 8);
                }
                k += 1;
                off += 8;
            } while (k < 3);
        }

        u8 n = getMyAID__7NetworkFv();
        if (n == 0xFF)
            n = 4;
        Entry* rec = (Entry*)(self + n * 0x218);
        u32 old = rec->bit40;
        u32 enabled = *(s32*)((char*)lbl_805A0434 + 0x3408) < 0x40;
        rec->bit40 = enabled;
        if (old != enabled) {
            u8 m = getMyAID__7NetworkFv();
            if (m == 0xFF)
                m = 4;
            u8* rec2 = self + m * 0x218;
            ((Entry*)rec2)->bit0 = 0;
            fn_800D0AE0(self, rec2);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }

        fn_800D0398(self);
        u16 v1050 = *(u16*)(self + 0x1050);
        *(s16*)(self + 0xFDA) = (s16)(v1050 * 0x3C);
        netReport__FPCce(base + 0x1050, v1050);

        u8 z = getMyAID__7NetworkFv();
        if (z == 0xFF)
            z = 4;
        self[0xFD4] = z;
    }
}
}

extern "C" void fn_800D0398(muWifiInterfaceTask* self) {
    fn_800D0AE0(self);
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent = parentAid == 0xFF ? NULL : &self->m_aidInfos[parentAid];
    if (parent == NULL) {
        return;
    }
    if (!((self->unkFC9 >> 7) & 1) && self->unkFCC_b24 != 4) {
        return;
    }
    u8 liveCount = 0;
    for (u32 aid = 0; aid < 4; aid++) {
        for (int j = 0; j < 3; j++) {
            s32 status = parent->unk84[(u8)aid][j].unk0_b24;
            if (status == 1) {
                liveCount++;
            }
            if (status <= 1) {
                u8 oldStatus = self->unkFE3[(u8)aid][j];
                if (status != oldStatus) {
                    netReport("change live status aid%d player%d %d->%d\n", (u8)aid, j, oldStatus, status);
                    self->unkFE3[(u8)aid][j] = status;
                    if (status == 1) {
                        fn_800D051C(self, (u8)aid, j);
                    } else {
                        fn_800D0908(self, (u8)aid, j);
                    }
                    if (j == 0) {
                        self->unkFCA_b7 = 1;
                    }
                }
            }
        }
    }
    if (self->unkFD5 != liveCount) {
        netReport("updatePlayerArea: プレイヤー数が変化しました %d->%d\n", self->unkFD5, liveCount);
        self->unkFD5 = liveCount;
        self->unkFCA_b2 = 1;
        self->unkFCA_b0 = 0;
    }
}

// TODO: clean up, give variables real names
namespace jj_800D051C {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();
extern "C" void netReport__FPCce(const char*, ...);

struct Slot {
    u8 player;
    u8 sub;
    u8 padding[2];
    signed int state : 8;
    unsigned int reserved : 24;
};

struct FlagByte {
    u8 flag : 1;
    u8 rest : 7;
};

struct Entry {
    u8 data[0x68];
    u8 states[4];
    u8 padding[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 remaining[0x218 - 0x79];
};

struct Parent {
    u8 padding[0x70];
    Entry entries[5];
};

inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

inline u8* localEntry(u8* self) {
    return (u8*)&((Parent*)self)->entries[localIdx()];
}

inline Entry* selectedEntry(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return (Entry*)localEntry(self);
    Entry* entry = (Entry*)((unsigned int)self + idx * 0x218 + 0x70);
    if (!entry->active)
        return (Entry*)localEntry(self);
    return entry;
}

inline void markPlayer(u8* p, int value) {
    if (p[0xC5] == 0)
        p[0xC5] = value;
}

static inline int perform(int sub, void* arg0, unsigned int player) {
    int i;
    Slot* slot;
    u8 pi;
    u8* e;
    u8* base = (u8*)arg0;
    slot = (Slot*)(base + 0x4C);

    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == player && slot->sub == sub &&
            slot->state == 1) {
            netReport__FPCce("addPlayer: _playerArea[%d]にAID%d Player%dは既に存在します。\n", i, player, sub);
            return 1;
        }
    }

    slot = (Slot*)(base + 0x4C);
    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == player && slot->sub == sub &&
            slot->state == 3) {
            netReport__FPCce("addPlayer: 承認待ち _playerArea[%d]にAID%d Player%dを追加しました。\n", i, player, sub);
            slot->state = 1;
            if (sub == 0) {
                u16 v = *(u16*)(base + 0x1050);
                *(u16*)(base + 0xFDA) = v * 0x3C;
                netReport__FPCce("制限時間を%d秒に再設定しました\n", v);
            }
            return 1;
        }
    }

    slot = (Slot*)(base + 0x4C);
    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == 0xFF) {
            netReport__FPCce("addPlayer: 開きエリア _playerArea[%d]にAID%d Player%dを追加しました。\n", i, player, sub);
            slot->player = player;
            slot->sub = sub;
            slot->state = 1;
            ((FlagByte*)((u8*)slot + 5))->flag = 0;
            if (sub == 0) {
                markPlayer(base + player * 0x218, 1);
                u16 v = *(u16*)(base + 0x1050);
                *(u16*)(base + 0xFDA) = v * 0x3C;
                netReport__FPCce("制限時間を%d秒に再設定しました\n", v);
            }
            return 1;
        }
    }

    int do4 = (base[0xFCA] >> 5) & 1;
    if (do4 == 0) {
        u8 idx = getParentAID__7NetworkFv();
        if (idx == 0xFF)
            e = 0;
        else
            e = (u8*)&((Parent*)base)->entries[idx];
        if (e == 0)
            e = localEntry(base);
        pi = e[0x79];
        int m;
        if (pi >= 4) {
            m = 0;
        } else {
            Entry* selected = selectedEntry(base);
            m = selected->states[pi] == 1;
        }
        u8 target = m ? e[0x79] : 0xFF;
        do4 = target == localIdx();
    }

    if (do4) {
        slot = (Slot*)(base + 0x4C);
        for (i = 0; i < 4; ++i, ++slot) {
            u8 loc = localIdx();
            if (slot->player == loc && ((FlagByte*)((u8*)slot + 5))->flag) {
                netReport__FPCce("addPlayer: CPU選択されている _playerArea[%d]にAID%d Player%dを追加しました。\n", i, player, sub);
                slot->player = player;
                slot->sub = sub;
                slot->state = 1;
                ((FlagByte*)((u8*)slot + 5))->flag = 0;
                if (sub == 0) {
                    markPlayer(base + player * 0x218, 1);
                    u16 v = *(u16*)(base + 0x1050);
                    *(u16*)(base + 0xFDA) = v * 0x3C;
                    netReport__FPCce("制限時間を%d秒に再設定しました\n", v);
                }
                return 1;
            }
        }
    }

    netReport__FPCce("addPlayer: AID%d Player%d プレイヤーを追加できませんでした。\n", player, sub);
    return 0;
}

extern "C" int fn_800D051C(void* arg0, short arg1, int arg2) {
    return perform(arg2, arg0, arg1);
}
}

extern "C" bool fn_800D0908(muWifiInterfaceTask* self, u32 aid, int localPlayer) {
    for (int i = 0; i < 4; i++) {
        if (aid == self->m_playerAreas[i].m_aid && localPlayer == -1) {
            netReport("_playerArea[%d]からAID%d Player%dを削除しました。\n", i, aid, self->m_playerAreas[i].m_localPlayer);
            muWifiClearPlayerArea(&self->m_playerAreas[i]);
        } else if (aid == self->m_playerAreas[i].m_aid && localPlayer == self->m_playerAreas[i].m_localPlayer) {
            netReport("_playerAreaからAID%d Player%dを削除しました。\n", aid, self->m_playerAreas[i].m_localPlayer);
            muWifiClearPlayerArea(&self->m_playerAreas[i]);
            return true;
        }
    }
    if (localPlayer == -1) {
        return true;
    }
    netReport("removePlayer:AID%d Player%d プレイヤーを削除できませんでした。\n", aid, localPlayer);
    return false;
}

// HYPOTHESIS: sendAIDInfo sets the sent flag of the own AID info and asks for a send.
void muWifiInterfaceTask::sendAIDInfo(bool flag, u8 mask) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = flag;
    fn_800D0AE0(this);
    fn_80145B98(lbl_805A03A8, mask);
}

bool muWifiInterfaceTask::testSendAIDInfoDone() {
    return fn_8014592C(lbl_805A03A8);
}

// HYPOTHESIS: muWifiInterfaceTask::pickupGlobalItems (map name; kept fn_ like its callers).
// Takes over the player states the parent broadcast into the own AID info and reports every change.
extern "C" bool fn_800D0AE0(muWifiInterfaceTask* self) {
    muWifiAIDInfo* own = fn_800D467C_inl0(self);
    if (muWifiGetMyAIDClamped() != 4) {
        if (!NtBase::isParent()) {
            return false;
        }
        own->unk78_b7 = 1;
    }
    u8 aid = muWifiGetMyAIDClamped();
    if (aid < 4) {
        self->getSafeParentAIDInfo()->unk68[aid] = 1;
    }
    for (u8 node = 0; node < 4; node++) {
        muWifiAIDInfo* info = &self->m_aidInfos[node];
        for (int slot = 0; slot < 3; slot++) {
            if (info->unk38Slots[slot].unk0_b24 < 2) {
                if (info->unk38Slots[slot].unk0_b24 == 0 && own->unk84[node][slot].unk0_b24 != 0) {
                    netReport("pickupGlobalItems:AID%d pnum%dがPLAYER_INFO_NONEに変化しました\n", node, slot);
                }
                if (info->unk38Slots[slot].unk0_b24 == 1 && own->unk84[node][slot].unk0_b24 != 1) {
                    netReport("pickupGlobalItems:AID%d pnum%dがPLAYER_INFO_LIVEに変化しました\n", node, slot);
                }
                own->unk84[node][slot].unk0_word = info->unk38Slots[slot].unk0_word;
                own->unk84[node][slot].m_teamColor = info->unk38Slots[slot].m_teamColor;
                own->unk84[node][slot].unk6 = info->unk38Slots[slot].unk6;
            }
        }
    }
    u8 assigned = getGameMasterAID(self);
    if (assigned != 0xFF) {
        muWifiAIDInfo* source = &self->m_aidInfos[assigned];
        own->unk7DData[0] = source->unk64[0];
        own->unk7DData[1] = source->unk64[1];
        own->unk7DData[2] = source->unk64[2];
        own->unk7DData[3] = source->unk64[3];
    }
    if (self->unkFCA_b1) {
        self->unkFCA_b1 = 0;
        netReport("キャラクタの属性が変更されました-2\n");
        fn_800C856C(self, 1);
    }
    return true;
}

// HYPOTHESIS: the part of the AID info a node broadcasts (0x138 bytes); the member widths follow the copy the original makes.
struct UnkSharedAIDInfo {
    // HYPOTHESIS: the four-byte game-rule packet.
    struct GameRule {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
    };

    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    s16 unk6;
    s32 unk8;
    u32 unkC;
    u64 unk10;
    u32 unk18[4];
    u64 unk28;
    u64 unk30;
    muWifiAIDInfo::UnkPlayerSlot unk38[3];
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u32 unk5C[2];
    GameRule unk64;
    u8 unk68[4];
    u8 unk6C[12];
    u32 unk78;
    u32 unk7C_b27 : 5;
    GameRule unk7D;
    muWifiAIDInfo::UnkPlayerSlot unk84[4][3];
    u16 unkE4[4][5];
    u8 unk10C;
    u8 unk10D;
    u8 unk10E;
    u8 unk10F;
    u32 unk110;
    u64 unk118;
    u32 unk120[4];
    u8 unk130;
    u8 unk131;
    u8 unk132;
    u8 unk133;
    u16 unk134;
};

// HYPOTHESIS: a node changed one of its characters or colors.
static inline bool fn_800D0E58_inl0(const muWifiAIDInfo* info, const UnkSharedAIDInfo* received) {
    for (int i = 0; i < 3; i++) {
        if (info->unk38Slots[i].unk2 != received->unk38[i].unk2) {
            return true;
        }
        if (info->unk38Slots[i].unk3 != received->unk38[i].unk3) {
            return true;
        }
    }
    return false;
}

// noticeReceiveAIDInfo
extern "C" void fn_800D0E58(muWifiInterfaceTask* self, int aid, const UnkSharedAIDInfo* received) {
    muWifiAIDInfo* info = &self->m_aidInfos[aid];
    if (fn_800D0E58_inl0(info, received)) {
        self->unkFCA_b1 = 1;
    }
    *reinterpret_cast<UnkSharedAIDInfo*>(info) = *received;
    info->unk210_b6 = 1;
}

void muWifiInterfaceTask::clearGlobalAIDStatusLive() {
    muWifiAIDInfo* info;
    Network::getMyAID();
    for (u8 aid = 0; aid < 5; aid++) {
        info = &m_aidInfos[aid];
        for (int player = 0; player < 4; player++) {
            info->unk68[player] = 0;
        }
    }
}

// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_804585CC[0x25] = "親がAID%dの生存フラグを立てました。\n";
char lbl_804585F4[0x27] = "親がAID%dの生存フラグを下ろしました。\n";

// Sets the live flag of a player (HYPOTHESIS: a live-wait broadcast of the node `aid`) in the parent's AID info.
// HYPOTHESIS: muWifiInterfaceTask::setAIDStatusLiveWait (map name; kept fn_ like its neighbours).
// Once enough players are ready (or the own node is flagged), the player is marked as not waiting; otherwise as waiting.
extern "C" void fn_800D1314(muWifiInterfaceTask* self, u32 aid) {
    if ((self->unkFC9 >> 3) & 1) {
        fn_800D0398(self);
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        self->m_aidInfos[myAid].unk56_b0_1 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    } else {
        bool isAccepted = true;
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* own = &self->m_aidInfos[myAid];
        int ready = 0;
        for (u8 node = 0; node < 4; node++) {
            for (int slot = 0; slot < 3; slot++) {
                if (own->unk84[node][slot].unk0_b24 != 0) {
                    ready++;
                }
            }
        }
        u8 needed = lbl_80457158[self->unk6CData].unk1;
        if (ready >= needed) {
            netReport("setAIDStatusLiveWait:最大プレイヤー数を超えています\n");
            isAccepted = false;
        }
        if ((own->unk78_b3 >> 1) & 1) {
            netReport("setAIDStatusLiveWait:締め切り中です\n");
            isAccepted = false;
        }
        if (isAccepted) {
            Network::getParentAID();
            if (aid < 4) {
                self->getSafeParentAIDInfo()->unk68[aid] = 1;
            }
            netReport(lbl_804585CC, aid);
            fn_800D0398(self);
            muWifiSendAIDInfo(self, false, 0xFE);
            netReport("だれとでも系で親がAID%dを承認しました\n", aid);
        } else {
            Network::getParentAID();
            if (aid < 4) {
                self->getSafeParentAIDInfo()->unk68[aid] = 0;
            }
            netReport(lbl_804585F4, aid);
            fn_800D0398(self);
            muWifiSendAIDInfo(self, false, 0xFE);
            netReport("だれとでも系で親がAID%dを拒否しました\n", aid);
        }
    }
}
// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_804586CC[0x22] = "getUniqueSequence: 親がいません!\n";


// closeParentAID
void muWifiInterfaceTask::fn_800D165C() {
    m_aidInfos[muWifiGetMyAIDClamped()].unk56_b4 = 1;
    // MATCH-ONLY: the second copy of the AID gives the string base the register of the original.
    u8 currentParent = Network::getParentAID();
    u8 parentAid = currentParent;
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
    if (parent == NULL) {
        netReport("既に親AIDが不在です。\n");
        return;
    }
    netReport("親AID%dの状態を不在にしました。\n", parentAid);
    for (int i = 0; i < 3; i++) {
        parent->unk84[parentAid][i].unk0_b24 = 0;
        parent->unk84[parentAid][i].unk1 = 0;
        parent->unk84[parentAid][i].unk2 = 0x3E;
        parent->unk84[parentAid][i].unk3 = 0;
        parent->unk84[parentAid][i].m_teamColor = 0;
        parent->unk84[parentAid][i].unk6 = 0;
    }
    parent->unk68[parentAid] = 0;
    parent->unk78_b3_lo = 0;
    parent->unk78_b7 = 0;
    if (((unkFC9 >> 7) & 1) && parent->unk79Data == parentAid) {
        parent->unk79Data = 0xFF;
        netReport("閉じた親がルール権限者だったのでルール設定者がいなくなりました\n");
    }
    muWifiAIDInfo* parentInfo = &m_aidInfos[parentAid];
    for (u8 aid = 0; aid < 4; aid++) {
        if (aid != parentAid) {
            memcpy(m_aidInfos[aid].unk68, parentInfo->unk68, 0xC8);
        }
    }
    fn_800CF770(this, parentAid);
    u8 myAid = muWifiGetMyAIDClamped();
    if (parentAid != myAid) {
        memcpy(parentInfo->unk68, m_aidInfos[myAid].unk68, 0xC8);
    }
}

bool muWifiInterfaceTask::isCompleteCloseMatchingAllNode() {
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && !(m_aidInfos[aid].unk56_b3 & 1)) { return false; }
    }
    return true;
}

bool muWifiInterfaceTask::isPreparedLoadAllStage() {
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && !m_aidInfos[aid].unk56_b6) { return false; }
    }
    return true;
}

void muWifiInterfaceTask::clearPrepareLoadStage() {
    for (int i = 0; i < 4; i++) {
        m_aidInfos[i].unk56_b6 = false;
    }
    netReport("ステージ準備完了の通知をクリアしました。\n");
}

extern "C" void fn_800D1ADC(muWifiInterfaceTask* self, bool next) {
    if (!next) {
        // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(self);
        fields->unk1048 = 0;
        fields->unk104C = 0;
        base->clearAppErrorStatus();
    } else {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        info[0x56] |= 0x20;
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        netReport("次のゲームへの準備完了の通知をしました。AID%d\n", aid);
    }
}

// muWifiInterfaceTask::isReadyNextGame (the map name); kept under the stand-in name.
extern "C" bool fn_800D1BC8(muWifiInterfaceTask* self) {
    int detail;
    if (fn_800CBCB0(self, &detail)) { return true; }
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && (s8)self->m_aidInfos[aid].unk55 == 4 && !((self->m_aidInfos[aid].unk56_b3 >> 2) & 1)) { return false; }
    }
    return true;
}

bool muWifiInterfaceTask::isStageSyncFlagSet(u32 flags) {
    if (!testSendAIDInfoDone()) {
        return false;
    }
    u8 combinedFlags = 0xFF;
    for (u32 aid = 0; aid < 4; aid++) {
        bool live;
        if ((u8)aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[(u8)aid] == 1;
        }
        u8 nodeFlags;
        if (live) {
            nodeFlags = m_aidInfos[(u8)aid].unk5A;
        } else {
            nodeFlags = 0xFF;
        }
        combinedFlags &= nodeFlags;
    }
    return (combinedFlags & flags) == flags;
}

// HYPOTHESIS: setStageSyncFlag stores the stage sync flag of the own AID and flags the info for sending.
extern "C" void fn_800D1E58(muWifiInterfaceTask* self, int flag) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    info[0x5A] = flag;
    netReport("ステージ同期用のフラグを送信 %.2X\n", flag);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: testFriendKey forwards its argument to the matching manager.
extern "C" bool fn_800D1F04(muWifiInterfaceTask* self, int index) {
    return fn_801474A0(lbl_805A0434, index);
}

wchar_t* muWifiInterfaceTask::getFriendStatusName(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0x131] + index * 0x89;
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getFriendStatusComment(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0x13B] + index * 0x89;
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

u8 muWifiInterfaceTask::getFriendStatusIcon(int index) {
    return ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0];
}

extern "C" const u8* fn_800D2088(muWifiInterfaceTask* self, int index, u8* out) {
    ntFriendInfo* info = ntFriendInfo::getInstance();
    memcpy(out, &info->unk0->unk5B3[index].unk8[1], 0x4C);
    return out;
}

int muWifiInterfaceTask::getFriendStatusWiFiStatus(int index) {
    return ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0x4D];
}

// HYPOTHESIS: getFriendStatusFriendCode forwards the friend index to the matching manager.
extern "C" u64 fn_800D2120(muWifiInterfaceTask* self, int index) {
    return lbl_805A0434->getRegisterFriendCode(index);
}

u8 muWifiInterfaceTask::getFriendStatusRoundTripTime(int index) {
    return ntFriendInfo::getInstance()->unk0->unk350[index].unk2[1];
}

extern "C" void fn_800D2164(muWifiInterfaceTask* self, int index, u8 time) {
    ntFriendInfo::getInstance()->unk0->unk350[index].unk2[1] = time;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
    netReport("友達%dの通信状態:%d\n", index, time);
}

u8 muWifiInterfaceTask::getFriendStatusEntryPlayers(int index) {
    u8 players = ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0x4E];
    if (players == 0) {
        players++;
    }
    return players;
}

// HYPOTHESIS: putMyWifiStatus sends the given wifi status of the own AID.
extern "C" void fn_800D221C(muWifiInterfaceTask* self, u8 status) {
    ntFriendInfo::getInstance()->unk0->unk450[0x127] = status;
    g_Network.m_userData->unk0[0x33F4] = 1;
    netReport("Send wifi status %d\n", status);
    netMinReport__FPCce("Send wifi status %d\n", status);
    if (NtBase::isParent()) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &self->m_aidInfos[aid];
        }
        if (info != NULL) {
            reinterpret_cast<WifiStatusWord*>(reinterpret_cast<u8*>(info) + 0x7C)->unk0_b27 = status;
            aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            u8* own = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
            reinterpret_cast<FlagByte*>(&own[0x56])->unk0_b0 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
    }
}

void muWifiInterfaceTask::putMyFriendStatusName(const wchar_t* name) {
    int count;
    const u8* source;
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    source = reinterpret_cast<const u8*>(name);
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    source = reinterpret_cast<const u8*>(name);
    destination = m_aidInfos[aid].unk1E0;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

// HYPOTHESIS: putMyFriendStatusComment copies a 20 character comment into the own friend record.
extern "C" void fn_800D2428(muWifiInterfaceTask* self, const u8* source) {
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0xAA];
    int count = 20;
    memset(destination, 0, 40);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

// HYPOTHESIS: putMyFriendStatusIcon stores the icon in the own friend record.
extern "C" void fn_800D24CC(muWifiInterfaceTask* self, u8 icon) {
    ntFriendInfo::getInstance()->unk0->unk450[0xDA] = icon;
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

extern "C" void fn_800D2520(muWifiInterfaceTask* self, const u8* mii) {
    memcpy(&ntFriendInfo::getInstance()->unk0->unk450[0xDB], mii, 0x4C);
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

wchar_t* muWifiInterfaceTask::getMyFriendStatusName(wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getMyFriendStatusComment(wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0xAA];
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

u8 muWifiInterfaceTask::getMyFriendStatusIcon() {
    return ntFriendInfo::getInstance()->unk0->unk450[0xDA];
}

// HYPOTHESIS: putFriendStatusName clears a friend record and copies a 5 character name into it; returns the source.
extern "C" const u8* fn_800D26D0(muWifiInterfaceTask* self, int index, const u8* name) {
    const u8* source;
    int count;
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0x131] + index * 0x89;
    memset(destination, 0, 0x89);
    source = name;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    ntFriendInfo::getInstance()->setDirtyFlag(true);
    return name;
}

int muWifiInterfaceTask::getFriendAIDIndexAID(int aid) {
    return m_aidInfos[aid].m_friendAIDIndex;
}

int muWifiInterfaceTask::getFriendAIDIndex(int index) {
    u8 aid = m_playerAreas[index].m_aid;
    bool live;
    if (aid >= 4) {
        live = false;
    } else {
        live = getSafeParentAIDInfo()->unk68[aid] == 1;
    }
    if (!live) {
        return -1;
    }
    return m_aidInfos[aid].m_friendAIDIndex;
}

void muWifiInterfaceTask::clearShortComment(int aid) {
    memset(m_aidInfos[aid].m_shortComment, 0, sizeof(m_aidInfos[aid].m_shortComment));
}

wchar_t* muWifiInterfaceTask::getShortComment(unsigned int aid, int index, wchar_t* comment) {
    if (!(g_NtAIDBitmap & (1 << aid))) {
        *comment = 0;
        return comment;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) {
        ownAid = 4;
    }
    const void* comments;
    if (aid == ownAid) {
        comments = ntFriendInfo::getInstance()->unk0->unk450;
    } else {
        comments = info->m_shortComment;
    }
    u8* destination = (u8*)comment;
    const u8* source = (const u8*)comments + index * 0x28;
    int count = 20;
    memset(comment, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return comment;
}

void muWifiInterfaceTask::putShortComment(int aid, int index, const wchar_t* comment) {
    u8* destination = reinterpret_cast<u8*>(m_aidInfos[aid].m_shortComment) + index * 0x28;
    const u8* source = reinterpret_cast<const u8*>(comment);
    int count = 20;
    memset(destination, 0, 0x28);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
}

wchar_t* muWifiInterfaceTask::getMyShortComment(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[index * 0x28];
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

// TODO: clean up, give variables real names
namespace jj_800D2AD0 {
struct FriendInfo;
extern "C" FriendInfo* getInstance__12ntFriendInfoFv();
extern "C" void setDirtyFlag__12ntFriendInfoFb(void*, int);
extern "C" u8 getMyAID__7NetworkFv();
struct Copy160 { u8 bytes[160]; };
struct FriendData { u8 pad[0x450]; u8 names[4][40]; };
struct FriendInfo { FriendData* data; };
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800D2AD0(u8* self, const u8* src, int index) {
    u8* dst = getInstance__12ntFriendInfoFv()->data->names[index];
    int count = 20;
    memset(dst, 0, 40);
    while (--count >= 0) {
        u32 value = (dst[0] = src[0]) | (dst[1] = src[1]);
        src += 2;
        dst += 2;
        if (value == 0) break;
    }
    setDirtyFlag__12ntFriendInfoFb(getInstance__12ntFriendInfoFv(), 1);
    u8 slot = getMyAID__7NetworkFv();
    if (slot == 255) slot = 4;
    *(Copy160*)(self + slot * 0x218 + 0x1A8) = *(Copy160*)(getInstance__12ntFriendInfoFv()->data->names);
}
}

void muWifiInterfaceTask::setMyRFLID(u64 id) {
    memcpy(&ntFriendInfo::getInstance()->unk0->unk450[0x129], &id, 8);
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

u64 muWifiInterfaceTask::getMyRFLID() {
    u64 id;
    ntFriendInfo* info = ntFriendInfo::getInstance();
    memcpy(&id, &info->unk0->unk450[0x129], 8);
    return id;
}

wchar_t* muWifiInterfaceTask::getAIDName(u32 aid, wchar_t* name) {
    if (aid != 4 && (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1))) {
        *name = 0;
        return name;
    }
    u8* destination;
    const u8* source = m_aidInfos[aid].unk1E0;
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) { break; }
    }
    netReport("getAIDName AID%d\n", aid);
    return name;
}

bool muWifiInterfaceTask::isEnoughRoomForFriendList(int player) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if ((m_aidInfos[aid].unk56_b3 >> 1) & 1) { return false; }
    u8 other = m_playerAreas[player].m_aid;
    bool live;
    if (other >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[other] == 1; }
    if (!live) { return false; }
    muWifiAIDInfo* info = &m_aidInfos[other];
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (info->unk59_b4 & (1 << aid)) { return true; }
    return (info->unk57Data >> 6) & 1;
}

bool muWifiInterfaceTask::isRequestedExchangeFriendKey(int index) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { return false; }
    muWifiAIDInfo* info;
    aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) { return false; }
    if (!(info->unk78_b3 & 1)) { return false; }
    u8 playerAid = m_playerAreas[index].m_aid;
    if (playerAid == 0xFF) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (playerAid == aid) { return false; }
    bool live;
    if (playerAid >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[playerAid] == 1; }
    if (!live) { return false; }
    info = &m_aidInfos[playerAid];
    if (info->m_friendAIDIndex >= 0) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (info->unk58_b4 & (1 << aid)) { return true; }
    return false;
}

void muWifiInterfaceTask::requestExchangeFriendKey(int playerArea) {
    u8 areaAid = m_playerAreas[playerArea].m_aid;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    if (areaAid == myAid) {
        netReport("自分に対して友達コード交換を要求しました\n");
        return;
    }
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    m_aidInfos[myAid].unk58_b4 |= 1 << areaAid;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&m_aidInfos[myAid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(this);
    fn_80145B98(lbl_805A03A8, areaAid);
}

void muWifiInterfaceTask::setLocalPlayersOnamae(int player, const wchar_t* name, u8 nameNo) {
    u8 local = m_playerAreas[player].m_localPlayer;
    const u8* source = reinterpret_cast<const u8*>(name);
    if (m_playerAreas[player].unk5_b7) {
        return;
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    if (source != NULL) {
        u8* destination = info->unk1EA[local];
        int count = 5;
        memset(destination, 0, 10);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) {
                break;
            }
        }
    } else {
        *reinterpret_cast<u16*>(info->unk1EA[local]) = 0;
    }
    info->unk208[local] = nameNo;
    lbl_805A03A8->broadcastMyName();
}

wchar_t* muWifiInterfaceTask::getLocalPlayersOnamae(int index, wchar_t* name, u8* nameNo) {
    u8* destination;
    const u8* source;
    int count;
    muWifiAIDInfo* info;
    u8 player;
    u8 aid = m_playerAreas[index].m_aid;
    player = m_playerAreas[index].m_localPlayer;
    if (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1)) {
        if (name != NULL) { *name = 0; }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? m_aidInfos[aid].unk208[player] : 0x78;
        }
        return name;
    }
    info = &m_aidInfos[aid];
    if (name != NULL) {
        source = info->unk1EA[player];
        destination = (u8*)name;
        count = 5;
        memset(destination, 0, 12);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) { break; }
        }
    }
    if (nameNo != NULL) {
        u8 ownAid = Network::getMyAID();
        if (ownAid == 0xFF) { ownAid = 4; }
        *nameNo = aid == ownAid ? info->unk208[player] : 0x78;
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getGlobalPlayersOnamae(int index, wchar_t* name, u8* nameNo) {
    int count;
    const u8* source;
    u8* destination;
    muWifiAIDInfo* info;
    u8 aid = m_playerAreas[index].m_aid;
    u8 player = m_playerAreas[index].m_localPlayer;
    if (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1)) {
        if (name != NULL) { *name = 0; }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? m_aidInfos[aid].unk208[player] : 0x78;
        }
    } else {
        info = &m_aidInfos[aid];
        if (name != NULL) {
            source = info->unk1EA[player];
            destination = (u8*)name;
            count = 5;
            memset(destination, 0, 12);
            while (--count >= 0) {
                int character = source[0];
                destination[0] = character;
                character |= source[1];
                destination[1] = source[1];
                source += 2;
                destination += 2;
                if (character == 0) { break; }
            }
        }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? info->unk208[player] : 0x78;
        }
    }
    return name;
}

extern "C" void fn_800D353C(muWifiInterfaceTask* self) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    WifiRoomByte* bits = reinterpret_cast<WifiRoomByte*>(info + 0x57);
    unsigned oldRoom = bits->room;
    unsigned room = reinterpret_cast<NtMatchingWord*>(lbl_805A0434)->value < 0x40;
    bits->room = room;
    if (oldRoom != room) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(info + 0x56)->unk0_b0 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

void muWifiInterfaceTask::exchangeFriendCode() {
    u8 myAid = muWifiGetMyAIDClamped();
    if (myAid == 4) {
        return;
    }
    muWifiAIDInfo* myInfo = &m_aidInfos[muWifiGetMyAIDClamped()];
    for (u8 aid = 0; aid < 4; aid++) {
        if (!muWifiIsAIDLive(this, aid)) {
            continue;
        }
        muWifiAIDInfo* other = &m_aidInfos[aid];
        if (myInfo->unk58_b0 & (1 << aid)) {
            continue;
        }
        if (!(other->unk58_b4 & (1 << myAid))) {
            continue;
        }
        if (other->m_friendAIDIndex >= 0) {
            netReport("既に友達のAID%dから友達登録が要求されたので自動的に交換要求を返答しました\n", aid);
            myInfo->unk58_b0 |= (1 << aid);
            myInfo->unk58_b4 |= (1 << aid);
            muWifiSendAIDInfo(this, false, aid);
        } else if (myInfo->unk58_b4 & (1 << aid)) {
            myInfo->unk58_b0 |= (1 << aid);
            netReport("自分のAID%dとAID%dが友達コードを交換します\n", myAid, aid);
            s32 friendIdx = fn_80147784(lbl_805A0434, other->unk10, 0);
            muWifiAIDInfo* cur = &m_aidInfos[muWifiGetMyAIDClamped()];
            unsigned oldRoom = cur->unk57_b6;
            unsigned room = static_cast<s32>(lbl_805A0434->unk3408) < 0x40;
            cur->unk57_b6 = room;
            if (oldRoom != room) {
                muWifiSendAIDInfo(this, false, 0xFE);
            }
            if (friendIdx >= 0) {
                memcpy(ntFriendInfo::getInstance()->unk0->unk581[friendIdx].unk0, other->unk1E0, 0xA);
            }
        }
    }
}

void muWifiInterfaceTask::setFriendFlag(int index, bool flag) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    info->unk59_b4 = (info->unk59_b4 & ~(1 << index)) | (flag << index);
}

bool muWifiInterfaceTask::isExchangingFriendKey(int index) {
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    if (ownAid == 4) { return false; }
    u8 aid = m_playerAreas[index].m_aid;
    bool live;
    if (aid >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[aid] == 1; }
    if (!live) { return false; }
    ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    int flags = m_aidInfos[ownAid].unk58_b0;
    if (flags & (1 << aid)) { return true; }
    return false;
}

u32 muWifiInterfaceTask::setGlobalRandSeed() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        info = &m_aidInfos[aid];
        netReport("setGlobalRandSeed: 親が決まっていないので自分の乱数を設定します\n");
    }
    u32 seed = (info->unk130[0] << 24) + (info->unk130[1] << 16) +
               (info->unk130[2] << 8) + info->unk130[3];
    srand(seed);
    srandi(seed);
    netReport("Set global random seed = %.8X\n", seed);
    return seed;
}
// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_80458924[0x35] = "親がAID%d Pnum%d aseq%dを承認スタックに入れました。\n";
char lbl_8045895C[0x29] = "親が承認スタックindex%dを開放しました。\n";

// Drops one entry from the approval stack.
static inline void fn_800D467C_inl3(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
    netReport(lbl_8045895C, index);
    for (int i = index; i < 2; i++) {
        parent->unk6C[i][0] = parent->unk6C[i + 1][0];
        parent->unk6C[i][1] = parent->unk6C[i + 1][1];
        parent->unk6C[i][2] = parent->unk6C[i + 1][2];
    }
    parent->unk6C[2][0] = 0xFF;
    parent->unk6C[2][1] = 0;
    parent->unk6C[2][2] = 0;
}

// Drops a node that closed (or was lost) from every table of the shared state; the parent re-assigns the player
// numbers and, in the Wi-Fi lobby, asks the others to suspend the matching.
void muWifiInterfaceTask::closeAIDWifi(int closingAid) {
    muWifiAIDInfo* closing = &m_aidInfos[closingAid];
    u32 aid = closingAid;
    closing->unk210_b7 = 0;
    closing->unk210_b6 = 0;
    unkFCA_b0 = 0;
    for (int node = 0; node < 4; node++) {
        muWifiAIDInfo* safe = muWifiGetSafeParentAIDInfo(this);
        u8 nodeAid = safe->unkE4[node].unk1Data;
        if (nodeAid == aid) {
            safe->unkE4[node].unk0 = 3;
        }
    }
    if (aid == muWifiGetMyAIDClamped()) {
        fn_800CF770(this, aid);
        netReport("closeAIDWifi: 自分のAIDを閉じました\n");
    } else {
        if (aid == Network::getParentAID()) {
            fn_800D165C();
        } else {
            fn_800CF770(this, aid);
        }
        muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
        if (parent != NULL) {
            parent->unk68[aid] = 0;
            NetworkUserData* userData = g_Network.unk34;
            bool matchingLobby = false;
            if (userData->unkA8 == 6 && userData->unk1E0 == 0) {
                matchingLobby = true;
            }
            if (matchingLobby) {
                for (int node = 0; node < 4; node++) {
                    if (aid == parent->unkE4[node].unk1Data) {
                        parent->unkE4[node].unk1Data = 0xFF;
                        m_playerLive[node] = 0xFF;
                        m_playerLiveTime[node] = 0;
                    }
                }
            }
            muWifiAIDInfo* own = fn_800D467C_inl0(this);
            if (own->unk60[0] == aid) {
                own->unk5C = 0;
                own->unk60[0] = 0xFF;
                own->unk60[1] = 0;
                own->unk60[2] = 0;
            }
            own->unk59_b4 = own->unk59_b4 & ~(1 << aid);
            for (int node = 0; node < 4; node++) {
                if (aid == parent->unk6C[node][0]) {
                    netReport("closeAIDWifi:承認待ちAID%d Pnum%dをスタックから破棄しました。\n", aid, parent->unk6C[node][1]);
                    fn_800D467C_inl3(this, node);
                }
            }
            for (int area = 0; area < 4; area++) {
                if (aid == m_playerAreas[area].m_aid) {
                    muWifiClearPlayerArea(&m_playerAreas[area]);
                }
            }
            for (int slot = 0; slot < 3; slot++) {
                own->unk84[aid][slot].unk0_b24 = 0;
                own->unk84[aid][slot].unk1 = 0;
                own->unk84[aid][slot].unk2 = 0x3E;
                own->unk84[aid][slot].unk3 = 0;
                own->unk84[aid][slot].m_teamColor = 0;
                own->unk84[aid][slot].unk6 = 0;
            }
            if (NtBase::isParent() && _getNetworkErrorLevel() == 0) {
                muWifiAIDInfo* master = &m_aidInfos[muWifiGetMyAIDClamped()];
                if (master->unk79Data == aid) {
                    master->unk79Data = 0xFF;
                    netReport("ルール設定者が切断されました\n");
                    unkFC9 |= 0x40;
                }
                fn_800C856C(this, 1);
                Network::getParentAID();
                if ((u32)aid < 4) {
                    muWifiGetSafeParentAIDInfo(this)->unk68[aid] = 0;
                }
                netReport(lbl_804585F4, aid);
                fn_800D0398(this);
                muWifiSendAIDInfo(this, false, 0xFE);
                if ((int)lbl_805A0414 <= 1) {
                    muWifiAIDInfo* safe = muWifiGetSafeParentAIDInfo(this);
                    if (safe->unk78_b4 && safe->unk55 != 4 && ipSwitch::getInstance()->m_source != 1 && NtBase::isParent()) {
                        muWifiGetParentAIDInfo(this)->unk78_b4 = 0;
                        muWifiSendAIDInfo(this, false, 0xFE);
                        u8 liveBits = getGlobalLiveAIDBitmap();
                        u8 parentAid = Network::getParentAID();
                        netReport("親AID%dがマッチングの再開を要求しました。\n", parentAid);
                        union {
                            u8 u;
                            bool b;
                        } liveBitmap;
                        liveBitmap.u = liveBits;
                        lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
                    }
                }
            }
        }
    }
}

u8 muWifiInterfaceTask::getRuleMasterAID() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        info = &m_aidInfos[aid];
    }
    u8 master = info->unk79Data;
    bool live;
    if (master >= 4) {
        live = false;
    } else {
        live = getSafeParentAIDInfo()->unk68[master] == 1;
    }
    if (!live) {
        return 0xFF;
    }
    return info->unk79Data;
}
// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_80458A10[0x17] = "Rule master AID%d->%d\n";
static inline int fn_800D467C_inl1(muWifiInterfaceTask* self) {
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
    if (parent == NULL) {
        return -1;
    }
    int count = 0;
    for (u8 aid = 0; aid < 4; aid++) {
        for (int i = 0; i < 3; i++) {
            if (parent->unk84[aid][i].unk0_b24 != 0) {
                count++;
            }
        }
    }
    return count;
}

static inline u8 getUniqueSequence(muWifiInterfaceTask* self) {
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
    if (parent == NULL) {
        netReport(lbl_804586CC);
        parent = &self->m_aidInfos[muWifiGetMyAIDClamped()];
    }
    parent->_pad10E = (parent->_pad10E + 7) % 255;
    return parent->_pad10E;
}

static inline void fn_800D467C_inl2(muWifiInterfaceTask* self, u8 aid, int player, u8 seq) {
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
    for (int i = 0; i < 4; i++) {
        if (parent->unk6C[i][0] == 0xFF) {
            parent->unk6C[i][0] = aid;
            parent->unk6C[i][1] = player;
            parent->unk6C[i][2] = seq;
            netReport(lbl_80458924, aid, player, seq);
            return;
        }
    }
    parent->_pad10E = (parent->_pad10E + 1) % 255;
}

// processApprovalParent (map name): the parent settles the entry it is asking the others about, or starts the next one.
extern "C" bool fn_800D467C(muWifiInterfaceTask* self) {
    if (!((self->unkFC9 >> 3) & 1)) {
        return false;
    }
    muWifiAIDInfo* own = fn_800D467C_inl0(self);
    bool isAsking = false;
    u8 askedAID = own->unk6C[0][0];
    if (askedAID != 0xFF) {
        u8 askedPlayer = own->unk6C[0][1];
        u8 askedSeq = own->unk6C[0][2];
        bool isAccepted = true;
        for (u8 aid = 0; aid < 4; aid++) {
            if (muWifiIsAIDLive(self, aid) && aid != askedAID) {
                muWifiAIDInfo* info = &self->m_aidInfos[aid];
                if (info->unk60[0] != askedAID) {
                    return false;
                }
                if (info->unk60[1] != askedPlayer) {
                    return false;
                }
                if (info->unk60[2] != askedSeq) {
                    return false;
                }
                if (info->unk5C == 0) {
                    return false;
                }
                if (info->unk5C == 2) {
                    isAccepted = false;
                }
            }
        }
        muWifiAIDInfo::UnkPlayerSlot* asked = &own->unk84[askedAID][askedPlayer];
        if (isAccepted) {
            if (askedPlayer == 0) {
                own->unk68[askedAID] = 1;
            }
            asked->unk0_b24 = 1;
            netReport("processApprovalParent: AID%d player%d seq%dの入場を可決しました。\n", askedAID, askedPlayer, askedSeq);
            fn_800D0398(self);
        } else {
            if (askedPlayer == 0) {
                own->unk68[askedAID] = 0;
            }
            asked->unk0_b24 = 0;
            self->m_aidInfos[askedAID].unk38Slots[askedPlayer].unk0_b24 = 0;
            netReport("processApprovalParent: AID%d player%d seq%dの入場を否決しました。\n", askedAID, askedPlayer, askedSeq);
        }
        fn_800D467C_inl3(self, 0);
        own->unk84[askedAID][0].unk1 = self->m_aidInfos[askedAID].unk38Slots[0].unk1;
        return true;
    }
    for (u8 aid = 0; aid < 4; aid++) {
        int live = muWifiGetSafeParentAIDInfo(self)->unk68[aid];
        if (live == 3) {
            if (self->m_aidInfos[aid].unk38Slots[0].unk0_b24 != 2) {
                return false;
            }
            if (own->unk84[aid][0].unk0_b24 != 0) {
                return false;
            }
            int count = fn_800D467C_inl1(self);
            if (count < 0) {
                return false;
            }
            if (aid < 4) {
                muWifiGetSafeParentAIDInfo(self)->unk68[aid] = 2;
            }
            netReport("親がAID%dの審査を通知しました。\n", aid);
            u8 seq = getUniqueSequence(self);
            fn_800D467C_inl2(self, aid, 0, seq);
            return true;
        }
        if (live == 1) {
            for (int player = 0; player < 3; player++) {
                muWifiAIDInfo::UnkPlayerSlot* slot = &self->m_aidInfos[aid].unk38Slots[player];
                if (slot->unk0_b24 == 2) {
                    u8 seq = slot->unk1;
                    if (own->unk84[aid][player].unk0_b24 == 0) {
                        int count = fn_800D467C_inl1(self);
                        if (count < 0) {
                            return false;
                        }
                        if (count >= lbl_80457158[self->unk6CData].unk1) {
                            own->unk84[aid][player].unk0_b24 = 4;
                            own->unk84[aid][player].unk1 = seq;
                            netReport("processApprovalParent: AID%d player%d aseq%dの入場を拒否しました。\n", aid, player, seq);
                        } else {
                            own->unk84[aid][player].unk0_b24 = 3;
                            own->unk84[aid][player].unk1 = seq;
                            fn_800D467C_inl2(self, aid, player, seq);
                            netReport("processApprovalParent: AID%d player%d aseq%dの入場を審議します。\n", aid, player, seq);
                        }
                        isAsking = true;
                    }
                }
            }
        }
    }
    return isAsking;
}

extern "C" bool fn_800D4EF0(muWifiInterfaceTask* self, wchar_t* outName, u8* outAid, u32* outLocal) {
    if (!((self->unkFC9 >> 3) & 1)) {
        return false;
    }
    u8 pAid = Network::getParentAID();
    muWifiAIDInfo* parent = (pAid == 0xFF) ? NULL : &self->m_aidInfos[pAid];
    if (parent == NULL) {
        return false;
    }
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* myInfo = &self->m_aidInfos[myAid];
    if (myInfo->unk38Slots[0].unk0_b24 != 1) {
        return false;
    }
    u8 aid = parent->unk6C[0][0];
    u8 slot = parent->unk6C[0][1];
    u8 unk2 = parent->unk6C[0][2];
    if (aid == 0xFF) {
        if (myInfo->unk5C != 0) {
            myInfo->unk5C = 0;
            myInfo->unk60[0] = 0xFF;
            myInfo->unk60[1] = 0;
            myInfo->unk60[2] = 0;
            u8 myAid2 = Network::getMyAID();
            if (myAid2 == 0xFF) {
                myAid2 = 4;
            }
            self->m_aidInfos[myAid2].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
        return false;
    }
    if (self->getSafeParentAIDInfo()->unk68[aid] == 0) {
        return false;
    }
    u8 myAid2 = Network::getMyAID();
    if (myAid2 == 0xFF) {
        myAid2 = 4;
    }
    if (aid == myAid2) {
        u8 myAid3 = Network::getMyAID();
        if (myAid3 == 0xFF) {
            myAid3 = 4;
        }
        muWifiAIDInfo* myInfo3 = &self->m_aidInfos[myAid3];
        myInfo3->unk5C = 1;
        myInfo3->unk60[0] = aid;
        myInfo3->unk60[1] = slot;
        myInfo3->unk60[2] = unk2;
        return false;
    }
    if (myInfo->unk60[0] == aid && myInfo->unk60[1] == slot && myInfo->unk60[2] == unk2 && myInfo->unk5C != 0) {
        return false;
    }
    myInfo->unk60[0] = aid;
    myInfo->unk60[1] = slot;
    myInfo->unk60[2] = unk2;
    myInfo->unk5C = 0;
    u8 myAid3 = Network::getMyAID();
    if (myAid3 == 0xFF) {
        myAid3 = 4;
    }
    self->m_aidInfos[myAid3].unk56_b0_1 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    if (outAid != NULL) {
        *outAid = aid;
    }
    if (outLocal != NULL) {
        *outLocal = slot;
    }
    if (aid != 4 && (!(g_NtAIDBitmap & (1 << aid)) || !((self->unkFC9 >> 7) & 1))) {
        *outName = 0;
    } else {
        int count = 5;
        const u8* source = self->m_aidInfos[aid].unk1E0;
        u8* destination = (u8*)outName;
        memset(outName, 0, 12);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) { break; }
        }
        netReport("getAIDName AID%d\n", aid);
    }
    if (*outName == 0) {
        return false;
    }
    return true;
}

// HYPOTHESIS: the answers to an entry request; the names come from the report format "answer:ENTRY_%s" with "OK" and "NG".
enum { ENTRY_OK = 1, ENTRY_NG = 2 };

void muWifiInterfaceTask::answerRequestedEntry(bool accepted, u8 aid, int player) {
    u8 requestAid;
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
    if (parent == NULL || (requestAid = parent->unk6C[0][0]) == 0xFF) {
        netReport("answerRequestedEntry:許可するノードが存在しませんでした。%d\n", aid);
        return;
    }
    u8 requestPlayer = parent->unk6C[0][1];
    u8 requestArea = parent->unk6C[0][2];
    if (requestAid != aid) {
        netReport("answerRequestedEntry:返答したプレイヤーが違いました。req:aid%d pnum%d<>ent:aid%d pnum%d seq%d\n", aid, player, requestAid, requestPlayer, requestArea);
        return;
    }
    netReport("answerRequestedEntry: answer:ENTRY_%s req:aid%d pnum%d seq%d\n", accepted ? lbl_8059E170 : lbl_8059E174, aid, requestPlayer, requestArea);
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    own->unk5C = accepted ? ENTRY_OK : ENTRY_NG;
    own->unk60[0] = requestAid;
    own->unk60[1] = requestPlayer;
    own->unk60[2] = requestArea;
    muWifiSendAIDInfo(this, false, 0xFE);
}

// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_80458C3C[0x36] = "都合により参加要求された全てのプレイヤーを拒否します\n";

void muWifiInterfaceTask::sendInitialAIDInfo(u32 aid) {
    if (unkFCC_b24 == 4) {
        if (NtBase::isParent()) {
            netReport("接続してきたノードに親の状態を送信します。\n");
            if (aid < 4) {
                u8 parentAid = Network::getParentAID();
                muWifiAIDInfo* parent;
                if (parentAid == 0xFF) {
                    u8 myAid = Network::getMyAID();
                    if (myAid == 0xFF) {
                        myAid = 4;
                    }
                    parent = &m_aidInfos[myAid];
                } else {
                    parent = &m_aidInfos[parentAid];
                    if (!parent->unk78_b7) {
                        u8 myAid = Network::getMyAID();
                        if (myAid == 0xFF) {
                            myAid = 4;
                        }
                        parent = &m_aidInfos[myAid];
                    }
                }
                parent->unk68[aid] = 3;
            }
        } else {
            netReport("接続してきたノードに自分の状態を送信します。\n");
        }
        fn_80145B98(lbl_805A03A8, aid);
    }
}

// muWifiInterfaceTask::requestConnection (the map name); kept under the stand-in name.
extern "C" bool fn_800D54DC(muWifiInterfaceTask* self) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    if (aid == 4) {
        netReport("AIDが確定していません\n");
        return false;
    }
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[aid];
    }
    if (parent == NULL) {
        netReport("requestApproval:親がいません\n");
        return false;
    }
    self->unkFCC_b24 = 1;
    netReport("requestApproval: 共有データ待ちになりました。\n");
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[aid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    return true;
}

// HYPOTHESIS: muWifiInterfaceTask::testMatchingFriendGroupInfo (map name; handleRecvBroadcast calls it by the symbol).
// Checks the group info that the parent of a friend match sent: when every live player agrees, the match is accepted
// (state 2), or the group is split up (6, and 7 when the parent's game mode differs or too few players take part).
extern "C" void fn_800D55E8(muWifiInterfaceTask* self) {
    if (self->unkFCC_b24 == 1 && !NtBase::isParent()) {
        muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
        if (parent != NULL && parent->unk210_b7) {
            if (parent->unk7B_8 != self->unk6CData) {
                netReport("testMatchingGroupInfo:接続してみたらゲームモードが違っていました\n");
                netReport("testMatchingGroupInfo: Parent %d  Local %d\n", parent->unk7B_8, self->unk6CData);
                self->unkFCC_b24 = 7;
                return;
            }
            u32 liveBits = 0;
            u32 flagBits = 0;
            u8 myAid = muWifiGetMyAIDClamped();
            for (u32 aid = 0; aid < 4; aid++) {
                if ((u8)aid != myAid && muWifiIsAIDLive(self, (u8)aid)) {
                    liveBits |= 1 << (u8)aid;
                    flagBits |= self->m_aidInfos[(u8)aid].unk210_b7 << (u8)aid;
                }
            }
            if (liveBits != flagBits) {
                return;
            }
            u8 count = 0;
            for (u32 node = 0; node < 4; node++) {
                for (int slot = 0; slot < 3; slot++) {
                    if (parent->unk84[(u8)node][slot].unk0_b24 != 0) {
                        count++;
                    }
                }
            }
            for (u32 node = 0; node < 4; node++) {
                u8 own = muWifiGetMyAIDClamped();
                if ((u8)node != own && (parent->unk68[(u8)node] == 2 || parent->unk68[(u8)node] == 3)) {
                    count++;
                }
            }
            netReport("ノード内に接続した結果、現在%d人のプレイヤーがノード内に存在します\n", count);
            if (count >= lbl_80457158[self->unk6CData].unk1) {
                netReport("testMatchingGroupInfo:接続してみたら、最大人数を超えていました\n");
                self->unkFCC_b24 = 7;
                return;
            }
            u32 readyBits;
            u8 ownFriends = self->m_aidInfos[muWifiGetMyAIDClamped()].unk59_b4;
            readyBits = 0;
            bool allAgree = true;
            for (u32 aid = 0; aid < 4; aid++) {
                if ((u8)aid != myAid && muWifiIsAIDLive(self, (u8)aid)) {
                    readyBits |= self->m_aidInfos[(u8)aid].unk56_b4 << (u8)aid;
                    if (((self->m_aidInfos[(u8)aid].unk59_b4 >> myAid) & 1) == 0) {
                        netReport("AID%dからみた自分のAID%dは友達ではありません\n", (u8)aid, myAid);
                        allAgree = false;
                    }
                    if ((ownFriends & (1 << (u8)aid)) == 0) {
                        netReport("自分のAID%dから見たAID%dは友達ではありません\n", myAid, (u8)aid);
                        allAgree = false;
                    }
                }
            }
            if (readyBits != 0 && !allAgree) {
                netReport("testMatchingGroupInfo:親が変更された上、自分のノードと友達でないノードがいます\n");
                self->unkFCC_b24 = 6;
                return;
            }
            self->unkFCC_b24 = 2;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_800D5A7C {
extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void disconnectAll__7NetworkFb(void*, int);
extern "C" void netReport__FPCce(const char*, ...);
extern "C" char g_Network[];
struct FccWord { u32 top : 8; u32 rest : 24; };
struct Entry { char pad[0x218]; };
struct Parent { char pad[0x70]; Entry entries[5]; };
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
static inline s32 getId(char* ent) {
    u32 w = *(u32*)(ent + 0x78);
    return (s32)((w << 24) | ((w >> 8) & 0x800000)) >> 24;
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800D5A7C(char* self) {
    char* ent;
    u8 idx;
    u8 local;
    u8 raw;
    s32 st;
    if ((*(s32*)(self + 0xFCC) >> 24) != 1) return;
    if (isParent__6NtBaseFv() != 0) return;
    idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) ent = 0;
    else ent = (char*)&((Parent*)self)->entries[idx];
    if (ent == 0) return;
    if (!((ent[0x210] >> 7) & 1)) return;
    s32 id = getId(ent);
    if (id != *(s32*)(self + 0x6C)) {
        netReport__FPCce("testMatchingGroupInfo:接続してみたらゲームモードが違っていました\n");
        netReport__FPCce("testMatchingGroupInfo: Parent %d  Local %d\n", getId(ent), *(s32*)(self + 0x6C));
        disconnectAll__7NetworkFb(g_Network, 1);
        return;
    }
    local = getMyAID__7NetworkFv();
    if (local == 0xFF) local = 4;
    idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) {
        u8 alt = getMyAID__7NetworkFv();
        if (alt == 0xFF) alt = 4;
        ent = self + alt * 0x218 + 0x70;
    } else {
        ent = (char*)&((Parent*)self)->entries[idx];
        if (!(((u8)ent[0x78] >> 7) & 1)) {
            u8 alt = getMyAID__7NetworkFv();
            if (alt == 0xFF) alt = 4;
            ent = self + alt * 0x218 + 0x70;
        }
    }
    raw = (ent + local)[0x68];
    st = raw;
    if (st == 1) {
        ((FccWord*)(self + 0xFCC))->top = 4;
        netReport__FPCce("testMatchingGroupInfo:おきらく系で参加が承認されました\n", st);
        return;
    }
    if (st == 4) {
        netReport__FPCce("testMatchingGroupInfo:おきらく系で参加が拒否されました\n", st);
        disconnectAll__7NetworkFb(g_Network, 1);
        return;
    }
    netReport__FPCce("testMatchingGroupInfo:おきらく系で参加の返事待ちです%d\n", st);
}
}

// TODO: clean up, give variables real names
namespace jj_800D5C58 {

extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void fn_800CD934(void*, u8);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, u8);
extern "C" int lbl_805A03A8;
extern "C" signed char lbl_805A0414;

struct StatusWord {
    signed int state : 8;
    unsigned int rest : 24;
};
struct Slot {
    StatusWord w;
    u32 x;
};
struct Group {
    Slot s[3];
};
struct Entry {
    u8 pad[0x84];
    Group g[4];
};
inline u8 localIndex() {
    u8 index = getMyAID__7NetworkFv();
    if (index == 0xFF) index = 4;
    return index;
}
inline u8* selectedEntry(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF) return 0;
    return (u8*)((u32)self + 0x70 + index * 0x218);
}
inline int countSelected(u8* self) {
    int count;
    u8 i;
    Entry* entry = (Entry*)selectedEntry(self);
    if (entry == 0) {
        count = -1;
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            for (u8 j = 0; j < 3; j++) {
                if (entry->g[i].s[j].w.state != 0) count++;
            }
        }
    }
    return count;
}
extern "C" int requestApproval__19muWifiInterfaceTaskFi(u8* self, int slotIndex) {
    u8* selected;
    int offset;
    u8 value;
    if ((isParent__6NtBaseFv() != 0 && lbl_805A0414 == 1) || localIndex() == 4) {
        if (slotIndex == 0 || slotIndex >= 4) return 0;
        u8* local = self + localIndex() * 0x218;
        u8* sel = self + localIndex() * 0x218;
        u8* slots = local + 0xA8;
        if (sel[0xDC] != 0xFF) {
            netReport("requestApproval:?別のプレイヤーAID%d Pnum%dを承認中です?\n", sel[0xDC], sel[0xDD]);
            return 0;
        }
        if (countSelected(self) >= 4) {
            netReport("requestApproval:全プレイヤー数の上限です\n");
            return 0;
        }
        int first = ((StatusWord*)(slots + 8))->state;
        int second;
        if (first > 1 || (second = ((StatusWord*)(slots + 0x10))->state) > 1) {
            netReport("requestApproval:自分のノードの別のプレイヤーが追加リクエスト中です\n");
            return 0;
        }
        u8 index = 0;
        if (first == 0) index = 1;
        else if (second == 0) index = 2;
        if (index == 0) {
            netReport("requestApproval:これ以上プレイヤーを追加できません\n");
            return 0;
        }
        ((StatusWord*)(slots + index * 8))->state = 1;
        slotIndex *= 8;
        ((StatusWord*)(self + slotIndex + 0x50))->state = 1;
        *(self + slotIndex + 0x4C) = localIndex();
        *(self + slotIndex + 0x4D) = index;
        netReport("requestApproval: プレイヤーを追加しました。AID%d playerNo%d\n", localIndex(), index);
        u8 count = 0;
        for (int i = 0; i < 4; i++) {
            if (((StatusWord*)(slots + i * 8))->state != 0) count++;
        }
        if (self[0xFD5] != count) {
            netReport("updatePlayerArea: プレイヤー数が変化しました %d->%d\n", self[0xFD5], count);
            self[0xFD5] = count;
            self[0xFCA] |= 4;
            fn_800CD934(self, count);
        }
        return 1;
    }
    if (localIndex() == 4) {
        netReport("AIDが確定していません\n");
        return 0;
    }
    if (slotIndex != 0) {
        s8* e = (s8*)selectedEntry(self);
        int n;
        if (e == 0) n = 1;
        else {
            n = 0;
            if (e[0x68] == 1) n = 1;
            if (e[0x69] == 1) n++;
            if (e[0x6A] == 1) n++;
            if (e[0x6B] == 1) n++;
        }
        if (n < 2) {
            netReport("接続ノード数が2ノード未満です\n");
            return 0;
        }
    }
    {
        u8* local = self + localIndex() * 0x218;
        u8 host = getParentAID__7NetworkFv();
        if (host == 0xFF)
            selected = 0;
        else
            selected = (u8*)((u32)self + 0x70 + host * 0x218);
        if (selected == 0) {
            netReport("requestApproval:親がいません\n");
            return 0;
        }
        u8* slots = local + 0xA8;
        if (slotIndex == 0) {
            if ((self[0xFC9] >> 3) & 1) {
                u8* p = selected + localIndex() * 0x18;
                u8 hv = p[0x85];
                p[0x85] = 0x7B;
                *(selected + localIndex() + 0x68) = 2;
                hv = (hv + 1) % 255;
                ((StatusWord*)slots)->state = 2;
                slots[1] = hv;
                ((StatusWord*)(self + 0x50))->state = 3;
                self[0x4C] = localIndex();
                self[0x4D] = 0;
                self[0x4F] = hv;
                netReport("requestApproval: ノードの追加要求を出しました。AID%d playerNo0 aseq%d\n", localIndex(), hv);
            }
            u8 hostIndex = getParentAID__7NetworkFv();
            u8* q = self + localIndex() * 0x218;
            q[0xC6] |= 1;
            fn_800D0AE0(self, q);
            fn_80145B98(lbl_805A03A8, hostIndex);
            *(u16*)(self + 0xFDC) = 0x12C0;
            return 1;
        }
        if (selected[0x6C] != 0xFF) {
            netReport("requestApproval:別のプレイヤーAID%d Pnum%dを承認中です\n", selected[0x6C], selected[0x6D]);
            return 0;
        }
        offset = slotIndex * 8;
        if ((self + offset)[0x4C] != 0xFF) return 0;
        int state = ((StatusWord*)(self + offset + 0x50))->state;
        if (state == 1) {
            netReport("requestApproval:既に参加中のプレイヤーAID%d Pnum%dをリクエストしようとしました\n", selected[0x6C], selected[0x6D]);
            return 0;
        }
        if (state == 3) {
            netReport("requestApproval:既にリクエスト中です\n");
            return 0;
        }
        if (countSelected(self) >= 4) {
            netReport("requestApproval:全プレイヤー数の上限です\n");
            return 0;
        }
        int first = ((StatusWord*)(slots + 8))->state;
        int second;
        if (first > 1 || (second = ((StatusWord*)(slots + 0x10))->state) > 1) {
            netReport("requestApproval:自分のノードの別のプレイヤーが追加リクエスト中です\n");
            return 0;
        }
        u8 index = 0;
        if (first == 0) index = 1;
        else if (second == 0) index = 2;
        if (index == 0) {
            netReport("requestApproval:これ以上プレイヤーを追加できません\n");
            return 0;
        }
        Slot* remoteSlot = &((Entry*)selected)->g[localIndex()].s[index];
        value = (((u8*)remoteSlot)[1] + 1) % 255;
        ((StatusWord*)(slots + index * 8))->state = 2;
        ((u8*)&((Slot*)slots)[index])[1] = value;
        ((StatusWord*)(self + offset + 0x50))->state = 3;
        (self + offset)[0x4C] = localIndex();
        (self + offset)[0x4D] = index;
        (self + offset)[0x4F] = value;
        u8 selectedIndex = getParentAID__7NetworkFv();
        u8* q = self + localIndex() * 0x218;
        q[0xC6] |= 1;
        fn_800D0AE0(self, q);
        fn_80145B98(lbl_805A03A8, selectedIndex);
        netReport("requestApproval: プレイヤーの追加要求を出しました。AID%d playerNo%d aseq%d\n", localIndex(), index, value);
        return 1;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_800D64A8 {
extern "C" {
u8 getMyAID__7NetworkFv();
u8 getParentAID__7NetworkFv();
void netReport__FPCce(const char*, ...);
extern "C" u8 lbl_805A0414;
}
inline void countPlayers(s32& count, u8& i, u8* p) {
    if (p == 0) count = -1;
    else {
        count = 0;
        for (i = 0; i < 4; i++) {
            u8* q = p + i * 0x18;
            for (int j = 0; j < 3; j++) {
                if ((*(s32*)(q + 0x84 + j * 8) >> 24) != 0) count++;
            }
        }
    }
}
char lbl_80459210[0x48] = "testReq:既に参加中のプレイヤーAID%d Pnum%dをリクエストしようとしました\n";
char lbl_80459258[0x1E] = "testReq:既にリクエスト中です\n";
char lbl_80459278[0x3C] = "testReq:自分のノードの別のプレイヤーが追加リクエスト中です\n";
// The string base stays an explicit local here: with literals the compiler's own base takes the wrong register.
extern "C" s32 testRequestApproval__19muWifiInterfaceTaskFi(u8* self, s32 slot) {
u8* gg;
u8 idx;
u8 l;
u32 ctr;
u8 kk;
u8 kkb;
u8* e;
u8* sub;
u8* p;
s32 r6;
s32 r6b;
s32 cnt;
s32 r;
s32 b0;
s32 b8;
s32 r3;
const char* base;
base = (char*)lbl_80457158;
gg = (u8*)g_GameGlobal->m_selCharData;
if (gg[6] != 0) return 0;
idx = getMyAID__7NetworkFv();
if (idx == 0xFF) idx = 4;
e = self + idx * 0x218;
if (!((e[0xE8] >> 7) & 1) || (s32)lbl_805A0414 > 1) {
    l = getMyAID__7NetworkFv();
    if (l == 0xFF) l = 4;
    if (l != 4) goto D;
}
if (slot == 0 && slot >= 4) return 0;
if ((*(s32*)(self + slot * 8 + 0x50) >> 24) == 1) return 0;
idx = getParentAID__7NetworkFv();
p = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
countPlayers(r6, kk, p);
if (r6 >= 4) return 0;
b0 = *(s32*)(e + 0xB0) >> 24;
r3 = 0;
if (b0 == 0) r3 = 1;
else {
    b8 = *(s32*)(e + 0xB8) >> 24;
    if (b8 == 0) r3 = 2;
}
return r3 != 0;
D:
l = getMyAID__7NetworkFv();
if (l == 0xFF) l = 4;
if (l == 4) return 0;
if (slot != 0) {
    idx = getParentAID__7NetworkFv();
    sub = (idx == 0xFF) ? 0 : self + idx * 0x218 + 0x70;
    if (sub == 0) cnt = 1;
    else {
        cnt = 0;
        if ((s32)sub[0x68] == 1) cnt = 1;
        if ((s32)sub[0x69] == 1) cnt++;
        if ((s32)sub[0x6A] == 1) cnt++;
        if ((s32)sub[0x6B] == 1) cnt++;
    }
    if (cnt < 2) return 0;
}
idx = getParentAID__7NetworkFv();
sub = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
if (sub == 0) return 0;
if (sub[0x6C] != 0xFF) return 0;
if ((self + slot * 8)[0x4C] != 0xFF) return 0;
r = *(s32*)(self + slot * 8 + 0x50) >> 24;
if (r == 1) {
    netReport__FPCce(base + 0x20B8, sub[0x6C], sub[0x6D]);
    return 0;
}
if (r == 3) {
    netReport__FPCce(base + 0x2100, sub[0x6C], sub);
    return 0;
}
idx = getParentAID__7NetworkFv();
p = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
countPlayers(r6b, kkb, p);
if (r6b >= 4) return 0;
b0 = *(s32*)(e + 0xB0) >> 24;
if (b0 > 1 || (b8 = *(s32*)(e + 0xB8) >> 24) > 1) {
    netReport__FPCce(base + 0x2120);
    return 0;
}
r3 = 0;
if (b0 == 0) r3 = 1;
else if (b8 == 0) r3 = 2;
return r3 != 0;
}
}

s32 muWifiInterfaceTask::getMeleeRestTime(u8* flag) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL || unkFCC_b24 < 3) {
        return -1;
    }
    if (flag != NULL) {
        *flag = info->unk56_b2;
    }
    return info->unk8;
}

u8 muWifiInterfaceTask::getRuleType() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL || unkFCC_b24 < 3) {
        return 0xFF;
    }
    return info->unk3;
}
// Frees a player area of the own node and the player slot behind it (the name comes from its reports).
static inline void clearNewPlayer(muWifiInterfaceTask* self, int playerArea) {
    u8 aid = self->m_playerAreas[playerArea].m_aid;
    u8 local = self->m_playerAreas[playerArea].m_localPlayer;
    muWifiClearPlayerArea(&self->m_playerAreas[playerArea]);
    if (aid == 0xFF) {
        netReport("clearNewPlayer:未定義のAIDでした。\n");
    } else if (aid != muWifiGetMyAIDClamped()) {
        netReport("clearNewPlayer:自ノードではありませんでした。AID%d\n", aid);
    } else {
        muWifiAIDInfo* own = &self->m_aidInfos[muWifiGetMyAIDClamped()];
        if (own->unk38Slots[local].unk0_b24 != 0) {
            own->unk38Slots[local].unk0_b24 = 0;
            own->unk38Slots[local].unk1 = 0;
            own->unk38Slots[local].unk2 = 0x3E;
            own->unk38Slots[local].unk3 = 0;
            own->unk38Slots[local].m_teamColor = 0;
            own->unk38Slots[local].unk6 = 0;
            muWifiSendAIDInfo(self, true, 0xFE);
        }
    }
}

// Makes a player area and the player slot behind it active (the name comes from its reports).
static inline void setNewPlayer(muWifiInterfaceTask* self, int playerArea) {
    u8 aid = self->m_playerAreas[playerArea].m_aid;
    u8 local = self->m_playerAreas[playerArea].m_localPlayer;
    muWifiAIDInfo* own = &self->m_aidInfos[muWifiGetMyAIDClamped()];
    if (aid == 0xFF) {
        netReport("setNewPlayer:未定義のAIDでした。\n");
    } else if (aid != muWifiGetMyAIDClamped()) {
        netReport("setNewPlayer:自ノードではありませんでした。AID%d\n", aid);
    } else if (own->unk38Slots[local].unk0_b24 != 1) {
        own->unk38Slots[local].unk0_b24 = 1;
        self->m_playerAreas[playerArea].unk4_b24 = 1;
        muWifiSendAIDInfo(self, true, 0xFE);
    }
}

// HYPOTHESIS: 0 while the entry is undecided, 1 accepted, 2 refused.
int muWifiInterfaceTask::isPermittedEntry(int playerArea) {
    NtBase* base;
    if (unkFCC_b24 == 5 || unkFCC_b24 == 6 || unkFCC_b24 == 7) {
        return 2;
    }
    if (((u8*)g_GameGlobal->m_selCharData)[6] != 0) {
        if ((u8)(Network::getParentAID() == 0) == 0xFF || muWifiGetMyAIDClamped() == 4) {
            return 0;
        }
    }
    if ((NtBase::isParent() && (s32)lbl_805A0414 == 1) || muWifiGetMyAIDClamped() == 4) {
        if (m_playerAreas[playerArea].unk4_b24 == 1) {
            return 1;
        }
        return 2;
    }
    u8 aid = m_playerAreas[playerArea].m_aid;
    u8 local = m_playerAreas[playerArea].m_localPlayer;
    u8 seq = m_playerAreas[playerArea].unk2[1];
    if (aid == 0xFF) {
        netReport("isPermittedEntry: 追加Playerの要求が確認できません! aid%d idx%d\n", muWifiGetMyAIDClamped(), playerArea);
        if (playerArea == 0) {
            // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
            base = (NtBase*)g_Network.disconnectAll(false);
            m_appNetworkError[0] = 0;
            m_appNetworkError[1] = 0;
            base->clearAppErrorStatus();
        } else {
            clearNewPlayer(this, playerArea);
        }
        return 2;
    }
    muWifiAIDInfo* own = fn_800D467C_inl0(this);
    if (own->unk38Slots[local].unk0_b24 == 1) {
        return 1;
    }
    if (local == 0) {
        if (unkFCC_b24 == 4) {
            return 1;
        }
        if (unk6CData == 0 && unkFD3 != 0xFF) {
            u8 parentAID = Network::getParentAID();
            u8 firstAID = unkFD3;
            if (firstAID != parentAID && firstAID != 0xFF) {
                u8 currentAID = Network::getParentAID();
                netReport("承認待ち中に親がいなくなりました。first:%d current:%d\n", unkFD3, currentAID);
                currentAID = Network::getParentAID();
                netMinReport__FPCce("wait approval:no parent %d %d\n", unkFD3, currentAID);
                return 2;
            }
        }
        if (NtBase::isParent()) {
            netReport("isPermittedEntry: 承認待ち中に親になりました!\n");
            // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
            base = (NtBase*)g_Network.disconnectAll(false);
            m_appNetworkError[0] = 0;
            m_appNetworkError[1] = 0;
            base->clearAppErrorStatus();
            return 2;
        }
        if (unkFCC_b24 != 3) {
            return 0;
        }
    }
    muWifiAIDInfo* parent;
    if (unkFCA_b5 && muWifiGetMyAIDClamped() == 4) {
        parent = &m_aidInfos[muWifiGetMyAIDClamped()];
    } else {
        parent = muWifiGetParentAIDInfo(this);
        if (parent == NULL) {
            netReport("isPermittedEntry: 承認待ち中に親がいなくなり承認が却下されました\n");
            if (playerArea == 0) {
                // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
                base = (NtBase*)g_Network.disconnectAll(false);
                m_appNetworkError[0] = 0;
                m_appNetworkError[1] = 0;
                base->clearAppErrorStatus();
            } else {
                clearNewPlayer(this, playerArea);
            }
            return 2;
        }
    }
    if (playerArea != 0) {
        if (parent->unk6C[0][0] != 0xFF && (parent->unk6C[0][0] != aid || parent->unk6C[0][1] != local)) {
            clearNewPlayer(this, playerArea);
            return 2;
        }
    }
    muWifiAIDInfo::UnkPlayerSlot* slot = &parent->unk84[aid][local];
    if (playerArea == 0) {
        if (unkFCC_b24 < 4) {
            if (m_aidInfos[muWifiGetMyAIDClamped()].unk55 == 0) {
                if (*(u16*)unkFDC != 0) {
                    (*(u16*)unkFDC)--;
                }
                if (*(u16*)unkFDC == 0) {
                    netReport("isPermittedEntry: タイムアウトしました\n");
                    // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
                    base = (NtBase*)g_Network.disconnectAll(false);
                    m_appNetworkError[0] = 0;
                    m_appNetworkError[1] = 0;
                    base->clearAppErrorStatus();
                    unkFCC_b24 = 5;
                    return 2;
                }
            }
        }
        if (unkFCC_b24 != 3) {
            return 0;
        }
        if (!NtBase::isParent() && slot->unk1 != seq) {
            return 0;
        }
        u8 myAID = muWifiGetMyAIDClamped();
        switch (muWifiGetSafeParentAIDInfo(this)->unk68[myAID]) {
        case 0:
            netReport("isPermittedEntry: ノードの参加が否決されました\n");
            // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
            base = (NtBase*)g_Network.disconnectAll(false);
            m_appNetworkError[0] = 0;
            m_appNetworkError[1] = 0;
            base->clearAppErrorStatus();
            unkFCC_b24 = 5;
            return 2;
        case 2:
            return 0;
        case 1:
            netReport("isPermittedEntry: ノードの参加が承認されました\n");
            setNewPlayer(this, 0);
            own->unk38Slots[0].unk0_b24 = 1;
            if (own->unk55 == 0) {
                own->unk55 = 1;
            }
            muWifiSendAIDInfo(this, true, 0xFE);
            unkFCC_b24 = 4;
            return 1;
        default:
            netReport("isPermittedEntry: 何かの理由でノードの参加が拒否されました\n");
            // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
            base = (NtBase*)g_Network.disconnectAll(false);
            m_appNetworkError[0] = 0;
            m_appNetworkError[1] = 0;
            base->clearAppErrorStatus();
            unkFCC_b24 = 5;
            return 2;
        }
    } else {
        switch (slot->unk0_b24) {
        case 0:
            if (!NtBase::isParent() && slot->unk1 != seq) {
                return 0;
            }
            clearNewPlayer(this, playerArea);
            netReport("追加Playerの参加が拒否されました aid%d player%d idx%d seq%d\n", muWifiGetMyAIDClamped(), local, playerArea, seq);
            return 2;
        case 1:
            setNewPlayer(this, playerArea);
            netReport("追加Playerの参加が許可されました aid%d player%d idx%d seq%d\n", muWifiGetMyAIDClamped(), local, playerArea, seq);
            return 1;
        case 3:
            return 0;
        case 2:
        case 4:
        default:
            clearNewPlayer(this, playerArea);
            netReport("追加Playerの参加が拒否されました aid%d player%d idx%d seq%d\n", muWifiGetMyAIDClamped(), local, playerArea, seq);
            return 2;
        }
    }
}
// MATCH-ONLY: report text of a function the original's linker dropped; it only keeps its place in the string pool.
char lbl_804595BC[0x34] = "cancelApproval: 参加要求をしていません aid%d idx%d\n";
char lbl_804595F0[0x44] = "cancelApproval: 要求したシーケンス番号が異なっています aid%d idx%d\n";
char lbl_80459634[0x53] = "cancelApproval: プレイヤーの追加要求をキャンセルしました。AID%d playerNo%d aseq%d\n";
char lbl_80459688[0x1E] = "cancelApproval: 親がいません\n";


// HYPOTHESIS: clearApprovalPlayers drops the own players still waiting for approval in areas 1-3.
extern "C" void fn_800D78C0(muWifiInterfaceTask* self) {
    int i;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* myInfo = &self->m_aidInfos[myAid];
    bool cleared = false;
    for (i = 1; i < 4; i++) {
        u8 aid = self->m_playerAreas[i].m_aid;
        s32 kind = self->m_playerAreas[i].unk4_b24;
        u8 local = self->m_playerAreas[i].m_localPlayer;
        u8 unk3 = self->m_playerAreas[i].unk2[1];
        u8 mine = Network::getMyAID();
        if (mine == 0xFF) {
            mine = 4;
        }
        if (aid == mine && kind == 3) {
            muWifiAIDInfo::UnkPlayerSlot* slot = &myInfo->unk38Slots[local];
            slot->unk0_b24 = 0;
            slot->unk2 = 0x3E;
            slot->unk3 = 0;
            slot->m_teamColor = 0;
            slot->unk6 = 0;
            slot->unk1 = unk3;
            self->m_playerAreas[i].m_aid = 0xFF;
            self->m_playerAreas[i].m_localPlayer = 0;
            muWifiPlayerArea* area = &self->m_playerAreas[i];
            area->unk4_b24 = 0;
            self->m_playerAreas[i].unk2[0] = 0;
            self->m_playerAreas[i].unk2[1] = 0;
            area->unk5_b7 = 0;
            u8 reportAid = Network::getMyAID();
            if (reportAid == 0xFF) {
                reportAid = 4;
            }
            netReport("clearApprovalPlayers: プレイヤーの追加要求をキャンセルしました。AID%d playerNo%d\n", reportAid, local);
            cleared = true;
        }
    }
    if (cleared) {
        u8 pAid = Network::getParentAID();
        if (pAid == 0xFF) {
            netReport("clearApprovalPlayers: 親がいません\n");
        } else {
            u8 myAid2 = Network::getMyAID();
            if (myAid2 == 0xFF) {
                myAid2 = 4;
            }
            self->m_aidInfos[myAid2].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, pAid);
        }
    }
}

bool muWifiInterfaceTask::isCancelApprovalCalled(u8* aid, int* player) {
    muWifiAIDInfo* parent;
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        parent = NULL;
    } else {
        parent = &m_aidInfos[parentAID];
    }
    if (parent == NULL) {
        return true;
    }
    u8 myAID = Network::getMyAID();
    if (myAID == 0xFF) {
        myAID = 4;
    }
    u8* self = reinterpret_cast<u8*>(this);
    u8* mine;
    mine = self + myAID * 0x218;
    if (mine[0xD2] == 0xFF) {
        return false;
    }
    u8* p = reinterpret_cast<u8*>(parent);
    u8 a = p[0x6C];
    u8 b = p[0x6D];
    u8 cur;
    u8 c = p[0x6E];
    if (a == 0xFF || ((cur = self[0xFCD]), cur != a) || self[0xFCE] != b) {
        if (*reinterpret_cast<s32*>(mine + 0xCC) != 0) {
            *reinterpret_cast<s32*>(mine + 0xCC) = 0;
            mine[0xD0] = 0xFF;
            mine[0xD1] = 0;
            mine[0xD2] = 0;
            myAID = Network::getMyAID();
            if (myAID == 0xFF) {
                myAID = 4;
            }
            mine = reinterpret_cast<u8*>(this) + myAID * 0x218;
            reinterpret_cast<s8*>(mine)[0xC6] &= ~1;
            fn_800D0AE0(this);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
        *aid = self[0xFCD];
        *player = self[0xFCE];
        self[0xFCD] = a;
        self[0xFCE] = b;
        return true;
    }
    if (mine[0xD0] == a && mine[0xD1] == b && mine[0xD2] == c) {
        return false;
    }
    *aid = cur;
    *player = self[0xFCE];
    self[0xFCD] = a;
    self[0xFCE] = b;
    return true;
}

namespace jj_800D7C0C {
extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 player;
    u8 pad2[0x218 - 0x7A];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_800D7C0C(void* self, s32 slot, s32 flag) {
    Parent* parent = (Parent*)self;
    Entry* e;
    u8* q;
    s32 cond = (*((u8*)self + 0xFCA) >> 5) & 1;
    u8 player;

    if (cond == 0) {
        u8 idx = getParentAID__7NetworkFv();
        if (idx == 0xFF)
            e = 0;
        else
            e = &parent->entries[idx];

        if (e == 0)
            e = &parent->entries[localIdx()];

        player = e->player;
        s32 v;
        if (player >= 4)
            v = 0;
        else {
            u8 s = getParentAID__7NetworkFv();
            Entry* t;
            if (s == 0xFF)
                t = &parent->entries[localIdx()];
            else {
                t = &parent->entries[s];
                if (!t->active)
                    t = &parent->entries[localIdx()];
            }
            v = (t->states[player] - 1) == 0;
        }

        u8 pick = v ? e->player : 0xFF;
        cond = (pick == localIdx());
    }

    if (!cond)
        return 0;

    int off;
    u8* p;
    if (flag != 0) {
        off = slot * 8;
        p = (u8*)self + off;
        q = p + 0x4C;
        if (p[0x4C] != 0xFF)
            return 0;
    } else {
        u8 local = localIdx();
        off = slot * 8;
        p = (u8*)self + off;
        q = p + 0x4C;
        if (p[0x4C] != local || !((p[0x51] >> 7) & 1))
            return 0;
    }

    ((u8*)self + off)[0x4C] = 0xFF;
    ((u8*)self + off)[0x4D] = 0;
    *(u32*)((u32)self + off + 0x50) &= 0xFFFFFF;
    ((u8*)self + off)[0x4E] = 0;
    ((u8*)self + off)[0x4F] = 0;
    ((u8*)self + off)[0x51] =
        (u8)((((u8*)self + off)[0x51] & ~0x80) | ((flag << 7) & 0x80));

    if (flag != 0)
        *q = localIdx();

    return 1;
}
}

void muWifiInterfaceTask::exitNodePlayer(int playerArea) {
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    if (muWifiGetParentAIDInfo(this) == NULL) {
        netReport("exitNodePlayer:親がいません\n");
    }
    u8 aid = m_playerAreas[playerArea].m_aid;
    u8 local = m_playerAreas[playerArea].m_localPlayer;
    if (aid != muWifiGetMyAIDClamped()) {
        netReport("exitNodePlayer:自分のAIDではありません。pArea%d, myAID%d<>AID%d\n", playerArea, muWifiGetMyAIDClamped(), aid);
        return;
    }
    s32 kind = m_playerAreas[playerArea].unk4_b24;
    if (kind != 1 && kind != 3) {
        netReport("exitNodePlayer:参加していないプレイヤー pArea%d AID%d Pnum%dが抜けようとしました\n", playerArea, aid, local);
        return;
    }
    if (own->unk38Slots[local].unk0_b24 == 0) {
        netReport("exitNodePlayer:参加していないプレイヤー pArea%d AID%d Pnum%dが抜けようとしました\n", playerArea, aid, local);
        return;
    }
    clearNewPlayer(this, playerArea);
    netReport("exitNodePlayer:追加プレーヤー pArea%d AID%d Pnum%dが抜けました\n", playerArea, aid, local);
    if ((NtBase::isParent() && (s32)lbl_805A0414 == 1) || muWifiGetMyAIDClamped() == 4) {
        u8 count = 0;
        for (int i = 0; i < 4; i++) {
            if (own->unk38Slots[i].unk0_b24 != 0) {
                count++;
            }
        }
        if (unkFD5 != count) {
            netReport("updatePlayerArea: プレイヤー数が変化しました %d->%d\n", unkFD5, count);
            unkFD5 = count;
            unkFCA_b2 = 1;
            fn_800CD934(this, count);
        }
    }
}

u8 muWifiInterfaceTask::getPlayerArea(int index, u8* localPlayer) {
    *localPlayer = m_playerAreas[index].m_localPlayer;
    return m_playerAreas[index].m_aid;
}

void muWifiInterfaceTask::setSelCharGameRule(const void* rule, bool send) {
    const u8* bytes = static_cast<const u8*>(rule);
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* own = &m_aidInfos[aid];
    own->unk64[0] = bytes[0];
    own->unk64[1] = bytes[1];
    own->unk64[2] = bytes[2];
    own->unk64[3] = bytes[3];
    own->unk7DData[0] = bytes[0];
    own->unk7DData[1] = bytes[1];
    own->unk7DData[2] = bytes[2];
    own->unk7DData[3] = bytes[3];
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &m_aidInfos[aid];
    }
    if (parent != NULL) {
        parent->unk7DData[0] = bytes[0];
        parent->unk7DData[1] = bytes[1];
        parent->unk7DData[2] = bytes[2];
        parent->unk7DData[3] = bytes[3];
    }
    if (send) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        reinterpret_cast<u8*>(&m_aidInfos[aid])[0x56] |= 1;
        fn_800D0AE0(this);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

bool muWifiInterfaceTask::getSelCharGameRule(void* rule, bool force) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    bool changed = memcmp(unkFFCData, info->unk7DData, 4) != 0;
    if (force || changed) {
        for (int i = 0; i < 4; i++) { unkFFCData[i] = info->unk7DData[i]; }
        u8* output = (u8*)rule;
        for (int i = 0; i < 4; i++) { output[i] = info->unk7DData[i]; }
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        muWifiAIDInfo* own = &m_aidInfos[aid];
        for (int i = 0; i < 4; i++) { own->unk64[i] = info->unk7DData[i]; }
        for (int i = 0; i < 4; i++) { own->unk7DData[i] = own->unk64[i]; }
        return true;
    }
    return false;
}

extern "C" void fn_800D846C(muWifiInterfaceTask* self, int kind) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<MeleeKindBits*>(&self->m_aidInfos[aid].unk64[0])->kind = kind;
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[aid];
    }
    if (parent != NULL) {
        reinterpret_cast<MeleeKindBits*>(&parent->unk7DData[0])->kind = kind;
    }
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[aid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

int muWifiInterfaceTask::getSelCharMeleeKind() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->unk7D_b2;
}

// Takes the finished character selection over: the rule packet (current and cached copy) is built from the select
// screen rule and players, and the own AID info learns the players' teams.
void muWifiInterfaceTask::noticeEndOfCharSelect() {
    fn_800D78C0(this);
    Unk1000Rule* initial;
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    initial = &unk1000[1];
    memset(initial, 0, sizeof(Unk1000Rule));
    initial->unk1 = 0;
    initial->unk2 = 2;
    initial->unk3 = 2;
    initial->unk4 = 0;
    initial->unk5 = 10;
    initial->unk6 = 1;
    initial->unk7 = 0;
    initial->unk9 = 0;
    initial->unk8 = 0;
    initial->unkC = 0;
    initial->unkA = 0;
    unk1000[0] = unk1000[1];
    Unk1000Rule* current = &unk1000[1];
    current->unk1 = setRule->m_ruleByte;
    current->unk2 = setRule->m_timeMinutes;
    current->unk3 = setRule->m_stockCount;
    current->unk4 = setRule->m_handicap;
    current->unk5 = setRule->m_damageRatio;
    current->unk6 = setRule->m_stockTimeMinutes;
    current->unk7 = setRule->m_isTeamAttack;
    current->unk8 = setRule->m_showScoreDisplay;
    current->unk9 = setRule->m_showDamageGauge;
    current->unk0 = selChar->unk33;
    current->unkA = selChar->_0[1];
    current->unkB = selChar->_0[2];
    unk1000[0] = unk1000[1];
    muWifiAIDInfo* own = fn_800D467C_inl0(this);
    own->unk3 = current->unk1;
    current->unkC = 0;
    int numComputers = 0;
    for (int i = 0; i < 4; i++) {
        gmPlayerInitData* player = &selChar->m_playersInitData[i];
        if (player->m_state == 1) {
            current->unkC++;
            ((UnkRulePacket*)current)->computers[numComputers].unk0 = player->m_cpuRank;
            ((UnkRulePacket*)current)->computers[numComputers].unk1 = player->m_characterKind;
            ((UnkRulePacket*)current)->computers[numComputers].unk2 = player->m_colorFileNo;
            ((UnkRulePacket*)current)->computers[numComputers].unk3 = player->m_teamNo;
            ((UnkRulePacket*)current)->computers[numComputers].unk4 = player->m_handicap;
            numComputers++;
        }
        m_playerAreas[i].unk2[0] = player->m_controllerNo;
        netReport("ContNum player %d = %d\n", i, (u8)player->m_controllerNo);
    }
    own->unk50 = gmGetRecFigureRareBit();
    own->unk51 = gmGetRecSealRareBit();
    for (int i = 0; i < 4; i++) {
        u8 areaAid = m_playerAreas[i].m_aid;
        u8 areaPlayer = m_playerAreas[i].m_localPlayer;
        if (!m_playerAreas[i].unk5_b7) {
            gmPlayerInitData* player = &selChar->m_playersInitData[i];
            u8 aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            if (areaAid == aid) {
                muWifiAIDInfo::UnkPlayerSlot* slot = &own->unk38Slots[areaPlayer];
                slot->unk3 = player->m_colorFileNo;
                slot->m_teamColor = player->m_teamNo;
                slot->unk6 = player->m_handicap;
            }
        }
    }
}

// HYPOTHESIS: the own node stores two item masks at offset 0x18 and a signed appearance at offset 2.
extern "C" void fn_800D88E0(muWifiInterfaceTask* self, const UnkItemSwitch* items, s8 appearance) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &self->m_aidInfos[aid];
    *(CopyWords2*)&info->unk18 = *(const CopyWords2*)&items->item;
    info->unk20Pokemon = items->pokemon;
    info->unk24Assist = items->assist;
    info->unk0[2] = appearance;
    netReport("Local ItemSwitch item:%.8llX pokemon:%.8llX assit:%.8llX\n", items->item, items->pokemon, items->assist);
    netReport("Local ItemAppear = %d\n", info->unk0[2]);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<FlagByte*>(reinterpret_cast<u8*>(&self->m_aidInfos[aid]) + 0x56)->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

u64* muWifiInterfaceTask::takeItemSwitch(s8* appearance) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        info = &m_aidInfos[aid];
    }
    u64* items = info->unk120;
    s8 frequency = info->unk10F;
    netReport("Global ItemSwitch item:%.8llX pokemon:%.8llX assit:%.8llX\n", items[0], items[1]);
    netReport("Global ItemAppear = %d\n", frequency);
    *appearance = frequency;
    return items;
}

// shuffleItemswitch
void muWifiInterfaceTask::fn_800D8AAC() {
    u64* itemCursor;
    s8* appearanceCursor;
    s32 count = 0;
    u8 permitWatching = true;
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    u64 items[4];
    s8 appearances[4];
    itemCursor = items;
    appearanceCursor = appearances;
    own->unk128Pokemon = 0xFFFFFFFF;
    own->unk12CAssist = 0xFFFFFFFF;
    for (u32 aid = 0; aid < 4; aid++) {
        items[(u8)aid] = 0;
        appearances[(u8)aid] = 0;
        if (muWifiIsAIDLive(this, (u8)aid)) {
            muWifiAIDInfo* info = &m_aidInfos[(u8)aid];
            permitWatching &= info->unk56_b7;
            *itemCursor++ = info->unk18;
            *appearanceCursor++ = info->unk0[2];
            own->unk128Pokemon &= info->unk20Pokemon;
            own->unk12CAssist &= info->unk24Assist;
            count++;
        }
    }
    union {
        u8 value;
        bool flag;
    } permit;
    permit.value = permitWatching;
    nteGlobal::setPermitWatchingGlobal(permit.flag);
    s32 index;
    s8 appearance = appearances[(s32)(count * lbl_805A0420.randf())];
    u64 itemSwitch = 0;
    for (int bit = 0; bit < 64; bit++) {
        index = count * lbl_805A0420.randf();
        itemSwitch |= ((u64)1 << bit) & items[index];
    }
    own->unk10F = appearance;
    own->unk120[0] = itemSwitch;
    muWifiSendAIDInfo(this, false, 0xFE);
}

// isReceivedRuleMasterRule
bool muWifiInterfaceTask::fn_800D8D60() {
    if (!NtBase::isParent()) {
        return true;
    }
    if (!((((u8*)lbl_80457158)[unk6CData * 8] >> 5) & 1)) {
        return true;
    }
    if (getGameMasterAID(this) == 0xFF) {
        netReport("isReceivedRuleMasterRule: ルール設定者が不明です\n");
        return true;
    }
    if (isMyGameMaster(this)) {
        netReport("isReceivedRuleMasterRule: 親がルール設定者自身でした\n");
        return true;
    }
    return (unkFC9 >> 6) & 1;
}

bool muWifiInterfaceTask::getPlayerLive(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return true;
    }
    return m_playerLive[index] != 0xFF;
}

void muWifiInterfaceTask::initPlayerLive() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    for (int i = 0; i < 4; i++) {
        m_playerLive[i] = info->m_assignedPlayers[i].m_aid;
    }
}

void muWifiInterfaceTask::clearPlayerLive(u8 aid, u16 time) {
    for (int i = 0; i < 4; i++) {
        if (aid == m_playerLive[i]) {
            m_playerLive[i] = 0xFF;
            m_playerLiveTime[i] = time;
        }
    }
}

extern "C" u64 fn_800D9190(muWifiInterfaceTask* self) {
    u64 mask2 = ~0ULL;
    u64 mask1 = ~0ULL;
    netReport("Compose usableCharBit:\n");
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live) {
            muWifiAIDInfo* info = &self->m_aidInfos[aid];
            u64 a = *reinterpret_cast<u64*>(&info->unkC[0x1C]);
            netReport("AID%d %.16llX\n", aid, a);
            mask1 &= a;
            mask2 &= info->unk30;
        }
    }
    netReport("Composed %.16llX\n", mask1);
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(&self->m_aidInfos[myAid]) + 0x118) = mask2;
    return mask1;
}

int muWifiInterfaceTask::selectRandomNetCharKind(u64 accepted) {
    int count = 0;
    for (int kind = 0; kind < 35; kind++) {
        if (accepted & (1ULL << kind)) { count++; }
    }
    if (count == 0) {
        netReport("■使用可能なキャラクタがひとつもありません。\n");
        count = 1;
    }
    int selected = (int)(count * lbl_805A0420.randf());
    for (int kind = 0; kind < 35; kind++) {
        if (accepted & (1ULL << kind)) {
            if (--selected < 0) { return kind; }
        }
    }
    return 0;
}

u8 muWifiInterfaceTask::getFreeCharColor(int character, int count) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport("getFreeCharColor: 親がいません\n");
        return 0;
    }
    __typeof__(info->unkE4[0])* players = info->unkE4;
    int selection;
    for (u32 color = 0; (int)(u8)color <
         ((selection = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(character)) == 0x28 ?
          1 : getNumCharColor__6muMenuFiii(selection)); color++) {
        int player;
        for (player = 0; player < count; player++) {
            if (character == players[player].unk3 && (u8)color == players[player].unk4) {
                break;
            }
        }
        if (player == count) {
            return color;
        }
    }
    netReport("getFreeCharColor: カラーが見つかりませんでした cKind%d\n", character);
    return 0;
}

// HYPOTHESIS: muWifiInterfaceTask::noticeUpdatePlayerRankingList (map name; kept fn_, scMelee::process calls it by the symbol).
// Picks the rule master (the human player with the best ranking value), tells everyone when this node is the parent and
// counts a finished game in the friend save data.
extern "C" void fn_800D9558(muWifiInterfaceTask* self) {
    u8 bestRank = 0;
    u8 masterAid = muWifiGetMyAIDClamped();
    for (int i = 0; i < 4; i++) {
        if (getAssignedPlayerKindAt(self, i) == 0) {
            u8 rank = self->unkFDF[i];
            if (bestRank < rank) {
                bestRank = rank;
                u8* slot = findAssignedPlayerSlot(self, i);
                if (slot == NULL) {
                    masterAid = 0xFF;
                } else {
                    masterAid = slot[1];
                }
            }
        }
    }
    self->unkFDE = masterAid;
    if (NtBase::isParent()) {
        muWifiAIDInfo* own = fn_800D467C_inl0(self);
        u8 newMaster;
        if (lbl_80457158[self->unk6CData].unk0_b5) {
            newMaster = self->unkFDE;
            if (newMaster >= 4) {
                newMaster = muWifiGetMyAIDClamped();
            }
        } else {
            newMaster = muWifiGetMyAIDClamped();
        }
        netReport(lbl_80458A10, own->unk79Data, newMaster);
        own->unk79Data = newMaster;
        muWifiSendAIDInfo(self, false, 0xFE);
    }
    if (self->unk6CData == 5 || self->unk6CData == 7) {
        UnkFriendInfo* played = ntFriendInfo::getInstance()->unk0;
        UnkFriendInfo* won = ntFriendInfo::getInstance()->unk0;
        for (int i = 0; i < 4; i++) {
            if (getAssignedPlayerKindAt(self, i) == 0) {
                u8* slot = findAssignedPlayerSlot(self, i);
                u8 slotAid;
                if (slot == NULL) {
                    slotAid = 0xFF;
                } else {
                    slotAid = slot[1];
                }
                if (slotAid == muWifiGetMyAIDClamped()) {
                    if (played->unk8 < 0xFFFFFFFF) {
                        played->unk8++;
                        if (self->unkFDF[i] == 0 && won->unkC < 0xFFFFFFFF) {
                            won->unkC++;
                        }
                    }
                    ntFriendInfo::getInstance()->setDirtyFlag(true);
                    break;
                }
            }
        }
    }
}

u64 muWifiInterfaceTask::getComposedCharaAcceptFlag() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport("getComposedCharaAcceptFlag: 親がいません\n");
        return fn_80052250();
    }
    return info->unk30;
}

// HYPOTHESIS: isPermitUploadWatching takes no arguments
extern "C" bool fn_800D99D8() {
    if (!NtBase::isParent()) {
        return false;
    }
    if (!nteGlobal::isWatchingEnableTime()) {
        netReport("isPermitUploadWatching:サービス期間外\n");
        return false;
    }
    if (!nteGlobal::isPermitWatchingGlobal()) {
        netReport("isPermitUploadWatching:アップロード禁止しているノードがいます\n");
        return false;
    }
    netReport("isPermitUploadWatching:アップロード許可されています\n");
    return true;
}

u8 muWifiInterfaceTask::getGlobalLiveAIDBitmap() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    u8 bitmap = 0;
    for (u32 index = 0; index < 4; index++) {
        if ((int)getSafeParentAIDInfo()->unk68[(u8)index] == 1) {
            bitmap |= 1 << (u8)index;
        }
    }
    return bitmap;
}

u8 muWifiInterfaceTask::getGlobalConnectAIDBitmap() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    u8 bitmap = 0;
    for (u32 index = 0; index < 4; index++) {
        if (getSafeParentAIDInfo()->unk68[(u8)index] != 0) {
            bitmap |= 1 << (u8)index;
        }
    }
    return bitmap;
}

muWifiAIDInfo* muWifiInterfaceTask::getSafeParentAIDInfo() {
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        return &m_aidInfos[aid];
    }
    muWifiAIDInfo* info = &m_aidInfos[parentAID];
    if (!info->unk78_b7) {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        return &m_aidInfos[aid];
    }
    return info;
}

bool muWifiInterfaceTask::getWifiPlayerInfo(int index, int* character, u8* color, bool* connected) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    __typeof__(info->unkE4[0])* player = &info->unkE4[index];
    *character = player->unk3;
    *color = player->unk4;
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    int kind = player->unk0;
    bool own = player->unk1Data == aid;
    if (kind != 0) { own = false; }
    *connected = kind != 3;
    if (*character == 0x3E) { *connected = false; }
    if (!NtBase::isNetCondOnline()) { *connected = false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { *connected = false; }
    if (Network::getParentAID() == 0xFF) { *connected = false; }
    muWifiAIDInfo* parentInfo;
    int count;
    aid = Network::getParentAID();
    if (aid == 0xFF) { parentInfo = NULL; }
    else { parentInfo = &m_aidInfos[aid]; }
    if (parentInfo == NULL) { count = 1; }
    else {
        count = 0;
        for (int node = 0; node < 4; node++) {
            if ((int)parentInfo->unk68[node] == 1) { count++; }
        }
    }
    if (count < 2) { *connected = false; }
    return own;
}

bool muWifiInterfaceTask::isWifiPreloadCharacter() {
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    if (ownAid == 4) { return false; }
    if (Network::getParentAID() == 0xFF) { return false; }
    bool ready = true;
    for (u8 aid = 0; aid < 4; aid++) {
        muWifiAIDInfo* info = &m_aidInfos[aid];
        bool live;
        if (aid >= 4) { live = false; }
        else { live = getSafeParentAIDInfo()->unk68[aid] == 1; }
        if (live && !info->unk57_b7) {
            ready = false;
            break;
        }
    }
    return ready;
}

// HYPOTHESIS: updatePreloadCharacterStatus stores its argument in a global status byte; stays under its fn_ name.
extern "C" void fn_800DA0B4(u8 status) {
    lbl_805A02A8 = status;
}

bool muWifiInterfaceTask::needKeepAlive() {
    if (ipSwitch::getInstance()->m_source == 1) {
        return false;
    }
    if (g_GameGlobal->m_selCharData->unk6 != 0) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &m_aidInfos[aid];
        }
        if (info == NULL) {
            return false;
        }
        if (info->unk55 == 4) {
            return false;
        }
    }
    return true;
}
