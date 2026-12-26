#define SO_STATUS_DATA_FIELDS
#define SO_ARRAY_LIST_CTOR_FLAG_DEFINE
#pragma force_active off
#include <types.h>
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_common_data_accesser.h>
#include <new>

class soKineticEnergy;

typedef soArrayContractibleTable<const acCmdArgConv> ArgTbl;
typedef soArrayContractibleTable<const soMotionData> MotTbl;
typedef soArrayContractibleTable<const soStatusData> StaTbl;
typedef soArrayContractibleTable<const acAnimCmdConv*> AnmTbl;
typedef soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 10> KinList;

template <>
inline AnmTbl& AnmTbl::operator=(const AnmTbl& other) {
    if (this == &other)
        return *this;
    soConnectable<AnmTbl>::operator=(other);
    const acAnimCmdConv** elms = other.m_elements;
    m_elements = elms;
    m_size = other.m_size;
    if (elms == nullptr)
        m_size = 0;
    return *this;
}

// MATCH-ONLY: force the weak instantiations in address order.
#pragma dont_inline on
void ct_a(void* p, const ArgTbl& o) { new (p) ArgTbl(o); }
void ct_b(void* p, const soMotionData* d, s32 n) { new (p) MotTbl(d, n); }
void ct_c(void* p) { new (p) StaTbl(); }
void ct_d(void* p, const soStatusData* d, s32 n) { new (p) StaTbl(d, n); }
bool dt_d(StaTbl* p) { delete p; p->StaTbl::at(0); ((const StaTbl*)p)->StaTbl::at(0); p->StaTbl::shift(); p->StaTbl::pop(); p->StaTbl::clear(); p->StaTbl::isNull(); p->StaTbl::atSub(0); return p->soArrayFixed<const soStatusData>::isEmpty(); }
void ct_e0(void* p) { new (p) AnmTbl(); }
void ct_e(void* p, const acAnimCmdConv** d, s32 n) { new (p) AnmTbl(d, n); }
void dt_e(AnmTbl* p) { delete p; }
void anm_as(AnmTbl* a, const AnmTbl& b) { *a = b; }
void anm_m(AnmTbl* p) { p->at(0); ((const AnmTbl*)p)->at(0); p->shift(); p->pop(); p->clear(); p->size(); p->isNull(); p->atSub(0); }
void ct_f(void* p) { new (p) KinList(0); }
void dt_f(KinList* p) { delete p; }
#pragma dont_inline reset
