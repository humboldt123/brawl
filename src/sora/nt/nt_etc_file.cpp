#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <if/if_snap_save.h>
#include <nt/nt_etc_file.h>
#include <nt/nt_etc_global.h>
#include <sr/sr_getappname.h>
#include <string.h>
#include <types.h>

extern "C" u32 NETCalcCRC32(const void* data, u32 len);
extern "C" u32 CXCompressLZImpl(const void* src, u32 size, void* dst, void* work, u8 lookAhead);
extern "C" void CXUncompressLZ(const void* src, void* dst);

nteFileDataPhoto::nteFileDataPhoto(Heaps::HeapType heap) {
    m_data = static_cast<u8*>(gfHeapManager::alloc(heap, 0x34, 32));
    if (m_data != NULL) {
        memset(m_data, 0, 0x34);
    }
    m_size = 0;
    m_type = 1;
    m_heap = heap;
}

nteFileDataPhoto::~nteFileDataPhoto() {
    if (m_data != NULL) {
        gfHeapManager::free(m_data);
    }
}

void nteFileDataPhoto::setData(void* data, u32 size) {
    if (data == NULL || size == 0) {
        return;
    }
    if (m_size != size) {
        u8* buffer = static_cast<u8*>(gfHeapManager::alloc(m_heap, size + 0x34, 32));
        if (buffer != NULL) {
            if (m_data != NULL) {
                memcpy(buffer, m_data, 0x34);
            } else {
                memset(buffer, 0, 0x34);
            }
            memcpy(buffer + 0x34, data, size);
        }
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_data = buffer;
        if (buffer != NULL) {
            m_size = size;
        } else {
            m_size = 0;
        }
    } else if (m_data != NULL) {
        memcpy(m_data + 0x34, data, size);
    }
}

nteFileDataReplay::nteFileDataReplay(Heaps::HeapType heap) {
    m_data = static_cast<u8*>(gfHeapManager::alloc(heap, 0x34, 32));
    if (m_data != NULL) {
        memset(m_data, 0, 0x34);
    }
    m_size = 0;
    m_type = 2;
    m_heap = heap;
}

nteFileDataReplay::~nteFileDataReplay() {
    if (m_data != NULL) {
        gfHeapManager::free(m_data);
    }
}

void nteFileDataReplay::setData(void* data, u32 size) {
    if (data == NULL || size == 0) {
        return;
    }
    if (m_size != size) {
        u8* buffer = static_cast<u8*>(gfHeapManager::alloc(m_heap, size + 0x34, 32));
        if (buffer != NULL) {
            if (m_data != NULL) {
                memcpy(buffer, m_data, 0x34);
            } else {
                memset(buffer, 0, 0x34);
            }
            memcpy(buffer + 0x34, data, size);
        }
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_data = buffer;
        if (buffer != NULL) {
            m_size = size;
        } else {
            m_size = 0;
        }
    } else if (m_data != NULL) {
        memcpy(m_data + 0x34, data, size);
    }
}

nteFileDataStage::nteFileDataStage(Heaps::HeapType heap) {
    m_data = static_cast<u8*>(gfHeapManager::alloc(heap, 0x34, 32));
    if (m_data != NULL) {
        memset(m_data, 0, 0x34);
    }
    m_size = 0;
    m_type = 3;
    m_heap = heap;
}

nteFileDataStage::~nteFileDataStage() {
    if (m_data != NULL) {
        gfHeapManager::free(m_data);
    }
}

void nteFileDataStage::setData(void* data, u32 size) {
    if (data == NULL || size == 0) {
        return;
    }
    if (m_size != size) {
        u8* buffer = static_cast<u8*>(gfHeapManager::alloc(m_heap, size + 0x34, 32));
        if (buffer != NULL) {
            if (m_data != NULL) {
                memcpy(buffer, m_data, 0x34);
            } else {
                memset(buffer, 0, 0x34);
            }
            memcpy(buffer + 0x34, data, size);
        }
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_data = buffer;
        if (buffer != NULL) {
            m_size = size;
        } else {
            m_size = 0;
        }
    } else if (m_data != NULL) {
        memcpy(m_data + 0x34, data, size);
    }
}

