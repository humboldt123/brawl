#pragma force_active on
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_BUILDER
#include <so/so_array.h>
#include <so/transition/so_transition_module_impl.h>
#include <new>

// The size argument is ignored: the vector always starts empty and its groups are default constructed in place.
template <>
soArrayVector<soTransitionTermGroup, 1>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// MATCH-ONLY: the inline constructor above only comes out of line where something calls it.
#pragma dont_inline on
void vela_CD8C8_ctor(void* p) { new (p) soArrayVector<soTransitionTermGroup, 1>(0); }
#pragma dont_inline reset

template soArrayVector<soTransitionTermGroup, 1>::~soArrayVector();
template s32 soArrayVector<soTransitionTermGroup, 1>::getTopIndex() const;
template void soArrayVector<soTransitionTermGroup, 1>::setTopIndex(s32);
template s32 soArrayVector<soTransitionTermGroup, 1>::getLastIndex() const;
template void soArrayVector<soTransitionTermGroup, 1>::setLastIndex(s32);
template soTransitionTermGroup& soArrayVector<soTransitionTermGroup, 1>::getArrayValueConst(s32);
template void soArrayVector<soTransitionTermGroup, 1>::onFull();
template void soArrayVector<soTransitionTermGroup, 1>::offFull();
template bool soArrayVector<soTransitionTermGroup, 1>::isFull() const;
template s32 soArrayVector<soTransitionTermGroup, 1>::capacity() const;
template s32 soArrayVector<soTransitionTermGroup, 1>::size() const;
template void soArrayVector<soTransitionTermGroup, 1>::setSize(s32);
template bool soArrayFixed<soTransitionTermGroup>::isEmpty() const;
