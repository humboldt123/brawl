#define SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
#pragma force_active off
#include <so/so_array.h>
#include <new>
class itFigureArchive;

typedef soArrayList<itFigureArchive*, 64> FigureArchiveList;

template soArrayListUnit<itFigureArchive*, s8>::soArrayListUnit();

// MATCH-ONLY: constructing/deleting the list forces its unit constructor and base-class destructors into this unit.
#pragma dont_inline on
void vela_2C23B4_ctor(void* p) { new (p) FigureArchiveList(); }
void vela_2C23B4_dtor(FigureArchiveList* p) { delete p; }
#pragma dont_inline reset

// The members of the figure archive list, one line per member in the order the original emits them.
template itFigureArchive*& soArrayList<itFigureArchive*, 64>::at(s32);
template itFigureArchive* const& soArrayList<itFigureArchive*, 64>::at(s32) const;
template void soArrayList<itFigureArchive*, 64>::unshift(itFigureArchive* const&);
template void soArrayList<itFigureArchive*, 64>::shift();
template void soArrayList<itFigureArchive*, 64>::pop();
template void soArrayList<itFigureArchive*, 64>::insert(s32, itFigureArchive* const&);
template bool soArrayList<itFigureArchive*, 64>::isFull() const;
template void soArrayList<itFigureArchive*, 64>::set(s32, itFigureArchive* const&, s32);
template bool soArrayList<itFigureArchive*, 64>::isNull() const;
template s32 soArrayList<itFigureArchive*, 64>::shiftFreeArrayIndex(s32);
template bool soArrayFixed<itFigureArchive*>::isEmpty() const;
