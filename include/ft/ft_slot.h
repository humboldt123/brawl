#pragma once

// Local shadow of BrawlHeaders' ft/ft_slot.h (include/ comes first on the include path): same layout, plus the
// member functions the fighter manager calls. A slot holds the loaded resources (models, motions, sounds) of one
// player's chosen character, one slot per player (0x4D4 bytes each, array in ftSlotManager).

#include <StaticAssert.h>
#include <types.h>
#include <gm/gm_lib.h>
#include <memory.h>
#include <so/so_array.h>
#ifdef FT_SLOT_UNIT
#include <ft/ft_entry.h>
#include <gf/gf_memory_pool.h>
#endif

struct ftSlotResource {
    u32 m_resId; // HYPOTHESIS: loaded resource ID
    u32 m_flags; // HYPOTHESIS: loaded resource flags
};

class ftSlot {
public:
    virtual ~ftSlot();
#ifdef FT_SLOT_UNIT
    // The full layout, for ft_slot.cpp only (every other unit keeps the padding below and so its own code).
    class LoadOrder {
    public:
        u8 m_instanceNo;
        u32 m_flags;
    };

    class LoadOrderKirby {
    public:
        int m_slotNo;
        ftKind m_kind;
        int m_heapNo;
        int m_index;
    };

    int unk4; // HYPOTHESIS: process step
    struct Instance {
        ftKind m_kind;
        u32 m_flags;
        u32 m_resIds[3];
        u32 m_motionResIds[12];
        u32 unk44;
        u32 unk48;
        u32 unk4C;
        u16 unk50;
    } m_instances[4];
    u8 unk158; // HYPOTHESIS: count of loaded fighter resource instances
    u8 unk159;
    u8 unk15A;
    u8 m_costumeId;
    u8 unk15C;
    u8 unk15D;
    u8 unk15E;
    u8 unk15F;
    gmCharacterKind m_characterKind;
    HeapType m_instanceHeapType;
    HeapType m_resourceHeapType;
    HeapType unk16C;
    int unk170;
    int m_slotNo;
    soArrayVector<LoadOrder, 16> m_resources;
    soArrayVector<LoadOrderKirby, 16> m_kirbyOrders;
    struct KirbyResource {
        struct {
            u32 m_resId;
            int unk4;
        } m_res[4];
        ftKind m_kind;
        u32 m_flags;
        int m_state;
        bool m_isCopySetup;
    } m_kirbyResources[8];
    struct {
        int m_heapId;
        int m_slotNo;
        gmCharacterKind m_characterKind;
        gfMemoryPool* m_pool;
        int m_heapNo;
    } m_kirbyHeaps[3];
    int m_pokeTrainerInstanceHeap;
    gfMemoryPool* unk4D0;

    ftSlot();
#else
    char _0x4[0x154];
    u8 unk158; // HYPOTHESIS: count of loaded fighter resource instances
    char _0x159[2];
    u8 m_costumeId;
    u8 m_isUnused; // HYPOTHESIS: the slot is not assigned to any player (ftSlotManager::searchUnUseSlot looks for it)
    char _0x15d[3];
    gmCharacterKind m_characterKind;
    HeapType m_instanceHeapType;
    HeapType m_resourceHeapType;
    char _0x16c[8];
    int m_slotNo;
    soArrayVector<ftSlotResource, 1> m_resources;
    char _0x178Tail[0x354 - sizeof(soArrayVector<ftSlotResource, 1>)];
    HeapType m_pokeTrainerInstanceHeap; // 0x4CC, read by ftManager::getPokeTrainerInstanceHeap
    char _0x4d0[4];
#endif

    bool isReady();
    bool isReadyRemove();
    bool isReadyKirbyCopyResource(int kirbyKind, int unk);
    bool isLoaded(u32 flags) const;
    // Loads a resource group; the fighter manager passes 0x2000 for entry and 0x4000 for result resources.
    void notifyKirbyCopySetup(int unk);
    void notifyKirbyCopyCancel(int unk);
    int getKirbyResourceCount();
    int getKirbyResourceKind(int index);
    void load(int resId, u32 flags, int unk);
    void loadBootResource2ndary(int resId);
    void pushItem(int itemId);
    void remove(int resId, u32 flags, int unk);
    void removeAll();
    void addKirbyResource(ftSlot* other);
};
static_assert(sizeof(ftSlot) == 0x4d4, "Class is wrong size!");
