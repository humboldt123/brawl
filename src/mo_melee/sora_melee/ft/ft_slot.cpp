#define FT_SLOT_UNIT

#include <OS/OSError.h>
#include <ft/ft_kind_conversion.h>
#include <ft/ft_manager.h>
#include <ft/ft_slot.h>
#include <ft/ft_slot_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <so/so_array.h>
#include <types.h>

extern "C" {
void fn_27_11CA3C(ftSlot* slot, gmCharacterKind kind, u8 costumeId, u8 instanceNo, u8 count, ftKind* kinds);
void fn_27_11CDDC(ftSlot* slot);
void fn_27_11D534(ftSlot* slot, u8 instanceNo);
void fn_27_11EF98(ftSlot* slot, const ftSlot* other);
void fn_27_11F4E0(ftSlot* slot, ftSlot* other);
void fn_27_11F698(ftSlot* slot, int slotNo, ftKind kind, int heapNo, int index);
void fn_27_11F8F0(ftSlot* slot, u32 mask, int cancel);
// HYPOTHESIS: ftSlot::process (unnamed in sora_melee).
void fn_27_120304(ftSlot* slot);
int fn_27_1219B4(ftSlotManager* manager, gmCharacterKind kind, int heapNo);
}

// The Alloys (every one of them shares the slots from the fifth on).
static inline const bool isZako(gmCharacterKind kind) {
    bool result = false;
    if (kind >= Character_Zako_Boy && kind <= Character_Zako_Ball) {
        result = true;
    }
    return result;
}

static inline void clearInstance(ftSlot* slot, u8 no) {
    slot->m_instances[no].m_resIds[0] = 0xFFFF;
    slot->m_instances[no].m_resIds[1] = 0xFFFF;
    slot->m_instances[no].m_resIds[2] = 0xFFFF;
    for (u8 i = 0; i < 12; i++) {
        slot->m_instances[no].m_motionResIds[i] = 0xFFFF;
    }
    slot->m_instances[no].unk44 = 0xFFFF;
    slot->m_instances[no].unk48 = 0xFFFF;
    slot->m_instances[no].unk4C = 0xFFFF;
    slot->m_instances[no].unk50 = 0;
}

static inline void clearKirbyResource(ftSlot* slot, u8 no) {
    slot->m_kirbyResources[no].m_kind = (ftKind)-1;
    slot->m_kirbyResources[no].m_isCopySetup = false;
    slot->m_kirbyResources[no].m_flags = 0;
    slot->m_kirbyResources[no].m_state = -1;
    for (int i = 0; i < 4U; i++) {
        slot->m_kirbyResources[no].m_res[i].m_resId = 0xFFFF;
        slot->m_kirbyResources[no].m_res[i].unk4 = -1;
    }
}

static inline void clearKirbyHeaps(ftSlot* slot) {
    for (int i = 0; i < 3; i++) {
        slot->m_kirbyHeaps[i].m_pool = NULL;
        slot->m_kirbyHeaps[i].m_characterKind = Character_SelectNone;
        slot->m_kirbyHeaps[i].m_slotNo = -1;
        slot->m_kirbyHeaps[i].m_heapNo = -1;
    }
}

ftSlot::ftSlot() : unk4(0), unk158(0), unk159(0), unk15A(0), m_costumeId(0xFF), unk15C(0), unk15D(1), unk15E(1), unk15F(0), unk170(-1), m_slotNo(0), unk4D0(NULL) {
    for (u8 i = 0; i < 4; i++) {
        m_instances[i].m_flags = 0;
        clearInstance(this, i);
    }
    for (u8 i = 0; i < 8; i++) {
        clearKirbyResource(this, i);
    }
    clearKirbyHeaps(this);
    m_resources.clear();
    m_kirbyOrders.clear();
}

void fn_27_11CA3C(ftSlot* slot, gmCharacterKind kind, u8 costumeId, u8 instanceNo, u8 count, ftKind* kinds) {
    slot->unk15D = 0;
    slot->unk15E = 1;
    slot->unk159 = 0;
    slot->unk4 = 0;
    slot->unk158 = count;
    slot->m_characterKind = kind;
    slot->m_costumeId = costumeId;
    slot->unk15A = instanceNo;
    slot->unk15F = 0;
    slot->unk15C = 0;
    slot->m_resources.clear();
    slot->m_kirbyOrders.clear();
    for (u8 i = 0; i < count; i++) {
        slot->m_instances[i].m_kind = kinds[i];
        clearInstance(slot, i);
        if (isZako(kind)) {
            slot->m_instances[i].unk50 |= 0x11;
        } else if (kinds[i] == Fighter_WarioMan) {
            slot->m_instances[i].unk50 |= 0x31;
        } else if (kinds[i] == Fighter_Wario) {
            slot->m_instances[i].unk50 |= 4;
        } else if (kinds[i] == Fighter_GKoopa) {
            slot->m_instances[i].unk50 |= 0x19;
        } else if (kinds[i] == Fighter_Koopa) {
            slot->m_instances[i].unk50 |= 0x88;
        } else if (kinds[i] == Fighter_PokeTrainer) {
            slot->m_instances[i].unk50 |= 0x10;
        } else if (kind == Character_PokeLizardon_Solo || kind == Character_PokeZenigame_Solo || kind == Character_PokeFushigisou_Solo) {
            slot->m_instances[i].unk50 |= 0x40;
        }
    }
    for (u8 i = 0; i < 8; i++) {
        clearKirbyResource(slot, i);
    }
    clearKirbyHeaps(slot);
    slot->unk4D0 = NULL;
    if (kind == Character_Kirby) {
        for (u8 i = 0; i < 3; i++) {
            slot->m_kirbyHeaps[i].m_pool = gfMemoryPool::create(gfHeapManager::getHeap(slot->m_resourceHeapType), 0x99000);
            slot->m_kirbyHeaps[i].m_pool->createMEMAllocator(slot->m_resourceHeapType, 0);
            gfHeapManager::registHeap(slot->m_kirbyHeaps[i].m_heapId, slot->m_kirbyHeaps[i].m_pool);
        }
    } else if (kind == Character_PokeLizardon_Trainer || kind == Character_PokeZenigame_Trainer || kind == Character_PokeFushigisou_Trainer) {
        slot->unk4D0 = gfMemoryPool::create(gfHeapManager::getHeap(slot->m_resourceHeapType), 0x19000);
        slot->unk4D0->createMEMAllocator(slot->m_resourceHeapType, 0);
        gfHeapManager::registHeap(slot->m_pokeTrainerInstanceHeap, slot->unk4D0);
    }
    slot->unk170 = fn_27_1219B4(g_ftSlotManager, kind, -1);
    slot->unk16C = slot->m_resourceHeapType;
    OSReport("#ftSlot init [%d Color:%d Kind:%d] \n", slot->m_slotNo, slot->m_costumeId, slot->m_characterKind);
}

static inline void releaseFlexHeap(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = manager->m_flexHeaps.at(i);
        if (info.m_heapNo == heapNo) {
            info.m_refCount--;
            if (info.m_refCount == 0) {
                manager->m_flexHeaps.erase(i);
            }
            return;
        }
    }
}

