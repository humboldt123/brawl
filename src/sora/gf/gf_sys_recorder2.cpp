// BYTES: the static init stores the gfReturnStatusCallback vtable before the derived one, so the base class needs
// the constructor that this macro switches on.
#define MU_NAME_CPP
#include <cstdio>
#include <cstring>
#include <gf/gf_collection_io.h>
#include <gf/gf_error_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_shutdown_manager.h>
#include <gf/gf_sys_recorder2.h>
#include <gm/gm_global.h>
#include <nt/nt_etc_xchg.h>
#include <revolution/nand/NANDCheck.h>
#include <types.h>

extern "C" u32 NETCalcCRC32(const u8* data, u32 len);
extern "C" s32 DVDCancelAll();
extern "C" int fn_800208E8(const char* name, int arg1); // map: gfFileIO::setPermissionNANDFile (gf_file_io.cpp)

// HYPOTHESIS: one file of the save data on the NAND; m_unk12 means the file has two copies (0.bin, 1.bin).
struct gfSysRecorder2FileInfo {
    int m_id;
    char m_name[12];
    u8 m_unk10;
    u8 m_unk11;
    u8 m_unk12;
    u8 m_unk13;
};

// HYPOTHESIS: data names are the split's labels.
gfSysRecorder2FileInfo lbl_80422F70[5] = {
    { 0, "autosv", 0, 0, 1, 0 },
    { 1, "advsv", 0, 0, 1, 0 },
    { 2, "net", 0, 0, 1, 0 },
    { 3, "collect.vff", 0, 0, 0, 1 },
    { 4, "banner.bin", 0, 0, 0, 0 },
};
char lbl_80422FD4[2][6] = { "0.bin", "1.bin" };
gfSRPermitRebootCallback lbl_804953A0;
gfSysRecorder2* lbl_805A0078;

gfSysRecorder2* gfSysRecorder2::createInstance(Heaps::HeapType heap) {
    if (lbl_805A0078) {
        return NULL;
    }
    lbl_805A0078 = new (heap) gfSysRecorder2();
    if (lbl_805A0078) {
        lbl_805A0078->m_heap = heap;
    }
    return lbl_805A0078;
}

bool gfSysRecorder2::isEnable(int kind) {
    u8 flags = g_GameGlobal->getEnableSaveLoad();
    return flags & (1 << kind);
}

// HYPOTHESIS: a lookup of the file table by id.
static gfSysRecorder2FileInfo* getFileInfo(int id) {
    gfSysRecorder2FileInfo* info = NULL;
    for (int i = 0; i < 5; i++) {
        if (lbl_80422F70[i].m_id == id) {
            info = &lbl_80422F70[i];
            break;
        }
    }
    return info;
}

void gfSysRecorder2::getCollectionVFName(char* buf) {
    sprintf(buf, "nand:/%s", getFileInfo(3)->m_name);
}

gfSysRecorder2::gfSysRecorder2() {
    m_busy = 0;
    m_require[0].m_kind = 6;
    m_require[0].m_unk4 = 0;
    m_require[0].m_unk8 = 0;
    m_buffer = NULL;
    m_bufferSize = 0;
    m_result = 0;
    m_checkResult = 0;
    m_unk8C = NULL;
    m_unk90 = NULL;
    m_unk94 = NULL;
    m_exchange = NULL;
    m_vfMounted = false;
}

gfSysRecorder2::~gfSysRecorder2() {
    if (m_buffer) {
        gfHeapManager::free(m_buffer);
        m_buffer = NULL;
    }
    if (m_unk8C) {
        gfHeapManager::free(m_unk8C);
        m_unk8C = NULL;
    }
    if (m_unk90) {
        gfHeapManager::free(m_unk90);
        m_unk90 = NULL;
    }
    if (m_unk94) {
        gfHeapManager::free(m_unk94);
        m_unk94 = NULL;
    }
    if (m_exchange) {
        delete m_exchange;
        m_exchange = NULL;
    }
}

void gfSysRecorder2::dropInstance() {
    if (lbl_805A0078) {
        delete lbl_805A0078;
        lbl_805A0078 = NULL;
    }
    lbl_804953A0.m_canReturn = true;
    g_gfShutdownManager.unkC = true;
}

void gfSysRecorder2::update() {
    bool shutdown = false;
    if (g_gfShutdownManager.m_reset || g_gfShutdownManager.m_powerOff || g_gfShutdownManager.m_returnToWiiMenu) {
        shutdown = true;
    }
    if (shutdown && gfErrorManager::getInstance() && gfErrorManager::getInstance()->m_isSuspended &&
        !gfErrorManager::getInstance()->m_isFatal) {
        lbl_804953A0.m_canReturn = true;
        g_gfShutdownManager.unkC = true;
        return;
    }
    switch (m_busy) {
    case 1:
        _processCheck();
        break;
    case 2:
        _processRenew();
        if (m_busy == 0) {
            lbl_804953A0.m_canReturn = true;
            g_gfShutdownManager.unkC = true;
        }
        break;
    case 3:
        _processSave();
        if (m_busy == 0) {
            lbl_804953A0.m_canReturn = true;
            g_gfShutdownManager.unkC = true;
        }
        break;
    case 4:
        _processLoad();
        break;
    }
}

