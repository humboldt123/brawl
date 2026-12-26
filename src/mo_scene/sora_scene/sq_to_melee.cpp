#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <sq/sq_to_melee.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gf/gf_application.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <sc/sc_sel_stage.h>
#include <string.h>

// The two bss objects of the unit.
// HYPOTHESIS: s_selectFlag is set when the select screen ended with its second exit (mgr->unk1 == 3); it is also
// stored in the tournament data (+0x50A) and read again by fn_1_23270 (stage 0x35 instead of the chosen one).
static u8 s_selectFlag;
static scSelStage* s_selStage; // the stage select scene, found by start
sqToMelee* sqToMelee::create() {
    return new (Heaps::GlobalMode) sqToMelee("sqToMelee");
}

void sqToMelee::start() {
    m_state = 0;
    m_savedAppFlag = g_gfApplication->unk110Value != 0;
    g_GameGlobal->initSelCharData();
    scSelStage* scene = static_cast<scSelStage*>(gfSceneManager::getInstance()->searchScene("scSelStage"));
    s_selStage = scene;
    scene->unk3B0 = 0;
    memset(scene->unk3B8, 0, sizeof(scene->unk3B8));
    scene->unk440 = 0;
    scene->unk438 = 0;
    g_GameGlobal->m_tournamentData->unk509 = 0;
}


void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" void fn_1_23270(void*);

// The sequence of the tournament (and of the other team melee variants): rule, entry, stage select and the melee itself.
void sqToMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            g_gfApplication->unk110Value = 0;
            m_state = 1;
            repeat = 1;
            m_nextState = 3;
            m_sceneArg = 0;
            m_memoryLayout = 13;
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
            mgr->setNextScene("scTourRule", m_sceneArg);
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 0: m_state = 19; break;
            case 1: m_state = 5; break;
            case 2: m_state = 7; break;
            }
            repeat = 1;
            break;
        case 5:
            mgr->setNextScene("scSelStage", 0);
            *((unsigned char*)g_GameGlobal->m_selCharData + 4) = 3;
            *(unsigned char*)((u8*)s_selStage + 0x448) = 1;
            *(int*)((u8*)s_selStage + 0x444) = 0;
            m_state = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 0:
                m_state = 3;
                m_sceneArg = 1;
                break;
            case 1:
            case 3: {
                int flag = mgr->unk1 == 3;
                s_selectFlag = flag;
                *((unsigned char*)g_GameGlobal->m_tournamentData + 0x50a) = flag;
                m_state = 3;
                m_sceneArg = 2;
                break;
            }
            }
            repeat = 1;
            break;
        case 7:
            m_state = 8;
            repeat = 1;
            m_sceneArg = 0;
            break;
        case 8:
            mgr->setNextScene("scTourEntry", m_sceneArg);
            m_state = 9;
            break;
        case 9:
            switch (mgr->unk1) {
            case 0:
                switch (*((unsigned char*)g_GameGlobal->m_tournamentData + 5)) {
                case 0:
                    m_state = 10;
                    *(int*)((u8*)s_selStage + 0x444) = 1;
                    break;
                case 1: {
                    unsigned char* p = (unsigned char*)g_GameGlobal->m_selCharData;
                    int missing = 0;
                    if (p[0xb9] == 0) missing = 1;
                    else if (p[0x115] == 0) missing = 1;
                    else if (p[0x171] == 0) missing = 1;
                    else if (p[0x1cd] == 0) missing = 1;
                    if (missing == 0) {
                        m_state = 10;
                        *(int*)((u8*)s_selStage + 0x444) = 1;
                    } else {
                        m_state = 10;
                        *(int*)((u8*)s_selStage + 0x444) = 0;
                    }
                    break;
                }
                case 2:
                    m_state = 13;
                    *(int*)((u8*)s_selStage + 0x444) = 0;
                    break;
                }
                break;
            case 2:
                m_state = 3;
                m_sceneArg = 3;
                break;
            case 1:
                m_state = 3;
                m_sceneArg = 2;
                break;
            case 3:
                m_state = 19;
                break;
            }
            repeat = 1;
            break;
        case 10:
            repeat = 1;
            m_state = 11;
            break;
        case 11:
            mgr->setNextScene("scSelStage", 0);
            *((unsigned char*)g_GameGlobal->m_selCharData + 4) = 3;
            *(unsigned char*)((u8*)s_selStage + 0x448) = 0;
            m_state = 12;
            break;
        case 12:
            switch (mgr->unk1) {
            case 0:
                *(short*)((char*)g_GameGlobal->m_selStageData + 0x22) = 1;
            case 1:
            case 3: {
                int flag = mgr->unk1 == 3;
                s_selectFlag = flag;
                *((unsigned char*)g_GameGlobal->m_tournamentData + 0x50a) = flag;
                m_state = 13;
                break;
            }
            }
            repeat = 1;
            break;
        case 13:
            fn_1_23270(this);
            m_state = 1;
            repeat = 1;
            m_nextState = 14;
            m_memoryLayout = 0;
            break;
        case 14:
            g_gfApplication->unk110Value = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 15;
            break;
        case 15:
            repeat = 1;
            g_gfApplication->unk110Value = 0;
            m_state = 16;
            break;
        case 16: {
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
            m_nextState = 17;
            m_memoryLayout = 3;
            break;
        }
        case 17:
            mgr->setNextScene("scVsResult", 0);
            m_state = 18;
            break;
        case 18:
            m_state = 1;
            repeat = 1;
            m_nextState = 8;
            m_sceneArg = 1;
            m_memoryLayout = 13;
            break;
        case 19:
            g_gfApplication->unk110Value = m_savedAppFlag;
            mgr->setNextSequence("sqPrizeCheck", 4);
            *(unsigned char*)((u8*)s_selStage + 0x448) = 1;
            *(int*)((u8*)s_selStage + 0x444) = 0;
            { u8* p = (u8*)s_selStage;
            *(int*)(p + 0x35c) = -1;
            *(int*)(p + 0x360) = 0xf0; }
            m_state = 20;
            break;
        }
    }
}

