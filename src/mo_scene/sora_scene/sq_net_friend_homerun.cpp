#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_common.h>
#include <st/loader/st_loader_manager.h>
#include <mu/menu.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <sq/sq_net_friend_homerun.h>
#include <sc/sc_memory_change.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>


sqNetFriendHomerun* sqNetFriendHomerun::create() {
    return new (Heaps::GlobalMode) sqNetFriendHomerun("sqNetFriendHomerun");
}

void sqNetFriendHomerun::start() {
    unk8 = 0;
    g_GameGlobal->initSelCharData();
}

// The step machine of the sequence: the scene it runs next is chosen by the state in unk8 (the sub state and the
// scene flag follow it).
namespace jj_39780 {
extern "C" {
void fn_1_3D2D8();
void fn_1_3D450();
void fn_1_39BB0(char*);
void fn_1_39DF0(char*);
void fn_1_39F9C(char*);
int gmGetMenuDecisionPad__Fv();
void gmAddOnlineFriendTimeCount__FUl(unsigned int);
void* getAssignedMeleeRule__19muWifiInterfaceTaskFv(muWifiInterfaceTask*);
void fn_800CCEC4(muWifiInterfaceTask*, int);
void fn_800CFE1C(muWifiInterfaceTask*);
}
}

void sqNetFriendHomerun::setNext() {
    using namespace jj_39780;
    char* self = (char*)this;
    char* p;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int cont = 1;
    while (cont) {
        cont = 0;
        switch (unk8) {
        default:
            unk8 = 9;
            m_afterState = 1;
            m_memoryLayout = 13;
            cont = 1;
            break;
        case 1:
            fn_1_3D2D8();
            g_gfApplication->unk110[0] = 0;
            mgr->setNextScene("scSelctCharacter", 0);
            *(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x10) + 8) = 1;
            *(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x10) + 4) = 14;
            p = *(char**)((char*)g_GameGlobal + 0x10);
            *(unsigned char*)p = gmGetMenuDecisionPad__Fv() + 1;
            unk8 = 2;
            break;
        case 2:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 0: unk8 = 0xB; break;
            case 2: unk8 = 0xC; break;
            case 1: unk8 = 3; break;
            }
            cont = 1;
            break;
        case 3:
            if (g_muWifiInterfaceTask == 0) {
                unk8 = 0xC;
                cont = 1;
            } else {
                fn_1_39BB0(self);
                unk8 = 9;
                cont = 1;
                m_afterState = 4;
                m_memoryLayout = 8;
            }
            break;
        case 4:
            mgr->setNextScene("scMelee", 0);
            unk8 = 5;
            break;
        case 5:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 2:
            default: unk8 = 6; break;
            case 3: m_afterState = 0xB; break;
            case 4: m_afterState = 0xC; break;
            case 5: m_afterState = 0xB; break;
            case 6: m_afterState = 0xC; break;
            }
            if (unk8 != 6) {
                unk8 = 9;
                m_memoryLayout = 2;
            }
            cont = 1;
            break;
        case 6:
            fn_1_39DF0(self);
            {
                unsigned char v = *((unsigned char*)getAssignedMeleeRule__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask) + 0xA);
                *(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x10) + 1) = v;
            }
            unk8 = 9;
            m_afterState = 7;
            m_memoryLayout = 10;
            cont = 1;
            break;
        case 7:
            mgr->setNextScene("scMelee", 0);
            unk8 = 8;
            break;
        case 8:
            gmAddOnlineFriendTimeCount__FUl(*(unsigned int*)(*(char**)((char*)g_GameGlobal + 0x18) + 0x1384) / 60);
            switch (*(int*)((char*)mgr + 0x284)) {
            default:
                fn_1_39DF0(self);
                unk8 = 7;
                break;
            case 1:
                if (*(unsigned char*)(*(char**)((char*)g_GameGlobal + 0x18) + 0x1378) == 9) {
                    m_afterState = 1;
                    m_memoryLayout = 13;
                    unk8 = 9;
                } else {
                    int n = unk14 + 1;
                    unk14 = n;
                    if (unk11 == 0 && unk12 == 0 && unk18 > n) goto retry;
                    if (unk11 != 0 || unk12 != 0 || unk1C >= 1) goto quit;
                    unk14 = 0;
                    unk1C = unk1C + 1;
                    goto retry;
                quit:
                    m_afterState = 1;
                    m_memoryLayout = 13;
                    unk8 = 9;
                    break;
                retry:
                    unk8 = 7;
                    fn_1_39F9C(self);
                    fn_800CFE1C(g_muWifiInterfaceTask);
                }
                break;
            case 3:
                m_afterState = 0xB;
                m_memoryLayout = 2;
                unk8 = 9;
                break;
            case 4:
                m_afterState = 0xC;
                m_memoryLayout = 2;
                unk8 = 9;
                break;
            case 5:
                m_afterState = 0xB;
                m_memoryLayout = 2;
                unk8 = 9;
                break;
            case 6:
                m_afterState = 0xC;
                m_memoryLayout = 2;
                unk8 = 9;
                break;
            }
            cont = 1;
            break;
        case 9:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            unk8 = 10;
            break;
        case 10:
            cont = 1;
            unk8 = m_afterState;
            break;
        case 11:
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
            mgr->setNextSequence("sqMenuMain", 0x1A);
            unk8 = 13;
            break;
        case 12:
            fn_1_3D450();
            mgr->setNextSequence("sqMenuMain", 0x23);
            unk8 = 13;
            break;
        }
    }
}

