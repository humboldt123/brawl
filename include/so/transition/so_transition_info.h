#pragma once

#include <StaticAssert.h>
#include <types.h>

class soTransitionInfo {
public:
    int m_groupId;
    int m_unitId;
    u32 _unk08;
#ifdef FT_MODULE_BUILDER
    // MATCH-ONLY: the native out-of-line constructor (ft_builder_noinline.h) keeps a zeroed temporary on the stack before the
    // field stores.
    soTransitionInfo(bool nativeInit) {
        volatile u32 initialReturnWord = 0;
        m_groupId = -1;
        m_unitId = -1;
        _unk08 = 0;
    }
    soTransitionInfo() {
#if (defined(FT_MARTH_RUNTIME_HELPERS) || defined(WN_TRANSITION_CTOR_INLINE)) && !defined(WN_TRANSITION_INFO_BARE) && !defined(WN_MARIO_FIREBALL_UNIT)
        // MATCH-ONLY: retain the native zeroed temporary before the field stores (Marth, and the articles that expand the
        // transition module constructor in their own constructor). WN_TRANSITION_INFO_BARE is the articles whose
        // expanded constructor stores the three fields and nothing else.
        volatile u32 initialReturnWord = 0;
#endif
        m_groupId = -1;
        m_unitId = -1;
        _unk08 = 0;
    }
#if defined(SO_BUILDER_HELPERS_WEAK) || defined(FT_BUILDER_HELPERS_WEAK)
    ~soTransitionInfo() __attribute__((never_inline)) { } // BYTES: a weak copy of the Enemy unit
#elif defined(WN_MARIO_FIREBALL_UNIT)
    ~soTransitionInfo() { }
#else
    ~soTransitionInfo(); // BYTES: out of line in the fighter RELs (ft_builder_noinline.h)
#endif
#elif defined(IT_ITEM_OBSERVER_CTORS)
    soTransitionInfo() : m_groupId(-1), m_unitId(-1), _unk08(0) { }
#endif
};
static_assert(sizeof(soTransitionInfo) == 0xC, "Class is wrong size!");
