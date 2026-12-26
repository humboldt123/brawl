#pragma once

// Local BrawlHeaders shadow: names the halfwords at 4-14 that grCollisionLineWork reads (same layout and size).

#include <StaticAssert.h>
#include <types.h>

struct grCollisionLine {
    enum MaterialType {
        Material_None = 0x0,
        Material_Rock = 0x1,
        Material_Grass = 0x2,
        Material_Soil = 0x3,
        Material_Wood = 0x4,
        Material_Iron = 0x5,
        Material_NibuIron = 0x6,
        Material_DullIron = 0x6,
        Material_Carpet = 0x7,
        Material_NumeNume = 0x8,
        Material_Slimy = 0x8,
        Material_Creature = 0x9,
        Material_Asase = 0xA,
        Material_Water = 0xA,
        Material_Soft = 0xB,
        Material_TuruTuru = 0xC,
        Material_Slippery = 0xC,
        Material_Snow = 0xD,
        Material_Ice = 0xE,
        Material_GameWatch = 0xF,
        Material_Oil = 0x10,
        Material_Danbouru = 0x11,
        Material_Cardboard = 0x11,
        Material_Damage1 = 0x12,
        Material_Damage2 = 0x13,
        Material_Damage3 = 0x14,
        Material_Plankton = 0x15,
        Material_Cloud = 0x16,
        Material_Akuukan = 0x17,
        Material_Subspace = 0x17,
        Material_Brick = 0x18,
        Material_NoAttr = 0x19,
        Material_Famicom = 0x1A,
        Material_Mario = 0x1A,
        Material_Fence = 0x1B,
        Material_WireNetting = 0x1B,
        Material_Sand = 0x1C,
        Material_HomeRun = 0x1D,
        Material_Asase_Earth = 0x1E,
        Material_Water_Earth = 0x1E,
    };

    typedef u32 CategoryMask;
    static const CategoryMask CATEGORY_MASK_NONE = 0;
    static const CategoryMask CATEGORY_MASK_FIGHTER = 1 << 0;
    static const CategoryMask CATEGORY_MASK_ENEMY = CATEGORY_MASK_FIGHTER;
    static const CategoryMask CATEGORY_MASK_DEFAULT = CATEGORY_MASK_FIGHTER;
    static const CategoryMask CATEGORY_MASK_ITEM = 1 << 1;  // Note: Item instances set a mask of CATEGORY_MASK_FIGHTER | CATEGORY_MASK_ITEM (see BaseItem::reset)
    static const CategoryMask CATEGORY_MASK_OTHER = 1 << 2;
    static const CategoryMask CATEGORY_MASK_POKETRAINER = CATEGORY_MASK_OTHER; // Note: PokeTrainer only on some stages (see ftPokeTrainerWanderingModule::start)
    static const CategoryMask CATEGORY_MASK_ALL = CATEGORY_MASK_FIGHTER | CATEGORY_MASK_ITEM | CATEGORY_MASK_OTHER;

    // 0
    short m_point0Index;
    // 2
    short m_point1Index;
    // 4
    short m_unk4;
    // 6
    short m_unk6; // HYPOTHESIS: index of the line linked on the right (read by grCollision::getRightLine)
    // 8
    u8 m_unk8; // HYPOTHESIS: grCollisionManager index of the collision holding the left virtual link
    // 9
    u8 m_unk9; // HYPOTHESIS: grCollisionManager index of the collision holding the right virtual link
    // 10
    short m_unkA; // HYPOTHESIS: line id of the virtual link on the left, -1 when unlinked
    // 12
    union
    {
        struct
        {
            // 12
            short m_unkC; // HYPOTHESIS: line id of the virtual link on the right, -1 when unlinked
            // 14
            u16 m_unkE;
        };
        struct
        {
            short : 16;
            u16 : 12;
            u16 m_unkE_0 : 4; // HYPOTHESIS: attribute bits that getPrevSameAttr / getNextSameAttr compare
        };
        struct
        {
            // 12
            short : 16;

            // 14
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool m_isEdit : 1;
            bool m_isCrush : 1;
            bool m_isDive : 1; // for Bucculus
            bool m_isTargetOther : 1;
            bool m_isTargetItem : 1;
            bool m_isTargetFighter : 1;
            bool m_isRight : 1;
            bool m_isLeft: 1;
            bool m_isUpper : 1;
            bool m_isUnder : 1;
        };
        struct
        {
            // 12
            short : 16;

            // 14
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1; // for Bucculus
            u16 m_targetCategory : 3; // CategoryMask bits (u16 so that the access is a halfword load)
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
        };
    };

    // 16
#ifdef GR_COLL_LINE_MATERIAL_BYTE
    union {
        struct {
#endif
    bool m_noAttach : 1;
    bool m_isHangL : 1;
    bool m_isHangR : 1;
    bool : 1;
    bool m_isCloud : 1;
    bool m_isRotating : 1;
    bool : 1;
    bool m_isThroughable : 1;

    // 17
#ifdef GR_COLL_LINE_MATERIAL_BYTE
    // Opt-in: the units that read the material as a plain unsigned byte (lbz).
    u8 m_materialType;
#else
    MaterialType m_materialType : 8;
#endif

    // 18
    char _pad[2];
#ifdef GR_COLL_LINE_MATERIAL_BYTE
        };
        // 16
        u16 m_unk10; // HYPOTHESIS: the flags above and the material as one halfword; the collision tests mask it with m_exclusiveLineAttr
    };
#endif
};
static_assert(sizeof(grCollisionLine) == 20, "Class is wrong size!");