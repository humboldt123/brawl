#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_net_friend_kumite.h>
#include <sc/sc_memory_change.h>
#include <sr/sr_common.h>
#include <types.h>


sqNetFriendKumite* sqNetFriendKumite::create() {
    return new (Heaps::GlobalMode) sqNetFriendKumite("sqNetFriendKumite");
}

void sqNetFriendKumite::start() {
    unk8 = 0;
    g_GameGlobal->initSelCharData();
}

#include <mu/wifi/mu_wifi_interface.h>
// TODO: clean up, give variables real names
namespace jj_38AB0 {


extern "C" {

void fn_1_38E98(sqNetFriendKumite*);
void fn_1_390F8(sqNetFriendKumite*);
void fn_1_3964C();
void fn_1_3D2D8();
void fn_1_3D450();
int gmGetMenuDecisionPad__Fv(void*);
void gmAddOnlineFriendTimeCount__FUl(unsigned int);
void fn_800CCEC4(void*, int);
}

}

// The step machine of the sequence: the scene it runs next is chosen by the state in unk8 (the sub state and the
// scene flag follow it).
void sqNetFriendKumite::setNext() {
    using namespace jj_38AB0;
    char* p18;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int again = 1;

    while (again) {
        unsigned char c3 = 3U;
        unsigned char c3e = 0x3EU;
        again = 0;
        switch (unk8) {
        default:
            unk8 = 0;
            again = 1;
            break;
        case 0:
            unk8 = 1;
            again = 1;
            m_afterState = 3;
            m_memoryLayout = 0xD;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            unk8 = 2;
            break;
        case 2:
            again = 1;
            unk8 = m_afterState;
            break;
        case 3: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            *(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x10) + 8) = 1;
            *(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x10) + 4) = 0xD;
            p18 = *(char**)((char*)g_GameGlobal + 0x10);
            *p18 = gmGetMenuDecisionPad__Fv(g_GameGlobal) + 1;
            unk8 = 4;
            break;
        }
        case 4:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 0:
                unk8 = 0xB;
                break;
            case 2:
                unk8 = 0xC;
                break;
            case 1:
                unk8 = 5;
                break;
            }
            again = 1;
            break;
        case 5:
            if ((s32)g_muWifiInterfaceTask == 0) {
                unk8 = 0xC;
                again = 1;
            } else {
                fn_1_38E98(this);
                unk8 = 1;
                again = 1;
                m_afterState = 6;
                m_memoryLayout = 8;
            }
            break;
        case 6:
            mgr->setNextScene("scMelee", 0);
            unk8 = 7;
            break;
        case 7:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 2:
            default:
                unk8 = 8;
                break;
            case 3:
                m_afterState = 0xB;
                break;
            case 4:
                m_afterState = 0xC;
                break;
            case 5:
                m_afterState = 0xB;
                break;
            case 6:
                m_afterState = 0xC;
                break;
            }
            if (unk8 != 8) {
                unk8 = 1;
                m_memoryLayout = 2;
            }
            again = 1;
            break;
        case 8:
            fn_1_390F8(this);
            unk8 = 1;
            again = 1;
            m_afterState = 9;
            m_memoryLayout = 9;
            break;
        case 9:
            mgr->setNextScene("scMelee", 0);
            unk8 = 0xA;
            break;
        case 10: {
            gmAddOnlineFriendTimeCount__FUl(
                *(unsigned int*)(*(char**)((char*)g_GameGlobal + 0x18) + 0x1384) / 60);
            fn_1_3964C();
            unsigned char* d = *(unsigned char**)((char*)g_GameGlobal + 8);
            for (int i = 0; i < 7; ++i) {
                if (d[0x99 + i * 0x5C] == 1) {
                    d[0x99 + i * 0x5C] = c3;
                    d[0x98 + i * 0x5C] = c3e;
                }
            }
            switch (*(int*)((char*)mgr + 0x284)) {
            case 2:
            default:
                unk8 = 0;
                break;
            case 3:
                m_afterState = 0xB;
                break;
            case 4:
                m_afterState = 0xC;
                break;
            case 5:
                m_afterState = 0xB;
                break;
            case 6:
                m_afterState = 0xC;
                break;
            }
            if (unk8 != 0) {
                unk8 = 1;
                m_memoryLayout = 2;
            }
            again = 1;
            break;
        }
        case 11:
            fn_800CCEC4((void*)g_muWifiInterfaceTask, 0);
            mgr->setNextSequence("sqMenuMain", 0x19);
            unk8 = 0xD;
            break;
        case 12:
            fn_1_3D450();
            mgr->setNextSequence("sqMenuMain", 0x23);
            unk8 = 0xD;
            break;
        }
    }
}