bool gfSysRecorder2::requestCheck(Heaps::HeapType heap, int kind) {
    if (m_busy != 0) {
        return false;
    }
    m_busy = 1;
    m_step = 0;
    m_unkF9 = 0;
    m_unk100 = 0;
    m_requestHeap = heap;
    m_waitFile = false;
    m_unkF8_4 = false;
    m_unkF8_3 = false;
    m_isKind8 = kind == 8;
    m_isKind7 = kind == 7;
    bool special = kind == 8 || kind == 7;
    if (special) {
        kind = 0;
    }
    m_kind = kind;
    m_unkFC = 0;
    m_result = 0;
    m_checkResult = 0;
    if (kind == 0) {
        m_step = 4;
    }
    return true;
}

bool gfSysRecorder2::requestRenew(Heaps::HeapType heap, int kind) {
    if (m_busy != 0) {
        return false;
    }
    m_busy = 2;
    m_step = 4;
    m_unkF9 = 0;
    m_unk100 = 0;
    m_waitFile = false;
    m_unkF8_4 = false;
    m_unkF8_3 = false;
    m_isKind8 = kind == 8;
    m_isKind7 = kind == 7;
    bool special = kind == 8 || kind == 7;
    if (special) {
        kind = 0;
    }
    m_kind = kind;
    m_requestHeap = heap;
    m_result = 0;
    if (m_unk8C) {
        gfHeapManager::free(m_unk8C);
        m_unk8C = NULL;
    }
    if (m_unk90) {
        gfHeapManager::free(m_unk90);
        m_unk90 = NULL;
    }
    if (m_unk94) {
        gfHeapManager::free(m_unk94);
        m_unk94 = NULL;
    }
    if (m_exchange) {
        delete m_exchange;
        m_exchange = NULL;
    }
    if (m_isKind8 || m_kind == 4) {
        m_step = 0;
    } else if (m_kind == 3) {
        m_step = 2;
    }
    lbl_804953A0.m_canReturn = false;
    g_gfShutdownManager.unkC = false;
    return true;
}

// HYPOTHESIS: the NAND works in blocks of 16 KiB and the file system keeps its table in units of eight blocks.
static inline u16 blocksOf(u32 bytes) {
    return (bytes + 0x3FFF) >> 14;
}

static inline u16 tableUnits(const u16& blocks) {
    u16 units = blocks / 8;
    if (blocks % 8) {
        units++;
    }
    return units;
}

void gfSysRecorder2::getRequire(int kind, int* files, int* blocks, bool noExtra) {
    u32 systemSize = GameGlobal::getSaveDataSize() + 4;
    if (systemSize & 0x1F) {
        systemSize += 0x20 - (systemSize & 0x1F);
    }
    u32 adventureSize = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
    if (adventureSize & 0x1F) {
        adventureSize += 0x20 - (adventureSize & 0x1F);
    }
    int systemPair = (u16)((systemSize + 0x3FFF) >> 14) * 2;
    int adventureBlocks = ((adventureSize + 0x3FFF) >> 14);
    u16 used = (u16)(((systemSize + 0x3FFF) >> 14) * 2) + (u16)(((adventureSize + 0x3FFF) >> 14) * 2) + 2;
    u32 freeBytes = (0x400 - (u16)(used + 3)) << 14;
    int systemBlocks = ((systemSize + 0x3FFF) >> 14);
    u32 extraBytes = noExtra ? 0 : 0x10;
    int adventurePair = (u16)((adventureSize + 0x3FFF) >> 14) * 2;
    int extraFiles = noExtra ? 0 : 1;
    switch (kind) {
    case 8:
        *files = extraFiles + 8;
        *blocks = tableUnits(adventurePair + systemPair + 4 + blocksOf(freeBytes) + blocksOf(extraBytes));
        break;
    case 7:
        *files = extraFiles + 6;
        *blocks = tableUnits(((u16)((extraBytes + 0x3FFF) >> 14)) + ((u16)systemBlocks + (u16)adventureBlocks + 1) * 2);
        break;
    case 0:
        *files = extraFiles + 2;
        *blocks = tableUnits(((u16)((extraBytes + 0x3FFF) >> 14)) + systemPair);
        break;
    case 1:
        *files = 2;
        *blocks = tableUnits(adventurePair);
        break;
    case 2:
        *files = 2;
        *blocks = 1;
        break;
    case 3:
        *files = 1;
        *blocks = tableUnits(blocksOf(freeBytes));
        break;
    case 4:
        *files = 1;
        *blocks = 1;
        break;
    }
}

