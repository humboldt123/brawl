#pragma once

// soSet on its own (from so_array.h): the stage ground headers hold sets by value without the array classes
// (GR_UNIT_CLASS_FIRST).
#include <types.h>

template <class T>
class soSet {
public:
    // HYPOTHESIS: the members are public. The stage hit setups store the elements and the size through the set
    // pointer one member at a time (they reload the pointer between the stores), which a constructor or a copy
    // of a temporary does not produce.
    T* m_elements;
    size_t m_size;

#ifndef IT_ITEM_OBSERVER_CTORS // BaseItem does not construct its camera sets
    soSet() { }
    soSet(T* elements, u32 size) : m_elements(elements), m_size(size) { }
#endif
    // MATCH-ONLY: writes the size before the elements, as emAreaModuleImpl's constructor does (a copy of a soSet
    // temporary writes the elements first).
    void set(T* elements, u32 size) {
        m_size = size;
        m_elements = elements;
    }

    T* elements() {
        return m_elements;
    }

    u32 size() {
        return m_size;
    }
};
