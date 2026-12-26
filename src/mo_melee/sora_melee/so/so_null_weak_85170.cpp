#pragma force_active off
#define YK_STAGE_INLINE
#define YK_CLTARGET_4_FIRST
#include <so/so_array.h>
#include <so/so_array_vector_abstract_null.h>
#include <so/collision/so_collision.h>
#include <mt/mt_vector.h>
#include <new>

class acAnimCmdConv;

typedef soArrayVectorAbstractNull<clTarget> TargetNull;
typedef soArrayContractibleNull<const acAnimCmdConv*> AnimCmdNull;

#pragma dont_inline on
void so85170_use0(TargetNull* p) {
    p->TargetNull::getTopIndex();
    p->TargetNull::getLastIndex();
    p->TargetNull::getArrayValueConst(0);
    p->TargetNull::isFull();
    p->TargetNull::capacity();
    p->TargetNull::size();
    p->TargetNull::atFastAbstractSub(0);
    p->TargetNull::onFull();
    p->TargetNull::offFull();
    p->TargetNull::setTopIndex(0);
    p->TargetNull::setLastIndex(0);
    p->TargetNull::setSize(0);
}
void so85170_use1(AnimCmdNull* p) {
    p->AnimCmdNull::at(0);
    ((const AnimCmdNull*)p)->AnimCmdNull::at(0);
    p->AnimCmdNull::size();
    p->AnimCmdNull::shift();
    p->AnimCmdNull::pop();
    p->AnimCmdNull::clear();
    p->AnimCmdNull::isNull();
}
void so85170_use2(soArrayNull<Vec3f>* p) {
    p->soArrayNull<Vec3f>::at(0);
    ((const soArrayNull<Vec3f>*)p)->soArrayNull<Vec3f>::at(0);
}
#pragma dont_inline reset