void* gfSysRecorder2::getBuffer(int kind) {
    if (m_busy != 0) {
        return NULL;
    }
    u32 size = 0;
    if (kind == 0) {
        u32 dataSize = GameGlobal::getSaveDataSize();
        size = 0;
        if (kind == 0 || kind == 2) {
            size = dataSize + 4;
            if (size & 0x1F) {
                size += 0x20 - (size & 0x1F);
            }
        } else if (kind == 1) {
            size = (dataSize + 4) * 0x33;
            if (size & 0x1F) {
                size += 0x20 - (size & 0x1F);
            }
        }
    } else if (kind == 2) {
        size = 0;
        if (kind == 0 || kind == 2) {
            size = 0x2820;
        } else if (kind == 1) {
            size = 0x7F9A0;
        }
    } else if (kind == 1) {
        size = GameGlobal::getAdventureSaveDataSize() + 4;
    }
    if (size == 0) {
        return NULL;
    }
    if (m_bufferSize < size) {
        if (m_buffer) {
            gfHeapManager::free(m_buffer);
        }
        m_buffer = gfHeapManager::alloc(m_heap, size, 0x20);
        m_bufferSize = size;
    }
    m_saveSize = size;
    m_saveBuffer = m_buffer;
    return m_buffer;
}

bool gfSysRecorder2::saveSystem() {
    return _save(0, 0);
}

bool gfSysRecorder2::saveAdventure(u32 index) {
    if (index >= 0x33) {
        return false;
    }
    return _save(1, index);
}

bool gfSysRecorder2::saveWifi() {
    return _save(2, 0);
}

bool gfSysRecorder2::loadSystem(Heaps::HeapType heap) {
    return _load(heap, 0, 0);
}

bool gfSysRecorder2::loadAdventure(Heaps::HeapType heap, u32 index) {
    if (index != 0 && index > 0x33) {
        return false;
    }
    return _load(heap, 1, index);
}

bool gfSysRecorder2::loadWifi(Heaps::HeapType heap) {
    return _load(heap, 2, 0);
}

