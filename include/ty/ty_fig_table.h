#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <ty/ty_fig_listmng.h>
#include <types.h>

// The table of the trophies to pick one from. Function names come from the sora_menu_main map.
class tyFigTableTask : public gfTask {
public:
    int m_step;                             // 0x40
    int unk44;                              // HYPOTHESIS: the result: 1 a trophy was picked, 2 the table is left
    int unk48;
    tyFigListDataManager* unk4C;
    u32 unk50[tyFigListDataManager::TrophiesPerPage]; // HYPOTHESIS: the numbers of the trophies on the page
    muMenuController unk80;
    int unk128;                             // HYPOTHESIS: the row with the cursor: 0 the order, 1 the category, 2 the trophies
    u32 unk12C;                             // HYPOTHESIS: 0: in the order of the series, else of the kind
    int unk130;                             // HYPOTHESIS: the series or the kind
    int unk134;                             // HYPOTHESIS: the number of pages
    u32 unk138;                             // HYPOTHESIS: the page
    u32 unk13C;                             // HYPOTHESIS: how many trophies are on the page
    u32 unk140;                             // HYPOTHESIS: the trophy with the cursor
    nw4r::g3d::ResFile* unk144;
    MuObject* unk148[31];                   // HYPOTHESIS: 0 frame, 1 list, 2 cursor, 3 to 14 trophies, 15 to 26 new marks, 27 to 30 arrows
    nw4r::g3d::ScnMdlExpand* unk1C4[15];    // HYPOTHESIS: 0 to 2 of the frame, the list and the cursor, 3 to 14 of the trophies
    muObjProcessTask* unk200;
    MuMsg* unk204;
    void* unk208;                           // HYPOTHESIS: the messages of the categories
    u16 unk20C[0x28A];                      // HYPOTHESIS: how many the player has of each trophy

    tyFigTableTask(nw4r::g3d::ResFile* resFile, void* msgData, void* buffer, tyFigListDataManager* list);
    // HYPOTHESIS: name; only inline copies are known (tyFigListTask::calcFigure, initMdlData, tyFigDisp2Task::mainStepInFigListInit).
    static tyFigTableTask* create(nw4r::g3d::ResFile* resFile, void* msgData, void* buffer, tyFigListDataManager* list) {
        tyFigTableTask* task = new (Heaps::MenuInstance) tyFigTableTask(resFile, msgData, buffer, list);
        task->init();
        return task;
    }
    virtual void processAnim();
    virtual ~tyFigTableTask();

    u32 calcSelectPad();
    void drawListPage();
    void setFigureData(u32 id, int sort);
};
static_assert(sizeof(tyFigTableTask) == 0x720, "Class is wrong size!");
