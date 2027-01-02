#include <snd/snd_system.h>
#include <gf/gf_heap_manager.h>
#include <types.h>

sndHeapSys::sndHeapSys() {
    for (u32 i = 0; i < 30; i++) {
        m_groups[i].m_index = i;
        m_groups[i].m_isLoaded = 0;
        m_groups[i].m_size = 0;
    }
    m_levelOwner[0] = 0x1C;
    m_levelOwner[1] = 0x1C;
    m_levelOwner[2] = 0x1C;
    m_heapAddresses[0] = gfHeapManager::alloc(Heaps::Sound, 0x2C699A);
    m_heapArr[0].Create(m_heapAddresses[0], 0x2C699A);
    m_heapMaxSizeArr[0] = m_heapArr[0].GetFreeSize();
    m_heapAddresses[1] = gfHeapManager::alloc(Heaps::Sound, 0x133333);
    m_heapArr[1].Create(m_heapAddresses[1], 0x133333);
    m_heapMaxSizeArr[1] = m_heapArr[1].GetFreeSize();
    m_heapAddresses[2] = gfHeapManager::alloc(Heaps::Sound, 0x151CCD);
    m_heapArr[2].Create(m_heapAddresses[2], 0x151CCD);
    m_heapMaxSizeArr[2] = m_heapArr[2].GetFreeSize();
    for (u32 i = 0; i < 4; i++) {
        m_heapAddresses[i + 3] = gfHeapManager::alloc(Heaps::Sound, 0xF4800);
        m_heapArr[i + 3].Create(m_heapAddresses[i + 3], 0xF4800);
        m_heapMaxSizeArr[i + 3] = m_heapArr[i + 3].GetFreeSize();
    }
    m_heapAddresses[7] = gfHeapManager::alloc(Heaps::Sound, 0x66666);
    m_heapArr[7].Create(m_heapAddresses[7], 0x66666);
    m_heapMaxSizeArr[7] = m_heapArr[7].GetFreeSize();
    for (u32 i = 8; i <= 10; i++) {
        m_heapAddresses[i] = gfHeapManager::alloc(Heaps::Sound, 0xF555);
        m_heapArr[i].Create(m_heapAddresses[i], 0xF555);
        m_heapMaxSizeArr[i] = m_heapArr[i].GetFreeSize();
    }
    // Heap 11 is only created on demand (getUseHeapId).
    m_heapAddresses[11] = NULL;
    m_heapMaxSizeArr[11] = 0;
    m_heapCurrSizeArr[0] = 0;
    m_heapCurrSizeArr[1] = 0;
    m_heapCurrSizeArr[2] = 0;
    m_heapCurrSizeArr[3] = 0;
    m_heapCurrSizeArr[4] = 0;
    m_heapCurrSizeArr[5] = 0;
    m_heapCurrSizeArr[6] = 0;
    m_heapCurrSizeArr[7] = 0;
    m_heapCurrSizeArr[8] = 0;
    m_heapCurrSizeArr[9] = 0;
    m_heapCurrSizeArr[10] = 0;
    m_heapCurrSizeArr[11] = 0;
}

// Heap 11 is only created on demand, so it is the one destroyed under a check.
sndHeapSys::~sndHeapSys() {
    m_heapArr[0].Destroy();
    gfHeapManager::free(m_heapAddresses[0]);
    m_heapArr[1].Destroy();
    gfHeapManager::free(m_heapAddresses[1]);
    m_heapArr[2].Destroy();
    gfHeapManager::free(m_heapAddresses[2]);
    if (m_heapAddresses[11] != NULL) {
        m_heapArr[11].Destroy();
        gfHeapManager::free(m_heapAddresses[11]);
    }
    m_heapArr[7].Destroy();
    gfHeapManager::free(m_heapAddresses[7]);
    for (u32 i = 0; i < 4; i++) {
        m_heapArr[i + 3].Destroy();
        gfHeapManager::free(m_heapAddresses[i + 3]);
    }
    for (u32 i = 8; i <= 10; i++) {
        m_heapArr[i].Destroy();
        gfHeapManager::free(m_heapAddresses[i]);
    }
}

nw4r::snd::SoundMemoryAllocatable* sndHeapSys::getHeapP(s32 slot) {
    return &m_heapArr[slot];
}


