#pragma once

// Local shadow: permits the default attack record to use a shared float pool.

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>
#include <so/collision/so_collision.h>
#include <so/so_array.h>
#include <memory.h>

#include <so/collision/so_collision_attack_data.h>

class soModuleAccesser;
class newCollision;
class soModelModule;

class soCollisionAttackPart {
    friend class soCollisionAttackModuleImpl;

    enum Status {
        Status_Inactive = 0x0,
        Status_Set = 0x1,
        Status_Active = 0x2
    };

    Status m_status;
    soCollisionAttackData m_attackData;
    soArrayVector<clTarget, 7> m_clTargetArrayVector;
    int m_groupIndex;
#ifdef YK_STAGE_FULL
    int _0x8c; // MATCH-ONLY: copied as a word
#else
    char _0x8c[4];
#endif

public:
#if defined(YK_STAGE_INLINE) && !defined(SO_COLLISION_PART_ELEMENT_CTOR) // emitted inline in the stage RELs (status and group index stay uninitialized)
    soCollisionAttackPart() : m_attackData() { }
#else
    soCollisionAttackPart();
#endif
    soCollisionAttackPart(soCollision::Category, bool);
    ~soCollisionAttackPart();
    void reset();
    void resetStatus();
    void setTargetCategory(soCollision::CategoryMask categoryMask);
    void set(newCollision* collision);
    // HYPOTHESIS: name and parameters (the linker map leaves this one unnamed); modelled on soCollisionSearchPart::update.
    bool update(float scale, soModelModule* modelModule, newCollision* collision, int situation, u32 lr,
                Vec3f* startPos, Vec3f* endPos);
    void initPos(soModelModule* modelModule, newCollision* collision, float scale);
};
static_assert(sizeof(soCollisionAttackPart) == 0x90, "Class is wrong size!");