void fn_27_11CDDC(ftSlot* slot) {
    fn_27_11F8F0(slot, 0xE00, 0);
    slot->remove(0xFF, 0xFFFFFFFF, 0);
    slot->unk158 = 0;
    slot->unk15D = 1;
    slot->unk4 = 0;
    slot->m_costumeId = 0xFF;
    slot->unk159 = 0;
    releaseFlexHeap(g_ftSlotManager, slot->unk170);
    slot->unk170 = -1;
    for (u8 i = 0; i < 3; i++) {
        if (slot->m_kirbyHeaps[i].m_pool) {
            gfMemoryPool::destory(slot->m_kirbyHeaps[i].m_pool);
            gfHeapManager::removeHeap(slot->m_kirbyHeaps[i].m_heapId);
            slot->m_kirbyHeaps[i].m_pool = NULL;
        }
    }
    if (slot->unk4D0) {
        gfMemoryPool::destory(slot->unk4D0);
        gfHeapManager::removeHeap(slot->m_pokeTrainerInstanceHeap);
        slot->unk4D0 = NULL;
    }
    OSReport("#ftSlot exit [%d] \n", slot->m_slotNo);
}

void ftSlot::removeAll() {
    fn_27_11F8F0(this, 0xE00, 1);
    m_kirbyOrders.clear();
    remove(0xFF, 0xFFFFFFFE, 1);
    m_resources.clear();
    unk15F = 1;
}

static inline HeapType getFlexHeap0(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = manager->m_flexHeaps.at(i);
        if (info.m_heapNo == heapNo) {
            return info.unk0;
        }
    }
    return Heaps::Invalid;
}

static inline HeapType getFlexHeap4(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = manager->m_flexHeaps.at(i);
        if (info.m_heapNo == heapNo) {
            return info.unk4;
        }
    }
    return Heaps::Invalid;
}

static inline u32 getInstanceFlags(const ftSlot::Instance* instance) {
    return instance->m_flags;
}

void ftSlot::load(int no, u32 flags, int p3) {
    if (unk15F != 1) {
        u32 loaded = getInstanceFlags(&m_instances[no]);
        flags &= ~loaded;
        if (flags != 0) {
            if ((int)flags & 1) {
                loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & 1, m_costumeId, getFlexHeap4(g_ftSlotManager, unk170), unk16C, p3);
            }
            if ((int)flags & 0x12) {
                loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & 0x12, m_costumeId, getFlexHeap0(g_ftSlotManager, unk170), m_resourceHeapType, p3);
            }
            loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & ~0x13, m_costumeId, m_resourceHeapType, m_resourceHeapType, (int)(isZako(m_characterKind) != true));
            unk4 = 1;
        }
        m_instances[no].m_flags = loaded;
    }
}

// Queues a resource group of one instance unless it is queued already.
static inline void pushOrder(ftSlot* slot, u32 no, u32 flags) {
    int count = slot->m_resources.size();
    for (int i = 0; i < count; i++) {
        if (no == slot->m_resources.at(i).m_instanceNo && flags == slot->m_resources.at(i).m_flags) {
            return;
        }
    }
    ftSlot::LoadOrder order = { (u8)no, flags };
    slot->m_resources.push(order);
}

void fn_27_11D534(ftSlot* slot, u8 no) {
    switch (slot->m_characterKind) {
    case Character_PokeLizardon_Trainer:
    case Character_PokeZenigame_Trainer:
    case Character_PokeFushigisou_Trainer:
        slot->load(3, 9, 0);
        for (u8 i = 0; i < 3; i++) {
            if (i == no) {
                slot->load(i, 9, 0);
            } else {
                slot->load(i, 1, 0);
            }
        }
        pushOrder(slot, 3, 0x1F2);
        for (u8 i = 0; i < 3; i++) {
            pushOrder(slot, i, 0x12);
        }
        break;
    case Character_IceClimber:
        slot->load(no, 9, 0);
        pushOrder(slot, no, 0x12);
        break;
    default:
        for (u8 i = 0; i < slot->unk158; i++) {
            if (slot->m_instances[i].unk50 & 0x40) {
                if (no == i) {
                    slot->load(i, 0xD, 0);
                } else {
                    slot->load(i, 1, 0);
                }
            } else {
                slot->load(i, 9, 0);
            }
            pushOrder(slot, i, 0x12);
            if (slot->m_instances[i].unk50 & 8) {
                pushOrder(slot, i, 0x100);
            }
            if (slot->m_instances[i].unk50 & 4) {
                pushOrder(slot, i, 0xC0);
            }
            if (slot->m_instances[i].unk50 & 0x80) {
                pushOrder(slot, i, 0x20);
            }
        }
        break;
    }
}

// The slot of an Alloy kind whose instance has all of the flags loaded, or -1.
static inline int searchZakoSlot(ftSlotManager* manager, gmCharacterKind kind, int no, u32 flags) {
    for (int i = 4; i < (int)manager->m_slotCount; i++) {
        if (manager->m_slots[i].unk15D == 0 && kind == manager->m_slots[i].m_characterKind && (manager->m_slots[i].m_instances[no].m_flags & flags) == flags) {
            return i;
        }
    }
    return -1;
}

void ftSlot::loadBootResource2ndary(int no) {
    gmCharacterKind kind = m_characterKind;
    if (isZako(m_characterKind) == true) {
        if (searchZakoSlot(g_ftSlotManager, kind, no, 0x140) != -1) {
            return;
        }
    }
    switch (kind) {
    case Character_IceClimber:
    case Character_PokeLizardon_Trainer:
    case Character_PokeZenigame_Trainer:
    case Character_PokeFushigisou_Trainer:
        load(no, 0xE0, 0);
        pushOrder(this, no, 0x100);
        break;
    default:
        if (!(m_instances[no].unk50 & 0x20)) {
            if (!(m_instances[no].unk50 & 1)) {
                load(no, 0xA0, 0);
            }
            load(no, 0x40, 0);
        }
        if (!(m_instances[no].unk50 & 2)) {
            pushOrder(this, no, 0x100);
        }
        if (!(m_instances[no].unk50 & 1)) {
            pushOrder(this, no, 0xA0);
        }
        break;
    }
}

// HYPOTHESIS: a view of the slot layout: the request flag at +0x4, the per-instance records (0x54 bytes from +0x8) and
// the eight Kirby copy resource records (0x30 bytes from +0x310).
struct ftSlotKirbyResourceView {
    struct {
        u32 m_resId;
        u32 unk4;
    } m_res[4];
    int m_kind; // +0x20
    int unk24;
    int m_state; // +0x28, -1 when unused
    bool m_isCopySetup; // +0x2C
    char _2d[3];
};

struct ftSlotView {
    void* m_vtable;
    int m_isRequested; // +0x4
    struct {
        ftKind m_kind; // +0x8
        u32 m_flags; // +0xC
        char _8[0x4C];
    } m_instances[9];
    char _2fc[0x14];
    ftSlotKirbyResourceView m_kirbyResources[8]; // +0x310
};

static inline ftSlotView* getView(ftSlot* slot) {
    return reinterpret_cast<ftSlotView*>(slot);
}

static inline const ftSlotView* getView(const ftSlot* slot) {
    return reinterpret_cast<const ftSlotView*>(slot);
}

