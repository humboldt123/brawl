#pragma once

#include <StaticAssert.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_shield_group.h>
#include <so/collision/so_collision_util.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <types.h>

class newCollision;
class soModelModule;
namespace nw4r { namespace math { struct _MTX34; } }

// One shield (guard bubble) collision sphere/capsule.
class soCollisionShieldPart {
public:
    soCollisionShieldData m_data;
    soArrayVector<clTarget, 6> m_targets;
    int m_isActive;

    // category is the owner, kind the part's own category bit (bubble, reflector or absorber).
    soCollisionShieldPart(soCollision::Category category, int kind);
#ifdef SO_ARRAY_ELEMENT_CTOR // MATCH-ONLY: the array unit calls an out-of-line default constructor
    soCollisionShieldPart();
#endif
    ~soCollisionShieldPart();
    void reset(newCollision* collision);
    void setData(soCollisionShieldData* data);
    bool update(soModelModule* modelModule, newCollision* collision, float scale);
    void setTargetProperty(u32 property);
    void debugDisplay(nw4r::math::_MTX34* view, newCollision* collision);
};
static_assert(sizeof(soCollisionShieldPart) == 0x60, "Class is wrong size!");
