#define SO_INPUT_NULL_CTOR
#define FT_INPUT_UNIT
#define FT_INSTANCE_INFO_DTOR
#define FT_INSTANCE_MANAGER_UNIT
#include <ai/ai_input.h>
#include <ai/ai_mgr.h>
#include <ft/fighter.h>
#include <ft/ft_class_info.h>
#include <ft/ft_entry.h>
#include <ft/ft_entry_manager.h>
#include <ft/ft_input.h>
#include <ft/ft_manager.h>
#include <gf/gf_heap_manager.h>
#include <ip/ip_human.h>
#include <ip/ip_null.h>
#include <new>
#include <so/so_array.h>
#include <so/stageobject.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>
#include <types.h>

extern "C" {
int fn_27_11581C(ftEntry* entry);
void fn_27_116CCC(ftEntry* entry, u32 a, u32 b);
}

// MATCH-ONLY: the unit's data is not reproduced in the source yet; the per-kind AI pac flags are read from the
// original's data label.
extern const u8 lbl_27_rodata_1E18[];

// HYPOTHESIS: the inline that builds one CPU-capable controller (the arguments are evaluated before the allocation).
static inline aiInput* createInput(u32 contNo, int entryId, int player, int kind, int state, aiInput* parent, Heaps::HeapType heap) {
    return new (heap) aiInput(contNo, entryId, player, kind, state, parent, heap);
}

ftInput::ftInput(ftEntry* entry, Heaps::HeapType heap) {
    m_entry = entry;
    unk0_80 = false;
    unk8 = 1;
    m_input = 0;
    m_inputSub = 0;
    aiInput* input = 0;
    aiInput* inputSub = 0;
    switch (entry->m_inputType) {
    case 0:
        switch (entry->m_characterKind) {
        case Fighter_Nana:
            input = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, entry->m_instances[0].m_kind, 0, 0, heap);
            inputSub = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, Fighter_Nana, 1, input, heap);
            break;
        default:
            input = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, entry->m_instances[0].m_kind, 0, 0, heap);
            break;
        }
        break;
    case 1:
        switch (entry->m_characterKind) {
        case Fighter_Nana:
            input = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, entry->m_instances[0].m_kind, 1, 0, heap);
            inputSub = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, Fighter_Nana, 1, input, heap);
            break;
        default:
            input = createInput(entry->m_contNo, entry->m_entryId, entry->m_playerNo, entry->m_instances[0].m_kind, 1, 0, heap);
            break;
        }
        break;
    }
    m_input = input;
    m_inputSub = inputSub;
    g_aiMgr->setCpuType(m_entry->m_playerNo, m_entry->m_cpuType);
    aiMgr::setEnablePlayer(m_entry->m_playerNo, 0, 1);
}

ftInput::~ftInput() {
    if (m_input != 0) {
        delete m_input;
        m_input = 0;
    }
    if (m_inputSub != 0) {
        delete m_inputSub;
        m_inputSub = 0;
    }
}

Input* ftInput::getInput() const {
    if (m_input == 0) {
        // MATCH-ONLY: shares StageObject::getInput's null controller.
        StageObject* object = 0;
        return object->StageObject::getInput();
    }
    return m_input;
}

Input* ftInput::getInputSub() const {
    if (m_inputSub == 0) {
        // MATCH-ONLY: shares StageObject::getInput's null controller.
        StageObject* object = 0;
        return object->StageObject::getInput();
    }
    return m_inputSub;
}

// Hands the enable state to the AI manager and the entry, then refreshes the manager's global switch.
inline void ftInput::updateEnable() {
    int enable = 0;
    int player = m_entry->m_playerNo;
    if (unk0_80 && unk8 != 0) {
        enable = 1;
    }
    aiMgr::setEnablePlayer(player, enable, 1);
    if (fn_27_11581C(m_entry) == 0) {
        aiMgr* mgr = g_aiMgr;
        int state;
        if (player < 0 || (u32)player >= 14) {
            state = -1;
        } else {
            state = mgr->m_chrState[player];
        }
        fn_27_116CCC(m_entry, enable, state == 0);
    }
    syncManager();
}

void ftInput::setEnable(int enable) {
    if (enable != 0) {
        unk0_80 = true;
    } else {
        unk0_80 = false;
    }
    updateEnable();
}

void ftInput::setWhole(int status) {
    unk8 = status;
    updateEnable();
}

