#include <revolution/gx.h>
#include <so/collision/so_collision_shield_part.h>
#include <cl/cl_collision.h>
#include <types.h>

soCollisionShieldPart::soCollisionShieldPart(soCollision::Category category, int kind) : m_targets(6, 0) {
    {
        clTarget& target0 = m_targets.at(0);
        target0.m_0 = 1 << kind;
    }
    {
        clTarget& target1 = m_targets.at(1);
        target1.m_0 = 1 << category;
    }
    if (m_targets.at(0).m_0 & 8) {
        clTarget& target5 = m_targets.at(5);
        target5.m_4 = 2;
    } else if (m_targets.at(0).m_0 & 0x10) {
        clTarget& target5 = m_targets.at(5);
        target5.m_4 = 4;
    }
}

soCollisionShieldPart::~soCollisionShieldPart() { }

void soCollisionShieldPart::reset(newCollision* collision) {
    collision->m_targets = &m_targets;
    m_isActive = 0;
}

void soCollisionShieldPart::setData(soCollisionShieldData* __restrict data) {
    m_data = *data;
}

bool soCollisionShieldPart::update(soModelModule* modelModule, newCollision* collision, float scale) {
    if (m_isActive) {
        Vec3f start;
        start.m_x = m_data.offset(0);
        start.m_y = m_data.offset(1);
        start.m_z = m_data.offset(2);
        Vec3f end;
        end.m_x = m_data.offset(3);
        end.m_y = m_data.offset(4);
        end.m_z = m_data.offset(5);
        soCollisionUtil::updateCollision(modelModule, collision, m_data.m_shapeType, 0, m_data.m_nodeIndex, &start, &end, 0, false,
                                         m_data.m_size, scale);
        collision->m_isActive = true;
        return true;
    }
    collision->m_isActive = false;
    return false;
}

void soCollisionShieldPart::setTargetProperty(u32 property) {
    clTarget& target = m_targets.at(5);
    target.m_4 = 1 << property;
}

void soCollisionShieldPart::debugDisplay(nw4r::math::_MTX34* view, newCollision* collision) {
    if (m_isActive) {
        GXColor color0 = {0x00, 0xFF, 0xFF, 0x80};
        GXColor color1 = {0x00, 0x80, 0x80, 0x80};
        GXColor color2 = {0x00, 0xFF, 0x80, 0x80};
        GXColor color3 = {0x00, 0x80, 0x40, 0x80};
        GXColor color4 = {0x00, 0x80, 0xFF, 0x80};
        GXColor color5 = {0x00, 0x40, 0x80, 0x80};
        const GXColor* a;
        const GXColor* b;
        if (m_targets.at(0).m_0 & 4) {
            a = &color0;
            b = &color1;
        } else if (m_targets.at(0).m_0 & 8) {
            a = &color2;
            b = &color3;
        } else {
            a = &color4;
            b = &color5;
        }
        collision->display(view, a, b);
    }
}
