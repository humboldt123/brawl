#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <mu/menu.h>
#include <sq/sq_lib.h>
#include <sq/sq_training.h>
#include <sr/sr_common.h>
#include <types.h>


sqTraining* sqTraining::create() {
    return new (Heaps::GlobalMode) sqTraining("sqTraining");
}

void sqTraining::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        unk8 = 0xa;
    } else {
        unk8 = 0;
        g_GameGlobal->initSelCharData();
    }
}

void sqTraining::exit() { }

// TODO: clean up, give variables real names
namespace jj_35FBC {

struct PInit {
    u8 m_characterKind;       // 0x00
    u8 m_state;               // 0x01
    u8 m_playerId;            // 0x02
    u8 m_playerNo;            // 0x03
    s8 m_stockCount;          // 0x04
    s8 m_colorFileNo;         // 0x05
    s8 m_colorNo;             // 0x06
    s8 m_controllerNo;        // 0x07
    s8 m_startPointIdx;       // 0x08
    char _0x9[0x02];          // 0x09
    s8 m_teamNo;              // 0x0B
    wchar_t m_name[5];        // 0x0c
    u16 m_0x16;               // 0x16
    u8 m_nameIndex;           // 0x18
    char _0x17;               // 0x19
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool m_isNoVoice : 1;     // 0x1a
    bool : 1;
    bool : 1;
    bool : 1;
    bool m_isMetal : 1;
    bool : 1;
    bool m_isSpycloak : 1;
    bool : 1;
    bool : 1;                 // 0x1b
    bool m_isStamina : 1;
    bool : 1;
    bool : 1;
    bool m_isRebirthXlu : 1;
    bool m_isRabbitCap : 1;
    bool m_isFlower : 1;
    bool m_isCurry : 1;
    bool m_isReflector : 1;   // 0x1c
    char _0x1D[1];            // 0x1d
    u8 m_cpuType;             // 0x1e
    u8 m_cpuRank;             // 0x1f
    u16 m_0x20;               // 0x20
    u16 m_startDamage;        // 0x22
    u16 m_hitPointMax;        // 0x24
    u16 m_0x26;               // 0x26
    u16 m_glowAttack;         // 0x28
    u16 m_glowDefense;        // 0x2a
    float m_attackRatio;      // 0x2c
    float m_damageRatio;      // 0x30
    float m_attackReactionMul;// 0x34
    float m_damageReactionMul;// 0x38
    char _0x3C[0x04];         // 0x3c
    float m_scale;            // 0x40
    float m_visibilityScale;  // 0x44
    float m_gravity;          // 0x48
    u8 m_0x4C;                // 0x4c
    s32 m_0x50[3];            // 0x50
};

extern "C" {
extern const char lbl_1_data_8890[];
void setNextScene__14gfSceneManagerFv(gfSceneManager* mgr, const char* name, int arg);
void setNextSequence__14gfSceneManagerFv(gfSceneManager* mgr, const char* name, int arg);
void fn_1_3D2D8();
void fn_1_363F4(char* self, int arg);
s32 gmGetMenuDecisionPad__Fv(GameGlobal* gg);
void gmAddSingleTimeAll__FUlUl(u32 arg0, s32 arg1);
}

extern "C" void fn_1_35FBC(char* self) {
    const char* str = lbl_1_data_8890;
    char* p;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int cont = 1;
    while (cont) {
        cont = 0;
        switch (*(u32*)(self + 8)) {
        default:
            *(int*)(self + 8) = 0;
            cont = 1;
            break;
        case 0:
            *(int*)(self + 8) = 1;
            cont = 1;
            *(int*)(self + 0xc) = 3;
            *(u8*)(self + 0x10) = 0xd;
            break;
        case 1:
            setNextScene__14gfSceneManagerFv(mgr, str + 0xc, *(u8*)(self + 0x10));
            *(int*)(self + 8) = 2;
            break;
        case 2:
            cont = 1;
            *(int*)(self + 8) = *(int*)(self + 0xc);
            break;
        case 3: {
            fn_1_3D2D8();
            setNextScene__14gfSceneManagerFv(mgr, str + 0x1c, 0);
            *(u8*)((char*)g_GameGlobal->m_selCharData + 8) = 0;
            *(u8*)((char*)g_GameGlobal->m_selCharData + 4) = 0xa;
            p = (char*)g_GameGlobal->m_selCharData;
            *p = gmGetMenuDecisionPad__Fv(g_GameGlobal) + 1;
            *(int*)(self + 8) = 4;
            break;
        }
        case 4:
            switch (mgr->unk1) {
            case 0:
                *(int*)(self + 8) = 0xb;
                break;
            case 1:
                *(int*)(self + 8) = 5;
                break;
            }
            cont = 1;
            break;
        case 5:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x30, 0);
            *(u8*)((char*)g_GameGlobal->m_selCharData + 4) = 0xa;
            *(int*)(self + 8) = 6;
            break;
        case 6: {
            int v = mgr->unk1;
            switch (v) {
            case 0:
                *(int*)(self + 8) = 3;
                break;
            case 1:
            case 3: {
                int a = 0;
                if (v == 3) {
                    a = 0x35;
                }
                *(int*)(self + 8) = 1;
                *(int*)(self + 0xc) = 7;
                *(u8*)(self + 0x10) = 0;
                fn_1_363F4(self, a);
                break;
            }
            }
            cont = 1;
            break;
        }
        case 7:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x40, 0);
            *(int*)(self + 8) = 8;
            break;
        case 8: {
            gmAddSingleTimeAll__FUlUl(*(u32*)((char*)g_GameGlobal->m_resultInfo + 0x1384) / 60,
                        (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0xf5) == 1) ? 1 : 2);
            cont = 1;
            *(int*)(self + 8) = 9;
            break;
        }
        case 9: {
            PInit* dst = *(PInit**)((char*)g_GameGlobal + 0xc);
            *dst = *(PInit*)((char*)g_GameGlobal->m_modeMelee + 0x98);
            *(s32*)((char*)g_GameGlobal->m_setRule + 0x24) = (s32)(*(u8*)((char*)g_GameGlobal->m_selCharData + 0xbf) - 1);
            setNextSequence__14gfSceneManagerFv(mgr, str + 0x48, 0x15);
            *(int*)(self + 8) = 0xa;
            break;
        }
        case 10:
            *(int*)(self + 8) = 1;
            cont = 1;
            *(int*)(self + 0xc) = 3;
            *(u8*)(self + 0x10) = 0xd;
            break;
        case 11:
            setNextSequence__14gfSceneManagerFv(mgr, str + 0x58, 0xc);
            *(int*)(self + 8) = 0xc;
            break;
        }
    }
}

