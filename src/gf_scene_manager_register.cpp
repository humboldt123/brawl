#include <gf/gf_3d_scene.h>
#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_module.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: marks the loaded modules of the scene that ended, so that postProcess removes them.
static inline void requestRemoveModules(gfSceneManager* manager, const char* sceneName) {
    for (int i = 0; i < 11; i++) {
        if (manager->m_loadModules[i].m_name != NULL && manager->m_loadModules[i].m_state == 2 && sceneName != NULL
            && strcmp(manager->m_loadModules[i].m_sceneName, sceneName) == 0) {
            manager->m_loadModules[i].m_state = 3;
        }
    }
}

// HYPOTHESIS: removes the marked modules of a scene (of every scene without a name).
static inline void removeModules(gfSceneManager* manager, const char* sceneName) {
    for (int i = 0; i < 11; i++) {
        if (manager->m_loadModules[i].m_name != NULL && manager->m_loadModules[i].m_state == 3
            && (sceneName == NULL || strcmp(manager->m_loadModules[i].m_sceneName, sceneName) == 0)) {
            g_gfModuleManager->removeModule(manager->m_loadModules[i].m_name);
            manager->m_loadModules[i].m_name = NULL;
            manager->m_loadModules[i].m_sceneName = NULL;
            manager->m_loadModules[i].m_state = 0;
        }
    }
}

static inline void initCameras(gfCameraManager* cameraManager) {
    if (cameraManager != NULL) {
        cameraManager->m_cameras[0].init();
        cameraManager->m_cameras[1].init();
    }
}

s32 gfSceneManager::process() {

    if (m_flag278_7 == true && m_currentScene == NULL) {
        return 0;
    }
    if (processStep == 0) {
        // HYPOTHESIS: bit 5 of the application flags holds the scenes (the system save task sets it).
        if ((g_GameGlobal->m_appData->_0x0[0x28] >> 5) & 1) {
            return 0;
        }
        if (loadModule() == true) {
            return 0;
        }
        if (g_gfSceneRoot != NULL) {
            g_gfSceneRoot->resetScene();
        }
        initCameras(gfCameraManager::getManager());
        m_currentScene->start();
        gfHeapManager::dumpList();
        processStep = 1;
    }
    m_currentScene->process();
    if (processStep == 2) {
        m_currentScene->exit();
        m_isSceneStarted = true;
        m_startedScene = m_currentScene;
        requestRemoveModules(this, m_currentScene->m_sceneName);
        changeNextScene();
    }
    return 0;
}

s32 gfSceneManager::postProcess() {
    if (m_isSceneStarted == true) {
        removeModules(this, m_startedScene->m_sceneName);
        m_startedScene = NULL;
        m_isSceneStarted = false;
    }
    return 0;
}
