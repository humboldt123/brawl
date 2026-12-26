#pragma once

#include <gf/gf_scene.h>
#include <types.h>

// What the sequences set in the scene of the stage selection before they start it.
class scSelStage : public gfScene {
public:
    u8 unk8[0x354];
    int m_playerNo;         // 0x35C HYPOTHESIS: the player that picks the stage (-1: nobody)
    int m_padNo;            // 0x360 the pad that uses the screen (0xF0: the pad of the system menu)
    u8 unk364[0x4C];
    u64 unk3B0;
    u8 unk3B8[0x80];
    u64 unk438;
    u8 unk440;
    int m_mode;             // 0x444 0: the screen is entered anew
    u8 unk448;

    void setSelector(int playerNo, int padNo) {
        m_playerNo = playerNo;
        m_padNo = padNo;
    }
};
