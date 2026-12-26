// Havok translation unit at main.dol 0x8032BD74-0x8032BDE4: only the out-of-line copy of hkMatrix3::setIdentity (map
// name) is left of it. HYPOTHESIS: a unit of its own: it is compiled with exceptions (it has an extab entry), unlike
// hkConstrainedSystemFilter.cpp behind it; the unit's name is not known.
// fn_8032BD74: body from https://github.com/jj-link/brawl src/havok/fn_8032BD74.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8032BD74 {
// TODO: cleanup (shape from jj-link/brawl fn_8032BD74)
extern "C" void fn_8032BD74(float *p)
{
    float arr[4] __attribute__((aligned(16)));
    float zero = 0.0f;
    float one = 1.0f;
    p[0] = zero;
    p[5] = zero;
    p[10] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    p[4] = zero;
    p[6] = zero;
    p[7] = zero;
    p[8] = zero;
    p[9] = zero;
    p[11] = zero;
    arr[3] = zero;
    arr[2] = zero;
    arr[1] = zero;
    arr[0] = zero;
    p[0] = one;
    p[5] = one;
    p[10] = one;
}
} // namespace jj_fn_8032BD74
