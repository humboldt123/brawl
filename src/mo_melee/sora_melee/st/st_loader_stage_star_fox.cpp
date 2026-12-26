#include <cstring>
#include <gf/gf_archive.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <st/loader/st_loader_stage_star_fox.h>
#include <st/st_melee.h>
#include <types.h>

// MATCH-ONLY: the native code reads the 16-bit stage kind unsigned, not through the signed enum bitfield.
static inline u32 getStageKind(gmGlobalModeMelee* melee) {
    return *reinterpret_cast<u16*>(reinterpret_cast<u8*>(&melee->m_meleeInitData) + 0x12);
}

stLoaderStageStarFox::stLoaderStageStarFox() {
    m_partIndex = 0;
    m_loadedStageKind = 0;
    m_isLocked = false;
    m_table[0] = 0;
    m_table[1] = 1;
    m_table[2] = 2;
    m_table[3] = 3;
}

stLoaderStageStarFox::~stLoaderStageStarFox() {
    if (m_archive) {
        delete m_archive;
    }
    if (m_secondaryArchive) {
        delete m_secondaryArchive;
    }
    if (m_fileArchive) {
        delete m_fileArchive;
    }
    if (m_effectArchive) {
        delete m_effectArchive;
    }
    if (m_secondaryData) {
        gfHeapManager::free(m_secondaryData);
    }
    if (m_fileData) {
        gfHeapManager::free(m_fileData);
    }
    if (m_effectData) {
        gfHeapManager::free(m_effectData);
    }
    m_archive = nullptr;
    m_secondaryArchive = nullptr;
    m_fileArchive = nullptr;
    m_effectArchive = nullptr;
    m_secondaryData = nullptr;
    m_fileData = nullptr;
    m_effectData = nullptr;
}

void stLoaderStageStarFox::buildFileName() {
    static const char* s_starFoxParts[] = { "ASTEROID", "BATTLESHIP", "CORNERIA", "SPACE" };
    static const char* s_emblemParts[] = { "00", "01", "02" };

    memset(m_fileName, 0, sizeof(m_fileName));
    if (getStageKind(m_globalModeMelee) == 0x13) {
        strcpy(m_fileName, "/STAGE/MELEE/STGSTARFOX_");
        strcat(m_fileName, s_starFoxParts[m_partIndex]);
    } else {
        strcpy(m_fileName, "/STAGE/MELEE/STGEMBLEM_");
        strcat(m_fileName, s_emblemParts[m_partIndex]);
    }
    strcat(m_fileName, ".PAC");
    m_loadedStageKind = getStageKind(m_globalModeMelee);
}

// Loads one part after another: reads its archive, unpacks the nested archive, hands it to the stage and drops both once
// the stage has changed to the part.
void stLoaderStageStarFox::processBegin() {
    if ((u8)_0x45[1] != 0) {
        switch (m_state) {
        case 0:
            if ((u8)_0x45[2] != true && m_isLocked != true) {
                u16 stageKind = m_globalModeMelee->m_meleeInitData.m_stageKind;
                if (stageKind == 0x13 || stageKind == 0x19) {
                    m_state = 1;
                }
            }
            break;
        case 1:
            if (m_archive == NULL) {
                m_archive = new ((Heaps::HeapType)0x11) gfArchive();
            }
            m_partIndex = m_table[m_tableIndex];
            buildFileName();
            if (m_archive->readFileRequest(m_fileName, (Heaps::HeapType)0x11, 0, false, (Heaps::HeapType)0xFF) == true) {
                m_secondaryArchive = new ((Heaps::HeapType)0x11) gfArchive();
                m_state = 2;
                return;
            }
            break;
        case 2:
            if (m_archive->unk9) {
                int size;
                void* data = m_archive->getData(Data_Type_Misc, 1, &size, 0xFFFE);
                m_secondaryArchive->setFileImage(data, size, (Heaps::HeapType)0x11);
                m_state = 3;
                return;
            }
            break;
        case 3:
            if (m_stage != NULL) {
                static_cast<stMelee*>(m_stage)->unk1A8 = m_secondaryArchive;
                static_cast<stMelee*>(m_stage)->setChangeSceneNumber(m_partIndex);
                if (static_cast<stMelee*>(m_stage)->checkChangeScene() == true || (u8)_0x45[2] == true || m_loadedStageKind != m_globalModeMelee->m_meleeInitData.m_stageKind || m_partIndex != m_table[m_tableIndex]) {
                    m_state = 5;
                    static_cast<stMelee*>(m_stage)->unk1A8 = NULL;
                    static_cast<stMelee*>(m_stage)->resetChangeScene();
                    if (++m_tableIndex >= m_tableNum) {
                        shuffuleTable(m_tableNum);
                        return;
                    }
                }
            } else if ((u8)_0x45[2] == true || m_loadedStageKind != m_globalModeMelee->m_meleeInitData.m_stageKind || m_partIndex != m_table[m_tableIndex]) {
                m_state = 5;
            }
            break;
        case 5:
            if (m_archive != NULL) {
                delete m_archive;
            }
            if (m_secondaryArchive != NULL) {
                delete m_secondaryArchive;
            }
            m_archive = NULL;
            m_secondaryArchive = NULL;
            if ((u8)_0x45[2] == true) {
                m_state = 6;
                return;
            }
            m_state = 0;
            break;
        }
    }
}

void stLoaderStageStarFox::setStage(Stage* stage) {
    m_stage = stage;
}

// Shuffles the four parts (only a four part table is shuffled), never starting with the part that ended the last round.
void stLoaderStageStarFox::shuffuleTable(int num) {
    m_tableIndex = 0;
    int last = m_table[3];
    m_tableNum = num;
    if (num == 4) {
        for (int i = 0; i < 32; i++) {
            int a = randi(4);
            int b = randi(4);
            u8 tmp = m_table[a];
            m_table[a] = m_table[b];
            m_table[b] = tmp;
        }
        u8 first = m_table[0];
        if (last == first) {
            m_table[0] = m_table[1];
            m_table[1] = first;
        }
    }
}

bool stLoaderStageStarFox::isLoad() {
    return stLoader::isLoad();
}
