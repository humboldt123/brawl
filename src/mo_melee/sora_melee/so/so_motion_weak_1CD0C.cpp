#pragma force_active on
#define SO_MOTION_CHANGE_PARAM_DTOR
#include <so/so_array.h>
#include <mt/mt_vector.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>
#include <new>

inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }

// MATCH-ONLY: the array constructor hands the default constructor to __construct_array, which emits it out of line.
void vela_1CD0C_ctor() { new soMotionChangeParam[4]; }

template soArrayVector<soMotionChangeParam, 4>::~soArrayVector();
template bool soArrayVector<soMotionChangeParam, 4>::isFull() const;
template Vec3f& soArrayVectorAbstract<Vec3f>::at(s32);
