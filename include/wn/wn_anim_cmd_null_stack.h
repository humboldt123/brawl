#pragma once
// Animation command threads without an interpreter stack of their own (the rock stone and Poke Ball articles).

#include <ft/builder/ft_builder_animcmd.h>

// BYTES: native stores the stackless thread's reset-mode byte after the address pack and before the null stack's guarded
// getInstance, then passes its address as the last interpreter argument. MWCC evaluates statement-bearing inline arguments
// left to right, so the store has to ride on argument 2; the slot itself is a defaulted temporary of the builder's
// constructor (a by-value slot leaves a copy, a defaulted `*ftAddressOf` reference stores at the inline entry, and a
// member or base holding the byte changes the destructor chain).
struct ftResetSlot {
    mutable u8 value;
    ftResetSlot() { }
};
// A template (not a full specialization) so the null stack's guarded singleton is laid out where the article's constructor
// first uses it, as in the original.
template <class S>
inline soArrayVector<acCmdInterpreterStackData, 8>* ftNullStackWithReset(const ftResetSlot& slot, u8 value) {
    slot.value = value;
    return (soArrayVector<acCmdInterpreterStackData, 8>*)soSingletonHolder<soArrayNull<S> >::getInstance();
}