// The first loaded resource id of a Kirby copy record (0xFFFF if none).
static inline u32 getKirbyResId(ftSlotView* view, u8 index) {
    for (int i = 0; i < 4; i++) {
        if (view->m_kirbyResources[index].m_res[i].m_resId != 0xFFFF) {
            return view->m_kirbyResources[index].m_res[i].m_resId;
        }
    }
    return 0xFFFF;
}


void ftSlot::pushItem(int index) {
    g_ftDataProvider->reqItem(getView(this)->m_instances[index].m_kind);
    getView(this)->m_isRequested = 1;
}

// The flexible heap belongs to another heap user already.
static inline void pushKirbyOrder(ftSlot* slot, int slotNo, ftKind kind, int heapNo, int index) {
    int count = slot->m_kirbyOrders.size();
    for (int i = 0; i < count; i++) {
        if (slotNo == slot->m_kirbyOrders.at(i).m_slotNo && kind == slot->m_kirbyOrders.at(i).m_kind && index == slot->m_kirbyOrders.at(i).m_index) {
            return;
        }
    }
    ftSlot::LoadOrderKirby order = { slotNo, kind, heapNo, index };
    slot->m_kirbyOrders.push(order);
}

static inline void setKirbyHeap(ftSlot* slot, int index, int slotNo, gmCharacterKind kind) {
    slot->m_kirbyHeaps[index].m_slotNo = slotNo;
    slot->m_kirbyHeaps[index].m_characterKind = kind;
}

void fn_27_11EF98(ftSlot* slot, const ftSlot* other) {
    int index = -1;
    for (int i = 0; i < 3; i++) {
        int slotNo = slot->m_kirbyHeaps[i].m_slotNo;
        if (slotNo == other->m_slotNo) {
            return;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (slot->m_kirbyHeaps[i].m_slotNo == -1) {
            index = i;
            break;
        }
    }
    setKirbyHeap(slot, index, other->m_slotNo, other->m_characterKind);
    u8 count = other->unk158;
    for (u8 i = 0; i < count; i++) {
        if (!(other->m_instances[i].unk50 & 0x10)) {
            int heapNo = other->unk170;
            if (slot->unk170 < other->unk170) {
                heapNo = other->unk170 - 1;
            }
            bool used = false;
            for (int j = 0; j < 3; j++) {
                if (heapNo == slot->m_kirbyHeaps[j].m_heapNo && slot->m_kirbyHeaps[j].m_slotNo != -1) {
                    int slotHeapNo = g_ftSlotManager->m_slots[slot->m_kirbyHeaps[j].m_slotNo].unk170;
                    if (slotHeapNo != other->unk170) {
                        used = true;
                        break;
                    }
                }
            }
            if (used == true) {
                for (int j = 0; j < 3; j++) {
                    if (j == heapNo) {
                        continue;
                    }
                    u32 k;
                    for (k = 0; k < 3; k++) {
                        if (j == slot->m_kirbyHeaps[k].m_heapNo) {
                            break;
                        }
                    }
                    if (k == 3) {
                        heapNo = j;
                        break;
                    }
                }
            }
            slot->m_kirbyHeaps[index].m_heapNo = heapNo;
            ftKind kind = other->m_instances[i].m_kind;
            int slotNo = other->m_slotNo;
            pushKirbyOrder(slot, slotNo, kind, heapNo, index);
        }
    }
}

static inline void removeInstanceMask(ftSlot* slot, int no, u32 mask, int cancel) {
    g_ftDataProvider->removeMask(slot->m_instances[no].m_kind, slot->m_slotNo, slot->m_slotNo, mask & ~0xE00, slot->m_costumeId, cancel);
    slot->m_instances[no].m_flags &= ~mask;
}

void ftSlot::remove(int no, u32 flags, int cancel) {
    if ((u32)no == 0xFF) {
        for (u8 i = 0; i < unk158; i++) {
            remove(i, flags, cancel);
        }
    } else {
        u32 mask = flags & getInstanceFlags(&m_instances[no]);
        if (mask != 0) {
            u32 const& kirbyMask = mask & 0xE00;
            if (kirbyMask != 0) {
                fn_27_11F8F0(this, kirbyMask, cancel);
            }
            removeInstanceMask(this, no, mask, cancel);
        }
    }
}

static inline void removeKirbyResource(ftSlot* slot, int slotNo, ftKind kind) {
    for (u8 j = 0; j < 8; j++) {
        if (slotNo == slot->m_kirbyResources[j].m_state && kind == slot->m_kirbyResources[j].m_kind) {
            g_ftDataProvider->removeMask(slot->m_kirbyResources[j].m_kind, slot->m_slotNo, slotNo, slot->m_kirbyResources[j].m_flags, slot->m_costumeId, false);
            clearKirbyResource(slot, j);
        }
    }
}

void fn_27_11F4E0(ftSlot* slot, ftSlot* other) {
    const u8 count = other->unk158;
    for (u8 i = 0; i < count; i++) {
        if (!(other->m_instances[i].unk50 & 0x10)) {
            removeKirbyResource(slot, other->m_slotNo, other->m_instances[i].m_kind);
        }
    }
    for (int i = slot->m_kirbyOrders.size() - 1; i >= 0; i--) {
        int slotNo = slot->m_kirbyOrders.at(i).m_slotNo;
        if (slotNo == other->m_slotNo) {
            slot->m_kirbyOrders.erase(i);
        }
    }
    for (int i = 0; i < 3; i++) {
        int slotNo = slot->m_kirbyHeaps[i].m_slotNo;
        if (slotNo == other->m_slotNo) {
            slot->m_kirbyHeaps[i].m_slotNo = -1;
            slot->m_kirbyHeaps[i].m_characterKind = Character_SelectNone;
            slot->m_kirbyHeaps[i].m_heapNo = -1;
            return;
        }
    }
}

void fn_27_11F8F0(ftSlot* slot, u32 mask, int cancel) {
    for (u8 i = 0; i < 8; i++) {
        if (slot->m_kirbyResources[i].m_state != -1) {
            g_ftDataProvider->removeMask(slot->m_kirbyResources[i].m_kind, slot->m_slotNo, slot->m_kirbyResources[i].m_state, mask & slot->m_kirbyResources[i].m_flags, slot->m_costumeId, cancel);
            slot->m_kirbyResources[i].m_flags &= ~mask;
            if (slot->m_kirbyResources[i].m_flags == 0) {
                clearKirbyResource(slot, i);
            }
        }
    }
}

int ftSlot::getKirbyResourceCount() {
    int count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (getView(this)->m_kirbyResources[(u8)i].m_state != -1 && getKirbyResId(getView(this), i) != 0xFFFF) {
            count++;
        }
    }
    return count;
}

int ftSlot::getKirbyResourceKind(int index) {
    int count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (getView(this)->m_kirbyResources[(u8)i].m_state != -1 && getKirbyResId(getView(this), i) != 0xFFFF) {
            if (index == count) {
                return getView(this)->m_kirbyResources[(u8)i].m_kind;
            }
            count++;
        }
    }
    return -1;
}

void ftSlot::notifyKirbyCopySetup(int kind) {
    for (u32 i = 0; i < 8; i++) {
        if (getView(this)->m_kirbyResources[(u8)i].m_state != -1 && kind == getView(this)->m_kirbyResources[(u8)i].m_kind) {
            getView(this)->m_kirbyResources[(u8)i].m_isCopySetup = true;
        }
    }
}

