#define GF_ARCHIVE_NOTIFIER_LAYOUT
#include <gf/gf_file_io_handle.h>
#include <string.h>
#include <gf/gf_archive.h>
#include <gf/gf_archive_manager.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <memory.h>
#include <revolution/BASE/PPCArch.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSError.h>
#include <types.h>
#include <ec/ec_mgr.h>

void* gfArchive::getData(ARCNodeType nodeType, int fileIndex, u16 archiveId) {
    int nodeSize;

    return getData(0, nodeType, fileIndex, &nodeSize, archiveId);
}

// HYPOTHESIS: when set, archive requests are read synchronously.
bool lbl_8059FF98 = false;

void gfArchiveEntryArray::release(u32 index) {
    if (unk8[index].unk5) {
        void* data = unk8[index].unk8;
        gfHeapManager::free(data);
        unk8[index].unk8 = 0;
        unk8[index].unk5 = 0;
    }
}

void gfArchiveEntryArray::release() {
    for (u32 i = 0; i < unk2; i++) {
        release(i);
    }
    if (unk4 != NULL) {
        unk4->release();
    }
    gfHeapManager::free(this);
}

// HYPOTHESIS: releases every entry array of the archive, inlined in all the release paths.
static inline void releaseEntries(gfArchive* archive) {
    if (archive->m_entryArray != 0) {
        gfHeapManager::free(archive->m_entryArray);
        archive->m_entryArray = 0;
    } else if (archive->m_entries != 0) {
        archive->m_entries->release();
    }
    archive->m_entries = 0;
    archive->m_hasEntryArrays = false;
    archive->unk9 = false;
}

void gfArchive::release() {
    if (m_fileImage != 0) {
        if (m_hasEffects) {
            releaseEffect();
        }
        if (unk9_1) {
            gfHeapManager::free(m_fileImage);
        }
        m_fileImage = 0;
    }
    releaseEntries(this);
}

void gfArchive::setFileImageInternalSub(void* data, int nodeSize, void* heap) {
    gfArchiveFileHeader* header = (gfArchiveFileHeader*)data;
    m_fileImage = data;
    m_state = 3;
    m_fileSize = nodeSize;
    unk9 = true;
    m_returnStatus = 0;
    if (!header->isValid()) {
        PPCHalt();
    }
    m_nodeCount = header->m_nodeCount;
    if (m_nodeCount != 0) {
        if (!m_hasEntryArrays) {
            if (m_Heap) {
                heap = m_Heap;
            }
            createEntryArrayAll(header, heap);
        }
        if (m_hasEffects) {
            registEffect();
        }
    }
}

// HYPOTHESIS: builds an entry array in place, either right after the previous one or in a new pool block.
static inline gfArchiveEntryArray* newEntryArray(void* where, u16 id, u16 count) {
    return new (where) gfArchiveEntryArray(id, count);
}

static inline gfArchiveEntryArray* newEntryArray(void* where, u16 id, gfArchiveFileHeader* header) {
    return newEntryArray(where, id, header->m_nodeCount);
}

void gfArchive::createEntryArrayAll(gfArchiveFileHeader* header, void* heap) {
    gfArchiveEntryArray* first = m_entryArray;
    gfArchiveEntryArray* spare = NULL;
    if (first != NULL) {
        newEntryArray(first, 0xFFFF, header);
        // the next array starts right after the entries of this one
        spare = static_cast<gfArchiveEntryArray*>(static_cast<void*>(static_cast<u8*>(static_cast<void*>(first)) + (first->unk2 * sizeof(gfArchiveEntry) + 8)));
    } else {
        first = newEntryArray(gfMemoryPool::alloc(heap, header->m_nodeCount * sizeof(gfArchiveEntry) + 8, 0x20), 0xFFFF, header->m_nodeCount);
    }
    setupEntry(first, header);
    gfArchiveEntryArray* prev = first;
    header->getDataChunk();
    u16 nodeCount = header->m_nodeCount;
    for (u32 i = 0; i < nodeCount; i++) {
        gfArchiveEntry* entry = &first->unk8[i];
        if (entry->m_type == Data_Type_Group) {
            gfArchiveFileHeader* group = static_cast<gfArchiveFileHeader*>(entry->unk8);
            if (group->m_nodeCount != 0) {
                group->getDataChunk();
                gfArchiveEntryArray* array;
                if (spare != NULL) {
                    array = newEntryArray(spare, entry->unk2, group);
                    spare = static_cast<gfArchiveEntryArray*>(static_cast<void*>(static_cast<u8*>(static_cast<void*>(array)) + (array->unk2 * sizeof(gfArchiveEntry) + 8)));
                } else {
                            array = newEntryArray(gfMemoryPool::alloc(heap, group->m_nodeCount * sizeof(gfArchiveEntry) + 8, 0x20), entry->unk2, group->m_nodeCount);
                }
                setupEntry(array, group);
                prev->unk4 = array;
                prev = array;
            }
        }
    }
    m_hasEntryArrays = true;
    m_entries = first;
}