void gfSysRecorder2::_processCheck() {
    if (m_waitFile) {
        if (!m_handle.isReady()) {
            return;
        }
        m_waitFile = false;
    }
    switch (m_step) {
    case 4:
        m_handle.checkFileRequest("nand:/wc24pubk.mod");
        m_waitFile = true;
        m_step = 5;
        break;
    case 5:
        if (m_handle.getReturnStatus() == 0) {
            m_unkF8_4 = true;
        }
        m_step = 0;
        break;
    case 0: {
        bool failed = false;
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            failed = true;
        }
        if (info) {
            int copy = m_unk100;
            char path[0x80];
            strcpy(path, "nand:/");
            strcat(path, info->m_name);
            if (info->m_unk12) {
                strcat(path, lbl_80422FD4[copy]);
            }
            switch (m_kind) {
            case 0:
            case 1:
            case 2:
            case 4:
                m_handle.readRequest(path, m_requestHeap, 0, 0);
                break;
            case 3:
                m_handle.mountVF(0, path);
                break;
            default:
                failed = true;
                break;
            }
        }
        if (failed) {
            if (m_vfMounted) {
                m_handle.unmountVF(0);
                m_waitFile = true;
            }
            m_result = 3;
            m_step = 3;
        } else {
            m_step = 1;
            m_waitFile = true;
        }
        break;
    }
    case 1: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        int status = m_handle.getReturnStatus();
        switch (m_kind) {
        case 3:
            if (status == 0 || status == 10) {
                m_unkFC |= 8;
                if (status == 0) {
                    m_vfMounted = true;
                }
            }
            break;
        case 4:
            m_unkF9 |= 0x10;
            if (status == 0) {
                u32 size = m_handle.getSize();
                u8* buffer = static_cast<u8*>(m_handle.getBuffer());
                if (buffer && (size + 0x3FFF) >> 14 == 2) {
                    m_unkF9 &= ~0x10;
                    if (size == 0x72A0 && NETCalcCRC32(buffer, size) == 0xC9DFCAAA) {
                        m_unkFC |= 0x10;
                    }
                }
                gfHeapManager::free(buffer);
            }
            break;
        default:
            if (status == 0) {
                bool valid;
                u32 stored;
                u32 size = m_handle.getSize();
                u8* buffer = static_cast<u8*>(m_handle.getBuffer());
                u32 expected = 0;
                switch (m_kind) {
                case 0:
                    expected = GameGlobal::getSaveDataSize() + 4;
                    if (expected & 0x1F) {
                        expected += 0x20 - (expected & 0x1F);
                    }
                    break;
                case 1:
                    expected = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
                    if (expected & 0x1F) {
                        expected += 0x20 - (expected & 0x1F);
                    }
                    break;
                case 2:
                    expected = 0x2820;
                    break;
                }
                if (expected == size) {
                    valid = true;
                    if (m_kind == 1) {
                        u32 entrySize = GameGlobal::getAdventureSaveDataSize() + 4;
                        for (int i = 0; i < 0x33; i++) {
                            u8* entry = buffer + entrySize * i;
                            void* end = entry + (entrySize - 4);
                            stored = *static_cast<u32*>(end);
                            u32 crc = NETCalcCRC32(entry, entrySize - 4);
                            if (crc != stored) {
                                valid = false;
                                break;
                            }
                        }
                    } else {
                        void* end = buffer + (size - 4);
                        stored = *static_cast<u32*>(end);
                        u32 crc = NETCalcCRC32(buffer, size - 4);
                        valid = crc == stored;
                        if (valid && m_kind == 0) {
                            valid = GameGlobal::checkSaveData(buffer);
                        }
                    }
                    if (valid) {
                        m_unkFC |= 1 << (m_kind + m_unk100 * 8);
                    }
                } else if ((expected + 0x3FFF) >> 14 != (size + 0x3FFF) >> 14) {
                    m_unkF9 |= static_cast<u8>(1 << m_kind);
                }
                gfHeapManager::free(m_handle.getBuffer());
            } else if (status == 1) {
                m_unkF9 |= static_cast<u8>(1 << m_kind);
                m_unkFC &= ~(1 << m_kind);
                m_unkFC &= ~(1 << (m_kind + 8));
                m_unk100 = 1;
            }
            break;
        }
        if (info->m_unk12 && m_unk100 == 0) {
            m_unk100 = 1;
            m_step = 0;
            break;
        }
        if (m_isKind8 || m_isKind7) {
            m_unk100 = 0;
            m_kind++;
            if (m_kind != (m_isKind8 ? 5 : 3)) {
                m_step = 0;
                break;
            }
        }
        m_step = 2;
        break;
    }
    case 2:
        m_checkResult = 0;
        if (m_isKind8 || m_isKind7) {
            if (m_unkF9) {
                m_require[0].m_kind = 8;
                getRequire(8, &m_require[0].m_unk4, &m_require[0].m_unk8, m_unkF8_4);
                m_require[1].m_kind = 6;
                m_require[1].m_unk4 = 0;
                m_require[1].m_unk8 = 0;
                m_checkResult = 2;
            } else {
                int num = 0;
                if (!(m_unkFC & 1) && !(m_unkFC & 0x100)) {
                    m_require[0].m_kind = 0;
                    getRequire(0, &m_require[0].m_unk4, &m_require[0].m_unk8, m_unkF8_4);
                    m_require[1].m_kind = 1;
                    getRequire(1, &m_require[1].m_unk4, &m_require[1].m_unk8, true);
                    m_require[2].m_kind = 2;
                    getRequire(2, &m_require[2].m_unk4, &m_require[2].m_unk8, true);
                    num = 3;
                } else {
                    if (!(m_unkFC & 2) && !(m_unkFC & 0x200)) {
                        m_require[0].m_kind = 1;
                        getRequire(1, &m_require[0].m_unk4, &m_require[0].m_unk8, true);
                        num = 1;
                    }
                    if (!(m_unkFC & 4) && !(m_unkFC & 0x400)) {
                        m_require[num].m_kind = 2;
                        getRequire(2, &m_require[num].m_unk4, &m_require[num].m_unk8, true);
                        num++;
                    }
                }
                if (m_isKind8) {
                    if (!(m_unkFC & 8)) {
                        m_require[num].m_kind = 3;
                        getRequire(3, &m_require[num].m_unk4, &m_require[num].m_unk8, true);
                        num++;
                    }
                    if (!(m_unkFC & 0x10)) {
                        m_require[num].m_kind = 4;
                        getRequire(4, &m_require[num].m_unk4, &m_require[num].m_unk8, true);
                        num++;
                    }
                }
                m_require[num].m_kind = 6;
                m_require[num].m_unk4 = 0;
                m_require[num].m_unk8 = 0;
                if (num != 0) {
                    m_checkResult = 1;
                }
            }
        } else {
            int kind = m_kind;
            const int& checkKind = m_kind;
            gfSysRecorder2FileInfo* info = getFileInfo(kind);
            bool missing = false;
            if (info->m_unk12) {
                if (!(m_unkFC & (1 << checkKind)) && !(m_unkFC & (1 << (checkKind + 8)))) {
                    missing = true;
                }
            } else if (!(m_unkFC & (1 << checkKind))) {
                missing = true;
            }
            if (missing) {
                m_require[0].m_kind = kind;
                getRequire(kind, &m_require[0].m_unk4, &m_require[0].m_unk8, true);
                m_require[1].m_kind = 6;
                m_require[1].m_unk4 = 0;
                m_require[1].m_unk8 = 0;
                m_checkResult = 1;
            }
        }
        if (m_vfMounted) {
            m_handle.unmountVF(0);
            m_waitFile = true;
        }
        m_step = 3;
        break;
    case 3:
        m_vfMounted = false;
        m_result = 0;
        m_busy = 0;
        break;
    }
}

