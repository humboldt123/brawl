#pragma once

// Local shadow of the BrawlHeaders file (this directory comes first in the include paths): utility::StandardMenu now
// declares its own members up to 0x1AC, so the padding before unk1AC is gone.

#include <StaticAssert.h>
#include <ad/ad_list.h>
#include <gf/gf_task.h>
#include <if/if_reward_list_task.h>
#include <if/if_utility.h>
#include <mu/mu_vc_trial.h>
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

class gfArchive;
class scResourceLoader;
class tyFigListDataManager;
class tySealListDataManager;

// The dialog that asks if the game is saved before it is left (class name from the RTTI). Its functions are still the fn_33_
// ones of mu_adv_game_over.cpp, so only the layout is here. HYPOTHESIS: the meaning of the fields.
class muAdvSaveDialogTask : public utility::StandardMenu {
public:
    s32 unk1AC;                         // 0x1AC the dialog is done
    s32 unk1B0;                         // 0x1B0 the pad that is used
    s32 unk1B4;                         // 0x1B4 the entry the cursor is on (0: save, 1: do not save)
    s32 unk1B8[3];                      // 0x1B8 the lines of the message file that are shown
    u8 unk1C4;                          // 0x1C4
    nw4r::g3d::ResFile unk1C8;          // 0x1C8 the models
    void* unk1CC;                       // 0x1CC the message file
    muAutoPtr<MuObject> unk1D0;         // 0x1D0 the window
    muAutoPtr<MuMsg> unk1D4;            // 0x1D4 the texts of the window
    s32 unk1D8;                         // 0x1D8 the state (a source line of the original)

    virtual ~muAdvSaveDialogTask();
};
static_assert(sizeof(muAdvSaveDialogTask) == 0x1DC, "Class is wrong size!");

struct muAdvGameOverTask : public utility::StandardMenu {
    s32 unk1AC;                         // 0x1AC the scene leaves when it is set
    bool unk1B0;                        // 0x1B0 the game can be continued on the map (the menu has three entries)
    s32 unk1B4;                         // 0x1B4 the pad that is used
    u32 unk1B8[3];                      // 0x1B8 the figures of the fighters that lie on the ground
    s32 unk1C4;                         // 0x1C4 how many of them there are
    u32 unk1C8[10];                     // 0x1C8 the figures that were got
    s32 unk1F0;                         // 0x1F0 how many of them are shown
    u32 unk1F4[10];                     // 0x1F4 the stickers that were got
    s32 unk21C;                         // 0x21C how many of them are shown
    adList<u32, Heaps::MenuInstance>* unk220;   // 0x220 what the list of the rewards shows: figures,
    adList<u32, Heaps::MenuInstance>* unk224;   // 0x224 stickers
    adList<u32, Heaps::MenuInstance>* unk228;   // 0x228 and music
    s32 unk22C;                         // 0x22C the entry the cursor is on
    s32 unk230;                         // 0x230 the frames that are left of the animation of the menu
    s32 unk234[3];                      // 0x234 what each entry does (1: quit, ...)
    s32 unk240;                         // 0x240 the number of entries
    utility::DepthClearer unk244;       // 0x244
    nw4r::g3d::ResFile unk248;          // 0x248 the models
    nw4r::g3d::ResFile unk24C;          // 0x24C the models of the dialog
    void* unk250;                       // 0x250 the message file of the dialog
    nw4r::g3d::ResFile unk254;          // 0x254 the pictures of the stickers
    nw4r::g3d::ResFile unk258;          // 0x258 the stands of the figures
    muAutoPtr<MuObject> unk25C;         // 0x25C the menu
    muTaskHolder<IfRewardListTask> unk260;      // 0x260
    MuObject* unk264[3];                // 0x264 the figures of the fighters
    MuObject* unk270[3];                // 0x270 and their stands
    tyFigListDataManager* unk27C;       // 0x27C
    tySealListDataManager* unk280;      // 0x280
    nw4r::g3d::ScnMdlExpand* unk284;    // 0x284 puts the models on the nodes of the scene
    nw4r::g3d::ScnMdlExpand* unk288[3]; // 0x288 puts the figures of the fighters on their stands
    nw4r::g3d::ScnMdlExpand* unk294[10];        // 0x294 puts the figures that were got on their stands
    muTaskHolder<muAdvSaveDialogTask> unk2BC;   // 0x2BC
    utility::AutoResFile unk2C0[3];     // 0x2C0 the files of the figures of the fighters
    MuObject* unk35C[31];               // 0x35C the scene, [1]: the stickers, [11]: the stands of the figures that were got,
                                        // [21]: and their pictures
    s32 unk3D8;                         // 0x3D8 the state of controllProc (a source line of the original)
    s32 unk3DC;                         // 0x3DC the animation of the scene (2: only the fade)
    s32 unk3E0;                         // 0x3E0 its last frame
    float unk3E4;                       // 0x3E4 the frames that are left of the fade
    u8 unk3E8[4];
    s32 unk3EC;                         // 0x3EC the frames that a state lasts
    gfArchive* unk3F0;                  // 0x3F0 the pack of the menu
    scResourceLoader* unk3F4;           // 0x3F4 reads the pack of the menu

    virtual ~muAdvGameOverTask();
    virtual bool preLoad();
    virtual void loadResource();
    virtual bool checkLoadFinish() const;
    virtual void createModel();
    virtual void update();

    void controllProc();
    void initRewardList();
    void updateDropFigure();
    int moveCursor();
    s32 getSelection() const;
    void mainStepDataSetInit();

    static muAdvGameOverTask* create(const muAdvGameOverTaskParam* param);
};
static_assert(sizeof(muAdvGameOverTask) == 0x3F8, "Class is wrong size!");
