#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <types.h>

// A cache of 65 sticker textures: entries are reference counted and the unused ones are kept in a
// least-recently-used list, so a texture is only reloaded once its slot is recycled.
class muAdvSealTexMgr {
public:
    // HYPOTHESIS: the sticker record the texture belongs to (id and file name are read).
    struct Key {
        s32 m_id;
        u32 unk4;
        const char* m_name;
    };
    struct Entry {
        Entry* m_prev;      // 0x0
        Entry* m_next;      // 0x4
        u16 m_index;        // 0x8
        u16 m_refCount;     // 0xA
        const Key* m_key;   // 0xC
        void* m_tex;        // 0x10

        Entry() : m_tex(NULL) { }
    };

    Entry m_entries[65];    // 0x0
    gfFileIOHandle m_fileHandle; // 0x514
    Entry* m_loading;       // 0x518 HYPOTHESIS: the entry update() is loading
    Entry* m_head;          // 0x51C the free list (oldest first)
    Entry* m_tail;          // 0x520

    muAdvSealTexMgr();
    ~muAdvSealTexMgr() {
        u32 i;
        Entry* entry = m_entries;
        for (i = 0; i < 65; i++, entry++) {
            if (entry->m_tex != NULL) {
                gfHeapManager::free(entry->m_tex);
                entry->m_tex = NULL;
            }
        }
    }
    bool update(bool cancel);
    int regist(const Key* key);
    void un_regist(int* handle);

    // HYPOTHESIS: inline accessors seen in muAdvSealWinMount::set_preview.
    bool isLoaded(int handle) const {
        if (handle < 0 || m_entries[handle].m_tex == NULL) {
            return false;
        }
        return true;
    }
    // HYPOTHESIS: an inline of the figure window.
    bool isRegist(const Key* key) const {
        if (key != NULL) {
            u32 i;
            const Entry* entry = m_entries;
            for (i = 0; i < 65; i++, entry++) {
                if (entry->m_key != NULL && entry->m_key->m_id == key->m_id) {
                    break;
                }
            }
            if (i < 65) {
                return true;
            }
        }
        return false;
    }
    void** getTex(int handle) {
        if (handle < 0 || !isLoaded(handle) || m_entries[handle].m_tex == NULL) {
            return NULL;
        }
        return &m_entries[handle].m_tex;
    }
};
static_assert(sizeof(muAdvSealTexMgr) == 0x524, "Class is wrong size!");