void sqNetFriendKumite::exit() { }

// Sets the melee data up for the friend Kumite fight against a friend (the first fighter is the local player, the other six
// are not used): the stage, the melee flags and the name of the player.
namespace jj_38E98 {
struct FlagsA {
    u8 f8 : 6; u8 f8low : 2;
    u8 f9top : 3; u8 f9mid : 3; u8 f9x : 1; u8 f9last : 1;
};
struct PlayerFlag { u8 a:2; u8 b:1; u8 c:5; };
struct Mode {
    u8 pad[8];
    FlagsA flags;
    u8 pad0a[9];
    u8 f13;
    u8 pad14[2];
    u8 f16;
    u8 pad17[3];
    u16 f1a;
    u8 pad1c[4];
    int f20;
    u8 pad24[0x0C];
    int f30;
    int f34;
    int f38;
    int f3c;
    u8 pad40[0x0C];
    float f4c;
};
struct ItemFlags { u64 lo; int a, b; };
struct Loader { u8 pad[0x5D]; u8 f5d; };
struct LoaderMgr { Loader* o[7]; };
#define LDR(off) (*(Loader**)((u8*)g_stLoaderManager + (off)))
extern "C" {
extern int g_muWifiInterfaceTask;
extern LoaderMgr* g_stLoaderManager;
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void getAIDName__19muWifiInterfaceTaskFUlPw(int,u8,u16*);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int,int);
void fn_8010F960(u16,void*,void*,int);
u8 fn_1_383C0();
ItemFlags* fn_80056184();
void fn_800D88E0(int, const void*, s8);
}
extern "C" void fn_1_38E98() {
    Mode* mode = (Mode*)g_GameGlobal->m_modeMelee;
    u8* sel = (u8*)g_GameGlobal->m_selCharData;
    u8* cursor;
    u8* p23;
    u16* p22;
    PlayerFlag* p21;
    g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
    mode->flags.f8 = 0x11;
    mode->f1a = 0x37;
    mode->flags.f9top = 0;
    mode->f20 = 0;
    mode->f13 = 0;
    mode->f4c = 1.0f;
    mode->f34 = 0;
    mode->f30 = 0;
    mode->f38 = 0;
    mode->f3c = 0;
    mode->f16 = 0;
    cursor = (u8*)mode;
    p22 = (u16*)((u8*)mode + 0xa4);
    p21 = (PlayerFlag*)((u8*)mode + 0xb4);
    int off;
    int i = 0;
    off = 0;
    for (; i < 7; i++, sel += 0x5c, cursor += 0x5c, p22 = (u16*)((u8*)p22 + 0x5c), p21 = (PlayerFlag*)((u8*)p21 + 0x5c), off += 4) {
        if (i == 0) {
            cursor[0x98] = sel[0xb8];
            cursor[0x99] = sel[0xb9];
            cursor[0xa3] = sel[0xc3];
            int color = sel[0xbd];
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(cursor[0x98]);
            int file;
            if (kind == 0x28) file = 0;
            else file = getFighterColorFileNo__6muMenuFii(kind, color);
            cursor[0x9d] = file;
            cursor[0x9e] = sel[0xbd];
            cursor[0xb0] = sel[0xd0];
            cursor[0x9f] = sel[0xbf];
            ((s8*)cursor)[0x9c] = -1;
            if (*(u16*)(cursor + 0xa4) == 0) {
                int task = g_muWifiInterfaceTask;
                u8 aid = fn_1_383C0();
                if (aid == 0xff) aid = 4;
                getAIDName__19muWifiInterfaceTaskFUlPw(task, aid, p22);
            }
            if (*(u16*)(cursor + 0xa4) == 0) p21->b = 0;
            else p21->b = 1;
            if (LDR(off)) LDR(off)->f5d |= 4;
            if (LDR(off)) LDR(off)->f5d &= ~8;
        } else {
            cursor[0x99] = 3;
            if (LDR(off)) LDR(off)->f5d &= ~4;
            if (LDR(off)) LDR(off)->f5d |= 8;
        }
    }
    ItemFlags* src = fn_80056184();
    ItemFlags items;
    items.a = src->a;
    items.b = src->b;
    items.lo = src->lo;
    fn_800D88E0(g_muWifiInterfaceTask, &items, 2);
    fn_8010F960(mode->f1a, (u8*)mode + 0x1c, (u8*)mode + 0x5c, 0);
}
}

