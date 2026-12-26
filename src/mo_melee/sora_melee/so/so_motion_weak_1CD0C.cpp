#pragma force_active on
#define SO_MOTION_CHANGE_PARAM_DTOR
#include <so/so_array.h>
#include <mt/mt_vector.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>
#include <new>

inline soMotionChangeParam::soMotionChangeParam(int, float, float, bool, bool, bool, bool) :
    m_kind(-1), m_frame(1.0f), m_rate(0.0f), _12(0), _13(0), _14(0), _15(0) { }

// MATCH-ONLY: the inline constructor above only comes out of line where something calls it.
#pragma dont_inline on
void vela_1CD0C_ctor(void* p) { new (p) soMotionChangeParam(0, 0.0f, 0.0f, 0, 0, false, 0); }
#pragma dont_inline reset

template soArrayVector<soMotionChangeParam, 4>::~soArrayVector();
template bool soArrayVector<soMotionChangeParam, 4>::isFull() const;
template Vec3f& soArrayVectorAbstract<Vec3f>::at(s32);