nteFileDataSetting::~nteFileDataSetting() {
    if (m_data != NULL) {
        gfHeapManager::free(m_data);
    }
}

// Reads a date of the setting block; false if its top bit says that it is not set.
static inline bool getSettingDate(const nteSettingDate& date, u16& year, u8& month, u8& day) {
    if (date.m_word >> 31) {
        return false;
    }
    year = date.m_year;
    month = date.m_month;
    day = date.m_day;
    return true;
}

// Hands every setting of the block that is present to the game's network settings.
void nteFileDataSetting::setDataToGameGlobal() {
    u16 year;
    u8 month;
    u8 day;
    if (!(m_data->m_contribute >> 7 & 1)) {
        nteGlobal::setContribute(m_data->m_contribute);
    }
    if (!(m_data->m_isInfinityContribute >> 7 & 1)) {
        nteGlobal::setIsInfinityContribute(m_data->m_isInfinityContribute != 0);
    }
    if (getSettingDate(m_data->m_contributeStart, year, month, day)) {
        nteGlobal::setContribute_Start(year, month, day);
    }
    if (getSettingDate(m_data->m_contributeEnd, year, month, day)) {
        nteGlobal::setContribute_End(year, month, day);
    }
    if (getSettingDate(m_data->m_watchStart, year, month, day)) {
        nteGlobal::setWatch_Start(year, month, day);
    }
    if (getSettingDate(m_data->m_watchEnd, year, month, day)) {
        nteGlobal::setWatch_End(year, month, day);
    }
    if (getSettingDate(m_data->m_delivStart, year, month, day)) {
        nteGlobal::setDeliv_Start(year, month, day);
    }
    if (getSettingDate(m_data->m_delivEnd, year, month, day)) {
        nteGlobal::setDeliv_End(year, month, day);
    }
    if (!(m_data->m_uploadSizeLimit >> 7 & 1)) {
        nteGlobal::setUploadSizeLimit(m_data->m_uploadSizeLimit);
    }
    u64 characters = m_data->m_enableUploadCharacter;
    if (!(characters >> 63)) {
        nteGlobal::setEnableUploadCharacter(characters);
    }
    u64 stages = m_data->m_enableUploadStage;
    if (!(stages >> 63)) {
        nteGlobal::setEnableUploadStage(stages);
    }
    if (!(m_data->m_collectionLifetime >> 7 & 1)) {
        nteGlobal::setCollectionLifetime(m_data->m_collectionLifetime);
    }
    nteUploadSetting* setting = reinterpret_cast<nteUploadSetting*>(nteGlobal::getUploadSetting());
    setting->m_rates.m_uploadRepeatedly = m_data->m_uploadRates.m_uploadRepeatedly;
    setting->m_rates.m_checkCharaStage = m_data->m_uploadRates.m_checkCharaStage;
    setting->m_rates.m_serverLoadRate = m_data->m_uploadRates.m_serverLoadRate;
    setting->m_rates.m_overlapRate[0] = m_data->m_uploadRates.m_overlapRate[0];
    setting->m_rates.m_overlapRate[1] = m_data->m_uploadRates.m_overlapRate[1];
    setting->m_rates.m_overlapRate[2] = m_data->m_uploadRates.m_overlapRate[2];
    setting->m_rates.m_teamRate = m_data->m_uploadRates.m_teamRate;
    setting->m_rates.m_players4Rate[0] = m_data->m_uploadRates.m_players4Rate[0];
    setting->m_rates.m_players4Rate[1] = m_data->m_uploadRates.m_players4Rate[1];
    setting->m_rates.m_players4Rate[2] = m_data->m_uploadRates.m_players4Rate[2];
    setting->m_rates.m_players4Rate[3] = m_data->m_uploadRates.m_players4Rate[3];
    setting->m_rates.m_players3Rate[0] = m_data->m_uploadRates.m_players3Rate[0];
    setting->m_rates.m_players3Rate[1] = m_data->m_uploadRates.m_players3Rate[1];
    setting->m_rates.m_players3Rate[2] = m_data->m_uploadRates.m_players3Rate[2];
    setting->m_rates.m_players2Rate[0] = m_data->m_uploadRates.m_players2Rate[0];
    setting->m_rates.m_players2Rate[1] = m_data->m_uploadRates.m_players2Rate[1];
    setting->m_rates.m_winCorrect[0] = m_data->m_uploadRates.m_winCorrect[0];
    setting->m_rates.m_winCorrect[1] = m_data->m_uploadRates.m_winCorrect[1];
    setting->m_rates.m_winCorrect[2] = m_data->m_uploadRates.m_winCorrect[2];
    setting->m_rates.m_winCorrect[3] = m_data->m_uploadRates.m_winCorrect[3];
    setting->m_rates.m_winCorrect[4] = m_data->m_uploadRates.m_winCorrect[4];
    setting->m_rates.m_winCorrect[5] = m_data->m_uploadRates.m_winCorrect[5];
    setting->m_rates.m_winCorrect[6] = m_data->m_uploadRates.m_winCorrect[6];
    setting->m_rates.m_winCorrect[7] = m_data->m_uploadRates.m_winCorrect[7];
    setting->m_rates.m_winCorrect[8] = m_data->m_uploadRates.m_winCorrect[8];
    setting->m_rates.m_winCorrect[9] = m_data->m_uploadRates.m_winCorrect[9];
    setting->m_rates.m_winCorrect[10] = m_data->m_uploadRates.m_winCorrect[10];
    setting->m_rates.m_hitThreshold[0] = m_data->m_uploadRates.m_hitThreshold[0];
    setting->m_rates.m_hitThreshold[1] = m_data->m_uploadRates.m_hitThreshold[1];
    setting->m_rates.m_hitThreshold[2] = m_data->m_uploadRates.m_hitThreshold[2];
    setting->m_rates.m_hitThreshold[3] = m_data->m_uploadRates.m_hitThreshold[3];
    setting->m_rates.m_damageRate[0] = m_data->m_uploadRates.m_damageRate[0];
    setting->m_rates.m_damageRate[1] = m_data->m_uploadRates.m_damageRate[1];
    setting->m_rates.m_damageRate[2] = m_data->m_uploadRates.m_damageRate[2];
    setting->m_rates.m_damageRate[3] = m_data->m_uploadRates.m_damageRate[3];
    setting->m_rates.m_damageRate[4] = m_data->m_uploadRates.m_damageRate[4];
    setting->m_rates.m_damageRate[5] = m_data->m_uploadRates.m_damageRate[5];
    setting->m_rates.m_damageRate[6] = m_data->m_uploadRates.m_damageRate[6];
    setting->m_rates.m_damageRate[7] = m_data->m_uploadRates.m_damageRate[7];
    setting->m_rates.m_damageRate[8] = m_data->m_uploadRates.m_damageRate[8];
    setting->m_rates.m_beatRate[0] = m_data->m_uploadRates.m_beatRate[0];
    setting->m_rates.m_beatRate[1] = m_data->m_uploadRates.m_beatRate[1];
    setting->m_rates.m_beatRate[2] = m_data->m_uploadRates.m_beatRate[2];
    setting->m_rates.m_beatRate[3] = m_data->m_uploadRates.m_beatRate[3];
    setting->m_rates.m_beatRate[4] = m_data->m_uploadRates.m_beatRate[4];
    setting->m_rates.m_beatRate[5] = m_data->m_uploadRates.m_beatRate[5];
    setting->m_rates.m_beatRate[6] = m_data->m_uploadRates.m_beatRate[6];
    setting->m_rates.m_beatRate[7] = m_data->m_uploadRates.m_beatRate[7];
    setting->m_rates.m_twoPlayerBonus[0] = m_data->m_uploadRates.m_twoPlayerBonus[0];
    setting->m_rates.m_twoPlayerBonus[1] = m_data->m_uploadRates.m_twoPlayerBonus[1];
    setting->m_rates.m_twoPlayerBonus[2] = m_data->m_uploadRates.m_twoPlayerBonus[2];
    setting->m_rates.m_twoPlayerBonus[3] = m_data->m_uploadRates.m_twoPlayerBonus[3];
    setting->m_rates.m_noDamagePenalty = m_data->m_uploadRates.m_noDamagePenalty;
    setting->m_rates.m_bigDamageRate = m_data->m_uploadRates.m_bigDamageRate;
    setting->m_rates.m_bigDamage = m_data->m_uploadRates.m_bigDamage;
}

