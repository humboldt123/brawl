#pragma once

#include <so/link/so_link_event_presenter.h>
#include <types.h>

// The event a spat-out star sends to its owner when it bounces back or ends (kind 0x1a; the link map names the constructor).
struct soLinkEventStarShot : soLinkEventArgs {
    soLinkEventStarShot(int eventKind) : soLinkEventArgs(eventKind), m_lr(0.0f), unk10(false) { }
    float m_lr;
    u8 unkC[4];
    bool unk10;
};
