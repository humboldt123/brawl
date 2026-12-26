// The inline constructor of gfReturnStatusCallback clears the link.
#define GM_SYSSAVE_TASK_CPP

#include <gf/gf_sys_recorder2.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <nt/nt_offline.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: bit 5 of the byte at 0x28 of the application data says that a system save is running.
enum { AppFlag_SysSave = 0x20 };

static inline void setSysSaveFlag() {
    g_GameGlobal->m_appData->_0x0[0x28] |= AppFlag_SysSave;
}

static inline void clearSysSaveFlag() {
    g_GameGlobal->m_appData->_0x0[0x28] &= ~AppFlag_SysSave;
}

gmSysSaveTask* gmSysSaveTask::s_task;
gmSysSaveTask* gmSysSaveTask::s_instance;
static gfSysRecorder2* s_recorder;
gmSysSave* gmSysSave::s_instance;
static Heaps::HeapType s_heap = (Heaps::HeapType)0xFF;

gmSysSaveTask::gmSysSaveTask() : gfTask("mlDebVsMCond", Category_None, 14, 6, true) {
    m_state = State_None;
    m_frames = 0;
    s_task = this;
}

gmSysSaveTask* gmSysSaveTask::create(int heap) {
    if (s_instance != NULL) {
        return NULL;
    }
    setSysSaveFlag();
    s_heap = (Heaps::HeapType)heap;
    s_instance = new (s_heap) gmSysSaveTask;
    s_instance->init();
    return s_instance;
}

gmSysSaveTask::~gmSysSaveTask() {
    s_instance = NULL;
    clearSysSaveFlag();
    s_task = NULL;
}

void gmSysSaveTask::init() {
    m_state = State_Save;
    m_frames = 0;
}

void gmSysSaveTask::processDefault() {
    if (gmSysSave::s_instance != NULL) {
        if (s_recorder != NULL) {
            gfSysRecorder2::dropInstance();
            s_recorder = NULL;
        }
        s_task = NULL;
        exit();
        return;
    }
    switch (m_state) {
    case State_Save: {
        if (!gfSysRecorder2::isEnable(0)) {
            m_state = State_End;
            return;
        }
        s_recorder = gfSysRecorder2::createInstance(s_heap);
        if (s_recorder == NULL) {
            m_state = State_End;
            return;
        }
        void* buffer = s_recorder->getBuffer(0);
        if (buffer == NULL) {
            m_state = State_End;
            return;
        }
        g_GameGlobal->getSaveData(buffer);
        if (!s_recorder->saveSystem()) {
            m_state = State_End;
            return;
        }
        m_state = State_Wait;
        m_frames = 0;
        break;
    }
    case State_Wait:
        m_frames++;
        if (s_recorder->m_busy == 0) {
            m_state = State_Result;
        }
        break;
    case State_Result:
        // Every result ends the task; a failed save is not reported.
        switch (s_recorder->m_result) {
        case 3:
        default:
            m_state = State_End;
            break;
        case 1:
            m_state = State_End;
            break;
        case 2:
            m_state = State_End;
            break;
        case 0:
            m_state = State_End;
            break;
        }
        break;
    case State_End:
        if (s_recorder != NULL) {
            gfSysRecorder2::dropInstance();
            s_recorder = NULL;
        }
        exit();
        break;
    }
}

inline gmSysSave::gmSysSave() {
    m_state = State_None;
    m_frames = 0;
    m_isDone = false;
}

inline gmSysSave::~gmSysSave() {
    s_instance = NULL;
    clearSysSaveFlag();
}

gmSysSave* gmSysSave::create(Heaps::HeapType heap) {
    setSysSaveFlag();
    s_heap = heap;
    s_instance = new (heap) gmSysSave;
    s_instance->init();
    return s_instance;
}

void gmSysSave::update() {
    if (gmSysSaveTask::s_task != NULL) {
        gmSysSaveTask* task = gmSysSaveTask::s_task;
        if (s_recorder != NULL) {
            gfSysRecorder2::dropInstance();
            s_recorder = NULL;
        }
        gmSysSaveTask::s_task = NULL;
        task->exit();
        return;
    }
    switch (m_state) {
    case State_SaveSystem: {
        if (!gfSysRecorder2::isEnable(0)) {
            m_state = State_SaveWifi;
            return;
        }
        s_recorder = gfSysRecorder2::createInstance(s_heap);
        if (s_recorder == NULL) {
            m_state = State_SaveWifi;
            return;
        }
        void* buffer = s_recorder->getBuffer(0);
        if (buffer == NULL) {
            m_state = State_SaveWifi;
            return;
        }
        g_GameGlobal->getSaveData(buffer);
        if (!s_recorder->saveSystem()) {
            m_state = State_SaveWifi;
            return;
        }
        m_state = State_WaitSystem;
        m_frames = 0;
        break;
    }
    case State_WaitSystem:
    case State_WaitWifi:
        m_frames++;
        if (s_recorder->m_busy == 0) {
            if (m_state == State_WaitSystem) {
                m_state = State_SystemDone;
            } else {
                m_state = State_WifiDone;
            }
        }
        break;
    case State_SystemDone:
    case State_WifiDone:
        if (m_state == State_SystemDone) {
            m_state = State_SaveWifi;
        } else {
            m_state = State_Drop;
        }
        break;
    case State_SaveWifi:
        if (ntFriendInfo::isSaveNeeded()) {
            if (s_recorder == NULL) {
                s_recorder = gfSysRecorder2::createInstance(s_heap);
                if (s_recorder == NULL) {
                    m_state = State_Drop;
                    return;
                }
            }
            void* buffer = s_recorder->getBuffer(2);
            if (buffer == NULL) {
                m_state = State_Drop;
                return;
            }
            u32 size = ntFriendInfo::getSaveSize();
            void* data = NULL;
            if (!ntFriendInfo::getSaveHeader(&data)) {
                m_state = State_Drop;
                return;
            }
            memcpy(buffer, data, size);
            if (!s_recorder->saveWifi()) {
                m_state = State_Drop;
                return;
            }
            m_frames = 0;
            m_state = State_WaitWifi;
            break;
        }
        // fall through: nothing to save
    case State_Drop:
        if (s_recorder != NULL) {
            gfSysRecorder2::dropInstance();
            s_recorder = NULL;
        }
        m_state = State_End;
        break;
    case State_End:
        m_isDone = true;
        break;
    }
}

void gmSysSave::destroy() {
    delete s_instance;
    s_instance = NULL;
}

bool gmSysSave::returnStatus() const {
    return m_isDone;
}
