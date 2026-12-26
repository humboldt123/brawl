#pragma once

// Local shadow of BrawlHeaders' ft/ft_entry_manager.h: same layout, members made accessible to the fighter manager,
// plus the member functions it calls. An entry is one fighter participant (up to 9); the manager owns them.

#include <StaticAssert.h>
#include <types.h>
#include <ft/ft_entry.h>
#include <so/so_array.h>

class ftEntryManager;
extern ftEntryManager* g_ftEntryManager;
class ftEntryManager {
public:
    ftEntry* m_entries;
    u32 m_entryCount;
    soArrayVector<ftEntry*, 9> m_entryArrayVector;
    char _0x38[4];
    bool m_isProcessHeartSwap; // 0x3C
    char _0x3d[3];
    s32 m_heartSwapTimer; // 0x40 HYPOTHESIS: frames until the swap ends
    s32 m_heartSwapEntryId1; // 0x44 HYPOTHESIS
    s32 m_heartSwapEntryId2; // 0x48 HYPOTHESIS

    ftEntryManager(int entryCapacity);
    virtual ~ftEntryManager();

    ftEntry* getEntity(u32 entryId);
    bool isValid(int entryId);
    void startSwap(Vec3f* pos, float radius, int frame);
    void endSwap(bool unk);
#ifdef FT_ENTRY_UNIT
    void setSwap(bool isStart, int entryId1, int entryId2, bool unk, int frame);
    int getEntryCount() { return m_entryArrayVector.size(); }
    ftEntry* getEntry(int index) { return m_entryArrayVector.at(index); }
    void eraseEntry(int entryId) {
        int count = getEntryCount();
        for (int i = 0; i < count; i++) {
            if (entryId == getEntry(i)->m_entryId) {
                m_entryArrayVector.erase(i);
                return;
            }
        }
    }
#endif
    void process();
    void processHit();
    int pushEntity(int unk);
    int enumEntryId(int entryId);
    int enumIncludeEntryId(int entryId);
    int getEntryIdFromPlayerNo(int playerNo);
    int getEntryIdFromAreaId(int areaId, int* instanceIndex);
    int getEntryIdFromTaskId(int taskId, int* outInstanceIndex);

    inline static ftEntryManager* getInstance() { return g_ftEntryManager; }
};
static_assert(sizeof(ftEntryManager) == 0x50, "Class is wrong size!");
