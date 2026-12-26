// The shared null event observer lists of the fighters (the module map names this unit ftnull.cpp): what a presenter without
// observers iterates over.
#include <so/so_instance_manager.h>
#include <types.h>

class ftOutsideEventObserver;
class ftEntryEventObserver;

#include <so/so_singleton_concrete.h>

// BYTES: explicit specializations: the compiler still guards their construction, but the instances are not weak and are
// addressed from the unit's own .bss.
template <>
soInstanceManagerFullPropertyNull<ftOutsideEventObserver*> soSingletonConcrete<soInstanceManagerFullPropertyNull<ftOutsideEventObserver*> >::ms_instance;
template <>
soInstanceManagerFullPropertyNull<ftEntryEventObserver*> soSingletonConcrete<soInstanceManagerFullPropertyNull<ftEntryEventObserver*> >::ms_instance;