// HYPOTHESIS: the saved data ends with the CRC-32 of the rest.
static inline void setCRC(void* data, u32 size) {
    *reinterpret_cast<u32*>(static_cast<u8*>(data) + (size - 4)) = NETCalcCRC32(static_cast<const u8*>(data), size - 4);
}

void gfSysRecorder2::_processRenew() {
    char path[0x80];
    if (m_waitFile) {
        if (!m_handle.isReady()) {
            return;
        }
        m_waitFile = false;
    }
    switch (m_step) {
    case 0:
        m_handle.readRequest("/system/banner0.bin", m_requestHeap, 0, 0);
        m_step = 1;
        m_waitFile = true;
        break;
    case 1:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        m_unk90 = m_handle.getBuffer();
        if (!m_unk90) {
            returnToIdle(3);
            break;
        }
        if (m_isKind8) {
            m_step = 2;
        } else {
            m_step = 4;
        }
        break;
    case 2:
        m_handle.readRequest("/system/SAVESAMPLE.PAC", m_requestHeap, 0, 0);
        m_waitFile = true;
        m_step = 3;
        break;
    case 3:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        m_unk94 = m_handle.getBuffer();
        if (!m_unk94) {
            returnToIdle(3);
            break;
        }
        m_archive.setFileImage(m_unk94, m_handle.getSize(), m_requestHeap);
        m_step = 4;
        break;
    case 4: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            returnToIdle(3);
            break;
        }
        int copy = m_unk100;
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        m_handle.del(path);
        m_waitFile = true;
        m_step = 5;
        break;
    }
    case 5: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (info->m_unk12 && m_unk100 == 0) {
            m_unk100++;
            m_step = 4;
            break;
        }
        m_unk100 = 0;
        if (m_isKind8 || m_isKind7) {
            m_kind++;
            if (m_kind != (m_isKind8 ? 5 : 3)) {
                m_step = 4;
                break;
            }
            m_kind = 0;
        }
        if (m_kind == 0) {
            m_handle.checkFileRequest("nand:/wc24pubk.mod");
            m_waitFile = true;
            m_step = 6;
        } else {
            m_step = 8;
        }
        break;
    }
    case 6:
        if (m_handle.getReturnStatus() == 0) {
            m_unkF8_4 = true;
        }
        if (!m_exchange) {
            Heaps::HeapType heap = m_requestHeap;
            m_exchange = new (heap) nteExchange(heap);
        }
        if (m_exchange) {
            if (m_exchange->_requestJob(4, 0)) {
                m_step = 7;
                break;
            }
            delete m_exchange;
            m_exchange = NULL;
        }
        m_step = 8;
        break;
    case 7:
        if (m_exchange) {
            if (!m_exchange->m_jobDone) {
                break;
            }
            if (m_exchange->m_result == 0) {
                m_exchange->dl_deleteDLTask();
            }
            delete m_exchange;
            m_exchange = NULL;
        }
        m_step = 8;
        break;
    case 8: {
        u32 blocks = 0;
        u32 files = 0;
        u32 answer = 0;
        u32 systemSize = GameGlobal::getSaveDataSize() + 4;
        if (systemSize & 0x1F) {
            systemSize += 0x20 - (systemSize & 0x1F);
        }
        u32 adventureSize = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
        if (adventureSize & 0x1F) {
            adventureSize += 0x20 - (adventureSize & 0x1F);
        }
        int systemPair = (u16)((systemSize + 0x3FFF) >> 14) * 2;
        u32 adventureBlocks = ((adventureSize + 0x3FFF) >> 14);
        u32 systemBlocks = ((systemSize + 0x3FFF) >> 14);
        u16 used = (u16)(((systemSize + 0x3FFF) >> 14) * 2) + (u16)(((adventureSize + 0x3FFF) >> 14) * 2) + 2;
        u32 freeBytes = (0x400 - (u16)(used + 3)) << 14;
        int adventurePair = (u16)((adventureSize + 0x3FFF) >> 14) * 2;
        if (m_isKind8) {
            files = 8;
            blocks = adventurePair + systemPair + blocksOf(freeBytes) + 4;
            if (!m_unkF8_4) {
                files = 9;
                blocks++;
            }
        } else if (m_isKind7) {
            files = 6;
            blocks = ((u16)systemBlocks + (u16)adventureBlocks + 1) * 2;
            if (!m_unkF8_4) {
                files = 7;
                blocks++;
            }
        } else {
            switch (m_kind) {
            case 0:
                blocks = systemPair;
                files = 2;
                if (!m_unkF8_4) {
                    blocks++;
                    files = 3;
                }
                break;
            case 1:
                blocks = adventurePair;
                files = 2;
                break;
            case 2:
                blocks = 2;
                files = 2;
                break;
            case 3:
                files = 1;
                blocks = blocksOf(freeBytes);
                break;
            case 4:
                blocks = 2;
                files = 1;
                break;
            }
        }
        if (NANDCheck(blocks, files, &answer) != 0) {
            returnToIdle(3);
        } else if (answer != 0) {
            if (answer & 5) {
                returnToIdle(2);
            } else if (answer & 0xA) {
                returnToIdle(1);
            } else {
                returnToIdle(3);
            }
            break;
        }
        m_handle.createDirRequest("nand:/");
        m_waitFile = true;
        m_step = 9;
        break;
    }
    case 9:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        if (m_kind == 0 && !m_unkF8_4) {
            m_step = 10;
        } else {
            m_step = 12;
        }
        break;
    case 10:
        if (m_unk8C) {
            gfHeapManager::free(m_unk8C);
            m_unk8C = NULL;
        }
        m_unk8C = gfHeapManager::alloc(m_requestHeap, 0x10, 0x20);
        if (!m_unk8C) {
            returnToIdle(3);
            break;
        }
        memset(m_unk8C, 0, 0x10);
        m_handle.writeRequest("nand:/wc24pubk.mod", m_unk8C, 0x10, 0);
        m_waitFile = true;
        m_step = 11;
        break;
    case 11:
        m_handle.getReturnStatus();
        if (m_unk8C) {
            gfHeapManager::free(m_unk8C);
            m_unk8C = NULL;
        }
        fn_800208E8("nand:/wc24pubk.mod", 0x3D);
        m_step = 12;
        break;
    case 12: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            returnToIdle(3);
            break;
        }
        int const& copy = static_cast<int>(m_unk100);
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        if (info->m_unk13) {
            u32 systemSize = GameGlobal::getSaveDataSize() + 4;
            if (systemSize & 0x1F) {
                systemSize += 0x20 - (systemSize & 0x1F);
            }
            u32 adventureSize = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
            if (adventureSize & 0x1F) {
                adventureSize += 0x20 - (adventureSize & 0x1F);
            }
            u16 used = (u16)(((systemSize + 0x3FFF) >> 14) * 2) + (u16)(((adventureSize + 0x3FFF) >> 14) * 2) + 2;
            m_handle.createVFSystemFile(path, (0x400 - (u16)(used + 3)) << 14);
            m_waitFile = true;
            m_step = 14;
        } else {
            m_step = 13;
        }
        break;
    }
    case 13: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            returnToIdle(3);
            break;
        }
        int const& copy = static_cast<int>(m_unk100);
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        if (m_unk100 == 0) {
            if (m_unk8C) {
                gfHeapManager::free(m_unk8C);
                m_unk8C = NULL;
            }
            switch (m_kind) {
            case 0: {
                u32 size = GameGlobal::getSaveDataSize() + 4;
                if (size & 0x1F) {
                    size += 0x20 - (size & 0x1F);
                }
                m_unk8C = gfHeapManager::alloc(m_requestHeap, size, 0x20);
                if (!m_unk8C) {
                    returnToIdle(3);
                    break;
                }
                g_GameGlobal->getSaveData(m_unk8C);
                u8* save = static_cast<u8*>(m_unk8C);
                u32 crc = NETCalcCRC32(save, size - 4);
                void* end = save + size;
                static_cast<u32*>(end)[-1] = crc;
                break;
            }
            case 1: {
                u32 entrySize = GameGlobal::getAdventureSaveDataSize() + 4;
                u32 size = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
                if (size & 0x1F) {
                    size += 0x20 - (size & 0x1F);
                }
                m_unk8C = gfHeapManager::alloc(m_requestHeap, size, 0x20);
                if (!m_unk8C) {
                    returnToIdle(3);
                    break;
                }
                memset(m_unk8C, 0, size);
                for (int i = 0; i < 0x33; i++) {
                    setCRC(static_cast<u8*>(m_unk8C) + entrySize * i, entrySize);
                }
                break;
            }
            case 2:
                m_unk8C = gfHeapManager::alloc(m_requestHeap, 0x2820, 0x20);
                if (!m_unk8C) {
                    returnToIdle(3);
                    break;
                }
                memset(m_unk8C, 0, 0x2820);
                setCRC(m_unk8C, 0x2820);
                break;
            }
        }
        void* data = m_unk8C;
        u32 size = 0;
        switch (m_kind) {
        case 0:
            size = GameGlobal::getSaveDataSize() + 4;
            if (size & 0x1F) {
                size += 0x20 - (size & 0x1F);
            }
            break;
        case 1:
            size = (GameGlobal::getAdventureSaveDataSize() + 4) * 0x33;
            if (size & 0x1F) {
                size += 0x20 - (size & 0x1F);
            }
            break;
        case 2:
            size = 0x2820;
            break;
        case 4:
            size = 0x72A0;
            data = m_unk90;
            break;
        }
        m_handle.writeRequest(path, data, size, 0);
        m_waitFile = true;
        m_step = 27;
        break;
    }
    case 27:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        m_step = 28;
        break;
    case 14: {
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            returnToIdle(3);
            break;
        }
        int const& copy = static_cast<int>(m_unk100);
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        m_handle.mountVF(0, path);
        m_waitFile = true;
        m_step = 15;
        break;
    }
    case 15:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        m_vfMounted = true;
        m_handle.formatVF(0);
        m_waitFile = true;
        m_step = 16;
        break;
    case 16:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        if (m_kind == 3) {
            gfCollectionIO::getBasePathVF(1, path);
            m_handle.createDirRequest(path);
            m_waitFile = true;
            m_step = 17;
        } else {
            m_handle.unmountVF(0);
            m_waitFile = true;
            m_step = 26;
        }
        break;
    case 17:
    case 18:
    case 19:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        gfCollectionIO::getBasePathVF(m_step - 16, path);
        m_handle.createDirRequest(path);
        m_waitFile = true;
        m_step++;
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24: {
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        int index = m_step - 20;
        int dir = (index < 2 ? index : 2) + 1;
        gfCollectionIO::getBasePathVF(dir, path);
        strcat(path, "/");
        strcat(path, gfCollectionIO::getSampleFileName(dir, index < 2 ? 0 : index - 2));
        int size;
        void* data = m_archive.getData(static_cast<ARCNodeType>(1), index, &size, 0xFFFE);
        m_handle.writeRequest(path, data, size, 0);
        m_waitFile = true;
        m_step++;
        break;
    }
    case 25:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        if (m_unk94) {
            gfHeapManager::free(m_unk94);
            m_unk94 = NULL;
        }
        m_handle.unmountVF(0);
        m_waitFile = true;
        m_step = 26;
        break;
    case 26:
        if (m_handle.getReturnStatus() != 0) {
            returnToIdle(3);
            break;
        }
        m_step = 28;
        m_vfMounted = false;
        break;
    case 28: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (info->m_unk12 && m_unk100 == 0) {
            m_unk100 = 1;
            m_step = 12;
            break;
        }
        if (m_isKind8 || m_isKind7) {
            m_unk100 = 0;
            m_kind++;
            if (m_kind != (m_isKind8 ? 5 : 3)) {
                m_step = 12;
                break;
            }
        }
        returnToIdle(0);
        break;
    }
    case 29:
        m_busy = 0;
        m_vfMounted = false;
        break;
    }
}

