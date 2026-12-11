#pragma once

#include <gf/gf_task.h>
#include <gm/gm_global_record.h>
#include <types.h>

// The task that runs the Subspace Emissary save point menu (character select and stock reset around the save).
// HYPOTHESIS: names of the fields without a use that names them; offsets are from the constructor and exitSavepointMenu.
class stAdventureMenuSavepoint : public gfTask {
public:
    float m_unk40;
    gmAdvData* m_advData; // 0x44
    gfTask* m_task48;
    gfTask* m_task4C;
    u32 m_unk50;
    u8 m_unk54[0x68];
    s32 m_unkBC;
    u8 m_unkC0;
    u8 m_unkC1;
    u8 _C2[2];
    float m_unkC4;
    s32 m_unkC8;
    s32 m_timer;
    u8 m_unkD0;
    u8 m_unkD1;
    u8 m_unkD2;
    u8 _D3[9];
    s32 m_unkDC;
    s32 m_unkE0;

    stAdventureMenuSavepoint(const char* name);
    virtual ~stAdventureMenuSavepoint();
    static stAdventureMenuSavepoint* create();
    void exitSavepointMenu(bool unk1, bool keepSaveRequest);
};
