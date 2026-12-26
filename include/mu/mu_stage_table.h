#pragma once

#include <types.h>

// The stages (kinds of the menu) on the pages of the stage selection, in the order of the icons.
struct MuStageTblEntry {
    u16 m_stageKind;
    u16 m_unk2; // HYPOTHESIS: flags; every stage has 0x8000
};

struct MuStageTblPage {
    MuStageTblEntry* m_stages;
    u8 m_num;

    static int MuStageTblAcces_GetNumStageInPage(int page);
    static int MuStageTblAcces_GetStageKind(int page, int index);
    static int MuStageTblAcces_GetForceExistFlag(int page, int index);
};
