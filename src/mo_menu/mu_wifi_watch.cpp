#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <it/it_manager.h>
#include <math.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <mu/menu.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/mu_prize_wnd.h>
#include <mu/mu_wifi_cnt_wnd.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_etc_watching.h>
#include <nt/nt_offline.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <sc/sc_memory_change.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <ty/ty_seal_listmng.h>
#include <types.h>

// The screen that shows a Wi-Fi battle somebody else plays (module sora_menu_watch). The class is only described by the
// members the functions touch.
/// Function names come from the sora_menu_watch map.
// HYPOTHESIS: a pair that the menus keep two of in every unit (an id that is 0xFF while it is not used, and a state); the
// pairs are made when the unit starts.
struct muWatchPair {
    int m_id;
    int m_state;

    muWatchPair(int id, int state) : m_id(id), m_state(state) { }
};

static muWatchPair s_pair0(0xFF, 0);
static muWatchPair s_pair1(0xFF, 1);

// HYPOTHESIS: the data of one player of the match that is watched (the sort functions read the team and the area).
struct muWifiWatchPlayerInfo {
    u8 unk0;
    int unk4;       // 0x04 HYPOTHESIS: the character (MuSelchkind)
    u8 unk8;        // 0x08 HYPOTHESIS: the color of the character
    int m_team;     // 0x0C
    u8 m_area;      // 0x10
};

class muWifiWatchTask : public gfTask {
public:
    // One of the textures of the characters (the ctor clears the first members, the dtor frees the file handle).
    struct CharTex {
        u8 unk0 : 1; // HYPOTHESIS: the file was requested
        nw4r::g3d::ResFile unk4;
        gfFileIOHandle m_file; // 0x8

        CharTex();
        ~CharTex();

        // 0: not requested, 1: loading, 2: ready
        int unkInline0() const {
            if (unk4.ptr() != NULL) {
                return 2;
            }
            if (!unk0) {
                return 0;
            }
            bool ready = m_file.isReady();
            int state = 1;
            if (ready) {
                state = 2;
            }
            return state;
        }
        nw4r::g3d::ResFile* unkInline1() {
            if (unk4.ptr() == NULL) {
                unk4 = nw4r::g3d::ResFile(m_file.getBuffer());
                nw4r::g3d::ResFile::Init(&unk4);
                m_file.release();
            }
            return &unk4;
        }
    };

    struct CopyCA {
        u16 unk0[100];
        u16 unkC8;
    };

    // The data that initStepNextBattle copies over the state of the current battle.
    struct BattleData {
        int m_unk0;
        union {
            int m_data[0x33];
            int unk4;
            CopyCA unk4_list;
        };
    };

    // The match that is watched.
    struct Copy5C {
        int unk0;
        int unk4;
        u8 unk8;
        struct {
            muWifiWatchPlayerInfo unkC[4];
        };
    };

    // The stickers that are shown (scNetWatchBet fills them).
    // The arguments that scNetWatchBet::createTask makes.
    struct Args {
        int unk0;
        nw4r::g3d::ResFile* unk4;
        nw4r::g3d::ResFile* unk8;
        nw4r::g3d::ResFile* unkC;
        void* unk10;
        void* unk14;
        void* unk18;
        nw4r::g3d::ScnMdlExpand* unk1C;
        int unk20;
        BattleData unk24;
        Copy5C unkF4;
        BattleData unk150;
        u8 unk220;
        u8 unk221;
        int unk224;
        int unk228;
        nw4r::g3d::ResFile* unk22C;
        void* unk230;
        CopyCA unk234;
        nw4r::g3d::ResFile* unk300;
        u8* unk304;
        u32 unk308;
        u8 unk30C;
    };

    // One coin that falls.
    struct WatchNode {
        int unk0;
        float unk4;
        float unk8;
        float unkC;
        float unk10;
        float unk14;
        WatchNode* unk18;
        WatchNode* unk1C;
    };

    // HYPOTHESIS: the models of the screen: name, range of objects and draw priority.
    struct Entry {
        const char* unk0;
        u16 unk4;
        u16 unk6;
        u8 unk8;
    };

    nw4r::g3d::ResFile* unk40;
    int unk44;
    int m_nextStep;                     // 0x48 HYPOTHESIS: the step the main step jumps to
    MuObject* m_obj4C[81];              // 0x4C
    nw4r::g3d::ScnMdlExpand* m_group190[4]; // 0x190
    nw4r::g3d::ScnMdlExpand* m_group1A0; // 0x1A0
    muMenuController unk1A4;
    MuMsg* unk24C;
    void* unk250;
    CharTex unk254[40];
    Copy5C unk434;
    Copy5C unk490;
    int m_unk4EC;                       // 0x4EC
    int m_unk4F0;                       // 0x4F0
    int unk4F4;
    int unk4F8;
    int unk4FC;
    bool unk500;
    int m_stepResult;                   // 0x504 HYPOTHESIS: what the main steps return while they wait
    u8 unk508[4];
    int unk50C;
    int unk510;
    int unk514;
    int m_unk518;                       // 0x518
    u8 unk51C;
    int unk520;
    nw4r::g3d::ResFile* unk524;
    muWifiCntWndTask* unk528;
    int unk52C;
    nw4r::g3d::ResFile* unk530;
    muPrizeWndTask* m_prizeTask;        // 0x534
    void* unk538;
    nw4r::g3d::ResFile* unk53C;
    muNoticeWndTask* m_subTask;          // 0x540
    void* unk544;
    BattleData m_battle;                // 0x548
    BattleData m_nextBattle;            // 0x618
    CopyCA unk6E8;
    u16 unk7B2[200];
    int unk944;
    int unk948;
    int unk94C;
    float unk950;
    float unk954;
    u8 unk958[31];
    tySealListDataManager* unk978;
    WatchNode unk97C[30];
    WatchNode* unkD3C;
    WatchNode* unkD40;
    int unkD44;
    int unkD48;
    int unkD4C;
    float unkD50;
    int m_unkD54;                       // 0xD54
    u8 m_unkD58;                        // 0xD58
    u8 m_downloaded;                    // 0xD59
    nteWatching* m_watching;            // 0xD5C
    int unkD60;
    u8 unkD64;
    s32 unkD68;
    s32 unkD6C;
    s32 unkD70;
    u8 unkD74;

    static muWifiWatchTask* create(void* param);
    muWifiWatchTask();
    virtual ~muWifiWatchTask();
    virtual void processDefault();
    void initProc(void* param);
    void fn_15_B1C(Args* param);
    void fn_15_CA0(const Entry* entries, int count, nw4r::g3d::ResFile* resFile, int priority);
    void initMsg(void* data);
    void dropCoinMain();
    void dropCoinStartOne(WatchNode* node);
    bool dropCoinMainOne(WatchNode* node);
    void fn_15_1424(int num);
    void sealScrollMain();
    void downloadMain();
    void preLoadFightersByReplayDataProperty(Copy5C* match);
    void updateNextReplayDataProperty();
    static int playerTeamSortCompare(const muWifiWatchPlayerInfo* a, const muWifiWatchPlayerInfo* b);
    static int playerInfoAreaSortCompare(const muWifiWatchPlayerInfo* a, const muWifiWatchPlayerInfo* b);
    void dispAllPlayerPanel(bool visible);
    void dispNumBetCoin(int num);
    void dispNumPayOutCoin(int num);

    // The steps, in the order of the step table.
    static void initStepAppear(muWifiWatchTask* task);
    static int mainStepAppear(muWifiWatchTask* task);
    static void initStepDownloadWait(muWifiWatchTask* task);
    static int mainStepDownloadWait(muWifiWatchTask* task);
    static void initStepBet(muWifiWatchTask* task);
    static int mainStepBet(muWifiWatchTask* task);
    static void fn_15_3C38(muWifiWatchTask* task);
    static int mainStepGetBonus(muWifiWatchTask* task);
    static void fn_4078(muWifiWatchTask* task);
    static int initStepPrizeWindow(muWifiWatchTask* task);
    static void fn_15_417C(muWifiWatchTask* task);
    static int mainStepPrizeWindow(muWifiWatchTask* task);
    static void initStepMultiplyBetCoin(muWifiWatchTask* task);
    static int mainStepMultiplyBetCoin(muWifiWatchTask* task);
    static void initStepCoinInc(muWifiWatchTask* task);
    static int mainStepCoinInc(muWifiWatchTask* task);
    static void initStepNextBattle(muWifiWatchTask* task);
    static int mainStepNextBattle(muWifiWatchTask* task);
    static void initStepNetError(muWifiWatchTask* task);
    static int mainStepNetError(muWifiWatchTask* task);
    static void initStepDownloadCancel(muWifiWatchTask* task);
    static int mainStepDownloadCancel(muWifiWatchTask* task);
    static void initStepPost(muWifiWatchTask* task);
    static int mainStepPost(muWifiWatchTask* task);
};
static_assert(offsetof(muWifiWatchTask, unk254) == 0x254, "unk254");
static_assert(offsetof(muWifiWatchTask, m_unk4EC) == 0x4EC, "m_unk4EC");
static_assert(offsetof(muWifiWatchTask, m_battle) == 0x548, "m_battle");
static_assert(offsetof(muWifiWatchTask, unk978) == 0x978, "unk978");
static_assert(sizeof(muWifiWatchTask) == 0xD78, "Class is the wrong size!");

// The tables of the unit, under the names of their data labels.
struct muWatchStep {
    void (*unk0)(muWifiWatchTask* task);
    int (*unk4)(muWifiWatchTask* task);
};
struct muWatchGroup {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
};
extern const muWifiWatchTask::Entry lbl_15_rodata_8[14];
extern const muWatchGroup lbl_15_rodata_B0[4];
extern const muWatchStep lbl_15_rodata_138[13];

