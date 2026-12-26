#pragma once

#include <gf/gf_heap_manager.h>
#include <if/if_snap_save.h>
#include <nt/nt_etc_global.h>
#include <sr/sr_common.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: the 0x20-byte header at the front of a section buffer.
struct nteSectionData {
    u64 m_wiiId;
    s64 m_created;
    u32 m_crc;
    u8 m_region;
    u8 m_dataType;
    u8 m_stateType;
    u8 m_marker;   // 0x17 always 0xDB
    u32 m_rawSize; // 0x18 size of the uncompressed payload
    u32 m_dataSize; // 0x1C stored size; the payload is LZ-compressed when it differs from m_rawSize
};
static_assert(sizeof(nteSectionData) == 0x20, "Class is the wrong size!");

// HYPOTHESIS: one slot of nteFile. The first 0x20 bytes are the section header.
struct nteFileEntry {
    u8 m_header[0x1C];
    u32 m_dataSize;
    void* m_data;
};
static_assert(sizeof(nteFileEntry) == 0x24, "Class is the wrong size!");

class nteFile {
public:
    nteFileEntry m_entries[5];
    u32 m_count;
    Heaps::HeapType m_heap;

    nteFile(Heaps::HeapType heap);
    ~nteFile();
    void makeFile(u8* buffer);
    u32 getDataFileSize();
    static u8 getSections_Direct(const u8* buffer);
    static nteSectionData* getSectionData_Direct(u8* buffer, u32 index);
    bool addSection(nteSectionData* section);
};
static_assert(sizeof(nteFile) == 0xBC, "Class is the wrong size!");

// HYPOTHESIS: the setting block of a distributed setting file. A set top bit means "leave this setting alone".
union nteSettingDate {
    u32 m_word;
    struct {
        u16 m_year;
        u8 m_month;
        u8 m_day;
    };
};
#pragma pack(push, 1)
struct nteSettingData {
    u8 m_contribute;
    u8 m_isInfinityContribute;
    u8 m_collectionLifetime;
    u8 m_uploadSizeLimit;
    nteSettingDate m_contributeStart; // 0x04
    nteSettingDate m_contributeEnd;   // 0x08
    nteSettingDate m_watchStart;      // 0x0C
    nteSettingDate m_watchEnd;        // 0x10
    nteSettingDate m_delivStart;      // 0x14
    nteSettingDate m_delivEnd;        // 0x18
    u64 m_enableUploadCharacter;      // 0x1C
    u64 m_enableUploadStage;          // 0x24
    nteUploadRates m_uploadRates;     // 0x2C
};
#pragma pack(pop)
static_assert(sizeof(nteSettingData) == 0x63, "Class is the wrong size!");

// HYPOTHESIS: the replay data object, same layout as nteFileDataStage.
class nteFileDataReplay : public nteFileDataPhotoBase {
public:
    virtual ~nteFileDataReplay();
    virtual void* getBuffer() { return m_data; }
    virtual u32 getBufferSize() { return m_size + 0x34; }
    u8* m_data;
    u32 m_size;

    nteFileDataReplay(Heaps::HeapType heap);
    void setData(void* data, u32 size);

    // Replaces the buffer with a copy of a whole data block (0x34-byte header plus payload); used by
    // nteSection::extractData.
    void setBuffer(const void* data, u32 size) {
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_data = static_cast<u8*>(gfHeapManager::alloc(m_heap, size, 32));
        if (m_data != NULL) {
            memcpy(m_data, data, size);
            m_size = size - 0x34;
        } else {
            m_size = 0;
        }
    }
};

class nteFileDataStage : public nteFileDataPhotoBase {
public:
    virtual ~nteFileDataStage();
    virtual void* getBuffer() { return m_data; }
    virtual u32 getBufferSize() { return m_size + 0x34; }
    u8* m_data;
    u32 m_size;

    nteFileDataStage(Heaps::HeapType heap);
    void setData(void* data, u32 size);

    // Replaces the buffer with a copy of a whole data block (0x34-byte header plus payload); used by
    // nteSection::extractData.
    void setBuffer(const void* data, u32 size) {
        if (m_data != NULL) {
            gfHeapManager::free(m_data);
        }
        m_data = static_cast<u8*>(gfHeapManager::alloc(m_heap, size, 32));
        if (m_data != NULL) {
            memcpy(m_data, data, size);
            m_size = size - 0x34;
        } else {
            m_size = 0;
        }
    }
};

class nteFileDataSetting : public nteFileDataPhotoBase {
public:
    nteFileDataSetting(Heaps::HeapType heap) {
        m_data = NULL;
        m_size = 0;
        m_type = 0;
        m_heap = heap;
    }
    virtual ~nteFileDataSetting();
    virtual void* getBuffer() { return m_data; }
    virtual u32 getBufferSize() { return m_size; }
    void setDataToGameGlobal();
    nteSettingData* m_data;
    u32 m_size;

    // Copies the 0x63-byte setting block (used by nteSection::extractData).
    void setBuffer(const void* data) {
        if (m_data == NULL) {
            m_data = static_cast<nteSettingData*>(gfHeapManager::alloc(m_heap, sizeof(nteSettingData), 32));
        }
        if (m_data != NULL) {
            memcpy(m_data, data, sizeof(nteSettingData));
            m_size = sizeof(nteSettingData);
        } else {
            m_size = 0;
        }
    }
};