void sqNetFriendHomerun::exit() { }

// Sets the melee data up for the friend Home-Run Contest (the first fighter is the local player, the other six are not
// used): the stage, the melee flags and the name of the player. Same setup as the friend Kumite one.
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
extern "C" u8 fn_1_383C0();
extern "C" void fn_8010F960(u16, void*, void*, int);

extern "C" void fn_1_39BB0(char*) {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmSelCharData* sel = sqGetSelCharData(g_GameGlobal);
    g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    gmMeleeInitData& init = mode->m_meleeInitData;
    init.m_gameMode = 0x13;
    init.m_stageKind = 0x37;
    init.m_gameRule = 0;
    init.m_timeLimitFrames = 0;
    init.m_isTeams = false;
    init.m_damageRatio = 1.0f;
    init.m_0x3_2 = false;
    init.m_itSwitch.m_item.m_mask = 0;
    init.m_itSwitch.m_pokemon.m_mask = 0;
    init.m_itSwitch.m_assist.m_mask = 0;
    init.m_itemFrequency = 0;
    gmPlayerInitData* player = mode->m_playersInitData;
    gmPlayerInitData* source = sel->m_playersInitData;
    wchar_t* name = player->m_name;
    for (int i = 0; i < 7; i++, player++, source++, name += 0x2E) {
        if (i == 0) {
            player->m_characterKind = source->m_characterKind;
            player->m_state = source->m_state;
            player->m_teamNo = source->m_teamNo;
            u8 color = source->m_colorFileNo;
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(player->m_characterKind);
            int file;
            if (kind == 0x28) file = 0;
            else file = muMenu::getFighterColorFileNo(kind, color);
            player->m_colorFileNo = file;
            player->m_colorNo = source->m_colorFileNo;
            player->m_nameIndex = source->m_nameIndex;
            player->m_controllerNo = source->m_controllerNo;
            player->m_stockCount = -1;
            if (player->m_state == 0 && name[0] == 0) {
                muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
                u8 aid = fn_1_383C0();
                if (aid == 0xff) aid = 4;
                wifi->getAIDName(aid, name);
            }
            if (name[0] == 0) player->m_0x1C_5 = 0;
            else player->m_0x1C_5 = 1;
            if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] |= 4;
            if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] &= ~8;
        } else {
            player->m_state = 3;
            if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] &= ~4;
            if (g_stLoaderManager->m_loaderPlayers[i]) g_stLoaderManager->m_loaderPlayers[i]->_0x5b[2] |= 8;
        }
    }
    fn_8010F960(init.m_stageKind, &init.m_subStageKind, &init.unk54, 0);
}

