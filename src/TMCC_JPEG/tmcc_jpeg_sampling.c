#include <types.h>

// Component counts for the six horizontal and vertical sampling patterns.
// The decoder uses a full address for this small array, consistent with
// a separate definition and an unsized extern declaration.
const u8 TMCC_JPEGDEC_numComponents[6] = {3, 3, 3, 3, 3, 1};