void gfSysRecorder2::returnToIdle(int result) {
    m_result = result;
    if (m_vfMounted) {
        m_handle.unmountVF(0);
        m_waitFile = true;
        m_step = 0x1D;
    } else {
        m_busy = 0;
    }
    if (m_unk8C) {
        gfHeapManager::free(m_unk8C);
        m_unk8C = NULL;
    }
    if (m_unk90) {
        gfHeapManager::free(m_unk90);
        m_unk90 = NULL;
    }
    if (m_unk94) {
        gfHeapManager::free(m_unk94);
        m_unk94 = NULL;
    }
    if (m_exchange) {
        delete m_exchange;
        m_exchange = NULL;
    }
}

void gfSysRecorder2::_processSave() {
    switch (m_step) {
    case 0: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            m_busy = 0;
            m_result = 3;
            break;
        }
        int copy = m_unk100;
        char path[0x80];
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        int offset = 0;
        if (m_kind == 1) {
            offset = m_saveSize * m_index;
        }
        m_handle.writeRequest(path, m_saveBuffer, m_saveSize, offset);
        m_step = 1;
        break;
    }
    case 1:
        if (m_handle.isReady()) {
            if (m_handle.getReturnStatus() == 0) {
                m_step = 2;
            } else {
                m_busy = 0;
                m_result = 3;
            }
        } else {
            bool shutdown;
            if (g_gfShutdownManager.unkD == true || g_gfShutdownManager.unkC) {
                shutdown = false;
            } else {
                shutdown = false;
                if (g_gfShutdownManager.m_reset || g_gfShutdownManager.m_powerOff ||
                    g_gfShutdownManager.m_returnToWiiMenu) {
                    shutdown = true;
                }
            }
            if (shutdown) {
                DVDCancelAll();
            }
        }
        break;
    case 2: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (info->m_unk12 && m_unk100 == 0) {
            m_unk100++;
            m_step = 0;
        } else {
            m_busy = 0;
            m_result = 0;
        }
        break;
    }
    }
}

