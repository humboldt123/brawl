#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>

template soMotionChangeParam& soArrayVectorAbstract<soMotionChangeParam>::at(s32);
template void soArrayVectorAbstract<soMotionChangeParam>::shift();