nteSection::nteSection() {
    m_data = NULL;
    m_isOwned = false;
}

nteSection::~nteSection() {
    if (m_isOwned) {
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
    }
}

// Same header test as setSection: the 0xDB marker, valid data and state types, a size under 512 KiB and the CRC
// (computed with the CRC field set to 0xDEADBEEF, as setOwnState and createSection write it).
static inline bool isValidSectionData(nteSectionData* data) {
    if (data == NULL) {
        return false;
    }
    if (data->m_marker != 0xDB) {
        return false;
    }
    if (data->m_dataType >= 4) {
        return false;
    }
    if (data->m_stateType >= 4) {
        return false;
    }
    u32 size = data->m_dataSize;
    if (size >= 0x80000) {
        return false;
    }
    u32 crc = data->m_crc;
    data->m_crc = 0xDEADBEEF;
    u32 calc = NETCalcCRC32(data, size + sizeof(nteSectionData));
    data->m_crc = crc;
    return crc == calc;
}

// Points the section at a data block that stays the caller's, if its header and CRC are right.
bool nteSection::setSection(nteSectionData* data) {
    if (m_isOwned) {
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
    }
    m_isOwned = false;
    m_data = NULL;
    if (!isValidSectionData(data)) {
        return false;
    }
    m_data = data;
    return true;
}

