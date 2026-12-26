#define WN_MARIO_FIREBALL_UNIT // BYTES: the unit inlines the efScreenHandle constructor (the opt-in that enables it in ef_screen_handle.h)
#define SO_GENERAL_FLAG_DTOR_INLINE // BYTES: the interpreter's reset-mode flag has a destructor, whose weak copy follows the constructor
#include <so/effect/so_effect_screen_manager.h>
#include <types.h>

soEffectScreenManager* g_soEffectScreenManager;

soEffectScreenManager::soEffectScreenManager() :
    gfTask("EffectScreen", Category_Effect, 0xB, 0xD, true), m_handles(1), m_screen(&m_handles), m_interpreter(&m_stack, &m_screen) { }

soEffectScreenManager::~soEffectScreenManager() {
    g_soEffectScreenManager = NULL;
}

void soEffectScreenManager::initialize() { }

// The list ends by itself; then nobody holds the screen any more.
void soEffectScreenManager::processEffect() {
    m_interpreter.interpretCmd(1.0f);
    if (m_interpreter.m_currentCmd == NULL) {
        m_cmd = NULL;
    }
}

// A request replaces the running list unless that one has the higher priority.
void soEffectScreenManager::req(const acAnimCmdConv* cmd, int priority, u32 owner) {
    if (m_cmd == NULL || m_priority <= priority) {
        m_interpreter.resetInterpreter(0.0f, cmd);
        m_interpreter.interpretCmd(0.0f);
        m_cmd = cmd;
        m_priority = priority;
        m_owner = owner;
    }
}

void soEffectScreenManager::remove(const acAnimCmdConv* cmd, u32 owner) {
    if (cmd == m_cmd && owner == m_owner) {
        m_interpreter.resetInterpreter(0.0f, NULL);
        m_cmd = NULL;
    }
}