// TODO: clean up, give variables real names
namespace jj_390F8 {

struct FlagsA {
    u8 f8 : 6; u8 f8low : 2;
    u8 f9top : 3; u8 f9mid : 3; u8 f9x : 1; u8 f9last : 1;
    u8 fa0 : 1; u8 fa1 : 5; u8 fa6 : 1; u8 fa7 : 1;
    u8 fb0 : 5; u8 fb5 : 1; u8 fb6 : 2;
    u8 fc0 : 1; u8 fc1 : 6; u8 fc7 : 1;
};
struct Mode {
    u8 pad[8];
    FlagsA flags;
    u8 pad0d[6];
    u8 f13;
    u8 f14;
    u8 pad15;
    u8 f16;
    u8 pad17[3];
    u16 f1a;
    u8 f1c[4];
    int f20;
};
struct Corps { u8 a,b,c,d,e; u8 f0:1; u8 f1:1; u8 f2:6; };
struct FlagByte { u8 a:1; u8 b:1; u8 c:6; };
struct PlayerFlag { u8 a:2; u8 b:1; u8 c:5; };
struct HighFlag { u8 a:1; u8 b:7; };
struct Pair { u32 a, b; };
extern "C" {
extern int g_muWifiInterfaceTask;
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
int getAssignedKumiteType__19muWifiInterfaceTaskFv(int);
u8* takeItemSwitch__19muWifiInterfaceTaskFPSc(int, u8*);
int getAssignedDragoon__19muWifiInterfaceTaskFv(int);
u64 getComposedCharaAcceptFlag__19muWifiInterfaceTaskFv(int);
u8* getAssignedMeleeRule__19muWifiInterfaceTaskFv(int);
u8 getAssignedPlayerKind__19muWifiInterfaceTaskFi(int,int);
int fn_800CB8F0(int,int);
u8 fn_800CB4AC(int,int);
int fn_800CB568(int,int);
u8 getAssignedPlayerContNum__19muWifiInterfaceTaskFi(int,int);
void getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(int,int,u16*,u8*);
void getAIDName__19muWifiInterfaceTaskFUlPw(int,u8,u16*);
u8 getPlayerArea__19muWifiInterfaceTaskFiPUc(int,int,u8*);
void OSReport(const char*, ...);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int,int);
void fn_8010F960(u16,void*,void*,int);
void fn_1_3D2D8();
}
static inline void setMode(Mode* mode, int kind, int time, bool flag1, bool flag2) {
    mode->f14 = kind;
    mode->f20 = time;
    mode->flags.fa0 = flag1;
    mode->flags.fa6 = flag2;
    mode->flags.f9last = flag2;
    mode->flags.fb5 = 0;
    mode->flags.fc0 = 0;
    mode->flags.fc7 = 0;
}
extern "C" void fn_1_390F8() {
    int var0;
    u8 buf[2];
    Mode* mode = (Mode*)g_GameGlobal->m_modeMelee;
    Corps* corps = (Corps*)g_GameGlobal->m_corps;
    u8* cursor;
    HighFlag* p24;
    u8* p23;
    u16* p22;
    PlayerFlag* p21;
    int var20;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
    int rule = getAssignedKumiteType__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
    var0 = 0;
    switch (rule) {
    case 0: setMode(mode,5,0,1,1); var0 = 10; var20 = 0x27ed; break;
    case 1: setMode(mode,6,0,1,1); var0 = 100; var20 = 0x27ee; break;
    case 2: setMode(mode,7,0x2a30,1,0); var20 = 0x26fc; break;
    case 3: setMode(mode,8,0xd2f0,1,0); var20 = 0x27ee; break;
    case 4: setMode(mode,9,0,0,0); var20 = 0x26fc; break;
    case 5: setMode(mode,10,0,0,0); var20 = 0x2709; break;
    }
    mode->flags.f8 = 0x10;
    mode->flags.f9top = 1;
    mode->f13 = 1;
    mode->flags.f9mid = 2;
    mode->f1a = 1;
    corps->a = 2;
    corps->b = 0;
    corps->c = 5;
    corps->d = var0;
    corps->e = 2;
    corps->f0 = 0;
    corps->f1 = 1;
    u8* base = (u8*)mode;
    u8* info = takeItemSwitch__19muWifiInterfaceTaskFPSc(g_muWifiInterfaceTask, &buf[1]);
    *(int*)(base+0x38) = *(int*)(info+8);
    *(int*)(base+0x3c) = *(int*)(info+12);
    *(u64*)(base+0x30) = *(u64*)info;
    ((FlagByte*)(base+0x62))->b = getAssignedDragoon__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
    ((FlagByte*)(base+0x62))->a = 1;
    mode->f16 = 2;
    u64 t = getComposedCharaAcceptFlag__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
    *(u32*)(base+0x44) = (u32)t;
    *(u32*)(base+0x40) = (u32)(t >> 32);
    info = getAssignedMeleeRule__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask);
    base[0x60] = info[0x20];
    base[0x61] = info[0x21];
    cursor = base;
    p24 = (HighFlag*)(base+0xb3);
    p23 = base+0xb0;
    p22 = (u16*)(base+0xa4);
    p21 = (PlayerFlag*)(base+0xb4);
    int task = g_muWifiInterfaceTask;
    for (int i=0;i<7;i++) {
        if (i<2) {
            u8 v=getAssignedPlayerKind__19muWifiInterfaceTaskFi(task,i);
            cursor[0x99]=v;
            if (v==5) {
                OSReport("_player[%d].pKind %d invalid.\n",i,v);
                cursor[0x99]=3;
            } else if (v==3) {
                OSReport("_player[%d].pKind %d invalid.\n",i,v);
            } else {
                OSReport("_player[%d].pKind %d   infoArea[%d] valid.\n",i,cursor[0x99],fn_800CB8F0(task,i));
                cursor[0x98]=fn_800CB4AC(task,i);
                u8 color=fn_800CB568(task,i);
                int kind=exchangeGmCharacterKind2MuSelchkind__6muMenuFi(cursor[0x98]);
                int file;
                if (kind==0x28) file=0;
                else file=getFighterColorFileNo__6muMenuFii(kind,color);
                cursor[0x9d]=file;
                cursor[0x9e]=fn_800CB568(task,i);
                cursor[0x9a]=fn_800CB8F0(task,i);
                cursor[0xa0]=i;
                cursor[0x9f]=getAssignedPlayerContNum__19muWifiInterfaceTaskFi(task,i);
                cursor[0x9c]=1;
                cursor[0xa3]=0;
                p24->a = 0;
                getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(task,fn_800CB8F0(task,i),p22,p23);
                if (*(u16*)(cursor+0xa4)==0)
                    getAIDName__19muWifiInterfaceTaskFUlPw(task,getPlayerArea__19muWifiInterfaceTaskFiPUc(task,fn_800CB8F0(task,i),buf),p22);
                if (*(u16*)(cursor+0xa4)==0) p21->b=0;
                else p21->b=1;
            }
        } else {
            cursor[0x99]=3;
            cursor[0x9c]=0;
            p24->a = 1;
            cursor[0xa0]=0;
        }
        cursor+=0x5c;
        p24=(HighFlag*)((u8*)p24+0x5c); p23+=0x5c; p22=(u16*)((u8*)p22+0x5c);
        p21=(PlayerFlag*)((u8*)p21+0x5c);
    }
    mode->flags.f9mid=2;
    fn_8010F960(mode->f1a,base+0x1c,base+0x5c,var20);
    scMemoryChange::resolveNetworkCharacter();
    fn_1_3D2D8();
}
}

