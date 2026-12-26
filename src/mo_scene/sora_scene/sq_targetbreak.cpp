#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_targetbreak.h>
#include <sr/sr_common.h>
#include <types.h>


sqTargetBreak* sqTargetBreak::create() {
    return new (Heaps::GlobalMode) sqTargetBreak("sqTargetBreak");
}

void sqTargetBreak::start() {
    m_sceneArg = gfSceneManager::getInstance()->unk31C;
    if (m_sceneArg == 0xff) {
        m_state = 9;
        m_sceneArg = 0;
    } else {
        m_state = 0;
        g_GameGlobal->initSelCharData();
        m_savedAppFlag = g_gfApplication->unk110[0] != 0;
    }
    m_restartFlag = 0;
}

extern "C" void fn_1_3D2D8();
extern "C" void fn_1_347F0(void*);
extern "C" int gmGetMenuDecisionPad__Fv();
extern "C" void gmAddSingleTimeAll__FUlUl(unsigned int, int);
extern "C" unsigned int gmCheckTargetBreakHideElement__Fv();
struct SixShorts { unsigned short a[6]; };
struct ThreeWords { int a[3]; };

// The sequence of Target Smash!!: memory change, character select, the stage (level) and the result; after a finished
// level the player may go on with the next one.
void sqTargetBreak::setNext() {
    char* p;
    gfSceneManager* mgr = gfSceneManager::getInstance();

    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
            repeat = 1;
            break;
        case 0:
            g_gfApplication->unk110[0] = 0;
            m_state = 1;
            m_nextState = 3;
            m_memoryLayout = 13;
            repeat = 1;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 2;
            break;
        case 2:
            repeat = 1;
            m_state = m_nextState;
            break;
        case 3: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            (((char*)g_GameGlobal->m_selCharData))[8] = 1;
            (((char*)g_GameGlobal->m_selCharData))[4] = 7;
            p = ((char*)g_GameGlobal->m_selCharData);
            p[0] = gmGetMenuDecisionPad__Fv() + 1;
            m_savedPad = gmGetMenuDecisionPad__Fv();
            m_state = 4;
            break;
        }
        case 4:
            switch (mgr->unk1) {
            case 0: m_state = 10; break;
            case 1: m_state = 5; break;
            }
            repeat = 1;
            break;
        case 5:
            fn_1_347F0(this);
            m_state = 1;
            repeat = 1;
            m_nextState = 6;
            m_memoryLayout = 0;
            break;
        case 6:
            g_gfApplication->unk110[0] = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 7;
            break;
        case 7: {
            g_gfApplication->unk110[0] = 0;
            gmAddSingleTimeAll__FUlUl(*(unsigned int*)(((char*)g_GameGlobal->m_resultInfo) + 0x1384) / 60,
                (*(unsigned char*)(((char*)g_GameGlobal->m_modeMelee) + 9) >> 2) & 7);
            switch (mgr->unk1) {
            case 2:
                m_restartFlag = 1;
                repeat = 1;
                m_state = 5;
                break;
            default:
                m_state = 1;
                repeat = 1;
                m_nextState = 8;
                m_memoryLayout = 13;
                break;
            }
            break;
        }
        case 8: {
            if (*(unsigned char*)(((char*)g_GameGlobal->m_resultInfo) + 0x1378) == 5 &&
                gmCheckTargetBreakHideElement__Fv() == 1) {
                char* dst = ((char*)g_GameGlobal->unkC);
                char* src = ((char*)g_GameGlobal->m_modeMelee) +
                    (((*(unsigned char*)(((char*)g_GameGlobal->m_resultInfo) + 0x1f) - 1) == 0) * 0x5c);
                dst[0x00] = src[0x98];
                dst[0x01] = src[0x99];
                dst[0x02] = src[0x9a];
                dst[0x03] = src[0x9b];
                dst[0x04] = src[0x9c];
                dst[0x05] = src[0x9d];
                dst[0x06] = src[0x9e];
                dst[0x07] = src[0x9f];
                dst[0x08] = src[0xa0];
                dst[0x09] = src[0xa1];
                dst[0x0a] = src[0xa2];
                dst[0x0b] = src[0xa3];
                *(SixShorts*)(dst + 0x0c) = *(SixShorts*)(src + 0xa4);
                dst[0x18] = src[0xb0];
                dst[0x19] = src[0xb1];
                dst[0x1a] = src[0xb2];
                dst[0x1b] = src[0xb3];
                dst[0x1c] = src[0xb4];
                dst[0x1d] = src[0xb5];
                dst[0x1e] = src[0xb6];
                dst[0x1f] = src[0xb7];
                *(unsigned short*)(dst + 0x20) = *(unsigned short*)(src + 0xb8);
                *(unsigned short*)(dst + 0x22) = *(unsigned short*)(src + 0xba);
                *(unsigned short*)(dst + 0x24) = *(unsigned short*)(src + 0xbc);
                *(unsigned short*)(dst + 0x26) = *(unsigned short*)(src + 0xbe);
                *(unsigned short*)(dst + 0x28) = *(unsigned short*)(src + 0xc0);
                *(unsigned short*)(dst + 0x2a) = *(unsigned short*)(src + 0xc2);
                *(float*)(dst + 0x2c) = *(float*)(src + 0xc4);
                *(float*)(dst + 0x30) = *(float*)(src + 0xc8);
                *(float*)(dst + 0x34) = *(float*)(src + 0xcc);
                *(float*)(dst + 0x38) = *(float*)(src + 0xd0);
                dst[0x3c] = src[0xd4];
                dst[0x3d] = src[0xd5];
                dst[0x3e] = src[0xd6];
                dst[0x3f] = src[0xd7];
                *(float*)(dst + 0x40) = *(float*)(src + 0xd8);
                *(float*)(dst + 0x44) = *(float*)(src + 0xdc);
                *(float*)(dst + 0x48) = *(float*)(src + 0xe0);
                dst[0x4c] = src[0xe4];
                *(ThreeWords*)(dst + 0x50) = *(ThreeWords*)(src + 0xe8);
                *(int*)(((char*)g_GameGlobal->m_setRule) + 0x24) =
                    (int)(*(unsigned char*)(src + 0x9f) - 1);
            }
            mgr->setNextSequence("sqPrizeCheck", 0x10);
            break;
        }
        case 9:
            *(int*)(((char*)g_GameGlobal->m_setRule) + 0x24) = m_savedPad;
            m_state = 1;
            repeat = 1;
            m_nextState = 3;
            m_memoryLayout = 13;
            break;
        case 10:
            g_gfApplication->unk110[0] = m_savedAppFlag;
            mgr->setNextSequence("sqMenuMain", 9);
            m_state = 11;
            break;
        }
    }
}

