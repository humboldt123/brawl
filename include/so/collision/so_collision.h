#pragma once

#include <StaticAssert.h>
#include <so/collision/so_collision_group.h>
#include <gf/gf_task.h>
#ifdef GR_UNIT_CLASS_FIRST
template <class T>
class soArray; // BYTES: the stage class comes before the array templates and their interfaces (see gr/gr_gimmick.h)
#else
#include <so/so_array.h>
#endif
#include <types.h>

struct clTarget {
    int m_0;
    int m_4;

#if defined(YK_STAGE_INLINE) || defined(SO_NULL_UNIT) // the stage RELs emit these two inline (YK_STAGE_INLINE is defined by the stage units that need it)
#if defined(YK_CLTARGET_4_FIRST) || defined(SO_NULL_UNIT) // the constructor of some stage RELs writes the second member first
    clTarget() {
        m_4 = -1;
        m_0 = -1;
    }
#else
    clTarget() : m_0(-1), m_4(-1) { }
#endif
    ~clTarget() { }
#else
    clTarget();
    ~clTarget();
#endif
};
static_assert(sizeof(clTarget) == 0x8, "Class is wrong size!");

class soCollisionLog;
class newCollision;

class soCollision {
public:
    enum Category {
        Category_Fighter = 0x0,
        Category_Enemy = 0x1,
        Category_Unk1 = 0x2,
        Category_Item = 0x3,
        Category_Unk2 = 0x4,
        Category_Unk3 = 0x5,
        Category_Gimmick = 0x6,
        Category_Wall = 0x7,
        Category_ItemE = 0x8,
        Category_Floor = 0x9,
    };
    typedef u32 CategoryMask;
    static const CategoryMask CATEGORY_MASK_FIGHTER = 1 << Category_Fighter;
    static const CategoryMask CATEGORY_MASK_ENEMY = 1 << Category_Enemy;
    static const CategoryMask CATEGORY_MASK_ITEM = 1 << Category_Item;
    static const CategoryMask CATEGORY_MASK_GIMMICK = 1 << Category_Gimmick;
    static const CategoryMask CATEGORY_MASK_WALL = 1 << Category_Wall;
    static const CategoryMask CATEGORY_MASK_ITEM_E = 1 << Category_ItemE;
    static const CategoryMask CATEGORY_MASK_FLOOR = 1 << Category_Floor;
    static const CategoryMask CATEGORY_MASK_UNK1 = 1 << Category_Unk1;
    static const CategoryMask CATEGORY_MASK_UNK2 = 1 << Category_Unk2;
    static const CategoryMask CATEGORY_MASK_UNK3 = 1 << Category_Unk3;
    static const CategoryMask CATEGORY_MASK_ALL = CATEGORY_MASK_FIGHTER | CATEGORY_MASK_ENEMY | CATEGORY_MASK_ITEM | CATEGORY_MASK_GIMMICK | CATEGORY_MASK_WALL | CATEGORY_MASK_ITEM_E | CATEGORY_MASK_FLOOR | CATEGORY_MASK_UNK1 | CATEGORY_MASK_UNK2 | CATEGORY_MASK_UNK3;;
    static const CategoryMask CATEGORY_MASK_NO_GIMMICK = CATEGORY_MASK_ALL & ~CATEGORY_MASK_GIMMICK;
    static const CategoryMask CATEGORY_MASK_NO_ITEM = CATEGORY_MASK_ALL & ~CATEGORY_MASK_ITEM & ~CATEGORY_MASK_ITEM_E;

    enum Situation {
        Situation_Ground = 0x0,
        Situation_Air = 0x1,
        Situation_ODD = 0x2,
    };
    typedef u32 SituationMask;
    static const SituationMask SITUATION_MASK_GROUND = 1 << Situation_Ground;
    static const SituationMask SITUATION_MASK_G = SITUATION_MASK_GROUND;
    static const SituationMask SITUATION_MASK_AIR = 1 << Situation_Air;
    static const SituationMask SITUATION_MASK_A = SITUATION_MASK_AIR;
    static const SituationMask SITUATION_MASK_GA = SITUATION_MASK_G | SITUATION_MASK_AIR;
    static const SituationMask SITUATION_MASK_ODD = 1 << Situation_ODD;
    static const SituationMask SITUATION_MASK_ALL = SITUATION_MASK_GROUND | SITUATION_MASK_AIR | SITUATION_MASK_ODD;

