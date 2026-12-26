// Havok translation unit hkContactUpdater.o (main.dol 0x802D766C-0x802D7708).
// Functions in address order.
//   0x802D766C     8  getContactPointProperties
//   0x802D7674   144  __dt (hkInplaceArray<hkContactPointId, 256>)
//   0x802D7704     4  getAllContactPointIds

#include <havok/hkDynamicsContactMgr.h>

hkContactPointProperties* hkDynamicsContactMgr::getContactPointProperties(hkContactPointId id) {
    return 0;
}

// The weak deleting destructor of hkInplaceArray<hkContactPointId, 256> (0x802D7674) is all that is left of the
// stripped contact updater. HYPOTHESIS: the array type (u16 elements, 256 inline slots, from the 0x20c size).
// TODO: clean up (stand-in for the stripped caller).
#pragma push
#pragma dont_inline on
void hkContactUpdater_deleteIdArray(hkInplaceArray<hkContactPointId, 256>* ids) {
    delete ids;
}
#pragma pop

void hkDynamicsContactMgr::getAllContactPointIds(hkArray<hkContactPointId>& contactPointIds) const {}
