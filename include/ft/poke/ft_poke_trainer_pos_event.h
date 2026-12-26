#pragma once

#include <mt/mt_vector.h>
#include <so/link/so_link_event_presenter.h>

// The link event between the trainer, its Pokemon and its Poke Balls that carries a position (0x455..0x459, 0x839).
// The receiver writes the answer into the event. HYPOTHESIS: the name.
struct ftPokeTrainerPosEvent : soLinkEventArgs {
    Vec3f m_pos;
    ftPokeTrainerPosEvent(int kind) : soLinkEventArgs(kind) { }
    ftPokeTrainerPosEvent(int kind, const Vec3f& pos) : soLinkEventArgs(kind), m_pos(pos) { }
};