// Compresses the data of fileData into a new block with a filled-in header. The compressor needs a 0x2400-byte work
// buffer; one is allocated for the call if work is NULL.
bool nteSection::createSection(nteFileDataPhotoBase* fileData, s64 created, Heaps::HeapType heap, u8 state, void* work) {
    nteSectionData* header;
    GameGlobal* global;
    if (m_isOwned) {
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_isOwned = false;
    }
    m_data = NULL;
    if (fileData == NULL) {
        return false;
    }
    void* src = fileData->getBuffer();
    u32 size = fileData->getBufferSize();
    if (src == NULL || size == 0) {
        return false;
    }
    m_data = static_cast<nteSectionData*>(gfHeapManager::alloc(heap, size + sizeof(nteSectionData), 32));
    if (m_data == NULL) {
        return false;
    }
    void* compressWork = work;
    if (work == NULL) {
        compressWork = gfHeapManager::alloc(heap, 0x2400, 32);
        if (compressWork == NULL) {
            gfHeapManager::free(m_data);
            m_data = NULL;
            return false;
        }
    }
    m_isOwned = true;
    header = m_data;
    u8* dst = reinterpret_cast<u8*>(m_data + 1);
    header->m_wiiId = nteGlobal::getWiiID();
    global = g_GameGlobal;
    header->m_region = (global->getDistributionType() << 5) | global->getLanguage();
    header->m_dataType = fileData->m_type;
    header->m_stateType = state;
    header->m_created = created;
    header->m_rawSize = size;
    header->m_marker = 0xDB;
    u32 storedSize = CXCompressLZImpl(src, size, dst, compressWork, 1);
    if (storedSize == 0) {
        storedSize = size;
        memcpy(dst, src, size);
    }
    header->m_dataSize = storedSize;
    header->m_crc = 0xDEADBEEF;
    header->m_crc = NETCalcCRC32(header, storedSize + sizeof(nteSectionData));
    if (work == NULL && compressWork != NULL) {
        gfHeapManager::free(compressWork);
    }
    return true;
}

nteSectionData* nteSection::getData() {
    return m_data;
}

