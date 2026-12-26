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

static inline muStageEditUI* createStageEditUI(gfArchive* archive, muStageEditUIParam* param) {
    return new (Heaps::MenuInstance) muStageEditUI(archive, param, NULL);
}

scEditMenu* scEditMenu::create() {
    return new (Heaps::GlobalMode) scEditMenu("scEditMenu");
}

void scEditMenu::start() {
    s_archive = new (Heaps::MenuResource) gfArchive;
    fn_80014ED4(s_archive, "/stage/melee/STGEDIT_2.ORG", Heaps::MenuResource, 0);
    s_archive->getData(static_cast<ARCNodeType>(2), 10, 0xFFFE);
    muStageEditUIParam param;
    param.m_stageSize = 2;
    param.m_theme = 2;
    param.unk08 = 0;
    param.m_settingDataNum = 0;
    param.m_stageName = NULL;
    param.m_stageComment = NULL;
    param.m_bgmId = 0x4917;
    muStageEditUI* ui = createStageEditUI(s_archive, &param);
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
