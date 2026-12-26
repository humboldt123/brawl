#define SC_MELEE_FULL
#include <ad/ad_keep_manager.h>
#include <cstring>
#include <gf/gf_archive.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gm/gm_global.h>
#include <revolution/CX/CXCompression.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_stage_adventure_common.h>
#include <types.h>

// This unit's own copy of the release-build report (it prints nothing); stOperatorAdvBgm calls it too. The name
// srReportLessRelease belongs to other modules, so the symbol keeps its address.
extern "C" void fn_27_23B36C(const char* format, ...);

// The tag the jump table file starts with.
static char s_jumpTableTagName[] = "ADSJ";
static u32 s_jumpTableTag = *reinterpret_cast<u32*>(s_jumpTableTagName);

stLoaderStageAdventureCommon::stLoaderStageAdventureCommon() :
    m_commonArchive(nullptr), m_jumpTable(nullptr), m_jumpCount(0), unkE0(0) {
    m_advData = g_GameGlobal->m_advData;
}

stLoaderStageAdventureCommon::~stLoaderStageAdventureCommon() {
    if (m_commonArchive) {
        delete m_commonArchive;
    }
    m_commonArchive = nullptr;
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

void stLoaderStageAdventureCommon::buildFileName() {
    strcpy(m_fileName, "/STAGE/ADVENTURE/ADVENTURE_COMMON.ARC");
}

// Reads and unpacks the common archive into the stage common resource heap (state 1 - 2), keeps it while the adventure
// runs (3, resolving the step jumps), and frees it when asked to (5).
void stLoaderStageAdventureCommon::processBegin() {
    if (!m_unk46) {
        return;
    }
    switch (m_state) {
    case 0:
        if ((u8)_0x47 != 1) {
            m_state = 1;
        }
        break;
    case 1:
        if (g_HeapInfos[Heaps::StageCommonResource].m_name == nullptr) {
            m_state = 5;
        } else {
            buildFileName();
            adKeepManager::getInstance()->createSealInfoResult();
            m_secondaryArchive = new (Heaps::StageCommonResource) gfArchive;
            m_commonArchive = new (Heaps::StageCommonResource) gfArchive;
            int fileSize = gfFileIO::getFileSize(m_fileName);
            u32 bufferSize = gfHeapManager::getMaxFreeSize(Heaps::StageCommonResource) - 0x1800;
            u8* buffer = static_cast<u8*>(gfHeapManager::alloc(Heaps::StageCommonResource, bufferSize));
            m_heapBuffer = buffer;
            m_heapCursor = buffer;
            m_readBuffer = buffer + bufferSize - fileSize;
            m_fileHandle.readRequest(m_fileName, m_readBuffer, 0, 0);
            m_state = 2;
        }
        break;
    case 2:
        if (m_fileHandle.isReady()) {
            int size = CXGetUncompressedSize(m_heapCursor);
            CXUncompressLZ(m_readBuffer, m_heapCursor);
            m_secondaryArchive->setFileImage(m_heapCursor, size, Heaps::StageCommonResource);
            void* data = m_secondaryArchive->getData(Data_Type_Misc, 3, &size, 0xFFFE);
            m_commonArchive->setFileImage(data, size, Heaps::StageCommonResource);
            m_state = 3;
        }
        break;
    case 3:
        if ((u8)_0x47 == 1) {
            m_state = 5;
        }
        updateStepId();
        break;
    case 5:
        if (m_secondaryArchive) {
            delete m_secondaryArchive;
        }
        if (m_commonArchive) {
            delete m_commonArchive;
        }
        gfHeapManager::free(m_heapBuffer);
        adKeepManager::getInstance()->releaseSealInfoResult();
        m_commonArchive = nullptr;
        m_heapBuffer = nullptr;
        m_secondaryArchive = nullptr;
        if ((u8)_0x47 == 1) {
            m_state = 6;
        } else {
            m_state = 0;
        }
        break;
    }
}

// The entry of a jump id.
static inline bool getJumpData(stLoaderStageAdventureCommon* loader, u32 jumpId, stAdvJumpData** jumpData) {
    if (loader->m_jumpTable == nullptr) {
        return false;
    }
    for (u32 i = 0; i < loader->m_jumpCount; i++) {
        stAdvJumpData* data = &loader->m_jumpTable[i];
        if (data->m_jumpId == jumpId) {
            *jumpData = data;
            return true;
        }
    }
    fn_27_23B36C("MapConnectTable Not Found(jumpID = %x)\n");
    return false;
}

// The jump id of the entrance of a step (-1 for none).
static inline u32 getEntranceJumpId(stLoaderStageAdventureCommon* loader, u32 stepId) {
    if (loader->m_jumpTable == nullptr) {
        return -1;
    }
    for (u32 i = 0; i < loader->m_jumpCount; i++) {
        stAdvJumpData* jumpData = &loader->m_jumpTable[i];
        if (jumpData->m_stepId == stepId && jumpData->m_isEntrance == 1) {
            return jumpData->m_jumpId;
        }
    }
    fn_27_23B36C("Fighter Start Position Not Found.\n");
    return -1;
}

static inline void setStartDirection(s8 dir) {
    g_GameGlobal->m_modeMelee->m_playersInitData[0]._0x9[0] = dir;
    g_GameGlobal->m_modeMelee->m_playersInitData[1]._0x9[0] = dir;
}

// TODO: updateStepId is 99.7%: in both table searches the native code keeps the key in r4 and the entry in r3 (ours
// swaps them); tried argument orders, swapped compares and a result variable.
// Request 6 enters the current step through its entrance, request 3 follows the jump in unk628: the step, its start
// position and the start direction come from the jump table.
// HYPOTHESIS: the meaning of the requests.
void stLoaderStageAdventureCommon::updateStepId() {
    switch (m_advData->m_saveRequest) {
    case 6: {
        stAdvJumpData* jumpData = nullptr;
        loadJumpTable();
        u32 jumpId = getEntranceJumpId(this, m_advData->m_itemGenKind);
        m_advData->unk628 = jumpId;
        if (jumpId != -1) {
            if (getJumpData(this, m_advData->unk628, &jumpData)) {
                m_advData->m_itemGenKind = jumpData->m_stepId;
                memset(m_advData->m_nextStartPosNodeName, 0, sizeof(m_advData->m_nextStartPosNodeName));
                strncpy(m_advData->m_nextStartPosNodeName, jumpData->m_startPosNodeName, 0x1F);
                if (jumpData->m_isFacingRight == 0) {
                    setStartDirection(-1);
                } else {
                    setStartDirection(1);
                }
            }
        }
        m_advData->unk624 = m_advData->m_itemGenKind;
        m_advData->m_saveRequest = 0;
        break;
    }
    case 3: {
        stAdvJumpData* jumpData = nullptr;
        if (getJumpData(this, m_advData->unk628, &jumpData)) {
            m_advData->m_itemGenKind = jumpData->m_stepId;
            m_advData->unk624 = m_advData->m_itemGenKind;
            memset(m_advData->m_nextStartPosNodeName, 0, sizeof(m_advData->m_nextStartPosNodeName));
            strncpy(m_advData->m_nextStartPosNodeName, jumpData->m_startPosNodeName, 0x1F);
            if (jumpData->m_isFacingRight == 0) {
                setStartDirection(-1);
            } else {
                setStartDirection(1);
            }
        }
        m_advData->m_saveRequest = 0;
        break;
    }
    }
}

extern "C" void fn_27_23B36C(const char* format, ...) { }

// BYTES: updateStepId calls the table loader out of line.
#pragma dont_inline on
// The jump table of the current step's area (file index: the top byte of the step id).
void stLoaderStageAdventureCommon::loadJumpTable() {
    stAdvJumpTableHeader* header = static_cast<stAdvJumpTableHeader*>(
        m_commonArchive->getData(Data_Type_Misc, (u32)m_advData->m_itemGenKind >> 24, 0xFFFE));
    if (header != NULL && header->m_tag == s_jumpTableTag) {
        u32 count = header->m_count;
        m_jumpTable = reinterpret_cast<stAdvJumpData*>(reinterpret_cast<u8*>(header) + header->m_offset);
        m_jumpCount = count;
    } else {
        m_jumpTable = NULL;
        m_jumpCount = 0;
    }
}

#pragma dont_inline reset

bool stLoaderStageAdventureCommon::isLoad() {
    return stLoader::isLoad();
}

void stLoaderStageAdventureCommon::getAdvRadarRes(void** radarData, int* radarSize, void** radarModel, int* radarModelSize) {
    *radarData = nullptr;
    *radarModel = nullptr;
    *radarSize = 0;
    *radarModelSize = 0;
    *radarData = m_secondaryArchive->getData(Data_Type_Misc, 7, radarSize, 0xFFFE);
    *radarModel = m_secondaryArchive->getData(Data_Type_Model, 0, radarModelSize, 0xFFFE);
}