// TODO: clean up, give variables real names
namespace jj_3964C {
struct SceneState {
    unsigned char pad0[0x25];
    unsigned char f25;
    unsigned char pad26[0x2B - 0x26];
    unsigned char f2B;
    unsigned char pad2C[0x250 - 0x2C];
    int f250;
    unsigned char pad254[0x258 - 0x254];
    int f258;
    unsigned char pad25C[0x2D1 - 0x25C];
    unsigned char f2D1;
    unsigned char pad2D2[0x2D7 - 0x2D2];
    unsigned char f2D7;
    unsigned char pad2D8[0x4FC - 0x2D8];
    int f4FC;
    unsigned char pad500[0x1378 - 0x500];
    unsigned char f1378;
};

struct GameGlobalState {
    unsigned char pad0[0x18];
    SceneState* scene;
};

extern "C" {
extern GameGlobalState* g_GameGlobal;

int gmCountMeleeCoin__Fii(int, int);
void fn_80051440(int);

void fn_1_3964C(void) {
    SceneState* s = g_GameGlobal->scene;
    int value = 0;
    int count = 0;

    if (((s->f2B >> 4) & 1) && s->f25 == 0) {
        value = s->f250;
        count = 1;
    }
    if (((s->f2D7 >> 4) & 1) && s->f2D1 == 0) {
        count += 1;
        value += s->f4FC;
    }

    if (count > 0) {
        int type = 2;
        if (count >= 2) {
            type = 3;
        }
        if (s->f1378 == 5) {
            type = 0;
            if (count >= 2) {
                type = 1;
            }
        }
        int amount = gmCountMeleeCoin__Fii(type, value);
        if (amount < 1) {
            amount = 1;
        }
        s->f258 += amount;
        fn_80051440(s->f258);
    }
}
}
}

