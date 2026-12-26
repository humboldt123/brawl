#pragma force_active off
#define WN_PIKMIN_OWNER_INFO_CTOR
#define FT_PIKMIN_OWNER_INFO_DTOR
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#include <so/so_array.h>
#include <so/templates/so_array_value_wnPikminPikminOwnerInfo.h>
#include <new>

typedef soArrayVector<wnPikminPikminOwnerInfo, 36> VelaVec;

// The size argument is ignored: the vector always starts empty (Fighter Pikmin passes a zero argument).
template <>
soArrayVector<wnPikminPikminOwnerInfo, 36>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// MATCH-ONLY: constructing and deleting the vector forces its special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(0); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