void ftSlot::notifyKirbyCopyCancel(int kind) {
    for (u32 i = 0; i < 8; i++) {
        if (getView(this)->m_kirbyResources[(u8)i].m_state != -1 && kind == getView(this)->m_kirbyResources[(u8)i].m_kind) {
            getView(this)->m_kirbyResources[(u8)i].m_isCopySetup = false;
        }
    }
}

// HYPOTHESIS: the fighter manager flag bytes at +0x6C (bit 0x40: game started) and +0x6E (bit 0x04).
struct ftSlotManagerFlagsView {
    u8 unk80 : 1;
    u8 m_isGameStarted : 1;
    u8 unk20 : 6;
    u8 unk6d;
    u8 unk6e_f8 : 5;
    u8 unk6e_04 : 1;
    u8 unk6e_03 : 2;
};

static inline ftSlotManagerFlagsView* getManagerFlags() {
    return reinterpret_cast<ftSlotManagerFlagsView*>(reinterpret_cast<u8*>(g_ftManager) + 0x6C);
}

// Every loaded record of the kind (and of the state, unless -1) has its resources in place.
// HYPOTHESIS: +0x15E is a sound flag of the slot (ignored once the game runs) and +0x174 the slot's resource variation.
bool ftSlot::isReadyKirbyCopyResource(int kind, int state) {
    for (u32 i = 0; i < 8; i++) {
        ftSlotView* view = getView(this);
        if (view->m_kirbyResources[(u8)i].m_state != -1 && kind == view->m_kirbyResources[(u8)i].m_kind &&
            (state == -1 || state == view->m_kirbyResources[(u8)i].m_state)) {
            u8 checkSound = *(reinterpret_cast<u8*>(this) + 0x15E);
            ftSlotManagerFlagsView* flags = getManagerFlags();
            if ((bool)flags->m_isGameStarted == true && !flags->unk6e_04) {
                checkSound = 0;
            }
            if (!g_ftDataProvider->isFinishMask((ftKind)view->m_kirbyResources[(u8)i].m_kind,
                                                *reinterpret_cast<int*>(reinterpret_cast<u8*>(this) + 0x174),
                                                view->m_kirbyResources[(u8)i].m_state, view->m_kirbyResources[(u8)i].unk24,
                                                m_costumeId, checkSound)) {
                return false;
            }
        }
    }
    return true;
}

void fn_27_120304(ftSlot* slot) {
    switch (slot->unk4) {
    case 1:
        for (u8 i = 0; i < slot->unk158; i++) {
            if (!g_ftDataProvider->isFinishMask(slot->m_instances[i].m_kind, slot->m_slotNo, slot->m_slotNo, slot->m_instances[i].m_flags & ~0xE00, slot->m_costumeId, slot->unk15E)) {
                return;
            }
        }
        slot->unk4 = 2;
        break;
    case 2: {
        int count = slot->m_resources.size();
        for (int i = 0; i < count; i++) {
            slot->load(slot->m_resources.at(i).m_instanceNo, slot->m_resources.at(i).m_flags, 0);
        }
        slot->m_resources.clear();
        if (slot->unk4 == 2) {
            slot->unk4 = 3;
        }
        break;
    }
    case 3: {
        g_ftSlotManager->syncKirbyResource(slot->m_slotNo);
        int count = slot->m_kirbyOrders.size();
        for (int i = 0; i < count; i++) {
            fn_27_11F698(slot, slot->m_kirbyOrders.at(i).m_slotNo, slot->m_kirbyOrders.at(i).m_kind, slot->m_kirbyOrders.at(i).m_heapNo, slot->m_kirbyOrders.at(i).m_index);
        }
        slot->m_kirbyOrders.clear();
        if (slot->unk4 == 3) {
            slot->unk4 = 0;
        }
        break;
    }
    case 0:
        if (slot->m_resources.size() > 0 || slot->m_kirbyOrders.size() > 0) {
            slot->unk4 = 2;
        }
        break;
    }
    if (slot->unk15C != 0) {
        slot->unk15C--;
    }
}

bool ftSlot::isLoaded(u32 flags) const {
    for (int i = 0; (u8)i < unk158; i++) {
        if (flags & getView(this)->m_instances[(u8)i].m_flags) {
            return true;
        }
    }
    for (int i = 0; i < m_resources.size(); i++) {
        if (flags & m_resources.at(i).m_flags) {
            return true;
        }
    }
    return false;
}

static inline void clearResIds(ftSlotManager::ResIds& ids) {
    for (int i = 0; i < 12; i++) {
        ids.unkDC[i] = 0xFFFF;
    }
    ids.unk10C = 0xFFFF;
    ids.unk110 = 0xFFFF;
    ids.unk114 = 0xFFFF;
}

ftSlotManager::ftSlotManager(int slotCapacity) : m_slots(NULL), m_slotCount(slotCapacity) {
    g_ftSlotManager = this;
    unk74 = 0xFFFF;
    for (int i = 0; i < 0x37; i++) {
        m_resId[i] = 0xFFFF;
        m_finalResId[i] = 0xFFFF;
        unk230.m_resIds[i] = 0xFFFF;
        unk348.m_resIds[i] = 0xFFFF;
        unk460[i] = 0xFFFF;
    }
    clearResIds(unk230);
    clearResIds(unk348);
    unk53C = 0xFFFF;
    m_slots = new (Heaps::System) ftSlot[slotCapacity];
    HeapType instanceHeaps[4] = { Heaps::Fighter1Instance, Heaps::Fighter2Instance, Heaps::Fighter3Instance, Heaps::Fighter4Instance };
    HeapType resourceHeaps[4] = { Heaps::Fighter1Resource, Heaps::Fighter2Resource, Heaps::Fighter3Resource, Heaps::Fighter4Resource };
    int kirbyHeaps[4] = { 0x3C, 0x3F, 0x42, 0x45 };
    for (int i = 0; i < slotCapacity; i++) {
        m_slots[i].m_slotNo = i;
        if (i < 4) {
            m_slots[i].m_instanceHeapType = instanceHeaps[i];
            m_slots[i].m_resourceHeapType = resourceHeaps[i];
            for (int j = 0; j < 3; j++) {
                ftSlot* slot = &m_slots[i];
                slot->m_kirbyHeaps[j].m_heapId = kirbyHeaps[i] + j;
                slot->m_kirbyHeaps[j].m_slotNo = -1;
                slot->m_kirbyHeaps[j].m_characterKind = Character_SelectNone;
            }
            m_slots[i].m_pokeTrainerInstanceHeap = kirbyHeaps[i];
        } else {
            m_slots[i].m_instanceHeapType = Heaps::Fighter4Resource;
            m_slots[i].m_resourceHeapType = Heaps::Fighter4Resource;
            for (int j = 0; j < 3; j++) {
                ftSlot* slot = &m_slots[i];
                slot->m_kirbyHeaps[j].m_heapId = 0xFF;
                slot->m_kirbyHeaps[j].m_slotNo = -1;
                slot->m_kirbyHeaps[j].m_characterKind = Character_SelectNone;
            }
            m_slots[i].m_pokeTrainerInstanceHeap = 0xFF;
        }
    }
    m_flexHeaps.clear();
}

ftSlot::~ftSlot() { }