// TODO: clean up, give variables real names
namespace jj_39DF0 {
struct GGData {
    char pad0[8];
    u8 f8 : 6;
    u8 f8b : 2;
    u8 f9 : 3;
    u8 f9b : 5;
    u8 fa0 : 1;
    u8 fa1 : 1;
    u8 fa2 : 1;
    u8 fa3 : 1;
    u8 fa4 : 4;
    u8 fb;
    u8 fc : 1;
    u8 fc1 : 7;
    char padd[0x13 - 0xd];
    u8 f13;
    char pad14[2];
    u8 f16;
    u8 pad17;
    u8 f18;
    u8 pad19;
    u16 f1a;
    char f1c[4];
    int f20;
    char pad24[0xc];
    int f30;
    int f34;
    int f38;
    int f3c;
    char pad40[0x1c];
    char f5c[4];
    u8 f60;
    u8 f61;
    u8 pad62;
    u8 f63;
    u8 f64;
    char pad65[3];
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
};

struct Self {
    char pad0[0x11];
    u8 f11;
    bool f12;
    u8 pad13;
    int f14;
    int f18;
    int f1c;
};

struct Info {
    char pad[0x20];
    u8 f20;
    u8 f21;
};

extern "C" {
extern GGData** g_GameGlobal;
extern int g_muWifiInterfaceTask;
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
int getAssignedPlayerKind__19muWifiInterfaceTaskFi(int, int);
int getAssignedHomerunRule__19muWifiInterfaceTaskFv(int);
Info* getAssignedMeleeRule__19muWifiInterfaceTaskFv(int);
void fn_8010F960(u16, void*, void*, int);
void fn_1_3D2D8();
void fn_1_3A1A8(Self*);
void fn_1_39F9C(Self*);
void fn_1_39DF0(Self* self);
}

void fn_1_39DF0(Self* self) {
    GGData* gg = g_GameGlobal[2];
    int task = g_muWifiInterfaceTask;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(gg);
    self->f14 = 0;
    self->f18 = 0;
    self->f1c = 0;
    for (int i = 0; i < 4; i++) {
        if (getAssignedPlayerKind__19muWifiInterfaceTaskFi(task, i) != 3) {
            self->f18++;
        }
    }
    self->f11 = 0;
    if (self->f12 = getAssignedHomerunRule__19muWifiInterfaceTaskFv(task) == 0) {
        fn_1_3A1A8(self);
    } else {
        fn_1_39F9C(self);
    }
    gg->f8 = 0x12;
    gg->f1a = 0x34;
    gg->f13 = self->f12 != 0;
    gg->f9 = 1;
    gg->f20 = 600;
    gg->fc = 0;
    gg->f18 = 0;
    gg->f63 = self->f11;
    gg->f64 = self->f12;
    gg->f68 = self->f14;
    gg->f6c = self->f1c;
    gg->fa3 = 1;
    gg->f70 = 0;
    gg->f74 = 0;
    gg->f78 = 0;
    gg->f7c = 0;
    gg->f34 = 0;
    gg->f30 = 0;
    gg->f38 = 0;
    gg->f3c = 0;
    gg->f16 = 0;
    Info* info = getAssignedMeleeRule__19muWifiInterfaceTaskFv(task);
    gg->f60 = info->f20;
    gg->f61 = info->f21;
    fn_8010F960(gg->f1a, gg->f1c, gg->f5c, 0);
    scMemoryChange::resolveNetworkCharacter();
    fn_1_3D2D8();
}
}