void gfSysRecorder2::_processLoad() {
    switch (m_step) {
    case 0: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (!info) {
            m_busy = 0;
            m_result = 3;
            break;
        }
        int copy = m_unk100;
        char path[0x80];
        strcpy(path, "nand:/");
        strcat(path, info->m_name);
        if (info->m_unk12) {
            strcat(path, lbl_80422FD4[copy]);
        }
        int kind = m_kind;
        u32 size = 0;
        int offset = 0;
        if (kind == 0) {
            u32 dataSize = GameGlobal::getSaveDataSize();
            kind = m_kind;
            size = 0;
            if (kind == 0 || kind == 2) {
                size = dataSize + 4;
                if (size & 0x1F) {
                    size += 0x20 - (size & 0x1F);
                }
            } else if (kind == 1) {
                size = (dataSize + 4) * 0x33;
                if (size & 0x1F) {
                    size += 0x20 - (size & 0x1F);
                }
            }
        } else if (kind == 2) {
            size = 0;
            if (kind == 0 || kind == 2) {
                size = 0x2820;
            } else if (kind == 1) {
                size = 0x7F9A0;
            }
        } else if (kind == 1) {
            size = GameGlobal::getAdventureSaveDataSize() + 4;
            offset = size * m_index;
        }
        if (size == 0) {
            m_busy = 0;
            m_result = 3;
        } else {
            m_handle.readRequest(path, m_requestHeap, size, offset);
            m_step = 1;
        }
        break;
    }
    case 1:
        if (m_handle.isReady()) {
            if (m_handle.getReturnStatus() == 0) {
                u32 stored;
                u32 size;
                int kind = m_kind;
                size = 0;
                u32 crc;
                if (kind == 0) {
                    u32 dataSize = GameGlobal::getSaveDataSize();
                    int sizeKind = m_kind;
                    size = 0;
                    if (sizeKind == 0 || sizeKind == 2) {
                        size = dataSize + 4;
                        if (size & 0x1F) {
                            size += 0x20 - (size & 0x1F);
                        }
                    } else if (sizeKind == 1) {
                        size = (dataSize + 4) * 0x33;
                        if (size & 0x1F) {
                            size += 0x20 - (size & 0x1F);
                        }
                    }
                } else if (kind == 2) {
                    size = 0;
                    if (kind == 0 || kind == 2) {
                        size = 0x2820;
                    } else if (kind == 1) {
                        size = 0x7F9A0;
                    }
                } else if (kind == 1) {
                    size = GameGlobal::getAdventureSaveDataSize() + 4;
                }
                u32 loaded = m_handle.getSize();
                u8* buffer = static_cast<u8*>(m_handle.getBuffer());
                if (size <= loaded && (stored = *reinterpret_cast<u32*>(buffer + (size - 4)), crc = NETCalcCRC32(buffer, size - 4), crc == stored)) {
                    m_busy = 0;
                    m_result = 0;
                    if (kind == 0 && !GameGlobal::checkSaveData(buffer)) {
                        m_busy = 0;
                        m_result = 3;
                        gfHeapManager::free(m_handle.getBuffer());
                    }
                } else {
                    gfHeapManager::free(m_handle.getBuffer());
                    m_step = 2;
                }
            } else {
                m_step = 2;
            }
        }
        break;
    case 2: {
        gfSysRecorder2FileInfo* info = getFileInfo(m_kind);
        if (info->m_unk12 && m_unk100 == 0) {
            m_unk100++;
            m_step = 0;
        } else {
            m_busy = 0;
            m_result = 3;
        }
        break;
    }
    }
}