void gfArchive::setupEntry(gfArchiveEntryArray* array, gfArchiveFileHeader* header) {
    gfArchiveNode* node = static_cast<gfArchiveNode*>(header->getDataChunk());
    u32 count = header->m_nodeCount;
    for (u32 i = 0; i < count; i++) {
        gfArchiveNodeInfo local;
        gfArchiveNodeInfo& info = local;
        info.unk0 = node->unk0;
        info.unk4 = node->unk2;
        info.unk6 = node->unk8;
        info.unk7 = node->unk9;
        void* data = node + 1;
        info.m_data = data;
        info.m_size = node->m_size;
        if (node->m_refIndex != 0xFFFF) {
            gfArchiveEntry* source = &array->unk8[node->m_refIndex];
            info.m_size = source->unkC;
            info.m_data = source->unk8;
        }
        gfArchiveEntry entry;
        entry.unk1 = 0;
        entry.unk2 = 0;
        entry.unk5_1 = 0;
        entry.unk5 = entry.unk5_1;
        entry.m_type = info.unk0;
        entry.unk2 = info.unk4;
        entry.unk1 = info.unk6;
        entry.unk4 = info.unk7;
        entry.unk8 = info.m_data;
        entry.unkC = info.m_size;
        entry.unk5_1 = 1;
        array->unk8[i] = entry;
        node = static_cast<gfArchiveNode*>(static_cast<void*>(static_cast<u8*>(data) + ((node->m_size + 0x1F) & ~0x1F)));
    }
}

bool gfArchive::isExistEffect() {
    int index = 0;
    u32 resourceId;
    for (;;) {
        if (!enumEffectResourceId(index, &resourceId)) {
            break;
        }
        if (g_ecMgr->isExistEffectResource(resourceId)) {
            return true;
        }
        index++;
    }
    return false;
}

// HYPOTHESIS: the file IO handle is embedded at 0x6C (declared as a pointer in the header).
bool gfArchive::cancelRequest() {
    if (!unk9 && !unk9_2) {
        if (*(int*)&m_requestHandle != 0) {
            ((gfFileIOHandle*)&m_requestHandle)->cancelRequest();
            return true;
        }
    }
    return false;
}

bool gfArchive::isCanceled() {
    if (!unk9 && !unk9_2 && ((gfFileIOHandle*)&m_requestHandle)->isCanceled()) {
        return true;
    }
    return false;
}

int gfArchive::getReturnStatus() {
    return m_returnStatus;
}

// HYPOTHESIS: an effect entry points at a resource whose u16 at 4 is 0x101 and whose name starts at 0x10.
void gfArchive::registEffect() {
    gfArchiveEntry* entry;
    for (gfArchiveEntryArray* array = m_entries; array != 0; array = array->unk4) {
        entry = array->unk8;
        for (u32 i = 0; i < array->unk2; entry++, i++) {
            if (entry->m_type == 8) {
                gfArchiveFileHeader* res = (gfArchiveFileHeader*)entry->unk8;
                if (res != 0) {
                    char* name;
                    if (res->unk4 == 0x101) {
                        name = (char*)res + 0x10;
                    } else {
                        name = 0;
                    }
                    if (name != 0) {
                        g_ecMgr->registResource(name, res, entry->unkC, 0xff);
                    }
                }
            }
        }
    }
}

