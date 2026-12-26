// Havok translation unit hkNullCollisionFilter.o (main.dol 0x802CD66C-0x802CD7E8).
// Functions in address order:
//   0x802CD66C    92  __dt
//   0x802CD6C8    64  finishLoadedObjecthkNullCollisionFilter
//   0x802CD708    20  cleanupLoadedObjecthkNullCollisionFilter
//   0x802CD71C    92  getVtablehkNullCollisionFilter
//   0x802CD778     8  isCollisionEnabled
//   0x802CD780     8  isCollisionEnabled
//   0x802CD788     8  isCollisionEnabled
//   0x802CD790     8  isCollisionEnabled
//   0x802CD798    80  __sinit_\hkNullCollisionFilter_cpp

#include <havok/hkNullCollisionFilter.h>
#include <havok/hkRegistry.h>
#include <types.h>

hkNullCollisionFilter::~hkNullCollisionFilter() {}

void hkNullCollisionFilter::finishLoadedObjecthkNullCollisionFilter(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkNullCollisionFilter(flag);
}

void hkNullCollisionFilter::cleanupLoadedObjecthkNullCollisionFilter(void* p) {
    ((hkNullCollisionFilter*)p)->~hkNullCollisionFilter();
}

#pragma auto_inline off
const void* hkNullCollisionFilter::getVtablehkNullCollisionFilter() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    hkVector4 buf[2]; // 16-byte-aligned storage for the placed object; only the vtable pointer is read back
    ::new (buf) hkNullCollisionFilter(flag);
    return *(const void**)buf;
}
#pragma auto_inline reset

// Defined in reverse vtable order (the thunk targets give the order).
hkBool hkNullCollisionFilter::isCollisionEnabled(const hkWorldRayCastInput& a, const hkCollidable& collidableB) const {
    return true;
}

hkBool hkNullCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& aInput, const hkShapeCollection& bContainer,
                                                 u32 bKey) const {
    return true;
}

hkBool hkNullCollisionFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& a, const hkCdBody& b,
                                                 const hkShapeCollection& bContainer, u32 bKey) const {
    return true;
}

hkBool hkNullCollisionFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const {
    return true;
}

hkStaticTypeInfo hkNullCollisionFilterTypeInfo("hkNullCollisionFilter", hkNullCollisionFilter::finishLoadedObjecthkNullCollisionFilter,
                                                    hkNullCollisionFilter::cleanupLoadedObjecthkNullCollisionFilter,
                                                    hkNullCollisionFilter::getVtablehkNullCollisionFilter());