void ftInput::fn_27_1244CC() {
    ftEntry* entry = m_entry;
    ftKind kind = entry->m_instances[(u8)entry->m_activeInstanceIndex].m_kind;
    if (m_input != 0) {
        void* data;
        int size;
        if (kind >= 0x32 && kind <= 0x35) {
            data = g_ftDataProvider->getBinData(entry->m_slotIndex, 1, kind, 0xA, -1, &size);
        } else {
            int fileIndex = 0xA;
            if (kind == 0x31) {
                fileIndex = 0xB;
                kind = Fighter_Wario;
            } else if (kind == 0x30) {
                fileIndex = 0xB;
                kind = Fighter_Koopa;
            }
            if (lbl_27_rodata_1E18[kind] & 0x10) {
                data = g_ftDataProvider->getBinData(entry->m_slotIndex, 7, kind, fileIndex, 0, &size);
            } else {
                data = g_ftDataProvider->getBinData(entry->m_slotIndex, 5, kind, fileIndex, -1, &size);
            }
        }
        static_cast<aiInput*>(m_input)->pacRegist(data, size, 0, 1);
    }
    if (m_inputSub != 0) {
        void* data;
        int size;
        if (lbl_27_rodata_1E18[kind] & 0x10) {
            data = g_ftDataProvider->getBinData(m_entry->m_slotIndex, 7, kind, 0xB, 0, &size);
        } else {
            data = g_ftDataProvider->getBinData(m_entry->m_slotIndex, 5, kind, 0xB, -1, &size);
        }
        static_cast<aiInput*>(m_inputSub)->pacRegist(data, size, 0, 1);
    }
}

void ftInput::setType(s8 type) {
    g_aiMgr->set_ai_player(m_entry->m_playerNo, type, 0, -1);
}

void ftInput::setCpuType(int cpuType) {
    g_aiMgr->setCpuType(m_entry->m_playerNo, cpuType);
}

int ftInput::getCpuType() {
    return g_aiMgr->getCpuType(m_entry->m_playerNo);
}

void ftInput::setCpuRank(int rank) {
    g_aiMgr->setCpuRank(m_entry->m_playerNo, rank);
}

int ftInput::getCpuRank() {
    return g_aiMgr->getCpuRank(m_entry->m_playerNo);
}

int ftInput::getType() {
    int player = m_entry->m_playerNo;
    aiMgr* mgr = g_aiMgr;
    if (player < 0 || (u32)player >= 14) {
        return -1;
    }
    return (u8)mgr->m_chrState[player];
}

// HYPOTHESIS: ftInput::setContNo (unnamed in sora_melee): hands the controller number to both controllers.
extern "C" void fn_27_124830(ftInput* input, int contNo) {
    if (input->m_input != 0) {
        static_cast<IpHuman*>(input->m_input)->setContNo(contNo);
    }
    if (input->m_inputSub != 0) {
        static_cast<IpHuman*>(input->m_inputSub)->setContNo(contNo);
    }
}

void ftInput::process() {
    if (m_input == 0) {
        return;
    }
    if (m_entry->unkF == 6) {
        return;
    }
    static_cast<IpHuman*>(m_input)->IpHuman::update();
}

void ftInput::syncManager() {
    ftEntryManager* manager = g_ftEntryManager;
    s32 count = 0;
    s32 num = manager->m_entryArrayVector.size();
    for (s32 i = 0; i < num; i++) {
        ftInput* input = manager->m_entryArrayVector.at(i)->m_input;
        if (input->isEnable()) {
            count++;
        }
    }
    if (count == 0) {
        aiMgr::setEnable(0);
    } else {
        aiMgr::setEnable(1);
    }
}

ftInstanceManager::~ftInstanceManager() { }

Fighter* ftInstanceManager::create(const ftCreate* create) {
    ftKind kind = create->m_kind;
    if (kind <= -1 || kind >= Fighter_Count) {
        return 0;
    }
    ftInstanceManager::InstanceInfo info;
    info.unk0 = 0;
    info.unk4 = 0;
    info.unk8 = 0;
    info.unk14 = 0;
    info.unk0 = create->m_entryId;
    info.unk4 = kind;
    info.unk8 = create->m_instanceHeapType;
    info.unkc = create->m_nwModelInstanceHeapType;
    info.unk10 = create->m_nwMotionInstanceHeapType;
    info.unk14 = (u32)ftClassInfo::getClassInfo(kind)->create(
        create->m_entryId, create->m_instanceHeapType, create->m_nwModelInstanceHeapType,
        create->m_nwMotionInstanceHeapType);
    m_instances.push(info);
    return (Fighter*)info.unk14;
}

void ftInstanceManager::remove(Fighter* fighter) {
    for (s32 i = 0; i < m_instances.size(); i++) {
        if ((Fighter*)m_instances.at(i).unk14 == fighter) {
            delete (Fighter*)m_instances.at(i).unk14;
            m_instances.erase(i);
            return;
        }
    }
}

template soArrayVector<ftInstanceManager::InstanceInfo, 16>::~soArrayVector();
