#include <so/so_value_accesser.h>
#include <yk/yk_value_accesser.h>

// The original keeps this copy although the static initialization below expands the constructor and nothing calls it.
#pragma force_active on
ykValueAccesser::ykValueAccesser() : soValueAccesser(3) { }
#pragma force_active reset

soParamAccesser* ykValueAccesser::getExtendParamAccesser() {
    return &g_soParamAccesserNull;
}

ykValueAccesser::~ykValueAccesser() { }

// HYPOTHESIS: local name of the yakumono value accesser instance.
ykValueAccesser g_ykValueAccesser;
