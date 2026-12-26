#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <mu/mu_stage_edit_ui.h>
#include <st/st_data_container.h>
#include <string.h>

muStageEditDataManager::muStageEditDataManager(int size, int load)
    : unk5D0(size), m_loaded(false), unk608(true), unk60C(NULL) {
    if (load && !unk604.m_request) {
        m_loaded = false;
        unk608 = false;
        unk604.readRequest("/menu/collection/stageEdit.bin", static_cast<HeapType>(0x2B), 0, 0);
    }
}

muStageEditDataManager::~muStageEditDataManager() {
    if (!unk608) {
        gfHeapManager::free(unk604.getBuffer());
        unk604.release();
    }
    if (unk60C) {
        delete unk60C;
        unk60C = NULL;
    }
}

bool muStageEditDataManager::isLoadFinish() {
    if (!m_loaded) {
        if (!unk604.isReady()) {
            return false;
        }
        setData(static_cast<stDataContainerData*>(unk604.getBuffer()));
        m_loaded = true;
        return true;
    }
    return true;
}

// MATCH-ONLY: the inline overload of the C++ library (MSL <cstring>); the C header that the menus use does not have it.
inline char* strstr(char* str, const char* pattern) {
    return strstr(static_cast<const char*>(str), pattern);
}

// Sorts the parts of the file into the tables of the categories (0 basic, 1 fixed, 2 gimmick, 3 all, 4 decoration).
void muStageEditDataManager::setData(stDataContainerData* data) {
    u32 i;
    u32 j;
    u32 n;
    unk60C = stDataMultiContainer::create(data, Heaps::MenuResource);
    m_data = reinterpret_cast<Data*>(unk60C->getContainerData(stDataContainer::createResId("SEPD"), 0, 0));
    m_numData = unk60C->getContainerDataNum(stDataContainer::createResId("SEPD"), 0);
    u32 flags = *reinterpret_cast<u32*>(g_GameGlobal->getHideEtcAppFlag());
    bool unlockedA = flags & 1;
    bool unlockedB = (flags >> 2) & 1;
    bool unlockedC = (flags >> 4) & 1;
    const char* looks[3] = { "NATURE", "FACTORY", "REMAINS" };
    for (int i = 0; i < 5; i++) {
        unk0008[i] = 0;
        m_categoryNum[i] = 0;
        unk5D8[i] = 0;
    }
    memset(m_table, 0, sizeof(m_table));
    for (i = 0; i < m_numData; i++) {
        Data* part = &m_data[i];
        if (strstr(part->m_name, "GIMMICK") || strstr(part->m_name, looks[unk5D0])) {
            int category = 3;
            if (strstr(part->m_name, "BASIC")) category = 0;
            else if (strstr(part->m_name, "DECO")) category = 4;
            else if (strstr(part->m_name, "FIX")) category = 1;
            else if (strstr(part->m_name, "GIMMICK")) category = 2;
            part->unk42 = category;
            int right = part->m_name[strlen(part->m_name) - 1] != 'L';
            m_table[category][right][m_categoryNum[category]] = i;
            if (right == 1) {
                if (part->unk24 == 0 || (part->unk24 == 1 && unlockedA) || (part->unk24 == 2 && unlockedB) || (part->unk24 == 3 && unlockedC)) {
                    unk5D8[category] |= 1ULL << m_categoryNum[category];
                }
                m_categoryNum[category]++;
                unk0008[category]++;
            }
        }
    }
    u32 order[4] = { 0, 1, 2, 4 };
    for (n = 0; n <= 3; n++) {
        for (j = 0; j < unk0008[order[n]]; j++) {
            m_table[3][0][m_categoryNum[3]] = m_table[order[n]][0][j];
            m_table[3][1][m_categoryNum[3]] = m_table[order[n]][1][j];
            if ((unk5D8[n] >> j) & 1) unk5D8[3] |= 1ULL << m_categoryNum[3];
            m_categoryNum[3]++;
            unk0008[3]++;
        }
    }
}

// MATCH-ONLY: the original calls this one out of line.
#pragma auto_inline off
u32 stDataContainer::createResId(const char* name) {
    return *reinterpret_cast<const u32*>(name);
}
#pragma auto_inline reset

muStageEditDataManager::Data* muStageEditDataManager::getDataId(u32 id) {
    if (!m_loaded) {
        return NULL;
    }
    for (u32 i = 0; i < m_numData; i++) {
        if (m_data[i].m_id == id) {
            return &m_data[i];
        }
    }
    return NULL;
}
