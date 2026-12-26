#pragma force_active on
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define SO_TRANSITION_TERM_DEFAULT_CTOR
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
#include <so/templates/so_array_value_soTransitionTerm.h>
#include <new>

typedef soInstanceUnitFullProperty<soTransitionTerm> TermUnit;

template soInstanceUnitFullProperty<soTransitionTerm>::soInstanceUnitFullProperty();

// The size argument is ignored: the vector always starts empty and its units are default constructed in place.
template <>
soArrayVector<TermUnit, 4>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// MATCH-ONLY: the inline constructor above only comes out of line where something calls it.
#pragma dont_inline on
void vela_D2A0C_ctor(void* p) { new (p) soArrayVector<TermUnit, 4>(0); }
#pragma dont_inline reset

template soArrayVector<TermUnit, 4>::~soArrayVector();
