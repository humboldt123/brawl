#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_510C4
#include <so/so_instance_manager.h>
#include <so/templates/so_instance_manager_simple_impl.h>
class soEventUnit;
typedef soInstanceUnit<soEventUnit*> EvU;
typedef soInstanceManagerSimple<soEventUnit*, EvU> EvSimple;
typedef soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> > EvFixed;
// One line per member, in the order the original emits them.
template s32 soInstanceManagerSimple<soEventUnit*, EvU>::add(soEventUnit*&, s32);
template void soInstanceManagerSimple<soEventUnit*, EvU>::erase(s32);
template void soInstanceManagerSimple<soEventUnit*, EvU>::clear();
template soEventUnit*& soInstanceManagerSimple<soEventUnit*, EvU>::at(s32);
template soEventUnit*& soInstanceManagerSimple<soEventUnit*, EvU>::atIndex(s32);
template void soInstanceManagerSimple<soEventUnit*, EvU>::set(soEventUnit* const&, s32);
template u32 soInstanceManagerSimple<soEventUnit*, EvU>::size() const;
template bool soInstanceManagerSimple<soEventUnit*, EvU>::isContain(s32) const;
template s32 soInstanceManagerSimple<soEventUnit*, EvU>::getId(s32);
template s32 soInstanceManagerSimple<soEventUnit*, EvU>::searchInsertIndexSub(s32, s32, s32);
template soEventUnit*& soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::at(s32);
template soEventUnit*& soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::atIndex(s32);
template u32 soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::size() const;
template bool soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::isContain(s32) const;
template s32 soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::searchIndexSub(s32, s32, s32) const;
template s32 soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >::getId(s32);