// The heap slot a group is loaded into for the requested heap level (0x1C: none fits) and its size reserved there.
s32 sndHeapSys::getUseHeapId(s32 heapLevel, SndGroupID groupId, s32 size) {
    s32 slot = heapLevel;
    switch (heapLevel) {
    case 3:
        slot = 0x1C;
        switch (groupId) {
        case Snd_Group_Copy_Captain ... Snd_Group_Stage_Crayon - 1:
            // The copy ability groups take the first of the three heaps 8 to 10 that is still empty.
            if (m_heapCurrSizeArr[8] == 0 && m_heapMaxSizeArr[8] >= size) {
                m_heapCurrSizeArr[8] = size;
                return 8;
            }
            if (m_heapCurrSizeArr[9] == 0 && m_heapMaxSizeArr[9] >= size) {
                m_heapCurrSizeArr[9] = size;
                return 9;
            }
            if (m_heapCurrSizeArr[10] == 0 && m_heapMaxSizeArr[10] >= size) {
                m_heapCurrSizeArr[10] = size;
                return 10;
            }
            break;
        default:
            slot = findFreeLevel();
            if ((u32)groupId == Snd_Group_Fighter_Kirby && slot != 0x1C) {
                m_levelOwner[0] = slot;
            }
            break;
        }
        break;
    case 12:
    case 22: {
        s32 level = m_levelOwner[1];
        if (level == 0x1C) {
            slot = findFreeLevel();
            if (slot != 0x1C) {
                m_levelOwner[1] = slot;
            }
            break;
        }
        if (m_heapMaxSizeArr[level] >= size + m_heapCurrSizeArr[level]) {
            slot = level;
            break;
        }
        level = m_levelOwner[2];
        if (level == 0x1C) {
            slot = findFreeLevel();
            if (slot != 0x1C) {
                m_levelOwner[2] = slot;
            }
            break;
        }
        if (m_heapMaxSizeArr[level] >= size + m_heapCurrSizeArr[level]) {
            slot = level;
            break;
        }
        slot = 0x1C;
        break;
    }
    case 23:
        slot = 2;
        break;
    case 24:
        slot = 1;
        break;
    case 25:
        slot = 1;
        break;
    case 11:
        m_heapAddresses[11] = gfHeapManager::alloc(Heaps::MenuResource, 0x100000);
        m_heapArr[11].Create(m_heapAddresses[11], 0x100000);
        m_heapMaxSizeArr[11] = m_heapArr[11].GetFreeSize();
        break;
    case 26:
        slot = 1;
        break;
    case 27:
        if ((u32)groupId == Snd_Group_Copy_All || ((u32)groupId >= Snd_Group_Stage_Crayon && (u32)groupId <= Snd_Group_Stage_Onett)) {
            slot = 1;
        } else {
            for (s32 level = 3; level <= 6; level++) {
                if (m_heapMaxSizeArr[level] >= size + m_heapCurrSizeArr[level]) {
                    slot = level;
                    break;
                }
            }
        }
        break;
    }
    if (slot >= 12) {
        return 0x1C;
    }
    if (m_heapMaxSizeArr[slot] >= size + m_heapCurrSizeArr[slot]) {
        m_heapCurrSizeArr[slot] += size;
    } else {
        slot = 0x1C;
    }
    return slot;
}

// HYPOTHESIS: inline helper. The number of loaded groups in a heap slot, minus one (-1 when the slot is unused or holds none).
static inline s32 getLastGroupNumber(sndHeapSys* sys, int slot) {
    s32 loaded = -1;
    nw4r::snd::SoundHeap* heap = &sys->m_heapArr[slot];
    if (heap->IsValid()) {
        for (u32 i = 0; i < 30; i++) {
            bool used = false;
            sndHeapSys::sndHeapGroup* group = &sys->m_groups[i];
            if (group->m_isLoaded != 0 && group->m_level == slot) {
                used = true;
            }
            if (used) {
                loaded++;
            }
        }
    }
    return loaded;
}

// Reserves the level after the last loaded group of the heap slot.
s32 sndHeapSys::reserveNextHeapLevel(s32 slot, SndGroupID groupId, s32 size) {
    return reserveHeapLevel(slot, groupId, getLastGroupNumber(this, slot) + 1, size);
}