// Checks the section, decompresses its payload if it is stored LZ-compressed (m_rawSize is the uncompressed size,
// m_dataSize the stored size) and builds the data object for its type.
void* nteSection::extractData(Heaps::HeapType heap) {
    if (!isValidSectionData(m_data)) {
        return NULL;
    }

    bool srcAllocated = false;
    bool dataAllocated = false;
    u32 storedSize = m_data->m_dataSize;
    u32 size = m_data->m_rawSize;
    u8* data;
    u8* src;
    if (storedSize == size) {
        data = reinterpret_cast<u8*>(m_data + 1);
    } else {
        src = reinterpret_cast<u8*>(m_data + 1);
        // CXUncompressLZ needs a 4-byte aligned source.
        if (reinterpret_cast<u32>(src) & 3) {
            src = static_cast<u8*>(gfHeapManager::alloc(heap, storedSize, 32));
            if (src != NULL) {
                memcpy(src, m_data + 1, storedSize);
                srcAllocated = true;
            } else {
                return NULL;
            }
        }
        data = static_cast<u8*>(gfHeapManager::alloc(heap, size, 32));
        if (data != NULL) {
            dataAllocated = true;
            CXUncompressLZ(src, data);
        } else {
            if (srcAllocated) {
                gfHeapManager::free(src);
            }
            return NULL;
        }
    }

    void* result = NULL;
    switch (m_data->m_dataType) {
    case 0:
        if (size == sizeof(nteSettingData)) {
            nteFileDataSetting* setting = new (heap) nteFileDataSetting(heap);
            result = setting;
            if (data != NULL) {
                setting->setBuffer(data);
            }
        }
        break;
    case 1: {
        nteFileDataPhoto* photo = new (heap) nteFileDataPhoto(heap);
        result = photo;
        if (data != NULL && size >= 0x34) {
            photo->setBuffer(data, size);
        }
        break;
    }
    case 2: {
        nteFileDataReplay* replay = new (heap) nteFileDataReplay(heap);
        result = replay;
        if (data != NULL && size >= 0x34) {
            replay->setBuffer(data, size);
        }
        break;
    }
    case 3: {
        nteFileDataStage* stage = new (heap) nteFileDataStage(heap);
        result = stage;
        if (data != NULL && size >= 0x34) {
            stage->setBuffer(data, size);
        }
        break;
    }
    }

    if (dataAllocated) {
        gfHeapManager::free(data);
    }
    if (srcAllocated) {
        gfHeapManager::free(src);
    }
    return result;
}

u64 nteSection::getWiiId() {
    nteSectionData* data = m_data;
    if (data == NULL) {
        return 0;
    }
    return data->m_wiiId;
}

int nteSection::getDataType() {
    nteSectionData* data = m_data;
    if (data == NULL) {
        return 4;
    }
    return data->m_dataType;
}

u8 nteSection::getStateType() {
    nteSectionData* data = m_data;
    if (data == NULL) {
        return 4;
    }
    return data->m_stateType;
}

s64 nteSection::getCreated() {
    nteSectionData* data = m_data;
    if (data == NULL) {
        return 0;
    }
    return data->m_created;
}

u32 nteSection::getSize() {
    nteSectionData* data = m_data;
    if (data == NULL) {
        return 0;
    }
    return data->m_dataSize + 0x20;
}

bool nteSection::setOwnState(s64 created, u32 state) {
    GameGlobal* global;
    nteSectionData* data = m_data;
    if (data == NULL) {
        return false;
    }
    if (state >= 4) {
        return false;
    }
    data->m_wiiId = nteGlobal::getWiiID();
    global = g_GameGlobal;
    data->m_region = (global->getDistributionType() << 5) | global->getLanguage();
    data->m_stateType = state;
    data->m_created = created;
    data->m_crc = 0xDEADBEEF;
    data->m_crc = NETCalcCRC32(data, data->m_dataSize + 0x20);
    return true;
}

nteFile::nteFile(Heaps::HeapType heap) {
    m_heap = heap;
    m_count = 0;
}

