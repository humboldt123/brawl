#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>

template s32 soArrayVector<soMotionChangeParam, 4>::getTopIndex() const;
template void soArrayVector<soMotionChangeParam, 4>::setTopIndex(s32);
template s32 soArrayVector<soMotionChangeParam, 4>::getLastIndex() const;
template void soArrayVector<soMotionChangeParam, 4>::setLastIndex(s32);
