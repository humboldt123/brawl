#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <sora_adv_stage/st_adventure_menu_savepoint.h>
#include <types.h>

stAdventureMenuSavepoint* stAdventureMenuSavepoint::create() {
    return new (Heaps::StageInstance) stAdventureMenuSavepoint("stAdventureMenuSavepoint");
}

stAdventureMenuSavepoint::stAdventureMenuSavepoint(const char* name) :
    gfTask(name, Category_None, 13, 6, true), m_unk40(0.0f), m_advData(NULL), m_task48(NULL), m_task4C(NULL), m_unk50(0),
    m_unkBC(0), m_unkC0(0), m_unkC1(0), m_unkC4(0.0f), m_unkC8(0), m_unkD0(0), m_unkD1(1), m_unkD2(1), m_unkDC(0), m_unkE0(0) {
    unk2C_b1 = false;
    m_advData = g_GameGlobal->m_advData;
}

stAdventureMenuSavepoint::~stAdventureMenuSavepoint() { }

void stAdventureMenuSavepoint::exitSavepointMenu(bool unk1, bool keepSaveRequest) {
    if (m_task48 != NULL) {
        m_task48->exit();
    }
    m_task48 = NULL;
    m_unkD1 = unk1;
    if (m_task4C != NULL) {
        m_task4C->exit();
    }
    m_task4C = NULL;
    m_unkBC = 0;
    m_unk40 = 0.0f;
    m_unkC0 = 0;
    m_unkC1 = 0;
    m_unkC4 = 0.0f;
    m_unkD0 = 0;
    if (!keepSaveRequest) {
        m_advData->m_saveRequest = 0;
    }
}
