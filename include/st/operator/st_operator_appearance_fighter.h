#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator.h>
#include <types.h>

// Paired-single minimum / maximum of the appearance shots.
// BYTES: as psMin / psMax of mt/mt_ps_minmax.h, but the difference and the result share a register (the originals copy
// each result with an fmr).
static inline float psMinInPlace(register float a, register float b) {
    register float result;
    // clang-format off
    asm {
        ps_sub result, a, b
        ps_sel result, result, b, a
    }
    // clang-format on
    return result;
}

static inline float psMaxInPlace(register float a, register float b) {
    register float result;
    // clang-format off
    asm {
        ps_sub result, a, b
        ps_sel result, result, a, b
    }
    // clang-format on
    return result;
}

class stOperatorAppearanceFighter : public stOperator {
public:
    u8 unk48;
    float unk4C;
    Vec3f unk50;
    Vec3f unk5C;
    float unk68;
    float unk6C;
    float unk70; // HYPOTHESIS: the camera distance the stage parameters give (startAppearance copies it to the camera)
    stLoaderPlayer* unk74[7];
    void* unk90;
    u8 unk94;
    u8 unk95;
    char _96[2];
    // The camera work between two shots: the control points of three Bezier curves.
    Vec3f m_progressCurve[4]; // 0x98: only x is used (unk198 to unk19C)
    Vec3f m_targetCurve[4];   // 0xC8: camera targets
    Vec3f m_positionCurve[4]; // 0xF8: camera positions
    Vec3f m_startPos[4]; // 0x128: HYPOTHESIS: the stage start position of each entered fighter (startAppearance)
    Vec3f unk158;        // HYPOTHESIS: camera target of the appearance shot
    Vec3f unk164;        // HYPOTHESIS: camera position of the appearance shot
    Vec3f unk170;        // HYPOTHESIS: the current point of m_progressCurve
    Vec3f unk17C;       // HYPOTHESIS: the middle of the fighters' start positions
    float unk188;       // HYPOTHESIS: the rate of the camera work, 0 to 1
    char _18C[4];
    u32 unk190;         // HYPOTHESIS: 1 while a camera work runs
    float unk194;       // HYPOTHESIS: the length of the camera work in seconds
    float unk198;
    float unk19C;
    float unk1A0; // HYPOTHESIS: the game frames since the camera work started
    u8 unk1A4;
    float unk1A8;
    int unk1AC; // HYPOTHESIS: the index of the fighter the camera shows
    int unk1B0; // HYPOTHESIS: the number of entered fighters
    u8 unk1B4;
    bool unk1B5;
    u8 unk1B6;

    stOperatorAppearanceFighter();
    // HYPOTHESIS: the player index is an int, used to select unk74.
    bool isEntryFighter(int player);
    virtual void processBegin();
    virtual ~stOperatorAppearanceFighter();
    virtual bool isEnd();
    virtual void startAppearance();
    // HYPOTHESIS: the names of the inline members below; setNextPhase and isAppearance are map names.
    void setNextPhase();    // sora_melee 0x242A14
    bool isAppearance();    // sora_melee 0x242BAC
    float getCameraWorkRate();
    int getEntryFighterNum();
    bool isAppearanceTime(int index);
    void entryFighter(int player);
    void setCamera();
};
static_assert(sizeof(stOperatorAppearanceFighter) == 0x1B8, "Class is wrong size!");
