#include <gf/gf_archive.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <memory.h>
#include <mu/mu_stage_edit_ui.h>
#include <sc/sc_edit_select.h>
#include <sr/sr_common.h>
#include <types.h>

// gfArchive::readFile of main.dol.
extern "C" u32 fn_80014ED4(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset);

// The archive of the editor parts.
static gfArchive* s_archive;

scEditMenu* scEditMenu::create() {
    return new (Heaps::GlobalMode) scEditMenu("scEditMenu");
}

void scEditMenu::start() {
    s_archive = new (Heaps::MenuResource) gfArchive;
    fn_80014ED4(s_archive, "/stage/melee/STGEDIT_2.ORG", Heaps::MenuResource, 0);
    s_archive->getData(static_cast<ARCNodeType>(2), 10, 0xFFFE);
    gfArchive* const& archive = static_cast<gfArchive*>(s_archive); // MATCH-ONLY: the reference to a copy gives it the first register
    muStageEditUIParam param;
    param.unk00 = 2;
    param.unk04 = 2;
    param.unk08 = 0;
    param.unk0C = 0;
    param.unk10 = NULL;
    param.unk14 = NULL;
    param.unk18 = 0x4917;
    muStageEditUI* ui = new (Heaps::MenuInstance) muStageEditUI(archive, &param, NULL);
    ui->init();
    m_ui = ui;
}

s32 scEditMenu::process() {
    if (m_ui->m_exitRequest != 0) {
        gfSceneManager* mgr = gfSceneManager::getInstance();
        mgr->unk1 = 0;
        mgr->processStep = 2;
    }
    return 0;
}

s32 scEditMenu::exit() {
    m_ui->exit();
    m_ui = NULL;
    delete s_archive;
    return 0;
}