// muMenu::exchange... functions (the arguments after the first one are not set by the caller)
extern "C" int exchangeSrStageKindToMuStageKind__6muMenuFiii(int stageKind);
extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFi(int kind);
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);
extern "C" int getNumCharColor__6muMenuFiii(int kind);
extern "C" float getStageFrameNo__6muMenuFiii(int stageKind);
extern "C" int exchangeMuStageKindToMsgID__6muMenuFiii(int stageKind);
extern "C" int fn_800AF6F0(int stock);
extern "C" muWifiCntWndTask* fn_800DA15C(int kind, nw4r::g3d::ResFile* resFile, nw4r::g3d::ScnMdlExpand* expand, const char* node,
                                        int priority, int heap, int heap2);
extern "C" muPrizeWndTask* fn_800C001C(nw4r::g3d::ResFile* resFile, void* msgData, nw4r::g3d::ScnMdlExpand* group, int priority,
                                       void* figMng, int unk);
extern "C" void fn_800C1B20(muPrizeWndTask* task, muPrizeWndEntry* entry);
extern "C" void fn_800C07D0(muPrizeWndTask* task);
extern "C" int fn_800CBCB0(void* task, int* detail);
extern "C" void OSReport(const char* format, ...);
extern "C" void qsort(void* base, u32 num, u32 size, int (*compare)(const muWifiWatchPlayerInfo*, const muWifiWatchPlayerInfo*));
extern sndBgmRateSystem* lbl_805A01D8;

muWifiWatchTask* muWifiWatchTask::create(void* param) {
    muWifiWatchTask* task = new (Heaps::MenuInstance) muWifiWatchTask();
    task->initProc(param);
    return task;
}

muWifiWatchTask::muWifiWatchTask()
    : gfTask("WifiWatch", Category_Menu, 0xF, 8, true), unk44(0), m_nextStep(0), m_group1A0(NULL), unk24C(NULL), unk250(NULL),
      m_unk4EC(0), m_unk4F0(0), unk4F4(0), unk4F8(0), unk4FC(0), unk500(false), m_stepResult(0), unk50C(0), unk510(0), unk514(0),
      m_unk518(0), unk520(0), unk524(NULL), unk528(NULL), unk52C(0), unk530(NULL), m_prizeTask(NULL), unk538(NULL), unk53C(NULL),
      m_subTask(NULL), unk544(NULL), unk944(0), unk948(0), unk94C(0), unk950(0.0f), unk954(0.0f), unk978(NULL), unkD3C(NULL),
      unkD40(NULL), unkD44(0), unkD4C(0), unkD50(0.0f), m_unkD54(0), m_unkD58(0), m_downloaded(0), m_watching(NULL), unkD60(0),
      unkD64(0), unkD74(0) {
    unk2C_b1 = false;
    for (int i = 0; i < 81; i++) {
        m_obj4C[i] = NULL;
    }
    for (int i = 0; i < 4; i++) {
        m_group190[i] = NULL;
    }
    memset(&unk434, 0, sizeof(unk434));
    memset(&unk490, 0, sizeof(unk490));
    for (int i = 0; i < 40; i++) {
        unk254[i].unk0 = 0;
        unk254[i].unk4 = nw4r::g3d::ResFile();
    }
    for (int i = 0; i < 4; i++) {
        unk508[i] = 0;
    }
    memset(unk7B2, 0, sizeof(unk7B2));
    for (int i = 0; i < 31; i++) {
        unk958[i] = 0xFF;
    }
    memset(unk97C, 0, sizeof(unk97C));
    memset(&m_battle, 0, sizeof(m_battle));
    memset(&m_nextBattle, 0, sizeof(m_nextBattle));
    memset(&unk6E8, 0, sizeof(unk6E8));
    unkD68 = -1;
    unkD6C = -1;
    unkD70 = -1;
}

muWifiWatchTask::CharTex::CharTex() { }

muWifiWatchTask::CharTex::~CharTex() { }

muWifiWatchTask::~muWifiWatchTask() {
    int i;
    if (unk528 != NULL) {
        unk528->exit();
    }
    if (m_prizeTask != NULL) {
        m_prizeTask->exit();
    }
    if (m_subTask != NULL) {
        m_subTask->exit();
    }
    for (i = 0; i < 4; i++) {
        if (m_group190[i] != NULL) {
            m_group190[i]->Destroy();
        }
    }
    for (i = 0; i < 81; i++) {
        if (m_obj4C[i] != NULL) {
            delete m_obj4C[i];
        }
    }
    for (i = 0; i < 40; i++) {
        unk254[i].m_file.cancelRequest();
        if (unk254[i].unk4.ptr() != NULL) {
            gfHeapManager::free(unk254[i].unk4.ptr());
        }
    }
    if (unk978 != NULL) {
        delete unk978;
    }
    if (unk24C != NULL) {
        delete unk24C;
    }
    if (m_watching != NULL) {
        delete m_watching;
    }
    if (unkD68 != -1U) {
        g_sndSystem->stopSE(unkD68, 0);
        unkD68 = -1;
    }
    if (unkD6C != -1U) {
        g_sndSystem->stopSE(unkD6C, 0);
        unkD6C = -1;
    }
    if (unkD70 != -1U) {
        g_sndSystem->stopSE(unkD70, 0);
        unkD70 = -1;
    }
}

static void unkInline12(muWifiWatchTask* task, int step) {
    task->m_stepResult = step;
    const muWatchStep* table = lbl_15_rodata_138;
    if (table[step].unk0 != NULL) {
        table[step].unk0(task);
    }
}

static inline void initNodes(muWifiWatchTask::WatchNode* nodes) {
    muWifiWatchTask::WatchNode* prev = NULL;
    for (int i = 0; i < 30; i++) {
        nodes[i].unk0 = i + 17;
        nodes[i].unk1C = prev;
        if (i < 29) {
            nodes[i].unk18 = &nodes[i + 1];
        } else {
            nodes[i].unk18 = NULL;
        }
        prev = &nodes[i];
    }
}

// HYPOTHESIS: the names of the constants of this file that stay at the end of .rodata (0x214-0x27C).
void muWifiWatchTask::initProc(void* data) {
    const int modelCount = 14;
    const int groupCount = 4;
    Args* param = static_cast<Args*>(data);
    unk40 = param->unk300;
    unk44 = param->unk0;
    m_downloaded = param->unk30C;
    if (param->unk0 == 1) {
        fn_15_B1C(param);
    }
    m_battle = param->unk24;
    if (param->unk0 == 1) {
        m_nextBattle = param->unk150;
    }
    unk250 = param->unk18;
    m_group1A0 = param->unk1C;
    unk524 = param->unk8;
    unk53C = param->unkC;
    unk544 = param->unk14;
    unk530 = param->unk22C;
    unk538 = param->unk230;
    unk50C = param->unk20 / 10;
    unk510 = param->unk20 % 10;
    fn_800B96E8(&unk1A4, 0xF0);
    fn_15_CA0(lbl_15_rodata_8, modelCount, param->unk4, 0);

    {
        int i;
        int j;
        int count;
        const muWatchGroup* group;
        MEMAllocator* allocator;
        int num;
        group = lbl_15_rodata_B0;
        allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        for (i = 0; i < groupCount; i++, group++) {
            count = group->unk2 - group->unk0;
            if (count <= 0) {
                count = 1;
            }
            u16 first = group->unk4;
            for (j = 0; j < count; j++) {
                num = first;
                num += j;
                m_group190[group->unk0 + j] =
                    nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, group->unk6, m_obj4C[num]->m_sceneModel);
            }
        }
    }
    Vec3f pos;
    m_obj4C[48]->getPos(&pos, "pos00");
    unk950 = pos.m_x;
    initMsg(param->unk10);

    initNodes(unk97C);
    unkD3C = unk97C;
    unkD40 = NULL;
    if (!m_downloaded) {
        m_watching = new (Heaps::MenuResource) nteWatching(Heaps::MenuResource);
    }
    if (param->unk0 == 0) {
        g_sndSystem->playSEwithFixEffect(static_cast<SndID>(0x1FFD), 1.0f, 1.0f);
        m_unk4EC = 2;
        if (m_downloaded) {
            unk4FC = 180;
        } else {
            m_watching->download();
        }
    } else {
        m_unk4EC = 1;
        unk4F8 = randi(600);
    }
    nw4r::g3d::ScnMdlExpand* root = m_group190[0];
    m_group1A0->Insert(m_group1A0->Size(), root);
    root->PushBack(m_group190[1], "pos00");
    m_group1A0->Insert(m_group1A0->Size(), m_group190[3]);
    m_obj4C[10]->changeAnimN(1, 0x10, true, false);
    fn_15_1424(unk50C);
    if (unk44 == 0) {
        unkInline12(this, 0);
    } else {
        unkInline12(this, 3);
    }
}

const muWifiWatchTask::Entry lbl_15_rodata_8[14] = {
    { "MenWifiWatch0000_TopN", 0, 0, 1 },
    { "MenWifiWatch0012_TopN", 1, 5, 2 },
    { "MenWifiWatch0010_TopN", 5, 5, 3 },
    { "MenWifiWatch0011_TopN", 6, 10, 3 },
    { "MenWifiWatch0020_TopN", 10, 10, 5 },
    { "MenWifiWatch0021_TopN", 11, 11, 6 },
    { "MenWifiWatch0022_TopN", 12, 12, 7 },
    { "MenWifiWatch0012_TopN", 13, 16, 7 },
    { "MenWifiWatch0030_TopN", 16, 16, 14 },
    { "MenWifiWatch0031_TopN", 17, 47, 4 },
    { "MenWifiWatch0032_TopN", 47, 47, 15 },
    { "MenWifiWatch0040_TopN", 48, 48, 8 },
    { "MenWifiWatch0041_TopN", 49, 80, 8 },
    { "MenWifiWatch0013_TopN", 80, 80, 3 },
};

