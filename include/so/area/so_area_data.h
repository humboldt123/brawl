#pragma once

// soAreaData on its own (from so_area_module_impl.h): the stage ground headers need the complete type without the
// area module classes (GR_UNIT_CLASS_FIRST).
#include <StaticAssert.h>
#include <gf/gf_area.h>
#include <mt/mt_vector.h>
#include <so/area/so_area_instance.h>
#include <types.h>

struct soAreaData {
    typedef u16 ShapeMask;
    static const ShapeMask SHAPE_MASK_FOLLOW_NODE = 1 << 0;
    static const ShapeMask SHAPE_MASK_FIXED = 1 << 1;
    static const ShapeMask SHAPE_MASK_LR = 1 << 2;
    static const ShapeMask SHAPE_MASK_RESET_DISABLE = 1 << 3;
    static const ShapeMask SHAPE_MASK_STATUS_DISABLE = 1 << 4;
    static const ShapeMask SHAPE_MASK_STATUS_ENABLE = 1 << 5;
    static const ShapeMask SHAPE_MASK_IGNORE_SCALE = 1 << 6;
    static const ShapeMask SHAPE_MASK_ENABLE_SITUATION_GROUND= 1 << 7;
    static const ShapeMask SHAPE_MASK_ENABLE_SITUATION_AIR = 1 << 8;
    static const ShapeMask SHAPE_MASK_APPLY_OFFSET_ROT = 1 << 9;
    static const ShapeMask SHAPE_MASK_CHILD = 1 << 10;

    enum Category {
        Category_Fighter = 0x0,
        Category_Enemy = 0x1,
        Category_Yakumono = 0x2,
        Category_Item = 0x3,
        Category_Weapon = 0x4,
    };

    // Plain bytes: the enemy area module reads and writes them with lbz / stb (an enum bit field takes a word access).
    u8 m_shapeType; // soAreaInstance::ShapeType
    u8 m_group;     // gfArea::Group

    union ShapeFlag {
        ShapeMask m_mask;
        struct {
            bool m_flag15 : 1;      // 0x8000
            bool m_flag14 : 1;      // 0x4000
            bool m_flag13 : 1;      // 0x2000
            bool m_flag12 : 1;      // 0x1000
            bool m_flag11 : 1;      // 0x800
            bool m_child : 1;      // 0x400
            bool m_applyOffsetRot : 1;      // 0x200
            bool m_enableSituationAir : 1;       // 0x100
            bool m_enableSituationGround : 1;       // 0x80
            bool m_ignoreScale : 1;    // 0x40
            bool m_statusEnable : 1;       // 0x20
            bool m_statusDisable : 1;       // 0x10
            bool m_resetDisable : 1;       // 0x8
            bool m_lr : 1;       // 0x4
            bool m_fixed : 1;  // 0x2
            bool m_followNode : 1;     // 0x1
        };
#ifndef IT_ITEM_OBSERVER_CTORS
        inline ShapeFlag() {}
        inline ShapeFlag(ShapeMask mask) : m_mask(mask) {}
#endif
    } m_shapeFlag;

    int m_0x4;
    int m_0x8;
    int m_nodeIndex;
#ifdef IT_ITEM_OBSERVER_CTORS // MATCH-ONLY: BaseItem does not construct its area datas, so nothing in them has a constructor
    struct {
        float m_x;
        float m_y;
    } m_offsetPos, m_range;
#else
    Vec2f m_offsetPos;
    Vec2f m_range;
#endif

#ifndef IT_ITEM_OBSERVER_CTORS
    inline soAreaData() {}
    inline soAreaData(soAreaInstance::ShapeType shapeType, gfArea::Group group, ShapeMask mask, int unk1, int unk2, int nodeIndex, Vec2f offsetPos, Vec2f range) : m_shapeType(shapeType), m_group(group), m_shapeFlag(mask), m_0x4(unk1), m_0x8(unk2), m_nodeIndex(nodeIndex), m_offsetPos(offsetPos), m_range(range) {}

    void set(soAreaInstance::ShapeType shapeType, gfArea::Group group, ShapeMask mask, int unk1, int unk2, int nodeIndex, Vec2f offsetPos, Vec2f range) {
        m_shapeType = shapeType;
        m_group = group;
        m_shapeFlag.m_mask = mask;
        m_0x4 = unk1;
        m_0x8 = unk2;
        m_nodeIndex = nodeIndex;
        m_offsetPos = offsetPos;
        m_range = range;
    }
#endif
};
static_assert(sizeof(soAreaData) == 0x20, "Class is wrong size!");
