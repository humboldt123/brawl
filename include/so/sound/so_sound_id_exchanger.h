#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;

class soSoundIdExchanger : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soSoundIdExchanger(bool isNull = false) : soNullable(isNull) { }
#endif
    // HYPOTHESIS: inline in the original (the map has no soSoundIdExchanger destructor and the derived ones call none).
    virtual ~soSoundIdExchanger() { }
    virtual SndID getId(SndID sndID, soModuleAccesser* moduleAccesser);
    // HYPOTHESIS: the module accesser parameter is taken from the ftSoundIdExchangerImpl overrides.
    virtual int getStepId(int stepId, soModuleAccesser* moduleAccesser);
    virtual int getLandingId(int landingId, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(soSoundIdExchanger) == 8, "Class is wrong size!");