void gfArchive::releaseEffect() {
    gfArchiveEntry* entry;
    for (gfArchiveEntryArray* array = m_entries; array != 0; array = array->unk4) {
        entry = array->unk8;
        for (u32 i = 0; i < array->unk2; entry++, i++) {
            if (entry->m_type == 8) {
                gfArchiveFileHeader* res = (gfArchiveFileHeader*)entry->unk8;
                if (res != 0) {
                    char* name;
                    if (res->unk4 == 0x101) {
                        name = (char*)res + 0x10;
                    } else {
                        name = 0;
                    }
                    if (name != 0) {
                        g_ecMgr->releaseResource(name);
                    }
                }
            }
        }
    }
}

bool gfArchive::enumEffectResourceId(int index, u32* resourceId) {
    gfArchiveEntry* entry;
    gfArchiveFileHeader* res;
    gfArchiveEntryArray* array;
    for (array = m_entries; array != 0; array = array->unk4) {
        entry = array->unk8;
        for (u32 i = 0; i < array->unk2; entry++, i++) {
            if (entry->m_type == 8) {
                res = (gfArchiveFileHeader*)entry->unk8;
                if (res != 0) {
                    if (index == 0) {
                        char* name;
                        if (res->unk4 == 0x101) {
                            name = (char*)res + 0x10;
                        } else {
                            name = 0;
                        }
                        if (name != 0) {
                            *resourceId = g_ecMgr->searchResourceID(name);
                        } else {
                            *resourceId = 0x137;
                        }
                        return true;
                    }
                    index--;
                }
            }
        }
    }
    return false;
}

void* gfArchive::getData(int groupID, ARCNodeType nodeType, int fileIndex, u16 archiveId) {
    int nodeSize;

    return getData(groupID, nodeType, fileIndex, &nodeSize, archiveId);
}

void* gfArchive::getData(ARCNodeType nodeType, int fileIndex, int* nodeSize, u16 archiveId) {
    return getData(0, nodeType, fileIndex, nodeSize, archiveId);
}

// HYPOTHESIS: entry lookup by group, node type and file index, inlined in both search paths of getData.
static inline bool entryMatches(gfArchiveEntry* entry, u32 groupID, ARCNodeType nodeType, u16 fileIndex) {
    if (entry->unk1 == groupID && entry->m_type == nodeType && entry->unk2 == fileIndex) {
        return true;
    }
    return false;
}

static inline gfArchiveEntry* findEntry(gfArchiveEntryArray* array, u32 groupID, ARCNodeType nodeType, u16 fileIndex) {
    gfArchiveEntry* entry = array->unk8;
    gfArchiveEntry* found = 0;
    for (int i = 0; i < (int)array->unk2; i++, entry++) {
        if (entryMatches(entry, groupID, nodeType, fileIndex)) {
            found = entry;
            break;
        }
    }
    return found;
}

