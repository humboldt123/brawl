#pragma once

// Local shadow of the BrawlHeaders file (this directory comes first in the include paths): utility::StandardMenu now
// declares its own members up to 0x1AC, so the padding before unk1AC is gone.

#include <StaticAssert.h>
#include <ad/ad_list.h>
#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <sr/sr_common.h>
#include <types.h>

struct muAdvGameOverTaskParam {
    bool unk0;
    u32 unk4;
    adList<u32, Heaps::MenuInstance>* unk8;
    adList<u32, Heaps::MenuInstance>* unkC;
    adList<u32, Heaps::MenuInstance>* unk10;
    adList<u32, Heaps::MenuInstance>* unk14;
    adList<u32, Heaps::MenuInstance>* unk18;
    adList<u32, Heaps::MenuInstance>* unk1C;
};
static_assert(sizeof(muAdvGameOverTaskParam) == 0x20, "Size is the wrong size!");

class IfRewardListTask;
class MuObject;
class scResourceLoader;
class tyFigListDataManager;
class tySealListDataManager;

// The part of the object that the task of the cursor keeps that getSelection reads (HYPOTHESIS: the name of the object).
struct muAdvGameOverObj {
    u8 unk000[0x1AC];
    s32 unk1AC;                         // 0x1AC
    u8 unk1B0[4];
    s32 unk1B4;                         // 0x1B4
};

struct muAdvGameOverTask : public utility::StandardMenu {
    s32 unk1AC;
    u8 unk1B0;                          // 0x1B0
    u8 unk1B1[7];
    u32 m_clearFigIds[3];               // 0x1B8 HYPOTHESIS: the trophies that are shown on the stands
    s32 m_clearFigNum;                  // 0x1C4
    u32 m_figIds[10];                   // 0x1C8 the trophies that were dropped
    s32 m_figNum;                       // 0x1F0
    u32 m_sealIds[10];                  // 0x1F4 the stickers that were dropped
    s32 m_sealNum;                      // 0x21C
    u8 unk220[0x22C - 0x220];
    s32 unk22C;                         // 0x22C the entry the cursor is on
    s32 unk230;
    s32 unk234[3];                      // 0x234 what each entry does (1: continue, ...)
    s32 unk240;                         // 0x240 the number of entries
    u8 unk244[4];                       // 0x244 HYPOTHESIS: utility::DepthClearer
    nw4r::g3d::ResFile m_resFile;       // 0x248 the models of the menu
    u32 unk24C;
    u32 unk250;
    nw4r::g3d::ResFile m_sealResFile;   // 0x254 the pictures of the stickers
    nw4r::g3d::ResFile m_standResFile;  // 0x258 the stand of a trophy
    MuObject* unk25C;
    IfRewardListTask* m_rewardListTask; // 0x260
    MuObject* m_clearFigs[3];           // 0x264
    MuObject* m_stands[3];              // 0x270
    tyFigListDataManager* unk27C;       // 0x27C
    tySealListDataManager* unk280;      // 0x280
    nw4r::g3d::ScnMdlExpand* m_group;           // 0x284 the model that holds everything that drops
    nw4r::g3d::ScnMdlExpand* m_standGroups[3];  // 0x288
    nw4r::g3d::ScnMdlExpand* m_figGroups[10];   // 0x294
    muAdvGameOverObj* unk2BC;           // 0x2BC
    utility::AutoResFile m_clearFigFiles[3];    // 0x2C0
    MuObject* m_mainObj;                // 0x35C the objects from here on are made by createObjResFile
    MuObject* m_sealObjs[10];           // 0x360
    MuObject* m_figFrames[10];          // 0x388
    MuObject* m_figObjs[10];            // 0x3B0
    s32 unk3D8;
    s32 unk3DC;
    s32 unk3E0;                         // 0x3E0 the last frame of the animation
    u8 unk3E4[0x3F4 - 0x3E4];
    scResourceLoader* unk3F4;           // 0x3F4 reads the pack of the menu

    virtual ~muAdvGameOverTask();
    virtual bool preLoad();
    virtual void loadResource();
    virtual bool checkLoadFinish() const;
    virtual void createModel();
    virtual void update();

    s32 getSelection() const;
    void mainStepDataSetInit();

    static muAdvGameOverTask* create(const muAdvGameOverTaskParam* param);
};
static_assert(sizeof(muAdvGameOverTask) == 0x3F8, "Class is wrong size!");