// Records the group in a free table entry and returns its handle (the entry, the slot and the given level), or -1 when
// the table is full.
s32 sndHeapSys::reserveHeapLevel(s32 slot, SndGroupID groupId, s32 level, s32 size) {
    s32 handle = -1;
    if (level >= 0 && m_heapArr[slot].IsValid()) {
        for (u32 i = 0; i < 30; i++) {
            if (m_groups[i].m_isLoaded == 0) {
                handle = (m_groups[i].m_index << 16) | ((slot & 0xFF) << 8) | (level & 0xFF);
                m_groups[i].m_isLoaded = 1;
                m_groups[i].m_level = slot;
                m_groups[i].m_groupId = groupId;
                m_groups[i].m_handle = handle;
                m_groups[i].m_size = size;
                break;
            }
        }
    }
    return handle;
}

void sndHeapSys::saveState(SndGroupID groupId, s32 slot) {
    m_heapArr[slot].SaveState();
}

// HYPOTHESIS: small inline accessors (the entry of the group table, and the group count in byte 3 of a handle).
static inline sndHeapSys::sndHeapGroup* getGroup(sndHeapSys* heap, u32 i) {
    if (i < 30) {
        return &heap->m_groups[i];
    }
    return NULL;
}
static inline s32 getCount(s32 handle) { return handle & 0xFF; }

// Forgets the groups that were loaded under the handle (every dynamic heap when the slot is 0x1B and the handle 0).
void sndHeapSys::reserveFreeGroup(s32 handle, s32 slot) {
    u32 i;
    s32 level = (handle >> 8) & 0xFF;
    s32 count = getCount(handle);
    if (slot == 0x1B && handle == 0) {
        for (i = 0; i < 30; i++) {
            if (m_groups[i].m_isLoaded != 0 && (m_groups[i].m_level == 1 || (m_groups[i].m_level >= 3 && m_groups[i].m_level <= 6))) {
                m_groups[i].m_isLoaded = 0;
            }
        }
        m_heapCurrSizeArr[1] = 0;
        m_heapCurrSizeArr[3] = 0;
        m_heapCurrSizeArr[4] = 0;
        m_heapCurrSizeArr[5] = 0;
        m_heapCurrSizeArr[6] = 0;
        return;
    }
    for (i = 0; i < 30; i++) {
        sndHeapGroup* group = getGroup(this, i);
        if (group->m_isLoaded != 0 && group->m_level == level && handle == group->m_handle) {
            m_heapCurrSizeArr[level] -= group->m_size;
            group->m_isLoaded = 0;
        }
    }
    if (level >= 3 && level <= 6 && count == 0) {
        if (level == m_levelOwner[0]) {
            m_levelOwner[0] = 0x1C;
        } else if (level == m_levelOwner[1]) {
            m_levelOwner[1] = 0x1C;
        } else if (level == m_levelOwner[2]) {
            m_levelOwner[2] = 0x1C;
        }
    }
}

static inline s32 getHandleCount(s32 handle) { return handle & 0xFF; }

// Rolls the heap of the handle back to the state it had before the group was loaded.
void sndHeapSys::freeGroup(s32 handle, s32 slot) {
    s32 level = (handle >> 8) & 0xFF;
    s32 count = getHandleCount(handle);
    if (slot == 0x1B && handle == 0) {
        m_heapArr[1].LoadState(0);
        for (u32 i = 3; i <= 6; i++) {
            m_heapArr[i].LoadState(0);
        }
        return;
    }
    if (level == 0x1B) {
        level = 3;
    }
    if (m_heapArr[level].GetCurrentLevel() >= count) {
        m_heapArr[level].LoadState(count);
    }
    if (level == 11) {
        m_heapArr[11].Destroy();
        gfHeapManager::free(m_heapAddresses[11]);
        m_heapAddresses[11] = NULL;
        m_heapMaxSizeArr[11] = 0;
    }
}

bool sndHeapSys::isLoaded(SndGroupID groupId) {
    for (u32 i = 0; i < 30; i++) {
        sndHeapGroup* group = getGroup(this, i);
        if (group != NULL && group->m_isLoaded != 0 && group->m_groupId == groupId) {
            return true;
        }
    }
    return false;
}

// The first of the levels 3 to 6 that no loaded group uses; 0x1C when all are taken.
int sndHeapSys::findFreeLevel() {
    int result;
    for (int level = 3; (u32)level <= 6; level++) {
        result = level;
        for (u32 i = 0; i < 30; i++) {
            bool used = false;
            sndHeapGroup* group = &m_groups[i];
            if (group->m_isLoaded != 0 && group->m_level == level) {
                used = true;
            }
            if (used) {
                result = 0x1C;
                break;
            }
        }
        if (result != 0x1C) {
            break;
        }
    }
    return result;
}