ftSlotManager::~ftSlotManager() {
    delete[] m_slots;
    m_slots = NULL;
    m_slotCount = 0;
    g_ftSlotManager = NULL;
}

void ftSlotManager::process() {
    for (int i = 0; i < (int)m_slotCount; i++) {
        fn_27_120304(&m_slots[i]);
    }
}

// TODO: clean up, give variables real names
namespace jj_11F698 {
struct Entry { s32 a; s32 b; s32 c; char pad[0x24]; };
extern "C" {
s32 reqMask__14ftDataProviderF6ftKindiiUlUlQ25Heaps8HeapTypebb(s32, s32, s32, s32, s32, u8, s32, s32, s32);
extern s32 g_ftDataProvider;
void fn_27_11F698(u8* self, s32 a1, s32 a2, void* a3, s32 a4) {
    u8 i;
    s32 res;
    s32 off;
    u8* slot;
    s32 mask;
    s32 t;
    for (i = 0; i < 8; i++) {
        off = i * 0x30;
        slot = self + off;
        if (a2 == *(s32*)(slot + 0x330) && a1 == *(s32*)(slot + 0x338)) {
            if (self[0x15F] != 1) {
                res = 0;
                mask = ~*(s32*)(slot + 0x334) & 0xE00;
                if (mask != 0) {
                    t = mask & 0x600;
                    if (t != 0) {
                        res = reqMask__14ftDataProviderF6ftKindiiUlUlQ25Heaps8HeapTypebb(g_ftDataProvider, a2, *(s32*)(self + 0x174), *(s32*)(self + 0x174), t, self[0x15B], (s32)a3 + 0x20, *(s32*)(self + 0x168), 0);
                    }
                    if (mask & 0x800) {
                        res |= reqMask__14ftDataProviderF6ftKindiiUlUlQ25Heaps8HeapTypebb(g_ftDataProvider, a2, *(s32*)(self + 0x174), a1, 0x800, self[0x15B], *(s32*)(self + a4 * 0x14 + 0x490), *(s32*)(self + 0x168), 1);
                    }
                    (*(Entry*)(self + 0x330 + off)).b |= res;
                }
            } else {
                res = 0;
            }

            if (res != 0) {
                *(s32*)(self + 4) = 1;
                return;
            }
            if ((*(Entry*)(self + 0x330 + off)).c == -1) {
                *(s32*)(slot + 0x338) = a1;
            }
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        u8* slot;
        s32 off;
        s32 res;
        off = i * 0x30;
        slot = self + off;
        if (*(s32*)(slot + 0x338) == -1) {
            if (self[0x15F] != 1) {
                res = 0;
                mask = ~*(s32*)(slot + 0x334) & 0xE00;
                if (mask != 0) {
                    t = mask & 0x600;
                    if (t != 0) {
                        res = reqMask__14ftDataProviderF6ftKindiiUlUlQ25Heaps8HeapTypebb(g_ftDataProvider, a2, *(s32*)(self + 0x174), *(s32*)(self + 0x174), t, self[0x15B], (s32)a3 + 0x20, *(s32*)(self + 0x168), 0);
                    }
                    if (mask & 0x800) {
                        res |= reqMask__14ftDataProviderF6ftKindiiUlUlQ25Heaps8HeapTypebb(g_ftDataProvider, a2, *(s32*)(self + 0x174), a1, 0x800, self[0x15B], *(s32*)(self + a4 * 0x14 + 0x490), *(s32*)(self + 0x168), 1);
                    }
                    (*(Entry*)(self + 0x330 + off)).b |= res;
                }
            } else {
                res = 0;
            }

            if (res != 0) {
                (*(Entry*)(self + 0x330 + off)).a = a2;
                *(s32*)(slot + 0x338) = a1;
                *(s32*)(self + 4) = 1;
            }
            return;
        }
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_11FD4C {
extern "C" void onKirbyResourceLoaded__9ftManagerFii(ftManager*, int, int);
extern "C" void onKirbyResourceUnLoaded__9ftManagerFii(ftManager*, int, int);

struct EntryPair {
    unsigned int value;
    int arg;
};

struct EntryBlock {
    char padding[0x310];
    EntryPair entries[4];
};

static inline u8 findEntry(char* self, int id) {
    for (u8 i = 0; i < *(u8*)(self + 0x158); ++i) {
        if (id == *(int*)(self + i * 0x54 + 8)) {
            return i;
        }
    }
    return 0xFF;
}

static inline unsigned int firstValue(EntryBlock* block) {
    for (int j = 0; j < 4; ++j) {
        if (block->entries[j].value != 0xFFFF) {
            return block->entries[j].value;
        }
    }
    return 0xFFFF;
}

static inline void removeValue(EntryBlock* block, unsigned int value, int arg) {
    for (unsigned int j = 0; j < 4; ++j) {
        if (arg == block->entries[j].arg) {
            block->entries[j].value = value;
            block->entries[j].arg = -1;
            return;
        }
    }
}

static inline void addValue(EntryBlock* block, unsigned int value, int arg) {
    for (int j = 0; j < 4; ++j) {
        if (block->entries[j].value == 0xFFFF) {
            block->entries[j].value = value;
            block->entries[j].arg = arg;
            return;
        }
    }
}

extern "C" void fn_27_11FD4C(
    char* self, int kind, int id, unsigned int field,
    unsigned int value, int arg
) {
    switch (kind) {
    case 8: {
        char* entry = self + findEntry(self, id) * 0x54 + 8;
        if (field == 0xC) {
            *(unsigned int*)(entry + 0x48) = value;
        } else if (field == 0xD) {
            *(unsigned int*)(entry + 0x44) = value;
        } else if (field & 0x80) {
            *(unsigned int*)(entry + 0x4C) = value;
        } else {
            *(unsigned int*)(entry + (u8)field * 4 + 0x14) = value;
        }
        break;
    }
    case 6:
        *(unsigned int*)(self + findEntry(self, id) * 0x54 + 0x10) = value;
        break;
    case 5:
        *(unsigned int*)(self + findEntry(self, id) * 0x54 + 0x14) = value;
        break;
    case 7:
        *(unsigned int*)(self + findEntry(self, id) * 0x54 + 0x18) = value;
        break;
    case 11: {
        char* p = self;
        int found = 0;
        for (unsigned int i = 0; i < 8; ++i, p += 0x30) {
            if (id == *(int*)(p + 0x330)) {
                if (arg == *(int*)(p + 0x338)) {
                    if (value == 0xFFFF) {
                        removeValue((EntryBlock*)p, value, arg);
                    } else {
                        addValue((EntryBlock*)p, value, arg);
                    }

                    unsigned int result = firstValue((EntryBlock*)p);
                    if (result != 0xFFFF) {
                        onKirbyResourceLoaded__9ftManagerFii(g_ftManager, *(int*)(self + 0x174), id);
                        goto mark_found;
                    }
                } else {
                mark_found:
                    found = 1;
                }
            }
        }
        if (!found) {
            onKirbyResourceUnLoaded__9ftManagerFii(g_ftManager, *(int*)(self + 0x174), id);
        }
        break;
    }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_12006C {
static inline u8 findEntry(char* self, int id) {
    for (u8 i = 0; i < *(u8*)(self + 0x158); ++i) {
        if (id == *(int*)(self + i * 0x54 + 8)) {
            return i;
        }
    }
    return 0xFF;
}

extern "C" int fn_27_12006C(char* self, int kind, int id, unsigned int field) {
    switch (kind) {
    case 8: {
        char* entry = self + findEntry(self, id) * 0x54 + 8;
        if (field == 0xC) return *(int*)(entry + 0x48);
        if (field == 0xD) return *(int*)(entry + 0x44);
        if (field & 0x80) return *(int*)(entry + 0x4C);
        return *(int*)(entry + (u8)field * 4 + 0x14);
    }
    case 6:
        return *(int*)(self + findEntry(self, id) * 0x54 + 0x10);
    case 5:
        return *(int*)(self + findEntry(self, id) * 0x54 + 0x14);
    case 7:
        return *(int*)(self + findEntry(self, id) * 0x54 + 0x18);
    default:
        return 0xFFFF;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_120218 {
extern "C" u32 fn_27_120218(u8* self, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (arg1 == *(s32*)(self + 0x330) && arg2 == *(s32*)(self + 0x338)) {
            u32 v;
            if (*(u32*)(self + 0x310) != 0xFFFF && (arg2 == -1 || arg2 == *(s32*)(self + 0x314))) {
                v = *(s32*)(self + 0x310);
            } else if (*(u32*)(self + 0x318) != 0xFFFF && (arg2 == -1 || arg2 == *(s32*)(self + 0x31C))) {
                v = *(s32*)(self + 0x318);
            } else if (*(u32*)(self + 0x320) != 0xFFFF && (arg2 == -1 || arg2 == *(s32*)(self + 0x324))) {
                v = *(s32*)(self + 0x320);
            } else if (*(u32*)(self + 0x328) != 0xFFFF && (arg2 == -1 || arg2 == *(s32*)(self + 0x32C))) {
                v = *(s32*)(self + 0x328);
            } else {
                v = 0xFFFF;
            }
            if (v != 0xFFFF) {
                return v;
            }
        }
        self += 0x30;
    }
    return 0xFFFF;
}
}

// TODO: clean up, give variables real names
namespace jj_120818 {
struct CheckObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual s32 check(); };
extern "C" s32 isFinishMask__14ftDataProviderF6ftKindiiUlUlUl(ftDataProvider*, s32, s32, s32, s32, u8, u8);
extern "C" s32 isReady__14ftDataProviderFv(ftDataProvider*);
static inline bool checkSlots(s32 entry, s32 owner, char* obj, u8& k);
static inline bool checkOthers(s32 entry, s32 owner, s32* sm, s32& j, s32& off, char*& obj, u8& k);
extern "C" s32 isReadyRemove__6ftSlotFv(char* p) {
    if (*(s32*)(p + 4) != 0) return 0;
    if (((CheckObject*)(p + 0x178))->check() > 0 || ((CheckObject*)(p + 0x204))->check() > 0) return 0;
    if (*(s32*)(p + 0x160) != 6) {
        s32 entry; u8 k; s32 j; s32 owner; s32* sm; s32 off; char* obj; u8 i;
        for (i = 0; i < *(u8*)(p + 0x158); ++i) {
            owner = *(s32*)(p + 0x174);
            sm = (s32*)g_ftSlotManager;
            j = 0;
            off = 0;
            entry = *(s32*)(p + i * 0x54 + 8);
            if (!checkOthers(entry, owner, sm, j, off, obj, k)) return 0;
        }
    }
    if (isReady__14ftDataProviderFv(g_ftDataProvider) == 0) return 0;
    return 1;
}
static inline bool checkSlots(s32 entry, s32 owner, char* obj, u8& k) {
    for (k = 0; k < 8; ++k) {
        char* slot = obj + k * 0x30;
        s32 slotOwner = *(s32*)(slot + 0x338);
        if (slotOwner == -1) continue;
        if (entry != *(s32*)(slot + 0x330)) continue;
        if (owner != -1 && owner != slotOwner) continue;
        u8 flag = *(u8*)(obj + 0x15E);
        
        if (((u32)(-((((char*)g_ftManager)[0x6C] >> 6) & 1) | ((((char*)g_ftManager)[0x6C] >> 6) & 1)) >> 31) == 1 && ((((char*)g_ftManager)[0x6E] >> 2) & 1) == 0) flag = 0;
        if (isFinishMask__14ftDataProviderF6ftKindiiUlUlUl(g_ftDataProvider, *(s32*)(slot + 0x330), *(s32*)(obj + 0x174), slotOwner, *(s32*)(slot + 0x334), *(u8*)(obj + 0x15B), flag) == 0) return false;
    }
    return true;
}
static inline bool checkOthers(s32 entry, s32 owner, s32* sm, s32& j, s32& off, char*& obj, u8& k) {
    while (j < sm[1]) {
        if (j != owner) {
            obj = (char*)sm[0] + off;
            if (*(u8*)(obj + 0x15D) == 0 && *(s32*)(obj + 0x160) == 6) {
                if (!checkSlots(entry, owner, obj, k)) return 0;
            }
        }
        off += 0x4D4;
        ++j;
    }
    return true;
}
}

// TODO: clean up, give variables real names
namespace jj_120A10 {

struct CheckObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual s32 check(); };

extern "C" s32 isFinishMask__14ftDataProviderF6ftKindiiUlUlUl(ftDataProvider*, s32, s32, s32, s32, u8, u8);
extern "C" s32 isReady__14ftDataProviderFv(ftDataProvider*);
extern "C" u32 isExistEffect__14ftDataProviderFUlUl(ftDataProvider*, void*, s32);

static inline bool checkSlots(s32 entry, s32 owner, char* obj, u8& k);
static inline bool checkOthers(s32 entry, s32 owner, s32* sm, s32& j, s32& off, char*& obj, u8& k);

static inline bool checkReady(char* p) {
    char* obj; s32 off; s32* sm; s32 owner; u8 i; s32 entry; u8 k; s32 j;
    if (*(s32*)(p + 4) != 0) return 0;
    if (((CheckObject*)(p + 0x178))->check() > 0 || ((CheckObject*)(p + 0x204))->check() > 0) return 0;
    if (*(s32*)(p + 0x160) != 6) {
        for (i = 0; i < *(u8*)(p + 0x158); ++i) {
            owner = *(s32*)(p + 0x174);
            sm = (s32*)g_ftSlotManager;
            j = 0;
            off = 0;
            entry = *(s32*)(p + i * 0x54 + 8);
            if (!checkOthers(entry, owner, sm, j, off, obj, k)) return 0;
        }
    }
    return isReady__14ftDataProviderFv(g_ftDataProvider) != 0;
}

extern "C" s32 isReady__6ftSlotFv(char* p) {
    if (!checkReady(p)) return 0;
    char* e;
    u8 i;
    {
        for (i = 0; i < *(u8*)(p + 0x158); ++i) {
            e = p + i * 0x54;
            if ((*(u32*)(e + 0xC) & 2) && isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, *(void**)((char*)g_ftSlotManager + *(s32*)(e + 8) * 4 + 0x78), 1) == 1) return 0;
            if ((*(u32*)(e + 0xC) & 0x10) && isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, *(void**)((char*)g_ftSlotManager + 0x53C), 1) == 1) return 0;
            if ((*(u32*)(e + 0xC) & 0x1000) && isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, *(void**)((char*)g_ftSlotManager + *(s32*)(e + 8) * 4 + 0x154), 1) == 1) return 0;
            if (!(*(u16*)(e + 0x58) & 0x10) && isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, *(void**)((char*)g_ftSlotManager + *(s32*)(e + 8) * 4 + 0x460), 1) == 1) return 0;
        }
        if (*(s32*)(p + 0x160) == 6) {
            char* slot;
            u8 k;
            for (k = 0; k < 8; ++k) {
                slot = p + k * 0x30;
                if (*(s32*)(slot + 0x338) != -1) {
                    if (isFinishMask__14ftDataProviderF6ftKindiiUlUlUl(g_ftDataProvider, *(s32*)(slot + 0x330), *(s32*)(p + 0x174), *(s32*)(slot + 0x338), *(s32*)(slot + 0x334), *(u8*)(p + 0x15B), *(u8*)(p + 0x15E)) == 0) return 0;
                }
                if (*(u32*)(slot + 0x334) & 0x400) {
                    if (isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, *(void**)((char*)g_ftSlotManager + *(s32*)(slot + 0x330) * 4 + 0x460), 1) == 1) return 0;
                }
            }
        }
    }
    return 1;
}

static inline bool checkSlots(s32 entry, s32 owner, char* obj, u8& k) {
    for (k = 0; k < 8; ++k) {
        char* slot = obj + k * 0x30;
        s32 slotOwner = *(s32*)(slot + 0x338);
        if (slotOwner == -1) continue;
        if (entry != *(s32*)(slot + 0x330)) continue;
        if (owner != -1 && owner != slotOwner) continue;
        u8 flag = *(u8*)(obj + 0x15E);

        if (((u32)(-((((char*)g_ftManager)[0x6C] >> 6) & 1) | ((((char*)g_ftManager)[0x6C] >> 6) & 1)) >> 31) == 1 && ((((char*)g_ftManager)[0x6E] >> 2) & 1) == 0) flag = 0;
        if (isFinishMask__14ftDataProviderF6ftKindiiUlUlUl(g_ftDataProvider, *(s32*)(slot + 0x330), *(s32*)(obj + 0x174), slotOwner, *(s32*)(slot + 0x334), *(u8*)(obj + 0x15B), flag) == 0) return false;
    }
    return true;
}

static inline bool checkOthers(s32 entry, s32 owner, s32* sm, s32& j, s32& off, char*& obj, u8& k) {
    while (j < sm[1]) {
        if (j != owner) {
            obj = (char*)sm[0] + off;
            if (*(u8*)(obj + 0x15D) == 0 && *(s32*)(obj + 0x160) == 6) {
                if (!checkSlots(entry, owner, obj, k)) return 0;
            }
        }
        off += 0x4D4;
        ++j;
    }
    return true;
}
}

// TODO: clean up, give variables real names
namespace jj_120DCC {
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" int isExistEffect__14ftDataProviderFUlUl(ftDataProvider*, void*, int);

extern "C" int fn_27_120DCC(char* self) {
    char* e;
    u8 count = *(u8*)(self + 0x158);
    u8 i = 0;
    for (; i < count; i++) {
        e = self + i * 0x54;
        if (*(u32*)(e + 0xC) & 0x1000) {
            u32 idx = *(u32*)(e + 0x8);
            void* slot = *(void**)((char*)g_ftSlotManager + 0x154 + idx * 4);
            return isExistEffect__14ftDataProviderFUlUl(g_ftDataProvider, slot, 0);
        }
    }
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_12131C {
extern "C" int fn_27_12131C(char* self, int type, unsigned int sub, int sub2, unsigned int mask, int pref, int start) {
    char* base;
    int offset;
    char* e;
    int i;
    int count;
    int inRange;

    if (pref != -1) {
        inRange = 0;
        if (type >= 0x2E && type <= 0x31) inRange = 1;
        if (inRange == 0) {
            char* p = *(char**)self + pref * 0x4D4;
            if ((unsigned char)p[0x159] == 0 && type == *(int*)(p + 0x160) && sub == (unsigned char)p[0x15B]) {
                if (mask == 0 || mask == (mask & *(unsigned int*)(p + sub2 * 0x54 + 0xC))) return pref;
            }
        }
    }

    count = *(int*)(self + 4);
    i = start;
    for (int j = 0; j < count; j++) {
        offset = i * 0x4D4;
        base = *(char**)self;
        e = base + offset;
        if ((unsigned char)e[0x159] == 0 && type == *(int*)(e + 0x160) && sub == (unsigned char)e[0x15B]) {
            if (mask == 0 || mask == (mask & *(unsigned int*)(offset + (base + sub2 * 0x54) + 0xC))) return i;
        }
        i++;
        if (i >= count) i = 0;
    }

    inRange = 0;
    if (type >= 0x2E && type <= 0x31) inRange = 1;
    i = start;
    if (inRange != 0) {
        for (int j = 0; j < count; j++) {
            base = *(char**)self;
            e = base + i * 0x4D4;
            if ((unsigned char)e[0x15D] == 0 && type == *(int*)(e + 0x160) && sub == (unsigned char)e[0x15B]) return i;
            i++;
            if (i >= count) i = 0;
        }
    } else {
        for (int j = 0; j < count; j++) {
            base = *(char**)self;
            e = base + i * 0x4D4;
            if ((unsigned char)e[0x159] == 0 && type == *(int*)(e + 0x160) && sub == (unsigned char)e[0x15B]) return i;
            i++;
            if (i >= count) i = 0;
        }
    }
    return -1;
}
}

// TODO: clean up, give variables real names
namespace jj_1220DC {
extern "C" void fn_27_11FD4C(char*, int, int, unsigned int, unsigned int, int);
extern "C" void fn_27_1220DC(char* self, int index, int arg, unsigned int kind, int id, unsigned int field, unsigned int value) {
    switch (kind) {
    case 15: *(unsigned int*)(self + 0x74) = value; return;
    case 1: *(unsigned int*)(self + id * 4 + 0x78) = value; return;
    case 4: *(unsigned int*)(self + 0x53c) = value; return;
    case 13:
        if (id == 12) {
            if (field == 12) *(unsigned int*)(self + 0x340) = value;
            else if (field == 13) *(unsigned int*)(self + 0x33c) = value;
            else if (field & 0x80) *(unsigned int*)(self + 0x344) = value;
            else *(unsigned int*)(self + (unsigned char)field * 4 + 0x30c) = value;
        } else *(unsigned int*)(self + id * 4 + 0x230) = value;
        return;
    case 14:
        if (id == 12) {
            if (field == 12) *(unsigned int*)(self + 0x458) = value;
            else if (field == 13) *(unsigned int*)(self + 0x454) = value;
            else if (field & 0x80) *(unsigned int*)(self + 0x45c) = value;
            else *(unsigned int*)(self + (unsigned char)field * 4 + 0x424) = value;
        } else *(unsigned int*)(self + id * 4 + 0x348) = value;
        return;
    case 12: *(unsigned int*)(self + id * 4 + 0x154) = value; return;
    case 10: *(unsigned int*)(self + id * 4 + 0x460) = value; return;
    default: fn_27_11FD4C(*(char**)self + index * 0x4d4, kind, id, field, value, arg); return;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_122218 {
extern "C" u32 fn_27_122218(u8* self, s32 a, u32 b) {
    if (a == 0xc) {
        if (b == 0xc) {
            return *(u32*)(self + 0x340);
        }
        if (b == 0xd) {
            return *(u32*)(self + 0x33c);
        }
        if (b & 0x80) {
            return *(u32*)(self + 0x344);
        }
        return *(u32*)(self + ((b & 0xff) << 2) + 0x30c);
    }
    return *(u32*)(self + (a << 2) + 0x230);
}
}

// TODO: clean up, give variables real names
namespace jj_122270 {
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 fn_27_122270(char* self, s32 a, u32 b) {
    if (a == 0xc) {
        if (b == 0xc) {
            return *(s32*)(self + 0x458);
        }
        if (b == 0xd) {
            return *(s32*)(self + 0x454);
        }
        if (b & 0x80) {
            return *(s32*)(self + 0x45c);
        }
        return *(s32*)(self + ((b & 0xff) << 2) + 0x424);
    }
    return *(s32*)(self + (a << 2) + 0x348);
}
}
}

// TODO: clean up, give variables real names
namespace jj_1222C8 {
struct ftSlotManager {
    u32 pad[0x460 / 4];
    void* slots[1];
};

extern "C" void* fn_27_1222C8(ftSlotManager* self, u32 index) {
    return self->slots[index];
}
}


// HYPOTHESIS: the Kirby copy resources of a slot are synchronised with every other loaded slot; the Kirby slot
// takes those of every non-Kirby character, and a non-Kirby slot hands its own to every Kirby slot.
static inline bool isKirbyCopyExcluded(gmCharacterKind kind) {
    bool excluded = false;
    if (kind >= 0x2E && kind <= 0x31) {
        excluded = true;
    }
    return excluded;
}

void ftSlotManager::syncKirbyResource(int slotIndex) {
    if (m_slots[slotIndex].m_characterKind == Character_Kirby) {
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (m_slots[i].unk15D == 0) {
                if (m_slots[i].m_characterKind != Character_Kirby && !isKirbyCopyExcluded(m_slots[i].m_characterKind)) {
                    ftSlot* other = &m_slots[i];
                    fn_27_11EF98(&m_slots[slotIndex], other);
                }
            }
        }
    } else {
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (m_slots[i].unk15D == 0) {
                if (m_slots[i].m_characterKind == Character_Kirby && !isKirbyCopyExcluded(m_slots[slotIndex].m_characterKind)) {
                    ftSlot* other = &m_slots[slotIndex];
                    fn_27_11EF98(&m_slots[i], other);
                }
            }
        }
    }
}

static inline ftSlot* getSlot(ftSlotManager* manager, int i) {
    return &manager->m_slots[i];
}

void ftSlotManager::removeSlot(int slotIndex) {
    ftSlot* slot = getSlot(this, slotIndex);
    gmCharacterKind kind = slot->m_characterKind;
    if (isZako(kind) == true) {
        int count = 0;
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (i != slotIndex && m_slots[i].unk15D == 0 && isZako(m_slots[i].m_characterKind) == true && m_slots[i].unk159 != 0) {
                count++;
            }
        }
        if (count == 0) {
            for (int i = 0; i < (int)m_slotCount; i++) {
                if (m_slots[i].unk15D == 0 && isZako(m_slots[i].m_characterKind) == true) {
                    fn_27_11CDDC(&m_slots[i]);
                }
            }
        }
    } else {
        if (kind != Character_Kirby) {
            for (int i = 0; i < (int)m_slotCount; i++) {
                if (i != slotIndex && m_slots[i].unk15D == 0 && m_slots[i].m_characterKind == Character_Kirby) {
                    fn_27_11F4E0(&m_slots[i], slot);
                }
            }
        }
        fn_27_11CDDC(slot);
    }
}

int fn_27_1219B4(ftSlotManager* manager, gmCharacterKind kind, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = manager->m_flexHeaps.at(i);
        for (u8 j = 0; j < info.m_kindCount; j++) {
            ftKind kinds[4];
            u8 kindCount = ftKindConversion::convertKind(kind, kinds);
            for (u8 k = 0; k < kindCount; k++) {
                if (info.m_kinds[j] == kinds[k]) {
                    info.m_refCount++;
                    return info.m_heapNo;
                }
            }
        }
    }
    HeapType resourceHeaps[4] = { Heaps::Fighter1Resource2, Heaps::Fighter2Resource2, Heaps::Fighter3Resource2, Heaps::Fighter4Resource2 };
    HeapType overlayHeaps[4] = { Heaps::OverlayFighter1, Heaps::OverlayFighter2, Heaps::OverlayFighter3, Heaps::OverlayFighter4 };
    int found = -1;
    for (u32 i = 0; i < 4; i++) {
        int flexHeapCount = manager->m_flexHeaps.size();
        int flexHeapIndex;
        for (flexHeapIndex = 0; flexHeapIndex < flexHeapCount; flexHeapIndex++) {
            if (resourceHeaps[i] == manager->m_flexHeaps.at(flexHeapIndex).unk0) {
                break;
            }
        }
        if (flexHeapIndex == flexHeapCount) {
            found = i;
            break;
        }
    }
    if (heapNo != -1 && heapNo >= found) {
        return -1;
    }
    if (found != -1) {
        ftSlotManager::FlexHeapInfo info;
        info.unk0 = resourceHeaps[found];
        info.unk4 = overlayHeaps[found];
        info.m_refCount = 1;
        info.m_heapNo = found;
        info.m_kindCount = 0;
        if (isZako(kind)) {
            info.m_kinds[0] = Fighter_Zako_Boy;
            info.m_kinds[1] = 0x33;
            info.m_kinds[2] = 0x34;
            info.m_kinds[3] = 0x35;
            info.m_kindCount = 4;
        } else if (kind == Character_PokeLizardon_Solo || kind == Character_PokeZenigame_Solo || kind == Character_PokeFushigisou_Solo) {
            info.m_kinds[0] = Fighter_PokeLizardon;
            info.m_kinds[1] = Fighter_PokeFushigisou;
            info.m_kinds[2] = Fighter_PokeZenigame;
            info.m_kindCount = 3;
        } else {
            ftKind kinds[4];
            u8 count = ftKindConversion::convertKind(kind, kinds);
            info.m_kindCount = count;
            for (u8 i = 0; i < count; i++) {
                info.m_kinds[i] = kinds[i];
            }
        }
        manager->m_flexHeaps.push(info);
        return info.m_heapNo;
    }
    return -1;
}

void ftSlotManager::set2PGamesFlexHeapLayout(int layout) {
    int slots[2];
    int count = 0;
    for (int i = 0; i < 2; i++) {
        if (m_slots[i].unk15D == 0 && m_slots[i].unk170 >= 2) {
            m_slots[i].remove(0xFF, 0xFFFFFFFF, 0);
            fn_27_11F8F0(&m_slots[i], 0xE00, 0);
            releaseFlexHeap(this, m_slots[i].unk170);
            slots[count] = i;
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        int slotIndex = slots[i];
        m_slots[slotIndex].unk170 = fn_27_1219B4(this, m_slots[slotIndex].m_characterKind, -1);
        fn_27_11D534(&m_slots[slotIndex], m_slots[slotIndex].unk15A);
    }
}