nteFile::~nteFile() {
    for (u32 i = 0; i < m_count; i++) {
        if (m_entries[i].m_data != NULL) {
            gfHeapManager::free(m_entries[i].m_data);
            m_entries[i].m_data = NULL;
        }
    }
}

// HYPOTHESIS: the 8-byte header of a file made by makeFile (getSections_Direct reads the count at offset 4).
struct nteFileHeader {
    u32 m_initialCode;
    u8 m_sectionCount;
    u8 unk5;
    u8 unk6;
    u8 unk7;
};

// HYPOTHESIS: one entry of the section table after the header (getSectionData_Direct reads offset, size and CRC).
struct nteFileSectionInfo {
    u32 m_offset;
    u32 m_size;
    u32 m_crc;
};

// Writes the header, the section table and the sections into buffer (getDataFileSize bytes), then the CRC of each
// section (map name nteFile::makeFile).
void nteFile::makeFile(u8* buffer) {
    nteFileHeader header;
    header.m_initialCode = srGetAppInitialCode();
    header.m_sectionCount = m_count;
    header.unk5 = 0;
    header.unk6 = 0;
    header.unk7 = 0;
    memcpy(buffer, &header, sizeof(header));

    nteFileSectionInfo infos[5];
    u8* dst = buffer;
    dst += sizeof(nteFileHeader);
    u32 offset = m_count * sizeof(nteFileSectionInfo) + sizeof(nteFileHeader);
    for (int i = 0; i < (int)m_count; i++) {
        infos[i].m_offset = offset;
        u32 size = m_entries[i].m_dataSize + sizeof(nteSectionData);
        infos[i].m_size = size;
        offset += size;
        infos[i].m_crc = 0;
    }
    memcpy(dst, infos, m_count * sizeof(nteFileSectionInfo));
    dst += m_count * sizeof(nteFileSectionInfo);
    for (int i = 0; i < (int)m_count; i++) {
        memcpy(dst, m_entries[i].m_header, sizeof(nteSectionData));
        u32 size = m_entries[i].m_dataSize;
        dst += sizeof(nteSectionData);
        memcpy(dst, m_entries[i].m_data, size);
        dst += size;
    }

    for (int i = 0; i < (int)m_count; i++) {
        nteFileSectionInfo* info =
            reinterpret_cast<nteFileSectionInfo*>(buffer + sizeof(nteFileHeader) + i * sizeof(nteFileSectionInfo));
        info->m_crc = NETCalcCRC32(buffer + info->m_offset, info->m_size);
    }
}

u32 nteFile::getDataFileSize() {
    u32 size = m_count * 12 + 8;
    for (u32 i = 0; i < m_count; i++) {
        size += m_entries[i].m_dataSize;
        size += 0x20;
    }
    u32 rem = size & 0xF;
    if (rem != 0) {
        size += 0x10 - rem;
    }
    return size;
}

bool nteFile::addSection(nteSectionData* section) {
    if (section == NULL) {
        return false;
    }
    bool success = false;
    if ((s32)m_count < 5) {
        u32 size = section->m_dataSize;
        if (size == 0) {
            return false;
        }
        nteFileEntry* entry = &m_entries[m_count];
        entry->m_data = gfHeapManager::alloc(m_heap, size, 32);
        if (entry->m_data == NULL) {
            return false;
        }
        memcpy(entry, section, sizeof(nteSectionData));
        memcpy(entry->m_data, section + 1, size);
        m_count++;
        success = true;
    }
    return success;
}

u8 nteFile::getSections_Direct(const u8* buffer) {
    u32 count = buffer[4];
    if (count > 5) {
        count = 0;
    }
    return count;
}

nteSectionData* nteFile::getSectionData_Direct(u8* buffer, u32 index) {
    u32 count = getSections_Direct(buffer);
    if (count < (u8)index) {
        return NULL;
    }
    const u32* entry = (const u32*)buffer + index * 3;
    if (NETCalcCRC32(buffer + entry[2], entry[3]) != entry[4]) {
        return NULL;
    }
    return (nteSectionData*)(buffer + entry[2]);
}
