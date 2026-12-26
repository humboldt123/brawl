#pragma once

#include <so/status/so_status_uniq_process.h>

class soStatusUniqProcessNull : public soStatusUniqProcess {
public:
#ifndef SO_NULL_UNIT // BYTES: implicit in the original (its copy comes out with the implicit destructors)
    virtual ~soStatusUniqProcessNull() { }
#endif
};
static_assert(sizeof(soStatusUniqProcessNull) == 4, "Class is the wrong size!");