// TODO: clean up, give variables real names
namespace jj_39F9C {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Wifi;

struct Flags {
    u8 top : 2;
    u8 enabled : 1;
    u8 bottom : 5;
};

struct Player {
    u8 character;
    u8 state;
    u8 playerId;
    u8 playerNo;
    s8 stock;
    u8 colorFile;
    u8 color;
    u8 controller;
    u8 startPoint;
    u8 pad9[2];
    u8 team;
    u16 name[6];
    u8 nameIndex;
    u8 pad19[3];
    Flags flags;
    u8 pad1D[3 + 0x3C];
};

struct Mode {
    u8 pad0[9];
    u8 flagTop : 3;
    u8 count : 3;
    u8 flagLow : 2;
    u8 flagsA_high : 7;
    u8 flagsA_low : 1;
    u8 padB[0x5D];
    int selection;
    int other;
    u8 pad70[0x28];
    Player players[4];
};

struct Global {
    u8 pad0[8];
    Mode* mode;
};

struct Scene {
    u8 pad0[0x14];
    int selection;
    int pad18;
    int other;
};

extern "C" {
extern Global* g_GameGlobal;
extern Wifi* g_muWifiInterfaceTask;

int getAssignedPlayerKind__19muWifiInterfaceTaskFi(Wifi*, int);
int fn_800CB4AC(Wifi*, int);
u8 fn_800CB568(Wifi*, int);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(unsigned int);
int getFighterColorFileNo__6muMenuFii(int, int);
int fn_800CB8F0(Wifi*, int);
int getAssignedPlayerContNum__19muWifiInterfaceTaskFi(Wifi*, int);
void getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(Wifi*, int, u16*, u8*);
int getPlayerArea__19muWifiInterfaceTaskFiPUc(Wifi*, int, int*);
void getAIDName__19muWifiInterfaceTaskFUlPw(Wifi*, int, u16*);

void fn_1_39F9C(Scene* self) {
    Mode* mode = g_GameGlobal->mode;
    Mode* cursor;
    u8* nameIndex;
    u16* name;
    Flags* flags;
    Wifi* wifi = g_muWifiInterfaceTask;
    int entries[4];
    int* next = entries;
    int tmp;

    int i = 0;
    do {
        if (getAssignedPlayerKind__19muWifiInterfaceTaskFi(wifi, i) != 3) {
            *next++ = i;
        }
        i++;
    } while (i < 4);

    unsigned int selected = entries[self->selection];
    cursor = mode;
    nameIndex = &mode->players[0].nameIndex;
    name = mode->players[0].name;
    flags = &mode->players[0].flags;

    int i2 = 0;
    do {
        cursor->players[0].state = getAssignedPlayerKind__19muWifiInterfaceTaskFi(wifi, i2);
        if (cursor->players[0].state == 0) {
            cursor->players[0].character = fn_800CB4AC(wifi, i2);
            cursor->players[0].team = i2;
            next = (int*)(u32)fn_800CB568(wifi, i2);
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(
                cursor->players[0].character);
            int file;

            if (kind == 0x28) {
                file = 0;
            } else {
                file = getFighterColorFileNo__6muMenuFii(kind, (int)next);
            }

            cursor->players[0].colorFile = file;
            cursor->players[0].color = fn_800CB568(wifi, i2);
            cursor->players[0].playerId = fn_800CB8F0(wifi, i2);
            cursor->players[0].startPoint = i2;
            cursor->players[0].controller = getAssignedPlayerContNum__19muWifiInterfaceTaskFi(wifi, i2);
            cursor->players[0].stock = -(i2 == selected);
            getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(wifi, fn_800CB8F0(wifi, i2), name, nameIndex);

            if (cursor->players[0].name[0] == 0) {
                int index = getPlayerArea__19muWifiInterfaceTaskFiPUc(wifi, fn_800CB8F0(wifi, i2), &tmp);
                getAIDName__19muWifiInterfaceTaskFUlPw(wifi, (u8)index, name);
            }

            if (cursor->players[0].name[0] == 0) {
                flags->enabled = 0;
            } else {
                flags->enabled = 1;
            }
        } else {
            cursor->players[0].startPoint = 0;
        }

        i2++;
        cursor = (Mode*)((u8*)cursor + sizeof(Player));
        nameIndex += sizeof(Player);
        name = (u16*)((u8*)name + sizeof(Player));
        flags = (Flags*)((u8*)flags + sizeof(Player));
    } while (i2 < 4);

    mode->selection = self->selection;
    mode->other = self->other;
    mode->count = 2;
}

// Sets up the four player slots from the wifi room (the practice room: every player is taken as it is).
void fn_1_3A1A8(Scene*) {
    u32 color;
    Mode* mode = g_GameGlobal->mode;
    Mode* cursor;
    u8* nameIndex;
    u16* name;
    Flags* flags;
    Wifi* wifi = g_muWifiInterfaceTask;
    int i = 0;
    int tmp;

    cursor = mode;
    nameIndex = &mode->players[0].nameIndex;
    name = mode->players[0].name;
    flags = &mode->players[0].flags;

    do {
        cursor->players[0].state = getAssignedPlayerKind__19muWifiInterfaceTaskFi(wifi, i);
        if (cursor->players[0].state == 0) {
            cursor->players[0].character = fn_800CB4AC(wifi, i);
            cursor->players[0].team = 0;
            color = fn_800CB568(wifi, i);
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(cursor->players[0].character);
            int file;

            if (kind == 0x28) {
                file = 0;
            } else {
                file = getFighterColorFileNo__6muMenuFii(kind, color);
            }

            cursor->players[0].colorFile = file;
            cursor->players[0].color = fn_800CB568(wifi, i);
            cursor->players[0].playerId = fn_800CB8F0(wifi, i);
            cursor->players[0].startPoint = i;
            cursor->players[0].controller = getAssignedPlayerContNum__19muWifiInterfaceTaskFi(wifi, i);
            cursor->players[0].stock = -1;
            getLocalPlayersOnamae__19muWifiInterfaceTaskFiPwPUc(wifi, fn_800CB8F0(wifi, i), name, nameIndex);

            if (cursor->players[0].name[0] == 0) {
                int index = getPlayerArea__19muWifiInterfaceTaskFiPUc(wifi, fn_800CB8F0(wifi, i), &tmp);
                getAIDName__19muWifiInterfaceTaskFUlPw(wifi, (u8)index, name);
            }

            if (cursor->players[0].name[0] == 0) {
                flags->enabled = 0;
            } else {
                flags->enabled = 1;
            }
        } else {
            cursor->players[0].startPoint = 0;
        }

        i++;
        cursor = (Mode*)((u8*)cursor + sizeof(Player));
        nameIndex += sizeof(Player);
        name = (u16*)((u8*)name + sizeof(Player));
        flags = (Flags*)((u8*)flags + sizeof(Player));
    } while (i < 4);

    mode->flagsA_low = 0;
    mode->count = 3;
}
}
}