const muWatchGroup lbl_15_rodata_B0[4] = {
    { 0, 0, 0, 7 },
    { 1, 1, 5, 8 },
    { 2, 2, 12, 3 },
    { 3, 3, 48, 31 },
};

void muWifiWatchTask::fn_15_B1C(Args* param) {
    unk434 = param->unkF4;
    if (unk434.unk0 == 0) {
        int i;
        for (i = 0; i < unk434.unk8; ++i) {
            if (param->unk221 == unk434.unkC[i].m_area) {
                break;
            }
        }
        unk514 = i + 1;
    } else {
        int i;
        for (i = 0; i < unk434.unk8; ++i) {
            if (param->unk224 == unk434.unkC[i].m_team) {
                break;
            }
        }
        unk514 = i / 2 + 5;
    }
    unk520 = param->unk228 / 10;
    unk6E8 = param->unk234;
    m_unkD58 = param->unk220;
    unk978 = new (Heaps::MenuInstance) tySealListDataManager(false);
    unk978->setData(param->unk304, param->unk308);
}

void muWifiWatchTask::fn_15_CA0(const Entry* entries, int count, nw4r::g3d::ResFile* resFile, int priority) {
    char name[64];
    int num;
    int i;
    int j;
    const Entry* entry = entries;
    MuObject* obj;
    for (i = 0; i < count; i++, entry++) {
        num = 1;
        if (entry->unk4 < entry->unk6) {
            num = entry->unk6 - entry->unk4;
        }
        for (j = 0; j < num; j++) {
            obj = MuObject::create(resFile, entry->unk0, entry->unk8 + priority, NULL, Heaps::MenuInstance);
            m_obj4C[entry->unk4 + j] = obj;
            strcpy(name, entry->unk0);
            strcat(name, "__0");
            obj->changeAnimN(name);
            if (obj->m_modelAnim != NULL) {
                obj->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

void muWifiWatchTask::initMsg(void* data) {
    MuObject* obj;
    u32 line;
    int i;
    unk24C = MuMsg::create(3, Heaps::MenuInstance, Heaps::MenuResource);
    MuMsg* msg = unk24C;
    msg->allocMsgBuf(0x100, 8);
    msg->setMsgData(data);
    obj = m_obj4C[0];
    msg->attachScnMdlSimple(0, obj->m_sceneModel, 0, 0.0625f);
    msg->attachScnMdlSimple(1, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(1, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(1, MuMsg::Align_Left);
    msg->attachScnMdlSimple(2, obj->m_sceneModel, 2, 0.0625f);
    for (i = 0; i < 4; i++) {
        line = i + 3;
        msg->attachScnMdlSimple(line, m_obj4C[6 + i]->m_sceneModel, 0, 0.0625f);
        msg->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        msg->setFontType(line, 1);
    }
    msg->attachScnMdlSimple(7, m_obj4C[12]->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(7, 0, 0, 0, 0xFF);
}

void muWifiWatchTask::dropCoinMain() {
    WatchNode* sel;
    WatchNode* node = unkD40;
    while (node != NULL) {
        WatchNode* next = node->unk18;
        if (!dropCoinMainOne(node)) {
            WatchNode* after = node->unk18;
            WatchNode* before = node->unk1C;
            if (before != NULL) {
                before->unk18 = after;
            } else {
                unkD40 = after;
            }
            if (after != NULL) {
                after->unk1C = before;
            }
            if (unkD3C != NULL) {
                unkD3C->unk1C = node;
            }
            node->unk1C = NULL;
            node->unk18 = unkD3C;
            unkD3C = node;
            m_group1A0->Remove(m_obj4C[node->unk0]->m_sceneModel);
        }
        node = next;
    }
    if (unkD44 > 0 && randi(1) == 0) {
        sel = unkD3C;
        if (sel != NULL) {
            WatchNode* after = sel->unk18;
            WatchNode* before = sel->unk1C;
            if (before != NULL) {
                before->unk18 = after;
            } else {
                unkD3C = after;
            }
            if (after != NULL) {
                after->unk1C = before;
            }
            if (unkD40 != NULL) {
                unkD40->unk1C = sel;
            }
            sel->unk1C = NULL;
            sel->unk18 = unkD40;
            unkD40 = sel;
            dropCoinStartOne(sel);
            m_group1A0->Insert(m_group1A0->Size(), m_obj4C[sel->unk0]->m_sceneModel);
            unkD44--;
        }
    }
}

void muWifiWatchTask::dropCoinStartOne(WatchNode* node) {
    const float startY = 33.0f;
    const float minX = -12.0f;
    const float maxX = 12.0f;
    const float minSpeed = -0.5f;
    const float maxSpeed = 0.5f;
    const float minRot = -0.34906584f;
    const float maxRot = 0.34906584f;
    MuObject* obj = m_obj4C[node->unk0];
    Vec3f pos;
    pos.m_x = minX + (maxX - minX) * randf();
    pos.m_y = startY;
    pos.m_z = 8.0f;
    obj->setTrans(&pos);
    node->unk8 = 0.0f;
    node->unk4 = minSpeed + (maxSpeed - minSpeed) * randf();
    Vec3f rot;
    rot.m_x = 2.0f * (3.1415927f * randf()) - 3.1415927f;
    rot.m_y = 2.0f * (3.1415927f * randf()) - 3.1415927f;
    rot.m_z = 2.0f * (3.1415927f * randf()) - 3.1415927f;
    obj->setObjRotate(&rot);
    node->unkC = minRot + (maxRot - minRot) * randf();
    node->unk10 = minRot + (maxRot - minRot) * randf();
    node->unk14 = minRot + (maxRot - minRot) * randf();
}

bool muWifiWatchTask::dropCoinMainOne(WatchNode* node) {
    const float gravity = 0.1f;
    const float bottom = -33.0f;
    const float soundBottom = -23.0f;
    MuObject* obj = m_obj4C[node->unk0];
    node->unk8 -= gravity;
    Vec3f pos;
    pos = obj->m_trans;
    pos.m_x += node->unk4;
    pos.m_y += node->unk8;
    obj->setTrans(&pos);
    Vec3f rot;
    rot = obj->unk48;
    rot.m_x += node->unkC;
    while (rot.m_x > 3.1415927f) rot.m_x -= 6.2831855f;
    while (rot.m_x < -3.1415927f) rot.m_x += 6.2831855f;
    rot.m_y += node->unk10;
    while (rot.m_y > 3.1415927f) rot.m_y -= 6.2831855f;
    while (rot.m_y < -3.1415927f) rot.m_y += 6.2831855f;
    rot.m_z += node->unk14;
    while (rot.m_z > 3.1415927f) rot.m_z -= 6.2831855f;
    while (rot.m_z < -3.1415927f) rot.m_z += 6.2831855f;
    obj->setObjRotate(&rot);
    if (unkD44 <= 0 && pos.m_y < soundBottom) {
        if (unkD6C != -1U) {
            g_sndSystem->stopSE(unkD6C, 0);
            unkD6C = -1;
        }
    }
    bool falling = !(pos.m_y < bottom);
    // MATCH-ONLY: the pool has the constants of a function that is not in the module any more at this place.
    (void)1.8f;
    (void)2.8f;
    (void)3.8f;
    (void)1.0;
    return falling;
}

void muWifiWatchTask::fn_15_1424(int num) {
    // MATCH-ONLY: the one-element arrays only give the locals the registers of the original.
    MuObject* obj[1];
    int digit;
    nw4r::g3d::ScnMdlExpand* group = m_group190[0];
    for (digit = 0; digit < 4; digit++) {
        group->Remove(m_obj4C[1 + digit]->m_sceneModel);
    }
    int value;
    value = num > 0 ? num : 0;
    value = value < 9999 ? value : 9999;
    for (digit = 0; digit < 4 && (value > 0 || digit == 0); digit++) {
        obj[0] = m_obj4C[1 + digit];
        char name[8];
        sprintf(name, "pos%02d", digit + 1);
        group->PushBack(obj[0]->m_sceneModel, name);
        obj[0]->setFrameTex(value % 10);
        value /= 10;
    }
}

// HYPOTHESIS: accessors of the match data and of the models; their names are not known.
static inline int getPlayerCount(muWifiWatchTask* task) {
    return task->unk434.unk8;
}

static inline int getPlayerKind(muWifiWatchTask* task, int i) {
    return task->unk434.unkC[i].unk4;
}

static inline u8 getPlayerColor(muWifiWatchTask* task, int i) {
    return task->unk434.unkC[i].unk8;
}

static inline MuObject* getPlayerPanel(muWifiWatchTask* task, int i) {
    return task->m_obj4C[6 + i];
}

static inline nw4r::g3d::ScnMdlExpand* getGroup(muWifiWatchTask* task, int no) {
    return task->m_group190[no];
}

static bool unkInline2(muWifiWatchTask* task, int index, int kind, u8 color) {
    muWifiWatchTask::CharTex* tex = &task->unk254[kind];
    if (tex->unkInline0() != 2) {
        return false;
    }
    nw4r::g3d::ResFile* file = tex->unkInline1();
    MuObject* obj = getPlayerPanel(task, index);
    obj->changeMaterialTex("Character_Bust_Mat", color, file);
    obj->changeMaterialTex("Character_Bust_Shadow_Mat", color, file);
    return true;
}

static void unkInline16(muWifiWatchTask* task) {
    u8 color;
    int i;
    int kind;
    for (i = 0; i < task->unk434.unk8; i++) {
        if (!task->unk508[i]) {
            kind = getPlayerKind(task, i);
            color = getPlayerColor(task, i);
            if (unkInline2(task, i, kind, color)) {
                task->unk508[i] = 1;
            }
        }
    }
}

void muWifiWatchTask::processDefault() {
    fn_800B9984(&unk1A4);
    downloadMain();
    if (unk52C > 0) {
        unk52C--;
    }
    int step = m_stepResult;
    if (lbl_15_rodata_138[step].unk4 != NULL) {
        int next = lbl_15_rodata_138[step].unk4(this);
        if (next != step) {
            m_stepResult = next;
            if (lbl_15_rodata_138[next].unk0 != NULL) {
                lbl_15_rodata_138[next].unk0(this);
            }
        }
    }
    if (unk500) {
        unkInline16(this);
    }
    MuObject* cursor = m_obj4C[10];
    if (unk51C) {
        if (0.0f == cursor->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            cursor->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
        }
    }
    if (cursor->m_modelAnim->m_anmObjChrRes->GetFrame() >= 8.0f) {
        if (!unk51C) {
            cursor->setFrameNode(0.0f);
            cursor->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        }
    }
    sealScrollMain();
    dropCoinMain();
}

static void unkInline11(MuObject* obj, const char* mat, const char* tex, nw4r::g3d::ResFile* file) {
    obj->changeMaterialTex(obj->m_resMdl.GetResMat(mat)->m_id, tex, file);
}

void muWifiWatchTask::sealScrollMain() {
    // MATCH-ONLY: the one-element arrays, the comma expression and the shared counter only give the registers of the original.
    MuObject* base[1];
    MuObject* hidden[1];
    int wrapped;
    int no;
    nw4r::g3d::ScnMdlExpand* group;
    MuObject* obj[1];
    const float interval = 6.0f;
    const float speed = 0.5f;
    const int maxTexName = 0x7F;
    base[0] = m_obj4C[48];
    group = (0, m_group190[3]);
    unk954 += speed;
    if (unk954 >= interval) {
        unk954 -= interval;
        wrapped = 1;
    } else {
        wrapped = 0;
    }
    char name[8];
    for (int i = 0; i < 31; i++) {
        sprintf(name, "pos%02d", i);
        Vec3f pos;
        base[0]->getPos(&pos, name);
        float left = unk950 - unk954;
        pos.m_x = left + interval * i;
        base[0]->setPos(&pos, name);
    }
    if (wrapped) {
        for (wrapped = 0; wrapped < 31; wrapped++) {
            if (unk958[wrapped] != 0xFF) {
                hidden[0] = m_obj4C[49 + wrapped];
                group->Remove(hidden[0]->m_sceneModel);
                if (unk958[wrapped] != 0) {
                    unk958[wrapped]--;
                    sprintf(name, "pos%02d", unk958[wrapped]);
                    group->PushBack(hidden[0]->m_sceneModel, name);
                } else {
                    unk958[wrapped] = 0xFF;
                }
            }
        }
        if (unk94C > 0) {
            u16 id;
            if (unk94C <= 0) {
                id = 0xFFFF;
            } else {
                id = unk7B2[unk948];
                if (++unk948 >= 200) {
                    unk948 = 0;
                }
                unk94C--;
            }
            for (no = 0; no < 31; no++) {
                if (unk958[no] == 0xFF) {
                    break;
                }
            }
            if (no < 31) {
                obj[0] = m_obj4C[49 + no];
                char texName[maxTexName + 1];
                // MATCH-ONLY: volatile, the original reads the name again for each use.
                const char* volatile* seal = static_cast<const char* volatile*>(unk978->getSealDataId(id));
                u32 length = strlen(seal[2]) - 6;
                strncpy(texName, seal[2], length);
                texName[length] = '\0';
                unkInline11(obj[0], "lambert156", texName, unk40);
                nw4r::g3d::ResTex tex = unk40->GetResTex(texName);
                Vec3f scale(0.1f * tex->m_width, 0.1f * tex->m_height, 1.0f);
                obj[0]->setObjScale(&scale);
                if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
                    unk958[no] = 15;
                } else {
                    unk958[no] = 13;
                }
                sprintf(name, "pos%02d", unk958[no]);
                group->PushBack(obj[0]->m_sceneModel, name);
            }
        }
    }
}

static char lbl_15_data_194[] = "/menu/common/char_bust_tex/MenSelchrFaceB%02d0.brres";

void muWifiWatchTask::downloadMain() {
    if (m_unk4EC == 6) {
        u8 ready;
        if (m_downloaded) ready = 1;
        else ready = m_watching->m_unk348;
        if (ready) m_unk4EC = 0;
    } else if (m_unk4EC == 1) {
        if (--unk4F8 <= 0) {
            m_unk4EC = 2;
            if (m_downloaded) unk4FC = 180;
            else m_watching->download();
        }
    } else if (m_unk4EC == 2) {
        int ready;
        if (m_downloaded) {
            if (--unk4FC <= 0) ready = 1;
            else goto not_ready;
        } else if (m_watching->m_unk348) ready = 1;
        else {
        not_ready:
            ready = 0;
        }
        if (ready) {
            int next;
            if (m_downloaded) next = 3;
            else {
                switch (m_watching->m_unk34C) {
                case 0: next = 3; break;
                case 2: next = 5; break;
                case 3: next = 4; break;
                default: next = 4; break;
                }
            }
            switch (next) {
            case 3:
                updateNextReplayDataProperty();
                int duration;
                if (m_downloaded) duration = 900;
                else duration = m_watching->m_unk384 * 60;
                unk52C = duration;
                preLoadFightersByReplayDataProperty(&unk490);
                break;
            case 5:
                break;
            case 4:
                m_unk4F0 = 0;
                unk4F4 = m_watching->m_unk38C;
                break;
            }
            m_unk4EC = next;
            return;
        }
        goto check5;
    } else {
    check5:
        if (m_unk4EC == 5) {
            if (ntFriendInfoSave::isNotSaving()) {
                OSReport("ntFriendInfoSave::isNotSaving() = TRUE\n");
                m_unk4F0 = fn_800CBCB0(g_muWifiInterfaceTask, &unk4F4);
                if (m_unk4F0) m_unk4EC = 4;
            } else OSReport("ntFriendInfoSave::isNotSaving() = FALSE\n");
        }
    }
}

inline int colorCount(int kind) {
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
    return m == 0x28 ? 1 : getNumCharColor__6muMenuFiii(m);
}

inline int colorFile(int kind, int col) {
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
    return m == 0x28 ? 0 : muMenu::getFighterColorFileNo(m, col);
}

// MATCH-ONLY: the callers do not inline it.
#pragma auto_inline off
void muWifiWatchTask::preLoadFightersByReplayDataProperty(Copy5C* match) {
    if (!m_downloaded) {
        muWifiWatchPlayerInfo* player = match->unkC;
        int kind;
        int col;
        int i;
        for (i = 0; i < match->unk8; i++, player++) {
            kind = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(player->unk4);
            if (kind != 0x3E) {
                col = player->unk8;
                int c;
                if (col < colorCount(kind)) {
                    c = colorFile(kind, col);
                } else {
                    c = 0;
                }
                scMemoryChange::requestPreloadCharacter(player->unk0, static_cast<u8>(kind), static_cast<u8>(c));
            }
        }
    }
}

void muWifiWatchTask::updateNextReplayDataProperty() {
    if (!m_downloaded) {
        u8* stageData = &m_watching->m_unk35C;
        if (m_watching->m_unk386 == 1)
            unk490.unk0 = 1;
        else
            unk490.unk0 = 0;
        unk490.unk4 = exchangeSrStageKindToMuStageKind__6muMenuFiii(*(u16*)(stageData + 2));

        u8* entry;
        muWifiWatchPlayerInfo* output;
        int i;
        int count;
        output = unk490.unkC;
        count = 0;
        i = 0;
        while (i < 4) {
            entry = stageData + i;
            if (entry[0x19] != 3) {
                output->unk0 = i;
                output->unk4 = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(entry[4]);
                ++count;
                output->unk8 = entry[0x0B];
                output->m_team = entry[0x12];
                output->m_area = entry[0x20];
                output++;
            }
            ++i;
        }

        unk490.unk8 = count;
        if (unk490.unk0 == 1)
            qsort(unk490.unkC, count, sizeof(muWifiWatchPlayerInfo), playerTeamSortCompare);
        else
            qsort(unk490.unkC, count, sizeof(muWifiWatchPlayerInfo), playerInfoAreaSortCompare);
    }
}

#pragma auto_inline reset

int muWifiWatchTask::playerTeamSortCompare(const muWifiWatchPlayerInfo* a, const muWifiWatchPlayerInfo* b) {
    return a->m_team - b->m_team;
}

int muWifiWatchTask::playerInfoAreaSortCompare(const muWifiWatchPlayerInfo* a, const muWifiWatchPlayerInfo* b) {
    return a->m_area - b->m_area;
}

const muWatchStep lbl_15_rodata_138[13] = {
    { muWifiWatchTask::initStepAppear, muWifiWatchTask::mainStepAppear },
    { muWifiWatchTask::initStepDownloadWait, muWifiWatchTask::mainStepDownloadWait },
    { muWifiWatchTask::initStepBet, muWifiWatchTask::mainStepBet },
    { muWifiWatchTask::fn_15_3C38, muWifiWatchTask::mainStepGetBonus },
    { muWifiWatchTask::fn_4078, muWifiWatchTask::initStepPrizeWindow },
    { muWifiWatchTask::fn_15_417C, muWifiWatchTask::mainStepPrizeWindow },
    { muWifiWatchTask::initStepMultiplyBetCoin, muWifiWatchTask::mainStepMultiplyBetCoin },
    { muWifiWatchTask::initStepCoinInc, muWifiWatchTask::mainStepCoinInc },
    { muWifiWatchTask::initStepNextBattle, muWifiWatchTask::mainStepNextBattle },
    { muWifiWatchTask::initStepNetError, muWifiWatchTask::mainStepNetError },
    { muWifiWatchTask::initStepDownloadCancel, muWifiWatchTask::mainStepDownloadCancel },
    { muWifiWatchTask::initStepPost, muWifiWatchTask::mainStepPost },
    { NULL, NULL },
};

// The panel frame of a team, the colors of the name of an area, and the color of a team.
static const u8 lbl_15_rodata_1A0[3] = { 0, 1, 4 };
static const u8 lbl_15_rodata_1A4[4][3] = { { 0xED, 0xCE, 0xD0 }, { 0xD5, 0xD2, 0xF7 }, { 0xFD, 0xFF, 0xE6 }, { 0xC6, 0xDB, 0xBA } };
static const u8 lbl_15_rodata_1B0[3] = { 0, 1, 4 };

static char lbl_15_data_224[] = "MenSelchrChrNm.%03d";

// HYPOTHESIS: an inline helper that puts the name texture on both materials of a panel; the name is not known.
static inline void setNameTex(MuObject* obj, const char* texName) {
    unkInline11(obj, "Character_Name_Mat", texName, NULL);
    unkInline11(obj, "Character_Name_Shadow_Mat", texName, NULL);
}

void muWifiWatchTask::dispAllPlayerPanel(bool visible) {
    const int maxText = 0x29;
    const int maxTexName = 0x1F;
    const int maxPath = 0x3F;
    if (visible) {
        nw4r::g3d::ScnMdlExpand* root = getGroup(this, 0);
        nw4r::g3d::ScnMdlExpand* panel = getGroup(this, 1);
        int count = getPlayerCount(this);
        root->Remove(panel);
        if (count != 0) {
            root->PushBack(panel, "pos00");
            m_obj4C[5]->setFrameNode(4 - count);
        }
        int i;
        for (i = 0; i < count; i++) {
            nw4r::g3d::ScnMdlExpand* group = getGroup(this, 1);
            MuObject* obj = getPlayerPanel(this, i);
            group->Remove(obj->m_sceneModel);
            char name[8];
            sprintf(name, "pos%02d", i + 1);
            group->PushBack(obj->m_sceneModel, name);
        }
        for (; i < 4; i++) {
            getGroup(this, 1)->Remove(getPlayerPanel(this, i)->m_sceneModel);
        }
        unk508[0] = 0;
        unk508[1] = 0;
        unk508[2] = 0;
        unk508[3] = 0;
        for (int i = 0; i < count; i++) {
            int kind = getPlayerKind(this, i);
            CharTex* tex = &unk254[kind];
            switch (tex->unkInline0()) {
            case 0:
                if (tex->unk0 != 1) {
                    char path[maxPath + 1];
                    sprintf(path, lbl_15_data_194,
                            muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(kind)));
                    tex->m_file.readRequest(path, Heaps::MenuResource, 0, 0);
                    tex->unk0 = 1;
                }
                break;
            case 1:
                break;
            case 2:
                unkInline2(this, i, kind, getPlayerColor(this, i));
                unk508[i] = 1;
                break;
            }
            char texName[maxTexName + 1];
            sprintf(texName, lbl_15_data_224,
                    static_cast<int>(static_cast<float>(
                        muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(kind)) * 10 + 1)));
            MuObject* obj = getPlayerPanel(this, i);
            setNameTex(obj, texName);
            int icon = fn_800AF6F0(muMenu::exchangeMuSelchkind2MuStockchkind(kind));
            getPlayerPanel(this, i)->setFrameTex(icon + 1);
            int team;
            if (unk434.unk0 == 0) {
                team = 3;
            } else {
                team = unk434.unkC[i].m_team;
            }
            u8 area = unk434.unkC[i].m_area;
            MuObject* panel2 = getPlayerPanel(this, i);
            panel2->setFrameMatCol(team == 3 ? (float)area : (float)lbl_15_rodata_1A0[team]);
            int length;
            const char* data = unk24C->getMsgData(5, &length);
            char text[maxText + 1];
            memcpy(text, data, length);
            char number[8];
            sprintf(number, "%1d", area + 1);
            strcpy(text + length, number);
            int color;
            if (team == 3) {
                color = area;
            } else {
                color = lbl_15_rodata_1B0[team];
            }
            int line = i + 3;
            unk24C->setFontColor(line, lbl_15_rodata_1A4[color][0], lbl_15_rodata_1A4[color][1], lbl_15_rodata_1A4[color][2], 0xFF);
            unk24C->printf(line, text);
        }
    } else {
        for (int i = 0; i < 4; i++) {
            getGroup(this, 1)->Remove(getPlayerPanel(this, i)->m_sceneModel);
        }
    }
    unk500 = visible;
}

static inline int calcPayOut(int bet, float rate) {
    int payOut = bet * rate;
    if (0.0f != static_cast<float>(fmod(bet * rate, 1.0))) {
        payOut++;
    }
    return payOut;
}

void unkInline3(muWifiWatchTask* task) {
    // MATCH-ONLY: the one-element arrays only give the locals the registers of the original.
    MuObject* obj[1] = { task->m_obj4C[0] };
    int stage[1] = { task->unk434.unk4 };
    const int maxLength = 0x1F;
    char texName[maxLength + 1];
    sprintf(texName, "MenSelmapIcon.%02d", static_cast<int>(getStageFrameNo__6muMenuFiii(stage[0])));
    const char* matName = "iconM";
    obj[0]->changeMaterialTex(obj[0]->m_resMdl.GetResMat(matName)->m_id, texName);
    task->unk24C->printIndex(1, exchangeMuStageKindToMsgID__6muMenuFiii(stage[0]), task->unk250);
}

void unkInline4(muWifiWatchTask* task, int index) {
    task->unk24C->printf(index, "");
}

void unkInline5(muWifiWatchTask* task) {
    MuObject* obj = task->m_obj4C[0];
    const char* texName = "MenSelmapIcon.00";
    const char* matName = "iconM";
    obj->changeMaterialTex(obj->m_resMdl.GetResMat(matName)->m_id, texName);
}

static void unkInline10(muWifiWatchTask* task, u16 id) {
    if (task->unk94C < 200) {
        task->unk7B2[task->unk944] = id;
        if (++task->unk944 >= 200) {
            task->unk944 = 0;
        }
        ++task->unk94C;
    }
}

static void unkInline6(muWifiWatchTask* task, int index, bool visible) {
    float frame;
    if (visible) {
        frame = 1.0f;
    } else {
        frame = 0.0f;
    }
    task->m_obj4C[6 + index]->setFrameVisible(frame);
}

void muWifiWatchTask::dispNumBetCoin(int num) {
    int digit;
    nw4r::g3d::ScnMdlExpand* group;
    // MATCH-ONLY: the one-element arrays only give the locals the registers of the original.
    MuObject* obj[1];
    group = m_group190[2];
    int i[1];
    for (i[0] = 0; i[0] < 3; i[0]++) {
        group->Remove(m_obj4C[13 + i[0]]->m_sceneModel);
    }
    int value;
    value = num > 0 ? num : 0;
    value = value < 999 ? value : 999;
    for (digit = 0; digit < 3 && (value > 0 || digit == 0); digit++) {
        obj[0] = m_obj4C[13 + digit];
        char name[8];
        sprintf(name, "pos%02d", digit);
        group->PushBack(obj[0]->m_sceneModel, name);
        obj[0]->setFrameTex(value % 10);
        value /= 10;
    }
}

// MATCH-ONLY: the callers do not inline it.
#pragma auto_inline off
void muWifiWatchTask::dispNumPayOutCoin(int num) {
    int length1;
    int length2;
    const int textSize = 0x80;
    char text[textSize];
    const char* data1;
    char* number = static_cast<char*>(__alloca(8));
    data1 = unk24C->getMsgData(6, &length1);
    const char* data2 = unk24C->getMsgData(7, &length2);
    memcpy(text, data1, length1);
    int length = length1;
    int end;
    int value = num > 0 ? num : 0;
    int size = sprintf(number, "%3d", value < 999 ? value : 999);
    memcpy(text + length, number, size);
    end = length + size;
    memcpy(text + end, data2, length2);
    end += length2;
    text[end] = '\0';
    unk24C->printData(7, text, end + 1);
}

#pragma auto_inline reset

// MATCH-ONLY: the original keeps the copies of the pointers.
#pragma opt_propagation off
void muWifiWatchTask::initStepAppear(muWifiWatchTask* task) {
    MuObject* obj;
    nw4r::g3d::ScnMdlExpand* group;
    int anim;
    if (task->unk44 == 0) {
        anim = 0;
        group = task->m_group190[1];
        obj = task->m_obj4C[80];
        group->Remove(obj->m_sceneModel);
        group->PushBack(obj->m_sceneModel, "pos00");
    } else {
        anim = 3;
    }
    task->m_obj4C[0]->changeAnimN(anim, 1, true, false);
    task->dispAllPlayerPanel(false);
    unkInline5(task);
    unkInline4(task, 1);
    task->unk514 = 0;
    lbl_805A01D8->playBGM(0x2A, 0, 0);
}
#pragma opt_propagation reset

int muWifiWatchTask::mainStepAppear(muWifiWatchTask* task) {
    int no;
    MuObject* obj;
    nw4r::g3d::ScnMdlExpand* group;
    int ret = task->m_stepResult;
    if (task->m_obj4C[0]->isNodeAnimFinished()) {
        switch (task->m_unk4EC) {
        case 0: break;
        case 1: case 2: case 5: ret = 1; break;
        case 4: ret = 9; break;
        case 3: ret = 2; break;
        }
        no = task->unk514;
        obj = task->m_obj4C[10];
        group = task->m_group190[1];
        float frame;
        switch (no) {
        case 0: frame = 0.0f; break;
        case 1: case 2: case 3: case 4: frame = 1.0f; break;
        case 5: case 6: frame = 2.0f; break;
        }
        obj->setFrameVisible(frame);
        group->Remove(obj->m_sceneModel);
        char name[8];
        sprintf(name, "pos%02d", no);
        group->PushBack(obj->m_sceneModel, name);
    }
    return ret;
}

void muWifiWatchTask::initStepDownloadWait(muWifiWatchTask* task) {
    task->m_obj4C[0]->changeAnimN(1, 1, true, false);
    task->m_unk518 = 0x1E;
    nw4r::g3d::ScnMdlExpand* group = task->m_group190[1];
    MuObject* obj = task->m_obj4C[80];
    group->Remove(obj->m_sceneModel);
    group->PushBack(obj->m_sceneModel, "pos00");
}

int muWifiWatchTask::mainStepDownloadWait(muWifiWatchTask* task) {
    int ret = task->m_stepResult;
    int state = task->m_unk4EC;
    switch (state) {
    case 4:
        ret = 9;
        break;
    case 3:
        if (task->unkD68 != -1U) {
            g_sndSystem->stopSE(task->unkD68, 0);
            task->unkD68 = -1;
        }
        g_sndSystem->playSE(static_cast<SndID>(0x1EF3), -1, 0, 0, -1);
        ret = 2;
        break;
    case 2:
        if (task->unkD68 == -1U) {
            task->unkD68 = g_sndSystem->playSE(static_cast<SndID>(0x1EF2), -1, 0, 0, -1);
        }
        break;
    case 1:
    case 5:
        break;
    case 0:
        break;
    }
    if (--task->m_unk518 < 0) {
        gfPadStatus pad;
        pad = g_gfPadSystem->getSysPadStatus(0xF0);
        u32 pressed = pad.m_buttonsPressedThisFrame.bits;
        if ((pressed & 0x200) || (pressed & 0x100) || (pressed & 0x1000)) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            if (state == 2) {
                return 10;
            }
            task->m_nextStep = 2;
            return 11;
        }
    }
    return ret;
}

// The line of the rule text of a kind of match.
static const u32 lbl_15_rodata_1B8[2] = { 0, 1 };

void muWifiWatchTask::initStepBet(muWifiWatchTask* task) {
    MuObject* wait;
    MuObject* prize;
    wait = task->m_obj4C[80];
    nw4r::g3d::ScnMdlExpand* group = task->m_group190[1];
    MuObject* base = task->m_obj4C[0];
    group->Remove(wait->m_sceneModel);
    group->PushBack(wait->m_sceneModel, "pos00");
    task->unk434 = task->unk490;
    task->unk24C->printIndex(0, lbl_15_rodata_1B8[task->unk434.unk0]);
    unkInline3(task);
    task->dispAllPlayerPanel(true);
    task->unk24C->printIndex(2, task->unk434.unk0 == 0 ? 2 : 3);
    base->changeAnimN(0, 1, false, false);
    base->setFrameNode(9.0f);
    int bet = task->unk520 = task->unk514 == 0 ? 0 : task->unk520;
    task->m_obj4C[11]->changeAnimN(0, 0x10, false, false);
    task->dispNumBetCoin(bet);
    task->m_obj4C[11]->setFrameVisible(bet);
    task->m_obj4C[11]->setFrameNode(bet);
    float rate;
    if (task->unk434.unk0 == 0) {
        switch (task->unk434.unk8) {
        case 2: rate = 1.8f; break;
        case 3: rate = 2.8f; break;
        case 4: rate = 3.8f; break;
        }
    } else {
        rate = 1.8f;
    }
    task->dispNumPayOutCoin(calcPayOut(bet, rate));
    task->unk528 = fn_800DA15C(2, task->unk524, task->m_group190[0], "pos05", 9, Heaps::MenuInstance, Heaps::MenuResource);
    task->unk528->setCounter(task->unk52C, 0);
    if (task->m_battle.m_unk0 != 0) {
        prize = task->m_obj4C[16];
        prize->changeAnimN(0, 0x13, true, false);
        task->m_group1A0->Insert(task->m_group1A0->Size(), prize->m_sceneModel);
    }
    task->m_obj4C[12]->changeAnimN(0, 0x13, false, false);
    task->unkD60 = 2;
    task->unkD74 = 0;
    task->unkD64 = 0;
}

static inline int unkInline24() {
    const u32 ignoreMask = ~0x2000;
    const char stickLimit = 60;
    gfPadStatus now;
    now = g_gfPadSystem->getSysPadStatus(0xF0);
    int neutral;
    if (now.m_buttonsCurrentFrame2.bits & ignoreMask) {
        neutral = 0;
    } else if (static_cast<char>(now.m_stickX < 0 ? -now.m_stickX : now.m_stickX) > stickLimit ||
               static_cast<char>(now.m_stickY < 0 ? -now.m_stickY : now.m_stickY) > stickLimit ||
               static_cast<char>(now.m_subStickX < 0 ? -now.m_subStickX : now.m_subStickX) > stickLimit ||
               static_cast<char>(now.m_subStickY < 0 ? -now.m_subStickY : now.m_subStickY) > stickLimit) {
        neutral = 0;
    } else {
        neutral = 1;
    }
    return neutral;
}

int muWifiWatchTask::mainStepBet(muWifiWatchTask* task) {
    static int lbl_15_bss_18;
    gfPadStatus pad;
    u32 up;
    u32 pressed;
    u32 held;
    int cursor;
    int old;
    int bet;
    u8 active;
    int i;
    int left;
    int right;
    if (task->unkD64) {
        pad = g_gfPadSystem->getSysPadStatus(0xF0);
        pressed = task->unk1A4.m_trigger;
        held = task->unk1A4.m_held;
    } else {
        memset(&pad, 0, sizeof(pad));
        pressed = 0;
        held = 0;
        task->unkD64 = unkInline24();
    }
    task->unk528->setCounter((task->unk52C + 59) / 60, 0);
    int time = task->unk52C;
    if (time <= 300) {
        if ((time > 0 && time % 60 == 0) || (time == 0 && !task->unkD74)) {
            g_sndSystem->playSE(static_cast<SndID>(0xA), -1, 0, 0, -1);
        }
        if (time == 0) {
            task->unkD74 = 1;
        }
    }
    cursor = task->unk514;
    if (task->unk52C <= 0) {
        if (--task->unkD60 <= 0) {
            g_sndSystem->playSE(static_cast<SndID>(0x16), -1, 0, 0, -1);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            task->m_nextStep = 1;
            lbl_15_bss_18 = 0;
            return 11;
        }
    }
    int kind = task->m_battle.m_unk0;
    lbl_15_bss_18++;
    if (kind != 0) {
        MuObject* prize = task->m_obj4C[16];
        if (prize != NULL && 15.0f == prize->m_modelAnim->m_anmObjChrRes->GetFrame()) {
            g_sndSystem->playSE(static_cast<SndID>(0x1EF4), -1, 0, 0, -1);
        }
    }
    u8 enable[7];
    for (int i = 1; i < 7; i++) {
        enable[i] = 0;
    }
    enable[0] = 1;
    if (task->unk434.unk0 == 0) {
        for (int i = 0; i < task->unk434.unk8; i++) {
            enable[i + 1] = 1;
        }
    } else {
        enable[5] = 1;
        enable[6] = 1;
    }
    old = cursor;
    if (pressed & 2) {
        for (cursor++; cursor < 7; cursor++) {
            if (enable[cursor]) {
                break;
            }
        }
        if (cursor >= 7) {
            cursor = old;
        }
    }
    if (pressed & 1) {
        for (cursor--; cursor >= 0; cursor--) {
            if (enable[cursor]) {
                break;
            }
        }
        if (cursor < 0) {
            cursor = old;
        }
    }
    active = 0;
    if (cursor != 0) {
        bet = task->unk514 == 0 ? 0 : task->unk520;
        up = held & 8;
        u32 push;
        if (up) {
            push = (pressed >> 3) & 1;
        } else if (pad.m_buttonsCurrentFrame2.bits & 0x100) {
            push = (pad.m_buttonsPressedThisFrame2.bits >> 8) & 1;
        } else {
            push = (pad.m_buttonsPressedThisFrame2.bits >> 12) & 1;
        }
        if (push) {
            int max;
            if (task->unk50C <= 0) {
                max = 0;
            } else {
                max = task->unk50C / 10;
                if (max <= 0) {
                    max = 1;
                } else if (max > 100) {
                    max = 100;
                }
            }
            bet++;
            if (bet > max) {
                bet = 0;
                if (!g_sndSystem->isPlaySEID(static_cast<SndID>(3))) {
                    g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                }
            } else if (lbl_15_bss_18 >= 8) {
                g_sndSystem->playSE(static_cast<SndID>(0x1EF5), -1, 0, 0, -1);
                lbl_15_bss_18 = 0;
            }
        }
        if (up || (pad.m_buttonsCurrentFrame2.bits & 0x100) || (pad.m_buttonsCurrentFrame2.bits & 0x1000)) {
            active = 1;
        }
        u32 down = held & 4;
        if (down) {
            push = (pressed >> 2) & 1;
        } else {
            push = (pad.m_buttonsPressedThisFrame2.bits >> 9) & 1;
        }
        if (push) {
            bet--;
            if (bet < 0) {
                if (down) {
                    if (task->unk50C <= 0) {
                        bet = 0;
                    } else {
                        bet = task->unk50C / 10;
                        if (bet <= 0) {
                            bet = 1;
                        } else if (bet > 100) {
                            bet = 100;
                        }
                    }
                    if (bet != 0) {
                        if (lbl_15_bss_18 >= 8) {
                            g_sndSystem->playSE(static_cast<SndID>(0x1EF5), -1, 0, 0, -1);
                            lbl_15_bss_18 = 0;
                        }
                    } else if (!g_sndSystem->isPlaySEID(static_cast<SndID>(3))) {
                        g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                    }
                } else {
                    bet = 0;
                    cursor = 0;
                }
            } else if (lbl_15_bss_18 >= 8) {
                g_sndSystem->playSE(static_cast<SndID>(0x1EF6), -1, 0, 0, -1);
                lbl_15_bss_18 = 0;
            }
        }
        if (bet != (task->unk514 == 0 ? 0 : task->unk520)) {
            task->unk520 = bet;
            task->dispNumBetCoin(bet);
            task->m_obj4C[11]->setFrameVisible(bet);
            task->m_obj4C[11]->setFrameNode(bet);
            float rate;
            if (task->unk434.unk0 == 0) {
                switch (task->unk434.unk8) {
                case 2: rate = 1.8f; break;
                case 3: rate = 2.8f; break;
                case 4: rate = 3.8f; break;
                }
            } else {
                rate = 1.8f;
            }
            int payOut = calcPayOut(bet, rate);
            task->dispNumPayOutCoin(payOut);
            task->fn_15_1424(task->unk50C - bet);
        }
    } else {
        u32 button = pad.m_buttonsPressedThisFrame.bits;
        if ((button & 0x100) || (button & 0x200) || (button & 0x1000)) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            task->m_nextStep = 2;
            return 11;
        }
    }
    if (active != task->unk51C) {
        task->unk51C = active;
    }
    if (cursor != old) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        task->unk514 = cursor;
        {
            MuObject* obj = task->m_obj4C[10];
            nw4r::g3d::ScnMdlExpand* group = task->m_group190[1];
            float frame;
            switch (cursor) {
            case 0: frame = 0.0f; break;
            case 1: case 2: case 3: case 4: frame = 1.0f; break;
            case 5: case 6: frame = 2.0f; break;
            }
            obj->setFrameVisible(frame);
            group->Remove(obj->m_sceneModel);
            char name[8];
            sprintf(name, "pos%02d", cursor);
            group->PushBack(obj->m_sceneModel, name);
        }
        right = 0;
        for (i = cursor + 1; i < 7; i++) {
            if (enable[i]) {
                right = 1;
                break;
            }
        }
        left = 0;
        for (i = cursor - 1; i >= 0; i--) {
            if (enable[i]) {
                left = 1;
                break;
            }
        }
        int frame = 0;
        if (left) {
            frame |= 1;
        }
        if (right) {
            frame |= 2;
        }
        task->m_obj4C[10]->setFrameTex(frame);
        int num;
        if (cursor != 0) {
            // MATCH-ONLY: the array and the comma expressions only give the registers of the original.
            nw4r::g3d::ScnMdlExpand* group[1];
            MuObject* obj[1];
            nw4r::g3d::ScnMdlExpand* coin;
            group[0] = task->m_group190[1];
            obj[0] = (0, task->m_obj4C[11]);
            coin = (0, task->m_group190[2]);
            group[0]->Remove(obj[0]->m_sceneModel);
            group[0]->Remove(coin);
            char name[8];
            sprintf(name, "pos%02d", cursor);
            group[0]->PushBack(obj[0]->m_sceneModel, name);
            group[0]->PushBack(coin, name);
            num = task->unk50C - (task->unk514 == 0 ? 0 : task->unk520);
        } else {
            nw4r::g3d::ScnMdlExpand* coin;
            nw4r::g3d::ScnMdlExpand* group;
            coin = (0, task->m_group190[2]);
            group = task->m_group190[1];
            group->Remove(task->m_obj4C[11]->m_sceneModel);
            group->Remove(coin);
            num = task->unk50C;
        }
        task->fn_15_1424(num);
    }
    return task->m_stepResult;
}

void muWifiWatchTask::fn_15_3C38(muWifiWatchTask* task) {
    MuObject* prize;
    MuObject* bonus;
    int bet;
    task->m_obj4C[0]->changeAnimN(2, 1, true, false);
    task->unk24C->printIndex(0, lbl_15_rodata_1B8[task->unk434.unk0]);
    unkInline3(task);
    task->dispAllPlayerPanel(true);
    if (task->m_unkD58) {
        if (task->unk434.unk0 == 0) {
            unkInline6(task, task->unk514 - 1, true);
        } else {
            int team = task->unk514 - 5;
            for (int i = 0; i < task->unk434.unk8; i++) {
                if (team == task->unk434.unkC[i].m_team) {
                    unkInline6(task, i, true);
                }
            }
        }
    }
    {
        nw4r::g3d::ScnMdlExpand* group;
        nw4r::g3d::ScnMdlExpand* coin;
        MuObject* obj;
        int cursor;
        group = task->m_group190[1];
        obj = task->m_obj4C[11];
        cursor = task->unk514;
        coin = task->m_group190[2];
        group->Remove(obj->m_sceneModel);
        group->Remove(coin);
        char name[8];
        sprintf(name, "pos%02d", cursor);
        group->PushBack(obj->m_sceneModel, name);
        group->PushBack(coin, name);
    }
    task->dispNumBetCoin(task->unk514 == 0 ? 0 : task->unk520);
    if (task->unk514 == 0) {
        bet = 0;
    } else {
        bet = task->unk520;
    }
    task->m_obj4C[11]->setFrameVisible(bet);
    task->m_obj4C[11]->setFrameNode(bet);
    task->m_obj4C[12]->setFrameNode(1.0f);
    task->m_obj4C[12]->setFrameVisible(1.0f);
    task->m_obj4C[12]->setFrameMatCol(1.0f);
    bonus = task->m_obj4C[47];
    task->m_group1A0->Insert(task->m_group1A0->Size(), bonus->m_sceneModel);
    bonus->changeAnimN(task->m_unkD58 == 0, 0x13, true, false);
    if (task->m_unkD58 && task->m_battle.m_unk0 != 0) {
        prize = task->m_obj4C[16];
        prize->changeAnimN(1, 0x13, false, false);
        task->m_group1A0->Insert(task->m_group1A0->Size(), prize->m_sceneModel);
    }
    if (task->m_unkD58) {
        g_sndSystem->playSEwithFixEffect(static_cast<SndID>(0x2001), 1.0f, 1.0f);
        g_sndSystem->playSE(static_cast<SndID>(0x1D), -1, 0, 0, -1);
    } else {
        g_sndSystem->playSE(static_cast<SndID>(0x1E), -1, 0, 0, -1);
        g_sndSystem->playSE(static_cast<SndID>(0x1EFC), -1, 0, 0, -1);
    }
}

int muWifiWatchTask::mainStepGetBonus(muWifiWatchTask* task) {
    if (task->m_obj4C[47]->isNodeAnimFinished()) {
        task->m_group1A0->Remove(task->m_obj4C[47]->m_sceneModel);
        int step;
        if (task->m_unkD58) {
            if (task->m_battle.m_unk0 != 0) {
                step = 4;
            } else {
                step = 6;
            }
        } else {
            step = 6;
        }
        return step;
    }
    return task->m_stepResult;
}

void muWifiWatchTask::fn_4078(muWifiWatchTask* task) {
    task->m_obj4C[16]->changeAnimN(1, 0x13, true, false);
}

int muWifiWatchTask::initStepPrizeWindow(muWifiWatchTask* task) {
    MuObject* obj = task->m_obj4C[16];
    if (25.0f == obj->m_modelAnim->m_anmObjChrRes->GetFrame()) {
        g_sndSystem->playSE(static_cast<SndID>(0x1EFB), -1, 0, 0, -1);
    }
    float frame = obj->m_modelAnim->m_anmObjChrRes->GetFrame();
    if (frame >= static_cast<float>(obj->getNodeAnimLength() - 15)) {
        return 5;
    }
    return task->m_stepResult;
}

// The prize of each kind of battle: the kind of the prize and the number of the song.
static const struct {
    u8 unk0;
    int unk4;
} lbl_15_rodata_1D0[8] = {
    { 0, 0 }, { 0, 0 }, { 2, 0x7B }, { 2, 0x7C }, { 2, 0x7D }, { 2, 0x7E }, { 2, 0x7F }, { 1, 0 },
};

static void unkInline7(muPrizeWndTask* window, u16 id) {
    muPrizeWndEntry entry;
    entry.unk0 = 0;
    entry.unk8_id = id;
    int bgm = 0x75;
    if ((id >= 0x5D && id <= 0x7B) || (id >= 0x17F && id <= 0x18A)) {
        bgm = 0x76;
    }
    window->setBgmID(bgm, &entry);
    window->appendPrizeList(&entry);
}

static void unkInline8(muPrizeWndTask* window, int num) {
    muPrizeWndEntry entry;
    entry.unk0 = 2;
    entry.unk8 = num;
    entry.unkC = 0;
    window->setBgmID(0x79, &entry);
    window->appendPrizeList(&entry);
}

static void unkInline9(muPrizeWndTask* window, int id) {
    muPrizeWndEntry entry;
    entry.unk0 = 4;
    entry.unk8 = id;
    fn_800C1B20(window, &entry);
    window->setBgmID(id, &entry);
    window->appendPrizeList(&entry);
}

void muWifiWatchTask::fn_15_417C(muWifiWatchTask* task) {
    void* figMng = NULL;
    int kind = task->m_battle.m_unk0;
    // HYPOTHESIS: the record pointer at 0x14B8 of itManager is not in its header.
    void** record = *(void***)((u8*)itManager::getInstance() + 0x14B8);
    if (record != NULL) {
        figMng = record[1];
    }
    task->m_prizeTask = fn_800C001C(task->unk530, task->unk538, task->m_group1A0, 0x10, figMng, 0);
    switch (lbl_15_rodata_1D0[kind].unk0) {
    case 0:
        unkInline7(task->m_prizeTask, task->m_battle.unk4_list.unk0[0]);
        break;
    case 1:
        unkInline8(task->m_prizeTask, task->m_battle.unk4);
        break;
    case 2:
        unkInline9(task->m_prizeTask, lbl_15_rodata_1D0[kind].unk4);
        break;
    }
    fn_800C07D0(task->m_prizeTask);
    if (static_cast<u32>(kind - 2) <= 2) {
        muWifiWatchTask::CopyCA* list = &task->m_battle.unk4_list;
        for (int i = 0; i < list->unkC8; i++) {
            unkInline10(task, list->unk0[i]);
        }
    }
    task->m_unkD54 = 120;
}

int muWifiWatchTask::mainStepPrizeWindow(muWifiWatchTask* task) {
    if (task->m_unkD54 > 0) {
        task->m_unkD54--;
    }
    if (task->m_prizeTask != NULL) {
        if (task->m_prizeTask->unk10C == 3 && task->m_unkD54 == 0) {
            task->m_prizeTask->unk3D0 = true;
            task->m_unkD54 = -1;
        }
        if (task->m_prizeTask->unk10C == 5 || task->m_unkD54 == 0) {
            task->m_prizeTask->exit();
            task->m_prizeTask = NULL;
            task->m_group1A0->Remove(task->m_obj4C[16]->m_sceneModel);
            return 6;
        }
    }
    return task->m_stepResult;
}

void muWifiWatchTask::initStepMultiplyBetCoin(muWifiWatchTask* task) {
    int anim;
    if (task->m_unkD58) {
        int bet = task->unk514 == 0 ? 0 : task->unk520;
        float rate;
        if (task->unk434.unk0 == 0) {
            switch (task->unk434.unk8) {
            case 2: rate = 1.8f; break;
            case 3: rate = 2.8f; break;
            case 4: rate = 3.8f; break;
            }
        } else {
            rate = 1.8f;
        }
        int payOut = calcPayOut(bet, rate);
        switch (task->m_battle.m_unk0) {
        case 5:
            payOut *= 2;
            g_sndSystem->playSE(static_cast<SndID>(0x1EF7), -1, 0, 0, -1);
            break;
        case 6:
            payOut *= 3;
            g_sndSystem->playSE(static_cast<SndID>(0x1EF7), -1, 0, 0, -1);
            break;
        default:
            g_sndSystem->playSE(static_cast<SndID>(0x1EFF), -1, 0, 0, -1);
            break;
        }
        task->unkD48 = payOut;
        anim = 0;
    } else {
        task->unkD48 = task->unk514 == 0 ? 0 : task->unk520;
        anim = 1;
    }
    task->dispNumBetCoin(task->unkD48);
    task->m_obj4C[12]->changeAnimN(anim, 0x13, true, false);
    task->m_obj4C[11]->changeAnimN(anim, 0x10, true, false);
}

int muWifiWatchTask::mainStepMultiplyBetCoin(muWifiWatchTask* task) {
    if (!task->m_unkD58 && task->unkD48 > 0) {
        task->dispNumBetCoin(--task->unkD48);
        int frame = task->unkD48;
        task->m_obj4C[11]->setFrameVisible((float)frame);
        task->m_obj4C[11]->setFrameNode((float)frame);
        if (task->unkD48 % 10 == 0) {
            g_sndSystem->playSE(static_cast<SndID>(0x1EF9), -1, 0, 0, -1);
        }
    }
    if (task->m_obj4C[12]->isNodeAnimFinished()) {
        if (!task->m_unkD58) {
            if (task->unkD48 <= 0) {
                for (int i = 0; i < task->unk6E8.unkC8; ++i) {
                    unkInline10(task, task->unk6E8.unk0[i]);
                }
                return 8;
            }
        } else {
            return 7;
        }
    }
    return task->m_stepResult;
}

void muWifiWatchTask::initStepCoinInc(muWifiWatchTask* task) {
    const int maxFrame = 120;
    const int maxDropCoin = 100;
    const int maxCoin = 9999;
    if (task->m_unkD58) {
        task->unkD4C = task->unkD48 + task->unk50C;
        if (task->unkD4C > maxCoin) {
            task->unkD4C = maxCoin;
        }
        for (int i = 0; i < task->unk6E8.unkC8; i++) {
            unkInline10(task, task->unk6E8.unk0[i]);
        }
        int coins = task->unkD48;
        if (coins > maxDropCoin) {
            coins = maxDropCoin;
        }
        if (coins > 0 && task->unkD6C == -1U) {
            task->unkD6C = g_sndSystem->playSE(static_cast<SndID>(0x1EF8), -1, 0, 0, -1);
        }
        task->unkD44 = coins;
    } else {
        task->unkD4C = task->unk50C - (task->unk514 == 0 ? 0 : task->unk520);
        if (task->unkD4C < 0) {
            task->unkD4C = 0;
        }
        if (task->unkD70 == -1U) {
            task->unkD70 = g_sndSystem->playSE(static_cast<SndID>(0x1EFA), -1, 0, 0, -1);
        }
    }
    int diff = task->unkD4C - task->unk50C;
    int sign = diff >> 31;
    diff = (sign ^ diff) - sign;
    if (diff > maxFrame) {
        task->unkD50 = (float)diff / (float)maxFrame;
    } else {
        task->unkD50 = 1.0f;
    }
}

int muWifiWatchTask::mainStepCoinInc(muWifiWatchTask* task) {
    int value = task->unk50C;
    int target = task->unkD4C;
    if (target != value) {
        if (target > value) {
            int next = (int)((float)value + task->unkD50);
            task->unk50C = next;
            if (next > target) task->unk50C = target;
        } else {
            int next = (int)((float)value - task->unkD50);
            task->unk50C = next;
            if (next < target) task->unk50C = target;
        }
        task->fn_15_1424(task->unk50C);
        return task->m_stepResult;
    }
    if (task->unkD6C != -1U) {
        g_sndSystem->stopSE(task->unkD6C, 0);
        task->unkD6C = -1;
    }
    if (task->unkD70 != -1U) {
        g_sndSystem->stopSE(task->unkD70, 0);
        task->unkD70 = -1;
    }
    return 8;
}

void muWifiWatchTask::initStepNextBattle(muWifiWatchTask* task) {
    task->m_unkD54 = 0x3C;
    task->m_battle = task->m_nextBattle;
}

int muWifiWatchTask::mainStepNextBattle(muWifiWatchTask* task) {
    // MATCH-ONLY: the one-element arrays only give the locals the registers of the original.
    nw4r::g3d::ScnMdlExpand* coin[1];
    nw4r::g3d::ScnMdlExpand* group;
    int ret;
    if (--task->m_unkD54 < 0) {
        unkInline4(task, 0);
        switch (task->m_unk4EC) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            ret = 0;
            break;
        case 4:
            ret = 9;
            break;
        }
        int i[1];
        for (i[0] = 0; i[0] < 4; i[0]++) {
            unkInline6(task, i[0], false);
        }
        group = task->m_group190[1];
        coin[0] = task->m_group190[2];
        group->Remove(task->m_obj4C[11]->m_sceneModel);
        group->Remove(coin[0]);
    } else {
        if (task->m_unkD54 == 4) {
            g_sndSystem->playSE(static_cast<SndID>(0x1EFD), -1, 0, 0, -1);
        }
        ret = task->m_stepResult;
    }
    return ret;
}

