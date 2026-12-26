#pragma once

#include <types.h>

// HYPOTHESIS: two words of a handle (an id and a value) that the scene keeps three of; only sc_melee.cpp and
// sc_memory_change.cpp see the constructor.
struct scMeleeHandle {
#ifdef SC_MELEE_FULL
    int m_id;
    int m_val;
    // The id comes by reference: every id that is given as a literal is a data word of the module.
    scMeleeHandle(const int& id = 0, int val = 0) : m_id(id), m_val(val) { }
#else
    u32 m_id;
    int m_val;
#endif
};
