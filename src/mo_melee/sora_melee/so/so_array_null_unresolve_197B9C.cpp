#pragma force_active off
#define SO_ARRAY_ELEMENT_CTOR
#define SO_ACCMD_STACKDATA_CTOR
#include <so/so_array.h>
#include <so/templates/so_array_value_soControllerClatter.h>
#include <so/templates/so_array_value_acCmdInterpreterStackData.h>
#include <so/templates/so_array_value_soAreaWind.h>
#include <so/templates/so_array_value_soOtherAnim.h>
#include <so/templates/so_array_value_soShakeTerm.h>
#include <so/templates/so_array_value_soPartialAnim.h>
#include <so/templates/so_array_value_soEffectContinual.h>
#include <so/templates/so_array_value_soPhysicsIKHandle.h>
#include <so/posture/so_posture_module_impl.h>

#include <so/controller/so_controller_impl.h>
#include <ef/ef_screen_handle.h>
#include <so/model/so_model_virtual_node.h>
class wnPikminPikmin;

#include <new>

typedef soArrayListUnit<wnPikminPikmin*, s8> PikUnit;

// MATCH-ONLY: constructing/deleting forces the weak constructors and destructors into this unit.
#pragma dont_inline on
void pikunit_a(void* p) { new (p) PikUnit(); }
void pikunit_del(PikUnit* p) { delete p; }
void null_ct0(void* p) { new (p) soArrayNull<soAreaWind >(); }
void null_ct1(void* p) { new (p) soArrayNull<soOtherAnim >(); }
void null_ct2(void* p) { new (p) soArrayNull<soShakeTerm >(); }
void null_ct3(void* p) { new (p) soArrayNull<soPartialAnim >(); }
void null_ct4(void* p) { new (p) soArrayNull<efScreenHandle >(); }
void null_ct5(void* p) { new (p) soArrayNull<soControllerImpl >(); }
void null_ct6(void* p) { new (p) soArrayNull<soEffectContinual >(); }
void null_ct7(void* p) { new (p) soArrayNull<soPhysicsIKHandle >(); }
void null_ct8(void* p) { new (p) soArrayNull<soModelVirtualNode >(); }
soControllerClatter::soControllerClatter() { }
void null_ct9(void* p) { new (p) soArrayNull<soControllerClatter >(); }
void null_ct10(void* p) { new (p) soArrayNull<soInterpolation<Vec3f> >(); }
#pragma dont_inline reset

// One line per member, in the order the original emits them.
template acCmdInterpreterStackData& soArrayNull<acCmdInterpreterStackData>::at(s32);
template const acCmdInterpreterStackData& soArrayNull<acCmdInterpreterStackData>::at(s32) const;
template s32 soArrayNull<acCmdInterpreterStackData>::size() const;
template void soArrayNull<acCmdInterpreterStackData>::shift();
template void soArrayNull<acCmdInterpreterStackData>::pop();
template void soArrayNull<acCmdInterpreterStackData>::clear();
template void soArrayNull<acCmdInterpreterStackData>::unshift(const acCmdInterpreterStackData&);
template void soArrayNull<acCmdInterpreterStackData>::push(const acCmdInterpreterStackData&);
template void soArrayNull<acCmdInterpreterStackData>::insert(s32, const acCmdInterpreterStackData&);
template void soArrayNull<acCmdInterpreterStackData>::erase(s32);
template s32 soArrayNull<acCmdInterpreterStackData>::capacity() const;
template bool soArrayNull<acCmdInterpreterStackData>::isFull() const;
template void soArrayNull<acCmdInterpreterStackData>::set(s32, const acCmdInterpreterStackData&, s32);
template bool soArrayNull<acCmdInterpreterStackData>::isNull() const;

#pragma dont_inline on
void null_ct11(void* p) { new (p) soArrayNull<acCmdInterpreterStackData>(); }
#pragma dont_inline reset
