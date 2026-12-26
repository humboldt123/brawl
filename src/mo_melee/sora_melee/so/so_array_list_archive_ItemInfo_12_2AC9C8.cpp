#define SO_ARRAY_LIST_EXTERNAL_shiftFreeArrayIndex
#define SO_ARRAY_LIST_EXTERNAL_isFull
#pragma force_active off
#include <so/so_array.h>
// TODO: clean up - a minimal stand-in of itManager (the full header drags in the whole item manager); only the nested ItemInfo is needed.
class itManager {
public:
    struct ItemInfo {
        u16 m_variation;
        u32 m_kind : 16;
    };
};


#pragma force_active on
template void soArrayList<itManager::ItemInfo, 12>::push(const itManager::ItemInfo&);
template void soArrayList<itManager::ItemInfo, 12>::erase(s32);
template s32 soArrayList<itManager::ItemInfo, 12>::size() const;
template void soArrayList<itManager::ItemInfo, 12>::clear();
template s32 soArrayList<itManager::ItemInfo, 12>::capacity() const;
template s32 soArrayList<itManager::ItemInfo, 12>::getArrayIndex(s32) const;
template s32 soArrayList<itManager::ItemInfo, 12>::insertSub(s32,s32);
template void soArrayList<itManager::ItemInfo, 12>::eraseSub(s32);
