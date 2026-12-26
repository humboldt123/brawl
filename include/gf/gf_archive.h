// Local BrawlHeaders shadow: adds gfArchiveEntryArray declarations.
#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <memory.h>
#include <types.h>

enum ARCNodeType {
    Data_Type_None = 0x0,
    Data_Type_Misc = 0x1,
    Data_Type_Model = 0x2,
    Data_Type_Tex = 0x3,
    Data_Type_Anim = 0x4,
    Data_Type_Scene = 0x5,
    Data_Type_6 = 0x6,
    Data_Type_Group = 0x7,
    Data_Type_Effect = 0x8
};

class gfArchiveEntryArray;
class gfArchiveFileHeader {
public:
    // TODO
    union {
        u8 unk0[0x4];
        u32 m_magic;
    };
    u16 unk4;
    // HYPOTHESIS: number of archive nodes.
    u16 m_nodeCount;
public:
    void* getDataChunk();
    // HYPOTHESIS: checks the "ARC" magic and the format version.
    bool isValid() {
        if (m_magic == 0x41524300 && (u16)(unk4 + 0xFF00) <= 1) {
            return true;
        }
        return false;
    }
};
// TODO size assertion

class gfArchive;
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
// HYPOTHESIS: small state word at 0x74 that its constructor and destructor mark.
class gfArchiveStateWord {
public:
    gfArchiveStateWord() : m_value(0x10000000) { }
    ~gfArchiveStateWord() { if (this) { m_value = 0x20000000; } }
    u32 m_value;
};
// HYPOTHESIS: the vtable pointer at 0x78 belongs to an embedded notifier object that points back at the archive.
class gfArchiveNotify {
public:
    gfArchiveNotify(gfArchive* archive) : m_archive(archive) { }
    virtual void notify(int unk1, gfFileIORequest* unk2);
    gfArchive* m_archive;
};
#endif

class gfArchive {
public:
    // 0
    gfArchive* m_prevArchive;
    // 4
    gfArchive* m_nextArchive;
    // 8
    // HYPOTHESIS: archive state byte.
    s32 m_state : 8;
    bool unk9 : 1;
    bool unk9_1 : 1;
    bool unk9_2 : 1;
    // HYPOTHESIS: bit 0x10 of byte 9, set once the entry arrays exist.
    bool m_hasEntryArrays : 1;
    // HYPOTHESIS: bit 0x08 of byte 9, the archive holds effect resources.
    bool m_hasEffects : 1;
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
    bool m_flag6 : 1;
    bool m_flag7 : 1;
#endif
    s16 m_refCount; // 0xA
    union {
        u8 unkC[0x8];
        struct {
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
            u16 m_padC;
            u16 m_nodeCount;
            // HYPOTHESIS: archive this one clones once the source has finished loading.
            gfArchive* m_unk10;
#else
            u8 _padC[0x2];
            // HYPOTHESIS: copy of the file header node count.
            u16 m_nodeCount;
#endif
        };
    };
    // 20
    void* m_Heap;
    // 24
    union {
        char _spacer1[0x10];
        struct {
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
            // HYPOTHESIS: pool for the compressed file image while it is decompressed.
            void* m_unk18;
#else
            u8 _pad18[0x4];
#endif
            // HYPOTHESIS: first entry array allocated for the archive.
            gfArchiveEntryArray* m_entryArray;
            // HYPOTHESIS: file image passed to setFileImageInternalSub.
            void* m_fileImage;
            // HYPOTHESIS: file image size.
            int m_fileSize;
        };
    };
    // 40
    char m_archiveFilePath[64];
    // 104
    gfArchiveEntryArray* m_entries;
    // 108
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
    gfFileIOHandle m_requestHandle;
#else
    gfFileIOHandle* m_requestHandle;
#endif
    // 112
    int m_returnStatus;
    // 116
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
    gfArchiveStateWord m_unk74;
#else
    char _spacer2[4];
#endif

    // 120
    gfArchive();
    gfArchive(HeapType heap, gfArchive* source);
#ifndef GF_ARCHIVE_NOTIFIER_LAYOUT
    virtual void notify(int unk1, gfFileIORequest* unk2);
#endif
    void* getData(ARCNodeType nodeType, int fileIndex, u16 archiveId);
    void* getData(int groupID, ARCNodeType nodeType, int fileIndex, u16 archiveId);
    void* getData(ARCNodeType nodeType, int fileIndex, int* nodeSize, u16 archiveId);
    void* getData(int groupID, ARCNodeType nodeType, int fileIndex, int* nodeSize, u16 archiveId);
    void setFileImage(void* data, int nodeSize, HeapType heapType);
    bool update();
    void setFileImageInternalSub(void* data, int nodeSize, void* heap);
    void createEntryArrayAll(gfArchiveFileHeader* header, void* heap);
    void registEffect();
    void releaseEffect();
    bool enumEffectResourceId(int unk1, u32* unk2);
    bool isExistEffect();
#ifdef GF_ARCHIVE_PATHS
    // The directory of a path (with the slash) and the file name without the extension.
    // Opt-in, for the units that include <string>: the declarations crash MWCC in the Pokemon Trainer units.
    static std::string getPath(const char* path);
    static std::string getName(const char* path);
#endif
    void setupEntry(gfArchiveEntryArray* array, gfArchiveFileHeader* header);
    // HYPOTHESIS: map name gfArchive::readFileRequestWithCheck (fn_80015530); heap is a pool pointer for the file image.
    bool readFileRequestWithCheck(const char* path, void* heap, int cached);
    // HYPOTHESIS: map name gfArchive::readFileRequest (fn_800151FC); a compressed image is read into workHeap first.
    bool readFileRequest(const char* path, HeapType heap, int cached, bool compressed, HeapType workHeap);
    bool cancelRequest();
    bool isCanceled();
    int getReturnStatus();
    void release();
    ~gfArchive();

    // 124
#ifdef GF_ARCHIVE_NOTIFIER_LAYOUT
    gfArchiveNotify m_notify;
#else
    char _spacer3[4];
#endif
};
static_assert(sizeof(gfArchive) == 0x80, "Class is wrong size!");

// HYPOTHESIS: one node of the archive data chunk, 0x20 byte header followed by the data.
struct gfArchiveNode {
    u16 unk0;
    u16 unk2;
    u32 m_size;
    u8 unk8;
    u8 unk9;
    u16 m_refIndex;
    u8 _padC[0x14];
};

// HYPOTHESIS: entry-array fields follow the release routines' loads and stride.
struct gfArchiveEntry {
    union {
        u32 unk0;
        struct {
            s32 m_type : 8;
            u8 unk1;
            u16 unk2;
        };
    };
    u8 unk4;
    u8 unk5 : 1;
    u8 unk5_1 : 1;
    u8 unk5_2 : 6;
    void* unk8;
    u32 unkC;
};

// HYPOTHESIS: working copy of a node used while building an entry.
struct gfArchiveNodeInfo {
    u32 unk0;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u32 m_size;
    void* m_data;
    // HYPOTHESIS: never touched by setupEntry; the size comes from its stack frame.
    u8 _pad10[0x80];
};

class gfArchiveEntryArray {
public:
    u16 unk0;
    u16 unk2;
    gfArchiveEntryArray* unk4;
    gfArchiveEntry unk8[1];

    static void* operator new(size_t, void* where) { return where; }
    gfArchiveEntryArray(u16 id, u16 count) : unk0(id), unk2(count), unk4(NULL) { }
    void release(u32 index);
    void release();
};