void sqToMelee::exit() { }

// TODO: clean up, give variables real names
namespace jj_23270 {
extern "C" {
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(void*);
void fn_80055760(u32, s32);
gmItSwitch* gmGetItemSwitchData_NormalStage__Fi(u32);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void fn_8010F960(u16, void*, void*, int);
}
struct SwitchData { u64 item; u32 pokemon; u32 assist; };
struct ModeData {
 u8 pad0[8]; u8 gameMode:6; u8 modeRest:2;
 u8 rule:3; u8 count:3; u8 rest:2;
 u8 padA[9]; u8 teams; u8 pad14[2]; u8 frequency; u8 pad17[3]; u16 stage;
 u8 pad1C[0x14]; SwitchData switches; u8 pad40[0x58];
 struct Player { u8 kind, state, id, no; s8 stocks; u8 file, color, controller, start; u8 pad9[2]; u8 team; u8 padC[0x16]; u16 value; u8 pad24[0x38]; } players[4];
};
struct SelectData { u8 pad0[0x33]; u8 teams; u8 pad34[0x84]; ModeData::Player players[4]; };
struct StageData { u8 pad[0x22]; u16 stage; u8 substage; };
extern "C" void fn_1_23270(void*) {
 ModeData* mode=(ModeData*)g_GameGlobal->m_modeMelee;
 SelectData* select=(SelectData*)g_GameGlobal->m_selCharData;
 StageData* stageSelect=(StageData*)g_GameGlobal->m_selStageData;
 gmGlobalRecord::MenuData* record=g_GameGlobal->getGlobalRecordMenuDatap();
 gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode); gmSetRuleToGlobalModeMelee__17gmGlobalModeMeleeFv(mode);
 u16 stage=s_selectFlag==0?stageSelect->stage:0x35;
 mode->stage=stage;
 fn_80055760(stage,stageSelect->substage);
 mode->gameMode=1;
 mode->teams=select->teams;
 mode->switches=*(SwitchData*)gmGetItemSwitchData_NormalStage__Fi(mode->stage);
 mode->switches.item &= *(u64*)&record->m_itemSwitch;
 mode->frequency=record->m_itemFrequency;
 mode->count=0;
 ModeData* output=mode;
 for(int i=0;i<4;++i,select=(SelectData*)((u8*)select+0x5c),output=(ModeData*)((u8*)output+0x5c)) {
  if(select->players[0].state!=3) {
   int character=select->players[0].kind;
   int costume=select->players[0].file;
   output->players[0].state=select->players[0].state;
   output->players[0].kind=character;
   output->players[0].team=select->players[0].team;
   output->players[0].color=costume;
   int kind=exchangeGmCharacterKind2MuSelchkind__6muMenuFi(character);
   output->players[0].file=kind==0x28?0:getFighterColorFileNo__6muMenuFii(kind,costume);
   output->players[0].id=i;
   output->players[0].start=mode->count;
   output->players[0].value=*(u16*)((u8*)select+0xde);
   if(mode->rule==1) output->players[0].stocks=g_GameGlobal->m_setRule->m_stockCount;
   mode->count++;
  }
 }
 fn_8010F960(mode->stage,(u8*)mode+0x1c,(u8*)mode+0x5c,0);
}
}

