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
        unk604.readRequest("/menu/collection/stageEdit.bin", Heaps::MenuResource, 0, 0);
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

static inline const char* findWord(const char* name, const char* word) {
    return strstr(name, word);
}

// Reads the part table: every part goes into the list of its category and variant, and the parts of all the
// categories follow each other in the page that lists everything.
void muStageEditDataManager::setData(stDataContainerData* file) {
    unk60C = stDataMultiContainer::create(file, Heaps::MenuResource);
    m_data = reinterpret_cast<Data*>(unk60C->getContainerData(stDataContainer::createResId("SEPD"), 0, 0));
    m_numData = unk60C->getContainerDataNum(stDataContainer::createResId("SEPD"), 0);
    u32 flags = *reinterpret_cast<u32*>(g_GameGlobal->getHideEtcAppFlag());
    bool unlocked1 = flags & 1;
    bool unlocked2 = (flags >> 2) & 1;
    bool unlocked3 = (flags >> 4) & 1;
    const char* themes[3] = {"NATURE", "FACTORY", "REMAINS"};
    u32 i, j;
    for (i = 0; i < NumCategories; i++) {
        m_numParts[i] = 0;
        m_numUnits[i] = 0;
        m_partUnlocked[i] = 0;
    }
    memset(m_partIndex, 0, sizeof(m_partIndex));
    for (i = 0; i < m_numData; i++) {
        Data* data = &m_data[i];
        if (findWord(data->m_name, "GIMMICK") || findWord(data->m_name, themes[unk5D0])) {
            int category = Category_All;
            if (findWord(data->m_name, "BASIC")) category = Category_Basic;
            else if (findWord(data->m_name, "DECO")) category = Category_Deco;
            else if (findWord(data->m_name, "FIX")) category = Category_Fix;
            else if (findWord(data->m_name, "GIMMICK")) category = Category_Gimmick;
            data->m_category = category;
            int variant = data->m_name[strlen(data->m_name) - 1] != 'L';
            m_partIndex[category][variant][m_numUnits[category]] = i;
            if (variant == 1) {
                if (data->m_unlock == 0 || (data->m_unlock == 1 && unlocked1) ||
                    (data->m_unlock == 2 && unlocked2) || (data->m_unlock == 3 && unlocked3)) {
                    m_partUnlocked[category] |= 1LL << m_numUnits[category];
                }
                m_numUnits[category]++;
                m_numParts[category]++;
            }
        }
    }
    int order[4] = {Category_Basic, Category_Fix, Category_Gimmick, Category_Deco};
    for (i = 0; i <= 3; i++) {
        for (j = 0; j < m_numParts[order[i]]; j++) {
            m_partIndex[Category_All][0][m_numUnits[Category_All]] = m_partIndex[order[i]][0][j];
            m_partIndex[Category_All][1][m_numUnits[Category_All]] = m_partIndex[order[i]][1][j];
            if ((m_partUnlocked[i] >> j) & 1) {
                m_partUnlocked[Category_All] |= 1LL << m_numUnits[Category_All];
            }
            m_numUnits[Category_All]++;
            m_numParts[Category_All]++;
        }
    }
}

// BYTES: setData calls the copy in this unit out of line.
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
