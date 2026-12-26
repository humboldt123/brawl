#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <mt/mt_vector.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <mu/mu_scn_mdl_expand.h>
#include <revolution/GX/GXTexture.h>
#include <types.h>

class ifSimpleResCoinTask : public gfTask {
public:
    // HYPOTHESIS: the object array and coin count come from ifSimpleResultTask.
    ifSimpleResCoinTask(MuObject** objects, u32 count);
    // HYPOTHESIS: name; only an inline copy is known (ifSimpleResultTask::processAnim).
    static ifSimpleResCoinTask* create(MuObject** objects, u32 count) {
        ifSimpleResCoinTask* task = new (Heaps::MenuInstance) ifSimpleResCoinTask(objects, count);
        task->init();
        return task;
    }
    virtual void processAnim();
    virtual ~ifSimpleResCoinTask();

    u32 unk40;
    u32 unk44;
    u32 unk48;
    MuObject** unk4C;
    struct unk50 {
        u8 unk0;
        Vec3f unk4;
        Vec3f unk10;
        bool unk1C;
        float unk20;
        float unk24;
        float unk28;
        u32 unk2C;
        u16 unk30;
    } unk50[64];
    u32 unkD50;
    Vec3f unkD54;
};

// The result screen of the single player modes: it counts the score of the stage and its bonuses into the total.
// HYPOTHESIS: the names of the members; the names of the functions are from the symbol map.
// HYPOTHESIS: the map has the names of the members at other addresses; they fit these functions by their order, sizes and callers.
class ifSimpleResultTask : public gfTask {
public:
    // HYPOTHESIS: the steps of processAnim are the line numbers of its cases (it waits in the case that it is in).
    enum Step {
        Step_Start = 0,
        Step_Load = 319,
        Step_EndKeepScreen = 346,
        Step_ShowScoreBoard = 350,
        Step_SlideTitle = 362,
        Step_ShowTotalBoard = 373,
        Step_AddCoins = 383,
        Step_OpenBonus = 407,
        Step_WaitBonus = 429,
        Step_CountBonus = 450,
        Step_AddTotal = 477,
        Step_WaitButton = 505,
        Step_End = 518,
    };
    enum State { State_Loading, State_Running, State_End };

    int m_state;                                // 0x40
    int m_step;                                 // 0x44
    u32 m_frame;                                // 0x48 since the screen was set up
    u32 m_stepFrame;                            // 0x4C since the step began
    u32 m_padNos[2];                            // 0x50 the pads of the first two players (-1: none)
    int m_soundGroup;                           // 0x58
    MuObject* m_objects[75];                    // 0x5C
    nw4r::g3d::ScnMdlExpand* m_expands[2];      // 0x188
    muObjProcessTask* m_processTask;            // 0x190
    MuMsg* m_scoreMsg;                          // 0x194
    MuMsg* m_bonusMsg;                          // 0x198
    utility::AutoResFile m_clearRes;            // 0x19C
    utility::AutoResFile m_cameraRes;           // 0x1D0
    utility::AutoFile m_msgFile;                // 0x204
    ifSimpleResCoinTask* m_coinTask;            // 0x21C
    u32 m_numCoins;                             // 0x220 the coins that fall
    u32 m_totalCoins;                           // 0x224
    u32 m_stageCoins;                           // 0x228
    int m_totalScore;                           // 0x22C
    int m_stageScore;                           // 0x230 m_timeScore and m_hitScore and the bonuses
    u32 m_timeScore;                            // 0x234
    u32 m_hitScore;                             // 0x238
    int m_timeScoreStep;                        // 0x23C a tenth of m_timeScore, added in every frame
    int m_hitScoreStep;                         // 0x240
    u8 m_isAllClear;                            // 0x244
    bool m_isSkipped;                           // 0x245 the score was counted to its end
    int m_shownTargets;                         // 0x248
    int m_numTargets;                           // 0x24C
    bool m_isBonusStage;                        // 0x250
    void* m_screenBuffer;                       // 0x254 the image of m_screenTexture
    GXTexObj m_screenTexture;                   // 0x258 the last screen of the stage
    u32 m_coinSound;                            // 0x278 (-1: none)

    ifSimpleResultTask();
    virtual void processAnim();
    virtual ~ifSimpleResultTask();
    bool isEnd();
    void printScore(bool isTimeEnd, bool isHitEnd);
    void initMdlData();
    void resolveTargetBonus(int count);
    void resolveAllBonus();
};
static_assert(sizeof(ifSimpleResultTask) == 0x27C, "Class is wrong size!");
