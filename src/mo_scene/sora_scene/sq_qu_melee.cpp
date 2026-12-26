#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gm/gm_result_info.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_qu_melee.h>
#include <sr/sr_common.h>
#include <types.h>


static u8 s_handicap;

sqQuMelee* sqQuMelee::create() {
    return new (Heaps::GlobalMode) sqQuMelee("sqQuMelee");
}

void sqQuMelee::start() {
    m_state = 0;
    m_savedAppFlag = g_gfApplication->unk110[0] != 0;
    g_GameGlobal->initSelCharData();
    s_handicap = g_GameGlobal->m_setRule->m_handicap;
    g_GameGlobal->m_setRule->m_handicap = 0;
}

void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" void fn_1_3D2D8();
extern "C" void fn_1_24860(void*, int);

// The sequence of the quick melee ("Quick Melee" of the Wi-Fi rules menu): rule, entry, character and stage select,
// the melee itself and the result.
void sqQuMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();

    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            g_gfApplication->unk110[0] = 0;
            m_state = 1;
            m_nextState = 3;
            m_sceneArg = 0;
            m_memoryLayout = 2;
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
        case 3:
            mgr->setNextScene("scQMSetting", m_sceneArg);
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 0: m_state = 18; break;
            case 1: m_state = 5; m_sceneArg = 0; break;
            }
            repeat = 1;
            break;
        case 5:
            mgr->setNextScene("scQMEntry", m_sceneArg);
            m_state = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 0: m_state = 3; m_sceneArg = 1; break;
            case 1: m_state = 7; break;
            }
            repeat = 1;
            break;
        case 7:
            ((char*)g_GameGlobal->m_selCharData)[3] = ((char*)g_GameGlobal->m_tournamentData)[2];
            ((char*)g_GameGlobal->m_selCharData)[4] = 1;
            ((char*)g_GameGlobal->m_selCharData)[8] = 0;
            m_state = 1;
            m_nextState = 8;
            m_memoryLayout = 13;
            repeat = 1;
            break;
        case 8:
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            m_state = 9;
            break;
        case 9:
            switch (mgr->unk1) {
            case 0:
                m_state = 5;
                m_sceneArg = ((unsigned char*)g_GameGlobal->m_selCharData)[5] + 2;
                break;
            case 1:
                m_state = 10;
                ((char*)g_GameGlobal->m_tournamentData)[2] = ((char*)g_GameGlobal->m_selCharData)[3];
                break;
            }
            repeat = 1;
            break;
        case 10:
            mgr->setNextScene("scSelStage", 0);
            ((char*)g_GameGlobal->m_selCharData)[4] = 1;
            m_state = 11;
            break;
        case 11:
            switch (mgr->unk1) {
            case 0:
                ((char*)g_GameGlobal->m_selCharData)[3] = ((char*)g_GameGlobal->m_tournamentData)[2];
                ((char*)g_GameGlobal->m_selCharData)[4] = 1;
                ((char*)g_GameGlobal->m_selCharData)[8] = 0;
                m_state = 8;
                break;
            case 1:
            case 3: {
                int val = 0;
                if (mgr->unk1 == 3) val = 0x35;
                m_state = 12;
                fn_1_24860(this, val);
                break;
            }
            case 2: break;
            }
            repeat = 1;
            break;
        case 12:
            m_state = 1;
            repeat = 1;
            m_nextState = 13;
            m_memoryLayout = 0;
            break;
        case 13:
            g_gfApplication->unk110[0] = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 14;
            break;
        case 14:
            m_state = 15;
            repeat = 1;
            g_gfApplication->unk110[0] = 0;
            break;
        case 15: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            melee->m_meleeInitData.m_gameMode = 32;
            melee->m_meleeInitData.m_stageKind = 40;
            melee->m_meleeInitData.m_timeLimitFrames = 0;
            melee->m_meleeInitData.m_itemFrequency = 0;
            if (melee->m_meleeInitData.m_gameRule == 1) {
                result->m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            gmMeleeDest(false, false);
            m_state = 1;
            repeat = 1;
            m_nextState = 16;
            m_memoryLayout = 3;
            break;
        }
        case 16:
            mgr->setNextScene("scVsResult", 0);
            m_state = 17;
            break;
        case 17:
            m_state = 1;
            repeat = 1;
            m_nextState = 5;
            m_sceneArg = 1;
            m_memoryLayout = 2;
            break;
        case 18:
            g_GameGlobal->m_setRule->m_handicap = s_handicap;
            mgr->setNextSequence("sqPrizeCheck", 5);
            m_state = 19;
            break;
        }
    }
}

void sqQuMelee::exit() {
    g_gfApplication->unk110[0] = m_savedAppFlag;
}

// TODO: clean up, give variables real names
namespace jj_24860 {
extern "C" {
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(void*);
void fn_80055760(u16,u8);
u8* gmGetItemSwitchData_NormalStage__Fi(u16);
void fn_8010F960(u16,void*,void*,int);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
s8 getFighterColorFileNo__6muMenuFii(int,int);
}
struct Flags { u8 pad[8]; u8 mode:6, low:2; u8 rule:3, count:3, rest:2; };
extern "C" void fn_1_24860(void*, s32 arg) {
 u8 *obj=(u8*)g_GameGlobal->m_modeMelee;
 u8 *src=(u8*)g_GameGlobal->m_selCharData;
 u8 *sel=(u8*)g_GameGlobal->m_selStageData;
 u8 *rec=(u8*)g_GameGlobal->getGlobalRecordMenuDatap();
 gmInitGlobalModeMelee__FP17gmGlobalModeMelee(obj); gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(obj);
 ((Flags*)obj)->mode=0;
 ((Flags*)obj)->rule=((u8*)g_GameGlobal->m_setRule)[2];
 if(arg==0) arg=*(u16*)(sel+0x22);
 *(s16*)(obj+0x1a)=arg;
 fn_80055760((u16)arg,sel[0x24]);
 u8 *p=gmGetItemSwitchData_NormalStage__Fi(*(u16*)(obj+0x1a));
 *(u64*)(obj+0x30)=*(u64*)p;
 *(s32*)(obj+0x38)=*(s32*)(p+8);
 *(s32*)(obj+0x3c)=*(s32*)(p+12);
 *(u64*)(obj+0x30)&=*(u64*)(rec+8);
 obj[0x16]=rec[0];
 ((Flags*)obj)->count=0;
 u16 zero=0;
 s8 *dst=(s8*)obj;
 int i=0;
 do {
  if(src[0xb9]!=3) {
   int kind=src[0xb8];
   dst[0x98]=kind;
   dst[0x99]=src[0xb9];
   dst[0xa3]=src[0xc3];
   u8 tmp=src[0xbd];
   int m=exchangeGmCharacterKind2MuSelchkind__6muMenuFi(kind);
   s8 v;
   if(m==0x28) v=0; else v=getFighterColorFileNo__6muMenuFii(m,tmp);
   dst[0x9d]=v;
   dst[0x9e]=src[0xbd];
   dst[0xb0]=src[0xd0];
   dst[0x9f]=src[0xbf];
   dst[0x9a]=i;
   dst[0xa0]=((Flags*)obj)->count;
   dst[0x9c]=-1;
   *(u16*)(dst+0xba)=zero;
   if(((Flags*)obj)->rule==1) dst[0x9c]=((u8*)g_GameGlobal->m_setRule)[4];
   ((Flags*)obj)->count++;
  }
  i++;
  src+=0x5c;
  dst+=0x5c;
 } while(i<4);
 fn_8010F960(*(u16*)(obj+0x1a),obj+0x1c,obj+0x5c,0);
}
}

