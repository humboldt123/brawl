#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_soMotionChangeParam.h>
#include <ac/ac_anim_cmd_impl.h>

typedef soArrayContractibleTable<const acCmdArgConv> ArgTable;

template void soArrayVectorAbstract<soMotionChangeParam>::clear();

// MATCH-ONLY: each helper forces its weak members into this unit, in target address order.
#pragma dont_inline on
void so1D1B8_table(ArgTable* p) { delete p; p->ArgTable::shift(); }
bool so1D1B8_empty(ArgTable* p) { return p->soArrayFixed<const acCmdArgConv>::isEmpty(); }
#pragma dont_inline reset