    enum Part {
        Part_Body = 0x0,
        Part_Arm = 0x1,
        Part_Knee = 0x2,
        Part_Leg = 0x3
    };
    typedef u32 PartMask;
    static const PartMask PART_MASK_BODY = 1 << Part_Body;
    static const PartMask PART_MASK_ARM = 1 << Part_Arm;
    static const PartMask PART_MASK_KNEE = 1 << Part_Knee;
    static const PartMask PART_MASK_LEG = 1 << Part_Leg;
    static const PartMask PART_MASK_ALL = PART_MASK_BODY | PART_MASK_ARM | PART_MASK_KNEE | PART_MASK_LEG;
    static const PartMask PART_MASK_ETC = PART_MASK_ARM;
    static const PartMask PARK_MASK_LEGS = PART_MASK_LEG | PART_MASK_KNEE;
    static const PartMask PARK_MASK_BODY_LEGS = PART_MASK_BODY | PARK_MASK_LEGS | PART_MASK_KNEE;

    enum ShapeType {
        Shape_Sphere = 0x0,
        Shape_Capsule = 0x1,
    };

    int m_kind;
    int m_indirectTeam;
    soArray<soCollisionGroup>* m_collisionGroupArray;
    int m_taskId;
    u8 m_taskCategory; // gfTask::Category, stored as a byte
    char _17[2];
    bool m_isNoTeam;
    char _20[4];

    // NOTE: shadows the BrawlHeaders copy to add the member functions used by soCollisionHitModuleImpl.
    void setPosX(float posX, u32 groupIndex);
    float getPosX(u32 groupIndex) const;
    void* getLogList(u32 groupIndex);
    // HYPOTHESIS: parameter types (from the soCollisionAttackModuleImpl calls).
    void refLogGroup(u32 groupIndex, u32 logGroupIndex);
    void unRefLogGroup(u32 groupIndex);
    void invalidLog(soCollisionLog* collisionLog, u32 groupIndex);
    void clean();
    int getKind();
    // HYPOTHESIS: parameter types follow collision-search callers.
    bool allocateCollision(u32 index, bool isAbsolute, u32 groupIndex);
    void initLog(u32 groupIndex);
    void initPastLog(u32 groupIndex, bool keep);
    void initCheck(u32 groupIndex);
    void updateGroup(float posX, float posY, u32 groupIndex);
    void updatePastLog(bool isStop, u32 groupIndex);
    void initLogAll();
    void addCheckList();
    void initPastLogAll(u32 groupIndex);
    void initAbsolute(u32 groupIndex);
    bool isRefLogGroup(u32 groupIndex);
    bool isUseLogGroup(u32 groupIndex);
    void useLogGroup(u32 groupIndex);
    void unUseLogGroup(u32 groupIndex);
    void addPastLog(soCollision* collision, u32 index, u32 groupIndex);
    // HYPOTHESIS: primitive pointer and situation conversion follow the reset calls.
    newCollision* getCollision(u32 index, u32 groupIndex) const;
    static Situation getSituation(int situation);
    // No map name: logs this collision's absolute hits into the other collision's groups.
    void fn_27_36DC0(soCollision* other);
    // Tests every pair of groups of the two collisions and logs the hits on both sides.
    void check(soCollision* other, bool isCheckNear);
#ifdef SO_COLLISION_CTOR_DTOR
    soCollision(int taskId, gfTask::Category taskCategory, int kind, int unk4, soArray<soCollisionGroup>* collisionGroupArray, bool unk6);
    ~soCollision();
#endif
};
static_assert(sizeof(soCollision) == 24, "Class is wrong size!");
