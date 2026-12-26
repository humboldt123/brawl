// BYTES: both position scales (update, renew) take the fresh-register Vec3fScale whose registers are allocated
// z first. MT_VEC3F_SCALE_Z_FIRST (include/mt/mt_vector.h, landing L12/scale_z_first) selects that order; until the
// landing is applied the scales come out in the default fresh order and the two functions differ in register names only.
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SCALE_Z_FIRST
#define MT_VEC3F_IMPLICIT_ASSIGN // the catch offset copies move the components as words
#define SO_COLLISION_CATCH_PART_NATIVE
#include <so/collision/so_collision_shield_part.h>
#include <so/collision/templates/so_collision_catch_part.h>

#include <cl/cl_collision.h>

soCollisionCatchPart::soCollisionCatchPart(soCollision::Category category) : unk0(0), m_targets(6, 0) {
    {
        clTarget& target = m_targets.at(0);
        target.m_0 = 0x40;
    }
    {
        clTarget& target = m_targets.at(1);
        target.m_0 = 1 << category;
    }
}

soCollisionCatchPart::~soCollisionCatchPart() { }

void soCollisionCatchPart::reset() {
    unk0 = 0;
}

void soCollisionCatchPart::set(const soCollisionCatchData* data, newCollision* collision) {
    m_data.m_offset0 = data->m_offset0;
    m_data.m_offset1 = data->m_offset1;
    m_data.m_offset2 = data->m_offset2;
    m_data.m_size = data->m_size;
    m_data.unk10 = data->unk10;
    m_data.unk14 = data->unk14;
    unk0 = 1;
    clTarget& target0 = m_targets.at(0);
    target0.m_4 = 2;
    clTarget& target1 = m_targets.at(1);
    target1.m_4 = (m_data.unk10 >> 4) & 0x3FF;
    clTarget& target2 = m_targets.at(2);
    target2.m_4 = (m_data.unk10 >> 1) & 7;
    clTarget& target3 = m_targets.at(3);
    target3.m_4 = m_data.unk14_0;
    clTarget& target4 = m_targets.at(4);
    target4.m_4 = 1;
    collision->m_targets = &m_targets;
}

// BYTES: the offset words are copied as words (MT_VEC3F_IMPLICIT_ASSIGN) out of the data's u32 view, as the original does.
bool soCollisionCatchPart::update(soModelModule* modelModule, newCollision* collision, Vec3f* startPos, Vec3f* endPos, float scale) {
    if (unk0 != 0) {
        float size = m_data.m_size;
        if (!m_data.unk14_5 && !m_data.unk14_4) {
            size *= scale;
        }
        if (startPos != NULL) {
            soCollisionUtil::updateCollision(collision, m_data.unk14_5, unk0 == 1, startPos, endPos, size);
        } else {
            Vec3f offset = *reinterpret_cast<const Vec3f*>(&m_data.m_offset0);
            if (!m_data.unk14_5 && !m_data.unk14_4) {
                Vec3fScale(&offset, &offset, scale);
            }
            soCollisionUtil::updateCollision(modelModule, collision, m_data.unk14_5, unk0 == 1, m_data.m_nodeIndex,
                                             &offset, NULL, 0, true, size, 1.0f);
        }
        collision->m_isActive = true;
        unk0 = 2;
        return true;
    }
    return false;
}

bool soCollisionCatchPart::renew(soModelModule* modelModule, newCollision* collision, float scale) {
    if (unk0 != 0) {
        Vec3f offset = *reinterpret_cast<const Vec3f*>(&m_data.m_offset0);
        if (!m_data.unk14_5 && !m_data.unk14_4) {
            Vec3fScale(&offset, &offset, 1.0f / scale);
        }
        soCollisionUtil::renewCollision(modelModule, collision, m_data.unk14_5, m_data.m_nodeIndex, &offset, NULL);
        return true;
    }
    return false;
}

void soCollisionCatchPart::initPos(soModelModule* modelModule, newCollision* collision, float scale) {
    if (unk0 != 0) {
        soCollisionUtil::initCollisionPos(modelModule, collision, unk0 == 1, m_data.unk14_5, m_data.m_nodeIndex,
                                          reinterpret_cast<const Vec3f*>(&m_data.m_offset0), m_data.m_size,
                                          !m_data.unk14_4 ? scale : 1.0f);
    }
}

void soCollisionCatchPart::debugDisplay(nw4r::math::_MTX34* view, newCollision* collision) {
    if (unk0 != 1) {
        GXColor color0 = {0xFF, 0x00, 0xFF, 0x80};
        GXColor color1 = {0x40, 0x00, 0x40, 0x80};
        collision->display(view, &color0, &color1);
    }
}
