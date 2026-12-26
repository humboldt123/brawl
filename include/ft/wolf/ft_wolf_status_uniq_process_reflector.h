#pragma once

#include <so/status/so_status_module_impl.h>

// The shared Fox reflector process is also used by Wolf, with a character-specific turn.
class ftFoxStatusUniqProcessReflector : public soStatusUniqProcess {
public:
#ifdef FT_FOX_REFLECTOR_INLINE_DTOR
    // BYTES (opt-in, the Fox and Wolf main units): an empty inline destructor in the class, so initStatus (sora_melee) keys the
    // vtable and the unit does not emit it (nor this destructor as a weak copy).
    virtual ~ftFoxStatusUniqProcessReflector() { }
#else
    virtual ~ftFoxStatusUniqProcessReflector();
#endif
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void setTurn(soModuleAccesser* moduleAccesser);
};
