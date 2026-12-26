#pragma once

#include <gf/gf_heap_manager.h>
#include <if/if_snap_save.h>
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
    u8 unk17;
    u32 unk18;
    u32 m_dataSize;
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
    static u32 getSections_Direct(const u8* buffer);
    static nteSectionData* getSectionData_Direct(u8* buffer, u32 index);
    bool addSection(nteSectionData* section);
};
static_assert(sizeof(nteFile) == 0xBC, "Class is the wrong size!");

class nteFileDataStage : public nteFileDataPhotoBase {
public:
    virtual ~nteFileDataStage();
    u8* unkC;
    u32 unk10;

    nteFileDataStage(Heaps::HeapType heap);
    void setData(void* data, u32 size);

    // Replaces the buffer with a copy of a whole data block (0x34-byte header plus payload); used by
    // nteSection::extractData.
    void setBuffer(const void* data, u32 size) {
        if (unkC != NULL) {
            gfHeapManager::free(unkC);
        }
        unkC = static_cast<u8*>(gfHeapManager::alloc(unk4, size, 32));
        if (unkC != NULL) {
            memcpy(unkC, data, size);
            unk10 = size - 0x34;
        } else {
            unk10 = 0;
        }
    }
};

class nteFileDataSetting : public nteFileDataPhotoBase {
public:
    nteFileDataSetting(Heaps::HeapType heap) {
        unkC = NULL;
        unk10 = 0;
        unk0 = 0;
        unk4 = heap;
    }
    virtual ~nteFileDataSetting();
    void* unkC;
    u32 unk10; // HYPOTHESIS: buffer size (nteSection::extractData sets it to the 0x63-byte setting size)

    // Copies the 0x63-byte setting block (used by nteSection::extractData).
    void setBuffer(const void* data) {
        if (unkC == NULL) {
            unkC = gfHeapManager::alloc(unk4, 0x63, 32);
        }
        if (unkC != NULL) {
            memcpy(unkC, data, 0x63);
            unk10 = 0x63;
        } else {
            unk10 = 0;
        }
    }
};

// HYPOTHESIS: the replay data object, same layout as nteFileDataStage.
class nteFileDataReplay : public nteFileDataPhotoBase {
public:
    virtual ~nteFileDataReplay();
    u8* unkC;
    u32 unk10;

    nteFileDataReplay(Heaps::HeapType heap);
    void setData(void* data, u32 size);

    // Replaces the buffer with a copy of a whole data block (0x34-byte header plus payload); used by
    // nteSection::extractData.
    void setBuffer(const void* data, u32 size) {
        if (unkC != NULL) {
            gfHeapManager::free(unkC);
        }
        unkC = static_cast<u8*>(gfHeapManager::alloc(unk4, size, 32));
        if (unkC != NULL) {
            memcpy(unkC, data, size);
            unk10 = size - 0x34;
        } else {
            unk10 = 0;
        }
    }
};
