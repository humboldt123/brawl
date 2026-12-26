#define MT_VEC3F_IMPLICIT_ASSIGN // the offset copy moves the components as words
#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <so/collision/so_collision_attack_part.h>
#include <so/collision/so_collision_shield_part.h>
#include <cl/cl_collision.h>

void soCollisionAttackPart::reset() {
    m_status = Status_Inactive;
}

void soCollisionAttackPart::resetStatus() {
    m_status = Status_Set;
}

void soCollisionAttackPart::setTargetCategory(soCollision::CategoryMask categoryMask) {
    m_attackData.m_targetCategory = categoryMask;
    m_clTargetArrayVector.at(1).m_4 = categoryMask;
}

void soCollisionAttackPart::set(newCollision* collision) {
    if (m_status == Status_Inactive) {
        m_status = Status_Set;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(0);
        target.m_4 = 0x22;
    }
    if (m_attackData.m_setOffKind >> 1) {
        m_clTargetArrayVector.at(0).m_4 |= 1;
    }
    if (m_attackData.m_isShieldable) {
        m_clTargetArrayVector.at(0).m_4 |= 4;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(5);
        target.m_0 = 1;
    }
    if (m_attackData.m_isReflectable) {
        m_clTargetArrayVector.at(0).m_4 |= 8;
        m_clTargetArrayVector.at(5).m_0 |= 2;
    }
    if (m_attackData.m_isAbsorbable) {
        m_clTargetArrayVector.at(0).m_4 |= 0x10;
        m_clTargetArrayVector.at(5).m_0 |= 4;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(1);
        target.m_4 = m_attackData.m_targetCategory;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(2);
        target.m_4 = m_attackData.m_targetSituation;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(3);
        target.m_4 = m_attackData.m_targetPart;
    }
    {
        clTarget& target = m_clTargetArrayVector.at(4);
        target.m_4 = 3;
    }
    if (m_attackData.m_isInvalidXlu) {
        m_clTargetArrayVector.at(4).m_4 |= 4;
    }
    collision->m_targets = &m_clTargetArrayVector;
    collision->m_isInfinite = false;
}

bool soCollisionAttackPart::update(float scale, soModelModule* modelModule, newCollision* collision,
                                   int situation, u32 lr, Vec3f* startPos, Vec3f* endPos) {
    if (m_status != Status_Inactive) {
        float size = m_attackData.m_size;
        if (!m_attackData.m_shapeType && !m_attackData.m_noScale) {
            size *= scale;
        }
        if (startPos != NULL) {
            soCollisionUtil::updateCollision(collision, m_attackData.m_shapeType, m_status == Status_Set, startPos, endPos, size);
        } else {
            Vec3f offset = m_attackData.m_offsetPos;
            if (!m_attackData.m_noScale) {
                Vec3fScale(&offset, &offset, scale);
            }
            soCollisionUtil::updateCollision(modelModule, collision, m_attackData.m_shapeType, m_status == Status_Set,
                                             m_attackData.m_nodeIndex, &offset, NULL, 0, true, size, 1.0f);
        }
        {
            clTarget& target = m_clTargetArrayVector.at(2);
            target.m_0 = 1 << situation;
        }
        if (m_clTargetArrayVector.size() == 7) {
            clTarget& src = m_clTargetArrayVector.at(2);
            clTarget& dst = m_clTargetArrayVector.at(6);
            dst.m_0 = src.m_0;
        }
        if (m_attackData.m_isReflectable) {
            if (lr == 1) {
                m_clTargetArrayVector.at(0).m_4 &= ~8;
            } else {
                m_clTargetArrayVector.at(0).m_4 |= 8;
            }
        }
        collision->m_isActive = true;
        m_status = Status_Active;
        return true;
    }
    return false;
}

clTarget::clTarget() { m_4 = -1; m_0 = -1; }
clTarget::~clTarget() { }

template class soArrayVector<clTarget, 7>;
template class soArrayVectorAbstract<clTarget>;

soCollisionAttackPart::~soCollisionAttackPart() { }


soCollisionAttackPart::soCollisionAttackPart(soCollision::Category category, bool isTeam) : m_status(Status_Inactive), m_attackData(), m_clTargetArrayVector(isTeam == true ? 7 : 6, 0) {
    clTarget& t0 = m_clTargetArrayVector.at(0);
    t0.m_0 = 1;
    clTarget& t1 = m_clTargetArrayVector.at(1);
    t1.m_0 = 1 << category;
    clTarget& t2 = m_clTargetArrayVector.at(2);
    t2.m_0 = 0;
    m_attackData.m_size = -1.0f;
    if (isTeam == true) {
        m_clTargetArrayVector.at(6).m_4 = 1;
    }
}

void soCollisionAttackPart::initPos(soModelModule* modelModule, newCollision* collision, float scale) {
    if (m_status != Status_Inactive) {
        soCollisionUtil::initCollisionPos(modelModule, collision, m_status == Status_Set, m_attackData.m_shapeType,
                                          m_attackData.m_nodeIndex, &m_attackData.m_offsetPos, m_attackData.m_size,
                                          !m_attackData.m_noScale ? scale : 1.0f);
    }
}