bool gfSysRecorder2::_save(int kind, u32 index) {
    if (kind >= 3) {
        return false;
    }
    if (!m_saveBuffer || !m_saveSize) {
        return false;
    }
    if (m_busy != 0) {
        return false;
    }
    if (!isEnable(kind)) {
        m_busy = 0;
        m_result = 3;
        return true;
    }
    setCRC(m_saveBuffer, m_saveSize);
    m_busy = 3;
    m_step = 0;
    m_waitFile = false;
    m_unk100 = 0;
    m_index = index;
    m_kind = kind;
    m_result = 0;
    lbl_804953A0.m_canReturn = false;
    g_gfShutdownManager.unkC = false;
    return true;
}

bool gfSysRecorder2::_load(Heaps::HeapType heap, int kind, u32 index) {
    if (kind >= 3) {
        return false;
    }
    if (m_busy != 0) {
        return false;
    }
    if (!isEnable(kind)) {
        m_busy = 0;
        m_result = 3;
        return true;
    }
    m_busy = 4;
    m_step = 0;
    m_waitFile = false;
    m_unk100 = 0;
    m_index = index;
    m_kind = kind;
    m_requestHeap = heap;
    m_result = 0;
    return true;
}

bool gfSRPermitRebootCallback::returnStatus() const {
    return m_canReturn;
}