void* gfArchive::getData(int groupID, ARCNodeType nodeType, int fileIndex, int* nodeSize, u16 archiveId) {
    gfArchiveEntryArray* array = m_entries;
    if (archiveId == 0xFFFE) {
        for (; array != 0; array = array->unk4) {
            gfArchiveEntry* entry = findEntry(array, groupID, nodeType, fileIndex);
            if (entry != 0) {
                *nodeSize = entry->unkC;
                return entry->unk8;
            }
        }
    } else {
        for (; array != 0; array = array->unk4) {
            if (archiveId == array->unk0) {
                gfArchiveEntry* entry = findEntry(array, groupID, nodeType, fileIndex);
                if (entry != 0) {
                    *nodeSize = entry->unkC;
                    return entry->unk8;
                }
            }
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
namespace jj_80014480 {
extern "C" {
int strlen(const char*);
void fn_80015F78(int*, int);
void fn_80016130(int*, int, int, char*, char*, char*);
void fn_800145A0(int, int*, int, int);
void __dl__FPv(void*);
}
static inline unsigned int findlast(int* s) {
    char* base;
    unsigned int offset = 0xFFFFFFFF;
    unsigned int n;
    if (!(((unsigned int)s[0]) >> 31)) {
        base = (char*)s + 1;
        n = *(unsigned char*)s & 0x7F;
    } else {
        base = (char*)s[2];
        n = s[1];
    }
    if (n != 0) {
        n -= 1;
        if (n < 0xFFFFFFFF)
            offset = n;
        char* p = base + offset;
        for (;;) {
            if (*p == '/')
                return p - base;
            if (p <= base)
                break;
            --p;
        }
    }
    return 0xFFFFFFFF;
}
// TODO: clean up, give variables real names
extern "C" void fn_80014480(int arg0, char* arg1) {
    struct Locals {
        char flag;
        char pad[3];
        char type;
        char pad2[3];
        int s[3];
    } l;
    l.s[0] = 0;
    l.s[1] = 0;
    l.s[2] = 0;
    int len = strlen(arg1);
    fn_80015F78(l.s, len);
    l.flag = l.type;
    fn_80016130(l.s, 0, 0, arg1, arg1 + len, &l.flag);
    fn_800145A0(arg0, l.s, 0, findlast(l.s) + 1);
    if (((unsigned int)l.s[0]) >> 31)
        __dl__FPv((void*)l.s[2]);
}
}


extern "C" void fn_800134C4(u8* self, u8* arg1) {
    gfArchiveFileHeader* data = *(gfArchiveFileHeader**)(arg1 + 12);
    if (data != 0) {
        if (!(*(gfArchive**)(self + 8))->m_flag7 && (*(gfArchive**)(self + 8))->m_Heap != 0 && data->m_nodeCount != 0) {
            releaseEntries(*(gfArchive**)(self + 8));
            (*(gfArchive**)(self + 8))->createEntryArrayAll(data, (*(gfArchive**)(self + 8))->m_Heap);
        }
    }
}

// MATCH-ONLY: the entry-array release at the end of the chain stays a call here.
#pragma dont_inline on
namespace jj_80014ED4 {

extern "C" void releaseEffect__9gfArchiveFv(void*);
extern "C" void setFileImageInternalSub__9gfArchiveFPviPv(void*, void*, int, void*);

#define FIELD(p,t,o) (*(t*)((u8*)(p)+(o)))
struct EntryFlags { u8 owned : 1; u8 other : 7; };
struct ArchiveFlags { u8 complete : 1; u8 padding : 2; u8 special : 1; u8 low : 4; };
#define CLEAR_NODE(node) \
    u8* cursor = node; \
    u8* flags = node + 13; \
    for (u32 i = 0; i < FIELD(node,u16,2); i++, flags += 16, cursor += 16) { \
        if ((*flags >> 7) & 1) { \
            gfHeapManager::free(FIELD(cursor,void*,16)); \
            FIELD(cursor,void*,16) = NULL; \
            ((EntryFlags*)flags)->owned = 0; \
        } \
    }
// TODO: clean up, give variables real names
static inline void clearNodes1(u8* node) {
    CLEAR_NODE(node)
    u8* next = FIELD(node,u8*,4);
    if (next != NULL) reinterpret_cast<gfArchiveEntryArray*>(next)->release();
    gfHeapManager::free(node);
}
static inline void clearNodes2(u8* node) {
    CLEAR_NODE(node)
    u8* next = FIELD(node,u8*,4);
    if (next != NULL) clearNodes1(next);
    gfHeapManager::free(node);
}
static inline void clearNodes3(u8* node) {
    CLEAR_NODE(node)
    u8* next = FIELD(node,u8*,4);
    if (next != NULL) clearNodes2(next);
    gfHeapManager::free(node);
}
static inline void clearNodes4(u8* node) {
    CLEAR_NODE(node)
    u8* next = FIELD(node,u8*,4);
    if (next != NULL) clearNodes3(next);
    gfHeapManager::free(node);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80014ED4(u8* self, const char* path, Heaps::HeapType heapType) {
    u32 lastIndex;
    int size;
    void* data;
    int result;
    u8* flag3;
    u8* cursor3;
    u32 index2;
    u8* flag2;
    u8* cursor2;
    u32 index1;
    u8* flag1;
    u8* cursor1;
    u8* node;
    u32 index;
    u8* flag0;
    u8* cursor0;
    u8* child1;
    u8* child2;
    u8* child3;
    void* heap = gfHeapManager::getHeap(heapType);
    ((ArchiveFlags*)(self + 9))->complete = 0;
    result = ((gfFileIOHandle*)(self+0x6c))->read(path, (const void*)heap, 0);
    if (result) {
        void* header = ((gfFileIOHandle*)(self+0x6c))->getBuffer();
        int valid;
        if (FIELD(header,u32,0) == 0x41524300 && (u16)(FIELD(header,u16,4) + 0xff00) <= 1U) valid = 1;
        else valid = 0;
        if (valid) {
            size = ((gfFileIOHandle*)(self+0x6c))->getSize();
            data = ((gfFileIOHandle*)(self+0x6c))->getBuffer();
            if (FIELD(self,void*,0x20) != NULL) {
                if ((self[9] >> 3) & 1) releaseEffect__9gfArchiveFv(self);
                if ((self[9] >> 6) & 1) gfHeapManager::free(FIELD(self,void*,0x20));
                FIELD(self,void*,0x20) = NULL;
            }
            if (FIELD(self,void*,0x1c) != NULL) {
                gfHeapManager::free(FIELD(self,void*,0x1c));
                FIELD(self,void*,0x1c) = NULL;
            } else {
                node = FIELD(self,u8*,0x68);
                if (node != NULL) {
cursor0 = node; flag0 = node + 13;
for (index = 0; index < FIELD(node,u16,2); flag0 += 16, cursor0 += 16, index++) {
if ((*flag0 >> 7) & 1) { gfHeapManager::free(FIELD(cursor0,void*,16)); FIELD(cursor0,void*,16) = NULL; ((EntryFlags*)flag0)->owned = 0; }
}
child1 = FIELD(node,u8*,4);
if (child1 != NULL) {
cursor1 = child1; flag1 = child1 + 13;
for (index1 = 0; index1 < FIELD(child1,u16,2); flag1 += 16, cursor1 += 16, index1++) {
if ((*flag1 >> 7) & 1) { gfHeapManager::free(FIELD(cursor1,void*,16)); FIELD(cursor1,void*,16) = NULL; ((EntryFlags*)flag1)->owned = 0; }
}
child2 = FIELD(child1,u8*,4);
if (child2 != NULL) {
cursor2 = child2; flag2 = child2 + 13;
for (index2 = 0; index2 < FIELD(child2,u16,2); flag2 += 16, cursor2 += 16, index2++) {
if ((*flag2 >> 7) & 1) { gfHeapManager::free(FIELD(cursor2,void*,16)); FIELD(cursor2,void*,16) = NULL; ((EntryFlags*)flag2)->owned = 0; }
}
child3 = FIELD(child2,u8*,4);
if (child3 != NULL) {
cursor3 = child3; flag3 = child3 + 13;
for (lastIndex = 0; lastIndex < FIELD(child3,u16,2); flag3 += 16, cursor3 += 16, lastIndex++) {
if ((*flag3 >> 7) & 1) { gfHeapManager::free(FIELD(cursor3,void*,16)); FIELD(cursor3,void*,16) = NULL; ((EntryFlags*)flag3)->owned = 0; }
}
if (FIELD(child3,u8*,4) != NULL) reinterpret_cast<gfArchiveEntryArray*>(FIELD(child3,u8*,4))->release();
gfHeapManager::free(child3);
}
gfHeapManager::free(child2);
}
gfHeapManager::free(child1);
}
gfHeapManager::free(node);
}
            }
            FIELD(self,void*,0x68) = NULL;
            ((ArchiveFlags*)(self + 9))->special = 0;
            ((ArchiveFlags*)(self + 9))->complete = 0;
            setFileImageInternalSub__9gfArchiveFPviPv(self, data, size, heap);
            self[9] |= 0x40;
            ((gfFileIOHandle*)(self+0x6c))->release();
            strncpy((char*)self + 0x28, path, 64);
            ((ArchiveFlags*)(self + 9))->complete = result;
        } else result = 0;
    }
    return result;
}
}
#pragma dont_inline reset

gfArchive::gfArchive() : m_prevArchive(0), m_nextArchive(0), m_state(0), unk9(false), unk9_1(false), unk9_2(false), m_hasEntryArrays(false), m_hasEffects(true), m_flag6(false), m_flag7(false), m_refCount(0), m_padC(0), m_nodeCount(0), m_unk10(0), m_Heap(0), m_unk18(0), m_entryArray(0), m_fileImage(0), m_fileSize(0), m_entries(0), m_returnStatus(0x15), m_notify(this) {
    m_archiveFilePath[0] = 0;
    g_gfArchiveManager->pushback(this);
}

// HYPOTHESIS: clones the file image of `source`, or leaves it to update() while the source is still loading.
gfArchive::gfArchive(HeapType heapType, gfArchive* source) : m_prevArchive(0), m_nextArchive(0), m_state(1), unk9(false), unk9_1(false), unk9_2(true), m_hasEntryArrays(false), m_hasEffects(false), m_flag6(false), m_flag7(false), m_refCount(0), m_padC(0), m_nodeCount(0), m_unk10(source), m_Heap(0), m_unk18(0), m_entryArray(0), m_fileImage(0), m_entries(0), m_returnStatus(0x15), m_notify(this) {
    m_Heap = gfHeapManager::getHeap(heapType);
    m_archiveFilePath[0] = 0;
    if (source->unk9) {
        int size = source->m_fileSize;
        void* data = gfMemoryPool::alloc(m_Heap, size, 0x20);
        memcpy(data, source->m_fileImage, size);
        OSReport("File Clone : %s (size:%d byte, adr:0x%06x) \n", source->m_archiveFilePath, size, source);
        void* heap = m_Heap;
        if (m_fileImage != 0) {
            if (m_hasEffects) {
                releaseEffect();
            }
            if (unk9_1) {
                gfHeapManager::free(m_fileImage);
            }
            m_fileImage = 0;
        }
        releaseEntries(this);
        setFileImageInternalSub(data, size, heap);
        strncpy(m_archiveFilePath, source->m_archiveFilePath, 0x40);
        m_unk10 = 0;
        unk9_1 = true;
    }
    g_gfArchiveManager->pushback(this);
}

void gfArchive::setFileImage(void* data, int nodeSize, HeapType heapType) {
    void* heap = gfHeapManager::getHeap(heapType);
    if (m_fileImage != 0) {
        if (m_hasEffects) {
            releaseEffect();
        }
        if (unk9_1) {
            gfHeapManager::free(m_fileImage);
        }
        m_fileImage = 0;
    }
    releaseEntries(this);
    setFileImageInternalSub(data, nodeSize, heap);
}

bool gfArchive::readFileRequest(const char* path, HeapType heapType, int cached, bool compressed, HeapType workHeapType) {
    void* heap = gfHeapManager::getHeap(heapType);
    void* workHeap = 0;
    if (compressed == true) {
        workHeap = gfHeapManager::getHeap(workHeapType);
    }
    unk9 = false;
    m_state = 1;
    if (m_Heap == 0) {
        m_Heap = heap;
    }
    m_unk18 = workHeap;
    m_flag7 = compressed;
    strncpy(m_archiveFilePath, path, 0x40);
    bool result;
    if (lbl_8059FF98) {
        result = m_requestHandle.read(path, (const void*)heap, 0);
    } else {
        release();
        m_requestHandle.setNotify(&m_unk74);
        if (cached) {
            result = m_requestHandle.readRequestCached(path, (const void*)heap, 0, 0);
        } else {
            result = m_requestHandle.readRequest(path, (const void*)heap, 0, 0);
        }
    }
    unk9_1 = true;
    return result;
}

// HYPOTHESIS: starts reading the archive file `path` (cached or not) after checking that it exists; heap is the pool
// the file image is allocated from (map name readFileRequestWithCheck).
bool gfArchive::readFileRequestWithCheck(const char* path, void* heap, int cached) {
    bool result = false;
    if (gfFileIO::checkFile(path) == 0) {
        m_returnStatus = 0x11;
    } else {
        unk9 = false;
        m_state = 1;
        strncpy(m_archiveFilePath, path, 0x40);
        bool started;
        if (lbl_8059FF98) {
            started = m_requestHandle.read(path, heap, 0);
        } else {
            release();
            m_requestHandle.setNotify(&m_unk74);
            if (cached) {
                started = m_requestHandle.readRequestCached(path, heap, 0, 0);
            } else {
                started = m_requestHandle.readRequest(path, heap, 0, 0);
            }
        }
        result = started;
    }
    return result;
}

bool gfArchive::update() {
    bool result = unk9;
    if (!result) {
        if (unk9_2 == true && m_unk10 != 0) {
            gfArchive* source = m_unk10;
            if (source->unk9 == true) {
                int size = source->m_fileSize;
                void* data = gfMemoryPool::alloc(m_Heap, size, 0x20);
                memcpy(data, source->m_fileImage, size);
                OSReport("File Clone : %s (size:%d byte, adr:0x%06x) \n", source->m_archiveFilePath, size, source);
                void* heap = m_Heap;
                if (m_fileImage != 0) {
                    if (m_hasEffects) {
                        releaseEffect();
                    }
                    if (unk9_1) {
                        gfHeapManager::free(m_fileImage);
                    }
                    m_fileImage = 0;
                }
                releaseEntries(this);
                setFileImageInternalSub(data, size, heap);
                strncpy(m_archiveFilePath, source->m_archiveFilePath, 0x40);
                m_unk10 = 0;
                unk9_1 = true;
            }
        } else if (m_state == 1 && *(int*)&m_requestHandle != 0 && m_requestHandle.isReady()) {
            m_returnStatus = m_requestHandle.getReturnStatus();
            if (m_returnStatus == 0 && !m_requestHandle.isCanceled() && !m_requestHandle.isCancelRequested()) {
                if (static_cast<gfArchiveFileHeader*>(m_requestHandle.getBuffer())->isValid() == true || m_flag7 == true) {
                    void* heap = m_Heap;
                    if (heap == 0) {
                        heap = (void*)m_requestHandle.getPool();
                    }
                    void* buffer = m_requestHandle.getBuffer();
                    int size = m_requestHandle.getSize();
                    if (m_flag7 == true) {
                        u32 rawSize = CXGetUncompressedSize(buffer);
                        void* work = gfMemoryPool::alloc(m_unk18, size, 0x20);
                        memcpy(work, buffer, size);
                        gfHeapManager::free(buffer);
                        buffer = gfMemoryPool::alloc(heap, rawSize, 0x20);
                        CXUncompressLZ(work, buffer);
                        DCFlushRange(buffer, rawSize);
                        gfHeapManager::free(work);
                        size = rawSize;
                        m_entryArray = static_cast<gfArchiveEntryArray*>(gfMemoryPool::alloc(m_Heap, 0x800, 0x20));
                    }
                    if (m_fileImage != 0) {
                        if (m_hasEffects) {
                            releaseEffect();
                        }
                        if (unk9_1) {
                            gfHeapManager::free(m_fileImage);
                        }
                        m_fileImage = 0;
                    }
                    setFileImageInternalSub(buffer, size, heap);
                }
                m_requestHandle.release();
            }
            unk9 = true;
        } else {
            result = false;
        }
    }
    return result;
}

gfArchive::~gfArchive() {
    if (!unk9 && *(int*)&m_requestHandle != 0) {
        if (!m_requestHandle.isReady() && !m_requestHandle.isCancelRequested()) {
            m_requestHandle.cancelRequest();
        }
    }
    release();
    m_flag6 = true;
    g_gfArchiveManager->remove(this);
}
