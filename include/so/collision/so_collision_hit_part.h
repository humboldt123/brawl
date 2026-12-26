#pragma once

// SHADOW of BrawlHeaders/so/collision/so_collision_hit_part.h: translation units that define YK_STAGE_FULL (the stage RELs
// instantiate the soArrayVector<soCollisionHitPart> functions themselves) use the copy layout of
// so/collision/templates/so_collision_hit_part.h; everything else sees the unchanged SDK declarations.
#ifdef YK_STAGE_FULL
#include <so/collision/templates/so_collision_hit_part.h>
#else
#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/so_array.h>
#include <so/collision/so_collision.h>
#include <types.h>

class soModuleAccesser;
class newCollision;
class soModelModule;

struct soCollisionHitData {
    enum Height {
        Height_Low = 0x1,
        Height_Center = 0x2,
        Height_High = 0x3,
    };

    Vec3f m_startOffsetPos;
    Vec3f m_endOffsetPos;
    float m_size;
    unsigned int m_nodeIndex : 9;
    unsigned int m_part : 2; // soCollision::Part (read unsigned by soCollisionHitPart::setData)
    Height m_height : 2;
    unsigned int m_0x1c_3 : 2;
    unsigned int m_shapeType : 1; // soCollision::ShapeType (read unsigned by soCollisionHitPart::update)
    unsigned int m_0x1c_1 : 16;

    struct Simple {
        Vec3f m_startOffsetPos;
        Vec3f m_endOffsetPos;
        float m_size;
        soCollision::ShapeType m_shapeType : 8;
#ifdef GR_YAKUMONO_UNIT
        u8 m_noTargetFlag;
        u8 m_attribute;
        char _0x1f;
#else
        char _0x1d[3];
#endif
        Height m_height;
        unsigned int m_nodeIndex;
    };
    static_assert(sizeof(Simple) == 40, "Class is wrong size!");

};
static_assert(sizeof(soCollisionHitData) == 32, "Class is wrong size!");

class soCollisionHitPart {
    friend class soCollisionHitGroup;

    int m_status;
    int unk4; // HYPOTHESIS: the status that soCollisionHitGroup::resetStatusAll restores
    soCollisionHitData m_hitData;
    soArrayVector<clTarget, 6> m_clTargetArrayVector;
    char _0x64;
    bool m_isUpdated; // HYPOTHESIS: mirrors newCollision::m_isActive
    char _0x66[2];

public:
    // HYPOTHESIS: signatures follow the hit-group calls and the linker map.
    void setData(const soCollisionHitData* data);
    void setCheckCatch(bool checkCatch);
    void setOpponentCategory(u32 categoryMask, bool enable);
    void setSelfCategory(soCollision::Category category);
    // HYPOTHESIS: reset receives the collision primitive returned for this part.
    void reset(newCollision* collision);
    soCollisionHitPart();
    soCollisionHitPart(soCollision::Category selfCategory, u32 opponentCategory);
    ~soCollisionHitPart();
    // HYPOTHESIS: names and parameter meanings are guesses (the linker map leaves these two unnamed).
    bool update(soModelModule* modelModule, newCollision* collision, int minStatus, u32 situation,
                u32 arg, u32 situationMask, float scale);
    int getNodeIndex();
};
static_assert(sizeof(soCollisionHitPart) == 0x68, "Class is wrong size!");
#endif
