#pragma force_active off
#define SO_MOTION_CHANGE_PARAM_DTOR
#include <so/so_array.h>
#include <so/collision/so_collision.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>
#include <new>

inline soMotionChangeParam::soMotionChangeParam(int, float, float, bool, bool, bool, bool) :
    m_kind(-1), m_frame(1.0f), m_rate(0.0f), _12(0), _13(0), _14(0), _15(0) { }

// MATCH-ONLY: each helper forces its weak members into this unit, in target address order.
#pragma dont_inline on
void vela_a(void* p) { new (p) soMotionChangeParam(0, 0.0f, 0.0f, 0, 0, false, 0); }
void vela_b(soArrayVector<soMotionChangeParam, 4>* p) { delete p; }
bool vela_c(const soArrayVector<clTarget, 6>* p) { return p->isFull(); }
clTarget& vela_d(soArrayVectorAbstract<clTarget>* p) { return p->at(0); }
#pragma dont_inline reset
