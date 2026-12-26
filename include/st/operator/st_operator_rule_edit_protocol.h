#pragma once

#include <GX.h>
#include <StaticAssert.h>
#include <st/operator/st_operator_rule.h>
#include <types.h>

class muStageEditUI;
union stEditBlockDesc;
class stLoaderInfoStageEdit;
class stLoaderPlayer;
class stLoaderStage;

class stOperatorRuleEditProtocol : public stOperatorRule {
public:
    stOperatorRuleEditProtocol();
    virtual void processBegin();
    virtual void renderXlu();
    virtual ~stOperatorRuleEditProtocol();
    virtual bool isEnd();
    virtual void startOperator();
    void chengeCameraType(int type);
    bool getPadProxy(int type);
    // HYPOTHESIS: fn_27_250468 builds the stage and sets up the player for a test; fn_27_2506D4 writes the level and its
    // thumbnail for a save, one step per call.
    void fn_27_250468();
    void fn_27_2506D4();

    // HYPOTHESIS: helpers that the original inlines everywhere; the names are guesses.
    void* allocParts(u32 count);
    stEditBlockDesc* allocBlocks(u32 count);
    void createStage();
    void startStage();
    void endTest();

    // HYPOTHESIS: scEdit sets the two loaders and unk1FC. unkD8 and unkDC are the steps of a test and of a save, unkE0 the camera
    // type, unkE4, unkE8 and unkEC the theme, size and music of the level, unkF0 and unkF4 the camera distances. unkF8 holds the
    // parts handed to the editor (muStageEditUI::Unk110), unkFC the blocks built from them, unk100 and unk104 the thumbnail that
    // renderXlu makes when unk108 is set, unk16A and unk1AB UTF-8 copies of the two texts of the level.
    union {
        u32 unkCC;
        stLoaderPlayer* m_loaderPlayer;
    };
    union {
        u32 unkD0;
        stLoaderStage* m_loaderStage;
    };
    muStageEditUI* unkD4;
    u32 unkD8;
    u32 unkDC;
    u32 unkE0;
    u32 unkE4;
    u32 unkE8;
    u32 unkEC;
    float unkF0;
    float unkF4;
    void* unkF8;
    stEditBlockDesc* unkFC;
    void* unk100;
    void* unk104;
    bool unk108;
    GXTexObj unk10C;
    union {
        u8 unk12C[0xD0];
        struct {
            u8 unk12C_0[0x3E];
            char unk16A[0x41];
            char unk1AB[0x41];
            u8 unk1EC[0x10];
        };
    };
    stLoaderInfoStageEdit* unk1FC;
};
static_assert(sizeof(stOperatorRuleEditProtocol) == 0x200, "Class is wrong size!");
