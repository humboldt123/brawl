#include <cm/cm_camera_controller.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <memory.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_object.h>
#include <mu/mu_replay.h>
#include <sc/sc_replay.h>
#include <string.h>
#include <types.h>

scReplay* scReplay::create() {
    return new (Heaps::GlobalMode) scReplay("scReplay");
}

void scReplay::setModule() {
    setLoadModule("sora_menu_name.rel", false);
    setLoadModule("sora_menu_collect_viewer.rel", false);
    setLoadModule("sora_menu_replay.rel", false);
}

void scReplay::start() {
    m_work = static_cast<Work*>(gfHeapManager::alloc(Heaps::MenuInstance, sizeof(Work)));
    m_work->m_root = MenuRoot::create("ReplayTask", 0x26, "/menu/defaultcamera/CharacterSelect.brres");
    m_work->m_objProcess = muObjProcessTask::create(Heaps::MenuInstance);
    m_work->m_task = muReplayTask::create(this);
    CameraController::getInstance()->changeInput(CameraController::MenuFixed);
}

s32 scReplay::process() {
    return 0;
}

s32 scReplay::exit() {
    muReplayTask* task = m_work->m_task;
    switch (gfSceneManager::getInstance()->unk1) {
    case 0:
        m_cursor = task->m_work->m_curMedia;
        strcpy(m_name, task->m_work->m_collection->m_readName.m_name);
        break;
    case 1:
        break;
    }
    if (m_work == NULL) {
        return 0;
    }
    m_work->m_root->exit();
    m_work->m_task->exit();
    m_work->m_objProcess->exit();
    gfHeapManager::free(m_work);
    m_work = NULL;
    return 0;
}

void scReplay::setMotionObj(MuObject** objs, int num) {
    muObjProcessTask* objProcess = m_work->m_objProcess;
    objProcess->m_objs = objs;
    objProcess->m_count = num;
}
