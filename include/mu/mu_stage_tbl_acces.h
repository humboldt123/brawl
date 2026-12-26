#pragma once

// The table of the stages of the stage selection screen (module sora_menu_sel_stage, mu_stage_tbl_acces.o in its map).

// A page of the table. HYPOTHESIS: an enumeration (the map gives the name of the type as the parameter of the functions).
enum MuStageTblPage {
    MuStageTblPage_Top = 0,
    MuStageTblPage_Second = 1,
    MuStageTblPage_Edit = 2,        // the custom stages
};

int MuStageTblAcces_GetNumStageInPage(MuStageTblPage page);
int MuStageTblAcces_GetStageKind(MuStageTblPage page, int index);
int MuStageTblAcces_GetForceExistFlag(MuStageTblPage page, int index);
