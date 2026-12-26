#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

void srReportLessRelease(const char* format, ...);
void srReportLessMastar(const char* format, ...);

class sqAdventure : public gfSequence {
public:
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    // HYPOTHESIS: where the map scene comes from (handed to it as its memory layout).
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    // HYPOTHESIS: heap blocks owned by the scene, freed in exit.
    // unk24: what the character selection of the adventure stored.
    struct muAdvSelchrCResult* unk24;
    // unk28: what the name scene and the map scene store.
    struct scAdvNameData* unk28;

    static sqAdventure* create();
    // HYPOTHESIS: signed map index and step identifier inferred from register use.
    static s32 getStartStepId(s32 index);
    sqAdventure(const char* name) : gfSequence(name), unk8(0), unk10(0), unk14(0), unk24(0), unk28(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    // HYPOTHESIS: a static helper, the scene object is not used.
    static void calculateClearPercent();
    void setAdventureConditionSpecial();
    void setAdventureMeleeCondition();
    void setSelChar();
    void restartStcok();
    void setTeamMember(int step);
    void setFigureTeamMember();
    void setHideTeamMember();
    void setAdventureConditionSpecial();
    void setAdventureCondition();
    void restartStcok();
    void resultInit(class scAdvResult* scene);
    void releaseHideElement();
};
static_assert(sizeof(sqAdventure) == 0x2C, "Class is wrong size!");