extern "C" {
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void fn_80055760(u16, u8);
u32* gmGetItemSwitchData_NormalStage__Fi(u16);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
s8 getFighterColorFileNo__6muMenuFii(int, int);
void fn_8010F960(u16, void*, void*, int);
}

// The bytes 8..0x13 of the melee data that the training mode clears.
struct MeleeRuleFlags {
    u8 pad0[8];
    u8 mode : 6, low : 2;                  // 0x08
    u8 rule : 3, count : 3, flagsE : 1, restB : 1; // 0x09
    u8 flagsA : 1, restC : 7;              // 0x0A
    u8 restD : 5, flagsB : 1, restE : 2;   // 0x0B
    u8 flagsC : 1, restF : 7;              // 0x0C
    u8 restG : 2, flagsD : 1, restH : 5;   // 0x0D
};

// Sets the melee data up for the training mode: the stage (0 takes the one that was chosen), the item switches
// without the items the mode takes away, the two fighters of the player and the two computer fighters.
// TODO(match): about 92% (permuter run for 8 minutes found nothing safe). The original keeps the melee data in r29, the
// select data in r28, the record in r30 and a hoisted zero in r31; ours puts them in r30, r29, r31 and r23.
extern "C" void fn_1_363F4(char* self, int stage) {
    u8* fighter;
    u8* obj = (u8*)g_GameGlobal->m_modeMelee;
    u8* sel = (u8*)g_GameGlobal->m_selCharData;
    u8* stg = (u8*)g_GameGlobal->m_selStageData;
    u8* rec;
    rec = (u8*)g_GameGlobal->getGlobalRecordMenuDatap();
    MeleeRuleFlags* flags;
    flags = (MeleeRuleFlags*)obj;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(obj);
    flags->mode = 13;
    flags->rule = 0;
    obj[0x13] = 1;
    flags->flagsE = 0;
    *(s32*)(obj + 0x20) = 0;
    flags->flagsA = 0;
    obj[0x1c] = 0;
    flags->flagsC = 0;
    flags->flagsB = 0;
    flags->flagsD = 0;
    u16 chosen;
    obj[0x18] = 0xf;
    if (stage == 0) {
        chosen = *(u16*)(stg + 0x22);
    } else {
        *(s16*)(obj + 0x1a) = stage;
        chosen = stage;
    }
    *(s16*)(obj + 0x1a) = chosen;
    fn_80055760(chosen, stg[0x24]);
    u32* items = gmGetItemSwitchData_NormalStage__Fi(*(u16*)(obj + 0x1a));
    items[2] &= ~0x800;
    items[2] &= ~0x200000;
    items[2] &= ~0x2;
    items[2] &= ~0x20000;
    items[0] &= ~0xE0000;
    *(u64*)(obj + 0x30) = *(u64*)items;
    *(u32*)(obj + 0x38) = items[2];
    *(u32*)(obj + 0x3c) = items[3];
    *(u64*)(obj + 0x30) &= *(u64*)(rec + 8);
    obj[0x16] = 0;
    u8* src = sel;
    u8* dst = obj;
    for (int i = 0; i < 2; i++) {
        if (src[0xb9] != 3) {
            dst[0x99] = src[0xb9];
            int fighter = src[0xb8];
            dst[0x98] = fighter;
            dst[0xa3] = i;
            u8 costume = src[0xbd];
            int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(fighter);
            s8 file;
            if (kind == 0x28) {
                file = 0;
            } else {
                file = getFighterColorFileNo__6muMenuFii(kind, costume);
            }
            dst[0x9d] = file;
            dst[0x9e] = src[0xbd];
            dst[0xb6] = 1;
            if (dst[0x99] == 1) {
                dst[0x9f] = 0;
            }
        } else {
            dst[0x99] = 3;
        }
        src += 0x5c;
        dst += 0x5c;
    }
    obj[0x151] = 1;
    obj[0x150] = obj[0xf4];
    obj[0x15b] = obj[0xff];
    obj[0x155] = obj[0xf9];
    obj[0x156] = obj[0xfa];
    obj[0x168] = sel[0x188];
    obj[0x157] = 0;
    obj[0x152] = 2;
    obj[0x16e] = 1;
    obj[0x16f] = obj[0x113];
    obj[0x15b] = 1;
    obj[0x1ad] = 1;
    obj[0x1ac] = obj[0xf4];
    obj[0x1b7] = obj[0xff];
    obj[0x1b1] = obj[0xf9];
    obj[0x1b2] = obj[0xfa];
    obj[0x1c4] = sel[0x1e4];
    obj[0x1b3] = 0;
    obj[0x1ae] = 3;
    obj[0x1ca] = 1;
    obj[0x1cb] = obj[0x113];
    obj[0x1b7] = 1;
    fighter = obj + 0xb8;
    for (int i = 2; i < 4; i++) {
        fighter[0x9e] = sqGetPatchInfoColor((gmCharacterKind)fighter[0x98], fighter[0x9e], i);
        int color = fighter[0x9e];
        int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(fighter[0x98]);
        fighter[0x9d] = kind == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(kind, color);
        fighter += 0x5c;
    }
    obj[0x151] = 3;
    obj[0x1ad] = 3;
    flags->count = 2;
    fn_8010F960(*(u16*)(obj + 0x1a), obj + 0x1c, obj + 0x5c, 0);
}
}