void muWifiWatchTask::initStepNetError(muWifiWatchTask* task) {
    unsigned long size;
    char* data;
    int msgId;
    bool hasCode;

    if (task->m_unk4F0 == 0) {
        msgId = 4;
        hasCode = true;
        data = (char*)task->unk24C->getBinary();
    } else {
        data = (char*)task->unk544;
        msgId = muWifiInterfaceTask::getErrorMsgID(task->m_unk4F0);
        hasCode = muWifiInterfaceTask::haveErrorCode(task->m_unk4F0);
    }

    task->m_subTask = fn_800BEEB8(0, data, msgId, task->unk53C, task->m_group1A0, 0x1A, 0x1E, Heaps::MenuInstance,
                                  Heaps::MenuResource, 0, 0, 0xF0);

    if (hasCode) {
        const int textSize = 0x80;
        char text[textSize];
        Message::getPrintIndexData(task->unk544, 0x13, &data, &size);
        memcpy(text, data, size);
        size += sprintf(text + size, "%05d", task->unk4F4);
        task->m_subTask->dispSubMsg(text);
    }
}

int muWifiWatchTask::mainStepNetError(muWifiWatchTask* task) {
    if (task->m_subTask->m_step == 3) {
        task->m_subTask->exit();
        task->m_subTask = NULL;
        if (task->m_unk4F0 != 0) {
            task->m_nextStep = 3;
        } else {
            task->m_nextStep = 4;
        }
        return 0xB;
    }
    return task->m_stepResult;
}

void muWifiWatchTask::initStepDownloadCancel(muWifiWatchTask* task) {
    if (!task->m_downloaded) {
        task->m_watching->cancel();
    }
    task->m_unk4EC = 6;
}

int muWifiWatchTask::mainStepDownloadCancel(muWifiWatchTask* task) {
    if (task->m_unk4EC != 6) {
        task->m_nextStep = 2;
        return 0xB;
    }
    return task->m_stepResult;
}

void muWifiWatchTask::initStepPost(muWifiWatchTask* task) { }

int muWifiWatchTask::mainStepPost(muWifiWatchTask* task) {
    int i = 0;
    int state;
    int ready;
    CharTex* tex = task->unk254;

    for (; i < 40; i++) {
        if (tex->unk4.ptr() != NULL) {
            state = 2;
        } else if (!tex->unk0) {
            state = 0;
        } else {
            bool loaded = tex->m_file.isReady();
            state = 1;
            if (loaded) {
                state = 2;
            }
        }

        if (state == 1) {
            ready = 0;
            goto done;
        }
        tex++;
    }
    ready = 1;

done:
    if (ready != 0) {
        return 0xC;
    }
    return task->m_stepResult;
}
