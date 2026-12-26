#pragma once

// Local view of the Zelda Dein article, shared by the Dein status units in this directory: only the parameter pointer at
// +0x207C is named (the article class itself, wn/zelda/wn_zelda_dein.h, is a weapon builder). The Tame and Move statuses
// steer its common normal energy through m_speed (+0x08).

#include <wn/weapon.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <types.h>

// HYPOTHESIS: parameter floats are named by their use in the Tame and Move statuses (offsets verified).
struct wnZeldaDeinParam {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
};

class wnZeldaDein : public Weapon {
    u8 unkA8[0x207C - sizeof(Weapon)];
public:
    wnZeldaDeinParam* m_param;
};
