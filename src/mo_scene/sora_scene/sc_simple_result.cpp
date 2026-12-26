#include <gf/gf_application.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <if/if_simple_result_task.h>
#include <memory.h>
#include <sc/sc_simple_result.h>
#include <sr/sr_common.h>
#include <types.h>

scSimpleResult* scSimpleResult::create() {
    return new (Heaps::GlobalMode) scSimpleResult("scSimpleResult");
}

void scSimpleResult::start() {
    ifSimpleResultTask* task = new (Heaps::MenuInstance) ifSimpleResultTask;
    task->init();
    m_task = task;
}

s32 scSimpleResult::process() {
    if (static_cast<ifSimpleResultTask*>(m_task)->isEnd()) {
        gfSceneManager* mgr = gfSceneManager::getInstance();
        mgr->unk1 = 0;
        mgr->processStep = 2;
        g_gfApplication->unkD0.startKeepScreen();
    }
    return 0;
}

s32 scSimpleResult::exit() {
    m_task->exit();
    m_task = nullptr;
    return 0;
}