void sqTargetBreak::exit() { }


// TODO: clean up, give variables real names
namespace jj_347F0 {
struct Mode {
    char pad[8];
    u8 f8 : 6; u8 f8b : 2;
    u8 f9a : 3; u8 f9cnt : 3; u8 f9b : 1; u8 f9c : 1;
    u8 fa0 : 1; u8 fa1 : 5; u8 fa2 : 1; u8 fa3 : 1;
    u8 fb0 : 5; u8 fb1 : 1; u8 fb2 : 2;
    u8 fc0 : 1; u8 fc1 : 6; u8 fc2 : 1;
    u8 pad0d;
    u8 fe0 : 3; u8 fe1 : 5;
    char pad0f[4];
    u8 f13; u8 f14; u8 pad15; u8 f16; u8 pad17[2];
    u16 f1a; u8 f1c; char pad1d[3];
    int f20; char pad24[12];
    int f30; int f34; int f38; int f3c;
};
struct Sel {
    char pad[0x2e];
    u8 e0 : 3; u8 e1 : 5;
};

extern "C" {
struct GG { int a; int b; Mode* mode; int c; Sel* sel; };
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void sqWriteMetamorphosisHumanFighter__Fv();
void fn_8010F960(u16, void*, void*, int);
extern GG* g_GameGlobal;

void fn_1_347F0(void* arg0) {
    Mode* self = g_GameGlobal->mode;
    Sel* input = g_GameGlobal->sel;
    u8* q = (u8*)input;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(self);
    self->f8 = 8;
    self->f9a = 1;
    self->f13 = 0;
    self->fe0 = 0;
    self->fc2 = 1;
    self->fa0 = 1;
    self->f20 = 0;
    self->f9b = 0; self->f9c = 1;
    self->fa3 = 0; self->fa2 = 1;
    self->fc0 = 0;
    self->fb1 = 0;
    self->f16 = 0;
    self->f34 = 0; self->f30 = 0; self->f38 = 0; self->f3c = 0;
    self->f1a = 0x38;
    self->f1c = input->e0;
    self->fe0 = input->e0;
    self->f14 = 3;
    u8* p = (u8*)self;
    int count = 0;
    int n = 0;
    do {
        if (q[0xB9] == 0) {
            p[0x99] = 0;
            u8 k = q[0xB8];
            p[0x98] = k;
            p[0x9C] = 1;
            p[0xA3] = 0;
            int color = q[0xBD];
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(k);
            p[0x9D] = kind == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(kind, color);
            ++count;
            p[0x9E] = q[0xBD];
            p[0xB0] = q[0xD0];
            p[0x9F] = q[0xBF];
            p[0x9A] = n;
        } else {
            p[0x99] = 3;
        }
        ++n;
        q += 0x5C;
        p += 0x5C;
    } while (n < 2);
    self->f9cnt = count;
    ((u8*)self)[0x151] = 3;
    ((u8*)self)[0x1AD] = 3;
    if (((u8*)arg0)[0x19]) {
        ((u8*)arg0)[0x19] = 0;
        sqWriteMetamorphosisHumanFighter__Fv();
    }
    fn_8010F960(self->f1a, (u8*)self + 0x1c, (u8*)self + 0x5c, 0);
}
}
}

