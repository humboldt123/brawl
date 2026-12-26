#pragma once

#include <StaticAssert.h>
#include <gf/gf_camera_controller.h>
#include <types.h>

struct gfPadStatus;

class cmFigDisp1Controller : public gfCameraController {
public:
    struct Control {
        u8 buttonMask;
        // BYTES: update copies these float representations with lwz/stw.
        union {
            f32 x;
            u32 xWord;
        };
        union {
            f32 y;
            u32 yWord;
        };
    };
    struct StickResult {
        f32 x;
        f32 y;
    };

private:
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
    float unk30;
    float unk34;
    float unk38;
    u32 unk3C;
public:
    cmFigDisp1Controller();
    // HYPOTHESIS: 0 while the camera stands still (tyFigDisp1Task picks the sound of the move by it).
    u32 getMoveKind() const { return unk3C; }
    // HYPOTHESIS: the parameter is the displayed object's width (the constructor passes 26.0f).
    void setCamParamByObjWidth(float width);
    static void getControl(Control* output, cmFigDisp1Controller* self);
    StickResult getCameraRotControl(const gfPadStatus& status);
    virtual void update(float);
    virtual ~cmFigDisp1Controller();
};
static_assert(sizeof(cmFigDisp1Controller) == 0x40, "Class is wrong size!");
