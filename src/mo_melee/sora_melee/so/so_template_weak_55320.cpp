// The soEventUnit instance manager's out-of-line id search and unit cast, in the weak-template block that
// so_template_weak_510C4.cpp starts.
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_510C4
#include <so/so_instance_manager.h>
#include <so/templates/so_instance_manager_simple_impl.h>
class soEventUnit;
typedef soInstanceUnit<soEventUnit*> EvU;

template s32 soArrayBinarySearch<EvU, soInstanceUnitIdCompare<EvU> >(const EvU&, const soArray<EvU>*, soInstanceUnitIdCompare<EvU>, s32, s32);
template EvU soInstanceManagerSimple<soEventUnit*, EvU>::castUnitType<soEventUnit* const>::cast(soEventUnit* const&, s32);
