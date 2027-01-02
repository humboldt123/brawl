#pragma once

#include <types.h>

// One byte of flags for each fighter kind. HYPOTHESIS: the name; the table sits in the read-only data of a unit that is
// not decompiled yet. Bit 0: the hammer cannot be used; bit 1: has a final smash file; bit 2: uses the common final
// smash sound; bit 3: has hold animations for items; bit 4: has a MotionEtc file.
extern const u8 g_ftKindFlags[];
