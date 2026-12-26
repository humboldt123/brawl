#pragma once

// Local shadow of BrawlHeaders' ft/ft_slot_manager.h: same layout, plus the member functions the fighter manager calls.

#include <StaticAssert.h>
#include <types.h>
#include <ft/ft_slot.h>

class ftSlotManager;
extern ftSlotManager* g_ftSlotManager;
class ftSlotManager {
public:
    ftSlot* m_slots;
    u32 m_slotCount;
#ifdef FT_SLOT_UNIT
    // The full layout, for ft_slot.cpp only.
    class FlexHeapInfo {
    public:
        HeapType unk0;
        HeapType unk4;
        int m_refCount;
        int m_heapNo;
        u8 m_kindCount;
        u8 m_kinds[7];
    };

    // HYPOTHESIS: the resource ids of one file kind, by fighter, then those of the Pokemon Trainer's own parts.
    struct ResIds {
        u32 m_resIds[0x37];
        u32 unkDC[12];
        u32 unk10C;
        u32 unk110;
        u32 unk114;
    };

    soArrayVector<FlexHeapInfo, 4> m_flexHeaps;
    u32 unk74;
    u32 m_resId[0x37];
    u32 m_finalResId[0x37];
    ResIds unk230;
    ResIds unk348;
    u32 unk460[0x37];
    u32 unk53C;
#else
    char _0x8[0x70];
    u32 m_resId[0x37];
    u32 m_finalResId[0x37];
    char _0x230[0x310];
#endif

    ftSlotManager(int slotCapacity);
    ~ftSlotManager();
    void process();
    int addSlot(int characterKind, int colorFileNo, int resId, u32 playerId);
    void syncKirbyResource(int slotIndex);
    void removeSlot(int slotIndex);
    void set2PGamesFlexHeapLayout();

    inline static ftSlotManager* getInstance() { return g_ftSlotManager; }
};
static_assert(sizeof(ftSlotManager) == 0x540, "Class is wrong size!");
