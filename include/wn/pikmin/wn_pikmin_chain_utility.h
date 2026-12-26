#pragma once

#include <so/so_module_accesser.h>

// HYPOTHESIS: the chain grows by this length for each Pikmin in it (the shoot and reach statuses read this one float).
extern const float g_wnPikminChainLengthPerPikmin;

// Shared helper of the chain article and its statuses.
class wnPikminChainUtility {
public:
    // Keeps the number of visible Pikmin of the chain in step with its current reach and tells the parent link.
    static void updatePikminVisibility(soModuleAccesser* moduleAccesser);
};
